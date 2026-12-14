// [Alien pure view (ts) | 77 fns, 0 structs | 0 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}

/**
 * Recognizes the five packed length-indexed vector constructors, whose element type is fixed by the kind
 * itself so `(f64-vec N)` takes only the compile-time length.
 */
export function xaVecnPackedKindP(s: unknown): unknown {
  return (
    al_equal(s, "f64-vec") ||
    (
      al_equal(s, "i64-vec") ||
      (al_equal(s, "f32-vec") || (al_equal(s, "i32-vec") || al_equal(s, "u8-vec")))
    )
  );
}

/**
 * Upper bound on a compile-time vector length index; it keeps `(vec T N)` lengths inside the fixnum range
 * every static length computation (index bounds, descriptor strings) assumes.
 */
export function xaVecnMaxLen(): unknown {
  return 1048576n;
}

/** Tests whether `n` is a usable compile-time vector length literal (a non-negative fixnum within the budget). */
export function xaVecnLenOkP(n: unknown): unknown {
  return (
    numberp(n) &&
    (al_bool((f64p(n) === null)) && (al_bool((n >= 0n)) && al_bool((n <= xaVecnMaxLen()))))
  );
}

/** Element type term of a packed length-indexed vector kind (`f64`-valued vs `i64`-valued lanes). */
export function xaVecnPackedElem(kind: unknown): unknown {
  if ((al_equal(kind, "f64-vec") || al_equal(kind, "f32-vec"))) {
    return "f64";
  } else {
    return "i64";
  }
}

/**
 * Runtime descriptor prefix of a length-indexed vector kind, the locked `xa-norm-type` contract shared with
 * the AIR lowering and evaluator guards (`(f64-vec 16)` -> `"f64vn:16"`).
 */
export function xaVecnDescPfx(kind: unknown): unknown {
  if (al_equal(kind, "vec")) {
    return "vecn:";
  } else if (al_equal(kind, "f64-vec")) {
    return "f64vn:";
  } else if (al_equal(kind, "i64-vec")) {
    return "i64vn:";
  } else if (al_equal(kind, "f32-vec")) {
    return "f32vn:";
  } else if (al_equal(kind, "i32-vec")) {
    return "i32vn:";
  } else {
    return "u8vn:";
  }
}

/**
 * Builds the runtime descriptor string of a length-indexed vector type. A literal length prints as its
 * decimal count and a Wave-T12 symbolic length as the `"#name"` suffix `xa-vecn-sym-suffix` produced.
 */
export function xaVecnDesc(kind: unknown, n: unknown): unknown {
  return (xaVecnDescPfx(kind) + al_str(n));
}

/** Recovers the vector kind of a length-indexed runtime descriptor string, or `nil` for any other type code. */
export function xaTypVecnKind(tp: unknown): unknown {
  if (((stringp(tp) === null) || (al_len(tp) < 6n))) {
    return null;
  } else if (al_equal(al_sub(tp, 0n, 5n), "vecn:")) {
    return "vec";
  } else if (al_equal(al_sub(tp, 0n, 6n), "f64vn:")) {
    return "f64-vec";
  } else if (al_equal(al_sub(tp, 0n, 6n), "i64vn:")) {
    return "i64-vec";
  } else if (al_equal(al_sub(tp, 0n, 6n), "f32vn:")) {
    return "f32-vec";
  } else if (al_equal(al_sub(tp, 0n, 6n), "i32vn:")) {
    return "i32-vec";
  } else if (al_equal(al_sub(tp, 0n, 5n), "u8vn:")) {
    return "u8-vec";
  } else {
    return null;
  }
}

/** Tests whether a runtime descriptor string is length-indexed. */
export function xaTypIsVecnP(tp: unknown): unknown {
  return al_bool((!(xaTypVecnKind(tp) === null)));
}

/** Length suffix of a length-indexed runtime descriptor string (the text after the kind prefix), or `nil`. */
export function xaVecnDescSuffix(tp: unknown): unknown {
  const k = xaTypVecnKind(tp);
  if ((k === null)) {
    return null;
  } else {
    return al_sub(tp, al_len(xaVecnDescPfx(k)), al_len(tp));
  }
}

/**
 * Parses the LITERAL declared length out of a length-indexed runtime descriptor string. A Wave-T12
 * symbolic length has no statically known count, so it reads as `nil` rather than a bogus zero.
 */
export function xaTypVecnLen(tp: unknown): unknown {
  const suf = xaVecnDescSuffix(tp);
  if ((suf === null)) {
    return null;
  } else if (al_truthy(xaVecnSymSuffixP(suf))) {
    return null;
  } else {
    return xaParseUintStr(suf, 0n, 0n);
  }
}

/**
 * Byte code of the marker that opens a symbolic length suffix, chosen because `#` can never begin the
 * decimal count a Wave-T9B literal descriptor carries.
 */
export function xaVecnSymMark(): unknown {
  return 35n;
}

/** Encodes a declared length parameter name as the descriptor suffix `"#name"`. */
export function xaVecnSymSuffix(nm: unknown): unknown {
  return ("#" + nm);
}

/** Tests whether a descriptor length suffix names a generic parameter rather than a literal count. */
export function xaVecnSymSuffixP(suf: unknown): unknown {
  return (stringp(suf) && (al_bool((al_len(suf) > 1n)) && al_equal(al_at(suf, 0n), xaVecnSymMark())));
}

/**
 * Name of the symbolic length carried by a runtime descriptor string, or `nil` when its length is literal
 * or the string is not a length-indexed descriptor at all.
 */
export function xaVecnDescSymName(tp: unknown): unknown {
  const suf = xaVecnDescSuffix(tp);
  if ((al_truthy(xaVecnSymSuffixP(suf)) && (!al_truthy(xaVlinDescSuffixP(suf))))) {
    return al_sub(suf, 1n, al_len(suf));
  } else {
    return null;
  }
}

/**
 * Lowercased name of a symbolic length type argument, or `nil` when the argument cannot name one: an
 * effect token, a reserved built-in type name and a numeric type name all stay out of the length slot.
 */
export function xaVecnLenSymName(x: unknown): unknown {
  if ((symbolp(x) === null)) {
    return null;
  } else {
    const s = stringDowncase(al_str(x));
    if (al_equal(al_len(s), 0n)) {
      return null;
    } else if (al_equal(al_at(s, 0n), 33n)) {
      return null;
    } else if (al_truthy(xaBuiltinTypeNameP(s))) {
      return null;
    } else if (al_truthy(xaNumericTypeNameP(s))) {
      return null;
    } else {
      return s;
    }
  }
}

/** Tests whether a parsed length argument is a symbolic parameter rather than an integer literal. */
export function xaVecnLenSymP(x: unknown): unknown {
  return al_bool((!(xaVecnLenSymName(x) === null)));
}

