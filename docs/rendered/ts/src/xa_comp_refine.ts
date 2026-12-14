// [Alien pure view (ts) | 246 fns, 0 structs | 0 effectful]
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

/** Lowercased print name of a symbol, the spelling every declaration table in the compiler is keyed by. */
export function xaRefLow(x: unknown): unknown {
  return stringDowncase(al_str(x));
}

/** `xa-ref-low` for a candidate binder of any shape: a non-symbol can never match a declaration name. */
export function xaRefLow2(x: unknown): unknown {
  if (symbolp(x)) {
    return xaRefLow(x);
  } else {
    return "";
  }
}

/** True when `s` starts with `pfx`, used for the generated `<struct>-with-<field>` updater exemption. */
export function xaRefPrefixP(s: unknown, pfx: unknown): unknown {
  return ((al_len(s) >= al_len(pfx)) ? stringEqAt(s, 0n, pfx) : null);
}

/**
 * True when `x` can bind a refinement predicate: a plain non-reserved symbol, never a keyword, number,
 * effect token, qualified name or list.
 */
export function xaRefBinderSymP(x: unknown): unknown {
  return (
    symbolp(x)
      ? (
        (!(x === null))
          ? (
            (!(al_eq(x, true)))
              ? (() => {
                const s = xaRefLow(x);
                return (
                  al_bool((al_len(s) > 0n)) &&
                  (
                    al_bool((!(al_equal(al_at(s, 0n), 33n)))) &&
                    (
                      al_bool((!(al_equal(s, "_")))) &&
                      (al_bool((!(al_equal(s, "nil")))) && al_bool((stringFind(s, "/", 0n) < 0n)))
                    )
                  )
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Binds a refinement predicate's binder to the value it constrains with a `let` instead of renaming the binder
 * inside the predicate. That is capture-avoiding in both directions: a binding inside the predicate that
 * shadows the binder keeps its own meaning, and a predicate that mentions the target name reads the target it
 * always meant, so no rename can turn a predicate into a tautology.
 */
export function xaRefBindPred(pred: unknown, bsym: unknown, to: unknown): unknown {
  if ((pred === null)) {
    return null;
  } else {
    return [sym("let"), [[bsym, to]], pred];
  }
}

/** Conjoins an alias predicate with an inline one, dropping either side when it is absent. */
export function xaRefConj(a: unknown, b: unknown): unknown {
  if ((a === null)) {
    return b;
  } else if ((b === null)) {
    return a;
  } else {
    return [sym("and"), a, b];
  }
}

/**
 * True when `hd` heads a type expression rather than a predicate call, so `(map k (vec k))` is never read as a
 * refinement of `map` and `(> p 0)` always is.
 */
export function xaRefTypeHeadP(hd: unknown, tnames: unknown): unknown {
  return (
    symbolp(hd)
      ? (() => {
        const s = xaRefLow(hd);
        return al_or(
          xaBuiltinTypeNameP(s),
          () => al_or(xaNumericTypeNameP(s), () => al_bool((!(xaSbHasP(s, tnames) === null))))
        );
      })()
      : null
  );
}

/**
 * True when every element of `ps` is a call-shaped predicate form, the locked refinement grammar for the
 * predicates of a refinement spec (several predicates mean their conjunction).
 */
export function xaRefPredsShapeP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) === null)) {
    return null;
  } else if ((pairp(head(ps)) && al_truthy(xaAsmProperListP(head(ps))) && symbolp(head(head(ps))))) {
    return xaRefPredsShapeP(tail(ps));
  } else {
    return null;
  }
}

/**
 * Names a type head that takes type arguments or structure, so it can never be the base of a refinement spec;
 * `(map k (vec k))` and `(fn (a) bool)` stay type applications; Wave-T18 borrow heads (`&vec`, `&strbuf` ...) too.
 */
export function xaRefParamHeadP(s: unknown): unknown {
  return al_or(
    xaBorHeadP(s),
    () => xaStrIn(
      s,
      "fn",
      "function",
      "values",
      "struct",
      "data",
      "type",
      "module",
      "import",
      "?",
      "tuple",
      "or",
      "opt",
      "map",
      "vec",
      "vector",
      "pvec",
      "list",
      "pair",
      "future",
      "pid",
      "t",
      "nil",
      "_",
      "any",
      "record",
      "!record"
    )
  );
}

/**
 * True when `hd` can be the base of a refinement spec: a symbol naming an atomic type, a 0-arity declared type
 * or another refinement alias, per the locked Wave-T12 refinement grammar (never a compound type expression).
 */
export function xaRefBaseOkP(hd: unknown, tnames: unknown): unknown {
  return (
    symbolp(hd)
      ? (
        (!(hd === null))
          ? (() => {
            const s = xaRefLow(hd);
            return (
              (al_len(s) > 0n)
                ? (
                  (!(al_equal(al_at(s, 0n), 33n)))
                    ? (
                      (xaRefParamHeadP(s) === null)
                        ? (() => {
                          const ar = xaSbGetVal(s, tnames);
                          return (al_bool((ar === null)) || al_equal(ar, 0n));
                        })()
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
  );
}

/**
 * True when the base of a refinement spec provably takes no type arguments: an atomic builtin or numeric
 * type, or a type this unit declares with arity 0. Such a base can never head a type application, so a
 * binder that merely shares a declared type's name (`(type Port (i64 p ...))`, whose own folded name is the
 * binder, or a binder named after a sibling struct) is still a binder, not a type argument.
 */
export function xaRefBaseAtomicP(hd: unknown, tnames: unknown): unknown {
  return (
    symbolp(hd)
      ? (() => {
        const s = xaRefLow(hd);
        return al_or(
          xaBuiltinTypeNameP(s),
          () => al_or(xaNumericTypeNameP(s), () => al_equal(xaSbGetVal(s, tnames), 0n))
        );
      })()
      : null
  );
}

/**
 * Classifies a type expression: 2 for a well-formed refinement spec `(Base binder pred ...)`, 1 for an attempt
 * whose binder is unusable (rejected by the caller), 0 for a plain or parameterized type. A generic type parameter
 * of the scope (`tpset`) is no refinement base, exactly as in alien-eval: it names neither an atomic type nor an alias.
 */
export function xaRefSpecKind(texpr: unknown, tnames: unknown, tpset: unknown): unknown {
  if (((pairp(texpr) === null) || (xaAsmProperListP(texpr) === null) || (xaListLen(texpr) < 3n))) {
    return 0n;
  } else {
    const b = nth(1n, texpr);
    const ps = tail(tail(texpr));
    const atomic = xaRefBaseAtomicP(head(texpr), tnames);
    if ((xaRefBaseOkP(head(texpr), tnames) === null)) {
      return 0n;
    } else if ((!(xaSbHasP(xaRefLow2(head(texpr)), tpset) === null))) {
      return 0n;
    } else if ((xaRefPredsShapeP(ps) === null)) {
      return 0n;
    } else if ((!(xaSbHasP(xaRefLow2(b), tpset) === null))) {
      return 0n;
    } else if (((atomic === null) && (!(xaSbHasP(xaRefLow2(b), tnames) === null)))) {
      return 0n;
    } else if (((atomic === null) && symbolp(b) && al_truthy(xaRefTypeHeadP(b, tnames)))) {
      return 0n;
    } else if ((xaRefBinderSymP(b) === null)) {
      return 1n;
    } else {
      return 2n;
    }
  }
}

/**
 * Rejects a refinement spec whose binder is not a plain variable symbol, keeping a malformed alias or field
 * from silently compiling as an unconstrained type.
 */
export function xaRefChkSpec(kind: unknown, texpr: unknown, ctx: unknown): unknown {
  if (al_equal(kind, 1n)) {
    throw new Error(("Type error: refinement binder must be a variable symbol in " + (ctx + (": " + formatSexp(texpr)))));
  } else {
    return true;
  }
}

/**
 * Collects every declared struct, ADT and type-alias name of the unit with its arity, the vocabulary that keeps
 * a refinement spec apart from a parameterized type application.
 */
export function xaRefCollectTnames(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      pairp(tail(f)) &&
      al_truthy(xaStrIn(xaRefLow(head(f)), "type", "struct", "defstruct", "data")))) {
      const h = xaParseTypeHdr(nth(1n, f), "Type error");
      return xaRefCollectTnames(tail(forms), xaAvlPut(nth(0n, h), nth(1n, h), acc));
    } else {
      return xaRefCollectTnames(tail(forms), acc);
    }
  }
}

/**
 * Type parameters of a `(type (Name a) ...)` header as a lookup set, so a generic alias body never reads its own
 * parameter as a refinement binder.
 */
export function xaRefHdrTpset(hdr: unknown): unknown {
  return xaStrListToAvl(nth(2n, xaParseTypeHdr(hdr, "Type error")), null);
}

/**
 * Node budget of the free-variable scan of an alias predicate; a predicate past the budget is accepted, so
 * the check never turns a pathological but legal predicate into a compile error.
 */
export function xaRefFvLim(): unknown {
  return 2048n;
}

/**
 * Binding and clause special forms the free-variable scan models exactly: their binders extend the scope and only
 * their expression positions are scanned (a `case` key and a `match` pattern are data, never references).
 */
export function xaRefFvBinderHeadP(s: unknown): unknown {
  return xaStrIn(
    s,
    "let",
    "let*",
    "lambda",
    "par-let",
    "bind",
    "mv-let",
    "if-some",
    "when-some",
    "if-match",
    "when-match",
    "case",
    "match",
    "recv-match",
    "cond"
  );
}

/**
 * Heads whose sub-expression the free-variable scan skips: `quote` and a vector literal, whose data are not
 * expressions at all (a `quasiquote` template is data too, but its holes are code: `xa-ref-qq-code`). Every other form,
 * a binding form the scan does not model included, has all of its arguments scanned as expressions, so an unmodelled
 * binder fails closed as a free name instead of hiding a real free variable (a skipped `case` or `match` arm let
 * `(case p ((0) t) (t (= p y)))` read the use site's `y`).
 */
export function xaRefFvOpaqueHeadP(s: unknown): unknown {
  return xaStrIn(s, "quote", "__xa_vec_lit");
}

/** True for a well-formed `(quasiquote T)` form, the one shape the expander lowers as a template. */
export function xaRefQqFormP(x: unknown): unknown {
  return (
    pairp(x) &&
    (
      al_equal(xaRefLow2(head(x)), "quasiquote") &&
      (pairp(tail(x)) && al_bool((tail(tail(x)) === null)))
    )
  );
}

/** True for a well-formed `,` or `,@` hole, `(unquote E)` or `(unquote-splicing E)`, of a quasiquote template. */
export function xaRefQqHoleP(x: unknown): unknown {
  return (
    pairp(x)
      ? (
        al_truthy(xaStrIn(xaRefLow2(head(x)), "unquote", "unquote-splicing"))
          ? (pairp(tail(x)) && al_bool((tail(tail(x)) === null)))
          : null
      )
      : null
  );
}

/**
 * The code of a `(quasiquote T)` form: the operands of its depth-0 `,` / `,@` holes, found with the nesting depth the
 * expander tracks (`xa-chk-push-qq-unq-raw`), or nil for a malformed form. Every other part of `T` is data, never a
 * reference, a call or a `lambda`: scanning `` `(a b) `` as code read the literal `b` as a free variable.
 */
export function xaRefQqCode(x: unknown): unknown {
  if (al_truthy(xaRefQqFormP(x))) {
    return xaChkPushQqUnqRaw([cons(nth(1n, x), 0n)], null);
  } else {
    return null;
  }
}

/** Names that are values in their own right rather than references: `t`, `nil`, a keyword, an effect token. */
export function xaRefFvLiteralSymP(x: unknown): unknown {
  return (
    (x === null)
      ? true
      : (
        al_eq(x, true)
          ? true
          : (() => {
            const s = xaRefLow(x);
            return (
              al_equal(s, "t") ||
              (
                al_equal(s, "nil") ||
                (
                  al_equal(s, "_") ||
                  (al_bool((al_len(s) > 0n)) && (al_equal(al_at(s, 0n), 58n) || al_equal(al_at(s, 0n), 33n)))
                )
              )
            );
          })()
      )
  );
}

/** Name bound by one `let` binding or `lambda` parameter entry (`x`, `(x e)`, `((x T) e)`, `(x T pred)`). */
export function xaRefFvBndName(b: unknown): unknown {
  if (symbolp(b)) {
    return b;
  } else if ((pairp(b) === null)) {
    return null;
  } else if (symbolp(head(b))) {
    return head(b);
  } else if ((pairp(head(b)) && symbolp(head(head(b))))) {
    return head(head(b));
  } else {
    return null;
  }
}

/** Adds every name a binding or parameter list introduces to the scope set. */
export function xaRefFvAddNames(bs: unknown, sc: unknown): unknown {
  if ((pairp(bs) === null)) {
    return sc;
  } else {
    const nm = xaRefFvBndName(head(bs));
    return xaRefFvAddNames(tail(bs), (symbolp(nm) ? xaAvlPut(xaRefLow(nm), true, sc) : sc));
  }
}

/** Pushes every initializer expression of a `let` binding list onto the scan worklist under scope `sc`. */
export function xaRefFvPushInits(bs: unknown, sc: unknown, stk: unknown): unknown {
  if ((pairp(bs) === null)) {
    return stk;
  } else {
    const b = head(bs);
    return xaRefFvPushInits(tail(bs), sc, ((pairp(b) && pairp(tail(b))) ? cons(cons(nth(1n, b), sc), stk) : stk));
  }
}

/**
 * Pushes every initializer of a `let*` binding list under the scope in effect AT that binding: the names
 * earlier bindings introduce and no later one. Extending the scope with all of them upfront would let a
 * later binding back-shadow a free name in an earlier initializer, so `(let* ((a y) (y 1)) (= p a))` read
 * the use site's `y` while the scan called it bound.
 */
export function xaRefFvPushInitsSeq(bs: unknown, sc: unknown, stk: unknown): unknown {
  if ((pairp(bs) === null)) {
    return stk;
  } else {
    const b = head(bs);
    const nm = xaRefFvBndName(b);
    const nstk = ((pairp(b) && pairp(tail(b))) ? cons(cons(nth(1n, b), sc), stk) : stk);
    return xaRefFvPushInitsSeq(tail(bs), (symbolp(nm) ? xaAvlPut(xaRefLow(nm), true, sc) : sc), nstk);
  }
}

/**
 * Body forms of a `lambda`, skipping the parameter list and an optional `-> RetType` annotation, whose two
 * tokens are types rather than expressions.
 */
export function xaRefFvLamBody(e: unknown): unknown {
  const rest = tail(tail(e));
  if ((pairp(rest) && symbolp(head(rest)) && al_equal(xaRefLow(head(rest)), "->"))) {
    return tail(tail(rest));
  } else {
    return rest;
  }
}

/**
 * Worklist scan of an alias predicate rejecting any free value name: only the alias binder, a name bound
 * inside the predicate and a call head (a function name) may appear. A refined alias is expanded at every
 * use site, so a free name would silently capture whatever the use site happens to bind under that name
 * (`(type EqY (i64 p (= p y)))` used on `(def f ((x EqY) (y i64)) ...)` would read the caller's `y`). Returns
 * the set `hs` extended with every free call head; a nil `ctx` only collects heads and rejects nothing, and a `t`
 * `ctx` collects every free value name too (`xa-ref-free-refs`). `tn` is the unit's declared type names plus its
 * ADT variants under `__data_var:`.
 */
export function xaRefFvScan(stk: unknown, bsym: unknown, ctx: unknown, hs: unknown, tn: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return hs;
  } else if ((n > xaRefFvLim())) {
    return hs;
  } else {
    const it = head(stk);
    const e = head(it);
    const sc = tail(it);
    const rem = tail(stk);
    if (al_truthy(xaRefFvLiteralSymP(e))) {
      return xaRefFvScan(rem, bsym, ctx, hs, tn, (n + 1n));
    } else if ((symbolp(e) &&
      ((ctx === null) ||
        al_equal(xaRefLow(e), xaRefLow(bsym)) ||
        (!(xaSbHasP(xaRefLow(e), sc) === null))))) {
      return xaRefFvScan(rem, bsym, ctx, hs, tn, (n + 1n));
    } else if ((symbolp(e) && al_eq(ctx, true))) {
      return xaRefFvScan(rem, bsym, ctx, xaAvlPut(xaRefLow(e), true, hs), tn, (n + 1n));
    } else if (symbolp(e)) {
      throw new Error(("Type error: refinement predicate in " + (ctx + (" references free variable " + (al_str(e) + ("; only the binder " + (al_str(bsym) + " and function names may appear")))))));
    } else if ((pairp(e) === null)) {
      return xaRefFvScan(rem, bsym, ctx, hs, tn, (n + 1n));
    } else if ((xaAsmProperListP(e) === null)) {
      return xaRefFvScan(rem, bsym, ctx, hs, tn, (n + 1n));
    } else if ((symbolp(head(e)) === null)) {
      return xaRefFvScan(xaNtGrefPushPol(e, sc, rem), bsym, ctx, hs, tn, (n + 1n));
    } else if (al_truthy(xaRefFvOpaqueHeadP(xaRefLow(head(e))))) {
      return xaRefFvScan(rem, bsym, ctx, hs, tn, (n + 1n));
    } else if (al_equal(xaRefLow(head(e)), "quasiquote")) {
      return xaRefFvScan(xaNtGrefPushPol(xaRefQqCode(e), sc, rem), bsym, ctx, hs, tn, (n + 1n));
    } else if (al_truthy(xaRefFvBinderHeadP(xaRefLow(head(e))))) {
      return xaRefFvScan(xaRefFvPushBinder(e, sc, tn, rem), bsym, ctx, hs, tn, (n + 1n));
    } else {
      return xaRefFvScan(xaNtGrefPushPol(tail(e), sc, rem), bsym, ctx, xaRefFvAddHead(head(e), bsym, sc, hs), tn, (n + 1n));
    }
  }
}

/**
 * Records call head `h` in the head set unless it names the binder, a name bound inside the predicate or a core
 * special form, which no local binding can shadow (`(let ((or f)) (or a b))` still means the special form).
 */
export function xaRefFvAddHead(h: unknown, bsym: unknown, sc: unknown, hs: unknown): unknown {
  const s = xaRefLow(h);
  if ((al_equal(s, xaRefLow(bsym)) ||
    (!(xaSbHasP(s, sc) === null)) ||
    al_truthy(xaChkShapeSpecialP(s)))) {
    return hs;
  } else {
    return xaAvlPut(s, true, hs);
  }
}

/**
 * Pushes the expression positions of one modelled binding or clause form under the scopes its binders open, the
 * inline refinement spec of a typed `let` / `let*` / `par-let` binder or `bind` / `mv-let` variable included: the
 * lambda pass checks each where its binder is bound, so a free `y` in `(let (((a (i64 q (= q y))) p)) a)` read the use
 * site's `y` (`xa-ref-fv-push-bnd-specs`).
 */
export function xaRefFvPushBinder(e: unknown, sc: unknown, tn: unknown, rem: unknown): unknown {
  const hs = xaRefLow(head(e));
  const bs = xaNthSafe(1n, e);
  const nsc = xaRefFvAddNames(bs, sc);
  if (al_equal(hs, "lambda")) {
    return xaRefFvPushLamRefs(e, nsc, tn, xaNtGrefPushPol(xaRefFvLamBody(e), nsc, rem));
  } else if ((al_equal(hs, "let") || al_equal(hs, "par-let"))) {
    return xaRefFvPushBndSpecs(bs, sc, null, tn, xaRefFvPushInits(bs, sc, xaNtGrefPushPol(tail(tail(e)), nsc, rem)));
  } else if (al_equal(hs, "let*")) {
    return xaRefFvPushBndSpecs(bs, sc, true, tn, xaRefFvPushInitsSeq(bs, sc, xaNtGrefPushPol(tail(tail(e)), nsc, rem)));
  } else if ((al_equal(hs, "if-some") || al_equal(hs, "when-some"))) {
    const sbs = ((pairp(bs) && symbolp(head(bs))) ? [bs] : bs);
    const snsc = xaRefFvAddNames(sbs, sc);
    const rest = tail(tail(e));
    const thenEs = (al_equal(hs, "if-some") ? (pairp(rest) ? [head(rest)] : null) : rest);
    const elseEs = ((al_equal(hs, "if-some") && pairp(rest)) ? tail(rest) : null);
    return xaRefFvPushBndSpecs(sbs, sc, true, tn, xaRefFvPushInitsSeq(sbs, sc, xaNtGrefPushPol(thenEs, snsc, xaNtGrefPushPol(elseEs, sc, rem))));
  } else if ((al_equal(hs, "if-match") || al_equal(hs, "when-match"))) {
    const pat = xaNthSafe(1n, e);
    const scrut = xaNthSafe(2n, e);
    const rest = xaRefTail(3n, e);
    const psc = xaRefClauseBinds(pat, tn, sc);
    const thenEs = (al_equal(hs, "if-match") ? (pairp(rest) ? [head(rest)] : null) : rest);
    const elseEs = ((al_equal(hs, "if-match") && pairp(rest)) ? tail(rest) : null);
    return xaRefFvPushPatCode(pat, sc, tn, cons(cons(scrut, sc), xaNtGrefPushPol(thenEs, psc, xaNtGrefPushPol(elseEs, sc, rem))));
  } else if ((al_equal(hs, "bind") || al_equal(hs, "mv-let"))) {
    return xaRefFvPushVarSpecs(bs, nsc, tn, cons(cons(xaNthSafe(2n, e), sc), xaNtGrefPushPol(tail(tail(tail(e))), nsc, rem)));
  } else if (al_equal(hs, "cond")) {
    return xaRefFvPushClauses(tail(e), sc, 0n, tn, rem);
  } else if (al_equal(hs, "case")) {
    return cons(cons(bs, sc), xaRefFvPushClauses(tail(tail(e)), sc, 1n, tn, rem));
  } else if (al_equal(hs, "recv-match")) {
    return xaRefFvPushClauses(tail(e), sc, 2n, tn, rem);
  } else {
    return cons(cons(bs, sc), xaRefFvPushClauses(tail(tail(e)), sc, 2n, tn, rem));
  }
}

/**
 * Pushes the inline refinements of a `lambda` nested in an alias predicate: the `(x T pred)` slot of a parameter and
 * every predicate of an inline spec `(Base b pred ...)` on a parameter or on the `->` return, and the predicate of a
 * two-element `(Alias pred)` return (`xa-ref-fv-push-lam-ret`). The lambda pass lowers each into an always-on check run
 * inside the lambda, so each is scanned like its body, a spec binder in scope on top of the lambda's own parameters (a
 * free `y` in `(lambda ((a i64 (= a y))) ...)` read the use site's `y`).
 */
export function xaRefFvPushLamRefs(e: unknown, nsc: unknown, tn: unknown, stk: unknown): unknown {
  const sig = xaSplitDefunSig(tail(tail(e)));
  return xaRefFvPushParamRefs(xaNthSafe(1n, e), nsc, tn, (al_truthy(nth(0n, sig)) ? xaRefFvPushLamRet(nth(1n, sig), nsc, tn, stk) : stk));
}

/**
 * Pushes the code of a nested `lambda`'s `->` return: the predicate of a two-element `(T pred)` return over a 0-arity
 * declared type or a compound type (a refined container or an inline spec), which the always-on return guard checks
 * with `result` bound (`xa-ref-lam-ret-pred`), under `sc` plus `result`, with the head's own spec; any other return goes
 * through `xa-ref-fv-push-spec`. Read only as a spec, `-> (Port (= result y))` inside a record alias's field spec left
 * `y` unscanned, so every `--check-contracts` tier read the caller's `y`.
 */
export function xaRefFvPushLamRet(rawret: unknown, sc: unknown, tn: unknown, stk: unknown): unknown {
  if ((pairp(rawret) &&
    al_truthy(xaAsmProperListP(rawret)) &&
    al_equal(xaListLen(rawret), 2n) &&
    (pairp(head(rawret)) ||
      (symbolp(head(rawret)) &&
        (!(head(rawret) === null)) &&
        al_equal(xaSbGetVal(xaRefLow(head(rawret)), tn), 0n))) &&
    al_truthy(xaRefRetPredFormP(nth(1n, rawret), tn, null)))) {
    return xaRefFvPushSpec(head(rawret), sc, tn, cons(cons(nth(1n, rawret), xaAvlPut("result", true, sc)), stk));
  } else {
    return xaRefFvPushSpec(rawret, sc, tn, stk);
  }
}

/**
 * Pushes the predicates of a refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper as the
 * desugaring reads it (`xa-ref-type-pred`), under the scope extended with its binder, and those of every field spec
 * of an inline record (`xa-ref-rec-leaves`) or element and key spec of a container (`xa-ref-ctr-elems`), which the
 * record or element check runs under the same scope; any other annotation pushes nothing. Stopping at `(? ...)` hid a
 * lambda parameter `(a (? (i64 q (= q y))))` from the scan, and stopping at a record hid
 * `(let (((r (record (:k (i64 q (= q y))))) p)) t)`.
 */
export function xaRefFvPushSpec(texpr: unknown, sc: unknown, tn: unknown, stk: unknown): unknown {
  const u = head(xaRefUnwrapOpt(texpr, 0n));
  if (al_equal(xaRefSpecKind(u, tn, null), 2n)) {
    return xaNtGrefPushPol(tail(tail(u)), xaAvlPut(xaRefLow(nth(1n, u)), true, sc), stk);
  } else if (al_truthy(xaRecTypeP(u))) {
    return xaRefFvPushLeaves(xaRefRecLeaves([u], null), sc, tn, stk);
  } else if ((!(xaRefCtrElems(u, tn) === null))) {
    return xaRefFvPushLeaves(xaRefCtrElems(u, tn), sc, tn, stk);
  } else {
    return stk;
  }
}

/**
 * The key and element types of a container annotation `xa-ref-ctr-parts` splits, a nil key type left out, or nil for
 * any other type: the types whose specs an element check runs.
 */
export function xaRefCtrElems(u: unknown, tn: unknown): unknown {
  const parts = xaRefCtrParts(u, tn);
  if ((parts === null)) {
    return null;
  } else if ((nth(1n, parts) === null)) {
    return [nth(2n, parts)];
  } else {
    return [nth(1n, parts), nth(2n, parts)];
  }
}

/** `xa-ref-fv-push-spec` over the field types of a record (`xa-ref-rec-leaves`), none of them a record. */
export function xaRefFvPushLeaves(ts: unknown, sc: unknown, tn: unknown, stk: unknown): unknown {
  if ((ts === null)) {
    return stk;
  } else {
    return xaRefFvPushLeaves(tail(ts), sc, tn, xaRefFvPushSpec(head(ts), sc, tn, stk));
  }
}

/**
 * Field types of the inline records on a worklist, each read through its nullable `(? ...)` wrappers: every `(:k T)` /
 * `(:k :opt T)` field type that is no record itself, a nested record contributing its own fields instead. The record
 * desugaring checks each of them under the scope of the record's own check (`xa-rec-refine-fields`); an `&open` row
 * holds no type, and a record alias is named, not walked, as `xa-ref-alias-part` reads an alias name.
 */
export function xaRefRecLeaves(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const u = head(xaRefUnwrapOpt(head(stk), 0n));
    if (al_truthy(xaRecTypeP(u))) {
      return xaRefRecLeaves(xaRecRefScanItems(tail(u), tail(stk)), acc);
    } else {
      return xaRefRecLeaves(tail(stk), cons(u, acc));
    }
  }
}

/**
 * Pushes the inline spec predicates of each typed binding `((name T) init)` of a `let` / `par-let` (`seq` nil) or
 * `let*` (`seq` t) binding list under the scope its check sees (`xa-ref-rw-let-bnds`, `xa-ref-fold-letstar`): the outer
 * scope and the binder itself, plus every earlier binder of a `let*`.
 */
export function xaRefFvPushBndSpecs(bs: unknown, sc: unknown, seq: unknown, tn: unknown, stk: unknown): unknown {
  if ((pairp(bs) === null)) {
    return stk;
  } else {
    const bsc = xaRefFvAddNames([head(bs)], sc);
    return xaRefFvPushBndSpecs(tail(bs), (al_truthy(seq) ? bsc : sc), seq, tn, (
      al_truthy(xaRefTypedBndP(head(bs)))
        ? xaRefFvPushSpec(nth(1n, head(head(bs))), bsc, tn, stk)
        : stk
    ));
  }
}

/**
 * Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `sc`, which binds
 * every variable, as the checks at the head of the body see them (`xa-ref-rw-bind-vars`).
 */
export function xaRefFvPushVarSpecs(vs: unknown, sc: unknown, tn: unknown, stk: unknown): unknown {
  if ((pairp(vs) === null)) {
    return stk;
  } else if (al_truthy(xaRefTypedVarP(head(vs)))) {
    return xaRefFvPushVarSpecs(tail(vs), sc, tn, xaRefFvPushSpec(nth(1n, head(vs)), sc, tn, stk));
  } else {
    return xaRefFvPushVarSpecs(tail(vs), sc, tn, stk);
  }
}

/**
 * Pushes the inline refinements of every `lambda` parameter: the third slot of `(x T pred)` and the predicates of an
 * inline spec in the type slot.
 */
export function xaRefFvPushParamRefs(ps: unknown, sc: unknown, tn: unknown, stk: unknown): unknown {
  if ((pairp(ps) === null)) {
    return stk;
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))))) {
    const p = head(ps);
    const s1 = xaRefFvPushSpec(nth(1n, p), sc, tn, stk);
    return xaRefFvPushParamRefs(tail(ps), sc, tn, (pairp(tail(tail(p))) ? cons(cons(nth(2n, p), sc), s1) : s1));
  } else {
    return xaRefFvPushParamRefs(tail(ps), sc, tn, stk);
  }
}

