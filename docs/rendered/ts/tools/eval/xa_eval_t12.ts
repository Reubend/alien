// [Alien pure view (ts) | 273 fns, 0 structs | 2 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Recognizes the reader's spelling of a singleton symbol literal type: `'ok` arrives as `(quote ok)`. */
export function xaeT12QuoteTypeP(texpr: unknown): boolean {
  return (
    pairp(texpr) &&
    (
      symbolp(head(texpr)) &&
      (
        al_bool((!(head(texpr) === null))) &&
        (
          al_equal(stringDowncase(al_str(head(texpr))), "quote") &&
          (pairp(tail(texpr)) && al_bool((tail(tail(texpr)) === null)))
        )
      )
    )
  );
}

/**
 * Lowercase payload name of a singleton type, or nil when the quoted payload cannot inhabit one
 * (a list, string, number, or the reserved nil/t/_ spellings).
 */
export function xaeT12SingletonName(texpr: unknown): unknown {
  const p = head(tail(texpr));
  if ((symbolp(p) && (!(p === null)))) {
    const low = stringDowncase(al_str(p));
    if ((al_equal(low, "nil") || al_equal(low, "t") || al_equal(low, "_"))) {
      return null;
    } else {
      return low;
    }
  } else {
    return null;
  }
}

/** Validates a singleton symbol literal type, returning its lowercase name and rejecting every other payload. */
export function xaeT12ChkSingleton(texpr: unknown): unknown {
  const low = xaeT12SingletonName(texpr);
  if ((low === null)) {
    return xaeRaise(("Type error: invalid singleton symbol literal type " + xaeFormatSexp(texpr) + " (only a plain symbol inhabits a singleton)"));
  } else {
    return low;
  }
}

/** Runtime descriptor of a validated singleton symbol literal type. */
export function xaeT12SingletonPt(texpr: unknown): string {
  return ("sym:" + xaeT12ChkSingleton(texpr));
}

/** Guard for a `sym:<name>` descriptor: only that one symbol inhabits it (symbols are case-insensitive). */
export function xaeT12SingletonOkP(pt: string, v: unknown): boolean {
  return (
    symbolp(v) &&
    (al_bool((!(v === null))) && al_equal(stringDowncase(al_str(v)), al_sub(pt, 4n, al_len(pt))))
  );
}

/** Recognizes a length-variable vector descriptor `xlen:<head>:<var>`, built for `(f64-vec N)` with a symbolic N. */
export function xaeT12LenvarPtP(pt: unknown): boolean {
  return (stringp(pt) ? xaeStrPfxP(pt, "xlen:") : null);
}

/** Container head name of a length-variable descriptor (`vec`, `f64-vec`, `u8-vec`, ...). */
export function xaeT12LenvarHead(pt: string): string {
  return al_sub(pt, 5n, stringFind(pt, ":", 5n));
}

/** Length-variable name carried by a length-variable descriptor. */
export function xaeT12LenvarVar(pt: string): string {
  return al_sub(pt, al_wrap((stringFind(pt, ":", 5n) + 1n)), al_len(pt));
}

/** Readable spelling of a length-indexed vector type for guard diagnostics. */
export function xaeT12LenvarName(pt: string): string {
  return ("(" + xaeT12LenvarHead(pt) + " " + xaeT12LenvarVar(pt) + ")");
}

/** Descriptor prefix a resolved concrete length uses, per length-indexed family. */
export function xaeT12LenPfx(hd: string): string {
  if (al_equal(hd, "vec")) {
    return "vecn:";
  } else {
    return xaeTypedVecPfx(hd);
  }
}

/** Builds the erased length-variable descriptor for one length-indexed container head. */
export function xaeT12LenvarPt(hd: string, x: unknown): string {
  return ("xlen:" + hd + ":" + stringDowncase(al_str(x)));
}

/**
 * True for a length index spelled as a header type variable rather than an integer literal: a plain symbol that
 * is not a builtin type name, so `(vec i64 str)` keeps reporting its own arity error.
 */
export function xaeT12LenSymP(x: unknown): boolean {
  return (
    symbolp(x) &&
    (
      al_bool((!(x === null))) &&
      (
        al_bool((!(al_eq(x, true)))) &&
        (al_bool((!al_truthy(xaeSymBangP(x)))) && al_bool((!al_truthy(xaeKnownTypeSymP(x)))))
      )
    )
  );
}

/** Rejects a symbolic length index that no enclosing generic header declares, so a typo never erases silently. */
export function xaeT12ChkLenvarScope(x: unknown, tpset: unknown, texpr: unknown): unknown {
  if ((al_truthy(xaeT12LenSymP(x)) && (!(al_truthy(xaeLrTpP(tpset, stringDowncase(al_str(x)))))))) {
    return xaeRaise(("Type error: undeclared length variable " + stringDowncase(al_str(x)) + " in " + xaeFormatSexp(texpr)));
  } else {
    return true;
  }
}

/** Element count of any length-indexed container value, or -1 when the value carries no length. */
export function xaeT12ValLen(v: unknown): bigint {
  if ((v instanceof Float64Array)) {
    return al_len(v);
  } else if (Array.isArray(v)) {
    return al_len(v);
  } else if ((v instanceof Float32Array)) {
    return al_len(v);
  } else if ((v instanceof Int32Array)) {
    return al_len(v);
  } else if ((v instanceof Uint8Array)) {
    return al_len(v);
  } else if (al_truthy(xaePlainVecP(v))) {
    return al_len(v);
  } else {
    return -1n;
  }
}

/** True when any parameter descriptor carries a length variable; the only case the entry equality check runs. */
export function xaeT12AnyLenvarP(pts: unknown): boolean {
  return (pairp(pts) ? al_or(xaeT12LenvarPtP(head(pts)), () => xaeT12AnyLenvarP(tail(pts))) : null);
}

/** Length bound to a length variable by the first parameter annotated with it, or -1 when none supplies one. */
export function xaeT12LookupLenvar(var_: string, pts: unknown, vals: unknown): bigint {
  if (((pts === null) || (vals === null))) {
    return -1n;
  } else if ((al_truthy(xaeT12LenvarPtP(head(pts))) && al_equal(xaeT12LenvarVar(head(pts)), var_))) {
    return xaeT12ValLen(head(vals));
  } else {
    return xaeT12LookupLenvar(var_, tail(pts), tail(vals));
  }
}

/** Walks the parameter descriptors once, trapping as soon as two parameters sharing a length variable disagree. */
export function xaeT12LenvarLoop(pts: unknown, vals: unknown, seen: unknown, cname: string): unknown {
  if (((pts === null) || (vals === null))) {
    return true;
  } else if ((!al_truthy(xaeT12LenvarPtP(head(pts))))) {
    return xaeT12LenvarLoop(tail(pts), tail(vals), seen, cname);
  } else {
    const var_ = xaeT12LenvarVar(head(pts));
    const l = xaeT12ValLen(head(vals));
    const prev = (seen.get(var_) ?? null);
    if ((l < 0n)) {
      return xaeT12LenvarLoop(tail(pts), tail(vals), seen, cname);
    } else if ((prev === null)) {
      return xaeT12LenvarLoop(tail(pts), tail(vals), mapPut(seen, var_, l), cname);
    } else if (al_equal(prev, l)) {
      return xaeT12LenvarLoop(tail(pts), tail(vals), seen, cname);
    } else {
      return xaeRaise(("Type error: length variable " + var_ + " in " + cname + ": expected " + al_str(prev) + ", got " + al_str(l)));
    }
  }
}

/** Entry guard enforcing that every parameter annotated with one length variable has the same length. */
export function xaeT12CheckLenvars(pts: unknown, vals: unknown, cname: string): unknown {
  if (al_truthy(xaeT12AnyLenvarP(pts))) {
    return xaeT12LenvarLoop(pts, vals, new Map(), cname);
  } else {
    return true;
  }
}

/**
 * Resolves a `-> (f64-vec N)` return descriptor against the call's actual argument lengths so the exit guard
 * checks exactly the length the entry guard bound; every other return descriptor passes through untouched.
 */
export function xaeT12RtLenvar(rt: unknown, pts: unknown, vals: unknown): unknown {
  if ((!al_truthy(xaeT12LenvarPtP(rt)))) {
    return rt;
  } else {
    const hd = xaeT12LenvarHead(rt);
    const l = xaeT12LookupLenvar(xaeT12LenvarVar(rt), pts, vals);
    if ((l < 0n)) {
      return hd;
    } else {
      return (xaeT12LenPfx(hd) + al_str(l));
    }
  }
}

/** Heads that already spell a parameterized constructor or a quoted singleton, so they never base a refinement. */
export function xaeT12RefineBadHeadP(s: string): boolean {
  return al_or(
    xaeBuiltinTypeCtorP(s),
    () => al_or(
      xaeTypedVecHeadP(s),
      () => (al_equal(s, "quote") || (al_equal(s, "record") || al_equal(s, "!record")))
    )
  );
}

/** True when every element of a proper list is a pair, the shape each refinement predicate must have. */
export function xaeT12AllPairsP(xs: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if ((!pairp(head(xs)))) {
    return null;
  } else {
    return xaeT12AllPairsP(tail(xs));
  }
}

/** True for a usable refinement binder: a non-nil symbol that is not the reserved nil/t/_ spelling. */
export function xaeT12BinderP(b: unknown): boolean {
  return (
    symbolp(b)
      ? (
        (!(b === null))
          ? (() => {
            const s = stringDowncase(al_str(b));
            return (
              al_bool((!(al_equal(s, "t")))) &&
              (al_bool((!(al_equal(s, "_")))) && al_bool((!(al_equal(s, "nil")))))
            );
          })()
          : null
      )
      : null
  );
}