/**
 * Tests whether a type argument may sit in a vector length slot at all, the shape test `xa-vecn-parse`
 * applies before any declaration lookup: an integer literal, or a plausible parameter name.
 */
export function xaVecnLenArgP(x: unknown): unknown {
  return (pairp(x) ? true : al_or(xaVecnIntLitP(x), () => xaVecnLenSymP(x)));
}

/**
 * Reports whether a symbolic length name is declared, by the enclosing header's own type parameters or
 * (where the caller admits them) by any generic declaration in scope.
 */
export function xaVecnLenDeclaredP(nm: unknown, stbl: unknown, isstypes: unknown, tpset: unknown, allow_alltp: unknown): unknown {
  return (
    (al_bool((!(tpset === null))) && al_bool((!(xaSbHasP(nm, tpset) === null)))) ||
    (
      al_bool((!(allow_alltp === null))) &&
      al_bool((!(xaAllTparamsHasP(nm, stbl, isstypes) === null)))
    )
  );
}

/**
 * Acceptance test for a length argument in the syntactic type-expression validator: a literal inside the
 * budget, or a symbolic name the enclosing signature declared.
 */
export function xaVecnLenArgOkP(raw: unknown, stbl: unknown, isstypes: unknown, tpset: unknown, allow_alltp: unknown): unknown {
  const nm = xaVecnLenSymName(raw);
  if (pairp(raw)) {
    return al_bool((!(xaVlinNormLen(raw, [sym("vec"), raw], stbl, isstypes, tpset, allow_alltp) === null)));
  } else if ((nm === null)) {
    return xaVecnLenOkP(raw);
  } else {
    return xaVecnLenDeclaredP(nm, stbl, isstypes, tpset, allow_alltp);
  }
}

/**
 * Validated length of a parsed length-indexed vector type: a literal stays its own count and a declared
 * parameter becomes its `"#name"` suffix. An undeclared name is the Wave-T12 compile-time rejection, named
 * so the fix (adding it to the generic header) is obvious.
 */
export function xaVecnNormLen(pr: unknown, typ: unknown, stbl: unknown, isstypes: unknown, tpset: unknown, allow_alltp: unknown): unknown {
  const nm = xaVecnLenSymName(nth(2n, pr));
  if (pairp(nth(2n, pr))) {
    return xaVlinNormLen(nth(2n, pr), typ, stbl, isstypes, tpset, allow_alltp);
  } else if ((nm === null)) {
    return xaVecnCheckLen(pr, typ);
  } else if (al_truthy(xaVecnLenDeclaredP(nm, stbl, isstypes, tpset, allow_alltp))) {
    return xaVecnSymSuffix(nm);
  } else {
    throw new Error(("Type error: undeclared length parameter " + (al_str(nth(2n, pr)) + (" in " + (formatSexp(typ) + "; declare it in the generic header, as (def (f N) ((v (f64-vec N))) ...)")))));
  }
}

/**
 * Tests whether a type argument is an integer literal, the only shape that turns `(vec T x)` into a
 * length-indexed vector instead of the historical wrong-arity diagnostic.
 */
export function xaVecnIntLitP(n: unknown): unknown {
  return (numberp(n) && al_bool((f64p(n) === null)));
}

/**
 * Recognizes a length-indexed vector type expression (`(vec T N)`, `(!vec T N)`, `(f64-vec N)`, `(!u8-vec N)`),
 * returning `(kind elem-raw raw-N)` with the length argument still unvalidated, else `nil`. `raw-N` is an
 * integer literal or, since Wave-T12, a symbolic length parameter name.
 */
export function xaVecnParse(typ: unknown): unknown {
  if (((pairp(typ) === null) || (symbolp(head(typ)) === null) || (xaAsmProperListP(typ) === null))) {
    return null;
  } else {
    const raw = stringDowncase(al_str(head(typ)));
    const kind = (
      ((al_len(raw) > 1n) && (al_equal(al_at(raw, 0n), 33n) || al_truthy(xaBorHeadP(raw))))
        ? al_sub(raw, 1n, al_len(raw))
        : raw
    );
    const args = tail(typ);
    const argc = xaListLen(args);
    if ((al_equal(kind, "vec") && al_equal(argc, 2n) && al_truthy(xaVecnLenArgP(nth(1n, args))))) {
      return [kind, nth(0n, args), nth(1n, args)];
    } else if ((al_truthy(xaVecnPackedKindP(kind)) &&
      al_equal(argc, 1n) &&
      al_truthy(xaVecnLenArgP(nth(0n, args))))) {
      return [kind, null, nth(0n, args)];
    } else {
      return null;
    }
  }
}

/**
 * Validates the length argument of a parsed length-indexed vector type, raising a compile-time error for a
 * negative or over-budget `N`.
 */
export function xaVecnCheckLen(pr: unknown, typ: unknown): unknown {
  const n = nth(2n, pr);
  if (al_truthy(xaVecnLenOkP(n))) {
    return n;
  } else {
    throw new Error(("Type error: " + (nth(0n, pr) + (" length must be a non-negative integer literal <= 1048576, got " + al_str(nth(2n, pr))))));
  }
}

/**
 * Pushes the type arguments of one type expression onto the role-scan worklist, tagging the length slot of
 * a length-indexed vector so one walk separates length names from value-type names. A `(fn ...)` type's
 * first argument is a LIST OF TYPES rather than a constructor application, so its elements are pushed one
 * by one; any other headless list is pushed element-wise for the same reason.
 */
export function xaVecnRolesPush(typ: unknown, rem: unknown): unknown {
  const pr = xaVecnParse(typ);
  if ((!(pr === null))) {
    const l = nth(2n, pr);
    const rem1 = (pairp(l) ? xaVlinRoleItems(nth(1n, xaVlinParseData(l, null)), rem) : cons(cons(l, true), rem));
    if ((nth(1n, pr) === null)) {
      return rem1;
    } else {
      return cons(cons(nth(1n, pr), null), rem1);
    }
  } else if (((pairp(typ) ? xaAsmProperListP(typ) : null) === null)) {
    return rem;
  } else if (al_truthy(xaRecTypeP(typ))) {
    return xaRecRolesPush(tail(typ), rem);
  } else if ((symbolp(head(typ)) && al_equal(stringDowncase(al_str(head(typ))), "fn") && pairp(tail(typ)))) {
    return xaVecnRolesPushArgs(xaNthSafe(1n, typ), xaVecnRolesPushArgs(tail(tail(typ)), rem));
  } else if (symbolp(head(typ))) {
    return xaVecnRolesPushArgs(tail(typ), rem);
  } else {
    return xaVecnRolesPushArgs(typ, rem);
  }
}