/** Pushes code inside pattern slots (`("D" expr)` defaults and `("T" texpr)` type specs) under outer scope `sc`. */
export function xaRefFvPushPatSlots(slots: unknown, sc: unknown, tn: unknown, stk: unknown): unknown {
  if ((slots === null)) {
    return stk;
  } else {
    const s = head(slots);
    return xaRefFvPushPatSlots(tail(slots), sc, tn, (al_equal(head(s), "D") ? cons(cons(nth(1n, s), sc), stk) : (al_equal(head(s), "T") ? xaRefFvPushSpec(nth(1n, s), sc, tn, stk) : stk)));
  }
}

/** Pushes record default expressions and inline type-pattern specs of `pat` under outer scope `sc`. */
export function xaRefFvPushPatCode(pat: unknown, sc: unknown, tn: unknown, stk: unknown): unknown {
  if ((xaMpatPslotsP(pat) === null)) {
    return stk;
  } else {
    return xaRefFvPushPatSlots(xaMpatPslots(pat), sc, tn, stk);
  }
}

/**
 * Pushes the binder sub-patterns (and punned key binders) of a `(record ...)` pattern onto `stk`, skipping
 * `&open`, keyword keys, `:opt` markers, and default expressions.
 */
export function xaRefFvPushRecItems(its: unknown, stk: unknown): unknown {
  if ((pairp(its) === null)) {
    return stk;
  } else {
    const it = head(its);
    if (((pairp(it) === null) || (xaAsmProperListP(it) === null))) {
      return xaRefFvPushRecItems(tail(its), stk);
    } else {
      const n = xaListLen(it);
      if ((al_equal(n, 1n) && al_truthy(xaRecKwName(head(it))))) {
        const kw = xaRecKwName(head(it));
        return xaRefFvPushRecItems(tail(its), cons(stringToSymbol(al_sub(kw, 1n, al_len(kw))), stk));
      } else if (al_equal(n, 2n)) {
        return xaRefFvPushRecItems(tail(its), cons(nth(1n, it), stk));
      } else if ((al_equal(n, 3n) || al_equal(n, 4n))) {
        return xaRefFvPushRecItems(tail(its), cons(nth(2n, it), stk));
      } else {
        return xaRefFvPushRecItems(tail(its), stk);
      }
    }
  }
}

/**
 * Pushes the expression positions of `cond` (mode 0: test and body), `case` (1: body only, the keys are datums) and
 * `match` / `recv-match` (2: pattern default/spec code under `sc`, plus guard and body under the scope extended with
 * the variables the clause pattern binds; an `(:after ms)` clause binds nothing) clauses.
 */
export function xaRefFvPushClauses(cls: unknown, sc: unknown, mode: unknown, tn: unknown, stk: unknown): unknown {
  if ((pairp(cls) === null)) {
    return stk;
  } else if ((pairp(head(cls)) === null)) {
    return xaRefFvPushClauses(tail(cls), sc, mode, tn, cons(cons(head(cls), sc), stk));
  } else if (al_equal(mode, 0n)) {
    return xaRefFvPushClauses(tail(cls), sc, mode, tn, xaNtGrefPushPol(
      (al_truthy(xaCaseIsDefHeadP(head(head(cls)))) ? tail(head(cls)) : head(cls)),
      sc,
      stk
    ));
  } else if (al_equal(mode, 1n)) {
    return xaRefFvPushClauses(tail(cls), sc, mode, tn, xaNtGrefPushPol(tail(head(cls)), sc, stk));
  } else if (al_truthy(xaRefRecvAfterP(head(head(cls))))) {
    return xaRefFvPushClauses(tail(cls), sc, mode, tn, xaNtGrefPushPol(tail(head(head(cls))), sc, xaNtGrefPushPol(tail(head(cls)), sc, stk)));
  } else {
    return xaRefFvPushClauses(tail(cls), sc, mode, tn, xaRefFvPushPatCode(head(head(cls)), sc, tn, xaNtGrefPushPol(tail(head(cls)), xaRefClauseBinds(head(head(cls)), tn, sc), stk)));
  }
}

/** True for the `(:after ms)` head of a `recv-match` timeout clause, which matches no message and binds nothing. */
export function xaRefRecvAfterP(c0: unknown): unknown {
  return (pairp(c0) && (symbolp(head(c0)) && al_equal(xaRefLow2(head(c0)), ":after")));
}

/**
 * Scope a `match` / `recv-match` clause guard and body see: `sc` plus the variables the clause pattern binds, and
 * nothing more for the bare catch-all `else` (`xa-mac-norm-top-else`).
 */
export function xaRefClauseBinds(pat: unknown, tn: unknown, sc: unknown): unknown {
  if ((symbolp(pat) && al_equal(xaRefLow2(pat), "else"))) {
    return sc;
  } else {
    return xaRefFvPatNames([pat], tn, sc);
  }
}

/**
 * Adds the variables a `match` pattern binds to the scope set, modelling `xa-mac-pat-flat-vars-loop`: a quoted or
 * vector-literal datum binds nothing, `record` binds only its field sub-patterns and puns (never keys or defaults),
 * `(: pat T)` binds only `pat` (never `T`), other list patterns bind in their arguments, and a bare symbol binds
 * unless it is `_`, `t`, `nil`, a keyword, a qualified name or an ADT variant.
 */
export function xaRefFvPatNames(stk: unknown, tn: unknown, sc: unknown): unknown {
  if ((stk === null)) {
    return sc;
  } else if (pairp(head(stk))) {
    const p = head(stk);
    const hn = (symbolp(head(p)) ? xaRefLow(head(p)) : "");
    if ((al_equal(hn, "") || al_truthy(xaStrIn(hn, "quote", "__xa_vec_lit")))) {
      return xaRefFvPatNames(tail(stk), tn, sc);
    } else if (al_equal(hn, "record")) {
      return xaRefFvPatNames(xaRefFvPushRecItems(tail(p), tail(stk)), tn, sc);
    } else if ((al_equal(hn, ":") && al_truthy(xaAsmProperListP(p)) && al_equal(xaListLen(p), 3n))) {
      return xaRefFvPatNames(cons(nth(1n, p), tail(stk)), tn, sc);
    } else {
      return xaRefFvPatNames(xaTgxPushElems(tail(p), tail(stk)), tn, sc);
    }
  } else if (al_truthy(xaRefPatVarP(head(stk), tn))) {
    return xaRefFvPatNames(tail(stk), tn, xaAvlPut(xaRefLow(head(stk)), true, sc));
  } else {
    return xaRefFvPatNames(tail(stk), tn, sc);
  }
}

/**
 * True when a bare pattern symbol binds a variable: not `_`, `t` or `nil`, not a keyword, no qualified constructor
 * name, and no variant of the unit's `data` declarations (`tn` carries those under `__data_var:`, as the macro table does).
 */
export function xaRefPatVarP(x: unknown, tn: unknown): unknown {
  return (
    symbolp(x)
      ? (
        (!(x === null))
          ? (
            (!(al_eq(x, true)))
              ? (() => {
                const s = xaRefLow(x);
                return (
                  al_bool((!(al_truthy(xaStrIn(s, "_", "t", "nil"))))) &&
                  (
                    (al_bool((al_len(s) === 0n)) || al_bool((!(al_equal(al_at(s, 0n), 58n))))) &&
                    (
                      al_bool((stringFind(s, "/", 0n) < 0n)) &&
                      al_bool((xaSbHasP(("__data_var:" + s), tn) === null))
                    )
                  )
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** Runs the free-variable check over every predicate of one refined alias. */
export function xaRefFvChkPreds(ps: unknown, bsym: unknown, ctx: unknown, tn: unknown): unknown {
  if ((pairp(ps) === null)) {
    return true;
  } else {
    const _r = xaRefFvScan([cons(head(ps), null)], bsym, ctx, null, tn, 0n);
    return xaRefFvChkPreds(tail(ps), bsym, ctx, tn);
  }
}

/**
 * Runs the free-variable check over every refinement spec among the field types `ts` of a record alias
 * (`xa-ref-rec-leaves`), each spec's predicates against its own binder, under the alias's type parameters `tps`.
 */
export function xaRefFvChkRec(ts: unknown, ctx: unknown, tn: unknown, tps: unknown): unknown {
  if ((ts === null)) {
    return true;
  } else if (al_equal(xaRefSpecKind(head(ts), tn, tps), 2n)) {
    const _r = xaRefFvChkPreds(tail(tail(head(ts))), nth(1n, head(ts)), ctx, tn);
    return xaRefFvChkRec(tail(ts), ctx, tn, tps);
  } else {
    return xaRefFvChkRec(tail(ts), ctx, tn, tps);
  }
}

/**
 * Adds the name of every ADT variant the unit's `data` declarations introduce under `__data_var:<name>`, the key
 * the macro table uses, so the free-variable scan tells a nullary constructor pattern from a pattern variable.
 */
export function xaRefCollectVars(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    return xaRefCollectVars(tail(forms), (
      (pairp(f) && symbolp(head(f)) && al_equal(xaRefLow2(head(f)), "data") && pairp(tail(f)))
        ? xaRefPutVars(tail(tail(f)), acc)
        : acc
    ));
  }
}

/** Records each variant name of one `data` declaration, bare (`Non`) or with fields (`(Som v)`). */
export function xaRefPutVars(vs: unknown, acc: unknown): unknown {
  if ((pairp(vs) === null)) {
    return acc;
  } else if ((symbolp(head(vs)) && (!(head(vs) === null)))) {
    return xaRefPutVars(tail(vs), xaAvlPut(("__data_var:" + xaRefLow(head(vs))), true, acc));
  } else if ((pairp(head(vs)) && symbolp(head(head(vs))) && (!(head(head(vs)) === null)))) {
    return xaRefPutVars(tail(vs), xaAvlPut(("__data_var:" + xaRefLow(head(head(vs)))), true, acc));
  } else {
    return xaRefPutVars(tail(vs), acc);
  }
}

/**
 * Collects the unit's refined `(type Name (Base b pred ...))` aliases into `(table plain-table order)`:
 * each refined alias records `(binder preds base)` and each plain `(type A B)` records its target, so a plain
 * alias of a refined one inherits the refinement. A generic `(type (W a) ...)` alias is left out: its applications
 * `(W i64)` never carry a refinement (alien-eval agrees), and its own target `(type (W E) E)` names its parameter,
 * so recording it read `-> (W i64)` as a two-element `(Alias pred)` return and `(W E)` as the alias `E`. A record
 * alias `(type E (record ...))`, generic or not, is expanded at every use site too, so its field specs take the same
 * free-variable check (`xa-ref-fv-chk-rec`): `(:k (i64 q (= q y)))` read the caller's `y`.
 */
export function xaRefCollectRefs(forms: unknown, tnames: unknown, tab: unknown, plains: unknown, order: unknown): unknown {
  if ((forms === null)) {
    return [tab, plains, reverse(order)];
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(xaRefLow(head(f)), "type") &&
      al_truthy(xaAsmProperListP(f)) &&
      al_equal(xaListLen(f), 3n))) {
      const hdr = nth(1n, f);
      const nm = nth(0n, xaParseTypeHdr(hdr, "Type error"));
      const tgt = nth(2n, f);
      const tps = xaRefHdrTpset(hdr);
      const kind = xaRefSpecKind(tgt, tnames, tps);
      const _chk = xaRefChkSpec(kind, tgt, ("type " + nm));
      const _rfv = (
        (xaRecTypeP(tgt) === null)
          ? true
          : xaRefFvChkRec(xaRefRecLeaves([tgt], null), ("type " + nm), tnames, tps)
      );
      if ((!(tps === null))) {
        return xaRefCollectRefs(tail(forms), tnames, tab, plains, order);
      } else if (al_equal(kind, 2n)) {
        if ((!(xaSbHasP(nm, tab) === null))) {
          throw new Error(("Type error: duplicate type alias " + nm));
        } else {
          const _fv = xaRefFvChkPreds(tail(tail(tgt)), nth(1n, tgt), ("type " + nm), tnames);
          return xaRefCollectRefs(tail(forms), tnames, xaAvlPut(nm, [nth(1n, tgt), tail(tail(tgt)), head(tgt)], tab), plains, cons(nm, order));
        }
      } else if ((symbolp(tgt) && (!(tgt === null)))) {
        return xaRefCollectRefs(tail(forms), tnames, tab, xaAvlPut(nm, tgt, plains), cons(nm, order));
      } else {
        return xaRefCollectRefs(tail(forms), tnames, tab, plains, order);
      }
    } else {
      return xaRefCollectRefs(tail(forms), tnames, tab, plains, order);
    }
  }
}

/**
 * Walks an alias chain from `nm`, collecting each level as `(binder . predicates)` from the innermost base
 * outward; a plain alias is followed through, a chain ending at a foreign refined alias (the `" ?foreign"` table of
 * `tab`) takes its serialized levels first, and a repeated name is a cycle and fails closed.
 */
export function xaRefChainLoop(nm: unknown, tab: unknown, plains: unknown, seen: unknown, acc: unknown): unknown {
  if ((!(xaSbHasP(nm, seen) === null))) {
    throw new Error(("Type error: cyclic refined type alias " + nm));
  } else {
    const ent = xaSbGetVal(nm, tab);
    const pl = xaSbGetVal(nm, plains);
    if ((!(ent === null))) {
      return xaRefChainLoop(xaRefLow(nth(2n, ent)), tab, plains, xaAvlPut(nm, true, seen), cons(cons(nth(0n, ent), nth(1n, ent)), acc));
    } else if ((!(pl === null))) {
      return xaRefChainLoop(xaRefLow(pl), tab, plains, xaAvlPut(nm, true, seen), acc);
    } else {
      return xaAppendFast(xaSbGetVal(nm, xaSbGetVal(" ?foreign", tab)), acc);
    }
  }
}

/**
 * Resolves one alias to its base-first list of `(binder . predicates)` levels, so a chained alias such as
 * `(type PrivPort (Port p (<= p 1023)))` carries `Port`'s range ahead of its own bound.
 */
export function xaRefResolveOne(nm: unknown, tab: unknown, plains: unknown): unknown {
  return xaRefChainLoop(nm, tab, plains, null, null);
}

/**
 * Builds the resolved refinement table keyed by alias name; a plain alias of a refined one resolves to the
 * same levels, so `(type MyPort Port)` keeps `Port`'s predicate.
 */
export function xaRefResolveAll(names: unknown, tab: unknown, plains: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaRefResolveAll(tail(names), tab, plains, xaAvlPut(head(names), xaRefResolveOne(head(names), tab, plains), acc));
  }
}

/** Conjoins the predicates of one chain level under a `let` binding its own binder to `to`. */
export function xaRefLevelPred(lv: unknown, to: unknown): unknown {
  return xaRefBindPred(xaVecnConjList(tail(lv)), head(lv), to);
}

/** Folds every chain level of a resolved alias into one predicate over `to`. */
export function xaRefLevelsPred(lvs: unknown, to: unknown, acc: unknown): unknown {
  if ((lvs === null)) {
    return acc;
  } else {
    return xaRefLevelsPred(tail(lvs), to, xaRefConj(acc, xaRefLevelPred(head(lvs), to)));
  }
}

/** Predicate of refined alias `nm` over the value `to`, or nil when `nm` carries no refinement. */
export function xaRefAliasPred(nm: unknown, to: unknown, rtab: unknown): unknown {
  const lvs = xaSbGetVal(nm, rtab);
  if ((lvs === null)) {
    return null;
  } else {
    return xaRefLevelsPred(lvs, to, null);
  }
}

/**
 * `xa-ref-alias-pred` for a type name read where the generic type parameters `tpset` are in scope: a parameter that
 * shares a refined alias's spelling (`(def (id E) ((x E)) -> E x)` beside `(type E (i64 p (even-p p)))`) names the
 * parameter, never the alias, so it contributes no predicate.
 */
export function xaRefAliasPredTp(nm: unknown, to: unknown, rtab: unknown, tpset: unknown): unknown {
  if ((!(xaSbHasP(nm, tpset) === null))) {
    return null;
  } else {
    return xaRefAliasPred(nm, to, rtab);
  }
}

/** Free call heads of an expanded predicate: the function names its calls reach from the declaration site. */
export function xaRefHyHeads(pred: unknown, tn: unknown): unknown {
  return xaRefFvScan([cons(pred, null)], null, null, null, tn, 0n);
}

/**
 * Free names of an expression: every function it calls and every value name it reads without binding it itself, a
 * function passed by value (`(funcall even-p y)`, `(apply1 even-p y)`) included. A binding at the site the expression
 * runs in captures any of them, not only a call head.
 */
export function xaRefFreeRefs(e: unknown, tn: unknown): unknown {
  return xaRefFvScan([cons(e, null)], null, true, null, tn, 0n);
}

/**
 * Alias-contributed predicate of a binder or return type over `to`: exactly the part `xa-ref-type-pred`,
 * `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` expand from a refined alias declared elsewhere, namely a refined alias
 * name, the refined alias base of an inline spec, the inner type of a nullable `(? T)`, that of every field type of an
 * inline record (`xa-ref-alias-parts`), that of every element and key type of a container annotation, every element
 * check of a container alias (`xa-ref-ctr-alias-part`), or (`ret`) the type heading a two-element `(T pred)` return
 * with a predicate-shaped `pred` (`xa-ref-ret-pred-form-p`). A type parameter of `tpset` and any other compound type
 * expand nothing; an inline predicate is written at its own use site and may mean that site's locals on purpose.
 * Skipping records let `(r (record (:port Even)))` beside a parameter `even-p` waive `Even` on an odd port, and skipping
 * containers let `(v (vec Even))` waive it on every element.
 */
export function xaRefAliasPart(rawt: unknown, to: unknown, rtab: unknown, tn: unknown, tpset: unknown, ret: unknown): unknown {
  const uw = xaRefUnwrapOpt(rawt, 0n);
  const rt = xaRefRecalTgt(rawt, xaRefRatab(rtab, tn), tpset);
  if ((tail(uw) > 0n)) {
    return xaRefAliasPart(head(uw), to, rtab, tn, tpset, null);
  } else if (((!(rt === null)) && (xaRecTypeP(rawt) === null))) {
    return xaRefAliasPartsDecl(xaRefRecLeaves([rt], null), to, rtab, tn, null, 0n);
  } else if ((symbolp(rawt) && (!(rawt === null)))) {
    return al_or(
      xaRefAliasPredTp(xaRefLow(rawt), to, rtab, tpset),
      () => xaRefCtrAliasPart(rawt, to, rtab, tn, tpset)
    );
  } else if ((pairp(rawt) === null)) {
    return null;
  } else if (al_truthy(xaRecTypeP(rawt))) {
    return xaRefAliasParts(xaRefRecLeaves([rawt], null), to, rtab, tn, tpset, null);
  } else if ((!(xaRefCtrElems(rawt, tn) === null))) {
    return xaRefAliasParts(xaRefCtrElems(rawt, tn), xaRefElVar(), rtab, tn, tpset, null);
  } else if ((symbolp(head(rawt)) &&
    (!(head(rawt) === null)) &&
    al_equal(xaRefSpecKind(rawt, tn, tpset), 2n))) {
    return xaRefAliasPredTp(xaRefLow(head(rawt)), to, rtab, tpset);
  } else if ((al_truthy(ret) &&
    al_truthy(xaAsmProperListP(rawt)) &&
    al_equal(xaListLen(rawt), 2n) &&
    al_truthy(xaRefRetPredFormP(nth(1n, rawt), tn, tpset)))) {
    return xaRefAliasPart(head(rawt), to, rtab, tn, tpset, null);
  } else {
    return null;
  }
}

/**
 * Alias-contributed predicates of a record alias's field types, read in its declaration's scope: an inline spec the
 * declaration wrote contributes its own predicates too (the alias's use site did not write them), through nested
 * records and container key and element types (bounded worklist).
 */
export function xaRefAliasPartsDecl(ts: unknown, to: unknown, rtab: unknown, tn: unknown, acc: unknown, n: unknown): unknown {
  if (((ts === null) || (n > 512n))) {
    return acc;
  } else {
    const u = head(xaRefUnwrapOpt(head(ts), 0n));
    const els = (pairp(u) ? xaRefCtrElems(u, tn) : null);
    if ((!(els === null))) {
      return xaRefAliasPartsDecl(xaAppendFast(els, tail(ts)), to, rtab, tn, acc, (n + 1n));
    } else if (al_truthy(xaRecTypeP(u))) {
      return xaRefAliasPartsDecl(xaAppendFast(xaRefRecLeaves([u], null), tail(ts)), to, rtab, tn, acc, (n + 1n));
    } else {
      const own = (al_equal(xaRefSpecKind(u, tn, null), 2n) ? cons(sym("and"), tail(tail(u))) : null);
      return xaRefAliasPartsDecl(tail(ts), to, rtab, tn, xaRefConj(xaRefConj(acc, own), xaRefAliasPart(u, to, rtab, tn, null, null)), (n + 1n));
    }
  }
}

/**
 * Record a record alias `rawt` (plain `Cfg` or applied `(Cfg i64)`) names in `ratab` (`xa-rec-refine-target`), or nil
 * when its head is a generic type parameter of `tpset`, which shadows an alias of the same spelling.
 */
export function xaRefRecalTgt(rawt: unknown, ratab: unknown, tpset: unknown): unknown {
  const h = ((symbolp(rawt) && (!(rawt === null))) ? rawt : ((pairp(rawt) && symbolp(head(rawt)) && (!(head(rawt) === null)) && (xaRecTypeP(rawt) === null)) ? head(rawt) : null));
  if (((!(h === null)) && (!(xaSbHasP(xaRefLow(h), tpset) === null)))) {
    return null;
  } else {
    return xaRecRefineTarget(rawt, ratab);
  }
}

/** The record alias table the desugaring passes along in the refined-alias table or the type-name set. */
export function xaRefRatab(rtab: unknown, tn: unknown): unknown {
  const a = xaSbGetVal(" ?recalias", rtab);
  if ((a === null)) {
    return xaSbGetVal(" ?recalias", tn);
  } else {
    return a;
  }
}

/**
 * Alias-contributed predicate of a container alias name, every element and key check of its declared target, inline
 * element specs included: the declaration is expanded at the use site (`xa-ref-ctr-alias-pred`). nil for a type
 * parameter of `tpset` or any other name.
 */
export function xaRefCtrAliasPart(rawt: unknown, to: unknown, rtab: unknown, tn: unknown, tpset: unknown): unknown {
  if ((!(xaSbHasP(xaRefLow(rawt), tpset) === null))) {
    return null;
  } else {
    return tail(xaRefCtrAliasPred(rawt, to, rtab, tn, tpset, ("type " + xaRefLow(rawt))));
  }
}

/**
 * Conjoined `xa-ref-alias-part` of the field types of an inline record (`xa-ref-rec-leaves`) or of a container's key and
 * element types (a nil key type contributes nothing).
 */
export function xaRefAliasParts(ts: unknown, to: unknown, rtab: unknown, tn: unknown, tpset: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    return xaRefAliasParts(tail(ts), to, rtab, tn, tpset, xaRefConj(acc, xaRefAliasPart(head(ts), to, rtab, tn, tpset, null)));
  }
}

/**
 * Rejects an expansion site where a local binding shares the name of a function the alias predicate calls: the
 * synthesized contract or always-on `lambda` guard would call that local instead (a `len` parameter or enclosing
 * `let` turned `(> (len s) 0)` into a call of an integer, and a local `even-p` lambda waived the check outright).
 */
export function xaRefHyChk(pred: unknown, locals: unknown, ctx: unknown, tn: unknown): unknown {
  if (((pred === null) || (locals === null))) {
    return true;
  } else {
    const hit = xaVecnRolesClash(xaAvlKeysStk([xaRefHyHeads(pred, tn)], null), locals);
    if ((hit === null)) {
      return true;
    } else {
      throw new Error(("Type error: refinement predicate expanded in " + (ctx + (" calls " + (hit + ", which a local binding of the same name shadows there; rename that local")))));
    }
  }
}

/** Hygiene of every refined-alias binder of a parameter or field list against the local set. */
export function xaRefHyChkBinders(ps: unknown, locals: unknown, rtab: unknown, tn: unknown, tpset: unknown, ctx: unknown): unknown {
  if ((pairp(ps) === null)) {
    return true;
  } else if ((pairp(head(ps)) &&
    pairp(tail(head(ps))) &&
    symbolp(head(head(ps))) &&
    (!(head(head(ps)) === null)))) {
    return (
      al_truthy(xaRefHyChk(xaRefAliasPart(nth(1n, head(ps)), head(head(ps)), rtab, tn, tpset, null), locals, ctx, tn))
        ? xaRefHyChkBinders(tail(ps), locals, rtab, tn, tpset, ctx)
        : null
    );
  } else {
    return xaRefHyChkBinders(tail(ps), locals, rtab, tn, tpset, ctx);
  }
}

/**
 * Hygiene of a definition's refinements: parameter predicates against the parameter names its synthesized
 * `requires` sees, the return predicate against those plus `result`, which its `ensures` binds (a helper named
 * `result` was captured by the return value, waiving the check or trapping "Not callable" on valid data).
 */
export function xaRefHyChkDef(ps: unknown, sig: unknown, rtab: unknown, tn: unknown, tpset: unknown, ctx: unknown): unknown {
  const locals = xaRefFvAddNames(ps, null);
  return (
    al_truthy(xaRefHyChkBinders(ps, locals, rtab, tn, tpset, ctx))
      ? (
        (nth(0n, sig) === null)
          ? true
          : xaRefHyChkRet(nth(1n, sig), xaAvlPut("result", true, locals), rtab, tn, tpset, ctx)
      )
      : null
  );
}

/**
 * Hygiene of a `->` return refinement under `locals`, the names its `ensures` sees: one return type, or every slot of a
 * multi-value `(values T0 T1 ...)` return (`xa-ref-rw-values-slots` checks slot `k` over `result` / `__xa_cr<k>`).
 */
export function xaRefHyChkRet(rawret: unknown, locals: unknown, rtab: unknown, tn: unknown, tpset: unknown, ctx: unknown): unknown {
  if (al_truthy(xaRefValuesRetP(rawret))) {
    return xaRefHyChkBinders(xaRefSlotSpecs(tail(rawret), 0n, null), locals, rtab, tn, tpset, ctx);
  } else {
    return xaRefHyChk(xaRefAliasPart(rawret, sym("result"), rtab, tn, tpset, true), locals, ctx, tn);
  }
}

/** The slots of a `(values T0 T1 ...)` return as `(name T)` specs over the names their `ensures` binds. */
export function xaRefSlotSpecs(slots: unknown, idx: unknown, acc: unknown): unknown {
  if ((pairp(slots) === null)) {
    return reverse(acc);
  } else {
    return xaRefSlotSpecs(tail(slots), (idx + 1n), cons(
      [(al_equal(idx, 0n) ? sym("result") : stringToSymbol(("__xa_cr" + al_str(idx)))), head(slots)],
      acc
    ));
  }
}

/**
 * Hygiene of a `struct` or ADT variant's refined-alias fields: the generated constructor's `requires` sees every
 * field name, and the generated accessor's `ensures` binds `result`.
 */
export function xaRefHyChkFields(fs: unknown, rtab: unknown, tn: unknown, tpset: unknown, ctx: unknown): unknown {
  return xaRefHyChkBinders(fs, xaAvlPut("result", true, xaRefFvAddNames(fs, null)), rtab, tn, tpset, ctx);
}

/**
 * Hygiene of every refined `lambda` of one top-level form, each checked against the binders that actually enclose
 * it plus its own parameters: the locals its always-on guards run under. The form is in declaration position.
 */
export function xaRefHyChkForm(f: unknown, rtab: unknown, tn: unknown): unknown {
  return xaRefHyWalk(xaRefHyPushDecl(f, cons(null, null), tn, null), rtab, tn);
}

/**
 * Explicit-stack walk of the code of a top-level form over `(node . (locals . tps))` items: `locals` are the value
 * binders in scope at the node and `tps` the generic type parameters, so every `lambda` reached is checked under its
 * own sets. Every node is an expression: only `xa-ref-hy-push-decl` reads a declaration head. Quoted data and vector
 * literals are skipped and a `quasiquote` template contributes only its holes' code (`xa-ref-qq-code`): a `lambda`
 * written as data in `` `(lambda ((x Even)) ...) `` was checked as code and falsely rejected beside a local `even-p`. A
 * flat set of every binder anywhere in the form rejected a lambda for a `len` bound only in a sibling `let` or another
 * `impl` method.
 */
export function xaRefHyWalk(stk: unknown, rtab: unknown, tn: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else if ((pairp(head(head(stk))) === null)) {
    return xaRefHyWalk(tail(stk), rtab, tn);
  } else {
    const x = head(head(stk));
    const hs = xaRefLow2(head(x));
    const env = tail(head(stk));
    if (al_truthy(xaStrIn(hs, "quote", "__xa_vec_lit"))) {
      return xaRefHyWalk(tail(stk), rtab, tn);
    } else if (al_equal(hs, "quasiquote")) {
      return xaRefHyWalk(xaAirLCwTselfSeqAll(xaRefQqCode(x), env, tail(stk)), rtab, tn);
    } else {
      const _l = xaRefHyChkNode(x, hs, env, rtab, tn);
      return xaRefHyWalk(xaRefHyPush(x, hs, env, tn, tail(stk)), rtab, tn);
    }
  }
}

/**
 * The hygiene checks one walked node owes under its scope `env`: a refined `lambda`'s guards under its binders, and the
 * contract assertion of each refined typed `let` / `let*` / `par-let` / `bind` / `mv-let` binder under the binders in
 * scope where `xa-ref-lam-fix` places it. A function parameter named `even-p` was called by an `Even` binder's check.
 * Under generic type parameters each such binder's and `lambda`'s types take `xa-ref-tp-chk-node` first.
 */
export function xaRefHyChkNode(x: unknown, hs: unknown, env: unknown, rtab: unknown, tn: unknown): unknown {
  const _tp = ((tail(env) === null) ? true : xaRefTpChkNode(x, hs, tail(env), rtab, tn));
  if ((al_equal(hs, "lambda") && al_truthy(xaRefLamFormP(x)))) {
    return xaRefHyChkLam(x, xaRefFvAddNames(xaNthSafe(1n, x), head(env)), rtab, tn, tail(env));
  } else if (al_truthy(xaStrIn(hs, "let", "par-let"))) {
    return xaRefHyChkLetBnds(xaNthSafe(1n, x), hs, head(env), rtab, tn, tail(env));
  } else if (al_equal(hs, "let*")) {
    return xaRefHyChkSeqBnds(xaNthSafe(1n, x), head(env), rtab, tn, tail(env));
  } else if (al_truthy(xaStrIn(hs, "if-some", "when-some"))) {
    const bs = xaNthSafe(1n, x);
    if ((pairp(bs) && pairp(head(bs)))) {
      return xaRefHyChkSeqBnds(bs, head(env), rtab, tn, tail(env));
    } else {
      return true;
    }
  } else if (al_truthy(xaStrIn(hs, "bind", "mv-let"))) {
    return xaRefHyChkVars(xaNthSafe(1n, x), hs, xaRefFvAddNames(xaNthSafe(1n, x), head(env)), rtab, tn, tail(env));
  } else {
    return true;
  }
}

/**
 * Rejects a typed binder or `lambda` signature whose refinement spec binds a name of the generic type parameters `tps`,
 * with the arity diagnostic of the type application the compiler reads it as (`xa-ref-spec-kind`): a `lambda`'s
 * parameter and return types (the head of a two-element `(T pred)` return) and each typed `let` / `let*` / `par-let`
 * / `if-some` / `when-some` binder and `bind` / `mv-let` variable. alien-eval's declaration walk makes the same check
 * (`xae-t12-sc-chk-node`), and inside a generic record alias's field spec nothing else did until a use expanded it.
 */
export function xaRefTpChkNode(x: unknown, hs: unknown, tps: unknown, rtab: unknown, tn: unknown): unknown {
  if ((al_equal(hs, "lambda") && al_truthy(xaRefLamFormP(x)))) {
    const sig = xaSplitDefunSig(tail(tail(x)));
    return (
      al_truthy(xaRefTpChkSpecs(xaNthSafe(1n, x), tps, rtab, tn))
        ? (
          (nth(0n, sig) === null)
            ? true
            : xaRefTpChkType(xaRefTpRetHead(nth(1n, sig), tn, tps), tps, rtab, tn)
        )
        : null
    );
  } else if (al_truthy(xaStrIn(hs, "let", "let*", "par-let"))) {
    return xaRefTpChkBnds(xaNthSafe(1n, x), tps, rtab, tn);
  } else if (al_truthy(xaStrIn(hs, "if-some", "when-some"))) {
    const bs = xaNthSafe(1n, x);
    if ((pairp(bs) && pairp(head(bs)))) {
      return xaRefTpChkBnds(bs, tps, rtab, tn);
    } else {
      return true;
    }
  } else if (al_truthy(xaStrIn(hs, "bind", "mv-let"))) {
    return xaRefTpChkSpecs(xaNthSafe(1n, x), tps, rtab, tn);
  } else {
    return true;
  }
}

/**
 * The type a `lambda` return refines: the head of a two-element `(T pred)` return with a predicate-shaped `pred`, else
 * the return itself.
 */
export function xaRefTpRetHead(rawret: unknown, tn: unknown, tps: unknown): unknown {
  if ((pairp(rawret) &&
    al_truthy(xaAsmProperListP(rawret)) &&
    al_equal(xaListLen(rawret), 2n) &&
    al_truthy(xaRefRetPredFormP(nth(1n, rawret), tn, tps)))) {
    return head(rawret);
  } else {
    return rawret;
  }
}

/** `xa-ref-tp-chk-type` over the type of every `(name T ...)` entry of a parameter or variable list. */
export function xaRefTpChkSpecs(ps: unknown, tps: unknown, rtab: unknown, tn: unknown): unknown {
  if ((pairp(ps) === null)) {
    return true;
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))))) {
    return (
      al_truthy(xaRefTpChkType(nth(1n, head(ps)), tps, rtab, tn))
        ? xaRefTpChkSpecs(tail(ps), tps, rtab, tn)
        : null
    );
  } else {
    return xaRefTpChkSpecs(tail(ps), tps, rtab, tn);
  }
}

