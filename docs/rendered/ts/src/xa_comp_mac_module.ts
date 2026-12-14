// [Alien pure view (ts) | 208 fns, 0 structs | 0 effectful]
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

/** Merges local module type arities with unqualified imported exported types into one lookup map. */
export function xaModAllTypesEnv(env: unknown): unknown {
  const typmap = nth(2n, env);
  const unqual = nth(4n, env);
  const modmap = nth(6n, env);
  return xaModCollectTypsUnqual(xaAvlKeysStk([unqual], null), unqual, modmap, typmap);
}

/** Populates an AVL map with generic arities of all unqualified imported exported types. */
export function xaModCollectTypsUnqual(ks: unknown, unqual: unknown, modmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const tmod = head(tail(xaAvlGet(k, unqual)));
    const ar = xaModExportedTypeArity(tmod, k, modmap);
    if ((!(ar === null))) {
      return xaModCollectTypsUnqual(tail(ks), unqual, modmap, xaAvlPut(k, ar, acc));
    } else {
      return xaModCollectTypsUnqual(tail(ks), unqual, modmap, acc);
    }
  }
}

/**
 * Resolves the declared generic type-parameter arity of a bare or alias-qualified type symbol in the
 * current module env.
 */
export function xaModTypeArity(t0: unknown, env: unknown): unknown {
  if ((symbolp(t0) === null)) {
    return null;
  } else {
    const nm = stringDowncase(al_str(t0));
    const sl = xaModLastSlash(nm, 0n, -1n);
    if ((sl < 0n)) {
      const typmap = xaModAllTypesEnv(env);
      const thit = xaAvlGet(nm, typmap);
      if ((!(thit === null))) {
        return tail(thit);
      } else {
        const tophit = xaAvlGet(nm, xaNthSafe(12n, env));
        if ((tophit === null)) {
          return null;
        } else {
          return tail(tophit);
        }
      }
    } else {
      const pfx = al_sub(nm, 0n, sl);
      const mem = al_sub(nm, (sl + 1n), al_len(nm));
      const ahit = xaAvlGet(pfx, nth(5n, env));
      if ((ahit === null)) {
        return null;
      } else {
        const rec = tail(ahit);
        const tm = nth(0n, rec);
        if (((xaSbHasP(mem, nth(2n, rec)) === null) || (xaSbHasP(mem, nth(1n, rec)) === null))) {
          return null;
        } else {
          return xaModExportedTypeArity(tm, mem, nth(6n, env));
        }
      }
    }
  }
}

/**
 * Qualifies a `->` return annotation, distinguishing generic type args from `(Type (pred result ...))` refinements.
 * A compound head (an inline spec, `(? spec)`) heads no type application, so `(T pred)` with one and a predicate-shaped
 * `pred` (`xa-ref-ret-pred-form-p`) is a refinement whose head keeps the parameters and `result` in scope too
 * (`xa-mod-rw-type-lex`): qualified with an empty scope, a parameter `lim` read by
 * `-> ((i64 p (funcall lim p)) (< result 10))` became the module helper `m/lim`. A one-field `(record (:a Foo))` is no
 * `(T pred)` either: its field rewritten as a predicate expression, a parameter `Foo` hid the module type `m/Foo`. A type
 * application keeps that scope as well, so a container's element spec still reads a parameter `lim` in `-> (vec (i64 p
 * (funcall lim p)))`, and a container whose element types reach a spec (`xa-mod-ctr-spec-p`) is that type even when the
 * spec reads `result`: as a predicate, `(i64 p (> p (len result)))` had its binder `p` qualified like a module helper.
 */
export function xaModRwRetSig(rawret: unknown, lex: unknown, env: unknown): unknown {
  const typmap = xaModAllTypesEnv(env);
  const fntps = xaNthSafe(11n, env);
  if ((pairp(rawret) &&
    al_truthy(xaProperListP(rawret)) &&
    pairp(tail(rawret)) &&
    (tail(tail(rawret)) === null))) {
    const t0 = head(rawret);
    const p0 = nth(1n, rawret);
    const rlex = xaAvlPut("result", true, lex);
    const resIsTp = (al_bool((!(fntps === null))) && al_bool((!(xaSbHasP("result", fntps) === null))));
    const mentRes = ((resIsTp === null) ? xaRetMentionsResultP(p0) : null);
    if ((pairp(t0) && al_truthy(xaRefRetPredFormP(p0, xaModResultTn(env), fntps)))) {
      return [xaModRwTypeLex(t0, fntps, env, rlex), xaModRwExpr(p0, rlex, env)];
    } else if (al_truthy(xaModRetResultP(t0, p0, env, fntps))) {
      return [xaModRwType(t0, fntps, env), xaModRwExpr(p0, rlex, env)];
    } else if ((pairp(p0) === null)) {
      return xaModRwType(rawret, fntps, env);
    } else if (symbolp(t0)) {
      const ts = stringDowncase(al_str(t0));
      if ((al_truthy(xaXifLenvecRetP(rawret)) ||
        al_truthy(xaStrIn(ts, "values", "fn", "struct", "?", "tuple", "record", "!record")))) {
        return xaModRwTypeLex(
          rawret,
          fntps,
          env,
          (al_truthy(xaStrIn(ts, "values", "?", "record", "!record")) ? rlex : null)
        );
      } else {
        const ar = xaModTypeArity(t0, env);
        if ((((!(ar === null)) && al_equal(ar, 1n) && (mentRes === null)) ||
          (al_truthy(xaStrIn(ts, "list", "vec", "pvec", "!vec", "future", "pid")) &&
            (mentRes === null) &&
            (xaRetPredHeadCtxP(p0, [sym("env"), env]) === null)) ||
          al_truthy(xaModCtrSpecP(rawret, fntps, env)))) {
          return xaModRwTypeLex(rawret, fntps, env, rlex);
        } else {
          return [xaModRwType(t0, fntps, env), xaModRwExpr(p0, rlex, env)];
        }
      }
    } else {
      return [xaModRwType(t0, fntps, env), xaModRwExpr(p0, rlex, env)];
    }
  } else {
    return xaModRwTypeLex(rawret, fntps, env, xaAvlPut("result", true, lex));
  }
}

/**
 * True when the `result` of a two-element `(T result)` return is its predicate rather than a type argument, as
 * alien-eval's `xae-mod-rw-ret-sig` reads it: `T` is a template hole or a symbol heading no wrapper or compound type,
 * and neither a type parameter nor a 0-arity type the module sees is named `result`, the one type a bare `result` can
 * stand for. Qualified as a type, `-> (Port result)` beside an imported `(Result a e)` became `(Port r/result)`.
 */
export function xaModRetResultP(t0: unknown, p0: unknown, env: unknown, tpset: unknown): unknown {
  return (
    symbolp(p0)
      ? (
        al_equal(xaRefLow2(p0), "result")
          ? (
            al_truthy(al_or(
              xaMtpHoleP(t0),
              () => (
                symbolp(t0) &&
                (
                  al_bool((!(t0 === null))) &&
                  al_bool((xaStrIn(xaRefLow(t0), "values", "fn", "function", "struct", "?", "tuple", "record", "!record") === null))
                )
              )
            ))
              ? (
                al_bool((xaSbHasP("result", tpset) === null)) &&
                al_bool((!(al_equal(xaModTypeArity(p0, env), 0n))))
              )
              : null
          )
          : null
      )
      : null
  );
}

/**
 * The type arities `xa-ref-ret-pred-form-p` reads for a module or template return: `result` at arity 0 when a 0-arity
 * type of that name is in scope (`xa-mod-type-arity`), else none. Read with none, a compound-head `((? Port) result)` or
 * `((record ...) result)` beside a 0-arity `Result` compiled as a refinement inside a module, while the same return at
 * top level is the invalid type it spells.
 */
export function xaModResultTn(env: unknown): unknown {
  if (al_equal(xaModTypeArity(sym("result"), env), 0n)) {
    return xaAvlPut("result", 0n, null);
  } else {
    return null;
  }
}

/**
 * Qualifies field type annotations on a `struct`/`defstruct` or ADT variant while preserving generic type parameters.
 * Extra spec elements and an improper tail are kept verbatim, so the field validator still rejects them after expansion.
 */
export function xaModRwStructFields(fields: unknown, tpset: unknown, env: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else if ((!pairp(fields))) {
    return xaRevPrepend(acc, fields);
  } else {
    const sp = head(fields);
    if ((pairp(sp) && pairp(tail(sp)))) {
      return xaModRwStructFields(tail(fields), tpset, env, cons(
        cons(
          head(sp),
          cons(xaModRwTypeLex(nth(1n, sp), tpset, env, xaModFieldLex(sp)), xaModRwFieldTail(sp, env))
        ),
        acc
      ));
    } else {
      return xaModRwStructFields(tail(fields), tpset, env, cons(sp, acc));
    }
  }
}

/**
 * Qualifies ADT variant constructor names with the current module prefix, auto-promotes bare 0-arity type
 * fields in the module's scope before qualifying each variant's field types, and keeps malformed variants
 * and an improper variant tail verbatim for the post-expansion `data` validator.
 */
export function xaModRwDataVars(vars: unknown, curmod: unknown, alltyps: unknown, tpset: unknown, env: unknown, acc: unknown): unknown {
  if ((vars === null)) {
    return reverse(acc);
  } else if ((!pairp(vars))) {
    return xaRevPrepend(acc, vars);
  } else {
    const v = head(vars);
    if (symbolp(v)) {
      const vn = stringDowncase(al_str(v));
      const nv = ((curmod === null) ? v : stringToSymbol((curmod + ("/" + vn))));
      return xaModRwDataVars(tail(vars), curmod, alltyps, tpset, env, cons(nv, acc));
    } else if (pairp(v)) {
      const vn = stringDowncase(al_str(head(v)));
      const nv = ((curmod === null) ? head(v) : stringToSymbol((curmod + ("/" + vn))));
      const fspecs = xaMacRewriteFieldsTypePromote(tail(v), alltyps, tpset, null);
      const rfs = xaModRwStructFields(fspecs, tpset, env, null);
      return xaModRwDataVars(tail(vars), curmod, alltyps, tpset, env, cons(cons(nv, rfs), acc));
    } else {
      return xaModRwDataVars(tail(vars), curmod, alltyps, tpset, env, cons(v, acc));
    }
  }
}

/** Qualifies a top-level `struct`/`data` header symbol (or generic `(Name T...)` head) with the current module prefix. */
export function xaModRwTopHdr(hdr: unknown, curmod: unknown): unknown {
  if ((curmod === null)) {
    return hdr;
  } else if (symbolp(hdr)) {
    return stringToSymbol((curmod + ("/" + stringDowncase(al_str(hdr)))));
  } else {
    return cons(stringToSymbol((curmod + ("/" + stringDowncase(al_str(head(hdr)))))), tail(hdr));
  }
}

/** Attaches a function-scoped type-parameter set to slot 11 of a module rewrite environment so `tparams` stay unprefixed. */
export function xaModEnvWithTpset(env: unknown, tpset: unknown): unknown {
  return [
    xaNthSafe(0n, env),
    xaNthSafe(1n, env),
    xaNthSafe(2n, env),
    xaNthSafe(3n, env),
    xaNthSafe(4n, env),
    xaNthSafe(5n, env),
    xaNthSafe(6n, env),
    xaNthSafe(7n, env),
    xaNthSafe(8n, env),
    xaNthSafe(9n, env),
    xaNthSafe(10n, env),
    tpset,
    xaNthSafe(12n, env),
    xaNthSafe(13n, env)
  ];
}

/**
 * Resolves the trait names of one `(a Ord ...)` constrained type parameter of a `def` header in the module's
 * scope, so a generic constrained by a module trait names the one canonical trait `m/Ord`.
 */
export function xaModRwHdrTnames(ts: unknown, env: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return reverse(acc);
  } else if ((!pairp(ts))) {
    return xaRevPrepend(acc, ts);
  } else {
    return xaModRwHdrTnames(tail(ts), env, cons((symbolp(head(ts)) ? xaModRwSym(head(ts), null, null, env) : head(ts)), acc));
  }
}

/** Resolves the trait constraints of one header type parameter, leaving a plain or malformed one untouched. */
export function xaModRwHdrTcon(p: unknown, env: unknown): unknown {
  if ((pairp(p) && al_truthy(xaProperListP(p)) && symbolp(head(p)) && pairp(tail(p)))) {
    return cons(head(p), xaModRwHdrTnames(tail(p), env, null));
  } else {
    return p;
  }
}

/** Resolves every trait constraint of a `(f (a Ord) !e)` generic header; a plain `f` header has none. */
export function xaModRwHdrTcons(ps: unknown, env: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if ((!pairp(ps))) {
    return xaRevPrepend(acc, ps);
  } else if (al_truthy(xaTrmpKwP(head(ps)))) {
    return xaRevPrepend(
      acc,
      cons(
        head(ps),
        xaModRwWhereCons(tail(ps), xaModPimplTpSet(reverse(acc), xaNthSafe(11n, env)), env, null)
      )
    );
  } else {
    return xaModRwHdrTcons(tail(ps), env, cons(xaModRwHdrTcon(head(ps), env), acc));
  }
}

/**
 * Resolves the Wave-T15 `:where` constraints of a generic header in the module's scope: each trait name, and
 * the associated type names and types of their arguments, with the header's own type parameters `tpset` kept.
 */
export function xaModRwWhereCons(cs: unknown, tpset: unknown, env: unknown, acc: unknown): unknown {
  if ((pairp(cs) === null)) {
    return reverse(acc);
  } else {
    const c = head(cs);
    return xaModRwWhereCons(tail(cs), tpset, env, cons(
      (al_truthy(xaTrmpEqConP(c)) ? cons(head(c), xaModRwTypeAll(tail(c), tpset, env, null)) : ((pairp(c) && al_truthy(xaProperListP(c)) && symbolp(head(c)) && (!(head(c) === null))) ? cons(xaModRwSym(head(c), null, null, env), xaModRwTypeAll(tail(c), tpset, env, null)) : c)),
      acc
    ));
  }
}

/** Qualifies every type of a list in the module's scope. */
export function xaModRwTypeAll(ts: unknown, tpset: unknown, env: unknown, acc: unknown): unknown {
  if ((pairp(ts) === null)) {
    return reverse(acc);
  } else {
    return xaModRwTypeAll(tail(ts), tpset, env, cons(xaModRwType(head(ts), tpset, env), acc));
  }
}

/** Resolves the trait constraints of a definition header before it is qualified. */
export function xaModRwDefHdrCons(hdr: unknown, env: unknown): unknown {
  if ((pairp(hdr) && al_truthy(xaProperListP(hdr)) && symbolp(head(hdr)))) {
    return cons(head(hdr), xaModRwHdrTcons(tail(hdr), env, null));
  } else {
    return hdr;
  }
}

/**
 * Rewrites a `def`/`defun` form: qualifies its name, marks non-exported module defs `defun-local`, and
 * qualifies signature/body.
 */
export function xaModRwDefForm(f: unknown, env: unknown): unknown {
  const curmod = nth(0n, env);
  const hn = stringDowncase(al_str(head(f)));
  const hdr = nth(1n, f);
  const isgen = pairp(hdr);
  const hinfo = (al_truthy(isgen) ? xaParseFnHdr(hdr, "Function error") : null);
  const lowfn = (al_truthy(isgen) ? nth(0n, hinfo) : stringDowncase(al_str(hdr)));
  const nhdr = xaModRwTopHdr(xaModRwDefHdrCons(hdr, env), curmod);
  const env1 = (al_truthy(isgen) ? xaModEnvWithTpset(env, xaStrListToAvl(nth(2n, hinfo), null)) : env);
  const expmap = ((curmod === null) ? null : nth(0n, tail(xaAvlGet(curmod, nth(6n, env)))));
  const isloc = (
    al_equal(hn, "def-") ||
    (
      al_equal(hn, "defun-local") ||
      (al_bool((!(curmod === null))) && al_bool((xaSbHasP(lowfn, expmap) === null)))
    )
  );
  const outhd = (al_truthy(isloc) ? sym("defun-local") : sym("defun"));
  const pr = xaModRwParams(nth(2n, f), null, env1);
  const nparams = nth(0n, pr);
  const lex0 = nth(1n, pr);
  const sig = xaSplitDefunSig(tail(tail(tail(f))));
  const hasret = nth(0n, sig);
  const nret = (al_truthy(hasret) ? xaModRwRetSig(nth(1n, sig), lex0, env1) : null);
  const hascap = nth(2n, sig);
  const rawcap = nth(3n, sig);
  const nbody = xaModRwContractsBody(nth(4n, sig), lex0, env1, null);
  const withcap = (al_truthy(hascap) ? cons(rawcap, nbody) : nbody);
  const nrest = (al_truthy(hasret) ? cons(sym("->"), cons(nret, withcap)) : withcap);
  return cons(outhd, cons(nhdr, cons(nparams, nrest)));
}

/** Copies module type-arity entries into a temporary `__typ_decl:` AVL table for `xa-mac-struct-fields-in-with`. */
export function xaModPutTdecls(ks: unknown, typmap: unknown, stbl: unknown): unknown {
  if ((ks === null)) {
    return stbl;
  } else {
    const k = head(ks);
    const thit = xaAvlGet(k, typmap);
    const ar = ((thit === null) ? 0n : tail(thit));
    return xaModPutTdecls(tail(ks), typmap, xaAvlPut(("__typ_decl:" + k), [true, ar, null], stbl));
  }
}

/** Collects `defmacro` parameter names (including dotted rest args, ignoring `&rest`) into the macro's lexical scope. */
export function xaModMacParamLex(ps: unknown, lex: unknown): unknown {
  if ((ps === null)) {
    return lex;
  } else if (symbolp(ps)) {
    return xaAvlPut(stringDowncase(al_str(ps)), true, lex);
  } else if (pairp(ps)) {
    const p = head(ps);
    if ((symbolp(p) && (al_equal(stringDowncase(al_str(p)), "&rest") === null))) {
      return xaModMacParamLex(tail(ps), xaAvlPut(stringDowncase(al_str(p)), true, lex));
    } else {
      return xaModMacParamLex(tail(ps), lex);
    }
  } else {
    return lex;
  }
}

/** the same environment in macro-time mode: templates are qualified and flowing helpers are called through their copies */
export function xaModEnvMt(env: unknown): unknown {
  return [
    nth(0n, env),
    nth(1n, env),
    nth(2n, env),
    nth(3n, env),
    nth(4n, env),
    nth(5n, env),
    nth(6n, env),
    true,
    nth(8n, env),
    nth(9n, env),
    nth(10n, env),
    xaNthSafe(11n, env),
    xaNthSafe(12n, env),
    xaNthSafe(13n, env)
  ];
}

/** names of the module's function definitions that some flowing position names (they get a macro-time copy) */
export function xaMflCopyset(forms: unknown, fv: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return acc;
  } else {
    const f = head(forms);
    const fn0 = ((pairp(f) && pairp(tail(f))) ? xaDefHdrName(nth(1n, f)) : null);
    return xaMflCopyset(tail(forms), fv, (
      (pairp(f) &&
        symbolp(head(f)) &&
        (!(fn0 === null)) &&
        pairp(tail(tail(f))) &&
        al_truthy((() => {
          const hn = stringDowncase(al_str(head(f)));
          return (
            al_equal(hn, "def") ||
            (al_equal(hn, "defun") || (al_equal(hn, "def-") || al_equal(hn, "defun-local")))
          );
        })()) &&
        (!(xaSbHasP(stringDowncase(al_str(fn0)), fv) === null)))
        ? xaAvlPut(stringDowncase(al_str(fn0)), true, acc)
        : acc
    ));
  }
}

/** the macro-time copy of a flowing helper definition: same source, qualified templates, copy-calling, fresh name */
export function xaModRwDefCopy(f: unknown, env: unknown): unknown {
  const curmod = nth(0n, env);
  const hdr = nth(1n, f);
  const fn0 = xaDefHdrName(hdr);
  const lowfn = ((fn0 === null) ? "" : stringDowncase(al_str(fn0)));
  if (((!(curmod === null)) && (!(fn0 === null)) && (!(xaSbHasP(lowfn, nth(10n, env)) === null)))) {
    const mhsym = stringToSymbol(("__xa_mh_" + lowfn));
    const mhhdr = (pairp(hdr) ? cons(mhsym, tail(hdr)) : mhsym);
    const cf = xaModRwDefForm(cons(head(f), cons(mhhdr, tail(tail(f)))), xaModEnvMt(env));
    return cons(sym("defun-local"), tail(cf));
  } else {
    return null;
  }
}

/** Qualifies a `defmacro` name and rewrites its body in macro-time hygiene mode (`xa-mod-env-mt`). */
export function xaModRwDefmacroForm(f: unknown, env: unknown): unknown {
  if (((xaProperListP(f) === null) || (xaListLen(f) < 4n) || (symbolp(nth(1n, f)) === null))) {
    throw new Error("Malformed defmacro: expected (defmacro name (params...) body...)");
  } else {
    const curmod = nth(0n, env);
    const fnm = nth(1n, f);
    const lowfn = stringDowncase(al_str(fnm));
    const nfnm = ((curmod === null) ? fnm : stringToSymbol((curmod + ("/" + lowfn))));
    const ps = nth(2n, f);
    const lex0 = xaModMacParamLex(ps, null);
    const env2 = (
      ((curmod === null) && (nth(4n, env) === null) && (nth(5n, env) === null))
        ? env
        : xaModEnvMt(env)
    );
    const nbody = xaModRwExprsRev(tail(tail(tail(f))), lex0, env2, null);
    return cons(sym("defmacro"), cons(nfnm, cons(ps, nbody)));
  }
}

/**
 * Qualifies the name a `trait` declaration binds inside a module (`Ord` -> `m/Ord`). A declared name is a
 * binder, never a reference, so a `/` written by hand is rejected with the trait pass's own diagnostic: a
 * qualified binder would otherwise claim a name another module owns.
 */
export function xaModRwTraitName(s: unknown, curmod: unknown): unknown {
  const nm = stringDowncase(al_str(s));
  if ((stringFind(nm, "/", 0n) >= 0n)) {
    throw new Error(("Trait error: invalid trait name " + nm));
  } else if ((curmod === null)) {
    return stringToSymbol(nm);
  } else {
    return stringToSymbol((curmod + ("/" + nm)));
  }
}

/**
 * Qualifies a method name a `trait` or `impl` block declares inside a module (`cmp` -> `m/cmp`). An impl of
 * another module's trait defines its methods under the module writing it, which is what keeps each impl body
 * with the privacy of its own module; a `/` written by hand is rejected as in a trait declaration.
 */
export function xaModRwMethodName(s: unknown, curmod: unknown, tdisp: unknown): unknown {
  const nm = stringDowncase(al_str(s));
  if ((stringFind(nm, "/", 0n) >= 0n)) {
    throw new Error(("Trait error: invalid method name " + (nm + (" in trait " + tdisp))));
  } else if ((curmod === null)) {
    return stringToSymbol(nm);
  } else {
    return stringToSymbol((curmod + ("/" + nm)));
  }
}

/**
 * Collects the type-parameter names of a `(Name a)` trait header into a lexical set, so the trait's own type
 * parameter stays unqualified in every method signature.
 */
export function xaModTpSet(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return acc;
  } else {
    return xaModTpSet(tail(ps), (symbolp(head(ps)) ? xaAvlPut(stringDowncase(al_str(head(ps))), true, acc) : acc));
  }
}

/**
 * Qualifies the `requires` / `ensures` / `decreases` clauses that may follow a trait method's signature (no body
 * follows them, so unlike a function's contracts every remaining clause is one).
 */
export function xaModRwTraitCtrs(cs: unknown, lex: unknown, env: unknown, acc: unknown): unknown {
  if ((pairp(cs) === null)) {
    return reverse(acc);
  } else {
    const c = head(cs);
    if ((pairp(c) && symbolp(head(c)) && al_truthy(xaProperListP(c)))) {
      const elex = (al_equal(stringDowncase(al_str(head(c))), "ensures") ? xaAvlPut("result", true, lex) : lex);
      return xaModRwTraitCtrs(tail(cs), lex, env, cons(cons(head(c), xaModRwExprs(tail(c), elex, env)), acc));
    } else {
      return xaModRwTraitCtrs(tail(cs), lex, env, cons(c, acc));
    }
  }
}

/**
 * Qualifies the `-> R [!eff] [contracts ...]` tail of one trait method signature, leaving a malformed tail for
 * the trait validator to report. The return goes through `xa-mod-rw-ret-sig`, as an impl method's does: read as a
 * plain type, a `-> (i64 (pos-p result))` return left `pos-p` bare while the impl's became `m/pos-p`, and every
 * impl was rejected for returning a different type.
 */
export function xaModRwTraitMsig(rest: unknown, lex: unknown, env: unknown): unknown {
  if (((
    pairp(rest) &&
    (symbolp(head(rest)) && (al_equal(al_str(head(rest)), "->") && pairp(tail(rest))))
  ) === null)) {
    return rest;
  } else {
    const nret = xaModRwRetSig(nth(1n, rest), lex, env);
    const tail_2 = tail(tail(rest));
    const has = (pairp(tail_2) ? xaTrCapSpecP(head(tail_2)) : null);
    const ctrs = xaModRwTraitCtrs((al_truthy(has) ? tail(tail_2) : tail_2), lex, env, null);
    const wcap = (al_truthy(has) ? cons(head(tail_2), ctrs) : ctrs);
    return cons(head(rest), cons(nret, wcap));
  }
}

