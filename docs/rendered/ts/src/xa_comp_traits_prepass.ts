// [Alien pure view (ts) | 163 fns, 0 structs | 0 effectful]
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

/**
 * Recognizes an applied packed vector head (`(f64-vec N)`, `(!u8-vec N)`), the only shape in which a packed
 * vector carries a compile-time length index and therefore needs its raw signature kept.
 */
export function xaVecnPackedHeadP(hs: unknown): unknown {
  if (((al_len(hs) > 1n) && al_equal(al_at(hs, 0n), 33n))) {
    return xaVecnPackedKindP(al_sub(hs, 1n, al_len(hs)));
  } else {
    return xaVecnPackedKindP(hs);
  }
}

/**
 * Explicit-stack scan testing whether a raw type expression tree contains any parameterized container
 * constructor (`vec`, `list`, `pvec`, `map`, `pair`, `!vec`, `!map`) that requires `xa-gtyp-check-mod-lim`.
 */
export function xaRawTypeHasParamLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((pairp(x) && symbolp(head(x)))) {
      const hs = stringDowncase(al_str(head(x)));
      if ((al_equal(hs, "vec") ||
        al_equal(hs, "list") ||
        al_equal(hs, "pvec") ||
        al_equal(hs, "map") ||
        al_equal(hs, "pair") ||
        al_equal(hs, "!vec") ||
        al_equal(hs, "!map") ||
        al_equal(hs, "fn") ||
        al_equal(hs, "values") ||
        al_equal(hs, "?") ||
        al_equal(hs, "tuple") ||
        al_equal(hs, "pid") ||
        al_equal(hs, "or") ||
        al_equal(hs, "record") ||
        al_equal(hs, "!record") ||
        al_truthy(xaVecnPackedHeadP(hs)) ||
        al_equal(hs, "future"))) {
        return true;
      } else {
        return xaRawTypeHasParamLoop(xaFfiPushAny(tail(x), rem));
      }
    } else if (pairp(x)) {
      return xaRawTypeHasParamLoop(cons(head(x), cons(tail(x), rem)));
    } else {
      return xaRawTypeHasParamLoop(rem);
    }
  }
}

/** Predicate checking whether a single raw type expression mentions a parameterized container type. */
export function xaRawTypeHasParamP(rawt: unknown): unknown {
  return xaRawTypeHasParamLoop([rawt]);
}

/** Checks whether any ADT variant's raw field type list uses a parameterized container type. */
export function xaRawDataVarsHasParamP(rawvars: unknown): unknown {
  if ((rawvars === null)) {
    return null;
  } else if ((pairp(head(rawvars)) && al_truthy(xaRawTypeHasParamLoop(tail(head(rawvars)))))) {
    return true;
  } else {
    return xaRawDataVarsHasParamP(tail(rawvars));
  }
}

/** Checks whether any parameter in a `defun` parameter list carries a parameterized container annotation. */
export function xaScanPreParamsHasParamP(ps: unknown): unknown {
  if ((pairp(ps) === null)) {
    return null;
  } else {
    const p = head(ps);
    if ((pairp(p) && pairp(tail(p)) && al_truthy(xaRawTypeHasParamP(nth(1n, p))))) {
      return true;
    } else {
      return xaScanPreParamsHasParamP(tail(ps));
    }
  }
}

/**
 * Checks whether a `defun`/`defun-local` signature uses function-level type parameters or any parameterized
 * container/function type so `" ?has_gen"` can be set before `xa-scan-top-raw` scans any function.
 */
export function xaScanPreDefunHasParamP(f: unknown, stypes: unknown): unknown {
  if ((!(pairp(tail(f)) && pairp(tail(tail(f)))))) {
    return null;
  } else if (pairp(nth(1n, f))) {
    return true;
  } else if (al_truthy(xaScanPreParamsHasParamP(nth(2n, f)))) {
    return true;
  } else {
    const sig = xaSplitDefunSig(tail(tail(tail(f))));
    if ((al_truthy(head(sig)) && pairp(nth(1n, sig)))) {
      const retsp = xaSplitRetRefinementIn(nth(1n, sig), stypes, true);
      return xaRawTypeHasParamP(head(retsp));
    } else {
      return null;
    }
  }
}

/** Idempotently sets the `" ?has_gen"` flag in `mod`'s `stypes` table to enable `xa-gtyp-check-mod-lim`. */
export function xaScanPreMarkGen(mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const ft = ((tt === null) ? null : head(tt));
  const st = ((tt === null) ? null : head(tail(tt)));
  if (((!(st === null)) && al_truthy(xaSbHasP(" ?has_gen", st)))) {
    return mod;
  } else {
    return xaCmodSetTyptbl(mod, [ft, xaSbPut(" ?has_gen", true, st)]);
  }
}

/** Registers a `__xa_struct_meta` form into `xa-cmod`'s `stypes` table, interning its tag symbol and generic metadata. */
export function xaScanPreStructMeta(f: unknown, mod: unknown): unknown {
  const nstr = nth(1n, f);
  const nf = nth(2n, f);
  const ftypes = nth(3n, f);
  const ntparams = ((pairp(tail(tail(tail(tail(f))))) && numberp(nth(4n, f))) ? nth(4n, f) : 0n);
  const rawftypes = (pairp(tail(tail(tail(tail(tail(f)))))) ? nth(5n, f) : null);
  const tparams = (pairp(tail(tail(tail(tail(tail(tail(f))))))) ? nth(6n, f) : null);
  const sname = ("struct:" + nstr);
  const sp = xaCmodInternSym(("__struct_" + nstr), mod);
  const mod1 = tail(sp);
  const tt = xaCmodTyptbl(mod1);
  const ft = ((tt === null) ? null : head(tt));
  const st = ((tt === null) ? null : head(tail(tt)));
  const st1 = xaSbPut(sname, cons(nf, ftypes), st);
  const _effok = xaValidateTdeclEffs(rawftypes, xaHdrEffparamsOnly(tparams, null));
  const hasgen = ((ntparams > 0n) ? true : xaRawTypeHasParamLoop(rawftypes));
  const st2a = xaSbPut((" ?typmeta:" + nstr), [ntparams, tparams, rawftypes, null], st1);
  const st2 = (al_truthy(hasgen) ? xaSbPut(" ?has_gen", true, st2a) : st2a);
  const oldall = (() => {
    const ah = xaSbGet(" ?all_tparams", st2);
    if ((ah === null)) {
      return null;
    } else {
      return tail(ah);
    }
  })();
  const newall = xaStrListToAvl(tparams, oldall);
  const st3 = xaSbPut(" ?all_tparams", newall, st2);
  return xaCmodSetTyptbl(mod1, [ft, st3]);
}

/** Flattens an ADT's `(VariantName FieldType ...)` list into one list of raw field type expressions. */
export function xaDataVarsRawTypes(rawvars: unknown, acc: unknown): unknown {
  if ((rawvars === null)) {
    return acc;
  } else {
    return xaDataVarsRawTypes(tail(rawvars), (pairp(head(rawvars)) ? xaRevPrepend(tail(head(rawvars)), acc) : acc));
  }
}

/**
 * Registers a `__xa_data_meta` ADT into `stypes` (data record, negative-arity struct entry, variant tags,
 * and generic metadata).
 */
export function xaScanPreDataMeta(f: unknown, mod: unknown): unknown {
  const tname = nth(1n, f);
  const base = nth(2n, f);
  const vmeta = nth(3n, f);
  const ntparams = ((pairp(tail(tail(tail(tail(f))))) && numberp(nth(4n, f))) ? nth(4n, f) : 0n);
  const tparams = (pairp(tail(tail(tail(tail(tail(f)))))) ? nth(5n, f) : null);
  const rawvars = (pairp(tail(tail(tail(tail(tail(tail(f))))))) ? nth(6n, f) : null);
  const dkey = ("data:" + tname);
  const skey = ("struct:" + tname);
  const tt = xaCmodTyptbl(mod);
  const ft = ((tt === null) ? null : head(tt));
  const st = ((tt === null) ? null : head(tail(tt)));
  const rec = [base, vmeta];
  const st1 = xaSbPut(dkey, rec, st);
  const st2 = xaSbPut(skey, cons(-1n, rec), st1);
  const st3 = xaScanDataPutTags(vmeta, skey, st2);
  const _effok = xaValidateTdeclEffs(xaDataVarsRawTypes(rawvars, null), xaHdrEffparamsOnly(tparams, null));
  const hasgen = ((ntparams > 0n) ? true : xaRawDataVarsHasParamP(rawvars));
  const st4a = xaSbPut((" ?typmeta:" + tname), [ntparams, tparams, rawvars, true], st3);
  const st4 = (al_truthy(hasgen) ? xaSbPut(" ?has_gen", true, st4a) : st4a);
  const oldall = (() => {
    const ah = xaSbGet(" ?all_tparams", st4);
    if ((ah === null)) {
      return null;
    } else {
      return tail(ah);
    }
  })();
  const newall = xaStrListToAvl(tparams, oldall);
  const st5 = xaSbPut(" ?all_tparams", newall, st4);
  return xaCmodSetTyptbl(mod, [ft, st5]);
}

/**
 * Records that user code defined a function shadowing a public stdlib name so polymorphic stdlib typing
 * does not override the user's definition.
 */
export function xaScanPreMarkUserStd(fname: unknown, mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const ft = ((tt === null) ? null : head(tt));
  const st = ((tt === null) ? null : head(tail(tt)));
  return xaCmodSetTyptbl(mod, [ft, xaSbPut((" ?user_std:" + fname), true, st)]);
}

/**
 * Explicit-stack scan testing whether any nested expression (e.g. inside `xa-try`) contains a typed
 * `lambda` or typed `mv-let` binder without triggering `has_ho` / `has_ho_strong` on untyped `xa-try` thunks.
 */
export function xaScanPreHasTypedP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((pairp(e) === null)) {
      return xaScanPreHasTypedP(rem);
    } else {
      const hd = head(e);
      const args = tail(e);
      if ((symbolp(hd) === null)) {
        return xaScanPreHasTypedP(xaRevPrepend(e, rem));
      } else {
        const hn = xaBiName(al_str(hd));
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaScanPreHasTypedP(rem);
        } else if (al_truthy(xaRecKwPutP(hn, args))) {
          return true;
        } else if ((al_equal(hn, "lambda") && pairp(args))) {
          const lh = xaParseLambdaHdr(args);
          if ((al_truthy(xaPureTypedBinderP(nth(0n, lh))) || al_truthy(nth(2n, lh)))) {
            return true;
          } else {
            return xaScanPreHasTypedP(xaRevPrepend(nth(4n, lh), rem));
          }
        } else if ((al_equal(hn, "mv-let") && pairp(args) && pairp(tail(args)))) {
          if (al_truthy(xaPureTypedBinderP(head(args)))) {
            return true;
          } else {
            return xaScanPreHasTypedP(cons(nth(1n, args), xaRevPrepend(tail(tail(args)), rem)));
          }
        } else {
          return xaScanPreHasTypedP(xaRevPrepend(args, rem));
        }
      }
    }
  }
}

/**
 * Pushes reachable short-circuit operands of `and` (`stop-t` = `nil`) or `or` (`stop-t` = `t`) inside a refinement
 * predicate onto `rem`, returning `(t . nil)` if any pruned dead tail holds a typed binder or `(nil . new-stk)` else.
 */
export function xaScanPreHoSc(args: unknown, lex: unknown, stopT: unknown, rem: unknown): unknown {
  if ((pairp(args) === null)) {
    return cons(null, rem);
  } else {
    const a = head(args);
    const tl = tail(args);
    if (al_truthy((
      al_truthy(stopT)
        ? (al_equal(a, true) && al_bool((xaSbHasP("t", lex) === null)))
        : al_bool((a === null))
    ))) {
      if ((pairp(tl) && al_truthy(xaAsmProperListP(tl)) && al_truthy(xaScanPreHasTypedP(tl)))) {
        return cons(true, null);
      } else {
        return cons(null, rem);
      }
    } else {
      return xaScanPreHoSc(tl, lex, stopT, cons(cons(a, lex), rem));
    }
  }
}

/**
 * Explicit-stack scan classifying user higher-order constructs: `3` for typed lambda/mv-let, `2` for strong HO,
 * `1` for soft HO, `0` for none; keeps scanning past `2` so nested typed binders still trigger `" ?has_gen"`.
 * When `refp` is true (scanning refinement predicates), dead constant branches of `and`/`or`/`if` do not promote HO
 * while still scanning for nested typed binders that require annotation stripping.
 */
export function xaScanPreHoLoop(stk: unknown, best: unknown, refp: unknown): unknown {
  if ((stk === null)) {
    return best;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const e = head(it);
    const lex = tail(it);
    if ((pairp(e) === null)) {
      return xaScanPreHoLoop(rem, best, refp);
    } else {
      const hd = head(e);
      const args = tail(e);
      if ((symbolp(hd) === null)) {
        const nb = ((pairp(hd) && symbolp(head(hd)) && al_equal(al_str(head(hd)), "lambda")) ? ((best < 2n) ? 2n : best) : ((best < 1n) ? 1n : best));
        return xaScanPreHoLoop(cons(cons(hd, lex), xaNtGrefPushPol(args, lex, rem)), nb, refp);
      } else {
        const hn = xaBiName(al_str(hd));
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaScanPreHoLoop(rem, best, refp);
        } else if (al_truthy(xaRecKwPutP(hn, args))) {
          return 3n;
        } else if (al_equal(hn, "xa-try")) {
          if (al_truthy(xaScanPreHasTypedP(args))) {
            return 3n;
          } else {
            return xaScanPreHoLoop(rem, best, refp);
          }
        } else if ((al_equal(hn, "funcall") ||
          al_equal(hn, "pfold") ||
          al_equal(hn, "pmap") ||
          al_equal(hn, "pmap-vec") ||
          al_equal(hn, "map-fold"))) {
          return xaScanPreHoLoop(xaNtGrefPushPol(args, lex, rem), ((best < 2n) ? 2n : best), refp);
        } else if ((!(xaSbHasP(al_str(hd), lex) === null))) {
          return xaScanPreHoLoop(xaNtGrefPushPol(args, lex, rem), ((best < 2n) ? 2n : best), refp);
        } else if ((al_truthy(refp) && (al_equal(hn, "and") || al_equal(hn, "or")))) {
          const sr = xaScanPreHoSc(args, lex, al_equal(hn, "or"), rem);
          if (al_truthy(head(sr))) {
            return 3n;
          } else {
            return xaScanPreHoLoop(tail(sr), best, refp);
          }
        } else if ((al_truthy(refp) &&
          al_equal(hn, "if") &&
          pairp(args) &&
          pairp(tail(args)) &&
          ((head(args) === null) || (al_equal(head(args), true) && (xaSbHasP("t", lex) === null))))) {
          const hasEls = pairp(tail(tail(args)));
          const live = ((head(args) === null) ? (al_truthy(hasEls) ? nth(2n, args) : null) : nth(1n, args));
          const dead = ((head(args) === null) ? nth(1n, args) : (al_truthy(hasEls) ? nth(2n, args) : null));
          const hasDead = ((head(args) === null) ? true : hasEls);
          const nb = (((hasEls === null) && (best < 1n)) ? 1n : best);
          if ((al_truthy(hasDead) && al_truthy(xaScanPreHasTypedP([dead])))) {
            return 3n;
          } else {
            return xaScanPreHoLoop((((!(head(args) === null)) || al_truthy(hasEls)) ? cons(cons(live, lex), rem) : rem), nb, refp);
          }
        } else if (al_equal(hn, "lambda")) {
          if (pairp(args)) {
            const lh = xaParseLambdaHdr(args);
            if ((al_truthy(xaPureTypedBinderP(nth(0n, lh))) || al_truthy(nth(2n, lh)))) {
              return 3n;
            } else {
              const nlex = xaScanPreAddSyms(nth(1n, lh), lex);
              return xaScanPreHoLoop(xaNtGrefPushPol(nth(4n, lh), nlex, rem), ((best < 1n) ? 1n : best), refp);
            }
          } else {
            return xaScanPreHoLoop(rem, ((best < 1n) ? 1n : best), refp);
          }
        } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
          if ((pairp(args) === null)) {
            return xaScanPreHoLoop(rem, best, refp);
          } else {
            return xaScanPreHoLet(head(args), al_equal(hn, "let*"), lex, lex, tail(args), rem, best, refp);
          }
        } else if (al_equal(hn, "mv-let")) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return xaScanPreHoLoop(rem, best, refp);
          } else if (al_truthy(xaPureTypedBinderP(head(args)))) {
            return 3n;
          } else {
            const nlex = xaScanPreAddSyms(head(args), lex);
            return xaScanPreHoLoop(cons(cons(nth(1n, args), lex), xaNtGrefPushPol(tail(tail(args)), nlex, rem)), best, refp);
          }
        } else if (al_equal(hn, "case")) {
          if ((pairp(args) === null)) {
            return xaScanPreHoLoop(rem, best, refp);
          } else {
            return xaScanPreHoLoop(cons(cons(head(args), lex), xaScanPrePushCase(tail(args), lex, rem)), best, refp);
          }
        } else if (al_equal(hn, "cond")) {
          return xaScanPreHoLoop(xaScanPrePushCond(args, lex, rem), best, refp);
        } else if ((al_equal(hn, "if") && pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null))) {
          return xaScanPreHoLoop(xaNtGrefPushPol(args, lex, rem), ((best < 1n) ? 1n : best), refp);
        } else if (al_equal(hn, "__xa_uniq")) {
          if (pairp(tail(args))) {
            return xaScanPreHoLoop(cons(cons(nth(1n, args), lex), rem), best, refp);
          } else {
            return xaScanPreHoLoop(rem, best, refp);
          }
        } else if (al_equal(hn, "__xa_setq")) {
          if (pairp(tail(args))) {
            return xaScanPreHoLoop(cons(cons(nth(1n, args), lex), rem), best, refp);
          } else {
            return xaScanPreHoLoop(rem, best, refp);
          }
        } else {
          return xaScanPreHoLoop(xaNtGrefPushPol(args, lex, rem), best, refp);
        }
      }
    }
  }
}

/** Adds bare or typed parameter names into an AVL lexical set for `xa-scan-pre-ho-loop`. */
export function xaScanPreAddSyms(ps: unknown, lex: unknown): unknown {
  if ((pairp(ps) === null)) {
    return lex;
  } else {
    const p = head(ps);
    const s = (pairp(p) ? head(p) : p);
    return xaScanPreAddSyms(tail(ps), (symbolp(s) ? xaAvlPut(al_str(s), true, lex) : lex));
  }
}

/** Pushes `case` clause bodies (skipping key datums) onto the higher-order pre-scan stack. */
export function xaScanPrePushCase(cls: unknown, lex: unknown, stk: unknown): unknown {
  if ((pairp(cls) === null)) {
    return stk;
  } else {
    const cl = head(cls);
    return xaScanPrePushCase(tail(cls), lex, (pairp(cl) ? xaNtGrefPushPol(tail(cl), lex, stk) : stk));
  }
}

/** Pushes `cond` clause tests and bodies onto the higher-order pre-scan stack. */
export function xaScanPrePushCond(cls: unknown, lex: unknown, stk: unknown): unknown {
  if ((pairp(cls) === null)) {
    return stk;
  } else {
    const cl = head(cls);
    return xaScanPrePushCond(tail(cls), lex, (pairp(cl) ? xaNtGrefPushPol(cl, lex, stk) : stk));
  }
}

/** Pushes `let`/`let*` initializers and body onto the higher-order pre-scan stack with accurate local scoping. */
export function xaScanPreHoLet(bnds: unknown, isstar: unknown, olex: unknown, clex: unknown, body: unknown, stk: unknown, best: unknown, refp: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return xaScanPreHoLoop(xaNtGrefPushPol(body, clex, stk), best, refp);
  } else {
    const b = head(bnds);
    const vn = (pairp(b) ? xaMacBndVar(b) : null);
    const nlex = (symbolp(vn) ? xaAvlPut(al_str(vn), true, clex) : clex);
    const evallex = (al_truthy(isstar) ? clex : olex);
    const nstk = ((pairp(b) && pairp(tail(b))) ? cons(cons(nth(1n, b), evallex), stk) : stk);
    return xaScanPreHoLet(tail(bnds), isstar, olex, nlex, body, nstk, best, refp);
  }
}

