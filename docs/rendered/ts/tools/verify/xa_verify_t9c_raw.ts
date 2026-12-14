// [Alien pure view (ts) | 51 fns, 0 structs | 0 effectful]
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}

/** Declared parameter-type lists of plain defs and struct/data operations, keyed by lowercase name. */
export function xanT9cGtPmap(gt: unknown): unknown {
  return al_at(gt, 10n);
}

/** Insert every symbol in `syms` (lowercased) into map `acc` mapped to `val`. */
export function xanT9cPutSymKeys(syms: unknown, val: unknown, acc: unknown): unknown {
  if ((!pairp(syms))) {
    return acc;
  } else {
    return xanT9cPutSymKeys(tail(syms), val, mapPut(acc, xanT9cLc(head(syms)), val));
  }
}

/** True when any element of `xs` satisfies `xan-t9c-dynamic-ann-p`. */
export function xanT9cAnyListP(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xanT9cDynamicAnnP(head(xs)))) {
    return true;
  } else {
    return xanT9cAnyListP(tail(xs));
  }
}

/** Identifies dynamic slots for the tag-only fallback. xat9-audit checks structural compatibility first. */
export function xanT9cDynamicAnnP(ann: unknown): unknown {
  if ((symbolp(ann) && (!(ann === null)) && al_equal(xanT9cLc(ann), "any"))) {
    return true;
  } else if ((!(pairp(ann) && al_truthy(xanProperListP(ann)) && symbolp(head(ann)) && (!(head(ann) === null))))) {
    return null;
  } else {
    const h = xanT9cLc(head(ann));
    const n = xanProperListLen(ann);
    if (((n === 2n) &&
      (al_equal(h, "list") || al_equal(h, "vec") || al_equal(h, "pvec") || al_equal(h, "?")))) {
      return xanT9cDynamicAnnP(nth(1n, ann));
    } else if (((n === 3n) && al_equal(h, "vec") && numberp(nth(2n, ann)))) {
      return xanT9cDynamicAnnP(nth(1n, ann));
    } else if (((n === 3n) && (al_equal(h, "pair") || al_equal(h, "map")))) {
      return (al_truthy(xanT9cDynamicAnnP(nth(1n, ann))) ? xanT9cDynamicAnnP(nth(2n, ann)) : null);
    } else if (((n >= 3n) && (al_equal(h, "fn") || al_equal(h, "function")))) {
      return xanT9cDynamicAnnP(nth(2n, ann));
    } else if (al_equal(h, "or")) {
      return xanT9cAnyListP(tail(ann));
    } else {
      return null;
    }
  }
}

/** True when every caller type variable in `tvs` appears in `allowed`. */
export function xanT9cTvsSubsetP(tvs: unknown, allowed: unknown): unknown {
  if ((tvs === null)) {
    return true;
  } else if ((!(al_truthy(xanTypeMemberP(head(tvs), allowed))))) {
    return null;
  } else {
    return xanT9cTvsSubsetP(tail(tvs), allowed);
  }
}

/** Lowercase name list of type-variable symbols `gtvs`. */
export function xanT9cTvsLc(gtvs: unknown, acc: unknown): unknown {
  if ((!pairp(gtvs))) {
    return acc;
  } else {
    return xanT9cTvsLc(tail(gtvs), cons(xanT9cLc(head(gtvs)), acc));
  }
}

/** True when symbol `s` matches one of the type-variable symbols in `gtvs` (case-insensitively). */
export function xanT9cSymMemLcP(s: unknown, gtvs: unknown): unknown {
  return xanTypeMemberP(xanT9cLc(s), xanT9cTvsLc(gtvs, null));
}

/** Checks a list of join-branch expressions `es`, returning `t` if they mix a caller-TV branch with a non-nil concrete branch. */
export function xanT9cMixedArmsP(es: unknown, tvenv: unknown, gt: unknown, hasTv: unknown, hasConc: unknown): unknown {
  if ((al_truthy(hasTv) && al_truthy(hasConc))) {
    return true;
  } else if ((!pairp(es))) {
    return null;
  } else {
    const arm = head(es);
    if (al_truthy(xanT9cMixedJoinP(arm, tvenv, gt))) {
      return true;
    } else {
      const tvs = xanT9cTvsOf(arm, tvenv, gt);
      const nt = (al_truthy(hasTv) ? hasTv : al_bool((!(tvs === null))));
      const nc = (al_truthy(hasConc) ? hasConc : (al_bool((tvs === null)) && al_bool((!(arm === null)))));
      return xanT9cMixedArmsP(tail(es), tvenv, gt, nt, nc);
    }
  }
}

/** Extracts result expressions from `cond` clauses for gradual-join and return checks. */
export function xanT9cCondResults(cls: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return reverse(acc);
  } else {
    const c = head(cls);
    const r = ((pairp(c) && al_truthy(xanProperListP(c))) ? xanT9cLastExpr(c) : null);
    return xanT9cCondResults(tail(cls), (pairp(c) ? cons(r, acc) : acc));
  }
}

/** Extracts body result expressions from `case` clauses for gradual-join and return checks. */
export function xanT9cCaseResults(cls: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return reverse(acc);
  } else {
    const c = head(cls);
    const r = ((pairp(c) && al_truthy(xanProperListP(c)) && pairp(tail(c))) ? xanT9cLastExpr(tail(c)) : null);
    return xanT9cCaseResults(tail(cls), ((pairp(c) && pairp(tail(c))) ? cons(r, acc) : acc));
  }
}

/** Detects a gradual match join using each arm's own pattern bindings. */
export function xanT9cMixedMatchP(cls: unknown, stags: unknown, tvenv: unknown, gt: unknown, hasTv: unknown, hasConc: unknown): unknown {
  if ((al_truthy(hasTv) && al_truthy(hasConc))) {
    return true;
  } else if ((!pairp(cls))) {
    return null;
  } else {
    const c = head(cls);
    if ((!(pairp(c) && pairp(tail(c))))) {
      return xanT9cMixedMatchP(tail(cls), stags, tvenv, gt, hasTv, hasConc);
    } else {
      const ntv = xanT9cTagPat(head(c), stags, tvenv);
      const r = xanT9cLastExpr(tail(c));
      const tagged = al_bool((!(xanT9cTvsOf(r, ntv, gt) === null)));
      return al_or(
        xanT9cMixedJoinP(r, ntv, gt),
        () => xanT9cMixedMatchP(tail(cls), stags, tvenv, gt, (al_truthy(hasTv) ? hasTv : tagged), (al_truthy(hasConc) ? hasConc : al_bool((!al_truthy(tagged)))))
      );
    }
  }
}

/** True when a `cond` clause list includes a `t`, `else`, or `otherwise` catch-all arm. */
export function xanT9cCondHasDefP(cls: unknown): unknown {
  if ((!pairp(cls))) {
    return null;
  } else {
    const c = head(cls);
    if ((pairp(c) &&
      symbolp(head(c)) &&
      (al_eq(head(c), true) || al_eq(head(c), sym("else")) || al_eq(head(c), sym("otherwise"))))) {
      return true;
    } else {
      return xanT9cCondHasDefP(tail(cls));
    }
  }
}

/** True when a `case` clause list includes an `else` or `t` default arm with a body. */
export function xanT9cCaseHasDefP(cls: unknown): unknown {
  if ((!pairp(cls))) {
    return null;
  } else {
    const c = head(cls);
    if ((pairp(c) &&
      pairp(tail(c)) &&
      symbolp(head(c)) &&
      (al_eq(head(c), sym("else")) || al_eq(head(c), true)))) {
      return true;
    } else {
      return xanT9cCaseHasDefP(tail(cls));
    }
  }
}

/** True when expanded parameter annotation `epty` is a function type or nullable function type. */
export function xanT9cFnSlotP(epty: unknown): unknown {
  return al_or(
    xat9FnTypeP(epty),
    () => (
      pairp(epty)
        ? (
          al_eq(head(epty), sym("?"))
            ? (pairp(tail(epty)) ? xat9FnTypeP(head(tail(epty))) : null)
            : null
        )
        : null
    )
  );
}

/** True when `arg` is a gradual join that the compiler accepts at `epty` (never a tail-lambda join at a fn slot). */
export function xanT9cArgMixedOkP(epty: unknown, arg: unknown, tvenv: unknown, gt: unknown): unknown {
  return (
    al_truthy(xanT9cMixedJoinP(arg, tvenv, gt))
      ? al_bool((!(al_truthy(xanT9cFnSlotP(epty)) && al_truthy(xat9TailLambdaP(arg)))))
      : null
  );
}

/** True when `xat9-type` infers a definite, caller-TV-free type for `e` under `xenv`. */
export function xanT9cGradualP(e: unknown, xenv: unknown, xctx: unknown): unknown {
  return xat9GradualFreeP(e, xenv, al_at(xctx, 1n), al_at(xctx, 0n));
}