/** `xa-ref-tp-chk-type` over the type of every typed binding `((name T) init)` of a `let` binding list. */
export function xaRefTpChkBnds(bs: unknown, tps: unknown, rtab: unknown, tn: unknown): unknown {
  if ((pairp(bs) === null)) {
    return true;
  } else if (al_truthy(xaRefTypedBndP(head(bs)))) {
    return (
      al_truthy(xaRefTpChkType(nth(1n, head(head(bs))), tps, rtab, tn))
        ? xaRefTpChkBnds(tail(bs), tps, rtab, tn)
        : null
    );
  } else {
    return xaRefTpChkBnds(tail(bs), tps, rtab, tn);
  }
}

/**
 * Rejects a type annotation, read through `(? ...)` and the field types of an inline record, that spells a refinement
 * spec `(Base b pred ...)` over a non-parameter base whose binder `b` is in `tps`: "Type error: Type [alias] <base>
 * expects 0 type arguments, got <n>", as the type checks reject it in a generic definition.
 */
export function xaRefTpChkType(texpr: unknown, tps: unknown, rtab: unknown, tn: unknown): unknown {
  const u = head(xaRefUnwrapOpt(texpr, 0n));
  if (al_truthy(xaRecTypeP(u))) {
    return xaRefTpChkLeaves(xaRefRecLeaves([u], null), tps, rtab, tn);
  } else if ((!(xaRefCtrElems(u, tn) === null))) {
    return xaRefTpChkLeaves(xaRefCtrElems(u, tn), tps, rtab, tn);
  } else if ((pairp(u) &&
    al_truthy(xaAsmProperListP(u)) &&
    (xaListLen(u) >= 3n) &&
    al_truthy(xaRefBaseOkP(head(u), tn)) &&
    al_truthy(xaRefBaseAtomicP(head(u), tn)) &&
    (xaSbHasP(xaRefLow2(head(u)), tps) === null) &&
    al_truthy(xaRefPredsShapeP(tail(tail(u)))) &&
    symbolp(nth(1n, u)) &&
    (!(nth(1n, u) === null)) &&
    (!(xaSbHasP(xaRefLow(nth(1n, u)), tps) === null)))) {
    const b = xaRefLow(head(u));
    throw new Error(("Type error: Type " + ((
  (al_truthy(xaSbHasP(b, rtab)) || al_truthy(xaSbHasP(b, xaSbGetVal(" ?recalias", rtab))))
    ? "alias "
    : ""
) + (b + (" expects 0 type arguments, got " + al_str((xaListLen(u) - 1n)))))));
  } else {
    return true;
  }
}

/** `xa-ref-tp-chk-type` over the field types of a record (`xa-ref-rec-leaves`), none of them a record. */
export function xaRefTpChkLeaves(ts: unknown, tps: unknown, rtab: unknown, tn: unknown): unknown {
  if ((ts === null)) {
    return true;
  } else {
    return (
      al_truthy(xaRefTpChkType(head(ts), tps, rtab, tn))
        ? xaRefTpChkLeaves(tail(ts), tps, rtab, tn)
        : null
    );
  }
}

/** True for a typed binding `((name T) init)`, the shape whose refinement `xa-ref-rw-let-bnds` checks. */
export function xaRefTypedBndP(b: unknown): unknown {
  return (
    pairp(b)
      ? (
        al_truthy(xaAsmProperListP(b))
          ? (al_equal(xaListLen(b), 2n) ? xaRefTypedVarP(head(b)) : null)
          : null
      )
      : null
  );
}

/** True for a typed binder `(name T)` of a `let` binding or a `bind` / `mv-let` variable list. */
export function xaRefTypedVarP(v: unknown): unknown {
  return (
    pairp(v)
      ? (
        al_truthy(xaAsmProperListP(v))
          ? (al_equal(xaListLen(v), 2n) && (symbolp(head(v)) && al_bool((!(head(v) === null)))))
          : null
      )
      : null
  );
}

/** Hygiene of one typed binder `(name T)` of form `hs`: its alias-contributed predicate against `locals`. */
export function xaRefHyChkBnd(v: unknown, hs: unknown, locals: unknown, rtab: unknown, tn: unknown, tps: unknown): unknown {
  return xaRefHyChk(xaRefAliasPart(nth(1n, v), head(v), rtab, tn, tps, null), locals, (hs + (" binder " + al_str(head(v)))), tn);
}

/**
 * Hygiene of a parallel `let` / `par-let`: each refined binding is checked inside its own initializer
 * (`xa-ref-rw-let-bnds`), where the outer scope `locals` and the binder itself are bound and no sibling is.
 */
export function xaRefHyChkLetBnds(bs: unknown, hs: unknown, locals: unknown, rtab: unknown, tn: unknown, tps: unknown): unknown {
  if ((pairp(bs) === null)) {
    return true;
  } else if (al_truthy(xaRefTypedBndP(head(bs)))) {
    return (
      al_truthy(xaRefHyChkBnd(head(head(bs)), hs, xaAvlPut(xaRefLow(head(head(head(bs)))), true, locals), rtab, tn, tps))
        ? xaRefHyChkLetBnds(tail(bs), hs, locals, rtab, tn, tps)
        : null
    );
  } else {
    return xaRefHyChkLetBnds(tail(bs), hs, locals, rtab, tn, tps);
  }
}

/**
 * Hygiene of a `let*`: each refined binding is checked right after it binds (`xa-ref-fold-letstar`), under the outer
 * scope, every earlier binder and itself.
 */
export function xaRefHyChkSeqBnds(bs: unknown, locals: unknown, rtab: unknown, tn: unknown, tps: unknown): unknown {
  if ((pairp(bs) === null)) {
    return true;
  } else {
    const nl = xaRefFvAddNames([head(bs)], locals);
    return (
      al_truthy((
        (xaRefTypedBndP(head(bs)) === null)
          ? true
          : xaRefHyChkBnd(head(head(bs)), "let*", nl, rtab, tn, tps)
      ))
        ? xaRefHyChkSeqBnds(tail(bs), nl, rtab, tn, tps)
        : null
    );
  }
}

/**
 * Hygiene of a `bind` / `mv-let` variable list: every refined variable is checked at the head of the body
 * (`xa-ref-rw-bind-vars`), where all of the variables are bound.
 */
export function xaRefHyChkVars(vs: unknown, hs: unknown, locals: unknown, rtab: unknown, tn: unknown, tps: unknown): unknown {
  if ((pairp(vs) === null)) {
    return true;
  } else if (al_truthy(xaRefTypedVarP(head(vs)))) {
    return (
      al_truthy(xaRefHyChkBnd(head(vs), hs, locals, rtab, tn, tps))
        ? xaRefHyChkVars(tail(vs), hs, locals, rtab, tn, tps)
        : null
    );
  } else {
    return xaRefHyChkVars(tail(vs), hs, locals, rtab, tn, tps);
  }
}

/** Checks one `lambda`'s refined-alias parameters and return against the binder set its guards run under. */
export function xaRefHyChkLam(x: unknown, locs: unknown, rtab: unknown, tn: unknown, tps: unknown): unknown {
  const sig = xaSplitDefunSig(tail(tail(x)));
  return (
    al_truthy(xaRefHyChkBinders(xaNthSafe(1n, x), locs, rtab, tn, tps, "lambda"))
      ? (
        (nth(0n, sig) === null)
          ? true
          : xaRefHyChk(xaRefAliasPart(nth(1n, sig), sym("__xa_lrr"), rtab, tn, tps, true), locs, "lambda", tn)
      )
      : null
  );
}

/**
 * Type-parameter names a definition, `trait`, parameterized `impl`, or generic `struct` / `defstruct` / `data` form
 * opens for everything inside it, added to the enclosing set `tps`: `(def (id E) ...)`, `(trait (C a) ...)`, `(impl ((a
 * Ord)) (Ord (list a)) ...)` and `(struct (Box E) ...)` bind their parameters as types, so a refined alias sharing
 * one's spelling is not what that name means there (a field invariant's `(lambda ((y E)) -> E y)` got the alias guard
 * `(even-p y)`, a type error under `--check-contracts`, and a hygiene rejection beside a field named `even-p`). Only a
 * form in declaration position is such a declaration (`xa-ref-lam-decl`, `xa-ref-hy-push-decl`): `(data (+ 0 Even)
 * ...)` in an expression calls a local `data`, and reading `(+ 0 Even)` as its header made `Even` a type parameter of
 * the call's arguments, erasing every `Even` guard there.
 */
export function xaRefScopeTps(x: unknown, tps: unknown): unknown {
  const hs = xaRefLow2(head(x));
  if (((al_truthy(xaRefDefHeadP(hs)) || al_truthy(xaStrIn(hs, "trait", "struct", "defstruct", "data"))) &&
    pairp(tail(x)) &&
    pairp(nth(1n, x)))) {
    return xaRefTpNames(tail(nth(1n, x)), tps);
  } else if ((al_equal(hs, "impl") && al_truthy(xaTrPimplFormP(x)))) {
    return xaRefTpNames(nth(1n, x), tps);
  } else {
    return tps;
  }
}

/** Adds the lowercased name of each bare `a` or constrained `(a Ord ...)` entry of a header parameter list to `tps`. */
export function xaRefTpNames(ps: unknown, tps: unknown): unknown {
  if ((pairp(ps) === null)) {
    return tps;
  } else if ((symbolp(head(ps)) && (!(head(ps) === null)))) {
    return xaRefTpNames(tail(ps), xaAvlPut(xaRefLow(head(ps)), true, tps));
  } else if ((pairp(head(ps)) && symbolp(head(head(ps))) && (!(head(head(ps)) === null)))) {
    return xaRefTpNames(tail(ps), xaAvlPut(xaRefLow(head(head(ps))), true, tps));
  } else {
    return xaRefTpNames(tail(ps), tps);
  }
}

/** The walker scope `env` with the names a binder or parameter list introduces added to its value binders. */
export function xaRefHyEnvAdd(bs: unknown, env: unknown): unknown {
  return cons(xaRefFvAddNames(bs, head(env)), tail(env));
}

/** The walker scope `env` with the one lowercase name `s` added to its value binders. */
export function xaRefHyEnvPut(s: unknown, env: unknown): unknown {
  return cons(xaAvlPut(s, true, head(env)), tail(env));
}

/**
 * Pushes the sub-forms of one expression node with the scope each sees: `let` / `par-let` initializers outside and the
 * body inside the binders, `let*` initializers under the binders before them, each typed binder's inline spec under the
 * binders its check sees (`xa-ref-hy-push-bnd-specs`), `lambda` parts under the binders its lowering wraps them in
 * (`xa-ref-hy-push-lam`), `bind` and `mv-let` bodies and variable specs under their variables, `match` / `recv-match`
 * guards and bodies under their pattern variables, `case` bodies (never its datum keys) and every other sub-form under
 * the node's own scope. A definition, `trait`, `struct` or `data` head here is a call of a local of that name, whose
 * arguments are code: reading it as a declaration dropped `(data (funcall (lambda ((a Even)) -> i64 a) y))`'s argument.
 */
export function xaRefHyPush(x: unknown, hs: unknown, env: unknown, tn: unknown, stk: unknown): unknown {
  if (al_truthy(xaStrIn(hs, "let", "par-let"))) {
    return xaRefHyPushBndSpecs(xaNthSafe(1n, x), env, null, tn, xaRefHyPushInits(xaNthSafe(1n, x), env, xaAirLCwTselfSeqAll(xaRefTail(2n, x), xaRefHyEnvAdd(xaNthSafe(1n, x), env), stk)));
  } else if (al_equal(hs, "let*")) {
    return xaRefHyPushBndSpecs(xaNthSafe(1n, x), env, true, tn, xaRefHyPushSeq(xaNthSafe(1n, x), env, xaRefTail(2n, x), stk));
  } else if (al_truthy(xaStrIn(hs, "if-some", "when-some"))) {
    const bs0 = xaNthSafe(1n, x);
    const sbs = ((pairp(bs0) && symbolp(head(bs0))) ? [bs0] : bs0);
    const rest = xaRefTail(2n, x);
    const thenEs = (al_equal(hs, "if-some") ? (pairp(rest) ? [head(rest)] : null) : rest);
    const elseEs = ((al_equal(hs, "if-some") && pairp(rest)) ? tail(rest) : null);
    return xaRefHyPushBndSpecs(sbs, env, true, tn, xaRefHyPushSeq(sbs, env, thenEs, xaAirLCwTselfSeqAll(elseEs, env, stk)));
  } else if (al_equal(hs, "lambda")) {
    return xaRefHyPushLam(x, env, tn, stk);
  } else if (al_truthy(xaStrIn(hs, "bind", "mv-let"))) {
    const benv = xaRefHyEnvAdd(xaNthSafe(1n, x), env);
    return xaRefHyPushVarSpecs(xaNthSafe(1n, x), benv, tn, cons(cons(xaNthSafe(2n, x), env), xaAirLCwTselfSeqAll(xaRefTail(3n, x), benv, stk)));
  } else if (al_truthy(xaStrIn(hs, "if-match", "when-match"))) {
    const pat = xaNthSafe(1n, x);
    const scrut = xaNthSafe(2n, x);
    const rest = xaRefTail(3n, x);
    const penv = cons(xaRefClauseBinds(pat, tn, head(env)), tail(env));
    const thenEs = (al_equal(hs, "if-match") ? (pairp(rest) ? [head(rest)] : null) : rest);
    const elseEs = ((al_equal(hs, "if-match") && pairp(rest)) ? tail(rest) : null);
    return xaRefHyPushPatCode(pat, env, tn, cons(cons(scrut, env), xaAirLCwTselfSeqAll(thenEs, penv, xaAirLCwTselfSeqAll(elseEs, env, stk))));
  } else if (al_equal(hs, "match")) {
    return cons(cons(xaNthSafe(1n, x), env), xaRefHyPushCls(xaRefTail(2n, x), env, tn, stk));
  } else if (al_equal(hs, "recv-match")) {
    return xaRefHyPushCls(tail(x), env, tn, stk);
  } else if (al_equal(hs, "case")) {
    return cons(cons(xaNthSafe(1n, x), env), xaRefHyPushInits(xaRefTail(2n, x), env, stk));
  } else {
    return xaAirLCwTselfSeqAll(x, env, stk);
  }
}

/**
 * Pushes the code of one form in declaration position, a top-level form or a member of a top-level `impl` / `trait`
 * body, under the scopes its lowering gives it: a definition's parts (`xa-ref-hy-push-def`), a `trait`'s members under
 * the scopes their carried contracts see (`xa-ref-hy-push-trait`), an `impl`'s members as declarations in turn, a
 * macro's body under its parameters and `struct` / `data` field specs under every field name and `result`, each under
 * the type parameters its header opens (`xa-ref-scope-tps`). Any other form is an expression node.
 */
export function xaRefHyPushDecl(f: unknown, env: unknown, tn: unknown, stk: unknown): unknown {
  const hs = (pairp(f) ? xaRefLow2(head(f)) : "");
  if ((al_or(
    xaRefDefHeadP(hs),
    () => xaStrIn(hs, "trait", "impl", "defmacro", "struct", "defstruct", "data")
  ) === null)) {
    return cons(cons(f, env), stk);
  } else {
    const denv = cons(head(env), xaRefScopeTps(f, tail(env)));
    if (al_truthy(xaRefDefHeadP(hs))) {
      return xaRefHyPushDef(f, denv, tn, stk);
    } else if (al_equal(hs, "trait")) {
      return xaRefHyPushTrait(xaRefTail(2n, f), denv, tn, stk);
    } else if (al_equal(hs, "impl")) {
      return xaRefHyPushDecls(tail(f), denv, tn, stk);
    } else if (al_equal(hs, "defmacro")) {
      return xaAirLCwTselfSeqAll(tail(f), xaRefHyEnvAdd(xaNthSafe(2n, f), denv), stk);
    } else if (al_equal(hs, "data")) {
      return xaRefHyPushVars(xaRefTail(2n, f), denv, tn, stk);
    } else {
      return xaRefHyPushFields(xaRefTail(2n, f), denv, tn, stk);
    }
  }
}

/** `xa-ref-hy-push-decl` over every element of an `impl` body after its head; an atom tail holds no form. */
export function xaRefHyPushDecls(ms: unknown, env: unknown, tn: unknown, stk: unknown): unknown {
  if (pairp(ms)) {
    return xaRefHyPushDecls(tail(ms), env, tn, xaRefHyPushDecl(head(ms), env, tn, stk));
  } else {
    return stk;
  }
}

/**
 * Pushes the inline spec predicates of each typed binding `((name T) init)` of a `let` / `par-let` (`seq` nil) or
 * `let*` (`seq` t) binding list under the scope its contract assertion sees (`xa-ref-rw-let-bnds`,
 * `xa-ref-fold-letstar`): the outer scope and the binder itself, plus every earlier binder of a `let*`. Left out, a
 * nested `(let (((w Even) q)) w)` in such a spec escaped the hygiene check, and its `even-p` call reached a local
 * `even-p`.
 */
export function xaRefHyPushBndSpecs(bs: unknown, env: unknown, seq: unknown, tn: unknown, stk: unknown): unknown {
  if ((pairp(bs) === null)) {
    return stk;
  } else {
    const benv = xaRefHyEnvAdd([head(bs)], env);
    return xaRefHyPushBndSpecs(tail(bs), (al_truthy(seq) ? benv : env), seq, tn, (
      al_truthy(xaRefTypedBndP(head(bs)))
        ? xaRefHyPushSpec(nth(1n, head(head(bs))), benv, tn, stk)
        : stk
    ));
  }
}