/** Pushes 3-element inline parameter refinement predicates `(name T pred)` under `lex` onto `stk`. */
export function xaScanPrePushParamPreds(ps: unknown, lex: unknown, stk: unknown): unknown {
  if ((pairp(ps) === null)) {
    return stk;
  } else {
    const p = head(ps);
    return xaScanPrePushParamPreds(tail(ps), lex, ((pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) ? cons(cons(nth(2n, p), lex), stk) : stk));
  }
}

/** Pushes an inline return refinement predicate `(T pred)` under `lex` + `result` onto `stk`. */
export function xaScanPrePushRetPred(hdr: unknown, sig: unknown, st: unknown, lex: unknown, stk: unknown): unknown {
  if ((head(sig) === null)) {
    return stk;
  } else {
    const tps = (pairp(hdr) ? nth(2n, xaParseFnHdr(hdr, "Function error")) : null);
    const tpset = ((tps === null) ? null : xaStrListToAvl(tps, null));
    const sp = xaSplitRetRefinementTp(nth(1n, sig), st, true, tpset);
    if ((tail(sp) === null)) {
      return stk;
    } else {
      return cons(cons(tail(sp), xaAvlPut("result", true, lex)), stk);
    }
  }
}

/** Classifies higher-order constructs inside a `defun`/`defun-local` body and (when `ccp` holds) its inline refinements. */
export function xaScanPreDefunHoIn(f: unknown, st: unknown, ccp: unknown): unknown {
  if ((!(pairp(tail(f)) && pairp(tail(tail(f))) && pairp(tail(tail(tail(f))))))) {
    return 0n;
  } else {
    const sig = xaSplitDefunSig(tail(tail(tail(f))));
    const lex0 = xaScanPreAddSyms(nth(2n, f), null);
    const b0 = xaScanPreHoLoop(xaNtGrefPushPol(nth(4n, sig), lex0, null), 0n, null);
    if (((ccp === null) || al_equal(b0, 3n))) {
      return b0;
    } else {
      const rstk = xaScanPrePushRetPred(nth(1n, f), sig, st, lex0, xaScanPrePushParamPreds(nth(2n, f), lex0, null));
      if ((rstk === null)) {
        return b0;
      } else {
        return xaScanPreHoLoop(rstk, b0, true);
      }
    }
  }
}

/** Classifies higher-order constructs inside a `defun`/`defun-local` body (`2` strong, `1` soft, `0` none). */
export function xaScanPreDefunHo(f: unknown): unknown {
  return xaScanPreDefunHoIn(f, null, null);
}

/** Records `" ?has_ho"` in the module's struct table so typed modules with lambdas/non-sym calls run `xa-gtyp-check-mod-lim`. */
export function xaScanPreMarkHo(mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const ft = ((tt === null) ? null : head(tt));
  const st = ((tt === null) ? null : head(tail(tt)));
  if (((!(st === null)) &&
    (al_truthy(xaSbHasP(" ?has_gen", st)) || al_truthy(xaSbHasP(" ?has_ho", st))))) {
    return mod;
  } else {
    return xaCmodSetTyptbl(mod, [ft, xaSbPut(" ?has_ho", true, st)]);
  }
}

/** Records `" ?has_ho_strong"` (without setting `" ?has_gen"`) for modules using `funcall`, `pmap`, `pfold`, or local-var calls. */
export function xaScanPreMarkHoStrong(mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const ft = ((tt === null) ? null : head(tt));
  const st = ((tt === null) ? null : head(tail(tt)));
  if (((!(st === null)) &&
    (al_truthy(xaSbHasP(" ?has_gen", st)) || al_truthy(xaSbHasP(" ?has_ho_strong", st))))) {
    return mod;
  } else {
    return xaCmodSetTyptbl(mod, [ft, xaSbPut(" ?has_ho_strong", true, st)]);
  }
}

/** Records `" ?has_gen"` and `" ?has_let_ann"` in `stypes` so typed `lambda`/`bind`/`mv-let` always run generic checking and stripping. */
export function xaScanPreMarkLetAnn(mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const ft = ((tt === null) ? null : head(tt));
  const st = ((tt === null) ? null : head(tail(tt)));
  return xaCmodSetTyptbl(mod, [ft, xaSbPut(" ?has_let_ann", true, xaSbPut(" ?has_gen", true, st))]);
}

/** Records one key->val metadata flag in `mod`'s `stypes` table during pre-scanning. */
export function xaScanPreStPut(k: unknown, v: unknown, mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const ft = ((tt === null) ? null : head(tt));
  const st = ((tt === null) ? null : head(tail(tt)));
  return xaCmodSetTyptbl(mod, [ft, xaSbPut(k, v, st)]);
}

/** Appends one entry onto a list-valued metadata key in `mod`'s `stypes` table. */
export function xaScanPreStCons(k: unknown, item: unknown, mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const ft = ((tt === null) ? null : head(tt));
  const st = ((tt === null) ? null : head(tail(tt)));
  const old = ((st === null) ? null : xaSbGetVal(k, st));
  return xaCmodSetTyptbl(mod, [ft, xaSbPut(k, cons(item, old), st)]);
}

/** Counts the total compiler-generated `defun`s emitted after a `__xa_data_meta` (type predicate plus per-variant ctors/preds/accessors). */
export function xaDataGenfnCount(vmeta: unknown, acc: unknown): unknown {
  if ((vmeta === null)) {
    return acc;
  } else {
    return xaDataGenfnCount(tail(vmeta), (acc + (2n + xaListLen(nth(2n, head(vmeta))))));
  }
}

/**
 * Tail-recursive pre-pass registering `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta`, tracking stdlib/generated defs
 * under `--strict-types`, and setting `" ?has_gen"` / `" ?has_let_ann"` / `" ?has_ho"` / `" ?has_ho_strong"`.
 */
export function xaScanPreMetasLoop(forms: unknown, mod: unknown, instd: unknown, genleft: unknown, strictP: unknown): unknown {
  if ((forms === null)) {
    return mod;
  } else {
    const f0 = head(forms);
    const f = (
      (pairp(f0) && al_equal(head(f0), sym("__xa_mod_top")) && pairp(tail(tail(f0))))
        ? nth(2n, f0)
        : f0
    );
    if ((pairp(f) && al_equal(head(f), sym("__xa_std_begin")))) {
      return xaScanPreMetasLoop(tail(forms), mod, true, 0n, strictP);
    } else if ((pairp(f) && al_equal(head(f), sym("__xa_std_end")))) {
      return xaScanPreMetasLoop(tail(forms), mod, null, 0n, strictP);
    } else if ((pairp(f) && al_equal(head(f), sym("__xa_type_meta")))) {
      const m1 = (
        (al_truthy(strictP) && (instd === null) && pairp(tail(tail(tail(tail(f))))))
          ? xaScanPreStCons(" ?user_taliases", cons(nth(1n, f), nth(4n, f)), mod)
          : mod
      );
      return xaScanPreMetasLoop(tail(forms), m1, instd, 0n, strictP);
    } else if ((pairp(f) && al_equal(head(f), sym("__xa_struct_meta")))) {
      const m1 = xaScanPreStructMeta(f, mod);
      const m2 = (
        (al_truthy(strictP) && (instd === null))
          ? xaScanPreStCons(" ?user_types", nth(1n, f), m1)
          : m1
      );
      const nf = ((pairp(tail(tail(f))) && numberp(nth(2n, f))) ? nth(2n, f) : 0n);
      return xaScanPreMetasLoop(tail(forms), m2, instd, (al_truthy(strictP) ? (2n + (2n * nf)) : 0n), strictP);
    } else if ((pairp(f) && al_equal(head(f), sym("__xa_newtype_meta")))) {
      const m2 = (
        (al_truthy(strictP) && (instd === null))
          ? xaScanPreStCons(" ?user_types", nth(1n, f), mod)
          : mod
      );
      return xaScanPreMetasLoop(tail(forms), m2, instd, (al_truthy(strictP) ? xaNtGenfnCount(f, mod) : 0n), strictP);
    } else if ((pairp(f) && al_equal(head(f), sym("__xa_data_meta")))) {
      const m1 = xaScanPreDataMeta(f, mod);
      const m2 = (
        (al_truthy(strictP) && (instd === null))
          ? xaScanPreStCons(" ?user_types", nth(1n, f), m1)
          : m1
      );
      const vm = (pairp(tail(tail(tail(f)))) ? nth(3n, f) : null);
      return xaScanPreMetasLoop(tail(forms), m2, instd, (al_truthy(strictP) ? (1n + xaDataGenfnCount(vm, 0n)) : 0n), strictP);
    } else if ((pairp(f) && (al_equal(head(f), sym("defun")) || al_equal(head(f), sym("defun-local"))))) {
      const fn0 = (pairp(tail(f)) ? xaDefHdrName(nth(1n, f)) : null);
      const mod0a = ((al_truthy(strictP) && al_truthy(instd) && (!(fn0 === null))) ? xaScanPreStPut((" ?std_fn:" + al_str(fn0)), true, mod) : ((al_truthy(strictP) && (instd === null) && al_equal(genleft, 0n) && (!(fn0 === null))) ? xaScanPreStPut((" ?std_fn:" + al_str(fn0)), null, mod) : mod));
      const mod0b = ((al_truthy(strictP) && (genleft > 0n) && (!(fn0 === null))) ? xaScanPreStPut((" ?genfn:" + al_str(fn0)), true, mod0a) : ((al_truthy(strictP) && (instd === null) && al_equal(genleft, 0n) && (!(fn0 === null))) ? xaScanPreStPut((" ?genfn:" + al_str(fn0)), null, mod0a) : mod0a));
      const ngl = ((genleft > 0n) ? (genleft - 1n) : 0n);
      const mod1 = (
        ((instd === null) && (!(fn0 === null)) && al_truthy(xaPubStdNameP(al_str(fn0))))
          ? xaScanPreMarkUserStd(al_str(fn0), mod0b)
          : mod0b
      );
      const tt = xaCmodTyptbl(mod1);
      const st = ((tt === null) ? null : head(tail(tt)));
      const hasg = ((!(st === null)) ? xaSbHasP(" ?has_gen", st) : null);
      const hasla = ((!(st === null)) ? xaSbHasP(" ?has_let_ann", st) : null);
      if ((al_truthy(hasg) && al_truthy(hasla))) {
        return xaScanPreMetasLoop(tail(forms), mod1, instd, ngl, strictP);
      } else if (((hasg === null) && al_truthy(xaScanPreDefunHasParamP(f, st)))) {
        const mod2 = xaScanPreMarkGen(mod1);
        const mod3 = (
          ((instd === null) &&
            (hasla === null) &&
            al_equal(xaScanPreDefunHoIn(f, st, xaCmodContractsP(mod1)), 3n))
            ? xaScanPreMarkLetAnn(mod2)
            : mod2
        );
        return xaScanPreMetasLoop(tail(forms), mod3, instd, ngl, strictP);
      } else if ((instd === null)) {
        const hk = xaScanPreDefunHoIn(f, st, xaCmodContractsP(mod1));
        if (al_equal(hk, 3n)) {
          return xaScanPreMetasLoop(tail(forms), xaScanPreMarkLetAnn(mod1), instd, ngl, strictP);
        } else if (al_truthy(hasg)) {
          return xaScanPreMetasLoop(tail(forms), mod1, instd, ngl, strictP);
        } else if (al_equal(hk, 2n)) {
          return xaScanPreMetasLoop(tail(forms), xaScanPreMarkHoStrong(mod1), instd, ngl, strictP);
        } else if (al_equal(hk, 1n)) {
          return xaScanPreMetasLoop(tail(forms), xaScanPreMarkHo(mod1), instd, ngl, strictP);
        } else {
          return xaScanPreMetasLoop(tail(forms), mod1, instd, ngl, strictP);
        }
      } else {
        return xaScanPreMetasLoop(tail(forms), mod1, instd, ngl, strictP);
      }
    } else {
      const tt = xaCmodTyptbl(mod);
      const st = ((tt === null) ? null : head(tail(tt)));
      const hasg = ((!(st === null)) ? xaSbHasP(" ?has_gen", st) : null);
      const hasla = ((!(st === null)) ? xaSbHasP(" ?has_let_ann", st) : null);
      if (((instd === null) && ((hasg === null) || (hasla === null)))) {
        const hk = xaScanPreHoLoop([cons(f, null)], 0n, null);
        if (al_equal(hk, 3n)) {
          return xaScanPreMetasLoop(tail(forms), xaScanPreMarkLetAnn(mod), instd, 0n, strictP);
        } else if (al_truthy(hasg)) {
          return xaScanPreMetasLoop(tail(forms), mod, instd, 0n, strictP);
        } else if (al_equal(hk, 2n)) {
          return xaScanPreMetasLoop(tail(forms), xaScanPreMarkHoStrong(mod), instd, 0n, strictP);
        } else if (al_equal(hk, 1n)) {
          return xaScanPreMetasLoop(tail(forms), xaScanPreMarkHo(mod), instd, 0n, strictP);
        } else {
          return xaScanPreMetasLoop(tail(forms), mod, instd, 0n, strictP);
        }
      } else {
        return xaScanPreMetasLoop(tail(forms), mod, instd, 0n, strictP);
      }
    }
  }
}

/**
 * Pre-pass populating struct/data metas, user-shadowed stdlib names, and `" ?has_gen"` before scanning signatures; the
 * defmacro expander's scratch sandbox compile (`xa-macro-scratch-caps`) drops the host's `--strict-types`.
 */
export function xaScanPreMetas(forms: unknown, mod00: unknown): unknown {
  const _chk = xaCheckStrictNotcConflict(mod00);
  const cspec = xaCmodCaps(mod00);
  const mod = (
    (al_truthy(xaCmodStrictTypesP(mod00)) &&
      al_truthy(xaCmodSandboxP(mod00)) &&
      pairp(cspec) &&
      al_eq(head(cspec), sym("xa-macro-scratch")))
      ? xaCmodSetCflags(mod00, xaCflagsDropStrict(xaCmodCflags(mod00)))
      : mod00
  );
  const strictP = xaCmodStrictTypesP(mod);
  const mod0 = (al_truthy(strictP) ? xaScanPreMarkGen(mod) : mod);
  return xaScanPreMetasLoop(forms, xaNtScanSeed(forms, mod0), null, 0n, strictP);
}

/** Returns `cflags` with slot 8 (`strict-tc`) cleared, preserving slots 0..7 and slots 9..11 (`mt-opts`, `acr-preempt`, fp-contract key). */
export function xaCflagsDropStrict(cf: unknown): unknown {
  const mt = xaNthSafe(9n, cf);
  const acr = xaNthSafe(10n, cf);
  return xaCflagsKeep11(
    ((!(acr === null)) ? [
      xaNthSafe(0n, cf),
      xaNthSafe(1n, cf),
      xaNthSafe(2n, cf),
      xaNthSafe(3n, cf),
      xaNthSafe(4n, cf),
      xaNthSafe(5n, cf),
      xaNthSafe(6n, cf),
      xaNthSafe(7n, cf),
      null,
      mt,
      acr
    ] : ((!(mt === null)) ? [
      xaNthSafe(0n, cf),
      xaNthSafe(1n, cf),
      xaNthSafe(2n, cf),
      xaNthSafe(3n, cf),
      xaNthSafe(4n, cf),
      xaNthSafe(5n, cf),
      xaNthSafe(6n, cf),
      xaNthSafe(7n, cf),
      null,
      mt
    ] : [
      xaNthSafe(0n, cf),
      xaNthSafe(1n, cf),
      xaNthSafe(2n, cf),
      xaNthSafe(3n, cf),
      xaNthSafe(4n, cf),
      xaNthSafe(5n, cf),
      xaNthSafe(6n, cf),
      xaNthSafe(7n, cf)
    ])),
    cf
  );
}

/** Full compiler scan entry point running pure/module/seeded-macro expansion before collecting functions and metadata. */
export function xaScanTopLoopIf(forms: unknown, mod: unknown, ifm: unknown): unknown {
  const _pchk = xaCheckPureSyntax(forms);
  const _nchk = xaModChkNestedModimp(forms);
  const mforms = (al_truthy(xaModHasFormsP(forms)) ? xaExpandModulesIf(forms, ifm) : forms);
  const xforms = xaExpandMacrosSeeded(mforms, ifm);
  return xaScanTopRaw(xforms, xaScanPreMetas(xforms, mod));
}

/** Whole-program compiler scan entry point expanding modules/macros and building the `xa-cmod` symbol/function tables. */
export function xaScanTopLoop(forms: unknown, mod: unknown): unknown {
  return xaScanTopLoopIf(forms, mod, null);
}

/**
 * Fast entry when FORMS is already the exact output of xa-prep-forms-opts /
 * xa-prep-forms-with (pure-syntax, nested-modimp,
 * module expansion, and macro expansion have already run).
 */
export function xaScanTopLoopPre(forms: unknown, mod: unknown): unknown {
  return xaScanTopRaw(forms, xaScanPreMetas(forms, mod));
}

/** Walks already-expanded top-level forms to register functions, exports, FFI declarations, and top-level expressions in `xa-cmod`. */
export function xaScanTopRaw(forms: unknown, mod: unknown): unknown {
  if ((forms === null)) {
    const v = tail(tail(tail(mod)));
    const ffi0 = xaCmodFfi(mod);
    const mod0 = xaCmodWithV(
      mod,
      mapPut(mapPut(mapPut(v, 1n, reverse(al_at(v, 1n))), 4n, reverse(al_at(v, 4n))), 16n, reverse(al_at(v, 16n)))
    );
    const mod1 = (pairp(ffi0) ? xaCmodSetFfi(mod0, cons(reverse(head(ffi0)), reverse(tail(ffi0)))) : mod0);
    return xaScanFinishPendingContracts(mod1);
  } else {
    const rw = xaScanCbRewriteTop(head(forms));
    if ((!(tail(rw) === null))) {
      return xaScanTopRaw(cons(head(rw), tail(forms)), xaScanCbNote(tail(rw), mod));
    } else {
      const f = head(forms);
      const rem = tail(forms);
      if ((pairp(f) &&
        (al_equal(head(f), sym("__xa_struct_meta")) ||
          al_equal(head(f), sym("__xa_type_meta")) ||
          al_equal(head(f), sym("__xa_mod_priv_meta")) ||
          al_equal(head(f), sym("__xa_std_begin")) ||
          al_equal(head(f), sym("__xa_std_end")) ||
          al_equal(head(f), sym("__xa_newtype_meta"))))) {
        return xaScanTopRaw(rem, mod);
      } else if ((pairp(f) && al_equal(head(f), sym("__xa_data_meta")))) {
        return xaScanTopRaw(rem, mod);
      } else if ((pairp(f) && al_equal(head(f), sym("__xa_mod_top")))) {
        return xaScanTopRaw(cons(nth(2n, f), rem), mod);
      } else if ((pairp(f) && al_equal(head(f), sym("defun")))) {
        return xaScanDefun(f, null, rem, mod);
      } else if ((pairp(f) && al_equal(head(f), sym("defun-local")))) {
        return xaScanDefun(f, true, rem, mod);
      } else if ((pairp(f) && al_equal(head(f), sym("export")))) {
        return xaScanExport(tail(f), rem, mod);
      } else if ((pairp(f) && al_equal(head(f), sym("extern-c")))) {
        return xaScanExternC(f, rem, mod);
      } else if ((pairp(f) && al_equal(head(f), sym("export-c")))) {
        return xaScanExportC(f, rem, mod);
      } else if ((pairp(f) && al_equal(head(f), sym("defvar")))) {
        return xaScanDefvar(f, rem, mod);
      } else {
        const f1 = xaRefLowerAsserts(f, xaCmodContractsP(mod));
        const v = tail(tail(tail(mod)));
        const mod2 = xaCmodWithV(mod, mapPut(v, 4n, cons(f1, al_at(v, 4n))));
        return xaScanTopRaw(rem, mod2);
      }
    }
  }
}