/**
 * Qualifies one `(m ((x a) ...) -> R ...)` trait method declaration: its name becomes a member of the enclosing
 * module and every type and contract expression is resolved in the module's scope. A Wave-T11 default method
 * `(def le ((x a) (y a)) -> bool ...)` is qualified like an impl method, so the module prefix lands on the
 * method name (`m/le`, a real exported member) and never on the `def` keyword that heads the entry.
 */
export function xaModRwTraitMethod(m: unknown, curmod: unknown, tpset: unknown, env: unknown, tdisp: unknown): unknown {
  if ((xaTrChkTraitEntry(m, tdisp) === null)) {
    return m;
  } else if (al_truthy(xaModTraitDefEntryP(m))) {
    return xaModRwImplMethod(m, curmod, xaModEnvWithTpset(env, tpset), tdisp);
  } else if (((
    pairp(m)
      ? (
        symbolp(head(m))
          ? ((!(head(m) === null)) ? (al_truthy(xaProperListP(m)) ? pairp(tail(m)) : null) : null)
          : null
      )
      : null
  ) === null)) {
    return m;
  } else {
    const nm = xaModRwMethodName(head(m), curmod, tdisp);
    const env1 = xaModEnvWithTpset(env, tpset);
    const pr = xaModRwParams(nth(1n, m), null, env1);
    const nsig = xaModRwTraitMsig(tail(tail(m)), nth(1n, pr), env1);
    return cons(nm, cons(nth(0n, pr), nsig));
  }
}

/**
 * Qualifies every method declaration of one trait, parsing an optional `:super <spec>` clause rather than
 * mistaking the keyword's spec for a method declaration. The spec's trait names resolve in the module's own
 * scope, so `:super (Eq a)` written inside `(module m ...)` becomes `:super (m/Eq a)` and `:super (m1/Eq a)`
 * keeps the one canonical identity of the imported trait; `((Eq a) (Show a))` resolves each entry. Neither the
 * `:super` keyword nor any entry of its spec is ever qualified as a trait method.
 */
export function xaModRwTraitMethods(ms: unknown, curmod: unknown, tpset: unknown, env: unknown, tdisp: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return reverse(acc);
  } else if ((al_truthy(xaTrSuperKwP(head(ms))) && pairp(tail(ms)))) {
    return xaModRwTraitMethods(tail(tail(ms)), curmod, tpset, env, tdisp, cons(xaModRwSuperSpec(nth(1n, ms), env), cons(head(ms), acc)));
  } else if (al_truthy(xaTrmpAssocEntryP(head(ms)))) {
    return xaModRwTraitMethods(tail(ms), curmod, tpset, env, tdisp, cons(xaModRwAssocDecl(head(ms), curmod, env, tdisp), acc));
  } else {
    return xaModRwTraitMethods(tail(ms), curmod, tpset, env, tdisp, cons(xaModRwTraitMethod(head(ms), curmod, tpset, env, tdisp), acc));
  }
}

/**
 * Resolves the trait names of a `:super` clause spec in the module's scope. A single `(Eq a)` entry and the
 * `((Eq a) (Show a))` list of several are told apart exactly as `xa-tr-split-super` tells them apart, by
 * whether the spec's first element is the trait name or a nested entry; a malformed spec is left for the
 * trait validator to report.
 */
export function xaModRwSuperSpec(spec: unknown, env: unknown): unknown {
  if (((pairp(spec) ? xaProperListP(spec) : null) === null)) {
    return spec;
  } else if (symbolp(head(spec))) {
    return xaModRwSuperEntry(spec, env);
  } else {
    return xaModRwSuperList(spec, env, null);
  }
}

/** Resolves each entry of a multi-supertrait `:super` spec. */
export function xaModRwSuperList(es: unknown, env: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return reverse(acc);
  } else if ((!pairp(es))) {
    return xaRevPrepend(acc, es);
  } else {
    return xaModRwSuperList(tail(es), env, cons(xaModRwSuperEntry(head(es), env), acc));
  }
}

/**
 * Resolves one `(Super a)` entry of a `:super` clause: only the trait name is qualified, the declaring trait's
 * own type parameter stays exactly as written.
 */
export function xaModRwSuperEntry(e: unknown, env: unknown): unknown {
  if ((pairp(e) && al_truthy(xaProperListP(e)) && symbolp(head(e)) && (!(head(e) === null)))) {
    return cons(xaModRwSym(head(e), null, null, env), tail(e));
  } else {
    return e;
  }
}

/**
 * Qualifies a `(trait (Name a) ...)` declaration written inside `(module m ...)`: the trait becomes `m/Name` and
 * each method `m/<method>`, the names an importer of `m` reaches them by, so a trait is exported, kept private
 * and aliased exactly as a struct or a function of the same module is.
 */
export function xaModRwTraitForm(f: unknown, env: unknown): unknown {
  const curmod = nth(0n, env);
  const hdr = (pairp(tail(f)) ? nth(1n, f) : null);
  const _sh = (
    (al_truthy(xaProperListP(f)) &&
      pairp(hdr) &&
      al_truthy(xaProperListP(hdr)) &&
      symbolp(head(hdr)))
      ? true
      : (() => { throw new Error("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)"); })()
  );
  const tdisp = stringDowncase(al_str(head(hdr)));
  const nname = xaModRwTraitName(head(hdr), curmod);
  const tpset = xaModTpSet(tail(hdr), null);
  const nms = xaModRwTraitMethods(tail(tail(f)), curmod, tpset, env, tdisp, null);
  return cons(head(f), cons(cons(nname, tail(hdr)), nms));
}

/**
 * Qualifies one `(def method ((x T) ...) -> R body)` of an impl block: the method name is qualified by the
 * module writing the impl, and its signature, contracts and body are resolved in that module's scope.
 */
export function xaModRwImplMethod(d: unknown, curmod: unknown, env: unknown, tdisp: unknown): unknown {
  if (((
    pairp(d)
      ? (
        symbolp(head(d))
          ? (
            al_truthy(xaProperListP(d))
              ? (
                al_truthy(xaStrIn(stringDowncase(al_str(head(d))), "def", "defun", "def-", "defun-local"))
                  ? (
                    pairp(tail(d)) &&
                    (symbolp(nth(1n, d)) && (al_bool((!(nth(1n, d) === null))) && pairp(tail(tail(d)))))
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  ) === null)) {
    return d;
  } else {
    const nm = xaModRwMethodName(nth(1n, d), curmod, tdisp);
    const pr = xaModRwParams(nth(2n, d), null, env);
    const lex = nth(1n, pr);
    const sig = xaSplitDefunSig(tail(tail(tail(d))));
    const hasret = nth(0n, sig);
    const nret = (al_truthy(hasret) ? xaModRwRetSig(nth(1n, sig), lex, env) : null);
    const hascap = nth(2n, sig);
    const nbody = xaModRwContractsBody(nth(4n, sig), lex, env, null);
    const withcap = (al_truthy(hascap) ? cons(nth(3n, sig), nbody) : nbody);
    const nrest = (al_truthy(hasret) ? cons(sym("->"), cons(nret, withcap)) : withcap);
    return cons(head(d), cons(nm, cons(nth(0n, pr), nrest)));
  }
}

/** Qualifies every method of one impl block. */
export function xaModRwImplMethods(ds: unknown, curmod: unknown, env: unknown, tdisp: unknown, acc: unknown): unknown {
  if ((pairp(ds) === null)) {
    return reverse(acc);
  } else {
    return xaModRwImplMethods(tail(ds), curmod, env, tdisp, cons(
      (
        al_truthy(xaTrmpAssocEntryP(head(ds)))
          ? xaModRwAssocBind(head(ds), env)
          : xaModRwImplMethod(head(ds), curmod, env, tdisp)
      ),
      acc
    ));
  }
}

/**
 * Qualifies a trait's `(:type Name Bound ...)` entry inside a module: the name becomes the member `m/Name` (the
 * spelling the module's type scope resolves `Name` to) and each bound resolves as a trait.
 */
export function xaModRwAssocDecl(e: unknown, curmod: unknown, env: unknown, tdisp: unknown): unknown {
  if ((al_truthy(xaProperListP(e)) &&
    pairp(tail(e)) &&
    symbolp(nth(1n, e)) &&
    (!(nth(1n, e) === null)))) {
    return cons(
      head(e),
      cons(xaModRwMethodName(nth(1n, e), curmod, tdisp), xaModRwHdrTnames(tail(tail(e)), env, null))
    );
  } else {
    return e;
  }
}

/**
 * Qualifies an impl's `(:type Name T)` binding: the name resolves as a type-scope member, `T` as a type (the
 * impl's own type parameters are already in the environment's type-parameter scope).
 */
export function xaModRwAssocBind(e: unknown, env: unknown): unknown {
  if ((al_truthy(xaProperListP(e)) &&
    al_equal(xaListLen(e), 3n) &&
    symbolp(nth(1n, e)) &&
    (!(nth(1n, e) === null)))) {
    return [
      head(e),
      xaModRwSym(nth(1n, e), xaNthSafe(11n, env), true, env),
      xaModRwType(nth(2n, e), xaNthSafe(11n, env), env)
    ];
  } else {
    return e;
  }
}

/**
 * Qualifies an `(impl ...)` declaration, concrete or parameterized. The two spellings are told apart by the
 * one shared predicate Pass A uses (`xa-tr-pimpl-form-p`), so module flattening and trait lowering can never
 * disagree about which shape a form has.
 */
export function xaModRwImplForm(f: unknown, env: unknown): unknown {
  if (al_truthy(xaTrPimplFormP(f))) {
    return xaModRwPimplForm(f, env);
  } else {
    return xaModRwCimplForm(f, env);
  }
}

/**
 * Qualifies a concrete `(impl (Trait Type) ...)` declaration: the trait name resolves through the module's own
 * declarations and imports to the one canonical identity `m/Trait` (rejecting a trait module `m` keeps private),
 * and the target type through the same type scope every signature uses, so one `(trait, type)` pair names one
 * impl across the whole program wherever either side was declared.
 */
export function xaModRwCimplForm(f: unknown, env: unknown): unknown {
  const curmod = nth(0n, env);
  const hdr = (pairp(tail(f)) ? nth(1n, f) : null);
  const _sh = (
    (al_truthy(xaProperListP(f)) &&
      pairp(hdr) &&
      al_truthy(xaProperListP(hdr)) &&
      symbolp(head(hdr)) &&
      pairp(tail(hdr)))
      ? true
      : (() => { throw new Error("Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)"); })()
  );
  const tdisp = stringDowncase(al_str(head(hdr)));
  const ntr = xaModRwSym(head(hdr), null, null, env);
  const ntys = xaModRwTypeAll(tail(hdr), null, env, null);
  const nds = xaModRwImplMethods(tail(tail(f)), curmod, env, tdisp, null);
  return cons(head(f), cons(cons(ntr, ntys), nds));
}

/**
 * Qualifies a parameterized `(impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)` declaration, the
 * bare `(impl (a) ...)` spelling of an unconstrained parameter included. The impl's own type parameters are
 * put in scope first, so they stay unqualified in the target type and in every method signature, while each
 * constraint trait, the header trait and the target constructor resolve exactly as in a concrete impl. Before
 * Wave-T11 this form fell into the concrete shape check and failed any program that declared a module.
 */
export function xaModRwPimplForm(f: unknown, env: unknown): unknown {
  const curmod = nth(0n, env);
  const tpsraw = nth(1n, f);
  const hdr = nth(2n, f);
  const _sh = (
    (al_truthy(xaProperListP(f)) &&
      al_truthy(xaProperListP(tpsraw)) &&
      al_truthy(xaProperListP(hdr)) &&
      symbolp(head(hdr)) &&
      pairp(tail(hdr)))
      ? true
      : (() => { throw new Error("Impl error: expected (impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)"); })()
  );
  const tpset = xaModPimplTpSet(tpsraw, xaNthSafe(11n, env));
  const env1 = xaModEnvWithTpset(env, tpset);
  const tdisp = stringDowncase(al_str(head(hdr)));
  const ntps = xaModRwPimplTps(tpsraw, env, null);
  const ntr = xaModRwSym(head(hdr), null, null, env);
  const ntys = xaModRwTypeAll(tail(hdr), tpset, env1, null);
  const nds = xaModRwImplMethods(tail(tail(tail(f))), curmod, env1, tdisp, null);
  return cons(head(f), cons(ntps, cons(cons(ntr, ntys), nds)));
}

/**
 * Collects the type-parameter names a parameterized impl declares, the bare `a` and the constrained
 * `(a Trait ...)` spellings alike, onto the enclosing type-parameter scope.
 */
export function xaModPimplTpSet(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return acc;
  } else {
    return xaModPimplTpSet(tail(ps), (() => {
      const p = head(ps);
      if ((symbolp(p) && (!(p === null)))) {
        return xaAvlPut(stringDowncase(al_str(p)), true, acc);
      } else if ((pairp(p) && symbolp(head(p)) && (!(head(p) === null)))) {
        return xaAvlPut(stringDowncase(al_str(head(p))), true, acc);
      } else {
        return acc;
      }
    })());
  }
}

/**
 * Resolves the trait names constraining each type parameter of a parameterized impl through the module's
 * scope (and the `:where` constraints after a keyword, as in a generic header), leaving a bare or malformed
 * parameter for the trait validator to report.
 */
export function xaModRwPimplTps(ps: unknown, env: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if ((!pairp(ps))) {
    return xaRevPrepend(acc, ps);
  } else if (al_truthy(xaTrmpKwP(head(ps)))) {
    return xaRevPrepend(
      acc,
      cons(
        head(ps),
        xaModRwWhereCons(tail(ps), xaModPimplTpSet(reverse(acc), xaNthSafe(11n, env)), env, null)
      )
    );
  } else {
    return xaModRwPimplTps(tail(ps), env, cons(xaModRwHdrTcon(head(ps), env), acc));
  }
}

/**
 * Explicit-stack Pass 2 of module expansion returning `(rewritten-forms . top-unqual)`: flattens `module` bodies,
 * processes `import`s, emits helper copies, and qualifies forms while preserving top-level unqualified imports.
 */
export function xaModRwTopListU(globalDecls: unknown, partial: unknown, forms: unknown, env: unknown, stk: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    if ((stk === null)) {
      return cons(reverse(acc), nth(4n, env));
    } else {
      const top = head(stk);
      return xaModRwTopListU(globalDecls, partial, tail(top), head(top), tail(stk), acc);
    }
  } else {
    const f = head(forms);
    const curmod = nth(0n, env);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "module")) {
        const mname = stringDowncase(al_str(nth(1n, f)));
        const mrec = tail(xaAvlGet(mname, nth(6n, env)));
        const mfl = xaMflModule(tail(tail(f)));
        const menv = [
          mname,
          nth(1n, mrec),
          nth(2n, mrec),
          nth(3n, mrec),
          null,
          null,
          nth(6n, env),
          null,
          tail(mfl),
          head(mfl),
          ((head(mfl) === null) ? null : xaMflCopyset(tail(tail(f)), head(mfl), null)),
          null,
          xaNthSafe(12n, env),
          xaNthSafe(13n, env)
        ];
        return xaModRwTopListU(globalDecls, partial, tail(tail(f)), menv, cons(cons(env, tail(forms)), stk), acc);
      } else if (al_equal(hn, "import")) {
        const res = xaModProcessImport(f, curmod, nth(1n, env), nth(4n, env), nth(5n, env), nth(6n, env), partial);
        const nenv = [
          curmod,
          nth(1n, env),
          nth(2n, env),
          nth(3n, env),
          head(res),
          tail(res),
          nth(6n, env),
          null,
          nth(8n, env),
          nth(9n, env),
          nth(10n, env),
          xaNthSafe(11n, env),
          xaNthSafe(12n, env),
          xaNthSafe(13n, env)
        ];
        return xaModRwTopListU(globalDecls, partial, tail(forms), nenv, stk, acc);
      } else if (al_equal(hn, "export")) {
        if ((curmod === null)) {
          return xaModRwTopListU(globalDecls, partial, tail(forms), env, stk, cons(f, acc));
        } else {
          return xaModRwTopListU(globalDecls, partial, tail(forms), env, stk, acc);
        }
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local"))) {
        const cp = xaModRwDefCopy(f, env);
        return xaModRwTopListU(globalDecls, partial, tail(forms), env, stk, (
          (cp === null)
            ? cons(xaModRwDefForm(f, env), acc)
            : cons(cp, cons(xaModRwDefForm(f, env), acc))
        ));
      } else if (al_equal(hn, "trait")) {
        return xaModRwTopListU(globalDecls, partial, tail(forms), env, stk, cons(xaModRwTraitForm(f, env), acc));
      } else if (al_equal(hn, "impl")) {
        return xaModRwTopListU(globalDecls, partial, tail(forms), env, stk, cons(xaModRwImplForm(f, env), acc));
      } else if (al_equal(hn, "defmacro")) {
        return xaModRwTopListU(globalDecls, partial, tail(forms), env, stk, cons(xaModRwDefmacroForm(f, env), acc));
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Struct error");
        const _pchk = (
          al_truthy(xaProperListP(f))
            ? true
            : (() => { throw new Error("Struct error: malformed struct form"); })()
        );
        const tpset = xaStrListToAvl(nth(2n, hinfo), null);
        const alltypmap = xaModAllTypesEnv(env);
        const alltyps = xaModPutTdecls(xaAvlKeysStk([alltypmap], null), alltypmap, xaAvlPut("__all_tparams", tpset, globalDecls));
        const fields0 = xaMacStructFieldsInWith(f, alltyps, tpset);
        const fields = xaMacRewriteFieldsTypePromote(fields0, alltyps, tpset, null);
        const qname = ((curmod === null) ? nth(0n, hinfo) : (curmod + ("/" + nth(0n, hinfo))));
        const _fchk = xaMacValidateFields(fields, "Struct error", qname, null);
        const nhdr = xaModRwTopHdr(nth(1n, f), curmod);
        const nfs = xaModRwStructFields(fields, tpset, env, null);
        return xaModRwTopListU(globalDecls, partial, tail(forms), env, stk, cons(cons(head(f), cons(nhdr, nfs)), acc));
      } else if (al_equal(hn, "data")) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Data error");
        const tpset = xaStrListToAvl(nth(2n, hinfo), null);
        const alltypmap = xaModAllTypesEnv(env);
        const alltyps = xaModPutTdecls(xaAvlKeysStk([alltypmap], null), alltypmap, xaAvlPut("__all_tparams", tpset, globalDecls));
        const nhdr = xaModRwTopHdr(nth(1n, f), curmod);
        const nvs = xaModRwDataVars(tail(tail(f)), curmod, alltyps, tpset, env, null);
        return xaModRwTopListU(globalDecls, partial, tail(forms), env, stk, cons(cons(sym("data"), cons(nhdr, nvs)), acc));
      } else if (al_equal(hn, "type")) {
        if (((xaProperListP(f) === null) || (!(al_equal(xaListLen(f), 3n))))) {
          throw new Error("Type error: expected (type Name Target)");
        } else {
          const hinfo = xaParseTypeHdr(nth(1n, f), "Type error");
          const tpset = xaStrListToAvl(nth(2n, hinfo), null);
          const nhdr = xaModRwTopHdr(nth(1n, f), curmod);
          const ntgt = xaModRwType(nth(2n, f), tpset, env);
          return xaModRwTopListU(globalDecls, partial, tail(forms), env, stk, cons([sym("type"), nhdr, ntgt], acc));
        }
      } else {
        const nf = xaModRwExpr(f, null, env);
        const outf = ((curmod === null) ? nf : [sym("__xa_mod_top"), curmod, nf]);
        return xaModRwTopListU(globalDecls, partial, tail(forms), env, stk, cons(outf, acc));
      }
    } else {
      const nf = xaModRwExpr(f, null, env);
      const outf = ((curmod === null) ? nf : [sym("__xa_mod_top"), curmod, nf]);
      return xaModRwTopListU(globalDecls, partial, tail(forms), env, stk, cons(outf, acc));
    }
  }
}

/** Records every non-exported `mod/name` symbol of one module into the module-privacy map. */
export function xaModPrivKeysLoop(ks: unknown, mname: unknown, expmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const d = head(ks);
    const nacc = ((xaSbHasP(d, expmap) === null) ? xaAvlPut((mname + ("/" + d)), mname, acc) : acc);
    return xaModPrivKeysLoop(tail(ks), mname, expmap, nacc);
  }
}

/** Builds the whole-program privacy map (`mod/name -> owning-mod`) across all declared modules. */
export function xaModBuildPrivmapLoop(mnames: unknown, modmap: unknown, acc: unknown): unknown {
  if ((mnames === null)) {
    return acc;
  } else {
    const mname = head(mnames);
    const mrec = tail(xaAvlGet(mname, modmap));
    const expmap = nth(0n, mrec);
    const defmap = nth(1n, mrec);
    const nacc = xaModPrivKeysLoop(xaAvlKeysStk([defmap], null), mname, expmap, acc);
    return xaModBuildPrivmapLoop(tail(mnames), modmap, nacc);
  }
}

/** Increments the authorized definition count for a module-qualified `fn:`/`mac:`/`typ:` key. */
export function xaModAcInc(key: unknown, acc: unknown): unknown {
  const hit = xaAvlGet(key, acc);
  return xaAvlPut(key, ((hit === null) ? 1n : (tail(hit) + 1n)), acc);
}

/** Increments authorized definition counts for a list of generated symbol keys. */
export function xaModAcIncList(keys: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return acc;
  } else {
    return xaModAcIncList(tail(keys), xaModAcInc(head(keys), acc));
  }
}

/**
 * Consumes one authorized slot for a module-qualified definition, failing if user/macro code forged an
 * unauthorized `mod/name` def.
 */
export function xaModAcConsume(key: unknown, acc: unknown): unknown {
  const hit = xaAvlGet(key, acc);
  if (((hit === null) || (tail(hit) <= 0n))) {
    return cons(null, acc);
  } else {
    return cons(true, xaAvlPut(key, (tail(hit) - 1n), acc));
  }
}

/**
 * Generates authorized `fn:` keys for a module-qualified struct's `<name>-<field>` and `<name>-with-<field>` functions
 * (an improper tail is skipped: the expanded declaration is rejected later by the field validator).
 */
export function xaModStructFieldKeys(sname: unknown, fields: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return acc;
  } else {
    const fnm = stringDowncase(al_str(xaMacFieldName(head(fields))));
    return xaModStructFieldKeys(sname, tail(fields), cons(("fn:" + (sname + ("-" + fnm))), cons(("fn:" + (sname + ("-with-" + fnm))), acc)));
  }
}

/** Generates the complete list of authorized `fn:` keys (`make-*`, `*-p`, accessors/updaters) for a module struct. */
export function xaModStructGenKeys(sname: unknown, fields: unknown): unknown {
  const mp = xaSplitModPrefix(sname);
  const mk = ("fn:" + (head(mp) + ("make-" + tail(mp))));
  const pr = ("fn:" + (sname + "-p"));
  return xaModStructFieldKeys(sname, fields, [mk, pr]);
}

/**
 * Generates authorized `fn:` keys for an ADT variant's `<variant>-<field>` accessors, skipping an improper tail that the
 * expanded `data` validator rejects.
 */
export function xaModDataFieldKeys(vname: unknown, fspecs: unknown, acc: unknown): unknown {
  if ((!pairp(fspecs))) {
    return acc;
  } else {
    const fnm = stringDowncase(al_str(xaMacFieldName(head(fspecs))));
    return xaModDataFieldKeys(vname, tail(fspecs), cons(("fn:" + (vname + ("-" + fnm))), acc));
  }
}

/**
 * Generates authorized `fn:` keys for every ADT variant's constructor, `-p` predicate, and field accessors, tolerating
 * malformed variants (rejected later by the expanded `data` validator).
 */
export function xaModDataVarKeys(vars: unknown, acc: unknown): unknown {
  if ((!pairp(vars))) {
    return acc;
  } else {
    const v = head(vars);
    const vname = stringDowncase(al_str((pairp(v) ? head(v) : v)));
    const fspecs = (symbolp(v) ? null : tail(v));
    const a1 = cons(("fn:" + vname), cons(("fn:" + (vname + "-p")), acc));
    return xaModDataVarKeys(tail(vars), xaModDataFieldKeys(vname, fspecs, a1));
  }
}

/** Generates the complete list of authorized `fn:` keys for a module-qualified `data` declaration. */
export function xaModDataGenKeys(tname: unknown, vars: unknown): unknown {
  return xaModDataVarKeys(vars, [("fn:" + (tname + "-p"))]);
}

/** Associates a module-qualified struct/data type with its expansion-authorized `fn:` keys under `"exp:<tname>"`. */
export function xaModPutExpKeys(tname: unknown, gkeys: unknown, acc: unknown): unknown {
  const ehit = xaAvlGet(("exp:" + tname), acc);
  const prev = ((ehit === null) ? null : tail(ehit));
  return xaAvlPut(("exp:" + tname), xaAppendFast(gkeys, prev), acc);
}

/**
 * Tallies every legitimate module-qualified function, macro, struct, ADT, trait (`trt:<name>`) and impl (`imp:<module>`,
 * one per impl block a module writes) emitted by `xa-expand-modules` to block forged `/` declarations.
 */