/**
 * Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `env`, which binds
 * every variable, as the checks at the head of the body see them (`xa-ref-rw-bind-vars`).
 */
export function xaRefHyPushVarSpecs(vs: unknown, env: unknown, tn: unknown, stk: unknown): unknown {
  if ((pairp(vs) === null)) {
    return stk;
  } else if (al_truthy(xaRefTypedVarP(head(vs)))) {
    return xaRefHyPushVarSpecs(tail(vs), env, tn, xaRefHyPushSpec(nth(1n, head(vs)), env, tn, stk));
  } else {
    return xaRefHyPushVarSpecs(tail(vs), env, tn, stk);
  }
}

/**
 * Pushes a `lambda`'s code under the scopes its lowering gives it: inline parameter refinements and the body under its
 * parameters, its return refinement under the parameters plus what the always-on return guard binds. Pushing the
 * whole lambda under its parameters alone let a spec binder `len` or a `result` the guard binds capture a nested
 * refined lambda's alias call in every build.
 */
export function xaRefHyPushLam(x: unknown, env: unknown, tn: unknown, stk: unknown): unknown {
  const penv = xaRefHyEnvAdd(xaNthSafe(1n, x), env);
  const sig = xaSplitDefunSig(xaRefTail(2n, x));
  const s1 = xaRefHyPushSpecs(xaNthSafe(1n, x), penv, tn, stk);
  const s2 = (
    al_truthy(nth(0n, sig))
      ? xaRefHyPushRet(nth(1n, sig), xaRefHyEnvPut("__xa_lrr", penv), tn, true, s1)
      : s1
  );
  return xaAirLCwTselfSeqAll(nth(4n, sig), penv, s2);
}

/**
 * Pushes a definition's code under the scopes its contract lowering gives it: inline parameter refinements, `requires`
 * and `decreases` clauses and the body under the parameters, its `->` return refinement and every leading `ensures`
 * clause under the parameters plus `result`, the return value both are checked against.
 */
export function xaRefHyPushDef(x: unknown, env: unknown, tn: unknown, stk: unknown): unknown {
  const penv = xaRefHyEnvAdd(xaNthSafe(2n, x), env);
  const sig = xaSplitDefunSig(xaRefTail(3n, x));
  const s1 = xaRefHyPushSpecs(xaNthSafe(2n, x), penv, tn, stk);
  const s2 = (al_truthy(nth(0n, sig)) ? xaRefHyPushRet(nth(1n, sig), penv, tn, null, s1) : s1);
  return xaRefHyPushBody(nth(4n, sig), penv, s2);
}

/**
 * Pushes a definition body: each leading contract clause (never the last form, as `xa-split-defun-contracts` peels
 * them) under `env`, an `ensures` one under `env` plus `result`, then the remaining forms under `env`.
 */
export function xaRefHyPushBody(body: unknown, env: unknown, stk: unknown): unknown {
  if ((pairp(body) &&
    pairp(tail(body)) &&
    pairp(head(body)) &&
    symbolp(head(head(body))) &&
    al_truthy(xaStrIn(xaRefLow2(head(head(body))), "requires", "ensures", "decreases")))) {
    return xaRefHyPushBody(tail(body), env, xaAirLCwTselfSeqAll(
      tail(head(body)),
      (al_equal(xaRefLow2(head(head(body))), "ensures") ? xaRefHyEnvPut("result", env) : env),
      stk
    ));
  } else {
    return xaAirLCwTselfSeqAll(body, env, stk);
  }
}

/**
 * True for a required (bodyless) trait method `(m ((x T) ...) -> R ...)`: a symbol head that is no definition keyword,
 * a parameter list and the return arrow, the shape `xa-tr-parse-method` accepts.
 */
export function xaRefReqMethodP(m: unknown): unknown {
  return (
    pairp(m) &&
    (
      symbolp(head(m)) &&
      (
        al_bool((!(head(m) === null))) &&
        (
          al_bool((xaRefDefHeadP(xaRefLow(head(m))) === null)) &&
          (
            pairp(tail(m)) &&
            (
              (al_bool((nth(1n, m) === null)) || pairp(nth(1n, m))) &&
              (pairp(tail(tail(m))) && (al_equal(xaRefLow2(nth(2n, m)), "->") && pairp(tail(tail(tail(m))))))
            )
          )
        )
      )
    )
  );
}

/**
 * Parts of a required trait method `(m ps -> R [!cap] contract ...)` as `(R has-cap cap contracts)`, split as
 * `xa-tr-parse-method` splits them: a bodyless method may end right after its return type or capability clause, which
 * `xa-split-defun-sig` would take for a missing return type or a body.
 */
export function xaRefSigParts(m: unknown): unknown {
  const tl = xaRefTail(4n, m);
  if ((pairp(tl) && al_truthy(xaTrCapSpecP(head(tl))))) {
    return [nth(3n, m), true, head(tl), tail(tl)];
  } else {
    return [nth(3n, m), null, null, tl];
  }
}

/**
 * Pushes the members of a `trait` body after its header and any `:super <spec>` clause: a default `(def m ...)` as a
 * declaration of its own (`xa-ref-hy-push-decl`), a required method's code under the scopes its carried contracts see
 * (`xa-ref-hy-push-sig`). Walking a required method as plain code left its parameters and `result` out of scope, so a
 * `(requires ...)` whose refined lambda's guard calls `len` passed a trait parameter `len` by, which the impl's carried
 * copy then called.
 */
export function xaRefHyPushTrait(ms: unknown, env: unknown, tn: unknown, stk: unknown): unknown {
  if ((pairp(ms) === null)) {
    return stk;
  } else if (al_equal(xaRefLow2(head(ms)), ":super")) {
    return xaRefHyPushTrait(xaRefTail(2n, ms), env, tn, stk);
  } else if (al_truthy(xaRefReqMethodP(head(ms)))) {
    return xaRefHyPushTrait(tail(ms), env, tn, xaRefHyPushSig(head(ms), env, tn, stk));
  } else {
    return xaRefHyPushTrait(tail(ms), env, tn, xaRefHyPushDecl(head(ms), env, tn, stk));
  }
}

/**
 * Pushes a required trait method's code under the scopes of the impls it is carried onto: inline parameter refinements,
 * `requires` and `decreases` clauses under its parameters, its `->` return refinement and every `ensures` clause under
 * the parameters plus `result`. A required method has no body: every form after its return type and capability clause
 * is a contract clause.
 */
export function xaRefHyPushSig(m: unknown, env: unknown, tn: unknown, stk: unknown): unknown {
  const penv = xaRefHyEnvAdd(nth(1n, m), env);
  const sp = xaRefSigParts(m);
  const s1 = xaRefHyPushSpecs(nth(1n, m), penv, tn, stk);
  return xaRefHyPushCtrs(nth(3n, sp), penv, xaRefHyPushRet(nth(0n, sp), penv, tn, null, s1));
}

/**
 * Pushes the contract clauses of a required trait method: an `ensures` clause's predicates under `env` plus `result`, a
 * `requires` or `decreases` clause's under `env`, and any other form as one node under `env`.
 */
export function xaRefHyPushCtrs(cs: unknown, env: unknown, stk: unknown): unknown {
  if ((pairp(cs) === null)) {
    return stk;
  } else if ((pairp(head(cs)) && al_equal(xaRefLow2(head(head(cs))), "ensures"))) {
    return xaRefHyPushCtrs(tail(cs), env, xaAirLCwTselfSeqAll(tail(head(cs)), xaRefHyEnvPut("result", env), stk));
  } else if ((pairp(head(cs)) && al_truthy(xaStrIn(xaRefLow2(head(head(cs))), "requires", "decreases")))) {
    return xaRefHyPushCtrs(tail(cs), env, xaAirLCwTselfSeqAll(tail(head(cs)), env, stk));
  } else {
    return xaRefHyPushCtrs(tail(cs), env, cons(cons(head(cs), env), stk));
  }
}

/**
 * Pushes the code of a `->` return annotation: each slot spec of a definition's multi-value `(values T0 T1 ...)` return
 * and an inline spec's predicates read through any nullable `(? ...)` wrapper, an inline record's, record alias's,
 * container's or container alias's element specs (`xa-ref-hy-push-spec`), under `env` plus `result`, which the
 * synthesized `ensures` binds (`lam` nil), or under `env` alone for a lambda, whose guard binds `__xa_lrr`; and both
 * halves of a two-element `(T pred)` return: `pred` under `env` plus `result` and the spec of `T`, which
 * `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` conjoin. A lambda's `-> (? (i64 q pred))` return was read as a `(T pred)`
 * return, walking its spec as code without its binder, and a one-field `(record (:k T))` was too; a `(map K V)`,
 * `(? (vec E))` or `(vec E N)` return, a `values` slot and the `T` of `-> ((i64 q ...) (> result 0))` were never walked,
 * so a refined `let` nested there called a parameter `even-p` in every build.
 */
export function xaRefHyPushRet(rawret: unknown, env: unknown, tn: unknown, lam: unknown, stk: unknown): unknown {
  const uw = xaRefUnwrapOpt(rawret, 0n);
  const renv = (al_truthy(lam) ? env : xaRefHyEnvPut("result", env));
  if (((lam === null) && al_truthy(xaRefValuesRetP(rawret)))) {
    return xaRefHyPushLeaves(tail(rawret), renv, tn, stk);
  } else if ((al_equal(xaRefSpecKind(head(uw), tn, tail(env)), 2n) ||
    al_truthy(xaRecTypeP(head(uw))) ||
    (!(xaRefRecalName(head(uw), env, tn) === null)) ||
    (!(xaRefCtralName(head(uw), env, tn) === null)) ||
    (!(xaRefCtrElems(head(uw), tn) === null)))) {
    return xaRefHyPushSpec(head(uw), renv, tn, stk);
  } else if ((al_equal(tail(uw), 0n) &&
    pairp(rawret) &&
    al_truthy(xaAsmProperListP(rawret)) &&
    al_equal(xaListLen(rawret), 2n))) {
    return cons(
      cons(nth(1n, rawret), xaRefHyEnvPut("result", env)),
      xaRefHyPushSpec(head(rawret), renv, tn, stk)
    );
  } else {
    return stk;
  }
}

/**
 * Pushes the predicates of an inline refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper
 * as the desugaring reads it, under `env` plus its binder `b`, the `let` the desugaring wraps them in, and those of
 * every field spec of an inline record under `env` (`xa-ref-rec-leaves`), where its record check runs, of the record
 * a record alias names or the container a container alias names (`xa-ref-hy-push-recal`), or of every element and key
 * spec of a container (`xa-ref-ctr-elems`); any other type annotation holds no code and pushes nothing. Stopping at
 * `(? ...)` left a lambda parameter `(a (? (i64 q pred)))`'s predicate, and every refined lambda inside it, out of the
 * check; stopping at a record left a nested `(let (((a Even) p)) ...)` in a typed `let` binder's `(record (:port (i64 p
 * ...)))` free to call a local `even-p`, and stopping at a container alias did the same for its element specs.
 */
export function xaRefHyPushSpec(texpr: unknown, env: unknown, tn: unknown, stk: unknown): unknown {
  const u = head(xaRefUnwrapOpt(texpr, 0n));
  if (al_equal(xaRefSpecKind(u, tn, tail(env)), 2n)) {
    return xaAirLCwTselfSeqAll(tail(tail(u)), xaRefHyEnvPut(xaRefLow(nth(1n, u)), env), stk);
  } else if (al_truthy(xaRecTypeP(u))) {
    return xaRefHyPushLeaves(xaRefRecLeaves([u], null), env, tn, stk);
  } else if (((!(xaRefRecalName(u, env, tn) === null)) || (!(xaRefCtralName(u, env, tn) === null)))) {
    return xaRefHyPushRecal([u], null, env, tn, stk, 0n);
  } else if ((!(xaRefCtrElems(u, tn) === null))) {
    return xaRefHyPushLeaves(xaRefCtrElems(u, tn), env, tn, stk);
  } else {
    return stk;
  }
}

/**
 * Lowercased name of the record alias `u` names, plain `Cfg` or applied `(Cfg i64)`, in the record alias table the
 * desugaring passes along in `tn` (`xa-rec-refine-target`), or nil; a type parameter of the scope names no alias.
 */
export function xaRefRecalName(u: unknown, env: unknown, tn: unknown): unknown {
  const ratab = xaSbGetVal(" ?recalias", tn);
  const h = ((symbolp(u) && (!(u === null))) ? u : ((pairp(u) &&
    al_truthy(xaAsmProperListP(u)) &&
    symbolp(head(u)) &&
    (!(head(u) === null)) &&
    (xaRecTypeP(u) === null)) ? head(u) : null));
  if (((h === null) ||
    (ratab === null) ||
    (!(xaSbHasP(xaRefLow(h), tail(env)) === null)) ||
    (xaRecRefineTarget(u, ratab) === null))) {
    return null;
  } else {
    return xaRefLow(h);
  }
}

/**
 * Lowercased name of the container alias `u` names (`(type Vs (vec ...))`, chained or nullable, a key of the container
 * alias table the desugaring passes along in `tn`), or nil; a type parameter of the scope names no alias.
 */
export function xaRefCtralName(u: unknown, env: unknown, tn: unknown): unknown {
  const ctab = xaSbGetVal(" ?ctralias", tn);
  if (((ctab === null) ||
    (symbolp(u) === null) ||
    (u === null) ||
    (!(xaSbHasP(xaRefLow(u), tail(env)) === null)) ||
    (xaSbGetVal(xaRefLow(u), ctab) === null))) {
    return null;
  } else {
    return xaRefLow(u);
  }
}

/**
 * Pushes the spec code of the record a record alias names or the container a container alias names, as
 * `xa-ref-hy-push-spec` pushes an inline record's or container's: a binder typed with the alias has those specs checked
 * at its own site, so each refined `let`, `bind` or `lambda` in them takes the hygiene and type-parameter checks there
 * (`(let (((a Even) p)) ...)` in an alias's field spec called a parameter `even-p` of the definition whose binder the
 * alias typed, in alien-eval). Nested inline records and container key and element types are read in turn
 * (`xa-ref-type-kids`), so a spec inside `(:v (vec (i64 p ...)))` is walked too, and a record or container alias found
 * there is expanded, each once (`seen`, at most 512 steps).
 */
export function xaRefHyPushRecal(todo: unknown, seen: unknown, env: unknown, tn: unknown, stk: unknown, n: unknown): unknown {
  if (((todo === null) || (n > 512n))) {
    return stk;
  } else {
    const u = head(xaRefUnwrapOpt(head(todo), 0n));
    const nm = xaRefRecalName(u, env, tn);
    const cn = ((nm === null) ? xaRefCtralName(u, env, tn) : null);
    const al = ((nm === null) ? cn : nm);
    if (((!(nm === null)) && (xaSbHasP(nm, seen) === null))) {
      return xaRefHyPushRecal(xaAppendFast(xaRefRecLeaves([xaRecRefineTarget(u, xaSbGetVal(" ?recalias", tn))], null), tail(todo)), xaAvlPut(nm, true, seen), env, tn, stk, (n + 1n));
    } else if (((!(cn === null)) && (xaSbHasP(cn, seen) === null))) {
      return xaRefHyPushRecal(cons(xaSbGetVal(cn, xaSbGetVal(" ?ctralias", tn)), tail(todo)), xaAvlPut(cn, true, seen), env, tn, stk, (n + 1n));
    } else if ((!(al === null))) {
      return xaRefHyPushRecal(tail(todo), seen, env, tn, stk, (n + 1n));
    } else if (al_equal(xaRefSpecKind(u, tn, tail(env)), 2n)) {
      return xaRefHyPushRecal(tail(todo), seen, env, tn, xaAirLCwTselfSeqAll(tail(tail(u)), xaRefHyEnvPut(xaRefLow(nth(1n, u)), env), stk), (n + 1n));
    } else {
      return xaRefHyPushRecal(xaAppendFast(xaRefTypeKids(u, tn), tail(todo)), seen, env, tn, stk, (n + 1n));
    }
  }
}

/** `xa-ref-hy-push-spec` over the field types of a record (`xa-ref-rec-leaves`), none of them a record. */
export function xaRefHyPushLeaves(ts: unknown, env: unknown, tn: unknown, stk: unknown): unknown {
  if ((ts === null)) {
    return stk;
  } else {
    return xaRefHyPushLeaves(tail(ts), env, tn, xaRefHyPushSpec(head(ts), env, tn, stk));
  }
}

/**
 * Pushes the inline refinements of a parameter or field spec list under `env`: each type annotation's spec
 * predicates (`xa-ref-hy-push-spec`) and each `(x T pred)` predicate slot.
 */
export function xaRefHyPushSpecs(ps: unknown, env: unknown, tn: unknown, stk: unknown): unknown {
  if ((pairp(ps) === null)) {
    return stk;
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))))) {
    return xaRefHyPushSpecs(tail(ps), env, tn, xaAirLCwTselfSeqAll(tail(tail(head(ps))), env, xaRefHyPushSpec(nth(1n, head(ps)), env, tn, stk)));
  } else {
    return xaRefHyPushSpecs(tail(ps), env, tn, stk);
  }
}

/**
 * Pushes a `struct` or ADT variant's field specs under the scope its generated helpers check them in: every field
 * name (the constructor's parameters) and `result` (the accessor's `ensures`), on top of `env`.
 */
export function xaRefHyPushFields(fs: unknown, env: unknown, tn: unknown, stk: unknown): unknown {
  return xaRefHyPushSpecs(fs, xaRefHyEnvPut("result", xaRefHyEnvAdd(fs, env)), tn, stk);
}

/** Pushes the field specs of every `data` variant, each variant under its own field names (`xa-ref-hy-push-fields`). */
export function xaRefHyPushVars(vs: unknown, env: unknown, tn: unknown, stk: unknown): unknown {
  if ((pairp(vs) === null)) {
    return stk;
  } else if (pairp(head(vs))) {
    return xaRefHyPushVars(tail(vs), env, tn, xaRefHyPushFields(tail(head(vs)), env, tn, stk));
  } else {
    return xaRefHyPushVars(tail(vs), env, tn, stk);
  }
}

/** The list after the first `k` elements of `x`, or nil when `x` is shorter or dotted before that point. */
export function xaRefTail(k: unknown, x: unknown): unknown {
  if (al_equal(k, 0n)) {
    return x;
  } else if (pairp(x)) {
    return xaRefTail((k - 1n), tail(x));
  } else {
    return null;
  }
}

/** Pushes the initializers of a `let` / `par-let` binding list under the outer scope. */
export function xaRefHyPushInits(bs: unknown, env: unknown, stk: unknown): unknown {
  if ((pairp(bs) === null)) {
    return stk;
  } else if (pairp(head(bs))) {
    return xaRefHyPushInits(tail(bs), env, xaAirLCwTselfSeqAll(tail(head(bs)), env, stk));
  } else {
    return xaRefHyPushInits(tail(bs), env, stk);
  }
}

/** Pushes each `let*` initializer under the binders before it, then the body under all of them. */
export function xaRefHyPushSeq(bs: unknown, env: unknown, body: unknown, stk: unknown): unknown {
  if ((pairp(bs) === null)) {
    return xaAirLCwTselfSeqAll(body, env, stk);
  } else {
    return xaRefHyPushSeq(tail(bs), xaRefHyEnvAdd([head(bs)], env), body, (pairp(head(bs)) ? xaAirLCwTselfSeqAll(tail(head(bs)), env, stk) : stk));
  }
}

/** Pushes code inside pattern slots (`("D" expr)` defaults and `("T" texpr)` type specs) under outer hygiene scope `env`. */
export function xaRefHyPushPatSlots(slots: unknown, env: unknown, tn: unknown, stk: unknown): unknown {
  if ((slots === null)) {
    return stk;
  } else {
    const s = head(slots);
    return xaRefHyPushPatSlots(tail(slots), env, tn, (al_equal(head(s), "D") ? cons(cons(nth(1n, s), env), stk) : (al_equal(head(s), "T") ? xaRefHyPushSpec(nth(1n, s), env, tn, stk) : stk)));
  }
}

/** Pushes record default expressions and inline type-pattern specs of `pat` under outer hygiene scope `env`. */
export function xaRefHyPushPatCode(pat: unknown, env: unknown, tn: unknown, stk: unknown): unknown {
  if ((xaMpatPslotsP(pat) === null)) {
    return stk;
  } else {
    return xaRefHyPushPatSlots(xaMpatPslots(pat), env, tn, stk);
  }
}

/**
 * Pushes `match` / `recv-match` clauses: pattern default/spec code under `env`, guard and body under the variables
 * the pattern binds, and an `(:after ms)` timeout clause under the outer scope.
 */
export function xaRefHyPushCls(cls: unknown, env: unknown, tn: unknown, stk: unknown): unknown {
  if ((pairp(cls) === null)) {
    return stk;
  } else if ((pairp(head(cls)) === null)) {
    return xaRefHyPushCls(tail(cls), env, tn, stk);
  } else if (al_truthy(xaRefRecvAfterP(head(head(cls))))) {
    return xaRefHyPushCls(tail(cls), env, tn, xaAirLCwTselfSeqAll(head(cls), env, stk));
  } else {
    return xaRefHyPushCls(tail(cls), env, tn, xaRefHyPushPatCode(head(head(cls)), env, tn, xaAirLCwTselfSeqAll(
      tail(head(cls)),
      cons(xaRefClauseBinds(head(head(cls)), tn, head(env)), tail(env)),
      stk
    )));
  }
}

/** Peels outer nullable `(? ...)` wrappers off `rawt`, returning `(inner . depth)` tail-recursively. */
export function xaRefUnwrapOpt(rawt: unknown, depth: unknown): unknown {
  if ((pairp(rawt) &&
    al_truthy(xaAsmProperListP(rawt)) &&
    al_equal(xaListLen(rawt), 2n) &&
    symbolp(head(rawt)) &&
    al_equal(xaRefLow(head(rawt)), "?"))) {
    return xaRefUnwrapOpt(nth(1n, rawt), (depth + 1n));
  } else {
    return cons(rawt, depth);
  }
}

/** Re-applies `depth` nullable `(? ...)` type wrappers around `base` tail-recursively. */
export function xaRefRewrapOpt(base: unknown, depth: unknown): unknown {
  if ((depth <= 0n)) {
    return base;
  } else {
    return xaRefRewrapOpt([sym("?"), base], (depth - 1n));
  }
}

/**
 * Splits a non-nullable type annotation into `(base-type . predicate-for-target)`, handling a refined alias
 * name, an inline refinement spec, an inline spec stacked on a refined alias, and a container annotation or
 * container alias whose element types are refined (`xa-ref-ctr-type-pred`, `xa-ref-ctr-alias-pred`); nil when
 * unrefined. A name in the scope's generic type parameters `tpset` is that parameter, never a refined or container
 * alias of the same spelling.
 */
export function xaRefTypePredBase(rawt: unknown, to: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown): unknown {
  if ((!(xaRefRecalTgt(rawt, xaSbGetVal(" ?recalias", rtab), tpset) === null))) {
    return xaRecRefinePred(rawt, to, rtab, tnames, tpset, ctx, xaSbGetVal(" ?recalias", rtab));
  } else if ((symbolp(rawt) && (!(rawt === null)))) {
    const p = xaRefAliasPredTp(xaRefLow(rawt), to, rtab, tpset);
    if ((!(p === null))) {
      return cons(rawt, p);
    } else if ((!(xaSbHasP(xaRefLow(rawt), tpset) === null))) {
      return null;
    } else {
      return xaRefCtrAliasPred(rawt, to, rtab, tnames, tpset, ctx);
    }
  } else if ((!(xaRefCtrParts(rawt, tnames) === null))) {
    return xaRefCtrTypePred(rawt, to, rtab, tnames, tpset, ctx);
  } else {
    const kind = xaRefSpecKind(rawt, tnames, tpset);
    const _chk = xaRefChkSpec(kind, rawt, ctx);
    if ((!(al_equal(kind, 2n)))) {
      return null;
    } else {
      const base = head(rawt);
      const inner = xaRefBindPred(xaVecnConjList(tail(tail(rawt))), nth(1n, rawt), to);
      const outer = (symbolp(base) ? xaRefAliasPredTp(xaRefLow(base), to, rtab, tpset) : null);
      return cons(base, xaRefConj(outer, inner));
    }
  }
}

/**
 * Splits a type annotation into `(base-type . predicate-for-target)`, including nullable `(? T)` wrappers
 * whose predicate is guarded by `(if (null to) t <pred>)`; nil when unrefined.
 */
export function xaRefTypePred(rawt: unknown, to: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown): unknown {
  const uw = xaRefUnwrapOpt(rawt, 0n);
  const r = xaRefTypePredBase(head(uw), to, rtab, tnames, tpset, ctx);
  if ((r === null)) {
    return null;
  } else if ((tail(uw) > 0n)) {
    return cons(xaRefRewrapOpt(head(r), tail(uw)), [sym("if"), [sym("null"), to], true, tail(r)]);
  } else {
    return r;
  }
}

/**
 * Rewrites one `(x T)` / `(x T pred)` binder spec so a refined type contributes its predicate to the inline
 * refinement slot; every other shape is kept verbatim for the existing parameter validation.
 */
export function xaRefRwBinder(p: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown): unknown {
  if (((pairp(p) === null) ||
    (xaAsmProperListP(p) === null) ||
    (symbolp(head(p)) === null) ||
    (pairp(tail(p)) === null) ||
    (xaListLen(p) > 3n) ||
    al_truthy(xaNtNtuP(nth(1n, p))) ||
    al_truthy(xaNtNtbP(nth(1n, p))))) {
    return p;
  } else {
    const nm = head(p);
    const old = (pairp(tail(tail(p))) ? nth(2n, p) : null);
    const ntb = xaNtMarkerP(nth(1n, p));
    const r = xaRefTypePred((al_truthy(ntb) ? nth(1n, nth(1n, p)) : nth(1n, p)), nm, rtab, tnames, tpset, ctx);
    if ((r === null)) {
      return p;
    } else if (al_truthy(ntb)) {
      return [nm, [sym("__xa_ntbase"), head(r)], xaRefConj(tail(r), old)];
    } else {
      return [nm, head(r), xaRefConj(tail(r), old)];
    }
  }
}

/** Rewrites every parameter or field spec of a list, keeping an improper tail or `&rest` marker verbatim. */
export function xaRefRwBinders(ps: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if ((pairp(ps) === null)) {
    return xaRevPrepend(acc, ps);
  } else {
    return xaRefRwBinders(tail(ps), rtab, tnames, tpset, ctx, cons(xaRefRwBinder(head(ps), rtab, tnames, tpset, ctx), acc));
  }
}

/**
 * Rewrites a `->` return annotation so a refined return type (including nullable `(? Port)` and a container alias)
 * becomes the `(T pred)` refinement the contract lowering already turns into an `ensures` over `result`; a generic
 * type parameter of `tpset` stays as written. A two-element `(T p0)` over a refined `T` conjoins `T`'s predicate only
 * when `p0` can be a predicate (`xa-ref-ret-pred-form-p`).
 */