/** Zero-allocation spine-walking step for `xa-scan-has-ffi-cb-p`, pushing only nested compound subforms. */
export function xaScanFfiCbSpine(e: unknown, stk: unknown): unknown {
  if (pairp(e)) {
    const a = head(e);
    return xaScanFfiCbSpine(tail(e), (pairp(a) ? cons(a, stk) : stk));
  } else {
    return xaScanHasFfiCbP(stk);
  }
}

/** Fast explicit-stack predicate testing whether any raw `(ffi-callback ...)` form occurs outside quoted data. */
export function xaScanHasFfiCbP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((pairp(e) === null)) {
      return xaScanHasFfiCbP(rem);
    } else {
      const hd = head(e);
      if (symbolp(hd)) {
        if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")))) {
          return xaScanHasFfiCbP(rem);
        } else if (al_eq(hd, sym("ffi-callback"))) {
          return true;
        } else {
          const s = al_str(hd);
          const n = al_len(s);
          if (((n > 0n) && al_truthy(xaStrHasUpperP(s, 0n, n)))) {
            const low = stringDowncase(s);
            if ((al_equal(low, "quote") || al_equal(low, "__xa_vec_lit"))) {
              return xaScanHasFfiCbP(rem);
            } else if (al_equal(low, "ffi-callback")) {
              return true;
            } else {
              return xaScanFfiCbSpine(tail(e), rem);
            }
          } else {
            return xaScanFfiCbSpine(tail(e), rem);
          }
        }
      } else if (pairp(hd)) {
        return xaScanFfiCbSpine(tail(e), cons(hd, rem));
      } else {
        return xaScanFfiCbSpine(tail(e), rem);
      }
    }
  }
}

/**
 * Rewrites raw `(ffi-callback ...)` forms in the code of top-level form `f` into opaque `__xa_ffi_cb` forms,
 * returning `(new-form . callback-target-names)` (names nil when nothing was rewritten).
 */
export function xaScanCbRewriteTop(f: unknown): unknown {
  if ((pairp(f) === null)) {
    return cons(f, null);
  } else if (((al_eq(head(f), sym("defun")) || al_eq(head(f), sym("defun-local"))) &&
    pairp(tail(f)) &&
    pairp(tail(tail(f))))) {
    const bd = tail(tail(tail(f)));
    if ((xaScanHasFfiCbP(bd) === null)) {
      return cons(f, null);
    } else {
      const r = xaFfiCbRewriteBody(bd);
      if ((tail(r) === null)) {
        return cons(f, null);
      } else {
        return cons(cons(head(f), cons(nth(1n, f), cons(nth(2n, f), head(r)))), tail(r));
      }
    }
  } else if ((al_eq(head(f), sym("extern-c")) ||
    al_eq(head(f), sym("export-c")) ||
    al_eq(head(f), sym("export")) ||
    al_eq(head(f), sym("__xa_struct_meta")) ||
    al_eq(head(f), sym("__xa_type_meta")) ||
    al_eq(head(f), sym("__xa_data_meta")) ||
    al_eq(head(f), sym("__xa_newtype_meta")) ||
    al_eq(head(f), sym("__xa_mod_priv_meta")) ||
    al_eq(head(f), sym("__xa_std_begin")) ||
    al_eq(head(f), sym("__xa_std_end")))) {
    return cons(f, null);
  } else if (al_eq(head(f), sym("__xa_mod_top"))) {
    return cons(f, null);
  } else {
    if ((xaScanHasFfiCbP([f]) === null)) {
      return cons(f, null);
    } else {
      const r = xaFfiCbRewriteBody([f]);
      if ((tail(r) === null)) {
        return cons(f, null);
      } else {
        return cons(head(head(r)), tail(r));
      }
    }
  }
}

/**
 * Records callback target functions as export roots (kept by tree shaking, excluded from closed-world rewrites)
 * and sets the `" ?ffi_cb_used"` marker in `stypes` so callback collection can skip callback-free modules.
 */
export function xaScanCbNote(afns: unknown, mod: unknown): unknown {
  const v = tail(tail(tail(mod)));
  const mod1 = xaCmodWithV(mod, mapPut(v, 16n, xaRevPrepend(afns, al_at(v, 16n))));
  const tt = xaCmodTyptbl(mod1);
  const ft = ((tt === null) ? null : head(tt));
  const st = ((tt === null) ? null : head(tail(tt)));
  return xaCmodSetTyptbl(mod1, [ft, xaSbPut(" ?ffi_cb_used", true, st)]);
}

/** Maps FFI parameter descriptors `((name . ffi-ty) ...)` into normalized gradual parameter types for `ftypes`. */
export function xaScanFfiParamNorms(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaScanFfiParamNorms(tail(ps), cons(xaFfiTypeToAlienNorm(tail(head(ps))), acc));
  }
}

/** Parses and registers a top-level `(extern-c ...)` declaration in `xa-cmod`'s FFI list, `ftypes`, and `stypes`. */
export function xaScanExternC(f: unknown, rem: unknown, mod: unknown): unknown {
  const decl = xaFfiParseExtern(f);
  const anm = xaFfiExtAlienName(decl);
  const ps = xaFfiExtParams(decl);
  const rty = xaFfiExtRet(decl);
  const ffi0 = xaCmodFfi(mod);
  const exts0 = (pairp(ffi0) ? head(ffi0) : null);
  const exps0 = (pairp(ffi0) ? tail(ffi0) : null);
  const mod1 = xaCmodSetFfi(mod, cons(cons(decl, exts0), exps0));
  const pnorms = xaScanFfiParamNorms(ps, null);
  const rnorm = xaFfiTypeToAlienNorm(rty);
  const mod2 = xaScanRecordFntype(anm, pnorms, rnorm, true, mod1);
  const tt = xaCmodTyptbl(mod2);
  const ft = ((tt === null) ? null : head(tt));
  const __th_1 = ((tt === null) ? null : head(tail(tt)));
  const __th_2 = xaSbPut(" ?has_extern_c", true, __th_1);
  const __th_3 = xaSbPut((" ?extern_c:" + anm), true, __th_2);
  const __th_4 = [ft, __th_3];
  const __th_5 = xaCmodSetTyptbl(mod2, __th_4);
  return xaScanTopRaw(rem, __th_5);
}

/** Parses and registers a top-level `(export-c ...)` declaration in `xa-cmod`'s FFI list and export roots. */
export function xaScanExportC(f: unknown, rem: unknown, mod: unknown): unknown {
  const decl = xaFfiParseExport(f);
  const afn = xaFfiExpAlienFn(decl);
  const ffi0 = xaCmodFfi(mod);
  const exts0 = (pairp(ffi0) ? head(ffi0) : null);
  const exps0 = (pairp(ffi0) ? tail(ffi0) : null);
  const mod1 = xaCmodSetFfi(mod, cons(exts0, cons(decl, exps0)));
  const v = tail(tail(tail(mod1)));
  const mod2 = xaCmodWithV(mod1, mapPut(v, 16n, cons(afn, al_at(v, 16n))));
  return xaScanTopRaw(rem, mod2);
}

/** Maps each ADT variant's integer discriminant tag under `"datatag:<tag>"` in `stypes` for type inference. */
export function xaScanDataPutTags(vmeta: unknown, tkey: unknown, st: unknown): unknown {
  if ((vmeta === null)) {
    return st;
  } else {
    const tagk = nth(1n, head(vmeta));
    return xaScanDataPutTags(tail(vmeta), tkey, xaSbPut(("datatag:" + al_str(tagk)), tkey, st));
  }
}

/** Appends symbols from an `(export ...)` form into `xa-cmod`'s export list (slot 16). */
export function xaScanExport(syms: unknown, rem: unknown, mod: unknown): unknown {
  if ((syms === null)) {
    return xaScanTopRaw(rem, mod);
  } else {
    const sname = al_str(head(syms));
    const v = tail(tail(tail(mod)));
    const mod2 = xaCmodWithV(mod, mapPut(v, 16n, cons(sname, al_at(v, 16n))));
    return xaScanExport(tail(syms), rem, mod2);
  }
}

/**
 * Parses bare, typed `(x T)`, and refined `(x T pred)` `defun` parameters under an optional function `tpset`
 * into names, normalized types, preds, and raw types.
 */
export function xaParseTypedParamsTp(ps: unknown, stypes: unknown, tpset: unknown, nacc: unknown, tacc: unknown, reqacc: unknown, rawacc: unknown, hastyp: unknown): unknown {
  if ((ps === null)) {
    return [reverse(nacc), reverse(tacc), hastyp, reverse(reqacc), reverse(rawacc)];
  } else {
    const p = head(ps);
    if (pairp(p)) {
      if (((xaAsmProperListP(p) === null) || (symbolp(head(p)) === null) || (pairp(tail(p)) === null))) {
        throw new Error("Invalid parameter specification");
      } else {
        const nm = head(p);
        const rawt = nth(1n, p);
        const _vchk = xaChkNotValuesType(rawt);
        const tp = xaNormTypeValIn(rawt, stypes, true, tpset, true);
        const tl2 = tail(tail(p));
        if ((tl2 === null)) {
          return xaParseTypedParamsTp(tail(ps), stypes, tpset, cons(nm, nacc), cons(tp, tacc), reqacc, cons(rawt, rawacc), (al_truthy(hastyp) ? hastyp : al_bool((!(al_equal(tp, 0n))))));
        } else if ((pairp(tl2) && (tail(tl2) === null))) {
          return xaParseTypedParamsTp(tail(ps), stypes, tpset, cons(nm, nacc), cons(tp, tacc), cons(head(tl2), reqacc), cons(rawt, rawacc), (al_truthy(hastyp) ? hastyp : al_bool((!(al_equal(tp, 0n))))));
        } else {
          throw new Error("Invalid parameter specification");
        }
      }
    } else if (al_truthy(xaRestMarkerP(p))) {
      const _rok = xaChkRestTailType(tail(ps));
      return xaParseTypedParamsTp(tail(ps), stypes, tpset, nacc, tacc, reqacc, rawacc, hastyp);
    } else {
      return xaParseTypedParamsTp(tail(ps), stypes, tpset, cons(p, nacc), cons(0n, tacc), reqacc, cons(null, rawacc), hastyp);
    }
  }
}

/** Stores or clears a function's normalized `(param-types . ret-type)` signature in `xa-cmod`'s gradual type table. */
export function xaScanRecordFntype(fname: unknown, ptypes: unknown, rtype: unknown, hastyp: unknown, mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const ft = ((tt === null) ? null : head(tt));
  const st = ((tt === null) ? null : head(tail(tt)));
  if ((al_truthy(hastyp) || (!(al_equal(rtype, 0n))))) {
    return xaCmodSetTyptbl(mod, [xaSbPut(fname, cons(ptypes, rtype), ft), st]);
  } else if (((!(ft === null)) && (!(xaSbGet(fname, ft) === null)))) {
    return xaCmodSetTyptbl(mod, [xaSbPut(fname, cons(ptypes, 0n), ft), st]);
  } else {
    return mod;
  }
}

/**
 * Records the 0-based `&rest` marker position of a variadic function under `" ?rest:<name>"` and marks
 * `" ?has_gen"` so its raw signature is kept and the precise checker drives its call sites, plus
 * `" ?has_rest"` so `xa-rest-any-p` lets every later `&rest` lookup run. A later non-variadic
 * redefinition of the same name clears the entry instead of leaving the stale one behind, so the
 * redefinition's call sites stop packing a rest list the new parameter list has no slot for.
 */
export function xaScanRecordRest(fname: unknown, rawps: unknown, mod: unknown): unknown {
  const ridx = xaRestMarkerIdx(rawps, 0n);
  const tt = xaCmodTyptbl(mod);
  const ft = ((tt === null) ? null : head(tt));
  const st = ((tt === null) ? null : head(tail(tt)));
  if ((ridx >= 0n)) {
    const __th_1 = st;
    const __th_2 = xaSbPut((" ?rest:" + fname), ridx, __th_1);
    const __th_3 = xaSbPut(" ?has_gen", true, __th_2);
    const __th_4 = xaSbPut(" ?has_rest", true, __th_3);
    const __th_5 = [ft, __th_4];
    return xaCmodSetTyptbl(mod, __th_5);
  } else if ((al_truthy(xaRestAnyP(st)) && al_truthy(xaSbHasP((" ?rest:" + fname), st)))) {
    return xaCmodSetTyptbl(mod, [ft, mapDel(st, (" ?rest:" + fname))]);
  } else {
    return mod;
  }
}

/**
 * True when a module's struct table may hold a `" ?rest:<name>"` entry: the scanner recorded a variadic
 * definition (`" ?has_rest"`) or an imported variadic sibling was registered (`" ?rest_ext"`). Without either,
 * the `&rest` lookups are skipped, so a module without `&rest` builds no `" ?rest:"` key strings at all.
 */
export function xaRestAnyP(st: unknown): unknown {
  return al_or(xaSbHasP(" ?has_rest", st), () => xaSbHasP(" ?rest_ext", st));
}

/** Records un-erased raw parameter/return types under `" ?gfn:<name>"` when the module defines generic structs, ADTs, or functions. */
export function xaScanRecordRawFntype(fname: unknown, rawptypes: unknown, rawrtype: unknown, hasret: unknown, mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const ft = ((tt === null) ? null : head(tt));
  const st = ((tt === null) ? null : head(tail(tt)));
  if (((st === null) || (xaSbGet(" ?has_gen", st) === null))) {
    return mod;
  } else {
    const nst = xaSbPut((" ?gfn:" + fname), cons(rawptypes, (al_truthy(hasret) ? rawrtype : null)), st);
    return xaCmodSetTyptbl(mod, [ft, nst]);
  }
}

/** Records explicit function-level type parameters under `" ?gfntp:<name>"` and marks `" ?has_gen"` in `stypes`. */
export function xaScanRecordFntparams(fname: unknown, fntparams: unknown, mod: unknown): unknown {
  if ((fntparams === null)) {
    return mod;
  } else {
    const tt = xaCmodTyptbl(mod);
    const ft = ((tt === null) ? null : head(tt));
    const __th_1 = ((tt === null) ? null : head(tail(tt)));
    const __th_2 = xaSbPut((" ?gfntp:" + fname), fntparams, __th_1);
    const __th_3 = xaSbPut(" ?has_gen", true, __th_2);
    const __th_4 = [ft, __th_3];
    return xaCmodSetTyptbl(mod, __th_4);
  }
}

/**
 * Extracts per-parameter uniqueness slots from a `defun` parameter list for affine ownership checking: a base string
 * for `!T`, `(bor . base)` for a `&T` borrow (Wave-T18), else nil.
 */
export function xaParseParamUniques(ps: unknown, uacc: unknown, hasu: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(uacc), hasu);
  } else {
    const p = head(ps);
    if ((pairp(p) && pairp(tail(p)))) {
      const rawt = nth(1n, p);
      const slot = xaBorParamSlot(rawt);
      return xaParseParamUniques(tail(ps), cons(slot, uacc), (al_truthy(hasu) ? hasu : al_bool((!(slot === null)))));
    } else {
      return xaParseParamUniques(tail(ps), cons(null, uacc), hasu);
    }
  }
}

/**
 * Records a function's uniqueness signature in `utbl` (marking `?has_uniq` when used) and its capability
 * spec in `fncaps`.
 */
export function xaScanRecordFnmeta(fname: unknown, paramu: unknown, runiq: unknown, cspec: unknown, mod: unknown): unknown {
  const haspu = head(paramu);
  const hasu = (al_truthy(haspu) ? haspu : al_bool((!(runiq === null))));
  const uval = (al_truthy(hasu) ? cons(tail(paramu), runiq) : null);
  const ut0 = xaSbPut(fname, uval, xaCmodUtbl(mod));
  const low = stringDowncase(fname);
  const ut1 = (al_equal(low, fname) ? ut0 : xaSbPut(low, uval, ut0));
  const ut2 = (al_truthy(xaSbHasP(" ?saw_fnmeta", ut1)) ? ut1 : xaSbPut(" ?saw_fnmeta", true, ut1));
  const ut3 = (
    (al_truthy(hasu) && (xaSbHasP(" ?has_uniq", ut2) === null))
      ? xaSbPut(" ?has_uniq", true, ut2)
      : ut2
  );
  const ut4 = (al_truthy(haspu) ? xaSbPut(" ?uq_pfns", cons(fname, xaSbGetVal(" ?uq_pfns", ut3)), ut3) : ut3);
  const mod1 = xaCmodSetUtbl(mod, ut4);
  return xaCmodSetFncaps(mod1, xaSbPut(fname, cspec, xaCmodFncaps(mod1)));
}

/**
 * The inferred type describes the primary value independently of its arity.
 * Returns the declared multi-value return count for a function from `cflags` slot 5, or nil if single/undeclared.
 */
export function xaCmodDeclaredRetcnt(fname: unknown, mod: unknown): unknown {
  return xaSbGetVal(fname, xaNthSafe(5n, xaCmodCflags(mod)));
}

/**
 * Explicit-stack validator checking that every `(fn (A ...) R eff)` and effect-list type argument inside `stk`
 * only references effect variables declared in `effset`.
 */
export function xaValidateFnTypeEffs(stk: unknown, effset: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((pairp(x) && al_truthy(xaAsmProperListP(x)) && symbolp(head(x)))) {
      const hs = stringDowncase(al_str(head(x)));
      const args = tail(x);
      if ((al_equal(hs, "fn") && al_equal(xaListLen(args), 3n) && al_truthy(xaAsmProperListP(head(args))))) {
        const _eok = xaParseFnTypeEff(nth(2n, args), effset, true);
        return xaValidateFnTypeEffs(xaRevPrepend(head(args), cons(nth(1n, args), rem)), effset);
      } else if ((al_equal(hs, "fn") && al_equal(xaListLen(args), 2n) && al_truthy(xaAsmProperListP(head(args))))) {
        return xaValidateFnTypeEffs(xaRevPrepend(head(args), cons(nth(1n, args), rem)), effset);
      } else if (al_truthy(xaEffListTargP(x))) {
        const _eok = xaParseFnTypeEff(x, effset, true);
        return xaValidateFnTypeEffs(rem, effset);
      } else {
        return xaValidateFnTypeEffs(xaRevPrepend(args, rem), effset);
      }
    } else {
      const ev = xaEffTokenName(x);
      if ((stringp(ev) && ((effset === null) || (xaSbHasP(ev, effset) === null)))) {
        throw new Error(("Capability error: undeclared effect variable !" + ev));
      } else {
        return xaValidateFnTypeEffs(rem, effset);
      }
    }
  }
}

/**
 * Validates that a `struct`/`data`/`type` body only mentions effect variables its header declares,
 * rejecting a stray `!e` in a field, variant, or alias type with the same error a `def` signature raises.
 */
export function xaValidateTdeclEffs(rawts: unknown, effparams: unknown): unknown {
  return xaValidateFnTypeEffs(rawts, ((effparams === null) ? null : xaStrListToAvl(effparams, null)));
}