/** Pushes a list of type arguments onto the role-scan worklist, all in value-type position. */
export function xaVecnRolesPushArgs(xs: unknown, rem: unknown): unknown {
  if ((pairp(xs) === null)) {
    return rem;
  } else {
    return xaVecnRolesPushArgs(tail(xs), cons(cons(head(xs), null), rem));
  }
}

/**
 * Explicit-stack walk over a signature's type expressions collecting, into two sets, the declared parameter
 * names used as vector lengths and those used as ordinary value types. Returns `(lens . vals)`.
 */
export function xaVecnRolesLoop(stk: unknown, tpset: unknown, lens: unknown, vals: unknown): unknown {
  if ((stk === null)) {
    return cons(lens, vals);
  } else {
    const it = head(stk);
    const typ = head(it);
    const islen = tail(it);
    const rem = tail(stk);
    if ((al_eq(islen, sym("row")) && symbolp(typ))) {
      const s = stringDowncase(al_str(typ));
      return xaVecnRolesLoop(rem, tpset, (al_truthy(xaSbHasP(s, tpset)) ? xaAvlPut((" row:" + s), true, lens) : lens), vals);
    } else if ((al_truthy(islen) && symbolp(typ))) {
      const nm = xaVecnLenSymName(typ);
      if (((!(nm === null)) && (!(xaSbHasP(nm, tpset) === null)))) {
        return xaVecnRolesLoop(rem, tpset, xaAvlPut(nm, true, lens), vals);
      } else {
        return xaVecnRolesLoop(rem, tpset, lens, vals);
      }
    } else if (symbolp(typ)) {
      const s = stringDowncase(al_str(typ));
      if ((!(xaSbHasP(s, tpset) === null))) {
        return xaVecnRolesLoop(rem, tpset, lens, xaAvlPut(s, true, vals));
      } else {
        return xaVecnRolesLoop(rem, tpset, lens, vals);
      }
    } else if ((pairp(typ) && al_truthy(xaAsmProperListP(typ)))) {
      return xaVecnRolesLoop(xaVecnRolesPush(typ, rem), tpset, lens, vals);
    } else {
      return xaVecnRolesLoop(rem, tpset, lens, vals);
    }
  }
}

/** Names the first parameter that plays both roles in one signature, or `nil` when none does. */
export function xaVecnRolesClash(names: unknown, vals: unknown): unknown {
  if ((names === null)) {
    return null;
  } else if ((!(xaSbHasP(head(names), vals) === null))) {
    return head(names);
  } else {
    return xaVecnRolesClash(tail(names), vals);
  }
}

/** Collects the declared type annotations of a `def` parameter list, skipping untyped parameters. */
export function xaVecnSigParamTypes(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else if ((pairp(head(ps)) && al_truthy(xaAsmProperListP(head(ps))) && (xaListLen(head(ps)) >= 2n))) {
    return xaVecnSigParamTypes(tail(ps), cons(cons(nth(1n, head(ps)), null), acc));
  } else {
    return xaVecnSigParamTypes(tail(ps), acc);
  }
}

/** Collects the `-> RetType` annotations written in a `def` body so the return type joins the role scan. */
export function xaVecnSigRetTypes(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if ((symbolp(head(xs)) && al_equal(al_str(head(xs)), "->") && pairp(tail(xs)))) {
    return xaVecnSigRetTypes(tail(tail(xs)), cons(cons(nth(1n, xs), null), acc));
  } else {
    return xaVecnSigRetTypes(tail(xs), acc);
  }
}

/**
 * Rejects a generic signature that uses one declared parameter as BOTH a value type variable and a vector
 * length variable: no instantiation could satisfy both roles, so the header is a mistake rather than a
 * polymorphic signature. `hi` is the `xa-parse-fn-hdr` record and `args` the whole `def` tail.
 */
export function xaVecnChkSigRoles(hi: unknown, args: unknown): unknown {
  const tps = nth(2n, hi);
  if ((tps === null)) {
    return true;
  } else {
    const tpset = xaStrListToAvl(tps, null);
    const stk = xaVecnSigRetTypes(tail(tail(args)), xaVecnSigParamTypes(nth(1n, args), null));
    const rr = xaVecnRolesLoop(stk, tpset, null, null);
    const bad = xaVecnRolesClash(xaAvlKeysStk([head(rr)], null), tail(rr));
    const _rw = xaRecChkRowRoles(xaAvlKeysStk([head(rr)], null), head(rr), tail(rr), nth(0n, hi));
    if ((bad === null)) {
      return true;
    } else {
      throw new Error(("Type error in " + (nth(0n, hi) + (": parameter " + (bad + " is used both as a vector length and as a value type; use two separate parameters")))));
    }
  }
}

/** Recognizes the generic-unifier term of a length-indexed vector, `("vn" kind elem N)`. */
export function xaGtypVnP(tp: unknown): unknown {
  return (pairp(tp) && al_equal(head(tp), "vn"));
}

/** Constructs the generic-unifier term of a length-indexed vector type. */
export function xaGtypMkVn(kind: unknown, elem: unknown, n: unknown): unknown {
  return ["vn", kind, elem, n];
}

/**
 * Constructs a length-indexed vector term keeping the `'inf` marker of an INFERRED length (a `*-make`
 * call), which constant-index bounds rejection must not treat as a programmer-declared length.
 */
export function xaGtypMkVnK(kind: unknown, elem: unknown, n: unknown, inf: unknown): unknown {
  if ((inf === null)) {
    return ["vn", kind, elem, n];
  } else {
    return ["vn", kind, elem, n, inf];
  }
}

/** Tests whether a length-indexed vector term's length was inferred from a constructor rather than declared. */
export function xaGtypVnInferredP(tp: unknown): unknown {
  return al_bool((!(xaNthSafe(4n, tp) === null)));
}

/**
 * Recognizes the FLEXIBLE length term a call site instantiates a generic length parameter to; it is an
 * ordinary unification variable, so one substitution carries both value-type and length bindings.
 */
export function xaVecnLenVarP(l: unknown): unknown {
  return (pairp(l) && al_equal(head(l), "uv"));
}

/** Recognizes the RIGID length term a generic body checks its own length slots against (a skolemized `N`). */
export function xaVecnLenRigidP(l: unknown): unknown {
  return (pairp(l) && al_equal(head(l), "tp"));
}

/**
 * Follows flexible variables inside any length slot (atomic or compound `"lin"`), collapsing
 * resolved sums to their canonical form or `nil` on budget overflow.
 */
export function xaVecnDerefLen(l: unknown, subst: unknown): unknown {
  return xaVluDerefLen(l, subst);
}

/**
 * Human-readable spelling of a length slot for a diagnostic: counts print as themselves,
 * parameters by name, and compound linear lengths in user-facing grammar form.
 */