/** Shape-only refinement test for the `!`-annotation pre-pass, which has no declaration scope to consult. */
export function xaeT12RefineShapeP(texpr: unknown): boolean {
  return (
    pairp(texpr)
      ? (
        (xaeProperListLenLoop(texpr, 0n) >= 3n)
          ? (
            symbolp(head(texpr))
              ? (
                (!(head(texpr) === null))
                  ? (
                    (!al_truthy(xaeSymBangP(head(texpr))))
                      ? (
                        (!al_truthy(xaeT12RefineBadHeadP(stringDowncase(al_str(head(texpr))))))
                          ? (al_truthy(xaeT12BinderP(head(tail(texpr)))) ? xaeT12AllPairsP(tail(tail(texpr))) : null)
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
 * True when a refinement head names a non-parameterized type: an atomic builtin, a 0-arity user type, or
 * another refinement alias.  This is what tells `(i64 p (>= p 0))` apart from `(Map2 k (list v))`.
 */
export function xaeT12RefineBaseP(hd: unknown, smap: unknown, tpset: unknown): boolean {
  const s = stringDowncase(al_str(hd));
  return (
    (!tpset.has(s))
      ? al_or(
        xaeAtomicTypeSymP(hd),
        () => (() => {
          const ar = xaeLookupTdeclArity(s, smap);
          return (al_bool((!(ar === null))) && al_bool((ar === 0n)));
        })()
      )
      : null
  );
}

/** Recognizes a Wave-T12 refinement type expression `(Base b p1 ...)` in a declaration scope. */
export function xaeT12RefineP(texpr: unknown, smap: unknown, tpset: unknown): boolean {
  return (al_truthy(xaeT12RefineShapeP(texpr)) ? xaeT12RefineBaseP(head(texpr), smap, tpset) : null);
}

/**
 * True when a refinement as WRITTEN in a scope binds a name of the scope's generic type parameters `tpset`. The guide
 * requires a binder that names no type or type parameter, and the compiler's `xa-ref-spec-kind` reads such a spec as
 * the type application it spells, so `(i64 a (even-p a))` under `(def (f a) ...)` is no refinement of `i64`. Only the
 * written annotation is tested: an alias body expanded into the scope keeps its own binder (`p` of
 * `(type Even (i64 p ...))` beside `(def (g p) ...)`).
 */
export function xaeT12BinderTpP(texpr: unknown, smap: unknown, tpset: unknown): boolean {
  return (
    al_truthy(xaeT12RefineP(texpr, smap, tpset))
      ? al_bool(tpset.has(stringDowncase(al_str(head(tail(texpr))))))
      : null
  );
}

/**
 * Rejects a written annotation whose refinement binder is a type parameter of its scope with the compiler's own
 * diagnostic for the type application it spells.
 */
export function xaeT12ChkBinderTp(texpr: unknown, smap: unknown, tpset: unknown): unknown {
  if (al_truthy(xaeT12BinderTpP(texpr, smap, tpset))) {
    return xaeT12RaiseTapp(texpr, smap);
  } else {
    return true;
  }
}

/**
 * Raises the compiler's arity diagnostic for a refinement-shaped `(Base b pred ...)` read as the type application of
 * its 0-arity base, which names a type alias (`Type alias pos ...`) or any other type (`Type i64 ...`).
 */
export function xaeT12RaiseTapp(texpr: unknown, smap: unknown): unknown {
  const b = stringDowncase(al_str(head(texpr)));
  return xaeRaise(("Type error: Type " + ((xaeLookupAlias(b, smap) === null) ? "" : "alias ") + b + " expects 0 type arguments, got " + al_str(xaeProperListLenLoop(tail(texpr), 0n))));
}

/**
 * `xae-t12-chk-binder-tp` for an annotation validated under `tpset`, which for a non-generic definition is the implicit
 * scope of every generic struct and ADT parameter (`__all_tparams`): such a name is no type parameter of the
 * definition, so the compiler reads `(i64 E (> E 0))` there as a refinement. The exact per-declaration scopes are
 * checked over the whole program by `xae-t12-sc-walk`.
 */
export function xaeT12ChkBinderTpOwn(texpr: unknown, smap: unknown, tpset: unknown): unknown {
  if ((al_truthy(xaeT12BinderTpP(texpr, smap, tpset)) &&
    (!((al_map_get_or(smap, sym("__all_tparams"), new Map())).has(stringDowncase(al_str(head(tail(texpr))))))))) {
    return xaeT12ChkBinderTp(texpr, smap, tpset);
  } else {
    return true;
  }
}

/** Substitutes a refinement binder throughout a predicate expression, leaving quoted and vector-literal data untouched. */
export function xaeT12SubstSym(e: unknown, from: string, to_2: unknown): unknown {
  if ((symbolp(e) && (!(e === null)) && al_equal(stringDowncase(al_str(e)), from))) {
    return to_2;
  } else if ((pairp(e) &&
    symbolp(head(e)) &&
    (!(head(e) === null)) &&
    al_truthy((() => {
      const hs = stringDowncase(al_str(head(e)));
      return (al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit"));
    })()))) {
    return e;
  } else if (pairp(e)) {
    return cons(xaeT12SubstSym(head(e), from, to_2), xaeT12SubstSym(tail(e), from, to_2));
  } else {
    return e;
  }
}

/**
 * True when a predicate holds a binding, clause, template or definition form outside quoted data: such a form has
 * datum, pattern, binder or type positions where a plain rename of the binder rewrites what is not a reference.
 */
export function xaeT12StructuredP(stk: unknown): boolean {
  if ((!pairp(stk))) {
    return null;
  } else {
    const x = head(stk);
    const hs = ((pairp(x) && symbolp(head(x)) && (!(head(x) === null))) ? stringDowncase(al_str(head(x))) : "");
    if ((!pairp(x))) {
      return xaeT12StructuredP(tail(stk));
    } else if ((al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit"))) {
      return xaeT12StructuredP(tail(stk));
    } else if ((al_equal(hs, "let") ||
      al_equal(hs, "let*") ||
      al_equal(hs, "par-let") ||
      al_equal(hs, "lambda") ||
      al_equal(hs, "bind") ||
      al_equal(hs, "mv-let") ||
      al_equal(hs, "case") ||
      al_equal(hs, "cond") ||
      al_equal(hs, "match") ||
      al_equal(hs, "recv-match") ||
      al_equal(hs, "quasiquote") ||
      al_equal(hs, "def") ||
      al_equal(hs, "def-") ||
      al_equal(hs, "defun") ||
      al_equal(hs, "defun-local") ||
      al_equal(hs, "defmacro"))) {
      return true;
    } else {
      return xaeT12StructuredP(xaeT12PushElems(x, tail(stk)));
    }
  }
}

/** Pushes every element of a (possibly dotted) list onto a worklist, a dotted tail as one more element. */
export function xaeT12PushElems(xs: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaeT12PushElems(tail(xs), cons(head(xs), stk));
  } else if ((xs === null)) {
    return stk;
  } else {
    return cons(xs, stk);
  }
}

/** True when a symbol named `nm` occurs anywhere in `e` (quoted data included, which only makes the test stricter). */
export function xaeT12MentionsP(e: unknown, nm: string): boolean {
  if ((symbolp(e) && (!(e === null)))) {
    return al_equal(stringDowncase(al_str(e)), nm);
  } else if (pairp(e)) {
    return al_or(xaeT12MentionsP(head(e), nm), () => xaeT12MentionsP(tail(e), nm));
  } else {
    return null;
  }
}

/**
 * Rewrites one predicate onto `to`. Renaming the binder keeps a plain call or operator predicate exactly as written
 * (and so its contract message), but two shapes bind the binder with a `let` instead, the capture-avoiding form the
 * compiler always emits: a predicate that already mentions `to` would capture the renamed binder (`(let ((x 1)) (= p
 * x))` on a parameter `x` became the tautology `(= x x)`), and a structured one would have a `case` key, a `match`
 * constructor or a type annotation renamed (`(case p ((p) t) ...)` keyed on `x` inverted the contract).
 */
export function xaeT12RebindPred(e: unknown, from: string, to_2: unknown): unknown {
  if (((symbolp(to_2) &&
      (!(to_2 === null)) &&
      (!(al_equal(from, stringDowncase(al_str(to_2))))) &&
      al_truthy(xaeT12MentionsP(e, stringDowncase(al_str(to_2))))) ||
    al_truthy(xaeT12StructuredP([e])))) {
    return [sym("let"), [[stringToSymbol(from), to_2]], e];
  } else {
    return xaeT12SubstSym(e, from, to_2);
  }
}

/** Rewrites every predicate of a refinement's predicate list onto `to`. */
export function xaeT12SubstPreds(ps: unknown, from: string, to_2: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    return xaeT12SubstPreds(tail(ps), from, to_2, cons(xaeT12RebindPred(head(ps), from, to_2), acc));
  }
}

/**
 * Head of a chain level kept inside an expanded refinement: `(__xa_t12_lvl b p ...)` holds an inner alias's
 * predicates under that alias's OWN binder `b`, as the compiler's per-level `(binder . predicates)` lists do.
 */
export function xaeT12LvlP(e: unknown): boolean {
  return (
    pairp(e) &&
    (
      symbolp(head(e)) &&
      (
        al_bool((!(head(e) === null))) &&
        (
          al_equal(stringDowncase(al_str(head(e))), "__xa_t12_lvl") &&
          (pairp(tail(e)) && (symbolp(head(tail(e))) && al_bool((!(head(tail(e)) === null)))))
        )
      )
    )
  );
}

/**
 * Merges an expanded base into one refinement: a refined base contributes its chain levels first, each under its own
 * binder, so a chained alias reads as the conjunction of the whole chain with the outermost clause last. Renaming a
 * base's predicates onto this binder put them in its scope: `(type StartsA (NonEmpty len ...))` made `NonEmpty`'s
 * `(len s)` call the checked string, trapping "Not callable" on valid data and hiding the call from the R2 check.
 */
export function xaeT12RefineMerge(eb: unknown, b: unknown, preds: unknown, smap: unknown, tpset: unknown): unknown {
  if (al_truthy(xaeT12RefineP(eb, smap, tpset))) {
    return cons(head(eb), cons(b, append(xaeT12BaseLvls(tail(tail(eb)), head(tail(eb)), null, null), preds)));
  } else {
    return cons(eb, cons(b, preds));
  }
}

/**
 * Chain levels of an expanded refined base: its own levels as they are, then its outermost predicates gathered into
 * one level under its binder `bb`.
 */
export function xaeT12BaseLvls(ps: unknown, bb: unknown, lacc: unknown, pacc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(((pacc === null) ? lacc : cons(cons(sym("__xa_t12_lvl"), cons(bb, reverse(pacc))), lacc)));
  } else if (al_truthy(xaeT12LvlP(head(ps)))) {
    return xaeT12BaseLvls(tail(ps), bb, cons(head(ps), lacc), pacc);
  } else {
    return xaeT12BaseLvls(tail(ps), bb, lacc, cons(head(ps), pacc));
  }
}

/**
 * Validates a refinement in a type position: its base must be a legal non-parameterized type, and at least one
 * predicate must be present (the shape test already requires each to be a pair).
 */
export function xaeT12ValidateRefine(texpr: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  xaeValidateTypeExpr(head(texpr), smap, tpset, effset, null, null);
  if (pairp(tail(tail(texpr)))) {
    return true;
  } else {
    return xaeRaise(("Type error: refinement " + xaeFormatSexp(texpr) + " needs at least one predicate"));
  }
}

/**
 * Module-pass check that a refinement head names a non-parameterized type, given the module rewriter's own
 * arity maps.  It is what keeps `(Pair2 k (list v))` on a two-parameter type from reading as a refinement.
 */
export function xaeT12ModRefineBaseArityP(hd: unknown, typs: unknown, aliases: unknown, modmap: unknown, tpset: unknown): boolean {
  const s = stringDowncase(al_str(hd));
  return (
    (!tpset.has(s))
      ? al_or(
        xaeAtomicTypeSymP(hd),
        () => (() => {
          const ar = xaeModLookupTypeArity(s, typs, aliases, modmap);
          return (al_bool((!(ar === null))) && al_bool((ar === 0n)));
        })()
      )
      : null
  );
}

/**
 * Same check against a module rewrite env, for the type and macro-template rewriters, the top-level types (slot 12)
 * included so a top-level refined base or two-parameter type is classified as the compiler does. The caller gates
 * this behind the cheap shape test, so the arity maps are only built for refinement-shaped nodes.
 */
export function xaeT12ModRefineBaseP(hd: unknown, tpset: unknown, env: unknown): boolean {
  return xaeT12ModRefineBaseArityP(hd, mapMerge(al_vec_get_or(env, 12n, new Map()), xaeModAllTypesMap(env)), al_at(env, 5n), al_at(env, 6n), tpset);
}

/**
 * Cheap pre-test before any alias expansion: only a refinement expression itself, or a symbol naming a
 * non-generic alias, can expand into a refinement.  Every other annotation is left alone so a malformed one
 * keeps reporting its own diagnostic, in its own order.
 */
export function xaeT12MaybeRefinedP(texpr: unknown, smap: unknown, tpset: unknown): boolean {
  return al_or(
    xaeT12RefineP(texpr, smap, tpset),
    () => (
      symbolp(texpr)
        ? (
          (!(texpr === null))
            ? (
              (!al_truthy(xaeSymBangP(texpr)))
                ? (
                  (!tpset.has(stringDowncase(al_str(texpr))))
                    ? (() => {
                      const arec = xaeLookupAlias(stringDowncase(al_str(texpr)), smap);
                      return (al_bool((!(arec === null))) && al_bool((al_at(arec, 0n) === null)));
                    })()
                    : null
                )
                : null
            )
            : null
        )
        : null
    )
  );
}

/** Expands a surface type and, when it refines a base type, reports (binder-name . predicates); nil otherwise. */
export function xaeT12RefineOf(texpr: unknown, smap: unknown, tpset: unknown): unknown {
  if ((!(al_truthy(xaeT12MaybeRefinedP(texpr, smap, tpset))))) {
    return null;
  } else {
    const et = xaeExpandType(texpr, smap, tpset, new Map(), new Map());
    if (al_truthy(xaeT12RefineP(et, smap, tpset))) {
      return cons(stringDowncase(al_str(head(tail(et)))), tail(tail(et)));
    } else {
      return null;
    }
  }
}

/**
 * Refinement predicates of a type annotation rewritten onto a concrete name: a parameter, a field, `result`,
 * or a nullable `(? T)` wrapper (enforced whenever the value is non-nil).
 */
export function xaeT12PredsFor(texpr: unknown, smap: unknown, tpset: unknown, to_2: unknown): unknown {
  if ((pairp(texpr) &&
    symbolp(head(texpr)) &&
    (!(head(texpr) === null)) &&
    al_equal(stringDowncase(al_str(head(texpr))), "?") &&
    pairp(tail(texpr)) &&
    (tail(tail(texpr)) === null))) {
    const inner = xaeT12PredsFor(head(tail(texpr)), smap, tpset, to_2);
    if ((inner === null)) {
      return null;
    } else {
      return [[sym("if"), [sym("null"), to_2], true, xaeT12Conj(inner)]];
    }
  } else {
    const r = xaeT12RefineOf(texpr, smap, tpset);
    if ((r === null)) {
      const rp = xaeT15RecRefinePreds(texpr, smap, tpset, to_2);
      if ((rp === null)) {
        return xaeT12eCtrPredsFor(texpr, smap, tpset, to_2, new Map());
      } else {
        return rp;
      }
    } else {
      return xaeT12LvlPreds(tail(r), head(r), to_2, null);
    }
  }
}

/**
 * Rewrites a refinement's predicates onto `to`: a chain level's from that level's own binder, the outermost ones
 * from `b`, so no level is ever rebound under another level's binder.
 */
export function xaeT12LvlPreds(ps: unknown, b: string, to_2: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else if (al_truthy(xaeT12LvlP(head(ps)))) {
    return xaeT12LvlPreds(tail(ps), b, to_2, xaeRevAppend(
      xaeT12SubstPreds(tail(tail(head(ps))), stringDowncase(al_str(head(tail(head(ps))))), to_2, null),
      acc
    ));
  } else {
    return xaeT12LvlPreds(tail(ps), b, to_2, cons(xaeT12RebindPred(head(ps), b, to_2), acc));
  }
}

/**
 * One `(let ((b to)) p ...)` form per chain level of a refinement's predicate list, the outermost level last: the
 * capture-free shape the use-site hygiene scan reads, each level under its own binder exactly as the compiler's.
 */
export function xaeT12LvlLets(ps: unknown, b: string, to_2: unknown, acc: unknown, outer: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(
      (
        (outer === null)
          ? acc
          : cons(cons(sym("let"), cons([[stringToSymbol(b), to_2]], reverse(outer))), acc)
      )
    );
  } else if (al_truthy(xaeT12LvlP(head(ps)))) {
    return xaeT12LvlLets(tail(ps), b, to_2, cons(cons(sym("let"), cons([[head(tail(head(ps))), to_2]], tail(tail(head(ps))))), acc), outer);
  } else {
    return xaeT12LvlLets(tail(ps), b, to_2, acc, cons(head(ps), outer));
  }
}

/** Conjoins a refinement's predicates into one expression (implicit conjunction), or nil when there are none. */
export function xaeT12Conj(ps: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if ((tail(ps) === null)) {
    return head(ps);
  } else {
    return cons(sym("and"), ps);
  }
}

/** Collects refinement predicates for every slot of a multi-value `(values T0 T1 ...)` return annotation. */
export function xaeT12ValuesRetPreds(slots: unknown, idx: bigint, smap: unknown, tpset: unknown, acc: unknown): unknown {
  if ((!pairp(slots))) {
    return reverse(acc);
  } else {
    const rsym = ((idx === 0n) ? sym("result") : stringToSymbol(("__xa_cr" + al_str(idx))));
    const ps = xaeT12PredsFor(head(slots), smap, tpset, rsym);
    return xaeT12ValuesRetPreds(tail(slots), al_wrap((idx + 1n)), smap, tpset, xaeRevAppend(ps, acc));
  }
}

/**
 * Splits a refinement return annotation (`-> Port`, `-> (? Port)`, `-> (values Port ...)`, or inline) into its
 * base type and the conjunction of its predicates over `result` / `__xa_cr<k>`; nil when unrefined.
 */
export function xaeT12RetRefine(rawret: unknown, smap: unknown, tpset: unknown): unknown {
  if ((pairp(rawret) &&
    symbolp(head(rawret)) &&
    (!(head(rawret) === null)) &&
    al_equal(stringDowncase(al_str(head(rawret))), "values") &&
    pairp(tail(rawret)))) {
    const vps = xaeT12ValuesRetPreds(tail(rawret), 0n, smap, tpset, null);
    if ((vps === null)) {
      return null;
    } else {
      return cons(rawret, xaeT12Conj(vps));
    }
  } else {
    const ps = xaeT12PredsFor(rawret, smap, tpset, sym("result"));
    if ((ps === null)) {
      return null;
    } else {
      return cons((al_truthy(xaeT12RefineP(rawret, smap, tpset)) ? head(rawret) : rawret), xaeT12Conj(ps));
    }
  }
}

/** Enforces a typed `let` / `let*` / `bind` binder's refinement predicate under `--check-contracts`. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeT12CheckTypedBinder(lhs: unknown, lenv: XaeLenv, genv: unknown, who: string): unknown {
  if ((al_truthy(xaeGenvCtr(genv)) &&
    pairp(lhs) &&
    symbolp(head(lhs)) &&
    (!(head(lhs) === null)) &&
    pairp(tail(lhs)) &&
    (tail(tail(lhs)) === null))) {
    const smap = xaeGenvStructs(genv);
    const tsent = xaeLenvFind(sym("__xa_tscope"), lenv);
    const tpset = ((tsent === null) ? new Map() : head(tail(tsent)));
    const ps = xaeT12PredsFor(head(tail(lhs)), smap, tpset, head(lhs));
    if ((ps === null)) {
      return [true, genv];
    } else {
      return xaeCheckContractList(ps, lenv, genv, who, who);
    }
  } else {
    return [true, genv];
  }
}

/** Enforces every refined typed binder of a `bind` / `mv-let` binder list under `--check-contracts`. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeT12CheckBindList(rawVars: unknown, lenv: XaeLenv, genv: unknown, who: string): unknown {
  if (((!al_truthy(xaeGenvCtr(genv))) || (!pairp(rawVars)))) {
    return [true, genv];
  } else {
    const [_ok, ng] = xaeT12CheckTypedBinder(head(rawVars), lenv, genv, who);
    return xaeT12CheckBindList(tail(rawVars), lenv, ng, who);
  }
}

/** Binds single or multi-value return slots (`result`, `__xa_cr1`, ...) into `call-lenv` for `ensures` checking. */
export function xaeT12BindEnsResults(res: unknown, callLenv: XaeLenv): XaeLenv {
  if (al_truthy(xaeMvp(res))) {
    return xaeT12BindEnsSlots(tail(res), 0n, callLenv);
  } else {
    return cons(cons(sym("result"), xaeSingle(res)), callLenv);
  }
}

/** Helper binding positional multi-value slots into `env` for `ensures` evaluation. */
export function xaeT12BindEnsSlots(vals: unknown, idx: bigint, env: XaeLenv): XaeLenv {
  if ((!pairp(vals))) {
    return env;
  } else {
    const rsym = ((idx === 0n) ? sym("result") : stringToSymbol(("__xa_cr" + al_str(idx))));
    return xaeT12BindEnsSlots(tail(vals), al_wrap((idx + 1n)), cons(cons(rsym, head(vals)), env));
  }
}

/**
 * Conjoins the predicates of a refined type heading a two-element `-> (T pred)` return ahead of its inline predicate,
 * given the `(base . pred)` split of that return, and strips the refinement off the base: `-> (Port (< result 100))`
 * checks `Port` as well, as the compiler's `xa-ref-rw-ret` does, where only the inline bound was checked and `(f 0)`
 * passed `--check-contracts`. The head may be any refined type, an inline spec `(i64 q (> q 0))` or a nullable
 * `(? Even)` / `(? (i64 q ...))` included: those were left out, so their predicates were silently dropped.
 */
export function xaeT12RetAlias2(rp: unknown, smap: unknown, tpset: unknown): unknown {
  if ((tail(rp) === null)) {
    return rp;
  } else {
    const ps = xaeT12PredsFor(head(rp), smap, tpset, sym("result"));
    if ((ps === null)) {
      return rp;
    } else {
      return cons(xaeT12Unrefine(head(rp), smap), xaeT12Conj(append(ps, [tail(rp)])));
    }
  }
}

/**
 * A type expression with every refinement replaced by its base type, at any depth: the type a trait or impl
 * signature check compares, since the compiler desugars `(x Port)` and `(x (i64 r (> r 0)))` to an `i64` parameter
 * plus a contract before it compares an impl against its trait. A `fn` parameter list is a list of types, never
 * itself a refinement (`(i64 str (list i64))` only looks like one).
 */
export function xaeT12Unrefine(ty: unknown, smap: unknown): unknown {
  if ((!pairp(ty))) {
    return ty;
  } else if (al_truthy(xaeT12RefineP(ty, smap, new Map()))) {
    return xaeT12Unrefine(head(ty), smap);
  } else if ((symbolp(head(ty)) &&
    (!(head(ty) === null)) &&
    pairp(tail(ty)) &&
    pairp(head(tail(ty))) &&
    al_truthy((() => {
      const h = stringDowncase(al_str(head(ty)));
      return (al_equal(h, "fn") || al_equal(h, "function"));
    })()))) {
    return cons(
      head(ty),
      cons(xaeT12UnrefineList(head(tail(ty)), smap, null), xaeT12UnrefineList(tail(tail(ty)), smap, null))
    );
  } else {
    return xaeT12UnrefineList(ty, smap, null);
  }
}

/** Spine walk of `xae-t12-unrefine` over the elements of one type expression (a dotted tail is kept as it is). */
export function xaeT12UnrefineList(xs: unknown, smap: unknown, acc: unknown): unknown {
  if (pairp(xs)) {
    return xaeT12UnrefineList(tail(xs), smap, cons(xaeT12Unrefine(head(xs), smap), acc));
  } else {
    return xaeRevOnto(acc, xs);
  }
}

/**
 * Constructor `requires` clauses for a declaration's fields: each refined field's predicates rewritten onto that
 * field's own constructor parameter, in field order.
 */
export function xaeT12FieldReqs(rawFields: unknown, fields: unknown, smap: unknown, tpset: unknown): unknown {
  if (((!pairp(rawFields)) || (!pairp(fields)))) {
    return null;
  } else {
    return append(
      (
        (pairp(head(rawFields)) && pairp(tail(head(rawFields))))
          ? xaeT12PredsFor(head(tail(head(rawFields))), smap, tpset, head(fields))
          : null
      ),
      xaeT12FieldReqs(tail(rawFields), tail(fields), smap, tpset)
    );
  }
}

/**
 * Per-field `requires` clauses for the generated functional updaters, rewritten onto the updater's reserved
 * `__xa_snv` parameter (the compiler's name): a user-visible `nv` was captured by a field predicate calling `nv`.
 */
export function xaeT12FieldUpdReqs(rawFields: unknown, smap: unknown, tpset: unknown): unknown {
  if ((!pairp(rawFields))) {
    return null;
  } else {
    return cons(
      (
        (pairp(head(rawFields)) && pairp(tail(head(rawFields))))
          ? xaeT12PredsFor(head(tail(head(rawFields))), smap, tpset, sym("__xa_snv"))
          : null
      ),
      xaeT12FieldUpdReqs(tail(rawFields), smap, tpset)
    );
  }
}

/**
 * Lexical environment a generated struct or ADT helper closes over: the declaration's type parameters as the
 * `__xa_tscope` a generic definition's closure carries, so a field invariant's `(lambda ((y E)) ...)` validates `E` as
 * the parameter under `--check-contracts` instead of failing "unknown type e"; nil for a non-generic declaration.
 */
export function xaeT12Tscope(tpset: unknown): unknown {
  if ((al_len(tpset) === 0n)) {
    return null;
  } else {
    return [cons(sym("__xa_tscope"), cons(tpset, new Map()))];
  }
}

/** Base type of a refined annotation: its alias-expanded form with every refinement stripped, a `(struct X)` read as `X`. */
export function xaeT12BaseType(texpr: unknown, smap: unknown, tpset: unknown): unknown {
  return xaeTypeUnstruct(xaeT12Unrefine(xaeExpandType(texpr, smap, tpset, new Map(), new Map()), smap));
}

/**
 * Desugars one trait method signature's refinements into the contract clauses the trait carries onto every impl of the
 * method, overriding or inheriting, as the compiler's `xa-ref-rw-trait` does: a refined `(x T)` parameter keeps its base
 * type plus a `(requires pred)` clause, a refined return (`-> Even`, `-> (i64 r (> r 0))`, a two-element `-> (Even pred)`)
 * its base type plus an `(ensures pred)` clause, ahead of the method's own contracts. Returns `#(params ret contracts)`.
 * Comparing the impl with the refined types left the predicates out: `(y (i64 p (> p 0)))` and `-> Even` were accepted
 * and silently dropped under `--check-contracts` while every compiled build rejected the impl.
 */
export function xaeT12TraitSig(params: unknown, ret: unknown, ctrs: unknown, smap: unknown, tpset: unknown): unknown {
  const [ps, reqs] = xaeT12TraitParams(params, smap, tpset, null, null);
  const rr = xaeT12TraitRet(ret, smap, tpset);
  return [
    ps,
    ((rr === null) ? ret : head(rr)),
    append(reqs, append(((rr === null) ? null : [[sym("ensures"), tail(rr)]]), ctrs))
  ];
}

/**
 * Parameters of a trait method with each refined `(x T)` entry at its base type, and a `(requires p)` clause for every
 * predicate of each refined entry, in order. Any other entry stays verbatim for the parameter checks.
 */
export function xaeT12TraitParams(ps: unknown, smap: unknown, tpset: unknown, pacc: unknown, racc: unknown): unknown {
  if ((!pairp(ps))) {
    return [reverse(pacc), reverse(racc)];
  } else {
    const p = head(ps);
    const preds = (
      (pairp(p) &&
        symbolp(head(p)) &&
        (!(head(p) === null)) &&
        pairp(tail(p)) &&
        (tail(tail(p)) === null))
        ? xaeT12PredsFor(head(tail(p)), smap, tpset, head(p))
        : null
    );
    if ((preds === null)) {
      return xaeT12TraitParams(tail(ps), smap, tpset, cons(p, pacc), racc);
    } else {
      return xaeT12TraitParams(tail(ps), smap, tpset, cons([head(p), xaeT12BaseType(head(tail(p)), smap, tpset)], pacc), xaeT12ReqsOnto(preds, racc));
    }
  }
}

/** Pushes one `(requires p)` clause per predicate onto a reversed clause list. */
export function xaeT12ReqsOnto(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else {
    return xaeT12ReqsOnto(tail(ps), cons([sym("requires"), head(ps)], acc));
  }
}

/**
 * Base type and `result` predicate of a refined trait method return, the split the compiler's `xa-ref-trait-ret` makes: a
 * refined alias or inline spec, or a two-element `(T pred)` over a refined type `T` (an alias, an inline spec or a
 * nullable `(? ...)` of either) whose `pred` is a call form or `result` (`xae-split-ret-refinement-tp`); nil for any
 * other return, a plain two-element `(T pred)` and an ill-formed `(Even b)` included, which stay in the signature as
 * written.
 */
export function xaeT12TraitRet(ret: unknown, smap: unknown, tpset: unknown): unknown {
  const rr = xaeT12RetRefine(ret, smap, tpset);
  if ((!(rr === null))) {
    return cons(xaeT12BaseType(ret, smap, tpset), tail(rr));
  } else if ((pairp(ret) &&
    (xaeProperListLenLoop(ret, 0n) === 2n) &&
    (!(head(ret) === null)) &&
    al_truthy(xaeT12RetPredFormP(head(tail(ret)), smap, tpset)))) {
    const aps = xaeT12PredsFor(head(ret), smap, tpset, sym("result"));
    if ((aps === null)) {
      return null;
    } else {
      return cons(xaeT12BaseType(head(ret), smap, tpset), xaeT12Conj(append(aps, [head(tail(ret))])));
    }
  } else {
    return null;
  }
}

/**
 * True when the second element `p0` of a two-element `(T p0)` return can be its predicate, as
 * `xae-split-ret-refinement-tp` splits one: a call form, never a quoted datum `'foo` (a singleton type), or the bare
 * `result` unless a type parameter or a 0-arity type of that name hides it.
 */
export function xaeT12RetPredFormP(p0: unknown, smap: unknown, tpset: unknown): boolean {
  return (
    (pairp(p0) && (!al_truthy(xaeT12QuoteTypeP(p0))))
      ? true
      : (
        al_eq(p0, sym("result"))
          ? (
            (!tpset.has("result"))
              ? (() => {
                const ar = xaeLookupTdeclArity("result", smap);
                return (al_bool((ar === null)) || al_bool((!(ar === 0n))));
              })()
              : null
          )
          : null
      )
  );
}

/** True when a lowercase name is one of a closed union's singleton members. */
export function xaeT12MemP(s: string, mems: unknown): boolean {
  return (pairp(mems) ? (al_equal(head(mems), s) ? true : xaeT12MemP(s, tail(mems))) : null);
}

/** Seed a string membership map from `keys` for O(N) missing-member scanning. */
// local
function xaeT12KeySet(ks: unknown, m: unknown): unknown {
  if ((!pairp(ks))) {
    return m;
  } else {
    return xaeT12KeySet(tail(ks), mapPut(m, head(ks), true));
  }
}

/** Map-backed O(N) loop collecting uncovered singleton union members in declaration order. */
// local
function xaeT12MissingSet(mems: unknown, kset: unknown, acc: unknown): unknown {
  if ((!pairp(mems))) {
    return reverse(acc);
  } else if (kset.has(head(mems))) {
    return xaeT12MissingSet(tail(mems), kset, acc);
  } else {
    return xaeT12MissingSet(tail(mems), kset, cons(head(mems), acc));
  }
}

/** Members of a closed union that no `case` arm key covers, in declaration order. */
export function xaeT12Missing(mems: unknown, keys: unknown, acc: unknown): unknown {
  return xaeT12MissingSet(mems, xaeT12KeySet(keys, new Map()), acc);
}

/** Collect `'member` chunks in O(N) time for singleton union formatting. */
// local
function xaeT12MemsChunks(mems: unknown, acc: unknown): unknown {
  if ((!pairp(mems))) {
    return reverse(acc);
  } else {
    return xaeT12MemsChunks(tail(mems), cons(("'" + head(mems)), acc));
  }
}

/** Renders a singleton member list as the `'get | 'post` spelling used in every T12 case diagnostic. */
export function xaeT12MemsName(mems: unknown, acc: string): string {
  const joined = stringJoin(xaeT12MemsChunks(mems, null), " | ");
  if (al_equal(acc, "")) {
    return joined;
  } else if (al_equal(joined, "")) {
    return acc;
  } else {
    return (acc + " | " + joined);
  }
}

/**
 * Collects the singleton member names of a closed union, or nil when any member is not a singleton (a mixed
 * union such as `(or 'ok str)` is deliberately not exhaustiveness-checked).
 */
export function xaeT12SingletonMembers(ms: unknown, acc: unknown): unknown {
  if ((!pairp(ms))) {
    return reverse(acc);
  } else if ((!al_truthy(xaeT12QuoteTypeP(head(ms))))) {
    return null;
  } else {
    const nm = xaeT12SingletonName(head(ms));
    if ((nm === null)) {
      return null;
    } else {
      return xaeT12SingletonMembers(tail(ms), cons(nm, acc));
    }
  }
}

/** Static type of an already-expanded annotation for the T12 audits in O(N) without re-expanding nested containers. */
// local
function xaeT12StaticTyExp(et: unknown, noms: unknown): unknown {
  if (al_truthy(xaeT12QuoteTypeP(et))) {
    const nm = xaeT12SingletonName(et);
    if ((nm === null)) {
      return null;
    } else {
      return cons(sym("syms"), [nm]);
    }
  } else if ((pairp(et) && symbolp(head(et)) && (!(head(et) === null)))) {
    const hd = stringDowncase(al_str(head(et)));
    if (al_equal(hd, "or")) {
      const ms = xaeT12SingletonMembers(tail(et), null);
      if ((ms === null)) {
        const nm = xaeT12UnionNom(tail(et), noms);
        if ((nm === null)) {
          return null;
        } else {
          return cons(sym("nom"), nm);
        }
      } else {
        return cons(sym("syms"), ms);
      }
    } else if ((al_equal(hd, "?") && pairp(tail(et)) && (tail(tail(et)) === null))) {
      const in_ = xaeT12StaticTyExp(head(tail(et)), noms);
      if ((in_ === null)) {
        return null;
      } else {
        return cons(sym("opt"), in_);
      }
    } else if (((al_equal(hd, "list") || al_equal(hd, "vec") || al_equal(hd, "pvec")) && pairp(tail(et)))) {
      const el = xaeT12StaticTyExp(head(tail(et)), noms);
      if ((el === null)) {
        return null;
      } else {
        return cons(sym("cont"), el);
      }
    } else if ((al_equal(hd, "pair") &&
      pairp(tail(et)) &&
      pairp(tail(tail(et))) &&
      (tail(tail(tail(et))) === null))) {
      const a = xaeT12StaticTyExp(head(tail(et)), noms);
      const b = xaeT12StaticTyExp(nth(2n, et), noms);
      if (((a === null) && (b === null))) {
        return null;
      } else {
        return cons(sym("pair"), cons(a, b));
      }
    } else {
      return null;
    }
  } else if ((symbolp(et) && (!(et === null)) && noms.has(stringDowncase(al_str(et))))) {
    return cons(sym("nom"), stringDowncase(al_str(et)));
  } else {
    return null;
  }
}

/** Static type of one annotation for the T12 audits, expanding aliases once at entry. */
export function xaeT12StaticTy(texpr: unknown, smap: unknown, tpset: unknown, noms: unknown): unknown {
  return xaeT12StaticTyExp(xaeExpandType(texpr, smap, tpset, new Map(), new Map()), noms);
}

/**
 * First declared struct or ADT member of a closed union, so narrowing a union away is not a back door into a
 * struct value: the store seal fires on `(or Pt1 Pt2)` exactly as it does on `Pt1`.
 */
export function xaeT12UnionNom(ms: unknown, noms: unknown): unknown {
  if ((!pairp(ms))) {
    return null;
  } else if ((symbolp(head(ms)) && (!(head(ms) === null)) && noms.has(stringDowncase(al_str(head(ms)))))) {
    return stringDowncase(al_str(head(ms)));
  } else {
    return xaeT12UnionNom(tail(ms), noms);
  }
}

export function xaeT12CaseKeys(cls: unknown, acc: unknown, dflt: unknown): unknown {
  if ((!pairp(cls))) {
    return [reverse(acc), dflt];
  } else {
    const cl = head(cls);
    if ((!pairp(cl))) {
      return xaeT12CaseKeys(tail(cls), acc, dflt);
    } else {
      const chd = head(cl);
      if ((symbolp(chd) &&
        (!(chd === null)) &&
        al_truthy((() => {
          const s = stringDowncase(al_str(chd));
          return (al_equal(s, "else") || al_equal(s, "t"));
        })()))) {
        return xaeT12CaseKeys(tail(cls), acc, true);
      } else if ((pairp(chd) && al_truthy(xaeCaseProperP(chd)))) {
        return xaeT12CaseKeys(tail(cls), xaeRevAppend(chd, acc), dflt);
      } else if ((chd === null)) {
        return xaeT12CaseKeys(tail(cls), acc, dflt);
      } else {
        return xaeT12CaseKeys(tail(cls), cons(chd, acc), dflt);
      }
    }
  }
}

/**
 * Rejects the `(quote s)` key spelling: `case` datums are unevaluated, so it compares against a two-element
 * list and can never match the symbol the scrutinee holds.
 */
export function xaeT12RejectQuotedKey(k: unknown): unknown {
  const nm = xaeT12SingletonName(k);
  return xaeRaise(("Type error: case key " + xaeFormatSexp(k) + " never matches a symbol (case keys are unevaluated datums); write the bare key (" + ((nm === null) ? "sym" : nm) + ")"));
}

/**
 * Checks each `case` key of a closed singleton-union scrutinee: non-members are unreachable and repeats are
 * duplicates, whether they repeat across arms or inside one arm's key list. `open` (a catch-all over a lone
 * singleton, matching the compiler's open dispatch) skips the reachability test but still rejects quoted
 * and repeated keys.
 */
export function xaeT12ChkCaseKeys(keys: unknown, mems: unknown, seen: unknown, open: unknown): unknown {
  if ((!pairp(keys))) {
    return true;
  } else {
    const k = head(keys);
    if (al_truthy(xaeT12QuoteTypeP(k))) {
      return xaeT12RejectQuotedKey(k);
    } else if ((al_truthy(open) && (!(symbolp(k) && (!(k === null)))))) {
      return xaeT12ChkCaseKeys(tail(keys), mems, seen, open);
    } else if ((!(symbolp(k) && (!(k === null))))) {
      return xaeRaise(("Type error: unreachable case arm key " + xaeFormatSexp(k) + ": not a member of " + xaeT12MemsName(mems, "")));
    } else if (seen.has(stringDowncase(al_str(k)))) {
      return xaeRaise(("Type error: duplicate case arm key '" + stringDowncase(al_str(k))));
    } else if (((!al_truthy(open)) && (!(al_truthy(xaeT12MemP(stringDowncase(al_str(k)), mems)))))) {
      return xaeRaise(("Type error: unreachable case arm key '" + stringDowncase(al_str(k)) + ": not a member of " + xaeT12MemsName(mems, "")));
    } else {
      return xaeT12ChkCaseKeys(tail(keys), mems, mapPut(seen, stringDowncase(al_str(k)), true), open);
    }
  }
}

/** Lowercase names of the collected `case` keys, for the coverage comparison against the union's members. */
export function xaeT12KeyNames(keys: unknown, acc: unknown): unknown {
  if ((!pairp(keys))) {
    return reverse(acc);
  } else {
    return xaeT12KeyNames(tail(keys), cons(stringDowncase(al_str(head(keys))), acc));
  }
}

/**
 * Full static audit of one `case` over a closed singleton union: key legality, then coverage when no default arm
 * absorbs the remaining members. Declared 2+ member unions (`inf` = nil) keep reachability under a catch-all,
 * while narrowed/inferred unions (`inf` = t) and lone singletons get the open scan.
 */
export function xaeT12ChkCaseArms(mems: unknown, cls: unknown, inf: boolean): unknown {
  const [keys, dflt] = xaeT12CaseKeys(cls, null, null);
  xaeT12ChkCaseKeys(keys, mems, new Map(), (al_truthy(dflt) ? (al_truthy(inf) ? inf : al_bool((!pairp(tail(mems))))) : null));
  if (al_truthy(dflt)) {
    return true;
  } else {
    const miss = xaeT12Missing(mems, xaeT12KeyNames(keys, null), null);
    if ((miss === null)) {
      return true;
    } else {
      return xaeRaise(("Type error: non-exhaustive case over " + xaeT12MemsName(mems, "") + ": missing " + xaeT12MemsName(miss, "")));
    }
  }
}

/** Looks up the audited static type a name carries in the current scope, or nil for anything untracked. */
export function xaeT12EnvTy(x: unknown, env: unknown): unknown {
  if ((symbolp(x) && (!(x === null)))) {
    return (env.get(stringDowncase(al_str(x))) ?? null);
  } else {
    return null;
  }
}

/** Drops one member name from a closed singleton member list. */
export function xaeT12DropMem(nm: string, mems: unknown, acc: unknown): unknown {
  if ((!pairp(mems))) {
    return reverse(acc);
  } else if (al_equal(head(mems), nm)) {
    return xaeT12DropMem(nm, tail(mems), acc);
  } else {
    return xaeT12DropMem(nm, tail(mems), cons(head(mems), acc));
  }
}

/** Extracts `(var-key . sym-name)` from an `(eq x 's)` / `(equal 's x)` test, else nil. */
export function xaeT12EqPair(args: unknown): unknown {
  if ((!(pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null)))) {
    return null;
  } else {
    const a = head(args);
    const b = head(tail(args));
    const an = (al_truthy(xaeT12QuoteTypeP(a)) ? xaeT12SingletonName(a) : null);
    const bn = (al_truthy(xaeT12QuoteTypeP(b)) ? xaeT12SingletonName(b) : null);
    if (((an === null) && (!(bn === null)) && symbolp(a) && (!(a === null)))) {
      return cons(stringDowncase(al_str(a)), bn);
    } else if (((bn === null) && (!(an === null)) && symbolp(b) && (!(b === null)))) {
      return cons(stringDowncase(al_str(b)), an);
    } else {
      return null;
    }
  }
}

/** Narrows a closed singleton union (or optional wrapper around one) under an equality test and branch polarity. */
export function xaeT12NarrowSymTy(ty: unknown, nm: string, pol: boolean): unknown {
  if ((!pairp(ty))) {
    return ty;
  } else if (al_eq(head(ty), sym("opt"))) {
    const in_ = xaeT12NarrowSymTy(tail(ty), nm, pol);
    if (al_truthy(pol)) {
      return in_;
    } else if ((in_ === null)) {
      return null;
    } else {
      return cons(sym("opt"), in_);
    }
  } else if ((al_eq(head(ty), sym("syms")) || al_eq(head(ty), sym("syms-inf")))) {
    const ms = tail(ty);
    if (al_truthy(pol)) {
      if (al_truthy(xaeT12MemP(nm, ms))) {
        return cons(sym("syms-inf"), [nm]);
      } else {
        return ty;
      }
    } else {
      const rest = xaeT12DropMem(nm, ms, null);
      if ((rest === null)) {
        return ty;
      } else {
        return cons(sym("syms-inf"), rest);
      }
    }
  } else {
    return ty;
  }
}

/** Collect the proper prefix of `cs` in reverse order into `acc` without crashing on improper lists. */
// local
function xaeT12RevPrefix(cs: unknown, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return acc;
  } else {
    return xaeT12RevPrefix(tail(cs), cons(head(cs), acc));
  }
}

/** Push reversed operand list `rcs` onto `stk` tagged with polarity `pol`. */
// local
function xaeT12PushPol(rcs: unknown, pol: boolean, stk: unknown): unknown {
  if ((rcs === null)) {
    return stk;
  } else {
    return xaeT12PushPol(tail(rcs), pol, cons(cons(head(rcs), pol), stk));
  }
}

/** Explicit-stack worker applying flow-sensitive narrowing for `if`/`cond`/`and`/`or`/`not`/`null`/`eq`/`equal`. */
// local
function xaeT12NarrowWork(stk: unknown, env: unknown): unknown {
  if (((stk === null) || (al_len(env) === 0n))) {
    return env;
  } else {
    const condE = head(head(stk));
    const pol = tail(head(stk));
    const rest = tail(stk);
    if ((symbolp(condE) && (!(condE === null)))) {
      const k = stringDowncase(al_str(condE));
      const ty = (env.get(k) ?? null);
      return xaeT12NarrowWork(rest, ((al_truthy(pol) && pairp(ty) && al_eq(head(ty), sym("opt"))) ? mapPut(env, k, tail(ty)) : env));
    } else if ((!(pairp(condE) && symbolp(head(condE)) && (!(head(condE) === null))))) {
      return xaeT12NarrowWork(rest, env);
    } else {
      const hn = stringDowncase(al_str(head(condE)));
      const args = tail(condE);
      if (env.has(hn)) {
        return xaeT12NarrowWork(rest, env);
      } else if ((al_equal(hn, "not") && pairp(args) && (tail(tail(condE)) === null))) {
        return xaeT12NarrowWork(cons(cons(head(args), al_bool((!al_truthy(pol)))), rest), env);
      } else if ((al_equal(hn, "and") && al_truthy(pol))) {
        return xaeT12NarrowWork(xaeT12PushPol(xaeT12RevPrefix(args, null), true, rest), env);
      } else if ((al_equal(hn, "or") && (!al_truthy(pol)))) {
        return xaeT12NarrowWork(xaeT12PushPol(xaeT12RevPrefix(args, null), null, rest), env);
      } else if ((al_equal(hn, "null") &&
        pairp(args) &&
        (tail(args) === null) &&
        symbolp(head(args)) &&
        (!(head(args) === null)))) {
        const k = stringDowncase(al_str(head(args)));
        const ty = (env.get(k) ?? null);
        return xaeT12NarrowWork(rest, (
          ((!al_truthy(pol)) && pairp(ty) && al_eq(head(ty), sym("opt")))
            ? mapPut(env, k, tail(ty))
            : env
        ));
      } else if ((al_equal(hn, "eq") || al_equal(hn, "equal"))) {
        const pr = xaeT12EqPair(args);
        if ((pr === null)) {
          return xaeT12NarrowWork(rest, env);
        } else {
          const ty = (env.get(head(pr)) ?? null);
          return xaeT12NarrowWork(rest, ((ty === null) ? env : mapPut(env, head(pr), xaeT12NarrowSymTy(ty, tail(pr), pol))));
        }
      } else {
        return xaeT12NarrowWork(rest, env);
      }
    }
  }
}

/** Applies flow-sensitive narrowing for unshadowed `if` / `cond` / `and` / `or` / `not` / `null` / `eq` / `equal` to `env`. */
export function xaeT12NarrowEnv(condE: unknown, pol: boolean, env: unknown): unknown {
  if ((al_len(env) === 0n)) {
    return env;
  } else {
    return xaeT12NarrowWork([cons(condE, pol)], env);
  }
}

/** Finds the parameter index whose raw type equals generic type parameter `tp`, or -1. */
export function xaeT12FindTparamIdx(ptys: unknown, tp: string, idx: bigint): bigint {
  if ((!pairp(ptys))) {
    return -1n;
  } else if ((symbolp(head(ptys)) &&
    (!(head(ptys) === null)) &&
    al_equal(stringDowncase(al_str(head(ptys))), tp))) {
    return idx;
  } else {
    return xaeT12FindTparamIdx(tail(ptys), tp, al_wrap((idx + 1n)));
  }
}

/**
 * Resolves the audited static type of a scrutinee expression: a local variable, unshadowed container read,
 * or unshadowed annotated/generic call.
 */
export function xaeT12ExprTy(e: unknown, env: unknown, fsigs: unknown, smap: unknown, noms: unknown): unknown {
  if ((symbolp(e) && (!(e === null)))) {
    return (env.get(stringDowncase(al_str(e))) ?? null);
  } else if ((!(pairp(e) && symbolp(head(e)) && (!(head(e) === null))))) {
    return null;
  } else {
    const hn = stringDowncase(al_str(head(e)));
    const args = tail(e);
    if (env.has(hn)) {
      return null;
    } else if ((al_equal(hn, "car") && pairp(args) && (tail(args) === null))) {
      const ct = xaeT12ExprTy(head(args), env, fsigs, smap, noms);
      if ((pairp(ct) && al_eq(head(ct), sym("cont")))) {
        return tail(ct);
      } else if ((pairp(ct) && al_eq(head(ct), sym("pair")))) {
        return head(tail(ct));
      } else {
        return null;
      }
    } else if ((al_equal(hn, "cdr") && pairp(args) && (tail(args) === null))) {
      const ct = xaeT12ExprTy(head(args), env, fsigs, smap, noms);
      if ((pairp(ct) && al_eq(head(ct), sym("pair")))) {
        return tail(tail(ct));
      } else {
        return null;
      }
    } else if (((al_equal(hn, "vec-ref") || al_equal(hn, "pvec-ref") || al_equal(hn, "at")) && pairp(args))) {
      const ct = xaeT12ExprTy(head(args), env, fsigs, smap, noms);
      if ((pairp(ct) && al_eq(head(ct), sym("cont")))) {
        return tail(ct);
      } else {
        return null;
      }
    } else if ((al_equal(hn, "nth") && pairp(args) && pairp(tail(args)))) {
      const ct = xaeT12ExprTy(head(tail(args)), env, fsigs, smap, noms);
      if ((pairp(ct) && al_eq(head(ct), sym("cont")))) {
        return tail(ct);
      } else {
        return null;
      }
    } else if (fsigs.has(hn)) {
      const sig = (fsigs.get(hn) ?? null);
      const tpset = al_at(sig, 0n);
      const ptys = al_at(sig, 1n);
      const rty = al_at(sig, 2n);
      if ((rty === null)) {
        return null;
      } else if ((symbolp(rty) && tpset.has(stringDowncase(al_str(rty))))) {
        const ix = xaeT12FindTparamIdx(ptys, stringDowncase(al_str(rty)), 0n);
        if (((ix >= 0n) && (ix < xaeProperListLenLoop(args, 0n)))) {
          return xaeT12ExprTy(nth(ix, args), env, fsigs, smap, noms);
        } else {
          return null;
        }
      } else {
        return xaeT12StaticTy(rty, smap, tpset, noms);
      }
    } else {
      return null;
    }
  }
}

/** Collects raw parameter/return types of top-level function definitions for call-return auditing. */
export function xaeT12CollectFsigs(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    if ((!(pairp(f) && symbolp(head(f)) && (!(head(f) === null))))) {
      return xaeT12CollectFsigs(tail(forms), acc);
    } else {
      const hn = stringDowncase(al_str(head(f)));
      if (((al_equal(hn, "progn") || al_equal(hn, "module")) && al_truthy(xaeCaseProperP(f)))) {
        return xaeT12CollectFsigs(tail(forms), xaeT12CollectFsigs(tail(f), acc));
      } else if ((al_equal(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0n) >= 3n))) {
        return xaeT12CollectFsigs(tail(forms), xaeT12CollectFsigs([nth(2n, f)], acc));
      } else if (((al_equal(hn, "def") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "defun-local")) &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))))) {
        const hinfo = xaeParseFnHdr(head(tail(f)));
        const fnm = stringDowncase(al_str(al_at(hinfo, 0n)));
        const tpset = al_at(hinfo, 2n);
        const ptys = xaeT12RawParamTys(nth(2n, f), null);
        const rest = tail(tail(tail(f)));
        const rty = (
          (pairp(rest) &&
            symbolp(head(rest)) &&
            al_equal(stringDowncase(al_str(head(rest))), "->") &&
            pairp(tail(rest)))
            ? head(tail(rest))
            : null
        );
        return xaeT12CollectFsigs(tail(forms), mapPut(acc, fnm, [tpset, ptys, rty]));
      } else {
        return xaeT12CollectFsigs(tail(forms), acc);
      }
    }
  }
}