export function xaRefRwRet(rawret: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown): unknown {
  if ((al_truthy(xaNtNtuP(rawret)) || al_truthy(xaNtNtbP(rawret)))) {
    return rawret;
  } else if ((symbolp(rawret) && (!(rawret === null)))) {
    const p = al_or(
      xaRefAliasPredTp(xaRefLow(rawret), sym("result"), rtab, tpset),
      () => al_or(
        tail(xaRecRefinePred(rawret, sym("result"), rtab, tnames, tpset, ctx, xaSbGetVal(" ?recalias", rtab))),
        () => (
          (!(xaSbHasP(xaRefLow(rawret), tpset) === null))
            ? null
            : tail(xaRefCtrAliasPred(rawret, sym("result"), rtab, tnames, tpset, ctx))
        )
      )
    );
    if ((p === null)) {
      return rawret;
    } else {
      return [rawret, p];
    }
  } else if ((pairp(rawret) &&
    al_truthy(xaAsmProperListP(rawret)) &&
    al_equal(xaListLen(rawret), 2n) &&
    al_truthy(xaRefRetPredFormP(nth(1n, rawret), tnames, tpset)))) {
    const r = xaRefTypePred(head(rawret), sym("result"), rtab, tnames, tpset, ctx);
    if ((r === null)) {
      return xaRefRwRetSpec(rawret, rtab, tnames, tpset, ctx);
    } else {
      return [head(r), xaRefConj(tail(r), nth(1n, rawret))];
    }
  } else {
    return xaRefRwRetSpec(rawret, rtab, tnames, tpset, ctx);
  }
}

/**
 * True when the second element `p0` of a two-element `(T p0)` return can be its predicate: a call form, or the bare
 * symbol `result` unless a 0-arity type or a type parameter of that name hides it, exactly what alien-eval's
 * `xae-split-ret-refinement-tp` accepts (a parameterized `(Result a e)`, as `lib/result.aln` declares, stands as no
 * type argument, so it hides nothing). Any other atom, and a quoted datum `'foo` (a singleton type, never a
 * predicate), leaves `(Port i64)`, `(Port "hello")`, `(Port x)` or `(Port 'foo)` the type application it spells,
 * which the type checks reject; conjoined, `(and pred i64)` passed as a predicate, so the ill-formed type compiled
 * and ran at every tier while alien-eval, alien-verify and alien-lean refused it.
 */
export function xaRefRetPredFormP(p0: unknown, tnames: unknown, tpset: unknown): unknown {
  return (
    (pairp(p0) && al_bool((xaSymTypeQuoteP(p0) === null))) ||
    (
      symbolp(p0) &&
      (
        al_bool((!(p0 === null))) &&
        (
          al_equal(xaRefLow(p0), "result") &&
          (
            al_bool((xaSbHasP("result", tpset) === null)) &&
            al_bool((!(al_equal(xaSbGetVal("result", tnames), 0n))))
          )
        )
      )
    )
  );
}

/** Return-position half of `xa-ref-type-pred`: rewrites an inline refinement spec in a `->` annotation. */
export function xaRefRwRetSpec(rawret: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown): unknown {
  const r = xaRefTypePred(rawret, sym("result"), rtab, tnames, tpset, ctx);
  if ((r === null)) {
    return rawret;
  } else {
    return [head(r), tail(r)];
  }
}

/**
 * Rewrites each slot of a `-> (values T0 T1 ...)` return type into `(base-values . ensures-forms)`, binding
 * slot `idx` to `result` / `__xa_cr<idx>` to match `xa-contract-result-names`.
 */
export function xaRefRwValuesSlots(slots: unknown, idx: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown, bacc: unknown, eacc: unknown): unknown {
  if ((pairp(slots) === null)) {
    return cons(cons(sym("values"), reverse(bacc)), reverse(eacc));
  } else {
    const rsym = (al_equal(idx, 0n) ? sym("result") : stringToSymbol(("__xa_cr" + al_str(idx))));
    const r = xaRefTypePred(head(slots), rsym, rtab, tnames, tpset, ctx);
    if ((r === null)) {
      return xaRefRwValuesSlots(tail(slots), (idx + 1n), rtab, tnames, tpset, ctx, cons(head(slots), bacc), eacc);
    } else {
      return xaRefRwValuesSlots(tail(slots), (idx + 1n), rtab, tnames, tpset, ctx, cons(head(r), bacc), cons([sym("ensures"), tail(r)], eacc));
    }
  }
}

/** True when `rawret` is a multi-value `(values T0 ...)` return annotation. */
export function xaRefValuesRetP(rawret: unknown): unknown {
  return (
    pairp(rawret)
      ? (
        al_truthy(xaAsmProperListP(rawret))
          ? (
            al_bool((xaListLen(rawret) >= 2n)) &&
            (symbolp(head(rawret)) && al_equal(xaRefLow(head(rawret)), "values"))
          )
          : null
      )
      : null
  );
}

/**
 * Rewrites one `def` / `def-` / `defun` / `defun-local`: parameter refinements and the return refinement
 * (including `(? Port)` and multi-value `(values Port ...)` slots), leaving capabilities intact, and wraps the body's
 * writes into refined containers with their element checks (`xa-ref-wr-body`). Its generic type parameters are never
 * aliases.
 */
export function xaRefRwDef(f: unknown, rtab: unknown, tnames: unknown): unknown {
  const hdr = nth(1n, f);
  const tps = (pairp(hdr) ? nth(2n, xaParseFnHdr(hdr, "Function error")) : null);
  const tpset = xaStrListToAvl(tps, null);
  const ctx = (xaRefLow(head(f)) + (" " + al_str(xaDefHdrName(hdr))));
  const sig = xaSplitDefunSig(tail(tail(tail(f))));
  const _hy = xaRefHyChkDef(nth(2n, f), sig, rtab, tnames, tpset, ctx);
  const nps = xaRefRwBinders(nth(2n, f), rtab, tnames, tpset, ctx, null);
  const hasret = nth(0n, sig);
  const rawret = (al_truthy(hasret) ? nth(1n, sig) : null);
  const isvals = (al_truthy(hasret) ? xaRefValuesRetP(rawret) : null);
  const vr = (
    al_truthy(isvals)
      ? xaRefRwValuesSlots(tail(rawret), 0n, rtab, tnames, tpset, ctx, null, null)
      : null
  );
  const nret = (al_truthy(isvals) ? head(vr) : (al_truthy(hasret) ? xaRefRwRet(rawret, rtab, tnames, tpset, ctx) : null));
  const wbody = xaRefWrBody(nth(4n, sig), nth(2n, f), rtab, tnames, tpset, ctx);
  const body = ((al_truthy(isvals) && (!(tail(vr) === null))) ? xaAppendFast(tail(vr), wbody) : wbody);
  const withcap = (al_truthy(nth(2n, sig)) ? cons(nth(3n, sig), body) : body);
  const nrest = (al_truthy(hasret) ? cons(sym("->"), cons(nret, withcap)) : withcap);
  return cons(head(f), cons(hdr, cons(nps, nrest)));
}

/**
 * Auto-promotes bare-symbol field specs naming a 0-arity declared type, in-scope value type parameter, or
 * nullary builtin value type before refinement hygiene and binder rewriting, preserving improper tails verbatim.
 */
export function xaRefPromoteFields(fs: unknown, tnames: unknown, tpset: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else if ((!pairp(fs))) {
    return xaRevPrepend(acc, fs);
  } else {
    const sp = head(fs);
    const bare = (symbolp(sp) && (al_bool((!(sp === null))) && al_bool((!(al_eq(sp, true))))));
    if ((bare === null)) {
      return xaRefPromoteFields(tail(fs), tnames, tpset, cons(sp, acc));
    } else {
      const fnm = xaRefLow(sp);
      const ar = xaSbGetVal(fnm, tnames);
      const prom = (numberp(ar) ? al_equal(ar, 0n) : (((!(xaSbHasP(fnm, tpset) === null)) && (al_len(fnm) > 0n) && (!(al_equal(al_at(fnm, 0n), 33n)))) ? true : xaMacPromotableBuiltinP(fnm)));
      return xaRefPromoteFields(tail(fs), tnames, tpset, cons((al_truthy(prom) ? [stringToSymbol(fnm), sp] : sp), acc));
    }
  }
}

/**
 * Rewrites a `struct` / `defstruct` declaration's field specs, giving every refined field the third-element
 * predicate the generated constructor, updater and accessor read. The old grouped field list
 * `(defstruct Rec ((len i64) (name Str)))` is spliced into one spec per field first, as module expansion does, so
 * its refined fields are neither skipped nor left unchecked for hygiene.
 */
export function xaRefRwStruct(f: unknown, rtab: unknown, tnames: unknown): unknown {
  const hdr = nth(1n, f);
  const tpset = xaRefHdrTpset(hdr);
  const ctx = ("struct " + nth(0n, xaParseTypeHdr(hdr, "Struct error")));
  const fs0 = (al_truthy(xaRefStructGroupedP(f, tnames, tpset)) ? nth(2n, f) : tail(tail(f)));
  const fs = xaRefPromoteFields(fs0, tnames, tpset, null);
  const _hy = xaRefHyChkFields(fs, rtab, tnames, tpset, ctx);
  return cons(head(f), cons(hdr, xaRefRwBinders(fs, rtab, tnames, tpset, ctx, null)));
}

/**
 * True for the grouped field-list syntax, decided exactly as `xa-mac-struct-fields-in-with` unwraps it, with the
 * unit's declared type names standing in for the struct table: one field element that is not itself a field spec.
 */
export function xaRefStructGroupedP(f: unknown, tnames: unknown, tpset: unknown): unknown {
  const r2 = tail(tail(f));
  return (
    pairp(r2)
      ? (
        (tail(r2) === null)
          ? (
            pairp(head(r2))
              ? (() => {
                const f0 = head(r2);
                return al_bool(((
                  symbolp(head(f0))
                    ? (
                      pairp(tail(f0))
                        ? (
                          al_truthy(xaRefFieldTailOkP(tail(tail(f0))))
                            ? xaRefFieldTexprP(nth(1n, f0), tnames, tpset)
                            : null
                        )
                        : null
                    )
                    : null
                ) === null));
              })()
              : null
          )
          : null
      )
      : null
  );
}

/**
 * `xa-mac-field-texpr-p-in` over the unit's declared type names: a type expression, a symbol-headed list, a
 * qualified name or a declared type name.
 */
export function xaRefFieldTexprP(texpr: unknown, tnames: unknown, tpset: unknown): unknown {
  if (al_truthy(xaIsTypeExprLoop([cons(texpr, null)], null, null, tpset, null, true))) {
    return true;
  } else if ((pairp(texpr) && al_truthy(xaAsmProperListP(texpr)) && symbolp(head(texpr)))) {
    return true;
  } else if (symbolp(texpr)) {
    const nm = xaRefLow(texpr);
    return (al_bool((stringFind(nm, "/", 0n) >= 0n)) || al_bool((!(xaSbHasP(nm, tnames) === null))));
  } else {
    return null;
  }
}

/** Rewrites one ADT variant's field specs; a bare variant symbol and an improper variant tail pass through. */
export function xaRefRwVariant(v: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown): unknown {
  if ((pairp(v) === null)) {
    return v;
  } else {
    const fs = xaRefPromoteFields(tail(v), tnames, tpset, null);
    const _hy = xaRefHyChkFields(fs, rtab, tnames, tpset, ctx);
    return cons(head(v), xaRefRwBinders(fs, rtab, tnames, tpset, ctx, null));
  }
}

/** Rewrites every variant of a `data` declaration. */
export function xaRefRwVars(vs: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return reverse(acc);
  } else if ((pairp(vs) === null)) {
    return xaRevPrepend(acc, vs);
  } else {
    return xaRefRwVars(tail(vs), rtab, tnames, tpset, ctx, cons(xaRefRwVariant(head(vs), rtab, tnames, tpset, ctx), acc));
  }
}

/** Rewrites a `data` declaration's variant field specs so ADT constructors inherit their field invariants. */
export function xaRefRwData(f: unknown, rtab: unknown, tnames: unknown): unknown {
  const hdr = nth(1n, f);
  const tpset = xaRefHdrTpset(hdr);
  const ctx = ("data " + nth(0n, xaParseTypeHdr(hdr, "Data error")));
  return cons(head(f), cons(hdr, xaRefRwVars(tail(tail(f)), rtab, tnames, tpset, ctx, null)));
}

/**
 * Replaces a refined `(type Name (Base b pred ...))` declaration with the plain `(type Name Base)` alias the
 * existing expander validates and expands; the predicate lives on in the refinement table. A record-valued alias
 * keeps its record with inline field refinements stripped (`xa-rec-strip-ref`); the record alias table holds them.
 */
export function xaRefRwTypeForm(f: unknown, tnames: unknown): unknown {
  if (((xaAsmProperListP(f) === null) || (!(al_equal(xaListLen(f), 3n))))) {
    return f;
  } else {
    const hdr = nth(1n, f);
    const tgt = nth(2n, f);
    const tpset = xaRefHdrTpset(hdr);
    const kind = xaRefSpecKind(tgt, tnames, tpset);
    if (al_equal(kind, 2n)) {
      return [head(f), hdr, head(tgt)];
    } else if ((al_truthy(xaRecTypeP(tgt)) || (!(xaRefCtrParts(tgt, tnames) === null)))) {
      return [head(f), hdr, xaRecStripRef(tgt, tnames, tpset)];
    } else {
      return f;
    }
  }
}

/**
 * Builds the always-on parameter check a refined `lambda` binder lowers to. A lambda already validates its
 * declared parameter types at run time, so its refinement is checked the same way rather than being skipped.
 */
export function xaRefLamGuard(nm: unknown, pred: unknown): unknown {
  return [
    sym("if"),
    pred,
    null,
    [sym("__xa_b_error"), ("Type error: lambda parameter " + (al_str(nm) + " failed refinement check"))]
  ];
}

/**
 * Collects the guard statements of a refined lambda parameter list and the de-refined parameter list itself,
 * returning `(params . guards)`. `tps` are the generic type parameters enclosing the lambda. The reserved element
 * binder of a generated element-check lambda is kept as is: its predicate is the lambda's whole body already.
 */
export function xaRefLamParams(ps: unknown, rtab: unknown, tnames: unknown, tps: unknown, pacc: unknown, gacc: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(pacc), reverse(gacc));
  } else if ((pairp(ps) === null)) {
    return cons(xaRevPrepend(pacc, ps), reverse(gacc));
  } else if ((pairp(head(ps)) && al_eq(head(head(ps)), xaRefElVar()))) {
    return xaRefLamParams(tail(ps), rtab, tnames, tps, cons(head(ps), pacc), gacc);
  } else {
    const p = head(ps);
    const np = xaRefRwBinder(p, rtab, tnames, tps, "lambda");
    if (((pairp(np) === null) || (pairp(tail(np)) === null) || (pairp(tail(tail(np))) === null))) {
      return xaRefLamParams(tail(ps), rtab, tnames, tps, cons(p, pacc), gacc);
    } else {
      return xaRefLamParams(tail(ps), rtab, tnames, tps, cons([head(np), nth(1n, np)], pacc), cons(xaRefLamGuard(head(np), nth(2n, np)), gacc));
    }
  }
}

/**
 * True for a plausible `lambda` parameter list: every entry is a bare symbol or a `(name T [pred])` spec. It
 * keeps a `case` clause keyed on the bare symbol `lambda` from being rewritten as a lambda form.
 */
export function xaRefLamPlistP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) === null)) {
    return null;
  } else if ((symbolp(head(ps)) && (!(head(ps) === null)))) {
    return xaRefLamPlistP(tail(ps));
  } else if ((pairp(head(ps)) &&
    al_truthy(xaAsmProperListP(head(ps))) &&
    symbolp(head(head(ps))) &&
    (!(head(head(ps)) === null)) &&
    pairp(tail(head(ps))) &&
    (xaListLen(head(ps)) <= 3n))) {
    return xaRefLamPlistP(tail(ps));
  } else {
    return null;
  }
}

/**
 * True when `x` is a `lambda` form whose parameter list may carry a refined binder. A null parameter list
 * counts: `(lambda () -> Port 0)` carries no refined binder but still declares a refined RETURN, and
 * rejecting the form here left that return unenforced.
 */