/**
 * True when `arg` is a gradual-join form (`if`, `cond`, `case`, `or`, nested `if`, or wrapper) mixing a caller-TV
 * branch with a non-nil concrete branch, so the compiler infers `any` at a plain callee parameter.
 */
export function xanT9cMixedJoinP(arg: unknown, tvenv: unknown, gt: unknown): unknown {
  if ((!(pairp(arg) && al_truthy(xanProperListP(arg)) && symbolp(head(arg)) && (!(head(arg) === null))))) {
    return null;
  } else {
    const hn = xanT9cLc(head(arg));
    const n = xanProperListLen(arg);
    if ((al_equal(hn, "if") && (n === 4n))) {
      const a = nth(2n, arg);
      const b = nth(3n, arg);
      if (((a === null) || (b === null))) {
        return al_bool((!(xanT9cTvsOf((al_truthy(a) ? a : b), tvenv, gt) === null)));
      } else {
        return xanT9cMixedArmsP([a, b], tvenv, gt, null, null);
      }
    } else if (al_equal(hn, "cond")) {
      return (
        (!al_truthy(xanT9cCondHasDefP(tail(arg))))
          ? true
          : xanT9cMixedArmsP(xanT9cCondResults(tail(arg), null), tvenv, gt, null, null)
      );
    } else if ((al_equal(hn, "case") && (n >= 2n))) {
      return (
        (!al_truthy(xanT9cCaseHasDefP(tail(tail(arg)))))
          ? true
          : xanT9cMixedArmsP(xanT9cCaseResults(tail(tail(arg)), null), tvenv, gt, null, null)
      );
    } else if ((al_equal(hn, "match") && (n >= 2n))) {
      return xanT9cMixedMatchP(tail(tail(arg)), xanT9cTvsOf(head(tail(arg)), tvenv, gt), tvenv, gt, null, null);
    } else if (al_equal(hn, "or")) {
      return xanT9cMixedArmsP(tail(arg), tvenv, gt, null, null);
    } else if (((al_equal(hn, "progn") || al_equal(hn, "with-arena")) && pairp(tail(arg)))) {
      return xanT9cMixedJoinP(xanT9cLastExpr(tail(arg)), tvenv, gt);
    } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
      (n >= 3n) &&
      al_truthy(xanProperListP(head(tail(arg)))))) {
      return xanT9cMixedJoinP(xanT9cLastExpr(tail(tail(arg))), xanT9cTvsBinds(head(tail(arg)), al_equal(hn, "let*"), tvenv, tvenv, gt), gt);
    } else {
      return null;
    }
  }
}