export function xaModBuildAuthcounts(stbl: unknown, forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (((al_equal(hn, "defun") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "def") ||
          al_equal(hn, "def-")) &&
        (!(xaDefHdrName(nth(1n, f)) === null)))) {
        const low = stringDowncase(al_str(xaDefHdrName(nth(1n, f))));
        if ((stringFind(low, "/", 0n) >= 0n)) {
          return xaModBuildAuthcounts(stbl, tail(forms), xaModAcInc(("fn:" + low), acc));
        } else {
          return xaModBuildAuthcounts(stbl, tail(forms), acc);
        }
      } else if ((al_equal(hn, "trait") || al_equal(hn, "impl"))) {
        const names = xaModDeclNames(hn, f);
        const own = ((names === null) ? null : xaTrNameMod(head(names)));
        return xaModBuildAuthcounts(stbl, tail(forms), ((own === null) ? acc : (al_equal(hn, "trait") ? xaModAcInc(("trt:" + head(names)), acc) : xaModAcInc(("imp:" + own), acc))));
      } else if ((al_equal(hn, "defmacro") && symbolp(nth(1n, f)))) {
        const low = stringDowncase(al_str(nth(1n, f)));
        if ((stringFind(low, "/", 0n) >= 0n)) {
          return xaModBuildAuthcounts(stbl, tail(forms), xaModAcInc(("mac:" + low), acc));
        } else {
          return xaModBuildAuthcounts(stbl, tail(forms), acc);
        }
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Struct error");
        const sname = nth(0n, hinfo);
        if ((stringFind(sname, "/", 0n) >= 0n)) {
          const tpset = xaStrListToAvl(nth(2n, hinfo), null);
          const fields = xaMacStructFieldsInWith(f, stbl, tpset);
          const gkeys = xaModStructGenKeys(sname, fields);
          const __th_1 = acc;
          const __th_2 = xaModAcInc(("typ:" + sname), __th_1);
          const __th_3 = xaModPutExpKeys(sname, gkeys, __th_2);
          return xaModBuildAuthcounts(stbl, tail(forms), __th_3);
        } else {
          return xaModBuildAuthcounts(stbl, tail(forms), acc);
        }
      } else if (al_equal(hn, "data")) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Data error");
        const tname = nth(0n, hinfo);
        if ((stringFind(tname, "/", 0n) >= 0n)) {
          const gkeys = xaModDataGenKeys(tname, tail(tail(f)));
          const __th_1 = acc;
          const __th_2 = xaModAcInc(("typ:" + tname), __th_1);
          const __th_3 = xaModPutExpKeys(tname, gkeys, __th_2);
          return xaModBuildAuthcounts(stbl, tail(forms), __th_3);
        } else {
          return xaModBuildAuthcounts(stbl, tail(forms), acc);
        }
      } else if (al_equal(hn, "type")) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Type error");
        const tname = nth(0n, hinfo);
        if ((stringFind(tname, "/", 0n) >= 0n)) {
          return xaModBuildAuthcounts(stbl, tail(forms), xaModAcInc(("typ:" + tname), acc));
        } else {
          return xaModBuildAuthcounts(stbl, tail(forms), acc);
        }
      } else {
        return xaModBuildAuthcounts(stbl, tail(forms), acc);
      }
    } else {
      return xaModBuildAuthcounts(stbl, tail(forms), acc);
    }
  }
}

/** Collects lowercase symbol names from a top-level import's `:only` list without throwing on malformed input. */
export function xaModImpOnlySet(syms: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return cons(true, acc);
  } else if ((pairp(syms) && symbolp(head(syms)) && (!(head(syms) === null)))) {
    return xaModImpOnlySet(tail(syms), xaAvlPut(stringDowncase(al_str(head(syms))), true, acc));
  } else {
    return null;
  }
}

/** Parses top-level import options to detect unqualified imports (`:as` absent) and any `:only` filter without throwing. */
export function xaModImpUnqualOpts(opts: unknown, hasonly: unknown, onlyset: unknown): unknown {
  if ((opts === null)) {
    return [true, hasonly, onlyset];
  } else if ((symbolp(head(opts)) === null)) {
    return null;
  } else {
    const ks = stringDowncase(al_str(head(opts)));
    if (al_equal(ks, ":as")) {
      return null;
    } else if (al_equal(ks, ":only")) {
      if ((al_truthy(hasonly) || (pairp(tail(opts)) === null) || (xaProperListP(nth(1n, opts)) === null))) {
        return null;
      } else {
        const os = xaModImpOnlySet(nth(1n, opts), null);
        if ((os === null)) {
          return null;
        } else {
          return xaModImpUnqualOpts(tail(tail(opts)), true, tail(os));
        }
      }
    } else {
      return null;
    }
  }
}

/** Adds unqualified-imported exported type declarations from one module into `stbl` for top-level struct parsing. */
export function xaModImpAddTypes(ks: unknown, expmap: unknown, typmap: unknown, hasonly: unknown, onlyset: unknown, stbl: unknown): unknown {
  if ((ks === null)) {
    return stbl;
  } else {
    const k = head(ks);
    if (((!(xaSbHasP(k, expmap) === null)) &&
      ((hasonly === null) || (!(xaSbHasP(k, onlyset) === null))))) {
      const thit = xaAvlGet(k, typmap);
      const ar = ((thit === null) ? 0n : tail(thit));
      return xaModImpAddTypes(tail(ks), expmap, typmap, hasonly, onlyset, xaAvlPut(("__typ_decl:" + k), [true, ar, null], stbl));
    } else {
      return xaModImpAddTypes(tail(ks), expmap, typmap, hasonly, onlyset, stbl);
    }
  }
}

/** Extends `stbl` with exported type declarations brought into scope by an unqualified top-level `(import ...)`. */
export function xaModImpTypesStep(impform: unknown, modmap: unknown, stbl: unknown): unknown {
  if (((xaProperListP(impform) === null) ||
    (pairp(tail(impform)) === null) ||
    (symbolp(nth(1n, impform)) === null))) {
    return stbl;
  } else {
    const mhit = xaAvlGet(stringDowncase(al_str(nth(1n, impform))), modmap);
    if ((mhit === null)) {
      return stbl;
    } else {
      const opts = xaModImpUnqualOpts(tail(tail(impform)), null, null);
      if ((opts === null)) {
        return stbl;
      } else {
        const mrec = tail(mhit);
        const typmap = nth(2n, mrec);
        return xaModImpAddTypes(xaAvlKeysStk([typmap], null), nth(0n, mrec), typmap, nth(1n, opts), nth(2n, opts), stbl);
      }
    }
  }
}

/**
 * Adds the names a top-level `struct`/`data`/`type`/`trait` declaration defines (type or trait name, constructor,
 * predicate, field accessors and updaters) to the top-level definition set, tracking unqualified imported types in
 * source order so single-field structs referencing imported types parse accurately before collision checks.
 */
export function xaModTopDeclDefs(forms: unknown, modmap: unknown, stbl: unknown, defs: unknown): unknown {
  if ((forms === null)) {
    return defs;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "import")) {
        return xaModTopDeclDefs(tail(forms), modmap, xaModImpTypesStep(f, modmap, stbl), defs);
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Struct error");
        const sname = nth(0n, hinfo);
        const d0 = xaAvlPut(sname, true, xaAvlPut(("make-" + sname), true, xaAvlPut((sname + "-p"), true, defs)));
        const d1 = (
          al_truthy(xaProperListP(f))
            ? (() => {
              const fields = xaMacStructFieldsInWith(f, stbl, xaStrListToAvl(nth(2n, hinfo), null));
              if (al_truthy(xaProperListP(fields))) {
                return xaModAddStructDefs(sname, fields, d0);
              } else {
                return d0;
              }
            })()
            : d0
        );
        return xaModTopDeclDefs(tail(forms), modmap, stbl, d1);
      } else if (al_equal(hn, "data")) {
        const tname = nth(0n, xaParseTypeHdr(nth(1n, f), "Data error"));
        return xaModTopDeclDefs(tail(forms), modmap, stbl, xaAvlPut(tname, true, xaAvlPut((tname + "-p"), true, defs)));
      } else if (al_equal(hn, "type")) {
        const tname = nth(0n, xaParseTypeHdr(nth(1n, f), "Type error"));
        return xaModTopDeclDefs(tail(forms), modmap, stbl, xaAvlPut(tname, true, defs));
      } else if ((al_equal(hn, "trait") &&
        pairp(nth(1n, f)) &&
        symbolp(head(nth(1n, f))) &&
        (!(head(nth(1n, f)) === null)))) {
        return xaModTopDeclDefs(tail(forms), modmap, stbl, xaAvlPut(stringDowncase(al_str(head(nth(1n, f)))), true, defs));
      } else {
        return xaModTopDeclDefs(tail(forms), modmap, stbl, defs);
      }
    } else {
      return xaModTopDeclDefs(tail(forms), modmap, stbl, defs);
    }
  }
}

/** Checks whether `xs` is a proper list of non-empty strings (for validating `__xa_mod_meta` lists). */
export function xaModValidStrListP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) === null)) {
    return null;
  } else if ((stringp(head(xs)) && (al_len(head(xs)) > 0n))) {
    return xaModValidStrListP(tail(xs));
  } else {
    return null;
  }
}

/** Checks whether `xs` is a proper list of `(name . arity)` pairs with non-empty string names and non-negative fixnum arities. */
export function xaModValidTypListP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) === null)) {
    return null;
  } else {
    const e = head(xs);
    if ((pairp(e) &&
      stringp(head(e)) &&
      (al_len(head(e)) > 0n) &&
      numberp(tail(e)) &&
      al_truthy(xaFixnumFits(tail(e))) &&
      (tail(e) >= 0n))) {
      return xaModValidTypListP(tail(xs));
    } else {
      return null;
    }
  }
}

/** Validates the shape and invariants of an `(__xa_mod_meta name exps typs nullaries macs)` XIF record. */
export function xaModValidMetaP(m: unknown): unknown {
  return (
    pairp(m)
      ? (
        al_truthy(xaProperListP(m))
          ? (
            al_equal(xaListLen(m), 6n)
              ? (
                symbolp(head(m))
                  ? (
                    al_equal(stringDowncase(al_str(head(m))), "__xa_mod_meta")
                      ? (
                        stringp(nth(1n, m))
                          ? (
                            al_truthy(xaModValidNameP(stringDowncase(nth(1n, m))))
                              ? (
                                al_truthy(xaModValidStrListP(nth(2n, m)))
                                  ? (
                                    al_truthy(xaModValidTypListP(nth(3n, m)))
                                      ? (al_truthy(xaModValidStrListP(nth(4n, m))) ? xaModValidStrListP(nth(5n, m)) : null)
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
}

/** Inserts every lowercased string in `xs` into an AVL map bound to `val`. */
export function xaModAvlFromStrs(xs: unknown, val: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaModAvlFromStrs(tail(xs), val, xaAvlPut(stringDowncase(head(xs)), val, acc));
  }
}

/** Inserts every `(name . arity)` entry in `xs` into a type-arity AVL map. */
export function xaModAvlFromTyps(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const e = head(xs);
    return xaModAvlFromTyps(tail(xs), xaAvlPut(stringDowncase(head(e)), tail(e), acc));
  }
}

/** Extracts sibling `(__xa_mod_meta ...)` records from XIF metadata into an initial `modmap` for cross-unit imports. */
export function xaModIfmMods(ifm: unknown, acc: unknown): unknown {
  if ((ifm === null)) {
    return acc;
  } else {
    const m = head(ifm);
    if ((pairp(m) && symbolp(head(m)) && al_equal(stringDowncase(al_str(head(m))), "__xa_mod_meta"))) {
      if ((xaModValidMetaP(m) === null)) {
        throw new Error("Module error: malformed __xa_mod_meta record");
      } else {
        const mnm = stringDowncase(nth(1n, m));
        const expmap = xaModAvlFromStrs(nth(2n, m), true, null);
        const typmap = xaModAvlFromTyps(nth(3n, m), null);
        const adtset = xaModAvlFromStrs(nth(4n, m), sym("nullary"), null);
        const macset = xaModAvlFromStrs(nth(5n, m), true, null);
        const mrec = [expmap, expmap, typmap, adtset, macset];
        return xaModIfmMods(tail(ifm), xaAvlPut(mnm, mrec, acc));
      }
    } else {
      return xaModIfmMods(tail(ifm), acc);
    }
  }
}

/** Seeds `mod-exptyps` (module -> exported type-arity AVL map) from pre-seeded sibling module interfaces. */
export function xaModSeedExptyps(ks: unknown, modmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const mrec = tail(xaAvlGet(k, modmap));
    const expmap = nth(0n, mrec);
    const typmap = nth(2n, mrec);
    const exptyps = xaModFilterExpTypes(xaAvlKeysStk([typmap], null), typmap, expmap, null);
    return xaModSeedExptyps(tail(ks), modmap, xaAvlPut(k, exptyps, acc));
  }
}

/** Collects exported `(name . arity)` pairs from a module's `typmap` and `expmap`. */
export function xaModExportedTypPairs(ks: unknown, typmap: unknown, expmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const k = head(ks);
    if ((!(xaSbHasP(k, expmap) === null))) {
      return xaModExportedTypPairs(tail(ks), typmap, expmap, cons(cons(k, tail(xaAvlGet(k, typmap))), acc));
    } else {
      return xaModExportedTypPairs(tail(ks), typmap, expmap, acc);
    }
  }
}

/** Collects exported nullary ADT variant names from a module's `adtset` and `expmap`. */
export function xaModExportedNullaries(ks: unknown, adtset: unknown, expmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const k = head(ks);
    if (((!(xaSbHasP(k, expmap) === null)) && al_truthy(xaModIsNullaryAdtP(k, adtset)))) {
      return xaModExportedNullaries(tail(ks), adtset, expmap, cons(k, acc));
    } else {
      return xaModExportedNullaries(tail(ks), adtset, expmap, acc);
    }
  }
}

/** Collects exported `defmacro` names from a module's `macset` and `expmap`. */
export function xaModExportedMacs(ks: unknown, expmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const k = head(ks);
    if ((!(xaSbHasP(k, expmap) === null))) {
      return xaModExportedMacs(tail(ks), expmap, cons(k, acc));
    } else {
      return xaModExportedMacs(tail(ks), expmap, acc);
    }
  }
}

/** Serializes one module's collected interface `mrec` into an XIF `(__xa_mod_meta ...)` form. */
export function xaModMrecToMeta(mname: unknown, mrec: unknown): unknown {
  const expmap = nth(0n, mrec);
  const typmap = nth(2n, mrec);
  const adtset = nth(3n, mrec);
  const macset = nth(4n, mrec);
  const exps = xaAvlKeysStk([expmap], null);
  const typs = xaModExportedTypPairs(xaAvlKeysStk([typmap], null), typmap, expmap, null);
  const nullaries = xaModExportedNullaries(xaAvlKeysStk([adtset], null), adtset, expmap, null);
  const macs = xaModExportedMacs(xaAvlKeysStk([macset], null), expmap, null);
  return [sym("__xa_mod_meta"), mname, exps, typs, nullaries, macs];
}

/** Extracts `(__xa_mod_meta ...)` forms and local module names for all `(module ...)` blocks declared in `forms`. */
export function xaModExtractMetasLoop(forms: unknown, modmap: unknown, macc: unknown, nacc: unknown): unknown {
  if ((forms === null)) {
    return cons(reverse(macc), reverse(nacc));
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "module") &&
      pairp(tail(f)) &&
      symbolp(nth(1n, f)))) {
      const mname = stringDowncase(al_str(nth(1n, f)));
      const mhit = xaAvlGet(mname, modmap);
      if ((mhit === null)) {
        return xaModExtractMetasLoop(tail(forms), modmap, macc, nacc);
      } else {
        return xaModExtractMetasLoop(tail(forms), modmap, cons(xaModMrecToMeta(mname, tail(mhit)), macc), cons(mname, nacc));
      }
    } else {
      return xaModExtractMetasLoop(tail(forms), modmap, macc, nacc);
    }
  }
}

/** Computes `(mod-metas . privmap)` for all `(module ...)` blocks declared in a compilation unit, seeded by sibling `ifm`. */
export function xaModUnitIface(forms: unknown, ifm: unknown): unknown {
  const outerTypes = xaModIfmTypes(ifm, null);
  const seedMods = xaModIfmMods(ifm, null);
  const globalTypes = xaModPrescanTypes(forms, outerTypes);
  const globalDecls = xaModPutTdecls(xaAvlKeysStk([globalTypes], null), globalTypes, null);
  const modExptyps = xaModPrescanModExptyps(forms, xaModSeedExptyps(xaAvlKeysStk([seedMods], null), seedMods, null));
  const col = xaModCollectLoop(forms, seedMods, null, null, null, globalDecls, modExptyps);
  const modmap = nth(0n, col);
  const ex = xaModExtractMetasLoop(forms, modmap, null, null);
  const privmap = xaModBuildPrivmapLoop(tail(ex), modmap, null);
  return cons(head(ex), privmap);
}

/**
 * Rewrites generated `defun`/`def` forms that `xa-mod-priv-hit` finds private in `privmap` to `defun-local` so private
 * module struct/data helpers, impl helpers of private traits and specializations of private generics stay unexported.
 */
export function xaModLocalizePrivDefs(forms: unknown, privmap: unknown, acc: unknown): unknown {
  if ((privmap === null)) {
    return forms;
  } else if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    const nf = (
      (pairp(f) &&
        symbolp(head(f)) &&
        pairp(tail(f)) &&
        al_truthy((() => {
          const hn = stringDowncase(al_str(head(f)));
          return (al_equal(hn, "defun") || al_equal(hn, "def"));
        })()))
        ? (() => {
          const fn0 = xaDefHdrName(nth(1n, f));
          if (((!(fn0 === null)) && (!(xaModPrivHit(stringDowncase(al_str(fn0)), privmap) === null)))) {
            return cons(sym("defun-local"), tail(f));
          } else {
            return f;
          }
        })()
        : f
    );
    return xaModLocalizePrivDefs(tail(forms), privmap, cons(nf, acc));
  }
}

/**
 * Filters a list of generated `defun` forms to only those `xa-mod-priv-hit` does not find module-private in
 * `privmap` (impl helpers of private traits and specializations of private generics included), returning
 * `(pub-defs . pub-name-set)`.
 */
export function xaModFilterPubDefs(defs: unknown, privmap: unknown, dacc: unknown, nset: unknown): unknown {
  if ((defs === null)) {
    return cons(reverse(dacc), nset);
  } else {
    const f = head(defs);
    const fn0 = ((pairp(f) && pairp(tail(f))) ? xaDefHdrName(nth(1n, f)) : null);
    const low = ((fn0 === null) ? "" : stringDowncase(al_str(fn0)));
    if (((!(privmap === null)) && (!(fn0 === null)) && (!(xaModPrivHit(low, privmap) === null)))) {
      return xaModFilterPubDefs(tail(defs), privmap, dacc, nset);
    } else {
      return xaModFilterPubDefs(tail(defs), privmap, cons(f, dacc), ((fn0 === null) ? nset : xaAvlPut(low, true, nset)));
    }
  }
}

/** Checks whether any public generated function name in `ks` has prefix `pfx` (`"<struct>-"`). */
export function xaModAnyKeyPrefixP(ks: unknown, pfx: unknown, plen: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (((al_len(head(ks)) >= plen) && al_equal(al_sub(head(ks), 0n, plen), pfx))) {
    return true;
  } else {
    return xaModAnyKeyPrefixP(tail(ks), pfx, plen);
  }
}

/** Checks whether any variant constructor, predicate, or field accessor of a `data` meta is publicly exported in `pub-set`. */
export function xaModAnyVmetaPubP(vmeta: unknown, pubSet: unknown, pubKeys: unknown): unknown {
  if ((vmeta === null)) {
    return null;
  } else {
    const vname = stringDowncase(head(head(vmeta)));
    const vpfx = (vname + "-");
    if (((!(xaSbHasP(vname, pubSet) === null)) ||
      (!(xaSbHasP((vname + "-p"), pubSet) === null)) ||
      al_truthy(xaModAnyKeyPrefixP(pubKeys, vpfx, al_len(vpfx))))) {
      return true;
    } else {
      return xaModAnyVmetaPubP(tail(vmeta), pubSet, pubKeys);
    }
  }
}

/**
 * Filters XIF1 metas to omit completely private module types unless referenced in an exported function's signature (`sig-types`),
 * keeping `(__xa_data_base name base)` reservations for private `data` ADTs so whole-program tag-base allocation never collides.
 */
export function xaModFilterPubMetas(metas: unknown, privmap: unknown, pubSet: unknown, pubKeys: unknown, sigTypes: unknown, acc: unknown): unknown {
  if ((privmap === null)) {
    return metas;
  } else if ((metas === null)) {
    return reverse(acc);
  } else {
    const m = head(metas);
    const mh = ((pairp(m) && symbolp(head(m))) ? stringDowncase(al_str(head(m))) : "");
    const nm = ((pairp(m) && pairp(tail(m)) && stringp(nth(1n, m))) ? stringDowncase(nth(1n, m)) : "");
    const inSig = (al_bool((!(sigTypes === null))) && al_bool((!(xaSbHasP(nm, sigTypes) === null))));
    const keep = (al_equal(mh, "__xa_type_meta") ? ((xaSbHasP(nm, privmap) === null) ? true : inSig) : (al_truthy(xaStrIn(mh, "__xa_struct_meta", "__xa_newtype_meta")) ? (
      ((xaSbHasP(nm, privmap) === null) || al_truthy(inSig))
        ? true
        : (() => {
          const mp = xaSplitModPrefix(nm);
          const mk = (head(mp) + ("make-" + tail(mp)));
          const spfx = (nm + "-");
          return (
            (!(xaSbHasP(mk, pubSet) === null))
              ? true
              : (
                (!(xaSbHasP((nm + "-p"), pubSet) === null))
                  ? true
                  : xaModAnyKeyPrefixP(pubKeys, spfx, al_len(spfx))
              )
          );
        })()
    ) : (al_equal(mh, "__xa_data_meta") ? (
      ((xaSbHasP(nm, privmap) === null) || al_truthy(inSig))
        ? true
        : (
          (!(xaSbHasP((nm + "-p"), pubSet) === null))
            ? true
            : (pairp(tail(tail(tail(m)))) ? xaModAnyVmetaPubP(nth(3n, m), pubSet, pubKeys) : null)
        )
    ) : true)));
    const acc1 = (al_truthy(keep) ? cons(m, acc) : ((al_equal(mh, "__xa_data_meta") && pairp(tail(tail(m)))) ? cons([sym("__xa_data_base"), nm, nth(2n, m)], acc) : acc));
    return xaModFilterPubMetas(tail(metas), privmap, pubSet, pubKeys, sigTypes, acc1);
  }
}

/** Collects XIF type names for field parsing without treating them as local module members. */
export function xaModIfmTypes(ifm: unknown, acc: unknown): unknown {
  if ((ifm === null)) {
    return acc;
  } else {
    const m = head(ifm);
    const hn = ((pairp(m) && symbolp(head(m))) ? head(m) : null);
    if (((hn === null) || al_equal(hn, sym("__xa_mod_meta")) || al_equal(hn, sym("__xa_data_base")))) {
      return xaModIfmTypes(tail(ifm), acc);
    } else {
      const nm = stringDowncase(nth(1n, m));
      const arity = ((al_equal(hn, sym("__xa_type_meta")) || al_equal(hn, sym("__xa_newtype_meta"))) ? nth(2n, m) : ((pairp(tail(tail(tail(tail(m))))) && numberp(nth(4n, m))) ? nth(4n, m) : 0n));
      return xaModIfmTypes(tail(ifm), xaAvlPut(nm, arity, acc));
    }
  }
}

/** Module-system expander returning `(expanded-forms . top-unqual)` with optional sibling metadata and trait checks. */
export function xaExpandModulesIfExt(forms: unknown, ifm: unknown): unknown {
  return xaExpandModulesWithModsExt(forms, xaModIfmTypes(ifm, null), xaModIfmMods(ifm, null), ifm, null);
}

/** Module-system expander with optional sibling type and module metadata and Phase-1 XIF partial-discovery flag. */
export function xaExpandModulesIfOpt(forms: unknown, ifm: unknown, partial: unknown): unknown {
  return head(xaExpandModulesWithModsExt(forms, xaModIfmTypes(ifm, null), xaModIfmMods(ifm, null), ifm, partial));
}

/** Module-system expander with optional sibling type and module metadata for XAO builds. */
export function xaExpandModulesIf(forms: unknown, ifm: unknown): unknown {
  return xaExpandModulesIfOpt(forms, ifm, null);
}

/**
 * Flatten modules with outer types and pre-seeded sibling interfaces, rejecting unqualified imports (and module-body
 * bindings, `xa-mod-chk-scope-traits`) that collide with trait methods in `forms` or `tr-ifm`; returns
 * `(expanded-forms . top-unqual)` for macro-wave and XAO checks.
 */