export function xaVecnFmtLen(l: unknown, subst: unknown): unknown {
  return xaVluFmtLen(l, subst);
}

/**
 * Resolves a length slot for a reported or stored type: bound variables collapse to their count,
 * rigid parameter, or canonical linear slot; budget overflow or unknown `any` returns `nil` to widen.
 */
export function xaVecnResolveLen(l: unknown, subst: unknown): unknown {
  return xaVecnDerefLen(l, subst);
}

/** Binds a flexible length variable to `val` in the substitution, the one write length unification makes. */
export function xaVecnBindLen(l: unknown, val: unknown, subst: unknown): unknown {
  return xaAvlPut(xaGtypUvKey(nth(1n, l)), val, subst);
}

/**
 * Unifies two length slots: equal canonical slots pass, any compound `"lin"` slot records an equation
 * in the active call length transaction instead of solving greedily, and atomic flexible variables
 * bind as in Wave-T12. Returns `(ok . subst)`.
 */
export function xaVecnUnifyLen(l1: unknown, l2: unknown, subst: unknown): unknown {
  const d1 = xaVecnDerefLen(l1, subst);
  const d2 = xaVecnDerefLen(l2, subst);
  if (((d1 === null) || (d2 === null))) {
    return cons(null, subst);
  } else if (al_equal(d1, d2)) {
    return cons(true, subst);
  } else if ((al_truthy(xaVlinP(l1)) ||
    al_truthy(xaVlinP(l2)) ||
    al_truthy(xaVlinP(d1)) ||
    al_truthy(xaVlinP(d2)) ||
    (al_truthy(subst) &&
      (!((subst.get(" ?vlrec") ?? null) === null)) &&
      (al_truthy(xaVecnLenVarP(d1)) || al_truthy(xaVecnLenVarP(d2)))))) {
    if ((al_truthy(subst) && (!((subst.get(" ?vltx") ?? null) === null)))) {
      return cons(true, xaVluTxAdd(d1, d2, subst));
    } else {
      return cons(null, subst);
    }
  } else if (al_truthy(xaVecnLenVarP(d1))) {
    return cons(true, xaVecnBindLen(d1, d2, subst));
  } else if (al_truthy(xaVecnLenVarP(d2))) {
    return cons(true, xaVecnBindLen(d2, d1, subst));
  } else {
    return cons(null, subst);
  }
}

/**
 * Diagnostic for a rejected length pairing, naming the parameter or compound expression when one
 * side is symbolic/linear and the two concrete counts otherwise.
 */
export function xaVecnLenMismatchMsg(l1: unknown, l2: unknown, subst: unknown): unknown {
  const d1 = xaVecnDerefLen(l1, subst);
  const d2 = xaVecnDerefLen(l2, subst);
  if ((al_truthy(xaVecnLenRigidP(d1)) ||
    al_truthy(xaVecnLenRigidP(d2)) ||
    al_truthy(xaVlinP(d1)) ||
    al_truthy(xaVlinP(d2)))) {
    return ("length mismatch: " + (xaVecnFmtLen(d2, subst) + (" vs " + xaVecnFmtLen(d1, subst))));
  } else {
    return ("vector length mismatch: expected " + (xaVecnFmtLen(d2, subst) + (", got " + xaVecnFmtLen(d1, subst))));
  }
}

/**
 * Extra clause appended to an argument type error when both sides are the same vector kind and only their
 * lengths disagree, naming the two lengths (declared parameters by name) so the cause reads as the length
 * rather than the element type. Empty for every other pairing.
 */
export function xaVecnArgLenNote(da: unknown, dk: unknown, subst: unknown): unknown {
  if ((al_truthy(xaGtypVnP(da)) &&
    al_truthy(xaGtypVnP(dk)) &&
    al_equal(nth(1n, da), nth(1n, dk)) &&
    (head(xaVecnUnifyLen(nth(3n, da), nth(3n, dk), subst)) === null))) {
    return ("; " + xaVecnLenMismatchMsg(nth(3n, da), nth(3n, dk), subst));
  } else {
    return "";
  }
}

/**
 * Unifies a length-indexed vector term against its partner, enforcing the one-way widening of the feature:
 * `(vec T N)` flows into `(vec T)` / `vec` / an N-element tuple (and a packed `(f64-vec N)` into `f64-vec`),
 * an exactly N-element vector literal flows into `(vec T N)`, and every other pairing (reverse widening or a
 * mismatched length) is rejected so a length index is never invented or silently dropped. Wave-T12 routes
 * the length slots through `xa-vecn-unify-len`, so a symbolic `N` unifies instead of comparing literally.
 */
export function xaGtypUnifyVn(t1: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  if ((al_truthy(xaGtypVnP(t1)) && al_truthy(xaGtypVnP(t2)))) {
    if ((al_equal(nth(1n, t1), nth(1n, t2)) === null)) {
      return cons(null, subst);
    } else {
      const lr = xaVecnUnifyLen(nth(3n, t1), nth(3n, t2), subst);
      if ((head(lr) === null)) {
        return cons(null, subst);
      } else if (al_truthy(xaGtypCovArgOkP(nth(2n, t1), nth(2n, t2), tail(lr)))) {
        return xaGtypUnifyLoopN(cons(cons(nth(2n, t1), nth(2n, t2)), rem), tail(lr), n);
      } else {
        return cons(null, tail(lr));
      }
    }
  } else if (al_truthy(xaGtypVnP(t1))) {
    if (al_equal(t2, nth(1n, t1))) {
      if ((xaGtypEffClaimNegP(nth(2n, t1), subst) === null)) {
        return xaGtypUnifyLoopN(rem, subst, n);
      } else {
        return cons(null, subst);
      }
    } else if ((al_equal(nth(1n, t1), "vec") &&
      pairp(t2) &&
      al_equal(head(t2), "g") &&
      al_equal(nth(1n, t2), "vec") &&
      al_equal(xaListLen(nth(2n, t2)), 1n))) {
      if (al_truthy(xaGtypCovArgOkP(nth(2n, t1), head(nth(2n, t2)), subst))) {
        return xaGtypUnifyLoopN(cons(cons(nth(2n, t1), head(nth(2n, t2))), rem), subst, n);
      } else {
        return cons(null, subst);
      }
    } else if ((al_equal(nth(1n, t1), "vec") &&
      pairp(t2) &&
      al_equal(head(t2), "g") &&
      al_equal(nth(1n, t2), "tuple") &&
      al_equal(xaListLen(nth(2n, t2)), xaVecnDerefLen(nth(3n, t1), subst)))) {
      return xaGtypUnifyLoopN(xaTrdynPushMs(nth(2n, t1), nth(2n, t2), rem), subst, n);
    } else {
      return cons(null, subst);
    }
  } else if ((al_equal(nth(1n, t2), "vec") === null)) {
    return cons(null, subst);
  } else if ((pairp(t1) &&
    al_equal(head(t1), "h") &&
    al_equal(nth(1n, t1), "vec") &&
    pairp(xaNthSafe(2n, t1)))) {
    const lr = xaVecnUnifyLen(xaListLen(xaNthSafe(2n, t1)), nth(3n, t2), subst);
    if (al_truthy(head(lr))) {
      return xaGtypUnifyLoopN(xaAirOptKdAddRefAliases(xaNthSafe(2n, t1), nth(2n, t2), rem), tail(lr), n);
    } else {
      return cons(null, subst);
    }
  } else if ((pairp(t1) && al_equal(head(t1), "g") && al_equal(nth(1n, t1), "tuple"))) {
    const lr = xaVecnUnifyLen(xaListLen(nth(2n, t1)), nth(3n, t2), subst);
    if (al_truthy(head(lr))) {
      return xaGtypUnifyLoopN(xaAirOptKdAddRefAliases(nth(2n, t1), nth(2n, t2), rem), tail(lr), n);
    } else {
      return cons(null, subst);
    }
  } else if ((pairp(t1) &&
    al_equal(head(t1), "g") &&
    al_equal(nth(1n, t1), "vec") &&
    al_equal(xaListLen(nth(2n, t1)), 1n) &&
    (!(xaGtypVecLitLen(t1) === null)))) {
    const lr = xaVecnUnifyLen(xaGtypVecLitLen(t1), nth(3n, t2), subst);
    if ((head(lr) === null)) {
      return cons(null, subst);
    } else if (al_truthy(xaGtypCovArgOkP(head(nth(2n, t1)), nth(2n, t2), tail(lr)))) {
      return xaGtypUnifyLoopN(cons(cons(head(nth(2n, t1)), nth(2n, t2)), rem), tail(lr), n);
    } else {
      return cons(null, tail(lr));
    }
  } else {
    return cons(null, subst);
  }
}