/** Extracts raw parameter type expressions (nil for untyped params) in positional order. */
export function xaeT12RawParamTys(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaeT12RawParamTys(tail(ps), cons(((pairp(p) && pairp(tail(p))) ? head(tail(p)) : null), acc));
  }
}

/** Walks a list of expressions for the T12 static audits. */
export function xaeT12WalkList(xs: unknown, env: unknown, noms: unknown, smap: unknown, fsigs: unknown): unknown {
  if (pairp(xs)) {
    xaeT12Walk(head(xs), env, noms, smap, fsigs);
    return xaeT12WalkList(tail(xs), env, noms, smap, fsigs);
  } else {
    return true;
  }
}

/** Records one typed binder's audited static type, forgetting any outer name it shadows. */
export function xaeT12BindOne(p: unknown, env: unknown, noms: unknown, smap: unknown, tpset: unknown): unknown {
  if ((symbolp(p) && (!(p === null)))) {
    return mapPut(env, stringDowncase(al_str(p)), null);
  } else if ((pairp(p) && symbolp(head(p)) && (!(head(p) === null)) && pairp(tail(p)))) {
    return mapPut(env, stringDowncase(al_str(head(p))), xaeT12StaticTy(head(tail(p)), smap, tpset, noms));
  } else {
    return env;
  }
}

/** Extends a scope with every binder of a parameter or binder list, typed entries included. */
export function xaeT12BindParams(ps: unknown, env: unknown, noms: unknown, smap: unknown, tpset: unknown): unknown {
  if ((!pairp(ps))) {
    return env;
  } else {
    return xaeT12BindParams(tail(ps), xaeT12BindOne(head(ps), env, noms, smap, tpset), noms, smap, tpset);
  }
}

/** Audits a `def`/`def-`/`defun`/`defun-local` body under a scope built from its typed parameters. */
export function xaeT12WalkDef(args: unknown, env: unknown, noms: unknown, smap: unknown, fsigs: unknown): unknown {
  if (((!pairp(args)) || (!pairp(tail(args))))) {
    return true;
  } else {
    const hinfo = xaeParseFnHdr(head(args));
    const tpset = al_at(hinfo, 2n);
    return xaeT12WalkList(tail(tail(args)), xaeT12BindParams(head(tail(args)), env, noms, smap, tpset), noms, smap, fsigs);
  }
}

/** Audits a `lambda` body under a scope extended with its own binders. */
export function xaeT12WalkLambda(args: unknown, env: unknown, noms: unknown, smap: unknown, fsigs: unknown): unknown {
  if ((!pairp(args))) {
    return true;
  } else {
    return xaeT12WalkList(tail(args), xaeT12BindParams(head(args), env, noms, smap, new Map()), noms, smap, fsigs);
  }
}

/** Audits `let` / `let*` / `par-let`: sequential scope for `let*`, parallel scope for `let`/`par-let`. */
export function xaeT12WalkLet(hn: unknown, args: unknown, env: unknown, noms: unknown, smap: unknown, fsigs: unknown): unknown {
  if ((!pairp(args))) {
    return true;
  } else if (al_equal(hn, "let*")) {
    return xaeT12WalkLetstarBnds(head(args), tail(args), env, noms, smap, fsigs);
  } else {
    xaeT12WalkBndInits(head(args), env, noms, smap, fsigs);
    return xaeT12WalkList(tail(args), xaeT12BindBnds(head(args), env, noms, smap), noms, smap, fsigs);
  }
}

/** Walks `let*` bindings sequentially so each binding's static type is visible to later initializers. */
export function xaeT12WalkLetstarBnds(bnds: unknown, body: unknown, env: unknown, noms: unknown, smap: unknown, fsigs: unknown): unknown {
  if ((!pairp(bnds))) {
    return xaeT12WalkList(body, env, noms, smap, fsigs);
  } else {
    const b = head(bnds);
    if (pairp(b)) {
      xaeT12WalkList(tail(b), env, noms, smap, fsigs);
    } else {
      true;
    }
    return xaeT12WalkLetstarBnds(tail(bnds), body, (pairp(b) ? xaeT12BindOne(head(b), env, noms, smap, new Map()) : env), noms, smap, fsigs);
  }
}

/** Walks the initializer expressions of a binding list. */
export function xaeT12WalkBndInits(bnds: unknown, env: unknown, noms: unknown, smap: unknown, fsigs: unknown): unknown {
  if ((!pairp(bnds))) {
    return true;
  } else {
    if (pairp(head(bnds))) {
      xaeT12WalkList(tail(head(bnds)), env, noms, smap, fsigs);
    } else {
      true;
    }
    return xaeT12WalkBndInits(tail(bnds), env, noms, smap, fsigs);
  }
}

/** Extends a scope with every binding-list left-hand side, typed `(x T)` forms included. */
export function xaeT12BindBnds(bnds: unknown, env: unknown, noms: unknown, smap: unknown): unknown {
  if ((!pairp(bnds))) {
    return env;
  } else {
    return xaeT12BindBnds(tail(bnds), (pairp(head(bnds)) ? xaeT12BindOne(head(head(bnds)), env, noms, smap, new Map()) : env), noms, smap);
  }
}

/** Audits `bind` / `mv-let`: the producer in the outer scope, the body under the extended one. */
export function xaeT12WalkBind(args: unknown, env: unknown, noms: unknown, smap: unknown, fsigs: unknown): unknown {
  if (((!pairp(args)) || (!pairp(tail(args))))) {
    return true;
  } else {
    xaeT12Walk(head(tail(args)), env, noms, smap, fsigs);
    return xaeT12WalkList(tail(tail(args)), xaeT12BindParams(head(args), env, noms, smap, new Map()), noms, smap, fsigs);
  }
}

/**
 * Walks only the bodies of clause lists whose binders this audit does not model, with a cleared scope so a
 * pattern variable can never be mistaken for an outer binding.
 */
export function xaeT12WalkClBodies(cls: unknown, env: unknown, noms: unknown, smap: unknown, fsigs: unknown, clear: boolean): unknown {
  if ((!pairp(cls))) {
    return true;
  } else {
    if (pairp(head(cls))) {
      xaeT12WalkList(tail(head(cls)), (al_truthy(clear) ? new Map() : env), noms, smap, fsigs);
    } else {
      true;
    }
    return xaeT12WalkClBodies(tail(cls), env, noms, smap, fsigs, clear);
  }
}

/** Audits `if` with flow-sensitive narrowing on both branches without re-traversing nested `and`/`or` tests. */
export function xaeT12WalkIf(args: unknown, env: unknown, noms: unknown, smap: unknown, fsigs: unknown): unknown {
  if ((!pairp(args))) {
    return true;
  } else {
    const c = head(args);
    const hasT = pairp(tail(args));
    const hasF = pairp(tail(tail(args)));
    const mT = (al_truthy(hasT) ? xaeT12ScMatchP(c, true, env) : null);
    const mF = ((!al_truthy(mT)) ? (al_truthy(hasF) ? xaeT12ScMatchP(c, null, env) : null) : null);
    if (al_truthy(mT)) {
      const et = xaeT12WalkNarrow(c, true, env, noms, smap, fsigs);
      xaeT12Walk(head(tail(args)), et, noms, smap, fsigs);
      if (al_truthy(hasF)) {
        return xaeT12Walk(nth(2n, args), xaeT12NarrowEnv(c, null, env), noms, smap, fsigs);
      } else {
        return true;
      }
    } else if (al_truthy(mF)) {
      const ef = xaeT12WalkNarrow(c, null, env, noms, smap, fsigs);
      if (al_truthy(hasT)) {
        xaeT12Walk(head(tail(args)), xaeT12NarrowEnv(c, true, env), noms, smap, fsigs);
      } else {
        true;
      }
      return xaeT12Walk(nth(2n, args), ef, noms, smap, fsigs);
    } else {
      xaeT12Walk(c, env, noms, smap, fsigs);
      if (al_truthy(hasT)) {
        xaeT12Walk(head(tail(args)), xaeT12NarrowEnv(c, true, env), noms, smap, fsigs);
      } else {
        true;
      }
      if (al_truthy(hasF)) {
        return xaeT12Walk(nth(2n, args), xaeT12NarrowEnv(c, null, env), noms, smap, fsigs);
      } else {
        return true;
      }
    }
  }
}

/** Audits `cond` clauses sequentially, propagating negated test narrowings in O(N) without re-traversing `and`/`or`. */
export function xaeT12WalkCond(cls: unknown, env: unknown, noms: unknown, smap: unknown, fsigs: unknown): unknown {
  if ((!pairp(cls))) {
    return true;
  } else {
    const cl = head(cls);
    const more = pairp(tail(cls));
    if ((!pairp(cl))) {
      return xaeT12WalkCond(tail(cls), env, noms, smap, fsigs);
    } else {
      const test = head(cl);
      const hasB = pairp(tail(cl));
      const mT = (al_truthy(hasB) ? xaeT12ScMatchP(test, true, env) : null);
      const mF = ((!al_truthy(mT)) ? (al_truthy(more) ? xaeT12ScMatchP(test, null, env) : null) : null);
      if (al_truthy(mT)) {
        const et = xaeT12WalkNarrow(test, true, env, noms, smap, fsigs);
        xaeT12WalkList(tail(cl), et, noms, smap, fsigs);
        if (al_truthy(more)) {
          return xaeT12WalkCond(tail(cls), xaeT12NarrowEnv(test, null, env), noms, smap, fsigs);
        } else {
          return true;
        }
      } else if (al_truthy(mF)) {
        const ef = xaeT12WalkNarrow(test, null, env, noms, smap, fsigs);
        if (al_truthy(hasB)) {
          xaeT12WalkList(tail(cl), xaeT12NarrowEnv(test, true, env), noms, smap, fsigs);
        } else {
          true;
        }
        return xaeT12WalkCond(tail(cls), ef, noms, smap, fsigs);
      } else {
        xaeT12Walk(test, env, noms, smap, fsigs);
        if (al_truthy(hasB)) {
          xaeT12WalkList(tail(cl), xaeT12NarrowEnv(test, true, env), noms, smap, fsigs);
        } else {
          true;
        }
        if (al_truthy(more)) {
          return xaeT12WalkCond(tail(cls), xaeT12NarrowEnv(test, null, env), noms, smap, fsigs);
        } else {
          return true;
        }
      }
    }
  }
}

/**
 * Audits one `case`: its scrutinee, the arm keys when the scrutinee has a closed singleton-union type, and
 * every arm body.
 */
export function xaeT12WalkCase(args: unknown, env: unknown, noms: unknown, smap: unknown, fsigs: unknown): unknown {
  if ((!pairp(args))) {
    return true;
  } else {
    const ty = xaeT12ExprTy(head(args), env, fsigs, smap, noms);
    xaeT12Walk(head(args), env, noms, smap, fsigs);
    if ((pairp(ty) && al_eq(head(ty), sym("syms")))) {
      xaeT12ChkCaseArms(tail(ty), tail(args), null);
    } else if ((pairp(ty) && al_eq(head(ty), sym("syms-inf")))) {
      xaeT12ChkCaseArms(tail(ty), tail(args), true);
    } else {
      true;
    }
    return xaeT12WalkClBodies(tail(args), env, noms, smap, fsigs, null);
  }
}

/**
 * Statically rejects `(vec-set s i v)` / `(put s i v)` on a value whose static type is a declared struct or
 * ADT (a closed union with such a member included): structs are vectors at run time, so the write would reach
 * a field slot past its declared type and its invariant.  The seal is unconditional, matching the compiler,
 * `alien-verify` and `alien-lean`.
 */
export function xaeT12WalkStore(op: unknown, args: unknown, env: unknown, noms: unknown, smap: unknown, fsigs: unknown): unknown {
  const ty = (pairp(args) ? xaeT12EnvTy(head(args), env) : null);
  if ((pairp(ty) && al_eq(head(ty), sym("nom")))) {
    xaeRaise(("Type error: " + (op + (" on a value of struct or ADT type " + (tail(ty) + " is not allowed (it would bypass that type's declared field invariants)")))));
  } else {
    true;
  }
  return xaeT12WalkList(args, env, noms, smap, fsigs);
}

/** True when `e` is an unshadowed `and` (for `pol = t`) or `or` (for `pol = nil`) short-circuit form. */
// local
function xaeT12ScMatchP(e: unknown, pol: boolean, env: unknown): boolean {
  return (
    pairp(e)
      ? (
        symbolp(head(e))
          ? (
            (!(head(e) === null))
              ? (() => {
                const hn = stringDowncase(al_str(head(e)));
                return (al_equal(hn, (al_truthy(pol) ? "and" : "or")) && al_bool((!env.has(hn))));
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** Audits `e` and computes its `pol`-narrowed scope in one O(N) pass without re-traversing nested `and`/`or`. */
// local
function xaeT12WalkNarrow(e: unknown, pol: boolean, env: unknown, noms: unknown, smap: unknown, fsigs: unknown): unknown {
  if (al_truthy(xaeT12ScMatchP(e, pol, env))) {
    return xaeT12WalkScEnv(tail(e), pol, env, noms, smap, fsigs, true);
  } else {
    xaeT12Walk(e, env, noms, smap, fsigs);
    return xaeT12NarrowEnv(e, pol, env);
  }
}

/** Walks short-circuit `and`/`or` operands once, computing the final narrowed scope only when `need-env` is true. */
// local
function xaeT12WalkScEnv(args: unknown, pol: boolean, env: unknown, noms: unknown, smap: unknown, fsigs: unknown, needEnv: boolean): unknown {
  if ((!pairp(args))) {
    return env;
  } else if ((!pairp(tail(args)))) {
    if (al_truthy(needEnv)) {
      return xaeT12WalkNarrow(head(args), pol, env, noms, smap, fsigs);
    } else {
      xaeT12Walk(head(args), env, noms, smap, fsigs);
      return env;
    }
  } else {
    return xaeT12WalkScEnv(tail(args), pol, xaeT12WalkNarrow(head(args), pol, env, noms, smap, fsigs), noms, smap, fsigs, needEnv);
  }
}

/** Audits short-circuit `and` / `or` operands sequentially, propagating truthy or falsy narrowings forward. */
export function xaeT12WalkSc(args: unknown, pol: boolean, env: unknown, noms: unknown, smap: unknown, fsigs: unknown): unknown {
  xaeT12WalkScEnv(args, pol, env, noms, smap, fsigs, null);
  return true;
}

/**
 * Walks one expression for the Wave-T12 static audits, threading the scope of names whose static type is a
 * closed singleton union or a declared struct/ADT.
 */
export function xaeT12Walk(e: unknown, env: unknown, noms: unknown, smap: unknown, fsigs: unknown): unknown {
  if ((!pairp(e))) {
    return true;
  } else if ((!(symbolp(head(e)) && (!(head(e) === null))))) {
    return xaeT12WalkList(e, env, noms, smap, fsigs);
  } else {
    const hn = stringDowncase(al_str(head(e)));
    const args = tail(e);
    if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit") || al_equal(hn, "quasiquote"))) {
      return true;
    } else if (al_equal(hn, "pack-dyn")) {
      if ((pairp(args) && pairp(tail(args)))) {
        return xaeT12Walk(head(tail(args)), env, noms, smap, fsigs);
      } else {
        return true;
      }
    } else if ((al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "defun-local"))) {
      return xaeT12WalkDef(args, env, noms, smap, fsigs);
    } else if (al_equal(hn, "lambda")) {
      return xaeT12WalkLambda(args, env, noms, smap, fsigs);
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
      return xaeT12WalkLet(hn, args, env, noms, smap, fsigs);
    } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
      return xaeT12WalkBind(args, env, noms, smap, fsigs);
    } else if (al_equal(hn, "if")) {
      return xaeT12WalkIf(args, env, noms, smap, fsigs);
    } else if (al_equal(hn, "cond")) {
      return xaeT12WalkCond(args, env, noms, smap, fsigs);
    } else if ((al_equal(hn, "and") && (!env.has("and")))) {
      return xaeT12WalkSc(args, true, env, noms, smap, fsigs);
    } else if ((al_equal(hn, "or") && (!env.has("or")))) {
      return xaeT12WalkSc(args, null, env, noms, smap, fsigs);
    } else if (al_equal(hn, "case")) {
      return xaeT12WalkCase(args, env, noms, smap, fsigs);
    } else if (al_equal(hn, "vec-set")) {
      return xaeT12WalkStore("vec-set", args, env, noms, smap, fsigs);
    } else if (al_equal(hn, "put")) {
      return xaeT12WalkStore("put", args, env, noms, smap, fsigs);
    } else if (al_equal(hn, "match")) {
      if (pairp(args)) {
        xaeT12Walk(head(args), env, noms, smap, fsigs);
      } else {
        true;
      }
      return xaeT12WalkClBodies(tail(args), env, noms, smap, fsigs, true);
    } else if (al_equal(hn, "recv-match")) {
      return xaeT12WalkClBodies(args, env, noms, smap, fsigs, true);
    } else if ((al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type") ||
      al_equal(hn, "trait") ||
      al_equal(hn, "export") ||
      al_equal(hn, "import") ||
      al_equal(hn, "defmacro"))) {
      return true;
    } else {
      return xaeT12WalkList(args, env, noms, smap, fsigs);
    }
  }
}

/**
 * Collects the lowercase names of every declared struct and ADT: the Wave-T12 struct-write seal is
 * unconditional, so a `vec-set` into any value whose static type is a declared `struct` or `data` type is
 * rejected here exactly as the compiler, `alien-verify` and `alien-lean` reject it, whether or not the
 * declaration carries a refinement field invariant.
 */
export function xaeT12CollectNoms(forms: unknown, acc: unknown, smap: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    if ((!(pairp(f) && symbolp(head(f)) && (!(head(f) === null))))) {
      return xaeT12CollectNoms(tail(forms), acc, smap);
    } else {
      const hn = stringDowncase(al_str(head(f)));
      if (((al_equal(hn, "progn") || al_equal(hn, "module")) && al_truthy(xaeCaseProperP(f)))) {
        return xaeT12CollectNoms(tail(forms), xaeT12CollectNoms(tail(f), acc, smap), smap);
      } else if ((al_equal(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0n) >= 3n))) {
        return xaeT12CollectNoms(tail(forms), xaeT12CollectNoms([nth(2n, f)], acc, smap), smap);
      } else if (((al_equal(hn, "struct") || al_equal(hn, "defstruct") || al_equal(hn, "data")) &&
        pairp(tail(f)))) {
        return xaeT12CollectNoms(tail(forms), xaeT12AddNom(head(tail(f)), acc), smap);
      } else {
        return xaeT12CollectNoms(tail(forms), acc, smap);
      }
    }
  }
}

/** Records one declaration header's lowercase type name, accepting both plain and generic `(Name T ...)` headers. */
export function xaeT12AddNom(hdr: unknown, acc: unknown): unknown {
  if ((symbolp(hdr) && (!(hdr === null)))) {
    return mapPut(acc, stringDowncase(al_str(hdr)), true);
  } else if ((pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null)))) {
    return mapPut(acc, stringDowncase(al_str(head(hdr))), true);
  } else {
    return acc;
  }
}

/**
 * Node budget of the free-variable scan of an alias predicate; a predicate past the budget is accepted, so
 * the check never turns a pathological but legal predicate into an evaluation error.  Mirrors
 * `xa-ref-fv-lim` in `src/xa_comp_refine.aln`.
 */
export function xaeT12FvLim(): unknown {
  return 2048n;
}

/**
 * Binding and clause special forms the free-variable scan models exactly: their binders extend the scope and only
 * their expression positions are scanned (a `case` key and a `match` pattern are data). Mirrors the compiler's
 * `xa-ref-fv-binder-head-p` in `src/xa_comp_refine.aln`.
 */