export function xaExpandModulesWithModsExt(forms: unknown, outerTypes: unknown, seedMods: unknown, trIfm: unknown, partial: unknown): unknown {
  const globalTypes = xaModPrescanTypes(forms, outerTypes);
  const globalDecls = xaModPutTdecls(xaAvlKeysStk([globalTypes], null), globalTypes, null);
  const seedExptyps = ((seedMods === null) ? null : xaModSeedExptyps(xaAvlKeysStk([seedMods], null), seedMods, null));
  const modExptyps = xaModPrescanModExptyps(forms, seedExptyps);
  const col = xaModCollectLoop(forms, seedMods, null, null, null, globalDecls, modExptyps);
  const modmap = nth(0n, col);
  const toptypes = nth(2n, col);
  const topadt = nth(3n, col);
  const topdefs = xaModTopDeclDefs(forms, modmap, globalDecls, nth(1n, col));
  const topmfl = ((modmap === null) ? cons(null, null) : xaMflModule(forms));
  const env0 = [
    null,
    topdefs,
    toptypes,
    topadt,
    null,
    null,
    modmap,
    null,
    tail(topmfl),
    head(topmfl),
    null,
    null,
    toptypes,
    topadt
  ];
  const rwp = xaModRwTopListU(globalDecls, partial, forms, env0, null, null);
  const rws = head(rwp);
  const topUnqual = tail(rwp);
  const _tic = xaTrChkUnqualImports(forms, trIfm, topUnqual);
  const _msc = xaModChkScopeTraits(forms, trIfm, modmap);
  const out = (
    (modmap === null)
      ? rws
      : (() => {
        const privmap = xaModBuildPrivmapLoop(xaAvlKeysStk([modmap], null), modmap, null);
        const authcounts = xaModBuildAuthcounts(globalDecls, rws, null);
        return cons([sym("__xa_mod_priv_meta"), privmap, authcounts], rws);
      })()
  );
  return cons(out, topUnqual);
}

/**
 * Flatten modules with outer types and pre-seeded sibling module interfaces available; `partial` defers unknown
 * sibling imports and local/import collisions only during isolated Phase-1 XIF discovery before sibling metas arrive.
 */
export function xaExpandModulesWithModsOpt(forms: unknown, outerTypes: unknown, seedMods: unknown, partial: unknown): unknown {
  return head(xaExpandModulesWithModsExt(forms, outerTypes, seedMods, null, partial));
}

/** Standalone module expansion has no sibling XIF metadata. */
export function xaExpandModules(forms: unknown): unknown {
  return xaExpandModulesIf(forms, null);
}

/**
 * Pushes parameter refinement predicates onto a worklist for nested-module or privacy validation (a non-list or dotted
 * parameter list stops the walk, leaving its diagnostic to the frontend shape check).
 */
export function xaModPushParamPreds(ps: unknown, stk: unknown): unknown {
  if ((!pairp(ps))) {
    return stk;
  } else {
    const p = head(ps);
    const ns = ((pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) ? cons(nth(2n, p), stk) : stk);
    return xaModPushParamPreds(tail(ps), ns);
  }
}

/** Pushes `case`/`match`/`recv-match` clause bodies onto a validation stack while skipping keys/patterns. */
export function xaModPushClauseBodies(cls: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    const ns = (pairp(cl) ? xaRevPrepend(tail(cl), xaRevPrepend(xaMpatDfltExprs(head(cl)), stk)) : stk);
    return xaModPushClauseBodies(tail(cls), ns);
  }
}

/** Pushes all elements (including improper tails) of a list onto a module-validation stack. */
export function xaModPushAny(xs: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xaModPushAny(tail(xs), cons(head(xs), stk));
  } else {
    return cons(xs, stk);
  }
}

/** Pushes only compound `pairp` elements of a list onto a module-validation stack, skipping atoms inline. */
export function xaModPushPairs(xs: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    const el = head(xs);
    return xaModPushPairs(tail(xs), (pairp(el) ? cons(el, stk) : stk));
  } else {
    return stk;
  }
}

/** Case-folded fallback step of `xa-mod-chk-expr-loop` for heads containing uppercase letters or internal `__xa_` prefixes. */
export function xaModChkExprSlow(hn: unknown, args: unknown, rem: unknown): unknown {
  if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
    return xaModChkExprLoop(rem);
  } else if (al_equal(hn, "quasiquote")) {
    return xaModChkExprLoop(xaChkPushQqUnqRaw((pairp(args) ? [cons(head(args), 0n)] : null), rem));
  } else if (al_equal(hn, "defmacro")) {
    const mbody = ((pairp(args) && pairp(tail(args))) ? tail(tail(args)) : null);
    return xaModChkExprLoop(xaModPushPairs(mbody, rem));
  } else if (al_equal(hn, "module")) {
    throw new Error("Module error: module must be at top level");
  } else if (al_equal(hn, "import")) {
    throw new Error("Module error: (import ...) is only allowed at top level or inside (module ...)");
  } else if ((al_equal(hn, "defun") ||
    al_equal(hn, "defun-local") ||
    al_equal(hn, "def") ||
    al_equal(hn, "def-"))) {
    if ((pairp(args) && pairp(tail(args)))) {
      return xaModChkExprLoop(xaModPushParamPreds(nth(1n, args), xaModPushPairs(tail(tail(args)), rem)));
    } else {
      return xaModChkExprLoop(xaModPushPairs(args, rem));
    }
  } else if ((al_equal(hn, "struct") ||
    al_equal(hn, "defstruct") ||
    al_equal(hn, "data") ||
    al_equal(hn, "type"))) {
    return xaModChkExprLoop(rem);
  } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
    if (pairp(args)) {
      return xaModChkExprLoop(xaModPushPairs(tail(args), xaPushMcRhssSafe(head(args), rem)));
    } else {
      return xaModChkExprLoop(rem);
    }
  } else if (al_equal(hn, "lambda")) {
    if (pairp(args)) {
      return xaModChkExprLoop(xaModPushPairs(nth(4n, xaParseLambdaHdr(args)), rem));
    } else {
      return xaModChkExprLoop(rem);
    }
  } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
    if ((pairp(args) && pairp(tail(args)))) {
      return xaModChkExprLoop(cons(nth(1n, args), xaModPushPairs(tail(tail(args)), rem)));
    } else {
      return xaModChkExprLoop(xaModPushPairs(args, rem));
    }
  } else if (al_equal(hn, "__xa_setq")) {
    if ((pairp(args) && pairp(tail(args)))) {
      return xaModChkExprLoop(cons(nth(1n, args), rem));
    } else {
      return xaModChkExprLoop(rem);
    }
  } else if ((al_equal(hn, "match") || al_equal(hn, "case"))) {
    if (pairp(args)) {
      return xaModChkExprLoop(cons(head(args), xaModPushClauseBodies(tail(args), rem)));
    } else {
      return xaModChkExprLoop(rem);
    }
  } else if (al_equal(hn, "recv-match")) {
    return xaModChkExprLoop(xaModPushClauseBodies(args, rem));
  } else {
    return xaModChkExprLoop(xaModPushPairs(args, rem));
  }
}

/**
 * Explicit-stack check ensuring `(module ...)` and `(import ...)` never appear nested inside expressions or
 * definitions.
 */
export function xaModChkExprLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((pairp(e) === null)) {
      return xaModChkExprLoop(rem);
    } else {
      const hd = head(e);
      const args = tail(e);
      if ((symbolp(hd) === null)) {
        return xaModChkExprLoop(xaModPushPairs(e, rem));
      } else {
        switch (hd) {
          case sym("quote"):
          {
            return xaModChkExprLoop(rem);
          }
          case sym("quasiquote"):
          {
            return xaModChkExprLoop(xaChkPushQqUnqRaw((pairp(args) ? [cons(head(args), 0n)] : null), rem));
          }
          case sym("defmacro"):
          {
            const mbody = ((pairp(args) && pairp(tail(args))) ? tail(tail(args)) : null);
            return xaModChkExprLoop(xaModPushPairs(mbody, rem));
          }
          case sym("module"):
          {
            throw new Error("Module error: module must be at top level");
          }
          case sym("import"):
          {
            throw new Error("Module error: (import ...) is only allowed at top level or inside (module ...)");
          }
          case sym("defun"):
          case sym("defun-local"):
          case sym("def"):
          case sym("def-"):
          {
            if ((pairp(args) && pairp(tail(args)))) {
              return xaModChkExprLoop(xaModPushParamPreds(nth(1n, args), xaModPushPairs(tail(tail(args)), rem)));
            } else {
              return xaModChkExprLoop(xaModPushPairs(args, rem));
            }
          }
          case sym("struct"):
          case sym("defstruct"):
          case sym("data"):
          case sym("type"):
          {
            return xaModChkExprLoop(rem);
          }
          case sym("let"):
          case sym("let*"):
          case sym("par-let"):
          {
            if (pairp(args)) {
              return xaModChkExprLoop(xaModPushPairs(tail(args), xaPushMcRhssSafe(head(args), rem)));
            } else {
              return xaModChkExprLoop(rem);
            }
          }
          case sym("lambda"):
          {
            if (pairp(args)) {
              return xaModChkExprLoop(xaModPushPairs(nth(4n, xaParseLambdaHdr(args)), rem));
            } else {
              return xaModChkExprLoop(rem);
            }
          }
          case sym("mv-let"):
          case sym("bind"):
          {
            if ((pairp(args) && pairp(tail(args)))) {
              return xaModChkExprLoop(cons(nth(1n, args), xaModPushPairs(tail(tail(args)), rem)));
            } else {
              return xaModChkExprLoop(xaModPushPairs(args, rem));
            }
          }
          case sym("match"):
          case sym("case"):
          {
            if (pairp(args)) {
              return xaModChkExprLoop(cons(head(args), xaModPushClauseBodies(tail(args), rem)));
            } else {
              return xaModChkExprLoop(rem);
            }
          }
          case sym("recv-match"):
          {
            return xaModChkExprLoop(xaModPushClauseBodies(args, rem));
          }
          default:
          {
            const raw = al_str(hd);
            const n = al_len(raw);
            if (((n > 0n) && (!(al_at(raw, 0n) === 95n)) && (xaStrHasUpperP(raw, 0n, n) === null))) {
              return xaModChkExprLoop(xaModPushPairs(args, rem));
            } else {
              return xaModChkExprSlow(stringDowncase(raw), args, rem);
            }
          }
        }
      }
    }
  }
}

/** Pushes non-`import` forms of a top-level `module` body onto the nested-module/import check stack. */
export function xaModChkModbody(body: unknown, stk: unknown): unknown {
  if ((body === null)) {
    return stk;
  } else {
    const f = head(body);
    const ns = (
      (pairp(f) && symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "import"))
        ? stk
        : cons(f, stk)
    );
    return xaModChkModbody(tail(body), ns);
  }
}

/** Pushes top-level forms (unwrapping top-level `module` bodies and allowing top-level `import`) for nesting validation. */
export function xaModChkTopPush(forms: unknown, stk: unknown): unknown {
  if ((forms === null)) {
    return stk;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "module")) {
        return xaModChkTopPush(tail(forms), xaModChkModbody(tail(tail(f)), stk));
      } else if (al_equal(hn, "import")) {
        return xaModChkTopPush(tail(forms), stk);
      } else {
        return xaModChkTopPush(tail(forms), cons(f, stk));
      }
    } else {
      return xaModChkTopPush(tail(forms), cons(f, stk));
    }
  }
}

/** Preflight gate rejecting misplaced `(module ...)` or `(import ...)` forms anywhere outside top level. */
export function xaModChkNestedModimp(forms: unknown): unknown {
  return xaModChkExprLoop(xaModChkTopPush(forms, null));
}

/** Extracts the owning module name before the final `/` of a qualified function name (or nil if top-level). */
export function xaModPrivOfFn(fnm: unknown): unknown {
  const low = stringDowncase(fnm);
  const sl = xaModLastSlash(low, 0n, -1n);
  if ((sl < 0n)) {
    return null;
  } else {
    return al_sub(low, 0n, sl);
  }
}

/** Walks quoted/quasiquoted data to ensure macro expansions cannot smuggle private `mod/sym` references across modules. */
export function xaModChkPrivQuote(stk: unknown, privmap: unknown, ownmod: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const stk0 = (pairp(stk) ? stk : [stk]);
    const q = head(stk0);
    const rem = tail(stk0);
    if (symbolp(q)) {
      const _ok = xaModPrivFail(stringDowncase(al_str(q)), privmap, ownmod);
      return xaModChkPrivQuote(rem, privmap, ownmod);
    } else if (pairp(q)) {
      return xaModChkPrivQuote(cons(head(q), cons(tail(q), rem)), privmap, ownmod);
    } else {
      return xaModChkPrivQuote(rem, privmap, ownmod);
    }
  }
}

/** Collects type expressions from typed `(var Type ...)` parameter or `bind`/`mv-let` binder entries. */
export function xaModPushParamTypes(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return acc;
  } else {
    const p = head(ps);
    return xaModPushParamTypes(tail(ps), ((pairp(p) && pairp(tail(p))) ? cons(nth(1n, p), acc) : acc));
  }
}

/** Collects type expressions from typed `((var Type) init)` bindings in `let`/`let*`/`par-let`. */
export function xaModPushLetLhsTypes(bnds: unknown, acc: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return acc;
  } else {
    const b = head(bnds);
    return xaModPushLetLhsTypes(tail(bnds), ((pairp(b) && pairp(head(b)) && pairp(tail(head(b)))) ? cons(nth(1n, head(b)), acc) : acc));
  }
}

/**
 * Explicit-stack post-expansion privacy enforcer ensuring no code outside a module references its non-exported symbols
 * (checking inline `let`/`lambda`/`bind` type annotations too when `chk-types-p` is non-nil; a dotted tail such as an
 * improper field spec is walked as one more element, leaving its diagnostic to the validators).
 */
export function xaModChkPrivLoopEx(stk: unknown, privmap: unknown, ownmod: unknown, chkTypesP: unknown): unknown {
  if (((privmap === null) || (stk === null))) {
    return true;
  } else {
    const stk0 = (pairp(stk) ? stk : [stk]);
    const e = head(stk0);
    const rem = tail(stk0);
    if (symbolp(e)) {
      const _ok = xaModPrivFail(stringDowncase(al_str(e)), privmap, ownmod);
      return xaModChkPrivLoopEx(rem, privmap, ownmod, chkTypesP);
    } else if ((pairp(e) === null)) {
      return xaModChkPrivLoopEx(rem, privmap, ownmod, chkTypesP);
    } else {
      const hd = head(e);
      const args = tail(e);
      if (symbolp(hd)) {
        const hn = stringDowncase(al_str(hd));
        if ((al_equal(hn, "__xa_vec_lit") || al_equal(hn, "quote") || al_equal(hn, "quasiquote"))) {
          const _qok = xaModChkPrivQuote(args, privmap, ownmod);
          return xaModChkPrivLoopEx(rem, privmap, ownmod, chkTypesP);
        } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
          const _tok = (
            (al_truthy(chkTypesP) && pairp(args))
              ? xaModChkPrivQuote(xaModPushLetLhsTypes(head(args), null), privmap, ownmod)
              : true
          );
          return xaModChkPrivLoopEx(xaRevPrependSafe(tail(args), xaPushMcRhssSafe(head(args), rem)), privmap, ownmod, chkTypesP);
        } else if (al_equal(hn, "lambda")) {
          const lh = xaParseLambdaHdr(args);
          const _tok = (
            al_truthy(chkTypesP)
              ? (() => {
                const ts0 = xaModPushParamTypes(nth(0n, lh), null);
                const ts1 = (al_truthy(nth(2n, lh)) ? cons(nth(3n, lh), ts0) : ts0);
                return xaModChkPrivQuote(ts1, privmap, ownmod);
              })()
              : true
          );
          return xaModChkPrivLoopEx(xaRevPrependSafe(nth(4n, lh), rem), privmap, ownmod, chkTypesP);
        } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
          const _tok = (
            (al_truthy(chkTypesP) && pairp(args))
              ? xaModChkPrivQuote(xaModPushParamTypes(head(args), null), privmap, ownmod)
              : true
          );
          return xaModChkPrivLoopEx(cons(nth(1n, args), xaRevPrependSafe(tail(tail(args)), rem)), privmap, ownmod, chkTypesP);
        } else if (al_equal(hn, "case")) {
          return xaModChkPrivLoopEx(cons(head(args), xaModPushClauseBodies(tail(args), rem)), privmap, ownmod, chkTypesP);
        } else if (al_equal(hn, "__xa_setq")) {
          return xaModChkPrivLoopEx(cons(head(args), cons(nth(1n, args), rem)), privmap, ownmod, chkTypesP);
        } else if (al_equal(hn, "__xa_uniq")) {
          return xaModChkPrivUniq(args, rem, privmap, ownmod, chkTypesP);
        } else {
          return xaModChkPrivLoopEx(cons(hd, xaRevPrependSafe(args, rem)), privmap, ownmod, chkTypesP);
        }
      } else {
        return xaModChkPrivLoopEx(cons(hd, xaRevPrependSafe(args, rem)), privmap, ownmod, chkTypesP);
      }
    }
  }
}

/**
 * Rejects top-level `(export ...)` declarations that try to re-export a private module-qualified symbol (impl helpers
 * and specializations included, through `xa-mod-priv-hit`).
 */
export function xaModChkExportPriv(syms: unknown, privmap: unknown): unknown {
  if ((syms === null)) {
    return true;
  } else {
    const s = head(syms);
    const _ok = (
      symbolp(s)
        ? (() => {
          const low = stringDowncase(al_str(s));
          if ((!(xaModPrivHit(low, privmap) === null))) {
            throw new Error(("Module error: cannot export private module symbol " + al_str(s)));
          } else {
            return true;
          }
        })()
        : true
    );
    return xaModChkExportPriv(tail(syms), privmap);
  }
}

/** Enforces module privacy across a `defun`'s parameter types/predicates, return type/refinement, and body under `ownmod`. */
export function xaModChkDefunPrivInEx(f: unknown, privmap: unknown, ownmod: unknown, chkTypesP: unknown): unknown {
  const fntps = (
    pairp(nth(1n, f))
      ? xaStrListToAvl(nth(2n, xaParseFnHdr(nth(1n, f), "Function error")), null)
      : null
  );
  const s0 = xaModPushParamPreds(nth(2n, f), null);
  const sig = xaSplitDefunSig(tail(tail(tail(f))));
  const sp = (
    al_truthy(head(sig))
      ? xaSplitRetRefinementTp(nth(1n, sig), null, null, fntps)
      : cons(null, null)
  );
  const _tok = (
    al_truthy(chkTypesP)
      ? (() => {
        const ts0 = xaModPushParamTypes(nth(2n, f), null);
        const ts1 = ((al_truthy(head(sig)) && (!(head(sp) === null))) ? cons(head(sp), ts0) : ts0);
        return xaModChkPrivQuote(ts1, privmap, ownmod);
      })()
      : true
  );
  const s1 = ((!(tail(sp) === null)) ? cons(tail(sp), s0) : s0);
  const s2 = xaRevPrependSafe(nth(4n, sig), s1);
  return xaModChkPrivLoopEx(s2, privmap, ownmod, chkTypesP);
}

/** Scans expanded forms for `__xa_mod_priv_meta` and `__xa_mod_top` markers to recover `privmap` and `authcounts`. */
export function xaModFindPrivmeta(forms: unknown, hasmeta: unknown, privmap: unknown, hasauth: unknown, authcounts: unknown): unknown {
  if ((forms === null)) {
    return [hasmeta, privmap, hasauth, authcounts];
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "__xa_mod_priv_meta")) {
        const npm = ((privmap === null) ? nth(1n, f) : privmap);
        const nha = (al_truthy(hasauth) ? hasauth : pairp(tail(tail(f))));
        const nac = (((authcounts === null) && pairp(tail(tail(f)))) ? nth(2n, f) : authcounts);
        return xaModFindPrivmeta(tail(forms), true, npm, nha, nac);
      } else if (al_equal(hn, "__xa_mod_top")) {
        return xaModFindPrivmeta(tail(forms), true, privmap, hasauth, authcounts);
      } else {
        return xaModFindPrivmeta(tail(forms), hasmeta, privmap, hasauth, authcounts);
      }
    } else {
      return xaModFindPrivmeta(tail(forms), hasmeta, privmap, hasauth, authcounts);
    }
  }
}

/**
 * Rejects definitions emitted inside `__xa_mod_top` whose names contain `/` (forged cross-module definitions): the
 * definition or type name, the variant and field names a declaration derives definitions from
 * (`xa-mod-chk-mtop-members`), and every name a trait, impl or `extern-c` binds (module flattening leaves its own
 * trait and impl declarations unwrapped, so a wrapped one is macro output).
 */
