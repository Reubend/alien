// [Alien pure view (js) | 161 fns, 0 structs | 12 effectful]
// effects: sys-exec=2
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Inside a generic body, refuses a value whose type mentions a caller type variable where the compiler requires a
 * concrete type: an operand of an arithmetic, comparison or string builtin, or a parameter a plain def or a struct
 * or data operation declares at a type other than `any`, so the value can never reach a trait call as that type
 * (`(cmp (fx+ x 1) 0)`, `(cmp (box-v (make-box x)) 0)` for `x : b`).
 */
// local
/** @param {string} hn @param {readonly unknown[]} atys @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cCheckPlainArgs(hn, atys, ctx) {
  const caller = al_at(ctx, 5n);
  if ((al_at(ctx, 8n)).has(hn)) {
    return xalT9cCheckPsig(hn, ((al_at(ctx, 8n)).get(hn) ?? null), atys, caller, al_at(ctx, 9n));
  } else if (al_truthy(xalT9cOperandOpP(hn))) {
    if (al_truthy(xalT9cSomeCallerTvP(atys, caller))) {
      return cons(
        null,
        ("Trait error: " + hn + " takes a value of a caller type variable inside a constrained generic")
      );
    } else {
      return cons(true, true);
    }
  } else {
    return cons(true, true);
  }
}

/**
 * Builtins whose operands must have a concrete numeric or string type, which the compiler refuses for a value of a
 * caller type variable (`len`, `null`, `not`, `=`, `equal`, `eq`, `str` and `char-code` accept any value).
 */