/**
 * Statically known element count of an inferred `(vec ...)` literal term (`'empty` marks the zero-element
 * literal), or `nil` when the term carries no literal element list.
 */
export function xaGtypVecLitLen(t0: unknown): unknown {
  const lits = xaNthSafe(3n, t0);
  if (pairp(lits)) {
    return xaListLen(lits);
  } else if (al_eq(lits, sym("empty"))) {
    return 0n;
  } else {
    return null;
  }
}

/**
 * Constant index of an indexing call on a DECLARED length-indexed vector; a length merely inferred from a
 * `*-make` call yields `nil` so such a call keeps the runtime trap its `xa-try` callers expect.
 */
export function xaGtypVecnDeclIdx(t0: unknown, args_orig: unknown): unknown {
  if (al_truthy(xaGtypVnInferredP(t0))) {
    return null;
  } else {
    return nth(1n, args_orig);
  }
}

/**
 * Rejects a compile-time constant index that provably traps on a length-indexed vector, accepting the
 * negative-from-the-end form `-N .. -1` exactly as the runtime does. A Wave-T12 symbolic length proves
 * nothing statically, so an indexing call on one is left to the runtime bounds check.
 */
export function xaGtypChkVecnIdx(hn: unknown, idx: unknown, n: unknown, state: unknown): unknown {
  if ((numberp(n) &&
    (f64p(n) === null) &&
    numberp(idx) &&
    (f64p(idx) === null) &&
    ((idx < (0n - n)) || (idx >= n)))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": index " + (al_str(idx) + (" out of bounds for " + (hn + (" on a length-" + al_str(n) + " vector"))))))));
  } else {
    return true;
  }
}

/**
 * Names the length-indexed vector kind a packed builtin operates on (`"f64-vec-ref"` -> `"f64-vec"`), or
 * `nil` when `hn` is not one of the packed `*-ref` / `*-set` / `*-make` operations at that arity.
 */
export function xaGtypPackedBiKind(hn: unknown, argc: unknown): unknown {
  const n = al_len(hn);
  if ((al_equal(argc, 2n) && (n > 4n) && al_equal(al_sub(hn, (n - 4n), n), "-ref"))) {
    return xaGtypPackedKindOrNil(al_sub(hn, 0n, (n - 4n)));
  } else if ((al_equal(argc, 3n) && (n > 4n) && al_equal(al_sub(hn, (n - 4n), n), "-set"))) {
    return xaGtypPackedKindOrNil(al_sub(hn, 0n, (n - 4n)));
  } else if ((al_equal(argc, 2n) && (n > 5n) && al_equal(al_sub(hn, (n - 5n), n), "-make"))) {
    return xaGtypPackedKindOrNil(al_sub(hn, 0n, (n - 5n)));
  } else {
    return null;
  }
}

/** Returns `k` when it names a packed flat vector kind, else `nil`. */
export function xaGtypPackedKindOrNil(k: unknown): unknown {
  if (al_truthy(xaVecnPackedKindP(k))) {
    return k;
  } else {
    return null;
  }
}

/**
 * Names the packed vector kind CONSTRUCTED by a 1-argument `*-from-list` builtin, which is the only way
 * `f64-vec` values are built, so `(f64-vec N)` stays an inhabitable type rather than a dead annotation.
 */
export function xaGtypPackedFromlistKind(hn: unknown, argc: unknown): unknown {
  const n = al_len(hn);
  if ((al_equal(argc, 1n) && (n > 10n) && al_equal(al_sub(hn, (n - 10n), n), "-from-list"))) {
    return xaGtypPackedKindOrNil(al_sub(hn, 0n, (n - 10n)));
  } else {
    return null;
  }
}

/**
 * Names the packed vector kind of a LENGTH-PRESERVING elementwise builtin (`f64-vec-add`, `f64-vec-mul`,
 * `f64-vec-scale`, `f32-vec-add`, `f32-vec-scale`, `i32-vec-add`), whose result has exactly the length of
 * its first argument; `*-set` keeps its length through `xa-gtyp-eval-packed-vecn`'s 3-argument path.
 */
export function xaGtypPackedKeeplenKind(hn: unknown, argc: unknown): unknown {
  if ((!(al_equal(argc, 2n)))) {
    return null;
  } else if (al_truthy(xaStrIn(hn, "f64-vec-add", "f64-vec-mul", "f64-vec-scale"))) {
    return "f64-vec";
  } else if (al_truthy(xaStrIn(hn, "f32-vec-add", "f32-vec-scale"))) {
    return "f32-vec";
  } else if (al_equal(hn, "i32-vec-add")) {
    return "i32-vec";
  } else {
    return null;
  }
}