export function xaModChkMtopInnerDef(inner: unknown): unknown {
  if ((pairp(inner) && symbolp(head(inner)) && pairp(tail(inner)))) {
    const hn = stringDowncase(al_str(head(inner)));
    if ((al_equal(hn, "defun") ||
      al_equal(hn, "defun-local") ||
      al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defmacro"))) {
      const fn0 = xaDefHdrName(nth(1n, inner));
      if ((!(fn0 === null))) {
        return xaModCheckNoSlashSym(fn0, hn);
      } else {
        return true;
      }
    } else if ((al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type"))) {
      const hinfo = xaParseTypeHdr(
        nth(1n, inner),
        (al_equal(hn, "data") ? "Data error" : (al_equal(hn, "type") ? "Type error" : "Struct error"))
      );
      const tname = nth(0n, hinfo);
      if ((stringFind(tname, "/", 0n) >= 0n)) {
        throw new Error(("Module error: identifier cannot contain '/': " + tname));
      } else {
        return xaModChkMtopMembers(hn, inner);
      }
    } else if (al_truthy(xaStrIn(hn, "trait", "impl", "extern-c"))) {
      return xaModChkNamesOwn(xaModDeclNames(hn, inner), null);
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/**
 * The lowercase names declaration `f` (head `hn`) binds globally, in order: a trait's name (`""` when its header is
 * malformed) and then its members (`xa-mod-trait-members`), an impl's methods, or an `extern-c` binding.
 */
export function xaModDeclNames(hn: unknown, f: unknown): unknown {
  const a1 = (pairp(tail(f)) ? nth(1n, f) : null);
  if (al_equal(hn, "trait")) {
    return cons(
      (
        (pairp(a1) && symbolp(head(a1)) && (!(head(a1) === null)))
          ? stringDowncase(al_str(head(a1)))
          : ""
      ),
      reverse(xaModTraitMembers((pairp(tail(f)) ? tail(tail(f)) : null), null))
    );
  } else if (al_equal(hn, "impl")) {
    return reverse(xaModImplMembers(tail(f), null));
  } else if ((symbolp(a1) && (!(a1 === null)))) {
    return [stringDowncase(al_str(a1))];
  } else {
    return null;
  }
}

/**
 * The lowercase member names trait body `ms` binds, onto `acc` (reversed): each required method `(m ...)`, default
 * method `(def m ...)` and associated type `(:type Name ...)`; the `:super` clause names other traits and is skipped.
 */
export function xaModTraitMembers(ms: unknown, acc: unknown): unknown {
  if ((!pairp(ms))) {
    return acc;
  } else if ((al_truthy(xaTrSuperKwP(head(ms))) && pairp(tail(ms)))) {
    return xaModTraitMembers(tail(tail(ms)), acc);
  } else {
    const m = head(ms);
    const s = ((!pairp(m)) ? null : ((al_truthy(xaTrmpAssocEntryP(m)) || al_truthy(xaModTraitDefEntryP(m))) ? xaNthSafe(1n, m) : head(m)));
    return xaModTraitMembers(tail(ms), ((symbolp(s) && (!(s === null))) ? cons(stringDowncase(al_str(s)), acc) : acc));
  }
}

/**
 * The lowercase names of the method definitions among impl entries `xs`, onto `acc` (reversed), each read as
 * `xa-tr-impl-owner-loop` reads the first (whose module owns the impl).
 */
export function xaModImplMembers(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return acc;
  } else {
    const x = head(xs);
    return xaModImplMembers(tail(xs), (
      (pairp(x) &&
        symbolp(head(x)) &&
        (!(head(x) === null)) &&
        al_truthy(xaStrIn(stringDowncase(al_str(head(x))), "def", "defun", "def-", "defun-local")) &&
        pairp(tail(x)) &&
        symbolp(nth(1n, x)) &&
        (!(nth(1n, x) === null)))
        ? cons(stringDowncase(al_str(nth(1n, x))), acc)
        : acc
    ));
  }
}

/**
 * Rejects the first of `names` (lowercase binder names) that is no member of module `own`: a name carrying `/` must be
 * `own/<member>`, so a top-level declaration (nil `own`) or one that macro output wraps binds `/`-free names only.
 */
export function xaModChkNamesOwn(names: unknown, own: unknown): unknown {
  if ((names === null)) {
    return true;
  } else if (((stringFind(head(names), "/", 0n) >= 0n) &&
    ((own === null) || (!(al_equal(xaTrNameMod(head(names)), own)))))) {
    throw new Error(("Module error: identifier cannot contain '/': " + head(names)));
  } else {
    return xaModChkNamesOwn(tail(names), own);
  }
}

/**
 * The `xa-mod-chk-decl-members` check of a macro-generated declaration `f` (head `hn`, unqualified type) over the
 * member names that are names under every struct reading (`xa-mod-gen-sure-fields`); the guard checks the rest.
 */
export function xaModChkMtopMembers(hn: unknown, f: unknown): unknown {
  if (al_equal(hn, "data")) {
    return xaModChkVariantMembers(tail(tail(f)), "");
  } else if (al_equal(hn, "type")) {
    return true;
  } else {
    return xaModChkNoSlashNames(xaModGenSureFields(tail(tail(f))));
  }
}

/**
 * Reports whether `nm` is a generated XAO prelude-mangled name `__xam_p<digits>_...`, whose embedded `/` is
 * internal mangling rather than a module qualifier.
 */
export function xaModXamMangledP(nm: unknown): unknown {
  return (
    (al_len(nm) >= 8n)
      ? (
        al_equal(al_sub(nm, 0n, 7n), "__xam_p")
          ? (() => {
            const c = al_at(nm, 7n);
            return (al_bool((c >= 48n)) && al_bool((c <= 57n)));
          })()
          : null
      )
      : null
  );
}

/**
 * Owning module of a definition the enforcement pass walks: the module prefix of a `mod/name` definition, or,
 * for an impl helper the trait lowering generated under the shared global naming contract, the module whose
 * `(impl ...)` wrote it, recorded by Pass B under `__xat_own:<helper>`.
 */
export function xaModOwnOfDef(lowfn: unknown, hassl: unknown, privmap: unknown): unknown {
  if (al_truthy(hassl)) {
    return xaModPrivOfFn(lowfn);
  } else {
    const hit = (
      (al_truthy(xaTrImplHelperP(lowfn)) || al_truthy(xaTrBimplNameP(lowfn)))
        ? xaAvlGet(("__xat_own:" + lowfn), privmap)
        : null
    );
    if ((hit === null)) {
      return null;
    } else {
      return tail(hit);
    }
  }
}

/** Tests whether a name is one of the `__xat_impl_` helpers the trait lowering owns. */
export function xaTrImplHelperP(nm: unknown): unknown {
  return (stringp(nm) && (al_bool((al_len(nm) >= 11n)) && al_equal(al_sub(nm, 0n, 11n), "__xat_impl_")));
}

/**
 * Post-expansion module security pass stripping `__xa_mod_*` wrappers, enforcing privacy, and verifying
 * authorized `/` defs (`chk-types-p` enables type-annotation privacy checks before type-alias expansion).
 */
export function xaModEnforceLoop(forms: unknown, privmap: unknown, hasauth: unknown, authcounts: unknown, chkTypesP: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "__xa_mod_priv_meta")) {
        return xaModEnforceLoop(tail(forms), privmap, hasauth, authcounts, chkTypesP, acc);
      } else if (al_equal(hn, "__xa_type_meta")) {
        return xaModEnforceLoop(tail(forms), privmap, hasauth, authcounts, chkTypesP, cons(f, acc));
      } else if (al_equal(hn, "__xa_mod_top")) {
        const ownmod = nth(1n, f);
        const inner = nth(2n, f);
        const _ns = xaModChkMtopInnerDef(inner);
        const _ok = xaModChkPrivLoopEx([inner], privmap, ownmod, chkTypesP);
        return xaModEnforceLoop(tail(forms), privmap, hasauth, authcounts, chkTypesP, cons(inner, acc));
      } else if ((al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "def") ||
        al_equal(hn, "def-"))) {
        const fn0 = (pairp(tail(f)) ? xaDefHdrName(nth(1n, f)) : null);
        if (((!(fn0 === null)) && pairp(tail(tail(f))))) {
          const lowfn = stringDowncase(al_str(fn0));
          const isXamp = xaModXamMangledP(lowfn);
          const hassl = (al_bool((!al_truthy(isXamp))) && al_bool((stringFind(lowfn, "/", 0n) >= 0n)));
          const cr = (
            (al_truthy(hassl) && al_truthy(hasauth))
              ? xaModAcConsume(("fn:" + lowfn), authcounts)
              : cons(true, authcounts)
          );
          const _auth = (
            (head(cr) === null)
              ? (() => { throw new Error(("Module error: identifier cannot contain '/': " + al_str(fn0))); })()
              : true
          );
          const ownmod = xaModOwnOfDef(lowfn, hassl, privmap);
          const _ok = xaModChkDefunPrivInEx(f, privmap, ownmod, chkTypesP);
          const nf = (
            ((al_equal(hn, "defun") || al_equal(hn, "def")) && (!(xaModPrivHit(lowfn, privmap) === null)))
              ? cons(sym("defun-local"), tail(f))
              : f
          );
          return xaModEnforceLoop(tail(forms), privmap, hasauth, tail(cr), chkTypesP, cons(nf, acc));
        } else {
          const _ok = xaModChkPrivLoopEx([f], privmap, null, chkTypesP);
          return xaModEnforceLoop(tail(forms), privmap, hasauth, authcounts, chkTypesP, cons(f, acc));
        }
      } else if (al_equal(hn, "defmacro")) {
        if ((pairp(tail(f)) && symbolp(nth(1n, f)))) {
          const lowfn = stringDowncase(al_str(nth(1n, f)));
          const isXamp = xaModXamMangledP(lowfn);
          const hassl = (al_bool((!al_truthy(isXamp))) && al_bool((stringFind(lowfn, "/", 0n) >= 0n)));
          const cr = (
            (al_truthy(hassl) && al_truthy(hasauth))
              ? xaModAcConsume(("mac:" + lowfn), authcounts)
              : cons(true, authcounts)
          );
          const _auth = (
            (head(cr) === null)
              ? (() => { throw new Error(("Module error: identifier cannot contain '/': " + al_str(nth(1n, f)))); })()
              : true
          );
          const ownmod = (al_truthy(hassl) ? xaModPrivOfFn(lowfn) : null);
          const _ok = xaModChkPrivLoopEx(tail(tail(tail(f))), privmap, ownmod, chkTypesP);
          return xaModEnforceLoop(tail(forms), privmap, hasauth, tail(cr), chkTypesP, cons(f, acc));
        } else {
          const _ok = xaModChkPrivLoopEx([f], privmap, null, chkTypesP);
          return xaModEnforceLoop(tail(forms), privmap, hasauth, authcounts, chkTypesP, cons(f, acc));
        }
      } else if ((al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type"))) {
        if (pairp(tail(f))) {
          const hinfo = xaParseTypeHdr(
            nth(1n, f),
            (al_equal(hn, "data") ? "Data error" : (al_equal(hn, "type") ? "Type error" : "Struct error"))
          );
          const tname = nth(0n, hinfo);
          const hassl = al_bool((stringFind(tname, "/", 0n) >= 0n));
          const cr = (
            (al_truthy(hassl) && al_truthy(hasauth))
              ? xaModAcConsume(("typ:" + tname), authcounts)
              : cons(true, authcounts)
          );
          const _auth = (
            (head(cr) === null)
              ? (() => { throw new Error(("Module error: identifier cannot contain '/': " + tname)); })()
              : true
          );
          const ownmod = (al_truthy(hassl) ? xaModPrivOfFn(tname) : null);
          const _ok = xaModChkPrivLoopEx(tail(tail(f)), privmap, ownmod, chkTypesP);
          return xaModEnforceLoop(tail(forms), privmap, hasauth, tail(cr), chkTypesP, cons(f, acc));
        } else {
          const _ok = xaModChkPrivLoopEx([f], privmap, null, chkTypesP);
          return xaModEnforceLoop(tail(forms), privmap, hasauth, authcounts, chkTypesP, cons(f, acc));
        }
      } else if (al_equal(hn, "export")) {
        const _ok = xaModChkExportPriv(tail(f), privmap);
        return xaModEnforceLoop(tail(forms), privmap, hasauth, authcounts, chkTypesP, cons(f, acc));
      } else if (al_truthy(xaStrIn(hn, "trait", "impl", "extern-c"))) {
        const names = xaModDeclNames(hn, f);
        const own = (((names === null) || al_equal(hn, "extern-c")) ? null : xaTrNameMod(head(names)));
        const _m = xaModChkNamesOwn(names, own);
        const cr = (
          (al_truthy(own) && al_truthy(hasauth))
            ? xaModAcConsume((al_equal(hn, "trait") ? ("trt:" + head(names)) : ("imp:" + own)), authcounts)
            : cons(true, authcounts)
        );
        const _auth = (
          al_truthy(head(cr))
            ? true
            : (() => { throw new Error(("Module error: identifier cannot contain '/': " + head(names))); })()
        );
        const _ok = xaModChkPrivLoopEx([f], privmap, own, chkTypesP);
        return xaModEnforceLoop(tail(forms), privmap, hasauth, tail(cr), chkTypesP, cons(f, acc));
      } else if (al_truthy(xaStrIn(hn, "__xa_struct_meta", "__xa_data_meta", "__xa_newtype_meta"))) {
        if ((al_truthy(hasauth) &&
          pairp(tail(f)) &&
          stringp(nth(1n, f)) &&
          (xaTrdynNameP(nth(1n, f)) === null))) {
          const tname = nth(1n, f);
          if ((stringFind(tname, "/", 0n) >= 0n)) {
            const cr = xaModAcConsume(("typ:" + tname), authcounts);
            const _auth = (
              (head(cr) === null)
                ? (() => { throw new Error(("Module error: identifier cannot contain '/': " + tname)); })()
                : true
            );
            const ehit = xaAvlGet(("exp:" + tname), tail(cr));
            const ac2 = ((ehit === null) ? tail(cr) : xaModAcIncList(tail(ehit), tail(cr)));
            return xaModEnforceLoop(tail(forms), privmap, hasauth, ac2, chkTypesP, cons(f, acc));
          } else {
            return xaModEnforceLoop(tail(forms), privmap, hasauth, authcounts, chkTypesP, cons(f, acc));
          }
        } else {
          return xaModEnforceLoop(tail(forms), privmap, hasauth, authcounts, chkTypesP, cons(f, acc));
        }
      } else {
        const _ok = xaModChkPrivLoopEx([f], privmap, null, chkTypesP);
        return xaModEnforceLoop(tail(forms), privmap, hasauth, authcounts, chkTypesP, cons(f, acc));
      }
    } else {
      const _ok = xaModChkPrivLoopEx([f], privmap, null, chkTypesP);
      return xaModEnforceLoop(tail(forms), privmap, hasauth, authcounts, chkTypesP, cons(f, acc));
    }
  }
}

/** Entry point running post-expansion module privacy and authorization enforcement with explicit `chk-types-p`. */
export function xaModEnforcePrivsOpts(forms: unknown, chkTypesP: unknown): unknown {
  const mr = xaModFindPrivmeta(forms, null, null, null, null);
  if ((nth(0n, mr) === null)) {
    return forms;
  } else {
    const _gc = xaModChkGenCollisions(forms, null);
    return xaModEnforceLoop(forms, nth(1n, mr), nth(2n, mr), nth(3n, mr), chkTypesP, null);
  }
}

/**
 * Generated-name collision guard. Macro output in a `__xa_mod_top` wrapper defines global names (by design), so a
 * same-named definition with a different form from another scope (a module, or top-level code) would silently rebind
 * the first scope's calls; such a pair is rejected. Tracked: every `/`-free `def`/`def-`/`defun`/`defun-local` name
 * and every helper a `/`-free `struct`/`defstruct`/`data` declaration generates. One scope may repeat a name (last
 * wins) until a second scope binds it; from then on every definition of it, from any scope, must be equivalent. Every
 * declaration's member names are checked for a forged `/` too (`xa-mod-chk-decl-members`).
 */
export function xaModChkGenCollisions(forms: unknown, seen: unknown): unknown {
  const units = xaModGenUnits(xaModGenOwnAll(null, forms, null), null);
  return xaModGenScan(units, units, seen, null, xaModGenDecls(forms, null));
}

/** Prepends `(own . x)` for every form x of `xs` (in order) onto `rest`. */
export function xaModGenOwnAll(own: unknown, xs: unknown, rest: unknown): unknown {
  return xaAppendFast(xaModGenOwnRev(own, xs, null), rest);
}

/** `(own . x)` for each form x of `xs`, preserving order. */
export function xaModGenOwnRev(own: unknown, xs: unknown, acc: unknown): unknown {
  if (pairp(xs)) {
    return xaModGenOwnRev(own, tail(xs), cons(cons(own, head(xs)), acc));
  } else {
    return reverse(acc);
  }
}

/** Lowercase head of a top-level form with at least one argument, or "". */
export function xaModGenHead(f: unknown): unknown {
  if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)) && pairp(tail(f)))) {
    return stringDowncase(al_str(head(f)));
  } else {
    return "";
  }
}

/**
 * The `(own . form)` units of the work list `stk`, in order: a `progn` body is spliced under its owner and the form of
 * a `(__xa_mod_top mod form)` wrapper belongs to module `mod` (nil owns top-level code).
 */
export function xaModGenUnits(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return reverse(acc);
  } else {
    const u = head(stk);
    const f = tail(u);
    const hn = xaModGenHead(f);
    if ((al_equal(hn, "__xa_mod_top") && pairp(tail(tail(f))))) {
      return xaModGenUnits(cons(cons(nth(1n, f), nth(2n, f)), tail(stk)), acc);
    } else if ((al_equal(hn, "progn") && al_truthy(xaProperListP(f)))) {
      return xaModGenUnits(xaModGenOwnAll(head(u), tail(f), tail(stk)), acc);
    } else {
      return xaModGenUnits(tail(stk), cons(u, acc));
    }
  }
}

/** Lowercase header name of a definition or type declaration `f`, or "" when it has none. */
export function xaModGenHdrStr(f: unknown): unknown {
  const nm0 = xaDefHdrName(nth(1n, f));
  if ((symbolp(nm0) && (!(nm0 === null)))) {
    return stringDowncase(al_str(nm0));
  } else {
    return "";
  }
}

/**
 * Folds the guard over `rest`, a suffix of `units`; `seen` and `pins` as in `xa-mod-gen-note`, `decls` the declared
 * types of `xa-mod-gen-decls`.
 */
export function xaModGenScan(rest: unknown, units: unknown, seen: unknown, pins: unknown, decls: unknown): unknown {
  if ((rest === null)) {
    return true;
  } else {
    const own = head(head(rest));
    const f = tail(head(rest));
    const hn = xaModGenHead(f);
    const r = (al_truthy(xaStrIn(hn, "def", "def-", "defun", "defun-local")) ? (() => {
      const nm = xaModGenHdrStr(f);
      if ((al_equal(nm, "") || (stringFind(nm, "/", 0n) >= 0n))) {
        return cons(seen, pins);
      } else {
        return xaModGenNote(nm, own, cons((al_truthy(xaStrIn(hn, "def", "defun")) ? sym("def") : sym("def-")), tail(f)), units, seen, pins, decls);
      }
    })() : (al_truthy(xaStrIn(hn, "struct", "defstruct", "data")) ? (() => {
      const _m = xaModChkDeclMembers(hn, f, decls);
      return xaModGenNoteAll(xaModGenDeclNames(hn, f, decls), own, [sym("__xa_gen_decl"), cons((al_equal(hn, "data") ? sym("data") : sym("struct")), tail(f))], units, seen, pins, decls);
    })() : cons(seen, pins)));
    return xaModGenScan(tail(rest), units, head(r), tail(r), decls);
  }
}

/** `xa-mod-gen-note` for each of `names` with one shared `form`; returns `(seen . pins)`. */
export function xaModGenNoteAll(names: unknown, own: unknown, form: unknown, units: unknown, seen: unknown, pins: unknown, decls: unknown): unknown {
  if ((names === null)) {
    return cons(seen, pins);
  } else {
    const r = xaModGenNote(head(names), own, form, units, seen, pins, decls);
    return xaModGenNoteAll(tail(names), own, form, units, head(r), tail(r), decls);
  }
}

/**
 * Records definition `form` of global name `nm` from scope `own` (a module name, nil for top-level code); returns
 * `(seen . pins)`. `seen` maps a name to `(first-own shared other-own form)`: while one scope owns the name it may
 * redefine it (last wins); an equivalent definition from another scope makes the name shared, and from then on every
 * definition from any scope must stay equivalent. Anything else raises, naming a scope other than `own`. `pins` is nil
 * until a comparison first needs `(list (xa-mod-gen-pins units nil decls))`.
 */
export function xaModGenNote(nm: unknown, own: unknown, form: unknown, units: unknown, seen: unknown, pins: unknown, decls: unknown): unknown {
  const hit = xaAvlGet(nm, seen);
  if ((hit === null)) {
    return cons(xaAvlPut(nm, [own, null, null, form], seen), pins);
  } else if (((nth(1n, tail(hit)) === null) && al_equal(own, nth(0n, tail(hit))))) {
    return cons(xaAvlPut(nm, [own, null, null, form], seen), pins);
  } else {
    const e = tail(hit);
    const pins1 = (((!(pins === null)) || al_equal(nth(3n, e), form)) ? pins : [xaModGenPins(units, null, decls)]);
    if (al_truthy(xaModGenSameP(nth(3n, e), form, head(pins1)))) {
      return cons(
        (al_truthy(nth(1n, e)) ? seen : xaAvlPut(nm, [nth(0n, e), true, own, nth(3n, e)], seen)),
        pins1
      );
    } else {
      throw new Error(("Module error: generated definition `" + nm + "` in " + xaModGenScope(own) + " conflicts with the one in " + xaModGenScope(((al_truthy(nth(1n, e)) && al_equal(own, nth(0n, e))) ? nth(2n, e) : nth(0n, e))) + " (macro-generated definition names are global; give each expansion a distinct name)"));
    }
  }
}

/** Diagnostic name of a definition scope: `module NAME`, or `top-level code` for nil. */
export function xaModGenScope(own: unknown): unknown {
  if ((own === null)) {
    return "top-level code";
  } else {
    return ("module " + al_str(own));
  }
}

/**
 * The global helper names (lowercase) a `/`-free struct/defstruct (`hn`) or data declaration `f` generates; nil for a
 * qualified or unnamed one. `decls` as in `xa-mod-gen-sfields`.
 */
export function xaModGenDeclNames(hn: unknown, f: unknown, decls: unknown): unknown {
  const nm = xaModGenHdrStr(f);
  if ((al_equal(nm, "") || (stringFind(nm, "/", 0n) >= 0n))) {
    return null;
  } else if (al_equal(hn, "data")) {
    return xaModGenVariantNames(tail(tail(f)), [(nm + "-p")]);
  } else {
    return xaMresFieldNames(
      nm,
      xaModGenSfields(nth(1n, f), tail(tail(f)), decls),
      [("make-" + nm), (nm + "-p")]
    );
  }
}

/**
 * Field specs of struct specs `r2` (header `hdr`), read as `xa-mac-struct-fields-in-with` does: a lone list spec
 * `(a X)`, or `(a X (pred ...))` with an inline refinement, is the typed field `a` when X is surely a type
 * (`xa-mod-gen-sure-type-p`, with the declared types `decls`); otherwise it may be the old-syntax field list `a X ...`,
 * decided later against the type table, whose names include the typed reading's, so its elements are returned.
 */
export function xaModGenSfields(hdr: unknown, r2: unknown, decls: unknown): unknown {
  const f0 = ((pairp(r2) && (tail(r2) === null)) ? head(r2) : null);
  if ((!pairp(f0))) {
    return r2;
  } else if ((symbolp(head(f0)) &&
    pairp(tail(f0)) &&
    al_truthy(xaRefFieldTailOkP(tail(tail(f0)))) &&
    al_truthy(xaModGenSureTypeP(nth(1n, f0), hdr, decls)))) {
    return r2;
  } else {
    return f0;
  }
}

/**
 * Whether field type `x` is a type to the struct reader whatever else the program declares: a type application
 * `(C ...)`, a `/`-qualified name, a `!` name (a unique container or an effect), a builtin type the reader takes bare
 * (`xa-mod-gen-builtin-type-p`), a declared type of `decls` or one of header `hdr`'s type parameters.
 */
export function xaModGenSureTypeP(x: unknown, hdr: unknown, decls: unknown): unknown {
  if (pairp(x)) {
    return (symbolp(head(x)) ? ((!(head(x) === null)) ? xaProperListP(x) : null) : null);
  } else if ((symbolp(x) && (!(x === null)))) {
    const s = stringDowncase(al_str(x));
    return (
      (stringFind(s, "/", 0n) >= 0n)
        ? true
        : (
          ((al_len(s) > 1n) && al_equal(al_at(s, 0n), 33n))
            ? true
            : al_or(
              xaModGenBuiltinTypeP(s),
              () => ((!(xaAvlGet(s, decls) === null)) ? true : (pairp(hdr) ? xaModGenSymInP(s, tail(hdr)) : null))
            )
        )
    );
  } else {
    return null;
  }
}

/**
 * Builtin type names the struct reader takes as a bare field type: every primitive name (`xa-prim-type-name-p`, with
 * `num` and `number`, types even when a declaration shadows them) but the keywords `xa-is-type-expr-loop` refuses.
 */
export function xaModGenBuiltinTypeP(s: unknown): unknown {
  return (
    al_truthy(xaPrimTypeNameP(s))
      ? al_bool((!(al_truthy(xaStrIn(
        s,
        "values",
        "struct",
        "data",
        "type",
        "module",
        "import",
        "t",
        "nil",
        "_",
        "?",
        "or",
        "tuple"
      )))))
      : null
  );
}

/**
 * The lowercase names (a set) of the struct, defstruct, data and type declarations the struct reader knows as declared
 * types: each written directly at top level or as the form of a `(__xa_mod_top mod form)` wrapper, whose headers
 * `xa-mac-collect-hdrs` registers (a `progn` body is not registered, so its types stay unknown to the reader).
 */
export function xaModGenDecls(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f0 = head(forms);
    const f = ((al_equal(xaModGenHead(f0), "__xa_mod_top") && pairp(tail(tail(f0)))) ? nth(2n, f0) : f0);
    const declP = (
      pairp(f)
        ? (
          symbolp(head(f))
            ? (
              pairp(tail(f))
                ? xaStrIn(stringDowncase(al_str(head(f))), "struct", "defstruct", "data", "type")
                : null
            )
            : null
        )
        : null
    );
    const nm = (al_truthy(declP) ? xaModGenHdrStr(f) : "");
    return xaModGenDecls(tail(forms), (al_equal(nm, "") ? acc : xaAvlPut(nm, true, acc)));
  }
}

/**
 * Rejects a forged `/` in a member name of struct/defstruct/data declaration `f` (head `hn`), whose generated
 * constructor, predicate or accessor would define another module's qualified function: every struct field (read with
 * `decls`, `xa-mod-gen-sfields`) and variant field must be `/`-free under any type name, and every variant too under an
 * unqualified type; a module's own flattened `(data m/T m/V ...)` keeps each variant under its type's prefix `m/`.
 */
export function xaModChkDeclMembers(hn: unknown, f: unknown, decls: unknown): unknown {
  const nm = xaModGenHdrStr(f);
  const sl = xaModLastSlash(nm, 0n, -1n);
  if (al_equal(hn, "data")) {
    return xaModChkVariantMembers(tail(tail(f)), ((sl < 0n) ? "" : al_sub(nm, 0n, (sl + 1n))));
  } else {
    return xaModChkNoSlashNames(xaModGenSfields(nth(1n, f), tail(tail(f)), decls));
  }
}

/**
 * Checks data variants `vars` for `xa-mod-chk-decl-members`: a variant name may carry `/` only inside the prefix `pfx`
 * of its qualified type (empty for an unqualified type), and a variant field never.
 */
export function xaModChkVariantMembers(vars: unknown, pfx: unknown): unknown {
  if ((!pairp(vars))) {
    return true;
  } else {
    const v = head(vars);
    const vs = (pairp(v) ? head(v) : v);
    const vn = ((symbolp(vs) && (!(vs === null))) ? stringDowncase(al_str(vs)) : "");
    const ownP = (
      al_bool((al_len(pfx) > 0n)) &&
      (al_bool((al_len(vn) >= al_len(pfx))) && al_equal(al_sub(vn, 0n, al_len(pfx)), pfx))
    );
    const _vn = (
      (stringFind(vn, "/", (al_truthy(ownP) ? al_len(pfx) : 0n)) >= 0n)
        ? (() => { throw new Error(("Module error: identifier cannot contain '/': " + al_str(vs))); })()
        : true
    );
    const _vf = (pairp(v) ? xaModChkNoSlashNames(tail(v)) : true);
    return xaModChkVariantMembers(tail(vars), pfx);
  }
}

/** Rejects a `/` in the name of any field spec of `specs` (a bare name or `(name T ...)`). */
export function xaModChkNoSlashNames(specs: unknown): unknown {
  if ((!pairp(specs))) {
    return true;
  } else {
    const fs = xaMacFieldName(head(specs));
    const _ok = (
      (symbolp(fs) && (!(fs === null)) && (stringFind(al_str(fs), "/", 0n) >= 0n))
        ? (() => { throw new Error(("Module error: identifier cannot contain '/': " + al_str(fs))); })()
        : true
    );
    return xaModChkNoSlashNames(tail(specs));
  }
}

/**
 * The field specs of struct specs `r2` that name a field however the reader takes a lone list spec: a lone `(a X)` or
 * `(a X (pred ...))` gives only `a` (X is a field only when it is no type, so then it carries no `/`, and only the
 * declared-type-aware guard can tell a refinement from a field); every other spec list is all fields.
 */
export function xaModGenSureFields(r2: unknown): unknown {
  const f0 = ((pairp(r2) && (tail(r2) === null)) ? head(r2) : null);
  if ((!pairp(f0))) {
    return r2;
  } else if ((symbolp(head(f0)) && pairp(tail(f0)) && al_truthy(xaRefFieldTailOkP(tail(tail(f0)))))) {
    return [head(f0)];
  } else {
    return f0;
  }
}

/** Whether some symbol of list `xs` has the lowercase name `s`. */
export function xaModGenSymInP(s: unknown, xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)) && al_equal(stringDowncase(al_str(head(xs))), s))) {
    return true;
  } else {
    return xaModGenSymInP(s, tail(xs));
  }
}