/** Records function-level effect parameters (` ?gfneff:`) and declared effect-var caps (` ?fneffdecl:`) in `stypes`. */
export function xaScanRecordFneff(fname: unknown, fneffparams: unknown, fneffdecl: unknown, mod: unknown): unknown {
  if (((fneffparams === null) && (fneffdecl === null))) {
    return mod;
  } else {
    const tt = xaCmodTyptbl(mod);
    const ft = ((tt === null) ? null : head(tt));
    const st0 = ((tt === null) ? null : head(tail(tt)));
    const st1 = (
      (fneffparams === null)
        ? st0
        : xaSbPut(" ?has_gen", true, xaSbPut((" ?gfneff:" + fname), fneffparams, st0))
    );
    const st2 = (
      (fneffdecl === null)
        ? st1
        : xaSbPut(" ?has_fneffdecl", true, xaSbPut((" ?fneffdecl:" + fname), fneffdecl, st1))
    );
    return xaCmodSetTyptbl(mod, [ft, st2]);
  }
}

/** Records raw parameter and return type annotations under `" ?ffi_raw:<name>"` in `stypes` for exact `export-c` checking. */
export function xaScanRecordFfiRawFntype(fname: unknown, rawptypes: unknown, rawrtype: unknown, hasret: unknown, mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const ft = ((tt === null) ? null : head(tt));
  const __th_1 = ((tt === null) ? null : head(tail(tt)));
  const __th_2 = xaSbPut((" ?ffi_raw:" + fname), cons(rawptypes, (al_truthy(hasret) ? rawrtype : null)), __th_1);
  const __th_3 = [ft, __th_2];
  return xaCmodSetTyptbl(mod, __th_3);
}

/** Records a function's declared `values` return arity in `cflags` slot 5 while preserving slots 6..9 (`no-tc`, `pend`, `strict-tc`, `mt-opts`) and slot 11. */
export function xaScanRecordDeclaredRetcnt(fname: unknown, hasret: unknown, rawret: unknown, mod: unknown): unknown {
  const cf = xaCmodCflags(mod);
  const declared = xaNthSafe(5n, cf);
  const pend = xaNthSafe(7n, cf);
  const strict = xaNthSafe(8n, cf);
  const mt = xaNthSafe(9n, cf);
  if (((hasret === null) && (!(al_truthy(xaSbHasP(fname, declared)))))) {
    return mod;
  } else {
    const arity = (al_truthy(hasret) ? xaAirLRetCountFromType(rawret) : null);
    const updated = xaSbPut(fname, arity, declared);
    const ncf = ((!(mt === null)) ? [
      xaNthSafe(0n, cf),
      xaNthSafe(1n, cf),
      xaNthSafe(2n, cf),
      xaNthSafe(3n, cf),
      null,
      updated,
      xaNthSafe(6n, cf),
      pend,
      strict,
      mt
    ] : ((!(strict === null)) ? [
      xaNthSafe(0n, cf),
      xaNthSafe(1n, cf),
      xaNthSafe(2n, cf),
      xaNthSafe(3n, cf),
      null,
      updated,
      xaNthSafe(6n, cf),
      pend,
      strict
    ] : ((!(pend === null)) ? [
      xaNthSafe(0n, cf),
      xaNthSafe(1n, cf),
      xaNthSafe(2n, cf),
      xaNthSafe(3n, cf),
      null,
      updated,
      xaNthSafe(6n, cf),
      pend
    ] : [
      xaNthSafe(0n, cf),
      xaNthSafe(1n, cf),
      xaNthSafe(2n, cf),
      xaNthSafe(3n, cf),
      null,
      updated,
      xaNthSafe(6n, cf)
    ])));
    return xaCmodSetCflags(mod, xaCflagsKeep11(ncf, cf));
  }
}

/** Records or clears a deferred multi-value `ensures` contract spec in `cflags` slot 7 while preserving slots 8..9 (`strict-tc`, `mt-opts`) and slot 11. */
export function xaScanRecordPendingContract(fname: unknown, spec: unknown, mod: unknown): unknown {
  const cf = xaCmodCflags(mod);
  const pend = xaNthSafe(7n, cf);
  const strict = xaNthSafe(8n, cf);
  const mt = xaNthSafe(9n, cf);
  if (((spec === null) && ((pend === null) || (!(al_truthy(xaSbHasP(fname, pend))))))) {
    return mod;
  } else {
    const updated = xaSbPut(fname, spec, pend);
    return xaCmodSetCflags(
      mod,
      xaCflagsKeep11(
        ((!(mt === null)) ? [
          xaNthSafe(0n, cf),
          xaNthSafe(1n, cf),
          xaNthSafe(2n, cf),
          xaNthSafe(3n, cf),
          xaNthSafe(4n, cf),
          xaNthSafe(5n, cf),
          xaNthSafe(6n, cf),
          updated,
          strict,
          mt
        ] : ((!(strict === null)) ? [
          xaNthSafe(0n, cf),
          xaNthSafe(1n, cf),
          xaNthSafe(2n, cf),
          xaNthSafe(3n, cf),
          xaNthSafe(4n, cf),
          xaNthSafe(5n, cf),
          xaNthSafe(6n, cf),
          updated,
          strict
        ] : [
          xaNthSafe(0n, cf),
          xaNthSafe(1n, cf),
          xaNthSafe(2n, cf),
          xaNthSafe(3n, cf),
          xaNthSafe(4n, cf),
          xaNthSafe(5n, cf),
          xaNthSafe(6n, cf),
          updated
        ])),
        cf
      )
    );
  }
}

/** Builds AIR return-arity definition records from scanned module functions for deferred multi-value contract wrapping. */
export function xaContractRetcntDefs(names: unknown, funs: unknown, declarations: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const name = head(names);
    const fn = xaSbGetVal(name, funs);
    const body = nth(3n, fn);
    const externP = al_bool((body === null));
    const params = xaBeLeafSpTyList(nth(2n, fn), null);
    const scalarP = al_equal(xaSbGetVal(name, declarations), 1n);
    const arity = ((al_truthy(externP) && (!al_truthy(scalarP))) ? -1n : 1n);
    const item = [name, null, arity, 0n, body, null, null, null, (al_truthy(externP) ? externP : scalarP), params];
    return xaContractRetcntDefs(tail(names), funs, declarations, cons(item, acc));
  }
}

/** Wrap deferred `ensures` after all ownership signatures and return counts are known. */
export function xaWrapPendingContractsLoop(names: unknown, pend: unknown, counts: unknown, declarations: unknown, state: unknown, funs: unknown): unknown {
  if ((names === null)) {
    return funs;
  } else {
    const fname = head(names);
    const spec = xaSbGetVal(fname, pend);
    if ((spec === null)) {
      return xaWrapPendingContractsLoop(tail(names), pend, counts, declarations, state, funs);
    } else {
      const frec = xaSbGetVal(fname, funs);
      const params = nth(2n, frec);
      const realBody = nth(3n, frec);
      const decl = xaSbGetVal(fname, declarations);
      const infRc = xaAirLRetcntCapacity(xaAirLInferFnRetcnt(realBody, xaBeLeafSpTyList(params, null), counts));
      const retcnt = (al_equal(decl, 1n) ? 1n : (((!(decl === null)) && (decl > infRc)) ? decl : infRc));
      const enss = nth(1n, spec);
      const results = xaContractResultNames(((retcnt > 8n) ? 8n : retcnt), 0n, null);
      const copies = xaCcCopyBinds(fname, params, nth(3n, spec), enss, realBody, results, state);
      const wbody = xaWrapContractsMvUq(
        fname,
        nth(0n, spec),
        enss,
        nth(2n, spec),
        realBody,
        retcnt,
        copies,
        nth(4n, spec)
      );
      const nfrec = [nth(0n, frec), nth(1n, frec), params, wbody];
      return xaWrapPendingContractsLoop(tail(names), pend, counts, declarations, state, xaSbPut(fname, nfrec, funs));
    }
  }
}

/** Wraps deferred `ensures` contracts once all module functions and return declarations are scanned, clearing slot 7 and preserving slot 8 (`strict-tc`) and slot 11. */
export function xaScanFinishPendingContracts(mod: unknown): unknown {
  const cf = xaCmodCflags(mod);
  const pend = xaNthSafe(7n, cf);
  const strict = xaNthSafe(8n, cf);
  if ((pend === null)) {
    return mod;
  } else {
    const funs = xaCmodXcmfuns(mod);
    const names = xaCmodXcmfunord(mod);
    const declarations = xaNthSafe(5n, cf);
    const defs = xaContractRetcntDefs(names, funs, declarations, null);
    const seed = xaAirLFnsigsToRetmapDefs(defs, new Map());
    const counts = xaAirLRetcntFpLoop(defs, seed, al_wrap((xaListLen(defs) + 2n)));
    const globs = xaCmodXcmglobs(mod);
    const utbl = xaUqBuildTbl(funs, xaCmodUtbl(mod), globs);
    const stypes = nth(1n, xaCmodTyptbl(mod));
    const nfuns = xaWrapPendingContractsLoop(names, pend, counts, declarations, [funs, utbl, globs, stypes], funs);
    const v = tail(tail(tail(mod)));
    const mod1 = xaCmodWithV(mod, mapPut(v, 0n, nfuns));
    return xaCmodSetCflags(
      mod1,
      xaCflagsKeep11(
        (
          (!(strict === null))
            ? [
              xaNthSafe(0n, cf),
              xaNthSafe(1n, cf),
              xaNthSafe(2n, cf),
              xaNthSafe(3n, cf),
              xaNthSafe(4n, cf),
              declarations,
              xaNthSafe(6n, cf),
              null,
              strict
            ]
            : [
              xaNthSafe(0n, cf),
              xaNthSafe(1n, cf),
              xaNthSafe(2n, cf),
              xaNthSafe(3n, cf),
              xaNthSafe(4n, cf),
              declarations,
              xaNthSafe(6n, cf)
            ]
        ),
        cf
      )
    );
  }
}

/**
 * Records pre-`-O2` compiler-generated raw-i64 struct accessors and constructors/updaters in `stypes` so
 * downstream `-O2` body rewrites on user wrapper functions never drop 61-bit `i64` runtime guards.
 */
export function xaScanRecordRawI64Fn(fname: unknown, body: unknown, rtype: unknown, mod: unknown): unknown {
  const isref = xaTypBodyIsRawI64RefP(body);
  const isctor = (
    (!al_truthy(isref))
      ? (al_truthy(xaTypStructAllI64P(rtype, mod)) ? xaTypBodyIsRawI64CtorP(body) : null)
      : null
  );
  const tt = xaCmodTyptbl(mod);
  const ft = ((tt === null) ? null : head(tt));
  const st0 = ((tt === null) ? null : head(tail(tt)));
  const rk = (" ?ri64ref:" + fname);
  const ck = (" ?ri64ctor:" + fname);
  if ((al_truthy(isref) || al_truthy(isctor))) {
    const __th_1 = st0;
    const __th_2 = xaSbPut(" ?ri64_tracked", true, __th_1);
    const __th_3 = xaSbPut(rk, (al_truthy(isref) ? true : null), __th_2);
    const __th_4 = xaSbPut(ck, (al_truthy(isctor) ? true : null), __th_3);
    const __th_5 = [ft, __th_4];
    return xaCmodSetTyptbl(mod, __th_5);
  } else if (((!(st0 === null)) && (al_truthy(xaSbHasP(rk, st0)) || al_truthy(xaSbHasP(ck, st0))))) {
    const st1 = (al_truthy(xaSbHasP(rk, st0)) ? xaSbPut(rk, null, st0) : st0);
    const st2 = (al_truthy(xaSbHasP(ck, st1)) ? xaSbPut(ck, null, st1) : st1);
    return xaCmodSetTyptbl(mod, [ft, st2]);
  } else {
    return mod;
  }
}

/** Register a function after validating its name, parameters, contracts, and capabilities. */
export function xaScanDefun(f: unknown, isloc: unknown, rem: unknown, mod: unknown): unknown {
  const hdr = nth(1n, f);
  const isgenfn = pairp(hdr);
  const hinfo = (al_truthy(isgenfn) ? xaParseFnHdr(hdr, "Function error") : null);
  const fname = (al_truthy(isgenfn) ? al_str(head(hdr)) : al_str(hdr));
  const _fok = (
    ((al_len(fname) === 12n) && al_equal(stringDowncase(fname), "ffi-callback"))
      ? (() => { throw new Error("Cannot define ffi-callback: it is a reserved form"); })()
      : true
  );
  const fntparams = (al_truthy(isgenfn) ? nth(2n, hinfo) : null);
  const fneffparams = (al_truthy(isgenfn) ? nth(3n, hinfo) : null);
  const fntpset = ((fntparams === null) ? null : xaStrListToAvl(fntparams, null));
  const fneffset = ((fneffparams === null) ? null : xaStrListToAvl(fneffparams, null));
  const _sbok = (
    al_truthy(xaCmodSandboxP(mod))
      ? (() => {
        const low = stringDowncase(fname);
        if (((al_len(low) >= 5n) && al_equal(al_sub(low, 0n, 5n), "__xa_"))) {
          throw new Error("Sandbox forbids redefining stdlib/internal functions");
        } else if (((al_len(low) >= 7n) &&
          (al_equal(al_sub(low, 0n, 7n), "xa-std-") ||
            ((al_len(low) >= 8n) && al_equal(al_sub(low, 0n, 8n), "xa-pvec-"))) &&
          (!(xaSbGet(fname, xaCmodXcmfuns(mod)) === null)))) {
          throw new Error("Sandbox forbids redefining stdlib/internal functions");
        } else {
          return true;
        }
      })()
      : true
  );
  const tt0 = xaCmodTyptbl(mod);
  const stypes = ((tt0 === null) ? null : head(tail(tt0)));
  const pr = xaParseTypedParamsTp(nth(2n, f), stypes, fntpset, null, null, null, null, null);
  const pu = xaParseParamUniques(nth(2n, f), null, null);
  const params = head(pr);
  const ptypes = nth(1n, pr);
  const hastyp = nth(2n, pr);
  const preqs = nth(3n, pr);
  const rawptypes = nth(4n, pr);
  const sig = xaSplitDefunSig(tail(tail(tail(f))));
  const retsp = (
    al_truthy(head(sig))
      ? xaSplitRetRefinementTp(nth(1n, sig), stypes, true, fntpset)
      : cons(null, null)
  );
  const rawret = head(retsp);
  const retpred = tail(retsp);
  const rtype = (al_truthy(head(sig)) ? xaNormTypeValIn(rawret, stypes, true, fntpset, true) : 0n);
  const _lin = xaVlinCheckSignature(params, ptypes, rtype, rawptypes, rawret);
  const _effok = (
    (al_truthy(hastyp) || al_truthy(head(sig)) || al_truthy(xaAirLHasNonnilP(rawptypes)))
      ? xaValidateFnTypeEffs((al_truthy(head(sig)) ? cons(rawret, rawptypes) : rawptypes), fneffset)
      : true
  );
  const runiq = ((al_truthy(head(sig)) && al_truthy(xaTypeIsUniqueP(rawret))) ? xaTypeUniqueBase(rawret) : null);
  const _bret = (al_truthy(head(sig)) ? xaBorChkNotHere(rawret) : true);
  const cres = (al_truthy(nth(2n, sig)) ? xaParseFnCapSpecIn(nth(3n, sig), fneffset) : null);
  const cspec = ((cres === null) ? null : nth(0n, cres));
  const fneffdecl = ((cres === null) ? null : nth(1n, cres));
  const cr = xaSplitDefunContracts(nth(4n, sig), null, null, null);
  const ccp = xaCmodContractsP(mod);
  const reqs = xaRefLowerAssertList(xaAppendFast(preqs, head(cr)), ccp, null);
  const enss = xaRefLowerAssertList(((retpred === null) ? nth(1n, cr) : cons(retpred, nth(1n, cr))), ccp, null);
  const decs = xaRefLowerAssertList(nth(2n, cr), ccp, null);
  const realBody = xaRefLowerAsserts(nth(3n, cr), ccp);
  const hascon = (al_bool((!(reqs === null))) || (al_bool((!(enss === null))) || al_bool((!(decs === null)))));
  const declRc = (al_truthy(head(sig)) ? xaAirLRetCountFromType(rawret) : null);
  const puniq = (al_truthy(tail(pu)) ? head(pu) : null);
  const deferEns = (
    al_truthy(xaCmodContractsP(mod))
      ? ((!(enss === null)) ? (al_truthy(puniq) ? puniq : al_bool((!(al_equal(declRc, 1n))))) : null)
      : null
  );
  const body = (
    (al_truthy(xaCmodContractsP(mod)) && al_truthy(hascon) && (deferEns === null))
      ? xaWrapContractsMvUq(fname, reqs, enss, decs, realBody, 1n, null, runiq)
      : realBody
  );
  const arity = ((xaRestMarkerIdx(params, 0n) < 0n) ? xaListLen(params) : -1n);
  const v0 = tail(tail(tail(mod)));
  const isnew = al_bool((xaSbGet(fname, al_at(v0, 0n)) === null));
  const nlocs = xaScanDefunLocflag(fname, isloc, al_at(v0, 15n));
  const mod0a0 = xaCmodWithV(mod, mapPut(v0, 15n, nlocs));
  const mod0a = (
    ((isnew === null) || al_truthy(hastyp) || (!(al_equal(rtype, 0n))))
      ? xaScanRecordFntype(fname, ptypes, rtype, hastyp, mod0a0)
      : mod0a0
  );
  const mod0r = (
    (al_truthy(isnew) && al_equal(rtype, 0n))
      ? mod0a
      : xaScanRecordRawI64Fn(fname, realBody, rtype, mod0a)
  );
  const mod0gt = (
    (al_truthy(isnew) && (fntparams === null))
      ? mod0r
      : xaScanRecordFntparams(fname, fntparams, mod0r)
  );
  const mod0g = (
    (al_truthy(isnew) && (fneffparams === null) && (fneffdecl === null))
      ? mod0gt
      : xaScanRecordFneff(fname, fneffparams, fneffdecl, mod0gt)
  );
  const mod0gr = xaScanRecordRest(fname, nth(2n, f), mod0g);
  const mod0b = xaScanRecordRawFntype(fname, rawptypes, rawret, head(sig), mod0gr);
  const mod0f = (
    (al_truthy(hastyp) || al_truthy(head(sig)))
      ? xaScanRecordFfiRawFntype(fname, rawptypes, rawret, head(sig), mod0b)
      : mod0b
  );
  const mod0t = (
    (al_truthy(isnew) && (head(sig) === null))
      ? mod0f
      : xaScanRecordDeclaredRetcnt(fname, head(sig), rawret, mod0f)
  );
  const mod0p = (
    (al_truthy(isnew) && (deferEns === null))
      ? mod0t
      : xaScanRecordPendingContract(fname, (al_truthy(deferEns) ? [reqs, enss, decs, puniq, runiq] : null), mod0t)
  );
  const mod0 = xaScanRecordFnmeta(fname, cons(tail(pu), head(pu)), runiq, cspec, mod0p);
  const hit = xaSbGet(fname, xaCmodXcmfuns(mod0));
  if ((al_bool((hit === null)) === null)) {
    return xaScanDefunUpdate(fname, tail(hit), arity, params, body, rem, mod0);
  } else {
    const pair = xaCmodNextId(mod0);
    const fid = head(pair);
    const mod2 = tail(pair);
    const rec = [fid, arity, params, body];
    const v2 = tail(tail(tail(mod2)));
    const nfuns = xaSbPut(fname, rec, al_at(v2, 0n));
    const __th_1 = 1n;
    const __th_2 = al_at(v2, __th_1);
    const __th_3 = cons(fname, __th_2);
    const __th_4 = mapPut(mapPut(v2, 0n, nfuns), 1n, __th_3);
    const __th_5 = xaCmodWithV(mod2, __th_4);
    return xaScanTopRaw(rem, __th_5);
  }
}

/** Updates the module's local-function visibility table (`xcmlocals`) for `defun` vs `defun-local`. */
export function xaScanDefunLocflag(fname: unknown, isloc: unknown, locs: unknown): unknown {
  if (al_truthy(isloc)) {
    return xaSbPut(fname, true, locs);
  } else {
    return xaSbPut(fname, null, locs);
  }
}