export function xaRefLamFormP(x: unknown): unknown {
  return (
    pairp(x)
      ? (
        symbolp(head(x))
          ? (
            al_equal(xaRefLow(head(x)), "lambda")
              ? (
                pairp(tail(x))
                  ? ((nth(1n, x) === null) ? true : (pairp(nth(1n, x)) ? xaRefLamPlistP(nth(1n, x)) : null))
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
 * Wraps a refined `lambda` return in its always-on check, mirroring how a lambda already validates its
 * declared return type at run time.
 */
export function xaRefLamRetGuard(body: unknown, pred: unknown): unknown {
  return [
    sym("let"),
    [[sym("__xa_lrr"), xaMacMkProgn(body)]],
    [
      sym("if"),
      pred,
      sym("__xa_lrr"),
      [sym("__xa_b_error"), "Type error: lambda return failed refinement check"]
    ]
  ];
}

/**
 * Base type and predicate of a `lambda` return annotation. Besides the inline spec `xa-ref-type-pred`
 * reads, it accepts the two-element `(T pred)` form a `def` return already accepts (`T` a refined alias, a
 * container alias or a refined container), so `-> (Port (>= result 80))` enforces the alias range and the inline
 * bound together instead of dropping both. The inline predicate names its value `result`, exactly as on a `def`, and
 * must be predicate-shaped (`xa-ref-ret-pred-form-p`): `-> (Port "hello")` stays the ill-formed type it spells.
 */
export function xaRefLamRetPred(rawret: unknown, rtab: unknown, tnames: unknown, tps: unknown): unknown {
  const r = xaRefTypePred(rawret, sym("__xa_lrr"), rtab, tnames, tps, "lambda");
  if ((!(r === null))) {
    return r;
  } else if (((
    pairp(rawret)
      ? (
        al_truthy(xaAsmProperListP(rawret))
          ? (
            al_equal(xaListLen(rawret), 2n)
              ? ((!(head(rawret) === null)) ? xaRefRetPredFormP(nth(1n, rawret), tnames, tps) : null)
              : null
          )
          : null
      )
      : null
  ) === null)) {
    return null;
  } else {
    const r2 = xaRefTypePred(head(rawret), sym("__xa_lrr"), rtab, tnames, tps, "lambda");
    if ((r2 === null)) {
      return null;
    } else {
      return cons(head(r2), xaRefConj(tail(r2), xaRefBindPred(nth(1n, rawret), sym("result"), sym("__xa_lrr"))));
    }
  }
}

/**
 * Rewrites one `lambda`: strips refinements off its parameters and its return type and attaches their run-time
 * checks, leaving the capability annotation in place.
 */
export function xaRefRwLam(x: unknown, rtab: unknown, tnames: unknown, tps: unknown): unknown {
  const r = xaRefLamParams(nth(1n, x), rtab, tnames, tps, null, null);
  const gs = tail(r);
  const sig = xaSplitDefunSig(tail(tail(x)));
  const rr = (al_truthy(nth(0n, sig)) ? xaRefLamRetPred(nth(1n, sig), rtab, tnames, tps) : null);
  if (((gs === null) && (rr === null))) {
    return x;
  } else {
    const body0 = ((rr === null) ? nth(4n, sig) : [xaRefLamRetGuard(nth(4n, sig), tail(rr))]);
    const body = xaAppendFast(gs, body0);
    const withcap = (al_truthy(nth(2n, sig)) ? cons(nth(3n, sig), body) : body);
    const rett = ((rr === null) ? nth(1n, sig) : head(rr));
    const tail_2 = (al_truthy(nth(0n, sig)) ? cons(sym("->"), cons(rett, withcap)) : withcap);
    return cons(head(x), cons(head(r), tail_2));
  }
}

/**
 * Builds one contract-assertion marker for a refined `let`/`let*`/`bind` binder, lowered to an `if`/`__xa_contract_fail`
 * check under `--check-contracts` and erased to `nil` otherwise.
 */
export function xaRefMkAssert(pred: unknown, who: unknown, nm: unknown): unknown {
  return [
    sym("__xa_contract_assert"),
    pred,
    ("Contract violation: " + (who + (" binder " + (al_str(nm) + " failed refinement check"))))
  ];
}

/**
 * Rewrites one parallel `let`/`par-let` binding list, checking each refined binding inside its own initializer
 * expression `(let (((nm Base) init)) (__xa_contract_assert ...) nm)` so parallel sibling bindings cannot
 * capture top-level function calls in the refinement predicate. Returns `(rewritten-bnds . changed-p)`.
 */
export function xaRefRwLetBnds(bnds: unknown, who: unknown, rtab: unknown, tnames: unknown, tps: unknown, bacc: unknown, chg: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return cons(reverse(bacc), chg);
  } else {
    const b = head(bnds);
    if ((pairp(b) &&
      al_truthy(xaAsmProperListP(b)) &&
      al_equal(xaListLen(b), 2n) &&
      pairp(head(b)) &&
      al_truthy(xaAsmProperListP(head(b))) &&
      al_equal(xaListLen(head(b)), 2n) &&
      symbolp(head(head(b))) &&
      (!(head(head(b)) === null)))) {
      const nm = head(head(b));
      const r = xaRefTypePred(nth(1n, head(b)), nm, rtab, tnames, tps, who);
      if ((r === null)) {
        return xaRefRwLetBnds(tail(bnds), who, rtab, tnames, tps, cons(b, bacc), chg);
      } else {
        const wrapped = [sym("let"), [[[nm, head(r)], nth(1n, b)]], xaRefMkAssert(tail(r), who, nm), nm];
        return xaRefRwLetBnds(tail(bnds), who, rtab, tnames, tps, cons([[nm, head(r)], wrapped], bacc), true);
      }
    } else {
      return xaRefRwLetBnds(tail(bnds), who, rtab, tnames, tps, cons(b, bacc), chg);
    }
  }
}

/**
 * Wraps sequential `let*` bindings from right to left so each refined binder's assertion runs immediately after
 * its own binding, before any subsequent initializer can read it.
 */
export function xaRefFoldLetstar(rbnds: unknown, body: unknown, rtab: unknown, tnames: unknown, tps: unknown): unknown {
  if ((rbnds === null)) {
    return body;
  } else {
    const b = head(rbnds);
    const g = (
      (pairp(b) &&
        al_truthy(xaAsmProperListP(b)) &&
        al_equal(xaListLen(b), 2n) &&
        pairp(head(b)) &&
        al_truthy(xaAsmProperListP(head(b))) &&
        al_equal(xaListLen(head(b)), 2n) &&
        symbolp(head(head(b))) &&
        (!(head(head(b)) === null)))
        ? (() => {
          const nm = head(head(b));
          const r = xaRefTypePred(nth(1n, head(b)), nm, rtab, tnames, tps, "let*");
          if ((r === null)) {
            return null;
          } else {
            return cons([[nm, head(r)], nth(1n, b)], xaRefMkAssert(tail(r), "let*", nm));
          }
        })()
        : null
    );
    const nb = ((g === null) ? b : head(g));
    const nbody = (
      (g === null)
        ? [cons(sym("let"), cons([nb], body))]
        : [cons(sym("let"), cons([nb], cons(tail(g), body)))]
    );
    return xaRefFoldLetstar(tail(rbnds), nbody, rtab, tnames, tps);
  }
}

/** Rewrites a `let`, `let*`, or `par-let` form whose typed binders carry refinements, leaving unrefined forms verbatim. */
export function xaRefRwLetForm(node: unknown, hn: unknown, rtab: unknown, tnames: unknown, tps: unknown): unknown {
  if (((xaAsmProperListP(node) === null) ||
    (xaListLen(node) < 3n) ||
    (pairp(nth(1n, node)) === null) ||
    (xaAsmProperListP(nth(1n, node)) === null))) {
    return node;
  } else {
    const r = xaRefRwLetBnds(nth(1n, node), hn, rtab, tnames, tps, null, null);
    if ((tail(r) === null)) {
      return node;
    } else if (al_equal(hn, "let*")) {
      return head(xaRefFoldLetstar(reverse(nth(1n, node)), tail(tail(node)), rtab, tnames, tps));
    } else {
      return cons(head(node), cons(head(r), tail(tail(node))));
    }
  }
}

/** Rewrites a `bind`/`mv-let` binder list, returning `(rewritten-vars . guards)`. */
export function xaRefRwBindVars(vars: unknown, who: unknown, rtab: unknown, tnames: unknown, tps: unknown, vacc: unknown, gacc: unknown): unknown {
  if ((pairp(vars) === null)) {
    return cons(reverse(vacc), reverse(gacc));
  } else {
    const v = head(vars);
    if ((pairp(v) &&
      al_truthy(xaAsmProperListP(v)) &&
      al_equal(xaListLen(v), 2n) &&
      symbolp(head(v)) &&
      (!(head(v) === null)))) {
      const nm = head(v);
      const r = xaRefTypePred(nth(1n, v), nm, rtab, tnames, tps, who);
      if ((r === null)) {
        return xaRefRwBindVars(tail(vars), who, rtab, tnames, tps, cons(v, vacc), gacc);
      } else {
        return xaRefRwBindVars(tail(vars), who, rtab, tnames, tps, cons([nm, head(r)], vacc), cons(xaRefMkAssert(tail(r), who, nm), gacc));
      }
    } else {
      return xaRefRwBindVars(tail(vars), who, rtab, tnames, tps, cons(v, vacc), gacc);
    }
  }
}

/** Rewrites a `bind` or `mv-let` form whose typed binders carry refinements, leaving unrefined forms verbatim. */
export function xaRefRwBindForm(node: unknown, hn: unknown, rtab: unknown, tnames: unknown, tps: unknown): unknown {
  if (((xaAsmProperListP(node) === null) ||
    (xaListLen(node) < 4n) ||
    (pairp(nth(1n, node)) === null) ||
    (xaAsmProperListP(nth(1n, node)) === null))) {
    return node;
  } else {
    const r = xaRefRwBindVars(nth(1n, node), hn, rtab, tnames, tps, null, null);
    if ((tail(r) === null)) {
      return node;
    } else {
      return cons(head(node), cons(head(r), cons(nth(2n, node), xaAppendFast(tail(r), tail(tail(tail(node)))))));
    }
  }
}

/**
 * Rewrites refined `if-some`/`when-some` bindings, guarding each non-nil value immediately before binding so `nil`
 * still short-circuits to `else` and later initializers never see an unvalidated value.
 */
export function xaRefRwSomeBnds(bnds: unknown, who: unknown, rtab: unknown, tnames: unknown, tps: unknown, bacc: unknown, chg: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return cons(reverse(bacc), chg);
  } else {
    const b = head(bnds);
    if ((pairp(b) &&
      al_truthy(xaAsmProperListP(b)) &&
      al_equal(xaListLen(b), 2n) &&
      pairp(head(b)) &&
      al_truthy(xaAsmProperListP(head(b))) &&
      al_equal(xaListLen(head(b)), 2n) &&
      symbolp(head(head(b))) &&
      (!(head(head(b)) === null)))) {
      const nm = head(head(b));
      const r = xaRefTypePred(nth(1n, head(b)), nm, rtab, tnames, tps, who);
      if ((r === null)) {
        return xaRefRwSomeBnds(tail(bnds), who, rtab, tnames, tps, cons(b, bacc), chg);
      } else {
        const wrapped = [
          sym("let"),
          [[sym("__xa_sv"), nth(1n, b)]],
          [
            sym("if"),
            [sym("__xa_b_null"), sym("__xa_sv")],
            null,
            [sym("let"), [[[nm, head(r)], sym("__xa_sv")]], xaRefMkAssert(tail(r), who, nm), nm]
          ]
        ];
        return xaRefRwSomeBnds(tail(bnds), who, rtab, tnames, tps, cons([[nm, head(r)], wrapped], bacc), true);
      }
    } else {
      return xaRefRwSomeBnds(tail(bnds), who, rtab, tnames, tps, cons(b, bacc), chg);
    }
  }
}

/** Rewrites an `if-some` or `when-some` form whose multi-binding list carries refined typed binders, leaving others verbatim. */
export function xaRefRwSomeForm(node: unknown, hn: unknown, rtab: unknown, tnames: unknown, tps: unknown): unknown {
  if (((xaAsmProperListP(node) === null) ||
    (xaListLen(node) < 3n) ||
    (pairp(nth(1n, node)) === null) ||
    (xaAsmProperListP(nth(1n, node)) === null) ||
    (pairp(head(nth(1n, node))) === null))) {
    return node;
  } else {
    const r = xaRefRwSomeBnds(nth(1n, node), hn, rtab, tnames, tps, null, null);
    if ((tail(r) === null)) {
      return node;
    } else {
      return cons(head(node), cons(head(r), tail(tail(node))));
    }
  }
}

/**
 * Rewrites a rebuilt node when it is a `lambda` or a refined `let`/`let*`/`par-let`/`if-some`/`when-some`/`bind`/`mv-let`,
 * after its own children are done, so guards this pass synthesizes are never walked again. `tps` are the generic type
 * parameters in scope, which a binder's type names as the parameter, never as a refined alias.
 */
export function xaRefLamFix(node: unknown, rtab: unknown, tnames: unknown, tps: unknown): unknown {
  if (al_truthy(xaRefLamFormP(node))) {
    return xaRefRwLam(node, rtab, tnames, tps);
  } else if ((pairp(node) && symbolp(head(node)))) {
    const hn = xaRefLow(head(node));
    if (al_truthy(xaStrIn(hn, "let", "let*", "par-let"))) {
      return xaRefRwLetForm(node, hn, rtab, tnames, tps);
    } else if (al_truthy(xaStrIn(hn, "if-some", "when-some"))) {
      return xaRefRwSomeForm(node, hn, rtab, tnames, tps);
    } else if (al_truthy(xaStrIn(hn, "bind", "mv-let"))) {
      return xaRefRwBindForm(node, hn, rtab, tnames, tps);
    } else {
      return node;
    }
  } else {
    return node;
  }
}

/**
 * Explicit-stack post-order walk rewriting every `lambda` and refined `let` / `bind` reachable in an expression tree.
 * Quoted data and vector literals are skipped, and a `quasiquote` form is rebuilt by `xa-ref-qq-eval`, which reaches
 * code only through its holes: walking a template as code grafted the always-on guard onto a constant
 * `` `(lambda ((s Str)) -> i64 7) `` or `#((lambda ...))` and rejected a data literal shaped like a malformed spec. Only
 * an element node (`elem`) is ever read as a form, never a list tail: `(f lambda ((x Port)) x)` with a local `lambda`
 * had its tail rewritten as a lambda. `tps` are the generic type parameters in scope, opened by the declarations around
 * the tree (`xa-ref-lam-decl`), so `(lambda ((y E)) ...)` in `(def (id E) ...)` reads `E` as the parameter: reading it
 * as a refined alias `E` guarded a type variable with `even-p` in every build. No node of the tree opens any.
 */
export function xaRefLamEval(x: unknown, rtab: unknown, tnames: unknown, tps: unknown, elem: unknown, kstk: unknown): unknown {
  if ((pairp(x) === null)) {
    return xaRefLamCont(x, rtab, tnames, kstk);
  } else if ((al_truthy(elem) && al_equal(xaRefLow2(head(x)), "quote"))) {
    return xaRefLamCont(x, rtab, tnames, kstk);
  } else if ((al_truthy(elem) && al_equal(xaRefLow2(head(x)), "__xa_vec_lit"))) {
    return xaRefLamCont(x, rtab, tnames, kstk);
  } else if ((al_truthy(elem) && al_truthy(xaRefQqFormP(x)))) {
    return xaRefQqEval(nth(1n, x), 0n, null, rtab, tnames, tps, cons([4n, head(x)], kstk));
  } else {
    return xaRefLamEval(head(x), rtab, tnames, tps, true, cons([0n, tail(x), tps, elem], kstk));
  }
}

/**
 * Rewrites one form in declaration position, a top-level form or a member of a top-level `impl` / `trait` body: a
 * generic definition, `trait`, parameterized `impl` or generic `struct` / `data` opens its type parameters for
 * everything inside it (`xa-ref-scope-tps`), and the members of an `impl` / `trait` body are declarations in turn.
 */
export function xaRefLamDecl(f: unknown, rtab: unknown, tnames: unknown, tps: unknown): unknown {
  if ((pairp(f) === null)) {
    return f;
  } else {
    const ntps = xaRefScopeTps(f, tps);
    if (al_truthy(xaStrIn(xaRefLow2(head(f)), "impl", "trait"))) {
      return cons(head(f), xaRefLamDecls(tail(f), rtab, tnames, ntps, null));
    } else {
      return xaRefLamEval(f, rtab, tnames, ntps, true, null);
    }
  }
}

/** `xa-ref-lam-decl` over every member of an `impl` / `trait` body, an improper tail kept verbatim. */
export function xaRefLamDecls(ms: unknown, rtab: unknown, tnames: unknown, tps: unknown, acc: unknown): unknown {
  if (pairp(ms)) {
    return xaRefLamDecls(tail(ms), rtab, tnames, tps, cons(xaRefLamDecl(head(ms), rtab, tnames, tps), acc));
  } else {
    return xaRevPrepend(acc, ms);
  }
}

/**
 * Template half of `xa-ref-lam-eval`: rebuilds a quasiquote template at nesting depth `qd` (0 directly under the
 * outermost backquote) with every `lambda` it holds as data left exactly as written, re-entering code only at a depth-0
 * `,` / `,@` hole. The depth follows `xa-qq-eval`: a nested backquote deepens the template and a hole at a positive
 * depth only shallows it. `vl` marks the rest of a vector literal's element list, whose elements are each a template
 * but whose tail is never itself a hole or a nested form.
 */
export function xaRefQqEval(x: unknown, qd: unknown, vl: unknown, rtab: unknown, tnames: unknown, tps: unknown, kstk: unknown): unknown {
  if ((pairp(x) === null)) {
    return xaRefLamCont(x, rtab, tnames, kstk);
  } else if (((vl === null) && al_truthy(xaRefQqHoleP(x)))) {
    if (al_equal(qd, 0n)) {
      return xaRefLamEval(nth(1n, x), rtab, tnames, tps, true, cons([4n, head(x)], kstk));
    } else {
      return xaRefQqEval(nth(1n, x), (qd - 1n), null, rtab, tnames, tps, cons([4n, head(x)], kstk));
    }
  } else if (((vl === null) && al_truthy(xaRefQqFormP(x)))) {
    return xaRefQqEval(nth(1n, x), (qd + 1n), null, rtab, tnames, tps, cons([4n, head(x)], kstk));
  } else if (((vl === null) && al_equal(xaRefLow2(head(x)), "__xa_vec_lit"))) {
    return xaRefQqEval(tail(x), qd, true, rtab, tnames, tps, cons([3n, head(x)], kstk));
  } else {
    return xaRefQqEval(head(x), qd, null, rtab, tnames, tps, cons([2n, tail(x), qd, vl, tps], kstk));
  }
}

/**
 * Continuation machine of `xa-ref-lam-eval` and `xa-ref-qq-eval` rebuilding each visited cons cell: frame 0 walks a code
 * cell's tail and frame 1 joins it and, for an element cell, rewrites a completed lambda or typed `let` / `bind`, each
 * carrying the type parameters in scope at its cell and whether it is an element; frame 2 walks a template cell's tail
 * and frame 3 joins a template cell untouched; frame 4 rewraps a hole or a nested backquote around its rebuilt operand.
 */
export function xaRefLamCont(val: unknown, rtab: unknown, tnames: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const k = head(fr);
    if (al_equal(k, 0n)) {
      return xaRefLamEval(nth(1n, fr), rtab, tnames, nth(2n, fr), null, cons([1n, val, nth(2n, fr), nth(3n, fr)], rem));
    } else if (al_equal(k, 1n)) {
      return xaRefLamCont((
        al_truthy(nth(3n, fr))
          ? xaRefLamFix(cons(nth(1n, fr), val), rtab, tnames, nth(2n, fr))
          : cons(nth(1n, fr), val)
      ), rtab, tnames, rem);
    } else if (al_equal(k, 2n)) {
      return xaRefQqEval(nth(1n, fr), nth(2n, fr), nth(3n, fr), rtab, tnames, nth(4n, fr), cons([3n, val], rem));
    } else if (al_equal(k, 3n)) {
      return xaRefLamCont(cons(nth(1n, fr), val), rtab, tnames, rem);
    } else {
      return xaRefLamCont([nth(1n, fr), val], rtab, tnames, rem);
    }
  }
}

/** Rewrites refined `lambda` binders across every top-level form of the unit, each in declaration position. */
export function xaRefRwLams(forms: unknown, rtab: unknown, tnames: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const _hy = xaRefHyChkForm(head(forms), rtab, tnames);
    return xaRefRwLams(tail(forms), rtab, tnames, cons(xaRefLamDecl(head(forms), rtab, tnames, null), acc));
  }
}

/** True for the definition heads whose signature carries refinable parameters and return types. */
export function xaRefDefHeadP(hn: unknown): unknown {
  return xaStrIn(hn, "def", "def-", "defun", "defun-local");
}

/**
 * True when `ty` could be a refinement spec `(Base b pred ...)` (never false-negative: matches every form for which
 * `xa-ref-spec-kind` returns 1 or 2, while rejecting plain compound types like `(map K V)`, `(pair A B)` and `(fn ...)`).
 */
export function xaRefSpecMaybeP(ty: unknown): unknown {
  return (
    pairp(ty)
      ? (
        al_truthy(xaAsmProperListP(ty))
          ? (
            (xaListLen(ty) >= 3n)
              ? (
                symbolp(head(ty))
                  ? (
                    (!(head(ty) === null))
                      ? (
                        al_truthy((() => {
                          const s = xaRefLow(head(ty));
                          return (
                            al_bool((al_len(s) > 0n)) &&
                            (al_bool((!(al_equal(al_at(s, 0n), 33n)))) && al_bool((xaRefParamHeadP(s) === null)))
                          );
                        })())
                          ? xaRefPredsShapeP(tail(tail(ty)))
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

/**
 * Explicit-stack check: true when any type on `stk` may hold an inline refinement spec (directly, inside `values`,
 * `?`, `or`, a record field or a container element, or as the compound type heading a two-element `(T pred)` return,
 * `-> ((i64 q (> q 0)) (> result 0))`). Conservatively returns `t` if the node budget is exceeded.
 */
export function xaRefTyRefinedLoop(stk: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((n > 4096n)) {
    return true;
  } else {
    const ty = head(stk);
    const rem = tail(stk);
    if ((!(pairp(ty) && al_truthy(xaAsmProperListP(ty))))) {
      return xaRefTyRefinedLoop(rem, (n + 1n));
    } else if (al_truthy(xaRefSpecMaybeP(ty))) {
      return true;
    } else if ((symbolp(head(ty)) && al_truthy(xaStrIn(xaRefLow(head(ty)), "values", "or", "?")))) {
      return xaRefTyRefinedLoop(xaAppendFast(tail(ty), rem), (n + 1n));
    } else if ((al_truthy(xaRecRefScanP(ty)) || al_truthy(xaRefCtrScanP(ty)))) {
      return true;
    } else if (pairp(head(ty))) {
      return xaRefTyRefinedLoop(cons(head(ty), rem), (n + 1n));
    } else {
      return xaRefTyRefinedLoop(rem, (n + 1n));
    }
  }
}

/** True when raw type `ty` may hold an inline refinement spec at any depth. */
export function xaRefTyRefinedP(ty: unknown): unknown {
  return (pairp(ty) ? xaRefTyRefinedLoop([ty], 0n) : null);
}

/**
 * True when any binder spec of `ps` nests an inline refinement spec, the shallow signal that makes a unit
 * without refined aliases still need the pass.
 */
export function xaRefBindersRefinedP(ps: unknown): unknown {
  if ((pairp(ps) === null)) {
    return null;
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))) && al_truthy(xaRefTyRefinedP(nth(1n, head(ps)))))) {
    return true;
  } else {
    return xaRefBindersRefinedP(tail(ps));
  }
}

/**
 * True when a `lambda` parameter list carries refinement syntax: a nested inline spec on a binder type or an
 * inline predicate written directly on the binder (`(x Port (> x 1023))`, `(x i64 strict)`).
 */
export function xaRefLamBindersNeedP(ps: unknown): unknown {
  if ((pairp(ps) === null)) {
    return null;
  } else if ((pairp(head(ps)) &&
    al_truthy(xaAsmProperListP(head(ps))) &&
    al_equal(xaListLen(head(ps)), 3n) &&
    symbolp(head(head(ps))))) {
    return true;
  } else if (al_truthy(xaRefBindersRefinedP([head(ps)]))) {
    return true;
  } else {
    return xaRefLamBindersNeedP(tail(ps));
  }
}

/**
 * Shape view of a `lambda` parameter list for the pre-macro check: an inline predicate written directly on a
 * binder (`(x T pred)`) is dropped so the binder is checked like `(x T)`; the refinement pass rewrites the
 * predicate into the lambda's always-on entry check later. Every other entry, and an improper tail, is kept.
 */
export function xaRefLamStripPreds(ps: unknown): unknown {
  return xaRefLamStripLoop(ps, null);
}

/** Worker of `xa-ref-lam-strip-preds`. */
export function xaRefLamStripLoop(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if ((pairp(ps) === null)) {
    return xaRevPrepend(acc, ps);
  } else if ((pairp(head(ps)) &&
    al_truthy(xaAsmProperListP(head(ps))) &&
    al_equal(xaListLen(head(ps)), 3n) &&
    symbolp(head(head(ps))))) {
    return xaRefLamStripLoop(tail(ps), cons([head(head(ps)), nth(1n, head(ps))], acc));
  } else {
    return xaRefLamStripLoop(tail(ps), cons(head(ps), acc));
  }
}

/** True when any variant of a `data` form nests an inline refined field spec. */
export function xaRefVarsRefinedP(vs: unknown): unknown {
  if ((pairp(vs) === null)) {
    return null;
  } else if ((pairp(head(vs)) && al_truthy(xaRefBindersRefinedP(tail(head(vs)))))) {
    return true;
  } else {
    return xaRefVarsRefinedP(tail(vs));
  }
}

/** True when a definition's `->` return annotation nests an inline refinement spec (also on a record field). */
export function xaRefRetRefinedP(rest: unknown): unknown {
  const sig = xaSplitDefunSig(rest);
  return (al_truthy(nth(0n, sig)) ? xaRefTyRefinedP(nth(1n, sig)) : null);
}

/**
 * Shallow scan of the unit's top-level declarations for refinement syntax: a refined alias (or an alias whose
 * container elements are refined), struct, ADT, or a refined parameter or return on a definition.
 */
export function xaRefNeedsTopP(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else {
    const f = head(forms);
    if (((pairp(f) === null) || (symbolp(head(f)) === null) || (pairp(tail(f)) === null))) {
      return xaRefNeedsTopP(tail(forms));
    } else {
      const hn = xaRefLow(head(f));
      if ((al_equal(hn, "type") &&
        al_truthy(xaAsmProperListP(f)) &&
        al_equal(xaListLen(f), 3n) &&
        al_truthy(xaRefTyRefinedP(nth(2n, f))))) {
        return true;
      } else if ((al_truthy(xaStrIn(hn, "struct", "defstruct")) &&
        (al_truthy(xaRefBindersRefinedP(tail(tail(f)))) ||
          (pairp(tail(tail(f))) && al_truthy(xaRefBindersRefinedP(nth(2n, f))))))) {
        return true;
      } else if ((al_equal(hn, "data") && al_truthy(xaRefVarsRefinedP(tail(tail(f)))))) {
        return true;
      } else if ((al_truthy(xaRefDefHeadP(hn)) && al_truthy(xaRefDefRefinedP(f)))) {
        return true;
      } else if ((al_truthy(xaStrIn(hn, "impl", "trait")) && al_truthy(xaRefMembersRefinedP(tail(f))))) {
        return true;
      } else {
        return xaRefNeedsTopP(tail(forms));
      }
    }
  }
}

/** True when a definition form carries an inline refinement on a parameter or on its `->` return. */
export function xaRefDefRefinedP(f: unknown): unknown {
  return (
    pairp(tail(f))
      ? (
        pairp(tail(tail(f)))
          ? al_or(xaRefBindersRefinedP(nth(2n, f)), () => xaRefRetRefinedP(tail(tail(tail(f)))))
          : null
      )
      : null
  );
}

/**
 * True when any definition member of a `trait` or `impl` body, or any required trait method, carries an inline
 * refinement. Only the desugaring turns it into the contract and base type the trait lowering compares, so an `impl`
 * whose unit had no other refinement syntax failed "must return i64" on `-> (i64 r (> r 0))` in every compiled build
 * while alien-eval ran it.
 */
export function xaRefMembersRefinedP(ms: unknown): unknown {
  if ((pairp(ms) === null)) {
    return null;
  } else if ((pairp(head(ms)) &&
    symbolp(head(head(ms))) &&
    al_truthy(xaRefDefHeadP(xaRefLow(head(head(ms))))) &&
    al_truthy(xaRefDefRefinedP(head(ms))))) {
    return true;
  } else if ((al_truthy(xaRefReqMethodP(head(ms))) &&
    (al_truthy(xaRefBindersRefinedP(nth(1n, head(ms)))) ||
      al_truthy(xaRefTyRefinedP(nth(3n, head(ms))))))) {
    return true;
  } else {
    return xaRefMembersRefinedP(tail(ms));
  }
}

/** True when string `s` contains an ASCII uppercase letter from index `i` onward. */
export function xaRefHasUpperP(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const c = al_at(s, i);
    return (al_bool((c >= 65n)) && al_bool((c <= 90n)));
  })())) {
    return true;
  } else {
    return xaRefHasUpperP(s, al_wrap((i + 1n)), n);
  }
}

/**
 * Classifies a form head symbol for `xa-ref-lam-refined-p` without allocating on common lowercase symbols:
 * 1 quote/quasiquote, 2 lambda, 3 let/let* /par-let, 4 bind/mv-let, 5 if-some/when-some, 0 other.
 */
export function xaRefLamHeadKind(c: unknown): unknown {
  if (((c === null) || (!symbolp(c)))) {
    return 0n;
  } else if ((al_eq(c, sym("quote")) || al_eq(c, sym("quasiquote")))) {
    return 1n;
  } else if (al_eq(c, sym("lambda"))) {
    return 2n;
  } else if ((al_eq(c, sym("let")) || al_eq(c, sym("let*")) || al_eq(c, sym("par-let")))) {
    return 3n;
  } else if ((al_eq(c, sym("bind")) || al_eq(c, sym("mv-let")))) {
    return 4n;
  } else if ((al_eq(c, sym("if-some")) || al_eq(c, sym("when-some")))) {
    return 5n;
  } else {
    const s = al_str(c);
    const n = al_len(s);
    if (((n >= 3n) && (n <= 10n) && al_truthy(xaRefHasUpperP(s, 0n, n)))) {
      const hs = stringDowncase(s);
      if (al_truthy(xaStrIn(hs, "quote", "quasiquote"))) {
        return 1n;
      } else if (al_equal(hs, "lambda")) {
        return 2n;
      } else if (al_truthy(xaStrIn(hs, "let", "let*", "par-let"))) {
        return 3n;
      } else if (al_truthy(xaStrIn(hs, "bind", "mv-let"))) {
        return 4n;
      } else if (al_truthy(xaStrIn(hs, "if-some", "when-some"))) {
        return 5n;
      } else {
        return 0n;
      }
    } else {
      return 0n;
    }
  }
}

/**
 * Pushes every compound element (and improper pair tail) of list spine `xs` onto `rem`, never treating spine tails
 * as form heads.
 */
export function xaRefLamPushSpine(xs: unknown, rem: unknown): unknown {
  if ((xs === null)) {
    return rem;
  } else if ((!pairp(xs))) {
    return rem;
  } else if (pairp(head(xs))) {
    return xaRefLamPushSpine(tail(xs), cons(head(xs), rem));
  } else {
    return xaRefLamPushSpine(tail(xs), rem);
  }
}

/**
 * True when some `lambda` or typed `let` / `bind` binder ANYWHERE in the unit carries an inline refinement
 * (`xa-ref-node-refined-p`). A unit whose top level declares no refined alias, struct, ADT or definition can still write
 * one there, and only this deeper worklist scan sees it; without it the pass never ran and the refinement was silently
 * dropped, or rejected as a malformed type. The worklist holds element forms only (`xa-ref-lam-push-spine`): every
 * element of a node is pushed on its own, never a list tail, which `(list quasiquote (lambda ...))` made read as a
 * quasiquote. Quoted data and vector literals are skipped and a `quasiquote` contributes only its holes' code
 * (`xa-ref-qq-code`); heads are classified without allocating (`xa-ref-lam-head-kind`).
 */
export function xaRefLamRefinedP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((pairp(head(stk)) === null)) {
    return xaRefLamRefinedP(tail(stk));
  } else {
    const x = head(stk);
    const rem = tail(stk);
    const hk = xaRefLamHeadKind(head(x));
    if (((hk === 1n) && al_equal(xaRefLow(head(x)), "quasiquote"))) {
      return xaRefLamRefinedP(xaAppendFast(xaRefQqCode(x), rem));
    } else if (((hk === 1n) || al_eq(head(x), sym("__xa_vec_lit")))) {
      return xaRefLamRefinedP(rem);
    } else if (al_truthy(xaRefNodeRefinedP(x, hk))) {
      return true;
    } else {
      const rem1 = xaRefLamPushSpine(tail(x), rem);
      return xaRefLamRefinedP((pairp(head(x)) ? cons(head(x), rem1) : rem1));
    }
  }
}

/**
 * True when one code node, its head classified by `xa-ref-lam-head-kind` as `hk`, carries an inline refinement the
 * desugaring reads: a `lambda` parameter or `->` return (over a parameter list `xa-ref-lam-form-p` accepts), or a
 * typed binder of a `let` / `let*` / `par-let` binding list or of a `bind` / `mv-let` variable list.
 */
export function xaRefNodeRefinedP(x: unknown, hk: unknown): unknown {
  if ((pairp(tail(x)) === null)) {
    return null;
  } else if ((hk === 2n)) {
    return (
      pairp(tail(tail(x)))
        ? (
          al_truthy(xaRefLamPlistP(nth(1n, x)))
            ? al_or(xaRefLamBindersNeedP(nth(1n, x)), () => xaRefRetRefinedP(tail(tail(x))))
            : null
        )
        : null
    );
  } else if ((hk === 3n)) {
    return (pairp(tail(tail(x))) ? xaRefBndsRefinedP(nth(1n, x)) : null);
  } else if ((hk === 4n)) {
    return (
      pairp(tail(tail(x)))
        ? (pairp(tail(tail(tail(x)))) ? xaRefBindersRefinedP(nth(1n, x)) : null)
        : null
    );
  } else if ((hk === 5n)) {
    return (
      pairp(tail(tail(x)))
        ? (pairp(nth(1n, x)) ? (pairp(head(nth(1n, x))) ? xaRefBndsRefinedP(nth(1n, x)) : null) : null)
        : null
    );
  } else {
    return null;
  }
}

/** True when a `let` binding list holds a typed binding `((name T) init)` whose `T` may spell a refinement. */
export function xaRefBndsRefinedP(bs: unknown): unknown {
  if ((pairp(bs) === null)) {
    return null;
  } else if ((al_truthy(xaRefTypedBndP(head(bs))) && al_truthy(xaRefTyRefinedP(nth(1n, head(head(bs))))))) {
    return true;
  } else {
    return xaRefBndsRefinedP(tail(bs));
  }
}

/**
 * Decides whether a unit uses any refinement syntax at all, so an ordinary program pays one top-level pass
 * and, only when that finds nothing, one read-only tree scan for inline `lambda` refinements.
 */
export function xaRefNeedsP(forms: unknown): unknown {
  if ((xaRefNeedsTopP(forms) === null)) {
    return xaRefLamRefinedP(forms);
  } else {
    return true;
  }
}

/** Rewrites all top-level declarations of the unit under the resolved refinement table. */
export function xaRefRwTop(forms: unknown, rtab: unknown, tnames: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if (((pairp(f) === null) || (symbolp(head(f)) === null) || (pairp(tail(f)) === null))) {
      return xaRefRwTop(tail(forms), rtab, tnames, cons(f, acc));
    } else {
      const hn = xaRefLow(head(f));
      if (al_equal(hn, "type")) {
        return xaRefRwTop(tail(forms), rtab, tnames, cons(xaRefRwTypeForm(f, tnames), acc));
      } else if (al_truthy(xaStrIn(hn, "struct", "defstruct"))) {
        return xaRefRwTop(tail(forms), rtab, tnames, cons(xaRefRwStruct(f, rtab, tnames), acc));
      } else if (al_equal(hn, "data")) {
        return xaRefRwTop(tail(forms), rtab, tnames, cons(xaRefRwData(f, rtab, tnames), acc));
      } else if ((al_truthy(xaRefDefHeadP(hn)) && pairp(tail(tail(f))))) {
        return xaRefRwTop(tail(forms), rtab, tnames, cons(xaRefRwDef(f, rtab, tnames), acc));
      } else if (al_equal(hn, "impl")) {
        return xaRefRwTop(tail(forms), rtab, tnames, cons(xaRefRwMembers(f, rtab, tnames, xaRefScopeTps(f, null), null), acc));
      } else if (al_equal(hn, "trait")) {
        return xaRefRwTop(tail(forms), rtab, tnames, cons(xaRefRwTrait(f, rtab, tnames, xaRefScopeTps(f, null)), acc));
      } else {
        return xaRefRwTop(tail(forms), rtab, tnames, cons(f, acc));
      }
    }
  }
}