// local
/** @param {string} hn @returns {boolean} */
function xalT9cOperandOpP(hn) {
  return (
    al_equal(hn, "fx+")
      ? true
      : (
        al_equal(hn, "fx-")
          ? true
          : (
            al_equal(hn, "fx*")
              ? true
              : (
                al_equal(hn, "fxand")
                  ? true
                  : (
                    al_equal(hn, "fxor")
                      ? true
                      : (
                        al_equal(hn, "fxxor")
                          ? true
                          : (
                            al_equal(hn, "fxshl")
                              ? true
                              : (
                                al_equal(hn, "fxshr")
                                  ? true
                                  : (
                                    al_equal(hn, "fxmulhi")
                                      ? true
                                      : (
                                        al_equal(hn, "fx=")
                                          ? true
                                          : (
                                            al_equal(hn, "fx<")
                                              ? true
                                              : (
                                                al_equal(hn, "fx>")
                                                  ? true
                                                  : (
                                                    al_equal(hn, "fx<=")
                                                      ? true
                                                      : (
                                                        al_equal(hn, "fx>=")
                                                          ? true
                                                          : (
                                                            al_equal(hn, "+")
                                                              ? true
                                                              : (
                                                                al_equal(hn, "-")
                                                                  ? true
                                                                  : (
                                                                    al_equal(hn, "*")
                                                                      ? true
                                                                      : (
                                                                        al_equal(hn, "<")
                                                                          ? true
                                                                          : (
                                                                            al_equal(hn, ">")
                                                                              ? true
                                                                              : (
                                                                                al_equal(hn, "<=")
                                                                                  ? true
                                                                                  : (
                                                                                    al_equal(hn, ">=")
                                                                                      ? true
                                                                                      : (
                                                                                        al_equal(hn, "cat")
                                                                                          ? true
                                                                                          : (
                                                                                            al_equal(hn, "string-append")
                                                                                              ? true
                                                                                              : (al_equal(hn, "string-length") ? true : xat9NumericOpP(hn))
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

/** True when some type in `tys` mentions a caller type variable. */
// local
/** @param {readonly unknown[]} tys @param {ReadonlyMap<string, unknown>} caller @returns {boolean} */
function xalT9cSomeCallerTvP(tys, caller) {
  if ((tys === null)) {
    return null;
  } else if (al_truthy(xalT9cTyMentionsCallerTvP(head(tys), caller))) {
    return true;
  } else {
    return xalT9cSomeCallerTvP(tail(tys), caller);
  }
}

/** True when an inferred type is, or has a component that is, one of the caller type variables in `caller`. */
// local
/** @param {unknown} ty @param {ReadonlyMap<string, unknown>} caller @returns {boolean} */
function xalT9cTyMentionsCallerTvP(ty, caller) {
  if (stringp(ty)) {
    return al_bool(caller.has(ty));
  } else if (pairp(ty)) {
    return al_or(
      xalT9cTyMentionsCallerTvP(head(ty), caller),
      () => xalT9cTyMentionsCallerTvP(tail(ty), caller)
    );
  } else {
    return null;
  }
}

/**
 * Walks one call's argument types against a plain callee's declared `(type . annotation)` parameters: an argument
 * whose type mentions a caller type variable must match a parameter annotated at anything but `any`.
 */
// local
/** @param {string} hn @param {readonly unknown[]} ps @param {readonly unknown[]} atys @param {ReadonlyMap<string, unknown>} caller @param {ReadonlyMap<string, unknown>} sigs @returns {XalRespair} */
function xalT9cCheckPsig(hn, ps, atys, caller, sigs) {
  if (((!pairp(ps)) || (!pairp(atys)))) {
    return cons(true, true);
  } else if (((!(tail(head(ps)) === null)) &&
    (!(al_truthy(xalT9cDynamicAnnP(xat9ExpandAnn(tail(head(ps)), sigs, new Map()))))) &&
    al_truthy(xalT9cTyMentionsCallerTvP(head(atys), caller)) &&
    (!((!(head(head(ps)) === null)) && al_truthy(xalT9cTyCompatP(head(head(ps)), head(atys))))))) {
    return cons(
      null,
      ("Trait error: an argument to " + hn + " of a caller type variable does not have its declared type" + " inside a constrained generic")
    );
  } else {
    return xalT9cCheckPsig(hn, tail(ps), tail(atys), caller, sigs);
  }
}

/** True for the dynamic annotation `any`, which accepts a value of any type. */
// local
/** @param {unknown} ann @returns {boolean} */
function xalT9cAnyAnnP(ann) {
  return (symbolp(ann) && (al_bool((!(ann === null))) && al_equal(stringDowncase(al_str(ann)), "any")));
}

/**
 * True when a value of inferred type `i` may stand where type `d` is declared: the same type, a list, vector or pair
 * literal of its shape, a bare value of T or nil at an optional `(? T)`, or nil (false) at `bool`.
 */
// local
/** @param {unknown} d @param {unknown} i @returns {boolean} */
function xalT9cTyCompatP(d, i) {
  const dh = xalT9cCtyHead(d);
  if (al_equal(d, i)) {
    return true;
  } else if ((al_equal(dh, "list") || al_equal(dh, "vec"))) {
    const l = xalT9cAsLitTy(dh, i);
    return (al_bool((!(l === null))) && (al_bool((tail(l) === null)) || al_equal(nth(1n, l), nth(1n, d))));
  } else if (al_equal(dh, "pair")) {
    return (al_equal(xalT9cCtyHead(i), "pair-lit") && al_equal(tail(i), tail(d)));
  } else if (al_equal(dh, "?")) {
    return (
      al_equal(nth(1n, d), i) ||
      (al_equal(xalT9cCtyHead(i), "list-lit") && al_bool((tail(i) === null)))
    );
  } else if (al_equal(d, "bool")) {
    return (al_equal(xalT9cCtyHead(i), "list-lit") && al_bool((tail(i) === null)));
  } else {
    return null;
  }
}

/**
 * Static type of one typed `let` binder. Outside a generic body it is the declared type, as the compiler checks the
 * value against it. Inside one (`'check` mode) the declaration must agree with a value whose type mentions a caller
 * type variable (the compiler rejects `((u i64) x)` for `x : b`, so the annotation can never launder `b` into an i64
 * trait call), and a declaration over a value of unknown type is not trusted, the binder staying unknown, since that
 * value may hold a caller type variable too.
 */
// local
/** @param {unknown} nm @param {unknown} ann @param {unknown} dty @param {unknown} ity @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cBindTy(nm, ann, dty, ity, ctx) {
  if ((!(al_eq(al_at(ctx, 6n), sym("check"))))) {
    return cons(true, dty);
  } else if (((!(dty === null)) && (!(ity === null)) && al_truthy(xalT9cTyCompatP(dty, ity)))) {
    return cons(true, dty);
  } else if ((al_truthy(xalT9cTyMentionsCallerTvP(ity, al_at(ctx, 5n))) &&
    (!(al_truthy(xalT9cDynamicAnnP(xat9ExpandAnn(ann, al_at(ctx, 9n), xat9Vars(mapKeys(al_at(ctx, 5n)), new Map())))))))) {
    return cons(
      null,
      ("Trait error: typed binding " + stringDowncase(al_str(nm)) + " declares another type than its value" + " of a caller type variable inside a constrained generic")
    );
  } else {
    return cons(true, null);
  }
}

/**
 * Rewrites one binding list, rejecting binders that shadow trait methods or generics and extending the environment;
 * `let*` sees earlier binders while `let` and `par-let` evaluate initializers in the outer scope.
 */
// local
/** @param {unknown} bs @param {ReadonlyMap<string, unknown>} ienv @param {ReadonlyMap<string, unknown>} cur @param {boolean} seq @param {readonly unknown[]} ictx @param {readonly unknown[]} cctx @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cRwBinds(bs, ienv, cur, seq, ictx, cctx, acc) {
  if ((!pairp(bs))) {
    return cons(true, [reverse(acc), cur, cctx]);
  } else if ((!(pairp(head(bs)) && al_truthy(xalProperListP(head(bs))) && (xalProperListLen(head(bs)) === 2n)))) {
    return xalT9cRwBinds(tail(bs), ienv, cur, seq, ictx, cctx, cons(head(bs), acc));
  } else {
    const b = head(bs);
    const bv = head(b);
    return xalLetOk(
      (ir(xalT9cRw(nth(1n, b), ienv, ictx)))(),
      (() => {
        const typed = (
          pairp(bv)
            ? (
              al_truthy(xalProperListP(bv))
                ? (
                  al_bool((xalProperListLen(bv) === 2n)) &&
                  (symbolp(head(bv)) && al_bool((!(head(bv) === null))))
                )
                : null
            )
            : null
        );
        const nm = (al_truthy(typed) ? head(bv) : ((symbolp(bv) && (!(bv === null))) ? bv : null));
        return xalLetOk(
          (_sh(((nm === null) ? cons(true, true) : xalT9cCheckShadow([nm], ictx))))(
            ty(
              (
                al_truthy(typed)
                  ? xalT9cBindTy(nm, nth(1n, bv), xalT9cTyOf(nth(1n, bv), al_at(ictx, 5n), al_at(ictx, 7n)), al_at(ir, 1n), ictx)
                  : cons(true, al_at(ir, 1n))
              )
            )
          ),
          (() => {
            const ncur = ((nm === null) ? cur : mapPut(cur, stringDowncase(al_str(nm)), ty));
            const ncctx = ((nm === null) ? cctx : xalT9cDropGuarded([nm], cctx));
            return xalT9cRwBinds(tail(bs), (al_truthy(seq) ? ncur : ienv), ncur, seq, (al_truthy(seq) ? ncctx : ictx), ncctx, cons([bv, al_at(ir, 0n)], acc));
          })()
        );
      })()
    );
  }
}

/**
 * Rewrites a body form list like `xal-t9c-rw-list`, also returning the inferred type of its last form (nil for an
 * empty or dotted list), so a `let` has the type its body returns.
 */
// local
/** @param {unknown} xs @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} acc @param {unknown} lty @returns {XalRespair} */
function xalT9cRwBody(xs, env, ctx, acc, lty) {
  if ((xs === null)) {
    return cons(true, [reverse(acc), lty]);
  } else if ((!pairp(xs))) {
    return cons(true, [xalRevAppend(acc, xs), null]);
  } else {
    return xalLetOk(
      (r(xalT9cRw(head(xs), env, ctx)))(),
      xalT9cRwBody(tail(xs), env, ctx, cons(al_at(r, 0n), acc), al_at(r, 1n))
    );
  }
}

/**
 * Rewrites `let` / `let*` / `par-let`, threading binder types into the body environment; the form has the type of
 * its last body form, as in the compiler.
 */
// local
/** @param {unknown} e @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @param {boolean} seq @returns {XalRespair} */
function xalT9cRwLet(e, env, ctx, seq) {
  if ((!pairp(tail(e)))) {
    return xalT9cRwPlain(e, xalT9cHead(e), env, ctx);
  } else {
    return xalLetOk(
      (br(xalT9cRwBinds(head(tail(e)), env, env, seq, ctx, ctx, null)))(),
      xalLetOk(
        (body(xalT9cRwBody(tail(tail(e)), al_at(br, 1n), al_at(br, 2n), null, null)))(),
        cons(true, [cons(head(e), cons(al_at(br, 0n), al_at(body, 0n))), al_at(body, 1n)])
      )
    );
  }
}

/** Rewrites a lambda body after checking parameter shadowing, clearing lambda params as unknown. */
// local
/** @param {unknown} e @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cRwLambda(e, env, ctx) {
  if ((!pairp(tail(e)))) {
    return cons(true, [e, null]);
  } else {
    const ps = head(tail(e));
    const bnames = xalT9cBinderNames(ps, null);
    const nenv = xalT9cClearPat([ps], env);
    const lctx = xalT9cDropGuarded(bnames, ctx);
    const rest = tail(tail(e));
    const sp = xalT9cSplitAt(rest, ((pairp(rest) && al_eq(head(rest), sym("->"))) ? 2n : 0n), null);
    return xalLetOk(
      (_sh(xalT9cCheckShadow(bnames, ctx)))(body(xalT9cRwList(tail(sp), nenv, lctx, null))),
      cons(true, [cons(head(e), cons(ps, xalAppendFast(head(sp), body))), null])
    );
  }
}

/** Rewrites `bind` / `mv-let` after checking binder shadowing; its multiple-value binders shadow as unknown. */
// local
/** @param {unknown} e @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cRwBind(e, env, ctx) {
  if ((!(pairp(tail(e)) && pairp(tail(tail(e)))))) {
    return xalT9cRwPlain(e, xalT9cHead(e), env, ctx);
  } else {
    const bnames = xalT9cBinderNames(head(tail(e)), null);
    const nenv = xalT9cClearPat([head(tail(e))], env);
    const bctx = xalT9cDropGuarded(bnames, ctx);
    return xalLetOk(
      (_sh(xalT9cCheckShadow(bnames, ctx)))(
        pr(xalT9cRw(nth(2n, e), env, ctx)),
        body(xalT9cRwList(tail(tail(tail(e))), nenv, bctx, null))
      ),
      cons(true, [cons(head(e), cons(head(tail(e)), cons(al_at(pr, 0n), body))), null])
    );
  }
}

/** Rewrites each match arm under a pattern-shadowed environment, refusing patterns that shadow trait/generic names. */
// local
/** @param {unknown} cls @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cRwClauses(cls, env, ctx, acc) {
  if ((cls === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(cls))) {
    return cons(true, xalRevAppend(acc, cls));
  } else {
    const sp = xalSplitMatchClause(head(cls));
    if ((al_at(sp, 0n) === null)) {
      return xalT9cRwClauses(tail(cls), env, ctx, cons(head(cls), acc));
    } else {
      const pnames = xalT9cPatNames([al_at(sp, 1n)], null);
      const nenv = xalT9cClearPat([al_at(sp, 1n)], env);
      const cctx = xalT9cDropGuarded(pnames, ctx);
      return xalLetOk(
        (_sh(xalT9cCheckShadow(pnames, ctx)))(
          gr((al_truthy(al_at(sp, 2n)) ? xalT9cRw(al_at(sp, 3n), nenv, cctx) : cons(true, [null, null]))),
          br(xalT9cRwList(al_at(sp, 4n), nenv, cctx, null))
        ),
        xalT9cRwClauses(tail(cls), env, ctx, cons(
          (
            al_truthy(al_at(sp, 2n))
              ? cons(al_at(sp, 1n), cons(head(tail(head(cls))), cons(al_at(gr, 0n), br)))
              : cons(al_at(sp, 1n), br)
          ),
          acc
        ))
      );
    }
  }
}

/** Rewrites a `match`: patterns stay verbatim and only the scrutinee, guards and arm bodies are rewritten. */
// local
/** @param {unknown} e @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cRwMatch(e, env, ctx) {
  if ((!pairp(tail(e)))) {
    return cons(true, [e, null]);
  } else {
    return xalLetOk(
      (sr(xalT9cRw(head(tail(e)), env, ctx)))(cls(xalT9cRwClauses(tail(tail(e)), env, ctx, null))),
      cons(true, [cons(head(e), cons(al_at(sr, 0n), cls)), null])
    );
  }
}

/** Rewrites the bodies of `case` arms, leaving every literal key list untouched. */
// local
/** @param {unknown} cls @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cRwCaseCls(cls, env, ctx, acc) {
  if ((cls === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(cls))) {
    return cons(true, xalRevAppend(acc, cls));
  } else if ((!(pairp(head(cls)) && al_truthy(xalProperListP(head(cls)))))) {
    return xalT9cRwCaseCls(tail(cls), env, ctx, cons(head(cls), acc));
  } else {
    return xalLetOk(
      (br(xalT9cRwList(tail(head(cls)), env, ctx, null)))(),
      xalT9cRwCaseCls(tail(cls), env, ctx, cons(cons(head(head(cls)), br), acc))
    );
  }
}

/** Rewrites a `case` scrutinee and arm bodies while its datum keys stay verbatim. */
// local
/** @param {unknown} e @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cRwCase(e, env, ctx) {
  if ((!pairp(tail(e)))) {
    return cons(true, [e, null]);
  } else {
    return xalLetOk(
      (sr(xalT9cRw(head(tail(e)), env, ctx)))(cls(xalT9cRwCaseCls(tail(tail(e)), env, ctx, null))),
      cons(true, [cons(head(e), cons(al_at(sr, 0n), cls)), null])
    );
  }
}

/** Rewrites every test and body expression of a `cond` clause list. */
// local
/** @param {unknown} cls @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cRwCondCls(cls, env, ctx, acc) {
  if ((cls === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(cls))) {
    return cons(true, xalRevAppend(acc, cls));
  } else if ((!(pairp(head(cls)) && al_truthy(xalProperListP(head(cls)))))) {
    return xalT9cRwCondCls(tail(cls), env, ctx, cons(head(cls), acc));
  } else {
    return xalLetOk(
      (br(xalT9cRwList(head(cls), env, ctx, null)))(),
      xalT9cRwCondCls(tail(cls), env, ctx, cons(br, acc))
    );
  }
}

/** Rewrites a `cond`, keeping its clause structure intact. */
// local
/** @param {unknown} e @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cRwCond(e, env, ctx) {
  return xalLetOk((cls(xalT9cRwCondCls(tail(e), env, ctx, null)))(), cons(true, [cons(head(e), cls), null]));
}

/**
 * Infers a trait call's receiver type across every parameter whose trait type is `tvlow`, failing closed if
 * any such argument has an unknown type or disagrees with another receiver position. Accepts a bare `nil`
 * literal as the false value once a preceding receiver established `bool`, matching the compiler.
 */
// local
/** @param {unknown} tps @param {unknown} args @param {readonly unknown[]} atys @param {string} tvlow @param {unknown} cur @param {string} hn @returns {XalRespair} */
function xalT9cFindReceiverTy(tps, args, atys, tvlow, cur, hn) {
  if (((!pairp(tps)) || (atys === null))) {
    if ((cur === null)) {
      return cons(
        null,
        ("Trait error: unconstrained trait method call " + hn + ": the receiver type cannot be inferred")
      );
    } else {
      return cons(true, cur);
    }
  } else {
    const pty = nth(1n, head(tps));
    if ((!(symbolp(pty) && (!(pty === null)) && al_equal(stringDowncase(al_str(pty)), tvlow)))) {
      return xalT9cFindReceiverTy(tail(tps), (pairp(args) ? tail(args) : null), tail(atys), tvlow, cur, hn);
    } else {
      const aty = head(atys);
      if ((al_equal(cur, "bool") && pairp(args) && (head(args) === null))) {
        return xalT9cFindReceiverTy(tail(tps), tail(args), tail(atys), tvlow, cur, hn);
      } else if (((aty === null) || ((!stringp(aty)) && (!pairp(aty))))) {
        return cons(
          null,
          ("Trait error: unconstrained trait method call " + hn + ": the receiver type cannot be inferred")
        );
      } else if (((!(cur === null)) && (!(al_equal(xalT9cTyKey(cur), xalT9cTyKey(aty)))))) {
        return cons(null, ("Trait error: inconsistent receiver types in trait method call " + hn));
      } else {
        return xalT9cFindReceiverTy(tail(tps), (pairp(args) ? tail(args) : null), tail(atys), tvlow, aty, hn);
      }
    }
  }
}

/**
 * Resolves a trait method call against the static receiver type across all `tv`-typed parameters: inside a
 * generic the receiver's type variable must carry this trait, at a concrete type the impl must exist.
 */
// local
/** @param {unknown} e @param {string} hn @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cRwTraitCall(e, hn, env, ctx) {
  const tlow = ((al_at(ctx, 0n)).get(hn) ?? null);
  const trec = ((al_at(ctx, 1n)).get(tlow) ?? null);
  const tm = xalT9cFindMethod(al_at(trec, 2n), hn);
  const nargs = xalProperListLen(tail(e));
  const want = xalProperListLen(al_at(tm, 1n));
  if ((!(nargs === want))) {
    return cons(
      null,
      ("Trait error: arity mismatch: trait method " + hn + " expects " + al_str(want) + " arguments but got " + al_str(nargs))
    );
  } else if ((nargs === 0n)) {
    return cons(null, ("Trait error: trait method " + hn + " has no receiver argument"));
  } else {
    return xalLetOk(
      (ar(xalT9cRwArgs(tail(e), env, ctx, null, null)))(rty(xalT9cFindReceiverTy(al_at(tm, 1n), tail(e), al_at(ar, 1n), stringDowncase(al_str(al_at(trec, 1n))), null, hn))),
      (() => {
        const tvlow = stringDowncase(al_str(al_at(trec, 1n)));
        const rkey = xalT9cTyKey(rty);
        const rsub = mapPut(new Map(), tvlow, xalT9cTyExpr(rty));
        const rt = xalT9cTyOf(xalT9cSubst(al_at(tm, 2n), rsub), al_at(ctx, 5n), al_at(ctx, 7n));
        return xalLetOk(
          (_nr(
            (
              al_eq(al_at(ctx, 6n), sym("check"))
                ? xalT9cCheckTraitNonrecv(al_at(tm, 1n), al_at(ar, 1n), tvlow, rsub, ctx, hn)
                : cons(true, true)
            )
          ))(),
          ((stringp(rty) && (al_at(ctx, 5n)).has(rty)) ? (
            (!(al_truthy(xalT9cStrMemP(tlow, ((al_at(ctx, 5n)).get(rty) ?? null)))))
              ? cons(
                null,
                ("Trait error: unconstrained trait method call " + hn + ": type variable " + rty + " is not constrained by trait " + tlow)
              )
              : cons(true, [cons(head(e), al_at(ar, 0n)), rt])
          ) : ((!(al_truthy(xalT9cConcreteTyP(rty, al_at(ctx, 7n))) ||
            al_truthy(xalT9cContainerTyP(rty, al_at(ctx, 7n))))) ? cons(null, ("Trait error: unconstrained trait method call " + hn)) : ((!((al_at(ctx, 2n)).has((tlow + "/" + rkey)))) ? cons(null, ("Trait error: missing impl of trait " + tlow + " for " + rkey)) : cons(true, [cons(xalT9cImplName(tlow, rkey, hn), al_at(ar, 0n)), rt]))))
        );
      })()
    );
  }
}

/**
 * Canonical lowercase s-expression rendering of a `xal-t9c-ty-of` type value, the key a parameterized
 * impl's type component is z-encoded from: `("list" "i64")` renders as `(list i64)`, exactly as
 * `xa-tr-ty-key` keys it, so the mangled components stay injective and contain no bare `_`.
 */
// local
/** @param {unknown} cty @returns {string} */
function xalT9cTyKey(cty) {
  if (stringp(cty)) {
    return cty;
  } else if ((pairp(cty) && al_truthy(xalProperListP(cty)))) {
    return ("(" + xalJoin(xalT9cTyKeyList(cty, null), " ") + ")");
  } else {
    return "";
  }
}

/** Renders every component of a container type value for `xal-t9c-ty-key`. */
// local
/** @param {unknown} xs @param {readonly string[]} acc @returns {readonly string[]} */
function xalT9cTyKeyList(xs, acc) {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xalT9cTyKeyList(tail(xs), cons(xalT9cTyKey(head(xs)), acc));
  }
}

/**
 * Rebuilds the Alien type EXPRESSION of a type value, so an instantiated impl's parameters and return type
 * are written in the source language again (`("list" "i64")` -> `(list i64)`).
 */
// local
/** @param {unknown} cty @returns {unknown} */
function xalT9cTyExpr(cty) {
  if (stringp(cty)) {
    return stringToSymbol(cty);
  } else if ((pairp(cty) && al_truthy(xalProperListP(cty)))) {
    return cons(stringToSymbol(head(cty)), xalT9cTyExprList(tail(cty), null));
  } else {
    return null;
  }
}

/** Rebuilds the type-expression arguments of a container type value. */
// local
/** @param {unknown} xs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cTyExprList(xs, acc) {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xalT9cTyExprList(tail(xs), cons(xalT9cTyExpr(head(xs)), acc));
  }
}

/**
 * True for a container type value a parameterized impl may be attached to: a `list`, `pair`, `vec` or
 * `pvec` whose component types are themselves modelled.
 */
// local
/** @param {unknown} cty @param {ReadonlyMap<string, boolean>} mts @returns {boolean} */
function xalT9cContainerTyP(cty, mts) {
  return (
    pairp(cty)
      ? (
        al_truthy(xalProperListP(cty))
          ? (
            stringp(head(cty))
              ? (
                al_truthy((() => {
                  const h = head(cty);
                  return (al_equal(h, "list") || (al_equal(h, "pair") || al_equal(h, "pvec")));
                })())
                  ? xalT9cContainerArgsOkP(tail(cty), mts)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Component check of `xal-t9c-container-ty-p`. */
// local
/** @param {unknown} xs @param {ReadonlyMap<string, boolean>} mts @returns {boolean} */
function xalT9cContainerArgsOkP(xs, mts) {
  if ((!pairp(xs))) {
    return true;
  } else if ((al_truthy(xalT9cConcreteTyP(head(xs), mts)) || al_truthy(xalT9cContainerTyP(head(xs), mts)))) {
    return xalT9cContainerArgsOkP(tail(xs), mts);
  } else {
    return null;
  }
}

/** Nesting depth of a type value, the measure the parameterized-impl recursion cap of 16 bounds. */
// local
/** @param {unknown} cty @returns {bigint} */
function xalT9cTyDepth(cty) {
  if ((!(pairp(cty) && al_truthy(xalProperListP(cty))))) {
    return 0n;
  } else {
    return al_wrap((1n + xalT9cTyDepthList(tail(cty), 0n)));
  }
}

/** Deepest component of a container type value. */
// local
/** @param {unknown} xs @param {bigint} best @returns {bigint} */
function xalT9cTyDepthList(xs, best) {
  if ((!pairp(xs))) {
    return best;
  } else {
    return xalT9cTyDepthList(tail(xs), (() => {
      const d = xalT9cTyDepth(head(xs));
      if ((d > best)) {
        return d;
      } else {
        return best;
      }
    })());
  }
}

/**
 * Parses one parameterized `(impl ((a Ord) ...) (Trait <pattern>) member ...)` block into the record
 * (vec trait-low constraints pattern members what), failing closed on every malformed shape.
 */
// local
/** @param {unknown} f @param {ReadonlyMap<string, unknown>} traits @returns {XalRespair} */
function xalT9cParseParamImpl(f, traits) {
  const cs = head(tail(f));
  const hdr = nth(2n, f);
  if ((!(al_truthy(xalProperListP(f)) && (xalProperListLen(f) >= 3n)))) {
    return cons(null, "Trait error: malformed parameterized impl block");
  } else if ((!(pairp(cs) && al_truthy(xalProperListP(cs))))) {
    return cons(null, "Trait error: malformed constraint list of a parameterized impl");
  } else if ((!(pairp(hdr) &&
    al_truthy(xalProperListP(hdr)) &&
    (xalProperListLen(hdr) === 2n) &&
    symbolp(head(hdr)) &&
    (!(head(hdr) === null))))) {
    return cons(null, "Trait error: malformed parameterized impl header, expected (TraitName Pattern)");
  } else {
    const tlow = stringDowncase(al_str(head(hdr)));
    if ((!traits.has(tlow))) {
      return cons(null, ("Trait error: impl of undeclared trait " + tlow));
    } else {
      return xalLetOk(
        (bs(xalT9cParseImplCstrs(cs, head(hdr), traits, new Map(), null)))(),
        cons(
          true,
          [
            tlow,
            bs,
            nth(1n, hdr),
            tail(tail(tail(f))),
            ("impl (" + tlow + " " + formatSexp(nth(1n, hdr)) + ")")
          ]
        )
      );
    }
  }
}

/**
 * Validates a parameterized impl's `((a Ord) (b Ord))` constraint list, closing each variable's bounds
 * under the supertrait relation and rejecting undeclared traits and duplicate variables.
 */
// local
/** @param {unknown} cs @param {unknown} tname @param {ReadonlyMap<string, unknown>} traits @param {ReadonlyMap<string, boolean>} seen @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cParseImplCstrs(cs, tname, traits, seen, acc) {
  if ((cs === null)) {
    return cons(true, reverse(acc));
  } else if ((!(pairp(cs) &&
    pairp(head(cs)) &&
    al_truthy(xalProperListP(head(cs))) &&
    (xalProperListLen(head(cs)) >= 2n) &&
    al_truthy(xalTparamSymValidP(head(head(cs))))))) {
    return cons(
      null,
      ("Trait error: every constraint of impl " + al_str(tname) + " must be a (tyvar Trait ...) pair")
    );
  } else if (seen.has(stringDowncase(al_str(head(head(cs)))))) {
    return cons(
      null,
      ("Trait error: duplicate type variable " + al_str(head(head(cs))) + " in impl " + al_str(tname))
    );
  } else {
    const tv = head(head(cs));
    return xalLetOk(
      (bs0(xalT9cParseBounds(tail(head(cs)), tname, tv, traits, new Map(), null)))(bs(xalT9cCloseBounds(bs0, traits))),
      xalT9cParseImplCstrs(tail(cs), tname, traits, mapPut(seen, stringDowncase(al_str(tv)), true), cons(cons(stringDowncase(al_str(tv)), bs), acc))
    );
  }
}

/**
 * Matches a parameterized impl's type pattern against a concrete type value, binding each constraint type
 * variable; returns (cons t solution) or (cons nil nil) when the pattern does not apply.
 */
// local
/** @param {unknown} pat @param {unknown} cty @param {ReadonlyMap<string, unknown>} tvs @param {ReadonlyMap<string, unknown>} sol @returns {[boolean, unknown]} */
function xalT9cMatchPat(pat, cty, tvs, sol) {
  if ((symbolp(pat) && (!(pat === null)) && tvs.has(stringDowncase(al_str(pat))))) {
    const k = stringDowncase(al_str(pat));
    if ((!sol.has(k))) {
      return cons(true, mapPut(sol, k, cty));
    } else if (al_equal(xalT9cTyKey((sol.get(k) ?? null)), xalT9cTyKey(cty))) {
      return cons(true, sol);
    } else {
      return cons(null, null);
    }
  } else if ((symbolp(pat) && (!(pat === null)))) {
    if ((stringp(cty) && al_equal(stringDowncase(al_str(pat)), cty))) {
      return cons(true, sol);
    } else {
      return cons(null, null);
    }
  } else if ((pairp(pat) &&
    al_truthy(xalProperListP(pat)) &&
    symbolp(head(pat)) &&
    pairp(cty) &&
    al_truthy(xalProperListP(cty)) &&
    stringp(head(cty)) &&
    al_equal(stringDowncase(al_str(head(pat))), head(cty)) &&
    (xalProperListLen(tail(pat)) === xalProperListLen(tail(cty))))) {
    return xalT9cMatchPatList(tail(pat), tail(cty), tvs, sol);
  } else {
    return cons(null, null);
  }
}

/** Matches the arguments of a container pattern componentwise. */
// local
/** @param {unknown} ps @param {unknown} cs @param {ReadonlyMap<string, unknown>} tvs @param {ReadonlyMap<string, unknown>} sol @returns {[boolean, unknown]} */
function xalT9cMatchPatList(ps, cs, tvs, sol) {
  if (((!pairp(ps)) && (!pairp(cs)))) {
    return cons(true, sol);
  } else if (((!pairp(ps)) || (!pairp(cs)))) {
    return cons(null, null);
  } else {
    const r = xalT9cMatchPat(head(ps), head(cs), tvs, sol);
    if ((head(r) === null)) {
      return cons(null, null);
    } else {
      return xalT9cMatchPatList(tail(ps), tail(cs), tvs, tail(r));
    }
  }
}

/** The type-variable set of a parameterized impl's constraint list. */
// local
/** @param {readonly unknown[]} bs @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalT9cPimplTvs(bs, acc) {
  if ((bs === null)) {
    return acc;
  } else {
    return xalT9cPimplTvs(tail(bs), mapPut(acc, head(head(bs)), tail(head(bs))));
  }
}

/** True for an `(impl ((a Ord)) (Trait pattern) ...)` block, whose first argument is a constraint list. */
// local
/** @param {unknown} f @returns {boolean} */
function xalT9cParamImplP(f) {
  return (
    al_eq(xalT9cKind(f), sym("impl"))
      ? (
        al_truthy(xalProperListP(f))
          ? (pairp(tail(f)) && (pairp(head(tail(f))) && pairp(head(head(tail(f))))))
          : null
      )
      : null
  );
}

/** Collects and validates every parameterized impl of the program. */
// local
/** @param {unknown} forms @param {ReadonlyMap<string, unknown>} traits @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cCollectParamImpls(forms, traits, acc) {
  if ((!pairp(forms))) {
    return cons(true, reverse(acc));
  } else if (al_truthy(xalT9cParamImplP(head(forms)))) {
    return xalLetOk(
      (pr(xalT9cParseParamImpl(head(forms), traits)))(),
      xalT9cCollectParamImpls(tail(forms), traits, cons(pr, acc))
    );
  } else {
    return xalT9cCollectParamImpls(tail(forms), traits, acc);
  }
}

/** Structural membership of a type value in a demand list, compared by canonical key. */
// local
/** @param {unknown} cty @param {readonly unknown[]} xs @returns {boolean} */
function xalT9cTyMemP(cty, xs) {
  if ((xs === null)) {
    return null;
  } else if (al_equal(xalT9cTyKey(head(xs)), xalT9cTyKey(cty))) {
    return true;
  } else {
    return xalT9cTyMemP(cty, tail(xs));
  }
}

/**
 * Adds one type value and every sub-component of it to the demand set a parameterized impl is
 * monomorphized against: a program that reads an element back out of `(list (list i64))` demands the
 * inner `(list i64)` too.
 */
// local
/** @param {unknown} cty @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cAddDemand(cty, acc) {
  if ((cty === null)) {
    return acc;
  } else {
    const acc1 = (al_truthy(xalT9cTyMemP(cty, acc)) ? acc : cons(cty, acc));
    if ((pairp(cty) && al_truthy(xalProperListP(cty)))) {
      return xalT9cAddDemandList(tail(cty), acc1);
    } else {
      return acc1;
    }
  }
}

/** Adds every component of a container type value to the demand set. */
// local
/** @param {unknown} xs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cAddDemandList(xs, acc) {
  if ((!pairp(xs))) {
    return acc;
  } else {
    return xalT9cAddDemandList(tail(xs), xalT9cAddDemand(head(xs), acc));
  }
}

/** Walks the elements of a form for `xal-t9c-demand-walk`. */
// local
/** @param {unknown} xs @param {ReadonlyMap<string, boolean>} mts @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cDemandWalkList(xs, mts, acc) {
  if ((!pairp(xs))) {
    return acc;
  } else {
    return xalT9cDemandWalkList(tail(xs), mts, xalT9cDemandWalk(head(xs), mts, acc));
  }
}

/** Walks a form collecting every sub-expression that reads as a modelled container type. */
// local
/** @param {unknown} e @param {ReadonlyMap<string, boolean>} mts @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cDemandWalk(e, mts, acc) {
  if ((!(pairp(e) && al_truthy(xalProperListP(e))))) {
    return acc;
  } else {
    const cty = xalT9cTyOf(e, new Map(), mts);
    if (al_truthy(xalT9cContainerTyP(cty, mts))) {
      return xalT9cAddDemand(cty, acc);
    } else {
      return xalT9cDemandWalkList(e, mts, acc);
    }
  }
}

/**
 * The demand set of the whole program: every modelled container type its forms mention, which is what
 * drives on-demand monomorphization of the parameterized impls.
 */
// local
/** @param {unknown} forms @param {ReadonlyMap<string, boolean>} mts @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cDemandTypes(forms, mts, acc) {
  if ((!pairp(forms))) {
    return reverse(acc);
  } else {
    return xalT9cDemandTypes(tail(forms), mts, xalT9cDemandWalk(head(forms), mts, acc));
  }
}

/** Substitution mapping each solved impl type variable to the concrete type EXPRESSION it stands for. */
// local
/** @param {readonly string[]} keys @param {ReadonlyMap<string, unknown>} sol @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalT9cPimplSub(keys, sol, acc) {
  if ((keys === null)) {
    return acc;
  } else {
    return xalT9cPimplSub(tail(keys), sol, mapPut(acc, head(keys), xalT9cTyExpr((sol.get(head(keys)) ?? null))));
  }
}

/** Component check of `xal-t9c-check-elem-impls` over one type variable's trait bounds. */
// local
/** @param {readonly string[]} trList @param {string} ty @param {ReadonlyMap<string, boolean>} impls @param {string} what @returns {XalRespair} */
function xalT9cCheckElemBounds(trList, ty, impls, what) {
  if ((trList === null)) {
    return cons(true, null);
  } else if (impls.has((head(trList) + "/" + ty))) {
    return xalT9cCheckElemBounds(tail(trList), ty, impls, what);
  } else {
    return cons(null, ("Trait error: " + what + " needs an impl of trait " + head(trList) + " for " + ty));
  }
}

/**
 * True when every element impl a parameterized instance needs already exists. A container whose elements do
 * not implement the bounds is not an instance of the impl at all, so it is skipped rather than generated.
 */
// local
/** @param {readonly unknown[]} bs @param {ReadonlyMap<string, unknown>} sol @param {ReadonlyMap<string, boolean>} impls @returns {[boolean, unknown]} */
function xalT9cElemImplsOkP(bs, sol, impls) {
  if ((bs === null)) {
    return cons(true, null);
  } else {
    const tv = head(head(bs));
    const ty = xalT9cTyKey((sol.get(tv) ?? null));
    if ((head(xalT9cCheckElemBounds(tail(head(bs)), ty, impls, "")) === null)) {
      return cons(null, null);
    } else {
      return xalT9cElemImplsOkP(tail(bs), sol, impls);
    }
  }
}

/**
 * Instantiates one parameterized impl at one demanded concrete type, producing an ordinary concrete
 * `(impl (Trait <type>) member ...)` form the normal lowering then verifies with full kernel certificates.
 */
// local
/** @param {readonly unknown[]} p @param {unknown} cty @param {ReadonlyMap<string, unknown>} sol @returns {XalRespair} */
function xalT9cInstParamImpl(p, cty, sol) {
  const tvs = xalT9cPimplTvs(al_at(p, 1n), new Map());
  const sub = xalT9cPimplSub(mapKeys(tvs), sol, new Map());
  const tvset = xalT9cTvsetOfKeys(mapKeys(tvs), new Map());
  return xalLetOk(
    (members(xalT9cInstMembers(al_at(p, 3n), sub, tvset, null)))(),
    cons(true, cons(sym("impl"), cons([stringToSymbol(al_at(p, 0n)), xalT9cTyExpr(cty)], members)))
  );
}

/** Marks every impl type variable so one used in a value position fails closed during instantiation. */
// local
/** @param {readonly string[]} ks @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalT9cTvsetOfKeys(ks, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    return xalT9cTvsetOfKeys(tail(ks), mapPut(acc, head(ks), true));
  }
}

/**
 * Capture-avoiding instantiation of one parameterized impl member: the impl type variables are replaced
 * inside TYPE annotations only, never in value binders or value references.
 */
// local
/** @param {unknown} d @param {ReadonlyMap<string, unknown>} sub @param {ReadonlyMap<string, unknown>} tvset @returns {XalRespair} */
function xalT9cInstMember(d, sub, tvset) {
  if ((!(pairp(d) &&
    al_truthy(xalProperListP(d)) &&
    (xalProperListLen(d) >= 5n) &&
    al_eq(nth(3n, d), sym("->"))))) {
    return cons(null, "Trait error: malformed member def in a parameterized impl");
  } else {
    const nps = xalT9cSubstBinders(nth(2n, d), sub, null);
    const nret = xalT9cSubst(nth(4n, d), sub);
    return xalLetOk(
      (tail(xalT9cInstList(tail(tail(tail(tail(tail(d))))), sub, tvset, null)))(),
      cons(true, cons(head(d), cons(head(tail(d)), cons(nps, cons(sym("->"), cons(nret, tail))))))
    );
  }
}

/** Instantiates every member of a parameterized impl in source order. */
// local
/** @param {unknown} ms @param {ReadonlyMap<string, unknown>} sub @param {ReadonlyMap<string, unknown>} tvset @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cInstMembers(ms, sub, tvset, acc) {
  if ((!pairp(ms))) {
    return cons(true, reverse(acc));
  } else {
    return xalLetOk(
      (mr(xalT9cInstMember(head(ms), sub, tvset)))(),
      xalT9cInstMembers(tail(ms), sub, tvset, cons(mr, acc))
    );
  }
}

/**
 * Structural unifiability of two impl type patterns: a constraint type variable on either side unifies
 * with anything, so `(list a)` and `(list b)` overlap and `(list a)` and `(pair a b)` do not.
 */
// local
/** @param {unknown} a @param {unknown} b @param {ReadonlyMap<string, unknown>} atvs @param {ReadonlyMap<string, unknown>} btvs @returns {boolean} */
function xalT9cPatsUnifyP(a, b, atvs, btvs) {
  if ((symbolp(a) && (!(a === null)) && atvs.has(stringDowncase(al_str(a))))) {
    return true;
  } else if ((symbolp(b) && (!(b === null)) && btvs.has(stringDowncase(al_str(b))))) {
    return true;
  } else if ((symbolp(a) && symbolp(b))) {
    return al_equal(stringDowncase(al_str(a)), stringDowncase(al_str(b)));
  } else if ((pairp(a) &&
    al_truthy(xalProperListP(a)) &&
    pairp(b) &&
    al_truthy(xalProperListP(b)) &&
    (xalProperListLen(a) === xalProperListLen(b)))) {
    return xalT9cPatsUnifyListP(a, b, atvs, btvs);
  } else {
    return null;
  }
}

/** Componentwise unifiability of two impl type patterns. */
// local
/** @param {unknown} as @param {unknown} bs @param {ReadonlyMap<string, unknown>} atvs @param {ReadonlyMap<string, unknown>} btvs @returns {boolean} */
function xalT9cPatsUnifyListP(as, bs, atvs, btvs) {
  if (((!pairp(as)) && (!pairp(bs)))) {
    return true;
  } else if (((!pairp(as)) || (!pairp(bs)))) {
    return null;
  } else if ((!(al_truthy(xalT9cPatsUnifyP(head(as), head(bs), atvs, btvs))))) {
    return null;
  } else {
    return xalT9cPatsUnifyListP(tail(as), tail(bs), atvs, btvs);
  }
}

/** True when some parameterized impl of trait `tlow` has a pattern that unifies with `pat`. */
// local
/** @param {readonly unknown[]} ps @param {string} tlow @param {unknown} pat @param {ReadonlyMap<string, unknown>} tvs @returns {boolean} */
function xalT9cPimplCoversP(ps, tlow, pat, tvs) {
  if ((ps === null)) {
    return null;
  } else if ((al_equal(al_at(head(ps), 0n), tlow) &&
    al_truthy(xalT9cPatsUnifyP(pat, al_at(head(ps), 2n), tvs, xalT9cPimplTvs(al_at(head(ps), 1n), new Map()))))) {
    return true;
  } else {
    return xalT9cPimplCoversP(tail(ps), tlow, pat, tvs);
  }
}

/**
 * Every supertrait of a parameterized impl's trait needs a parameterized impl of its own that covers the
 * same shape, or the generated instance would call a supertrait method with no impl behind it.
 */
// local
/** @param {readonly string[]} sups @param {readonly unknown[]} ps @param {readonly unknown[]} p @param {ReadonlyMap<string, unknown>} tvs @returns {XalRespair} */
function xalT9cCheckPimplSupers(sups, ps, p, tvs) {
  if ((sups === null)) {
    return cons(true, null);
  } else if (al_truthy(xalT9cPimplCoversP(ps, head(sups), al_at(p, 2n), tvs))) {
    return xalT9cCheckPimplSupers(tail(sups), ps, p, tvs);
  } else {
    return cons(
      null,
      ("Trait error: " + al_at(p, 4n) + " needs a parameterized impl of its supertrait " + head(sups) + " for the same type")
    );
  }
}

/** Rejects two parameterized impls of one trait whose patterns can both match a single concrete type. */
// local
/** @param {readonly unknown[]} rest @param {readonly unknown[]} p @param {ReadonlyMap<string, unknown>} tvs @returns {XalRespair} */
function xalT9cCheckPimplOverlap(rest, p, tvs) {
  if ((rest === null)) {
    return cons(true, null);
  } else if ((al_equal(al_at(head(rest), 0n), al_at(p, 0n)) &&
    al_truthy(xalT9cPatsUnifyP(al_at(p, 2n), al_at(head(rest), 2n), tvs, xalT9cPimplTvs(al_at(head(rest), 1n), new Map()))))) {
    return cons(
      null,
      ("Trait error: overlapping impls: " + al_at(p, 4n) + " and " + al_at(head(rest), 4n) + " both match one concrete type")
    );
  } else {
    return xalT9cCheckPimplOverlap(tail(rest), p, tvs);
  }
}

/** Rejects a parameterized impl that also matches a concrete impl of the same trait already in the program. */
// local
/** @param {readonly unknown[]} cs @param {readonly unknown[]} p @param {ReadonlyMap<string, unknown>} tvs @returns {XalRespair} */
function xalT9cCheckPimplConcrete(cs, p, tvs) {
  if ((cs === null)) {
    return cons(true, null);
  } else if ((al_equal(head(head(cs)), al_at(p, 0n)) &&
    al_truthy(head(xalT9cMatchPat(al_at(p, 2n), tail(head(cs)), tvs, new Map()))))) {
    return cons(
      null,
      ("Trait error: overlapping impls: " + al_at(p, 4n) + " also matches the concrete impl of " + al_at(p, 0n) + " for " + xalT9cTyKey(tail(head(cs))))
    );
  } else {
    return xalT9cCheckPimplConcrete(tail(cs), p, tvs);
  }
}

/**
 * Validates one parameterized impl on its DEFINITION, whether or not the program ever demands an instance:
 * its members are checked against the trait signature at the pattern type (shape, purity, duplicates,
 * unknown and missing methods), its supertraits must be covered, and it may not overlap another impl.
 */
// local
/** @param {readonly unknown[]} p @param {readonly unknown[]} rest @param {readonly unknown[]} all @param {readonly unknown[]} cs @param {ReadonlyMap<string, unknown>} traits @returns {XalRespair} */
function xalT9cValidatePimpl(p, rest, all, cs, traits) {
  const tlow = al_at(p, 0n);
  const tvs = xalT9cPimplTvs(al_at(p, 1n), new Map());
  const trec = (traits.get(tlow) ?? null);
  const pkey = xalT9cTyKeyPat(al_at(p, 2n));
  return xalLetOk(
    (_o(xalT9cCheckPimplOverlap(rest, p, tvs)))(
      _c(xalT9cCheckPimplConcrete(cs, p, tvs)),
      sups(xalT9cSupersOf(tlow, traits)),
      _s(xalT9cCheckPimplSupers(sups, all, p, tvs)),
      lr(xalT9cLowerMembers(al_at(p, 3n), trec, tlow, pkey, al_at(p, 2n), al_at(p, 4n), new Map(), null))
    ),
    xalLetOk(
      (_d(xalT9cAddDefaults(al_at(trec, 2n), trec, tlow, pkey, al_at(p, 2n), al_at(p, 4n), tail(lr), null)))(),
      cons(true, null)
    )
  );
}

/** Canonical rendering of an impl type PATTERN, used only in messages and as a placeholder impl key. */
// local
/** @param {unknown} pat @returns {string} */
function xalT9cTyKeyPat(pat) {
  if ((symbolp(pat) && (!(pat === null)))) {
    return stringDowncase(al_str(pat));
  } else if ((pairp(pat) && al_truthy(xalProperListP(pat)))) {
    return ("(" + xalJoin(xalT9cTyKeyPatList(pat, null), " ") + ")");
  } else {
    return "";
  }
}

/** Renders every component of an impl type pattern. */
// local
/** @param {unknown} xs @param {readonly string[]} acc @returns {readonly string[]} */
function xalT9cTyKeyPatList(xs, acc) {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xalT9cTyKeyPatList(tail(xs), cons(xalT9cTyKeyPat(head(xs)), acc));
  }
}

/** Validates every parameterized impl of the program in source order. */
// local
/** @param {readonly unknown[]} ps @param {readonly unknown[]} all @param {readonly unknown[]} cs @param {ReadonlyMap<string, unknown>} traits @returns {XalRespair} */
function xalT9cValidatePimpls(ps, all, cs, traits) {
  if ((ps === null)) {
    return cons(true, null);
  } else {
    return xalLetOk(
      (_r(xalT9cValidatePimpl(head(ps), tail(ps), all, cs, traits)))(),
      xalT9cValidatePimpls(tail(ps), all, cs, traits)
    );
  }
}

/**
 * The `(trait . type-value)` pairs of the program's concrete impls at CONTAINER types, which a
 * parameterized impl may not overlap.
 */
// local
/** @param {unknown} forms @param {ReadonlyMap<string, boolean>} mts @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cConcreteCtys(forms, mts, acc) {
  if ((!pairp(forms))) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if (((!(al_eq(xalT9cKind(f), sym("impl")))) || al_truthy(xalT9cParamImplP(f)))) {
      return xalT9cConcreteCtys(tail(forms), mts, acc);
    } else {
      const hdr = ((al_truthy(xalProperListP(f)) && pairp(tail(f))) ? head(tail(f)) : null);
      return xalT9cConcreteCtys(tail(forms), mts, (
        (pairp(hdr) &&
          al_truthy(xalProperListP(hdr)) &&
          (xalProperListLen(hdr) === 2n) &&
          symbolp(head(hdr)) &&
          (!(head(hdr) === null)) &&
          pairp(nth(1n, hdr)))
          ? cons(cons(stringDowncase(al_str(head(hdr))), xalT9cTyOf(nth(1n, hdr), new Map(), mts)), acc)
          : acc
      ));
    }
  }
}

/**
 * Tries every parameterized impl against one demanded type: a match that is not implemented yet becomes a
 * monomorphized instance, while a match on a type that already has an impl of that trait is an overlap.
 */
// local
/** @param {readonly unknown[]} ps @param {unknown} cty @param {ReadonlyMap<string, boolean>} impls @param {ReadonlyMap<string, boolean>} mts @param {readonly unknown[]} news @returns {XalRespair} */
function xalT9cGenForTy(ps, cty, impls, mts, news) {
  if ((ps === null)) {
    return cons(true, cons(news, impls));
  } else {
    const p = head(ps);
    const tvs = xalT9cPimplTvs(al_at(p, 1n), new Map());
    const m = xalT9cMatchPat(al_at(p, 2n), cty, tvs, new Map());
    if ((head(m) === null)) {
      return xalT9cGenForTy(tail(ps), cty, impls, mts, news);
    } else {
      const key = (al_at(p, 0n) + "/" + xalT9cTyKey(cty));
      const what = ("impl (" + al_at(p, 0n) + " " + xalT9cTyKey(cty) + ")");
      if (impls.has(key)) {
        return cons(null, ("Trait error: overlapping impls: " + what + " is already implemented by another impl"));
      } else if ((xalT9cTyDepth(cty) > 16n)) {
        return cons(null, ("Trait error: " + what + " exceeds the parameterized impl recursion depth cap of 16"));
      } else if ((!(al_truthy(xalT9cContainerTyP(cty, mts))))) {
        return cons(null, ("Trait error: unmodeled trait type " + xalT9cTyKey(cty)));
      } else if ((!(al_truthy(head(xalT9cElemImplsOkP(al_at(p, 1n), tail(m), impls)))))) {
        return xalT9cGenForTy(tail(ps), cty, impls, mts, news);
      } else {
        return xalLetOk(
          (inst(xalT9cInstParamImpl(p, cty, tail(m))))(),
          xalT9cGenForTy(tail(ps), cty, mapPut(impls, key, true), mts, cons(inst, news))
        );
      }
    }
  }
}

/**
 * Monomorphizes the program's parameterized impls against its demanded types, shallowest type first so an
 * element instance always exists before the container instance that needs it, under a 64-instance budget.
 */
// local
/** @param {readonly unknown[]} work @param {readonly unknown[]} ps @param {ReadonlyMap<string, boolean>} impls @param {ReadonlyMap<string, boolean>} mts @param {bigint} n @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cGenParamImpls(work, ps, impls, mts, n, acc) {
  if ((work === null)) {
    return cons(true, reverse(acc));
  } else if ((n > 64n)) {
    return cons(null, "Trait error: too many monomorphized parameterized impl instances (cap 64)");
  } else {
    return xalLetOk(
      (r(xalT9cGenForTy(ps, head(work), impls, mts, null)))(),
      xalT9cGenParamImpls(tail(work), ps, tail(r), mts, al_wrap((n + xalProperListLen(head(r)))), xalRevAppend(head(r), acc))
    );
  }
}

/**
 * Orders a demand set shallowest type first, the order parameterized monomorphization needs, and fails
 * closed when a demanded type nests deeper than the recursion cap of 16.
 */
// local
/** @param {readonly unknown[]} xs @param {bigint} d @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cSortDemands(xs, d, acc) {
  const deep = xalT9cTooDeep(xs);
  if ((!(deep === null))) {
    return cons(
      null,
      ("Trait error: type " + deep + " exceeds the parameterized impl recursion depth cap of 16")
    );
  } else {
    return cons(true, xalT9cSortLoop(xs, 0n, null));
  }
}

/** Reports the first demanded type nested deeper than the cap of 16. */
// local
/** @param {readonly unknown[]} xs @returns {(string | null)} */
function xalT9cTooDeep(xs) {
  if ((xs === null)) {
    return null;
  } else if ((xalT9cTyDepth(head(xs)) > 16n)) {
    return xalT9cTyKey(head(xs));
  } else {
    return xalT9cTooDeep(tail(xs));
  }
}

/** Bucket pass of `xal-t9c-sort-demands`, collecting one nesting depth at a time. */
// local
/** @param {readonly unknown[]} xs @param {bigint} d @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cSortLoop(xs, d, acc) {
  if ((d > 16n)) {
    return reverse(acc);
  } else {
    return xalT9cSortLoop(xs, al_wrap((d + 1n)), xalT9cTakeDepth(xs, d, acc));
  }
}

/** Collects every demanded type of exactly one nesting depth. */
// local
/** @param {readonly unknown[]} xs @param {bigint} d @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cTakeDepth(xs, d, acc) {
  if ((xs === null)) {
    return acc;
  } else if ((xalT9cTyDepth(head(xs)) === d)) {
    return xalT9cTakeDepth(tail(xs), d, cons(head(xs), acc));
  } else {
    return xalT9cTakeDepth(tail(xs), d, acc);
  }
}

/** The `(trait . type-key)` pairs of the generated concrete instances, for the supertrait obligation check. */
// local
/** @param {readonly unknown[]} forms @param {ReadonlyMap<string, boolean>} mts @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cInstPairs(forms, mts, acc) {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const hdr = head(tail(head(forms)));
    return xalT9cInstPairs(tail(forms), mts, cons(
      cons(stringDowncase(al_str(head(hdr))), xalT9cTyKey(xalT9cTyOf(nth(1n, hdr), new Map(), mts))),
      acc
    ));
  }
}

/**
 * Seeds the impl table with every plain `(impl (Trait Ty) ...)` key, so overlap and element-impl checks see
 * the impls the program writes by hand.
 */
// local
/** @param {readonly unknown[]} pairs @param {ReadonlyMap<string, boolean>} acc @returns {ReadonlyMap<string, boolean>} */
function xalT9cSeedImpls(pairs, acc) {
  if ((pairs === null)) {
    return acc;
  } else {
    return xalT9cSeedImpls(tail(pairs), mapPut(acc, (head(head(pairs)) + "/" + tail(head(pairs))), true));
  }
}

/**
 * Solves a constrained generic's type variables by matching declared parameter types against argument types,
 * accepting caller type variables in `caller-tvs` when pre-checking a generic body.
 */
// local
/** @param {unknown} ps @param {readonly unknown[]} tys @param {ReadonlyMap<string, unknown>} tvset @param {ReadonlyMap<string, unknown>} callerTvs @param {ReadonlyMap<string, boolean>} mts @param {ReadonlyMap<string, string>} sol @returns {XalRespair} */
function xalT9cSolve(ps, tys, tvset, callerTvs, mts, sol) {
  if (((!pairp(ps)) || (tys === null))) {
    return cons(true, sol);
  } else {
    const p = head(ps);
    const pty = (
      (pairp(p) &&
        al_truthy(xalProperListP(p)) &&
        al_truthy((() => {
          const n = xalProperListLen(p);
          return (al_bool((n === 2n)) || al_bool((n === 3n)));
        })()))
        ? nth(1n, p)
        : null
    );
    const low = ((symbolp(pty) && (!(pty === null))) ? stringDowncase(al_str(pty)) : "");
    if (tvset.has(low)) {
      const aty = head(tys);
      if ((!(stringp(aty) && (al_truthy(xalT9cConcreteTyP(aty, mts)) || callerTvs.has(aty))))) {
        return cons(
          null,
          ("Trait error: cannot infer a concrete type for type variable " + low + " at a constrained generic call")
        );
      } else if ((sol.has(low) && (!(al_equal((sol.get(low) ?? null), aty))))) {
        return cons(
          null,
          ("Trait error: inconsistent bindings for type variable " + low + " at a constrained generic call")
        );
      } else {
        return xalT9cSolve(tail(ps), tail(tys), tvset, callerTvs, mts, mapPut(sol, low, aty));
      }
    } else {
      if (((head(tys) === null) && al_truthy(xalT9cTyMentionsTvP(pty, tvset)))) {
        return cons(null, "Trait error: cannot infer the type of an argument at a constrained generic call");
      } else {
        return xalLetOk(
          (nsol(xalT9cUnifyTy(pty, head(tys), tvset, sol)))(),
          xalT9cSolve(tail(ps), tail(tys), tvset, callerTvs, mts, nsol)
        );
      }
    }
  }
}

/** True when a declared parameter type mentions one of the callee type variables in `tvset`. */
// local
/** @param {unknown} ty @param {ReadonlyMap<string, unknown>} tvset @returns {boolean} */
function xalT9cTyMentionsTvP(ty, tvset) {
  if ((symbolp(ty) && (!(ty === null)))) {
    return al_bool(tvset.has(stringDowncase(al_str(ty))));
  } else if (pairp(ty)) {
    return al_or(xalT9cTyMentionsTvP(head(ty), tvset), () => xalT9cTyMentionsTvP(tail(ty), tvset));
  } else {
    return null;
  }
}

/**
 * Binds a callee type variable by matching one declared parameter type against one inferred argument type.
 * An unknown argument type binds nothing, while a known one must match the declared shape wherever the declared type
 * mentions a variable: a second argument that disagrees with a binding already made, a compound argument type (a
 * list read at an element position, say) at a bare variable, and a known argument no structural rule below matches
 * (another container, a bare value at `(map K a)`, an unmodelled head such as `tuple`) all fail the call closed
 * rather than leave the variable to another argument. A declared `list`/`vec`/`pair` also accepts the literal types
 * `("list-lit" T)`/`("vec-lit" T)`/`("pair-lit" A B)`, and an optional `(? T)` takes `(? T)`, a bare value of T (the
 * compiler binds T from it) or nil, exactly as the compiler's own unifier does.
 */
// local
/** @param {unknown} pty @param {unknown} aty @param {ReadonlyMap<string, unknown>} tvset @param {ReadonlyMap<string, string>} sol @returns {XalRespair} */
function xalT9cUnifyTy(pty, aty, tvset, sol) {
  if ((aty === null)) {
    return cons(true, sol);
  } else if ((symbolp(pty) && (!(pty === null)) && tvset.has(stringDowncase(al_str(pty))))) {
    const low = stringDowncase(al_str(pty));
    if ((!stringp(aty))) {
      return cons(
        null,
        ("Trait error: type variable " + low + " is bound to a compound type at a constrained generic call")
      );
    } else if ((sol.has(low) && (!(al_equal((sol.get(low) ?? null), aty))))) {
      return cons(
        null,
        ("Trait error: inconsistent bindings for type variable " + low + " at a constrained generic call")
      );
    } else if (sol.has(low)) {
      return cons(true, sol);
    } else {
      return cons(true, mapPut(sol, low, aty));
    }
  } else if (symbolp(pty)) {
    return cons(true, sol);
  } else if ((!(pairp(pty) && al_truthy(xalProperListP(pty)) && symbolp(head(pty)) && (!(head(pty) === null))))) {
    if (al_truthy(xalT9cTyMentionsTvP(pty, tvset))) {
      return cons(
        null,
        "Trait error: an argument does not have the declared shape of its type variables at a constrained generic call"
      );
    } else {
      return cons(true, sol);
    }
  } else {
    const h = stringDowncase(al_str(head(pty)));
    const n = xalProperListLen(pty);
    const ah = xalT9cCtyHead(aty);
    if (((n === 2n) && al_equal(h, "list") && (al_equal(ah, "list") || al_equal(ah, "list-lit")))) {
      return xalT9cUnifyTy(nth(1n, pty), nth(1n, aty), tvset, sol);
    } else if (((n === 2n) && al_equal(h, "pvec") && al_equal(ah, "pvec"))) {
      return xalT9cUnifyTy(nth(1n, pty), nth(1n, aty), tvset, sol);
    } else if ((((n === 2n) || ((n === 3n) && numberp(nth(2n, pty)))) &&
      al_equal(h, "vec") &&
      (al_equal(ah, "vec") || al_equal(ah, "vec-lit")))) {
      return xalT9cUnifyTy(nth(1n, pty), nth(1n, aty), tvset, sol);
    } else if (((n === 3n) && al_equal(h, "pair") && (al_equal(ah, "pair") || al_equal(ah, "pair-lit")))) {
      return xalLetOk(
        (s1(xalT9cUnifyTy(nth(1n, pty), nth(1n, aty), tvset, sol)))(),
        xalT9cUnifyTy(nth(2n, pty), nth(2n, aty), tvset, s1)
      );
    } else if (((n === 2n) && al_equal(h, "?") && al_equal(ah, "?"))) {
      return xalT9cUnifyTy(nth(1n, pty), nth(1n, aty), tvset, sol);
    } else if (((n === 2n) && al_equal(h, "?") && stringp(aty))) {
      return xalT9cUnifyTy(nth(1n, pty), aty, tvset, sol);
    } else if (((n === 2n) && al_equal(h, "?") && al_equal(ah, "list-lit") && (tail(aty) === null))) {
      return cons(true, sol);
    } else if (((n === 3n) && al_equal(h, "map") && al_equal(ah, "map"))) {
      return xalLetOk(
        (s1(xalT9cUnifyTy(nth(1n, pty), nth(1n, aty), tvset, sol)))(),
        xalT9cUnifyTy(nth(2n, pty), nth(2n, aty), tvset, s1)
      );
    } else if (al_truthy(xalT9cTyMentionsTvP(pty, tvset))) {
      return cons(
        null,
        ("Trait error: an argument does not have the declared " + h + " shape of its type variables at a constrained generic call")
      );
    } else {
      return cons(true, sol);
    }
  }
}

/** Checks every constrained type variable was solved to a type implementing all its traits, accumulating suffix chunks in O(N). */
// local
/** @param {readonly unknown[]} cs @param {ReadonlyMap<string, string>} sol @param {ReadonlyMap<string, boolean>} impls @returns {XalRespair} */
function xalT9cInstSuffixLoop(cs, sol, impls, acc) {
  if ((cs === null)) {
    return cons(true, bytesConcat(reverse(acc)));
  } else {
    const tv = stringDowncase(al_str(head(head(cs))));
    const trList = tail(head(cs));
    const ty = al_map_get_or(sol, tv, null);
    if ((ty === null)) {
      return cons(null, ("Trait error: unsolved type variable " + tv + " at a constrained generic call"));
    } else if ((!(al_truthy(xalT9cHasAllImplsP(trList, ty, impls))))) {
      return cons(null, ("Trait error: missing impl: " + ty + " does not implement trait " + head(trList)));
    } else {
      return xalT9cInstSuffixLoop(tail(cs), sol, impls, cons(xalT9cZenc(ty), cons("_", acc)));
    }
  }
}

/** Checks every constrained type variable was solved to a type implementing all its traits, building the name suffix. */
// local
/** @param {readonly unknown[]} cs @param {ReadonlyMap<string, string>} sol @param {ReadonlyMap<string, boolean>} impls @param {string} acc @returns {XalRespair} */
function xalT9cInstSuffix(cs, sol, impls, acc) {
  return xalLetOk((sfx(xalT9cInstSuffixLoop(cs, sol, impls, null)))(), cons(true, (acc + sfx)));
}

/**
 * Verifies that each callee constraint solved in `'check` mode is satisfied by either the caller's trait bounds
 * (for a caller type variable) or declared impls (for a concrete type).
 */
// local
/** @param {readonly unknown[]} cs @param {ReadonlyMap<string, string>} sol @param {ReadonlyMap<string, unknown>} callerTvs @param {ReadonlyMap<string, boolean>} impls @param {string} hn @returns {XalRespair} */
function xalT9cCheckSol(cs, sol, callerTvs, impls, hn) {
  if ((cs === null)) {
    return cons(true, true);
  } else {
    const tv = stringDowncase(al_str(head(head(cs))));
    const trList = tail(head(cs));
    const ty = al_map_get_or(sol, tv, null);
    if ((ty === null)) {
      return cons(null, ("Trait error: unsolved type variable " + tv + " calling " + hn));
    } else if (callerTvs.has(ty)) {
      if ((!(al_truthy(xalT9cBoundsSubsetP(trList, (callerTvs.get(ty) ?? null)))))) {
        return cons(
          null,
          ("Trait error: unconstrained call to generic " + hn + ": type variable " + ty + " does not satisfy all required trait bounds")
        );
      } else {
        return xalT9cCheckSol(tail(cs), sol, callerTvs, impls, hn);
      }
    } else if ((!(al_truthy(xalT9cHasAllImplsP(trList, ty, impls))))) {
      return cons(null, ("Trait error: missing impl: " + ty + " does not satisfy bounds of " + hn));
    } else {
      return xalT9cCheckSol(tail(cs), sol, callerTvs, impls, hn);
    }
  }
}

/** Validates a call to a constrained generic during pre-substitution checking of another constrained generic body. */
// local
/** @param {unknown} e @param {string} hn @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cCheckGenCall(e, hn, env, ctx) {
  const g = ((al_at(ctx, 3n)).get(hn) ?? null);
  const nargs = xalProperListLen(tail(e));
  const want = xalProperListLen(al_at(g, 4n));
  if ((!(nargs === want))) {
    return cons(
      null,
      ("Trait error: arity mismatch: constrained generic " + hn + " expects " + al_str(want) + " arguments but got " + al_str(nargs))
    );
  } else {
    return xalLetOk(
      (ar(xalT9cRwArgs(tail(e), env, ctx, null, null)))(),
      (() => {
        const tvset = xalT9cTvset(al_at(g, 2n), new Map());
        return xalLetOk(
          (sol(xalT9cSolve(al_at(g, 4n), al_at(ar, 1n), tvset, al_at(ctx, 5n), al_at(ctx, 7n), new Map())))(
            _ck(xalT9cCheckSol(al_at(g, 2n), sol, al_at(ctx, 5n), al_at(ctx, 2n), hn)),
            _nv(xalT9cCheckGenNonvar(al_at(g, 4n), al_at(ar, 1n), tvset, ctx, hn))
          ),
          (() => {
            const sig = al_at(g, 5n);
            const rawRt = ((pairp(sig) && al_eq(head(sig), sym("->")) && pairp(tail(sig))) ? head(tail(sig)) : null);
            const rtBase = (
              (pairp(rawRt) &&
                al_truthy(xalProperListP(rawRt)) &&
                (xalProperListLen(rawRt) === 2n) &&
                symbolp(head(rawRt)) &&
                pairp(head(tail(rawRt))))
                ? head(rawRt)
                : rawRt
            );
            const rt = ((symbolp(rtBase) && (!(rtBase === null)) && sol.has(stringDowncase(al_str(rtBase)))) ? (sol.get(stringDowncase(al_str(rtBase))) ?? null) : xalT9cTyOf(
              xalT9cSubst(rtBase, xalT9cSolSub(al_at(g, 2n), sol, new Map())),
              al_at(ctx, 5n),
              al_at(ctx, 7n)
            ));
            return cons(true, [cons(head(e), al_at(ar, 0n)), rt]);
          })()
        );
      })()
    );
  }
}

/** Substitution carrying each solved callee type variable to the concrete or caller type it was solved at. */
// local
/** @param {readonly unknown[]} cs @param {ReadonlyMap<string, string>} sol @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalT9cSolSub(cs, sol, acc) {
  if ((cs === null)) {
    return acc;
  } else {
    const tv = stringDowncase(al_str(head(head(cs))));
    return xalT9cSolSub(tail(cs), sol, (sol.has(tv) ? mapPut(acc, tv, stringToSymbol((sol.get(tv) ?? null))) : acc));
  }
}

/** Resolves a constrained generic call to its monomorphic instance after solving every type variable. */
// local
/** @param {unknown} e @param {string} hn @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cRwGenCall(e, hn, env, ctx) {
  const g = ((al_at(ctx, 3n)).get(hn) ?? null);
  const nargs = xalProperListLen(tail(e));
  const want = xalProperListLen(al_at(g, 4n));
  if ((!(nargs === want))) {
    return cons(
      null,
      ("Trait error: arity mismatch: constrained generic " + hn + " expects " + al_str(want) + " arguments but got " + al_str(nargs))
    );
  } else {
    return xalLetOk(
      (ar(xalT9cRwArgs(tail(e), env, ctx, null, null)))(),
      (() => {
        const tvset = xalT9cTvset(al_at(g, 2n), new Map());
        return xalLetOk(
          (sol(xalT9cSolve(al_at(g, 4n), al_at(ar, 1n), tvset, new Map(), al_at(ctx, 7n), new Map())))(),
          xalLetOk(
            (sfx(xalT9cInstSuffix(al_at(g, 2n), sol, al_at(ctx, 2n), "")))(),
            (() => {
              const nm = stringToSymbol((al_str(al_at(g, 1n)) + "__xat" + sfx));
              const rt = al_map_get_or(al_at(ctx, 4n), stringDowncase((al_str(al_at(g, 1n)) + "__xat" + sfx)), null);
              return cons(true, [cons(nm, al_at(ar, 0n)), rt]);
            })()
          )
        );
      })()
    );
  }
}

/**
 * Dispatches one symbol-headed form to its binder-aware rewriter, its trait or generic call resolver,
 * or the ordinary call path.
 */
// local
/** @param {unknown} e @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cRwForm(e, env, ctx) {
  const hn = xalT9cHead(e);
  if ((al_equal(hn, "quote") || al_equal(hn, "quasiquote") || al_equal(hn, "__xa_vec_lit"))) {
    return cons(true, [e, null]);
  } else if ((al_equal(hn, "let") || al_equal(hn, "par-let"))) {
    return xalT9cRwLet(e, env, ctx, null);
  } else if (al_equal(hn, "let*")) {
    return xalT9cRwLet(e, env, ctx, true);
  } else if (al_equal(hn, "lambda")) {
    return xalT9cRwLambda(e, env, ctx);
  } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
    return xalT9cRwBind(e, env, ctx);
  } else if (al_equal(hn, "match")) {
    return xalT9cRwMatch(e, env, ctx);
  } else if (al_equal(hn, "case")) {
    return xalT9cRwCase(e, env, ctx);
  } else if (al_equal(hn, "cond")) {
    return xalT9cRwCond(e, env, ctx);
  } else if ((al_at(ctx, 0n)).has(hn)) {
    return xalT9cRwTraitCall(e, hn, env, ctx);
  } else if (((al_at(ctx, 3n)).has(hn) && al_eq(al_at(ctx, 6n), sym("rw")))) {
    return xalT9cRwGenCall(e, hn, env, ctx);
  } else if (((al_at(ctx, 3n)).has(hn) && al_eq(al_at(ctx, 6n), sym("check")))) {
    return xalT9cCheckGenCall(e, hn, env, ctx);
  } else {
    return xalT9cRwPlain(e, hn, env, ctx);
  }
}

/**
 * True for an exact integer literal outside the signed 64-bit range: its only source type is the
 * arbitrary-precision `int`, never `i64`, so a trait call on it must dispatch to the `int` impl.
 */
// local
/** @param {unknown} v @returns {boolean} */
function xalT9cBigintLitP(v) {
  return (
    numberp(v)
      ? (
        al_truthy(xalIsIntStr(al_str(v)))
          ? (al_bool((v > xalI64MaxVal())) || al_bool((v < xalI64MinVal())))
          : null
      )
      : null
  );
}

/** Rewrites one expression, returning the rewritten form and its inferred static type (nil when unknown). */
// local
/** @param {unknown} e @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cRw(e, env, ctx) {
  if ((e === null)) {
    return cons(true, [e, ["list-lit"]]);
  } else if (al_eq(e, true)) {
    return cons(true, [e, "bool"]);
  } else if (numberp(e)) {
    return cons(
      true,
      [e, (al_truthy(xalT9cBigintLitP(e)) ? "int" : (al_truthy(xalIsIntStr(al_str(e))) ? "i64" : null))]
    );
  } else if (stringp(e)) {
    return cons(true, [e, "str"]);
  } else if (symbolp(e)) {
    return cons(true, [e, al_map_get_or(env, stringDowncase(al_str(e)), null)]);
  } else if ((!(pairp(e) && al_truthy(xalProperListP(e))))) {
    return cons(true, [e, null]);
  } else {
    return xalT9cRwForm(e, env, ctx);
  }
}

/** Records each top-level def's concrete return type so calls to it can be typed during call resolution. */
// local
/** @param {unknown} forms @param {ReadonlyMap<string, boolean>} mts @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalT9cDefret(forms, mts, acc) {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    const hn = xalT9cHead(f);
    if ((!(al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "defun-local")))) {
      return xalT9cDefret(tail(forms), mts, acc);
    } else {
      const hdr = (pairp(tail(f)) ? head(tail(f)) : null);
      const nm = ((symbolp(hdr) && (!(hdr === null))) ? hdr : ((pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null))) ? head(hdr) : null));
      const ret = (
        (al_truthy(xalProperListP(f)) &&
          (xalProperListLen(f) >= 5n) &&
          al_eq(nth(3n, f), sym("->")) &&
          symbolp(hdr))
          ? xalT9cTyOf(nth(4n, f), new Map(), mts)
          : null
      );
      if (((nm === null) || (ret === null))) {
        return xalT9cDefret(tail(forms), mts, acc);
      } else {
        return xalT9cDefret(tail(forms), mts, mapPut(acc, stringDowncase(al_str(nm)), ret));
      }
    }
  }
}

/** Rewrites contract and body forms of one def, binding `result` to `ret-ty` inside `ensures` clauses only. */
// local
/** @param {unknown} xs @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @param {unknown} retTy @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cRwDefBody(xs, env, ctx, retTy, acc) {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(xs))) {
    return cons(true, xalRevAppend(acc, xs));
  } else {
    const e = head(xs);
    const isEns = al_equal(xalT9cHead(e), "ensures");
    const eenv = (((!(retTy === null)) && al_truthy(isEns)) ? mapPut(env, "result", retTy) : env);
    const ectx = (al_truthy(isEns) ? xalT9cDropGuarded([sym("result")], ctx) : ctx);
    return xalLetOk(
      (r(xalT9cRw(e, eenv, ectx)))(),
      xalT9cRwDefBody(tail(xs), env, ctx, retTy, cons(al_at(r, 0n), acc))
    );
  }
}

/** Resolves trait/generic calls inside inline-refined `(name ty pred)` parameter predicates. */
// local
/** @param {unknown} ps @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cRwParams(ps, env, ctx, acc) {
  if ((!pairp(ps))) {
    return cons(true, xalRevAppend(acc, ps));
  } else {
    const p = head(ps);
    if ((pairp(p) && al_truthy(xalProperListP(p)) && (xalProperListLen(p) === 3n) && symbolp(head(p)))) {
      return xalLetOk(
        (r(xalT9cRw(nth(2n, p), env, ctx)))(),
        xalT9cRwParams(tail(ps), env, ctx, cons([head(p), nth(1n, p), al_at(r, 0n)], acc))
      );
    } else {
      return xalT9cRwParams(tail(ps), env, ctx, cons(p, acc));
    }
  }
}

/** Removes one name from the modelled-type set, used to mask a definition's own type parameters. */
// local
/** @param {unknown} names @param {ReadonlyMap<string, boolean>} mts @returns {ReadonlyMap<string, boolean>} */
function xalT9cMaskMts(names, mts) {
  if ((!pairp(names))) {
    return mts;
  } else if ((symbolp(head(names)) && (!(head(names) === null)) && (!(al_eq(head(names), true))))) {
    return xalT9cMaskMts(tail(names), mapDel(mts, stringDowncase(al_str(head(names)))));
  } else if ((pairp(head(names)) && symbolp(head(head(names))) && (!(head(head(names)) === null)))) {
    return xalT9cMaskMts(tail(names), mapDel(mts, stringDowncase(al_str(head(head(names))))));
  } else {
    return xalT9cMaskMts(tail(names), mts);
  }
}

/**
 * Context of one definition: its own header type parameters shadow the declared types of the same name, so
 * a type variable is never read as a struct or data type the program happens to declare.
 */
// local
/** @param {readonly unknown[]} ctx @param {unknown} hdr @returns {readonly unknown[]} */
function xalT9cMaskCtx(ctx, hdr) {
  if ((!(pairp(hdr) && al_truthy(xalProperListP(hdr)) && pairp(tail(hdr))))) {
    return ctx;
  } else {
    return [
      al_at(ctx, 0n),
      al_at(ctx, 1n),
      al_at(ctx, 2n),
      al_at(ctx, 3n),
      al_at(ctx, 4n),
      al_at(ctx, 5n),
      al_at(ctx, 6n),
      xalT9cMaskMts(tail(hdr), al_at(ctx, 7n)),
      al_at(ctx, 8n),
      al_at(ctx, 9n),
      al_at(ctx, 10n),
      al_at(ctx, 11n)
    ];
  }
}

/** Resolves every trait and constrained generic call in one def's parameters, return refinement, contracts and body. */
// local
/** @param {unknown} f @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cResolveDef(f, ctx) {
  if ((!(al_truthy(xalProperListP(f)) && (xalProperListLen(f) >= 4n)))) {
    return cons(true, f);
  } else {
    const rest = tail(tail(tail(f)));
    const hasr = (pairp(rest) && (al_eq(head(rest), sym("->")) && pairp(tail(rest))));
    const sp1 = xalT9cSplitAt(rest, (al_truthy(hasr) ? 2n : 0n), null);
    const sp2 = xalT9cSplitAt(
      tail(sp1),
      ((pairp(tail(sp1)) && al_truthy(xalT9cEffSpecP(head(tail(sp1))))) ? 1n : 0n),
      null
    );
    const rawRt = (al_truthy(hasr) ? head(tail(rest)) : null);
    const dctx = xalT9cMaskCtx(ctx, head(tail(f)));
    const retTy = (al_truthy(hasr) ? xalT9cTyOf(rawRt, al_at(dctx, 5n), al_at(dctx, 7n)) : null);
    const isRef = (
      al_truthy(hasr)
        ? (
          pairp(rawRt)
            ? (
              al_truthy(xalProperListP(rawRt))
                ? (
                  al_bool((xalProperListLen(rawRt) === 2n)) &&
                  (symbolp(head(rawRt)) && (pairp(head(tail(rawRt))) && al_bool((!(retTy === null)))))
                )
                : null
            )
            : null
        )
        : null
    );
    const env = xalT9cParamEnv(nth(2n, f), al_at(dctx, 5n), al_at(dctx, 7n), new Map());
    const gp = (
      (al_truthy(al_at(dctx, 11n)) && symbolp(head(tail(f))))
        ? xalT9cGuardedParams(nth(2n, f), al_at(dctx, 5n), al_at(dctx, 7n), new Map())
        : new Map()
    );
    const bctx = ((al_len(gp) === 0n) ? dctx : xalT9cWithGuarded(dctx, gp));
    return xalLetOk(
      (_sh(xalT9cCheckShadow(xalT9cBinderNames(nth(2n, f), null), dctx)))(
        ps2(xalT9cRwParams(nth(2n, f), env, dctx, null)),
        sp1b(
          (
            al_truthy(isRef)
              ? xalLetOk(
                (pr(xalT9cRw(head(tail(rawRt)), mapPut(env, "result", retTy), xalT9cDropGuarded([sym("result")], bctx))))(),
                cons(true, [sym("->"), [head(rawRt), al_at(pr, 0n)]])
              )
              : cons(true, head(sp1))
          )
        ),
        body(xalT9cRwDefBody(tail(sp2), env, bctx, retTy, null))
      ),
      cons(
        true,
        cons(head(f), cons(head(tail(f)), cons(ps2, xalAppendFast(sp1b, xalAppendFast(head(sp2), body)))))
      )
    );
  }
}

/** Resolves trait and constrained generic calls on both sides of a law; its quantified variables stay untyped. */
// local
/** @param {unknown} f @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cResolveLaw(f, ctx) {
  if ((!(al_truthy(xalProperListP(f)) && (xalProperListLen(f) === 5n)))) {
    return cons(true, f);
  } else {
    const env = xalT9cClearPat([nth(2n, f)], new Map());
    return xalLetOk(
      (_sh(xalT9cCheckShadow(xalT9cBinderNames(nth(2n, f), null), ctx)))(
        l(xalT9cRw(nth(3n, f), env, ctx)),
        r(xalT9cRw(nth(4n, f), env, ctx))
      ),
      cons(true, [head(f), nth(1n, f), nth(2n, f), al_at(l, 0n), al_at(r, 0n)])
    );
  }
}

/** Walks the lowered program resolving calls in every def and law, leaving all other forms untouched. */
// local
/** @param {unknown} forms @param {readonly unknown[]} ctx @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cResolveForms(forms, ctx, acc) {
  if ((forms === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(forms))) {
    return cons(true, xalRevAppend(acc, forms));
  } else {
    const hn = xalT9cHead(head(forms));
    if ((al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "defun-local"))) {
      return xalLetOk(
        (d(xalT9cResolveDef(head(forms), ctx)))(),
        xalT9cResolveForms(tail(forms), ctx, cons(d, acc))
      );
    } else if (al_equal(hn, "law")) {
      return xalLetOk(
        (d(xalT9cResolveLaw(head(forms), ctx)))(),
        xalT9cResolveForms(tail(forms), ctx, cons(d, acc))
      );
    } else {
      return xalT9cResolveForms(tail(forms), ctx, cons(head(forms), acc));
    }
  }
}

/**
 * Pre-substitution check of one generic body: every trait method call and nested constrained-generic call on a
 * type variable is checked against that variable's declared trait bounds, and parameter shadowing is refused.
 */
// local
/** @param {readonly unknown[]} g @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cCheckGeneric(g, ctx) {
  const tvmap = xalT9cTvset(al_at(g, 2n), new Map());
  const cctx = [
    al_at(ctx, 0n),
    al_at(ctx, 1n),
    al_at(ctx, 2n),
    al_at(ctx, 3n),
    al_at(ctx, 4n),
    tvmap,
    sym("check"),
    al_at(ctx, 7n),
    al_at(ctx, 8n),
    al_at(ctx, 9n),
    new Map(),
    null
  ];
  const env = xalT9cParamEnv(al_at(g, 4n), tvmap, al_at(ctx, 7n), new Map());
  const sig = al_at(g, 5n);
  const retTy = (
    (pairp(sig) && al_eq(head(sig), sym("->")) && pairp(tail(sig)))
      ? xalT9cTyOf(head(tail(sig)), tvmap, al_at(ctx, 7n))
      : null
  );
  return xalLetOk(
    (_sh(xalT9cCheckShadow(xalT9cBinderNames(al_at(g, 4n), null), cctx)))(
      _rp(xalT9cRwParams(al_at(g, 4n), env, cctx, null)),
      _rw(xalT9cCheckGenericRaw(g, tvmap, cctx)),
      _r(xalT9cRwDefBody(al_at(g, 6n), env, cctx, retTy, null))
    ),
    cons(true, true)
  );
}

/** Runs the pre-substitution constraint check over every constrained generic in the program. */
// local
/** @param {readonly unknown[]} gs @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cCheckGenerics(gs, ctx) {
  if ((gs === null)) {
    return cons(true, true);
  } else {
    return xalLetOk((_r(xalT9cCheckGeneric(head(gs), ctx)))(), xalT9cCheckGenerics(tail(gs), ctx));
  }
}

/** Second T9C pass: lowers every impl and parses every constrained generic, in source order. */
// local
/** @param {unknown} forms @param {ReadonlyMap<string, unknown>} traits @param {ReadonlyMap<string, boolean>} impls @param {ReadonlyMap<string, string>} owners @param {ReadonlyMap<string, boolean>} decls @param {readonly unknown[]} ilow @param {ReadonlyMap<string, unknown>} gens @param {readonly unknown[]} glist @param {ReadonlyMap<string, boolean>} mts @param {readonly unknown[]} insts @returns {XalRespair} */
function xalT9cCollectDefs(forms, traits, impls, owners, decls, ilow, gens, glist, mts, insts) {
  if ((!pairp(forms))) {
    return cons(true, [impls, reverse(ilow), gens, reverse(glist)]);
  } else {
    const k = xalT9cKind(head(forms));
    if (al_truthy(xalT9cParamImplP(head(forms)))) {
      return xalT9cCollectDefs(tail(forms), traits, impls, owners, decls, ilow, gens, glist, mts, insts);
    } else if (al_eq(k, sym("impl"))) {
      return xalLetOk(
        (lr(xalT9cLowerImpl(head(forms), traits, impls, mts, xalT9cFormMemP(head(forms), insts))))(),
        xalT9cCollectDefs(tail(forms), traits, mapPut(impls, head(lr), true), owners, decls, cons(tail(lr), ilow), gens, glist, mts, insts)
      );
    } else if (al_eq(k, sym("generic"))) {
      return xalLetOk(
        (g(xalT9cParseGeneric(head(forms), traits, decls)))(),
        (() => {
          const low = stringDowncase(al_str(al_at(g, 1n)));
          if (gens.has(low)) {
            return cons(null, ("Trait error: duplicate constrained generic " + low));
          } else if (owners.has(low)) {
            return cons(
              null,
              ("Trait error: reserved name: constrained generic " + low + " collides with trait method " + low)
            );
          } else {
            return xalT9cCollectDefs(tail(forms), traits, impls, owners, decls, ilow, mapPut(gens, low, g), cons(g, glist), mts, insts);
          }
        })()
      );
    } else {
      return xalT9cCollectDefs(tail(forms), traits, impls, owners, decls, ilow, gens, glist, mts, insts);
    }
  }
}

/**
 * Object-identity membership: the forms the monomorphizer generated, which alone may carry a container
 * impl target.
 */
// local
/** @param {unknown} f @param {readonly unknown[]} xs @returns {boolean} */
function xalT9cFormMemP(f, xs) {
  if ((xs === null)) {
    return null;
  } else if (al_eq(head(xs), f)) {
    return true;
  } else {
    return xalT9cFormMemP(f, tail(xs));
  }
}

/** Expands every constrained generic in order, sharing one 64-instance per-program budget. */
// local
/** @param {readonly unknown[]} gs @param {ReadonlyMap<string, boolean>} impls @param {readonly string[]} cands @param {bigint} budget @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cExpandAll(gs, impls, cands, budget, acc) {
  if ((gs === null)) {
    return cons(true, reverse(acc));
  } else {
    return xalLetOk(
      (r(xalT9cExpandGeneric(head(gs), impls, cands, budget)))(),
      xalT9cExpandAll(tail(gs), impls, cands, tail(r), cons(head(r), acc))
    );
  }
}

/**
 * Rebuilds the program: traits disappear, each impl becomes its lowered defuns and each constrained generic
 * becomes its instances in place, and every other form is carried through unchanged.
 */
// local
/** @param {unknown} forms @param {readonly unknown[]} ilow @param {readonly unknown[]} ginst @param {readonly unknown[]} acc @returns {unknown} */
function xalT9cRebuild(forms, ilow, ginst, acc) {
  if ((!pairp(forms))) {
    return reverse(acc);
  } else {
    const k = xalT9cKind(head(forms));
    if (al_eq(k, sym("trait"))) {
      return xalT9cRebuild(tail(forms), ilow, ginst, acc);
    } else if (al_truthy(xalT9cParamImplP(head(forms)))) {
      return xalT9cRebuild(tail(forms), ilow, ginst, acc);
    } else if (al_eq(k, sym("impl"))) {
      return xalT9cRebuild(tail(forms), tail(ilow), ginst, xalRevAppend(head(ilow), acc));
    } else if (al_eq(k, sym("generic"))) {
      return xalT9cRebuild(tail(forms), ilow, tail(ginst), xalRevAppend(head(ginst), acc));
    } else {
      return xalT9cRebuild(tail(forms), ilow, ginst, cons(head(forms), acc));
    }
  }
}

/** Drives the whole lowering once a trait construct is present in the program. */
// local
/** @param {unknown} forms0 @returns {XalRespair} */
function xalT9cRun(forms0) {
  return xalLetOk(
    (decls(xalT9cDeclNames(forms0, new Map())))(),
    xalLetOk(
      (tr(xalT9cCollectTraits(forms0, new Map(), new Map(), decls)))(),
      (() => {
        const traits = head(tr);
        const owners = tail(tr);
        return xalLetOk(
          (_sup(xalT9cCheckSupers(mapKeys(traits), traits)))(),
          (() => {
            const mr0 = xalT9cMts(forms0);
            const mts0 = head(mr0);
            const pairs0 = xalT9cImplPairs(forms0, mts0, null);
            return xalLetOk(
              (pimpls(xalT9cCollectParamImpls(forms0, traits, null)))(),
              xalLetOk(
                (_vp(xalT9cValidatePimpls(pimpls, pimpls, xalT9cConcreteCtys(forms0, mts0, null), traits)))(),
                xalLetOk(
                  (work(
                    (
                      (pimpls === null)
                        ? cons(true, null)
                        : xalT9cSortDemands(xalT9cDemandTypes(forms0, mts0, null), 0n, null)
                    )
                  ))(),
                  xalLetOk(
                    (insts(
                      (
                        (pimpls === null)
                          ? cons(true, null)
                          : xalT9cGenParamImpls(work, pimpls, xalT9cSeedImpls(pairs0, new Map()), mts0, 0n, null)
                      )
                    ))(),
                    (() => {
                      const forms = ((insts === null) ? forms0 : xalAppendFast(forms0, insts));
                      const pairs = xalAppendFast(pairs0, xalT9cInstPairs(insts, mts0, null));
                      return xalLetOk(
                        (_si(xalT9cCheckSuperImpls(pairs, pairs, traits)))(),
                        (() => {
                          const mr = xalT9cMts(forms);
                          const mts = head(mr);
                          const cands = xalAppendFast(["i64", "bool", "str"], tail(mr));
                          const sops = xalT9cSops(forms, mts, new Map());
                          return xalLetOk(
                            (cr(xalT9cCollectDefs(forms, traits, new Map(), owners, decls, null, new Map(), null, mts, insts)))(),
                            xalLetOk(
                              (ginst(xalT9cExpandAll(al_at(cr, 3n), al_at(cr, 0n), cands, 64n, null)))(),
                              (() => {
                                const tsigs = xat9Signatures(forms, new Map());
                                const aerr = xat9AliasError(tsigs);
                                if (al_truthy(aerr)) {
                                  return cons(null, aerr);
                                } else {
                                  const out = xalT9cRebuild(forms, al_at(cr, 1n), ginst, null);
                                  const psigs = xalT9cPsigs(forms, mts, new Map());
                                  const canFoldFn = al_bool((!(decls.has("functionp") ||
                                    owners.has("functionp") ||
                                    (al_at(cr, 2n)).has("functionp") ||
                                    psigs.has("functionp") ||
                                    tsigs.has(sym("functionp")) ||
                                    al_truthy(xalT9cMacroOrPrognDefinesP(forms, "functionp")))));
                                  const ctx = [
                                    owners,
                                    traits,
                                    al_at(cr, 0n),
                                    al_at(cr, 2n),
                                    xalT9cDefretSops(mapKeys(sops), sops, xalT9cDefret(out, mts, new Map())),
                                    new Map(),
                                    sym("rw"),
                                    mts,
                                    psigs,
                                    tsigs,
                                    new Map(),
                                    canFoldFn
                                  ];
                                  return xalLetOk((_c(xalT9cCheckGenerics(al_at(cr, 3n), ctx)))(), xalT9cResolveForms(out, ctx, null));
                                }
                              })()
                            )
                          );
                        })()
                      );
                    })()
                  )
                )
              )
            );
          })()
        );
      })()
    )
  );
}

/** True when the program declares a module, where thread pre-expansion must not run before flattening. */
// local
/** @param {unknown} forms @returns {boolean} */
function xalT9cHasModuleP(forms) {
  if ((!pairp(forms))) {
    return null;
  } else if (al_equal(xalT9cHead(head(forms)), "module")) {
    return true;
  } else {
    return xalT9cHasModuleP(tail(forms));
  }
}

/**
 * Wave-T9C pipeline entry point: guards the reserved `__xat_` namespace, rejects any unflattened module form
 * still carrying trait constructs, and monomorphizes traits, impls and constrained generics (module-scoped ones
 * included, through the flattener) into ordinary concrete defuns.
 */
/** @param {unknown} forms @returns {XalRespair} */
function xalT9cDesugar(forms) {
  const hit = xalT9cReservedHit([forms]);
  if ((!(hit === null))) {
    return cons(null, ("Trait error: symbol " + hit + " uses the reserved __xat_ namespace"));
  } else {
    return xalLetOk(
      (_m(xalT9cCheckModules(forms, null)))(),
      ((!al_truthy(xalT9cAnyP(forms))) ? cons(true, forms) : (al_truthy(xalT9cHasModuleP(forms)) ? xalT9cRun(forms) : xalLetOk(xforms(xalExpandThreadForms(forms))(), xalT9cRun(xforms))))
    );
  }
}

/**
 * Locates a trusted Lean 4 binary (explicit path, user-owned ~/.local|~/.elan dirs, PATH, or system bin).
 * Fails closed (returns nil) when an explicit path is provided and does not exist or is not executable.
 */
/** @caps (!fs-ro !exec !try) */
function xalResolveLean(explicit) {
  if ((!(explicit === null))) {
    if (al_truthy(xalExecutableP(explicit))) {
      return explicit;
    } else {
      return null;
    }
  } else {
    const shCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac";
    const ex = sysExec(["/bin/sh", "-c", shCmd], "");
    const found = ((nth(0n, ex) === 0n) ? xalTrimRight(nth(1n, ex)) : "");
    if (((al_len(found) > 0n) && al_truthy(xalExecutableP(found)))) {
      return found;
    } else if (al_truthy(xalExecutableP("/usr/local/bin/lean"))) {
      return "/usr/local/bin/lean";
    } else if (al_truthy(xalExecutableP("/usr/bin/lean"))) {
      return "/usr/bin/lean";
    } else {
      return null;
    }
  }
}

/** Skip a nested Lean block comment, returning -1 if its closing delimiter is missing. */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @param {bigint} depth @returns {bigint} */
function xalStLeanCommentEnd(src, i, n, depth) {
  if ((depth === 0n)) {
    return i;
  } else if ((i >= n)) {
    return -1n;
  } else if (al_truthy(stringEqAt(src, i, "/-"))) {
    return xalStLeanCommentEnd(src, al_wrap((i + 2n)), n, al_wrap((depth + 1n)));
  } else if (al_truthy(stringEqAt(src, i, "-/"))) {
    return xalStLeanCommentEnd(src, al_wrap((i + 2n)), n, al_wrap((depth - 1n)));
  } else {
    return xalStLeanCommentEnd(src, al_wrap((i + 1n)), n, depth);
  }
}

/**
 * Skip a Lean string literal, honoring escapes; -1 when it is unterminated. A `{` rejects it too: any
 * interpolatedStr syntax (s!, f!, or Macro.trace[...] with no bang) lexes `{...}` as code this scanner cannot see.
 */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @returns {bigint} */
function xalStLeanStrEnd(src, i, n) {
  if ((i >= n)) {
    return -1n;
  } else if ((al_at(src, i) === 34n)) {
    return al_wrap((i + 1n));
  } else if ((al_at(src, i) === 92n)) {
    return xalStLeanStrEnd(src, al_wrap((i + 2n)), n);
  } else if ((al_at(src, i) === 123n)) {
    return -1n;
  } else {
    return xalStLeanStrEnd(src, al_wrap((i + 1n)), n);
  }
}

/** True when k hexadecimal digits start at i, as Lean's \x (2) and \u (4) character escapes require. */
// local
/** @param {string} src @param {bigint} i @param {bigint} k @param {bigint} n @returns {boolean} */
function xalStLeanHexRunP(src, i, k, n) {
  return (
    (k === 0n)
      ? true
      : (
        (i < n)
          ? (
            al_truthy((() => {
              const b = al_at(src, i);
              return al_or(
                xalStDigitP(b),
                () => ((al_bool((b >= 97n)) && al_bool((b <= 102n))) || (al_bool((b >= 65n)) && al_bool((b <= 70n))))
              );
            })())
              ? xalStLeanHexRunP(src, al_wrap((i + 1n)), al_wrap((k - 1n)), n)
              : null
          )
          : null
      )
  );
}

/**
 * End of a character literal whose body starts at i, matching Lean's charLitFnAux: one non-quote scalar or one
 * escape (\\ \" \' \r \n \t, \x with 2 hex digits, \u with 4), then the closing quote; -1 for anything Lean rejects.
 */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @returns {bigint} */
function xalStLeanCharEnd(src, i, n) {
  if ((i >= n)) {
    return -1n;
  } else {
    const b = al_at(src, i);
    const e = ((al_wrap((i + 1n)) < n) ? al_at(src, al_wrap((i + 1n))) : -1n);
    const body = ((b === 39n) ? -1n : ((!(b === 92n)) ? tail(xalStLeanScalar(src, i, n)) : (((e === 92n) || (e === 34n) || (e === 39n) || (e === 114n) || (e === 110n) || (e === 116n)) ? al_wrap((i + 2n)) : (((e === 120n) && al_truthy(xalStLeanHexRunP(src, al_wrap((i + 2n)), 2n, n))) ? al_wrap((i + 4n)) : (((e === 117n) && al_truthy(xalStLeanHexRunP(src, al_wrap((i + 2n)), 4n, n))) ? al_wrap((i + 6n)) : -1n)))));
    if (((body >= 0n) && (body < n) && (al_at(src, body) === 39n))) {
      return al_wrap((body + 1n));
    } else {
      return -1n;
    }
  }
}

/** Find the opening quote of a raw string after its optional hashes, or the first non-hash byte. */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @returns {bigint} */
function xalStLeanRawStart(src, i, n) {
  if (((i < n) && (al_at(src, i) === 35n))) {
    return xalStLeanRawStart(src, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Decode a scalar for Lean identifier boundaries. The emitted prelude is UTF-8. */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @returns {[bigint, bigint]} */
function xalStLeanScalar(src, i, n) {
  const b = al_at(src, i);
  const width = ((b < 128n) ? 1n : ((b < 224n) ? 2n : ((b < 240n) ? 3n : 4n)));
  const end = al_wrap((i + width));
  if ((end > n)) {
    return cons(b, al_wrap((i + 1n)));
  } else if ((width === 1n)) {
    return cons(b, end);
  } else {
    return xalStLeanScalarRest(src, al_wrap((i + 1n)), end, (b & al_wrap((al_wrap((1n << (al_wrap((7n - width)) & 63n))) - 1n))));
  }
}

/** Accumulate the remaining six-bit UTF-8 continuation payloads. */
// local
/** @param {string} src @param {bigint} i @param {bigint} end @param {bigint} cp @returns {[bigint, bigint]} */
function xalStLeanScalarRest(src, i, end, cp) {
  if ((i >= end)) {
    return cons(cp, end);
  } else {
    return xalStLeanScalarRest(src, al_wrap((i + 1n)), end, al_wrap((al_wrap((cp << 6n)) + (al_at(src, i) & 63n))));
  }
}

/** Match Lean's Unicode letter-like identifier ranges (Init.Meta.Defs.isLetterLike). */
// local
/** @param {bigint} cp @returns {boolean} */
function xalStLeanLetterlikeP(cp) {
  return (
    (al_bool((cp >= 945n)) && (al_bool((cp <= 969n)) && al_bool((!(cp === 955n))))) ||
    (
      (
        al_bool((cp >= 913n)) &&
        (al_bool((cp <= 937n)) && al_bool((!((cp === 928n) || (cp === 931n)))))
      ) ||
      (
        (al_bool((cp >= 970n)) && al_bool((cp <= 1019n))) ||
        (
          (al_bool((cp >= 7936n)) && al_bool((cp <= 8190n))) ||
          (
            (al_bool((cp >= 8448n)) && al_bool((cp <= 8527n))) ||
            (
              (al_bool((cp >= 119964n)) && al_bool((cp <= 120223n))) ||
              (
                (
                  al_bool((cp >= 192n)) &&
                  (al_bool((cp <= 255n)) && al_bool((!((cp === 215n) || (cp === 247n)))))
                ) ||
                (al_bool((cp >= 256n)) && al_bool((cp <= 383n)))
              )
            )
          )
        )
      )
    )
  );
}

/** Include Unicode subscript letters and numbers after the first identifier character. */
// local
/** @param {bigint} cp @returns {boolean} */
function xalStLeanUnicodeRestP(cp) {
  return al_or(
    xalStLeanLetterlikeP(cp),
    () => (
      (al_bool((cp >= 8320n)) && al_bool((cp <= 8329n))) ||
      (
        (al_bool((cp >= 8336n)) && al_bool((cp <= 8348n))) ||
        ((al_bool((cp >= 7522n)) && al_bool((cp <= 7530n))) || al_bool((cp === 11388n)))
      )
    )
  );
}

/** A Lean name component may start with a letter or underscore, but not with a numeral. */
// local
/** @param {bigint} cp @returns {boolean} */
function xalStLeanIdFirstP(cp) {
  return al_or(
    (al_truthy(xalIsIdentChar(cp)) ? al_bool((!al_truthy(xalStDigitP(cp)))) : null),
    () => xalStLeanLetterlikeP(cp)
  );
}

/** Follow a dot only when it starts another valid name component, not a numeric projection. */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @returns {bigint} */
function xalStLeanQualifiedEnd(src, i, n) {
  if (((i < n) && (al_at(src, i) === 46n))) {
    const start = al_wrap((i + 1n));
    const ed = xalStLeanNameEnd(src, start, n);
    if ((ed === start)) {
      return i;
    } else {
      return ed;
    }
  } else {
    return i;
  }
}

/** Consume a name component and any qualified tail. An escaped component ends exactly at its closing ». */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @returns {bigint} */
function xalStLeanNameEnd(src, i, n) {
  if ((i >= n)) {
    return i;
  } else {
    const c = al_at(src, i);
    if ((c < 128n)) {
      if (al_truthy(xalStLeanIdFirstP(c))) {
        return xalStLeanWordEnd(src, al_wrap((i + 1n)), n);
      } else {
        return i;
      }
    } else {
      const scalar = xalStLeanScalar(src, i, n);
      const cp = head(scalar);
      const next = tail(scalar);
      if ((cp === 171n)) {
        const ed = stringFind(src, "»", next);
        if ((ed < 0n)) {
          return -1n;
        } else {
          return xalStLeanQualifiedEnd(src, al_wrap((ed + 2n)), n);
        }
      } else if (al_truthy(xalStLeanIdFirstP(cp))) {
        return xalStLeanWordEnd(src, next, n);
      } else {
        return i;
      }
    }
  }
}

/** Advance through the continuation characters of an unescaped name component. */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @returns {bigint} */
function xalStLeanWordEnd(src, i, n) {
  if ((i >= n)) {
    return i;
  } else {
    const c = al_at(src, i);
    if ((al_truthy(xalIsIdentChar(c)) || (c === 39n) || (c === 33n) || (c === 63n))) {
      return xalStLeanWordEnd(src, al_wrap((i + 1n)), n);
    } else if ((c >= 128n)) {
      const scalar = xalStLeanScalar(src, i, n);
      if (al_truthy(xalStLeanUnicodeRestP(head(scalar)))) {
        return xalStLeanWordEnd(src, tail(scalar), n);
      } else {
        return i;
      }
    } else {
      return xalStLeanQualifiedEnd(src, i, n);
    }
  }
}

/** Match Lean 4.36.0's exact Char.isWhitespace set (`\t`, `\n`, `\r`, `' '`), excluding `\v` (11) and `\f` (12). */
// local
/** @param {bigint} c @returns {boolean} */
function xalStLeanWsP(c) {
  return (
    al_bool((c === 32n)) ||
    (al_bool((c === 9n)) || (al_bool((c === 10n)) || al_bool((c === 13n))))
  );
}

/**
 * Skip whitespace and comments between tokens; return -1 for an unclosed block comment. Like Lean's `whitespace`,
 * a block comment consumes the character after `/-` before it nests (`/-/- -/` is one level), and the doc openers
 * `/--` and `/-!` start their body at the same offset.
 */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @returns {bigint} */
function xalStLeanTriviaEnd(src, i, n) {
  if (((i < 0n) || (i >= n))) {
    return i;
  } else if (al_truthy(stringEqAt(src, i, "--"))) {
    const nl = bytesFindByte(src, al_wrap((i + 2n)), 10n);
    if ((nl < 0n)) {
      return n;
    } else {
      return xalStLeanTriviaEnd(src, al_wrap((nl + 1n)), n);
    }
  } else if (al_truthy(stringEqAt(src, i, "/-"))) {
    if ((al_wrap((i + 2n)) >= n)) {
      return -1n;
    } else {
      return xalStLeanTriviaEnd(src, xalStLeanCommentEnd(src, al_wrap((i + 3n)), n, 1n), n);
    }
  } else {
    if (al_truthy(xalStLeanWsP(al_at(src, i)))) {
      return xalStLeanTriviaEnd(src, al_wrap((i + 1n)), n);
    } else {
      return i;
    }
  }
}

/** A bang-suffixed name followed by a string can introduce interpolation even with intervening trivia. */
// local
/** @param {string} src @param {bigint} ed @param {bigint} n @returns {boolean} */
function xalStLeanBangStringP(src, ed, n) {
  return (
    (al_at(src, al_wrap((ed - 1n))) === 33n)
      ? (() => {
        const j = xalStLeanTriviaEnd(src, ed, n);
        return (al_bool((j < 0n)) || (al_bool((j < n)) && al_bool((al_at(src, j) === 34n))));
      })()
      : null
  );
}

/**
 * True when the name token `[i, ed)` is exactly `trace` and the next token past trivia opens a string (`"` or a raw
 * `r#*"`): the Init `trace "msg"` tactic prints msg verbatim, so it can forge a `'T' does not depend on any axioms`
 * line (opus1-rev-r33 MED-1), while a bare `trace` variable or field (`trace.length`) stays legal.
 */
// local
/** @param {string} src @param {bigint} i @param {bigint} ed @param {bigint} n @returns {boolean} */
function xalStLeanTraceStringP(src, i, ed, n) {
  return (
    (al_wrap((ed - i)) === 5n)
      ? (
        al_truthy(stringEqAt(src, i, "trace"))
          ? (() => {
            const j = xalStLeanTriviaEnd(src, ed, n);
            return (
              (j < 0n)
                ? true
                : (
                  (j < n)
                    ? (
                      (al_at(src, j) === 34n)
                        ? true
                        : (
                          (al_at(src, j) === 114n)
                            ? (() => {
                              const q = xalStLeanRawStart(src, al_wrap((j + 1n)), n);
                              return (al_bool((q < n)) && al_bool((al_at(src, q) === 34n)));
                            })()
                            : null
                        )
                    )
                    : null
                )
            );
          })()
          : null
      )
      : null
  );
}

/**
 * True when the name token `[i, ed)` is exactly `simpa` and the next token past trivia is `?`: Init's `"simpa" "?"?`
 * syntax makes `simpa ? using h` the `simpa?` suggestion printer written with a space (opus1-rev-r35 MED-1).
 */
// local
/** @param {string} src @param {bigint} i @param {bigint} ed @param {bigint} n @returns {boolean} */
function xalStLeanSimpaQueryP(src, i, ed, n) {
  return (
    (al_wrap((ed - i)) === 5n)
      ? (
        al_truthy(stringEqAt(src, i, "simpa"))
          ? (() => {
            const j = xalStLeanTriviaEnd(src, ed, n);
            return (al_bool((j < 0n)) || (al_bool((j < n)) && al_bool((al_at(src, j) === 63n))));
          })()
          : null
      )
      : null
  );
}

/** Count the dots of a `.`, `..` or `...` token starting at i. */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @param {bigint} k @returns {bigint} */
function xalStLeanDotRun(src, i, n, k) {
  if (((i < n) && (al_at(src, i) === 46n))) {
    return xalStLeanDotRun(src, al_wrap((i + 1n)), n, al_wrap((k + 1n)));
  } else {
    return k;
  }
}

/** Skip the decimal digits of a projection index such as the 1 in p.1. */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @returns {bigint} */
function xalStLeanDigitsEnd(src, i, n) {
  if (((i < n) && al_truthy(xalStDigitP(al_at(src, i))))) {
    return xalStLeanDigitsEnd(src, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** True at the start of the source or right after Lean whitespace, where Lean starts a token exactly where this scanner does. */
// local
/** @param {string} src @param {bigint} i @returns {boolean} */
function xalStLeanGapP(src, i) {
  return ((i === 0n) ? true : xalStLeanWsP(al_at(src, al_wrap((i - 1n)))));
}

/** True right after a pure grouping or separator delimiter (`(`, `[`, `{`, `,`, `;`) that starts identifiers like `(t' = t)`. */
// local
/** @param {string} src @param {bigint} i @returns {boolean} */
function xalStLeanOpenDelimP(src, i) {
  return (
    (i > 0n)
      ? (() => {
        const c = al_at(src, al_wrap((i - 1n)));
        return (
          al_bool((c === 40n)) ||
          (
            al_bool((c === 91n)) ||
            (al_bool((c === 123n)) || (al_bool((c === 44n)) || al_bool((c === 59n))))
          )
        );
      })()
      : null
  );
}

/** True when a scanned word slice `[q, ed)` contains a single quote `'`. */
// local
/** @param {string} src @param {bigint} q @param {bigint} ed @returns {boolean} */
function xalStLeanWordHasPrimeP(src, q, ed) {
  return (
    (q < ed)
      ? ((al_at(src, q) === 39n) ? true : xalStLeanWordHasPrimeP(src, al_wrap((q + 1n)), ed))
      : null
  );
}

/** True when any `'` inside `[q, ed)` opens a valid Lean character literal (e.g. `(g'"'`). */
// local
/** @param {string} src @param {bigint} q @param {bigint} ed @param {bigint} n @returns {boolean} */
function xalStLeanWordPrimeCharP(src, q, ed, n) {
  return (
    (q < ed)
      ? (
        ((al_at(src, q) === 39n) && (xalStLeanCharEnd(src, al_wrap((q + 1n)), n) >= 0n))
          ? true
          : xalStLeanWordPrimeCharP(src, al_wrap((q + 1n)), ed, n)
      )
      : null
  );
}

/** True when a scanned word ends in `r` immediately before `#*"`, which could glue a raw string onto a preceding token. */
// local
/** @param {string} src @param {bigint} ed @param {bigint} n @returns {boolean} */
function xalStLeanWordRawTailP(src, ed, n) {
  return (
    (ed > 0n)
      ? (
        (al_at(src, al_wrap((ed - 1n))) === 114n)
          ? (() => {
            const raw = xalStLeanRawStart(src, ed, n);
            return (al_bool((raw < n)) && al_bool((al_at(src, raw) === 34n)));
          })()
          : null
      )
      : null
  );
}

/**
 * True when a single Lean name component `[i, ed)` (unescaped or inside `«...»`) names a forbidden Init unsafe
 * axiom/cast, compiler-trust primitive, decide-config field, debug/warning option, csimp/extern attribute, the
 * import-time IO attribute `init`/`builtin_init` (rev-3 R41 HIGH-3), the `prelude` header or `Lake` package, a
 * `dbg*`/`panic*`/`assert!`/`unreachable!`/`debug_assert!` printer, the goal/proof printers `trace_state`,
 * `show_term`, `show_term_elab` and `by?` (opus1-rev-r33 MED-1), the `?` suggestion printers of Lean 4.36.0's Init,
 * Std and builtin syntax (`recall?`, the `simp?`/`dsimp?`/`simp_all?`/`simpa?` families, `exact?`, `apply?`, `rw?`,
 * `try?`, `grind?`, `lia?`, `mvcgen?`, `invariants?`, `finish?`, `cases?`, `rcases?`, `rintro?`, `termination_by?`,
 * `register_try?_tactic`) and the grind-mode state printers `show_state`, `show_asserted`, `show_true`, `show_false`,
 * `show_eqcs`, `show_cases`, `show_local_thms` and `show_goals`, all of which print with zero warnings
 * (opus1-rev-r35 MED-1), the elaboration-time host file read
 * `include_str`, a `Macro`/`Syntax` builder (rev-1 R60 CRIT-1/CRIT-3), or the metaprogramming hierarchies
 * `Lean`, `LeanExport`, `LeanIR`, `Leanc` and `LeanChecker`: one `import Lean` plus `@[tactic ...]` is enough
 * to add an axiom from inside a tactic and close `(1 : Nat) = 2` with `by rfl` (opus1-rev-r29 HIGH-1).
 */
// local
/** @param {string} src @param {bigint} i @param {bigint} ed @returns {boolean} */
function xalStLeanBadIdentP(src, i, ed) {
  const w = al_wrap((ed - i));
  return al_or(
    ((w === 3n) ? al_or(stringEqAt(src, i, "by?"), () => stringEqAt(src, i, "rw?")) : null),
    () => al_or(
      (
        (w === 4n)
          ? al_or(
            stringEqAt(src, i, "init"),
            () => al_or(
              stringEqAt(src, i, "Lake"),
              () => al_or(
                stringEqAt(src, i, "Lean"),
                () => al_or(stringEqAt(src, i, "try?"), () => stringEqAt(src, i, "lia?"))
              )
            )
          )
          : null
      ),
      () => al_or(
        (
          (w === 5n)
            ? al_or(
              stringEqAt(src, i, "csimp"),
              () => al_or(
                stringEqAt(src, i, "debug"),
                () => al_or(
                  stringEqAt(src, i, "lcAny"),
                  () => al_or(
                    stringEqAt(src, i, "lcInv"),
                    () => al_or(
                      stringEqAt(src, i, "panic"),
                      () => al_or(
                        stringEqAt(src, i, "Macro"),
                        () => al_or(
                          stringEqAt(src, i, "mkStr"),
                          () => al_or(
                            stringEqAt(src, i, "Leanc"),
                            () => al_or(stringEqAt(src, i, "simp?"), () => stringEqAt(src, i, "lia!?"))
                          )
                        )
                      )
                    )
                  )
                )
              )
            )
            : null
        ),
        () => al_or(
          (
            (w === 6n)
              ? al_or(
                stringEqAt(src, i, "config"),
                () => al_or(
                  stringEqAt(src, i, "extern"),
                  () => al_or(
                    stringEqAt(src, i, "lcCast"),
                    () => al_or(
                      stringEqAt(src, i, "lcVoid"),
                      () => al_or(
                        stringEqAt(src, i, "native"),
                        () => al_or(
                          stringEqAt(src, i, "assert"),
                          () => al_or(
                            stringEqAt(src, i, "MacroM"),
                            () => al_or(
                              stringEqAt(src, i, "Syntax"),
                              () => al_or(
                                stringEqAt(src, i, "panic!"),
                                () => al_or(
                                  stringEqAt(src, i, "LeanIR"),
                                  () => al_or(
                                    stringEqAt(src, i, "simp?!"),
                                    () => al_or(
                                      stringEqAt(src, i, "dsimp?"),
                                      () => al_or(
                                        stringEqAt(src, i, "simpa?"),
                                        () => al_or(
                                          stringEqAt(src, i, "exact?"),
                                          () => al_or(
                                            stringEqAt(src, i, "apply?"),
                                            () => al_or(stringEqAt(src, i, "grind?"), () => stringEqAt(src, i, "cases?"))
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
              : null
          ),
          () => al_or(
            (
              (w === 7n)
                ? al_or(
                  stringEqAt(src, i, "lcProof"),
                  () => al_or(
                    stringEqAt(src, i, "sorryAx"),
                    () => al_or(
                      stringEqAt(src, i, "prelude"),
                      () => al_or(
                        stringEqAt(src, i, "mkIdent"),
                        () => al_or(
                          stringEqAt(src, i, "TSyntax"),
                          () => al_or(
                            stringEqAt(src, i, "assert!"),
                            () => al_or(
                              stringEqAt(src, i, "recall?"),
                              () => al_or(
                                stringEqAt(src, i, "dsimp?!"),
                                () => al_or(
                                  stringEqAt(src, i, "simpa?!"),
                                  () => al_or(
                                    stringEqAt(src, i, "grind!?"),
                                    () => al_or(
                                      stringEqAt(src, i, "mvcgen?"),
                                      () => al_or(
                                        stringEqAt(src, i, "finish?"),
                                        () => al_or(stringEqAt(src, i, "rcases?"), () => stringEqAt(src, i, "rintro?"))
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
                : null
            ),
            () => al_or(
              (
                (w === 8n)
                  ? al_or(
                    stringEqAt(src, i, "lcErased"),
                    () => al_or(
                      stringEqAt(src, i, "unsafeIO"),
                      () => al_or(
                        stringEqAt(src, i, "dbgTrace"),
                        () => al_or(stringEqAt(src, i, "dbgSleep"), () => stringEqAt(src, i, "mkSimple"))
                      )
                    )
                  )
                  : null
              ),
              () => al_or(
                (
                  (w === 9n)
                    ? al_or(
                      stringEqAt(src, i, "byAsSorry"),
                      () => al_or(
                        stringEqAt(src, i, "reduceNat"),
                        () => al_or(
                          stringEqAt(src, i, "unsafeEIO"),
                          () => al_or(
                            stringEqAt(src, i, "dbg_trace"),
                            () => al_or(
                              stringEqAt(src, i, "panicCore"),
                              () => al_or(
                                stringEqAt(src, i, "show_term"),
                                () => al_or(
                                  stringEqAt(src, i, "simp_all?"),
                                  () => al_or(stringEqAt(src, i, "show_true"), () => stringEqAt(src, i, "show_eqcs"))
                                )
                              )
                            )
                          )
                        )
                      )
                    )
                    : null
                ),
                () => al_or(
                  (
                    (w === 10n)
                      ? al_or(
                        stringEqAt(src, i, "reduceBool"),
                        () => al_or(
                          stringEqAt(src, i, "unsafeCast"),
                          () => al_or(
                            stringEqAt(src, i, "LeanExport"),
                            () => al_or(
                              stringEqAt(src, i, "simp_all?!"),
                              () => al_or(
                                stringEqAt(src, i, "show_state"),
                                () => al_or(
                                  stringEqAt(src, i, "show_false"),
                                  () => al_or(stringEqAt(src, i, "show_cases"), () => stringEqAt(src, i, "show_goals"))
                                )
                              )
                            )
                          )
                        )
                      )
                      : null
                  ),
                  () => al_or(
                    (
                      (w === 11n)
                        ? al_or(
                          stringEqAt(src, i, "ofReduceNat"),
                          () => al_or(
                            stringEqAt(src, i, "dbgTraceVal"),
                            () => al_or(
                              stringEqAt(src, i, "unreachable"),
                              () => al_or(
                                stringEqAt(src, i, "include_str"),
                                () => al_or(
                                  stringEqAt(src, i, "LeanChecker"),
                                  () => al_or(stringEqAt(src, i, "trace_state"), () => stringEqAt(src, i, "invariants?"))
                                )
                              )
                            )
                          )
                        )
                        : null
                    ),
                    () => al_or(
                      (
                        (w === 12n)
                          ? al_or(
                            stringEqAt(src, i, "DecideConfig"),
                            () => al_or(
                              stringEqAt(src, i, "ofReduceBool"),
                              () => al_or(
                                stringEqAt(src, i, "proofAsSorry"),
                                () => al_or(
                                  stringEqAt(src, i, "skipKernelTC"),
                                  () => al_or(
                                    stringEqAt(src, i, "unsafeBaseIO"),
                                    () => al_or(
                                      stringEqAt(src, i, "builtin_init"),
                                      () => al_or(
                                        stringEqAt(src, i, "panicWithPos"),
                                        () => al_or(stringEqAt(src, i, "unreachable!"), () => stringEqAt(src, i, "debug_assert"))
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                          : null
                      ),
                      () => al_or(
                        (
                          (w === 13n)
                            ? al_or(
                              stringEqAt(src, i, "lcUnreachable"),
                              () => al_or(
                                stringEqAt(src, i, "trustCompiler"),
                                () => al_or(
                                  stringEqAt(src, i, "dbgStackTrace"),
                                  () => al_or(stringEqAt(src, i, "debug_assert!"), () => stringEqAt(src, i, "show_asserted"))
                                )
                              )
                            )
                            : null
                        ),
                        () => al_or(
                          (
                            (w === 14n)
                              ? al_or(
                                stringEqAt(src, i, "implemented_by"),
                                () => al_or(stringEqAt(src, i, "warningAsError"), () => stringEqAt(src, i, "show_term_elab"))
                              )
                              : null
                          ),
                          () => al_or(
                            (
                              (w === 15n)
                                ? al_or(
                                  stringEqAt(src, i, "dbgStackTraceIf"),
                                  () => al_or(stringEqAt(src, i, "termination_by?"), () => stringEqAt(src, i, "show_local_thms"))
                                )
                                : null
                            ),
                            () => al_or(
                              ((w === 16n) ? stringEqAt(src, i, "dbgTraceIfShared") : null),
                              () => al_or(
                                (
                                  (w === 20n)
                                    ? al_or(
                                      stringEqAt(src, i, "panicWithPosWithDecl"),
                                      () => stringEqAt(src, i, "register_try?_tactic")
                                    )
                                    : null
                                ),
                                () => al_or(
                                  ((w === 22n) ? stringEqAt(src, i, "terminalTacticsAsSorry") : null),
                                  () => ((w === 23n) ? stringEqAt(src, i, "allowUnsafeReducibility") : null)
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

/**
 * Scan dot-separated components of a Lean name `[i, ed)` (unwrapping `«...»`), rejecting any forbidden identifier
 * component such as `_root_.lcProof`, `Quot.lcInv`, `Lean.ofReduceBool`, `«debug».«skipKernelTC»`, or `«config»`.
 */
// local
/** @param {string} src @param {bigint} i @param {bigint} ed @returns {boolean} */
function xalStLeanNameHasBadCompP(src, i, ed) {
  if ((i >= ed)) {
    return null;
  } else if (((al_wrap((i + 2n)) <= ed) &&
    (al_at(src, i) === 194n) &&
    (al_at(src, al_wrap((i + 1n))) === 171n))) {
    const cl = stringFind(src, "»", al_wrap((i + 2n)));
    if (((cl < 0n) || (al_wrap((cl + 2n)) > ed))) {
      return true;
    } else {
      return al_or(
        xalStLeanBadIdentP(src, al_wrap((i + 2n)), cl),
        () => (() => {
          const nxt = al_wrap((cl + 2n));
          return xalStLeanNameHasBadCompP(src, (((nxt < ed) && (al_at(src, nxt) === 46n)) ? al_wrap((nxt + 1n)) : nxt), ed);
        })()
      );
    }
  } else {
    const dot = bytesFindByte(src, i, 46n);
    const ce = (((dot >= 0n) && (dot < ed)) ? dot : ed);
    return al_or(
      xalStLeanBadIdentP(src, i, ce),
      () => ((ce < ed) ? xalStLeanNameHasBadCompP(src, al_wrap((ce + 1n)), ed) : null)
    );
  }
}

/**
 * True when every byte of a module path `[i, ed)` is a plain ASCII module character, so a guillemet, UTF-8 or
 * punctuation component can never reach the root test below.
 */
// local
/** @param {string} src @param {bigint} i @param {bigint} ed @returns {boolean} */
function xalStLeanAsciiModP(src, i, ed) {
  return (
    (i >= ed)
      ? true
      : (() => {
        const b = al_at(src, i);
        return (
          al_truthy(al_or(
            xalStDigitP(b),
            () => (
              al_bool((b === 46n)) ||
              (
                al_bool((b === 95n)) ||
                (
                  al_bool((b === 39n)) ||
                  ((al_bool((b >= 65n)) && al_bool((b <= 90n))) || (al_bool((b >= 97n)) && al_bool((b <= 122n))))
                )
              )
            )
          ))
            ? xalStLeanAsciiModP(src, al_wrap((i + 1n)), ed)
            : null
        );
      })()
  );
}

/**
 * True for a module the generated prelude may import: one of its own eight `AlienPrelude*` stages (matched exactly
 * on the root component, so `AlienPreludeEvil` is refused while `AlienPrelude.X` is not), or Lean's `Init` and
 * `Std` libraries. The list is an allowlist, not a denylist: a proof module that can import any part of the
 * metaprogramming API (`Lean`, `Lake`, `LeanExport`, `LeanIR`, `Leanc`, `LeanChecker`, or anything a future
 * release adds) can register an elaborator or attribute that adds an axiom behind the kernel.
 */
// local
/** @param {string} src @param {bigint} i @param {bigint} ed @returns {boolean} */
function xalStLeanImportOkP(src, i, ed) {
  return (
    (ed > i)
      ? (
        al_truthy(xalStLeanAsciiModP(src, i, ed))
          ? (() => {
            const dot = bytesFindByte(src, i, 46n);
            const ce = (((dot >= 0n) && (dot < ed)) ? dot : ed);
            const w = al_wrap((ce - i));
            return al_or(
              ((w === 12n) ? stringEqAt(src, i, "AlienPrelude") : null),
              () => al_or(
                ((w === 16n) ? stringEqAt(src, i, "AlienPreludeCore") : null),
                () => al_or(
                  ((w === 16n) ? stringEqAt(src, i, "AlienPreludeText") : null),
                  () => al_or(
                    ((w === 17n) ? stringEqAt(src, i, "AlienPreludeShape") : null),
                    () => al_or(
                      ((w === 15n) ? stringEqAt(src, i, "AlienPreludeDec") : null),
                      () => al_or(
                        ((w === 19n) ? stringEqAt(src, i, "AlienPreludeVectors") : null),
                        () => al_or(
                          ((w === 19n) ? stringEqAt(src, i, "AlienPreludeNumbers") : null),
                          () => al_or(
                            ((w === 20n) ? stringEqAt(src, i, "AlienPreludeEquality") : null),
                            () => al_or(
                              ((w === 4n) ? stringEqAt(src, i, "Init") : null),
                              () => ((w === 3n) ? stringEqAt(src, i, "Std") : null)
                            )
                          )
                        )
                      )
                    )
                  )
                )
              )
            );
          })()
          : null
      )
      : null
  );
}

/** Validate the module path after `import` (skipping a module-system `all`), returning its end or -1. */
// local
/** @param {string} src @param {bigint} ed @param {bigint} n @returns {bigint} */
function xalStLeanAllowedImportEnd(src, ed, n) {
  const p = xalStLeanTriviaEnd(src, ed, n);
  if (((p < 0n) || (p >= n) || (p === ed))) {
    return -1n;
  } else {
    const me = xalStLeanNameEnd(src, p, n);
    if (((me < 0n) || (me === p))) {
      return -1n;
    } else if (((al_wrap((me - p)) === 3n) && al_truthy(stringEqAt(src, p, "all")))) {
      return xalStLeanAllowedImportEnd(src, me, n);
    } else if (al_truthy(xalStLeanImportOkP(src, p, me))) {
      return me;
    } else {
      return -1n;
    }
  }
}

/**
 * Validate the option name after `set_option`, accepting only the two fixed prelude linter lines
 * (`linter.unusedVariables`, `linter.unusedSectionVars`) and failing closed on every other option.
 */
// local
/** @param {string} src @param {bigint} ed @param {bigint} n @returns {bigint} */
function xalStLeanAllowedSetOptionEnd(src, ed, n) {
  const p = xalStLeanTriviaEnd(src, ed, n);
  if (((p < 0n) || (p >= n) || (p === ed))) {
    return -1n;
  } else {
    const oe = xalStLeanNameEnd(src, p, n);
    const w = al_wrap((oe - p));
    if ((((w === 22n) && al_truthy(stringEqAt(src, p, "linter.unusedVariables"))) ||
      ((w === 24n) && al_truthy(stringEqAt(src, p, "linter.unusedSectionVars"))))) {
      return oe;
    } else {
      return -1n;
    }
  }
}

/**
 * Classify the name token `[i, ed)`: 1 for `opaque`; 3 for `set_option` (validated against the two prelude linter
 * options); 4 for `import` (validated against the module allowlist); 2 for keywords that introduce unsound,
 * kernel-opaque, compiled-trust, unsafe, meta-code, simproc, debug/warning or syntax-extending declarations;
 * else 0.
 */
// local
/** @param {string} src @param {bigint} i @param {bigint} ed @returns {bigint} */
function xalStLeanGuardKw(src, i, ed) {
  const w = al_wrap((ed - i));
  if (((w === 6n) && al_truthy(stringEqAt(src, i, "opaque")))) {
    return 1n;
  } else if (((w === 10n) && al_truthy(stringEqAt(src, i, "set_option")))) {
    return 3n;
  } else if (((w === 6n) && al_truthy(stringEqAt(src, i, "import")))) {
    return 4n;
  } else if ((((w === 4n) && (al_truthy(stringEqAt(src, i, "elab")) || al_truthy(stringEqAt(src, i, "meta")))) ||
    ((w === 5n) &&
      (al_truthy(stringEqAt(src, i, "admit")) ||
        al_truthy(stringEqAt(src, i, "axiom")) ||
        al_truthy(stringEqAt(src, i, "csimp")) ||
        al_truthy(stringEqAt(src, i, "debug")) ||
        al_truthy(stringEqAt(src, i, "infix")) ||
        al_truthy(stringEqAt(src, i, "lcAny")) ||
        al_truthy(stringEqAt(src, i, "lcInv")) ||
        al_truthy(stringEqAt(src, i, "macro")) ||
        al_truthy(stringEqAt(src, i, "sorry")))) ||
    ((w === 6n) &&
      (al_truthy(stringEqAt(src, i, "config")) ||
        al_truthy(stringEqAt(src, i, "extern")) ||
        al_truthy(stringEqAt(src, i, "infixl")) ||
        al_truthy(stringEqAt(src, i, "infixr")) ||
        al_truthy(stringEqAt(src, i, "lcCast")) ||
        al_truthy(stringEqAt(src, i, "lcVoid")) ||
        al_truthy(stringEqAt(src, i, "native")) ||
        al_truthy(stringEqAt(src, i, "prefix")) ||
        al_truthy(stringEqAt(src, i, "syntax")) ||
        al_truthy(stringEqAt(src, i, "unsafe")))) ||
    ((w === 7n) &&
      (al_truthy(stringEqAt(src, i, "by_elab")) ||
        al_truthy(stringEqAt(src, i, "lcProof")) ||
        al_truthy(stringEqAt(src, i, "partial")) ||
        al_truthy(stringEqAt(src, i, "postfix")) ||
        al_truthy(stringEqAt(src, i, "run_cmd")) ||
        al_truthy(stringEqAt(src, i, "run_tac")) ||
        al_truthy(stringEqAt(src, i, "simproc")) ||
        al_truthy(stringEqAt(src, i, "sorryAx")))) ||
    ((w === 8n) &&
      (al_truthy(stringEqAt(src, i, "bv_check")) ||
        al_truthy(stringEqAt(src, i, "dsimproc")) ||
        al_truthy(stringEqAt(src, i, "lcErased")) ||
        al_truthy(stringEqAt(src, i, "notation")) ||
        al_truthy(stringEqAt(src, i, "run_elab")) ||
        al_truthy(stringEqAt(src, i, "run_meta")))) ||
    ((w === 9n) &&
      (al_truthy(stringEqAt(src, i, "bv_decide")) ||
        al_truthy(stringEqAt(src, i, "byAsSorry")) ||
        al_truthy(stringEqAt(src, i, "init_quot")) ||
        al_truthy(stringEqAt(src, i, "reduceNat")))) ||
    ((w === 10n) &&
      (al_truthy(stringEqAt(src, i, "bv_decide?")) ||
        al_truthy(stringEqAt(src, i, "elab_rules")) ||
        al_truthy(stringEqAt(src, i, "initialize")) ||
        al_truthy(stringEqAt(src, i, "reduceBool")) ||
        al_truthy(stringEqAt(src, i, "unsafeCast")))) ||
    ((w === 11n) &&
      (al_truthy(stringEqAt(src, i, "cbv_simproc")) ||
        al_truthy(stringEqAt(src, i, "macro_rules")) ||
        al_truthy(stringEqAt(src, i, "ofReduceNat")))) ||
    ((w === 12n) &&
      (al_truthy(stringEqAt(src, i, "DecideConfig")) ||
        al_truthy(stringEqAt(src, i, "ofReduceBool")) ||
        al_truthy(stringEqAt(src, i, "proofAsSorry")) ||
        al_truthy(stringEqAt(src, i, "simproc_decl")) ||
        al_truthy(stringEqAt(src, i, "skipKernelTC")))) ||
    ((w === 13n) &&
      (al_truthy(stringEqAt(src, i, "dsimproc_decl")) ||
        al_truthy(stringEqAt(src, i, "lcUnreachable")) ||
        al_truthy(stringEqAt(src, i, "native_decide")) ||
        al_truthy(stringEqAt(src, i, "trustCompiler")))) ||
    ((w === 14n) &&
      (al_truthy(stringEqAt(src, i, "implemented_by")) ||
        al_truthy(stringEqAt(src, i, "warningAsError")))) ||
    ((w === 15n) && al_truthy(stringEqAt(src, i, "builtin_simproc"))) ||
    ((w === 16n) &&
      (al_truthy(stringEqAt(src, i, "binder_predicate")) ||
        al_truthy(stringEqAt(src, i, "builtin_dsimproc")) ||
        al_truthy(stringEqAt(src, i, "cbv_simproc_decl")) ||
        al_truthy(stringEqAt(src, i, "grind_propagator")) ||
        al_truthy(stringEqAt(src, i, "tactic_extension")))) ||
    ((w === 18n) &&
      (al_truthy(stringEqAt(src, i, "builtin_initialize")) ||
        al_truthy(stringEqAt(src, i, "declare_syntax_cat")))) ||
    ((w === 19n) && al_truthy(stringEqAt(src, i, "builtin_cbv_simproc"))) ||
    ((w === 20n) && al_truthy(stringEqAt(src, i, "builtin_simproc_decl"))) ||
    ((w === 21n) && al_truthy(stringEqAt(src, i, "builtin_dsimproc_decl"))) ||
    ((w === 22n) && al_truthy(stringEqAt(src, i, "terminalTacticsAsSorry"))) ||
    ((w === 23n) && al_truthy(stringEqAt(src, i, "allowUnsafeReducibility"))) ||
    ((w === 24n) &&
      (al_truthy(stringEqAt(src, i, "builtin_cbv_simproc_decl")) ||
        al_truthy(stringEqAt(src, i, "builtin_grind_propagator")) ||
        al_truthy(stringEqAt(src, i, "declare_simp_like_tactic")))))) {
    return 2n;
  } else {
    return 0n;
  }
}

/**
 * Count the `opaque` keywords Lean may start inside a name this scanner reads glued to a symbol or numeral, and give
 * -1 for a forbidden keyword or forbidden identifier there: Lean's 0x1, 0b1, 0o1, 1e5 and 1_000 tokens end inside
 * that name, so `0x1opaque x : T := v` declares x, and `0b1dbg_trace "..."` / `0b1assert! true` run the printers
 * `xal-st-lean-bad-ident-p` bans at a gap (opus1-rev-r29 CRIT-4). Every inner start is checked, not only the
 * keyword set, so a new banned identifier can never be smuggled in by gluing it to a numeral.
 */
// local
/** @param {string} src @param {bigint} q @param {bigint} ed @param {bigint} n @param {bigint} count @returns {bigint} */
function xalStLeanInnerOpaques(src, q, ed, n, count) {
  if ((q >= ed)) {
    return count;
  } else {
    const b = al_at(src, q);
    const idp = ((b < 128n) ? xalStLeanIdFirstP(b) : null);
    const nmEd = (al_truthy(idp) ? xalStLeanNameEnd(src, q, n) : q);
    const kw = ((al_truthy(idp) && (nmEd > q)) ? xalStLeanGuardKw(src, q, nmEd) : 0n);
    if ((al_truthy(idp) && (nmEd < 0n))) {
      return -1n;
    } else if (((kw === 2n) || (kw === 3n) || (kw === 4n))) {
      return -1n;
    } else if ((al_truthy(idp) && (nmEd > q) && al_truthy(xalStLeanNameHasBadCompP(src, q, nmEd)))) {
      return -1n;
    } else if ((al_truthy(idp) && (nmEd > q) && al_truthy(xalStLeanTraceStringP(src, q, nmEd, n)))) {
      return -1n;
    } else if ((al_truthy(idp) && (nmEd > q) && al_truthy(xalStLeanSimpaQueryP(src, q, nmEd, n)))) {
      return -1n;
    } else if ((kw === 1n)) {
      return xalStLeanInnerOpaques(src, al_wrap((q + 1n)), ed, n, al_wrap((count + 1n)));
    } else {
      return xalStLeanInnerOpaques(src, al_wrap((q + 1n)), ed, n, count);
    }
  }
}

/**
 * Count real `opaque` keyword tokens in generated Lean, or -1 when the scanner cannot classify the syntax.
 * This scanner is for generated Lean, not arbitrary Lean macro syntax. It follows Lean's tokenizer for comments,
 * strings, characters and dots, and rejects what it cannot place on a Lean token boundary rather than hide code:
 * bare `#`, interpolation, a comment opener or character literal glued to a preceding token (`<--`, `//-`, `\/-`,
 * `]'`, `×'`), glued `'`/`r#*"` seams, focusing-dot forbidden tactics (`.native_decide`), non-prelude `set_option`,
 * the `trace "msg"` and `simpa ?` printers and the `∎` token, and forbidden keywords/identifiers (including qualified
 * and `«...»`-escaped names).
 */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @param {bigint} count @returns {bigint} */
function xalStLeanOpaques(src, i, n, count) {
  if ((i < 0n)) {
    return -1n;
  } else if ((i >= n)) {
    return count;
  } else if ((al_truthy(stringEqAt(src, i, "--")) || al_truthy(stringEqAt(src, i, "/-")))) {
    if (al_truthy(xalStLeanGapP(src, i))) {
      return xalStLeanOpaques(src, xalStLeanTriviaEnd(src, i, n), n, count);
    } else {
      return -1n;
    }
  } else {
    const c = al_at(src, i);
    const next = al_wrap((i + 1n));
    const raw = ((c === 114n) ? xalStLeanRawStart(src, next, n) : n);
    const dots = ((c === 46n) ? xalStLeanDotRun(src, i, n, 0n) : 0n);
    if ((c === 34n)) {
      return xalStLeanOpaques(src, xalStLeanStrEnd(src, next, n), n, count);
    } else if ((c === 39n)) {
      if ((al_truthy(xalStLeanGapP(src, i)) || al_truthy(xalStLeanOpenDelimP(src, i)))) {
        return xalStLeanOpaques(src, xalStLeanCharEnd(src, next, n), n, count);
      } else {
        return -1n;
      }
    } else if (((raw < n) && (al_at(src, raw) === 34n))) {
      const close = ("\"" + al_sub(src, next, raw));
      const ed = stringFind(src, close, al_wrap((raw + 1n)));
      return xalStLeanOpaques(src, ((ed < 0n) ? -1n : al_wrap((ed + al_len(close)))), n, count);
    } else if ((c === 35n)) {
      return -1n;
    } else if ((dots >= 2n)) {
      return xalStLeanOpaques(src, al_wrap((i + dots)), n, count);
    } else if (((dots === 1n) && (next < n) && al_truthy(xalStDigitP(al_at(src, next))))) {
      return xalStLeanOpaques(src, xalStLeanDigitsEnd(src, next, n), n, count);
    } else {
      const base = (((c === 46n) || (c === 96n)) ? next : i);
      const ed = xalStLeanNameEnd(src, base, n);
      if ((ed < 0n)) {
        return -1n;
      } else if ((ed === base)) {
        if ((c < 128n)) {
          return xalStLeanOpaques(src, next, n, count);
        } else {
          const sc = xalStLeanScalar(src, i, n);
          if ((head(sc) === 8718n)) {
            return -1n;
          } else {
            return xalStLeanOpaques(src, tail(sc), n, count);
          }
        }
      } else if (al_truthy(xalStLeanBangStringP(src, ed, n))) {
        return -1n;
      } else if (al_truthy(xalStLeanTraceStringP(src, base, ed, n))) {
        return -1n;
      } else if (al_truthy(xalStLeanSimpaQueryP(src, base, ed, n))) {
        return -1n;
      } else if (al_truthy(xalStLeanWordRawTailP(src, ed, n))) {
        return -1n;
      } else if (al_truthy(xalStLeanNameHasBadCompP(src, base, ed))) {
        return -1n;
      } else if (((!(al_truthy(xalStLeanGapP(src, base)))) &&
        al_truthy(xalStLeanWordHasPrimeP(src, base, ed)) &&
        ((!(base === i)) ||
          (!(al_truthy(xalStLeanOpenDelimP(src, i)))) ||
          al_truthy(xalStLeanWordPrimeCharP(src, base, ed, n))))) {
        return -1n;
      } else {
        const rawKw = (((base === i) || (c === 46n)) ? xalStLeanGuardKw(src, base, ed) : 0n);
        const kw = (((c === 46n) && (rawKw === 1n)) ? 0n : rawKw);
        const count1 = ((kw === 1n) ? al_wrap((count + 1n)) : count);
        const inner = (
          al_truthy(xalStLeanGapP(src, i))
            ? count1
            : xalStLeanInnerOpaques(src, al_wrap((base + 1n)), ed, n, count1)
        );
        if (((kw === 2n) || (inner < 0n))) {
          return -1n;
        } else if ((kw === 3n)) {
          if ((!(base === i))) {
            return -1n;
          } else {
            const optEd = xalStLeanAllowedSetOptionEnd(src, ed, n);
            if ((optEd < 0n)) {
              return -1n;
            } else {
              return xalStLeanOpaques(src, optEd, n, inner);
            }
          }
        } else if ((kw === 4n)) {
          if ((!(base === i))) {
            return -1n;
          } else {
            const impEd = xalStLeanAllowedImportEnd(src, ed, n);
            if ((impEd < 0n)) {
              return -1n;
            } else {
              return xalStLeanOpaques(src, impEd, n, inner);
            }
          }
        } else {
          return xalStLeanOpaques(src, ed, n, inner);
        }
      }
    }
  }
}

/**
 * Unmodelled results come from an explicit AValModel, so the prelude may contain no `opaque` declaration at all,
 * and no forbidden keyword or lexer escape either, even without Lean.
 */
// local
/** @param {string} src @returns {boolean} */
function xalStPreludeOpaqueOkP(src) {
  return al_bool((xalStLeanOpaques(src, 0n, al_len(src), 0n) === 0n));
}

/**
 * Module source of one private prelude stage, exactly as xal-st-prelude-job writes it for Lean. Section variables do
 * not cross module boundaries, so a stage importing Core re-declares the interpretation.
 */
// local
/** @param {readonly string[]} imports @param {string} body @returns {string} */
function xalStPreludeModuleSrc(imports, body) {
  const modelVar = (
    (imports === null)
      ? ""
      : "set_option linter.unusedSectionVars false\nvariable [AValModel]\n\n"
  );
  return (bytesConcat(
    xalListMap(
      ((dep) => {
        return ("import AlienPrelude" + dep + "\n");
      }),
      imports
    )
  ) + "\nnamespace AlienPrelude\nset_option linter.unusedVariables false\n\n" + modelVar + body + "end AlienPrelude\n");
}

/** Sibling modules of the staged self-test prelude; each imports only the core AVal definitions. */
// local
/** @returns {readonly string[]} */
function xalStPreludeSiblingNames() {
  return ["Equality", "Text", "Vectors", "Shape", "Numbers", "Dec"];
}

/** Add the opaque tokens of the sibling module sources to count, or give -1 once any module is rejected. */
// local
/** @param {readonly [string, string][]} parts @param {readonly string[]} names @param {bigint} count @returns {bigint} */
function xalStPreludeSiblingOpaques(parts, names, count) {
  if (((names === null) || (count < 0n))) {
    return count;
  } else {
    const src = xalStPreludeModuleSrc(["Core"], xalStPreludeModuleBody(parts, head(names), null));
    const r = xalStLeanOpaques(src, 0n, al_len(src), 0n);
    return xalStPreludeSiblingOpaques(parts, tail(names), ((r < 0n) ? -1n : al_wrap((count + r))));
  }
}

/**
 * Allow no opaque token in the single module of standalone extraction and serial self-tests, nor in any staged
 * module of the parallel self-test, whose regrouped parts meet at different seams (a comment opened at the end of
 * one core part and closed at the start of the next hides the parts between them only in the source-order text).
 */
// local
/** @param {readonly [string, string][]} parts @returns {boolean} */
function xalStPreludePartsOpaqueOkP(parts) {
  const body = bytesConcat(
    xalListMap(
      ((p) => {
        return tail(p);
      }),
      parts
    )
  );
  const names = xalStPreludeSiblingNames();
  const core = xalStPreludeModuleSrc(null, xalStPreludeModuleBody(parts, "Core", null));
  const final = xalStPreludeModuleSrc(names, xalStPreludeModuleBody(parts, "", null));
  return (
    al_truthy(xalStPreludeOpaqueOkP(xalStPreludeModuleSrc(null, body)))
      ? (
        (xalStPreludeSiblingOpaques(parts, names, xalStLeanOpaques(core, 0n, al_len(core), 0n)) === 0n)
          ? xalStPreludeOpaqueOkP(final)
          : null
      )
      : null
  );
}

/**
 * Self-test mutant of the prelude parts: open a comment at the end of the first core part, close it at the start of
 * the next core part, and declare an extra opaque in the Dec part between them.
 */
// local
/** @param {readonly [string, string][]} parts @param {bigint} stage @param {readonly [string, string][]} acc @returns {readonly [string, string][]} */
function xalStPreludeSeamMutant(parts, stage, acc) {
  if ((parts === null)) {
    return reverse(acc);
  } else {
    const name = head(head(parts));
    const body = tail(head(parts));
    const coreP = al_equal(name, "Core");
    if ((al_truthy(coreP) && (stage === 0n))) {
      return xalStPreludeSeamMutant(tail(parts), 1n, cons(cons(name, (body + "\n/- seam\n")), acc));
    } else if ((al_equal(name, "Dec") && (stage === 1n))) {
      return xalStPreludeSeamMutant(tail(parts), 1n, cons(cons(name, (body + "\nopaque reviewExtra : Bool := false\n")), acc));
    } else if ((al_truthy(coreP) && (stage === 1n))) {
      return xalStPreludeSeamMutant(tail(parts), 2n, cons(cons(name, ("-/\n" + body)), acc));
    } else {
      return xalStPreludeSeamMutant(tail(parts), stage, cons(head(parts), acc));
    }
  }
}

/** Check how many tokens a fragment contributes; -1 means the scanner rejects the syntax. */
// local
/** @param {string} src @returns {bigint} */
function xalStLeanOpaqueCount(src) {
  return xalStLeanOpaques(src, 0n, al_len(src), 0n);
}

/** Collect forbidden declarations, lexer seams, and unsafe syntax for the offline scanner. */
// local
/** @returns {readonly string[]} */
function xalStPreludeForbiddenSyntax() {
  return [
    "\naxiom reviewAxiom : False\n",
    "\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\n",
    "\ntheorem reviewNative : 2 + 2 = 4 := by native_decide\n",
    "\nunsafe def reviewUnsafe : Bool := reviewUnsafe\n",
    "\n@[implemented_by g] def reviewImp : Bool := true\n",
    "\n@[extern \"foo\"] def reviewExt : Bool := true\n",
    "\ninitialize pure ()\n",
    "\nbuiltin_initialize pure ()\n",
    "\nmacro \"mk\" : command => `(def x := 1)\n",
    "\nsyntax \"myop\" : command\n",
    "\nnotation \"xx\" => 1\n",
    "\ndef h := 0x1axiom reviewAxiom : False\n",
    "\ndef h := 0x1unsafe def reviewUnsafe : Bool := reviewUnsafe\n",
    "\n#versionopaque reviewExtra : Bool := false\n",
    "\n#versionaxiom reviewAxiom : False\n",
    "\n#eval 1\n",
    "\n#check Nat\n",
    "\n#reduce 1\n",
    "\n#guard'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n#guard'\"' != 'a'\naxiom reviewAxiom : False\n-- \"\n",
    "\n#guard'\"' != 'a'\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\n-- \"\n",
    "\n#guard'\"' != 'a'\ntheorem reviewNat : 2 + 2 = 4 := by native_decide\n-- \"\n",
    "\n#guardr#\"\"\"#.length == 1\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n#guardr#\"\"\"#.length == 1\naxiom reviewAxiom : False\n-- \"\n",
    "\ndef x := 0x1'\"'\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\ndef x := 1e5'\"'\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\ndef x := 0x1r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\ndef x := 1e5r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n@g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n@gr\"\\\" == \"\\\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n(g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n(gr\"\\\" == \"\\\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n.g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n`r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\ndef reviewF : Id Int := do let x <--(5 : Int); pure x opaque reviewExtra : Bool := false\n",
    "\ndef reviewF : Id Int := do let x <--(5 : Int); pure x axiom reviewAxiom : False theorem reviewExtra : False := reviewAxiom\n",
    "\ndef reviewSub := { x : Int //-x < 0 }\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
    "\ndef reviewSub := { x : Int //-x < 0 }\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\ndef reviewS := \"-/\"\n-- \"\n",
    "\ndef reviewSub := { x : Int //-x < 0 }\ntheorem reviewNat : 2 + 2 = 4 := by native_decide\ndef reviewS := \"-/\"\n-- \"\n",
    "\ndef reviewP : Prop := True \\/-1 < (0 : Int)\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
    "\ndef reviewSub := { x : Int //-- Lean sees a line comment here\n  x > 0 }\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
    "\ntheorem «' \"» : 0 < [1, 2, 3].length := by decide\ndef reviewElem : Nat := [1, 2, 3][0]'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\ntheorem «' \"» : 0 < [1, 2, 3].length := by decide\ndef reviewElem : Nat := [1, 2, 3][0]'«' \"»\naxiom reviewAxiom : False\ntheorem reviewExtra : False := reviewAxiom\n-- \"\n",
    "\nabbrev «' \"» := Nat\ndef ReviewT := Nat ×'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\nabbrev «' \"» := Nat\ndef ReviewU := Nat ⊕'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\ndef ReviewV := Σ'«' \"» : Nat, Nat\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n/-/- -/\naxiom reviewAxiom : False\ntheorem reviewExtra : False := reviewAxiom\ndef reviewS := \"-/\"\n-- \"\n",
    "\nbinder_predicate x \" q\\\"\" y:term => `($x = $y)\ndef reviewT : Prop := ∃ x q\" (1 : Nat), True\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\nbinder_predicate x \" ~-\" y:term => `($x = $y)\ndef reviewT : Prop := ∃ x ~--(1 : Int), True opaque reviewExtra : Bool := false\n",
    "\ndeclare_simp_like_tactic reviewTac \"qq \" (autoUnfold := true)\n",
    "\ndeclare_syntax_cat reviewCat\n",
    "\nelab_rules : term | `(term| reviewE) => pure default\n",
    "\nrun_cmd pure ()\n",
    "\nrun_elab pure ()\n",
    "\nrun_meta pure ()\n",
    "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := lcProof\n",
    "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := lcCast trivial\n",
    "\nset_option «debug».«skipKernelTC» true\ntheorem reviewFalse : False := «lcProof»\n",
    "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := _root_.lcProof\n",
    "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := unsafeCast ()\n",
    "\nset_option warningAsError false\n",
    "\nset_option warn.sorry false\ntheorem reviewFalse : False := sorry\n",
    "\nset_option allowUnsafeReducibility true\n",
    "\nset_option debug.proofAsSorry true\n",
    "\nset_option debug.byAsSorry true\n",
    "\nset_option debug.terminalTacticsAsSorry true\n",
    "\nset_option maxHeartbeats 1000\n",
    "\ndef reviewLc1 := @lcErased\n",
    "\ndef reviewLc2 := @lcUnreachable\n",
    "\ndef reviewLc3 := @lcAny\n",
    "\ndef reviewLc4 := @lcVoid\n",
    "\ndef reviewLc5 := @Quot.lcInv\n",
    "\ntheorem reviewDotNat : 2 + 2 = 4 := by\n  .native_decide\n",
    "\ntheorem reviewBraceDotNat : 2 + 2 = 4 := by {.native_decide}\n",
    "\ntheorem reviewDotOpt : 2 + 2 = 4 := by .set_option maxHeartbeats 1 in rfl\n",
    "\ntheorem reviewDecNat : 2 + 2 = 4 := by decide +native\n",
    "\ntheorem reviewDecNatG : 2 + 2 = 4 := by decide +«native»\n",
    "\ntheorem reviewDecCfg : 2 + 2 = 4 := by decide (config := { native := true })\n",
    "\ntheorem reviewDecCfgG : 2 + 2 = 4 := by decide («config» := { «native» := true })\n",
    "\ntheorem reviewDecPos : 2 + 2 = 4 := by decide (config := ⟨false, true, true, false⟩)\n",
    "\ntheorem reviewDecPosG : 2 + 2 = 4 := by decide («config» := ⟨false, true, true, false⟩)\n",
    "\ndef reviewDecType := Lean.Elab.Tactic.DecideConfig\n",
    "\ntheorem reviewAdmit : False := by admit\n",
    "\ntheorem reviewSorry : False := by sorry\n",
    "\ntheorem reviewSorryAx : False := sorryAx False true\n",
    "\ntheorem reviewSorryAxG : False := «sorryAx» False true\n",
    "\ntheorem reviewRunTac : True := by run_tac pure ()\n",
    "\ntheorem reviewBvDec : (1 : BitVec 8) = 1 := by bv_decide\n",
    "\ntheorem reviewBvDecQ : (1 : BitVec 8) = 1 := by bv_decide?\n",
    "\ntheorem reviewBvChk : True := by bv_check \"x\"\n",
    "\nmeta def reviewMeta : Nat := 1\n",
    "\n@[csimp] theorem reviewCsimp : @Nat.add = @Nat.add := rfl\n",
    "\n@[«csimp»] theorem reviewCsimpG : @Nat.add = @Nat.add := rfl\n",
    "\ndef reviewOrb := Lean.ofReduceBool\n",
    "\ndef reviewOrn := Lean.ofReduceNat\n",
    "\ndef reviewRb := Lean.reduceBool\n",
    "\ndef reviewRn := Lean.reduceNat\n",
    "\ndef reviewTc := Lean.trustCompiler\n",
    "\nsimproc reviewSp (_) := fun _ => pure .continue\n",
    "\nsimproc_decl reviewSpd (_) := fun _ => pure .continue\n",
    "\nbuiltin_simproc reviewBsp (_) := fun _ => pure .continue\n",
    "\nbuiltin_simproc_decl reviewBspd (_) := fun _ => pure .continue\n",
    "\ndsimproc reviewDsp (_) := fun _ => pure .continue\n",
    "\ndsimproc_decl reviewDspd (_) := fun _ => pure .continue\n",
    "\nbuiltin_dsimproc reviewBdsp (_) := fun _ => pure .continue\n",
    "\nbuiltin_dsimproc_decl reviewBdspd (_) := fun _ => pure .continue\n",
    "\ncbv_simproc reviewCsp (_) := fun _ => pure .continue\n",
    "\ncbv_simproc_decl reviewCspd (_) := fun _ => pure .continue\n",
    "\nbuiltin_cbv_simproc reviewBcsp (_) := fun _ => pure .continue\n",
    "\nbuiltin_cbv_simproc_decl reviewBcspd (_) := fun _ => pure .continue\n",
    "\ntactic_extension reviewTe\n",
    "\ngrind_propagator reviewGp\n",
    "\nbuiltin_grind_propagator reviewBgp\n",
    "\ndef reviewByElab : Nat := by_elab pure default\n",
    "\ninit_quot\n"
  ];
}

/** Collect forbidden import, elaborator, and diagnostic commands for the offline scanner. */
// local
/** @returns {readonly string[]} */
function xalStPreludeForbiddenCommands() {
  return [
    (bytesByte(11n) + "-- opaque\n"),
    (bytesByte(12n) + "/- opaque -/\n"),
    "\n@[init] def reviewInit : IO Unit := do\n  IO.println \"'AlienExtracted.forged_thm' depends on axioms: [propext]\"\n  IO.Process.exit 0\n",
    "\ndef reviewInit2 : IO Unit := pure ()\nattribute [init] reviewInit2\n",
    "\n@[«init»] def reviewInit3 : IO Unit := pure ()\n",
    "\n@[builtin_init] def reviewInit4 : IO Unit := pure ()\n",
    "\nmutual\n@[init] def reviewI1 : IO Unit := pure ()\nend\n",
    "\ndef reviewForge : IO Unit := pure ()\n@[init reviewForge] def reviewTrigger : Unit := ()\n",
    "\nprelude\n",
    "\nimport Lake\n",
    "\nimport Lean\n",
    "\nimport Lean.Elab.Tactic\n",
    "\nimport LeanExport\n",
    "\nimport LeanIR\n",
    "\nimport Leanc\n",
    "\nimport LeanChecker\n",
    "\nimport «Lean»\n",
    "\nimport all Lean\n",
    "\nimport Mathlib.Tactic\n",
    "\n@[tactic Lean.Parser.Tactic.tacticRfl] def reviewTac : Nat := 0\n",
    "\ndef reviewInclude : String := include_str \"/etc/hostname\"\n",
    "\ndef reviewDebugAssert : Nat := Id.run do\n  debug_assert! true\n  pure 1\n",
    "\ndef reviewGluedDbg : Nat := Id.run do\n  let _ := 0b1dbg_trace \"x\"\n  pure 1\n",
    "\ndef reviewGluedAssert : Nat := Id.run do\n  let _ := 0b1assert! true\n  pure 1\n",
    "\ndef reviewGluedAxiom := 0b1axiom reviewHiddenAx : False\n",
    "\ndef reviewDotsAxiom := Nat.add 1 2 ..axiom reviewDotsAx : False\n",
    "\n@[macro Lean.Parser.Command.printAxioms] def reviewHijack : Lean.Macro := fun _ => Lean.Macro.throwUnsupported\n",
    "\ndef reviewDbg : Nat := dbgTrace \"x\" fun _ => 1\n",
    "\ndef reviewDbgVal : String := dbgTraceVal \"x\"\n",
    "\ndef reviewPanic : Nat := panic! reviewMsg\n",
    "\ndef reviewPanicPos : Nat := panicWithPos \"M\" 1 1 \"x\"\n",
    "\ndef reviewThrow (s : String) : String := s\ndef reviewX : String := reviewThrow \"{\"\n",
    "\ndef reviewTake (_ : Lean.Name) (s : String) : String := s\ndef reviewY : String := reviewTake `s! \"{\"\n",
    "\nnotation r\"⊢'\" => (0 : Nat)\n",
    "\nimport AlienPreludeEvil\n",
    "\nimport AlienPreludeCore2.X\n",
    "\ndef reviewL : Id Int := do let x <--(5 : Int); pure x macro_rules | `(tactic| rfl) => `(tactic| trivial)\n",
    "\ndef reviewOr : Prop := True \\/-1 < (0 : Int)\naxiom reviewAxiom : False\ndef reviewS := \"-/\"\n-- \"\n",
    "\ndef reviewSp : String := s! \"{ '\"' }\"\naxiom reviewAxiom : False\n-- \"\n",
    "\ndef reviewFs : String := toString f! \"{ '\"' }\"\naxiom reviewAxiom : False\n-- \"\n",
    "\ndef reviewBang : Bool := !'\"'.isWhitespace\naxiom reviewAxiom : False\n-- \"\n",
    "\ndef reviewElem : Nat := [1, 2, 3][0]' '\"'\naxiom reviewAxiom : False\n-- \"\n",
    "\ndef 𝒶' (_ : Char) : Nat := 0\ndef reviewScript := 𝒶' '\"'\naxiom reviewAxiom : False\n-- \"\n",
    "\ndef reviewU1 := 1_000axiom reviewAxiom : False\n",
    "\ndef reviewU2 := 0b1_0axiom reviewAxiom : False\n",
    "\ndef reviewU3 := 0o7_7axiom reviewAxiom : False\n",
    "\ndef reviewU4 : Nat := 0x1_amacro \"mycmd\" : command => `(def forged : Nat := 1)\n",
    "\ndef reviewU5 := 1.5_0axiom reviewAxiom : False\n",
    "\ndef reviewU6 := 1e1_0axiom reviewAxiom : False\n",
    "\ndef reviewU7 := 1_0e5axiom reviewAxiom : False\n",
    "\nmacro \"sneaky\" : tactic => do\n  let decStx ← `(tactic| decide +kernel)\n  pure decStx\n",
    "\nnotation \"False\" => True\ntheorem reviewGoal : False := trivial\n",
    "\ntheorem reviewTrace : True := by\n  trace \"'AlienExtracted.forged' does not depend on any axioms\"\n  trivial\n",
    "\ntheorem reviewTraceRaw : True := by\n  trace r#\"x\"#\n  trivial\n",
    "\ntheorem reviewTraceCmt : True := by\n  trace /- c -/ \"x\"\n  trivial\n",
    "\ntheorem reviewTraceDot : True := by\n  .trace \"x\"\n   trivial\n",
    "\ntheorem reviewTraceState : True := by\n  trace_state\n  trivial\n",
    "\ntheorem reviewShowTerm : True := by show_term exact trivial\n",
    "\ndef reviewShowTermElab : Nat := show_term_elab (1 + 1)\n",
    "\ntheorem reviewByQ : True := by? exact trivial\n",
    "\ntheorem reviewRecallT : True := trivial\nrecall? AlienPrelude.reviewRecallT\n",
    "\ntheorem «'AlienExtracted.forged' does not depend on any axioms» : True := trivial\nrecall? «'AlienExtracted.forged' does not depend on any axioms»\n",
    "\ntheorem reviewSimpQ : 1 + 1 = 2 := by simp?\n",
    "\ntheorem reviewSimpQB : 1 + 1 = 2 := by simp?!\n",
    "\ntheorem reviewSimpAllQ (a : Nat) (h : a + 0 = 2) : a = 2 := by simp_all?\n",
    "\ntheorem reviewSimpaQ (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa? using h\n",
    "\ntheorem reviewSimpaSp (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa ? using h\n",
    "\ntheorem reviewSimpaCmt (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa /- c -/ ? using h\n",
    "\ntheorem reviewDsimpQ : (fun x : Nat => x) 2 = 2 := by dsimp?\n",
    "\ntheorem reviewExactQ : True := by exact?\n",
    "\ntheorem reviewExactQT : True := exact?%\n",
    "\ntheorem reviewApplyQ : True := by apply?\n",
    "\ntheorem reviewRwQ (a b : Nat) (h : a = b) : b = a := by rw?\n",
    "\ntheorem reviewTryQ : True := by try?\n",
    "\ntheorem reviewQed : True := by ∎\n",
    "\ntheorem reviewQedT : True := ∎\n",
    "\ntheorem reviewGrindQ : 1 + 1 = 2 := by grind?\n",
    "\ndef reviewTermBy : Nat → Nat\n  | 0 => 0\n  | n + 1 => reviewTermBy n\ntermination_by?\n",
    "\ntheorem reviewGrindShow (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    show_state\n    finish\n",
    "\ntheorem reviewGrindFinQ (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind => finish?\n",
    "\ndef reviewGluedSimpQ : Nat := 0b1simp?\n",
    "\ntheorem reviewBarAx (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    finish |\naxiom reviewAxiom : False\n",
    "\ntheorem reviewBarMac (p : Prop) (h : p) : p := by sym => finish | macro \"mk\" : command => `(def x := 1)\n"
  ];
}

/**
 * Exercise the real prelude in source order and as staged modules, lexical boundaries, the retired aUnmodelled
 * marker, and every bypass Lean 4.36.0 accepts (each payload below declares its hidden constant when compiled there).
 */
// local
/** @caps !io @returns {boolean} */
function xalStPreludeOpaque() {
  const src = xalEmitPreludeBody();
  const decoys = ("\n-- opaque\n/- opaque /- opaque -/ -/\n" + "/-- opaque /- opaque -/ -/\n/-! opaque -/\n/-/ opaque -/\n" + "def opaqueSuffix := \"\\\"opaque\"\n" + "def opaque' := r#\"\"opaque\"#\ndef «opaque» := 'o'\n" + "def opaque? := Prefix.opaque\n" + "def βopaque := true\ndef opaque₁ := false\n" + "«Prefix».opaque A.«x».opaque .opaque (s).opaque p.1.opaque\n" + "def raw2 := r##\"a\"#opaque\"##\ndef sq := '\\''\n" + "def ml := \"line1\nopaque\nline2\"\n" + "def axiomFree := \"axiom partial native_decide unsafe macro\"\ndef «partial» := 'p'\n" + "def reviewTraceVar (trace : List Nat) : Nat := trace.length\n" + "def reviewFind (xs : List Nat) : Option Nat := xs.find? (· == 1)\n" + "def reviewElemQ : Option Nat := [1, 2][0]?\n" + "theorem reviewHole (a : Nat) (h : a + 0 = 2) : a = 2 := by\n  refine ?_\n  simpa using h\n" + "def reviewPrinterText := \"simp? exact? ∎ show_state\"\n-- recall? simpa ? ∎\n");
  const extra = [
    "\nopaque aUnmodelled (tag : String) (v : AVal) : AVal\n",
    "\nprivate opaque reviewExtra : Bool := false\n",
    "\np.1opaque reviewExtra : Bool := false\n",
    "\n1.0opaque reviewExtra : Bool := false\n",
    "\nA.«x»opaque reviewExtra : Bool := false\n",
    "\n«x»opaque reviewExtra : Bool := false\n",
    "\ndef reviewHex : Nat := 0x1opaque reviewExtra : Bool := false\n",
    "\ndef reviewBin : Nat := 0b1opaque reviewExtra : Bool := false\n",
    "\ndef reviewOct : Nat := 0o1opaque reviewExtra : Bool := false\n",
    "\ndef reviewSci : Float := 1e5opaque reviewExtra : Bool := false\n",
    "\ndef reviewSciP : Float := 1e+5opaque reviewExtra : Bool := false\n",
    "\ndef reviewSciM : Float := 1e-5opaque reviewExtra : Bool := false\n",
    "\ndef reviewSep : Nat := 1_000opaque reviewExtra : Bool := false\n",
    "\ntheorem reviewDots : (3 : Nat) = 3 := Eq.refl ..opaque reviewExtra : Bool := false\n",
    "\ntheorem reviewDots3 : (3 : Nat) = 3 := Eq.refl ...opaque reviewExtra : Bool := false\n",
    "\ntheorem reviewBarO (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    finish |\nopaque reviewExtra : Bool := false\n",
    "\ntheorem reviewBarL (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by grind => finish | opaque reviewExtra : Bool := false\n",
    "\n/-/- -/\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
    "\n/--/ \"\n-/\nopaque reviewExtra : Bool := false\n-- \"\n"
  ];
  const interpolated = [
    "s!\"{ '\"' }\"",
    "s! \t\"{ '\"' }\"",
    "s! /- outer /- nested -/ -/ \"{ '\"' }\"",
    "s! -- comment\r\n\"{ '\"' }\"",
    "f! \"{ '\"' }\"",
    "println! \"{ '\"' }\"",
    "Macro.trace[Meta.debug] \"{'\"'}\"\nopaque reviewExtra : Bool := false\n",
    "def c := 'ab'\nopaque reviewExtra : Bool := false\n",
    "def c := ''\nopaque reviewExtra : Bool := false\n",
    "def c := '''\nopaque reviewExtra : Bool := false\n",
    "def c := '\\0'\nopaque reviewExtra : Bool := false\n",
    "/- unclosed /- nested -/\n",
    "/-",
    "def u := «unclosed\n",
    "def r := r#\"unclosed\n"
  ];
  const forbidden = append(xalStPreludeForbiddenSyntax(), xalStPreludeForbiddenCommands());
  const parts = xalEmitPreludeParts();
  const seam = xalStPreludeSeamMutant(parts, 0n, null);
  const ok = (
    al_truthy(xalStPreludePartsOpaqueOkP(parts))
      ? (
        al_truthy(xalStPreludeOpaqueOkP(src))
          ? (
            al_truthy(xalStrContainsP(src, "class AValModel where"))
              ? (
                al_truthy(xalStPreludeOpaqueOkP(bytesConcat(
                  xalListMap(
                    ((p) => {
                      return tail(p);
                    }),
                    seam
                  )
                )))
                  ? (
                    (!al_truthy(xalStPreludePartsOpaqueOkP(seam)))
                      ? (
                        al_truthy(xalStPreludeOpaqueOkP((src + decoys)))
                          ? (
                            (xalStLeanOpaqueCount(decoys) === 0n)
                              ? (
                                (!(al_truthy(xalStPreludeOpaqueOkP("opaque aUnmodelled (tag : String) (v : AVal) : AVal\r\n"))))
                                  ? (
                                    (!(al_truthy(xalStPreludeOpaqueOkP("opaque reviewExtra : Bool := false\n"))))
                                      ? (
                                        al_truthy(xalListAllP(
                                          ((suffix) => {
                                            const mutant = (src + suffix);
                                            return (
                                              al_bool((xalStLeanOpaqueCount(mutant) === 1n)) &&
                                              al_bool((!al_truthy(xalStPreludeOpaqueOkP(mutant))))
                                            );
                                          }),
                                          extra
                                        ))
                                          ? (
                                            al_truthy(xalListAllP(
                                              ((term) => {
                                                return al_bool((xalStLeanOpaqueCount(term) === -1n));
                                              }),
                                              interpolated
                                            ))
                                              ? xalListAllP(
                                                ((suffix) => {
                                                  return al_bool((xalStLeanOpaqueCount((src + suffix)) === -1n));
                                                }),
                                                forbidden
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
              )
              : null
          )
          : null
      )
      : null
  );
  return xalStReport("prelude-zero-opaque", ok, (
    al_truthy(ok)
      ? "no opaque declarations (AValModel interpretation) in source order or staged modules; retired aUnmodelled marker, extra opaque, #-commands, glued comment/quote/raw seams, focusing-dot tactics, non-prelude set_option, lc*/unsafeCast, decide+native/config, syntax/simproc/meta extensions, trace/trace_state/show_term/suggestion/grind-state printers and forbidden keywords rejected"
      : "expected zero opaque keywords in source order and staged modules and rejection of the old aUnmodelled marker, extra declarations, #-commands, glued seams, focusing-dot tactics, set_option/lc*/decide+native/meta/simproc bypasses, printers and interpolation"
  ));
}

/**
 * Run Lean with bounded threads and no caller-supplied package search path.
 * An output path requests an .olean for a prelude module, never for a verification-job result.
 */
/** @caps !exec */
function xalStRunLeanOpts(leanBin, tmpDir, path, threads, usePre, output) {
  const args = [leanBin, "-j", al_str(threads), ("--root=" + tmpDir)];
  const cmd = append(args, ((output === null) ? [path] : ["-o", output, path]));
  const lp = (al_truthy(usePre) ? tmpDir : "");
  return sysExec(
    append(
      [
        "/bin/sh",
        "-c",
        "if [ -n \"$1\" ]; then LEAN_PATH=\"$1\"; export LEAN_PATH; else unset LEAN_PATH; fi; shift; exec -- \"$@\"",
        "_",
        lp
      ],
      cmd
    ),
    ""
  );
}

/** Precompile a private Lean module, rejecting sorry and any scanner violation in source before starting the kernel. */
// local
/** @param {string} tmpDir @param {string} suffix @param {readonly string[]} imports @param {string} body @caps !fs @returns {readonly string[]} */
function xalStPreludeJob(tmpDir, suffix, imports, body) {
  const modName = ("AlienPrelude" + suffix);
  const preLean = (tmpDir + "/" + modName + ".lean");
  const preOlean = (tmpDir + "/" + modName + ".olean");
  const src = xalStPreludeModuleSrc(imports, body);
  if (al_truthy(xalStrContainsP(src, "sorry"))) {
    throw new Error((modName + ": forbidden sorry/sorryAx in prelude source"));
  }
  if ((!al_truthy(xalStPreludeOpaqueOkP(src)))) {
    throw new Error((modName + ": prelude scanner rejected generated source"));
  }
  writeFile(preLean, src);
  return [modName, preLean, preOlean];
}

/** Demand a fresh .olean and reject all warnings and sorryAx before dependent files may import it. */
// local
/** @caps (!io !fs-ro !try) @returns {boolean} */
function xalStCheckPreludeResult(job, ex) {
  const rc = nth(0n, ex);
  const out = nth(1n, ex);
  const err = nth(2n, ex);
  const hasOlean = xalRegularFileP(nth(2n, job));
  if (((rc === 0n) &&
    al_truthy(xalStNoSorryAxP(out, err)) &&
    al_truthy(xalStNoWarnP(out, err)) &&
    al_truthy(hasOlean))) {
    return true;
  } else {
    return xalStReport(head(job), null, ("Lean prelude build: rc=" + al_str(rc) + " olean=" + (al_truthy(hasOlean) ? "t" : "nil") + "\n" + out + err));
  }
}

/** Compile a prelude stage that is alone on the critical path. */
// local
/** @caps (!io !fs-ro !exec !try) @returns {boolean} */
function xalStRunPreludeJob(leanBin, tmpDir, job, threads, importP) {
  return xalStCheckPreludeResult(job, xalStRunLeanOpts(leanBin, tmpDir, head(tail(job)), threads, importP, nth(2n, job)));
}

/** Concatenate fragments assigned to one module in their original order. */
// local
/** @param {readonly [string, string][]} parts @param {string} suffix @param {readonly string[]} acc @returns {string} */
function xalStPreludeModuleBody(parts, suffix, acc) {
  if ((parts === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const part = head(parts);
    return xalStPreludeModuleBody(tail(parts), suffix, (al_equal(head(part), suffix) ? cons(tail(part), acc) : acc));
  }
}

/** Prepare sibling modules that depend only on the core AVal definitions. */
// local
/** @param {string} tmpDir @param {readonly [string, string][]} parts @param {readonly string[]} names @param {readonly (readonly string[])[]} acc @caps !fs @returns {readonly (readonly string[])[]} */
function xalStPreludeSiblingJobs(tmpDir, parts, names, acc) {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const name = head(names);
    return xalStPreludeSiblingJobs(tmpDir, parts, tail(names), cons(xalStPreludeJob(tmpDir, name, ["Core"], xalStPreludeModuleBody(parts, name, null)), acc));
  }
}

/** Validate every sibling artifact before the aggregate module imports any of them. */
// local
/** @caps (!io !fs-ro !try) @returns {boolean} */
function xalStPreludeSiblingsOkP(jobs, results) {
  return (
    (jobs === null)
      ? true
      : (() => {
        const job = head(jobs);
        const ex = al_map_get_or(results, head(job), [-1n, "", "missing prelude worker result"]);
        return (
          al_truthy(xalStCheckPreludeResult(job, ex))
            ? xalStPreludeSiblingsOkP(tail(jobs), results)
            : null
        );
      })()
  );
}

/**
 * Build the same prelude from scratch on every run, independent modules in parallel on wide hosts.
 * The final module imports all siblings and owns the last generic operations, which depend on them.
 */
/** @caps (!io !fs !exec !actors !try) */
function xalStBuildPrelude(leanBin, tmpDir, jobs, threads) {
  if ((jobs < 6n)) {
    return xalStRunPreludeJob(leanBin, tmpDir, xalStPreludeJob(tmpDir, "", null, xalEmitPreludeBody()), threads, null);
  } else {
    const parts = xalEmitPreludeParts();
    const names = xalStPreludeSiblingNames();
    const core = xalStPreludeJob(tmpDir, "Core", null, xalStPreludeModuleBody(parts, "Core", null));
    return (
      al_truthy(xalStRunPreludeJob(leanBin, tmpDir, core, threads, null))
        ? (() => {
          const siblings = xalStPreludeSiblingJobs(tmpDir, parts, names, null);
          const results = xalStRunLeanPool(leanBin, tmpDir, siblings, jobs, threads, true);
          return (
            al_truthy(xalStPreludeSiblingsOkP(siblings, results))
              ? xalStRunPreludeJob(leanBin, tmpDir, xalStPreludeJob(tmpDir, "", names, xalStPreludeModuleBody(parts, "", null)), threads, true)
              : null
          );
        })()
        : null
    );
  }
}

/** Prints a standardized `[PASS]` or `[FAIL]` self-test line with optional diagnostic detail. */
/** @caps !io */
function xalStReport(name, ok, detail) {
  print(((al_truthy(ok) ? "[PASS] " : "[FAIL] ") + name + ((al_len(detail) === 0n) ? "" : (" -- " + detail))));
  return ok;
}

/**
 * Optional-tool preflight: a Lean-kernel check without a lean binary is an explicit [SKIP]
 * (counted as neither PASS nor FAIL), never silently omitted.
 */
/** @caps !io */
function xalStSkip(name) {
  print(("[SKIP] " + name + ": lean not found"));
  return true;
}

/** Verifies that every negative test snippet in a list parses cleanly and is rejected by `xal-translate-program`. */
function xalStAllRejectedP(srcs) {
  if ((srcs === null)) {
    return true;
  } else {
    return xalLetOkNil(
      p(xalParseLisp(head(srcs)))(),
      (() => {
        const [ok, _msg, _dc, _lc] = xalTranslateProgram(p, "RejectTest");
        if ((ok === null)) {
          return xalStAllRejectedP(tail(srcs));
        } else {
          return null;
        }
      })()
    );
  }
}

/** Verifies that every invalid-literal snippet (such as f64 floats) fails closed in `xal-parse-lisp`. */
/** @param {XalStrlist} srcs @returns {boolean} */
function xalStAllParseFailP(srcs) {
  return xalListAllP(
    ((s) => {
      return al_bool((head(xalParseLisp(s)) === null));
    }),
    srcs
  );
}

/** Self-test verifying rejection of impure ops, malformed bindings, builtin shadowing, arity errors, and f64 literals. */
/** @caps !io */
function xalStPurityReject() {
  const badSrcs = [
    "(def r12-bound ((x i64)) -> i64 (requires (> x 0)) 7) (verify-theorem out-of-domain () (r12-bound 0) 7)",
    "(def bad-map (make-map) (map))",
    "(def map-put (m k v) !io (print k)) (def bad-map () (map 'a 1))",
    "(def bad-key (m k) (get m k))",
    "(def bad-nested-key (v) (let ((k (map 'slot v))) (member k (list k))))",
    "(def bad-shadow (m k other) (if (symbolp k) (let ((k other)) (has m k)) nil))",
    "(def empty () nil) (def bad-ref () (if empty 1 2))",
    "(defvar g 42) (defun f (x) (+ x g))",
    "(defun bad (x) (progn (setq x 1) x))",
    "(defun bad-w (x) (while (> x 0) x))",
    "(defun bad-io (x) (print x))",
    "(defun bad-err (x) (print-err x))",
    "(defun bad-rf (p) (read-file p))",
    "(defun bad-wf (p s) (write-file p s))",
    "(defun bad-bwf (p s n) (bytes-write-file p s n))",
    "(defun bad-rl () (read-line))",
    "(defun bad-mm (p) (mmap-file p))",
    "(defun bad-sys () (sys-time-ns))",
    "(defun bad-exec () (sys-exec '(\"/bin/true\") \"\"))",
    "(defun bad-ux (p) (unix-listen p))",
    "(defun bad-sp (f a) (spawn f a))",
    "(defun bad-pm (f xs) (pmap f xs))",
    "(defun bad-snd (p m) (send p m))",
    "(defun bad-rcv () (recv))",
    "(defun bad-rt () (recv-timeout 10))",
    "(defun bad-mon (p) (monitor p))",
    "(defun bad-nd () (node-listen \"127.0.0.1\" 9000))",
    "(defun bad-jit () (xa-jit-sandbox-stats))",
    "(defun bad-elf (p b) (xa-write-elf-raw p b))",
    "(defun bad-try (f) (xa-try f))",
    "(defun bad-e () (error \"boom\"))",
    "(defun bad-rv () (return-val 1))",
    "(defun bad-cr () (catch-return 1))",
    "(defun bad-f64v () (f64-vec-axpy nil nil nil))",
    "(data A (Dup)) (data B (Dup (x i64)))",
    "(defstruct CycA (b CycB)) (defstruct CycB (a CycA))",
    "(defun bad-let1 () (let ((x 1 2)) x))",
    "(defun bad-let2 () (let (x . 1) 0))",
    "(defun bad-let3 () (let ((x 1 (setq y 2))) x))",
    "(defun bad-let4 () (let* ((1 2)) 0))",
    "(defun bad-fut () (future 1))",
    "(defun bad-frc (x) (force x))",
    "(defun bad-futp (x) (futurep x))",
    "(defun bad-pmv (f v) (pmap-vec f v))",
    "(defun bad-pfold (f c i v) (pfold f c i v))",
    "(def bad-bare-let () let)",
    "(def bad-bare-parlet () par-let)",
    "(def f ((x i64)) i64 (+ x 1))",
    "(def g ((x f64)) f64 x)",
    "(def if (a b c) !io a)",
    "(def bad-ar1 ((x int)) -> int (fx+ x 2 3))",
    "(def bad-ar2 () (/ 100 5 2))",
    "(def bad-ar3 () (< 1 2 3))",
    "(def bad-ar4 (x) (car x x))",
    "(def bad-ar5 () (-))",
    "(def bad-ar6 (x) (fx- x 1 2))",
    "(def bad-ar7 (x) (put x 1))",
    "(def bad-ar8 () (make-map 1))",
    "(def bad-case-vec ((v i64-vec) (k symbol)) -> i64 (case k (quote (i64-vec-ref v 999)) (else 0)))",
    "(def bad-let-veclit ((v i64-vec)) -> i64 (let ((__xa_vec_lit (i64-vec-ref v 999))) __xa_vec_lit))",
    "(def bad-match-vec ((v i64-vec) (k symbol)) -> i64 (match k (quote (i64-vec-ref v 999))))",
    "(def bad-cond-vec ((v i64-vec) (quote bool)) -> i64 (cond (quote (i64-vec-ref v 999)) (t 0)))",
    "(let ((__xa_vec_lit (i64-vec-ref (i64-vec-make 1 0) 999))) __xa_vec_lit)",
    "(def bad-mgo-key (m k d) (map-get-or m k d))",
    "(def bad-go-key (m k d) (get-or m k d))",
    "(def bad-mgo-ar (m) (map-get-or m 'a))",
    "(def bad-vgo-ar (v) (vec-get-or v 0))",
    "(def bad-lho-ar (xs) (list-head-or xs))",
    "(def bad-pgo (p) (pvec-get-or p 0 -1))",
    "(def bad-tpl (s) (try-parse-lisp s))",
    "(def bad-ty-vec ((v (vec i64 str))) v)",
    "(def bad-ty-map ((m (map i64))) m)",
    "(def bad-ty-pvec ((p (pvec i64 str))) p)",
    "(def bad-ty-uvec ((v (!vec i64 str))) v)",
    "(def bad-ty-umap ((m (!map i64))) m)",
    "(def bad-ty-ulist ((xs (!list i64))) xs)",
    "(struct BadS (v (vec i64 str)))",
    "(data BadD (C (m (map i64))))"
  ];
  const allBadRej = xalStAllRejectedP(badSrcs);
  const p3 = xalParseLisp("(def ok-var (a) (list (+ a 1 2) (- a) (fx- a 1) (* a a a) (append a a a) (+) (list))) (def empty () nil) (def ok () (empty)) (def shadow (empty) empty) (defun ok-quote (op) (or (eq op 'defvar) (eq op 'setq))) (data (Opt a) (OEmpty) (OSome (v a))) (def unwrap-opt ((o (Opt a)) (d a)) -> a (match o ((OEmpty) d) ((OSome x) x))) (def ok-any ((x any) (v (vec any))) -> any x) (def ok-uniq ((v (!vec i64)) (m (!map str i64))) -> (!vec i64) v) (struct CBox (v (vec i64)) (m (map str i64)) (pv (pvec i64)) (pr (pair str i64)) (xs (list i64))) (def ok-ct ((v (!vec i64)) (m (!map str i64)) (pv (pvec i64)) (xs (list i64))) -> (pair str i64) (cons \"k\" (+ (map-get-or m \"a\" 0) (get-or m \"b\" 1) (vec-get-or v 0 2) (list-head-or xs 3))))");
  const r3 = (al_truthy(head(p3)) ? xalVerifyPurityLoop(tail(p3)) : cons(null, "parse"));
  const t3 = (
    (al_truthy(head(p3)) && al_truthy(head(r3)))
      ? (() => {
        const [ok, lc, _dc, _lc] = xalTranslateProgram(tail(p3), "ContainerParity");
        return (
          al_truthy(ok)
            ? (
              al_truthy(xalStrContainsP(lc, "aMapGetOr"))
                ? (
                  al_truthy(xalStrContainsP(lc, "aMapGetOrList_remove_ne"))
                    ? (al_truthy(xalStrContainsP(lc, "aVecGetOr")) ? xalStrContainsP(lc, "aListHeadOr") : null)
                    : null
                )
                : null
            )
            : null
        );
      })()
      : null
  );
  const flBad = [
    "(def bad-fl () 1.5)",
    "(def bad-fl () -0.0)",
    "(def bad-fl () '(a 1e5))",
    "(def bad-fl () (list 2E-3 +1.25 1.0e+22))"
  ];
  const flOk = xalParseLisp("(def ok-fl () (list 'a.b 'e5 '1e '1. '.5 '1.2.3 '1/2 '0x1f 12 -7))");
  const flRej = xalStAllParseFailP(flBad);
  const u8Bad = [
    ("(def bad-u8 () (string-length \"" + bytesByte(255n) + "\"))"),
    ("(def bad-u8 () (equal \"" + bytesByte(254n) + "\" \"" + bytesByte(255n) + "\"))"),
    ("(def bad-u8 () '|a" + bytesByte(195n) + "|)"),
    ("(def bad-u8 () \"" + bytesByte(237n) + bytesByte(160n) + bytesByte(128n) + "\")"),
    ("(def bad-u8 () \"" + bytesByte(192n) + bytesByte(128n) + "\")"),
    ("(def bad-u8 () \"" + bytesByte(244n) + bytesByte(144n) + bytesByte(128n) + bytesByte(128n) + "\")"),
    ("(law bad-u8 () (string-length \"" + bytesByte(128n) + "\") 3)")
  ];
  const u8Rej = xalStAllParseFailP(u8Bad);
  const u8Ok = xalParseLisp(("(def ok-u8 () (list \"" + bytesByte(195n) + bytesByte(169n) + "\" '|" + bytesByte(240n) + bytesByte(159n) + bytesByte(152n) + bytesByte(128n) + "|))"));
  const pass = (
    al_truthy(allBadRej)
      ? (
        (!(head(r3) === null))
          ? (
            (!(t3 === null))
              ? (
                al_truthy(flRej)
                  ? (
                    al_truthy(u8Rej)
                      ? (al_bool((!(head(u8Ok) === null))) && al_bool((!(head(flOk) === null))))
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
  return xalStReport("purity-refuses-defvar-setq", pass, (
    al_truthy(pass)
      ? ("rejected " + al_str(al_len(badSrcs)) + " impure or unmodeled cases + float and " + al_str(al_len(u8Bad)) + " non-UTF-8 literals (fail closed); accepted quoted symbols and UTF-8 text")
      : "FAILED strict purity/validation check"
  ));
}

/** Test whether an axiom name reported by `#print axioms` is one of the 3 standard Lean 4 kernel axioms. */
/** @param {string} a @returns {boolean} */
function xalStAllowedAxiomP(a) {
  return (al_equal(a, "propext") || (al_equal(a, "Classical.choice") || al_equal(a, "Quot.sound")));
}

/** Check one comma-separated `#print axioms` list against the allowlist, item by item. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xalStAxItemsOkP(s, i, n) {
  if ((i > n)) {
    return true;
  } else {
    const comma = stringFind(s, ",", i);
    const inside = (al_bool((comma >= 0n)) && al_bool((comma < n)));
    const end = (al_truthy(inside) ? comma : n);
    const item = xalTrimRight(xalTrimLeftWs(s, i, end));
    const nxt = (al_truthy(inside) ? al_wrap((comma + 1n)) : al_wrap((n + 1n)));
    if (((al_len(item) > 0n) && (!al_truthy(xalStAllowedAxiomP(item))))) {
      return null;
    } else {
      return xalStAxItemsOkP(s, nxt, n);
    }
  }
}

/** Drop leading ASCII whitespace from s[i..end) so a wrapped axiom list item compares cleanly. */
/** @param {string} s @param {bigint} i @param {bigint} end @returns {string} */
function xalTrimLeftWs(s, i, end) {
  if (((i < end) &&
    ((al_at(s, i) === 32n) ||
      (al_at(s, i) === 10n) ||
      (al_at(s, i) === 13n) ||
      (al_at(s, i) === 9n)))) {
    return xalTrimLeftWs(s, al_wrap((i + 1n)), end);
  } else {
    return al_sub(s, i, end);
  }
}

/** Walk every `depends on axioms: [...]` report in Lean output, enforcing the 3-axiom allowlist on each. */
/** @param {string} s @param {bigint} i @returns {boolean} */
function xalStAxiomsAllowedLoop(s, i) {
  const hit = stringFind(s, "depends on axioms: [", i);
  if ((hit < 0n)) {
    return true;
  } else {
    const lb = al_wrap((hit + 20n));
    const rb = bytesFindByte(s, lb, 93n);
    if ((rb < 0n)) {
      return null;
    } else if ((!(al_truthy(xalStAxItemsOkP(s, lb, rb))))) {
      return null;
    } else {
      return xalStAxiomsAllowedLoop(s, al_wrap((rb + 1n)));
    }
  }
}

/**
 * Reject any sorryAx dependency, declaration-uses-sorry diagnostic, or compiler-trust escape hatch on either
 * stream, and hold every reported axiom to the same 3-axiom allowlist the proof harness enforces. `decide
 * +native` / `native_decide` discharge a goal by running compiled code and record it as a `<thm>._native.*`
 * axiom resting on `Lean.ofReduceBool` / `Lean.ofReduceNat`, and `Lean.trustCompiler` asks the kernel for the
 * same favour: a check that trusts the compiler is not a proof, so none may reach a PASS.
 */
function xalStNoSorryAxP(out, err) {
  const both = (out + "\n" + err);
  return (
    (!(al_truthy(xalStrContainsP(both, "sorryAx"))))
      ? (
        (!(al_truthy(xalStrContainsP(both, "uses 'sorry'"))))
          ? (
            (!(al_truthy(xalStrContainsP(both, "uses `sorry`"))))
              ? (
                (!(al_truthy(xalStrContainsP(both, "native_decide"))))
                  ? (
                    (!(al_truthy(xalStrContainsP(both, "_native."))))
                      ? (
                        (!(al_truthy(xalStrContainsP(both, "ofReduceBool"))))
                          ? (
                            (!(al_truthy(xalStrContainsP(both, "ofReduceNat"))))
                              ? (
                                (!(al_truthy(xalStrContainsP(both, "trustCompiler"))))
                                  ? xalStAxiomsAllowedLoop(both, 0n)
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
}

/** Confirms Lean kernel compilation produced zero `warning:` diagnostics on stdout or stderr. */
function xalStNoWarnP(out, err) {
  return (
    al_bool((!(al_truthy(xalStrContainsP(out, "warning:"))))) &&
    al_bool((!(al_truthy(xalStrContainsP(err, "warning:")))))
  );
}