export function xaeT12FvBinderHeadP(s: string): boolean {
  return (
    al_equal(s, "let") ||
    (
      al_equal(s, "let*") ||
      (
        al_equal(s, "lambda") ||
        (
          al_equal(s, "par-let") ||
          (
            al_equal(s, "bind") ||
            (
              al_equal(s, "mv-let") ||
              (
                al_equal(s, "if-some") ||
                (
                  al_equal(s, "when-some") ||
                  (
                    al_equal(s, "if-match") ||
                    (
                      al_equal(s, "when-match") ||
                      (
                        al_equal(s, "case") ||
                        (al_equal(s, "match") || (al_equal(s, "recv-match") || al_equal(s, "cond")))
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
 * Heads whose sub-expression the scan skips: `quote` and a vector literal, whose data are not expressions (a `quasiquote`
 * template is data too, but its holes are code: `xae-t12-qq-code`). Every other form has all of its arguments scanned,
 * so an unmodelled binder fails closed instead of waving the whole predicate through (a `case` or `match` anywhere in
 * it used to let `(case p ((0) t) (t (= p y)))` read the use site's `y`).
 */
export function xaeT12FvOpaqueHeadP(s: string): boolean {
  return (al_equal(s, "quote") || al_equal(s, "__xa_vec_lit"));
}

/** True for a well-formed `(quasiquote T)` form. Mirrors the compiler's `xa-ref-qq-form-p`. */
export function xaeT12QqFormP(e: unknown): boolean {
  return (
    pairp(e) &&
    (
      symbolp(head(e)) &&
      (
        al_bool((!(head(e) === null))) &&
        (
          al_equal(stringDowncase(al_str(head(e))), "quasiquote") &&
          (pairp(tail(e)) && al_bool((tail(tail(e)) === null)))
        )
      )
    )
  );
}

/**
 * The code of a `(quasiquote T)` form: the operands of its depth-0 `,` / `,@` holes, or nil for a malformed form. Every
 * other part of `T` is data, never a reference, a call or a `lambda`. Mirrors the compiler's `xa-ref-qq-code`.
 */
export function xaeT12QqCode(e: unknown): unknown {
  if (al_truthy(xaeT12QqFormP(e))) {
    return xaeT12QqHoles([cons(head(tail(e)), 0n)], null);
  } else {
    return null;
  }
}

/**
 * Collects the operands of the depth-0 holes of the templates on a `(template . depth)` worklist with the nesting depth
 * `xae-eval-qq` tracks: a nested backquote deepens a template, a hole at a positive depth only shallows it, and each
 * element of a vector literal is a template of its own, whether the reader gave it as a vector (`` `#(a ,y) ``, how
 * alien-eval reads `#(...)`) or as an `__xa_vec_lit` list. Mirrors the compiler's `xa-chk-push-qq-unq-raw`: dropping a
 * vector's holes let a free `y`, a captured `even-p` and a self-naming alias through every static check.
 */
export function xaeT12QqHoles(stk: unknown, acc: unknown): unknown {
  if ((!pairp(stk))) {
    return acc;
  } else {
    const e = head(head(stk));
    const d = tail(head(stk));
    const rem = tail(stk);
    const hs = ((pairp(e) && symbolp(head(e)) && (!(head(e) === null))) ? stringDowncase(al_str(head(e))) : "");
    const one = (pairp(e) && (pairp(tail(e)) && al_bool((tail(tail(e)) === null))));
    if (vecp(e)) {
      return xaeT12QqHoles(xaeT12QqPushVec(e, al_wrap((al_len(e) - 1n)), d, rem), acc);
    } else if ((!pairp(e))) {
      return xaeT12QqHoles(rem, acc);
    } else if (al_equal(hs, "__xa_vec_lit")) {
      return xaeT12QqHoles(xaeT12QqPushElems(tail(e), d, rem), acc);
    } else if ((al_truthy(one) && (al_equal(hs, "unquote") || al_equal(hs, "unquote-splicing")))) {
      if ((d === 0n)) {
        return xaeT12QqHoles(rem, cons(head(tail(e)), acc));
      } else {
        return xaeT12QqHoles(cons(cons(head(tail(e)), al_wrap((d - 1n))), rem), acc);
      }
    } else if ((al_truthy(one) && al_equal(hs, "quasiquote"))) {
      return xaeT12QqHoles(cons(cons(head(tail(e)), al_wrap((d + 1n))), rem), acc);
    } else {
      return xaeT12QqHoles(cons(cons(head(e), d), cons(cons(tail(e), d), rem)), acc);
    }
  }
}

/** Pushes every element of a vector template, from index `i` down, onto a `(template . depth)` worklist. */
export function xaeT12QqPushVec(v: unknown, i: bigint, d: bigint, stk: unknown): unknown {
  if ((i < 0n)) {
    return stk;
  } else {
    return xaeT12QqPushVec(v, al_wrap((i - 1n)), d, cons(cons(al_at(v, i), d), stk));
  }
}

/**
 * Pushes every element of a vector literal's element list onto a `(template . depth)` worklist, a dotted tail as one
 * more element.
 */
export function xaeT12QqPushElems(xs: unknown, d: bigint, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaeT12QqPushElems(tail(xs), d, cons(cons(head(xs), d), stk));
  } else if ((xs === null)) {
    return stk;
  } else {
    return cons(cons(xs, d), stk);
  }
}

/**
 * Core special forms, which no local binding shadows: `(let ((or f)) (or a b))` still means the special form. Mirrors
 * the compiler's `xa-chk-shape-special-p`.
 */
export function xaeT12SpecialP(s: string): boolean {
  return (
    al_equal(s, "if") ||
    (
      al_equal(s, "let") ||
      (
        al_equal(s, "par-let") ||
        (
          al_equal(s, "let*") ||
          (
            al_equal(s, "quote") ||
            (
              al_equal(s, "setq") ||
              (
                al_equal(s, "while") ||
                (
                  al_equal(s, "lambda") ||
                  (
                    al_equal(s, "bind") ||
                    (
                      al_equal(s, "mv-let") ||
                      (
                        al_equal(s, "case") ||
                        (
                          al_equal(s, "cond") ||
                          (
                            al_equal(s, "defvar") ||
                            (
                              al_equal(s, "match") ||
                              (
                                al_equal(s, "recv-match") ||
                                (
                                  al_equal(s, "def") ||
                                  (
                                    al_equal(s, "defun") ||
                                    (
                                      al_equal(s, "def-") ||
                                      (
                                        al_equal(s, "defun-local") ||
                                        (
                                          al_equal(s, "return-val") ||
                                          (
                                            al_equal(s, "progn") ||
                                            (
                                              al_equal(s, "and") ||
                                              (
                                                al_equal(s, "or") ||
                                                (
                                                  al_equal(s, "with-arena") ||
                                                  (
                                                    al_equal(s, "catch-return") ||
                                                    (
                                                      al_equal(s, "values") ||
                                                      (
                                                        al_equal(s, "future") ||
                                                        (
                                                          al_equal(s, "->>") ||
                                                          (al_equal(s, "quasiquote") || (al_equal(s, "unquote") || al_equal(s, "unquote-splicing")))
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

/** Names that are values in their own right rather than references: `t`, `nil`, `_`, a keyword, an effect token. */
export function xaeT12FvLiteralSymP(x: unknown): boolean {
  return (
    (x === null)
      ? true
      : (
        al_eq(x, true)
          ? true
          : (() => {
            const s = stringDowncase(al_str(x));
            return (
              al_equal(s, "t") ||
              (
                al_equal(s, "nil") ||
                (
                  al_equal(s, "_") ||
                  (
                    al_bool((al_len(s) > 0n)) &&
                    (al_bool((al_at(s, 0n) === 58n)) || al_bool((al_at(s, 0n) === 33n)))
                  )
                )
              )
            );
          })()
      )
  );
}

/** Name bound by one `let` binding or `lambda` parameter entry (`x`, `(x e)`, `((x T) e)`, `(x T pred)`). */
export function xaeT12FvBndName(b: unknown): unknown {
  if (symbolp(b)) {
    return b;
  } else if ((!pairp(b))) {
    return null;
  } else if (symbolp(head(b))) {
    return head(b);
  } else if ((pairp(head(b)) && symbolp(head(head(b))))) {
    return head(head(b));
  } else {
    return null;
  }
}

/** Adds every name a binding or parameter list introduces to the scope map. */
export function xaeT12FvAddNames(bs: unknown, sc: unknown): unknown {
  if ((!pairp(bs))) {
    return sc;
  } else {
    const nm = xaeT12FvBndName(head(bs));
    return xaeT12FvAddNames(tail(bs), ((symbolp(nm) && (!(nm === null))) ? mapPut(sc, stringDowncase(al_str(nm)), true) : sc));
  }
}

/** Pushes every initializer expression of a `let` binding list onto the scan worklist under scope `sc`. */
export function xaeT12FvPushInits(bs: unknown, sc: unknown, stk: unknown): unknown {
  if ((!pairp(bs))) {
    return stk;
  } else {
    const b = head(bs);
    return xaeT12FvPushInits(tail(bs), sc, ((pairp(b) && pairp(tail(b))) ? cons(cons(nth(1n, b), sc), stk) : stk));
  }
}

/** Pushes every form of a body list onto the scan worklist under scope `sc`. */
export function xaeT12FvPushBody(es: unknown, sc: unknown, stk: unknown): unknown {
  if ((!pairp(es))) {
    return stk;
  } else {
    return xaeT12FvPushBody(tail(es), sc, cons(cons(head(es), sc), stk));
  }
}

/**
 * Pushes every initializer of a `let*` binding list under the scope in effect AT that binding: the names earlier
 * bindings introduce and no later one, so `(let* ((a y) (y 1)) (= p a))` cannot back-shadow the free `y`.
 */
export function xaeT12FvPushInitsSeq(bs: unknown, sc: unknown, stk: unknown): unknown {
  if ((!pairp(bs))) {
    return stk;
  } else {
    const b = head(bs);
    const nm = xaeT12FvBndName(b);
    const nstk = ((pairp(b) && pairp(tail(b))) ? cons(cons(nth(1n, b), sc), stk) : stk);
    return xaeT12FvPushInitsSeq(tail(bs), ((symbolp(nm) && (!(nm === null))) ? mapPut(sc, stringDowncase(al_str(nm)), true) : sc), nstk);
  }
}

/**
 * True when a bare pattern symbol binds a variable: not `_`, `t` or `nil`, no qualified constructor name and no ADT
 * variant (registered, or declared in the program under `__t12var:`). Mirrors the compiler's `xa-ref-pat-var-p`.
 */
export function xaeT12FvPatVarP(x: unknown, smap: unknown): boolean {
  return (
    symbolp(x)
      ? (
        (!(x === null))
          ? (
            (!(al_eq(x, true)))
              ? (() => {
                const s = stringDowncase(al_str(x));
                return (
                  al_bool((!(al_equal(s, "_")))) &&
                  (
                    al_bool((!(al_equal(s, "t")))) &&
                    (
                      al_bool((!(al_equal(s, "nil")))) &&
                      (
                        (al_bool((al_len(s) === 0n)) || al_bool((!(al_at(s, 0n) === 58n)))) &&
                        (
                          al_bool((stringFind(s, "/", 0n) < 0n)) &&
                          (
                            al_bool((xaeDvarLookup(x, smap) === null)) &&
                            al_bool(((smap.get(stringToSymbol(("__t12var:" + s))) ?? null) === null))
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
      )
      : null
  );
}

/**
 * Marks every ADT variant a program's `data` declarations introduce under `__t12var:<name>`, so the static scans
 * tell a nullary constructor pattern from a pattern variable before any `data` form is evaluated.
 */
export function xaeT12CollectVars(forms: unknown, smap: unknown): unknown {
  if ((!pairp(forms))) {
    return smap;
  } else {
    const f = head(forms);
    return xaeT12CollectVars(tail(forms), (
      (pairp(f) && symbolp(head(f)) && (!(head(f) === null)) && al_truthy(xaeCaseProperP(f)))
        ? (() => {
          const hn = stringDowncase(al_str(head(f)));
          if ((al_equal(hn, "progn") || al_equal(hn, "module"))) {
            return xaeT12CollectVars(tail(f), smap);
          } else if ((al_equal(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0n) >= 3n))) {
            return xaeT12CollectVars([nth(2n, f)], smap);
          } else if ((al_equal(hn, "data") && pairp(tail(f)))) {
            return xaeT12PutVars(tail(tail(f)), smap);
          } else {
            return smap;
          }
        })()
        : smap
    ));
  }
}

/** Records each variant name of one `data` declaration, bare (`Non`) or with fields (`(Som v)`). */
export function xaeT12PutVars(vs: unknown, smap: unknown): unknown {
  if ((!pairp(vs))) {
    return smap;
  } else if ((symbolp(head(vs)) && (!(head(vs) === null)))) {
    return xaeT12PutVars(tail(vs), mapPut(smap, stringToSymbol(("__t12var:" + stringDowncase(al_str(head(vs))))), true));
  } else if ((pairp(head(vs)) && symbolp(head(head(vs))) && (!(head(head(vs)) === null)))) {
    return xaeT12PutVars(tail(vs), mapPut(smap, stringToSymbol(("__t12var:" + stringDowncase(al_str(head(head(vs)))))), true));
  } else {
    return xaeT12PutVars(tail(vs), smap);
  }
}

/**
 * Adds the variables a `match` pattern binds to the scope map, handling `record` puns/sub-patterns and `(: pat T)`
 * type patterns without treating keys, default expressions, or types as binders.
 */
export function xaeT12FvPatNames(stk: unknown, smap: unknown, sc: unknown): unknown {
  if ((!pairp(stk))) {
    return sc;
  } else if (pairp(head(stk))) {
    const p = head(stk);
    const hs = ((symbolp(head(p)) && (!(head(p) === null))) ? stringDowncase(al_str(head(p))) : "");
    if ((al_equal(hs, "") || al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit"))) {
      return xaeT12FvPatNames(tail(stk), smap, sc);
    } else if (al_equal(hs, "record")) {
      return xaeT12FvPatNames(xaeT12ePatRecItems(tail(p), tail(stk)), smap, sc);
    } else if ((al_equal(hs, ":") && al_truthy(xaeCaseProperP(p)) && (xaeProperListLenLoop(p, 0n) === 3n))) {
      return xaeT12FvPatNames(cons(nth(1n, p), tail(stk)), smap, sc);
    } else {
      return xaeT12FvPatNames(xaeT12PushElems(tail(p), tail(stk)), smap, sc);
    }
  } else if (al_truthy(xaeT12FvPatVarP(head(stk), smap))) {
    return xaeT12FvPatNames(tail(stk), smap, mapPut(sc, stringDowncase(al_str(head(stk))), true));
  } else {
    return xaeT12FvPatNames(tail(stk), smap, sc);
  }
}

/** True for a `cond` / `case` catch-all clause head (`t` or `else`). */
export function xaeT12FvDefHeadP(hd: unknown): boolean {
  return (
    symbolp(hd)
      ? (
        (!(hd === null))
          ? (() => {
            const s = stringDowncase(al_str(hd));
            return (al_equal(s, "t") || al_equal(s, "else"));
          })()
          : null
      )
      : null
  );
}

/** True for the `(:after ms)` head of a `recv-match` timeout clause, which binds nothing. */
export function xaeT12RecvAfterP(c0: unknown): boolean {
  return (
    pairp(c0) &&
    (
      symbolp(head(c0)) &&
      (al_bool((!(head(c0) === null))) && al_equal(stringDowncase(al_str(head(c0))), ":after"))
    )
  );
}

/** Scope a `match` / `recv-match` clause guard and body see: the clause pattern's variables, none for a bare `else`. */
export function xaeT12ClauseBinds(pat: unknown, smap: unknown, sc: unknown): unknown {
  if ((symbolp(pat) && (!(pat === null)) && al_equal(stringDowncase(al_str(pat)), "else"))) {
    return sc;
  } else {
    return xaeT12FvPatNames([pat], smap, sc);
  }
}

/**
 * Pushes the expression positions of `cond` (mode 0: test and body), `case` (1: body only, the keys are datums) and
 * `match` / `recv-match` (2: guard and body under the clause pattern's variables, an `(:after ms)` clause unscoped).
 */
export function xaeT12FvPushClauses(cls: unknown, sc: unknown, mode: bigint, smap: unknown, stk: unknown): unknown {
  if ((!pairp(cls))) {
    return stk;
  } else if ((!pairp(head(cls)))) {
    return xaeT12FvPushClauses(tail(cls), sc, mode, smap, cons(cons(head(cls), sc), stk));
  } else if ((mode === 0n)) {
    return xaeT12FvPushClauses(tail(cls), sc, mode, smap, xaeT12FvPushBody((al_truthy(xaeT12FvDefHeadP(head(head(cls)))) ? tail(head(cls)) : head(cls)), sc, stk));
  } else if ((mode === 1n)) {
    return xaeT12FvPushClauses(tail(cls), sc, mode, smap, xaeT12FvPushBody(tail(head(cls)), sc, stk));
  } else if (al_truthy(xaeT12RecvAfterP(head(head(cls))))) {
    return xaeT12FvPushClauses(tail(cls), sc, mode, smap, xaeT12FvPushBody(tail(head(head(cls))), sc, xaeT12FvPushBody(tail(head(cls)), sc, stk)));
  } else {
    return xaeT12FvPushClauses(tail(cls), sc, mode, smap, xaeT12eFvPushPatCode(
      head(head(cls)),
      sc,
      smap,
      xaeT12FvPushBody(tail(head(cls)), xaeT12ClauseBinds(head(head(cls)), smap, sc), stk)
    ));
  }
}

/**
 * Pushes the predicates of a refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper as the
 * checks read it (`xae-t12-preds-for`), under the scope extended with its binder, and those of every field spec of an
 * inline record (`xae-t12-rec-leaves`) or element and key spec of a container (`xae-t12-ctr-elems`) under the same
 * scope, where the record or element check runs. Mirrors `xa-ref-fv-push-spec`.
 */
export function xaeT12FvPushSpec(texpr: unknown, sc: unknown, smap: unknown, stk: unknown): unknown {
  const u = xaeT12UnwrapOpt(texpr);
  if (al_truthy(xaeT12RefineP(u, smap, new Map()))) {
    return xaeT12FvPushBody(tail(tail(u)), mapPut(sc, stringDowncase(al_str(head(tail(u)))), true), stk);
  } else if (al_truthy(xaeT15RecordFormP(u))) {
    return xaeT12FvPushLeaves(xaeT12RecLeaves([u], null), sc, smap, stk);
  } else if (pairp(xaeT12CtrElems(u, smap))) {
    return xaeT12FvPushLeaves(xaeT12CtrElems(u, smap), sc, smap, stk);
  } else {
    return stk;
  }
}

/**
 * The key and element types of a container annotation whose elements a Wave-T18D refinement may check: `(list E)`,
 * `(vec E)`, `(vec E N)`, `(pvec E)`, `(map K V)` and the unique `(!vec E)`, `(!vec E N)`, `(!map K V)`, unless the
 * unit declares a type of that head; nil for any other type. Mirrors the compiler's `xa-ref-ctr-elems`.
 */
export function xaeT12CtrElems(u: unknown, smap: unknown): unknown {
  if ((!(pairp(u) && al_truthy(xaeCaseProperP(u)) && symbolp(head(u)) && (!(head(u) === null))))) {
    return null;
  } else {
    const h = stringDowncase(al_str(head(u)));
    const n = xaeProperListLenLoop(u, 0n);
    if ((!(xaeLookupTdeclArity(h, smap) === null))) {
      return null;
    } else if (((n === 2n) &&
      (al_equal(h, "list") ||
        al_equal(h, "vec") ||
        al_equal(h, "vector") ||
        al_equal(h, "pvec") ||
        al_equal(h, "!vec")))) {
      return [head(tail(u))];
    } else if (((n === 3n) &&
      (al_equal(h, "vec") || al_equal(h, "vector") || al_equal(h, "!vec")) &&
      al_truthy(xaeT12LenIdxP(nth(2n, u))))) {
      return [head(tail(u))];
    } else if (((n === 3n) && (al_equal(h, "map") || al_equal(h, "!map")))) {
      return [head(tail(u)), nth(2n, u)];
    } else {
      return null;
    }
  }
}

/**
 * `xae-t12-ctr-elems` of a non-unique container, whose element and key types the compiler refines (Wave-T18D); a
 * unique `(!vec E)` / `(!map K V)` carries no element refinement.
 */
export function xaeT12CtrRefElems(u: unknown, smap: unknown): unknown {
  if ((pairp(u) &&
    symbolp(head(u)) &&
    (!(head(u) === null)) &&
    al_truthy(stringEqAt(al_str(head(u)), 0n, "!")))) {
    return null;
  } else {
    return xaeT12CtrElems(u, smap);
  }
}

/**
 * True for the length index of a length-indexed `(vec E N)`: an integer literal or a symbol (a header length
 * variable), as the compiler's `xa-ref-len-idx-p` reads it.
 */
export function xaeT12LenIdxP(x: unknown): boolean {
  return al_or(
    integerp(x),
    () => (
      (symbolp(x) && (!(x === null)))
        ? true
        : (
          pairp(x)
            ? (
              al_truthy(xaeCaseProperP(x))
                ? (
                  symbolp(head(x)) &&
                  (
                    al_bool((!(head(x) === null))) &&
                    (
                      al_equal(al_str(head(x)), "+") ||
                      (al_equal(al_str(head(x)), "-") || al_equal(al_str(head(x)), "*"))
                    )
                  )
                )
                : null
            )
            : null
        )
    )
  );
}

/** `xae-t12-fv-push-spec` over the field types of a record (`xae-t12-rec-leaves`), none of them a record. */
export function xaeT12FvPushLeaves(ts: unknown, sc: unknown, smap: unknown, stk: unknown): unknown {
  if ((!pairp(ts))) {
    return stk;
  } else {
    return xaeT12FvPushLeaves(tail(ts), sc, smap, xaeT12FvPushSpec(head(ts), sc, smap, stk));
  }
}

/**
 * Field types of the inline records on a worklist, each read through its nullable `(? ...)` wrappers: every `(:k T)` /
 * `(:k :opt T)` field type that is no record itself, a nested record contributing its own fields instead; an `&open`
 * row holds no type. Mirrors the compiler's `xa-ref-rec-leaves`.
 */
export function xaeT12RecLeaves(stk: unknown, acc: unknown): unknown {
  if ((!pairp(stk))) {
    return acc;
  } else {
    const u = xaeT12UnwrapOpt(head(stk));
    if (al_truthy(xaeT15RecordFormP(u))) {
      return xaeT12RecLeaves(xaeT12RecTypes(tail(u), tail(stk)), acc);
    } else {
      return xaeT12RecLeaves(tail(stk), cons(u, acc));
    }
  }
}

/** Pushes the type of every `(:k T)` / `(:k :opt T)` item of a record's items onto `stk`. */
export function xaeT12RecTypes(items: unknown, stk: unknown): unknown {
  if ((!pairp(items))) {
    return stk;
  } else if ((pairp(head(items)) &&
    al_truthy(xaeCaseProperP(head(items))) &&
    (xaeProperListLenLoop(head(items), 0n) >= 2n))) {
    return xaeT12RecTypes(tail(items), cons(head(reverse(head(items))), stk));
  } else {
    return xaeT12RecTypes(tail(items), stk);
  }
}

/** The type inside every nullable `(? ...)` wrapper of a type annotation. */
export function xaeT12UnwrapOpt(texpr: unknown): unknown {
  if (al_truthy(xaeT12OptTypeP(texpr))) {
    return xaeT12UnwrapOpt(head(tail(texpr)));
  } else {
    return texpr;
  }
}

/**
 * The types directly inside a type the refinement checks read through, its `(? ...)` wrappers already peeled: the
 * field types of an inline record (`xae-t12-rec-leaves`) or the key and element types of a container
 * (`xae-t12-ctr-elems`); nil for any other type. Mirrors the compiler's `xa-ref-type-kids`.
 */
export function xaeT12TypeKids(u: unknown, smap: unknown): unknown {
  if (al_truthy(xaeT15RecordFormP(u))) {
    return xaeT12RecLeaves([u], null);
  } else {
    return xaeT12CtrElems(u, smap);
  }
}

/**
 * The leaf types of a worklist of types read through `(? ...)` wrappers, inline record field types and container key
 * and element types (`xae-t12-type-kids`): the positions whose refinement specs a record or element check runs.
 * Mirrors the compiler's `xa-ref-spec-leaves`.
 */
export function xaeT12SpecLeaves(stk: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(stk))) {
    return acc;
  } else {
    const u = xaeT12UnwrapOpt(head(stk));
    const ks = xaeT12TypeKids(u, smap);
    if (pairp(ks)) {
      return xaeT12SpecLeaves(append(ks, tail(stk)), smap, acc);
    } else {
      return xaeT12SpecLeaves(tail(stk), smap, cons(u, acc));
    }
  }
}

/**
 * True for an alias target the compiler's container alias table holds besides a plain name: a container form
 * (`xae-t12-ctr-elems`) or a nullable `(? T)` (`xa-ref-talias-target-p`).
 */
export function xaeT12CtrFormP(tg: unknown, smap: unknown): boolean {
  return (pairp(xaeT12CtrElems(tg, smap)) ? true : xaeT12OptTypeP(tg));
}

/** True for a typed `let` binding `((name T) init)`. */
export function xaeT12TypedBndP(b: unknown): boolean {
  return (
    pairp(b)
      ? (pairp(tail(b)) ? ((tail(tail(b)) === null) ? xaeT12TypedVarP(head(b)) : null) : null)
      : null
  );
}

/**
 * Pushes the inline spec predicates of each typed binding of a `let` / `par-let` (`seq` nil) or `let*` (`seq` t)
 * binding list under the scope its check sees (`xae-eval-let-bnds-d`, `xae-eval-letstar-bnds-d`): the outer scope and
 * the binder itself, plus every earlier binder of a `let*`. Mirrors `xa-ref-fv-push-bnd-specs`.
 */
export function xaeT12FvPushBndSpecs(bs: unknown, sc: unknown, seq: boolean, smap: unknown, stk: unknown): unknown {
  if ((!pairp(bs))) {
    return stk;
  } else {
    const bsc = xaeT12FvAddNames([head(bs)], sc);
    return xaeT12FvPushBndSpecs(tail(bs), (al_truthy(seq) ? bsc : sc), seq, smap, (
      al_truthy(xaeT12TypedBndP(head(bs)))
        ? xaeT12FvPushSpec(head(tail(head(head(bs)))), bsc, smap, stk)
        : stk
    ));
  }
}

/**
 * Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `sc`, which binds
 * every variable. Mirrors `xa-ref-fv-push-var-specs`.
 */
export function xaeT12FvPushVarSpecs(vs: unknown, sc: unknown, smap: unknown, stk: unknown): unknown {
  if ((!pairp(vs))) {
    return stk;
  } else if (al_truthy(xaeT12TypedVarP(head(vs)))) {
    return xaeT12FvPushVarSpecs(tail(vs), sc, smap, xaeT12FvPushSpec(head(tail(head(vs))), sc, smap, stk));
  } else {
    return xaeT12FvPushVarSpecs(tail(vs), sc, smap, stk);
  }
}

/**
 * Pushes the inline refinements of a `lambda`'s parameters (the `(x T pred)` slot and an inline spec's predicates)
 * and of its `->` return under its parameter scope: an inline spec's predicates, and the predicate of a two-element
 * `(Alias pred)` return over a 0-arity declared type under the scope plus `result`, which the compiled always-on guard
 * binds. Mirrors the compiler's `xa-ref-fv-push-lam-refs` and `xa-ref-fv-push-lam-ret`.
 */
export function xaeT12FvPushLamRefs(ps: unknown, rest: unknown, sc: unknown, smap: unknown, stk: unknown): unknown {
  const rr = (
    (pairp(rest) &&
      symbolp(head(rest)) &&
      (!(head(rest) === null)) &&
      al_equal(stringDowncase(al_str(head(rest))), "->") &&
      pairp(tail(rest)))
      ? head(tail(rest))
      : null
  );
  const s1 = ((rr === null) ? stk : ((pairp(rr) &&
    al_truthy(xaeCaseProperP(rr)) &&
    (xaeProperListLenLoop(rr, 0n) === 2n) &&
    (pairp(head(rr)) ||
      (symbolp(head(rr)) &&
        (!(head(rr) === null)) &&
        al_truthy((() => {
          const ar = xaeLookupTdeclArity(stringDowncase(al_str(head(rr))), smap);
          return (al_bool((!(ar === null))) && al_bool((ar === 0n)));
        })()))) &&
    al_truthy(xaeT12RetPredFormP(head(tail(rr)), smap, new Map()))) ? xaeT12FvPushSpec(head(rr), sc, smap, cons(cons(head(tail(rr)), mapPut(sc, "result", true)), stk)) : xaeT12FvPushSpec(rr, sc, smap, stk)));
  return xaeT12FvPushParamRefs(ps, sc, smap, s1);
}

/** Pushes the inline refinements of every `lambda` parameter entry. */
export function xaeT12FvPushParamRefs(ps: unknown, sc: unknown, smap: unknown, stk: unknown): unknown {
  if ((!pairp(ps))) {
    return stk;
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))))) {
    const p = head(ps);
    const s1 = xaeT12FvPushSpec(head(tail(p)), sc, smap, stk);
    return xaeT12FvPushParamRefs(tail(ps), sc, smap, (pairp(tail(tail(p))) ? cons(cons(nth(2n, p), sc), s1) : s1));
  } else {
    return xaeT12FvPushParamRefs(tail(ps), sc, smap, stk);
  }
}

/**
 * Pushes the expression positions of one modelled binding or clause form under the scopes its binders open, the
 * inline spec of a typed `let` / `let*` / `par-let` binder or `bind` / `mv-let` variable included: alien-eval checks
 * each where its binder is bound, so a free `y` in `(let (((a (i64 q (= q y))) p)) a)` read the use site's `y`.
 */
export function xaeT12FvPushBinder(e: unknown, sc: unknown, smap: unknown, rem: unknown): unknown {
  const hs = stringDowncase(al_str(head(e)));
  const bs = (pairp(tail(e)) ? head(tail(e)) : null);
  const nsc = xaeT12FvAddNames(bs, sc);
  if (al_equal(hs, "lambda")) {
    return xaeT12FvPushLamRefs(bs, tail(tail(e)), nsc, smap, xaeT12FvPushBody(xaeT12FvLamBody(e), nsc, rem));
  } else if ((al_equal(hs, "let") || al_equal(hs, "par-let"))) {
    return xaeT12FvPushBndSpecs(bs, sc, null, smap, xaeT12FvPushInits(bs, sc, xaeT12FvPushBody(tail(tail(e)), nsc, rem)));
  } else if (al_equal(hs, "let*")) {
    return xaeT12FvPushBndSpecs(bs, sc, true, smap, xaeT12FvPushInitsSeq(bs, sc, xaeT12FvPushBody(tail(tail(e)), nsc, rem)));
  } else if ((al_equal(hs, "if-some") || al_equal(hs, "when-some"))) {
    const sbs = ((pairp(bs) && symbolp(head(bs))) ? [bs] : bs);
    const snsc = xaeT12FvAddNames(sbs, sc);
    const rest = tail(tail(e));
    const thenEs = (al_equal(hs, "if-some") ? (pairp(rest) ? [head(rest)] : null) : rest);
    const elseEs = ((al_equal(hs, "if-some") && pairp(rest)) ? tail(rest) : null);
    return xaeT12FvPushBndSpecs(sbs, sc, true, smap, xaeT12FvPushInitsSeq(sbs, sc, xaeT12FvPushBody(thenEs, snsc, xaeT12FvPushBody(elseEs, sc, rem))));
  } else if ((al_equal(hs, "if-match") || al_equal(hs, "when-match"))) {
    const pat = xaeT12NthOr(1n, e);
    const scrut = xaeT12NthOr(2n, e);
    const rest = xaeT12Tail(3n, e);
    const psc = xaeT12ClauseBinds(pat, smap, sc);
    const thenEs = (al_equal(hs, "if-match") ? (pairp(rest) ? [head(rest)] : null) : rest);
    const elseEs = ((al_equal(hs, "if-match") && pairp(rest)) ? tail(rest) : null);
    return xaeT12eFvPushPatCode(
      pat,
      sc,
      smap,
      cons(cons(scrut, sc), xaeT12FvPushBody(thenEs, psc, xaeT12FvPushBody(elseEs, sc, rem)))
    );
  } else if ((al_equal(hs, "bind") || al_equal(hs, "mv-let"))) {
    return xaeT12FvPushVarSpecs(bs, nsc, smap, cons(
      cons((pairp(tail(tail(e))) ? head(tail(tail(e))) : null), sc),
      xaeT12FvPushBody((pairp(tail(tail(e))) ? tail(tail(tail(e))) : null), nsc, rem)
    ));
  } else if (al_equal(hs, "cond")) {
    return xaeT12FvPushClauses(tail(e), sc, 0n, smap, rem);
  } else if (al_equal(hs, "case")) {
    return cons(cons(bs, sc), xaeT12FvPushClauses(tail(tail(e)), sc, 1n, smap, rem));
  } else if (al_equal(hs, "recv-match")) {
    return xaeT12FvPushClauses(tail(e), sc, 2n, smap, rem);
  } else {
    return cons(cons(bs, sc), xaeT12FvPushClauses(tail(tail(e)), sc, 2n, smap, rem));
  }
}

/**
 * Body forms of a `lambda`, skipping the parameter list and an optional `-> RetType` annotation, whose two
 * tokens are types rather than expressions.
 */
export function xaeT12FvLamBody(e: unknown): unknown {
  const rest = tail(tail(e));
  if ((pairp(rest) &&
    symbolp(head(rest)) &&
    (!(head(rest) === null)) &&
    al_equal(stringDowncase(al_str(head(rest))), "->"))) {
    return tail(tail(rest));
  } else {
    return rest;
  }
}

/** Records call head `h` unless it names the binder, a name bound inside the predicate or a core special form. */
export function xaeT12FvAddHead(h: unknown, bsym: unknown, sc: unknown, hs: unknown): unknown {
  const s = stringDowncase(al_str(h));
  if ((al_equal(s, stringDowncase(al_str(bsym))) || sc.has(s) || al_truthy(xaeT12SpecialP(s)))) {
    return hs;
  } else {
    return mapPut(hs, s, true);
  }
}

/**
 * Worklist scan of an alias predicate rejecting any free value name: only the alias binder, a name bound
 * inside the predicate and a call head (a function name) may appear.  A refined alias is expanded at every
 * use site, so a free name would silently capture whatever the use site happens to bind under that name
 * (`(type EqY (i64 p (= p y)))` used on `(def f ((x EqY) (y i64)) ...)` would read the caller's `y`). Returns the
 * map `hs` extended with every free call head; a nil `ctx` only collects heads, and a `t` `ctx` every free value name
 * too (`xae-t12-free-refs`). Mirrors `xa-ref-fv-scan`.
 */
export function xaeT12FvScan(stk: unknown, bsym: unknown, ctx: unknown, hs: unknown, smap: unknown, n: bigint): unknown {
  if ((!pairp(stk))) {
    return hs;
  } else if ((n > xaeT12FvLim())) {
    return hs;
  } else {
    const it = head(stk);
    const e = head(it);
    const sc = tail(it);
    const rem = tail(stk);
    if (al_truthy(xaeT12FvLiteralSymP(e))) {
      return xaeT12FvScan(rem, bsym, ctx, hs, smap, al_wrap((n + 1n)));
    } else if ((symbolp(e) &&
      ((ctx === null) ||
        al_equal(stringDowncase(al_str(e)), stringDowncase(al_str(bsym))) ||
        sc.has(stringDowncase(al_str(e)))))) {
      return xaeT12FvScan(rem, bsym, ctx, hs, smap, al_wrap((n + 1n)));
    } else if ((symbolp(e) && al_eq(ctx, true))) {
      return xaeT12FvScan(rem, bsym, ctx, mapPut(hs, stringDowncase(al_str(e)), true), smap, al_wrap((n + 1n)));
    } else if (symbolp(e)) {
      return xaeRaise(("Type error: refinement predicate in " + (ctx + (" references free variable " + (al_str(e) + ("; only the binder " + (al_str(bsym) + " and function names may appear")))))));
    } else if ((!pairp(e))) {
      return xaeT12FvScan(rem, bsym, ctx, hs, smap, al_wrap((n + 1n)));
    } else if ((!al_truthy(xaeCaseProperP(e)))) {
      return xaeT12FvScan(rem, bsym, ctx, hs, smap, al_wrap((n + 1n)));
    } else if ((!symbolp(head(e)))) {
      return xaeT12FvScan(xaeT12FvPushBody(e, sc, rem), bsym, ctx, hs, smap, al_wrap((n + 1n)));
    } else if (al_truthy(xaeT12FvOpaqueHeadP(stringDowncase(al_str(head(e)))))) {
      return xaeT12FvScan(rem, bsym, ctx, hs, smap, al_wrap((n + 1n)));
    } else if (al_equal(stringDowncase(al_str(head(e))), "quasiquote")) {
      return xaeT12FvScan(xaeT12FvPushBody(xaeT12QqCode(e), sc, rem), bsym, ctx, hs, smap, al_wrap((n + 1n)));
    } else if (al_truthy(xaeT12FvBinderHeadP(stringDowncase(al_str(head(e)))))) {
      return xaeT12FvScan(xaeT12FvPushBinder(e, sc, smap, rem), bsym, ctx, hs, smap, al_wrap((n + 1n)));
    } else {
      return xaeT12FvScan(xaeT12FvPushBody(tail(e), sc, rem), bsym, ctx, xaeT12FvAddHead(head(e), bsym, sc, hs), smap, al_wrap((n + 1n)));
    }
  }
}

/** Runs the free-variable check over every predicate of one refined alias. */
export function xaeT12FvChkPreds(ps: unknown, bsym: unknown, ctx: string, smap: unknown): unknown {
  if ((!pairp(ps))) {
    return true;
  } else {
    const _r = xaeT12FvScan([cons(head(ps), new Map())], bsym, ctx, new Map(), smap, 0n);
    return xaeT12FvChkPreds(tail(ps), bsym, ctx, smap);
  }
}

/**
 * Checks one `(type Name Target)` form in one of two passes, as the compiler orders them (`xa-ref-collect-refs` and
 * `xa-ref-fv-chk-type-forms`, then `xa-ref-chk-no-self`, `xa-ref-chk-rec-self` and `xa-ref-chk-ctr-self`): `mode` 0 runs
 * the free-variable check, so a refined target may only constrain its own binder, and the specs a record, container or
 * nullable target holds (`xae-t12-spec-leaves`: record fields, container elements and keys, at any depth) theirs;
 * `mode` 1 refuses a refined target's predicate naming a refined, record, container or plain alias (`bans` slot 0), a
 * record target's spec naming a record or plain alias or a container alias reaching a record alias (slot 1), and a
 * container alias's element spec naming a container, plain or record alias (slot 2), each its own included, rather than
 * re-entering an alias being expanded: `(type L (record (:k (i64 p (let (((r L) (map ':k p))) t)))))` overflowed the
 * stack under `--check-contracts`. Reading record fields only, `(type BadCtr (vec (i64 p (= p y))))` and a record
 * field `(:v (vec (i64 p (= p y))))` read the caller's `y` here while every compiled build rejected them.
 */
export function xaeT12ChkAliasFv(f: unknown, smap: unknown, bans: unknown, mode: bigint): unknown {
  if ((!(pairp(f) &&
    (xaeProperListLenLoop(f, 0n) === 3n) &&
    (al_truthy(xaeT12RefineShapeP(nth(2n, f))) ||
      al_truthy(xaeT15RecordFormP(nth(2n, f))) ||
      al_truthy(xaeT12CtrFormP(nth(2n, f), smap)))))) {
    return true;
  } else {
    const tgt = nth(2n, f);
    const hdr = nth(1n, f);
    const nm = ((symbolp(hdr) && (!(hdr === null))) ? stringDowncase(al_str(hdr)) : ((pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null))) ? stringDowncase(al_str(head(hdr))) : ""));
    const tpset = (
      (pairp(hdr) && al_truthy(xaeCaseProperP(hdr)))
        ? xaeTparamSet(tail(hdr), new Map())
        : new Map()
    );
    const rec = xaeT15RecordFormP(tgt);
    const ctr = ((!al_truthy(rec)) ? xaeT12CtrFormP(tgt, smap) : null);
    const hit = ((mode === 0n) ? null : (al_truthy(rec) ? xaeT12RecSelfHit(xaeT12SpecLeaves([tgt], smap, null), al_at(bans, 1n), smap, tpset) : ((al_truthy(ctr) && symbolp(hdr)) ? xaeT12RecSelfHit(xaeT12SpecLeaves([tgt], smap, null), al_at(bans, 2n), smap, tpset) : (al_truthy(ctr) ? null : (al_truthy(xaeT12RefineBaseP(head(tgt), smap, tpset)) ? xaeT12NamesAlias(tail(tail(tgt)), al_at(bans, 0n), stringDowncase(al_str(head(tail(tgt))))) : null)))));
    if ((!(hit === null))) {
      return xaeRaise(("Type error: refinement predicate of " + (nm + (" may not name the refined type alias " + hit))));
    } else if ((mode === 1n)) {
      return true;
    } else if ((al_truthy(rec) || al_truthy(ctr))) {
      return xaeT12FvChkRec(xaeT12SpecLeaves([tgt], smap, null), ("type " + nm), smap, tpset);
    } else if ((!(al_truthy(xaeT12RefineBaseP(head(tgt), smap, tpset))))) {
      return true;
    } else {
      return xaeT12FvChkPreds(tail(tail(tgt)), head(tail(tgt)), ("type " + nm), smap);
    }
  }
}

/**
 * First name of `rset` that the predicates of a refinement spec among the field types `ts` mention, each spec's own
 * binder exempted, or nil. Mirrors the compiler's `xa-ref-rec-self-hit`.
 */
export function xaeT12RecSelfHit(ts: unknown, rset: unknown, smap: unknown, tpset: unknown): unknown {
  if (((!pairp(ts)) || (al_len(rset) === 0n))) {
    return null;
  } else if (al_truthy(xaeT12RefineP(head(ts), smap, tpset))) {
    const hit = xaeT12NamesAlias(tail(tail(head(ts))), rset, stringDowncase(al_str(head(tail(head(ts))))));
    if ((hit === null)) {
      return xaeT12RecSelfHit(tail(ts), rset, smap, tpset);
    } else {
      return hit;
    }
  } else {
    return xaeT12RecSelfHit(tail(ts), rset, smap, tpset);
  }
}

/**
 * The lowercase names of a program's record aliases, `(type Name (record ...))` generic or not, and to a fixed point
 * those of every alias whose target names one of them (`(type Cfg2 Cfg)`): the names whose use expands a record's field
 * contracts. Mirrors the compiler's `xa-ref-rec-alias-set`.
 */
export function xaeT12RecAliasSet(forms: unknown): unknown {
  const tfs = xaeT12TypeForms(forms, null);
  return xaeT12RecAliasFix(tfs, xaeT12RecAliasSeed(tfs, new Map()), 0n);
}

/** Every three-element `(type Hdr Target)` form of a program, inside `progn`, `module` and `__xa_mod_top` wrappers too. */
export function xaeT12TypeForms(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    if ((!(pairp(f) && symbolp(head(f)) && (!(head(f) === null)) && al_truthy(xaeCaseProperP(f))))) {
      return xaeT12TypeForms(tail(forms), acc);
    } else {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "progn") || al_equal(hn, "module"))) {
        return xaeT12TypeForms(tail(forms), xaeT12TypeForms(tail(f), acc));
      } else if ((al_equal(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0n) >= 3n))) {
        return xaeT12TypeForms(tail(forms), xaeT12TypeForms([nth(2n, f)], acc));
      } else if ((al_equal(hn, "type") && (xaeProperListLenLoop(f, 0n) === 3n))) {
        return xaeT12TypeForms(tail(forms), cons(f, acc));
      } else {
        return xaeT12TypeForms(tail(forms), acc);
      }
    }
  }
}

/** The names of the record alias declarations among the `type` forms `tfs` added to `acc`. */
export function xaeT12RecAliasSeed(tfs: unknown, acc: unknown): unknown {
  if ((!pairp(tfs))) {
    return acc;
  } else if (al_truthy(xaeT15RecordFormP(nth(2n, head(tfs))))) {
    return xaeT12RecAliasSeed(tail(tfs), xaeT12AddNom(head(tail(head(tfs))), acc));
  } else {
    return xaeT12RecAliasSeed(tail(tfs), acc);
  }
}

/** Adds every alias whose symbol target is in `set` until a pass adds none (at most 64 passes). */
export function xaeT12RecAliasFix(tfs: unknown, set_2: unknown, n: bigint): unknown {
  const ns = xaeT12RecAliasStep(tfs, set_2);
  if (((al_len(ns) === al_len(set_2)) || (n > 64n))) {
    return ns;
  } else {
    return xaeT12RecAliasFix(tfs, ns, al_wrap((n + 1n)));
  }
}

/** One pass of `xae-t12-rec-alias-fix`. */
export function xaeT12RecAliasStep(tfs: unknown, set_2: unknown): unknown {
  if ((!pairp(tfs))) {
    return set_2;
  } else {
    const tg = nth(2n, head(tfs));
    return xaeT12RecAliasStep(tail(tfs), (
      (symbolp(tg) && (!(tg === null)) && set_2.has(stringDowncase(al_str(tg))))
        ? xaeT12AddNom(head(tail(head(tfs))), set_2)
        : set_2
    ));
  }
}

/**
 * The lowercase names of the non-generic aliases the compiler's container alias table holds (`xa-ref-collect-ctr-aliases`):
 * every `(type Name T)` whose target is a container, a nullable `(? T)` or a plain name. A refined alias's predicate may
 * name none of them (`xa-ref-chk-no-self`), and a container alias's element spec no container one.
 */
export function xaeT12CtrAliasSet(tfs: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(tfs))) {
    return acc;
  } else {
    const hdr = head(tail(head(tfs)));
    const tg = nth(2n, head(tfs));
    return xaeT12CtrAliasSet(tail(tfs), smap, (
      (symbolp(hdr) &&
        (!(hdr === null)) &&
        (al_truthy(xaeT12CtrFormP(tg, smap)) ||
          (symbolp(tg) && (!(tg === null)) && (!(al_eq(tg, true))))))
        ? mapPut(acc, stringDowncase(al_str(hdr)), true)
        : acc
    ));
  }
}

/**
 * `rset` with every plain alias and every container or nullable alias reaching a record alias (`xae-t12-ctr-reaches-p`)
 * added: the names a record alias's field spec may not mention, as the compiler's record alias table and
 * `xa-ref-ctr-rec-set` give them, or `(type Rs (vec Rec))` let `Rec` re-enter itself.
 */
export function xaeT12CtrRecSet(tfs: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(tfs))) {
    return acc;
  } else {
    const hdr = head(tail(head(tfs)));
    const tg = nth(2n, head(tfs));
    const take = (
      symbolp(hdr)
        ? (
          (!(hdr === null))
            ? (
              (symbolp(tg) && (!(tg === null)) && (!(al_eq(tg, true))))
                ? true
                : (al_truthy(xaeT12CtrFormP(tg, smap)) ? xaeT12CtrReachesP([tg], smap, new Map(), 0n) : null)
            )
            : null
        )
        : null
    );
    return xaeT12CtrRecSet(tail(tfs), smap, (al_truthy(take) ? mapPut(acc, stringDowncase(al_str(hdr)), true) : acc));
  }
}

/**
 * True when a type on the worklist names a record alias (`xae-t12-recal-name`), directly or through `(? ...)`, container
 * key and element types, inline record fields and container aliases (`xae-t12-ctral-rhs`), each alias followed once (at
 * most 4096 steps). Mirrors the compiler's `xa-ref-ctr-reaches-p`.
 */
export function xaeT12CtrReachesP(stk: unknown, smap: unknown, seen: unknown, n: bigint): boolean {
  if (((!pairp(stk)) || (n > 4096n))) {
    return null;
  } else {
    const u = xaeT12UnwrapOpt(head(stk));
    const cn = xaeT12CtralName(u, smap, new Map());
    if ((!(al_equal(xaeT12RecalName(u, smap, new Map()), "")))) {
      return true;
    } else if (((!(al_equal(cn, ""))) && (!seen.has(cn)))) {
      return xaeT12CtrReachesP(cons(xaeT12CtralRhs(cn, smap, 0n), tail(stk)), smap, mapPut(seen, cn, true), al_wrap((n + 1n)));
    } else {
      return xaeT12CtrReachesP(append(xaeT12TypeKids(u, smap), tail(stk)), smap, seen, al_wrap((n + 1n)));
    }
  }
}

/**
 * Runs the free-variable check over every refinement spec among the field types `ts` of a record alias
 * (`xae-t12-rec-leaves`), each spec's predicates against its own binder: a record alias is expanded at every use site
 * like a refined one, so `(type E (record (:k (i64 q (= q y)))))` read the caller's `y`. Mirrors `xa-ref-fv-chk-rec`.
 */
export function xaeT12FvChkRec(ts: unknown, ctx: string, smap: unknown, tpset: unknown): unknown {
  if ((!pairp(ts))) {
    return true;
  } else if (al_truthy(xaeT12RefineP(head(ts), smap, tpset))) {
    xaeT12FvChkPreds(tail(tail(head(ts))), head(tail(head(ts))), ctx, smap);
    return xaeT12FvChkRec(tail(ts), ctx, smap, tpset);
  } else {
    return xaeT12FvChkRec(tail(ts), ctx, smap, tpset);
  }
}

/**
 * First refined-alias name mentioned anywhere inside a predicate, in a value or a type position alike; such a
 * predicate would re-enter the alias being expanded, so it fails closed instead of growing without bound.
 * The refinement's own binder is exempt: it is a local binding that may legally share an alias's spelling. Quoted data,
 * vector literals and the template part of a `quasiquote` are skipped, as the compiler's `xa-ref-names-alias-loop`
 * skips them: `'(Even b)` is data, and reading it as a mention rejected an alias the compiler accepts.
 */
export function xaeT12NamesAlias(e: unknown, rtab: unknown, bnd: string): unknown {
  return xaeT12NamesAliasLoop([e], rtab, bnd);
}

/**
 * Worklist half of `xae-t12-names-alias` over element forms only, as the compiler's scan: every element of a node is
 * pushed on its own and a list tail never is, so `(list quasiquote (lambda ((z Even)) z))` cannot pass for a template.
 */
export function xaeT12NamesAliasLoop(stk: unknown, rtab: unknown, bnd: string): unknown {
  if ((!pairp(stk))) {
    return null;
  } else {
    const e = head(stk);
    const hs = ((pairp(e) && symbolp(head(e)) && (!(head(e) === null))) ? stringDowncase(al_str(head(e))) : "");
    if ((symbolp(e) &&
      (!(e === null)) &&
      (!(al_equal(stringDowncase(al_str(e)), bnd))) &&
      rtab.has(stringDowncase(al_str(e))))) {
      return stringDowncase(al_str(e));
    } else if ((!pairp(e))) {
      return xaeT12NamesAliasLoop(tail(stk), rtab, bnd);
    } else if ((al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit"))) {
      return xaeT12NamesAliasLoop(tail(stk), rtab, bnd);
    } else if (al_equal(hs, "quasiquote")) {
      return xaeT12NamesAliasLoop(append(xaeT12QqCode(e), tail(stk)), rtab, bnd);
    } else {
      return xaeT12NamesAliasLoop(xaeT12PushElems(e, tail(stk)), rtab, bnd);
    }
  }
}

/**
 * Collects the lowercase name of every refined `(type Name (Base b pred ...))` alias in a program, so the
 * self-reference check knows which names re-enter a refinement.
 */
export function xaeT12CollectRefAliases(forms: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    if ((!(pairp(f) && symbolp(head(f)) && (!(head(f) === null))))) {
      return xaeT12CollectRefAliases(tail(forms), smap, acc);
    } else {
      const hn = stringDowncase(al_str(head(f)));
      if (((al_equal(hn, "progn") || al_equal(hn, "module")) && al_truthy(xaeCaseProperP(f)))) {
        return xaeT12CollectRefAliases(tail(forms), smap, xaeT12CollectRefAliases(tail(f), smap, acc));
      } else if ((al_equal(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0n) >= 3n))) {
        return xaeT12CollectRefAliases(tail(forms), smap, xaeT12CollectRefAliases([nth(2n, f)], smap, acc));
      } else if ((al_equal(hn, "type") &&
        (xaeProperListLenLoop(f, 0n) === 3n) &&
        al_truthy(xaeT12RefineShapeP(nth(2n, f))))) {
        return xaeT12CollectRefAliases(tail(forms), smap, xaeT12AddNom(nth(1n, f), acc));
      } else {
        return xaeT12CollectRefAliases(tail(forms), smap, acc);
      }
    }
  }
}

/**
 * Walks a whole expanded program applying the alias capture checks of pass `mode` (`xae-t12-chk-alias-fv`, under the
 * ban sets `bans`) to every `(type ...)` declaration, inside `progn`, `module` and rewritten `__xa_mod_top` wrappers alike.
 */
export function xaeT12ChkAliases(forms: unknown, smap: unknown, bans: unknown, mode: bigint): unknown {
  if ((!pairp(forms))) {
    return true;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (((al_equal(hn, "progn") || al_equal(hn, "module")) && al_truthy(xaeCaseProperP(f)))) {
        xaeT12ChkAliases(tail(f), smap, bans, mode);
      } else if ((al_equal(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0n) >= 3n))) {
        xaeT12ChkAliases([nth(2n, f)], smap, bans, mode);
      } else if (al_equal(hn, "type")) {
        xaeT12ChkAliasFv(f, smap, bans, mode);
      } else {
        true;
      }
    } else {
      true;
    }
    return xaeT12ChkAliases(tail(forms), smap, bans, mode);
  }
}

/** Free call heads of a predicate list: the function names its calls reach from the declaration site. */
export function xaeT12HyHeads(ps: unknown, smap: unknown, hs: unknown): unknown {
  if ((!pairp(ps))) {
    return hs;
  } else {
    return xaeT12HyHeads(tail(ps), smap, xaeT12FvScan([cons(head(ps), new Map())], null, null, hs, smap, 0n));
  }
}

/**
 * Free names of a predicate list: every function it calls and every value name it reads without binding it itself, a
 * function passed by value (`(funcall even-p y)`) included. Mirrors the compiler's `xa-ref-free-refs`.
 */
export function xaeT12FreeRefs(ps: unknown, smap: unknown, hs: unknown): unknown {
  if ((!pairp(ps))) {
    return hs;
  } else {
    return xaeT12FreeRefs(tail(ps), smap, xaeT12FvScan([cons(head(ps), new Map())], null, true, hs, smap, 0n));
  }
}

/**
 * Alias-contributed predicates of a binder or return annotation over `to`, one `(let ((b to)) p ...)` per chain level
 * (`xae-t12-lvl-lets`): those of a refined alias name, of the refined alias base of an inline spec, of the inner type of
 * a nullable `(? T)`, of every field type of an inline record (`xae-t12-rec-leaves`), of every element and key type of a
 * container annotation (`xae-t12-ctr-elems`), every element predicate of a container alias (`xae-t12-ctr-alias-part`),
 * or (`ret`) of the type heading a two-element `(T pred)` return with a predicate-shaped `pred`
 * (`xae-t12-ret-pred-form-p`). A type parameter of `tpset` and any other annotation contribute nothing, and an inline
 * predicate belongs to its own use site. Scanning each level under its own binder, never the renamed predicates, keeps
 * `(p 1)` from reading as a call of `to`. Mirrors `xa-ref-alias-part`.
 */
export function xaeT12AliasPart(rawt: unknown, smap: unknown, tpset: unknown, to_2: unknown, ret: boolean): unknown {
  if (al_truthy(xaeT12OptTypeP(rawt))) {
    return xaeT12AliasPart(head(tail(rawt)), smap, tpset, to_2, null);
  } else if (al_truthy(xaeT15RecordFormP(rawt))) {
    return xaeT12AliasParts(xaeT12RecLeaves([rawt], null), smap, tpset, to_2, null);
  } else if (pairp(xaeT12CtrElems(rawt, smap))) {
    return xaeT12AliasParts(xaeT12CtrElems(rawt, smap), smap, tpset, to_2, null);
  } else if ((al_truthy(ret) &&
    pairp(rawt) &&
    (xaeProperListLenLoop(rawt, 0n) === 2n) &&
    al_truthy(xaeT12RetPredFormP(head(tail(rawt)), smap, tpset)))) {
    return xaeT12AliasPart(head(rawt), smap, tpset, to_2, null);
  } else {
    const r = ((symbolp(rawt) && (!(rawt === null))) ? xaeT12RefineOf(rawt, smap, tpset) : ((pairp(rawt) && al_truthy(xaeT12RefineP(rawt, smap, tpset))) ? xaeT12RefineOf(head(rawt), smap, tpset) : null));
    if ((!(r === null))) {
      return xaeT12LvlLets(tail(r), head(r), to_2, null, null);
    } else if ((!(al_equal(xaeT12RecalName(rawt, smap, tpset), "")))) {
      return xaeT12RecAliasPart(rawt, smap, tpset, to_2);
    } else if ((symbolp(rawt) && (!(rawt === null)))) {
      return xaeT12CtrAliasPart(rawt, smap, tpset, to_2);
    } else {
      return null;
    }
  }
}

/**
 * Every field predicate of the record a record alias names (`(type E (record (:port Pos)))` or
 * `(type E (record (:port (i64 p (pos-p p)))))`, chained or generic), inline field specs included, plus any
 * alias-contributed predicates of a generic record alias's type arguments. Mirrors `xae-t12-ctr-alias-part`.
 */
export function xaeT12RecAliasPart(rawt: unknown, smap: unknown, tpset: unknown, to_2: unknown): unknown {
  const nm = xaeT12RecalName(rawt, smap, tpset);
  const rhs = (al_equal(nm, "") ? null : xaeT12RecalRhs(nm, smap, 0n));
  const arec = (al_equal(nm, "") ? null : xaeLookupAlias(nm, smap));
  const rtps = (((!(arec === null)) && pairp(al_at(arec, 0n))) ? xaeTparamSet(al_at(arec, 0n), tpset) : tpset);
  const own = (
    (rhs === null)
      ? null
      : xaeT12CtrFullParts([rhs], smap, rtps, to_2, null, mapPut(new Map(), nm, true), 0n)
  );
  if (pairp(rawt)) {
    return append(own, xaeT12AliasParts(tail(rawt), smap, tpset, to_2, null));
  } else {
    return own;
  }
}

/**
 * Every element and key predicate of the container a container alias name declares (`(type Evens (list Even))`,
 * chained or nullable), inline element specs included: the declaration is expanded at the use site. nil for a type
 * parameter of `tpset` or any other name. Mirrors the compiler's `xa-ref-ctr-alias-part`.
 */
export function xaeT12CtrAliasPart(rawt: unknown, smap: unknown, tpset: unknown, to_2: unknown): unknown {
  const nm = stringDowncase(al_str(rawt));
  if (tpset.has(nm)) {
    return null;
  } else {
    const rhs = xaeT12CtrAliasRhs(nm, smap, 0n);
    if ((rhs === null)) {
      return null;
    } else {
      return xaeT12CtrFullParts([rhs], smap, tpset, to_2, null, mapPut(new Map(), nm, true), 0n);
    }
  }
}

/**
 * The target the non-generic alias `nm` declares, followed through plain and nullable alias chains (16 hops), when it
 * is a container or a nullable container whose elements may be refined; nil otherwise.
 */
export function xaeT12CtrAliasRhs(nm: string, smap: unknown, n: bigint): unknown {
  const arec = ((n > 16n) ? null : xaeLookupAlias(nm, smap));
  if (((arec === null) || (!(al_at(arec, 0n) === null)))) {
    return null;
  } else {
    const u = xaeT12UnwrapOpt(al_at(arec, 1n));
    if (pairp(xaeT12CtrRefElems(u, smap))) {
      return al_at(arec, 1n);
    } else if ((symbolp(u) && (!(u === null)))) {
      return xaeT12CtrAliasRhs(stringDowncase(al_str(u)), smap, al_wrap((n + 1n)));
    } else {
      return null;
    }
  }
}

/**
 * Worker of `xae-t12-ctr-alias-part` over a worklist of types as written: the predicate levels of every refined alias
 * and inline refinement spec found through `(? ...)` wrappers, container elements, record fields and container aliases
 * (each followed once, `seen`), one `(let ((b to)) p ...)` each, at most 512 steps.
 */
export function xaeT12CtrFullParts(todo: unknown, smap: unknown, tpset: unknown, to_2: unknown, acc: unknown, seen: unknown, n: bigint): unknown {
  if (((!pairp(todo)) || (n > 512n))) {
    return acc;
  } else {
    const u = xaeT12UnwrapOpt(head(todo));
    const rest = tail(todo);
    if ((symbolp(u) && (!(u === null)))) {
      const nm = stringDowncase(al_str(u));
      const r = xaeT12RefineOf(u, smap, tpset);
      const rnm = (((!(r === null)) || seen.has(nm)) ? "" : xaeT12RecalName(u, smap, tpset));
      const crhs = (
        ((!(r === null)) || (!(al_equal(rnm, ""))) || seen.has(nm) || tpset.has(nm))
          ? null
          : xaeT12CtrAliasRhs(nm, smap, 0n)
      );
      if ((!(r === null))) {
        return xaeT12CtrFullParts(rest, smap, tpset, to_2, append(acc, xaeT12LvlLets(tail(r), head(r), to_2, null, null)), seen, al_wrap((n + 1n)));
      } else if ((!(al_equal(rnm, "")))) {
        const arec = xaeLookupAlias(rnm, smap);
        const rtps = (((!(arec === null)) && pairp(al_at(arec, 0n))) ? xaeTparamSet(al_at(arec, 0n), tpset) : tpset);
        const acc1 = xaeT12CtrFullParts([xaeT12RecalRhs(rnm, smap, 0n)], smap, rtps, to_2, acc, mapPut(seen, rnm, true), al_wrap((n + 1n)));
        return xaeT12CtrFullParts(rest, smap, tpset, to_2, acc1, mapPut(seen, rnm, true), al_wrap((n + 1n)));
      } else if ((!(crhs === null))) {
        return xaeT12CtrFullParts(cons(crhs, rest), smap, tpset, to_2, acc, mapPut(seen, nm, true), al_wrap((n + 1n)));
      } else {
        return xaeT12CtrFullParts(rest, smap, tpset, to_2, acc, seen, al_wrap((n + 1n)));
      }
    } else if ((!(al_equal(xaeT12RecalName(u, smap, tpset), "")))) {
      const rnm = xaeT12RecalName(u, smap, tpset);
      const acc1 = (
        seen.has(rnm)
          ? acc
          : (() => {
            const arec = xaeLookupAlias(rnm, smap);
            const rtps = (((!(arec === null)) && pairp(al_at(arec, 0n))) ? xaeTparamSet(al_at(arec, 0n), tpset) : tpset);
            return xaeT12CtrFullParts([xaeT12RecalRhs(rnm, smap, 0n)], smap, rtps, to_2, acc, mapPut(seen, rnm, true), al_wrap((n + 1n)));
          })()
      );
      const acc2 = (pairp(u) ? append(acc1, xaeT12AliasParts(tail(u), smap, tpset, to_2, null)) : acc1);
      return xaeT12CtrFullParts(rest, smap, tpset, to_2, acc2, mapPut(seen, rnm, true), al_wrap((n + 1n)));
    } else if (al_truthy(xaeT12RefineP(u, smap, tpset))) {
      return xaeT12CtrFullParts(cons(head(u), rest), smap, tpset, to_2, append(acc, xaeT12LvlLets(tail(tail(u)), stringDowncase(al_str(head(tail(u)))), to_2, null, null)), seen, al_wrap((n + 1n)));
    } else if (pairp(xaeT12CtrRefElems(u, smap))) {
      return xaeT12CtrFullParts(append(xaeT12CtrRefElems(u, smap), rest), smap, tpset, to_2, acc, seen, al_wrap((n + 1n)));
    } else if (al_truthy(xaeT15RecordFormP(u))) {
      return xaeT12CtrFullParts(append(xaeT12RecLeaves([u], null), rest), smap, tpset, to_2, acc, seen, al_wrap((n + 1n)));
    } else {
      return xaeT12CtrFullParts(rest, smap, tpset, to_2, acc, seen, al_wrap((n + 1n)));
    }
  }
}

/** `xae-t12-alias-part` of every field type of an inline record (`xae-t12-rec-leaves`), appended in turn. */
export function xaeT12AliasParts(ts: unknown, smap: unknown, tpset: unknown, to_2: unknown, acc: unknown): unknown {
  if ((!pairp(ts))) {
    return acc;
  } else {
    return xaeT12AliasParts(tail(ts), smap, tpset, to_2, append(acc, xaeT12AliasPart(head(ts), smap, tpset, to_2, null)));
  }
}

/** True for a nullable `(? T)` type annotation. */
export function xaeT12OptTypeP(texpr: unknown): boolean {
  return (
    pairp(texpr) &&
    (
      symbolp(head(texpr)) &&
      (
        al_bool((!(head(texpr) === null))) &&
        (
          al_equal(stringDowncase(al_str(head(texpr))), "?") &&
          (pairp(tail(texpr)) && al_bool((tail(tail(texpr)) === null)))
        )
      )
    )
  );
}

/** True for a multi-value `(values T0 T1 ...)` return annotation. */
export function xaeT12ValuesTypeP(texpr: unknown): boolean {
  return (
    pairp(texpr) &&
    (
      symbolp(head(texpr)) &&
      (
        al_bool((!(head(texpr) === null))) &&
        (al_equal(stringDowncase(al_str(head(texpr))), "values") && pairp(tail(texpr)))
      )
    )
  );
}

/**
 * Hygiene of a `->` return refinement under `locals`, the names its `ensures` sees: one return type, or every slot of a
 * multi-value `(values T0 T1 ...)` return, slot `k` checked over `result` / `__xa_cr<k>` (`xae-t12-values-ret-preds`).
 */
export function xaeT12HyChkRet(rawret: unknown, locals: unknown, smap: unknown, tpset: unknown, ctx: string): unknown {
  if (al_truthy(xaeT12ValuesTypeP(rawret))) {
    return xaeT12HyChkBinders(xaeT12SlotSpecs(tail(rawret), 0n, null), locals, smap, tpset, ctx);
  } else {
    return xaeT12HyChk(xaeT12AliasPart(rawret, smap, tpset, sym("result"), true), locals, smap, ctx);
  }
}

/** The slots of a `(values T0 T1 ...)` return as `(name T)` specs over the names their `ensures` binds. */
export function xaeT12SlotSpecs(slots: unknown, idx: bigint, acc: unknown): unknown {
  if ((!pairp(slots))) {
    return reverse(acc);
  } else {
    return xaeT12SlotSpecs(tail(slots), al_wrap((idx + 1n)), cons([((idx === 0n) ? sym("result") : stringToSymbol(("__xa_cr" + al_str(idx)))), head(slots)], acc));
  }
}

/** First key of `ks` that the local set binds, or nil. */
export function xaeT12HyFirstHit(ks: unknown, locals: unknown): unknown {
  if ((!pairp(ks))) {
    return null;
  } else if (locals.has(head(ks))) {
    return head(ks);
  } else {
    return xaeT12HyFirstHit(tail(ks), locals);
  }
}

/**
 * Rejects a contract whose alias predicates call a name a local binding of the expansion site shadows, with the
 * compiler's exact diagnostic: the synthesized `requires` / `ensures` would call that local instead.
 */
export function xaeT12HyChk(ps: unknown, locals: unknown, smap: unknown, ctx: string): unknown {
  if (((ps === null) || (al_len(locals) === 0n))) {
    return true;
  } else {
    const hit = xaeT12HyFirstHit(mapKeys(xaeT12HyHeads(ps, smap, new Map())), locals);
    if ((hit === null)) {
      return true;
    } else {
      return xaeRaise(("Type error: refinement predicate expanded in " + ctx + " calls " + hit + ", which a local binding of the same name shadows there; rename that local"));
    }
  }
}

/** Hygiene of every refined-alias binder of a parameter or field list against the local set. */
export function xaeT12HyChkBinders(ps: unknown, locals: unknown, smap: unknown, tpset: unknown, ctx: string): unknown {
  if ((!pairp(ps))) {
    return true;
  } else if ((pairp(head(ps)) &&
    pairp(tail(head(ps))) &&
    symbolp(head(head(ps))) &&
    (!(head(head(ps)) === null)))) {
    xaeT12HyChk(xaeT12AliasPart(head(tail(head(ps))), smap, tpset, head(head(ps)), null), locals, smap, ctx);
    return xaeT12HyChkBinders(tail(ps), locals, smap, tpset, ctx);
  } else {
    return xaeT12HyChkBinders(tail(ps), locals, smap, tpset, ctx);
  }
}

/**
 * Hygiene of one `def` / `defun` / `impl` or trait method: parameter predicates against the parameter names its
 * `requires` sees, the return predicate against those plus `result`. `(def f ((x Even) (even-p (fn (i64) bool))) ...)`
 * accepted an odd `Even` through the caller's `even-p` under `--check-contracts`. Its generic type parameters, and
 * `ctps` of an enclosing trait or parameterized impl, name no alias (`(def (id E) ((x E) (even-p i64)) ...)`).
 */
export function xaeT12HyChkDef(f: unknown, smap: unknown, ctps: unknown): unknown {
  if ((!(pairp(tail(f)) && pairp(tail(tail(f)))))) {
    return true;
  } else {
    const ps = nth(2n, f);
    const hdr = head(tail(f));
    const tpset = (pairp(hdr) ? mapMerge(ctps, xaeT12HdrTps(tail(hdr), new Map())) : ctps);
    const locals = xaeT12FvAddNames(ps, new Map());
    const ctx = (stringDowncase(al_str(head(f))) + " " + al_str((pairp(hdr) ? head(hdr) : hdr)));
    const after = tail(tail(tail(f)));
    xaeT12HyChkBinders(ps, locals, smap, tpset, ctx);
    if ((pairp(after) &&
      symbolp(head(after)) &&
      (!(head(after) === null)) &&
      al_equal(stringDowncase(al_str(head(after))), "->") &&
      pairp(tail(after)))) {
      return xaeT12HyChkRet(head(tail(after)), mapPut(locals, "result", true), smap, tpset, ctx);
    } else {
      return true;
    }
  }
}

/**
 * Adds the lowercase name of each bare `a` or constrained `(a Ord ...)` entry of a header parameter list to `tps`,
 * without raising on a malformed entry (declaration validation reports those). Mirrors `xa-ref-tp-names`.
 */
export function xaeT12HdrTps(ps: unknown, tps: unknown): unknown {
  if ((!pairp(ps))) {
    return tps;
  } else if ((symbolp(head(ps)) && (!(head(ps) === null)))) {
    return xaeT12HdrTps(tail(ps), mapPut(tps, stringDowncase(al_str(head(ps))), true));
  } else if ((pairp(head(ps)) && symbolp(head(head(ps))) && (!(head(head(ps)) === null)))) {
    return xaeT12HdrTps(tail(ps), mapPut(tps, stringDowncase(al_str(head(head(ps)))), true));
  } else {
    return xaeT12HdrTps(tail(ps), tps);
  }
}

/**
 * Type parameters a `trait` or parameterized `impl` form gives its members: `(trait (C a) ...)` and `(impl ((a Ord))
 * (Ord (list a)) ...)` bind `a` in every method signature and body. Mirrors the compiler's `xa-ref-scope-tps`.
 */
export function xaeT12CtrTps(f: unknown, hn: string): unknown {
  if ((al_equal(hn, "trait") && pairp(tail(f)) && pairp(head(tail(f))))) {
    return xaeT12HdrTps(tail(head(tail(f))), new Map());
  } else if ((al_equal(hn, "impl") &&
    pairp(tail(f)) &&
    pairp(tail(tail(f))) &&
    pairp(head(tail(f))) &&
    pairp(nth(2n, f)) &&
    symbolp(head(nth(2n, f))) &&
    (!(head(nth(2n, f)) === null)) &&
    (!(al_truthy((() => {
      const h = stringDowncase(al_str(head(nth(2n, f))));
      return (al_equal(h, "def") || al_equal(h, "defun"));
    })()))))) {
    return xaeT12HdrTps(head(tail(f)), new Map());
  } else {
    return new Map();
  }
}

/**
 * Hygiene of a `struct` or ADT variant's refined-alias fields: the generated constructor's `requires` sees every field
 * name, and the compiler's generated accessor `ensures` binds `result`.
 */
export function xaeT12HyChkFields(fs: unknown, smap: unknown, tpset: unknown, ctx: string): unknown {
  return xaeT12HyChkBinders(fs, mapPut(xaeT12FvAddNames(fs, new Map()), "result", true), smap, tpset, ctx);
}

/**
 * Hygiene of one `struct` / `defstruct`, its grouped field-list syntax unwrapped exactly as the evaluator does; its own
 * type parameters name no alias.
 */
export function xaeT12HyChkStruct(f: unknown, smap: unknown): unknown {
  if ((!pairp(tail(f)))) {
    return true;
  } else {
    const hinfo = xaeParseTypeHdr(head(tail(f)), "Struct error");
    const tpset = xaeTparamSet(al_at(hinfo, 2n), new Map());
    return xaeT12HyChkFields(xaeDefstructRawFields(tail(tail(f)), tpset, smap), smap, tpset, ("struct " + stringDowncase(al_at(hinfo, 0n))));
  }
}

/** Hygiene of every variant of one `data` declaration under its type parameters `tpset`. */
export function xaeT12HyChkVars(vs: unknown, smap: unknown, tpset: unknown, ctx: string): unknown {
  if ((!pairp(vs))) {
    return true;
  } else if (pairp(head(vs))) {
    xaeT12HyChkFields(xaeRewriteFieldsTypePromote(tail(head(vs)), smap, tpset, null), smap, tpset, ctx);
    return xaeT12HyChkVars(tail(vs), smap, tpset, ctx);
  } else {
    return xaeT12HyChkVars(tail(vs), smap, tpset, ctx);
  }
}

/** Hygiene of one `data` declaration. */
export function xaeT12HyChkData(f: unknown, smap: unknown): unknown {
  const hinfo = xaeParseTypeHdr(head(tail(f)), "Data error");
  return xaeT12HyChkVars(tail(tail(f)), smap, xaeTparamSet(al_at(hinfo, 2n), new Map()), ("data " + stringDowncase(al_at(hinfo, 0n))));
}

/**
 * True for a required (bodyless) trait method `(m ((x T) ...) -> R ...)`: a symbol head that is no definition keyword,
 * a parameter list and the return arrow. Mirrors the compiler's `xa-ref-req-method-p`.
 */
export function xaeT12ReqMethodP(m: unknown): boolean {
  return (
    pairp(m) &&
    (
      symbolp(head(m)) &&
      (
        al_bool((!(head(m) === null))) &&
        (
          al_bool((!al_truthy(xaeImplDefHeadP(head(m))))) &&
          (
            pairp(tail(m)) &&
            (
              (al_bool((head(tail(m)) === null)) || pairp(head(tail(m)))) &&
              (
                pairp(tail(tail(m))) &&
                (
                  symbolp(nth(2n, m)) &&
                  (
                    al_bool((!(nth(2n, m) === null))) &&
                    (al_equal(al_str(nth(2n, m)), "->") && pairp(tail(tail(tail(m)))))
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
 * Hygiene of every member of one trait body under its type parameters `ctps`, skipping a `:super <spec>` clause: a
 * default method as a definition, and a required method's refined parameters against its parameter names and its
 * refined return against those plus `result`, the scopes its carried contracts see in each impl. Mirrors the
 * compiler's `xa-ref-rw-trait-sig` check.
 */
export function xaeT12HyTrait(ms: unknown, smap: unknown, ctps: unknown): unknown {
  if ((!pairp(ms))) {
    return true;
  } else if ((symbolp(head(ms)) &&
    (!(head(ms) === null)) &&
    al_equal(stringDowncase(al_str(head(ms))), ":super"))) {
    return xaeT12HyTrait((pairp(tail(ms)) ? tail(tail(ms)) : null), smap, ctps);
  } else if ((pairp(head(ms)) && al_truthy(xaeImplDefHeadP(head(head(ms)))))) {
    xaeT12HyChkDef(head(ms), smap, ctps);
    return xaeT12HyTrait(tail(ms), smap, ctps);
  } else if (al_truthy(xaeT12ReqMethodP(head(ms)))) {
    const m = head(ms);
    const locals = xaeT12FvAddNames(head(tail(m)), new Map());
    const ctx = ("method " + stringDowncase(al_str(head(m))));
    xaeT12HyChkBinders(head(tail(m)), locals, smap, ctps, ctx);
    xaeT12HyChkRet(nth(3n, m), mapPut(locals, "result", true), smap, ctps, ctx);
    return xaeT12HyTrait(tail(ms), smap, ctps);
  } else {
    return xaeT12HyTrait(tail(ms), smap, ctps);
  }
}

/**
 * Applies the contract hygiene checks to every definition, `impl` / trait method, `struct` and `data` declaration
 * of an expanded program, inside `progn` and `__xa_mod_top` wrappers alike; `ctps` are the type parameters of an
 * enclosing trait or parameterized impl.
 */
export function xaeT12HyProgram(forms: unknown, smap: unknown, ctps: unknown): unknown {
  if ((!pairp(forms))) {
    return true;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)) && al_truthy(xaeCaseProperP(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "progn") || al_equal(hn, "module"))) {
        xaeT12HyProgram(tail(f), smap, ctps);
      } else if (al_equal(hn, "impl")) {
        xaeT12HyProgram(tail(f), smap, mapMerge(ctps, xaeT12CtrTps(f, hn)));
      } else if (al_equal(hn, "trait")) {
        xaeT12HyTrait(tail(tail(f)), smap, mapMerge(ctps, xaeT12CtrTps(f, hn)));
      } else if ((al_equal(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0n) >= 3n))) {
        xaeT12HyProgram([nth(2n, f)], smap, ctps);
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local"))) {
        xaeT12HyChkDef(f, smap, ctps);
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        xaeT12HyChkStruct(f, smap);
      } else if ((al_equal(hn, "data") && pairp(tail(f)))) {
        xaeT12HyChkData(f, smap);
      } else {
        true;
      }
    } else {
      true;
    }
    return xaeT12HyProgram(tail(forms), smap, ctps);
  }
}

/**
 * Rejects a written type annotation the compiler reads as an ill-formed type application of a refinement's 0-arity base
 * (`xa-ref-spec-kind`), with its arity diagnostic: a refinement spec `(Base b pred ...)` whose binder `b` is a type
 * parameter of its scope `tps`, and a spec written anywhere but where the desugaring reads one, so inside a `fn` /
 * `or` / generic-struct argument, a unique container, a `lambda` return's `values` slot or an alias body's `(? T)`,
 * where alien-eval accepted it and dropped the predicate. The element and key types of a `list` / `vec` / `pvec` /
 * `map` in a refinement position are refinement positions themselves (Wave-T18D container-element refinements).
 * `mode` names where the annotation sits (`xae-t12-tp-chk-loop`). A refinement's own predicates are code, not types.
 */
export function xaeT12TpChkType(texpr: unknown, smap: unknown, tps: unknown, mode: bigint): unknown {
  return xaeT12TpChkLoop([cons(texpr, mode)], smap, tps);
}

/**
 * Worklist half of `xae-t12-tp-chk-type` over `(node . mode)` items. Mode 0 is a nested type position, which holds no
 * refinement; 1 is a parameter, field or typed binder, a refinement through any `(? T)`; 2 is a definition's return,
 * which adds each `(values ...)` slot and the head of a two-element `(T pred)` return (split as `xae-split-ret-refinement-tp`
 * splits it; a two-element type such as `(list T)` stays a type); 3 is a `lambda` return, which adds only that head; 4
 * is an alias body, a refinement only as it stands. A `(fn (P ...) R)` parameter list is a list of types, each a nested
 * type position, never itself a type node: `(i64 str (list i64))` only looks like a refinement, and reading it as one
 * rejected every valid `(fn (i64 str (list i64)) i64)` (`xae-t12-unrefine` reads it the same way). A Wave-T15 record in
 * any of the modes 1 to 4 makes each field type a mode-1 position (`xae-t12-rec-push`), as the compiler's record
 * desugaring reads it; read as nested type positions, every refined record field failed "Type i64 expects 0 type arguments".
 */
export function xaeT12TpChkLoop(stk: unknown, smap: unknown, tps: unknown): unknown {
  if ((!pairp(stk))) {
    return true;
  } else {
    const x = head(head(stk));
    const m = tail(head(stk));
    const rem = tail(stk);
    if ((!pairp(x))) {
      return xaeT12TpChkLoop(rem, smap, tps);
    } else if (((m >= 1n) && (m <= 3n) && al_truthy(xaeT12OptTypeP(x)))) {
      return xaeT12TpChkLoop(cons(cons(head(tail(x)), 1n), rem), smap, tps);
    } else if (((m >= 1n) && al_truthy(xaeT15RecordFormP(x)))) {
      return xaeT12TpChkLoop(xaeT12RecPush(tail(x), rem), smap, tps);
    } else if (((m === 2n) && al_truthy(xaeT12ValuesTypeP(x)))) {
      return xaeT12TpChkLoop(xaeT12QqPushElems(tail(x), 1n, rem), smap, tps);
    } else if ((((m === 2n) || (m === 3n)) &&
      (xaeProperListLenLoop(x, 0n) === 2n) &&
      al_truthy(xaeCaseProperP(x)) &&
      (!(tail(xaeSplitRetRefinementTp(x, smap, tps)) === null)))) {
      return xaeT12TpChkLoop(cons(cons(head(x), 1n), rem), smap, tps);
    } else if (al_truthy(xaeT12FnTypeP(x))) {
      return xaeT12TpChkLoop(xaeT12QqPushElems(head(tail(x)), 0n, xaeT12QqPushElems(tail(tail(x)), 0n, rem)), smap, tps);
    } else if (((m >= 1n) && pairp(xaeT12CtrRefElems(x, smap)))) {
      return xaeT12TpChkLoop(xaeT12TpPushElems(xaeT12CtrRefElems(x, smap), rem), smap, tps);
    } else if (((m === 0n) && al_truthy(xaeT12RefineP(x, smap, tps)))) {
      return xaeT12RaiseTapp(x, smap);
    } else if (al_truthy(xaeT12BinderTpP(x, smap, tps))) {
      return xaeT12RaiseTapp(x, smap);
    } else if ((al_truthy(xaeT12RefineP(x, smap, tps)) ||
      (symbolp(head(x)) &&
        (!(head(x) === null)) &&
        al_equal(stringDowncase(al_str(head(x))), "quote")))) {
      return xaeT12TpChkLoop(rem, smap, tps);
    } else {
      return xaeT12TpChkLoop(xaeT12QqPushElems(x, 0n, rem), smap, tps);
    }
  }
}

/** True for a `(fn (P ...) R [eff])` / `(function ...)` type with a parameter list. */
export function xaeT12FnTypeP(x: unknown): boolean {
  return (
    pairp(x)
      ? (
        symbolp(head(x))
          ? (
            (!(head(x) === null))
              ? (
                pairp(tail(x))
                  ? (
                    pairp(head(tail(x)))
                      ? (() => {
                        const h = stringDowncase(al_str(head(x)));
                        return (al_equal(h, "fn") || al_equal(h, "function"));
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
 * Pushes the element and key types of a container in a refinement position onto the `(node . mode)` worklist: each a
 * refinement position (mode 1), except an inline record, read through any `(? ...)`, whose refined fields the
 * compiler's element checks do not read, so it stays a nested type position (mode 0) as it was before Wave-T18D.
 */
export function xaeT12TpPushElems(es: unknown, stk: unknown): unknown {
  if ((!pairp(es))) {
    return stk;
  } else if (al_truthy(xaeT15RecordFormP(xaeT12UnwrapOpt(head(es))))) {
    return xaeT12TpPushElems(tail(es), cons(cons(head(es), 0n), stk));
  } else {
    return xaeT12TpPushElems(tail(es), cons(cons(head(es), 1n), stk));
  }
}

/**
 * Pushes the type of every `(:k T)` / `(:k :opt T)` field of a record's items onto the `(node . mode)` worklist as a
 * mode-1 position; an `&open` row and any malformed item push nothing (the record validator reports those).
 */
export function xaeT12RecPush(items: unknown, stk: unknown): unknown {
  if ((!pairp(items))) {
    return stk;
  } else if ((pairp(head(items)) &&
    al_truthy(xaeCaseProperP(head(items))) &&
    (xaeProperListLenLoop(head(items), 0n) === 2n))) {
    return xaeT12RecPush(tail(items), cons(cons(head(tail(head(items))), 1n), stk));
  } else if ((pairp(head(items)) &&
    al_truthy(xaeCaseProperP(head(items))) &&
    (xaeProperListLenLoop(head(items), 0n) === 3n))) {
    return xaeT12RecPush(tail(items), cons(cons(nth(2n, head(items)), 1n), stk));
  } else {
    return xaeT12RecPush(tail(items), stk);
  }
}

/** The list after the first `k` elements of `x`, or nil when `x` is shorter or dotted before that point. */
export function xaeT12Tail(k: bigint, x: unknown): unknown {
  if ((k === 0n)) {
    return x;
  } else if (pairp(x)) {
    return xaeT12Tail(al_wrap((k - 1n)), tail(x));
  } else {
    return null;
  }
}

/** Element `k` of `x`, or nil past its end. */
export function xaeT12NthOr(k: bigint, x: unknown): unknown {
  const tl = xaeT12Tail(k, x);
  if (pairp(tl)) {
    return head(tl);
  } else {
    return null;
  }
}

/** True for a `def` / `def-` / `defun` / `defun-local` head name. */
export function xaeT12DefHsP(hs: string): boolean {
  return (
    al_equal(hs, "def") ||
    (al_equal(hs, "def-") || (al_equal(hs, "defun") || al_equal(hs, "defun-local")))
  );
}

/** True when a definition or `lambda` tail starts with a `-> RetType` annotation. */
export function xaeT12ArrowP(rest: unknown): boolean {
  return (
    pairp(rest) &&
    (
      symbolp(head(rest)) &&
      (
        al_bool((!(head(rest) === null))) &&
        (al_equal(stringDowncase(al_str(head(rest))), "->") && pairp(tail(rest)))
      )
    )
  );
}

/**
 * Type parameters a declaration opens for everything inside it, added to `tps`: a generic definition, `trait`, generic
 * `struct` / `defstruct` / `data` or `type` header, and a parameterized `impl`. Only a form in declaration position is
 * a declaration (`xae-t12-sc-decl`). Mirrors `xa-ref-scope-tps`.
 */
export function xaeT12ScTps(x: unknown, hs: string, tps: unknown): unknown {
  if (((al_truthy(xaeT12DefHsP(hs)) ||
      al_equal(hs, "trait") ||
      al_equal(hs, "struct") ||
      al_equal(hs, "defstruct") ||
      al_equal(hs, "data") ||
      al_equal(hs, "type")) &&
    pairp(tail(x)) &&
    pairp(head(tail(x))))) {
    return xaeT12HdrTps(tail(head(tail(x))), tps);
  } else if (al_equal(hs, "impl")) {
    return mapMerge(tps, xaeT12CtrTps(x, hs));
  } else {
    return tps;
  }
}

/** The walker scope `env` with the names a binder or parameter list introduces added to its value binders. */
export function xaeT12ScEnvAdd(bs: unknown, env: unknown): unknown {
  return cons(xaeT12FvAddNames(bs, head(env)), tail(env));
}

/** The walker scope `env` with the one lowercase name `s` added to its value binders. */
export function xaeT12ScEnvPut(s: string, env: unknown): unknown {
  return cons(mapPut(head(env), s, true), tail(env));
}

/** Pushes every element of a (possibly dotted) form list under one scope; an atom tail holds no form. */
export function xaeT12ScPushList(xs: unknown, env: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaeT12ScPushList(tail(xs), env, cons(cons(head(xs), env), stk));
  } else {
    return stk;
  }
}

/** Pushes every element of a (possibly dotted) form list as a form in declaration position, a `#(form env)` item. */
export function xaeT12ScPushDecls(xs: unknown, env: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaeT12ScPushDecls(tail(xs), env, cons([head(xs), env], stk));
  } else {
    return stk;
  }
}

/**
 * Explicit-stack walk of an expanded program over `(node . (locals . tps))` expression items and `#(form env)` items of
 * forms in declaration position (`xae-t12-sc-decl`), `locals` the value binders and `tps` the generic type parameters
 * in scope: every written type annotation is checked for a refinement binder naming a type parameter of its scope
 * (`xae-t12-tp-chk-type`), and every refined typed `let` / `let*` / `par-let` / `bind` / `mv-let` binder for the
 * use-site hygiene of the check `xae-t12-check-typed-binder` runs, inside inline refinement predicates too, which are
 * code. Quoted data and vector literals hold no code, and a `quasiquote` only its holes. Mirrors the compiler's
 * `xa-ref-hy-walk`.
 */
export function xaeT12ScWalk(stk: unknown, smap: unknown): unknown {
  if ((!pairp(stk))) {
    return true;
  } else if (vecp(head(stk))) {
    return xaeT12ScWalk(xaeT12ScDecl(al_at(head(stk), 0n), al_at(head(stk), 1n), tail(stk), smap), smap);
  } else if ((!pairp(head(head(stk))))) {
    return xaeT12ScWalk(tail(stk), smap);
  } else {
    const x = head(head(stk));
    const hs = ((symbolp(head(x)) && (!(head(x) === null))) ? stringDowncase(al_str(head(x))) : "");
    const env = tail(head(stk));
    if ((al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit"))) {
      return xaeT12ScWalk(tail(stk), smap);
    } else if (al_equal(hs, "quasiquote")) {
      return xaeT12ScWalk(xaeT12ScPushList(xaeT12QqCode(x), env, tail(stk)), smap);
    } else {
      xaeT12ScChkNode(x, hs, env, smap);
      return xaeT12ScWalk(xaeT12ScPush(x, hs, env, tail(stk), smap), smap);
    }
  }
}

/**
 * True for a head that declares something in declaration position: a definition, `trait`, `impl`, macro, `struct`,
 * `data` or `type`.
 */
export function xaeT12DeclHsP(hs: string): boolean {
  return al_or(
    xaeT12DefHsP(hs),
    () => (
      al_equal(hs, "trait") ||
      (
        al_equal(hs, "impl") ||
        (
          al_equal(hs, "defmacro") ||
          (
            al_equal(hs, "struct") ||
            (al_equal(hs, "defstruct") || (al_equal(hs, "data") || al_equal(hs, "type")))
          )
        )
      )
    )
  );
}

/**
 * Checks and pushes one form in declaration position: a top-level form, an element of a `progn` / `module` or the form
 * of a `__xa_mod_top` wrapper there, or a member of an `impl` / `trait` body there. Only there does a definition,
 * `struct`, `data`, `type`, `trait` or `impl` head declare anything, opening its header's type parameters
 * (`xae-t12-sc-tps`); in an expression it calls a local of that name, whose arguments are code: `(type (+ 0 p) ...)`
 * read `p` as a type parameter and falsely rejected a spec binder `p`, and `(type (let (((a Even) y)) a))` dropped the
 * `let` from every check. Mirrors the compiler's `xa-ref-hy-push-decl`.
 */
export function xaeT12ScDecl(f: unknown, env: unknown, stk: unknown, smap: unknown): unknown {
  const hs = ((pairp(f) && symbolp(head(f)) && (!(head(f) === null))) ? stringDowncase(al_str(head(f))) : "");
  if ((al_equal(hs, "progn") || al_equal(hs, "module"))) {
    return xaeT12ScPushDecls(tail(f), env, stk);
  } else if ((al_equal(hs, "__xa_mod_top") && pairp(tail(f)) && pairp(tail(tail(f))))) {
    return cons([nth(2n, f), env], stk);
  } else if ((!al_truthy(xaeT12DeclHsP(hs)))) {
    return cons(cons(f, env), stk);
  } else {
    const denv = cons(head(env), xaeT12ScTps(f, hs, tail(env)));
    xaeT12ScChkDecl(f, hs, denv, smap);
    return xaeT12ScPushDecl(f, hs, denv, stk, smap);
  }
}

/**
 * The declaration-scope checks one declaration owes: the types of a definition's parameters and return, of the fields
 * of a `struct` or of every `data` variant, of an alias body and of a `trait`'s required-method signatures
 * (`xae-t12-tp-chk-type`).
 */
export function xaeT12ScChkDecl(f: unknown, hs: string, env: unknown, smap: unknown): unknown {
  const tps = tail(env);
  if (al_truthy(xaeT12DefHsP(hs))) {
    return xaeT12ScChkSig(xaeT12NthOr(2n, f), xaeT12Tail(3n, f), smap, tps, 2n);
  } else if ((al_equal(hs, "struct") || al_equal(hs, "defstruct"))) {
    return xaeT12ScChkFields(xaeDefstructRawFields(xaeT12Tail(2n, f), tps, smap), smap, tps);
  } else if (al_equal(hs, "data")) {
    return xaeT12ScChkVariants(xaeT12Tail(2n, f), smap, tps);
  } else if ((al_equal(hs, "type") && (xaeProperListLenLoop(f, 0n) === 3n))) {
    return xaeT12TpChkType(nth(2n, f), smap, tps, 4n);
  } else if (al_equal(hs, "trait")) {
    return xaeT12ScChkTrait(xaeT12Tail(2n, f), smap, tps);
  } else {
    return true;
  }
}

/**
 * Pushes the code of one declaration under the scopes its checks see: a definition's parts (`xae-t12-sc-push-def`), an
 * `impl`'s members as declarations in turn, a `trait`'s members (`xae-t12-sc-push-trait`), a macro body under its
 * parameters, the field specs of a `struct` or of every `data` variant under the field names and `result`, the
 * predicates of a refined alias `(type Name (Base b pred ...))` under its binder, and those of each field spec of a
 * record alias `(type Name (record ...))`, generic or not, under the spec's binder and the alias's type parameters
 * (`xae-t12-sc-push-raw-leaves`): every use expands them, so `(type (R a) (record (:k (i64 p (let (((b (i64 a (> a 0)))
 * p)) t)))))` ran here while the compiler rejected `(R (list i64))`. A generic refined alias's predicates are read by
 * neither tool, and so not walked. Mirrors the compiler's `xa-ref-chk-rec-decls`.
 */
export function xaeT12ScPushDecl(f: unknown, hs: string, env: unknown, stk: unknown, smap: unknown): unknown {
  if (al_truthy(xaeT12DefHsP(hs))) {
    return xaeT12ScPushDef(xaeT12NthOr(2n, f), xaeT12Tail(3n, f), env, stk, smap);
  } else if (al_equal(hs, "impl")) {
    return xaeT12ScPushDecls(tail(f), env, stk);
  } else if (al_equal(hs, "trait")) {
    return xaeT12ScPushTrait(xaeT12Tail(2n, f), env, stk, smap);
  } else if (al_equal(hs, "defmacro")) {
    return xaeT12ScPushList(tail(f), xaeT12ScEnvAdd(xaeT12NthOr(2n, f), env), stk);
  } else if ((al_equal(hs, "struct") || al_equal(hs, "defstruct"))) {
    return xaeT12ScPushFields(xaeDefstructRawFields(xaeT12Tail(2n, f), tail(env), smap), env, stk, smap);
  } else if (al_equal(hs, "data")) {
    return xaeT12ScPushVars(xaeT12Tail(2n, f), env, stk, smap);
  } else if ((!(xaeProperListLenLoop(f, 0n) === 3n))) {
    return stk;
  } else if (al_truthy(xaeT15RecordFormP(nth(2n, f)))) {
    return xaeT12ScPushRawLeaves(xaeT12RecLeaves([nth(2n, f)], null), env, stk, smap);
  } else if ((symbolp(head(tail(f))) &&
    (!(head(tail(f)) === null)) &&
    al_truthy(xaeT12RefineP(nth(2n, f), smap, tail(env))))) {
    return xaeT12ScPushSpec(nth(2n, f), env, stk, smap);
  } else {
    return stk;
  }
}

/**
 * Pushes the predicates of each refinement spec among a record's field types `ts` under `env` plus the spec's binder;
 * a field naming a record alias is left to that alias's own declaration walk.
 */
export function xaeT12ScPushRawLeaves(ts: unknown, env: unknown, stk: unknown, smap: unknown): unknown {
  if ((!pairp(ts))) {
    return stk;
  } else if (al_truthy(xaeT12RefineP(head(ts), smap, tail(env)))) {
    return xaeT12ScPushRawLeaves(tail(ts), env, xaeT12ScPushList(tail(tail(head(ts))), xaeT12ScEnvPut(stringDowncase(al_str(head(tail(head(ts))))), env), stk), smap);
  } else {
    return xaeT12ScPushRawLeaves(tail(ts), env, stk, smap);
  }
}

/**
 * Pushes the sub-forms of one expression node with the scope each sees, as the compiler's `xa-ref-hy-push` does: `let`
 * initializers outside and bodies inside the binders, `let*` initializers under the binders before them, each typed
 * binder's inline spec under the binders its check sees (`xae-t12-sc-push-bnd-specs`), `lambda` parts under its
 * parameters (`xae-t12-sc-push-lam`), `bind` / `mv-let` bodies and variable specs under their variables, `match` /
 * `recv-match` bodies under their binders, `case` bodies (never their keys), and every other sub-form under the node's
 * own scope. A definition, `struct`, `data`, `type` or `trait` head here is a call, whose arguments are code.
 */
export function xaeT12ScPush(x: unknown, hs: string, env: unknown, stk: unknown, smap: unknown): unknown {
  if ((al_equal(hs, "let") || al_equal(hs, "par-let"))) {
    return xaeT12ScPushBndSpecs(xaeT12NthOr(1n, x), env, null, xaeT12ScPushInits(xaeT12NthOr(1n, x), env, xaeT12ScPushList(xaeT12Tail(2n, x), xaeT12ScEnvAdd(xaeT12NthOr(1n, x), env), stk)), smap);
  } else if (al_equal(hs, "let*")) {
    return xaeT12ScPushBndSpecs(xaeT12NthOr(1n, x), env, true, xaeT12ScPushSeq(xaeT12NthOr(1n, x), env, xaeT12Tail(2n, x), stk), smap);
  } else if ((al_equal(hs, "if-some") || al_equal(hs, "when-some"))) {
    const bs0 = xaeT12NthOr(1n, x);
    const sbs = ((pairp(bs0) && symbolp(head(bs0))) ? [bs0] : bs0);
    const rest = xaeT12Tail(2n, x);
    const thenEs = (al_equal(hs, "if-some") ? (pairp(rest) ? [head(rest)] : null) : rest);
    const elseEs = ((al_equal(hs, "if-some") && pairp(rest)) ? tail(rest) : null);
    return xaeT12ScPushBndSpecs(sbs, env, true, xaeT12ScPushSeq(sbs, env, thenEs, xaeT12ScPushList(elseEs, env, stk)), smap);
  } else if (al_equal(hs, "lambda")) {
    return xaeT12ScPushLam(xaeT12NthOr(1n, x), xaeT12Tail(2n, x), env, stk, smap);
  } else if ((al_equal(hs, "bind") || al_equal(hs, "mv-let"))) {
    const benv = xaeT12ScEnvAdd(xaeT12NthOr(1n, x), env);
    return xaeT12ScPushVarSpecs(xaeT12NthOr(1n, x), benv, cons(cons(xaeT12NthOr(2n, x), env), xaeT12ScPushList(xaeT12Tail(3n, x), benv, stk)), smap);
  } else if ((al_equal(hs, "if-match") || al_equal(hs, "when-match"))) {
    const pat = xaeT12NthOr(1n, x);
    const scrut = xaeT12NthOr(2n, x);
    const rest = xaeT12Tail(3n, x);
    const penv = cons(xaeT12ClauseBinds(pat, smap, head(env)), tail(env));
    const thenEs = (al_equal(hs, "if-match") ? (pairp(rest) ? [head(rest)] : null) : rest);
    const elseEs = ((al_equal(hs, "if-match") && pairp(rest)) ? tail(rest) : null);
    return xaeT12eScPushPatCode(
      pat,
      env,
      smap,
      cons(cons(scrut, env), xaeT12ScPushList(thenEs, penv, xaeT12ScPushList(elseEs, env, stk)))
    );
  } else if (al_equal(hs, "match")) {
    return cons(cons(xaeT12NthOr(1n, x), env), xaeT12ScPushCls(xaeT12Tail(2n, x), env, stk, smap));
  } else if (al_equal(hs, "recv-match")) {
    return xaeT12ScPushCls(tail(x), env, stk, smap);
  } else if (al_equal(hs, "case")) {
    return cons(cons(xaeT12NthOr(1n, x), env), xaeT12ScPushInits(xaeT12Tail(2n, x), env, stk));
  } else {
    return xaeT12ScPushList(x, env, stk);
  }
}

/** Pushes the initializers of a `let` / `par-let` binding list under the outer scope. */
export function xaeT12ScPushInits(bs: unknown, env: unknown, stk: unknown): unknown {
  if ((!pairp(bs))) {
    return stk;
  } else if (pairp(head(bs))) {
    return xaeT12ScPushInits(tail(bs), env, xaeT12ScPushList(tail(head(bs)), env, stk));
  } else {
    return xaeT12ScPushInits(tail(bs), env, stk);
  }
}

/** Pushes each `let*` initializer under the binders before it, then the body under all of them. */
export function xaeT12ScPushSeq(bs: unknown, env: unknown, body: unknown, stk: unknown): unknown {
  if ((!pairp(bs))) {
    return xaeT12ScPushList(body, env, stk);
  } else {
    return xaeT12ScPushSeq(tail(bs), xaeT12ScEnvAdd([head(bs)], env), body, (pairp(head(bs)) ? xaeT12ScPushList(tail(head(bs)), env, stk) : stk));
  }
}

/**
 * Pushes the inline spec predicates of each typed binding of a `let` / `par-let` (`seq` nil) or `let*` (`seq` t)
 * binding list under the scope its check sees: the outer scope and the binder itself, plus every earlier binder of a
 * `let*`. Left out, a `(let (((w Even) q)) w)` nested in such a spec escaped the hygiene and type-parameter checks.
 */
export function xaeT12ScPushBndSpecs(bs: unknown, env: unknown, seq: boolean, stk: unknown, smap: unknown): unknown {
  if ((!pairp(bs))) {
    return stk;
  } else {
    const benv = xaeT12ScEnvAdd([head(bs)], env);
    return xaeT12ScPushBndSpecs(tail(bs), (al_truthy(seq) ? benv : env), seq, (
      al_truthy(xaeT12TypedBndP(head(bs)))
        ? xaeT12ScPushSpec(head(tail(head(head(bs)))), benv, stk, smap)
        : stk
    ), smap);
  }
}

/**
 * Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `env`, which binds
 * every variable.
 */
export function xaeT12ScPushVarSpecs(vs: unknown, env: unknown, stk: unknown, smap: unknown): unknown {
  if ((!pairp(vs))) {
    return stk;
  } else if (al_truthy(xaeT12TypedVarP(head(vs)))) {
    return xaeT12ScPushVarSpecs(tail(vs), env, xaeT12ScPushSpec(head(tail(head(vs))), env, stk, smap), smap);
  } else {
    return xaeT12ScPushVarSpecs(tail(vs), env, stk, smap);
  }
}

/**
 * Pushes a definition's code under the scopes its contracts see: its parameters' inline refinements and its body
 * (each leading `ensures` clause under `result` too) under its parameters, and its `->` return refinement under those
 * plus `result` (`xae-t12-sc-push-ret`). `rest` is everything after the parameter list; a capability clause between the
 * return and the body is skipped as `xa-split-defun-sig` skips it, or the `ensures` behind `!io` lost `result`.
 */
export function xaeT12ScPushDef(ps: unknown, rest: unknown, env: unknown, stk: unknown, smap: unknown): unknown {
  const penv = xaeT12ScEnvAdd(ps, env);
  const s1 = xaeT12ScPushSpecs(ps, penv, stk, smap);
  const s2 = (al_truthy(xaeT12ArrowP(rest)) ? xaeT12ScPushRet(head(tail(rest)), penv, null, s1, smap) : s1);
  return xaeT12ScPushBody(xaeT12SkipCap((al_truthy(xaeT12ArrowP(rest)) ? tail(tail(rest)) : rest), true), penv, s2);
}

/**
 * Pushes a `lambda`'s code under the scopes the compiler's lowering gives it (`xa-ref-hy-push-lam`): its parameters'
 * inline refinements and its body under its parameters, its return refinement under those plus the guard's `__xa_lrr`.
 * A lambda carries no contract clauses, so a leading `(ensures ...)` in its body is a call, under no `result`.
 */
export function xaeT12ScPushLam(ps: unknown, rest: unknown, env: unknown, stk: unknown, smap: unknown): unknown {
  const penv = xaeT12ScEnvAdd(ps, env);
  const s1 = xaeT12ScPushSpecs(ps, penv, stk, smap);
  const s2 = (
    al_truthy(xaeT12ArrowP(rest))
      ? xaeT12ScPushRet(head(tail(rest)), xaeT12ScEnvPut("__xa_lrr", penv), true, s1, smap)
      : s1
  );
  return xaeT12ScPushList(xaeT12SkipCap((al_truthy(xaeT12ArrowP(rest)) ? tail(tail(rest)) : rest), true), penv, s2);
}

/**
 * A definition, `lambda` or required-method tail after its `->` return with a leading capability clause (`!io`,
 * `(!io !fs)`) dropped. A definition or `lambda` (`more`) has one only when another form follows it, as
 * `xa-defun-split-cap` reads it; a required method has no body, so its clause may end the tail (`xa-ref-sig-parts`).
 */
export function xaeT12SkipCap(xs: unknown, more: boolean): unknown {
  if ((pairp(xs) && al_truthy(xaeTraitCapFormP(head(xs))) && ((!al_truthy(more)) || pairp(tail(xs))))) {
    return tail(xs);
  } else {
    return xs;
  }
}

/**
 * Pushes the code of a `->` return annotation as the compiler reads it after desugaring (`xa-ref-hy-push-ret`): each
 * slot spec of a definition's `(values ...)` return, an inline spec read through any `(? ...)` and an inline record's,
 * record alias's, container's or container alias's specs (`xae-t12-sc-push-spec`) under `env` plus `result` for a
 * definition, whose `ensures` binds it, or `env` alone for a `lambda`; and both halves of a two-element `(T pred)`
 * return, `pred` under `env` plus `result` and the spec of `T` under the scope its half of the check sees, which
 * `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` conjoin (left out, a nested refined `let` there escaped the hygiene and
 * type-parameter checks). A one-field `(record (:k T))` is no `(T pred)`, and neither is a `(vec E)`: a `(map K V)`,
 * `(? (vec E))` or `(vec E N)` return was never walked, so a refined `let` in its element spec called a parameter
 * `even-p` here.
 */
export function xaeT12ScPushRet(rawret: unknown, env: unknown, lam: boolean, stk: unknown, smap: unknown): unknown {
  const u = xaeT12UnwrapOpt(rawret);
  const renv = (al_truthy(lam) ? env : xaeT12ScEnvPut("result", env));
  if (((!al_truthy(lam)) && al_truthy(xaeT12ValuesTypeP(rawret)))) {
    return xaeT12ScPushSlots(tail(rawret), renv, stk, smap);
  } else if ((al_truthy(xaeT12RefineP(u, smap, tail(env))) ||
    al_truthy(xaeT15RecordFormP(u)) ||
    (!(al_equal(xaeT12RecalName(u, smap, tail(env)), ""))) ||
    (!(al_equal(xaeT12CtralName(u, smap, tail(env)), ""))) ||
    pairp(xaeT12CtrElems(u, smap)))) {
    return xaeT12ScPushSpec(u, renv, stk, smap);
  } else if (((!al_truthy(xaeT12OptTypeP(rawret))) &&
    pairp(rawret) &&
    (xaeProperListLenLoop(rawret, 0n) === 2n))) {
    return cons(
      cons(head(tail(rawret)), xaeT12ScEnvPut("result", env)),
      xaeT12ScPushSpec(head(rawret), renv, stk, smap)
    );
  } else {
    return stk;
  }
}

/** Pushes the spec predicates of every slot of a `(values T0 T1 ...)` return under `env`. */
export function xaeT12ScPushSlots(slots: unknown, env: unknown, stk: unknown, smap: unknown): unknown {
  if ((!pairp(slots))) {
    return stk;
  } else {
    return xaeT12ScPushSlots(tail(slots), env, xaeT12ScPushSpec(head(slots), env, stk, smap), smap);
  }
}

/**
 * Pushes the predicates of an inline refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper,
 * under `env` plus its binder, and those of every field spec of an inline record (`xae-t12-rec-leaves`), of the record
 * a record alias or the container a container alias names (`xae-t12-sc-push-recal`) or of every element and key spec
 * of a container (`xae-t12-ctr-elems`) under `env`; any other annotation holds no code. Mirrors
 * `xa-ref-hy-push-spec`: stopping at a record let a nested `(let (((a Even) p)) ...)` in a `(record (:port (i64 p ...)))`
 * field call a local `even-p`, or name a type parameter, and stopping at a container alias did the same for its
 * element specs.
 */
export function xaeT12ScPushSpec(texpr: unknown, env: unknown, stk: unknown, smap: unknown): unknown {
  const u = xaeT12UnwrapOpt(texpr);
  if (al_truthy(xaeT12RefineP(u, smap, tail(env)))) {
    return xaeT12ScPushList(tail(tail(u)), xaeT12ScEnvPut(stringDowncase(al_str(head(tail(u)))), env), stk);
  } else if (al_truthy(xaeT15RecordFormP(u))) {
    return xaeT12ScPushLeaves(xaeT12RecLeaves([u], null), env, stk, smap);
  } else if (((!(al_equal(xaeT12RecalName(u, smap, tail(env)), ""))) ||
    (!(al_equal(xaeT12CtralName(u, smap, tail(env)), ""))))) {
    return xaeT12ScPushRecal([u], new Map(), env, stk, smap, 0n);
  } else if (pairp(xaeT12CtrElems(u, smap))) {
    return xaeT12ScPushLeaves(xaeT12CtrElems(u, smap), env, stk, smap);
  } else {
    return stk;
  }
}

/**
 * Pushes the spec code of the record a record alias names or the container a container alias names, as written
 * (`xae-t12-recal-rhs`, `xae-t12-ctral-rhs`): a binder typed with the alias has those specs checked at its own site, so a
 * refined `let`, `bind` or `lambda` nested in them takes the hygiene and type-parameter checks there; `(let (((a Even)
 * p)) ...)` in such a spec called a parameter `even-p` of the definition whose binder the alias typed. Nested inline
 * records and container key and element types are read in turn (`xae-t12-type-kids`), so a spec inside `(:v (vec (i64 p
 * ...)))` is walked too, and a record or container alias found there is expanded, each once (at most 512 steps).
 * Mirrors the compiler's `xa-ref-hy-push-recal`.
 */
export function xaeT12ScPushRecal(todo: unknown, seen: unknown, env: unknown, stk: unknown, smap: unknown, n: bigint): unknown {
  if (((!pairp(todo)) || (n > 512n))) {
    return stk;
  } else {
    const u = xaeT12UnwrapOpt(head(todo));
    const nm = xaeT12RecalName(u, smap, tail(env));
    const cn = (al_equal(nm, "") ? xaeT12CtralName(u, smap, tail(env)) : "");
    const al = (al_equal(nm, "") ? cn : nm);
    if (((!(al_equal(nm, ""))) && (!seen.has(nm)))) {
      return xaeT12ScPushRecal(append(xaeT12RecLeaves([xaeT12RecalRhs(nm, smap, 0n)], null), tail(todo)), mapPut(seen, nm, true), env, stk, smap, al_wrap((n + 1n)));
    } else if (((!(al_equal(cn, ""))) && (!seen.has(cn)))) {
      return xaeT12ScPushRecal(cons(xaeT12CtralRhs(cn, smap, 0n), tail(todo)), mapPut(seen, cn, true), env, stk, smap, al_wrap((n + 1n)));
    } else if ((!(al_equal(al, "")))) {
      return xaeT12ScPushRecal(tail(todo), seen, env, stk, smap, al_wrap((n + 1n)));
    } else if (al_truthy(xaeT12RefineP(u, smap, tail(env)))) {
      return xaeT12ScPushRecal(tail(todo), seen, env, xaeT12ScPushList(tail(tail(u)), xaeT12ScEnvPut(stringDowncase(al_str(head(tail(u)))), env), stk), smap, al_wrap((n + 1n)));
    } else {
      return xaeT12ScPushRecal(append(xaeT12TypeKids(u, smap), tail(todo)), seen, env, stk, smap, al_wrap((n + 1n)));
    }
  }
}

/** `xae-t12-sc-push-spec` over the field types of a record (`xae-t12-rec-leaves`), none of them a record. */
export function xaeT12ScPushLeaves(ts: unknown, env: unknown, stk: unknown, smap: unknown): unknown {
  if ((!pairp(ts))) {
    return stk;
  } else {
    return xaeT12ScPushLeaves(tail(ts), env, xaeT12ScPushSpec(head(ts), env, stk, smap), smap);
  }
}

/**
 * Pushes the inline refinements of a parameter or field spec list under `env`: each type annotation's spec predicates
 * and each `(x T pred)` predicate slot. Mirrors `xa-ref-hy-push-specs`.
 */
export function xaeT12ScPushSpecs(ps: unknown, env: unknown, stk: unknown, smap: unknown): unknown {
  if ((!pairp(ps))) {
    return stk;
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))))) {
    return xaeT12ScPushSpecs(tail(ps), env, xaeT12ScPushList(tail(tail(head(ps))), env, xaeT12ScPushSpec(head(tail(head(ps))), env, stk, smap)), smap);
  } else {
    return xaeT12ScPushSpecs(tail(ps), env, stk, smap);
  }
}

/**
 * Pushes a `struct` or ADT variant's field specs under the scope its generated helpers check them in: every field name
 * and `result`, on top of `env`.
 */
export function xaeT12ScPushFields(fs: unknown, env: unknown, stk: unknown, smap: unknown): unknown {
  return xaeT12ScPushSpecs(fs, xaeT12ScEnvPut("result", xaeT12ScEnvAdd(fs, env)), stk, smap);
}

/** Pushes the field specs of every `data` variant, each under its own field names (`xae-t12-sc-push-fields`). */
export function xaeT12ScPushVars(vs: unknown, env: unknown, stk: unknown, smap: unknown): unknown {
  if ((!pairp(vs))) {
    return stk;
  } else if (pairp(head(vs))) {
    return xaeT12ScPushVars(tail(vs), env, xaeT12ScPushFields(xaeRewriteFieldsTypePromote(tail(head(vs)), smap, tail(env), null), env, stk, smap), smap);
  } else {
    return xaeT12ScPushVars(tail(vs), env, stk, smap);
  }
}

/**
 * Pushes a body: each leading `requires` / `ensures` / `decreases` clause (never the last form) under `env`, an
 * `ensures` one under `env` plus `result`, then the remaining forms under `env`.
 */
export function xaeT12ScPushBody(body: unknown, env: unknown, stk: unknown): unknown {
  if ((pairp(body) &&
    pairp(tail(body)) &&
    pairp(head(body)) &&
    symbolp(head(head(body))) &&
    (!(head(head(body)) === null)) &&
    al_truthy((() => {
      const h = stringDowncase(al_str(head(head(body))));
      return (al_equal(h, "requires") || (al_equal(h, "ensures") || al_equal(h, "decreases")));
    })()))) {
    return xaeT12ScPushBody(tail(body), env, xaeT12ScPushList(tail(head(body)), (
      al_equal(stringDowncase(al_str(head(head(body)))), "ensures")
        ? cons(mapPut(head(env), "result", true), tail(env))
        : env
    ), stk));
  } else {
    return xaeT12ScPushList(body, env, stk);
  }
}

/**
 * Pushes `match` / `recv-match` clauses: a guard and body under the variables the pattern binds, an `(:after ms)`
 * timeout clause under the outer scope. The pattern itself is data.
 */
export function xaeT12ScPushCls(cls: unknown, env: unknown, stk: unknown, smap: unknown): unknown {
  if ((!pairp(cls))) {
    return stk;
  } else if ((!pairp(head(cls)))) {
    return xaeT12ScPushCls(tail(cls), env, stk, smap);
  } else if (al_truthy(xaeT12RecvAfterP(head(head(cls))))) {
    return xaeT12ScPushCls(tail(cls), env, xaeT12ScPushList(head(cls), env, stk), smap);
  } else {
    return xaeT12ScPushCls(tail(cls), env, xaeT12eScPushPatCode(
      head(head(cls)),
      env,
      smap,
      xaeT12ScPushList(tail(head(cls)), cons(xaeT12ClauseBinds(head(head(cls)), smap, head(env)), tail(env)), stk)
    ), smap);
  }
}

/**
 * Pushes a trait's members: a default `(def m ...)` as a declaration of its own and a required method's code
 * (`xae-t12-sc-push-sig`), skipping a `:super <spec>` clause.
 */
export function xaeT12ScPushTrait(ms: unknown, env: unknown, stk: unknown, smap: unknown): unknown {
  if ((!pairp(ms))) {
    return stk;
  } else if ((symbolp(head(ms)) &&
    (!(head(ms) === null)) &&
    al_equal(stringDowncase(al_str(head(ms))), ":super"))) {
    return xaeT12ScPushTrait(xaeT12Tail(2n, ms), env, stk, smap);
  } else if (al_truthy(xaeT12ReqMethodP(head(ms)))) {
    return xaeT12ScPushTrait(tail(ms), env, xaeT12ScPushSig(head(ms), env, stk, smap), smap);
  } else {
    return xaeT12ScPushTrait(tail(ms), env, cons([head(ms), env], stk), smap);
  }
}

/**
 * Pushes a required trait method's code under the scopes of the impls it is carried onto: its parameters' inline
 * refinements and its contract clauses under its parameters (`ensures` under `result` too), and its return refinement
 * under those plus `result`. Mirrors the compiler's `xa-ref-hy-push-sig`, which skips a capability clause before the
 * contracts (`xa-ref-sig-parts`): read as a body form, `!io` ended the clause walk and left `result` out of `ensures`.
 */
export function xaeT12ScPushSig(m: unknown, env: unknown, stk: unknown, smap: unknown): unknown {
  const penv = xaeT12ScEnvAdd(head(tail(m)), env);
  const s1 = xaeT12ScPushSpecs(head(tail(m)), penv, stk, smap);
  const s2 = xaeT12ScPushRet(nth(3n, m), penv, null, s1, smap);
  return xaeT12ScPushBody(append(xaeT12SkipCap(xaeT12Tail(4n, m), null), [true]), penv, s2);
}

/**
 * The declaration-scope checks one walked expression node owes: the parameter and return types of a `lambda` and the
 * type and hygiene of every refined typed binder (`xae-t12-tp-chk-type`, `xae-t12-sc-chk-bnd`).
 */
export function xaeT12ScChkNode(x: unknown, hs: string, env: unknown, smap: unknown): unknown {
  const tps = tail(env);
  if (al_equal(hs, "lambda")) {
    const ps = xaeT12NthOr(1n, x);
    const rest = xaeT12Tail(2n, x);
    const locals = xaeT12FvAddNames(ps, head(env));
    xaeT12ScChkSig(ps, rest, smap, tps, 3n);
    xaeT12HyChkBinders(ps, locals, smap, tps, "lambda");
    if (al_truthy(xaeT12ArrowP(rest))) {
      return xaeT12HyChkRet(head(tail(rest)), mapPut(locals, "__xa_lrr", true), smap, tps, "lambda");
    } else {
      return true;
    }
  } else if ((al_equal(hs, "let") || al_equal(hs, "par-let"))) {
    return xaeT12ScChkLet(xaeT12NthOr(1n, x), hs, head(env), smap, tps);
  } else if (al_equal(hs, "let*")) {
    return xaeT12ScChkSeq(xaeT12NthOr(1n, x), head(env), smap, tps);
  } else if ((al_equal(hs, "if-some") || al_equal(hs, "when-some"))) {
    const bs = xaeT12NthOr(1n, x);
    if ((pairp(bs) && pairp(head(bs)))) {
      return xaeT12ScChkSeq(bs, head(env), smap, tps);
    } else {
      return true;
    }
  } else if ((al_equal(hs, "bind") || al_equal(hs, "mv-let"))) {
    return xaeT12ScChkVars(xaeT12NthOr(1n, x), hs, xaeT12FvAddNames(xaeT12NthOr(1n, x), head(env)), smap, tps);
  } else {
    return true;
  }
}

/** Checks the parameter types and the `->` return type of one `lambda` (`rmode` 3) or definition (`rmode` 2) signature. */
export function xaeT12ScChkSig(ps: unknown, rest: unknown, smap: unknown, tps: unknown, rmode: bigint): unknown {
  xaeT12ScChkFields(ps, smap, tps);
  if (al_truthy(xaeT12ArrowP(rest))) {
    return xaeT12TpChkType(head(tail(rest)), smap, tps, rmode);
  } else {
    return true;
  }
}

/** Checks the type of every `(name T ...)` parameter or field spec of a list. */
export function xaeT12ScChkFields(fs: unknown, smap: unknown, tps: unknown): unknown {
  if ((!pairp(fs))) {
    return true;
  } else if ((pairp(head(fs)) && pairp(tail(head(fs))))) {
    xaeT12TpChkType(head(tail(head(fs))), smap, tps, 1n);
    return xaeT12ScChkFields(tail(fs), smap, tps);
  } else {
    return xaeT12ScChkFields(tail(fs), smap, tps);
  }
}

/** Checks the field types of every variant of a `data` declaration. */
export function xaeT12ScChkVariants(vs: unknown, smap: unknown, tps: unknown): unknown {
  if ((!pairp(vs))) {
    return true;
  } else if (pairp(head(vs))) {
    xaeT12ScChkFields(xaeRewriteFieldsTypePromote(tail(head(vs)), smap, tps, null), smap, tps);
    return xaeT12ScChkVariants(tail(vs), smap, tps);
  } else {
    return xaeT12ScChkVariants(tail(vs), smap, tps);
  }
}

/** Checks the parameter and return types of every required method of a trait body. */
export function xaeT12ScChkTrait(ms: unknown, smap: unknown, tps: unknown): unknown {
  if ((!pairp(ms))) {
    return true;
  } else if (al_truthy(xaeT12ReqMethodP(head(ms)))) {
    xaeT12ScChkFields(head(tail(head(ms))), smap, tps);
    xaeT12TpChkType(nth(3n, head(ms)), smap, tps, 2n);
    return xaeT12ScChkTrait(tail(ms), smap, tps);
  } else {
    return xaeT12ScChkTrait(tail(ms), smap, tps);
  }
}

/** True for a typed binder `(name T)` of a `let` binding or a `bind` / `mv-let` variable list. */
export function xaeT12TypedVarP(v: unknown): boolean {
  return (
    pairp(v) &&
    (
      symbolp(head(v)) &&
      (al_bool((!(head(v) === null))) && (pairp(tail(v)) && al_bool((tail(tail(v)) === null))))
    )
  );
}

/**
 * Checks one typed binder `(name T)` of form `hs`: its type's scope, and its alias-contributed predicates against
 * `locals`, the binders in scope where its contract check runs.
 */
export function xaeT12ScChkBnd(v: unknown, hs: string, locals: unknown, smap: unknown, tps: unknown): unknown {
  xaeT12TpChkType(head(tail(v)), smap, tps, 1n);
  return xaeT12HyChk(xaeT12AliasPart(head(tail(v)), smap, tps, head(v), null), locals, smap, (hs + " binder " + stringDowncase(al_str(head(v)))));
}

/**
 * Checks a parallel `let` / `par-let`: each typed binding under the outer scope `locals` and the binder itself, the
 * scope its check sees, never a sibling's.
 */
export function xaeT12ScChkLet(bs: unknown, hs: string, locals: unknown, smap: unknown, tps: unknown): unknown {
  if ((!pairp(bs))) {
    return true;
  } else if ((pairp(head(bs)) && al_truthy(xaeT12TypedVarP(head(head(bs)))))) {
    xaeT12ScChkBnd(head(head(bs)), hs, mapPut(locals, stringDowncase(al_str(head(head(head(bs))))), true), smap, tps);
    return xaeT12ScChkLet(tail(bs), hs, locals, smap, tps);
  } else {
    return xaeT12ScChkLet(tail(bs), hs, locals, smap, tps);
  }
}

/** Checks a `let*`: each typed binding under the outer scope, every earlier binder and itself. */
export function xaeT12ScChkSeq(bs: unknown, locals: unknown, smap: unknown, tps: unknown): unknown {
  if ((!pairp(bs))) {
    return true;
  } else {
    const nl = xaeT12FvAddNames([head(bs)], locals);
    if ((pairp(head(bs)) && al_truthy(xaeT12TypedVarP(head(head(bs)))))) {
      xaeT12ScChkBnd(head(head(bs)), "let*", nl, smap, tps);
    } else {
      true;
    }
    return xaeT12ScChkSeq(tail(bs), nl, smap, tps);
  }
}

/** Checks a `bind` / `mv-let` variable list: every typed variable under `locals`, which binds all of them. */
export function xaeT12ScChkVars(vs: unknown, hs: string, locals: unknown, smap: unknown, tps: unknown): unknown {
  if ((!pairp(vs))) {
    return true;
  } else if (al_truthy(xaeT12TypedVarP(head(vs)))) {
    xaeT12ScChkBnd(head(vs), hs, locals, smap, tps);
    return xaeT12ScChkVars(tail(vs), hs, locals, smap, tps);
  } else {
    return xaeT12ScChkVars(tail(vs), hs, locals, smap, tps);
  }
}

/**
 * First symbol of a tree that the module privacy map marks private, as its `(name . module)` hit, or nil. A vector, the
 * reader's `#(...)` (a quasiquote's vector template holes included), is searched element by element.
 */
export function xaeT12PrivHit(stk: unknown, privmap: unknown): unknown {
  if ((!pairp(stk))) {
    return null;
  } else {
    const x = head(stk);
    if (pairp(x)) {
      return xaeT12PrivHit(cons(head(x), cons(tail(x), tail(stk))), privmap);
    } else if (vecp(x)) {
      return xaeT12PrivHit(xaeT12VecOnto(x, al_wrap((al_len(x) - 1n)), tail(stk)), privmap);
    } else if ((symbolp(x) &&
      (!(x === null)) &&
      (!(xaeModPrivHit(stringDowncase(al_str(x)), privmap) === null)))) {
      return xaeModPrivHit(stringDowncase(al_str(x)), privmap);
    } else {
      return xaeT12PrivHit(tail(stk), privmap);
    }
  }
}

/** Pushes the elements of vector `v`, from index `i` down, onto a worklist. */
export function xaeT12VecOnto(v: unknown, i: bigint, stk: unknown): unknown {
  if ((i < 0n)) {
    return stk;
  } else {
    return xaeT12VecOnto(v, al_wrap((i - 1n)), cons(al_at(v, i), stk));
  }
}

/**
 * Rejects an exported refined alias whose expanded predicate reaches a name its module keeps private: the predicate
 * is expanded at every use site, and code outside the module may not name a non-exported symbol, so exporting `Even`
 * over a `def-` helper `even-p` left `geo/Even` unusable everywhere outside `geo`. An exported record alias, generic or
 * not, takes the same check over the field specs its uses expand (`xae-t12-rec-reach`): over a private `pos-p`, `(type
 * Cfg (record (:port (i64 p (pos-p p)))))` ran here while every single-unit compiled build failed at the use; an exported
 * container alias takes it over its element specs, as a record's container fields do. Mirrors the compiler's
 * `xa-ref-chk-exported`.
 */
export function xaeT12ChkExported(forms: unknown, smap: unknown, privmap: unknown): unknown {
  if ((!pairp(forms))) {
    return true;
  } else {
    const f = head(forms);
    const ty = (
      pairp(f) &&
      (
        symbolp(head(f)) &&
        (
          al_bool((!(head(f) === null))) &&
          (
            al_equal(stringDowncase(al_str(head(f))), "type") &&
            al_bool((xaeProperListLenLoop(f, 0n) === 3n))
          )
        )
      )
    );
    const rec = (al_truthy(ty) ? xaeT15RecordFormP(nth(2n, f)) : null);
    const hdr = (al_truthy(ty) ? head(tail(f)) : null);
    const ctr = (
      al_truthy(ty)
        ? (
          al_bool((!al_truthy(rec))) &&
          al_bool((!(al_equal(xaeT12CtralName(hdr, smap, new Map()), ""))))
        )
        : null
    );
    const nm = ((al_truthy(ty) && symbolp(hdr) && (!(hdr === null))) ? stringDowncase(al_str(hdr)) : ((al_truthy(rec) && pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null))) ? stringDowncase(al_str(head(hdr))) : ""));
    const pub = (al_bool((stringFind(nm, "/", 0n) >= 0n)) && al_bool((xaeModPrivHit(nm, privmap) === null)));
    const r = ((al_truthy(pub) && (!al_truthy(rec))) ? xaeT12RefineOf(hdr, smap, new Map()) : null);
    const hit = ((!al_truthy(pub)) ? null : ((al_truthy(rec) || al_truthy(ctr)) ? xaeT12PrivHit(xaeT12RecReach([nth(2n, f)], new Map(), smap, (pairp(hdr) ? xaeTparamSet(tail(hdr), new Map()) : new Map()), null, 0n), privmap) : ((r === null) ? null : xaeT12PrivHit([tail(r)], privmap))));
    if ((hit === null)) {
      return xaeT12ChkExported(tail(forms), smap, privmap);
    } else {
      const pn = head(hit);
      const sl = xaeModLastSlash(pn, 0n, -1n);
      const mem = ((sl < 0n) ? pn : al_sub(pn, al_wrap((sl + 1n)), al_len(pn)));
      return xaeRaise(("Module error: exported refined type alias " + nm + " calls private symbol " + mem + " of module " + tail(hit) + "; export " + mem + " or keep the alias private"));
    }
  }
}

/**
 * The code a record or container type's check expands, as a list of predicate lists: each refinement spec's and refined
 * alias field or element type's predicates (`xae-t12-refine-of`, its alias chain included) and those of every record
 * alias (`xae-t12-recal-rhs`) and container alias (`xae-t12-ctral-rhs`) a field or element names, each alias expanded
 * once (at most 512 steps); a container's key and element types are read in turn. Mirrors the compiler's
 * `xa-ref-rec-reach`.
 */
export function xaeT12RecReach(todo: unknown, seen: unknown, smap: unknown, tpset: unknown, acc: unknown, n: bigint): unknown {
  if (((!pairp(todo)) || (n > 512n))) {
    return acc;
  } else {
    const u = xaeT12UnwrapOpt(head(todo));
    const nm = xaeT12RecalName(u, smap, tpset);
    const cn = (al_equal(nm, "") ? xaeT12CtralName(u, smap, tpset) : "");
    const al = (al_equal(nm, "") ? cn : nm);
    if ((al_truthy(xaeT15RecordFormP(u)) || pairp(xaeT12CtrElems(u, smap)))) {
      return xaeT12RecReach(append(xaeT12TypeKids(u, smap), tail(todo)), seen, smap, tpset, acc, al_wrap((n + 1n)));
    } else if (((!(al_equal(al, ""))) && seen.has(al))) {
      return xaeT12RecReach(tail(todo), seen, smap, tpset, acc, al_wrap((n + 1n)));
    } else if ((!(al_equal(nm, "")))) {
      return xaeT12RecReach(append(xaeT12RecLeaves([xaeT12RecalRhs(nm, smap, 0n)], null), tail(todo)), mapPut(seen, nm, true), smap, tpset, acc, al_wrap((n + 1n)));
    } else if ((!(al_equal(cn, "")))) {
      return xaeT12RecReach(cons(xaeT12CtralRhs(cn, smap, 0n), tail(todo)), mapPut(seen, cn, true), smap, tpset, acc, al_wrap((n + 1n)));
    } else {
      const r = xaeT12RefineOf(u, smap, tpset);
      return xaeT12RecReach(tail(todo), seen, smap, tpset, ((r === null) ? acc : cons(tail(r), acc)), al_wrap((n + 1n)));
    }
  }
}

/**
 * Lowercase name of the record alias `u` names, plain `Cfg` or applied `(Cfg i64)` (`xae-t12-recal-rhs`), or ""; a type
 * parameter of `tpset` names no alias. Mirrors the compiler's `xa-ref-recal-name`.
 */
export function xaeT12RecalName(u: unknown, smap: unknown, tpset: unknown): string {
  const h = ((symbolp(u) && (!(u === null))) ? u : ((pairp(u) &&
    al_truthy(xaeCaseProperP(u)) &&
    symbolp(head(u)) &&
    (!(head(u) === null)) &&
    (!al_truthy(xaeT15RecordFormP(u)))) ? head(u) : null));
  const s = ((h === null) ? "" : stringDowncase(al_str(h)));
  if ((al_equal(s, "") || tpset.has(s) || (xaeT12RecalRhs(s, smap, 0n) === null))) {
    return "";
  } else {
    return s;
  }
}

/**
 * The record form alias `nm` declares, followed through plain and (for 0-arity aliases) nullable alias chains (16 hops)
 * and as written, or nil.
 */
export function xaeT12RecalRhs(nm: string, smap: unknown, n: bigint): unknown {
  const arec = ((n > 16n) ? null : xaeLookupAlias(nm, smap));
  if ((arec === null)) {
    return null;
  } else {
    const rhs = al_at(arec, 1n);
    const u = ((al_at(arec, 0n) === null) ? xaeT12UnwrapOpt(rhs) : rhs);
    if (al_truthy(xaeT15RecordFormP(u))) {
      return u;
    } else if ((symbolp(u) && (!(u === null)))) {
      return xaeT12RecalRhs(stringDowncase(al_str(u)), smap, al_wrap((n + 1n)));
    } else {
      return null;
    }
  }
}

/**
 * Lowercase name of the container alias `u` names (`xae-t12-ctral-rhs`), or ""; a type parameter of `tpset` names no
 * alias. Mirrors the compiler's `xa-ref-ctral-name`.
 */
export function xaeT12CtralName(u: unknown, smap: unknown, tpset: unknown): string {
  const s = ((symbolp(u) && (!(u === null))) ? stringDowncase(al_str(u)) : "");
  if ((al_equal(s, "") || tpset.has(s) || (xaeT12CtralRhs(s, smap, 0n) === null))) {
    return "";
  } else {
    return s;
  }
}

/**
 * The container or nullable `(? T)` form the non-generic alias `nm` declares (`xae-t12-ctr-form-p`), followed through
 * plain and nullable alias chains (16 hops) and as written, or nil: the targets of the compiler's container alias table.
 */
export function xaeT12CtralRhs(nm: string, smap: unknown, n: bigint): unknown {
  const arec = ((n > 16n) ? null : xaeLookupAlias(nm, smap));
  if (((arec === null) || (!(al_at(arec, 0n) === null)))) {
    return null;
  } else {
    const u = xaeT12UnwrapOpt(al_at(arec, 1n));
    if (al_truthy(xaeT12CtrFormP(al_at(arec, 1n), smap))) {
      return al_at(arec, 1n);
    } else if ((symbolp(u) && (!(u === null)))) {
      return xaeT12CtralRhs(stringDowncase(al_str(u)), smap, al_wrap((n + 1n)));
    } else {
      return null;
    }
  }
}

/**
 * Qualifies a refinement spec annotation written inside lexical scope `lex`: the base as a type, and every predicate
 * as an expression with `lex` and the binder in scope, so a predicate calling a module helper names it qualified
 * while a parameter or local of the same name stays the local.
 */
export function xaeT12ModRwRtype(texpr: unknown, tpset: unknown, env: unknown, lex: unknown): unknown {
  return cons(
    xaeModRwType(head(texpr), tpset, env),
    cons(
      head(tail(texpr)),
      xaeModRwExprs(tail(tail(texpr)), mapPut(lex, stringDowncase(al_str(head(tail(texpr)))), true), env)
    )
  );
}

/**
 * `xae-mod-rw-type` for an annotation inside lexical scope `lex` (parameters, enclosing locals). A refinement spec is
 * read through the `(? T)` and `(values T ...)` wrappers the checks read it through, through the field types of a
 * `(record ...)` (`xae-t15-mod-rw-record`) and through a container's key and element types (`xae-t12-mod-ctr-p`), keeping
 * `lex`: `xae-mod-rw-type` rewrote a spec there with an empty scope, so a parameter `lim` read by `(? (i64 p (funcall lim
 * p)))` became the module helper `m/lim`, and `(vec (i64 p (pos-p p)))` called a top-level `pos-p` instead of the
 * module's own. Mirrors the compiler's `xa-mod-rw-type-lex`.
 */
export function xaeModRwTypeLex(texpr: unknown, tpset: unknown, env: unknown, lex: unknown): unknown {
  if (al_truthy(xaeT21aNtbaseP(texpr))) {
    return [xaeT21aNtbaseTag, xaeModRwTypeLex(head(tail(texpr)), tpset, env, lex)];
  } else if (al_truthy(xaeT12WrapTypeP(texpr))) {
    return cons(head(texpr), xaeModRwWrapTypes(tail(texpr), tpset, env, lex, null));
  } else if (al_truthy(xaeT15RecordFormP(texpr))) {
    return xaeT15ModRwRecord(texpr, tpset, env, lex);
  } else if (al_truthy(xaeT12ModCtrP(texpr, tpset, env))) {
    return cons(xaeModRwType(head(texpr), tpset, env), xaeModRwWrapTypes(tail(texpr), tpset, env, lex, null));
  } else if ((al_truthy(xaeT12RefineShapeP(texpr)) &&
    al_truthy(xaeT12ModRefineBaseP(head(texpr), tpset, env)))) {
    return xaeT12ModRwRtype(texpr, tpset, env, lex);
  } else {
    return xaeModRwType(texpr, tpset, env);
  }
}

/**
 * True for a container annotation whose key and element types may carry refinement specs: a `list`, `vec`, `vector`,
 * `pvec` or `map` form, unique or length-indexed (`xae-t12-ctr-elems`), whose head names neither a type parameter nor a
 * type the module rewrite env sees. Mirrors the compiler's `xa-mod-ctr-type-p`.
 */
export function xaeT12ModCtrP(texpr: unknown, tpset: unknown, env: unknown): boolean {
  return (
    pairp(texpr)
      ? (
        al_truthy(xaeCaseProperP(texpr))
          ? (
            symbolp(head(texpr))
              ? (
                (!(head(texpr) === null))
                  ? (() => {
                    const h = stringDowncase(al_str(head(texpr)));
                    const n = xaeProperListLenLoop(texpr, 0n);
                    return (
                      al_truthy((
                        ((n === 2n) &&
                          (al_equal(h, "list") ||
                            al_equal(h, "vec") ||
                            al_equal(h, "vector") ||
                            al_equal(h, "pvec") ||
                            al_equal(h, "!vec")))
                          ? true
                          : al_or(
                            (
                              (n === 3n)
                                ? (
                                  (al_equal(h, "vec") || al_equal(h, "vector") || al_equal(h, "!vec"))
                                    ? xaeT12LenIdxP(nth(2n, texpr))
                                    : null
                                )
                                : null
                            ),
                            () => (al_bool((n === 3n)) && (al_equal(h, "map") || al_equal(h, "!map")))
                          )
                      ))
                        ? (
                          al_bool((!tpset.has(h))) &&
                          al_bool((xaeModLookupTypeArity(
                            h,
                            mapMerge(al_vec_get_or(env, 12n, new Map()), xaeModAllTypesMap(env)),
                            al_at(env, 5n),
                            al_at(env, 6n)
                          ) === null))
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
  );
}

/**
 * True for a container annotation the module rewriter reads (`xae-t12-mod-ctr-p`) whose key or element types reach an
 * inline refinement spec through `(? T)` wrappers, inline record fields and nested containers: `-> (vec (i64 p (> p (len
 * result))))` is that container type, its spec reading `result`, while `-> (vec (non-empty result))` stays a `(T pred)`
 * return. Mirrors the compiler's `xa-mod-ctr-spec-p`.
 */
export function xaeT12ModCtrSpecP(texpr: unknown, tpset: unknown, env: unknown): boolean {
  return (
    al_truthy(xaeT12ModCtrP(texpr, tpset, env))
      ? xaeT12ModSpecLeafP(tail(texpr), tpset, env, 0n)
      : null
  );
}

/** Worklist worker of `xae-t12-mod-ctr-spec-p` over the types on `stk`, bounded by a node budget (false past it). */
export function xaeT12ModSpecLeafP(stk: unknown, tpset: unknown, env: unknown, n: bigint): boolean {
  if (((!pairp(stk)) || (n > 4096n))) {
    return null;
  } else {
    const u = xaeT12UnwrapOpt(head(stk));
    if ((al_truthy(xaeT12RefineShapeP(u)) && al_truthy(xaeT12ModRefineBaseP(head(u), tpset, env)))) {
      return true;
    } else if (al_truthy(xaeT15RecordFormP(u))) {
      return xaeT12ModSpecLeafP(xaeT12RecLeaves([u], tail(stk)), tpset, env, al_wrap((n + 1n)));
    } else if (al_truthy(xaeT12ModCtrP(u, tpset, env))) {
      return xaeT12ModSpecLeafP(append(tail(u), tail(stk)), tpset, env, al_wrap((n + 1n)));
    } else {
      return xaeT12ModSpecLeafP(tail(stk), tpset, env, al_wrap((n + 1n)));
    }
  }
}

/**
 * True for a container annotation (`xae-t12-ctr-elems`) whose key or element types reach an inline refinement spec
 * (`xae-t12-spec-leaves`), so the two-element return `-> (vec (i64 p (> p (len result))))` is the container type the
 * compiler's desugaring reads, not a `(T pred)` whose predicate `(i64 p ...)` failed `--check-contracts` with
 * `Unbound symbol: i64`.
 */
export function xaeT12CtrSpecP(texpr: unknown, smap: unknown, tpset: unknown): boolean {
  const ks = xaeT12CtrElems(texpr, smap);
  return (pairp(ks) ? xaeT12AnyRefineP(xaeT12SpecLeaves(ks, smap, null), smap, tpset) : null);
}

/** True when some type of `us` is a refinement spec in scope `smap` / `tpset` (`xae-t12-refine-p`). */
export function xaeT12AnyRefineP(us: unknown, smap: unknown, tpset: unknown): boolean {
  if ((!pairp(us))) {
    return null;
  } else if (al_truthy(xaeT12RefineP(head(us), smap, tpset))) {
    return true;
  } else {
    return xaeT12AnyRefineP(tail(us), smap, tpset);
  }
}

/** True for the nullable `(? T)` and multi-value `(values T ...)` type wrappers, as proper lists. */
export function xaeT12WrapTypeP(texpr: unknown): boolean {
  return (
    pairp(texpr)
      ? (
        al_truthy(xaeCaseProperP(texpr))
          ? (pairp(tail(texpr)) ? al_or(xaeT12OptTypeP(texpr), () => xaeT12ValuesTypeP(texpr)) : null)
          : null
      )
      : null
  );
}

/** `xae-mod-rw-type-lex` over the elements of a type wrapper under the same lexical scope. */
export function xaeModRwWrapTypes(ts: unknown, tpset: unknown, env: unknown, lex: unknown, acc: unknown): unknown {
  if ((!pairp(ts))) {
    return reverse(acc);
  } else {
    return xaeModRwWrapTypes(tail(ts), tpset, env, lex, cons(xaeModRwTypeLex(head(ts), tpset, env, lex), acc));
  }
}

/** Lexical scope a field type's refinement predicates see: the field's own name, bound by every generated contract. */
export function xaeT12FieldLex(sp: unknown): unknown {
  if ((symbolp(head(sp)) && (!(head(sp) === null)))) {
    return mapPut(new Map(), stringDowncase(al_str(head(sp))), true);
  } else {
    return new Map();
  }
}

/**
 * Qualifies the inline invariant of a `(field T pred)` spec as an expression with the field name in scope; every
 * other spec tail stays verbatim for the field validator.
 */
export function xaeT12ModRwFieldTail(sp: unknown, env: unknown): unknown {
  const tl = tail(tail(sp));
  if ((pairp(tl) &&
    (tail(tl) === null) &&
    pairp(head(tl)) &&
    symbolp(head(sp)) &&
    (!(head(sp) === null)))) {
    return [xaeModRwExpr(head(tl), xaeT12FieldLex(sp), env)];
  } else {
    return tl;
  }
}

/**
 * `xae-mtp-rw-type` for a macro-template annotation inside template scope `sc`: a refinement spec keeps its binder
 * and has every predicate rewritten as template code with `sc` and the binder in scope, read through the `(? T)` and
 * `(values T ...)` wrappers, the field types of a `(record ...)` (`xae-mtp-rw-rec-items`) and a container's key and
 * element types (`xae-t12-mod-ctr-p`) too, unless a hole stands for part of the element list, and through each item
 * after a hole head `(,ty T ...)`, which the hole may make any of those wrappers (`xae-mtp-rw-hole-items`). Mirrors the
 * compiler's `xa-mtp-rtype`.
 */
export function xaeMtpRwRtype(texpr: unknown, mlex: unknown, env: unknown, sc: unknown): unknown {
  if ((pairp(texpr) &&
    al_truthy(xaeCaseProperP(texpr)) &&
    al_truthy(xaeMtpHoleP(head(texpr))) &&
    al_truthy(xaeT12MtpNoHoleTailP(tail(texpr))))) {
    return cons(xaeMtpHole(head(texpr), mlex, env), xaeMtpRwHoleItems(tail(texpr), mlex, env, sc, null));
  } else if ((al_truthy(xaeT12WrapTypeP(texpr)) && al_truthy(xaeT12MtpNoHoleTailP(tail(texpr))))) {
    return cons(head(texpr), xaeMtpRwWrapTypes(tail(texpr), mlex, env, sc, null));
  } else if ((al_truthy(xaeT15RecordFormP(texpr)) &&
    al_truthy(xaeCaseProperP(texpr)) &&
    al_truthy(xaeT12MtpNoHoleTailP(tail(texpr))))) {
    return cons(head(texpr), xaeMtpRwRecItems(tail(texpr), mlex, env, sc, null));
  } else if ((al_truthy(xaeT12ModCtrP(texpr, xaeModEnvTpset(env), env)) &&
    al_truthy(xaeT12MtpNoHoleTailP(tail(texpr))))) {
    return cons(xaeMtpRwType(head(texpr), mlex, env), xaeMtpRwWrapTypes(tail(texpr), mlex, env, sc, null));
  } else if ((al_truthy(xaeT12RefineShapeP(texpr)) &&
    al_truthy(xaeT12ModRefineBaseP(head(texpr), xaeModEnvTpset(env), env)))) {
    return cons(
      xaeMtpRwType(head(texpr), mlex, env),
      cons(head(tail(texpr)), xaeMtpList(tail(tail(texpr)), xaeMtpBind(head(tail(texpr)), sc), mlex, env))
    );
  } else {
    return xaeMtpRwType(texpr, mlex, env);
  }
}

/**
 * Rewrites the items after a hole head `(,ty X ...)`: a keyword-headed `(:k T)` / `(:k :opt T)` record field item as
 * `xae-mtp-rw-rec-items` rewrites one (`,ty` may be `record`), any other item through `xae-mtp-rw-rtype` under template
 * scope `sc`. Mirrors the compiler's `xa-mtp-hole-items`.
 */
export function xaeMtpRwHoleItems(items: unknown, mlex: unknown, env: unknown, sc: unknown, acc: unknown): unknown {
  if ((!pairp(items))) {
    return reverse(acc);
  } else {
    const a = head(items);
    return xaeMtpRwHoleItems(tail(items), mlex, env, sc, cons(
      (
        (pairp(a) &&
          al_truthy(xaeCaseProperP(a)) &&
          symbolp(head(a)) &&
          (!(head(a) === null)) &&
          al_truthy(xaeT15KwSymP(al_str(head(a)))))
          ? head(xaeMtpRwRecItems([a], mlex, env, sc, null))
          : xaeMtpRwRtype(a, mlex, env, sc)
      ),
      acc
    ));
  }
}

/**
 * Rewrites the items of a template record type: a `(:k T)` / `(:k :opt T)` field's type through `xae-mtp-rw-rtype`
 * under template scope `sc`, every other part (a key, the `:opt` marker, a hole item, `&open` and its row) as a plain
 * template type. Mirrors the compiler's `xa-mtp-rec-items`.
 */
export function xaeMtpRwRecItems(items: unknown, mlex: unknown, env: unknown, sc: unknown, acc: unknown): unknown {
  if ((!pairp(items))) {
    return reverse(acc);
  } else {
    const a = head(items);
    const n = (
      (pairp(a) && (!al_truthy(xaeMtpHoleP(a))) && al_truthy(xaeCaseProperP(a)))
        ? xaeProperListLenLoop(a, 0n)
        : 0n
    );
    return xaeMtpRwRecItems(tail(items), mlex, env, sc, cons(
      ((n === 2n) ? [xaeMtpRwType(head(a), mlex, env), xaeMtpRwRtype(head(tail(a)), mlex, env, sc)] : ((n === 3n) ? [
        xaeMtpRwType(head(a), mlex, env),
        xaeMtpRwType(head(tail(a)), mlex, env),
        xaeMtpRwRtype(nth(2n, a), mlex, env, sc)
      ] : xaeMtpRwType(a, mlex, env))),
      acc
    ));
  }
}

/** `xae-mtp-rw-rtype` over the elements of a template type wrapper under the same template scope. */
export function xaeMtpRwWrapTypes(ts: unknown, mlex: unknown, env: unknown, sc: unknown, acc: unknown): unknown {
  if ((!pairp(ts))) {
    return reverse(acc);
  } else {
    return xaeMtpRwWrapTypes(tail(ts), mlex, env, sc, cons(xaeMtpRwRtype(head(ts), mlex, env, sc), acc));
  }
}

/**
 * True when no tail of a template element list is an unquote hole, the dotted `(values . ,rest)` shape the template
 * rewriter reads as one hole.
 */
export function xaeT12MtpNoHoleTailP(xs: unknown): boolean {
  if ((!pairp(xs))) {
    return true;
  } else if (al_truthy(xaeMtpHoleP(xs))) {
    return null;
  } else {
    return xaeT12MtpNoHoleTailP(tail(xs));
  }
}

/**
 * Runs the Wave-T12 static audits over a whole expanded program, after type declarations are prescanned and
 * every annotation has already been validated: the alias capture checks in the compiler's order (every free-variable
 * check, then the alias-mention checks), the exported-alias, hygiene and declaration-scope audits, then the walk. The
 * singleton-symbol and length-variable flow checks (`xae-t12s-program`, tools/eval/xa_eval_t12s.aln) run last.
 */
export function xaeT12StaticProgram(forms: unknown, smap: unknown, privmap: unknown): unknown {
  const vmap = xaeT12CollectVars(forms, smap);
  const tfs = xaeT12TypeForms(forms, null);
  const rset = xaeT12RecAliasSet(forms);
  const cset = xaeT12CtrAliasSet(tfs, vmap, new Map());
  const rtab = mapMerge(mapMerge(xaeT12CollectRefAliases(forms, smap, new Map()), rset), cset);
  const bans = [rtab, xaeT12CtrRecSet(tfs, vmap, rset), mapMerge(cset, rset)];
  xaeT12ChkAliases(forms, vmap, bans, 0n);
  xaeT12ChkAliases(forms, vmap, bans, 1n);
  if ((al_len(privmap) === 0n)) {
    true;
  } else {
    xaeT12ChkExported(forms, smap, privmap);
  }
  xaeT12HyProgram(forms, vmap, new Map());
  xaeT12ScWalk(xaeT12ScPushDecls(forms, cons(new Map(), new Map()), null), vmap);
  xaeT12WalkList(forms, new Map(), xaeT12CollectNoms(forms, new Map(), smap), smap, xaeT12CollectFsigs(forms, new Map()));
  return xaeT12sProgram(forms, smap);
}