/**
 * Scans a worklist of element forms for a symbol naming a refined alias, skipping quoted data, vector literals, the
 * template part of a `quasiquote` (only its holes are code, `xa-ref-qq-code`) and the level's own binder, whose name may
 * legitimately coincide with a declared alias (`(type P (i64 p (>= p 1)))` folds both to `p`). Each element of a node
 * is pushed on its own and a list tail never is, so `(list quasiquote (lambda ((z Even)) z))` cannot pass for a template.
 */
export function xaRefNamesAliasLoop(stk: unknown, rtab: unknown, skip: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    const x = head(stk);
    const hs = xaRefLow2(head(x));
    if (al_truthy(xaStrIn(hs, "quote", "__xa_vec_lit"))) {
      return xaRefNamesAliasLoop(tail(stk), rtab, skip);
    } else if (al_equal(hs, "quasiquote")) {
      return xaRefNamesAliasLoop(xaAppendFast(xaRefQqCode(x), tail(stk)), rtab, skip);
    } else {
      return xaRefNamesAliasLoop(xaTgxPushElems(x, tail(stk)), rtab, skip);
    }
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    (al_equal(xaRefLow(head(stk)), skip) === null) &&
    (!(xaSbHasP(xaRefLow(head(stk)), rtab) === null)))) {
    return xaRefLow(head(stk));
  } else {
    return xaRefNamesAliasLoop(tail(stk), rtab, skip);
  }
}

/**
 * Scans one resolved alias level by level, so each level's predicates are checked with that level's own
 * binder exempted; returns the offending alias name or nil.
 */
export function xaRefSelfHitLvs(lvs: unknown, fset: unknown): unknown {
  if ((lvs === null)) {
    return null;
  } else {
    const hit = xaRefNamesAliasLoop(tail(head(lvs)), fset, xaRefLow(head(head(lvs))));
    if ((hit === null)) {
      return xaRefSelfHitLvs(tail(lvs), fset);
    } else {
      return hit;
    }
  }
}

/**
 * Rejects a refinement predicate that names a refined alias or a record alias (`fset`, the unit's refined and plain
 * aliases plus `xa-ref-rec-alias-set`). Such a predicate is only meaningful as an annotation inside the predicate
 * itself (a `lambda` binder, say), and expanding it would re-enter the very alias being expanded, so it fails closed
 * instead of growing without bound: `(type Bad (i64 q (let (((r RecA) ...)) t)))` beside a record alias `RecA` naming
 * `Bad` overflowed alien-eval's stack under `--check-contracts`. `rtab` holds each alias's resolved levels.
 */
export function xaRefChkNoSelf(names: unknown, rtab: unknown, fset: unknown): unknown {
  if ((names === null)) {
    return true;
  } else {
    const nm = head(names);
    const lvs = xaSbGetVal(nm, rtab);
    const hit = xaRefSelfHitLvs(lvs, fset);
    if ((hit === null)) {
      return xaRefChkNoSelf(tail(names), rtab, fset);
    } else {
      throw new Error(("Type error: refinement predicate of " + (nm + (" may not name the refined type alias " + hit))));
    }
  }
}

/** True for a record alias declaration `(type Name (record ...))`, generic `(type (Name a) ...)` included. */
export function xaRefRecAliasFormP(f: unknown): unknown {
  return (
    pairp(f)
      ? (
        symbolp(head(f))
          ? (
            al_equal(xaRefLow2(head(f)), "type")
              ? (
                al_truthy(xaAsmProperListP(f))
                  ? (al_equal(xaListLen(f), 3n) ? xaRecTypeP(nth(2n, f)) : null)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Lowercased name a `type` header declares, plain `Name` or generic `(Name a ...)`, or "" for any other shape. */
export function xaRefTypeFormName(hdr: unknown): unknown {
  if ((symbolp(hdr) && (!(hdr === null)))) {
    return xaRefLow(hdr);
  } else if ((pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null)))) {
    return xaRefLow(head(hdr));
  } else {
    return "";
  }
}

/**
 * Lowercased names of the record aliases a unit sees, the names whose use expands a record's field contracts: every
 * `(type Name (record ...))`, generic or not, the record aliases `extra` imported from other units, and to a fixed
 * point every alias whose target is one of them (`(type Cfg2 Cfg)`). nil when there is none.
 */
export function xaRefRecAliasSet(forms: unknown, extra: unknown): unknown {
  const seed = xaStrListToAvl(extra, xaRefRecAliasSeed(forms, null));
  if ((seed === null)) {
    return null;
  } else {
    return xaRefRecAliasFix(forms, seed, 0n);
  }
}

/** The names of the record alias declarations among `forms` added to `acc`. */
export function xaRefRecAliasSeed(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else if (al_truthy(xaRefRecAliasFormP(head(forms)))) {
    return xaRefRecAliasSeed(tail(forms), xaAvlPut(xaRefTypeFormName(nth(1n, head(forms))), true, acc));
  } else {
    return xaRefRecAliasSeed(tail(forms), acc);
  }
}

/** Adds every alias whose symbol target is in `set` until a pass adds none (at most 64 passes, one per chain link). */
export function xaRefRecAliasFix(forms: unknown, set_2: unknown, n: unknown): unknown {
  const r = xaRefRecAliasStep(forms, set_2, 0n);
  if ((al_equal(tail(r), 0n) || (n > 64n))) {
    return head(r);
  } else {
    return xaRefRecAliasFix(forms, head(r), (n + 1n));
  }
}

/** One pass of `xa-ref-rec-alias-fix` as `(set . added-count)`. */
export function xaRefRecAliasStep(forms: unknown, set_2: unknown, added: unknown): unknown {
  if ((forms === null)) {
    return cons(set_2, added);
  } else {
    const f = head(forms);
    const nm = (
      (pairp(f) &&
        symbolp(head(f)) &&
        al_equal(xaRefLow2(head(f)), "type") &&
        al_truthy(xaAsmProperListP(f)) &&
        al_equal(xaListLen(f), 3n) &&
        symbolp(nth(2n, f)) &&
        (!(nth(2n, f) === null)) &&
        (!(xaSbHasP(xaRefLow(nth(2n, f)), set_2) === null)))
        ? xaRefTypeFormName(nth(1n, f))
        : ""
    );
    if ((al_equal(nm, "") || (!(xaSbHasP(nm, set_2) === null)))) {
      return xaRefRecAliasStep(tail(forms), set_2, added);
    } else {
      return xaRefRecAliasStep(tail(forms), xaAvlPut(nm, true, set_2), (added + 1n));
    }
  }
}

/**
 * Rejects a record alias whose field types reach the alias again (`(type L (record (:v i64) (:next :opt (? L))))`,
 * directly or through another record, container or plain alias), in declaration order, with the type-alias expander's
 * own message. The expander runs after this pass, so the record contracts expanded such an alias at its first use
 * without bound and the compiler died with a stack overflow; alien-eval reports the cycle at the declaration.
 */
export function xaRefChkRecCycles(forms: unknown, ratab: unknown, ctab: unknown, tnames: unknown): unknown {
  if (((forms === null) || (ratab === null))) {
    return true;
  } else if ((al_truthy(xaRefRecAliasFormP(head(forms))) &&
    al_truthy(xaRefRecCycWalk([nth(2n, head(forms))], xaRefTypeFormName(nth(1n, head(forms))), null, ratab, ctab, tnames, 0n)))) {
    throw new Error(("Type error: cyclic type alias " + xaRefTypeFormName(nth(1n, head(forms)))));
  } else {
    return xaRefChkRecCycles(tail(forms), ratab, ctab, tnames);
  }
}

/**
 * True when a type position on the worklist reaches the record alias `start`: through `(? ...)`, the field types of a
 * record (`xa-ref-rec-leaves`), the key and element types of a container (`xa-ref-ctr-elems`), the target of a record,
 * container or parameterized record alias, each alias followed once (`seen`, at most 4096 steps). Predicates are code,
 * never followed (`xa-ref-chk-rec-self` bans a record alias there).
 */
export function xaRefRecCycWalk(todo: unknown, start: unknown, seen: unknown, ratab: unknown, ctab: unknown, tnames: unknown, n: unknown): unknown {
  if (((todo === null) || (n > 4096n))) {
    return null;
  } else {
    const u = head(xaRefUnwrapOpt(head(todo), 0n));
    const h = ((symbolp(u) && (!(u === null))) ? xaRefLow(u) : ((pairp(u) &&
      al_truthy(xaAsmProperListP(u)) &&
      symbolp(head(u)) &&
      (!(head(u) === null)) &&
      (xaRecTypeP(u) === null)) ? xaRefLow(head(u)) : null));
    const rest = tail(todo);
    if (((!(h === null)) && (al_equal(h, start) || al_truthy(xaRefRecChainHitP(h, start, ratab, 0n))))) {
      return true;
    } else if (al_truthy(xaRecTypeP(u))) {
      return xaRefRecCycWalk(xaAppendFast(xaRefRecLeaves([u], null), rest), start, seen, ratab, ctab, tnames, (n + 1n));
    } else if ((!(xaRefCtrElems(u, tnames) === null))) {
      return xaRefRecCycWalk(xaAppendFast(xaRefCtrElems(u, tnames), rest), start, seen, ratab, ctab, tnames, (n + 1n));
    } else if (((h === null) || (!(xaSbHasP(h, seen) === null)))) {
      return xaRefRecCycWalk(rest, start, seen, ratab, ctab, tnames, (n + 1n));
    } else {
      const rt = xaRecRefineTarget(u, ratab);
      const ct = (symbolp(u) ? xaSbGetVal(h, ctab) : null);
      const nxt = ((!(rt === null)) ? [rt] : ((!(ct === null)) ? [ct] : null));
      return xaRefRecCycWalk(xaAppendFast(nxt, rest), start, xaAvlPut(h, true, seen), ratab, ctab, tnames, (n + 1n));
    }
  }
}

/** True when the plain alias chain from `nm` (`(type L2 L)`, at most 16 hops) passes through the alias `start`. */
export function xaRefRecChainHitP(nm: unknown, start: unknown, ratab: unknown, n: unknown): unknown {
  const e = xaSbGetVal(nm, ratab);
  if (((n > 16n) || (e === null) || (symbolp(e) === null))) {
    return null;
  } else if (al_equal(xaRefLow(e), start)) {
    return true;
  } else {
    return xaRefRecChainHitP(xaRefLow(e), start, ratab, (n + 1n));
  }
}

/**
 * Rejects a record alias whose field spec predicates name a record alias (`rset`), itself included: each use expands
 * those specs, so `(type L (record (:k (i64 p (let (((r L) (map ':k p))) t)))))` re-entered `L` and overflowed
 * alien-eval's stack under `--check-contracts`. A refined alias stays nameable there (`(let (((z Even) p)) t)` checks
 * `Even`), and a refined alias's predicate may name neither kind (`xa-ref-chk-no-self`), so no cycle runs through one.
 * The specs are read through container key and element types and nested records too (`xa-ref-spec-leaves`): `(:v (vec
 * (i64 p (let (((r L) ...)) t))))` slipped past, and `rset` carries every container alias that reaches a record alias.
 */
export function xaRefChkRecSelf(forms: unknown, rset: unknown, tn: unknown): unknown {
  if (((forms === null) || (rset === null))) {
    return true;
  } else if (al_truthy(xaRefRecAliasFormP(head(forms)))) {
    const f = head(forms);
    const hit = xaRefRecSelfHit(xaRefSpecLeaves([nth(2n, f)], tn, null), rset, tn, xaRefHdrTpset(nth(1n, f)));
    if ((hit === null)) {
      return xaRefChkRecSelf(tail(forms), rset, tn);
    } else {
      throw new Error(("Type error: refinement predicate of " + (xaRefTypeFormName(nth(1n, f)) + (" may not name the refined type alias " + hit))));
    }
  } else {
    return xaRefChkRecSelf(tail(forms), rset, tn);
  }
}

/**
 * First name of `rset` that the predicates of a refinement spec among the field types `ts` mention, each spec's own
 * binder exempted (`xa-ref-names-alias-loop`), or nil.
 */
export function xaRefRecSelfHit(ts: unknown, rset: unknown, tn: unknown, tps: unknown): unknown {
  if ((ts === null)) {
    return null;
  } else if (al_equal(xaRefSpecKind(head(ts), tn, tps), 2n)) {
    const hit = xaRefNamesAliasLoop(tail(tail(head(ts))), rset, xaRefLow(nth(1n, head(ts))));
    if ((hit === null)) {
      return xaRefRecSelfHit(tail(ts), rset, tn, tps);
    } else {
      return hit;
    }
  } else {
    return xaRefRecSelfHit(tail(ts), rset, tn, tps);
  }
}

/**
 * Rewrites one `impl` member definition. Parameter refinements are desugared exactly as on a
 * top-level definition. A refined RETURN becomes a leading `ensures` instead of the `(T pred)` return slot:
 * the slot changes the member's declared return type, which both the trait/impl signature comparison and
 * the type-alias expander read verbatim (`-> Port` would turn into the type application `(Port pred)`),
 * while an `ensures` leaves the declared type byte-identical and reaches the same contract lowering. So
 * `(impl (HasPort Svc) (def get-port ((x Svc)) -> Port ...))` enforces `Port` under `--check-contracts`
 * exactly as the same definition does at top level. `ctps` holds the type parameters of the enclosing
 * parameterized impl, which a member's `(x a)` names as surely as its own generic header. Writes into refined
 * containers in the body get their element checks (`xa-ref-wr-body`).
 */
export function xaRefRwMemberDef(f: unknown, rtab: unknown, tnames: unknown, ctps: unknown): unknown {
  const hdr = nth(1n, f);
  const tps = (pairp(hdr) ? nth(2n, xaParseFnHdr(hdr, "Function error")) : null);
  const tpset = xaStrListToAvl(tps, ctps);
  const ctx = (xaRefLow(head(f)) + (" " + al_str(xaDefHdrName(hdr))));
  const sig = xaSplitDefunSig(tail(tail(tail(f))));
  const _hy = xaRefHyChkDef(nth(2n, f), sig, rtab, tnames, tpset, ctx);
  const nps = xaRefRwBinders(nth(2n, f), rtab, tnames, tpset, ctx, null);
  const hasret = nth(0n, sig);
  const rawret = (al_truthy(hasret) ? nth(1n, sig) : null);
  const isvals = (al_truthy(hasret) ? xaRefValuesRetP(rawret) : null);
  const vr = (
    al_truthy(isvals)
      ? xaRefRwValuesSlots(tail(rawret), 0n, rtab, tnames, tpset, ctx, null, null)
      : null
  );
  const nr = ((al_truthy(hasret) && (isvals === null)) ? xaRefRwRet(rawret, rtab, tnames, tpset, ctx) : null);
  const refined = (
    al_truthy(hasret)
      ? (
        (isvals === null)
          ? (
            (al_equal(nr, rawret) === null)
              ? (pairp(nr) ? (al_truthy(xaAsmProperListP(nr)) ? al_equal(xaListLen(nr), 2n) : null) : null)
              : null
          )
          : null
      )
      : null
  );
  const wbody = xaRefWrBody(nth(4n, sig), nth(2n, f), rtab, tnames, tpset, ctx);
  const body = ((al_truthy(isvals) && (!(tail(vr) === null))) ? xaAppendFast(tail(vr), wbody) : (al_truthy(refined) ? cons([sym("ensures"), nth(1n, nr)], wbody) : wbody));
  const withcap = (al_truthy(nth(2n, sig)) ? cons(nth(3n, sig), body) : body);
  const nret = (al_truthy(isvals) ? head(vr) : (al_truthy(refined) ? head(nr) : rawret));
  const nrest = (al_truthy(hasret) ? cons(sym("->"), cons(nret, withcap)) : withcap);
  return cons(head(f), cons(hdr, cons(nps, nrest)));
}

/**
 * Rewrites the member definitions of an `impl` body, so an `impl` method carries the same synthesized contracts a
 * top-level definition does, parameters and return alike.
 */
export function xaRefRwMembers(f: unknown, rtab: unknown, tnames: unknown, ctps: unknown, acc: unknown): unknown {
  if ((f === null)) {
    return reverse(acc);
  } else {
    const m = head(f);
    return xaRefRwMembers(tail(f), rtab, tnames, ctps, cons(
      (
        (pairp(m) &&
          symbolp(head(m)) &&
          al_truthy(xaRefDefHeadP(xaRefLow(head(m)))) &&
          pairp(tail(m)) &&
          pairp(tail(tail(m))))
          ? xaRefRwMemberDef(m, rtab, tnames, ctps)
          : m
      ),
      acc
    ));
  }
}

/**
 * Rewrites a `trait` for its lowering, which reads two-element `(x T)` parameters only: in a default `(def m ...)` and
 * a required `(m ((x T) ...) -> R ...)` method alike, each refined parameter keeps its base type and its refinement
 * becomes a `(requires pred)` clause, and a refined return its base type plus an `(ensures pred)` clause, ahead of the
 * method's own contracts. The lowering carries those clauses onto every impl of the method, overriding or inheriting,
 * and compares each impl signature with the base types: a required method kept its refinements in the signature (an
 * impl typed `i64` failed "must have type (i64 p (> p 0))", a refined alias `Even` was silently dropped), and a default
 * method's refined parameter became the three-element entry the trait parser rejects.
 */
export function xaRefRwTrait(f: unknown, rtab: unknown, tnames: unknown, ctps: unknown): unknown {
  return cons(head(f), cons(nth(1n, f), xaRefRwTraitMs(xaRefTail(2n, f), rtab, tnames, ctps, null)));
}

/** Rewrites each member of a trait body (`xa-ref-rw-trait`); a `:super <spec>` clause and any other entry stay verbatim. */
export function xaRefRwTraitMs(ms: unknown, rtab: unknown, tnames: unknown, ctps: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return xaRevPrepend(acc, ms);
  } else if ((al_equal(xaRefLow2(head(ms)), ":super") && pairp(tail(ms)))) {
    return xaRefRwTraitMs(tail(tail(ms)), rtab, tnames, ctps, cons(nth(1n, ms), cons(head(ms), acc)));
  } else if ((pairp(head(ms)) &&
    symbolp(head(head(ms))) &&
    al_truthy(xaRefDefHeadP(xaRefLow(head(head(ms))))) &&
    pairp(tail(head(ms))) &&
    pairp(tail(tail(head(ms)))))) {
    return xaRefRwTraitMs(tail(ms), rtab, tnames, ctps, cons(xaRefRwTraitDef(head(ms), rtab, tnames, ctps), acc));
  } else if (al_truthy(xaRefReqMethodP(head(ms)))) {
    return xaRefRwTraitMs(tail(ms), rtab, tnames, ctps, cons(xaRefRwTraitSig(head(ms), rtab, tnames, ctps), acc));
  } else {
    return xaRefRwTraitMs(tail(ms), rtab, tnames, ctps, cons(head(ms), acc));
  }
}

/**
 * One default `(def m ((x T) ...) -> R [!cap] body ...)` of a trait with its refinements lowered into leading contract
 * clauses, which the trait parser reads as the method's own contracts (`xa-ref-rw-trait`).
 */
export function xaRefRwTraitDef(f: unknown, rtab: unknown, tnames: unknown, ctps: unknown): unknown {
  const hdr = nth(1n, f);
  const tps = (pairp(hdr) ? nth(2n, xaParseFnHdr(hdr, "Function error")) : null);
  const tpset = xaStrListToAvl(tps, ctps);
  const ctx = (xaRefLow(head(f)) + (" " + al_str(xaDefHdrName(hdr))));
  const sig = xaSplitDefunSig(xaRefTail(3n, f));
  const _hy = xaRefHyChkDef(nth(2n, f), sig, rtab, tnames, tpset, ctx);
  const pr = xaRefTraitParams(nth(2n, f), rtab, tnames, tpset, ctx, null, null);
  const rr = (al_truthy(nth(0n, sig)) ? xaRefTraitRet(nth(1n, sig), rtab, tnames, tpset, ctx) : null);
  const body = xaAppendFast(tail(pr), xaAppendFast(tail(rr), nth(4n, sig)));
  const withcap = (al_truthy(nth(2n, sig)) ? cons(nth(3n, sig), body) : body);
  const nrest = (
    al_truthy(nth(0n, sig))
      ? cons(sym("->"), cons(((rr === null) ? nth(1n, sig) : head(rr)), withcap))
      : withcap
  );
  return cons(head(f), cons(hdr, cons(head(pr), nrest)));
}

/**
 * One required `(m ((x T) ...) -> R [!cap] contract ...)` method of a trait with its refinements lowered into contract
 * clauses ahead of its own (`xa-ref-rw-trait`), after the hygiene check those clauses need: in every impl they are
 * carried onto, the trait's parameters are in scope of each `requires` and `result` too of each `ensures`.
 */
export function xaRefRwTraitSig(m: unknown, rtab: unknown, tnames: unknown, ctps: unknown): unknown {
  const ctx = ("method " + xaRefLow(head(m)));
  const sp = xaRefSigParts(m);
  const _hy = xaRefHyChkDef(nth(1n, m), [true, nth(0n, sp)], rtab, tnames, ctps, ctx);
  const pr = xaRefTraitParams(nth(1n, m), rtab, tnames, ctps, ctx, null, null);
  const rr = xaRefTraitRet(nth(0n, sp), rtab, tnames, ctps, ctx);
  const ctrs = xaAppendFast(tail(pr), xaAppendFast(tail(rr), nth(3n, sp)));
  const tail_2 = (al_truthy(nth(1n, sp)) ? cons(nth(2n, sp), ctrs) : ctrs);
  return cons(
    head(m),
    cons(head(pr), cons(nth(2n, m), cons(((rr === null) ? nth(0n, sp) : head(rr)), tail_2)))
  );
}

/**
 * The parameters of a trait method with every refined two-element `(x T)` entry at its base type, consed onto one
 * `(requires pred)` clause per refined entry in order; any other entry stays verbatim for the trait parser.
 */
export function xaRefTraitParams(ps: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown, pacc: unknown, racc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return cons(xaRevPrepend(pacc, ps), reverse(racc));
  } else {
    const p = head(ps);
    const r = (
      (pairp(p) &&
        al_truthy(xaAsmProperListP(p)) &&
        symbolp(head(p)) &&
        (!(head(p) === null)) &&
        pairp(tail(p)) &&
        (tail(tail(p)) === null))
        ? xaRefTypePred(nth(1n, p), head(p), rtab, tnames, tpset, ctx)
        : null
    );
    if ((r === null)) {
      return xaRefTraitParams(tail(ps), rtab, tnames, tpset, ctx, cons(p, pacc), racc);
    } else {
      return xaRefTraitParams(tail(ps), rtab, tnames, tpset, ctx, cons([head(p), head(r)], pacc), cons([sym("requires"), tail(r)], racc));
    }
  }
}

/**
 * Base type and `(ensures pred)` clauses of a refined trait method return, exactly as `xa-ref-rw-ret` rewrites it (a
 * refined alias, an inline spec, a nullable `(? T)`, or a two-element `(Alias pred)` over a refined alias) and as
 * `xa-ref-rw-values-slots` rewrites each slot of a multi-value `(values T0 T1 ...)` return, or nil when it carries none:
 * a plain two-element `(T pred)` return stays in the signature, where the trait lowering compares it as written.
 */
export function xaRefTraitRet(rawret: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown): unknown {
  if (al_truthy(xaRefValuesRetP(rawret))) {
    const vr = xaRefRwValuesSlots(tail(rawret), 0n, rtab, tnames, tpset, ctx, null, null);
    if ((tail(vr) === null)) {
      return null;
    } else {
      return vr;
    }
  } else {
    const nr = xaRefRwRet(rawret, rtab, tnames, tpset, ctx);
    if (((al_equal(nr, rawret) === null) &&
      pairp(nr) &&
      al_truthy(xaAsmProperListP(nr)) &&
      al_equal(xaListLen(nr), 2n))) {
      return cons(head(nr), [[sym("ensures"), nth(1n, nr)]]);
    } else {
      return null;
    }
  }
}

/**
 * Lowercased names of the unit's own REFINED `(type Name (Base b pred ...))` aliases, read from the RAW
 * forms. The desugaring rewrites each into a plain `(type Name Base)`, so the interface writer has no other
 * way to tell a published refined alias apart from a plain one.
 */
export function xaRefRefinedNames(forms: unknown): unknown {
  return xaRefRefinedNamesLoop(forms, xaRefCollectTnames(forms, null), null);
}

/** Worker of `xa-ref-refined-names` with the unit's declared type names resolved once. */
export function xaRefRefinedNamesLoop(forms: unknown, tnames: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(xaRefLow(head(f)), "type") &&
      al_truthy(xaAsmProperListP(f)) &&
      al_equal(xaListLen(f), 3n) &&
      al_equal(xaRefSpecKind(nth(2n, f), tnames, xaRefHdrTpset(nth(1n, f))), 2n))) {
      return xaRefRefinedNamesLoop(tail(forms), tnames, cons(stringDowncase(nth(0n, xaParseTypeHdr(nth(1n, f), "Type error"))), acc));
    } else {
      return xaRefRefinedNamesLoop(tail(forms), tnames, acc);
    }
  }
}

/**
 * Desugars every refinement type alias, refined parameter, return and struct/ADT field of a unit into the
 * inline refinement slots the rest of the pipeline already lowers, before type-alias expansion and therefore
 * before contract lowering. Idempotent: a desugared unit declares no refined alias and is returned unchanged.
 */
export function xaRefDesugar(forms: unknown): unknown {
  return xaRefDesugarIf(forms, null);
}

/**
 * Lowers every refined `lambda` nested in an alias predicate once, up front, so each expansion carries the checks
 * the lambda pass gives any other lambda. The guards a refined `lambda` binder synthesizes are never walked again,
 * so such an inner refinement went unchecked at -O1 and reached the -O2 pre-checks as a malformed parameter.
 */
export function xaRefLowerLams(names: unknown, src: unknown, tnames: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaRefLowerLams(tail(names), src, tnames, xaAvlPut(head(names), xaRefLowerLvs(xaSbGetVal(head(names), src), tnames, null), acc));
  }
}

/** `xa-ref-lower-lams` over the `(binder . predicates)` levels of one resolved alias. */
export function xaRefLowerLvs(lvs: unknown, tnames: unknown, acc: unknown): unknown {
  if ((lvs === null)) {
    return reverse(acc);
  } else {
    return xaRefLowerLvs(tail(lvs), tnames, cons(cons(head(head(lvs)), xaRefLamEval(tail(head(lvs)), null, tnames, null, null, null)), acc));
  }
}

/**
 * The record alias table with the field spec predicates of every record lowered up front, as `xa-ref-lower-lams` lowers
 * a refined alias's, a generic alias's under its own type parameters. The lambda pass synthesizes a `let`, `bind` or
 * `lambda` binder's record check from this table and never walks that check again, so `(let (((z Even) p)) t)` or a
 * refined `lambda` in a record alias's field spec waived `Even` on such a binder. The definition contracts read the
 * table as written: the lambda pass walks them afterwards. A record alias's predicates name no record alias and no
 * container alias that reaches one (`xa-ref-chk-rec-self`), so `rtab1`, the lowered refined aliases with the lowered
 * container alias table (`xa-ref-lower-ctab`), is all they need: lowered without the container table, a field spec's
 * `(let (((v Evens) ...)) t)` checked no element of `v`.
 */