/** The `/`-free constructor, predicate and field accessor names of data variants `vars`, onto `acc`. */
export function xaModGenVariantNames(vars: unknown, acc: unknown): unknown {
  if ((!pairp(vars))) {
    return acc;
  } else {
    const v = head(vars);
    const vs = (pairp(v) ? head(v) : v);
    const vn = ((symbolp(vs) && (!(vs === null))) ? stringDowncase(al_str(vs)) : "");
    return xaModGenVariantNames(tail(vars), ((al_equal(vn, "") || (stringFind(vn, "/", 0n) >= 0n)) ? acc : (pairp(v) ? xaMresVfieldNames(vn, tail(v), cons(vn, cons((vn + "-p"), acc))) : cons(vn, cons((vn + "-p"), acc)))));
  }
}

/**
 * True when generated definitions `a` and `b` are equal up to a consistent renaming of the gensym ids (`__mg_<id>_`) of
 * their local names, so two expansions of one hygienic macro match. A gensym in `pins` (it names a global or is used as
 * data somewhere) must match exactly: copies that call their own expansion's hidden helper, or compare against their
 * own expansion's quoted tag, never compare equal.
 */
export function xaModGenSameP(a: unknown, b: unknown, pins: unknown): unknown {
  return (
    al_equal(a, b)
      ? true
      : xaMpmTokensEq(xaModGenCanon([a], null, null, 0n, pins), xaModGenCanon([b], null, null, 0n, pins))
  );
}

/** `xa-mpm-canon-loop` keeping every symbol of `pins` (lowercase names) as a plain symbol. */
export function xaModGenCanon(stk: unknown, acc: unknown, idmap: unknown, nid: unknown, pins: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((x === null)) {
      return xaModGenCanon(rem, cons(cons("n", null), acc), idmap, nid, pins);
    } else if (symbolp(x)) {
      const s = al_str(x);
      const ls = stringDowncase(s);
      const sp = ((xaAvlGet(ls, pins) === null) ? xaMpmMgSpan(ls) : null);
      if ((sp === null)) {
        return xaModGenCanon(rem, cons(cons("s", s), acc), idmap, nid, pins);
      } else {
        const id = al_sub(s, (head(sp) + 5n), tail(sp));
        const hit = xaAvlGet(id, idmap);
        const k = ((hit === null) ? nid : tail(hit));
        return xaModGenCanon(rem, cons(
          cons("g", (al_sub(s, 0n, head(sp)) + "__mg_c" + al_str(k) + al_sub(s, tail(sp), al_len(s)))),
          acc
        ), ((hit === null) ? xaAvlPut(id, k, idmap) : idmap), ((hit === null) ? (nid + 1n) : nid), pins);
      }
    } else if (pairp(x)) {
      return xaModGenCanon(cons(head(x), cons(tail(x), rem)), cons(cons("p", null), acc), idmap, nid, pins);
    } else if (vecp(x)) {
      return xaModGenCanon(xaUmacPushVec(x, 0n, al_len(x), rem), cons(cons("v", al_len(x)), acc), idmap, nid, pins);
    } else {
      return xaModGenCanon(rem, cons(cons("a", x), acc), idmap, nid, pins);
    }
  }
}

/**
 * The gensym-bearing (`__mg_`) names (lowercase set) that `xa-mod-gen-same-p` must compare exactly, over the top-level
 * `units`: global names (definition names, struct/data type and helper names, read with the declared types `decls`)
 * and every gensym used as data (`xa-mod-gen-pin-walk`); in any other top-level form, every gensym. What is left is a
 * gensym used only as a local name inside one definition, whose consistent renaming keeps the definition's meaning.
 */
export function xaModGenPins(units: unknown, acc: unknown, decls: unknown): unknown {
  if ((units === null)) {
    return acc;
  } else {
    const f = tail(head(units));
    const hn = xaModGenHead(f);
    return xaModGenPins(tail(units), (al_truthy(xaStrIn(hn, "def", "def-", "defun", "defun-local")) ? xaModGenPinWalk([cons(f, null)], xaModGenPinStrs([xaModGenHdrStr(f)], acc)) : (al_truthy(xaStrIn(hn, "struct", "defstruct", "data")) ? xaModGenPinWalk([cons(f, null)], xaModGenPinStrs(cons(xaModGenHdrStr(f), xaModGenDeclNames(hn, f, decls)), acc)) : xaModGenPinWalk([cons(f, true)], acc))), decls);
  }
}

/** Adds each gensym-bearing name of `strs` to the set `acc`. */
export function xaModGenPinStrs(strs: unknown, acc: unknown): unknown {
  if ((strs === null)) {
    return acc;
  } else if ((stringFind(head(strs), "__mg_", 0n) >= 0n)) {
    return xaModGenPinStrs(tail(strs), xaAvlPut(head(strs), true, acc));
  } else {
    return xaModGenPinStrs(tail(strs), acc);
  }
}

/**
 * Adds to the set `acc` the lowercase name of every gensym-bearing symbol of the work list `stk` of `(x . data)` items
 * that sits in a data position (`data` non-nil): under `quote`, in a vector literal (a raw vector or its `__xa_vec_lit`
 * form), among `case` keys, as the key of a `(record ...)` / `(!record ...)` field (a map key), or inside a
 * `quasiquote` template, whose depth `data` counts so an evaluated `,x` / `,@x` hole stays code.
 */
export function xaModGenPinWalk(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(head(stk));
    const d = tail(head(stk));
    const rem = tail(stk);
    const hn = ((pairp(x) && symbolp(head(x)) && (!(head(x) === null))) ? stringDowncase(al_str(head(x))) : "");
    if ((symbolp(x) && (!(x === null)))) {
      return xaModGenPinWalk(rem, (al_truthy(d) ? xaModGenPinStrs([stringDowncase(al_str(x))], acc) : acc));
    } else if (al_truthy(xaStrIn(hn, "quote", "__xa_vec_lit"))) {
      return xaModGenPinWalk(cons(cons(tail(x), true), rem), acc);
    } else if (al_equal(hn, "quasiquote")) {
      return xaModGenPinWalk(cons(cons(tail(x), ((d === null) ? 1n : (al_eq(d, true) ? true : (d + 1n)))), rem), acc);
    } else if ((al_truthy(xaStrIn(hn, "unquote", "unquote-splicing")) && numberp(d))) {
      return xaModGenPinWalk(cons(cons(tail(x), ((d > 1n) ? (d - 1n) : null)), rem), acc);
    } else if ((al_equal(hn, "case") && pairp(tail(x)))) {
      return xaModGenPinWalk(cons(cons(nth(1n, x), d), xaModGenPinClauses(tail(tail(x)), d, rem)), acc);
    } else if (al_truthy(xaStrIn(hn, "record", "!record"))) {
      return xaModGenPinWalk(xaModGenPinRec(tail(x), d, rem), acc);
    } else if (pairp(x)) {
      return xaModGenPinWalk(cons(cons(head(x), d), cons(cons(tail(x), d), rem)), acc);
    } else if (vecp(x)) {
      return xaModGenPinWalk(xaModGenPinVec(x, 0n, al_len(x), rem), acc);
    } else {
      return xaModGenPinWalk(rem, acc);
    }
  }
}

/**
 * Pushes the items `its` of a record type onto `rem` for `xa-mod-gen-pin-walk`: each field's key as data, the rest of
 * the field (`:opt` and its type) and every other item (`&open` and a row variable) as `d`.
 */
export function xaModGenPinRec(its: unknown, d: unknown, rem: unknown): unknown {
  if ((!pairp(its))) {
    return cons(cons(its, d), rem);
  } else if (pairp(head(its))) {
    return xaModGenPinRec(tail(its), d, cons(cons(head(head(its)), true), cons(cons(tail(head(its)), d), rem)));
  } else {
    return xaModGenPinRec(tail(its), d, cons(cons(head(its), d), rem));
  }
}

/** Pushes the elements of vector `v` from index `i` onto `rem` as data items. */
export function xaModGenPinVec(v: unknown, i: unknown, n: unknown, rem: unknown): unknown {
  if ((i >= n)) {
    return rem;
  } else {
    return xaModGenPinVec(v, (i + 1n), n, cons(cons(al_at(v, i), true), rem));
  }
}

/** Pushes the `case` clauses `cls` onto `rem` for `xa-mod-gen-pin-walk`: each clause's keys as data, its body as `d`. */
export function xaModGenPinClauses(cls: unknown, d: unknown, rem: unknown): unknown {
  if ((!pairp(cls))) {
    return cons(cons(cls, d), rem);
  } else if (pairp(head(cls))) {
    return xaModGenPinClauses(tail(cls), d, cons(cons(head(head(cls)), true), cons(cons(tail(head(cls)), d), rem)));
  } else {
    return xaModGenPinClauses(tail(cls), d, cons(cons(head(cls), d), rem));
  }
}

/** Non-stripping pre-pass checking module privacy and `authcounts` before alias expansion or between macro waves. */
export function xaModChkPrivsPre(forms: unknown): unknown {
  const mr = xaModFindPrivmeta(forms, null, null, null, null);
  if ((nth(0n, mr) === null)) {
    return true;
  } else {
    const _ok = xaModEnforceLoop(forms, nth(1n, mr), nth(2n, mr), nth(3n, mr), true, null);
    return true;
  }
}

/** Entry point running post-expansion module privacy and authorization enforcement whenever module metadata is present. */
export function xaModEnforcePrivs(forms: unknown): unknown {
  return xaModEnforcePrivsOpts(forms, true);
}

/** Extracts the function name symbol from either a plain symbol or a generic `(name tp1 ...)` header. */
export function xaDefHdrName(hdr: unknown): unknown {
  if (symbolp(hdr)) {
    return hdr;
  } else if ((pairp(hdr) && symbolp(head(hdr)))) {
    return head(hdr);
  } else {
    return null;
  }
}

/** Fast-path scan checking whether top-level forms or XIF metas contain any `(type ...)` alias definitions. */
export function xaTaHasAliasP(forms: unknown, ifm: unknown): unknown {
  if (pairp(forms)) {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "type"))) {
      return true;
    } else {
      return xaTaHasAliasP(tail(forms), ifm);
    }
  } else if (pairp(ifm)) {
    const m = head(ifm);
    if ((pairp(m) && symbolp(head(m)) && al_equal(stringDowncase(al_str(head(m))), "__xa_type_meta"))) {
      return true;
    } else {
      return xaTaHasAliasP(null, tail(ifm));
    }
  } else {
    return null;
  }
}

/** Collects lowercased `struct`/`defstruct`/`data` and XIF meta type names with arities to detect alias collisions. */
export function xaTaCollectSdLoop(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "struct") || al_equal(hn, "defstruct") || al_equal(hn, "data"))) {
        const hinfo = xaParseTypeHdr(nth(1n, f), (al_equal(hn, "data") ? "Data error" : "Struct error"));
        return xaTaCollectSdLoop(tail(forms), xaTaSdMarkNt(nth(0n, hinfo), xaNtCarrierP(f), xaAvlPut(nth(0n, hinfo), nth(1n, hinfo), acc)));
      } else if (al_truthy(xaNtMetaFormP(f))) {
        return xaTaCollectSdLoop(tail(forms), xaTaSdMarkNt(nth(1n, f), true, xaAvlPut(nth(1n, f), nth(2n, f), acc)));
      } else if ((al_equal(hn, "__xa_struct_meta") || al_equal(hn, "__xa_data_meta"))) {
        const nt = ((pairp(tail(tail(tail(tail(f))))) && numberp(nth(4n, f))) ? nth(4n, f) : 0n);
        return xaTaCollectSdLoop(tail(forms), xaAvlPut(nth(1n, f), nt, acc));
      } else {
        return xaTaCollectSdLoop(tail(forms), acc);
      }
    } else {
      return xaTaCollectSdLoop(tail(forms), acc);
    }
  }
}

/**
 * Adds newtype name `nm` (when `nt-p`, for a carrier struct or a newtype record) to the reserved ` ?nts` name set of
 * `sdmap`, which tells `xa-ta-rw-type` a newtype from a declared struct; `xa-ta-put-decls` skips the key.
 */
export function xaTaSdMarkNt(nm: unknown, ntP: unknown, sdmap: unknown): unknown {
  if (al_truthy(ntP)) {
    return xaAvlPut(" ?nts", xaAvlPut(nm, true, xaSbGetVal(" ?nts", sdmap)), sdmap);
  } else {
    return sdmap;
  }
}

/**
 * Validates that a `__xa_type_meta` type-parameter list is a proper list of distinct non-reserved strings.
 * An `!e` entry is an EFFECT parameter and is accepted under the same rules a `(type (Handler !e) ...)`
 * header parses, so a cross-unit effect-parameterized alias survives XIF/XAO interface validation.
 */
export function xaTaValidTparamsP(tps: unknown, seen: unknown): unknown {
  if ((tps === null)) {
    return true;
  } else if ((pairp(tps) === null)) {
    return null;
  } else {
    const p = head(tps);
    if ((stringp(p) === null)) {
      return null;
    } else {
      const low = stringDowncase(p);
      if ((al_equal(al_len(p), 0n) || (stringFind(p, "/", 0n) >= 0n))) {
        return null;
      } else if (al_equal(al_at(p, 0n), 33n)) {
        const en = ((al_len(low) > 1n) ? al_sub(low, 1n, al_len(low)) : "");
        if ((al_equal(al_len(en), 0n) ||
          al_equal(en, "pure") ||
          al_truthy(xaCapNameValidP(en)) ||
          al_truthy(xaTypeFbipBaseP(en)) ||
          (!(xaSbHasP(low, seen) === null)))) {
          return null;
        } else {
          return xaTaValidTparamsP(tail(tps), xaAvlPut(low, true, seen));
        }
      } else if (al_truthy(xaPrimTypeNameP(low))) {
        return null;
      } else if ((!(xaSbHasP(low, seen) === null))) {
        return null;
      } else {
        return xaTaValidTparamsP(tail(tps), xaAvlPut(low, true, seen));
      }
    }
  }
}

/**
 * Validates the shape and invariants of an `(__xa_type_meta name arity tparams target [refined])` XIF record.
 * The optional 6th slot is the Wave-T12 refined-alias marker and may only be `t`: XIF1 carries an alias
 * TARGET but not its refinement predicate, so the marker is what lets an importing unit fail closed.
 */