/**
 * Reports whether `hn` at arity `argc` is a packed vector operation whose length-indexed behavior
 * `xa-gtyp-eval-packed-vecn` refines (`*-ref` / `*-set` / `*-make`, `*-from-list`, length-preserving ops).
 */
export function xaGtypPackedBiP(hn: unknown, argc: unknown): unknown {
  return (
    al_bool((!(xaGtypPackedBiKind(hn, argc) === null))) ||
    (
      al_bool((!(xaGtypPackedFromlistKind(hn, argc) === null))) ||
      al_bool((!(xaGtypPackedKeeplenKind(hn, argc) === null)))
    )
  );
}

/**
 * Refines a packed vector builtin on a length-indexed receiver: `*-make` and `*-from-list` with a literal
 * length infer `(f64-vec N)`, an elementwise op keeps its first argument's length, `*-ref` / `*-set` reject
 * a provably out-of-range constant index, and `*-set` keeps the length in its result. Returns `nil` when no
 * length index is involved so the generic path applies.
 */
export function xaGtypEvalPackedVecn(hn: unknown, argc: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  const vk = xaGtypPackedBiKind(hn, argc);
  if ((vk === null)) {
    return xaGtypEvalPackedVecnExt(hn, argc, args_orig, arg_vals, env, state, dyn);
  } else if (al_equal(argc, 2n)) {
    if (al_equal(al_sub(hn, (al_len(hn) - 5n), al_len(hn)), "-make")) {
      const dyn1 = xaGtypChkBiArgs(hn, argc, arg_vals, 0n, state, dyn);
      const nlen = xaVluLenExpr(head(args_orig), env, state, head(dyn1));
      if (((!(nlen === null)) && al_truthy(xaVlinNonnegP(nlen, xaVluFacts(head(dyn1)))))) {
        return cons(xaGtypMkVnK(vk, xaVecnPackedElem(vk), nlen, sym("inf")), dyn1);
      } else {
        return cons(vk, dyn1);
      }
    } else {
      const t0 = xaGtypDeref(head(arg_vals), head(dyn));
      if ((xaGtypVnP(t0) === null)) {
        return null;
      } else {
        const dyn1 = xaGtypChkBiArgs(hn, argc, arg_vals, 0n, state, dyn);
        const _b = xaGtypChkVecnIdx(hn, xaGtypVecnDeclIdx(t0, args_orig), nth(3n, t0), state);
        return cons(xaVecnPackedElem(vk), dyn1);
      }
    }
  } else {
    const t0 = xaGtypDeref(head(arg_vals), head(dyn));
    if ((xaGtypVnP(t0) === null)) {
      return null;
    } else {
      const dyn1 = xaGtypChkBiArgs(hn, argc, arg_vals, 0n, state, dyn);
      const _b = xaGtypChkVecnIdx(hn, xaGtypVecnDeclIdx(t0, args_orig), nth(3n, t0), state);
      return cons(t0, dyn1);
    }
  }
}

/**
 * Types `(vec-make n init)` like a vector literal of its fill: `(vec T)` for a fill of type `T`, or `(vec T L)`
 * (length marked inferred, like the packed `*-make` builtins) when `n` is a length expression whose
 * non-negativity is entailed. A `nil` fill or a zero length leaves the element type unknown.
 */
export function xaGtypEvalVecMake(args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  const dyn1 = xaGtypChkBiArgs("vec-make", 2n, arg_vals, 0n, state, dyn);
  const er = xaGtypEvalVecElems(tail(arg_vals), dyn1, al_vec_ref(state, 10n));
  const vt = head(er);
  const et0 = ((pairp(vt) && al_equal(head(vt), "g")) ? head(nth(2n, vt)) : null);
  const nlen = xaVluLenExpr(head(args_orig), env, state, head(tail(er)));
  const et = ((al_equal(et0, "nil") || al_equal(nlen, 0n)) ? null : et0);
  if (((!(nlen === null)) && al_truthy(xaVlinNonnegP(nlen, xaVluFacts(head(tail(er))))))) {
    return cons(xaGtypMkVnK("vec", et, nlen, sym("inf")), tail(er));
  } else {
    return cons(["g", "vec", [et]], tail(er));
  }
}

/**
 * Length-index refinement of the packed builtins outside the `*-ref` / `*-set` / `*-make` trio: a
 * `*-from-list` of a literal list of length `N` infers `(kind N)`, and an elementwise op inherits the
 * length index of its first argument. Lengths inferred here stay marked `'inf`, so they type-check as
 * `(f64-vec N)` without ever turning a runtime bounds trap into a compile-time rejection.
 */
export function xaGtypEvalPackedVecnExt(hn: unknown, argc: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  const fk = xaGtypPackedFromlistKind(hn, argc);
  if ((!(fk === null))) {
    const nlit = xaGtypLitListLen(head(args_orig), env, state);
    const dyn1 = xaGtypChkBiArgs(hn, argc, arg_vals, 0n, state, dyn);
    if (((!(nlit === null)) && al_truthy(xaVecnLenOkP(nlit)))) {
      return cons(xaGtypMkVnK(fk, xaVecnPackedElem(fk), nlit, sym("inf")), dyn1);
    } else {
      return cons(fk, dyn1);
    }
  } else {
    const kk = xaGtypPackedKeeplenKind(hn, argc);
    const t0 = xaGtypDeref(head(arg_vals), head(dyn));
    if (((kk === null) || (xaGtypVnP(t0) === null) || (al_equal(nth(1n, t0), kk) === null))) {
      return null;
    } else {
      const dyn1 = xaGtypChkBiArgs(hn, argc, arg_vals, 0n, state, dyn);
      return cons(xaGtypMkVnK(kk, xaVecnPackedElem(kk), nth(3n, t0), sym("inf")), dyn1);
    }
  }
}

/**
 * Refreshes a length slot at a call site exactly as the element type is refreshed: a rigid parameter maps
 * through the skolem map, a variable through the call's variable map (allocating a fresh variable when new),
 * and a compound `"lin"` refreshes every term inside it. Returns `(len uvmap gid)`.
 */
export function xaVecnFreshLen(l: unknown, tmap: unknown, uvmap: unknown, gid: unknown): unknown {
  if (al_truthy(xaVlinP(l))) {
    return xaVluFreshLen(l, tmap, uvmap, gid);
  } else if ((al_truthy(xaVecnLenRigidP(l)) && (!(tmap === null)))) {
    const th = xaGtypLrGet(nth(1n, l), tmap);
    return [((th === null) ? l : tail(th)), uvmap, gid];
  } else if (al_truthy(xaVecnLenVarP(l))) {
    const uk = al_str(nth(1n, l));
    const uh = xaAvlGet(uk, uvmap);
    if ((!(uh === null))) {
      return [tail(uh), uvmap, gid];
    } else {
      const nv = ["uv", gid];
      return [nv, xaAvlPut(uk, nv, uvmap), (gid + 1n)];
    }
  } else {
    return [l, uvmap, gid];
  }
}