export function xaRefLowerRatab(ks: unknown, ratab: unknown, rtab1: unknown, tnames: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const e = xaSbGetVal(head(ks), ratab);
    return xaRefLowerRatab(tail(ks), ratab, rtab1, tnames, xaAvlPut(
      head(ks),
      (al_truthy(xaRecTypeP(e)) ? xaRefLowerRec(e, rtab1, tnames, null) : ((al_truthy(xaRecPaliasP(e)) && al_truthy(xaRecTypeP(nth(2n, e)))) ? [nth(0n, e), nth(1n, e), xaRefLowerRec(nth(2n, e), rtab1, tnames, xaStrListToAvl(nth(1n, e), null))] : e)),
      acc
    ));
  }
}

/**
 * A record or container type with every refinement spec among its field and element types, at any depth and under
 * `(? ...)`, lowered by the lambda pass under the spec's own scope; every other type is kept as it is (`xa-rec-strip-ref`
 * shape).
 */
export function xaRefLowerRec(typ: unknown, rtab: unknown, tnames: unknown, tps: unknown): unknown {
  const uw = xaRefUnwrapOpt(typ, 0n);
  return xaRefRewrapOpt(xaRefLowerRecCore(head(uw), rtab, tnames, tps), tail(uw));
}

/**
 * `xa-ref-lower-rec` of a type with its `(? ...)` wrappers already peeled: a record's field types and a container's
 * type arguments are lowered in turn, so a spec inside `(:v (vec (i64 p (let (((z Even) p)) t))))` is lowered too
 * (left as written, a `let` or `lambda` binder typed with such a record alias waived `Even`).
 */
export function xaRefLowerRecCore(typ: unknown, rtab: unknown, tnames: unknown, tps: unknown): unknown {
  if (al_truthy(xaRecTypeP(typ))) {
    return cons(head(typ), xaRefLowerRecItems(tail(typ), rtab, tnames, tps, null));
  } else if ((!(xaRefCtrParts(typ, tnames) === null))) {
    return cons(head(typ), xaRefLowerRecList(tail(typ), rtab, tnames, tps, null));
  } else if (al_equal(xaRefSpecKind(typ, tnames, tps), 2n)) {
    return cons(head(typ), cons(nth(1n, typ), xaRefLamEval(tail(tail(typ)), rtab, tnames, tps, null, null)));
  } else {
    return typ;
  }
}

/** `xa-ref-lower-rec` over each type argument of a container annotation (a length index is kept as it is). */
export function xaRefLowerRecList(xs: unknown, rtab: unknown, tnames: unknown, tps: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return xaRevPrepend(acc, xs);
  } else {
    return xaRefLowerRecList(tail(xs), rtab, tnames, tps, cons(xaRefLowerRec(head(xs), rtab, tnames, tps), acc));
  }
}

/** Lowers the field types of a record form's items (`(:k T)`, `(:k :opt T)`), keeping `&open` and its row. */
export function xaRefLowerRecItems(items: unknown, rtab: unknown, tnames: unknown, tps: unknown, acc: unknown): unknown {
  if ((pairp(items) === null)) {
    return xaRevPrepend(acc, items);
  } else if (al_truthy(xaRecSymIsP(head(items), "&open"))) {
    return xaRevPrepend(acc, items);
  } else if ((pairp(head(items)) &&
    al_truthy(xaAsmProperListP(head(items))) &&
    al_equal(xaListLen(head(items)), 2n))) {
    return xaRefLowerRecItems(tail(items), rtab, tnames, tps, cons([head(head(items)), xaRefLowerRec(nth(1n, head(items)), rtab, tnames, tps)], acc));
  } else if ((pairp(head(items)) &&
    al_truthy(xaAsmProperListP(head(items))) &&
    al_equal(xaListLen(head(items)), 3n))) {
    return xaRefLowerRecItems(tail(items), rtab, tnames, tps, cons(
      [head(head(items)), nth(1n, head(items)), xaRefLowerRec(nth(2n, head(items)), rtab, tnames, tps)],
      acc
    ));
  } else {
    return xaRefLowerRecItems(tail(items), rtab, tnames, tps, cons(head(items), acc));
  }
}

/**
 * Audits the field specs of every record alias declaration under the alias's own scope, as alien-eval walks its
 * declarations (`xae-t12-sc-push-decl`): each refined `let`, `bind` or `lambda` nested in them takes the hygiene and
 * type-parameter checks (`xa-ref-hy-walk`), so `(type (R a) (record (:k (i64 p (let (((b (i64 a (> a 0))) p)) t)))))`
 * fails at its declaration, as the same spec in a generic definition does, and not only where `(R (list i64))` expands
 * it. `tn` carries no record alias table, so a field naming another record alias is left to that alias's own audit.
 */
export function xaRefChkRecDecls(forms: unknown, rtab: unknown, tn: unknown): unknown {
  if ((forms === null)) {
    return true;
  } else if (al_truthy(xaRefRecAliasFormP(head(forms)))) {
    const _w = xaRefHyWalk(xaRefHyPushSpec(nth(2n, head(forms)), cons(null, xaRefHdrTpset(nth(1n, head(forms)))), tn, null), rtab, tn);
    return xaRefChkRecDecls(tail(forms), rtab, tn);
  } else {
    return xaRefChkRecDecls(tail(forms), rtab, tn);
  }
}

/**
 * Rejects an exported refined alias whose predicate reaches a name its module keeps private. The predicate is
 * expanded at every use site, and code outside the module may not name a non-exported symbol, so exporting `Even`
 * over a `def-` helper `even-p` compiled yet left `geo/Even` unusable everywhere outside `geo`. An exported record or
 * container alias takes the same check over the field and element specs its uses expand (`xa-ref-chk-exported-recs`).
 */
export function xaRefChkExported(forms: unknown, names: unknown, rtab: unknown, tn: unknown): unknown {
  const pm = nth(1n, xaModFindPrivmeta(forms, null, null, null, null));
  if ((pm === null)) {
    return true;
  } else {
    return (
      al_truthy(xaRefChkExportedLoop(names, rtab, pm))
        ? xaRefChkExportedRecs(forms, rtab, tn, pm)
        : null
    );
  }
}

/** Worker of `xa-ref-chk-exported` over the unit's alias names; a top-level or private alias is exempt. */
export function xaRefChkExportedLoop(names: unknown, rtab: unknown, pm: unknown): unknown {
  if ((names === null)) {
    return true;
  } else {
    const nm = stringDowncase(head(names));
    const sl = xaModLastSlash(nm, 0n, -1n);
    const hit = (
      ((sl < 0n) || (!(xaModPrivHit(nm, pm) === null)))
        ? null
        : xaRefPrivHit([xaSbGetVal(head(names), rtab)], pm)
    );
    if ((hit === null)) {
      return xaRefChkExportedLoop(tail(names), rtab, pm);
    } else {
      return xaRefExportedErr(nm, hit);
    }
  }
}

/** Raises the diagnostic for exported alias `nm` reaching the private `(name . module)` symbol `hit`. */
export function xaRefExportedErr(nm: unknown, hit: unknown): unknown {
  const pn = head(hit);
  const psl = xaModLastSlash(pn, 0n, -1n);
  const mem = ((psl < 0n) ? pn : al_sub(pn, (psl + 1n), al_len(pn)));
  throw new Error(("Module error: exported refined type alias " + (nm + (" calls private symbol " + (mem + (" of module " + (tail(hit) + ("; export " + (mem + " or keep the alias private")))))))));
}

/**
 * Rejects an exported record alias or container alias whose field or element specs reach a name its module keeps private
 * (`xa-ref-rec-reach`), as `xa-ref-chk-exported-loop` rejects a refined alias: every use outside the module expands
 * them, so `(type Cfg (record (:port (i64 p (pos-p p)))))` over a `def-` helper `pos-p` failed "symbol pos-p is not
 * exported" in every single-unit build while `--xao-cache` and alien-eval called the private helper from outside the
 * module, and an exported `(type Evens (vec PrivEven))` or `(:v (vec PrivEven))` field went unaudited.
 */
export function xaRefChkExportedRecs(forms: unknown, rtab: unknown, tn: unknown, pm: unknown): unknown {
  if ((forms === null)) {
    return true;
  } else if ((al_truthy(xaRefRecAliasFormP(head(forms))) || al_truthy(xaRefCtrAliasFormP(head(forms), rtab)))) {
    const f = head(forms);
    const nm = xaRefTypeFormName(nth(1n, f));
    const hit = (
      ((xaModLastSlash(nm, 0n, -1n) < 0n) || (!(xaModPrivHit(nm, pm) === null)))
        ? null
        : xaRefPrivHit(xaRefRecReach([nth(2n, f)], null, rtab, tn, xaRefHdrTpset(nth(1n, f)), null, 0n), pm)
    );
    if ((hit === null)) {
      return xaRefChkExportedRecs(tail(forms), rtab, tn, pm);
    } else {
      return xaRefExportedErr(nm, hit);
    }
  } else {
    return xaRefChkExportedRecs(tail(forms), rtab, tn, pm);
  }
}

/** True for a `(type Name T)` declaration of a container alias the table of `rtab` keeps (`xa-ref-collect-ctr-aliases`). */
export function xaRefCtrAliasFormP(f: unknown, rtab: unknown): unknown {
  return (
    pairp(f)
      ? (
        symbolp(head(f))
          ? (
            al_equal(xaRefLow2(head(f)), "type")
              ? (
                al_truthy(xaAsmProperListP(f))
                  ? (
                    al_equal(xaListLen(f), 3n) &&
                    (
                      symbolp(nth(1n, f)) &&
                      (
                        al_bool((!(nth(1n, f) === null))) &&
                        al_bool((!(xaSbGetVal(xaRefLow(nth(1n, f)), xaSbGetVal(" ?ctralias", rtab)) === null)))
                      )
                    )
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
 * The code a record or container type's check expands, as a list of predicate trees: the predicates of each refinement
 * spec among its field, key and element types plus the levels of its refined alias base, the levels of each refined
 * alias field type, and those of every record alias (`xa-rec-refine-target`) and container alias a field or element
 * names, each alias expanded once (at most 512 steps); a container's key and element types are read in turn.
 */
export function xaRefRecReach(todo: unknown, seen: unknown, rtab: unknown, tn: unknown, tps: unknown, acc: unknown, n: unknown): unknown {
  if (((todo === null) || (n > 512n))) {
    return acc;
  } else {
    const u = head(xaRefUnwrapOpt(head(todo), 0n));
    const rt = (al_truthy(xaRecTypeP(u)) ? null : xaRecRefineTarget(u, xaSbGetVal(" ?recalias", rtab)));
    const key = xaRefLow2((pairp(u) ? head(u) : u));
    const ct = (
      ((!(rt === null)) || (symbolp(u) === null) || (!(xaSbHasP(key, tps) === null)))
        ? null
        : xaSbGetVal(key, xaSbGetVal(" ?ctralias", rtab))
    );
    if ((al_truthy(xaRecTypeP(u)) || (!(xaRefCtrElems(u, tn) === null)))) {
      return xaRefRecReach(xaAppendFast(xaRefTypeKids(u, tn), tail(todo)), seen, rtab, tn, tps, acc, (n + 1n));
    } else if ((((!(rt === null)) || (!(ct === null))) && (!(xaSbHasP(key, seen) === null)))) {
      return xaRefRecReach(tail(todo), seen, rtab, tn, tps, acc, (n + 1n));
    } else if ((!(rt === null))) {
      return xaRefRecReach(xaAppendFast(xaRefRecLeaves([rt], null), tail(todo)), xaAvlPut(key, true, seen), rtab, tn, tps, acc, (n + 1n));
    } else if ((!(ct === null))) {
      return xaRefRecReach(cons(ct, tail(todo)), xaAvlPut(key, true, seen), rtab, tn, tps, acc, (n + 1n));
    } else if (al_equal(xaRefSpecKind(u, tn, tps), 2n)) {
      return xaRefRecReach(tail(todo), seen, rtab, tn, tps, cons(tail(tail(u)), cons(xaSbGetVal(key, rtab), acc)), (n + 1n));
    } else if ((symbolp(u) && (!(u === null)))) {
      return xaRefRecReach(tail(todo), seen, rtab, tn, tps, cons(xaSbGetVal(key, rtab), acc), (n + 1n));
    } else {
      return xaRefRecReach(tail(todo), seen, rtab, tn, tps, acc, (n + 1n));
    }
  }
}

/** First symbol of a tree that the module privacy map marks private, as its `(name . module)` hit, or nil. */
export function xaRefPrivHit(stk: unknown, pm: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    if (pairp(x)) {
      return xaRefPrivHit(cons(head(x), cons(tail(x), tail(stk))), pm);
    } else if ((symbolp(x) && (!(x === null)) && (!(xaModPrivHit(xaRefLow(x), pm) === null)))) {
      return xaModPrivHit(xaRefLow(x), pm);
    } else {
      return xaRefPrivHit(tail(stk), pm);
    }
  }
}

/**
 * `xa-ref-desugar` seeded with the sibling interface metas `ifm`, so an alias refined in another compilation unit
 * keeps its predicate here; a unit with foreign refinement marks always runs the pass, which also validates them.
 * Top-level forms are rewritten with the plain tables (`xa-ref-rw-top`); the lambda pass then reads the record aliases
 * with their field specs lowered and the record alias table in its type names (`xa-ref-build-tabs`), for the use-site
 * walk of those field specs (`xa-ref-hy-push-recal`).
 */
export function xaRefDesugarIf(forms: unknown, ifm: unknown): unknown {
  const ft = xaRefForeignTabs(ifm, null, null);
  if (((head(ft) === null) && (tail(ft) === null) && (xaRefNeedsP(forms) === null))) {
    return forms;
  } else {
    const bt = xaRefBuildTabs(forms, ft, xaRefForeignTnames(ifm, null));
    const top = xaRefRwTop(forms, nth(0n, bt), nth(1n, bt), null);
    return xaMpatRefMark(xaRefCtrAddHelpers(xaRefRwLams(top, nth(2n, bt), nth(3n, bt), null)), nth(0n, bt));
  }
}

/**
 * True for the field-spec tail shapes `xa-mac-validate-fields` accepts: nothing, or exactly one refinement
 * predicate.
 */
export function xaRefFieldTailOkP(tl: unknown): unknown {
  return (al_bool((tl === null)) || (pairp(tl) && (al_bool((tail(tl) === null)) && pairp(head(tl)))));
}

/**
 * Constructor parameter of one field spec, carrying the field invariant as an inline refinement so the
 * generated `make-<T>` gets a `requires` for every refined field.
 */
export function xaRefMkParam(sp: unknown): unknown {
  if (((pairp(sp) && pairp(tail(sp))) === null)) {
    return xaMacFieldName(sp);
  } else if ((xaAirVParamFacts(sp) === null)) {
    return [head(sp), nth(1n, sp)];
  } else {
    return [head(sp), nth(1n, sp), xaAirVParamFacts(sp)];
  }
}

/**
 * Accessor return annotation of one field spec: a refined field returns `(T pred)`, which the contract lowering
 * turns into an `ensures` over `result`.
 */
export function xaRefAccRet(sp: unknown): unknown {
  const p = xaAirVParamFacts(sp);
  if ((p === null)) {
    return nth(1n, sp);
  } else {
    return [nth(1n, sp), xaRefBindPred(p, head(sp), sym("result"))];
  }
}

/**
 * Updater value parameter of one field spec: a refined field gives `<T>-with-<field>` a `requires` on the new
 * value under the updater's own binder name.
 */
export function xaRefUpdParam(sp: unknown, vsym: unknown): unknown {
  const p = xaAirVParamFacts(sp);
  if ((p === null)) {
    return [vsym, nth(1n, sp)];
  } else {
    return [vsym, nth(1n, sp), xaRefBindPred(p, head(sp), vsym)];
  }
}

/** Declared type name inside a `"struct:<name>"` tag, the spelling the encapsulation diagnostic names. */
export function xaRefTypeNm(v: unknown): unknown {
  if ((stringp(v) && (al_len(v) >= 7n) && al_truthy(stringEqAt(v, 0n, "struct:")))) {
    return al_sub(v, 7n, al_len(v));
  } else {
    return v;
  }
}

/**
 * Rejects `vec-set` / `put` into a declared struct or ADT value, sealing the forgery hole that let a write
 * build a value of a declared type that its constructor would never produce. No caller is exempt: the
 * generated updater rebuilds the value through its constructor op instead of storing into it.
 */
export function xaRefVecsetSeal(hn: unknown, name: unknown): unknown {
  throw new Error(("Type error: " + (hn + (" cannot mutate or forge struct/ADT value of type " + (name + ("; use constructor or " + (name + "-with-<field>")))))));
}

/** Declared struct or ADT name of one closed-union member, or nil when the member names no declared type. */
export function xaRefUnionMemNm(m: unknown, st0: unknown): unknown {
  const nm = ((stringp(m) && al_truthy(xaRefPrefixP(m, "struct:"))) ? al_sub(m, 7n, al_len(m)) : ((pairp(m) && al_equal(head(m), "g") && stringp(nth(1n, m))) ? nth(1n, m) : null));
  if (((nm === null) || (xaSbGetVal((" ?typmeta:" + nm), st0) === null))) {
    return null;
  } else {
    return nm;
  }
}

/** Node budget of the write-seal type walk, so a pathological type code can never make the seal loop. */
export function xaRefSealLim(): unknown {
  return 4096n;
}

/**
 * Direct children of a union-shaped type code: the member list of a closed union `("or" (m ...))`, both
 * sides of the two-sided join `("u" t1 t2)` that `pfold` and friends build, and the inner type of a
 * nullable `("?" t)`. Nil for every other type code, which the struct and ADT paths own.
 */
export function xaRefUnionParts(t0: unknown): unknown {
  if ((pairp(t0) === null)) {
    return null;
  } else if ((al_equal(head(t0), "or") && pairp(tail(t0)) && pairp(nth(1n, t0)))) {
    return nth(1n, t0);
  } else if ((al_equal(head(t0), "u") && pairp(tail(t0)))) {
    return tail(t0);
  } else if ((al_equal(head(t0), "?") && pairp(tail(t0)))) {
    return tail(t0);
  } else {
    return null;
  }
}

/**
 * Seals the first declared struct or ADT reachable through the union wrappers of a written type, opening
 * `("or" ...)`, `("u" t1 t2)` and `("?" ...)` as it goes. A worklist rather than recursion, so a union
 * nested inside a union (a `pfold` accumulator joined with an optional, say) is opened to the same depth.
 */
export function xaRefVecsetSealStk(stk: unknown, hn: unknown, st0: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else if ((n > xaRefSealLim())) {
    return true;
  } else {
    const m = head(stk);
    const nm = xaRefUnionMemNm(m, st0);
    if ((nm === null)) {
      return xaRefVecsetSealStk(xaAppendFast(xaRefUnionParts(m), tail(stk)), hn, st0, (n + 1n));
    } else {
      return xaRefVecsetSeal(hn, nm);
    }
  }
}

/** Union entry point of the write seal; a non-union type is left to the struct and ADT paths. */
export function xaRefVecsetOrSeal(hn: unknown, t0: unknown, st0: unknown): unknown {
  return xaRefVecsetSealStk(xaRefUnionParts(t0), hn, st0, 0n);
}

/**
 * Resolves one `!e` token of an alias body against the substitution map, returning the effect argument the
 * instantiation bound to it, or the token unchanged when the alias does not parameterize it.
 */
export function xaTaSubEffTok(x: unknown, submap: unknown): unknown {
  if ((symbolp(x) === null)) {
    return x;
  } else {
    const hit = xaAvlGet(stringDowncase(al_str(x)), submap);
    if ((hit === null)) {
      return x;
    } else {
      return tail(hit);
    }
  }
}

/**
 * Substitutes effect arguments into every item of an `(!c1 !e ...)` effect list, splicing a list-valued
 * argument in place and dropping `!pure` (the empty effect), which may not appear inside an effect list.
 */
export function xaTaSubEffList(xs: unknown, submap: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else {
    const v = xaTaSubEffTok(head(xs), submap);
    if ((v === null)) {
      return xaTaSubEffList(tail(xs), submap, acc);
    } else if ((symbolp(v) && al_equal(stringDowncase(al_str(v)), "!pure"))) {
      return xaTaSubEffList(tail(xs), submap, acc);
    } else if ((pairp(v) && al_truthy(xaAsmProperListP(v)))) {
      return xaTaSubEffList(tail(xs), submap, xaRevPrepend(v, acc));
    } else {
      return xaTaSubEffList(tail(xs), submap, cons(v, acc));
    }
  }
}

/**
 * Substitutes the instantiated effect arguments into the `eff` slot of a `(fn (A ...) R eff)` inside a type
 * alias body, so `(type (Handler !e) (fn (i64) i64 !e))` expands to `(fn (i64) i64 !pure)` at `(Handler !pure)`
 * and to `(fn (i64) i64 !io)` at `(Handler !io)`. Without it the alias leaves an out-of-scope `!e` behind,
 * which both rejects legitimate parameters and silently casts an effectful callback to a pure one.
 */
export function xaTaSubEff(eff: unknown, submap: unknown): unknown {
  if ((submap === null)) {
    return eff;
  } else {
    const r = (symbolp(eff) ? xaTaSubEffTok(eff, submap) : ((pairp(eff) && al_truthy(xaAsmProperListP(eff))) ? (() => {
      const l = xaTaSubEffList(eff, submap, null);
      if ((l === null)) {
        return sym("!pure");
      } else {
        return l;
      }
    })() : eff));
    if (al_truthy(xaFnEffSyntaxP(r))) {
      return r;
    } else {
      throw new Error("Type error: a type alias effect parameter needs an effect argument");
    }
  }
}

/**
 * Fast pre-scan checking whether an expression tree contains any `__xa_contract_assert` or `__xa_contract_check`
 * marker. The worklist holds element forms only, so a list tail such as the `(quasiquote ...)` of
 * `(list quasiquote (let ...))` is never read as a form and skipped with the marker inside it.
 */
export function xaRefHasAssertP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((pairp(head(stk)) === null)) {
    return xaRefHasAssertP(tail(stk));
  } else {
    const x = head(stk);
    const rem = tail(stk);
    const hd = head(x);
    if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("quasiquote")))) {
      return xaRefHasAssertP(rem);
    } else if ((al_eq(hd, sym("__xa_contract_assert")) || al_eq(hd, sym("__xa_contract_check")))) {
      return true;
    } else if ((symbolp(hd) && (!(hd === null)) && (xaRefLamHeadKind(hd) === 1n))) {
      return xaRefHasAssertP(rem);
    } else {
      const rem1 = xaRefLamPushSpine(tail(x), rem);
      return xaRefHasAssertP((pairp(hd) ? cons(hd, rem1) : rem1));
    }
  }
}

/**
 * Explicit-stack post-order walk lowering every `(__xa_contract_assert pred msg)` marker to an active
 * `(if pred nil (__xa_contract_fail msg))` check when `check-p` is non-nil, or erasing it to `nil` otherwise, and
 * every `__xa_contract_check` write-check marker through `xa-ref-lower-check`. `elem` marks an element form: only one
 * is a quoted datum or a marker, never a list tail.
 */
export function xaRefLowerAssertEv(x: unknown, checkP: unknown, elem: unknown, kstk: unknown): unknown {
  if ((pairp(x) === null)) {
    return xaRefLowerAssertCont(x, checkP, kstk);
  } else if ((al_truthy(elem) &&
    symbolp(head(x)) &&
    al_truthy(xaStrIn(xaRefLow(head(x)), "quote", "quasiquote")))) {
    return xaRefLowerAssertCont(x, checkP, kstk);
  } else {
    return xaRefLowerAssertEv(head(x), checkP, true, cons([0n, tail(x), elem], kstk));
  }
}

/**
 * Continuation machine of `xa-ref-lower-assert-ev`, rewriting completed `__xa_contract_assert` and
 * `__xa_contract_check` element nodes.
 */
export function xaRefLowerAssertCont(val: unknown, checkP: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    if (al_equal(head(fr), 0n)) {
      return xaRefLowerAssertEv(nth(1n, fr), checkP, null, cons([1n, val, nth(2n, fr)], rem));
    } else {
      const node = cons(nth(1n, fr), val);
      const out = ((al_truthy(nth(2n, fr)) &&
        symbolp(head(node)) &&
        al_equal(al_str(head(node)), "__xa_contract_assert") &&
        pairp(tail(node)) &&
        pairp(tail(tail(node)))) ? (
        al_truthy(checkP)
          ? [sym("if"), nth(1n, node), null, [sym("__xa_contract_fail"), nth(2n, node)]]
          : null
      ) : ((al_truthy(nth(2n, fr)) &&
        symbolp(head(node)) &&
        al_equal(al_str(head(node)), "__xa_contract_check") &&
        al_truthy(xaAsmProperListP(node)) &&
        al_equal(xaListLen(node), 5n)) ? xaRefLowerCheck(node, checkP) : node));
      return xaRefLowerAssertCont(out, checkP, rem);
    }
  }
}

/**
 * Lowers one `(__xa_contract_check expr var pred msg)` write-check marker: under `--check-contracts` the value is
 * bound once to `var` and returned only when `pred` holds, otherwise the marker erases to `expr` itself.
 */
export function xaRefLowerCheck(node: unknown, checkP: unknown): unknown {
  if (al_truthy(checkP)) {
    return [
      sym("let"),
      [[nth(2n, node), nth(1n, node)]],
      [sym("if"), nth(3n, node), nth(2n, node), [sym("__xa_contract_fail"), nth(4n, node)]]
    ];
  } else {
    return nth(1n, node);
  }
}

/** Entry point lowering `__xa_contract_assert` markers inside `x` only when the fast pre-scan finds one. */
export function xaRefLowerAsserts(x: unknown, checkP: unknown): unknown {
  if (al_truthy(xaRefHasAssertP([x]))) {
    return xaRefLowerAssertEv(x, checkP, true, null);
  } else {
    return x;
  }
}

/**
 * `xa-ref-lower-asserts` over each expression of a contract clause list (`requires`, `ensures`, `decreases` and the
 * inline parameter and return refinements folded into them), in order. A refined typed `let` or `bind` inside a
 * contract, or inside an alias predicate a contract carries, leaves its marker there: lowering only the body spliced
 * the bare marker into every `--check-contracts` build ("Unbound variable: __xa_contract_assert").
 */
export function xaRefLowerAssertList(xs: unknown, checkP: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return xaRevPrepend(acc, xs);
  } else {
    return xaRefLowerAssertList(tail(xs), checkP, cons(xaRefLowerAsserts(head(xs), checkP), acc));
  }
}

/** Parses a decimal non-negative integer string `s` starting at `idx`, returning the integer value. */
export function xaParseUintStr(s: unknown, idx: unknown, acc: unknown): unknown {
  if ((idx >= al_len(s))) {
    return acc;
  } else {
    const c = (charCode(al_sub(s, idx, (idx + 1n))) - 48n);
    if (((c >= 0n) && (c <= 9n))) {
      return xaParseUintStr(s, (idx + 1n), ((acc * 10n) + c));
    } else {
      return acc;
    }
  }
}