export function xaTaValidMetaP(m: unknown): unknown {
  return (
    pairp(m)
      ? (
        al_truthy(xaProperListP(m))
          ? (
            al_truthy((
              al_equal(xaListLen(m), 5n)
                ? true
                : (
                  al_equal(xaListLen(m), 6n)
                    ? (al_eq(nth(5n, m), true) ? true : xaRefMarkShapeP(nth(5n, m)))
                    : null
                )
            ))
              ? (
                symbolp(head(m))
                  ? (
                    al_equal(stringDowncase(al_str(head(m))), "__xa_type_meta")
                      ? (() => {
                        const nm = nth(1n, m);
                        const ar = nth(2n, m);
                        const tps = nth(3n, m);
                        return (
                          stringp(nm)
                            ? (
                              (al_len(nm) > 0n)
                                ? (
                                  (!(al_equal(al_at(nm, 0n), 33n)))
                                    ? (
                                      (xaBuiltinTypeNameP(stringDowncase(nm)) === null)
                                        ? (
                                          numberp(ar)
                                            ? (
                                              al_truthy(xaFixnumFits(ar))
                                                ? (
                                                  (ar >= 0n)
                                                    ? (al_truthy(xaTaValidTparamsP(tps, null)) ? al_equal(xaListLen(tps), ar) : null)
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
                      })()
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

/**
 * Seeds the type-alias table from sibling-module `(__xa_type_meta name arity tparams target)` XIF records,
 * rejecting malformed records, builtin hijacks, and struct/data collisions.
 */
export function xaTaSeedMetas(ifm: unknown, sdmap: unknown, tamap: unknown): unknown {
  if ((ifm === null)) {
    return tamap;
  } else {
    const m = head(ifm);
    if ((pairp(m) && symbolp(head(m)) && al_equal(stringDowncase(al_str(head(m))), "__xa_type_meta"))) {
      if ((xaTaValidMetaP(m) === null)) {
        throw new Error("Type error: malformed __xa_type_meta record");
      } else {
        const nm = stringDowncase(nth(1n, m));
        const ent = (
          al_equal(xaListLen(m), 6n)
            ? [nth(2n, m), nth(3n, m), nth(4n, m), nth(5n, m)]
            : [nth(2n, m), nth(3n, m), nth(4n, m)]
        );
        const prev = xaAvlGet(nm, tamap);
        if ((!(xaSbHasP(nm, sdmap) === null))) {
          throw new Error(("Type error: type alias " + (nm + " conflicts with struct/data definition")));
        } else if (((!(prev === null)) && (!(al_equal(tail(prev), ent))))) {
          throw new Error(("Type error: duplicate type alias " + nm));
        } else {
          return xaTaSeedMetas(tail(ifm), sdmap, xaAvlPut(nm, ent, tamap));
        }
      }
    } else {
      return xaTaSeedMetas(tail(ifm), sdmap, tamap);
    }
  }
}

/** Collects and validates top-level `(type hdr target)` definitions, rejecting builtins, duplicates, and struct/data collisions. */
export function xaTaCollectAliases(forms: unknown, sdmap: unknown, tamap: unknown, order: unknown): unknown {
  if ((forms === null)) {
    return cons(tamap, reverse(order));
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "type"))) {
      if (((xaProperListP(f) === null) || (!(al_equal(xaListLen(f), 3n))))) {
        throw new Error("Type error: expected (type Name Target)");
      } else {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Type error");
        const tname = nth(0n, hinfo);
        const ar = nth(1n, hinfo);
        const tps = nth(2n, hinfo);
        const tgt = nth(2n, f);
        const _effok = xaValidateTdeclEffs([tgt], xaHdrEffparamsOnly(tps, null));
        if ((al_equal(al_len(tname), 0n) || al_equal(al_at(tname, 0n), 33n))) {
          throw new Error(("Type error: invalid type alias name " + tname));
        } else if (al_equal(al_at(tname, 0n), 32n)) {
          return xaRecChkDeclName(tname);
        } else if (al_truthy(xaBuiltinTypeNameP(tname))) {
          throw new Error(("Type error: cannot redefine builtin type " + tname));
        } else if ((!(xaSbHasP(tname, tamap) === null))) {
          throw new Error(("Type error: duplicate type alias " + tname));
        } else if ((!(xaSbHasP(tname, sdmap) === null))) {
          throw new Error(("Type error: type alias " + (tname + " conflicts with struct/data definition")));
        } else {
          return xaTaCollectAliases(tail(forms), sdmap, xaAvlPut(tname, [ar, tps, tgt], tamap), cons(tname, order));
        }
      }
    } else {
      return xaTaCollectAliases(tail(forms), sdmap, tamap, order);
    }
  }
}

/** Builds an identity substitution map for enclosing generic type parameters so they shadow top-level type aliases. */
export function xaTaTpsetSubmap(tps: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return acc;
  } else {
    return xaTaTpsetSubmap(tail(tps), xaAvlPut(head(tps), stringToSymbol(head(tps)), acc));
  }
}

/** Zips formal type-alias parameters with already-expanded argument types into a fresh capture-avoiding substitution map. */
export function xaTaBindSubmap(tps: unknown, vals: unknown, acc: unknown): unknown {
  if (((tps === null) || (vals === null))) {
    return acc;
  } else {
    return xaTaBindSubmap(tail(tps), tail(vals), xaAvlPut(head(tps), head(vals), acc));
  }
}

/**
 * Explicit-stack type-alias expander enforcing arity, capture-avoiding substitution (wrapping bare 0-arity
 * struct/data names inside alias bodies as `(struct Name)`), cycle detection, and a work bound: `steps0` starts at
 * minus the budget and every visited node (plus every alias application) counts one step until it passes 0.
 */
export function xaTaExpEval(texpr: unknown, submap: unknown, vis: unknown, sdmap: unknown, tamap: unknown, kstk: unknown, steps0: unknown): unknown {
  const steps = (steps0 + 1n);
  return xaTaExpEvalAt(texpr, submap, vis, sdmap, tamap, kstk, steps);
}

/** Dispatch body of `xa-ta-exp-eval` for one node once its visit has been charged to `steps`. */
export function xaTaExpEvalAt(texpr: unknown, submap: unknown, vis: unknown, sdmap: unknown, tamap: unknown, kstk: unknown, steps: unknown): unknown {
  if ((steps > 0n)) {
    throw new Error("Type error: type alias expansion limit exceeded");
  } else if (symbolp(texpr)) {
    const low = stringDowncase(al_str(texpr));
    const shit = xaAvlGet(low, submap);
    if ((!(shit === null))) {
      return xaTaExpCont(tail(shit), sdmap, tamap, kstk, steps);
    } else {
      const ent = xaSbGetVal(low, tamap);
      if ((ent === null)) {
        const arity = (al_truthy(vis) ? xaSbGetVal(low, sdmap) : null);
        if (al_equal(arity, 0n)) {
          return xaTaExpCont([sym("struct"), texpr], sdmap, tamap, kstk, steps);
        } else {
          return xaTaExpCont(texpr, sdmap, tamap, kstk, steps);
        }
      } else {
        const _fr = xaTaChkForeignRefined(low, ent);
        const ar = head(ent);
        const tgt = nth(2n, ent);
        if ((ar > 0n)) {
          throw new Error(("Type error: Type alias " + (low + (" expects " + (al_str(ar) + (al_equal(ar, 1n) ? " type argument, got 0" : " type arguments, got 0"))))));
        } else if ((!(xaSbHasP(low, vis) === null))) {
          throw new Error(("Type error: cyclic type alias " + low));
        } else {
          return xaTaExpEval(tgt, null, xaAvlPut(low, true, vis), sdmap, tamap, kstk, (steps + 1n));
        }
      }
    }
  } else if ((pairp(texpr) && al_truthy(xaProperListP(texpr)) && symbolp(head(texpr)))) {
    const hd = head(texpr);
    const hs = stringDowncase(al_str(hd));
    const args = tail(texpr);
    if ((al_equal(hs, "struct") || al_equal(hs, "quote"))) {
      return xaTaExpCont(texpr, sdmap, tamap, kstk, steps);
    } else if (al_equal(hs, "fn")) {
      const alen = xaListLen(args);
      if (((al_equal(alen, 2n) || al_equal(alen, 3n)) && al_truthy(xaProperListP(head(args))))) {
        const fps = head(args);
        const fret = nth(1n, args);
        const haseff = al_equal(alen, 3n);
        const feff = (al_equal(alen, 3n) ? xaTaSubEff(nth(2n, args), submap) : null);
        if ((fps === null)) {
          return xaTaExpEval(fret, submap, vis, sdmap, tamap, cons([2n, hd, null, haseff, feff], kstk), steps);
        } else {
          return xaTaExpEval(head(fps), submap, vis, sdmap, tamap, cons([1n, hd, null, tail(fps), fret, submap, vis, haseff, feff], kstk), steps);
        }
      } else {
        return xaTaExpCont(texpr, sdmap, tamap, kstk, steps);
      }
    } else {
      const ent = xaSbGetVal(hs, tamap);
      if (al_truthy(ent)) {
        const _fr = xaTaChkForeignRefined(hs, ent);
        const ar = head(ent);
        const tps = nth(1n, ent);
        const tgt = nth(2n, ent);
        const got = xaListLen(args);
        if ((!(al_equal(ar, got)))) {
          throw new Error(("Type error: Type alias " + (hs + (" expects " + (al_str(ar) + ((al_equal(ar, 1n) ? " type argument, got " : " type arguments, got ") + al_str(got)))))));
        } else if ((!(xaSbHasP(hs, vis) === null))) {
          throw new Error(("Type error: cyclic type alias " + hs));
        } else if ((args === null)) {
          return xaTaExpEval(tgt, null, xaAvlPut(hs, true, vis), sdmap, tamap, kstk, (steps + 1n));
        } else {
          return xaTaExpEval(head(args), submap, vis, sdmap, tamap, cons([3n, hs, tps, tgt, null, tail(args), submap, vis], kstk), (steps + 1n));
        }
      } else if ((args === null)) {
        return xaTaExpCont(texpr, sdmap, tamap, kstk, steps);
      } else {
        return xaTaExpEval(head(args), submap, vis, sdmap, tamap, cons([0n, hd, null, tail(args), submap, vis], kstk), steps);
      }
    }
  } else {
    return xaTaExpCont(texpr, sdmap, tamap, kstk, steps);
  }
}

/**
 * Continuation machine for `xa-ta-exp-eval` rebuilding expanded type constructors, `fn` signatures, and alias instantiations
 * (a bottom `(4)` frame returns `(value . steps)` so callers can charge the work to a shared budget).
 */
export function xaTaExpCont(val: unknown, sdmap: unknown, tamap: unknown, kstk: unknown, steps: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const ndone = cons(val, nth(2n, fr));
      const todo = nth(3n, fr);
      if ((todo === null)) {
        return xaTaExpCont(cons(nth(1n, fr), reverse(ndone)), sdmap, tamap, rem, steps);
      } else {
        return xaTaExpEval(head(todo), nth(4n, fr), nth(5n, fr), sdmap, tamap, cons([0n, nth(1n, fr), ndone, tail(todo), nth(4n, fr), nth(5n, fr)], rem), steps);
      }
    } else if (al_equal(kind, 1n)) {
      const ndone = cons(val, nth(2n, fr));
      const todo = nth(3n, fr);
      if ((todo === null)) {
        return xaTaExpEval(nth(4n, fr), nth(5n, fr), nth(6n, fr), sdmap, tamap, cons([2n, nth(1n, fr), reverse(ndone), nth(7n, fr), nth(8n, fr)], rem), steps);
      } else {
        return xaTaExpEval(head(todo), nth(5n, fr), nth(6n, fr), sdmap, tamap, cons(
          [
            1n,
            nth(1n, fr),
            ndone,
            tail(todo),
            nth(4n, fr),
            nth(5n, fr),
            nth(6n, fr),
            nth(7n, fr),
            nth(8n, fr)
          ],
          rem
        ), steps);
      }
    } else if (al_equal(kind, 2n)) {
      if (al_truthy(nth(3n, fr))) {
        return xaTaExpCont([nth(1n, fr), nth(2n, fr), val, nth(4n, fr)], sdmap, tamap, rem, steps);
      } else {
        return xaTaExpCont([nth(1n, fr), nth(2n, fr), val], sdmap, tamap, rem, steps);
      }
    } else if (al_equal(kind, 4n)) {
      return cons(val, steps);
    } else {
      const ndone = cons(val, nth(4n, fr));
      const todo = nth(5n, fr);
      if ((todo === null)) {
        const sub1 = xaTaBindSubmap(nth(2n, fr), reverse(ndone), null);
        return xaTaExpEval(nth(3n, fr), sub1, xaAvlPut(nth(1n, fr), true, nth(7n, fr)), sdmap, tamap, rem, (steps + 1n));
      } else {
        return xaTaExpEval(head(todo), nth(6n, fr), nth(7n, fr), sdmap, tamap, cons([3n, nth(1n, fr), nth(2n, fr), nth(3n, fr), ndone, tail(todo), nth(6n, fr), nth(7n, fr)], rem), steps);
      }
    }
  }
}

/** Per-expansion type size/work cap (`tlim`): 2048 nodes in the Tier-1 sandbox (`nodelim` > 0), 100000 otherwise. */
export function xaTaTypeLim(nodelim: unknown): unknown {
  if ((nodelim > 0n)) {
    return 2048n;
  } else {
    return 100000n;
  }
}

/** Total budget for eagerly expanding every declared alias (used or not): the sandbox node limit, else 1000000. */
export function xaTaTotalLim(nodelim: unknown): unknown {
  if ((nodelim > 0n)) {
    return nodelim;
  } else {
    return 1000000n;
  }
}

/**
 * Rejects an expanded type whose tree size (shared alias arguments counted once per occurrence) exceeds `lim`
 * nodes, so every later tree walk over it stays bounded; returns the node count otherwise.
 */
export function xaTaChkSize(etgt: unknown, lim: unknown): unknown {
  const n = (pairp(etgt) ? xaMacCountNodesLim([etgt], 0n, lim) : 1n);
  if ((n > lim)) {
    throw new Error("Type error: type alias expansion exceeds the type size budget");
  } else {
    return n;
  }
}

/**
 * Expands all type aliases inside a single surface type expression under active type-parameter shadowing `submap`,
 * bounding both the expansion work and the expanded tree size by `tlim`.
 */
export function xaTaRwType(texpr: unknown, submap: unknown, sdmap: unknown, tamap: unknown, tlim: unknown): unknown {
  const et = xaTaExpEval(texpr, submap, null, sdmap, tamap, null, (0n - tlim));
  const _n = xaTaChkSize(et, tlim);
  const nts = xaSbGetVal(" ?nts", sdmap);
  if ((nts === null)) {
    return et;
  } else {
    return xaTaUnwrapNt(et, submap, nts);
  }
}

/**
 * Gives back the nominal `N` for every `(struct N)` reference the expansion wrote for a newtype `N` of the name set
 * `nts`, unless a type variable of `submap` shadows `N` (there the reference keeps the newtype apart from the variable):
 * an alias naming a newtype stands for the newtype, as the bare name does, and not for its carrier struct.
 */
export function xaTaUnwrapNt(ty: unknown, submap: unknown, nts: unknown): unknown {
  if ((pairp(ty) === null)) {
    return ty;
  } else if ((symbolp(head(ty)) && al_equal(al_str(head(ty)), "quote"))) {
    return ty;
  } else if ((symbolp(head(ty)) &&
    al_equal(stringDowncase(al_str(head(ty))), "struct") &&
    pairp(tail(ty)) &&
    (tail(tail(ty)) === null) &&
    symbolp(nth(1n, ty)) &&
    (!(nth(1n, ty) === null)))) {
    const low = stringDowncase(al_str(nth(1n, ty)));
    if ((al_truthy(xaSbHasP(low, nts)) && (xaAvlGet(low, submap) === null))) {
      return nth(1n, ty);
    } else {
      return ty;
    }
  } else {
    return xaTaUnwrapNtList(ty, submap, nts, null);
  }
}

/** Spine walk of `xa-ta-unwrap-nt`, preserving a dotted tail. */
export function xaTaUnwrapNtList(xs: unknown, submap: unknown, nts: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return xaRevPrepend(acc, xs);
  } else {
    return xaTaUnwrapNtList(tail(xs), submap, nts, cons(xaTaUnwrapNt(head(xs), submap, nts), acc));
  }
}

/** Validates a fully expanded type-alias target expression against declared types and the alias's own `tpset`. */
export function xaTaCheckTarget(etgt: unknown, declstbl: unknown, tpset: unknown): unknown {
  const _v = xaNormTypeValidateLoop([cons(etgt, null)], declstbl, null, tpset, null);
  if (symbolp(etgt)) {
    const s = stringDowncase(al_str(etgt));
    if (((al_len(s) > 0n) && al_equal(al_at(s, 0n), 33n))) {
      return true;
    } else if (al_truthy(xaPrimTypeNameInP(s, declstbl, null))) {
      if ((al_equal(s, "values") ||
        al_equal(s, "struct") ||
        al_equal(s, "data") ||
        al_equal(s, "type") ||
        al_equal(s, "module") ||
        al_equal(s, "import") ||
        al_equal(s, "t") ||
        al_equal(s, "nil") ||
        al_equal(s, "_") ||
        al_equal(s, "?") ||
        al_equal(s, "tuple"))) {
        throw new Error(("Type error: invalid type alias target " + s));
      } else {
        return true;
      }
    } else if (((!(tpset === null)) && (!(xaSbHasP(s, tpset) === null)))) {
      return true;
    } else if ((!(xaLookupTdeclInfo(s, declstbl, null) === null))) {
      return true;
    } else {
      throw new Error(("Type error: unknown type " + s));
    }
  } else if (pairp(etgt)) {
    return true;
  } else {
    throw new Error(("Type error: invalid type alias target " + al_str(etgt)));
  }
}

/**
 * Eagerly expands every declared alias body to catch unused cycles/arity/unknown-type errors and builds `__xa_type_meta`
 * records. Expansion work plus expanded size of all aliases share one `budget` (each also capped by `tlim`), so even
 * unused declarations (`(type (D1 a) (D0 (D0 a)))` chains) fail fast before any tree walk over their targets.
 */
export function xaTaValidateAll(order: unknown, sdmap: unknown, declstbl: unknown, tamap: unknown, strict: unknown, tlim: unknown, budget: unknown, acc: unknown): unknown {
  if ((order === null)) {
    return reverse(acc);
  } else {
    const nm = head(order);
    const ent = xaSbGetVal(nm, tamap);
    const ar = nth(0n, ent);
    const tps = nth(1n, ent);
    const tgt = nth(2n, ent);
    const tpset = xaStrListToAvl(tps, null);
    const sub0 = xaTaTpsetSubmap(tps, null);
    const vis0 = xaAvlPut(nm, true, null);
    const cap = ((budget < tlim) ? budget : tlim);
    const r = xaTaExpEval(tgt, sub0, vis0, sdmap, tamap, [[4n]], (0n - cap));
    const etgt = head(r);
    const used = (cap + tail(r));
    const rest = (budget - used);
    const n = xaTaChkSize(etgt, ((rest < tlim) ? rest : tlim));
    const _chk = (al_truthy(strict) ? xaTaCheckTarget(etgt, declstbl, tpset) : true);
    return xaTaValidateAll(tail(order), sdmap, declstbl, tamap, strict, tlim, (rest - n), cons([sym("__xa_type_meta"), nm, ar, tps, etgt], acc));
  }
}

/** Explicit-stack helper expanding alias types inside a list of expressions. */
export function xaTaRwExprList(xs: unknown, submap: unknown, sdmap: unknown, tamap: unknown, tlim: unknown, kstk: unknown): unknown {
  if ((xs === null)) {
    return xaTaRwExprCont(null, submap, sdmap, tamap, tlim, kstk);
  } else {
    return xaTaRwExprEval(head(xs), submap, sdmap, tamap, tlim, cons([0n, null, tail(xs)], kstk));
  }
}

/** Explicit-stack helper expanding alias types inside `case`/`match`/`recv-match` clause bodies while keeping keys/patterns intact. */
export function xaTaRwExprClauses(cls: unknown, isrecv: unknown, submap: unknown, sdmap: unknown, tamap: unknown, tlim: unknown, kstk: unknown): unknown {
  if ((cls === null)) {
    return xaTaRwExprCont(null, submap, sdmap, tamap, tlim, kstk);
  } else {
    const cl0 = head(cls);
    if ((pairp(cl0) === null)) {
      return xaTaRwExprClauses(tail(cls), isrecv, submap, sdmap, tamap, tlim, kstk);
    } else if ((al_truthy(isrecv) &&
      pairp(head(cl0)) &&
      symbolp(head(head(cl0))) &&
      al_equal(stringDowncase(al_str(head(head(cl0)))), ":after") &&
      pairp(tail(head(cl0))))) {
      return xaTaRwExprEval(nth(1n, head(cl0)), submap, sdmap, tamap, tlim, cons([5n, null, tail(cls), tail(cl0), isrecv], kstk));
    } else {
      return xaTaRwExprList(tail(cl0), submap, sdmap, tamap, tlim, cons([4n, null, tail(cls), xaTaRwPat(head(cl0), submap, sdmap, tamap, tlim), isrecv], kstk));
    }
  }
}

/** Expands aliases in the typed binders and initializers of an `if-some` / `when-some` binding spec. */
export function xaTaRwSomeSpec(spec: unknown, submap: unknown, sdmap: unknown, tamap: unknown, tlim: unknown): unknown {
  if ((pairp(spec) && symbolp(head(spec)))) {
    return cons(head(spec), xaTaRwSomeInits(tail(spec), submap, sdmap, tamap, tlim, null));
  } else {
    return xaTaRwSomeEnts(spec, submap, sdmap, tamap, tlim, null);
  }
}

/** Rewrites initializer expressions of one binding entry. */
export function xaTaRwSomeInits(es: unknown, submap: unknown, sdmap: unknown, tamap: unknown, tlim: unknown, acc: unknown): unknown {
  if ((pairp(es) === null)) {
    return xaRevPrepend(acc, es);
  } else {
    return xaTaRwSomeInits(tail(es), submap, sdmap, tamap, tlim, cons(xaTaRwExprEval(head(es), submap, sdmap, tamap, tlim, null), acc));
  }
}

/** Rewrites binding-list entries: typed binder types as types, initializers as expressions. */
export function xaTaRwSomeEnts(bs: unknown, submap: unknown, sdmap: unknown, tamap: unknown, tlim: unknown, acc: unknown): unknown {
  if ((pairp(bs) === null)) {
    return xaRevPrepend(acc, bs);
  } else {
    const b = head(bs);
    const nb = (
      pairp(b)
        ? cons(
          xaTaRwBndLhs(b, submap, sdmap, tamap, tlim),
          xaTaRwSomeInits(tail(b), submap, sdmap, tamap, tlim, null)
        )
        : b
    );
    return xaTaRwSomeEnts(tail(bs), submap, sdmap, tamap, tlim, cons(nb, acc));
  }
}

/** Expands aliases in the types of a clause pattern's type patterns and walks its record defaults as expressions. */
export function xaTaRwPat(pat: unknown, submap: unknown, sdmap: unknown, tamap: unknown, tlim: unknown): unknown {
  if ((xaMpatPslotsP(pat) === null)) {
    return pat;
  } else {
    return xaMpatPfill(pat, xaTaRwPslots(xaMpatPslots(pat), submap, sdmap, tamap, tlim, null));
  }
}

/** Rewrites pattern slots: types through `xa-ta-rw-type`, defaults through `xa-ta-rw-expr-eval`. */
export function xaTaRwPslots(slots: unknown, submap: unknown, sdmap: unknown, tamap: unknown, tlim: unknown, acc: unknown): unknown {
  if ((slots === null)) {
    return reverse(acc);
  } else {
    const s = head(slots);
    return xaTaRwPslots(tail(slots), submap, sdmap, tamap, tlim, cons(
      (
        al_equal(head(s), "T")
          ? xaTaRwType(nth(1n, s), submap, sdmap, tamap, tlim)
          : xaTaRwExprEval(nth(1n, s), submap, sdmap, tamap, tlim, null)
      ),
      acc
    ));
  }
}

/**
 * Rewrites a single `let`/`let*`/`par-let` binding LHS to expand any type alias in `((x T) init)`; a malformed typed
 * binder keeps its extra elements or dotted tail so `xa-mac-rw-bnd-type-in` still rejects it.
 */
export function xaTaRwBndLhs(b: unknown, submap: unknown, sdmap: unknown, tamap: unknown, tlim: unknown): unknown {
  if ((pairp(b) && pairp(head(b)) && pairp(tail(head(b))))) {
    return cons(
      head(head(b)),
      cons(xaTaRwType(nth(1n, head(b)), submap, sdmap, tamap, tlim), tail(tail(head(b))))
    );
  } else if (pairp(b)) {
    return head(b);
  } else {
    return b;
  }
}

/**
 * Tests whether a binding list holds only proper untyped `(name init)` pairs, which `xa-ta-rw-expr-eval` rebuilds
 * unchanged (a typed `((x T) init)` binder or any other shape may be rewritten or rejected).
 */
export function xaTaRwBndsPlainP(bnds: unknown): unknown {
  if ((bnds === null)) {
    return true;
  } else if ((pairp(bnds) === null)) {
    return null;
  } else {
    const b = head(bnds);
    if ((pairp(b) &&
      pairp(tail(b)) &&
      (tail(tail(b)) === null) &&
      (!(pairp(head(b)) && pairp(tail(head(b))))))) {
      return xaTaRwBndsPlainP(tail(bnds));
    } else {
      return null;
    }
  }
}

/**
 * Compound-expression step of `xa-rw-need-loop` mode 1, dispatching on the head exactly as `xa-ta-rw-expr-eval` does
 * (symbols are interned case-folded); every form that can carry a type (typed binders, `lambda`, `mv-let`, `bind`,
 * `recv-match`) counts as needing the rewrite.
 */
export function xaTaRwNeedExpr(x: unknown, kind: unknown, rest: unknown, stk: unknown): unknown {
  const hd = head(x);
  const args = tail(x);
  if ((symbolp(hd) === null)) {
    return xaRwNeedLoop(0n, x, xaRwNeedPush(kind, rest, stk), 1n);
  } else {
    switch (hd) {
      case sym("quote"):
      case sym("quasiquote"):
      {
        return xaRwNeedLoop(kind, rest, stk, 1n);
      }
      case sym("let"):
      case sym("let*"):
      {
        return xaTaRwNeedLet(args, kind, rest, stk);
      }
      case sym("par-let"):
      {
        if ((pairp(args) && al_truthy(xaModBndsPairListP(head(args))))) {
          return xaTaRwNeedLet(args, kind, rest, stk);
        } else {
          return xaRwNeedLoop(0n, args, xaRwNeedPush(kind, rest, stk), 1n);
        }
      }
      case sym("lambda"):
      case sym("mv-let"):
      case sym("bind"):
      {
        if (pairp(args)) {
          return true;
        } else {
          return xaRwNeedLoop(kind, rest, stk, 1n);
        }
      }
      case sym("cond"):
      {
        if ((args === null)) {
          return xaRwNeedLoop(kind, rest, stk, 1n);
        } else {
          return xaRwNeedLoop(2n, args, xaRwNeedPush(kind, rest, stk), 1n);
        }
      }
      case sym("case"):
      case sym("match"):
      {
        if (pairp(args)) {
          return xaRwNeedLoop(4n, args, xaRwNeedPush(kind, rest, stk), 1n);
        } else {
          return xaRwNeedLoop(kind, rest, stk, 1n);
        }
      }
      case sym("recv-match"):
      {
        return true;
      }
      default:
      {
        const hn = al_str(hd);
        if (al_truthy(xaStrIn(hn, "if-some", "when-some", "if-match", "when-match"))) {
          return true;
        } else if (al_equal(hn, "__xa_vec_lit")) {
          return xaRwNeedLoop(kind, rest, stk, 1n);
        } else if (al_equal(hn, "__xa_setq")) {
          if (pairp(args)) {
            return xaRwNeedLoop(0n, tail(args), xaRwNeedPush(kind, rest, stk), 1n);
          } else {
            return xaRwNeedLoop(kind, rest, stk, 1n);
          }
        } else {
          return xaRwNeedLoop(0n, args, xaRwNeedPush(kind, rest, stk), 1n);
        }
      }
    }
  }
}

/**
 * `let`/`let*`/`par-let` step of `xa-ta-rw-need-expr`: plain bindings are scanned (initializers, then the body),
 * anything else needs the rewrite.
 */
export function xaTaRwNeedLet(args: unknown, kind: unknown, rest: unknown, stk: unknown): unknown {
  if ((pairp(args) && al_truthy(xaTaRwBndsPlainP(head(args))))) {
    return xaRwNeedLoop(1n, head(args), xaRwNeedPush(0n, tail(args), xaRwNeedPush(kind, rest, stk)), 1n);
  } else {
    return true;
  }
}

/** Explicit-stack expression walker expanding type aliases in typed `let`/`let*`/`par-let` bindings across function bodies. */
export function xaTaRwExprEval(expr: unknown, submap: unknown, sdmap: unknown, tamap: unknown, tlim: unknown, kstk: unknown): unknown {
  if ((pairp(expr) === null)) {
    return xaTaRwExprCont(expr, submap, sdmap, tamap, tlim, kstk);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((symbolp(hd) === null)) {
      return xaTaRwExprList(expr, submap, sdmap, tamap, tlim, kstk);
    } else {
      const hn = stringDowncase(al_str(hd));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit") || al_equal(hn, "quasiquote"))) {
        return xaTaRwExprCont(expr, submap, sdmap, tamap, tlim, kstk);
      } else if ((al_equal(hn, "let") ||
        al_equal(hn, "let*") ||
        (al_equal(hn, "par-let") && pairp(args) && al_truthy(xaModBndsPairListP(head(args)))))) {
        const bnds = head(args);
        const body = tail(args);
        if ((bnds === null)) {
          return xaTaRwExprList(body, submap, sdmap, tamap, tlim, cons([1n, [hd, null]], kstk));
        } else {
          const b0 = head(bnds);
          const nlhs = xaTaRwBndLhs(b0, submap, sdmap, tamap, tlim);
          return xaTaRwExprEval(nth(1n, b0), submap, sdmap, tamap, tlim, cons([2n, hd, null, tail(bnds), body, nlhs], kstk));
        }
      } else if (al_equal(hn, "lambda")) {
        if (pairp(args)) {
          const lh = xaParseLambdaHdr(args);
          const nps = xaTaRwParams(nth(0n, lh), submap, sdmap, tamap, tlim, null);
          const pfx = (
            al_truthy(nth(2n, lh))
              ? [hd, nps, sym("->"), xaTaRwType(nth(3n, lh), submap, sdmap, tamap, tlim)]
              : [hd, nps]
          );
          return xaTaRwExprList(nth(4n, lh), submap, sdmap, tamap, tlim, cons([1n, pfx], kstk));
        } else {
          return xaTaRwExprCont(expr, submap, sdmap, tamap, tlim, kstk);
        }
      } else if ((al_truthy(xaStrIn(hn, "if-some", "when-some")) && pairp(args))) {
        return xaTaRwExprList(tail(args), submap, sdmap, tamap, tlim, cons([1n, [hd, xaTaRwSomeSpec(head(args), submap, sdmap, tamap, tlim)]], kstk));
      } else if ((al_truthy(xaStrIn(hn, "if-match", "when-match")) && pairp(args))) {
        return xaTaRwExprList(tail(args), submap, sdmap, tamap, tlim, cons([1n, [hd, xaTaRwPat(head(args), submap, sdmap, tamap, tlim)]], kstk));
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
        if (pairp(args)) {
          const nps = xaTaRwParams(head(args), submap, sdmap, tamap, tlim, null);
          return xaTaRwExprList(tail(args), submap, sdmap, tamap, tlim, cons([1n, [hd, nps]], kstk));
        } else {
          return xaTaRwExprCont(expr, submap, sdmap, tamap, tlim, kstk);
        }
      } else if (al_equal(hn, "__xa_setq")) {
        if (pairp(args)) {
          return xaTaRwExprList(tail(args), submap, sdmap, tamap, tlim, cons([1n, [hd, head(args)]], kstk));
        } else {
          return xaTaRwExprCont(expr, submap, sdmap, tamap, tlim, kstk);
        }
      } else if (al_equal(hn, "cond")) {
        if ((args === null)) {
          return xaTaRwExprCont(expr, submap, sdmap, tamap, tlim, kstk);
        } else {
          return xaTaRwExprList(head(args), submap, sdmap, tamap, tlim, cons([3n, null, tail(args)], cons([1n, [hd]], kstk)));
        }
      } else if ((al_equal(hn, "case") || al_equal(hn, "match"))) {
        if (pairp(args)) {
          return xaTaRwExprEval(head(args), submap, sdmap, tamap, tlim, cons([6n, hd, tail(args)], kstk));
        } else {
          return xaTaRwExprCont(expr, submap, sdmap, tamap, tlim, kstk);
        }
      } else if (al_equal(hn, "recv-match")) {
        return xaTaRwExprClauses(args, true, submap, sdmap, tamap, tlim, cons([1n, [hd]], kstk));
      } else {
        return xaTaRwExprList(args, submap, sdmap, tamap, tlim, cons([1n, [hd]], kstk));
      }
    }
  }
}

/** Continuation machine for `xa-ta-rw-expr-eval` reconstructing rewritten expression trees. */
export function xaTaRwExprCont(val: unknown, submap: unknown, sdmap: unknown, tamap: unknown, tlim: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaTaRwExprCont(reverse(ndone), submap, sdmap, tamap, tlim, rem);
      } else {
        return xaTaRwExprEval(head(todo), submap, sdmap, tamap, tlim, cons([0n, ndone, tail(todo)], rem));
      }
    } else if (al_equal(kind, 1n)) {
      return xaTaRwExprCont(xaAppendFast(nth(1n, fr), val), submap, sdmap, tamap, tlim, rem);
    } else if (al_equal(kind, 2n)) {
      const hd = nth(1n, fr);
      const ndone = cons([nth(5n, fr), val], nth(2n, fr));
      const btodo = nth(3n, fr);
      const body = nth(4n, fr);
      if ((btodo === null)) {
        return xaTaRwExprList(body, submap, sdmap, tamap, tlim, cons([1n, [hd, reverse(ndone)]], rem));
      } else {
        const bn = head(btodo);
        const nlhs = xaTaRwBndLhs(bn, submap, sdmap, tamap, tlim);
        return xaTaRwExprEval(nth(1n, bn), submap, sdmap, tamap, tlim, cons([2n, hd, ndone, tail(btodo), body, nlhs], rem));
      }
    } else if (al_equal(kind, 3n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaTaRwExprCont(reverse(ndone), submap, sdmap, tamap, tlim, rem);
      } else {
        return xaTaRwExprList(head(todo), submap, sdmap, tamap, tlim, cons([3n, ndone, tail(todo)], rem));
      }
    } else if (al_equal(kind, 4n)) {
      const ndone = cons(cons(nth(3n, fr), val), nth(1n, fr));
      const todo = nth(2n, fr);
      const isrecv = nth(4n, fr);
      if ((todo === null)) {
        return xaTaRwExprCont(reverse(ndone), submap, sdmap, tamap, tlim, rem);
      } else {
        const nxt = head(todo);
        if ((al_truthy(isrecv) &&
          pairp(head(nxt)) &&
          symbolp(head(head(nxt))) &&
          al_equal(stringDowncase(al_str(head(head(nxt)))), ":after") &&
          pairp(tail(head(nxt))))) {
          return xaTaRwExprEval(nth(1n, head(nxt)), submap, sdmap, tamap, tlim, cons([5n, ndone, tail(todo), tail(nxt), isrecv], rem));
        } else {
          return xaTaRwExprList(tail(nxt), submap, sdmap, tamap, tlim, cons([4n, ndone, tail(todo), xaTaRwPat(head(nxt), submap, sdmap, tamap, tlim), isrecv], rem));
        }
      }
    } else if (al_equal(kind, 5n)) {
      return xaTaRwExprList(nth(3n, fr), submap, sdmap, tamap, tlim, cons([4n, nth(1n, fr), nth(2n, fr), [sym(":after"), val], nth(4n, fr)], rem));
    } else {
      return xaTaRwExprClauses(nth(2n, fr), null, submap, sdmap, tamap, tlim, cons([1n, [nth(1n, fr), val]], rem));
    }
  }
}

/**
 * Expands type aliases across a function's formal parameter types and any inline refinement predicates; any other
 * shape (extra elements, a dotted entry, a bare-symbol or dotted list tail) is kept verbatim for the later checks.
 */
export function xaTaRwParams(ps: unknown, submap: unknown, sdmap: unknown, tamap: unknown, tlim: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if ((!pairp(ps))) {
    return xaRevPrepend(acc, ps);
  } else {
    const p = head(ps);
    if ((pairp(p) && pairp(tail(p)))) {
      const nt = xaTaRwType(nth(1n, p), submap, sdmap, tamap, tlim);
      const tl = tail(tail(p));
      return xaTaRwParams(tail(ps), submap, sdmap, tamap, tlim, cons(
        (
          pairp(tl)
            ? cons(head(p), cons(nt, cons(xaTaRwExprEval(head(tl), submap, sdmap, tamap, tlim, null), tail(tl))))
            : cons(head(p), cons(nt, tl))
        ),
        acc
      ));
    } else {
      return xaTaRwParams(tail(ps), submap, sdmap, tamap, tlim, cons(p, acc));
    }
  }
}

/**
 * Expands type aliases in a `->` return annotation, separating `(Type (pred result ...))` refinements from parameterized types.
 * A quoted datum is a singleton type, never a predicate (`xa-split-ret-refinement-tp`), so `(Port 'foo)` stays the type
 * application the alias arity check rejects instead of expanding to `(i64 'foo)`.
 */
export function xaTaRwRet(rawret: unknown, submap: unknown, sdmap: unknown, tamap: unknown, tlim: unknown): unknown {
  if ((pairp(rawret) &&
    al_truthy(xaProperListP(rawret)) &&
    pairp(tail(rawret)) &&
    (tail(tail(rawret)) === null) &&
    pairp(nth(1n, rawret)) &&
    (xaSymTypeQuoteP(nth(1n, rawret)) === null))) {
    const t0 = head(rawret);
    const p0 = nth(1n, rawret);
    const resIsTp = (al_bool((!(submap === null))) && al_bool((!(xaSbHasP("result", submap) === null))));
    const mentRes = ((resIsTp === null) ? xaRetMentionsResultP(p0) : null);
    if (symbolp(t0)) {
      const ts = stringDowncase(al_str(t0));
      if ((al_truthy(xaXifLenvecRetP(rawret)) ||
        al_equal(ts, "values") ||
        al_equal(ts, "fn") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "?") ||
        al_equal(ts, "tuple"))) {
        return xaTaRwType(rawret, submap, sdmap, tamap, tlim);
      } else if ((!(xaAvlGet(ts, tamap) === null))) {
        const ar = nth(0n, tail(xaAvlGet(ts, tamap)));
        if ((al_equal(ar, 1n) && (mentRes === null))) {
          return xaTaRwType(rawret, submap, sdmap, tamap, tlim);
        } else {
          return [xaTaRwType(t0, submap, sdmap, tamap, tlim), xaTaRwExprEval(p0, submap, sdmap, tamap, tlim, null)];
        }
      } else if ((!(xaAvlGet(ts, sdmap) === null))) {
        const ar = tail(xaAvlGet(ts, sdmap));
        if ((al_equal(ar, 1n) && (mentRes === null))) {
          return xaTaRwType(rawret, submap, sdmap, tamap, tlim);
        } else {
          return [xaTaRwType(t0, submap, sdmap, tamap, tlim), xaTaRwExprEval(p0, submap, sdmap, tamap, tlim, null)];
        }
      } else if ((al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "future") ||
        al_equal(ts, "pid"))) {
        if ((al_truthy(mentRes) || al_truthy(xaRetPredHeadCtxP(p0, [sym("ta"), sdmap, tamap])))) {
          return [xaTaRwType(t0, submap, sdmap, tamap, tlim), xaTaRwExprEval(p0, submap, sdmap, tamap, tlim, null)];
        } else {
          return xaTaRwType(rawret, submap, sdmap, tamap, tlim);
        }
      } else {
        return [xaTaRwType(t0, submap, sdmap, tamap, tlim), xaTaRwExprEval(p0, submap, sdmap, tamap, tlim, null)];
      }
    } else {
      return [xaTaRwType(t0, submap, sdmap, tamap, tlim), xaTaRwExprEval(p0, submap, sdmap, tamap, tlim, null)];
    }
  } else {
    return xaTaRwType(rawret, submap, sdmap, tamap, tlim);
  }
}