/** Updates an already-registered function's arity, params, and body in place while preserving its assigned function id. */
export function xaScanDefunUpdate(fname: unknown, oldrec: unknown, arity: unknown, params: unknown, body: unknown, rem: unknown, mod: unknown): unknown {
  const fid = head(oldrec);
  const rec = [fid, arity, params, body];
  const v = tail(tail(tail(mod)));
  const __th_1 = 0n;
  const __th_2 = al_at(v, __th_1);
  const __th_3 = xaSbPut(fname, rec, __th_2);
  const __th_4 = mapPut(v, 0n, __th_3);
  const __th_5 = xaCmodWithV(mod, __th_4);
  return xaScanTopRaw(rem, __th_5);
}

/** Rejects `defvar` during top-level scanning because Alien enforces strict purity. */
export function xaScanDefvar(f: unknown, rem: unknown, mod: unknown): unknown {
  throw new Error("Pure error: Alien is strictly pure; defvar is not supported");
}

/** Inserts a list of symbols (by string name) into a lexical-binding AVL set. */
export function xaSymSetAddList(syms: unknown, set_2: unknown): unknown {
  if ((syms === null)) {
    return set_2;
  } else {
    const nm = al_str(head(syms));
    return xaSymSetAddList(tail(syms), xaAvlPut(nm, true, set_2));
  }
}

/** Extracts the ordered list of variable symbols from a `let`/`let*` binding list. */
export function xaLetBindNames(bnds: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return reverse(acc);
  } else {
    const b = head(bnds);
    return xaLetBindNames(tail(bnds), cons(head(b), acc));
  }
}

/** Pushes expressions paired with their active lexical bound-var set onto an explicit analysis stack. */
export function xaPushExprsWith(bnd: unknown, stk: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    const item = cons(head(xs), bnd);
    return xaPushExprsWith(bnd, cons(item, stk), tail(xs));
  }
}

/** Pushes `let` initializer RHS expressions paired with the outer lexical scope onto an analysis stack. */
export function xaPushLetRhss(bnds: unknown, bnd: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return stk;
  } else {
    const b = head(bnds);
    const item = cons(nth(1n, b), bnd);
    return xaPushLetRhss(tail(bnds), bnd, cons(item, stk));
  }
}

/** Pushes `let*` initializer RHSs with incrementally extended lexical scope and returns `(final-bnd . stack)`. */
export function xaPushLetstar(bnds: unknown, bnd: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return cons(bnd, stk);
  } else {
    const b = head(bnds);
    const item = cons(nth(1n, b), bnd);
    const nbnd = xaAvlPut(al_str(head(b)), true, bnd);
    return xaPushLetstar(tail(bnds), nbnd, cons(item, stk));
  }
}

/** Pushes all test and body expressions of `cond` clauses onto an analysis stack under `bnd`. */
export function xaPushCondClauses(cls: unknown, bnd: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const __th_1 = cls;
    const __th_2 = head(__th_1);
    const __th_3 = xaPushExprsWith(bnd, stk, __th_2);
    return xaPushCondClauses(tail(cls), bnd, __th_3);
  }
}

/** Explicit-stack free-variable collector returning `(free-set . ordered-free-names)` for closure capture analysis. */
export function xaFreeVarsLoop(stk: unknown, outer: unknown, fset: unknown, forder: unknown): unknown {
  if ((stk === null)) {
    return cons(fset, reverse(forder));
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const expr = head(top);
    const bnd = tail(top);
    if (symbolp(expr)) {
      return xaFreeVarSym(al_str(expr), bnd, rem, outer, fset, forder);
    } else if ((pairp(expr) === null)) {
      return xaFreeVarsLoop(rem, outer, fset, forder);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if (symbolp(hd)) {
        return xaFreeVarForm(al_str(hd), args, bnd, rem, outer, fset, forder);
      } else {
        const s1 = xaPushExprsWith(bnd, rem, expr);
        return xaFreeVarsLoop(s1, outer, fset, forder);
      }
    }
  }
}

/** Records a symbol as free if unbound locally (ignoring unshadowed `t`/`nil` constants) and not yet collected. */
export function xaFreeVarSym(nm: unknown, bnd: unknown, rem: unknown, outer: unknown, fset: unknown, forder: unknown): unknown {
  if ((al_bool((xaSbHasP(nm, bnd) === null)) === null)) {
    return xaFreeVarsLoop(rem, outer, fset, forder);
  } else if (((al_equal(nm, "t") || al_equal(nm, "nil")) && (xaSbHasP(nm, outer) === null))) {
    return xaFreeVarsLoop(rem, outer, fset, forder);
  } else if ((al_bool((xaSbHasP(nm, fset) === null)) === null)) {
    return xaFreeVarsLoop(rem, outer, fset, forder);
  } else {
    const nfset = xaAvlPut(nm, true, fset);
    return xaFreeVarsLoop(rem, outer, nfset, cons(nm, forder));
  }
}

/** Pushes `case` clause bodies onto the free-variable analysis stack while skipping literal keys. */
export function xaPushCaseClauses(cls: unknown, bnd: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const __th_1 = cls;
    const __th_2 = head(__th_1);
    const __th_3 = tail(__th_2);
    const __th_4 = xaPushExprsWith(bnd, stk, __th_3);
    return xaPushCaseClauses(tail(cls), bnd, __th_4);
  }
}

/**
 * Special-form dispatcher for explicit-stack free-variable analysis across `let*`, `mv-let`, `lambda`,
 * `case`, and calls.
 */
export function xaFreeVarForm(hname: unknown, args: unknown, bnd: unknown, rem: unknown, outer: unknown, fset: unknown, forder: unknown): unknown {
  if ((al_equal(hname, "quote") || al_equal(hname, "__xa_vec_lit"))) {
    return xaFreeVarsLoop(rem, outer, fset, forder);
  } else if (al_equal(hname, "let")) {
    return xaFreeVarLet(args, bnd, rem, outer, fset, forder);
  } else if (al_equal(hname, "let*")) {
    return xaFreeVarLetstar(args, bnd, rem, outer, fset, forder);
  } else if (al_equal(hname, "mv-let")) {
    return xaFreeVarMvlet(args, bnd, rem, outer, fset, forder);
  } else if (al_equal(hname, "lambda")) {
    return xaFreeVarLambda(args, bnd, rem, outer, fset, forder);
  } else if (al_equal(hname, "cond")) {
    return xaFreeVarsLoop(xaPushCondClauses(args, bnd, rem), outer, fset, forder);
  } else if (al_equal(hname, "case")) {
    return xaFreeVarCase(args, bnd, rem, outer, fset, forder);
  } else if (al_equal(hname, "__xa_setq")) {
    return xaFreeVarSetq(args, bnd, rem, outer, fset, forder);
  } else if (al_equal(hname, "__xa_uniq")) {
    return xaFreeVarsLoop(xaPushExprsWith(bnd, rem, (pairp(tail(args)) ? [nth(1n, args)] : null)), outer, fset, forder);
  } else if ((al_equal(hname, "if") ||
    al_equal(hname, "and") ||
    al_equal(hname, "or") ||
    al_equal(hname, "progn") ||
    al_equal(hname, "__xa_while") ||
    al_equal(hname, "catch-return") ||
    al_equal(hname, "return-val") ||
    al_equal(hname, "values") ||
    al_equal(hname, "with-arena"))) {
    return xaFreeVarsLoop(xaPushExprsWith(bnd, rem, args), outer, fset, forder);
  } else {
    const s1 = xaPushExprsWith(bnd, rem, args);
    const hsym = stringToSymbol(hname);
    const hpair = cons(hsym, bnd);
    const s2 = cons(hpair, s1);
    return xaFreeVarsLoop(s2, outer, fset, forder);
  }
}

/** Free-variable step for `mv-let`: analyzes producer in outer scope and body with bound multi-value vars added. */
export function xaFreeVarMvlet(args: unknown, bnd: unknown, rem: unknown, outer: unknown, fset: unknown, forder: unknown): unknown {
  const vars = xaPureParamNames(head(args), null);
  const prod = nth(1n, args);
  const body = tail(tail(args));
  const s1 = cons(cons(prod, bnd), rem);
  const nbnd = xaSymSetAddList(vars, bnd);
  const s2 = xaPushExprsWith(nbnd, s1, body);
  return xaFreeVarsLoop(s2, outer, fset, forder);
}

/** Free-variable step for `case`: queues scrutinee and all clause bodies under `bnd`. */
export function xaFreeVarCase(args: unknown, bnd: unknown, rem: unknown, outer: unknown, fset: unknown, forder: unknown): unknown {
  const keye = head(args);
  const cls = tail(args);
  const s1 = cons(cons(keye, bnd), rem);
  const s2 = xaPushCaseClauses(cls, bnd, s1);
  return xaFreeVarsLoop(s2, outer, fset, forder);
}

/** Free-variable step for `let`: analyzes initializers in outer scope and body with all bound names added. */
export function xaFreeVarLet(args: unknown, bnd: unknown, rem: unknown, outer: unknown, fset: unknown, forder: unknown): unknown {
  const bnds = head(args);
  const body = tail(args);
  const s1 = xaPushLetRhss(bnds, bnd, rem);
  const bnames = xaLetBindNames(bnds, null);
  const nbnd = xaSymSetAddList(bnames, bnd);
  const s2 = xaPushExprsWith(nbnd, s1, body);
  return xaFreeVarsLoop(s2, outer, fset, forder);
}

/** Free-variable step for `let*`: analyzes initializers sequentially and body in the final extended scope. */
export function xaFreeVarLetstar(args: unknown, bnd: unknown, rem: unknown, outer: unknown, fset: unknown, forder: unknown): unknown {
  const bnds = head(args);
  const body = tail(args);
  const res = xaPushLetstar(bnds, bnd, rem);
  const nbnd = head(res);
  const s1 = tail(res);
  const s2 = xaPushExprsWith(nbnd, s1, body);
  return xaFreeVarsLoop(s2, outer, fset, forder);
}

/** Free-variable step for nested `lambda`: extends `bnd` with its parameters before queueing its body. */
export function xaFreeVarLambda(args: unknown, bnd: unknown, rem: unknown, outer: unknown, fset: unknown, forder: unknown): unknown {
  const lh = xaParseLambdaHdr(args);
  const ps = nth(1n, lh);
  const body = nth(4n, lh);
  const nbnd = xaSymSetAddList(ps, bnd);
  const s1 = xaPushExprsWith(nbnd, rem, body);
  return xaFreeVarsLoop(s1, outer, fset, forder);
}

/** Free-variable step for `__xa_setq`: treats both target variable and RHS expression as variable references. */
export function xaFreeVarSetq(args: unknown, bnd: unknown, rem: unknown, outer: unknown, fset: unknown, forder: unknown): unknown {
  const v = head(args);
  const rhs = nth(1n, args);
  const s1 = cons(cons(rhs, bnd), rem);
  const s2 = cons(cons(v, bnd), s1);
  return xaFreeVarsLoop(s2, outer, fset, forder);
}

/** Explicit-stack scan collecting mutated (`__xa_setq`) and closure-captured variable sets within a function body. */
export function xaScanMutcapLoop(stk: unknown, mset: unknown, cset: unknown): unknown {
  if ((stk === null)) {
    return cons(mset, cset);
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const expr = head(top);
    const outer = tail(top);
    if ((pairp(expr) === null)) {
      return xaScanMutcapLoop(rem, mset, cset);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaScanMutcapLoop(xaPushExprsWith(outer, rem, expr), mset, cset);
      } else {
        switch (hd) {
          case sym("quote"):
          {
            return xaScanMutcapLoop(rem, mset, cset);
          }
          case sym("lambda"):
          {
            return xaScanMcLam(args, outer, rem, mset, cset);
          }
          case sym("let"):
          {
            return xaScanMcLet(args, outer, rem, mset, cset);
          }
          case sym("let*"):
          {
            return xaScanMcLetstar(args, outer, rem, mset, cset);
          }
          case sym("mv-let"):
          {
            const nouter = xaSymSetAddList(xaPureParamNames(head(args), null), outer);
            const s1 = xaPushExprsWith(nouter, rem, tail(tail(args)));
            return xaScanMutcapLoop(cons(cons(nth(1n, args), outer), s1), mset, cset);
          }
          case sym("cond"):
          {
            return xaScanMcCond(args, outer, rem, mset, cset);
          }
          case sym("case"):
          {
            return xaScanMcCase(args, outer, rem, mset, cset);
          }
          default:
          {
            const hname = al_str(hd);
            if (((al_len(hname) > 0n) && (al_at(hname, 0n) === 95n))) {
              if (al_equal(hname, "__xa_vec_lit")) {
                return xaScanMutcapLoop(rem, mset, cset);
              } else if (al_equal(hname, "__xa_setq")) {
                return xaScanMcSetq(args, outer, rem, mset, cset);
              } else {
                return xaScanMutcapLoop(xaPushExprsWith(outer, rem, args), mset, cset);
              }
            } else {
              return xaScanMutcapLoop(xaPushExprsWith(outer, rem, args), mset, cset);
            }
          }
        }
      }
    }
  }
}

/** Mutated/captured scan step for `case`, queueing scrutinee and clause bodies. */
export function xaScanMcCase(args: unknown, outer: unknown, rem: unknown, mset: unknown, cset: unknown): unknown {
  const s1 = cons(cons(head(args), outer), rem);
  return xaScanMcCaseCls(tail(args), outer, s1, mset, cset);
}

/** Queues every `case` clause body onto the mutated/captured scan worklist. */
export function xaScanMcCaseCls(cls: unknown, outer: unknown, rem: unknown, mset: unknown, cset: unknown): unknown {
  if ((cls === null)) {
    return xaScanMutcapLoop(rem, mset, cset);
  } else {
    const cl = head(cls);
    const s1 = xaPushExprsWith(outer, rem, tail(cl));
    return xaScanMcCaseCls(tail(cls), outer, s1, mset, cset);
  }
}

/** Records an `__xa_setq` target variable in the mutated-variables set and queues its RHS. */
export function xaScanMcSetq(args: unknown, outer: unknown, rem: unknown, mset: unknown, cset: unknown): unknown {
  const vname = al_str(head(args));
  const nmset = xaAvlPut(vname, true, mset);
  return xaScanMutcapLoop(cons(cons(nth(1n, args), outer), rem), nmset, cset);
}

/** Records a nested `lambda`'s outer free variables in the captured set and continues scanning its body. */
export function xaScanMcLam(args: unknown, outer: unknown, rem: unknown, mset: unknown, cset: unknown): unknown {
  const lh = xaParseLambdaHdr(args);
  const ps = nth(1n, lh);
  const body = nth(4n, lh);
  const bnd = xaSymSetAddList(ps, null);
  const fstk = xaPushExprsWith(bnd, null, body);
  const fres = xaFreeVarsLoop(fstk, outer, null, null);
  const ncset = xaStrListToAvl(tail(fres), cset);
  const nouter = xaSymSetAddList(ps, outer);
  return xaScanMutcapLoop(xaPushExprsWith(nouter, rem, body), mset, ncset);
}

/** Mutated/captured scan step for `let` tracking outer lexical scope across RHSs and body. */
export function xaScanMcLet(args: unknown, outer: unknown, rem: unknown, mset: unknown, cset: unknown): unknown {
  const bnds = head(args);
  const body = tail(args);
  const s1 = xaPushLetRhss(bnds, outer, rem);
  const nouter = xaSymSetAddList(xaLetBindNames(bnds, null), outer);
  return xaScanMutcapLoop(xaPushExprsWith(nouter, s1, body), mset, cset);
}

/** Mutated/captured scan step for `let*` extending outer scope sequentially across bindings. */
export function xaScanMcLetstar(args: unknown, outer: unknown, rem: unknown, mset: unknown, cset: unknown): unknown {
  const bnds = head(args);
  const body = tail(args);
  const res = xaPushLetstar(bnds, outer, rem);
  return xaScanMutcapLoop(xaPushExprsWith(head(res), tail(res), body), mset, cset);
}

/** Pushes all binding RHS expressions of a well-formed `let` onto a flat analysis stack. */
export function xaPushMcRhss(bnds: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return stk;
  } else {
    const b = head(bnds);
    return xaPushMcRhss(tail(bnds), cons(nth(1n, b), stk));
  }
}

/** Malformed-tolerant helper pushing binding RHSs of `(var init)` pairs onto a flat analysis stack. */
export function xaPushMcRhssSafe(bnds: unknown, stk: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return stk;
  } else {
    const b = head(bnds);
    const ns = ((pairp(b) && pairp(tail(b))) ? cons(nth(1n, b), stk) : stk);
    return xaPushMcRhssSafe(tail(bnds), ns);
  }
}

/** Queues all expressions in `cond` clauses onto the mutated/captured scan stack. */
export function xaScanMcCond(cls: unknown, outer: unknown, rem: unknown, mset: unknown, cset: unknown): unknown {
  if ((cls === null)) {
    return xaScanMutcapLoop(rem, mset, cset);
  } else {
    const cl = head(cls);
    const s1 = xaPushExprsWith(outer, rem, cl);
    return xaScanMcCond(tail(cls), outer, s1, mset, cset);
  }
}

/** Computes the AVL intersection of a key list against a second AVL set (used to detect mutated captures). */
export function xaIntersectSets(names: unknown, s2: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const nm = head(names);
    if ((al_bool((xaSbHasP(nm, s2) === null)) === null)) {
      return xaIntersectSets(tail(names), s2, xaAvlPut(nm, true, acc));
    } else {
      return xaIntersectSets(tail(names), s2, acc);
    }
  }
}

/** Explicit-stack traversal collecting all keys from an AVL tree without recursion depth risk. */
export function xaAvlKeysStk(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const tr = head(stk);
    const rem = tail(stk);
    if ((tr === null)) {
      return xaAvlKeysStk(rem, acc);
    } else {
      return xaAvlKeysStk(rem, xaRevPrepend(mapKeys(tr), acc));
    }
  }
}

/**
 * Analyzes a function body for mutations and captures, rejecting any mutated-and-captured variable
 * (`TAG_CELL` forbidden).
 */
export function xaAnalyzeFnBodyWith(params: unknown, body: unknown): unknown {
  const outer0 = xaSymSetAddList(params, null);
  const res = xaScanMutcapLoop(xaPushExprsWith(outer0, null, body), null, null);
  const mset = head(res);
  const cset = tail(res);
  if (((mset === null) || (cset === null))) {
    return [null, cset, mset];
  } else {
    const ckeys = mapKeys(cset);
    const boxed = xaIntersectSets(ckeys, mset, null);
    if ((boxed === null)) {
      return [null, cset, mset];
    } else {
      throw new Error("Pure error: TAG_CELL mutable closure box is not supported");
    }
  }
}

/** Linear string membership test used by capability allowlists and stdlib shadow detection. */
export function xaStrInListP(s: string, xs: XaCompAnaStrList): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_equal(s, head(xs))) {
    return true;
  } else {
    return xaStrInListP(s, tail(xs));
  }
}

/**
 * Maps a builtin (or `__xa_b_` alias) to its required static capability (`io`, `fs-ro`, `fs-rw`, `net`,
 * `exec`, `actors`, `jit`, `try`).
 */