/** Builtins whose operands require a concrete numeric or string type and reject a caller type variable. */
export function xanT9cOperandOpP(hlc: unknown): unknown {
  return (
    al_equal(hlc, "fx+")
      ? true
      : (
        al_equal(hlc, "fx-")
          ? true
          : (
            al_equal(hlc, "fx*")
              ? true
              : (
                al_equal(hlc, "fxand")
                  ? true
                  : (
                    al_equal(hlc, "fxor")
                      ? true
                      : (
                        al_equal(hlc, "fxxor")
                          ? true
                          : (
                            al_equal(hlc, "fxshl")
                              ? true
                              : (
                                al_equal(hlc, "fxshr")
                                  ? true
                                  : (
                                    al_equal(hlc, "fx=")
                                      ? true
                                      : (
                                        al_equal(hlc, "fx<")
                                          ? true
                                          : (
                                            al_equal(hlc, "fx>")
                                              ? true
                                              : (
                                                al_equal(hlc, "fx<=")
                                                  ? true
                                                  : (
                                                    al_equal(hlc, "fx>=")
                                                      ? true
                                                      : (
                                                        al_equal(hlc, "+")
                                                          ? true
                                                          : (
                                                            al_equal(hlc, "-")
                                                              ? true
                                                              : (
                                                                al_equal(hlc, "*")
                                                                  ? true
                                                                  : (
                                                                    al_equal(hlc, "<")
                                                                      ? true
                                                                      : (
                                                                        al_equal(hlc, ">")
                                                                          ? true
                                                                          : (
                                                                            al_equal(hlc, "<=")
                                                                              ? true
                                                                              : (
                                                                                al_equal(hlc, ">=")
                                                                                  ? true
                                                                                  : (
                                                                                    al_equal(hlc, "cat")
                                                                                      ? true
                                                                                      : (
                                                                                        al_equal(hlc, "string-append")
                                                                                          ? true
                                                                                          : (al_equal(hlc, "string-length") ? true : xat9NumericOpP(hlc))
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

/** Parameter-type list of one plain def or struct/data field list, preserving each declared type (or nil if untyped). */
export function xanT9cPmapParams(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    return xanT9cPmapParams(tail(ps), cons(xanT9cParamType(head(ps)), acc));
  }
}

/** Record struct constructor/accessor/updater parameter types into `acc`. */
export function xanT9cPmapSfields(nlc: unknown, self: unknown, fs: unknown, acc: unknown): unknown {
  if ((!pairp(fs))) {
    return acc;
  } else {
    const fd = head(fs);
    const ok = (pairp(fd) && (pairp(tail(fd)) && (symbolp(head(fd)) && al_bool((!(head(fd) === null))))));
    const fnm = (al_truthy(ok) ? xanT9cLc(head(fd)) : "");
    return xanT9cPmapSfields(nlc, self, tail(fs), (
      (!al_truthy(ok))
        ? acc
        : mapPut(mapPut(acc, (nlc + "-" + fnm), [self]), (nlc + "-with-" + fnm), [self, nth(1n, fd)])
    ));
  }
}

/** Record data variant constructor and field-accessor parameter types into `acc`. */
export function xanT9cPmapVfields(vlc: unknown, self: unknown, fs: unknown, acc: unknown): unknown {
  if ((!pairp(fs))) {
    return acc;
  } else {
    const fd = head(fs);
    const ok = (pairp(fd) && (pairp(tail(fd)) && (symbolp(head(fd)) && al_bool((!(head(fd) === null))))));
    return xanT9cPmapVfields(vlc, self, tail(fs), ((!al_truthy(ok)) ? acc : mapPut(acc, (vlc + "-" + xanT9cLc(head(fd))), [self])));
  }
}

/** Walk all variants of a `data` declaration into the plain parameter-type table. */
export function xanT9cPmapVars(self: unknown, vars: unknown, acc: unknown): unknown {
  if ((!pairp(vars))) {
    return acc;
  } else {
    const v = head(vars);
    return xanT9cPmapVars(self, tail(vars), (
      (pairp(v) && symbolp(head(v)) && (!(head(v) === null)))
        ? (() => {
          const vlc = xanT9cLc(head(v));
          return xanT9cPmapVfields(vlc, self, tail(v), mapPut(acc, vlc, xanT9cPmapParams(tail(v), null)));
        })()
        : acc
    ));
  }
}

/**
 * Collect declared parameter-type lists of plain (non-parameterized) defs and struct/data operations (including
 * module-flattened `mod__make-S` constructors) so a generic body cannot pass a caller TV to a concrete parameter.
 */
export function xanT9cPmap(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    const ok = (pairp(f) ? (al_truthy(xanProperListP(f)) ? (symbolp(head(f)) && pairp(tail(f))) : null) : null);
    const hd = (al_truthy(ok) ? head(f) : null);
    const hdr = (al_truthy(ok) ? head(tail(f)) : null);
    if ((!al_truthy(ok))) {
      return xanT9cPmap(tail(forms), acc);
    } else if ((al_truthy(xanDefHeadP(hd)) &&
      symbolp(hdr) &&
      (!(hdr === null)) &&
      (!(al_eq(hdr, true))) &&
      (xanProperListLen(f) >= 4n) &&
      al_truthy(xanProperListP(nth(2n, f))))) {
      return xanT9cPmap(tail(forms), mapPut(acc, xanT9cLc(hdr), xanT9cPmapParams(nth(2n, f), null)));
    } else if (((al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct"))) &&
      symbolp(hdr) &&
      (!(hdr === null)) &&
      (!(al_eq(hdr, true))))) {
      const nlc = xanT9cLc(hdr);
      const fps = xanT9cPmapParams(tail(tail(f)), null);
      return xanT9cPmap(tail(forms), xanT9cPmapSfields(nlc, hdr, tail(tail(f)), xanT9cPutSymKeys(xanStructMakeSyms(hdr), fps, acc)));
    } else if ((al_eq(hd, sym("data")) && symbolp(hdr) && (!(hdr === null)) && (!(al_eq(hdr, true))))) {
      return xanT9cPmap(tail(forms), xanT9cPmapVars(hdr, tail(tail(f)), acc));
    } else {
      return xanT9cPmap(tail(forms), acc);
    }
  }
}

/** Record lowercase local binder names from parameter list `ps` into `locs`. */
export function xanT9cAddLocals(ps: unknown, locs: unknown): unknown {
  if ((!pairp(ps))) {
    return locs;
  } else {
    const p = head(ps);
    const nm = ((pairp(p) && symbolp(head(p)) && (!(head(p) === null))) ? head(p) : ((symbolp(p) && (!(p === null))) ? p : null));
    return xanT9cAddLocals(tail(ps), ((nm === null) ? locs : mapPut(locs, xanT9cLc(nm), true)));
  }
}

/** Record lowercase symbol names from pattern tree `pat` into `locs`. */
export function xanT9cAddPatLocals(pat: unknown, locs: unknown): unknown {
  if ((symbolp(pat) && (!(pat === null)) && (!(al_eq(pat, true))))) {
    return mapPut(locs, xanT9cLc(pat), true);
  } else if (pairp(pat)) {
    return xanT9cAddPatLocals(tail(pat), xanT9cAddPatLocals(head(pat), locs));
  } else {
    return locs;
  }
}

/** Remove pattern variable names in `pat` from map `env`. */
export function xanT9cDropPatEnv(pat: unknown, env: unknown): unknown {
  if ((symbolp(pat) && (!(pat === null)) && (!(al_eq(pat, true))))) {
    return mapDel(env, xanT9cLc(pat));
  } else if (pairp(pat)) {
    return xanT9cDropPatEnv(tail(pat), xanT9cDropPatEnv(head(pat), env));
  } else {
    return env;
  }
}

/** Check arguments of a call to a plain def/lambda/struct/data op against concrete params. */
export function xanT9cRawCheckPargs(hn: unknown, ps: unknown, args: unknown, tvenv: unknown, xenv: unknown, xctx: unknown, gt: unknown, ctx: unknown): unknown {
  if (((ps === null) || (args === null))) {
    return cons(true, null);
  } else {
    const epty = xat9ExpandAnn(head(ps), al_at(gt, 11n), new Map());
    if (al_eq(epty, sym("__xat9_budget_err"))) {
      return cons(null, "Type alias expansion size limit exceeded");
    } else if (((!(head(ps) === null)) &&
      (!al_truthy(xanT9cDynamicAnnP(epty))) &&
      (!(xanT9cTvsOf(head(args), tvenv, gt) === null)) &&
      (!(al_truthy(xat9SlotOkP(epty, head(args), xenv, al_at(xctx, 0n))) &&
        (!(al_truthy(xanT9cFnSlotP(epty)) && al_truthy(xat9TailLambdaP(head(args))))))) &&
      (!(al_truthy(xanT9cArgMixedOkP(epty, head(args), tvenv, gt)))))) {
      return cons(
        null,
        ("Unconstrained caller type variable passed to concrete parameter of " + (hn + (" in " + ctx)))
      );
    } else {
      return xanT9cRawCheckPargs(hn, tail(ps), tail(args), tvenv, xenv, xctx, gt, ctx);
    }
  }
}

/** Reject any operand carrying a caller type variable at an operand-typed numeric or string builtin. */
export function xanT9cRawCheckOpArgs(hn: unknown, args: unknown, tvenv: unknown, xenv: unknown, xctx: unknown, gt: unknown, ctx: unknown): unknown {
  if ((args === null)) {
    return cons(true, null);
  } else if (((!(xanT9cTvsOf(head(args), tvenv, gt) === null)) &&
    (!(al_truthy(xanT9cGradualP(head(args), xenv, xctx)))))) {
    return cons(null, ("Unconstrained caller type variable passed to " + (hn + (" in " + ctx))));
  } else {
    return xanT9cRawCheckOpArgs(hn, tail(args), tvenv, xenv, xctx, gt, ctx);
  }
}

/** Check typed binders of `bind` / `mv-let` against their producer values, refusing concrete relabeling. */
export function xanT9cRawCheckBindPs(ps: unknown, vs: unknown, prod: unknown, ptvs: unknown, gtvs: unknown, tvenv: unknown, xenv: unknown, xctx: unknown, gt: unknown, ctx: unknown): unknown {
  if ((!pairp(ps))) {
    return cons(true, null);
  } else {
    const p = head(ps);
    const typed = (
      pairp(p)
        ? (
          al_truthy(xanProperListP(p))
            ? (al_bool((xanProperListLen(p) === 2n)) && symbolp(head(p)))
            : null
        )
        : null
    );
    const dty = (al_truthy(typed) ? xat9ExpandAnn(nth(1n, p), al_at(gt, 11n), al_at(xctx, 1n)) : null);
    const vexpr = (pairp(vs) ? head(vs) : prod);
    const itvs = ((vs === null) ? ptvs : (pairp(vs) ? xanT9cTvsOf(head(vs), tvenv, gt) : null));
    if (al_eq(dty, sym("__xat9_budget_err"))) {
      return cons(null, "Type alias expansion size limit exceeded");
    } else if ((al_truthy(typed) &&
      (!al_truthy(xanT9cDynamicAnnP(dty))) &&
      (!(al_truthy(xanT9cTvsSubsetP(itvs, xanT9cTyTvs(dty, gtvs, null))))) &&
      (!(al_truthy(xat9SlotOkP(dty, vexpr, xenv, al_at(xctx, 0n))) &&
        (!(al_truthy(xanT9cFnSlotP(dty)) && al_truthy(xat9TailLambdaP(vexpr)))))))) {
      return cons(null, ("Unconstrained typed bind relabels caller type variable in " + ctx));
    } else {
      return xanT9cRawCheckBindPs(tail(ps), (pairp(vs) ? tail(vs) : null), prod, ptvs, gtvs, tvenv, xenv, xctx, gt, ctx);
    }
  }
}

/**
 * Walk raw (pre-substitution) let/let* /par-let bindings inside a constrained generic body, refusing typed binders
 * that relabel a caller type variable to an incompatible type.
 */
export function xanT9cRawCheckBinds(bs: unknown, seq: unknown, itv: unknown, ctv: unknown, iloc: unknown, cloc: unknown, ix: unknown, cx: unknown, xctx: unknown, gtvs: unknown, gt: unknown, ctx: unknown): unknown {
  if ((bs === null)) {
    return cons(true, [ctv, cloc, cx]);
  } else {
    const b = head(bs);
    const ut = (al_truthy(seq) ? ctv : itv);
    const ul = (al_truthy(seq) ? cloc : iloc);
    const ux = (al_truthy(seq) ? cx : ix);
    if ((!(pairp(b) && al_truthy(xanProperListP(b)) && (xanProperListLen(b) === 2n)))) {
      return xanT9cRawCheckBinds(tail(bs), seq, itv, ctv, iloc, cloc, ix, cx, xctx, gtvs, gt, ctx);
    } else {
      const ir = xanT9cRawCheckExpr(nth(1n, b), ut, ul, ux, xctx, gtvs, gt, ctx);
      if ((head(ir) === null)) {
        return ir;
      } else {
        const bv = head(b);
        const typed = (
          pairp(bv)
            ? (
              al_truthy(xanProperListP(bv))
                ? (al_bool((xanProperListLen(bv) === 2n)) && symbolp(head(bv)))
                : null
            )
            : null
        );
        const nm = (al_truthy(typed) ? head(bv) : bv);
        const dty = (al_truthy(typed) ? xat9ExpandAnn(nth(1n, bv), al_at(gt, 11n), al_at(xctx, 1n)) : null);
        const itvs = xanT9cTvsOf(nth(1n, b), ut, gt);
        if (al_eq(dty, sym("__xat9_budget_err"))) {
          return cons(null, "Type alias expansion size limit exceeded");
        } else if ((al_truthy(typed) &&
          (!al_truthy(xanT9cDynamicAnnP(dty))) &&
          (!(al_truthy(xanT9cTvsSubsetP(itvs, xanT9cTyTvs(dty, gtvs, null))))) &&
          (!(al_truthy(xat9SlotOkP(dty, nth(1n, b), ux, al_at(xctx, 0n))) &&
            (!(al_truthy(xanT9cFnSlotP(dty)) && al_truthy(xat9TailLambdaP(nth(1n, b))))))))) {
          return cons(null, ("Unconstrained typed let binding relabels caller type variable in " + ctx));
        } else {
          const rty = xat9Type(nth(1n, b), ux, al_at(xctx, 0n));
          if (al_truthy(xat9BudgetErrMsg(rty))) {
            return cons(null, xat9BudgetErrMsg(rty));
          } else {
            const ntv = ((!symbolp(nm)) ? ctv : ((itvs === null) ? mapDel(ctv, xanT9cLc(nm)) : mapPut(ctv, xanT9cLc(nm), itvs)));
            const nloc = (symbolp(nm) ? mapPut(cloc, xanT9cLc(nm), true) : cloc);
            const nx = xat9LetBindOne(bv, rty, cx, al_at(xctx, 0n), al_at(xctx, 1n));
            return xanT9cRawCheckBinds(tail(bs), seq, itv, ntv, iloc, nloc, ix, nx, xctx, gtvs, gt, ctx);
          }
        }
      }
    }
  }
}

/** Walk a list of raw expressions inside a constrained generic body. */
export function xanT9cRawCheckItems(es: unknown, tvenv: unknown, locs: unknown, xenv: unknown, xctx: unknown, gtvs: unknown, gt: unknown, ctx: unknown): unknown {
  if ((es === null)) {
    return cons(true, null);
  } else {
    const r = xanT9cRawCheckExpr(head(es), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    if ((head(r) === null)) {
      return r;
    } else {
      return xanT9cRawCheckItems(tail(es), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    }
  }
}

/** Walk raw match clauses inside a constrained generic body, tagging pattern binders with the scrutinee's TVs. */
export function xanT9cRawCheckMatch(cls: unknown, stags: unknown, sty: unknown, tvenv: unknown, locs: unknown, xenv: unknown, xctx: unknown, gtvs: unknown, gt: unknown, ctx: unknown): unknown {
  if ((cls === null)) {
    return cons(true, null);
  } else {
    const c = head(cls);
    if ((!(pairp(c) && al_truthy(xanProperListP(c)) && pairp(tail(c))))) {
      return xanT9cRawCheckMatch(tail(cls), stags, sty, tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    } else {
      const r = xanT9cRawCheckItems(tail(c), xanT9cTagPat(head(c), stags, tvenv), xanT9cAddPatLocals(head(c), locs), xat9PatternTypes(head(c), sty, xenv, al_at(xctx, 0n)), xctx, gtvs, gt, ctx);
      if ((head(r) === null)) {
        return r;
      } else {
        return xanT9cRawCheckMatch(tail(cls), stags, sty, tvenv, locs, xenv, xctx, gtvs, gt, ctx);
      }
    }
  }
}

/** Walk raw case clauses inside a constrained generic body, skipping literal keys. */
export function xanT9cRawCheckCase(cls: unknown, tvenv: unknown, locs: unknown, xenv: unknown, xctx: unknown, gtvs: unknown, gt: unknown, ctx: unknown): unknown {
  if ((cls === null)) {
    return cons(true, null);
  } else {
    const c = head(cls);
    if ((!(pairp(c) && al_truthy(xanProperListP(c)) && pairp(tail(c))))) {
      return xanT9cRawCheckCase(tail(cls), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    } else {
      const r = xanT9cRawCheckItems(tail(c), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
      if ((head(r) === null)) {
        return r;
      } else {
        return xanT9cRawCheckCase(tail(cls), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
      }
    }
  }
}

/** Walk raw cond clauses while threading flow narrowing into `xenv`. */
export function xanT9cRawCheckCond(cls: unknown, tvenv: unknown, locs: unknown, xenv: unknown, xctx: unknown, gtvs: unknown, gt: unknown, ctx: unknown): unknown {
  if ((cls === null)) {
    return cons(true, null);
  } else {
    const c = head(cls);
    if ((!(pairp(c) && al_truthy(xanProperListP(c))))) {
      return xanT9cRawCheckCond(tail(cls), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    } else {
      const tr = xanT9cRawCheckExpr(head(c), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
      if ((head(tr) === null)) {
        return tr;
      } else {
        const br = xanT9cRawCheckItems(tail(c), tvenv, locs, xat9Narrow(head(c), true, xenv, al_at(xctx, 0n)), xctx, gtvs, gt, ctx);
        if ((head(br) === null)) {
          return br;
        } else {
          return xanT9cRawCheckCond(tail(cls), tvenv, locs, xat9Narrow(head(c), null, xenv, al_at(xctx, 0n)), xctx, gtvs, gt, ctx);
        }
      }
    }
  }
}

/** Check a direct lambda call `((lambda ps ...) args...)` or ordinary non-symbol-headed form. */
export function xanT9cRawCheckNonSym(e: unknown, tvenv: unknown, locs: unknown, xenv: unknown, xctx: unknown, gtvs: unknown, gt: unknown, ctx: unknown): unknown {
  const hd = head(e);
  const isLam = (
    pairp(hd)
      ? (
        al_truthy(xanProperListP(hd))
          ? (
            (xanProperListLen(hd) >= 3n)
              ? (al_eq(head(hd), sym("lambda")) ? xanProperListP(head(tail(hd))) : null)
              : null
          )
          : null
      )
      : null
  );
  const lr = (
    al_truthy(isLam)
      ? xanT9cRawCheckPargs("lambda", xanT9cPmapParams(head(tail(hd)), null), tail(e), tvenv, xenv, xctx, gt, ctx)
      : cons(true, null)
  );
  if ((head(lr) === null)) {
    return lr;
  } else {
    return xanT9cRawCheckItems(e, tvenv, locs, xenv, xctx, gtvs, gt, ctx);
  }
}

/**
 * Pre-substitution audit of one raw expression inside a constrained generic body: refuses typed let/bind
 * relabeling, operand-typed builtin misuse, and concrete-parameter calls on caller type variables.
 */
export function xanT9cRawCheckExpr(e: unknown, tvenv: unknown, locs: unknown, xenv: unknown, xctx: unknown, gtvs: unknown, gt: unknown, ctx: unknown): unknown {
  if ((!pairp(e))) {
    return cons(true, null);
  } else if ((!al_truthy(xanProperListP(e)))) {
    return cons(true, null);
  } else if ((!symbolp(head(e)))) {
    return xanT9cRawCheckNonSym(e, tvenv, locs, xenv, xctx, gtvs, gt, ctx);
  } else if ((al_eq(head(e), sym("quote")) ||
    al_eq(head(e), sym("__xa_vec_lit")) ||
    al_eq(head(e), sym("__xan_float")))) {
    return cons(true, null);
  } else if ((al_eq(head(e), sym("if")) && (xanProperListLen(e) >= 3n))) {
    const cr = xanT9cRawCheckExpr(head(tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    if ((head(cr) === null)) {
      return cr;
    } else {
      const tr = xanT9cRawCheckExpr(nth(2n, e), tvenv, locs, xat9Narrow(head(tail(e)), true, xenv, al_at(xctx, 0n)), xctx, gtvs, gt, ctx);
      if (((head(tr) === null) || (xanProperListLen(e) < 4n))) {
        return tr;
      } else {
        return xanT9cRawCheckExpr(nth(3n, e), tvenv, locs, xat9Narrow(head(tail(e)), null, xenv, al_at(xctx, 0n)), xctx, gtvs, gt, ctx);
      }
    }
  } else if (((al_eq(head(e), sym("when")) || al_eq(head(e), sym("unless"))) && (xanProperListLen(e) >= 2n))) {
    const cr = xanT9cRawCheckExpr(head(tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    if ((head(cr) === null)) {
      return cr;
    } else {
      return xanT9cRawCheckItems(tail(tail(e)), tvenv, locs, xat9Narrow(head(tail(e)), al_eq(head(e), sym("when")), xenv, al_at(xctx, 0n)), xctx, gtvs, gt, ctx);
    }
  } else if (al_eq(head(e), sym("cond"))) {
    return xanT9cRawCheckCond(tail(e), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
  } else if (((al_eq(head(e), sym("let")) || al_eq(head(e), sym("let*")) || al_eq(head(e), sym("par-let"))) &&
    (xanProperListLen(e) >= 3n) &&
    al_truthy(xanProperListP(head(tail(e)))))) {
    const br = xanT9cRawCheckBinds(head(tail(e)), al_eq(head(e), sym("let*")), tvenv, tvenv, locs, locs, xenv, xenv, xctx, gtvs, gt, ctx);
    if ((head(br) === null)) {
      return br;
    } else {
      return xanT9cRawCheckItems(tail(tail(e)), al_at(tail(br), 0n), al_at(tail(br), 1n), al_at(tail(br), 2n), xctx, gtvs, gt, ctx);
    }
  } else if (((al_eq(head(e), sym("bind")) || al_eq(head(e), sym("mv-let"))) &&
    (xanProperListLen(e) >= 4n) &&
    al_truthy(xanProperListP(head(tail(e)))))) {
    const ps = head(tail(e));
    const prod = nth(2n, e);
    const vs = (
      (pairp(prod) && al_truthy(xanProperListP(prod)) && al_eq(head(prod), sym("values")))
        ? tail(prod)
        : null
    );
    const ptvs = xanT9cTvsOf(prod, tvenv, gt);
    const base = xanT9cDropParams(ps, tvenv);
    const ntv = ((vs === null) ? xanT9cTvsBindAll(ps, ptvs, base) : xanT9cTvsBindVals(ps, vs, tvenv, base, gt));
    const nloc = xanT9cAddLocals(ps, locs);
    const vts = xat9ValuesTypes(prod, xenv, al_at(xctx, 0n));
    const pr = (
      al_truthy(xat9BudgetErrMsg(vts))
        ? cons(null, xat9BudgetErrMsg(vts))
        : xanT9cRawCheckExpr(prod, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
    );
    if ((head(pr) === null)) {
      return pr;
    } else {
      const cr = xanT9cRawCheckBindPs(ps, vs, prod, ptvs, gtvs, tvenv, xenv, xctx, gt, ctx);
      if ((head(cr) === null)) {
        return cr;
      } else {
        return xanT9cRawCheckItems(tail(tail(tail(e))), ntv, nloc, xat9BindTypes(ps, vts, xenv, al_at(xctx, 0n), al_at(xctx, 1n)), xctx, gtvs, gt, ctx);
      }
    }
  } else if ((al_eq(head(e), sym("lambda")) &&
    (xanProperListLen(e) >= 3n) &&
    al_truthy(xanProperListP(head(tail(e)))))) {
    return xanT9cRawCheckItems(tail(tail(e)), xanT9cDropParams(head(tail(e)), tvenv), xanT9cAddLocals(head(tail(e)), locs), xat9BindTypes(head(tail(e)), null, xenv, al_at(xctx, 0n), al_at(xctx, 1n)), xctx, gtvs, gt, ctx);
  } else if (((al_eq(head(e), sym("match")) || al_eq(head(e), sym("recv-match"))) &&
    (xanProperListLen(e) >= 2n))) {
    const sr = xanT9cRawCheckExpr(head(tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    if ((head(sr) === null)) {
      return sr;
    } else {
      const sty = (al_eq(head(e), sym("match")) ? xat9Type(head(tail(e)), xenv, al_at(xctx, 0n)) : null);
      if (al_truthy(xat9BudgetErrMsg(sty))) {
        return cons(null, xat9BudgetErrMsg(sty));
      } else {
        return xanT9cRawCheckMatch(tail(tail(e)), (al_eq(head(e), sym("match")) ? xanT9cTvsOf(head(tail(e)), tvenv, gt) : null), sty, tvenv, locs, xenv, xctx, gtvs, gt, ctx);
      }
    }
  } else if ((al_eq(head(e), sym("case")) && (xanProperListLen(e) >= 2n))) {
    const sr = xanT9cRawCheckExpr(head(tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    if ((head(sr) === null)) {
      return sr;
    } else {
      return xanT9cRawCheckCase(tail(tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    }
  } else {
    const hlc = xanT9cLc(head(e));
    const pr = (locs.has(hlc) ? cons(true, null) : (xanT9cGtPmap(gt).has(hlc) ? xanT9cRawCheckPargs(hlc, (xanT9cGtPmap(gt).get(hlc) ?? null), tail(e), tvenv, xenv, xctx, gt, ctx) : (al_truthy(xanT9cOperandOpP(hlc)) ? xanT9cRawCheckOpArgs(hlc, tail(e), tvenv, xenv, xctx, gt, ctx) : cons(true, null))));
    if ((head(pr) === null)) {
      return pr;
    } else {
      return xanT9cRawCheckItems(tail(e), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    }
  }
}

/** Skip leading capability and contract clauses in a def tail to locate the body expression forms. */
export function xanT9cBodyExprs(es: unknown): unknown {
  if ((es === null)) {
    return null;
  } else if (al_truthy((() => {
    const e = head(es);
    return al_or(
      (symbolp(e) ? xanSymBangP(e) : null),
      () => (
        pairp(e)
          ? (
            al_truthy(xanProperListP(e))
              ? (
                symbolp(head(e))
                  ? al_or(
                    xanSymBangP(head(e)),
                    () => (() => {
                      const h = xanT9cLc(head(e));
                      return (al_equal(h, "requires") || (al_equal(h, "ensures") || al_equal(h, "decreases")));
                    })()
                  )
                  : null
              )
              : null
          )
          : null
      )
    );
  })())) {
    return xanT9cBodyExprs(tail(es));
  } else {
    return es;
  }
}

/** Seed known-concrete (non-TV, non-`any`) parameter names from generic parameter list `ps`. */
export function xanT9cParamCenv(ps: unknown, gtvs: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else {
    const p = head(ps);
    const nm = ((pairp(p) && symbolp(head(p)) && (!(head(p) === null))) ? head(p) : ((symbolp(p) && (!(p === null))) ? p : null));
    const pty = xanT9cParamType(p);
    const conc = (
      al_bool((!(nm === null))) &&
      (
        al_bool((!(pty === null))) &&
        (
          al_bool((!al_truthy(xanT9cDynamicAnnP(pty)))) &&
          al_bool((xanT9cTyTvs(pty, gtvs, null) === null))
        )
      )
    );
    return xanT9cParamCenv(tail(ps), gtvs, (al_truthy(conc) ? mapPut(acc, xanT9cLc(nm), true) : acc));
  }
}

/** Classify a TV-mentioning return type as `'bare`, `'opt`, `'list`, `'vec`, or nil if concrete arms are permitted. */
export function xanT9cRetTvKind(rawRet: unknown, gtvs: unknown): unknown {
  if ((symbolp(rawRet) && (!(rawRet === null)) && al_truthy(xanT9cSymMemLcP(rawRet, gtvs)))) {
    return sym("bare");
  } else if ((!(pairp(rawRet) &&
    al_truthy(xanProperListP(rawRet)) &&
    symbolp(head(rawRet)) &&
    (!(head(rawRet) === null))))) {
    return null;
  } else {
    const h = xanT9cLc(head(rawRet));
    const n = xanProperListLen(rawRet);
    if (((n === 2n) && al_equal(h, "?"))) {
      if ((!(xanT9cRetTvKind(nth(1n, rawRet), gtvs) === null))) {
        return sym("opt");
      } else {
        return null;
      }
    } else if (((n === 2n) && al_equal(h, "list"))) {
      if ((!(xanT9cRetTvKind(nth(1n, rawRet), gtvs) === null))) {
        return sym("list");
      } else {
        return null;
      }
    } else if ((((n === 2n) || (n === 3n)) && (al_equal(h, "vec") || al_equal(h, "pvec")))) {
      if ((!(xanT9cRetTvKind(nth(1n, rawRet), gtvs) === null))) {
        return sym("vec");
      } else {
        return null;
      }
    } else if (((n === 3n) && al_equal(h, "pair"))) {
      if (((!(xanT9cRetTvKind(nth(1n, rawRet), gtvs) === null)) ||
        (!(xanT9cRetTvKind(nth(2n, rawRet), gtvs) === null)))) {
        return sym("bare");
      } else {
        return null;
      }
    } else if (((n === 2n) && pairp(nth(1n, rawRet)))) {
      return xanT9cRetTvKind(head(rawRet), gtvs);
    } else {
      return null;
    }
  }
}

/** True for builtins that always return a concrete scalar type (i64/bool/str), never `any` or a caller TV. */
export function xanT9cConcBuiltinP(hlc: unknown): unknown {
  return al_or(
    xanT9cPolyScalarBuiltinP(hlc),
    () => al_or(
      xanT9cOperandOpP(hlc),
      () => (
        al_equal(hlc, "/") ||
        (al_equal(hlc, "mod") || (al_equal(hlc, "=") || al_equal(hlc, "char-code")))
      )
    )
  );
}

/** True when expression `e` (with no caller TVs) definitely has a concrete non-`any` static type. */
export function xanT9cExprConcreteP(e: unknown, tvenv: unknown, cenv: unknown, locs: unknown, gt: unknown): unknown {
  if ((e === null)) {
    return null;
  } else if ((numberp(e) || stringp(e) || al_eq(e, true))) {
    return true;
  } else if (symbolp(e)) {
    return al_map_get_or(cenv, xanT9cLc(e), null);
  } else if ((!(pairp(e) && al_truthy(xanProperListP(e)) && symbolp(head(e)) && (!(head(e) === null))))) {
    return null;
  } else {
    const hlc = xanT9cLc(head(e));
    if ((al_equal(hlc, "quote") || al_equal(hlc, "__xa_vec_lit") || al_equal(hlc, "__xan_float"))) {
      return true;
    } else if ((al_equal(hlc, "list") || al_equal(hlc, "vec"))) {
      return pairp(tail(e));
    } else if ((al_equal(hlc, "cons") ||
      al_equal(hlc, "tuple") ||
      al_equal(hlc, "map") ||
      al_equal(hlc, "make-map"))) {
      return true;
    } else if (((al_equal(hlc, "car") ||
        al_equal(hlc, "cdr") ||
        al_equal(hlc, "at") ||
        al_equal(hlc, "vec-ref")) &&
      pairp(tail(e)))) {
      return xanT9cExprConcreteP(head(tail(e)), tvenv, cenv, locs, gt);
    } else if ((al_equal(hlc, "nth") && pairp(tail(e)) && pairp(tail(tail(e))))) {
      return xanT9cExprConcreteP(nth(2n, e), tvenv, cenv, locs, gt);
    } else if (((al_equal(hlc, "progn") || al_equal(hlc, "with-arena")) && pairp(tail(e)))) {
      return xanT9cExprConcreteP(xanT9cLastExpr(tail(e)), tvenv, cenv, locs, gt);
    } else if (locs.has(hlc)) {
      return null;
    } else if (al_truthy(xanT9cConcBuiltinP(hlc))) {
      return true;
    } else if (xanT9cGtMmap(gt).has(hlc)) {
      const trec = (xanT9cGtTraits(gt).get((xanT9cGtMmap(gt).get(hlc) ?? null)) ?? null);
      const mrec = xanT9cFindMethod(al_at(trec, 2n), hlc);
      return (
        al_bool((!(mrec === null))) &&
        (
          al_bool((!(al_truthy(xanT9cDynamicAnnP(al_at(mrec, 2n)))))) &&
          al_bool((xanT9cTyTvs(al_at(mrec, 2n), [al_at(trec, 1n)], null) === null))
        )
      );
    } else if (xanT9cGtGmap(gt).has(hlc)) {
      const g = (xanT9cGtGmap(gt).get(hlc) ?? null);
      const gr = xanT9cGret(g, xanT9cGtMts(gt));
      return (
        al_bool((!(gr === null))) &&
        (
          al_bool((!al_truthy(xanT9cDynamicAnnP(gr)))) &&
          al_bool((xanT9cTyTvs(gr, al_at(g, 2n), null) === null))
        )
      );
    } else if (xanT9cGtRmap(gt).has(hlc)) {
      const rt = (xanT9cGtRmap(gt).get(hlc) ?? null);
      return (al_bool((!(rt === null))) && al_bool((!al_truthy(xanT9cDynamicAnnP(rt)))));
    } else {
      return null;
    }
  }
}

/** Thread `tvenv`, `cenv`, and `locs` through `let`/`let*`/`par-let` bindings for return-position checks. */
export function xanT9cRetBinds(bs: unknown, seq: unknown, itv: unknown, ctv: unknown, ic: unknown, cc: unknown, iloc: unknown, cloc: unknown, gtvs: unknown, gt: unknown): unknown {
  if ((!pairp(bs))) {
    return [ctv, cc, cloc];
  } else {
    const b = head(bs);
    const ut = (al_truthy(seq) ? ctv : itv);
    const uc = (al_truthy(seq) ? cc : ic);
    const ul = (al_truthy(seq) ? cloc : iloc);
    if ((!(pairp(b) && al_truthy(xanProperListP(b)) && (xanProperListLen(b) === 2n)))) {
      return xanT9cRetBinds(tail(bs), seq, itv, ctv, ic, cc, iloc, cloc, gtvs, gt);
    } else {
      const bv = head(b);
      const typed = (
        pairp(bv)
          ? (
            al_truthy(xanProperListP(bv))
              ? (al_bool((xanProperListLen(bv) === 2n)) && symbolp(head(bv)))
              : null
          )
          : null
      );
      const nm = (al_truthy(typed) ? head(bv) : bv);
      const dty = (
        al_truthy(typed)
          ? xat9ExpandAnn(nth(1n, bv), al_at(gt, 11n), xat9Vars(gtvs, new Map()))
          : null
      );
      const itvs = xanT9cTvsOf(nth(1n, b), ut, gt);
      const iconc = (
        (al_truthy(typed) && (!(dty === null)) && (!(al_eq(dty, sym("any")))))
          ? (
            al_bool((!al_truthy(xanT9cDynamicAnnP(dty)))) &&
            al_bool((xanT9cTyTvs(dty, gtvs, null) === null))
          )
          : ((itvs === null) ? xanT9cExprConcreteP(nth(1n, b), ut, uc, ul, gt) : null)
      );
      const ntv = ((!symbolp(nm)) ? ctv : ((itvs === null) ? mapDel(ctv, xanT9cLc(nm)) : mapPut(ctv, xanT9cLc(nm), itvs)));
      const nc = ((!symbolp(nm)) ? cc : (al_truthy(iconc) ? mapPut(cc, xanT9cLc(nm), true) : mapDel(cc, xanT9cLc(nm))));
      const nloc = (symbolp(nm) ? mapPut(cloc, xanT9cLc(nm), true) : cloc);
      return xanT9cRetBinds(tail(bs), seq, itv, ntv, ic, nc, iloc, nloc, gtvs, gt);
    }
  }
}

/** Check every expression in `es` at a TV-typed return position. */
export function xanT9cCheckRetList(es: unknown, rkind: unknown, tvenv: unknown, cenv: unknown, locs: unknown, gtvs: unknown, gt: unknown, ctx: unknown): unknown {
  if ((!pairp(es))) {
    return cons(true, null);
  } else {
    const r = xanT9cCheckRetTv(head(es), rkind, tvenv, cenv, locs, gtvs, gt, ctx);
    if ((head(r) === null)) {
      return r;
    } else {
      return xanT9cCheckRetList(tail(es), rkind, tvenv, cenv, locs, gtvs, gt, ctx);
    }
  }
}

/** Check every `match` clause body result at a TV-typed return position. */
export function xanT9cCheckRetMatch(cls: unknown, stags: unknown, rkind: unknown, tvenv: unknown, cenv: unknown, locs: unknown, gtvs: unknown, gt: unknown, ctx: unknown): unknown {
  if ((!pairp(cls))) {
    return cons(true, null);
  } else {
    const c = head(cls);
    if (((!(pairp(c) && al_truthy(xanProperListP(c)) && pairp(tail(c)))) ||
      al_eq(head(c), sym("__xt18a_end")))) {
      return xanT9cCheckRetMatch(tail(cls), stags, rkind, tvenv, cenv, locs, gtvs, gt, ctx);
    } else {
      const r = xanT9cCheckRetTv(xanT9cLastExpr(tail(c)), rkind, xanT9cTagPat(head(c), stags, tvenv), xanT9cDropPatEnv(head(c), cenv), xanT9cAddPatLocals(head(c), locs), gtvs, gt, ctx);
      if ((head(r) === null)) {
        return r;
      } else {
        return xanT9cCheckRetMatch(tail(cls), stags, rkind, tvenv, cenv, locs, gtvs, gt, ctx);
      }
    }
  }
}

/**
 * Walk every result position of `e` when a constrained generic declares a TV-typed return (`rkind`),
 * rejecting concrete values (and `nil` at non-nullable returns) that cannot inhabit the caller type variable.
 */
export function xanT9cCheckRetTv(e: unknown, rkind: unknown, tvenv: unknown, cenv: unknown, locs: unknown, gtvs: unknown, gt: unknown, ctx: unknown): unknown {
  const err = cons(null, ("Unconstrained concrete return value at caller type variable in " + ctx));
  if ((e === null)) {
    if ((al_eq(rkind, sym("opt")) || al_eq(rkind, sym("list")))) {
      return cons(true, null);
    } else {
      return err;
    }
  } else if ((!(pairp(e) && al_truthy(xanProperListP(e)) && symbolp(head(e)) && (!(head(e) === null))))) {
    const etvs = xanT9cTvsOf(e, tvenv, gt);
    if (((etvs === null) && al_truthy(xanT9cExprConcreteP(e, tvenv, cenv, locs, gt)))) {
      return err;
    } else {
      return cons(true, null);
    }
  } else {
    const hlc = xanT9cLc(head(e));
    const n = xanProperListLen(e);
    if ((al_equal(hlc, "list") && (n === 1n))) {
      if (al_eq(rkind, sym("list"))) {
        return cons(true, null);
      } else {
        return err;
      }
    } else if ((al_equal(hlc, "vec") && (n === 1n))) {
      if (al_eq(rkind, sym("vec"))) {
        return cons(true, null);
      } else {
        return err;
      }
    } else if (((al_equal(hlc, "progn") || al_equal(hlc, "with-arena")) && pairp(tail(e)))) {
      return xanT9cCheckRetTv(xanT9cLastExpr(tail(e)), rkind, tvenv, cenv, locs, gtvs, gt, ctx);
    } else if ((al_equal(hlc, "if") && (n === 4n))) {
      return xanT9cCheckRetList([nth(2n, e), nth(3n, e)], rkind, tvenv, cenv, locs, gtvs, gt, ctx);
    } else if ((al_equal(hlc, "if") && (n === 3n))) {
      return xanT9cCheckRetList([nth(2n, e), null], rkind, tvenv, cenv, locs, gtvs, gt, ctx);
    } else if (((al_equal(hlc, "when") || al_equal(hlc, "unless")) && pairp(tail(e)))) {
      return xanT9cCheckRetList([xanT9cLastExpr(tail(e)), null], rkind, tvenv, cenv, locs, gtvs, gt, ctx);
    } else if (al_equal(hlc, "cond")) {
      return xanT9cCheckRetList(xanT9cCondResults(tail(e), null), rkind, tvenv, cenv, locs, gtvs, gt, ctx);
    } else if ((al_equal(hlc, "case") && (n >= 2n))) {
      return xanT9cCheckRetList(xanT9cCaseResults(tail(tail(e)), null), rkind, tvenv, cenv, locs, gtvs, gt, ctx);
    } else if (((al_equal(hlc, "match") || al_equal(hlc, "recv-match")) && (n >= 2n))) {
      return xanT9cCheckRetMatch(tail(tail(e)), (al_equal(hlc, "match") ? xanT9cTvsOf(head(tail(e)), tvenv, gt) : null), rkind, tvenv, cenv, locs, gtvs, gt, ctx);
    } else if (al_equal(hlc, "or")) {
      if ((tail(e) === null)) {
        return xanT9cCheckRetTv(null, rkind, tvenv, cenv, locs, gtvs, gt, ctx);
      } else if ((tail(tail(e)) === null)) {
        return xanT9cCheckRetTv(head(tail(e)), rkind, tvenv, cenv, locs, gtvs, gt, ctx);
      } else {
        const etvs = xanT9cTvsOf(e, tvenv, gt);
        if (((etvs === null) &&
          al_truthy(xanT9cExprConcreteP(xanT9cLastExpr(tail(e)), tvenv, cenv, locs, gt)))) {
          return err;
        } else {
          return cons(true, null);
        }
      }
    } else if ((al_equal(hlc, "and") && pairp(tail(e)))) {
      return xanT9cCheckRetList(((n > 2n) ? [xanT9cLastExpr(tail(e)), null] : tail(e)), rkind, tvenv, cenv, locs, gtvs, gt, ctx);
    } else if (((al_equal(hlc, "let") || al_equal(hlc, "let*") || al_equal(hlc, "par-let")) &&
      (n >= 3n) &&
      al_truthy(xanProperListP(head(tail(e)))))) {
      const br = xanT9cRetBinds(head(tail(e)), al_equal(hlc, "let*"), tvenv, tvenv, cenv, cenv, locs, locs, gtvs, gt);
      return xanT9cCheckRetTv(xanT9cLastExpr(tail(tail(e))), rkind, al_at(br, 0n), al_at(br, 1n), al_at(br, 2n), gtvs, gt, ctx);
    } else if (((al_equal(hlc, "bind") || al_equal(hlc, "mv-let")) &&
      (n >= 4n) &&
      al_truthy(xanProperListP(head(tail(e)))))) {
      const ps = head(tail(e));
      const prod = nth(2n, e);
      const vs = (
        (pairp(prod) && al_truthy(xanProperListP(prod)) && al_eq(head(prod), sym("values")))
          ? tail(prod)
          : null
      );
      const base = xanT9cDropParams(ps, tvenv);
      const ntv = (
        (vs === null)
          ? xanT9cTvsBindAll(ps, xanT9cTvsOf(prod, tvenv, gt), base)
          : xanT9cTvsBindVals(ps, vs, tvenv, base, gt)
      );
      return xanT9cCheckRetTv(xanT9cLastExpr(tail(tail(tail(e)))), rkind, ntv, xanT9cDropParams(ps, cenv), xanT9cAddLocals(ps, locs), gtvs, gt, ctx);
    } else {
      const etvs = xanT9cTvsOf(e, tvenv, gt);
      if (((etvs === null) && al_truthy(xanT9cExprConcreteP(e, tvenv, cenv, locs, gt)))) {
        return err;
      } else {
        return cons(true, null);
      }
    }
  }
}

/**
 * Caller TVs of a generic's return expression `e`: a call to a plain def whose declared return type in `rmap`
 * is concrete (not `any`) produces that concrete type (its arguments were already audited by `xan-t9c-raw-check-expr`).
 */
export function xanT9cRetTvsOf(e: unknown, tvenv: unknown, locs: unknown, gt: unknown): unknown {
  if ((pairp(e) && al_truthy(xanProperListP(e)) && symbolp(head(e)) && (!(head(e) === null)))) {
    const hlc = xanT9cLc(head(e));
    const rty = al_map_get_or(xanT9cGtRmap(gt), hlc, null);
    if (((!locs.has(hlc)) &&
      xanT9cGtPmap(gt).has(hlc) &&
      (!(rty === null)) &&
      (!al_truthy(xanT9cDynamicAnnP(rty))))) {
      return null;
    } else {
      return xanT9cTvsOf(e, tvenv, gt);
    }
  } else {
    return xanT9cTvsOf(e, tvenv, gt);
  }
}

/**
 * Pre-substitution type-variable check of one constrained generic before monomorphization: refuses typed let/bind
 * relabeling, concrete-parameter plain calls, and return values incompatible with declared return types.
 */
export function xanT9cCheckGenericRaw(g: unknown, gt: unknown): unknown {
  const gtvs = al_at(g, 2n);
  const tvenv = xanT9cParamTvenv(al_at(g, 5n), gtvs, new Map());
  const cenv = xanT9cParamCenv(al_at(g, 5n), gtvs, new Map());
  const locs = xanT9cAddLocals(al_at(g, 5n), new Map());
  const tail_2 = al_at(g, 6n);
  const hasRet = (pairp(tail_2) ? (al_truthy(xanArrowSymP(head(tail_2))) ? pairp(tail(tail_2)) : null) : null);
  const rawRet = (al_truthy(hasRet) ? head(tail(tail_2)) : null);
  const rest = (al_truthy(hasRet) ? tail(tail(tail_2)) : tail_2);
  const bexprs = xanT9cBodyExprs(rest);
  const blast = xanT9cLastExpr(bexprs);
  const gret = xanT9cGret(g, xanT9cGtMts(gt));
  const retTvs = xanT9cTyTvs(((gret === null) ? rawRet : gret), gtvs, null);
  const ctx = ("constrained generic " + al_str(al_at(g, 1n)));
  const vars = xat9Vars(gtvs, new Map());
  const esigs = mapPut(al_at(gt, 11n), sym("__xat9_vars"), vars);
  const xctx = [esigs, vars];
  const xenv = xat9BindTypes(al_at(g, 5n), null, new Map(), esigs, vars);
  const shapeError = xat9Audit(al_str(al_at(g, 1n)), vars, al_at(g, 5n), bexprs, rawRet, al_at(gt, 11n));
  const br = (
    al_truthy(shapeError)
      ? cons(null, ("Unconstrained caller type variable: " + shapeError))
      : xanT9cRawCheckItems(bexprs, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
  );
  if ((head(br) === null)) {
    return br;
  } else {
    const expRet = (al_truthy(hasRet) ? xat9ExpandAnn(rawRet, al_at(gt, 11n), vars) : null);
    const btvs = ((blast === null) ? null : xanT9cRetTvsOf(blast, tvenv, locs, gt));
    const rkind = (
      (al_truthy(hasRet) && (!(retTvs === null)) && (!al_truthy(xanT9cDynamicAnnP(expRet))))
        ? xanT9cRetTvKind(expRet, gtvs)
        : null
    );
    if (al_eq(expRet, sym("__xat9_budget_err"))) {
      return cons(null, "Type alias expansion size limit exceeded");
    } else if ((al_truthy(hasRet) &&
      (!al_truthy(xanT9cDynamicAnnP(expRet))) &&
      (!(blast === null)) &&
      (!(al_truthy(xanT9cTvsSubsetP(btvs, retTvs)))) &&
      (!(al_truthy(xat9SlotOkP(expRet, blast, xenv, al_at(xctx, 0n))) &&
        (!(al_truthy(xanT9cFnSlotP(expRet)) && al_truthy(xat9TailLambdaP(blast)))))))) {
      return cons(null, ("Unconstrained return value of caller type variable in " + ctx));
    } else if (((!(rkind === null)) && pairp(bexprs))) {
      return xanT9cCheckRetTv(blast, rkind, tvenv, cenv, locs, gtvs, gt, ctx);
    } else {
      return cons(true, null);
    }
  }
}

/** Round 53/55/57 T9C soundness negative cases for alien-verify self-test (kept in shard under file/fn ratchet caps). */
export function xanStT9cR55LaunderSrcs(sink: unknown): unknown {
  return [
    (sink + " (trait (Ord2 a) (cmp2 ((x a) (k i64)) -> i64))" + " (impl (Ord2 i64) (def cmp2 ((x i64) (k i64)) -> i64 k))" + " (def (bad (b Sh)) ((x b)) -> i64 (cmp2 1 x)) (def top () -> i64 (bad 5))"),
    (sink + " (def (gk (a Ord)) ((x a) (k i64)) -> i64 (cmp x x))" + " (def (bad (b Sh)) ((x b)) -> i64 (gk 1 x)) (def top () -> i64 (bad 5))"),
    (sink + " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (h x))" + " (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((x b)) -> i64 (let (((u i64) x)) u))" + " (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((x b)) -> i64 x) (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (if c x 0)) (def top () -> i64 (bad 5 t))"),
    (sink + " (def (bad (b Sh)) ((x b)) -> b 0) (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((x b)) -> i64 (if (fx< x 1) 1 0)) (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((x b)) -> b (progn 0)) (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((x b)) -> b (fx+ 0 0)) (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((x b)) -> (list b) (list 0)) (def top () -> i64 (len (bad 5)))"),
    (sink + " (def (bad (b Sh)) ((x b) (c bool)) -> b (if c x 0)) (def top () -> i64 (bad 5 t))"),
    (sink + " (module mm (export h) (def h ((v i64)) -> i64 v)) (import mm)" + " (def (bad (b Sh)) ((x b)) -> i64 (progn (mm/h x) 0)) (def top () -> i64 (bad 5))"),
    (sink + " (module mm (export Pt make-Pt Pt-x) (struct Pt (x i64))) (import mm)" + " (def (bad (b Sh)) ((x b)) -> i64 (progn (mm/make-Pt x) 0)) (def top () -> i64 (bad 5))"),
    (sink + " (def hf ((f (fn () i64))) -> i64 0)" + " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (hf (if c (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5 t))"),
    (sink + " (def hf ((f (fn (i64) i64))) -> i64 0)" + " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (hf (if c (lambda ((y b)) 0) (lambda ((y i64)) 0)))) (def top () -> i64 (bad 5 t))"),
    (sink + " (def (bad (b Sh)) ((x b) (c bool)) -> (fn () b) (lambda () (if c x 0)))" + " (def top () -> i64 (progn (bad 5 t) 0))"),
    (sink + " (def (bad (b Sh)) ((x b) (k i64)) -> b (case k (1 x))) (def top () -> i64 (bad 5 1))"),
    (sink + " (def (bad (b Sh)) ((x b)) -> i64 (progn (list-head-or x 0) 0)) (def top () -> i64 (bad 5))"),
    (sink + " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u any) x)) (h u))) (def top () -> i64 (bad 5))"),
    (sink + " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u (? any)) x)) (h u))) (def top () -> i64 (bad 5))"),
    (sink + " (type AnyT any) (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u AnyT) x)) (h u))) (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((x b)) -> b (let (((u any) 0)) u)) (def top () -> i64 (bad 5))"),
    (sink + " (def hlf ((fs (list (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hlf (list (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
    (sink + " (def hvf ((fs (vec (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hvf (vec (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
    (sink + " (def htf ((p (tuple (fn () i64) (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (htf (vec (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
    (sink + " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (m (map str any))) -> i64 (hli (append (list x) (get m \"k\")))) (def top ((m (map str any))) -> i64 (bad 5 m))"),
    (sink + " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (m (map str any))) -> i64 (hli (append (list 0) (get m \"k\") (list x)))) (def top ((m (map str any))) -> i64 (bad 5 m))"),
    (sink + " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> i64 (hli (list x (vec-ref tp 0)))) (def top ((tp (tuple i64 str))) -> i64 (bad 5 tp))"),
    (sink + " (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> (list i64) (list x (vec-ref tp 0))) (def top ((tp (tuple i64 str))) -> i64 (len (bad 5 tp)))"),
    (sink + " (def hlf ((fs (list (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple (fn () i64) str))) -> i64 (hlf (list (lambda () x) (vec-ref tp 0)))) (def top ((tp (tuple (fn () i64) str))) -> i64 (bad 5 tp))"),
    (sink + " (def hvi ((xs (vec i64))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> i64 (hvi (vec x (vec-ref tp 0)))) (def top ((tp (tuple i64 str))) -> i64 (bad 5 tp))"),
    (sink + " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hli (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (list x) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)))) (def top () -> i64 (bad 5))"),
    (sink + " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((tp (tuple b i64)) (vec x 0))) (h (vec-get-or tp 0 0)))) (def top () -> i64 (bad 5))"),
    (sink + " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hli (cons ((lambda (z) z) x) (list 0)))) (def top () -> i64 (bad 5))"),
    (sink + " (def hm ((m (map str i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (let* ((m (map)) (m2 (put m \"k\" x))) (hm m))) (def top () -> i64 (bad 5))")
  ];
}

/** Round 63 (Opus R62 LOW-1) alias-bomb DoS test source for alien-verify self-test. */
export function xanStT9cR63BombSrcs(sink: unknown): unknown {
  return [(sink + " (type (D0 a) (pair a a)) (type (D1 a) (D0 (D0 a))) (type (D2 a) (D1 (D1 a)))" + " (type (D3 a) (D2 (D2 a))) (type (D4 a) (D3 (D3 a))) (type (D5 a) (D4 (D4 a)))" + " (def (bad (b Sh)) ((x b) (y (D5 i64))) -> i64 0) (def top () -> i64 0)")];
}

/** Round 65 (Opus R64 LOW-1) nested generic call-substitution and let*-cons bomb DoS sources for alien-verify self-test. */
export function xanStT9cR65CallsubBombSrcs(sink: unknown): unknown {
  return [
    (sink + " (def (dup a) ((v a)) -> (pair a a) (cons v v)) (def h ((v i64)) -> i64 v)" + " (def (bad (b Sh)) ((x b)) -> i64 (h (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup 1)))))))))))))))) (def top () -> i64 0)"),
    (sink + " (def (dup a) ((v a)) -> (pair a a) (cons v v)) (def h ((v i64)) -> i64 v)" + " (def (bad (b Sh)) ((x b)) -> i64 (h (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup x)))))))))))))))) (def top () -> i64 0)"),
    (sink + " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64" + " (let* ((x0 x) (x1 (cons x0 x0)) (x2 (cons x1 x1)) (x3 (cons x2 x2)) (x4 (cons x3 x3))" + " (x5 (cons x4 x4)) (x6 (cons x5 x5)) (x7 (cons x6 x6)) (x8 (cons x7 x7)) (x9 (cons x8 x8))" + " (x10 (cons x9 x9)) (x11 (cons x10 x10)) (x12 (cons x11 x11))) (h x12))) (def top () -> i64 0)")
  ];
}

/** Round 55/57/63/65 T9C positive controls for alien-verify self-test (gradual joins, narrowing, T12 refinement alias). */
export function xanStT9cR55OkSrcs(sink: unknown): unknown {
  return [
    (sink + " (def h ((v i64)) -> i64 v)" + " (def (good (b Sh)) ((x b) (c bool)) -> i64 (h (if c x 0))) (def top () -> i64 (good 5 t))"),
    (sink + " (def h ((v i64)) -> i64 v)" + " (def (good (b Sh)) ((x b) (c bool)) -> i64 (h (cond (c x) (t 0)))) (def top () -> i64 (good 5 t))"),
    (sink + " (def h ((v i64)) -> i64 v)" + " (def (good (b Sh)) ((x b) (k i64)) -> i64 (h (case k (1 x) (else 0)))) (def top () -> i64 (good 5 1))"),
    (sink + " (def h ((v i64)) -> i64 v)" + " (def (good (b Sh)) ((x b) (c bool) (d bool)) -> i64 (h (if c x (if d x 0)))) (def top () -> i64 (good 5 t t))"),
    (sink + " (def hf ((f (fn () i64))) -> i64 0)" + " (def (good (b Sh)) ((x b) (c bool)) -> i64 (let ((f (if c (lambda () x) (lambda () 0)))) (hf f))) (def top () -> i64 (good 5 t))"),
    (sink + " (def (good (b Sh)) ((x b) (c bool)) -> b (let (((u (or b str)) (if c x \"s\"))) (if (stringp u) x u)))" + " (def top () -> i64 (good 5 t))"),
    (sink + " (type Pz (i64 b (> b 0))) (def h ((v Pz)) -> i64 v)" + " (def (good (b Sh)) ((x b)) -> i64 (h 1)) (def top () -> i64 (good 5))"),
    (sink + " (def h ((v i64)) -> i64 v) (def (good (b Sh)) ((x b) (c bool)) -> i64 (let (((u any) (if c x 0))) (h u))) (def top () -> i64 (good 5 t))"),
    (sink + " (def (good (b Sh)) ((x b)) -> (list (list i64)) (list (list x) (list 0))) (def top () -> i64 (len (good 5)))"),
    (sink + " (def (good (b Sh)) ((x b) (c bool)) -> i64 (let (((f (fn () i64)) (with-arena (if c (lambda () x) (lambda () 0))))) 0)) (def top () -> i64 (good 5 t))"),
    (sink + " (def hli ((xs (list i64))) -> i64 0) (def (good (b Sh)) ((x b)) -> i64 (hli (list x (mod 5 2)))) (def top () -> i64 (good 5))")
  ];
}