/**
 * Expands type aliases across `struct`/`defstruct` or ADT variant field type annotations and, as `xa-ta-rw-params` does
 * for a parameter, inside a `(field T pred)` invariant, whose nested `(lambda ((a Pos)) ...)` otherwise reached the
 * generated constructor and accessor contracts with `Pos` unexpanded ("got struct:pos" under `--check-contracts`).
 * Extra spec elements and an improper tail stay verbatim so `xa-mac-validate-fields` still rejects them after this pass.
 */
export function xaTaRwStructFields(fields: unknown, submap: unknown, sdmap: unknown, tamap: unknown, tlim: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else if ((!pairp(fields))) {
    return xaRevPrepend(acc, fields);
  } else {
    const sp = head(fields);
    if ((pairp(sp) && pairp(tail(sp)))) {
      const nt = xaTaRwType(nth(1n, sp), submap, sdmap, tamap, tlim);
      const tl = tail(tail(sp));
      return xaTaRwStructFields(tail(fields), submap, sdmap, tamap, tlim, cons(
        (
          pairp(tl)
            ? cons(head(sp), cons(nt, cons(xaTaRwExprEval(head(tl), submap, sdmap, tamap, tlim, null), tail(tl))))
            : cons(head(sp), cons(nt, tl))
        ),
        acc
      ));
    } else {
      return xaTaRwStructFields(tail(fields), submap, sdmap, tamap, tlim, cons(sp, acc));
    }
  }
}

/**
 * Expands type aliases across all variant field lists of a `data` declaration, auto-promoting bare 0-arity
 * declared/alias/builtin/type-param fields first (an improper variant or field tail is kept verbatim).
 */
export function xaTaRwDataVars(vars: unknown, declstbl: unknown, tpset: unknown, submap: unknown, sdmap: unknown, tamap: unknown, tlim: unknown, acc: unknown): unknown {
  if ((vars === null)) {
    return reverse(acc);
  } else if ((!pairp(vars))) {
    return xaRevPrepend(acc, vars);
  } else {
    const v = head(vars);
    if (pairp(v)) {
      const fspecs = xaMacRewriteFieldsTypePromote(tail(v), declstbl, tpset, null);
      return xaTaRwDataVars(tail(vars), declstbl, tpset, submap, sdmap, tamap, tlim, cons(cons(head(v), xaTaRwStructFields(fspecs, submap, sdmap, tamap, tlim, null)), acc));
    } else {
      return xaTaRwDataVars(tail(vars), declstbl, tpset, submap, sdmap, tamap, tlim, cons(v, acc));
    }
  }
}

/** Populates a temporary `__typ_decl:` lookup table from struct/data/alias maps for single-field struct parsing. */
export function xaTaPutDecls(ks: unknown, src: unknown, ista: unknown, stbl: unknown): unknown {
  if ((ks === null)) {
    return stbl;
  } else if (al_equal(head(ks), " ?nts")) {
    return xaTaPutDecls(tail(ks), src, ista, stbl);
  } else {
    const k = head(ks);
    const v = tail(xaAvlGet(k, src));
    const ar = (al_truthy(ista) ? nth(0n, v) : v);
    return xaTaPutDecls(tail(ks), src, ista, xaAvlPut(("__typ_decl:" + k), [true, ar, null], stbl));
  }
}

/** Top-level type-alias expansion driver: strips `(type ...)` forms and expands aliases in all type positions. */
export function xaTaRwTopLoop(forms: unknown, sdmap: unknown, declstbl: unknown, tamap: unknown, tlim: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "type")) {
        return xaTaRwTopLoop(tail(forms), sdmap, declstbl, tamap, tlim, acc);
      } else if ((al_equal(hn, "export") ||
        al_equal(hn, "extern-c") ||
        al_equal(hn, "export-c") ||
        al_equal(hn, "__xa_mod_priv_meta") ||
        al_equal(hn, "__xa_struct_meta") ||
        al_equal(hn, "__xa_data_meta") ||
        al_equal(hn, "__xa_type_meta") ||
        al_equal(hn, "__xa_newtype_meta"))) {
        return xaTaRwTopLoop(tail(forms), sdmap, declstbl, tamap, tlim, cons(f, acc));
      } else if (al_equal(hn, "__xa_mod_top")) {
        const ni = xaTaRwExprEval(nth(2n, f), null, sdmap, tamap, tlim, null);
        return xaTaRwTopLoop(tail(forms), sdmap, declstbl, tamap, tlim, cons([sym("__xa_mod_top"), nth(1n, f), ni], acc));
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        const hdr = nth(1n, f);
        const hinfo = xaParseTypeHdr(hdr, "Struct error");
        const tps = nth(2n, hinfo);
        const tpset = xaStrListToAvl(tps, null);
        const sub0 = xaTaTpsetSubmap(tps, null);
        const fields0 = xaMacStructFieldsInWith(f, declstbl, tpset);
        const fields = xaMacRewriteFieldsTypePromote(fields0, declstbl, tpset, null);
        const nfields = xaTaRwStructFields(fields, sub0, sdmap, tamap, tlim, null);
        return xaTaRwTopLoop(tail(forms), sdmap, declstbl, tamap, tlim, cons(cons(head(f), cons(hdr, nfields)), acc));
      } else if (al_equal(hn, "data")) {
        const hdr = nth(1n, f);
        const hinfo = xaParseTypeHdr(hdr, "Data error");
        const tps = nth(2n, hinfo);
        const tpset = xaStrListToAvl(tps, null);
        const sub0 = xaTaTpsetSubmap(tps, null);
        const nvs = xaTaRwDataVars(tail(tail(f)), declstbl, tpset, sub0, sdmap, tamap, tlim, null);
        return xaTaRwTopLoop(tail(forms), sdmap, declstbl, tamap, tlim, cons(cons(head(f), cons(hdr, nvs)), acc));
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local"))) {
        const hdr = nth(1n, f);
        const tps = (pairp(hdr) ? nth(2n, xaParseFnHdr(hdr, "Function error")) : null);
        const sub0 = xaTaTpsetSubmap(tps, null);
        const nps = xaTaRwParams(nth(2n, f), sub0, sdmap, tamap, tlim, null);
        const sig = xaSplitDefunSig(tail(tail(tail(f))));
        const hasret = nth(0n, sig);
        const nret = (al_truthy(hasret) ? xaTaRwRet(nth(1n, sig), sub0, sdmap, tamap, tlim) : null);
        const hascap = nth(2n, sig);
        const rawcap = nth(3n, sig);
        const body = nth(4n, sig);
        const nbody = (
          al_truthy(xaRwNeedLoop(0n, body, null, 1n))
            ? xaTaRwExprList(body, sub0, sdmap, tamap, tlim, null)
            : body
        );
        const withcap = (al_truthy(hascap) ? cons(rawcap, nbody) : nbody);
        const nrest = (al_truthy(hasret) ? cons(sym("->"), cons(nret, withcap)) : withcap);
        return xaTaRwTopLoop(tail(forms), sdmap, declstbl, tamap, tlim, cons(cons(head(f), cons(hdr, cons(nps, nrest))), acc));
      } else {
        return xaTaRwTopLoop(tail(forms), sdmap, declstbl, tamap, tlim, cons(xaTaRwExprEval(f, null, sdmap, tamap, tlim, null), acc));
      }
    } else {
      return xaTaRwTopLoop(tail(forms), sdmap, declstbl, tamap, tlim, cons(f, acc));
    }
  }
}

/** Expands all local and XIF-seeded type aliases across `forms` before struct/data collection and macro expansion. */
export function xaExpandTypeAliasesIf(forms: unknown, ifm: unknown): unknown {
  return xaExpandTypeAliasesLim(forms, ifm, 0n);
}

/**
 * Alias expansion under the size/work budgets selected by `nodelim` (> 0 in the Tier-1 sandbox, 0 for trusted builds),
 * after refinement desugaring has turned every refined alias into a plain alias plus inline refinements.
 */
export function xaExpandTypeAliasesLim(forms: unknown, ifm: unknown, nodelim: unknown): unknown {
  return xaTaExpandLimD(xaRefDesugarIf(forms, ifm), ifm, nodelim);
}

/** Desugared worker of `xa-expand-type-aliases-lim`: collects, validates and expands the unit's plain aliases. */
export function xaTaExpandLimD(forms: unknown, ifm: unknown, nodelim: unknown): unknown {
  if ((xaTaHasAliasP(forms, ifm) === null)) {
    return forms;
  } else {
    const sdmap = xaTaCollectSdLoop(ifm, xaTaCollectSdLoop(forms, null));
    const ta0 = xaTaSeedMetas(ifm, sdmap, null);
    const col = xaTaCollectAliases(forms, sdmap, ta0, null);
    const tamap = head(col);
    const order = tail(col);
    const tlim = xaTaTypeLim(nodelim);
    const dst0 = xaTaPutDecls(xaAvlKeysStk([sdmap], null), sdmap, null, null);
    const dst1 = xaTaPutDecls(xaAvlKeysStk([tamap], null), tamap, true, dst0);
    const tmetas = xaTaValidateAll(order, sdmap, dst0, tamap, true, tlim, xaTaTotalLim(nodelim), null);
    return xaAppendFast(tmetas, xaTaRwTopLoop(forms, sdmap, dst1, tamap, tlim, null));
  }
}

/**
 * Fails closed when a type alias seeded from ANOTHER compilation unit carries the legacy bare `t` refinement
 * marker in slot 5 of its `__xa_type_meta` record (an interface that names a refined alias without serializing
 * its predicate). A `(refine ...)` / `(ctr ...)` mark carries the predicate itself; the refinement pass seeded with
 * the same metas (`xa-ref-desugar-if`) has validated it and lowered every use, so expansion proceeds.
 */
export function xaTaChkForeignRefined(low: unknown, ent: unknown): unknown {
  if ((pairp(ent) &&
    al_equal(xaListLen(ent), 4n) &&
    (!(nth(3n, ent) === null)) &&
    (xaRefMarkShapeP(nth(3n, ent)) === null))) {
    throw new Error(("Type error: refined type alias " + (low + " is declared in another compilation unit; its refinement predicate does not cross a unit boundary")));
  } else {
    return true;
  }
}

/**
 * Appends to each `__xa_type_meta` whose alias name has a refinement mark in `names` (`xa-ref-export-marks`) that
 * mark as slot 5, so a sibling unit importing the alias keeps its predicate instead of reading the bare base type.
 */
export function xaTaMarkRefinedMetas(metas: unknown, names: unknown, acc: unknown): unknown {
  if ((metas === null)) {
    return reverse(acc);
  } else {
    const m = head(metas);
    return xaTaMarkRefinedMetas(tail(metas), names, cons(
      (
        (pairp(m) &&
          al_truthy(xaProperListP(m)) &&
          al_equal(xaListLen(m), 5n) &&
          stringp(nth(1n, m)) &&
          (!(xaSbGetVal(stringDowncase(nth(1n, m)), names) === null)))
          ? xaAppendFast(m, [xaSbGetVal(stringDowncase(nth(1n, m)), names)])
          : m
      ),
      acc
    ));
  }
}

/**
 * The unit's own `(type ...)` aliases as validated `__xa_type_meta` records (expanded through sibling metas `ifm`),
 * or nil, without rewriting the forms: sibling signature stubs that name a caller-defined alias expand with them.
 */
export function xaTaOwnMetas(forms0: unknown, ifm: unknown): unknown {
  if ((xaTaHasAliasP(forms0, null) === null)) {
    return null;
  } else {
    return xaTaMarkRefinedMetas(xaTaOwnMetasD(xaRefDesugarIf(forms0, ifm), ifm), xaRefExportMarks(forms0, ifm), null);
  }
}

/** Desugared worker of `xa-ta-own-metas`. */
export function xaTaOwnMetasD(forms: unknown, ifm: unknown): unknown {
  if ((xaTaHasAliasP(forms, null) === null)) {
    return null;
  } else {
    const sdmap = xaTaCollectSdLoop(ifm, xaTaCollectSdLoop(forms, null));
    const col = xaTaCollectAliases(forms, sdmap, xaTaSeedMetas(ifm, sdmap, null), null);
    const tamap = head(col);
    const dst0 = xaTaPutDecls(xaAvlKeysStk([sdmap], null), sdmap, null, null);
    return xaTaValidateAll(tail(col), sdmap, dst0, tamap, null, xaTaTypeLim(0n), xaTaTotalLim(0n), null);
  }
}

/**
 * `xa-ta-xif-expand-if` seeded with sibling XIF metas `ifm` (interface phase 2): foreign aliases and struct/data names
 * take part in expansion and single-field struct parsing, while only the unit's own aliases are returned as metas,
 * each refined one carrying its serialized refinement mark.
 */
export function xaTaXifExpandIf(forms0: unknown, ifm: unknown): unknown {
  const r = xaTaXifExpandD(xaRefDesugarIf(forms0, ifm), ifm);
  return cons(head(r), xaTaMarkRefinedMetas(tail(r), xaRefExportMarks(forms0, ifm), null));
}

/** Desugared worker of `xa-ta-xif-expand-if`. */
export function xaTaXifExpandD(forms: unknown, ifm: unknown): unknown {
  if ((xaTaHasAliasP(forms, ifm) === null)) {
    return cons(forms, null);
  } else {
    const sdmap = xaTaCollectSdLoop(ifm, xaTaCollectSdLoop(forms, null));
    const col = xaTaCollectAliases(forms, sdmap, xaTaSeedMetas(ifm, sdmap, null), null);
    const tamap = head(col);
    const order = tail(col);
    const tlim = xaTaTypeLim(0n);
    const dst0 = xaTaPutDecls(xaAvlKeysStk([sdmap], null), sdmap, null, null);
    const dst1 = xaTaPutDecls(xaAvlKeysStk([tamap], null), tamap, true, dst0);
    const tmetas = xaTaValidateAll(order, sdmap, dst0, tamap, null, tlim, xaTaTotalLim(0n), null);
    return cons(xaTaRwTopLoop(forms, sdmap, dst1, tamap, tlim, null), tmetas);
  }
}

/**
 * Collects structs/ADTs, expands all top-level sugar/match/struct forms under an optional node budget, and
 * enforces privacy.
 */
export function xaExpandMacrosBody(forms00: unknown, nodelim: unknown): unknown {
  return xaExpandMacrosPostB(xaExpandMacrosPreB(forms00, nodelim), nodelim);
}

/**
 * Whole-program expansion up to (not including) trait Pass B: `(res0 pa stbl)`, with `pa` the Pass A result
 * `(forms . ctx)` or nil when the program uses no trait syntax. The Wave-T14 template planner reads `res0`, the one
 * point where every constrained generic is still a template written in fully expanded, module-qualified code.
 */
export function xaExpandMacrosPreB(forms00: unknown, nodelim: unknown): unknown {
  const forms0 = xaRefDesugar(forms00);
  const _pre = xaModChkPrivsPre(forms0);
  const need = xaTrNeedsP(forms0);
  const pa = (al_truthy(need) ? xaTrPassA(forms0, xaTratRefinedSeed(forms00)) : null);
  const forms = xaExpandTypeAliasesLim((al_truthy(need) ? head(pa) : forms0), null, nodelim);
  const stbl0 = xaTratMacAssocMap(pa, xaMacCollectStructs(forms, null));
  const stbl = ((nodelim > 0n) ? xaAvlPut("__sbx_nodelim", nodelim, stbl0) : stbl0);
  const res0 = (() => {
    const rf = xaNtRwForms(forms, stbl0);
    return xaMacExpandTopLoop(rf, stbl, cons(1n, cons(sym("lazy"), rf)), null);
  })();
  return [res0, pa, stbl];
}

/** Finishes a `xa-expand-macros-pre-b` result: Pass B, the sandbox node-budget check and privacy enforcement. */
export function xaExpandMacrosPostB(pre: unknown, nodelim: unknown): unknown {
  const res0 = nth(0n, pre);
  const pa = nth(1n, pre);
  const res = ((pa === null) ? res0 : xaTrPassB(res0, tail(pa)));
  const _chk = ((nodelim > 0n) ? xaMacSbxChk(res, nth(2n, pre)) : true);
  return xaModEnforcePrivsOpts(res, null);
}

/**
 * Bounded macro-expansion entry point that skips the pass only when `xa-mac-top-needs-p` finds no expandable forms
 * and `xa-tr-needs-p` finds neither trait syntax nor a binder taking the reserved `__xat_` namespace: a unit of
 * plain `defun` / `defun-local` / `extern-c` forms still reaches Pass A's reserved-name check, so it can never
 * define an impl helper or specialization name another unit links against.
 */
export function xaExpandMacrosLim(forms: unknown, nodelim: unknown): unknown {
  if (((xaMacTopNeedsP(forms) === null) && (xaTrNeedsP(forms) === null))) {
    return forms;
  } else {
    return xaExpandMacrosBody(forms, nodelim);
  }
}

/** Unbounded macro-expansion entry point used by whole-program AOT and JIT compilation. */
export function xaExpandMacros(forms: unknown): unknown {
  return xaExpandMacrosLim(forms, 0n);
}

/** Returns the module's AIR quote-label table (metadata slot 22): `vec` data label -> list of `(payload . quote-id)`. */
export function xaCmodXcmqlbls(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 22n);
}

/** Returns the `-g` debug-info request (nil, or t when the ELF finisher must hand back its layout for DWARF). */
export function xaCmodXcmdbg(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 23n);
}

/** Finds the quote id recorded for the data entry whose payload object is `payload` (identity, not contents). */
export function xaCmodQlblFind(ents: unknown, payload: unknown): unknown {
  if ((ents === null)) {
    return null;
  } else if (al_eq(head(head(ents)), payload)) {
    return tail(head(ents));
  } else {
    return xaCmodQlblFind(tail(ents), payload);
  }
}

/**
 * Quote id already registered for `vec` data label `lbl` with this payload, or nil; matching the payload object too
 * keeps two data namespaces that reuse one label name inside a module apart.
 */
export function xaCmodQuoteLblGet(lbl: unknown, payload: unknown, mod: unknown): unknown {
  const tbl = xaCmodXcmqlbls(mod);
  if ((tbl === null)) {
    return null;
  } else {
    return xaCmodQlblFind(xaSbGetVal(al_str(lbl), tbl), payload);
  }
}

/**
 * Registers normalized datum `qval` of `vec` data label `lbl` once per module, returning `(quote-id . mod)`: inlined
 * copies, the out-of-line copy and other functions' references to the label share one `xq_` object, so `eq` holds.
 */
export function xaCmodAddQuoteLbl(lbl: unknown, payload: unknown, qval: unknown, mod: unknown): unknown {
  const hit = xaCmodQuoteLblGet(lbl, payload, mod);
  if ((!(hit === null))) {
    return cons(hit, mod);
  } else {
    const key = al_str(lbl);
    const pr = xaCmodAddQuote(qval, mod);
    const mod2 = tail(pr);
    const v = tail(tail(tail(mod2)));
    const tbl = al_at(v, 22n);
    return cons(
      head(pr),
      xaCmodWithV(
        mod2,
        mapPut(v, 22n, xaSbPut(key, cons(cons(payload, head(pr)), xaSbGetVal(key, tbl)), tbl))
      )
    );
  }
}

/** Pre-registers the quote of one `vec` or finite `f64` data entry so inlined and parallel references share one object. */
export function xaCmodPreregQuote(lbl: unknown, kind: unknown, payload: unknown, mod: unknown): unknown {
  if (((al_equal(kind, "vec") ||
      (al_equal(kind, "f64") &&
        f64p(payload) &&
        (xaBeX64FloatSpecialBits(f64ToStr(payload)) === null))) &&
    (xaCmodQuoteLblGet(lbl, payload, mod) === null))) {
    return tail(xaCmodAddQuoteLbl(lbl, payload, xaBeX64NormQval(payload), mod));
  } else {
    return mod;
  }
}

/**
 * `xa-cmod-prereg-quote` for one AIR module data item `(label kind payload)`, run on the parent module before
 * parallel codegen workers fork so every worker resolves the label to the parent's single quote.
 */
export function xaCmodPreregQuoteItem(it: unknown, mod: unknown): unknown {
  return xaCmodPreregQuote(nth(0n, it), al_str(nth(1n, it)), nth(2n, it), mod);
}

/** Pre-registers the `vec` entries among labels `ks` of `data-map` (label -> `(kind payload)`) in list order. */
export function xaCmodPreregQuoteKeys(ks: unknown, dataMap: unknown, mod: unknown): unknown {
  if ((ks === null)) {
    return mod;
  } else {
    const e = (dataMap.get(head(ks)) ?? null);
    return xaCmodPreregQuoteKeys(tail(ks), dataMap, (pairp(e) ? xaCmodPreregQuote(head(ks), al_str(nth(0n, e)), nth(1n, e), mod) : mod));
  }
}

/**
 * Data-map form of `xa-cmod-prereg-quote-item` (canonical `map-keys` order) for parallel codegen paths whose caller
 * holds no module data list.
 */
export function xaCmodPreregQuoteDm(dataMap: unknown, mod: unknown): unknown {
  if ((dataMap === null)) {
    return mod;
  } else {
    return xaCmodPreregQuoteKeys(mapKeys(dataMap), dataMap, mod);
  }
}