export function xaOpRequiredCap(hname0: unknown): unknown {
  const nm = xaBiName(hname0);
  const n = al_len(nm);
  if ((n < 4n)) {
    return null;
  } else {
    switch (al_at(nm, 0n)) {
      case 95n:
      {
        if ((al_equal(nm, "__xa_recv_stash_take") ||
          al_equal(nm, "__xa_recv_stash_put") ||
          al_equal(nm, "__xa_recv_deadline") ||
          al_equal(nm, "__xa_recv_mbox_raw"))) {
          return "actors";
        } else if (al_equal(nm, "__xa_ffi_cb")) {
          return "ffi";
        } else {
          return null;
        }
      }
      case 97n:
      {
        if (al_equal(nm, "append-file")) {
          return "fs-rw";
        } else {
          return null;
        }
      }
      case 98n:
      {
        if (al_equal(nm, "bytes-write-file")) {
          return "fs-rw";
        } else {
          return null;
        }
      }
      case 99n:
      {
        if (al_equal(nm, "cli-args")) {
          return "io";
        } else {
          return null;
        }
      }
      case 102n:
      {
        if ((al_equal(nm, "ffi-ptr-add") ||
          al_equal(nm, "ffi-read-bytes") ||
          al_equal(nm, "ffi-write-bytes") ||
          al_equal(nm, "ffi-read-str") ||
          al_equal(nm, "ffi-read-cstr") ||
          al_equal(nm, "ffi-read-i64") ||
          al_equal(nm, "ffi-read-i64-fx") ||
          al_equal(nm, "ffi-write-i64") ||
          al_equal(nm, "ffi-read-i32") ||
          al_equal(nm, "ffi-read-u32") ||
          al_equal(nm, "ffi-write-i32") ||
          al_equal(nm, "ffi-read-f64") ||
          al_equal(nm, "ffi-write-f64") ||
          al_equal(nm, "ffi-read-f32") ||
          al_equal(nm, "ffi-write-f32") ||
          al_equal(nm, "ffi-read-u32-be") ||
          al_equal(nm, "ffi-write-u32-be") ||
          al_equal(nm, "ffi-read-u64-be") ||
          al_equal(nm, "ffi-write-u64-be") ||
          al_equal(nm, "ffi-alloc-buf") ||
          al_equal(nm, "ffi-free-buf") ||
          al_equal(nm, "ffi-read-u8") ||
          al_equal(nm, "ffi-state-get") ||
          al_equal(nm, "ffi-state-set") ||
          al_equal(nm, "ffi-handle-new") ||
          al_equal(nm, "ffi-handle-get") ||
          al_equal(nm, "ffi-handle-set") ||
          al_equal(nm, "ffi-handle-take") ||
          al_equal(nm, "ffi-handle-put") ||
          al_equal(nm, "ffi-handle-poison") ||
          al_equal(nm, "ffi-handle-free") ||
          al_equal(nm, "ffi-handle-valid-p") ||
          al_equal(nm, "ffi-ext-bytes-wrap") ||
          al_equal(nm, "ffi-secret-alloc") ||
          al_equal(nm, "ffi-zeroize!") ||
          al_equal(nm, "ffi-write-u8") ||
          al_equal(nm, "ffi-memcpy") ||
          al_equal(nm, "ffi-copy-at") ||
          al_equal(nm, "ffi-memset") ||
          al_equal(nm, "ffi-find-json-special") ||
          al_equal(nm, "ffi-skip-json-ws") ||
          al_equal(nm, "ffi-span-eq") ||
          al_equal(nm, "ffi-memeq") ||
          al_equal(nm, "ffi-scan-copy-json-str") ||
          al_equal(nm, "ffi-parse-i64-to") ||
          al_equal(nm, "ffi-parse-f64-to") ||
          al_equal(nm, "ffi-read-leb128-to") ||
          al_equal(nm, "ffi-read-zigzag-to") ||
          al_equal(nm, "ffi-read-zigzag-array") ||
          al_equal(nm, "ffi-write-leb128") ||
          al_equal(nm, "ffi-write-zigzag") ||
          al_equal(nm, "ffi-write-zigzag-from") ||
          al_equal(nm, "ffi-write-zigzag-array") ||
          al_equal(nm, "ffi-write-i64-dec") ||
          al_equal(nm, "ffi-read-f64-vec") ||
          al_equal(nm, "ffi-read-f64-vec-into!") ||
          al_equal(nm, "ffi-write-f64-vec") ||
          al_equal(nm, "ffi-read-i64-vec") ||
          al_equal(nm, "ffi-write-i64-vec") ||
          al_equal(nm, "ffi-f64-dot-ptr") ||
          al_equal(nm, "ffi-f64-dot-norm-ptr"))) {
          return "ffi";
        } else if ((al_equal(nm, "fd-pread") ||
          al_equal(nm, "fd-pread-u8") ||
          al_equal(nm, "fd-size") ||
          al_equal(nm, "fd-mmap-ro") ||
          al_equal(nm, "fd-munmap") ||
          al_equal(nm, "fd-mmap-len") ||
          al_equal(nm, "fd-mmap-read-u8") ||
          al_equal(nm, "fd-mmap-read-i64") ||
          al_equal(nm, "fd-mmap-read-i64-vec") ||
          al_equal(nm, "fd-mmap-read-f64-vec") ||
          al_equal(nm, "fd-mmap-read-i32-vec") ||
          al_equal(nm, "fd-mmap-read-f32-vec"))) {
          return "fs-ro";
        } else if ((al_equal(nm, "fd-open") ||
          al_equal(nm, "fd-close") ||
          al_equal(nm, "fd-pwrite") ||
          al_equal(nm, "fd-write-append") ||
          al_equal(nm, "fd-pwrite-u8") ||
          al_equal(nm, "fd-pwrite-u8-slice") ||
          al_equal(nm, "fd-fdatasync") ||
          al_equal(nm, "fd-ftruncate") ||
          al_equal(nm, "fd-fallocate") ||
          al_equal(nm, "fd-fallocate-keep-size") ||
          al_equal(nm, "fd-fsync-dir") ||
          al_equal(nm, "fd-flock"))) {
          return "fs-rw";
        } else {
          return null;
        }
      }
      case 109n:
      {
        if (al_equal(nm, "mmap-file")) {
          return "fs-ro";
        } else if (al_equal(nm, "make-pid")) {
          return "net";
        } else if (al_equal(nm, "monitor")) {
          return "actors";
        } else {
          return null;
        }
      }
      case 110n:
      {
        if ((al_equal(nm, "node-listen") || al_equal(nm, "node-connect"))) {
          return "net";
        } else {
          return null;
        }
      }
      case 112n:
      {
        if ((al_equal(nm, "print") || al_equal(nm, "print-err"))) {
          return "io";
        } else if (al_equal(nm, "pmap")) {
          return "actors";
        } else if ((al_equal(nm, "proc-spawn") ||
          al_equal(nm, "proc-write") ||
          al_equal(nm, "proc-read-line") ||
          al_equal(nm, "proc-wait"))) {
          return "exec";
        } else {
          return null;
        }
      }
      case 114n:
      {
        if (al_equal(nm, "read-line")) {
          return "io";
        } else if (al_equal(nm, "read-file")) {
          return "fs-ro";
        } else if ((al_equal(nm, "recv") || al_equal(nm, "recv-timeout"))) {
          return "actors";
        } else {
          return null;
        }
      }
      case 115n:
      {
        if ((al_equal(nm, "sys-argv") || al_equal(nm, "sys-time-ns") || al_equal(nm, "sys-wall-seconds"))) {
          return "io";
        } else if (al_equal(nm, "sys-fd-read-bytes")) {
          return "io+fs-ro";
        } else if (al_equal(nm, "sys-fd-write-bytes")) {
          return "io+fs-rw";
        } else if ((al_equal(nm, "sys-fd-read-ptr") ||
          al_equal(nm, "sys-fd-read-exact-ptr") ||
          al_equal(nm, "sys-fd-write-ptr"))) {
          return "io+ffi";
        } else if ((al_equal(nm, "sys-stat") ||
          al_equal(nm, "sys-readdir") ||
          al_equal(nm, "sys-lstat") ||
          al_equal(nm, "sys-readlink") ||
          al_equal(nm, "sys-getcwd") ||
          al_equal(nm, "sys-random-bytes") ||
          al_equal(nm, "secret-slot-random"))) {
          return "fs-ro";
        } else if (al_equal(nm, "secret-slot-from-ffi")) {
          return "ffi";
        } else if ((al_equal(nm, "sys-mkdir") || al_equal(nm, "sys-rename") || al_equal(nm, "sys-unlink"))) {
          return "fs-rw";
        } else if (al_equal(nm, "sys-exec")) {
          return "exec";
        } else if ((al_equal(nm, "spawn") || al_equal(nm, "self") || al_equal(nm, "send"))) {
          return "actors";
        } else if ((al_equal(nm, "shm-ring-attach") ||
          al_equal(nm, "shm-ring-call") ||
          al_equal(nm, "shm-ring-close"))) {
          return "net";
        } else {
          return null;
        }
      }
      case 117n:
      {
        if ((al_equal(nm, "unix-listen") ||
          al_equal(nm, "unix-accept") ||
          al_equal(nm, "unix-connect") ||
          al_equal(nm, "unix-read-line") ||
          al_equal(nm, "unix-read-line-bounded") ||
          al_equal(nm, "unix-write") ||
          al_equal(nm, "unix-write-bounded") ||
          al_equal(nm, "unix-close"))) {
          return "net";
        } else if ((al_equal(nm, "uring-probe") ||
          al_equal(nm, "uring-batch-pread-u8") ||
          al_equal(nm, "uring-open") ||
          al_equal(nm, "uring-close") ||
          al_equal(nm, "uring-ring-pread-u8"))) {
          return "fs-ro";
        } else if ((al_equal(nm, "uring-batch-pwrite-sync") || al_equal(nm, "uring-ring-pwrite-sync"))) {
          return "fs-rw";
        } else {
          return null;
        }
      }
      case 119n:
      {
        if (al_equal(nm, "write-file")) {
          return "fs-rw";
        } else if (al_equal(nm, "write-stdout")) {
          return "io";
        } else {
          return null;
        }
      }
      case 120n:
      {
        if (al_equal(nm, "xa-try")) {
          return "try";
        } else if (al_equal(nm, "xa-write-elf-raw")) {
          return "fs-rw";
        } else if ((al_equal(nm, "xa-jit-call") ||
          al_equal(nm, "xa-jit-sandbox") ||
          al_equal(nm, "xa-jit-sandbox-stats") ||
          al_equal(nm, "xa-jit-sandbox-isolated"))) {
          return "jit";
        } else {
          return null;
        }
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Literal stdio fd test for a raw-fd byte builtin call: the first argument is the fixnum 0, 1 or 2. */
export function xaOpStdioFdLitP(args: unknown): unknown {
  return (
    pairp(args)
      ? (() => {
        const a = head(args);
        return (
          numberp(a) &&
          (al_bool((!f64p(a))) && (al_equal(a, 0n) || (al_equal(a, 1n) || al_equal(a, 2n))))
        );
      })()
      : null
  );
}

/** Whether `(nm . args)` is a `sys-fd-read-bytes` / `sys-fd-write-bytes` call on a literal stdin, stdout or stderr fd. */
export function xaOpStdioFdCallP(nm: unknown, args: unknown): unknown {
  return (
    (al_equal(nm, "sys-fd-read-bytes") || al_equal(nm, "sys-fd-write-bytes"))
      ? xaOpStdioFdLitP(args)
      : null
  );
}

/**
 * Call-site capability of builtin `hname0` on `args`: a raw-fd byte call on a literal stdio fd needs only `io`; any other
 * call or first-class reference keeps `xa-op-required-cap` (`io+fs-ro` / `io+fs-rw` contain `io`, so -O2 only weakens it).
 */
export function xaOpCallRequiredCap(hname0: unknown, args: unknown): unknown {
  if (al_truthy(xaOpStdioFdCallP(xaBiName(hname0), args))) {
    return "io";
  } else {
    return xaOpRequiredCap(hname0);
  }
}

/**
 * A sandbox can never be granted "jit" or "ffi" (both escape sandbox containment), nor an unknown or internal composite
 * token (`io+ffi`): only the single capability names the Tier-1 runtime parser (rt_sb_parse_cap_tok) grants survive.
 */
export function xaCapsDropJit(xs: XaCompAnaStrList, acc: XaCompAnaStrList): XaCompAnaStrList {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((al_equal(head(xs), "jit") ||
    al_equal(head(xs), "ffi") ||
    (!al_truthy(xaCapNameValidP(head(xs)))))) {
    return xaCapsDropJit(tail(xs), acc);
  } else {
    return xaCapsDropJit(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Checks whether a required capability is granted by an allowlist, including hierarchy rules (`fs` implies
 * `fs-ro`/`fs-rw`). A composite requirement (`io+ffi`, `io+fs-ro`, `io+fs-rw`) is always split into its parts first, so a
 * literal composite token in a caller-supplied allowlist (an `xa-jit-sandbox` caps string) never grants it.
 */
export function xaCapAllowedP(reqcap: string, allowedList: XaCompAnaStrList): boolean {
  if (al_equal(reqcap, "io+ffi")) {
    return (al_truthy(xaStrInListP("io", allowedList)) ? xaStrInListP("ffi", allowedList) : null);
  } else if (al_equal(reqcap, "io+fs-ro")) {
    return (
      al_truthy(xaStrInListP("io", allowedList))
        ? al_or(
          xaStrInListP("fs-ro", allowedList),
          () => al_or(xaStrInListP("fs", allowedList), () => xaStrInListP("fs-rw", allowedList))
        )
        : null
    );
  } else if (al_equal(reqcap, "io+fs-rw")) {
    return (
      al_truthy(xaStrInListP("io", allowedList))
        ? al_or(xaStrInListP("fs-rw", allowedList), () => xaStrInListP("fs", allowedList))
        : null
    );
  } else if (al_truthy(xaStrInListP(reqcap, allowedList))) {
    return true;
  } else if (al_equal(reqcap, "fs-ro")) {
    return al_or(xaStrInListP("fs", allowedList), () => xaStrInListP("fs-rw", allowedList));
  } else if (al_equal(reqcap, "fs-rw")) {
    return xaStrInListP("fs", allowedList);
  } else {
    return (
      al_equal(reqcap, "fs")
        ? (al_truthy(xaStrInListP("fs-ro", allowedList)) ? xaStrInListP("fs-rw", allowedList) : null)
        : null
    );
  }
}

/** Tail-recursive splitter breaking a comma-delimited `--caps` string into non-empty capability tokens. */
export function xaSplitCommaLoop(s: string, n: bigint, start: bigint, i: bigint, acc: XaCompAnaStrList): XaCompAnaStrList {
  if ((i >= n)) {
    const part = al_sub(s, start, n);
    if ((al_len(part) > 0n)) {
      return reverse(cons(part, acc));
    } else {
      return reverse(acc);
    }
  } else if ((al_at(s, i) === 44n)) {
    const part = al_sub(s, start, i);
    const nacc = ((al_len(part) > 0n) ? cons(part, acc) : acc);
    return xaSplitCommaLoop(s, n, (i + 1n), (i + 1n), nacc);
  } else {
    return xaSplitCommaLoop(s, n, start, (i + 1n), acc);
  }
}

/** Splits a comma-separated capability specification string into a list of capability names. */
export function xaSplitComma(s: string): XaCompAnaStrList {
  return xaSplitCommaLoop(s, al_len(s), 0n, 0n, null);
}

/** Converts a list of capability symbols or strings into plain strings. */
export function xaCapsToStrs(xs: unknown, acc: XaCompAnaStrList): XaCompAnaStrList {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const x = head(xs);
    const s = (stringp(x) ? x : al_str(x));
    return xaCapsToStrs(tail(xs), cons(s, acc));
  }
}

/** Parses a `--caps` flag (`all`/`*` -> nil unchecked, `none`/`""` -> `(t)`, or allowlist `(t . caps)`). */
export function xaParseCapsSpec(caps: unknown): unknown {
  if ((caps === null)) {
    return cons(true, null);
  } else if ((stringp(caps) || symbolp(caps))) {
    const s = (stringp(caps) ? caps : al_str(caps));
    if ((al_equal(s, "all") || al_equal(s, "*"))) {
      return null;
    } else if ((al_equal(s, "") || al_equal(s, "none"))) {
      return cons(true, null);
    } else {
      return cons(true, xaSplitComma(s));
    }
  } else if (pairp(caps)) {
    const lst = xaCapsToStrs(caps, null);
    if ((pairp(lst) && (tail(lst) === null))) {
      const s0 = head(lst);
      if ((al_equal(s0, "all") || al_equal(s0, "*"))) {
        return null;
      } else if ((al_equal(s0, "") || al_equal(s0, "none"))) {
        return cons(true, null);
      } else {
        return cons(true, lst);
      }
    } else {
      return cons(true, lst);
    }
  } else {
    return cons(true, null);
  }
}

/**
 * "all" / "*" parse to nil (= no static checks); for a sandbox they become an explicit allow-list that
 * still omits "jit", so the static check rejects xa-jit-call / xa-jit-sandbox(-stats) under every caps value.
 * The defmacro expander's `xa-macro-scratch-caps` also grants nothing but tags the spec (car `'xa-macro-scratch`).
 */
export function xaSandboxCapsSpec(caps: unknown): unknown {
  if (al_truthy(xaMacroScratchCapsP(caps))) {
    return [sym("xa-macro-scratch")];
  } else {
    const cspec = xaParseCapsSpec(caps);
    if ((cspec === null)) {
      return cons(true, ["io", "fs-ro", "fs", "net", "exec", "actors", "try"]);
    } else {
      return cons(true, xaCapsDropJit(tail(cspec), null));
    }
  }
}

/** Unforgeable compiler-private sentinel closure for defmacro scratch sandbox compiles (never exported). */
// local
function xaMacroScratchSentinel(): unknown {
  return null;
}

/**
 * Returns the unforgeable compiler-private sentinel closure for defmacro scratch sandboxes: the runtime treats
 * non-string/non-list caps as "none" (zero capabilities), and untrusted callers cannot forge `eq` identity with it.
 */
export function xaMacroScratchCaps(): unknown {
  return xaMacroScratchSentinel;
}

/** Recognizes `xa-macro-scratch-caps` by exact static closure pointer identity (`eq`). */
export function xaMacroScratchCapsP(caps: unknown): unknown {
  return al_eq(caps, xaMacroScratchSentinel);
}

/** Extracts bound variable symbols from `let` bindings for lexical shadowing during static capability checking. */
export function xaCapLetNames(bnds: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return reverse(acc);
  } else {
    return xaCapLetNames(tail(bnds), cons(xaMacBndVar(head(bnds)), acc));
  }
}

/** Queues `let*` initializer RHSs with incrementally shadowed lexical scope for static capability checking. */
export function xaCapPushLetstar(bnds: unknown, bnd: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return cons(bnd, stk);
  } else {
    const b = head(bnds);
    const item = cons(nth(1n, b), bnd);
    const nbnd = xaAvlPut(al_str(xaMacBndVar(b)), true, bnd);
    return xaCapPushLetstar(tail(bnds), nbnd, cons(item, stk));
  }
}

/**
 * True when symbol `nm` is shadowed by a lexical binding, module function, or `extern-c` declaration.
 * Internal builtin aliases (`__xa_b_*`) are never shadowed and always check their underlying builtin capability.
 */
// local
function xaCapShadowedP(nm: unknown, bnd: unknown, exts: unknown, funs: unknown): unknown {
  return (
    al_bool((!al_truthy(xaBiAliasP(nm)))) &&
    (
      al_bool((!(xaSbHasP(nm, bnd) === null))) ||
      (al_bool((!(xaSbHasP(nm, funs) === null))) || al_bool((!(xaExternCP(nm, exts) === null))))
    )
  );
}

/** Static `--caps` checker step for `let`: checks RHSs in outer scope and body with bound names shadowing builtins. */
export function xaCapCheckLet(args: unknown, bnd: unknown, rem: unknown, allowed: unknown, exts: unknown, funs: unknown, fnname: unknown): unknown {
  if ((pairp(args) === null)) {
    return xaCapCheckLoop(rem, allowed, exts, funs, fnname);
  } else {
    const bnds = head(args);
    const body = tail(args);
    const s1 = xaPushLetRhss(bnds, bnd, rem);
    const bnames = xaCapLetNames(bnds, null);
    const nbnd = xaSymSetAddList(bnames, bnd);
    const s2 = xaPushExprsWith(nbnd, s1, body);
    return xaCapCheckLoop(s2, allowed, exts, funs, fnname);
  }
}

/** Static `--caps` checker step for `let*` propagating lexical shadowing across sequential bindings. */
export function xaCapCheckLetstar(args: unknown, bnd: unknown, rem: unknown, allowed: unknown, exts: unknown, funs: unknown, fnname: unknown): unknown {
  if ((pairp(args) === null)) {
    return xaCapCheckLoop(rem, allowed, exts, funs, fnname);
  } else {
    const bnds = head(args);
    const body = tail(args);
    const res = xaCapPushLetstar(bnds, bnd, rem);
    const nbnd = head(res);
    const s1 = tail(res);
    const s2 = xaPushExprsWith(nbnd, s1, body);
    return xaCapCheckLoop(s2, allowed, exts, funs, fnname);
  }
}

/** Static `--caps` checker step for `mv-let`, shadowing bound variables inside the body. */
export function xaCapCheckMvlet(args: unknown, bnd: unknown, rem: unknown, allowed: unknown, exts: unknown, funs: unknown, fnname: unknown): unknown {
  if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
    return xaCapCheckLoop(rem, allowed, exts, funs, fnname);
  } else {
    const vars = xaPureParamNames(head(args), null);
    const prod = nth(1n, args);
    const body = tail(tail(args));
    const s1 = cons(cons(prod, bnd), rem);
    const nbnd = xaSymSetAddList(vars, bnd);
    const s2 = xaPushExprsWith(nbnd, s1, body);
    return xaCapCheckLoop(s2, allowed, exts, funs, fnname);
  }
}

/** Static `--caps` checker step for `lambda`, shadowing parameter names inside the body. */
export function xaCapCheckLambda(args: unknown, bnd: unknown, rem: unknown, allowed: unknown, exts: unknown, funs: unknown, fnname: unknown): unknown {
  if ((pairp(args) === null)) {
    return xaCapCheckLoop(rem, allowed, exts, funs, fnname);
  } else {
    const lh = xaParseLambdaHdr(args);
    const ps = nth(1n, lh);
    const body = nth(4n, lh);
    const nbnd = xaSymSetAddList(ps, bnd);
    const s1 = xaPushExprsWith(nbnd, rem, body);
    return xaCapCheckLoop(s1, allowed, exts, funs, fnname);
  }
}

/** Per-special-form dispatcher for static `--caps` verification; checks call heads as value/op references. */
export function xaCapCheckForm(hd: unknown, hname: unknown, args: unknown, bnd: unknown, rem: unknown, allowed: unknown, exts: unknown, funs: unknown, fnname: unknown): unknown {
  if ((al_equal(hname, "quote") || al_equal(hname, "__xa_vec_lit"))) {
    return xaCapCheckLoop(rem, allowed, exts, funs, fnname);
  } else if (al_equal(hname, "let")) {
    return xaCapCheckLet(args, bnd, rem, allowed, exts, funs, fnname);
  } else if (al_equal(hname, "let*")) {
    return xaCapCheckLetstar(args, bnd, rem, allowed, exts, funs, fnname);
  } else if (al_equal(hname, "mv-let")) {
    return xaCapCheckMvlet(args, bnd, rem, allowed, exts, funs, fnname);
  } else if (al_equal(hname, "lambda")) {
    return xaCapCheckLambda(args, bnd, rem, allowed, exts, funs, fnname);
  } else if (al_equal(hname, "cond")) {
    return xaCapCheckLoop(xaPushCondClauses(args, bnd, rem), allowed, exts, funs, fnname);
  } else if (al_equal(hname, "case")) {
    if ((pairp(args) === null)) {
      return xaCapCheckLoop(rem, allowed, exts, funs, fnname);
    } else {
      const s1 = cons(cons(head(args), bnd), rem);
      return xaCapCheckLoop(xaPushCaseClauses(tail(args), bnd, s1), allowed, exts, funs, fnname);
    }
  } else if (al_equal(hname, "__xa_setq")) {
    if (pairp(tail(args))) {
      return xaCapCheckLoop(cons(cons(nth(1n, args), bnd), rem), allowed, exts, funs, fnname);
    } else {
      return xaCapCheckLoop(rem, allowed, exts, funs, fnname);
    }
  } else if (al_equal(hname, "__xa_uniq")) {
    return xaCapCheckLoop(xaPushExprsWith(bnd, rem, (pairp(tail(args)) ? [nth(1n, args)] : null)), allowed, exts, funs, fnname);
  } else if ((al_equal(hname, "if") ||
    al_equal(hname, "and") ||
    al_equal(hname, "or") ||
    al_equal(hname, "progn") ||
    al_equal(hname, "__xa_while") ||
    al_equal(hname, "catch-return") ||
    al_equal(hname, "return-val") ||
    al_equal(hname, "values") ||
    al_equal(hname, "with-arena"))) {
    return xaCapCheckLoop(xaPushExprsWith(bnd, rem, args), allowed, exts, funs, fnname);
  } else if ((al_truthy(xaOpStdioFdCallP(xaBiName(hname), args)) &&
    (!(al_truthy(xaCapShadowedP(hname, bnd, exts, funs)))))) {
    if (al_truthy(xaCapAllowedP("io", allowed))) {
      return xaCapCheckLoop(xaPushExprsWith(bnd, rem, args), allowed, exts, funs, fnname);
    } else {
      throw new Error(("Capability error in " + (fnname + (": " + (hname + " requires capability io")))));
    }
  } else {
    const s1 = xaPushExprsWith(bnd, rem, args);
    return xaCapCheckLoop(cons(cons(hd, bnd), s1), allowed, exts, funs, fnname);
  }
}

/**
 * Explicit-stack static `--caps` verifier rejecting any unshadowed reference to a builtin lacking its capability.
 * A name bound by a lexical binding (`bnd`), a module function (`funs`), or an `(extern-c ...)` of this module (`exts`)
 * shadows the builtin of the same name (except `__xa_b_*` aliases): `xa-check-caps-mod` already gates `extern-c` on `ffi`.
 */
export function xaCapCheckLoop(stk: unknown, allowed: unknown, exts: unknown, funs: unknown, fnname: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const expr = head(top);
    const bnd = tail(top);
    if (symbolp(expr)) {
      const nm = al_str(expr);
      if ((!(al_truthy(xaCapShadowedP(nm, bnd, exts, funs))))) {
        const rc = xaOpRequiredCap(nm);
        if (((!(rc === null)) && (xaCapAllowedP(rc, allowed) === null))) {
          throw new Error(("Capability error in " + (fnname + (": " + (nm + (" requires capability " + rc))))));
        } else {
          return xaCapCheckLoop(rem, allowed, exts, funs, fnname);
        }
      } else {
        return xaCapCheckLoop(rem, allowed, exts, funs, fnname);
      }
    } else if ((pairp(expr) === null)) {
      return xaCapCheckLoop(rem, allowed, exts, funs, fnname);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if (symbolp(hd)) {
        return xaCapCheckForm(hd, al_str(hd), args, bnd, rem, allowed, exts, funs, fnname);
      } else {
        return xaCapCheckLoop(xaPushExprsWith(bnd, rem, expr), allowed, exts, funs, fnname);
      }
    }
  }
}

/** Runs static `--caps` verification across every compiled function body in the module. */
export function xaCapCheckFuns(names: unknown, funs: unknown, allowed: unknown, exts: unknown): unknown {
  if ((names === null)) {
    return true;
  } else {
    const fname = head(names);
    const hit = xaSbGet(fname, funs);
    if ((hit === null)) {
      return xaCapCheckFuns(tail(names), funs, allowed, exts);
    } else {
      const frec = tail(hit);
      const params = nth(2n, frec);
      const body = nth(3n, frec);
      const bnd0 = xaSymSetAddList(params, null);
      const stk0 = xaPushExprsWith(bnd0, null, body);
      const ok = xaCapCheckLoop(stk0, allowed, exts, funs, fname);
      if (al_truthy(ok)) {
        return xaCapCheckFuns(tail(names), funs, allowed, exts);
      } else {
        return null;
      }
    }
  }
}

/** Compute an allowlist of all non-denied capabilities from a target `deny-mask` (10-bit mask 0..1023). */
export function xaCapsFromDenyMask(denyMask: unknown): unknown {
  return xaMaskToCaps((1023n & (1023n ^ denyMask)));
}

/**
 * Return the target-level capability deny mask enforced on mod. Static zero-libc ELF builds allow PAL-backed
 * `!ffi` raw-buffer/FD builtins (while `extern-c` / `export-c` remain strictly gated on `--out-obj` / `--lib`).
 */
export function xaCapsEffDenyMask(mod: unknown): unknown {
  return xaTgtCapsDeny(xaCmodTargetDesc(mod));
}

/**
 * Module-level static `--caps`, target-denied capability, and FFI validation gate. Target denial walks every function
 * body and the top-level forms for builtin references the target denies: declared capabilities alone are not enough,
 * since a denied builtin passed as a value to a callee that never invokes it (an effect-polymorphic `!e` or typed
 * `!ffi` callback parameter) adds no capability to the caller yet still links its runtime closure.
 */
export function xaCheckCapsMod(mod: unknown): unknown {
  const _fok = xaFfiValidateMod(mod);
  const effDeny = xaCapsEffDenyMask(mod);
  const tt0 = xaCmodTyptbl(mod);
  const exts = ((tt0 === null) ? null : head(tail(tt0)));
  const _tok = (
    (effDeny === 0n)
      ? true
      : (() => {
        const tallow = xaCapsFromDenyMask(effDeny);
        const _t1 = xaCapCheckFuns(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), tallow, exts);
        const _t2 = xaCapCheckLoop(xaPushExprsWith(null, null, xaCmodXcmtops(mod)), tallow, exts, xaCmodXcmfuns(mod), "<top-level>");
        return true;
      })()
  );
  const cspec = xaCmodCaps(mod);
  if ((cspec === null)) {
    return mod;
  } else {
    const allowed = tail(cspec);
    const tfn = xaCmodTraceFn(mod);
    const ffi = xaCmodFfi(mod);
    const hasExts = (pairp(ffi) && al_bool((!(head(ffi) === null))));
    if (((!(tfn === null)) && (xaCapAllowedP("io", allowed) === null))) {
      throw new Error("Capability error: --trace requires capability io");
    } else if ((al_truthy(hasExts) && (xaCapAllowedP("ffi", allowed) === null))) {
      throw new Error("Capability error: extern-c requires capability ffi");
    } else {
      const ok1 = xaCapCheckFuns(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), allowed, exts);
      const ok2 = xaCapCheckLoop(xaPushExprsWith(null, null, xaCmodXcmtops(mod)), allowed, exts, xaCmodXcmfuns(mod), "<top-level>");
      if ((al_truthy(ok1) && al_truthy(ok2))) {
        return mod;
      } else {
        return mod;
      }
    }
  }
}