/**
 * Length term of a RAW surface type for the generic checker: a literal stays its count and a declared
 * parameter becomes the term its enclosing signature bound it to, rigid while checking a generic body and
 * a fresh variable at each call site, so one substitution carries value-type and length bindings alike.
 */
export function xaVecnRawLen(pr: unknown, rawt: unknown, tmap: unknown, st0: unknown): unknown {
  const nm = xaVecnLenSymName(nth(2n, pr));
  if (pairp(nth(2n, pr))) {
    return xaVlinRawLen(nth(2n, pr), rawt, tmap, st0);
  } else if ((nm === null)) {
    return xaVecnCheckLen(pr, rawt);
  } else {
    return xaVlinRawName(nm, rawt, tmap, st0);
  }
}

/**
 * Runtime guard for a length-indexed vector value: its kind predicate, plus an exact-length check only
 * when the length is a literal count. A symbolic length has no count until the call, so it is covered by
 * the shared-length entry guard of Section 6 instead.
 */
export function xaVecnGuardAndLen(kindg: unknown, lenexpr: unknown, n: unknown): unknown {
  if ((n === null)) {
    return kindg;
  } else {
    return [sym("and"), kindg, [sym("__xa_b_fx="), lenexpr, n]];
  }
}

/**
 * Symbolic length name of a normalized parameter type, or `nil` when the parameter is not a vector whose
 * length is a generic parameter. This is the key the shared-length entry guard groups on. A nullable
 * `(? (f64-vec N))` normalizes to an `"opt:"`-prefixed descriptor and shares the same length, so the
 * prefix is looked through rather than hiding the parameter from the guard.
 */
export function xaVecnPtypeSym(pt: unknown): unknown {
  if ((stringp(pt) === null)) {
    return null;
  } else if (((al_len(pt) > 4n) && al_equal(al_sub(pt, 0n, 4n), "opt:"))) {
    return xaVecnDescSymName(al_sub(pt, 4n, al_len(pt)));
  } else {
    return xaVecnDescSymName(pt);
  }
}

/**
 * Source-level entry guard asserting that two values sharing one symbolic length are equally long. It is
 * emitted with the other parameter guards, so it holds across `-O1`, `-O2`, GC64K, `--no-typecheck` and
 * every backend.
 */
export function xaVecnLenEqGuard(psym: unknown, anchor: unknown): unknown {
  return [sym("__xa_b_fx="), [sym("__xa_b_len"), psym], [sym("__xa_b_len"), anchor]];
}

/**
 * True when a normalized parameter or return type is the nullable `(? ...)` form, whose value may be `nil`
 * at run time and therefore has no length to compare.
 */
export function xaVecnPtypeOptP(pt: unknown): unknown {
  return (stringp(pt) && (al_bool((al_len(pt) > 4n)) && al_equal(al_sub(pt, 0n, 4n), "opt:")));
}

/** True when `popt` or any peer of the group is nullable, the case that needs the pairwise form. */
export function xaVecnPeersAnyOptP(popt: unknown, peers: unknown): unknown {
  if ((!(popt === null))) {
    return true;
  } else if ((peers === null)) {
    return null;
  } else if ((!(tail(head(peers)) === null))) {
    return true;
  } else {
    return xaVecnPeersAnyOptP(null, tail(peers));
  }
}

/**
 * One pairwise length check between two values sharing a symbolic length, skipped at run time for
 * whichever side is a nullable `(? ...)` holding `nil`, so `(f v nil)` passes while two present vectors of
 * different lengths still trap.
 */
export function xaVecnLenPairGuard(psym: unknown, popt: unknown, qsym: unknown, qopt: unknown): unknown {
  const eqg = xaVecnLenEqGuard(psym, qsym);
  if (((popt === null) && (qopt === null))) {
    return eqg;
  } else if ((qopt === null)) {
    return [sym("or"), [sym("__xa_b_null"), psym], eqg];
  } else if ((popt === null)) {
    return [sym("or"), [sym("__xa_b_null"), qsym], eqg];
  } else {
    return [sym("or"), [sym("__xa_b_null"), psym], [sym("__xa_b_null"), qsym], eqg];
  }
}

/** Folds a guard list into one expression, keeping a single-element list as the bare guard. */
export function xaVecnConjList(gs: unknown): unknown {
  if ((gs === null)) {
    return null;
  } else if ((tail(gs) === null)) {
    return head(gs);
  } else {
    return cons(sym("and"), gs);
  }
}

/**
 * Conjunction of the pairwise checks of `psym` against every peer, which is exactly "all present values of
 * the group have the same length" once every parameter of the group carries its own conjunction.
 */
export function xaVecnLenConj(psym: unknown, popt: unknown, peers: unknown, acc: unknown): unknown {
  if ((peers === null)) {
    return xaVecnConjList(reverse(acc));
  } else {
    return xaVecnLenConj(psym, popt, tail(peers), cons(xaVecnLenPairGuard(psym, popt, head(head(peers)), tail(head(peers))), acc));
  }
}

/**
 * Length guard of one value against the parameters sharing its symbolic length: the plain equality against
 * the leftmost peer when no nullable parameter takes part (the shape every non-nullable signature already
 * emitted), and the nil-tolerant pairwise conjunction otherwise.
 */
export function xaVecnLenGuardOf(psym: unknown, pt: unknown, peers: unknown): unknown {
  return xaVecnLenGuardOpt(psym, xaVecnPtypeOptP(pt), peers);
}

/**
 * `xa-vecn-len-guard-of` for a value (a parameter symbol or a pure record field read) whose nullability `popt`
 * the caller already knows.
 */
export function xaVecnLenGuardOpt(psym: unknown, popt: unknown, peers: unknown): unknown {
  if ((peers === null)) {
    return null;
  } else if (al_truthy(xaVecnPeersAnyOptP(popt, peers))) {
    return xaVecnLenConj(psym, popt, peers, null);
  } else {
    return xaVecnLenEqGuard(psym, head(head(peers)));
  }
}

/**
 * Symbolic-length occurrences `(expr name nullable)` of one parameter or result: the value itself when its type
 * has a symbolic length, then every record field (Wave-T15) with one, read through `__xa_b_map-get`.
 */