/** Pushes all test and body forms of `cond` clauses onto a flat analysis stack. */
export function xaLeafCondPush(cls: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    return xaLeafCondPush(tail(cls), xaRevPrepend(cl, stk));
  }
}

/** Detects quoted pairs/vectors/maps whose static construction disqualifies a function from simple AST inlining. */
export function xaInlineCompoundQuoteP(args: unknown): unknown {
  return (pairp(args) && (pairp(head(args)) || (vecp(head(args)) || mapp(head(args)))));
}

/** Pushes `case` clause bodies onto the reachability/reference scan stack while skipping datum keys. */
export function xaRefScanPushCase(cls: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    return xaRefScanPushCase(tail(cls), xaRevPrepend(tail(cl), stk));
  }
}

/** Explicit-stack reachability scanner finding all defined functions referenced by an expression or function body. */
export function xaRefScanLoop(stk: unknown, funs: unknown, vis: unknown, work: unknown): unknown {
  if ((stk === null)) {
    return cons(vis, work);
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if (symbolp(expr)) {
      return xaRefScanSym(al_str(expr), rem, funs, vis, work);
    } else if ((pairp(expr) === null)) {
      return xaRefScanLoop(rem, funs, vis, work);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaRefScanLoop(xaRevPrepend(expr, rem), funs, vis, work);
      } else {
        const hname = al_str(hd);
        if ((al_equal(hname, "quote") || al_equal(hname, "__xa_vec_lit"))) {
          return xaRefScanLoop(rem, funs, vis, work);
        } else if ((al_equal(hname, "__xa_ffi_cb") && pairp(args) && stringp(head(args)))) {
          return xaRefScanSym(head(args), rem, funs, vis, work);
        } else if (al_equal(hname, "__xa_uniq")) {
          return xaRefScanLoop((pairp(tail(args)) ? cons(nth(1n, args), rem) : rem), funs, vis, work);
        } else if (al_equal(hname, "case")) {
          return xaRefScanLoop(cons(head(args), xaRefScanPushCase(tail(args), rem)), funs, vis, work);
        } else if ((al_equal(hname, "let") || al_equal(hname, "let*"))) {
          return xaRefScanLet(args, rem, funs, vis, work);
        } else if (al_equal(hname, "mv-let")) {
          return xaRefScanLoop(xaRevPrepend(tail(args), rem), funs, vis, work);
        } else if (al_equal(hname, "lambda")) {
          return xaRefScanLoop(xaRevPrepend(nth(4n, xaParseLambdaHdr(args)), rem), funs, vis, work);
        } else if (al_equal(hname, "cond")) {
          return xaRefScanLoop(xaLeafCondPush(args, rem), funs, vis, work);
        } else {
          const s1 = xaRevPrepend(args, rem);
          return xaRefScanSym(hname, s1, funs, vis, work);
        }
      }
    }
  }
}

/** Queues `let`/`let*` RHSs and body forms during tree-shaking reference scanning. */
export function xaRefScanLet(args: unknown, rem: unknown, funs: unknown, vis: unknown, work: unknown): unknown {
  const bnds = head(args);
  const body = tail(args);
  const s1 = xaPushMcRhss(bnds, rem);
  return xaRefScanLoop(xaRevPrepend(body, s1), funs, vis, work);
}

/** Marks a referenced defined function visited and enqueues it onto the tree-shaking BFS worklist. */
export function xaRefScanSym(nm: unknown, rem: unknown, funs: unknown, vis: unknown, work: unknown): unknown {
  if ((xaSbHasP(nm, funs) === null)) {
    return xaRefScanLoop(rem, funs, vis, work);
  } else if (al_truthy(xaSbHasP(nm, vis))) {
    return xaRefScanLoop(rem, funs, vis, work);
  } else {
    const nvis = xaSbPut(nm, true, vis);
    return xaRefScanLoop(rem, funs, nvis, cons(nm, work));
  }
}

/** BFS reachability closure over the module call graph for dead-function elimination (tree shaking). */
export function xaShakeBfsLoop(work: unknown, funs: unknown, vis: unknown): unknown {
  if ((work === null)) {
    return vis;
  } else {
    const fname = head(work);
    const rem = tail(work);
    const frec = xaSbGetVal(fname, funs);
    if ((frec === null)) {
      return xaShakeBfsLoop(rem, funs, vis);
    } else {
      const body = nth(3n, frec);
      const res = xaRefScanLoop(body, funs, vis, rem);
      return xaShakeBfsLoop(tail(res), funs, head(res));
    }
  }
}

/** Seeds the tree-shaking visited set and BFS queue with root function names present in `funs`. */
export function xaShakeSeedNames(names: unknown, funs: unknown, vis: unknown, work: unknown): unknown {
  if ((names === null)) {
    return cons(vis, work);
  } else {
    const nm = head(names);
    if ((xaSbHasP(nm, funs) === null)) {
      return xaShakeSeedNames(tail(names), funs, vis, work);
    } else if (al_truthy(xaSbHasP(nm, vis))) {
      return xaShakeSeedNames(tail(names), funs, vis, work);
    } else {
      const nvis = xaSbPut(nm, true, vis);
      return xaShakeSeedNames(tail(names), funs, nvis, cons(nm, work));
    }
  }
}

/** Collects all non-`defun-local` functions as default roots when no explicit `(export ...)` list is given. */
export function xaShakeCollectPub(names: unknown, locs: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const nm = head(names);
    const hit = xaSbGet(nm, locs);
    if (((al_bool((hit === null)) === null) && al_truthy(tail(hit)))) {
      return xaShakeCollectPub(tail(names), locs, acc);
    } else {
      return xaShakeCollectPub(tail(names), locs, cons(nm, acc));
    }
  }
}

/** Filters `xcmfunord` down to reachable functions while preserving original deterministic emission order. */
export function xaShakeFilterOrd(names: unknown, vis: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const nm = head(names);
    if (al_truthy(xaSbHasP(nm, vis))) {
      return xaShakeFilterOrd(tail(names), vis, cons(nm, acc));
    } else {
      return xaShakeFilterOrd(tail(names), vis, acc);
    }
  }
}

/**
 * Tree-shaking pass pruning unreachable functions from `xcmfunord` while keeping exports, top-levels, and
 * runtime/trace stdlib hooks.
 */
export function xaShakeModOpts(mod: unknown, force_2: unknown, includeStdRoots: unknown): unknown {
  const exps = xaCmodXcmexports(mod);
  if (((exps === null) && (force_2 === null))) {
    return mod;
  } else {
    const funs = xaCmodXcmfuns(mod);
    const stds0 = (
      al_truthy(includeStdRoots)
        ? [
          "xa-std-parse-lisp",
          "xa-std-format-sexp",
          "xa-std-format-program",
          "xa-std-sort-keys",
          "xa-std-f64-parse"
        ]
        : null
    );
    const tfn = xaCmodTraceFn(mod);
    const stds1 = (((!(tfn === null)) && (al_len(tfn) > 0n)) ? cons("xa-std-json-str", stds0) : stds0);
    const stds = xaAppendFast(xaTgxKeep(mod), stds1);
    const r0 = xaShakeSeedNames(stds, funs, null, null);
    const roots = exps;
    if ((roots === null)) {
      return xaShakeModPub(mod, r0);
    } else {
      return xaShakeModFinish(mod, roots, r0);
    }
  }
}

/**
 * Default tree-shaking entry point including mandatory stdlib runtime hooks (`parse-lisp`, `format-*`,
 * `sort-keys`, `f64-parse`).
 */
export function xaShakeMod(mod: unknown, force_2: unknown): unknown {
  return xaShakeModOpts(mod, force_2, true);
}

/** Finishes tree shaking using all public (non-local) functions as roots when no explicit exports exist. */
export function xaShakeModPub(mod: unknown, r0: unknown): unknown {
  const pubs = xaShakeCollectPub(xaCmodXcmfunord(mod), xaCmodXcmlocals(mod), null);
  return xaShakeModFinish(mod, pubs, r0);
}

/** Runs BFS reachability from root names plus top-level forms and installs the pruned `xcmfunord` in `xa-cmod`. */
export function xaShakeModFinish(mod: unknown, roots: unknown, r0: unknown): unknown {
  const funs = xaCmodXcmfuns(mod);
  const r1 = xaShakeSeedNames(roots, funs, head(r0), tail(r0));
  const r2 = xaRefScanLoop(xaCmodXcmtops(mod), funs, head(r1), tail(r1));
  const vis = xaShakeBfsLoop(tail(r2), funs, head(r2));
  const kept = xaShakeFilterOrd(xaCmodXcmfunord(mod), vis, null);
  const v = tail(tail(tail(mod)));
  return xaCmodWithV(mod, mapPut(v, 1n, kept));
}

/**
 * Identifies expressions statically guaranteed to evaluate to a 61-bit tagged fixnum (literals and
 * unshadowed fixnum builtins).
 */