export function xaVecnOccsOf(psym: unknown, pt: unknown): unknown {
  const nm = xaVecnPtypeSym(pt);
  const rs = xaRecLenOccs(psym, pt);
  const lin = xaVlinPtypeLin(pt);
  if (al_truthy(lin)) {
    return cons([psym, lin, xaVecnPtypeOptP(pt)], rs);
  } else if (al_truthy(nm)) {
    return cons([psym, nm, xaVecnPtypeOptP(pt)], rs);
  } else if (al_truthy(xaVlinPtypeUnionP(pt))) {
    return xaVlinUnionOccs(xaVlinPtypeSlots(pt), psym, rs);
  } else {
    return rs;
  }
}

/** Every occurrence of the parameters of a reversed prefix, in source order. */
export function xaVecnPrefixOccs(rparams: unknown, rptypes: unknown, acc: unknown): unknown {
  if (((rparams === null) || (rptypes === null))) {
    return acc;
  } else {
    return xaVecnPrefixOccs(tail(rparams), tail(rptypes), xaAppendFast(xaVecnOccsOf(head(rparams), head(rptypes)), acc));
  }
}

/** Peer cells `(expr . nullable)` of the earlier occurrences sharing name `nm`, in source order, without `self`. */
export function xaVecnOccPeers(occs: unknown, nm: unknown, self: unknown, acc: unknown): unknown {
  if ((occs === null)) {
    return reverse(acc);
  } else if ((al_equal(nth(1n, head(occs)), nm) && (!(al_equal(nth(0n, head(occs)), self))))) {
    return xaVecnOccPeers(tail(occs), nm, self, cons(cons(nth(0n, head(occs)), nth(2n, head(occs))), acc));
  } else {
    return xaVecnOccPeers(tail(occs), nm, self, acc);
  }
}

/**
 * Conjoined length guards of the occurrences `own` against all earlier occurrences (`prior`, then the earlier
 * ones of `own` itself).
 */
export function xaVecnOccsGuards(own: unknown, prior: unknown, acc: unknown): unknown {
  if ((own === null)) {
    return xaVecnConjList(reverse(acc));
  } else {
    const o = head(own);
    const g = (
      al_truthy(xaVlinP(nth(1n, o)))
        ? null
        : xaVecnLenGuardOpt(nth(0n, o), nth(2n, o), xaVecnOccPeers(prior, nth(1n, o), nth(0n, o), null))
    );
    return xaVecnOccsGuards(tail(own), xaAppendFast(prior, [o]), ((g === null) ? acc : cons(g, acc)));
  }
}

/**
 * Entry length-equality guard for one parameter of a `def`, given the reversed prefix of the parameters
 * walked before it, or `nil` when no length of it is symbolic and shared. Record parameters contribute their
 * fields' lengths (Wave-T15), nil-tolerant below an optional key.
 */
export function xaVecnParamLenGuard(psym: unknown, pt: unknown, rparams: unknown, rptypes: unknown): unknown {
  const own = xaVecnOccsOf(psym, pt);
  if ((own === null)) {
    return null;
  } else {
    return xaVecnOccsGuards(own, xaVecnPrefixOccs(rparams, rptypes, null), null);
  }
}

/**
 * Conjoins a parameter's own type guard with its shared-length equality guard, keeping a single `and` so
 * the emitted entry block stays one check chain whichever of the two is present.
 */
export function xaVecnJoinGuard(g: unknown, ge: unknown): unknown {
  if ((ge === null)) {
    return g;
  } else if ((g === null)) {
    return ge;
  } else {
    return [sym("and"), g, ge];
  }
}

/**
 * Parameter types for a closed-world rewrap, with each dropped struct parameter's type replaced by untyped
 * `0`. A type carrying a shared symbolic length is never zeroed, whatever the closed-world proof says: the
 * proof covers a value's KIND and never its length (`(S tup nil)` and `(O . "f64-vec")` carry no count at
 * all), so zeroing it would silently erase that parameter's entry length guard and the anchor every later
 * parameter of the same length group compares itself against.
 */
export function xaVecnCwDropTypes(pts: unknown, drops: unknown, acc: unknown): unknown {
  if ((pts === null)) {
    return reverse(acc);
  } else {
    return xaVecnCwDropTypes(tail(pts), (pairp(drops) ? tail(drops) : null), cons(
      (
        (pairp(drops) && al_truthy(head(drops)) && (xaVecnOccsOf(sym("x"), head(pts)) === null))
          ? 0n
          : head(pts)
      ),
      acc
    ));
  }
}

/**
 * Runtime guard asserting that a symbolic-length return is exactly as long as the parameters anchoring the
 * same length name. The declared length of a return such as `-> (f64-vec n)` is a promise every caller
 * reads as `n`, and without this check a body may return a vector of any length, which later indexes and
 * `-O2` bounds-check elimination then trust. Nil for a literal, unshared or unparameterized length.
 */
export function xaVecnRetLenGuard(rsym: unknown, rtype: unknown, params: unknown, ptypes: unknown): unknown {
  const own = xaVecnOccsOf(rsym, rtype);
  if ((own === null)) {
    return null;
  } else {
    const rp = xaAirLCmodRevParamTypes(params, ptypes, null, null);
    return xaVecnOccsGuards(own, xaVecnPrefixOccs(head(rp), tail(rp), null), null);
  }
}

/**
 * Wraps a definition body in its symbolic-length return check, binding the result once so the body is
 * evaluated exactly as before and a failure traps with the same `Runtime type error` every other
 * synthesized guard raises.
 */
export function xaVecnWrapRetLen(body: unknown, rtype: unknown, params: unknown, ptypes: unknown): unknown {
  const expected = xaVlinRetExpected(rtype, params, ptypes);
  const g = (al_truthy(expected) ? null : xaVecnRetLenGuard(sym("__air_ret"), rtype, params, ptypes));
  if (al_truthy(expected)) {
    return xaVlinWrapRetExpected(body, rtype, expected);
  } else if ((g === null)) {
    return body;
  } else {
    return [
      [
        sym("let"),
        [[sym("__air_ret"), xaAirLCmodBodyExpr(body)]],
        [sym("if"), g, sym("__air_ret"), [sym("__xa_b_error"), "Runtime type error\n"]]
      ]
    ];
  }
}

/**
 * Both return guards of a compiler-module definition in one call site: the struct/ADT/union kind guard the
 * AIR lowering synthesizes (`symret`), then the symbolic-length check around it. Keeping them together lets
 * the lowering store one wrapped body for the closed-world pass to rebuild from, so no guard is lost when
 * closed-world elision rewraps a definition.
 */
export function xaVecnWrapRetGuards(body: unknown, rtype: unknown, symret: unknown, params: unknown, ptypes: unknown, cmod: unknown): unknown {
  return xaVlinWrapRetUnion(
    xaVecnWrapRetLen(((symret === null) ? body : xaAirLCmodWrapRetGuard(body, rtype, cmod)), rtype, params, ptypes),
    rtype,
    params,
    ptypes,
    cmod
  );
}