export function xaStaticFixExprP(expr: unknown, pfix: unknown, funs: unknown): unknown {
  if (numberp(expr)) {
    return xaFixnumFits(expr);
  } else if ((pairp(expr) === null)) {
    return null;
  } else {
    const hd = head(expr);
    if ((symbolp(hd) === null)) {
      return null;
    } else {
      const hn = al_str(hd);
      if (((!(xaSbHasP(hn, pfix) === null)) || al_truthy(xaSbHasP(hn, funs)))) {
        return null;
      } else {
        return al_or(
          xaWordPure2P(hn),
          () => xaStrIn(
            hn,
            "fx+",
            "fx-",
            "fx*",
            "fx/",
            "fxmod",
            "fxand",
            "fxor",
            "fxxor",
            "fxshl",
            "fxshr",
            "string-length",
            "char-code",
            "char-code-at",
            "byte",
            "length",
            "len",
            "vec-len",
            "map-len",
            "string-find",
            "bytes-skip-ws",
            "bytes-scan-atom",
            "bytes-find-byte",
            "bytes-crc32c",
            "bytes-find-html-special",
            "crc32c-str",
            "crc32c-u8-vec",
            "crc32-ieee-str",
            "crc32-ieee-u8-vec",
            "adler32-update",
            "adler32-combine",
            "slice-len",
            "slice-ref",
            "f64-vec-len",
            "i64-vec-len",
            "f32-vec-len",
            "i64-popcnt",
            "i64-ctz",
            "i64-clz",
            "i32-vec-len",
            "i32-vec-ref",
            "u8-vec-len",
            "u8-vec-ref",
            "u8-vec-sum"
          )
        );
      }
    }
  }
}

/** Identifies runtime-invoked stdlib hook functions excluded from internal fixnum-parameter specialization. */
export function xaFpStdHookP(fn: unknown): unknown {
  return (
    al_equal(fn, "xa-std-parse-lisp") ||
    (
      al_equal(fn, "xa-std-format-sexp") ||
      (
        al_equal(fn, "xa-std-sort-keys") ||
        (al_equal(fn, "xa-std-format-program") || al_equal(fn, "xa-std-f64-parse"))
      )
    )
  );
}

/**
 * Decides whether a function has closed call sites (local or unexported in whole-program build) eligible
 * for fixparam inference.
 */
export function xaFpCanSeedP(fn: unknown, mod: unknown, hasexps: unknown, expset: unknown): unknown {
  if ((al_truthy(hasexps) && (al_bool((xaSbHasP(fn, expset) === null)) === null))) {
    return null;
  } else {
    const lhit = xaSbGet(fn, xaCmodXcmlocals(mod));
    if (((al_bool((lhit === null)) === null) && al_truthy(tail(lhit)))) {
      return true;
    } else if ((al_truthy(hasexps) && al_equal(al_len(xaCmodXcmobjpfx(mod)), 0n))) {
      if (al_truthy(xaFpStdHookP(fn))) {
        return null;
      } else {
        return true;
      }
    } else {
      return null;
    }
  }
}

/**
 * Seeds candidate internal functions into the fixparam table with initial per-parameter flags (1 if
 * unmutated, 0 if mutated).
 */
export function xaFpSeedLocals(names: unknown, mod: unknown, hasexps: unknown, expset: unknown, tbl: unknown): unknown {
  if ((names === null)) {
    return tbl;
  } else {
    const fn = head(names);
    if ((xaFpCanSeedP(fn, mod, hasexps, expset) === null)) {
      return xaFpSeedLocals(tail(names), mod, hasexps, expset, tbl);
    } else {
      const frec = xaSbGetVal(fn, xaCmodXcmfuns(mod));
      const arity = nth(1n, frec);
      if (al_equal(arity, 0n)) {
        return xaFpSeedLocals(tail(names), mod, hasexps, expset, tbl);
      } else {
        const body = nth(3n, frec);
        const mres = xaAnalyzeFnBodyWith(nth(2n, frec), body);
        const mset = nth(2n, mres);
        const flags = xaFpInitFlags(nth(2n, frec), mset, null);
        const ent = [0n, 0n, flags];
        return xaFpSeedLocals(tail(names), mod, hasexps, expset, xaSbPut(fn, ent, tbl));
      }
    }
  }
}

/** Initializes per-parameter fixnum candidate flags to `1` for unmutated parameters and `0` for mutated ones. */
export function xaFpInitFlags(params: unknown, mset: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else {
    const pn = al_str(head(params));
    if ((xaSbHasP(pn, mset) === null)) {
      return xaFpInitFlags(tail(params), mset, cons(1n, acc));
    } else {
      return xaFpInitFlags(tail(params), mset, cons(0n, acc));
    }
  }
}

/** Checks whether a variable name is currently proven fixnum in the local `pfix` AVL map. */
export function xaFpPfixHasP(nm: unknown, pfix: unknown): unknown {
  const hit = xaAvlGet(nm, pfix);
  return ((al_bool((hit === null)) === null) ? tail(hit) : null);
}

/** Tests whether a call argument is statically a fixnum expression or a known fixnum local variable. */
export function xaFpArgFixP(expr: unknown, pfix: unknown, funs: unknown): unknown {
  if (al_truthy(xaStaticFixExprP(expr, pfix, funs))) {
    return true;
  } else if (symbolp(expr)) {
    return xaFpPfixHasP(al_str(expr), pfix);
  } else {
    return null;
  }
}

/**
 * Intersects a call site's argument fixnum-ness with the callee's parameter flags (preserving self-passing
 * params in self-recursion).
 */
export function xaFpMergeArgs(args: unknown, pnames: unknown, flags: unknown, isself: unknown, pfix: unknown, funs: unknown, acc: unknown): unknown {
  if ((flags === null)) {
    return reverse(acc);
  } else {
    const flg = head(flags);
    if (al_equal(flg, 0n)) {
      return xaFpMergeArgs(tail(args), tail(pnames), tail(flags), isself, pfix, funs, cons(0n, acc));
    } else {
      const a0 = head(args);
      const pn = head(pnames);
      if ((al_truthy(isself) && symbolp(a0) && al_equal(al_str(a0), pn))) {
        return xaFpMergeArgs(tail(args), tail(pnames), tail(flags), isself, pfix, funs, cons(1n, acc));
      } else if (al_truthy(xaFpArgFixP(a0, pfix, funs))) {
        return xaFpMergeArgs(tail(args), tail(pnames), tail(flags), isself, pfix, funs, cons(1n, acc));
      } else {
        return xaFpMergeArgs(tail(args), tail(pnames), tail(flags), isself, pfix, funs, cons(0n, acc));
      }
    }
  }
}

/** Marks a function as escaped (first-class value or arity mismatch) so none of its parameters are assumed fixnum. */
export function xaFpMarkEscape(nm: unknown, tbl: unknown): unknown {
  const ent = xaSbGetVal(nm, tbl);
  if ((ent === null)) {
    return tbl;
  } else {
    const nent = [head(ent), 1n, nth(2n, ent)];
    return xaSbPut(nm, nent, tbl);
  }
}

/**
 * Records a direct call site against the fixparam table, intersecting argument fixnum proofs or marking
 * escape on arity mismatch.
 */
export function xaFpRecordCall(hname: unknown, args: unknown, curfn: unknown, pfix: unknown, mod: unknown, tbl: unknown): unknown {
  const ent = xaSbGetVal(hname, tbl);
  if ((ent === null)) {
    return tbl;
  } else if (al_equal(nth(1n, ent), 1n)) {
    return tbl;
  } else {
    const funs = xaCmodXcmfuns(mod);
    const frec = xaSbGetVal(hname, funs);
    if ((!(al_equal(xaListLen(args), nth(1n, frec))))) {
      return xaFpMarkEscape(hname, tbl);
    } else {
      const pnames = xaBeLeafSpTyList(nth(2n, frec), null);
      const isself = al_equal(hname, curfn);
      const nflags = xaFpMergeArgs(args, pnames, nth(2n, ent), isself, pfix, funs, null);
      if ((al_equal(head(ent), 1n) && al_equal(nflags, nth(2n, ent)))) {
        return tbl;
      } else {
        return xaSbPut(hname, [1n, 0n, nflags], tbl);
      }
    }
  }
}

/** Seeds a function's local `pfix` map from the previous pass's proven fixnum-parameter flags. */
export function xaFpSeedPfix(params: unknown, flags: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const pn = al_str(head(params));
    const is1 = (pairp(flags) && al_equal(head(flags), 1n));
    const rflags = (pairp(flags) ? tail(flags) : null);
    return xaFpSeedPfix(tail(params), rflags, xaAvlPut(pn, is1, acc));
  }
}

/** Extends `pfix` for a `let` body with unmutated bindings whose RHS expressions are proven fixnums. */
export function xaFpLetBodyPfix(bnds: unknown, outerpfix: unknown, mset: unknown, funs: unknown, npfix: unknown): unknown {
  if ((bnds === null)) {
    return npfix;
  } else {
    const b = head(bnds);
    const vn = al_str(head(b));
    const rhs = nth(1n, b);
    if (((xaSbHasP(vn, mset) === null) && al_truthy(xaFpArgFixP(rhs, outerpfix, funs)))) {
      return xaFpLetBodyPfix(tail(bnds), outerpfix, mset, funs, xaAvlPut(vn, true, npfix));
    } else {
      return xaFpLetBodyPfix(tail(bnds), outerpfix, mset, funs, xaAvlPut(vn, null, npfix));
    }
  }
}

/** Queues `let*` RHSs and incrementally propagates proven fixnum bindings into `pfix`. */
export function xaFpPushLetstar(bnds: unknown, curpfix: unknown, mset: unknown, funs: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return cons(curpfix, stk);
  } else {
    const b = head(bnds);
    const vn = al_str(head(b));
    const rhs = nth(1n, b);
    const s1 = cons(cons(rhs, curpfix), stk);
    const npfix = (
      ((xaSbHasP(vn, mset) === null) && al_truthy(xaFpArgFixP(rhs, curpfix, funs)))
        ? xaAvlPut(vn, true, curpfix)
        : xaAvlPut(vn, null, curpfix)
    );
    return xaFpPushLetstar(tail(bnds), npfix, mset, funs, s1);
  }
}

/** Pushes only compound forms and symbols present in `tbl` paired with `pfix` onto the fixparam scan stack. */
export function xaFpPushExprsTbl(pfix: unknown, tbl: unknown, acc: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const x = head(xs);
    return xaFpPushExprsTbl(pfix, tbl, (
      (pairp(x) || (symbolp(x) && al_truthy(xaSbHasP(al_str(x), tbl))))
        ? cons(cons(x, pfix), acc)
        : acc
    ), tail(xs));
  }
}

/** Explicit-stack call-site and escape scanner driving inter-procedural fixnum-parameter inference. */
export function xaFpScanLoop(stk: unknown, curfn: unknown, mset: unknown, mod: unknown, tbl: unknown): unknown {
  if ((stk === null)) {
    return tbl;
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const expr = head(top);
    const pfix = tail(top);
    if (symbolp(expr)) {
      const nm = al_str(expr);
      return xaFpScanLoop(rem, curfn, mset, mod, (al_truthy(xaSbHasP(nm, tbl)) ? xaFpMarkEscape(nm, tbl) : tbl));
    } else if ((pairp(expr) === null)) {
      return xaFpScanLoop(rem, curfn, mset, mod, tbl);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaFpScanLoop(xaFpPushExprsTbl(pfix, tbl, rem, expr), curfn, mset, mod, tbl);
      } else {
        switch (hd) {
          case sym("quote"):
          {
            return xaFpScanLoop(rem, curfn, mset, mod, tbl);
          }
          case sym("case"):
          {
            return xaFpScanLoop(cons(cons(head(args), pfix), xaPushCaseClauses(tail(args), pfix, rem)), curfn, mset, mod, tbl);
          }
          case sym("let"):
          {
            return xaFpScanLet(args, pfix, rem, curfn, mset, mod, tbl);
          }
          case sym("let*"):
          {
            return xaFpScanLetstar(args, pfix, rem, curfn, mset, mod, tbl);
          }
          case sym("mv-let"):
          {
            return xaFpScanMvlet(args, pfix, rem, curfn, mset, mod, tbl);
          }
          case sym("lambda"):
          {
            return xaFpScanLam(args, pfix, rem, curfn, mset, mod, tbl);
          }
          case sym("cond"):
          {
            return xaFpScanLoop(xaPushCondClauses(args, pfix, rem), curfn, mset, mod, tbl);
          }
          default:
          {
            const hname = al_str(hd);
            if (((al_len(hname) > 0n) && (al_at(hname, 0n) === 95n))) {
              if (al_equal(hname, "__xa_vec_lit")) {
                return xaFpScanLoop(rem, curfn, mset, mod, tbl);
              } else if (al_equal(hname, "__xa_uniq")) {
                return xaFpScanLoop((pairp(tail(args)) ? cons(cons(nth(1n, args), pfix), rem) : rem), curfn, mset, mod, tbl);
              } else {
                const tbl2 = (
                  (al_truthy(xaSbHasP(hname, tbl)) && (xaSbHasP(hname, pfix) === null))
                    ? xaFpRecordCall(hname, args, curfn, pfix, mod, tbl)
                    : tbl
                );
                return xaFpScanLoop(xaFpPushExprsTbl(pfix, tbl2, rem, args), curfn, mset, mod, tbl2);
              }
            } else {
              const tbl2 = (
                (al_truthy(xaSbHasP(hname, tbl)) && (xaSbHasP(hname, pfix) === null))
                  ? xaFpRecordCall(hname, args, curfn, pfix, mod, tbl)
                  : tbl
              );
              return xaFpScanLoop(xaFpPushExprsTbl(pfix, tbl2, rem, args), curfn, mset, mod, tbl2);
            }
          }
        }
      }
    }
  }
}

/** Fixparam scan step for `let`: scans RHSs in outer `pfix` and body with inferred fixnum bindings. */
export function xaFpScanLet(args: unknown, pfix: unknown, rem: unknown, curfn: unknown, mset: unknown, mod: unknown, tbl: unknown): unknown {
  const bnds = head(args);
  const body = tail(args);
  const s1 = xaPushLetRhss(bnds, pfix, rem);
  const bpfix = xaFpLetBodyPfix(bnds, pfix, mset, xaCmodXcmfuns(mod), pfix);
  return xaFpScanLoop(xaPushExprsWith(bpfix, s1, body), curfn, mset, mod, tbl);
}

/** Fixparam scan step for `let*` threading sequential fixnum binding facts through RHSs and body. */
export function xaFpScanLetstar(args: unknown, pfix: unknown, rem: unknown, curfn: unknown, mset: unknown, mod: unknown, tbl: unknown): unknown {
  const bnds = head(args);
  const body = tail(args);
  const res = xaFpPushLetstar(bnds, pfix, mset, xaCmodXcmfuns(mod), rem);
  return xaFpScanLoop(xaPushExprsWith(head(res), tail(res), body), curfn, mset, mod, tbl);
}

/** Fixparam scan step for `mv-let`, shadowing multi-value bound names to unknown in the body. */
export function xaFpScanMvlet(args: unknown, pfix: unknown, rem: unknown, curfn: unknown, mset: unknown, mod: unknown, tbl: unknown): unknown {
  const vars = xaPureParamNames(head(args), null);
  const prod = nth(1n, args);
  const body = tail(tail(args));
  const s1 = cons(cons(prod, pfix), rem);
  const npfix = xaCcMutShadowSyms(vars, pfix);
  return xaFpScanLoop(xaPushExprsWith(npfix, s1, body), curfn, mset, mod, tbl);
}

/** Fixparam scan step for `lambda`, shadowing parameter names to unknown in the body. */
export function xaFpScanLam(args: unknown, pfix: unknown, rem: unknown, curfn: unknown, mset: unknown, mod: unknown, tbl: unknown): unknown {
  const lh = xaParseLambdaHdr(args);
  const ps = nth(1n, lh);
  const body = nth(4n, lh);
  const npfix = xaCcMutShadowSyms(ps, pfix);
  return xaFpScanLoop(xaPushExprsWith(npfix, rem, body), curfn, mset, mod, tbl);
}

/** Precomputes `(fn params body mset)` records for functions mentioning any candidate in `raw0`, reusing `mres-tbl`. */
export function xaFpPrepareDefunsWith(names: unknown, funs: unknown, raw0: unknown, mresTbl: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    const body = nth(3n, frec);
    if (((body === null) || (xaO2BodyMentionsTblLoop(body, raw0) === null))) {
      return xaFpPrepareDefunsWith(tail(names), funs, raw0, mresTbl, acc);
    } else {
      const params = nth(2n, frec);
      const mhit = xaSbGetVal(fn, mresTbl);
      const mset = ((!(mhit === null)) ? nth(2n, mhit) : nth(2n, xaAnalyzeFnBodyWith(params, body)));
      return xaFpPrepareDefunsWith(tail(names), funs, raw0, mresTbl, cons([fn, params, body, mset], acc));
    }
  }
}

/** Scans all prepared function bodies using the current known fixparam table to refine callee parameter flags. */
export function xaFpScanDefuns(defs: unknown, known: unknown, mod: unknown, tbl: unknown): unknown {
  if ((defs === null)) {
    return tbl;
  } else {
    const rec = head(defs);
    const fn = head(rec);
    const params = nth(1n, rec);
    const body = nth(2n, rec);
    const mset = nth(3n, rec);
    const pfix0 = xaFpSeedPfix(params, xaSbGetVal(fn, known), null);
    const stk0 = xaPushExprsWith(pfix0, null, body);
    return xaFpScanDefuns(tail(defs), known, mod, xaFpScanLoop(stk0, fn, mset, mod, tbl));
  }
}

/** Extracts proven fixparam flag lists for non-escaped functions that were called at least once. */
export function xaFpFinalize(names: unknown, rawtbl: unknown, out: unknown): unknown {
  if ((names === null)) {
    return out;
  } else {
    const fn = head(names);
    const ent = xaSbGetVal(fn, rawtbl);
    if ((ent === null)) {
      return xaFpFinalize(tail(names), rawtbl, out);
    } else if ((al_equal(head(ent), 1n) && al_equal(nth(1n, ent), 0n))) {
      return xaFpFinalize(tail(names), rawtbl, xaSbPut(fn, nth(2n, ent), out));
    } else {
      return xaFpFinalize(tail(names), rawtbl, out);
    }
  }
}

/** Executes one full fixparam analysis sweep over all functions and top-level forms and finalizes proven flags. */
export function xaFpRunPass(names: unknown, defs: unknown, tops: unknown, known: unknown, mod: unknown, raw0: unknown): unknown {
  const r1 = xaFpScanDefuns(defs, known, mod, raw0);
  const r2 = (
    ((tops === null) || (xaO2BodyMentionsTblLoop(tops, r1) === null))
      ? r1
      : xaFpScanLoop(xaPushExprsWith(null, null, tops), "", null, mod, r1)
  );
  return xaFpFinalize(names, r2, null);
}

/** Up-to-3-pass inter-procedural fixnum-parameter inference reusing precomputed `mres-tbl` entries. */
export function xaInferFixparamsWith(mod: unknown, mresTbl: unknown): unknown {
  const exps = xaCmodXcmexports(mod);
  const hasexps = al_bool((al_bool((exps === null)) === null));
  const expset = xaStrListToAvl(exps, null);
  const names = xaCmodXcmfunord(mod);
  const raw0 = xaFpSeedLocals(names, mod, hasexps, expset, null);
  if ((raw0 === null)) {
    return mod;
  } else {
    const tops = xaCmodXcmtops(mod);
    const defs = xaFpPrepareDefunsWith(names, xaCmodXcmfuns(mod), raw0, mresTbl, null);
    const fix1 = xaFpRunPass(names, defs, tops, null, mod, raw0);
    const fix2 = ((fix1 === null) ? null : xaFpRunPass(names, defs, tops, fix1, mod, raw0));
    const fix3 = (al_equal(fix1, fix2) ? fix2 : xaFpRunPass(names, defs, tops, fix2, mod, raw0));
    const v = tail(tail(tail(mod)));
    return xaCmodWithV(mod, mapPut(v, 17n, fix3));
  }
}

/**
 * Up-to-3-pass inter-procedural fixnum-parameter inference populating `xcmfixparams` (slot 17) to skip
 * fixnum tag checks.
 */
export function xaInferFixparams(mod: unknown): unknown {
  return xaInferFixparamsWith(mod, null);
}

