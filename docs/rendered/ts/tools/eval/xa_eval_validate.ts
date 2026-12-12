// [Alien pure view (ts) | 149 fns, 0 structs | 18 effectful]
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
function al_vec_get_or(v: any, i: any, d: any): any { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Up-front program validation (parity with the compiler's xa-check-no-internal-ops): the whole program is walked
 * before anything runs, so malformed special-form shapes (let/case/cond/lambda/... anywhere in a body, reachable or not),
 * duplicate else clauses and forbidden internal compiler names are rejected exactly like the compilers do.
 * Returns proper list length or -1 for improper tails during up-front AST validation.
 */
export function xaePvPlen(xs: unknown, n: unknown): unknown {
  if (pairp(xs)) {
    return xaePvPlen(tail(xs), (n + 1n));
  } else if ((xs === null)) {
    return n;
  } else {
    return -1n;
  }
}

/** String-equality membership check over small fixed keyword and internal-op lists. */
export function xaePvMember(s: string, names: XaeStrList): boolean {
  return xaeListAnyP(
    ((nm) => {
      return al_equal(s, nm);
    }),
    names
  );
}

/** Recognizes compiler-internal __xa_* operator names forbidden in user code. */
export function xaePvInternalOpP(hn: unknown): unknown {
  return xaePvMember(hn, [
    "__xa_raw_f64_struct",
    "__xa_raw_f64_ref",
    "__xa_raw_i64_struct",
    "__xa_raw_i64_ref",
    "__xa_recv_stash_take",
    "__xa_recv_stash_put",
    "__xa_recv_deadline",
    "__xa_recv_mbox_raw",
    "__xa_uniq",
    "__xa_while",
    "__xa_setq",
    "__xa_str_range_to_sym",
    "__xa_map_get_str_range",
    "__xa_mod_priv_meta",
    "__xa_mod_top",
    "__xa_contract_fail",
    "__xa_contract_nonnegative",
    "__xa_str_range_eq",
    "__xa_str_range_to_str",
    "__xa_slice_chk",
    "__xa_struct_meta",
    "__xa_data_meta",
    "__xa_par_run",
    "__xa_future",
    "__xa_par_vec",
    "__xa_par_ref"
  ]);
}

/** Checks whether a symbol name carries the reserved __xa_ compiler prefix. */
export function xaePvXaPfxP(s: unknown): unknown {
  return (al_bool((al_len(s) >= 5n)) && al_equal(al_sub(stringDowncase(s), 0n, 5n), "__xa_"));
}

/** Checks whether a symbol name carries the __xa_licm_ loop-invariant code motion prefix allowed in let/setq. */
export function xaePvLicmPfxP(s: unknown): unknown {
  return (al_bool((al_len(s) >= 10n)) && al_equal(al_sub(stringDowncase(s), 0n, 10n), "__xa_licm_"));
}

/** Rejects forbidden internal names (__xa_*, __xae_b_*, __xam_*, quote, __xa_vec_lit) in binder positions. */
export function xaePvBadBindP(s: unknown, allowLicm: unknown): unknown {
  const low = stringDowncase(s);
  if ((al_equal(low, "quote") || al_equal(low, "__xa_vec_lit"))) {
    return true;
  } else if (al_truthy(xaePvInternalOpP(low))) {
    return true;
  } else if (al_truthy(xaeMacXamPfxP(low))) {
    return true;
  } else if (((al_len(low) >= 8n) && al_equal(al_sub(low, 0n, 8n), "__xae_b_"))) {
    return true;
  } else if (al_truthy(xaePvXaPfxP(low))) {
    if (al_truthy(allowLicm)) {
      return al_bool((xaePvLicmPfxP(low) === null));
    } else {
      return true;
    }
  } else {
    return null;
  }
}

/** Rejects forbidden internal compiler symbols appearing in expression value positions. */
export function xaePvBadValSymP(s: unknown): unknown {
  const low = stringDowncase(s);
  return (
    al_equal(low, "__xa_vec_lit")
      ? true
      : al_or(
        xaePvInternalOpP(low),
        () => al_or(
          xaeMacXamPfxP(low),
          () => (
            ((al_len(low) >= 8n) && al_equal(al_sub(low, 0n, 8n), "__xae_b_"))
              ? true
              : (al_truthy(xaePvXaPfxP(low)) ? al_bool((xaePvLicmPfxP(low) === null)) : null)
          )
        )
      )
  );
}

/** Rejects forbidden internal compiler symbols in call-head position (permitting __xa_vec_lit and shielded hygienic builtin aliases). */
export function xaePvBadOpHeadP(s: unknown): unknown {
  const low = stringDowncase(s);
  return al_or(
    xaePvInternalOpP(low),
    () => al_or(
      xaeMacXamPfxP(low),
      () => (
        ((al_len(low) >= 8n) && al_equal(al_sub(low, 0n, 8n), "__xae_b_"))
          ? true
          : (
            al_truthy(xaePvXaPfxP(low))
              ? (al_bool((!(al_equal(low, "__xa_vec_lit")))) && al_bool((xaeShieldedBiAliasName(low) === null)))
              : null
          )
      )
    )
  );
}

/** Raises the compiler-parity error for forbidden internal compiler operators in user code. */
export function xaePvForbid(s: unknown): unknown {
  return xaeRaise(("Forbidden internal compiler op in user code: " + s));
}

/** Recognizes case default clause heads else and t for duplicate-else detection. */
export function xaePvCaseElseP(hd: unknown): unknown {
  if ((symbolp(hd) === null)) {
    return null;
  } else {
    const nm = al_str(hd);
    return (al_equal(nm, "else") || al_equal(nm, "t"));
  }
}

/** Identifies special forms whose argument list shape is validated up front before execution. */
export function xaePvShapeSpecialP(hn: unknown): unknown {
  return xaePvMember(hn, [
    "if",
    "let",
    "par-let",
    "let*",
    "quote",
    "setq",
    "while",
    "lambda",
    "bind",
    "mv-let",
    "case",
    "cond",
    "defvar",
    "match",
    "recv-match",
    "if-some",
    "when-some",
    "if-match",
    "when-match",
    "def",
    "defun",
    "def-",
    "defun-local",
    "return-val",
    "progn",
    "and",
    "or",
    "with-arena",
    "catch-return",
    "values",
    "future",
    "->>"
  ]);
}

/** Validates that every let/par-let/let* binding entry is a proper 2-element (lhs init) pair. */
export function xaePvShapeLetBnds(bnds: unknown, hn: unknown): unknown {
  if ((bnds === null)) {
    return true;
  } else if ((pairp(bnds) === null)) {
    return xaeRaise(("Malformed " + hn + " bindings list"));
  } else {
    const b = head(bnds);
    const n = (pairp(b) ? xaePvPlen(b, 0n) : -1n);
    if ((al_equal(n, 2n) &&
      (al_bool((head(b) === null)) === null) &&
      (symbolp(head(b)) || (pairp(head(b)) && symbolp(head(head(b))))))) {
      return xaePvShapeLetBnds(tail(bnds), hn);
    } else {
      return xaeRaise(("Invalid " + hn + " binding: " + xaeFormatSexp(b)));
    }
  }
}

/** Validates that a parameter/binder list is a proper list of non-nil symbols or (name ...) pairs. */
export function xaePvShapeParams(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) === null)) {
    return xaeRaise("Malformed argument list");
  } else {
    const p = head(ps);
    if (((symbolp(p) && (al_bool((p === null)) === null)) || (pairp(p) && symbolp(head(p))))) {
      return xaePvShapeParams(tail(ps));
    } else {
      return xaeRaise("Malformed argument list");
    }
  }
}

/** Validates lambda binders (bare non-nil symbol, 2-elem (sym Type), or 3-elem (sym Type pred)) while rejecting top-level ! unique types. */
export function xaePvShapeLambdaParams(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) === null)) {
    return xaeRaise("Malformed argument list");
  } else {
    const p = head(ps);
    if ((symbolp(p) && (!(p === null)))) {
      if (al_equal(stringDowncase(al_str(p)), "&rest")) {
        return xaePvShapeLambdaBindParams(tail(ps));
      } else {
        return xaePvShapeLambdaParams(tail(ps));
      }
    } else if ((pairp(p) &&
      symbolp(head(p)) &&
      (!(head(p) === null)) &&
      pairp(tail(p)) &&
      ((tail(tail(p)) === null) ||
        (pairp(tail(tail(p))) && (tail(tail(tail(p))) === null) && pairp(nth(2n, p)))))) {
      if (al_truthy(xaeTypeHasTopBangP(head(tail(p))))) {
        return xaeRaise("Type error: uniqueness annotation ! is not supported in lambda/bind");
      } else {
        return xaePvShapeLambdaParams(tail(ps));
      }
    } else {
      return xaeRaise("Malformed argument list");
    }
  }
}

/** Validates bind/mv-let binders (bare non-nil symbol or 2-elem (sym Type)) while rejecting top-level ! unique types. */
export function xaePvShapeLambdaBindParams(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) === null)) {
    return xaeRaise("Malformed argument list");
  } else {
    const p = head(ps);
    if ((symbolp(p) && (!(p === null)))) {
      return xaePvShapeLambdaBindParams(tail(ps));
    } else if ((pairp(p) &&
      symbolp(head(p)) &&
      (!(head(p) === null)) &&
      pairp(tail(p)) &&
      (tail(tail(p)) === null))) {
      if (al_truthy(xaeTypeHasTopBangP(head(tail(p))))) {
        return xaeRaise("Type error: uniqueness annotation ! is not supported in lambda/bind");
      } else {
        return xaePvShapeLambdaBindParams(tail(ps));
      }
    } else {
      return xaeRaise("Malformed argument list");
    }
  }
}

/** Validates case clause shapes, proper datum lists, and rejects duplicate else/t clauses. */
export function xaePvShapeCaseCls(cls: unknown, seen: unknown): unknown {
  if ((cls === null)) {
    return true;
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return xaeRaise("Malformed case clauses");
    } else if ((xaePvPlen(cl, 0n) < 1n)) {
      return xaeRaise("Malformed case clauses");
    } else if ((pairp(head(cl)) && (xaePvPlen(head(cl), 0n) < 0n))) {
      return xaeRaise("Malformed case datum list");
    } else if (al_truthy(xaePvCaseElseP(head(cl)))) {
      if (al_truthy(seen)) {
        return xaeRaise("Duplicate else clause in case");
      } else {
        return xaePvShapeCaseCls(tail(cls), true);
      }
    } else {
      return xaePvShapeCaseCls(tail(cls), seen);
    }
  }
}

/** Validates that every cond clause is a non-empty proper list. */
export function xaePvShapeCondCls(cls: unknown): unknown {
  if ((cls === null)) {
    return true;
  } else {
    const cl = head(cls);
    if ((cl === null)) {
      return xaeRaise("Empty cond clause");
    } else if ((xaePvPlen(cl, 0n) < 1n)) {
      return xaeRaise("Malformed cond clauses");
    } else {
      return xaePvShapeCondCls(tail(cls));
    }
  }
}

/** Validates that every match clause is a non-empty proper list. */
export function xaePvShapeMatchCls(cls: unknown): unknown {
  if ((cls === null)) {
    return true;
  } else if ((xaePvPlen(head(cls), 0n) < 1n)) {
    return xaeRaise("Malformed match clauses");
  } else if ((symbolp(head(head(cls))) &&
    (!(head(head(cls)) === null)) &&
    al_equal(stringDowncase(al_str(head(head(cls)))), "quote"))) {
    return xaePvForbid("quote");
  } else {
    return xaePvShapeMatchCls(tail(cls));
  }
}

/** Validates arity and sub-clause structure for case, cond, defvar, match, recv-match, def*, return-val, future, and ->>. */
export function xaePvShapeFormB(hn: unknown, args: unknown, n: unknown): unknown {
  if (al_equal(hn, "case")) {
    if ((n < 1n)) {
      return xaeRaise("case requires a key expression");
    } else {
      return xaePvShapeCaseCls(tail(args), null);
    }
  } else if (al_equal(hn, "cond")) {
    return xaePvShapeCondCls(args);
  } else if (al_equal(hn, "defvar")) {
    if ((al_equal(n, 2n) && symbolp(head(args)) && (al_bool((head(args) === null)) === null))) {
      return true;
    } else {
      return xaeRaise("defvar requires name and value");
    }
  } else if (al_equal(hn, "match")) {
    if ((n < 1n)) {
      return xaeRaise("match requires a scrutinee expression");
    } else {
      return xaePvShapeMatchCls(tail(args));
    }
  } else if (al_equal(hn, "recv-match")) {
    if ((n < 1n)) {
      return xaeRaise("recv-match: expected at least one clause");
    } else {
      return xaePvShapeMatchCls(args);
    }
  } else if ((al_equal(hn, "if-some") || al_equal(hn, "when-some"))) {
    xaeT18ParseSome(hn, args);
    return true;
  } else if ((al_equal(hn, "if-match") || al_equal(hn, "when-match"))) {
    xaeT18ParseIfmatch(hn, args);
    return true;
  } else if ((al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local"))) {
    if ((n < 3n)) {
      return xaeRaise("defun requires name, params, and body");
    } else {
      const _h = xaeParseFnHdr(head(args));
      return xaePvShapeParams(nth(1n, args));
    }
  } else if (al_equal(hn, "return-val")) {
    if ((n > 1n)) {
      return xaeRaise("return-val expects at most 1 arg");
    } else {
      return true;
    }
  } else if (al_equal(hn, "future")) {
    if (al_equal(n, 1n)) {
      return true;
    } else {
      return xaeRaise("future expects 1 arg");
    }
  } else if (al_equal(hn, "->>")) {
    if ((n < 1n)) {
      return xaeRaise("Syntax error: ->> requires at least 1 argument");
    } else {
      return xaeThreadValidateSteps(tail(args));
    }
  } else {
    return true;
  }
}

/** Validates arity and binder structure for if, let*, quote, setq, while, lambda, and bind/mv-let. */
export function xaePvShapeFormA(hn: unknown, args: unknown, n: unknown): unknown {
  if (al_equal(hn, "if")) {
    if (((n < 2n) || (n > 3n))) {
      return xaeRaise("Malformed if");
    } else {
      return true;
    }
  } else if ((al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*"))) {
    if ((n < 2n)) {
      return xaeRaise(("Malformed " + hn));
    } else {
      return xaePvShapeLetBnds(head(args), hn);
    }
  } else if (al_equal(hn, "quote")) {
    if (al_equal(n, 1n)) {
      return true;
    } else {
      return xaeRaise("quote expects 1 arg");
    }
  } else if (al_equal(hn, "setq")) {
    if ((al_equal(n, 2n) === null)) {
      return xaeRaise("Malformed setq");
    } else if ((symbolp(head(args)) && (al_bool((head(args) === null)) === null))) {
      return true;
    } else {
      return xaeRaise(("setq target must be symbol: " + xaeFormatSexp(head(args))));
    }
  } else if (al_equal(hn, "while")) {
    if ((n < 1n)) {
      return xaeRaise("Malformed while");
    } else {
      return true;
    }
  } else if (al_equal(hn, "lambda")) {
    if ((n < 2n)) {
      return xaeRaise("lambda requires params and body");
    } else {
      const _p = xaePvShapeLambdaParams(head(args));
      const after = tail(args);
      const hasRet = (pairp(after) && (symbolp(head(after)) && al_equal(stringDowncase(al_str(head(after))), "->")));
      if (al_truthy(hasRet)) {
        if ((n < 4n)) {
          return xaeRaise("lambda -> requires return type and body");
        } else if (al_truthy(xaeTypeHasTopBangP(head(tail(after))))) {
          return xaeRaise("Type error: uniqueness annotation ! is not supported in lambda/bind");
        } else {
          return true;
        }
      } else {
        return true;
      }
    }
  } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
    if ((n < 3n)) {
      return xaeRaise("mv-let requires vars, producer, and body");
    } else {
      return xaePvShapeLambdaBindParams(head(args));
    }
  } else {
    return xaePvShapeFormB(hn, args, n);
  }
}

/** Rejects impure setq/while/defvar up front and delegates remaining special-form shape checks. */
export function xaePvShapeForm(hn: unknown, args: unknown): unknown {
  if ((al_equal(hn, "setq") || al_equal(hn, "while") || al_equal(hn, "defvar"))) {
    return xaeRaise(("Pure error: Alien is strictly pure; " + hn + " is not supported"));
  } else {
    return xaePvShapeFormC(hn, args);
  }
}

/** Verifies proper argument lists on recognized special forms before dispatching shape validation. */
export function xaePvShapeFormC(hn: unknown, args: unknown): unknown {
  if (al_truthy(xaePvShapeSpecialP(hn))) {
    const n = xaePvPlen(args, 0n);
    if ((n < 0n)) {
      return xaeRaise(("Malformed " + hn + ": improper argument list"));
    } else {
      return xaePvShapeFormA(hn, args, n);
    }
  } else {
    return true;
  }
}

/**
 * declarations (type names, binder heads, and vector literals inside refinement predicates): every symbol is checked
 * as a binder name, skipping quoted payloads (a normalized `(quote <f64>)` literal and a Wave-T12 singleton symbol type).
 */
export function xaePvDecl(d: unknown): unknown {
  if (symbolp(d)) {
    if (al_truthy(xaePvBadBindP(al_str(d), null))) {
      return xaePvForbid(al_str(d));
    } else {
      return true;
    }
  } else if (vecp(d)) {
    return xaePvDeclVec(d, 0n, al_len(d));
  } else if ((pairp(d) && al_eq(head(d), sym("quote")) && pairp(tail(d)) && (tail(tail(d)) === null))) {
    return true;
  } else if (pairp(d)) {
    return xaePvDeclList(d);
  } else {
    return true;
  }
}

/** Walks elements of a vector literal inside a declaration with xae-pv-decl. */
export function xaePvDeclVec(v: unknown, i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const _a = xaePvDecl(al_at(v, i));
    return xaePvDeclVec(v, al_wrap((i + 1n)), n);
  }
}

/** Walks a declaration list or dotted pair validating every symbol with xae-pv-decl. */
export function xaePvDeclList(d: unknown): unknown {
  if (pairp(d)) {
    const _a = xaePvDecl(head(d));
    return xaePvDeclList(tail(d));
  } else if ((d === null)) {
    return true;
  } else {
    return xaePvDecl(d);
  }
}

/** Recursively runs up-front program validation over every expression in a list. */
export function xaePvExprs(xs: unknown, istop: unknown): unknown {
  if (pairp(xs)) {
    const _a = xaePvExpr(head(xs), istop);
    return xaePvExprs(tail(xs), istop);
  } else if ((xs === null)) {
    return true;
  } else {
    return xaePvExpr(xs, istop);
  }
}

/** Validates only the body expressions of case/match clauses (skipping literal keys/patterns). */
export function xaePvClausesBodies(cls: unknown): unknown {
  if (pairp(cls)) {
    const cl = head(cls);
    const _a = (pairp(cl) ? xaePvExprs(tail(cl), null) : xaePvExpr(cl, null));
    return xaePvClausesBodies(tail(cls));
  } else {
    return true;
  }
}

/** Validates both test and body expressions of every cond clause. */
export function xaePvClausesAll(cls: unknown): unknown {
  if (pairp(cls)) {
    const cl = head(cls);
    const _a = (pairp(cl) ? xaePvExprs(cl, null) : xaePvExpr(cl, null));
    return xaePvClausesAll(tail(cls));
  } else {
    return true;
  }
}

/** Validates recv-match clause timeouts (:after), guards (:when), and bodies while skipping pattern heads. */
export function xaePvRecvClauses(cls: unknown): unknown {
  if (pairp(cls)) {
    const cl = head(cls);
    const _a = (
      (pairp(cl) === null)
        ? xaePvExpr(cl, null)
        : (() => {
          const pat = head(cl);
          if ((pairp(pat) && symbolp(head(pat)) && al_equal(stringDowncase(al_str(head(pat))), ":after"))) {
            const _b = xaePvExprs(tail(pat), null);
            return xaePvExprs(tail(cl), null);
          } else {
            const rest = tail(cl);
            return xaePvExprs((
              (pairp(rest) && symbolp(head(rest)) && al_equal(stringDowncase(al_str(head(rest))), ":when"))
                ? tail(rest)
                : rest
            ), null);
          }
        })()
    );
    return xaePvRecvClauses(tail(cls));
  } else {
    return true;
  }
}

/** Validates let/par-let/let* binding names against forbidden internal symbols and checks initializer expressions. */
export function xaePvLetBnds(bnds: unknown): unknown {
  if (pairp(bnds)) {
    const b = head(bnds);
    const _a = (pairp(b) ? (() => {
      const v = head(b);
      const _n = (symbolp(v) ? (al_truthy(xaePvBadBindP(al_str(v), true)) ? xaePvForbid(al_str(v)) : true) : ((pairp(v) && symbolp(head(v))) ? (() => {
        const _h = (al_truthy(xaePvBadBindP(al_str(head(v)), true)) ? xaePvForbid(al_str(head(v))) : true);
        return xaePvDeclList(tail(v));
      })() : (pairp(v) ? xaePvDecl(v) : true)));
      return xaePvExprs(tail(b), null);
    })() : ((symbolp(b) && al_truthy(xaePvBadBindP(al_str(b), true))) ? xaePvForbid(al_str(b)) : true));
    return xaePvLetBnds(tail(bnds));
  } else {
    return true;
  }
}

/** Validates lambda/mv-let/bind/export binder lists against forbidden internal symbols. */
export function xaePvSymsOrExprs(xs: unknown, allowLicm: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) === null)) {
    if (symbolp(xs)) {
      if (al_truthy(xaePvBadBindP(al_str(xs), allowLicm))) {
        return xaePvForbid(al_str(xs));
      } else {
        return true;
      }
    } else {
      return xaePvExpr(xs, null);
    }
  } else {
    const x = head(xs);
    const _a = (
      symbolp(x)
        ? (al_truthy(xaePvBadBindP(al_str(x), allowLicm)) ? xaePvForbid(al_str(x)) : true)
        : xaePvExpr(x, null)
    );
    return xaePvSymsOrExprs(tail(xs), allowLicm);
  }
}

/** Validates def/defun typed parameter lists (plain, (name type), or (name type pred)) against forbidden internal names. */
export function xaePvTypedParams(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) === null)) {
    if ((symbolp(ps) && al_truthy(xaePvBadBindP(al_str(ps), null)))) {
      return xaePvForbid(al_str(ps));
    } else {
      return true;
    }
  } else {
    const p = head(ps);
    const _a = (symbolp(p) ? (al_truthy(xaePvBadBindP(al_str(p), null)) ? xaePvForbid(al_str(p)) : true) : ((pairp(p) && pairp(tail(p)) && pairp(tail(tail(p))) && (tail(tail(tail(p))) === null)) ? (() => {
      const _n = (
        symbolp(head(p))
          ? (al_truthy(xaePvBadBindP(al_str(head(p)), null)) ? xaePvForbid(al_str(head(p))) : true)
          : xaePvDecl(head(p))
      );
      const _t = xaePvDecl(head(tail(p)));
      return xaePvExpr(nth(2n, p), null);
    })() : (pairp(p) ? xaePvDecl(p) : true)));
    return xaePvTypedParams(tail(ps));
  }
}

/** Checks whether a def parameter list has valid bare-symbol, (name type), or (name type pred) entries. */
export function xaePvParamListP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) === null)) {
    return null;
  } else {
    const p = head(ps);
    if ((symbolp(p) ||
      (pairp(p) && symbolp(head(p)) && pairp(tail(p)) && (tail(tail(p)) === null)) ||
      (pairp(p) &&
        symbolp(head(p)) &&
        pairp(tail(p)) &&
        pairp(tail(tail(p))) &&
        (tail(tail(tail(p))) === null)))) {
      return xaePvParamListP(tail(ps));
    } else {
      return null;
    }
  }
}

/**
 * Fails closed when user source defines a name inside the `__xat_` namespace the trait lowering owns: such a
 * definition would silently take the place of a generated impl helper or specialization. Calls stay legal.
 */
export function xaePvChkXatName(s: string): boolean {
  const low = stringDowncase(s);
  if ((stringFind(low, "__xat_", 0n) >= 0n)) {
    return xaeRaise(("Trait error: forbidden internal compiler name " + low + ": the __xat_ prefix is reserved for trait lowering"));
  } else {
    return true;
  }
}

/**
 * Validates a top-level def/defun name (or generic header), parameter list, optional -> return type, and body expressions;
 * a dotted parameter entry such as `(x i64 . 3)` gets the compiler frontend scan's improper-list diagnostic.
 */
export function xaePvDefForm(args: unknown): unknown {
  const fn = (pairp(args) ? xaeDefHdrName(head(args)) : null);
  const _x = ((fn === null) ? true : xaePvChkXatName(al_str(fn)));
  if (((!(fn === null)) && pairp(tail(args)) && al_truthy(xaePvParamListP(nth(1n, args))))) {
    const _f = (al_truthy(xaePvBadBindP(al_str(fn), null)) ? xaePvForbid(al_str(fn)) : true);
    const _tp = (pairp(head(args)) ? xaePvDeclList(tail(head(args))) : true);
    const _p = xaePvTypedParams(nth(1n, args));
    const rest = tail(tail(args));
    if ((pairp(rest) && symbolp(head(rest)) && al_equal(al_str(head(rest)), "->") && pairp(tail(rest)))) {
      const _r = xaePvDecl(nth(1n, rest));
      return xaePvExprs(tail(tail(rest)), null);
    } else {
      return xaePvExprs(rest, null);
    }
  } else {
    const _d = (pairp(args) ? xaePvChkDottedParams(tail(args)) : true);
    return xaePvExprs(args, null);
  }
}

/** Rejects a dotted entry in a proper def parameter list (the head of the forms after the def name) with the compiler's message. */
export function xaePvChkDottedParams(rest: unknown): unknown {
  if ((pairp(rest) && al_truthy(xaeProperListP(head(rest))))) {
    return xaePvChkDottedEntries(head(rest));
  } else {
    return true;
  }
}

/** Walks parameter entries, raising "Malformed expression: improper argument list" at the first improper pair. */
export function xaePvChkDottedEntries(ps: unknown): unknown {
  if ((!pairp(ps))) {
    return true;
  } else if ((pairp(head(ps)) && (!al_truthy(xaeProperListP(head(ps)))))) {
    return xaeRaise("Malformed expression: improper argument list");
  } else {
    return xaePvChkDottedEntries(tail(ps));
  }
}

/** Body forms of one impl method clause, skipping its `-> Type` return annotation. */
export function xaePvImplBody(after: unknown): unknown {
  if ((pairp(after) &&
    symbolp(head(after)) &&
    al_equal(stringDowncase(al_str(head(after))), "->") &&
    pairp(tail(after)))) {
    return tail(tail(after));
  } else {
    return after;
  }
}

/** Validates the executable bodies of every impl method clause up front, like any other top-level code. */
export function xaePvImplClauses(cls: unknown): unknown {
  if ((!pairp(cls))) {
    return true;
  } else {
    if ((pairp(head(cls)) && (xaePvPlen(head(cls), 0n) >= 4n))) {
      xaePvExprs(xaePvImplBody(tail(tail(tail(head(cls))))), null);
    } else {
      true;
    }
    return xaePvImplClauses(tail(cls));
  }
}

/**
 * Up-front validation of a Wave-T9C declaration: a trait block holds signatures and (Wave-T11) default method
 * bodies, an impl holds method bodies; every body is validated like any other top-level code.
 */
export function xaePvTraitForm(hn: unknown, args: unknown): unknown {
  if (al_equal(hn, "trait")) {
    return xaePvImplClauses(xaePvDefItems(xaeTraitBodyItems((pairp(args) ? tail(args) : null)), null));
  } else {
    return xaePvImplClauses(xaePvDefItems((pairp(args) ? tail(args) : null), null));
  }
}

/** The `(def ...)` default-method items of a trait body. */
export function xaePvDefItems(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else if ((pairp(head(xs)) && al_truthy(xaeImplDefHeadP(head(head(xs)))))) {
    return xaePvDefItems(tail(xs), cons(head(xs), acc));
  } else {
    return xaePvDefItems(tail(xs), acc);
  }
}

/** Dispatches AST validation for lambda, bind, setq/defvar, top-level defs, struct/data/type, export, and module forms. */
export function xaePvFormB(hn: unknown, args: unknown, istop: unknown): unknown {
  if (al_equal(hn, "lambda")) {
    if (pairp(args)) {
      const _a = xaePvTypedParams(head(args));
      const after = tail(args);
      if ((pairp(after) &&
        symbolp(head(after)) &&
        al_equal(stringDowncase(al_str(head(after))), "->") &&
        pairp(tail(after)))) {
        const _r = xaePvDecl(head(tail(after)));
        return xaePvExprs(tail(tail(after)), null);
      } else {
        return xaePvExprs(after, null);
      }
    } else {
      return xaePvExprs(args, null);
    }
  } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
    if (pairp(args)) {
      const _a = xaePvTypedParams(head(args));
      return xaePvExprs(tail(args), null);
    } else {
      return xaePvExprs(args, null);
    }
  } else if ((al_equal(hn, "setq") || al_equal(hn, "defvar"))) {
    if ((pairp(args) && symbolp(head(args)))) {
      if (al_truthy(xaePvBadBindP(al_str(head(args)), al_equal(hn, "setq")))) {
        return xaePvForbid(al_str(head(args)));
      } else {
        return xaePvExprs(tail(args), null);
      }
    } else {
      return xaePvExprs(args, null);
    }
  } else if ((al_truthy(istop) && al_equal(hn, "progn"))) {
    return xaePvExprs(args, true);
  } else if ((al_truthy(istop) &&
    (al_equal(hn, "defun") ||
      al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun-local")))) {
    return xaePvDefForm(args);
  } else if ((al_truthy(istop) &&
    (al_equal(hn, "defstruct") || al_equal(hn, "struct") || al_equal(hn, "data")))) {
    return xaePvDeclList(args);
  } else if ((al_truthy(istop) && (al_equal(hn, "trait") || al_equal(hn, "impl")))) {
    return xaePvTraitForm(hn, args);
  } else if ((al_equal(hn, "pack-dyn") && pairp(args))) {
    xaePvDecl(head(args));
    return xaePvExprs(tail(args), null);
  } else if ((al_truthy(istop) && al_equal(hn, "type"))) {
    const n = xaePvPlen(args, 0n);
    if ((!(al_equal(n, 2n)))) {
      return xaeRaise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
    } else {
      const _h = xaeParseTypeAliasHdr(head(args));
      return xaePvDeclList(args);
    }
  } else if ((al_truthy(istop) && al_equal(hn, "export"))) {
    return xaePvSymsOrExprs(args, null);
  } else if ((al_truthy(istop) && al_equal(hn, "module"))) {
    return xaePvExprs((pairp(args) ? tail(args) : args), true);
  } else {
    return xaePvExprs(args, null);
  }
}

/** Walks elements of a quasiquote list during up-front program validation. */
export function xaePvQqList(xs: unknown, depth: unknown): unknown {
  if (pairp(xs)) {
    const _a = xaePvQqWalk(head(xs), depth);
    return xaePvQqList(tail(xs), depth);
  } else if ((xs === null)) {
    return true;
  } else {
    return xaePvQqWalk(xs, depth);
  }
}

/** Walks elements of a quasiquote vector during up-front program validation. */
export function xaePvQqVec(v: unknown, i: unknown, n: unknown, depth: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const _a = xaePvQqWalk(al_at(v, i), depth);
    return xaePvQqVec(v, al_wrap((i + 1n)), n, depth);
  }
}

/** Tracks quasiquote nesting depth so only depth-0 unquote/unquote-splicing holes are validated as code. */
export function xaePvQqWalk(e: unknown, depth: unknown): unknown {
  if (vecp(e)) {
    return xaePvQqVec(e, 0n, al_len(e), depth);
  } else if ((pairp(e) === null)) {
    return true;
  } else {
    const hd = head(e);
    const tl = tail(e);
    if (symbolp(hd)) {
      const hn = stringDowncase(al_str(hd));
      if (((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) &&
        pairp(tl) &&
        (tail(tl) === null))) {
        if ((depth === 0n)) {
          return xaePvExpr(head(tl), null);
        } else {
          return xaePvQqWalk(head(tl), al_wrap((depth - 1n)));
        }
      } else if ((al_equal(hn, "quasiquote") && pairp(tl) && (tail(tl) === null))) {
        return xaePvQqWalk(head(tl), al_wrap((depth + 1n)));
      } else {
        const _a = xaePvQqWalk(hd, depth);
        return xaePvQqList(tl, depth);
      }
    } else {
      const _a = xaePvQqWalk(hd, depth);
      return xaePvQqList(tl, depth);
    }
  }
}

/**
 * Duplicate binder / case-key checks (mirror of the compiler's xa-chk-dup-form; same messages)
 * Extracts the bare symbol name from a plain or (name ...) binder form for duplicate-binder checking.
 */
export function xaePvBinderName(b: unknown): unknown {
  if (symbolp(b)) {
    return b;
  } else if ((pairp(b) && symbolp(head(b)))) {
    return head(b);
  } else {
    return null;
  }
}

/** Rejects case-insensitive duplicate parameter or variable names in def/lambda/bind/mv-let forms. */
export function xaePvDupBinders(xs: unknown, seen: unknown, what: unknown, ctx: unknown): unknown {
  if ((pairp(xs) === null)) {
    return true;
  } else {
    const nm = xaePvBinderName(head(xs));
    if ((nm === null)) {
      return xaePvDupBinders(tail(xs), seen, what, ctx);
    } else {
      const key = stringDowncase(al_str(nm));
      if (seen.has(key)) {
        return xaeRaise(("Duplicate " + what + " " + al_str(nm) + " in " + ctx));
      } else {
        return xaePvDupBinders(tail(xs), mapPut(seen, key, true), what, ctx);
      }
    }
  }
}

/** Rejects case-insensitive duplicate binding names in let and par-let forms. */
export function xaePvDupLetBnds(bnds: unknown, seen: unknown, hn: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return true;
  } else {
    const b = head(bnds);
    const nm = (pairp(b) ? xaePvBinderName(head(b)) : xaePvBinderName(b));
    if ((nm === null)) {
      return xaePvDupLetBnds(tail(bnds), seen, hn);
    } else {
      const key = stringDowncase(al_str(nm));
      if (seen.has(key)) {
        return xaeRaise(("Duplicate binding " + al_str(nm) + " in " + hn));
      } else {
        return xaePvDupLetBnds(tail(bnds), mapPut(seen, key, true), hn);
      }
    }
  }
}

/** Encodes a case datum with a type prefix (y:/n:/s:/o:) so distinct types with matching string forms do not collide. */
export function xaePvCaseKeyTag(k: unknown): unknown {
  if ((k === null)) {
    return "o:nil";
  } else if (symbolp(k)) {
    return ("y:" + stringDowncase(al_str(k)));
  } else if (numberp(k)) {
    return ("n:" + al_str(k));
  } else if (stringp(k)) {
    return ("s:" + k);
  } else {
    return ("o:" + al_str(k));
  }
}

/** Checks a clause's case keys against already-seen tags, raising on duplicate case keys. */
export function xaePvCaseKeys(ks: unknown, seen: unknown): unknown {
  if ((pairp(ks) === null)) {
    return seen;
  } else {
    const tag = xaePvCaseKeyTag(head(ks));
    if (seen.has(tag)) {
      return xaeRaise(("Duplicate case key " + ((head(ks) === null) ? "nil" : al_str(head(ks)))));
    } else {
      return xaePvCaseKeys(tail(ks), mapPut(seen, tag, true));
    }
  }
}

/** Scans all non-else clauses of a case form to reject duplicate datum keys across arms. */
export function xaePvCaseDups(cls: unknown, seen: unknown): unknown {
  if ((pairp(cls) === null)) {
    return true;
  } else {
    const cl = head(cls);
    if ((pairp(cl) && (xaePvCaseElseP(head(cl)) === null))) {
      const hd = head(cl);
      return xaePvCaseDups(tail(cls), xaePvCaseKeys((pairp(hd) ? hd : ((hd === null) ? null : [hd])), seen));
    } else {
      return xaePvCaseDups(tail(cls), seen);
    }
  }
}

/** Dispatches up-front duplicate binder and duplicate case-key checks for binding and case forms. */
export function xaePvDupForm(hn: unknown, args: unknown): unknown {
  if ((al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local"))) {
    const fn = (pairp(args) ? xaeDefHdrName(head(args)) : null);
    if (((!(fn === null)) && pairp(tail(args)))) {
      return xaePvDupBinders(nth(1n, args), new Map(), "parameter", al_str(fn));
    } else {
      return true;
    }
  } else if (al_equal(hn, "lambda")) {
    if (pairp(args)) {
      return xaePvDupBinders(head(args), new Map(), "parameter", "lambda");
    } else {
      return true;
    }
  } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
    if (pairp(args)) {
      return xaePvDupBinders(head(args), new Map(), "variable", hn);
    } else {
      return true;
    }
  } else if ((al_equal(hn, "let") || al_equal(hn, "par-let"))) {
    if (pairp(args)) {
      return xaePvDupLetBnds(head(args), new Map(), hn);
    } else {
      return true;
    }
  } else if ((al_equal(hn, "case") && pairp(args))) {
    return xaePvCaseDups(tail(args), new Map());
  } else {
    return true;
  }
}

/** Validates one special form or call expression for shape, duplicates, forbidden ops, and sub-expressions. */
export function xaePvForm(hd: unknown, hn: unknown, args: unknown, istop: unknown): unknown {
  const _shape = xaePvShapeForm(hn, args);
  const _dup = (al_equal(hn, "quote") ? true : xaePvDupForm(hn, args));
  if (al_equal(hn, "quote")) {
    return true;
  } else if (al_equal(hn, "quasiquote")) {
    if ((pairp(args) && (tail(args) === null))) {
      return xaePvQqWalk(head(args), 0n);
    } else {
      return xaeRaise("quasiquote expects 1 arg");
    }
  } else if (al_equal(hn, "__xa_vec_lit")) {
    if ((xaePvPlen(args, 0n) < 0n)) {
      return xaeRaise("Malformed vector literal: improper argument list");
    } else {
      return true;
    }
  } else if (al_truthy(xaePvBadOpHeadP(hn))) {
    return xaePvForbid(al_str(hd));
  } else if ((al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*"))) {
    if (pairp(args)) {
      const _a = xaePvLetBnds(head(args));
      return xaePvExprs(tail(args), null);
    } else {
      return xaePvExprs(args, null);
    }
  } else if (al_equal(hn, "cond")) {
    return xaePvClausesAll(args);
  } else if (al_equal(hn, "case")) {
    if (pairp(args)) {
      const _a = xaePvExpr(head(args), null);
      return xaePvClausesBodies(tail(args));
    } else {
      return xaePvExprs(args, null);
    }
  } else if (al_equal(hn, "match")) {
    if (pairp(args)) {
      const _a = xaePvExpr(head(args), null);
      const _d = xaeT18WalkClsDflts(
        tail(args),
        ((e) => {
          return xaePvExpr(e, null);
        })
      );
      return xaePvClausesBodies(tail(args));
    } else {
      return xaePvExprs(args, null);
    }
  } else if (al_equal(hn, "recv-match")) {
    xaeT18WalkClsDflts(
      args,
      ((e) => {
        return xaePvExpr(e, null);
      })
    );
    return xaePvRecvClauses(args);
  } else if ((al_equal(hn, "if-some") || al_equal(hn, "when-some"))) {
    return xaeT18PvSome(hn, args);
  } else if ((al_equal(hn, "if-match") || al_equal(hn, "when-match"))) {
    return xaeT18PvIfmatch(hn, args);
  } else {
    return xaePvFormB(hn, args, istop);
  }
}

/** Recursively validates a single expression node for forbidden symbols and malformed special forms. */
export function xaePvExpr(e: unknown, istop: unknown): unknown {
  if (symbolp(e)) {
    if (((al_bool((e === null)) === null) && al_truthy(xaePvBadValSymP(al_str(e))))) {
      return xaePvForbid(al_str(e));
    } else {
      return true;
    }
  } else if ((pairp(e) === null)) {
    return true;
  } else if (symbolp(head(e))) {
    return xaePvForm(head(e), stringDowncase(al_str(head(e))), tail(e), istop);
  } else {
    return xaePvExprs(e, null);
  }
}

/** Entry point running full up-front compiler-parity program validation across top-level forms. */
export function xaePrevalidate(forms: unknown): unknown {
  return xaePvExprs(forms, true);
}

/**
 * Pre-macro internal-op scan (runs even when defmacro is present so unexpanded
 * defmacro bodies, discarded macro args, and def/def- __xam_* names are checked).
 * Walks a quasiquote list during the pre-macro internal-op scan.
 */
export function xaePviQqList(xs: unknown, depth: unknown): unknown {
  if (pairp(xs)) {
    const _a = xaePviQqWalk(head(xs), depth);
    return xaePviQqList(tail(xs), depth);
  } else if ((xs === null)) {
    return true;
  } else {
    return xaePviQqWalk(xs, depth);
  }
}

/** Walks a quasiquote vector during the pre-macro internal-op scan. */
export function xaePviQqVec(v: unknown, i: unknown, n: unknown, depth: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const _a = xaePviQqWalk(al_at(v, i), depth);
    return xaePviQqVec(v, al_wrap((i + 1n)), n, depth);
  }
}

/** Tracks quasiquote nesting depth during the pre-macro scan to check depth-0 unquote holes for forbidden ops. */
export function xaePviQqWalk(e: unknown, depth: unknown): unknown {
  if (vecp(e)) {
    return xaePviQqVec(e, 0n, al_len(e), depth);
  } else if ((pairp(e) === null)) {
    return true;
  } else {
    const hd = head(e);
    const tl = tail(e);
    if (symbolp(hd)) {
      const hn = stringDowncase(al_str(hd));
      if (((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) &&
        pairp(tl) &&
        (tail(tl) === null))) {
        if ((depth === 0n)) {
          return xaePviExpr(head(tl));
        } else {
          return xaePviQqWalk(head(tl), al_wrap((depth - 1n)));
        }
      } else if ((al_equal(hn, "quasiquote") && pairp(tl) && (tail(tl) === null))) {
        return xaePviQqWalk(head(tl), al_wrap((depth + 1n)));
      } else {
        const _a = xaePviQqWalk(hd, depth);
        return xaePviQqList(tl, depth);
      }
    } else {
      const _a = xaePviQqWalk(hd, depth);
      return xaePviQqList(tl, depth);
    }
  }
}

/** Checks let/par-let/let* bindings for forbidden __xa_/__xam_ symbols before macro expansion runs. */
export function xaePviLetBnds(bnds: unknown): unknown {
  if (pairp(bnds)) {
    const b = head(bnds);
    const _a = (pairp(b) ? (() => {
      const v = head(b);
      const _n = (symbolp(v) ? (al_truthy(xaePvBadBindP(al_str(v), true)) ? xaePvForbid(al_str(v)) : true) : ((pairp(v) && symbolp(head(v))) ? (() => {
        const _h = (al_truthy(xaePvBadBindP(al_str(head(v)), true)) ? xaePvForbid(al_str(head(v))) : true);
        return xaePvDeclList(tail(v));
      })() : (pairp(v) ? xaePvDecl(v) : true)));
      return xaePviList(tail(b));
    })() : ((symbolp(b) && al_truthy(xaePvBadBindP(al_str(b), true))) ? xaePvForbid(al_str(b)) : true));
    return xaePviLetBnds(tail(bnds));
  } else {
    return true;
  }
}

/** Runs the pre-macro internal-op scan across every form in a list. */
export function xaePviList(xs: unknown): unknown {
  if (pairp(xs)) {
    const _a = xaePviExpr(head(xs));
    return xaePviList(tail(xs));
  } else if ((xs === null)) {
    return true;
  } else {
    return xaePviExpr(xs);
  }
}

/** Rejects forbidden internal prefixes in defmacro parameter lists before macro registration. */
export function xaePviMacParams(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (symbolp(ps)) {
    const low = stringDowncase(al_str(ps));
    if ((al_truthy(xaePvXaPfxP(low)) ||
      al_truthy(xaeMacXamPfxP(low)) ||
      al_truthy(xaePvInternalOpP(low)))) {
      return xaePvForbid(al_str(ps));
    } else {
      return true;
    }
  } else if (pairp(ps)) {
    const _a = xaePviMacParams(head(ps));
    return xaePviMacParams(tail(ps));
  } else {
    return true;
  }
}

/** Rejects forbidden internal prefixes in def/defun parameter names, types, and refinement predicates pre-macro. */
export function xaePviDefParams(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (symbolp(ps)) {
    if (al_truthy(xaePvBadBindP(al_str(ps), null))) {
      return xaePvForbid(al_str(ps));
    } else {
      return true;
    }
  } else if (pairp(ps)) {
    const p = head(ps);
    const _a = (symbolp(p) ? (al_truthy(xaePvBadBindP(al_str(p), null)) ? xaePvForbid(al_str(p)) : true) : ((pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) ? (() => {
      const _n = (
        symbolp(head(p))
          ? (al_truthy(xaePvBadBindP(al_str(head(p)), null)) ? xaePvForbid(al_str(head(p))) : true)
          : xaePvDecl(head(p))
      );
      const _t = xaePvDecl(head(tail(p)));
      return xaePviList(tail(tail(p)));
    })() : (pairp(p) ? xaePvDecl(p) : true)));
    return xaePviDefParams(tail(ps));
  } else {
    return true;
  }
}

/** Pre-macro AST walker rejecting forbidden internal ops and malformed quote/quasiquote/vector literals even in unexpanded code. */
export function xaePviExpr(e: unknown): unknown {
  if (symbolp(e)) {
    if (((!(e === null)) && al_truthy(xaePvBadValSymP(al_str(e))))) {
      return xaePvForbid(al_str(e));
    } else {
      return true;
    }
  } else if ((!pairp(e))) {
    return true;
  } else if (symbolp(head(e))) {
    const hd = head(e);
    const hn = stringDowncase(al_str(hd));
    const tl = tail(e);
    if (al_equal(hn, "quote")) {
      if ((pairp(tl) && (tail(tl) === null))) {
        return true;
      } else {
        return xaeRaise("Malformed quote: expects 1 argument");
      }
    } else if (al_equal(hn, "__xa_vec_lit")) {
      if ((xaePvPlen(tl, 0n) < 0n)) {
        return xaeRaise("Malformed vector literal: improper argument list");
      } else {
        return true;
      }
    } else if (al_equal(hn, "quasiquote")) {
      if ((pairp(tl) && (tail(tl) === null))) {
        return xaePviQqWalk(head(tl), 0n);
      } else {
        return xaeRaise("quasiquote expects 1 arg");
      }
    } else if (al_truthy(xaePvBadOpHeadP(hn))) {
      return xaePvForbid(al_str(hd));
    } else if ((al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*"))) {
      if (pairp(tl)) {
        const _a = xaePviLetBnds(head(tl));
        return xaePviList(tail(tl));
      } else {
        return xaePviList(tl);
      }
    } else if (al_equal(hn, "defmacro")) {
      const _n = (
        (pairp(tl) && symbolp(head(tl)) && al_truthy(xaePvBadBindP(al_str(head(tl)), null)))
          ? xaePvForbid(al_str(head(tl)))
          : true
      );
      if ((pairp(tl) && pairp(tail(tl)))) {
        const _p = xaePviMacParams(head(tail(tl)));
        return xaePviList(tail(tail(tl)));
      } else {
        return xaePviList((pairp(tl) ? tail(tl) : tl));
      }
    } else if ((al_equal(hn, "def") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun-local"))) {
      const fn = (pairp(tl) ? xaeDefHdrName(head(tl)) : null);
      const _n = (
        ((!(fn === null)) && al_truthy(xaePvBadBindP(al_str(fn), null)))
          ? xaePvForbid(al_str(fn))
          : true
      );
      const _tp = ((pairp(tl) && pairp(head(tl))) ? xaePvDeclList(tail(head(tl))) : true);
      if ((pairp(tl) && pairp(tail(tl)))) {
        const _p = xaePviDefParams(head(tail(tl)));
        return xaePviList(tail(tail(tl)));
      } else {
        return xaePviList((pairp(tl) ? tail(tl) : tl));
      }
    } else {
      return xaePviList(tl);
    }
  } else {
    return xaePviList(e);
  }
}

/** Pre-macro internal-op scan for one top-level form, treating only top-level/module/progn `(type ...)` as declarations. */
export function xaePviTop(e: unknown): unknown {
  if ((pairp(e) && symbolp(head(e)))) {
    const hn = stringDowncase(al_str(head(e)));
    const tl = tail(e);
    if (al_equal(hn, "type")) {
      return xaePvDeclList(tl);
    } else if (al_equal(hn, "progn")) {
      return xaePviTopList(tl);
    } else if ((al_equal(hn, "module") && pairp(tl))) {
      return xaePviTopList(tail(tl));
    } else {
      return xaePviExpr(e);
    }
  } else {
    return xaePviExpr(e);
  }
}

/** Runs the top-level pre-macro internal-op scan across a sequence of top-level forms. */
export function xaePviTopList(xs: unknown): unknown {
  if (pairp(xs)) {
    const _a = xaePviTop(head(xs));
    return xaePviTopList(tail(xs));
  } else if ((xs === null)) {
    return true;
  } else {
    return xaePviExpr(xs);
  }
}

/** Entry point running the pre-macro internal-op scan over a raw program before defmacro expansion. */
export function xaePviForms(forms: unknown): unknown {
  return xaePviTopList(forms);
}

/** Evaluates a sequence of top-level forms in order, threading genv and returning the final form's value. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalFormsLoop(forms: unknown, genv: unknown, last: unknown): unknown {
  if ((forms === null)) {
    return [last, genv];
  } else {
    const [v, ng] = xaeEval(head(forms), genv);
    return xaeEvalFormsLoop(tail(forms), ng, v);
  }
}

/** Adds one non-&rest parameter or binding symbol into a macro-shadowing lexical map. */
export function xaeMacBindOne(p: unknown, lex: unknown): unknown {
  const s = (pairp(p) ? head(p) : p);
  if ((symbolp(s) && (!(s === null)) && (!(al_eq(s, sym("&rest")))))) {
    return mapPut(lex, stringDowncase(al_str(s)), true);
  } else {
    return lex;
  }
}

/** Adds a proper or dotted parameter list into a macro-shadowing lexical map. */
export function xaeMacBindPs(ps: unknown, lex: unknown): unknown {
  if ((ps === null)) {
    return lex;
  } else if (pairp(ps)) {
    return xaeMacBindPs(tail(ps), xaeMacBindOne(head(ps), lex));
  } else {
    return xaeMacBindOne(ps, lex);
  }
}

/** Fast-path check testing whether a program (including inside modules) defines any defmacro. */
export function xaeHasDefmacroP(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) && symbolp(head(head(forms))))) {
    const hn = stringDowncase(al_str(head(head(forms))));
    if (al_equal(hn, "defmacro")) {
      return true;
    } else if ((al_equal(hn, "module") && pairp(tail(head(forms))) && pairp(tail(tail(head(forms)))))) {
      return al_or(xaeHasDefmacroP(tail(tail(head(forms)))), () => xaeHasDefmacroP(tail(forms)));
    } else {
      return xaeHasDefmacroP(tail(forms));
    }
  } else {
    return xaeHasDefmacroP(tail(forms));
  }
}

/** Detects !cap annotations on defmacro bodies so impure macros can be rejected. */
export function xaeMacCapSpecP(x: unknown): unknown {
  return al_or(xaeSymBangP(x), () => (pairp(x) ? xaeSymBangP(head(x)) : null));
}

/** Checks whether a symbol carries the reserved __xam_ internal macro-expander prefix. */
export function xaeMacXamPfxP(s: unknown): unknown {
  const low = stringDowncase(s);
  return (al_bool((al_len(low) >= 6n)) && al_equal(al_sub(low, 0n, 6n), "__xam_"));
}

/** Lists special forms, contract/proof keywords, and reserved prefixes that cannot be named by defmacro. */
export function xaeMacReservedP(hn: unknown): unknown {
  return (
    al_equal(hn, "nil") ||
    (
      al_equal(hn, "t") ||
      (
        al_equal(hn, "quote") ||
        (
          al_equal(hn, "quasiquote") ||
          (
            al_equal(hn, "unquote") ||
            (
              al_equal(hn, "unquote-splicing") ||
              (
                al_equal(hn, "if") ||
                (
                  al_equal(hn, "cond") ||
                  (
                    al_equal(hn, "case") ||
                    (
                      al_equal(hn, "match") ||
                      (
                        al_equal(hn, "recv-match") ||
                        (
                          al_equal(hn, "if-some") ||
                          (
                            al_equal(hn, "when-some") ||
                            (
                              al_equal(hn, "if-match") ||
                              (
                                al_equal(hn, "when-match") ||
                                (
                                  al_equal(hn, "let") ||
                                  (
                                    al_equal(hn, "let*") ||
                                    (
                                      al_equal(hn, "par-let") ||
                                      (
                                        al_equal(hn, "mv-let") ||
                                        (
                                          al_equal(hn, "bind") ||
                                          (
                                            al_equal(hn, "lambda") ||
                                            (
                                              al_equal(hn, "progn") ||
                                              (
                                                al_equal(hn, "and") ||
                                                (
                                                  al_equal(hn, "or") ||
                                                  (
                                                    al_equal(hn, "def") ||
                                                    (
                                                      al_equal(hn, "defun") ||
                                                      (
                                                        al_equal(hn, "def-") ||
                                                        (
                                                          al_equal(hn, "defun-local") ||
                                                          (
                                                            al_equal(hn, "defmacro") ||
                                                            (
                                                              al_equal(hn, "struct") ||
                                                              (
                                                                al_equal(hn, "defstruct") ||
                                                                (
                                                                  al_equal(hn, "data") ||
                                                                  (
                                                                    al_equal(hn, "newtype") ||
                                                                    (
                                                                      al_equal(hn, "type") ||
                                                                      (
                                                                        al_equal(hn, "trait") ||
                                                                        (
                                                                          al_equal(hn, "impl") ||
                                                                          (
                                                                            al_equal(hn, "pack-dyn") ||
                                                                            (
                                                                              al_equal(hn, "module") ||
                                                                              (
                                                                                al_equal(hn, "import") ||
                                                                                (
                                                                                  al_equal(hn, "export") ||
                                                                                  (
                                                                                    al_equal(hn, "law") ||
                                                                                    (
                                                                                      al_equal(hn, "bidi-law") ||
                                                                                      (
                                                                                        al_equal(hn, "verify-theorem") ||
                                                                                        (
                                                                                          al_equal(hn, "requires") ||
                                                                                          (
                                                                                            al_equal(hn, "ensures") ||
                                                                                            (
                                                                                              al_equal(hn, "decreases") ||
                                                                                              (
                                                                                                al_equal(hn, "setq") ||
                                                                                                (
                                                                                                  al_equal(hn, "defvar") ||
                                                                                                  (
                                                                                                    al_equal(hn, "while") ||
                                                                                                    (
                                                                                                      al_equal(hn, "with-arena") ||
                                                                                                      (
                                                                                                        al_equal(hn, "catch-return") ||
                                                                                                        (
                                                                                                          al_equal(hn, "return-val") ||
                                                                                                          (
                                                                                                            al_equal(hn, "values") ||
                                                                                                            (
                                                                                                              al_equal(hn, "future") ||
                                                                                                              (
                                                                                                                al_equal(hn, "map") ||
                                                                                                                (
                                                                                                                  al_equal(hn, "->>") ||
                                                                                                                  (
                                                                                                                    (al_bool((al_len(hn) >= 5n)) && al_equal(al_sub(hn, 0n, 5n), "__xa_")) ||
                                                                                                                    (
                                                                                                                      (al_bool((al_len(hn) >= 6n)) && al_equal(al_sub(hn, 0n, 6n), "__xam_")) ||
                                                                                                                      (
                                                                                                                        (al_bool((al_len(hn) >= 7n)) && al_equal(al_sub(hn, 0n, 7n), "xa-std-")) ||
                                                                                                                        (al_bool((al_len(hn) >= 8n)) && al_equal(al_sub(hn, 0n, 8n), "xa-pvec-"))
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
          )
        )
      )
    )
  );
}

/** Parses the numeric expansion id out of a __mg_<id>_... gensym name (bounded 61-bit fixnum), returning -1 if malformed or overflow. */
export function xaeMacMgidLoop(s: string, i: bigint, n: bigint, acc: bigint): bigint {
  if ((i >= n)) {
    return -1n;
  } else {
    const c = al_at(s, i);
    if ((c === 95n)) {
      if ((i > 5n)) {
        return acc;
      } else {
        return -1n;
      }
    } else if (((c >= 48n) && (c <= 57n))) {
      const d = al_wrap((c - 48n));
      if (((acc > 115292150460684697n) || ((acc === 115292150460684697n) && (d > 5n)))) {
        return -1n;
      } else {
        return xaeMacMgidLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + d)));
      }
    } else {
      return -1n;
    }
  }
}

/** Collects all __mg_<id>_... gensym symbols passed into a macro via its arguments as legitimate pass-throughs. */
export function xaeMacMgCollect(stk: readonly unknown[], am: XaeStrSet): XaeStrSet {
  if ((stk === null)) {
    return am;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      const s = stringDowncase(al_str(x));
      if (((al_len(s) >= 7n) &&
        al_equal(al_sub(s, 0n, 5n), "__mg_") &&
        (xaeMacMgidLoop(s, 5n, al_len(s), 0n) >= 0n))) {
        return xaeMacMgCollect(rem, mapPut(am, s, true));
      } else {
        return xaeMacMgCollect(rem, am);
      }
    } else if (pairp(x)) {
      return xaeMacMgCollect(cons(head(x), cons(tail(x), rem)), am);
    } else if (vecp(x)) {
      return xaeMacMgCollect(xaePushVecWork(x, al_wrap((al_len(x) - 1n)), rem), am);
    } else {
      return xaeMacMgCollect(rem, am);
    }
  }
}

/**
 * Macro output may only contain gensym-prefixed (__mg_<id>_...) symbols that this expansion generated itself
 * (id == its own expansion id) or that were handed to it in its arguments; anything else is a forged name.
 * Inserts a list of allowed keys into a membership set map.
 */
export function xaeMacIdsPut<K>(ids: readonly K[], am: ReadonlyMap<K, boolean>): ReadonlyMap<K, boolean> {
  if ((ids === null)) {
    return am;
  } else {
    return xaeMacIdsPut(tail(ids), mapPut(am, head(ids), true));
  }
}

/** a name derived from a received/defined gensym: the full name followed by a suffix whose first character is not alphanumeric */
export function xaeMacDerivedP(s: string, am: XaeStrSet, i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const c = al_at(s, i);
    return al_bool((!(((c >= 48n) && (c <= 57n)) || ((c >= 97n) && (c <= 122n)) || ((c >= 65n) && (c <= 90n)))));
  })())) {
    if (am.has(al_sub(s, 0n, i))) {
      return true;
    } else {
      return xaeMacDerivedP(s, am, al_wrap((i + 1n)), n);
    }
  } else {
    return xaeMacDerivedP(s, am, al_wrap((i + 1n)), n);
  }
}

/** Checks whether a lowercased symbol name already appears anywhere in a macro's call arguments (pass-through check). */
export function xaeMacSymInLoop(stk: readonly unknown[], target: string): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      if (al_equal(stringDowncase(al_str(x)), target)) {
        return true;
      } else {
        return xaeMacSymInLoop(rem, target);
      }
    } else if (pairp(x)) {
      return xaeMacSymInLoop(cons(head(x), cons(tail(x), rem)), target);
    } else if (al_truthy(xaeRawStructP(x))) {
      return xaeMacSymInLoop(cons(xaeRawStructInner(x), rem), target);
    } else if (vecp(x)) {
      return xaeMacSymInLoop(xaePushVecWork(x, al_wrap((al_len(x) - 1n)), rem), target);
    } else {
      return xaeMacSymInLoop(rem, target);
    }
  }
}

/**
 * Audits macro expansion output, rejecting emitted __xa_/__xam_ internals, another module's private symbols not passed
 * in args, forged/colliding __mg_ gensyms and values with no source syntax; returns the gensym map.
 */
export function xaeMacChkOutLoop(stk: readonly unknown[], args: unknown, mid: unknown, am: unknown, dids: XaeStrList, gm: ReadonlyMap<string, unknown>, privmap: XaeStrMap, macOwn: unknown): ReadonlyMap<string, unknown> {
  if ((stk === null)) {
    return gm;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      const s = stringDowncase(al_str(x));
      if ((((al_len(s) >= 5n) && al_equal(al_sub(s, 0n, 5n), "__xa_")) ||
        ((al_len(s) >= 6n) && al_equal(al_sub(s, 0n, 6n), "__xam_")))) {
        return xaeRaise(("Macro output cannot emit internal symbol " + al_str(x)));
      } else if (((al_len(privmap) > 0n) &&
        al_truthy((() => {
          const pm = (privmap.get(s) ?? null);
          return (
            al_bool((!(pm === null))) &&
            (
              (al_bool((macOwn === null)) || al_bool((!(al_equal(pm, macOwn))))) &&
              al_bool((!(al_truthy(xaeMacSymInLoop([args], s)))))
            )
          );
        })()))) {
        const pm = (privmap.get(s) ?? null);
        return xaeRaise(("Module error: symbol " + al_sub(s, al_wrap((al_len(pm) + 1n)), al_len(s)) + " is not exported by module " + pm));
      } else if (((al_len(s) >= 7n) && al_equal(al_sub(s, 0n, 5n), "__mg_"))) {
        const id = xaeMacMgidLoop(s, 5n, al_len(s), 0n);
        if ((id < 0n)) {
          return xaeMacChkOutLoop(rem, args, mid, am, dids, gm, privmap, macOwn);
        } else if ((id === mid)) {
          return xaeMacChkOutLoop(rem, args, mid, am, dids, mapPut(gm, s, mid), privmap, macOwn);
        } else {
          const am2 = (numberp(am) ? xaeMacIdsPut(dids, xaeMacMgCollect([args], new Map())) : am);
          if (am2.has(s)) {
            return xaeMacChkOutLoop(rem, args, mid, am2, dids, gm, privmap, macOwn);
          } else if ((al_truthy(xaeMacDerivedP(s, am2, 7n, al_len(s))) &&
            al_truthy((() => {
              const ow = (gm.get(s) ?? null);
              return (al_bool((ow === null)) || al_equal(ow, mid));
            })()))) {
            return xaeMacChkOutLoop(rem, args, mid, am2, dids, mapPut(gm, s, mid), privmap, macOwn);
          } else {
            return xaeRaise(("Macro output cannot emit reserved gensym symbol " + al_str(x)));
          }
        }
      } else {
        return xaeMacChkOutLoop(rem, args, mid, am, dids, gm, privmap, macOwn);
      }
    } else if (pairp(x)) {
      if ((symbolp(head(x)) &&
        al_truthy((() => {
          const sh = stringDowncase(al_str(head(x)));
          return (al_equal(sh, "__xa_vec_lit") || al_bool((!(xaeShieldedBiAliasName(sh) === null))));
        })()))) {
        return xaeMacChkOutLoop(cons(tail(x), rem), args, mid, am, dids, gm, privmap, macOwn);
      } else {
        return xaeMacChkOutLoop(cons(head(x), cons(tail(x), rem)), args, mid, am, dids, gm, privmap, macOwn);
      }
    } else if (al_truthy(xaeRawStructP(x))) {
      return xaeMacChkOutLoop(cons(xaeRawStructInner(x), rem), args, mid, am, dids, gm, privmap, macOwn);
    } else if (vecp(x)) {
      return xaeMacChkOutLoop(xaePushVecWork(x, al_wrap((al_len(x) - 1n)), rem), args, mid, am, dids, gm, privmap, macOwn);
    } else if (((x === null) || numberp(x) || f64p(x) || stringp(x))) {
      return xaeMacChkOutLoop(rem, args, mid, am, dids, gm, privmap, macOwn);
    } else {
      return xaeRaise(("Macro output cannot contain a value with no source syntax: " + (al_truthy(xaeFuturep(x)) ? "#<future>" : formatSexp(x))));
    }
  }
}

/** Push each form of a proper or dotted list onto `stk` as `(in-progn . form)` for `xae-mac-chk-progn-defmacro`. */
export function xaeMacTagForms(xs: unknown, inPg: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaeMacTagForms(tail(xs), inPg, cons(cons(inPg, head(xs)), stk));
  } else if ((xs === null)) {
    return stk;
  } else {
    return cons(cons(inPg, xs), stk);
  }
}

/**
 * Splices every proper `progn` nested in forms the macro expander walks, as the compiler's walker splices each progn
 * it reaches (`__xam_tl`); only a top-level progn mentioning a macro of the current wave enters it (a user progn that
 * mentions none stays one top-level expression, see `xae-chk-top-progn-decls`).
 */
export function xaeMacFlatProgns(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else if ((al_equal(xaeTopHead(head(xs)), "progn") && al_truthy(xaeProperListP(head(xs))))) {
    return xaeMacFlatProgns(append(tail(head(xs)), tail(xs)), acc);
  } else {
    return xaeMacFlatProgns(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Top-level-only declaration heads: one directly inside a top-level progn that is no macro-expansion container is
 * compiled as a call of that unbound name (a top-level user function of the same name is called instead).
 */
export function xaePrognDeclHeadP(hn: string, defs: XaeStrSet): boolean {
  return (
    al_bool((!defs.has(hn))) &&
    (
      al_equal(hn, "def") ||
      (
        al_equal(hn, "def-") ||
        (
          al_equal(hn, "defun") ||
          (
            al_equal(hn, "defun-local") ||
            (
              al_equal(hn, "struct") ||
              (
                al_equal(hn, "defstruct") ||
                (
                  al_equal(hn, "data") ||
                  (
                    al_equal(hn, "type") ||
                    (al_equal(hn, "export") || (al_equal(hn, "extern-c") || al_equal(hn, "export-c")))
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

/** Names of the top-level definitions among `forms` (module-wrapped ones included), lowercased. */
export function xaeTopDefNames(forms: unknown, acc: XaeStrSet): XaeStrSet {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = xaeUnwrapModTop(head(forms));
    const nm = (
      (al_truthy(xaeImplDefHeadP((pairp(f) ? head(f) : null))) && pairp(tail(f)))
        ? xaeDefHdrName(head(tail(f)))
        : null
    );
    return xaeTopDefNames(tail(forms), ((symbolp(nm) && (!(nm === null))) ? mapPut(acc, stringDowncase(al_str(nm)), true) : acc));
  }
}

/**
 * Rejects a declaration inside a user-written top-level or module-level `(progn ...)` left after macro expansion. The
 * compiler splices a progn only when its macro expander walks it (it mentions a macro); any other progn is one
 * top-level expression, so `(progn (def f () 1))` fails with `Unbound variable: def` instead of defining `f`.
 */
export function xaeChkTopPrognDecls(forms: unknown, defs: XaeStrSet): boolean {
  if ((!pairp(forms))) {
    return true;
  } else {
    const f = xaeUnwrapModTop(head(forms));
    if ((al_equal(xaeTopHead(f), "progn") && al_truthy(xaeProperListP(f)))) {
      xaeChkPrognBody(tail(f), defs);
    } else {
      true;
    }
    return xaeChkTopPrognDecls(tail(forms), defs);
  }
}

/** Walks the elements of a non-spliced progn, nested progns included, for a top-level-only declaration head. */
export function xaeChkPrognBody(xs: unknown, defs: XaeStrSet): boolean {
  if ((!pairp(xs))) {
    return true;
  } else {
    const x = head(xs);
    const hn = xaeTopHead(x);
    if ((al_equal(hn, "progn") && al_truthy(xaeProperListP(x)))) {
      return xaeChkPrognBody(append(tail(x), tail(xs)), defs);
    } else if (al_truthy(xaePrognDeclHeadP(hn, defs))) {
      return xaeRaise(("Unbound variable: " + hn));
    } else {
      return xaeChkPrognBody(tail(xs), defs);
    }
  }
}

/**
 * Rejects a user `defmacro`, `trait`, or `impl` inside a top-level or module-level `(progn ...)` with the compiler's
 * diagnostic (`xa-umac-chk-progn-defmacro-loop`); macro-emitted progns are spliced and collected later.
 */
export function xaeMacChkPrognDefmacro(stk: unknown): unknown {
  if ((!pairp(stk))) {
    return true;
  } else {
    const it = head(stk);
    const f = tail(it);
    const rem = tail(stk);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_truthy(head(it)) && al_equal(hn, "defmacro"))) {
        return xaeRaise(("defmacro must be a top-level form, not inside (progn ...): " + formatSexp(head(tail(f)))));
      } else if ((al_truthy(head(it)) && (al_equal(hn, "trait") || al_equal(hn, "impl")))) {
        return xaeRaise(("Trait error: " + hn + " must be a top-level form, not inside (progn ...)"));
      } else if ((al_equal(hn, "module") && pairp(tail(tail(f))))) {
        return xaeMacChkPrognDefmacro(xaeMacTagForms(tail(tail(f)), head(it), rem));
      } else if (al_equal(hn, "progn")) {
        return xaeMacChkPrognDefmacro(xaeMacTagForms(tail(f), true, rem));
      } else {
        return xaeMacChkPrognDefmacro(rem);
      }
    } else {
      return xaeMacChkPrognDefmacro(rem);
    }
  }
}

/** Verifies user source code contains no forbidden __xam_ internal macro symbols. */
export function xaeMacChkNoXam(stk: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      if (al_truthy(xaeMacXamPfxP(al_str(x)))) {
        return xaeRaise(("Forbidden internal macro symbol in user code: " + al_str(x)));
      } else {
        return xaeMacChkNoXam(rem);
      }
    } else if (pairp(x)) {
      return xaeMacChkNoXam(cons(head(x), cons(tail(x), rem)));
    } else if (vecp(x)) {
      return xaeMacChkNoXam(xaePushVecWork(x, al_wrap((al_len(x) - 1n)), rem));
    } else {
      return xaeMacChkNoXam(rem);
    }
  }
}

/** Parses defmacro fixed and &rest/dotted parameters, rejecting reserved, internal, and duplicate names. */
export function xaeMacParseParams(ps: unknown, seen: unknown, fixed: unknown, mname: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(fixed), null);
  } else if (symbolp(ps)) {
    const pn = stringDowncase(al_str(ps));
    if ((al_equal(pn, "nil") ||
      al_equal(pn, "t") ||
      al_equal(pn, "&rest") ||
      al_truthy(xaeMacXamPfxP(pn)) ||
      al_truthy(xaePvBadBindP(pn, null)))) {
      return xaeRaise(("Invalid defmacro rest parameter in " + mname));
    } else if (seen.has(pn)) {
      return xaeRaise(("Duplicate defmacro parameter " + pn + " in " + mname));
    } else {
      return cons(reverse(fixed), ps);
    }
  } else if (pairp(ps)) {
    const p = head(ps);
    const tl = tail(ps);
    if (((symbolp(p) === null) || (p === null) || al_eq(p, true))) {
      return xaeRaise(("Invalid defmacro parameter in " + mname));
    } else {
      const pn = stringDowncase(al_str(p));
      if (al_equal(pn, "&rest")) {
        if (((!pairp(tl)) ||
          (!(tail(tl) === null)) ||
          (!symbolp(head(tl))) ||
          (head(tl) === null) ||
          al_eq(head(tl), true))) {
          return xaeRaise(("Malformed &rest parameter in defmacro " + mname));
        } else {
          const rn = stringDowncase(al_str(head(tl)));
          if ((al_equal(rn, "&rest") || al_truthy(xaeMacXamPfxP(rn)) || al_truthy(xaePvBadBindP(rn, null)))) {
            return xaeRaise(("Invalid &rest parameter name in defmacro " + mname));
          } else if (seen.has(rn)) {
            return xaeRaise(("Duplicate defmacro parameter " + rn + " in " + mname));
          } else {
            return cons(reverse(fixed), head(tl));
          }
        }
      } else if ((al_truthy(xaeMacXamPfxP(pn)) || al_truthy(xaePvBadBindP(pn, null)))) {
        return xaeRaise(("Invalid defmacro parameter " + pn + " in " + mname));
      } else if (seen.has(pn)) {
        return xaeRaise(("Duplicate defmacro parameter " + pn + " in " + mname));
      } else {
        return xaeMacParseParams(tl, mapPut(seen, pn, true), cons(p, fixed), mname);
      }
    }
  } else {
    return xaeRaise(("Malformed parameter list in defmacro " + mname));
  }
}

/** Rewrites auto-gensym foo# symbols inside quasiquoted vectors within a defmacro body. */
export function xaeMacRwGsVec(v: unknown, i: unknown, n: unknown, depth: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return vec(...reverse(acc));
  } else {
    return xaeMacRwGsVec(v, al_wrap((i + 1n)), n, depth, cons(xaeMacRwGs(al_at(v, i), true, depth), acc));
  }
}

/** Rewrites depth-0 quasiquoted foo# symbols into ,(sym (cat "__mg_" (str __xam_mid) "_foo")) hygiene forms. */
export function xaeMacRwGs(form: unknown, inQq: unknown, depth: unknown): unknown {
  if (symbolp(form)) {
    if ((al_truthy(inQq) && (depth === 0n))) {
      const st = al_str(form);
      const n = al_len(st);
      if (((n >= 2n) && (al_at(st, al_wrap((n - 1n))) === 35n))) {
        return [
          sym("unquote"),
          [
            sym("sym"),
            [sym("cat"), "__mg_", [sym("str"), sym("__xam_mid")], ("_" + al_sub(st, 0n, al_wrap((n - 1n))))]
          ]
        ];
      } else {
        return form;
      }
    } else {
      return form;
    }
  } else if (vecp(form)) {
    if (al_truthy(inQq)) {
      return xaeMacRwGsVec(form, 0n, al_len(form), depth, null);
    } else {
      return form;
    }
  } else if ((!pairp(form))) {
    return form;
  } else {
    const hd = head(form);
    const tl = tail(form);
    if ((!al_truthy(inQq))) {
      if ((symbolp(hd) &&
        al_truthy((() => {
          const hn = stringDowncase(al_str(hd));
          return (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"));
        })()))) {
        return form;
      } else if ((symbolp(hd) &&
        al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
        pairp(tl) &&
        (tail(tl) === null))) {
        return [hd, xaeMacRwGs(head(tl), true, 0n)];
      } else {
        return cons(xaeMacRwGs(hd, null, 0n), xaeMacRwGs(tl, null, 0n));
      }
    } else if ((symbolp(hd) &&
      al_truthy((() => {
        const hn = stringDowncase(al_str(hd));
        return (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"));
      })()) &&
      pairp(tl) &&
      (tail(tl) === null))) {
      if ((depth === 0n)) {
        return [hd, xaeMacRwGs(head(tl), null, 0n)];
      } else {
        return [hd, xaeMacRwGs(head(tl), true, al_wrap((depth - 1n)))];
      }
    } else if ((symbolp(hd) &&
      al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
      pairp(tl) &&
      (tail(tl) === null))) {
      return [hd, xaeMacRwGs(head(tl), true, al_wrap((depth + 1n)))];
    } else {
      return cons(xaeMacRwGs(hd, true, depth), xaeMacRwGs(tl, true, depth));
    }
  }
}

/** Parses the numeric expansion id from a __mg_<id>_... symbol (bounded 61-bit fixnum), returning -1 on overflow. */
export function xaeMacParseMgId(s: string, i: bigint, n: bigint, acc: bigint): bigint {
  return xaeMacMgidLoop(s, i, n, acc);
}

/** Collects all pre-existing __mg_<id>_... symbol names embedded in a defmacro's own definition body. */
export function xaeMacMgIds(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      const s = stringDowncase(al_str(x));
      const n = al_len(s);
      const v = (((n > 6n) && al_equal(al_sub(s, 0n, 5n), "__mg_")) ? xaeMacParseMgId(s, 5n, n, 0n) : -1n);
      return xaeMacMgIds(rem, ((v >= 0n) ? cons(s, acc) : acc));
    } else if (pairp(x)) {
      return xaeMacMgIds(cons(head(x), cons(tail(x), rem)), acc);
    } else if (vecp(x)) {
      return xaeMacMgIds(xaePushVecWork(x, al_wrap((al_len(x) - 1n)), rem), acc);
    } else {
      return xaeMacMgIds(rem, acc);
    }
  }
}

/** Finds the highest __mg_<id>_... expansion id already present in source so fresh gensym ids never collide. */
export function xaeMacMaxMg(stk: unknown, best: unknown): unknown {
  if ((stk === null)) {
    return best;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      const s = stringDowncase(al_str(x));
      const n = al_len(s);
      if (((n > 6n) && al_equal(al_sub(s, 0n, 5n), "__mg_"))) {
        const v = xaeMacParseMgId(s, 5n, n, 0n);
        return xaeMacMaxMg(rem, ((v > best) ? v : best));
      } else {
        return xaeMacMaxMg(rem, best);
      }
    } else if (pairp(x)) {
      return xaeMacMaxMg(cons(head(x), cons(tail(x), rem)), best);
    } else if (vecp(x)) {
      return xaeMacMaxMg(xaePushVecWork(x, al_wrap((al_len(x) - 1n)), rem), best);
    } else {
      return xaeMacMaxMg(rem, best);
    }
  }
}

/** Checks whether any depth-0 unquote hole inside a quasiquoted vector references a macro in mset. */
export function xaeMacUsesCodeQqVec(v: unknown, i: unknown, n: unknown, depth: unknown, mset: unknown, lex: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaeMacUsesCodeQq(al_at(v, i), depth, mset, lex))) {
    return true;
  } else {
    return xaeMacUsesCodeQqVec(v, al_wrap((i + 1n)), n, depth, mset, lex);
  }
}

/** Walks a quasiquote template to detect unshadowed macro references inside evaluated unquote holes. */
export function xaeMacUsesCodeQq(form: unknown, depth: unknown, mset: unknown, lex: unknown): unknown {
  if (vecp(form)) {
    return xaeMacUsesCodeQqVec(form, 0n, al_len(form), depth, mset, lex);
  } else if ((!pairp(form))) {
    return null;
  } else {
    const hd = head(form);
    const tl = tail(form);
    if ((symbolp(hd) &&
      al_truthy((() => {
        const hn = stringDowncase(al_str(hd));
        return (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"));
      })()) &&
      pairp(tl) &&
      (tail(tl) === null))) {
      if ((depth === 0n)) {
        return xaeMacUsesCode([cons(head(tl), lex)], mset);
      } else {
        return xaeMacUsesCodeQq(head(tl), al_wrap((depth - 1n)), mset, lex);
      }
    } else if ((symbolp(hd) &&
      al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
      pairp(tl) &&
      (tail(tl) === null))) {
      return xaeMacUsesCodeQq(head(tl), al_wrap((depth + 1n)), mset, lex);
    } else {
      return al_or(xaeMacUsesCodeQq(hd, depth, mset, lex), () => xaeMacUsesCodeQq(tl, depth, mset, lex));
    }
  }
}

/** Pushes each sub-expression paired with the current lexical map onto the macro-usage search work stack. */
export function xaeMacPushLex(xs: unknown, lex: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xaeMacPushLex(tail(xs), lex, cons(cons(head(xs), lex), stk));
  } else {
    return cons(cons(xs, lex), stk);
  }
}

/** Pushes let/let* /par-let initializers with appropriate shadowing maps onto the macro-usage work stack. */
export function xaeMacUsesLetBnds(bnds: unknown, lex: unknown, blex: unknown, isStar: unknown, stk: unknown): unknown {
  if ((!pairp(bnds))) {
    return cons(stk, blex);
  } else {
    const b = head(bnds);
    if ((pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null))) {
      return xaeMacUsesLetBnds(tail(bnds), lex, xaeMacBindOne(head(b), blex), isStar, cons(cons(head(tail(b)), (al_truthy(isStar) ? blex : lex)), stk));
    } else {
      const nb = (pairp(b) ? xaeMacBindOne(head(b), blex) : xaeMacBindOne(b, blex));
      return xaeMacUsesLetBnds(tail(bnds), lex, nb, isStar, stk);
    }
  }
}

/** Pushes case clause bodies (skipping literal keys) onto the macro-usage work stack. */
export function xaeMacUsesCaseCls(cls: unknown, lex: unknown, stk: unknown): unknown {
  if ((!pairp(cls))) {
    return stk;
  } else {
    const cl = head(cls);
    return xaeMacUsesCaseCls(tail(cls), lex, (pairp(cl) ? xaeMacPushLex(tail(cl), lex, stk) : stk));
  }
}

/** Pushes match/recv-match arm bodies (and :after timeouts) with pattern-bound shadowing onto the work stack. */
export function xaeMacUsesMatchCls(cls: unknown, isrecv: unknown, lex: unknown, stk: unknown): unknown {
  if ((!pairp(cls))) {
    return stk;
  } else {
    const cl = head(cls);
    if ((!pairp(cl))) {
      return xaeMacUsesMatchCls(tail(cls), isrecv, lex, stk);
    } else {
      const pat = head(cl);
      const crem = tail(cl);
      if ((al_truthy(isrecv) &&
        pairp(pat) &&
        symbolp(head(pat)) &&
        al_equal(stringDowncase(al_str(head(pat))), ":after") &&
        pairp(tail(pat)))) {
        return xaeMacUsesMatchCls(tail(cls), isrecv, lex, cons(cons(head(tail(pat)), lex), xaeMacPushLex(crem, lex, stk)));
      } else {
        const nlex = xaeMacClausePatLex(pat, lex);
        const s0 = xaeT18MacUsesPatDflts(pat, lex, stk);
        return xaeMacUsesMatchCls(tail(cls), isrecv, lex, xaeMacPushLex(crem, nlex, s0));
      }
    }
  }
}

/** Scope-aware check testing whether an AST contains any unshadowed reference to a macro in mset. */
export function xaeMacUsesCode(stk: unknown, mset: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const x = head(it);
    const lex = tail(it);
    if (symbolp(x)) {
      const sn = stringDowncase(al_str(x));
      if ((mset.has(sn) && (!lex.has(sn)))) {
        return true;
      } else {
        return xaeMacUsesCode(rem, mset);
      }
    } else if ((!pairp(x))) {
      return xaeMacUsesCode(rem, mset);
    } else if ((!symbolp(head(x)))) {
      return xaeMacUsesCode(xaeMacPushLex(x, lex, rem), mset);
    } else {
      const hd = head(x);
      const tl = tail(x);
      const hn = stringDowncase(al_str(head(x)));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaeMacUsesCode(rem, mset);
      } else if ((al_equal(hn, "quasiquote") && pairp(tl) && (tail(tl) === null))) {
        if (al_truthy(xaeMacUsesCodeQq(head(tl), 0n, mset, lex))) {
          return true;
        } else {
          return xaeMacUsesCode(rem, mset);
        }
      } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) && pairp(tl))) {
        const pr = xaeMacUsesLetBnds(head(tl), lex, lex, al_equal(hn, "let*"), rem);
        return xaeMacUsesCode(xaeMacPushLex(tail(tl), tail(pr), head(pr)), mset);
      } else if (((al_equal(hn, "mv-let") || al_equal(hn, "bind")) && pairp(tl) && pairp(tail(tl)))) {
        const nlex = xaeMacBindPs(head(tl), lex);
        return xaeMacUsesCode(cons(cons(head(tail(tl)), lex), xaeMacPushLex(tail(tail(tl)), nlex, rem)), mset);
      } else if ((al_equal(hn, "lambda") && pairp(tl))) {
        const after = tail(tl);
        const body = (
          (pairp(after) &&
            symbolp(head(after)) &&
            al_equal(stringDowncase(al_str(head(after))), "->") &&
            pairp(tail(after)))
            ? tail(tail(after))
            : after
        );
        return xaeMacUsesCode(xaeMacPushLex(body, xaeMacBindPs(head(tl), lex), rem), mset);
      } else if ((al_equal(hn, "case") && pairp(tl))) {
        return xaeMacUsesCode(cons(cons(head(tl), lex), xaeMacUsesCaseCls(tail(tl), lex, rem)), mset);
      } else if ((al_equal(hn, "match") && pairp(tl))) {
        return xaeMacUsesCode(cons(cons(head(tl), lex), xaeMacUsesMatchCls(tail(tl), null, lex, rem)), mset);
      } else if (al_equal(hn, "recv-match")) {
        return xaeMacUsesCode(xaeMacUsesMatchCls(tl, true, lex, rem), mset);
      } else if (((al_equal(hn, "if-some") || al_equal(hn, "when-some")) && pairp(tl))) {
        return xaeMacUsesCode(xaeT18MacUsesSome(hn, tl, lex, rem), mset);
      } else if (((al_equal(hn, "if-match") || al_equal(hn, "when-match")) &&
        pairp(tl) &&
        pairp(tail(tl)) &&
        pairp(tail(tail(tl))))) {
        return xaeMacUsesCode(xaeT18MacUsesIfmatch(hn, tl, lex, rem), mset);
      } else {
        return xaeMacUsesCode(cons(cons(hd, lex), xaeMacPushLex(tl, lex, rem)), mset);
      }
    }
  }
}

/** Fast syntactic pre-check testing whether any symbol in an AST matches a registered macro name. */
export function xaeMacUsesAny(stk: readonly unknown[], mset: XaeStrSet): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      if (mset.has(stringDowncase(al_str(x)))) {
        return true;
      } else {
        return xaeMacUsesAny(rem, mset);
      }
    } else if (pairp(x)) {
      return xaeMacUsesAny(cons(head(x), cons(tail(x), rem)), mset);
    } else if (vecp(x)) {
      return xaeMacUsesAny(xaePushVecWork(x, al_wrap((al_len(x) - 1n)), rem), mset);
    } else {
      return xaeMacUsesAny(rem, mset);
    }
  }
}

/** Pre-scans top-level defmacro forms to validate names, purity, uniqueness, and parameters before expansion. */
export function xaeMacCollectSet(forms: readonly unknown[], acc: XaeStrSet): XaeStrSet {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "defmacro"))) {
      if (((!al_truthy(xaeProperListP(f))) ||
        (xaeProperListLenLoop(f, 0n) < 4n) ||
        (!symbolp(head(tail(f)))))) {
        return xaeRaise("Malformed defmacro");
      } else {
        const mn = stringDowncase(al_str(head(tail(f))));
        const body = tail(tail(tail(f)));
        if (al_truthy(xaeMacReservedP(mn))) {
          return xaeRaise(("Cannot define defmacro with reserved name: " + mn));
        } else if (acc.has(mn)) {
          return xaeRaise(("Duplicate defmacro: " + mn));
        } else if ((pairp(tail(body)) && al_truthy(xaeMacCapSpecP(head(body))))) {
          return xaeRaise(("defmacro must be pure; capability annotations are not allowed on " + mn));
        } else {
          const _p = xaeMacParseParams(nth(2n, f), new Map(), null, mn);
          return xaeMacCollectSet(tail(forms), mapPut(acc, mn, true));
        }
      }
    } else {
      return xaeMacCollectSet(tail(forms), acc);
    }
  }
}

/** Binds macro call arguments to fixed parameters and an optional &rest parameter, raising on arity mismatch. */
export function xaeMacBindArgs(fixed: unknown, restSym: unknown, args: unknown, lenv: unknown, mname: unknown): unknown {
  if ((fixed === null)) {
    if ((restSym === null)) {
      if ((args === null)) {
        return lenv;
      } else {
        return xaeRaise(("Macro " + mname + " arity mismatch"));
      }
    } else {
      return cons(cons(restSym, args), lenv);
    }
  } else if ((!pairp(args))) {
    return xaeRaise(("Macro " + mname + " expects more arguments"));
  } else {
    return xaeMacBindArgs(tail(fixed), restSym, tail(args), cons(cons(head(fixed), head(args)), lenv), mname);
  }
}

/** Executes one defmacro invocation in the sandboxed macro env with a fresh __xam_mid and audits its output against gm. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacApply(mrec: unknown, args: unknown, mid: unknown, menv: unknown, gm: unknown): unknown {
  const mname = al_at(mrec, 0n);
  const fixed = al_at(mrec, 1n);
  const restSym = al_at(mrec, 2n);
  const body = al_at(mrec, 3n);
  const lenv0 = [cons(sym("__xam_mid"), mid)];
  const nargs = xaeProperListLenLoop(args, 0n);
  const nfix = xaeProperListLenLoop(fixed, 0n);
  const _arity = ((nargs < 0n) ? true : (((restSym === null) && (!(nargs === nfix))) ? xaeRaise(("Macro " + mname + " expects " + al_str(nfix) + " arg(s)")) : (((!(restSym === null)) && (nargs < nfix)) ? xaeRaise(("Macro " + mname + " expects at least " + al_str(nfix) + " arg(s)")) : true)));
  const lenv = xaeMacBindArgs(fixed, restSym, args, lenv0, mname);
  const [res, _ng] = xaeEvalNt(body, lenv, menv);
  const gm2 = xaeMacChkOutLoop([res], args, mid, 0n, al_vec_get_or(mrec, 4n, null), gm, al_vec_get_or(mrec, 5n, new Map()), al_vec_get_or(mrec, 6n, null));
  return [res, gm2];
}

/** Macro-expands a list of expressions left-to-right, preserving any improper tail for downstream validation. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacExpList(xs: unknown, mmap: unknown, lex: unknown, mid: unknown, tot: unknown, menv: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return [xaeRevAppendTail(acc, xs), mid, tot];
  } else {
    const [v, m1, t1] = xaeMacExpExpr(head(xs), mmap, lex, 0n, mid, tot, menv);
    return xaeMacExpList(tail(xs), mmap, lex, m1, t1, menv, cons(v, acc));
  }
}

/** Macro-expands unquote holes inside a quasiquoted vector literal. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacExpQqVec(v: unknown, i: unknown, n: unknown, depth: unknown, mmap: unknown, lex: unknown, mid: unknown, tot: unknown, menv: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [vec(...reverse(acc)), mid, tot];
  } else {
    const [ev, m1, t1] = xaeMacExpQq(al_at(v, i), depth, mmap, lex, mid, tot, menv);
    return xaeMacExpQqVec(v, al_wrap((i + 1n)), n, depth, mmap, lex, m1, t1, menv, cons(ev, acc));
  }
}

/** Macro-expands only depth-0 unquote/unquote-splicing holes inside quasiquote templates. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacExpQq(form: unknown, depth: unknown, mmap: unknown, lex: unknown, mid: unknown, tot: unknown, menv: unknown): unknown {
  if (vecp(form)) {
    return xaeMacExpQqVec(form, 0n, al_len(form), depth, mmap, lex, mid, tot, menv, null);
  } else if ((!pairp(form))) {
    return [form, mid, tot];
  } else {
    const hd = head(form);
    const tl = tail(form);
    if ((symbolp(hd) &&
      al_truthy((() => {
        const hn = stringDowncase(al_str(hd));
        return (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"));
      })()) &&
      pairp(tl) &&
      (tail(tl) === null))) {
      if ((depth === 0n)) {
        const [v, m1, t1] = xaeMacExpExpr(head(tl), mmap, lex, 0n, mid, tot, menv);
        return [[hd, v], m1, t1];
      } else {
        const [v, m1, t1] = xaeMacExpQq(head(tl), al_wrap((depth - 1n)), mmap, lex, mid, tot, menv);
        return [[hd, v], m1, t1];
      }
    } else if ((symbolp(hd) &&
      al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
      pairp(tl) &&
      (tail(tl) === null))) {
      const [v, m1, t1] = xaeMacExpQq(head(tl), al_wrap((depth + 1n)), mmap, lex, mid, tot, menv);
      return [[hd, v], m1, t1];
    } else {
      const [a, m1, t1] = xaeMacExpQq(hd, depth, mmap, lex, mid, tot, menv);
      const [d, m2, t2] = xaeMacExpQq(tl, depth, mmap, lex, m1, t1, menv);
      return [cons(a, d), m2, t2];
    }
  }
}

/** Macro-expands let/let* /par-let initializers while tracking shadowing and preserving any improper tail for validation. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacExpLetBnds(bnds: unknown, mmap: unknown, lex: unknown, blex: unknown, isStar: unknown, mid: unknown, tot: unknown, menv: unknown, acc: unknown): unknown {
  if ((!pairp(bnds))) {
    return [xaeRevAppendTail(acc, bnds), blex, mid, tot];
  } else {
    const b = head(bnds);
    if ((pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null))) {
      const [v, m1, t1] = xaeMacExpExpr(head(tail(b)), mmap, (al_truthy(isStar) ? blex : lex), 0n, mid, tot, menv);
      return xaeMacExpLetBnds(tail(bnds), mmap, lex, xaeMacBindOne(head(b), blex), isStar, m1, t1, menv, cons([head(b), v], acc));
    } else if ((pairp(b) && (tail(b) === null))) {
      return xaeMacExpLetBnds(tail(bnds), mmap, lex, xaeMacBindOne(head(b), blex), isStar, mid, tot, menv, cons(b, acc));
    } else if (symbolp(b)) {
      return xaeMacExpLetBnds(tail(bnds), mmap, lex, xaeMacBindOne(b, blex), isStar, mid, tot, menv, cons(b, acc));
    } else {
      return xaeMacExpLetBnds(tail(bnds), mmap, lex, blex, isStar, mid, tot, menv, cons(b, acc));
    }
  }
}

/** Macro-expands test and body forms across all clauses of a cond expression, preserving any improper tail. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacExpCond(cls: unknown, mmap: unknown, lex: unknown, mid: unknown, tot: unknown, menv: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return [xaeRevAppendTail(acc, cls), mid, tot];
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      const [ncl, m1, t1] = xaeMacExpList(cl, mmap, lex, mid, tot, menv, null);
      return xaeMacExpCond(tail(cls), mmap, lex, m1, t1, menv, cons(ncl, acc));
    } else {
      return xaeMacExpCond(tail(cls), mmap, lex, mid, tot, menv, cons(cl, acc));
    }
  }
}

/** Macro-expands body expressions of case clauses while leaving datum keys unexpanded and preserving improper tails. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacExpCase(cls: unknown, mmap: unknown, lex: unknown, mid: unknown, tot: unknown, menv: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return [xaeRevAppendTail(acc, cls), mid, tot];
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      const [nb, m1, t1] = xaeMacExpList(tail(cl), mmap, lex, mid, tot, menv, null);
      return xaeMacExpCase(tail(cls), mmap, lex, m1, t1, menv, cons(cons(head(cl), nb), acc));
    } else {
      return xaeMacExpCase(tail(cls), mmap, lex, mid, tot, menv, cons(cl, acc));
    }
  }
}

/** Pushes all elements (and dotted tail) of a pattern list onto the pattern-binder extraction stack. */
export function xaeMacPushAny(xs: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xaeMacPushAny(tail(xs), cons(head(xs), stk));
  } else {
    return cons(xs, stk);
  }
}

/**
 * Extracts pattern-bound variable names into the lexical map so macro calls shadowed by match vars are skipped; a
 * nested `else` binds like any name (a bare top-level `else` head is handled by `xae-mac-clause-pat-lex`).
 */
export function xaeMacPatLex(stk: unknown, lex: unknown): unknown {
  if ((stk === null)) {
    return lex;
  } else {
    const p = head(stk);
    const rem = tail(stk);
    if (((p === null) || al_eq(p, true) || numberp(p) || stringp(p))) {
      return xaeMacPatLex(rem, lex);
    } else if (symbolp(p)) {
      const s = stringDowncase(al_str(p));
      if (al_equal(s, "_")) {
        return xaeMacPatLex(rem, lex);
      } else {
        return xaeMacPatLex(rem, mapPut(lex, s, true));
      }
    } else if (pairp(p)) {
      if ((symbolp(head(p)) && (al_eq(head(p), sym("quote")) || al_eq(head(p), sym("__xa_vec_lit"))))) {
        return xaeMacPatLex(rem, lex);
      } else if (al_truthy(xaeT18TyPatP(p))) {
        return xaeMacPatLex((pairp(tail(p)) ? cons(head(tail(p)), rem) : rem), lex);
      } else if (al_truthy(xaeT18RecPatP(p))) {
        const it = xaeT18RecExtractItems(tail(p), null, null);
        return xaeMacPatLex(xaeMacPushAny(tail(it), rem), xaeT18AddBindersSet(head(it), lex));
      } else {
        return xaeMacPatLex(xaeMacPushAny(tail(p), rem), lex);
      }
    } else {
      return xaeMacPatLex(rem, lex);
    }
  }
}

/** Shadowing scope of one clause pattern: a bare top-level `else` catch-all binds nothing, mirroring the compiler. */
export function xaeMacClausePatLex(pat: unknown, lex: unknown): unknown {
  if ((symbolp(pat) && (!(pat === null)) && al_equal(stringDowncase(al_str(pat)), "else"))) {
    return lex;
  } else {
    return xaeMacPatLex([pat], lex);
  }
}

/** Macro-expands match/recv-match guards, bodies, and :after timeouts under per-arm scopes, preserving improper tails. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacExpMatch(cls: unknown, isrecv: unknown, mmap: unknown, lex: unknown, mid: unknown, tot: unknown, menv: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return [xaeRevAppendTail(acc, cls), mid, tot];
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && pairp(tail(cl))))) {
      return xaeMacExpMatch(tail(cls), isrecv, mmap, lex, mid, tot, menv, cons(cl, acc));
    } else {
      const pat = head(cl);
      const crem = tail(cl);
      if ((al_truthy(isrecv) &&
        pairp(pat) &&
        symbolp(head(pat)) &&
        al_equal(stringDowncase(al_str(head(pat))), ":after") &&
        pairp(tail(pat)))) {
        const [nt, m1, t1] = xaeMacExpExpr(head(tail(pat)), mmap, lex, 0n, mid, tot, menv);
        const [nb, m2, t2] = xaeMacExpList(crem, mmap, lex, m1, t1, menv, null);
        return xaeMacExpMatch(tail(cls), isrecv, mmap, lex, m2, t2, menv, cons(cons([head(pat), nt], nb), acc));
      } else {
        const [npat, m0, t0] = xaeT18MacExpPat(pat, mmap, lex, mid, tot, menv);
        const nlex = xaeMacClausePatLex(npat, lex);
        if ((symbolp(head(crem)) &&
          al_equal(stringDowncase(al_str(head(crem))), ":when") &&
          pairp(tail(crem)) &&
          pairp(tail(tail(crem))))) {
          const [ng, m1, t1] = xaeMacExpExpr(head(tail(crem)), mmap, nlex, 0n, m0, t0, menv);
          const [nb, m2, t2] = xaeMacExpList(tail(tail(crem)), mmap, nlex, m1, t1, menv, null);
          return xaeMacExpMatch(tail(cls), isrecv, mmap, lex, m2, t2, menv, cons(cons(npat, cons(head(crem), cons(ng, nb))), acc));
        } else {
          const [nb, m1, t1] = xaeMacExpList(crem, mmap, nlex, m0, t0, menv, null);
          return xaeMacExpMatch(tail(cls), isrecv, mmap, lex, m1, t1, menv, cons(cons(npat, nb), acc));
        }
      }
    }
  }
}

/** Macro-expands ->> pipeline steps, preserving any improper tail for downstream validation. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacExpTsteps(sts: unknown, mmap: unknown, lex: unknown, mid: unknown, tot: unknown, menv: unknown, acc: unknown): unknown {
  if ((!pairp(sts))) {
    return [xaeRevAppendTail(acc, sts), mid, tot];
  } else {
    const st = head(sts);
    if ((pairp(st) && symbolp(head(st)))) {
      const [na, m1, t1] = xaeMacExpList(tail(st), mmap, lex, mid, tot, menv, null);
      return xaeMacExpTsteps(tail(sts), mmap, lex, m1, t1, menv, cons(cons(head(st), na), acc));
    } else if ((pairp(st) && pairp(head(st)) && al_truthy(xaeProperListP(st)))) {
      const [ns, m1, t1] = xaeMacExpList(st, mmap, lex, mid, tot, menv, null);
      return xaeMacExpTsteps(tail(sts), mmap, lex, m1, t1, menv, cons(ns, acc));
    } else {
      return xaeMacExpTsteps(tail(sts), mmap, lex, mid, tot, menv, cons(st, acc));
    }
  }
}

/** Core recursive macro expander enforcing lexical shadowing, depth limit (256), and total count limit (200,000). */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacExpExpr(expr: unknown, mmap: unknown, lex: unknown, step: unknown, mid: unknown, tot: unknown, menv: unknown): unknown {
  if ((!pairp(expr))) {
    return [expr, mid, tot];
  } else if (((step === 0n) && (!(al_truthy(xaeMacUsesAny([expr], mmap)))))) {
    return [expr, mid, tot];
  } else if ((!al_truthy(xaeProperListP(expr)))) {
    if ((symbolp(head(expr)) &&
      al_truthy((() => {
        const hn = stringDowncase(al_str(head(expr)));
        return (al_bool(mmap.has(hn)) && al_bool((!lex.has(hn))));
      })()))) {
      return xaeRaise(("Malformed macro call: improper argument list in " + al_str(head(expr))));
    } else {
      return [expr, mid, tot];
    }
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((!symbolp(hd))) {
      return xaeMacExpList(expr, mmap, lex, mid, tot, menv, null);
    } else {
      const hn = stringDowncase(al_str(hd));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return [expr, mid, tot];
      } else if ((al_equal(hn, "quasiquote") && pairp(args) && (tail(args) === null))) {
        const [v, m1, t1] = xaeMacExpQq(head(args), 0n, mmap, lex, mid, tot, menv);
        return [[hd, v], m1, t1];
      } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) && pairp(args))) {
        const [nb, blex, m1, t1] = xaeMacExpLetBnds(head(args), mmap, lex, lex, al_equal(hn, "let*"), mid, tot, menv, null);
        const [nbody, m2, t2] = xaeMacExpList(tail(args), mmap, blex, m1, t1, menv, null);
        return [cons(hd, cons(nb, nbody)), m2, t2];
      } else if (((al_equal(hn, "bind") || al_equal(hn, "mv-let")) && pairp(args) && pairp(tail(args)))) {
        const [np, m1, t1] = xaeMacExpExpr(head(tail(args)), mmap, lex, 0n, mid, tot, menv);
        const [nbody, m2, t2] = xaeMacExpList(tail(tail(args)), mmap, xaeMacBindPs(head(args), lex), m1, t1, menv, null);
        return [cons(hd, cons(head(args), cons(np, nbody))), m2, t2];
      } else if ((al_equal(hn, "lambda") && pairp(args))) {
        const after = tail(args);
        const hasret = (
          pairp(after) &&
          (
            symbolp(head(after)) &&
            (al_equal(stringDowncase(al_str(head(after))), "->") && pairp(tail(after)))
          )
        );
        const nlex = xaeMacBindPs(head(args), lex);
        if (al_truthy(hasret)) {
          const [nbody, m1, t1] = xaeMacExpList(tail(tail(after)), mmap, nlex, mid, tot, menv, null);
          return [cons(hd, cons(head(args), cons(head(after), cons(head(tail(after)), nbody)))), m1, t1];
        } else {
          const [nbody, m1, t1] = xaeMacExpList(after, mmap, nlex, mid, tot, menv, null);
          return [cons(hd, cons(head(args), nbody)), m1, t1];
        }
      } else if (al_equal(hn, "cond")) {
        const [ncls, m1, t1] = xaeMacExpCond(args, mmap, lex, mid, tot, menv, null);
        return [cons(hd, ncls), m1, t1];
      } else if ((al_equal(hn, "case") && pairp(args))) {
        const [nk, m1, t1] = xaeMacExpExpr(head(args), mmap, lex, 0n, mid, tot, menv);
        const [ncls, m2, t2] = xaeMacExpCase(tail(args), mmap, lex, m1, t1, menv, null);
        return [cons(hd, cons(nk, ncls)), m2, t2];
      } else if ((al_equal(hn, "match") && pairp(args))) {
        const [ns, m1, t1] = xaeMacExpExpr(head(args), mmap, lex, 0n, mid, tot, menv);
        const [ncls, m2, t2] = xaeMacExpMatch(tail(args), null, mmap, lex, m1, t1, menv, null);
        return [cons(hd, cons(ns, ncls)), m2, t2];
      } else if (al_equal(hn, "recv-match")) {
        const [ncls, m1, t1] = xaeMacExpMatch(args, true, mmap, lex, mid, tot, menv, null);
        return [cons(hd, ncls), m1, t1];
      } else if (((al_equal(hn, "if-some") || al_equal(hn, "when-some")) && pairp(args))) {
        return xaeT18MacExpSome(hd, hn, args, mmap, lex, mid, tot, menv);
      } else if (((al_equal(hn, "if-match") || al_equal(hn, "when-match")) &&
        pairp(args) &&
        pairp(tail(args)) &&
        pairp(tail(tail(args))))) {
        return xaeT18MacExpIfmatch(hd, hn, args, mmap, lex, mid, tot, menv);
      } else if ((al_equal(hn, "->>") && pairp(args))) {
        const [nf, m1, t1] = xaeMacExpExpr(head(args), mmap, lex, 0n, mid, tot, menv);
        const [nsts, m2, t2] = xaeMacExpTsteps(tail(args), mmap, lex, m1, t1, menv, null);
        return [cons(hd, cons(nf, nsts)), m2, t2];
      } else if ((mmap.has(hn) && (!lex.has(hn)))) {
        if ((step >= 256n)) {
          return xaeRaise(("Macro expansion depth limit exceeded in " + hn));
        } else if ((head(tot) >= 200000n)) {
          return xaeRaise("Macro expansion count limit exceeded");
        } else {
          const [ex, gm2] = xaeMacApply((mmap.get(hn) ?? null), args, mid, menv, tail(tot));
          return xaeMacExpExpr(xaeMresOut(ex, (mmap.get(hn) ?? null), lex), mmap, lex, al_wrap((step + 1n)), (mid + 1n), cons(al_wrap((head(tot) + 1n)), gm2), menv);
        }
      } else {
        const [na, m1, t1] = xaeMacExpList(args, mmap, lex, mid, tot, menv, null);
        return [cons(hd, na), m1, t1];
      }
    }
  }
}

/**
 * Repeatedly expands a top-level macro call until its head is no longer a macro, enforcing depth/count limits; each
 * output of a macro of the module the call sits in resolves against `lex` (xae-mres-out).
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacExpTopMac(f: unknown, mmap: unknown, step: unknown, mid: unknown, tot: unknown, menv: unknown, lex: unknown): unknown {
  if ((pairp(f) && symbolp(head(f)) && mmap.has(stringDowncase(al_str(head(f)))))) {
    const hn = stringDowncase(al_str(head(f)));
    if ((!al_truthy(xaeProperListP(f)))) {
      return xaeRaise(("Malformed macro call in " + hn));
    } else if ((step >= 256n)) {
      return xaeRaise(("Macro expansion depth limit exceeded in " + hn));
    } else if ((head(tot) >= 200000n)) {
      return xaeRaise("Macro expansion count limit exceeded");
    } else {
      const [ex, gm2] = xaeMacApply((mmap.get(hn) ?? null), tail(f), mid, menv, tail(tot));
      return xaeMacExpTopMac(xaeMresOut(ex, (mmap.get(hn) ?? null), lex), mmap, al_wrap((step + 1n)), (mid + 1n), cons(al_wrap((head(tot) + 1n)), gm2), menv, lex);
    }
  } else {
    return [f, mid, tot];
  }
}

/** Macro-expands inline refinement predicates on typed (name type pred) parameters. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacExpParams(ps: unknown, mmap: unknown, lex: unknown, mid: unknown, tot: unknown, menv: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return [reverse(acc), mid, tot];
  } else {
    const p = head(ps);
    if ((pairp(p) && (xaeProperListLenLoop(p, 0n) === 3n))) {
      const [np, m1, t1] = xaeMacExpExpr(nth(2n, p), mmap, lex, 0n, mid, tot, menv);
      return xaeMacExpParams(tail(ps), mmap, lex, m1, t1, menv, cons([head(p), head(tail(p)), np], acc));
    } else {
      return xaeMacExpParams(tail(ps), mmap, lex, mid, tot, menv, cons(p, acc));
    }
  }
}

/** Re-wraps macro-expanded forms emitted inside a module body with __xa_mod_top ownership tags. */
export function xaeMacWrapMtopOnto(own: unknown, xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaeMacWrapMtopOnto(own, tail(xs), cons([sym("__xa_mod_top"), own, head(xs)], acc));
  }
}

/** Checks whether a 2-element return-type form (t0 p0) carries a refinement predicate eligible for macro expansion rather than a compound type constructor. */
export function xaeMacRetRefinementP(rawret: unknown): boolean {
  if ((pairp(rawret) && (xaeProperListLenLoop(rawret, 0n) === 2n) && pairp(head(tail(rawret))))) {
    const t0 = head(rawret);
    const p0 = head(tail(rawret));
    if ((symbolp(t0) && (!(t0 === null)))) {
      const ts = stringDowncase(al_str(t0));
      if ((al_equal(ts, "values") ||
        al_equal(ts, "fn") ||
        al_equal(ts, "function") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "?") ||
        al_equal(ts, "tuple"))) {
        return null;
      } else if ((al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "map") ||
        al_equal(ts, "!map") ||
        al_equal(ts, "pair") ||
        al_equal(ts, "future"))) {
        return al_or(xaeRetMentionsResultP(p0), () => xaeRetPredHeadP(p0));
      } else {
        return true;
      }
    } else {
      return true;
    }
  } else {
    return null;
  }
}

/**
 * Expands user macros inside every `def` member of an impl block (its parameters, return refinement and body),
 * leaving any other member for the impl validation to reject, as the compiler expands an impl method once Pass A
 * has lowered it to an ordinary definition.
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacExpImplMembers(ms: unknown, mmap: unknown, mid: unknown, tot: unknown, menv: unknown, acc: unknown, own: unknown, cmap: unknown): unknown {
  if ((!pairp(ms))) {
    return [reverse(acc), mid, tot];
  } else {
    const m = head(ms);
    if ((pairp(m) && al_truthy(xaeImplDefHeadP(head(m))))) {
      const [out, m1, t1] = xaeMacExpTopLoop([m], mmap, mid, tot, menv, null, own, cmap);
      return xaeMacExpImplMembers(tail(ms), mmap, m1, t1, menv, xaeRevAppend(out, acc), own, cmap);
    } else {
      return xaeMacExpImplMembers(tail(ms), mmap, mid, tot, menv, cons(m, acc), own, cmap);
    }
  }
}

/**
 * Expands top-level forms (splicing progn outputs, rejecting emitted modules and imports, and expanding defs/laws).
 * `own` names the module whose `__xa_mod_top` form is being expanded (nil elsewhere) and `cmap` is the wave's
 * resolution candidate map (xae-mres-cands): together they seed the module context of each definition and expression.
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacExpTopLoop(todo: unknown, mmap: unknown, mid: unknown, tot: unknown, menv: unknown, acc: unknown, own: unknown, cmap: unknown): unknown {
  if ((todo === null)) {
    return [reverse(acc), mid, tot];
  } else {
    const f = head(todo);
    const rem = tail(todo);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "module")) {
        return xaeRaise("Macro expansion cannot emit (module ...) declarations");
      } else if (al_equal(hn, "import")) {
        return xaeRaise("Macro expansion cannot emit (import ...) declarations");
      } else if (al_equal(hn, "defmacro")) {
        if ((pairp(tail(f)) && symbolp(head(tail(f))) && mmap.has(stringDowncase(al_str(head(tail(f))))))) {
          return xaeMacExpTopLoop(rem, mmap, mid, tot, menv, acc, own, cmap);
        } else if ((al_truthy(xaeMacUsesAny([f], mmap)) && (xaeProperListLenLoop(f, 0n) >= 4n))) {
          const mlex = xaeMacBindPs(nth(2n, f), new Map());
          const [nb, m1, t1] = xaeMacExpList(tail(tail(tail(f))), mmap, mlex, mid, tot, menv, null);
          return xaeMacExpTopLoop(rem, mmap, m1, t1, menv, cons(cons(head(f), cons(head(tail(f)), cons(nth(2n, f), nb))), acc), own, cmap);
        } else {
          return xaeMacExpTopLoop(rem, mmap, mid, tot, menv, cons(f, acc), own, cmap);
        }
      } else if (mmap.has(hn)) {
        const [ef, m1, t1] = xaeMacExpTopMac(f, mmap, 0n, mid, tot, menv, xaeMresCtx(own, cmap));
        if ((pairp(ef) &&
          symbolp(head(ef)) &&
          al_equal(stringDowncase(al_str(head(ef))), "progn") &&
          al_truthy(xaeProperListP(ef)))) {
          return xaeMacExpTopLoop(append(xaeMacFlatProgns(tail(ef), null), rem), mmap, m1, t1, menv, acc, own, cmap);
        } else {
          return xaeMacExpTopLoop(cons(ef, rem), mmap, m1, t1, menv, acc, own, cmap);
        }
      } else if ((al_equal(hn, "progn") && al_truthy(xaeProperListP(f)) && al_truthy(xaeMacUsesAny([f], mmap)))) {
        return xaeMacExpTopLoop(append(xaeMacFlatProgns(tail(f), null), rem), mmap, mid, tot, menv, acc, own, cmap);
      } else if (((al_equal(hn, "impl") || al_equal(hn, "trait")) &&
        al_truthy(xaeProperListP(f)) &&
        pairp(tail(f)) &&
        al_truthy(xaeMacUsesAny([f], mmap)))) {
        const [ms, m1, t1] = xaeMacExpImplMembers(tail(tail(f)), mmap, mid, tot, menv, null, own, cmap);
        return xaeMacExpTopLoop(rem, mmap, m1, t1, menv, cons(cons(head(f), cons(head(tail(f)), ms)), acc), own, cmap);
      } else if ((al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type") ||
        al_equal(hn, "export") ||
        al_equal(hn, "extern-c") ||
        al_equal(hn, "export-c") ||
        al_equal(hn, "trait") ||
        al_equal(hn, "impl"))) {
        return xaeMacExpTopLoop(rem, mmap, mid, tot, menv, cons(f, acc), own, cmap);
      } else if ((!(al_truthy(xaeMacUsesAny([f], mmap))))) {
        return xaeMacExpTopLoop(rem, mmap, mid, tot, menv, cons(f, acc), own, cmap);
      } else if ((al_equal(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0n) === 3n))) {
        const own2 = head(tail(f));
        const inn = nth(2n, f);
        const [eout, m1, t1] = xaeMacExpTopLoop([inn], mmap, mid, tot, menv, null, own2, cmap);
        return xaeMacExpTopLoop(rem, mmap, m1, t1, menv, xaeMacWrapMtopOnto(own2, eout, acc), own, cmap);
      } else if (((al_equal(hn, "law") || al_equal(hn, "bidi-law") || al_equal(hn, "verify-theorem")) &&
        (xaeProperListLenLoop(f, 0n) === 5n))) {
        const lex = xaeMacBindPs(nth(2n, f), xaeMresCtx(own, cmap));
        const [e1, m1, t1] = xaeMacExpExpr(nth(3n, f), mmap, lex, 0n, mid, tot, menv);
        const [e2, m2, t2] = xaeMacExpExpr(nth(4n, f), mmap, lex, 0n, m1, t1, menv);
        return xaeMacExpTopLoop(rem, mmap, m2, t2, menv, cons([head(f), head(tail(f)), nth(2n, f), e1, e2], acc), own, cmap);
      } else if (((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        pairp(tail(tail(tail(f)))))) {
        const ps = nth(2n, f);
        const lex = xaeMacBindPs(ps, xaeMresCtx(xaeMresDefMod(own, head(tail(f))), cmap));
        const after = tail(tail(tail(f)));
        const hasRet = (
          pairp(after) &&
          (
            symbolp(head(after)) &&
            (
              al_equal(stringDowncase(al_str(head(after))), "->") &&
              (pairp(tail(after)) && pairp(tail(tail(after))))
            )
          )
        );
        const after1 = (al_truthy(hasRet) ? tail(tail(after)) : after);
        const hasCap = (pairp(after1) ? (pairp(tail(after1)) ? xaeMacCapSpecP(head(after1)) : null) : null);
        const body = (al_truthy(hasCap) ? tail(after1) : after1);
        const [nps, m0, t0] = xaeMacExpParams(ps, mmap, lex, mid, tot, menv, null);
        const [nret, m1, t1] = (
  (al_truthy(hasRet) && al_truthy(xaeMacRetRefinementP(head(tail(after)))))
    ? (() => {
      const [rp, mr, tr] = xaeMacExpExpr(head(tail(head(tail(after)))), mmap, mapPut(lex, "result", true), 0n, m0, t0, menv);
      return [[head(head(tail(after))), rp], mr, tr];
    })()
    : [(al_truthy(hasRet) ? head(tail(after)) : null), m0, t0]
);
        const [nb, m2, t2] = xaeMacExpList(body, mmap, lex, m1, t1, menv, null);
        const wcap = (al_truthy(hasCap) ? cons(head(after1), nb) : nb);
        const wret = (al_truthy(hasRet) ? cons(head(after), cons(nret, wcap)) : wcap);
        const nf = cons(head(f), cons(head(tail(f)), cons(nps, wret)));
        return xaeMacExpTopLoop(rem, mmap, m2, t2, menv, cons(nf, acc), own, cmap);
      } else {
        const [ef, m1, t1] = xaeMacExpExpr(f, mmap, xaeMresCtx(own, cmap), 0n, mid, tot, menv);
        return xaeMacExpTopLoop(rem, mmap, m1, t1, menv, cons(ef, acc), own, cmap);
      }
    } else {
      return xaeMacExpTopLoop(rem, mmap, mid, tot, menv, cons(f, acc), own, cmap);
    }
  }
}

/** Checks whether a def/defun carries a capability annotation so impure helpers are excluded from the macro env. */
export function xaeMacDefHasCapP(f: unknown): unknown {
  const after = tail(tail(tail(f)));
  const hasRet = (
    pairp(after) &&
    (
      symbolp(head(after)) &&
      (
        al_equal(stringDowncase(al_str(head(after))), "->") &&
        (pairp(tail(after)) && pairp(tail(tail(after))))
      )
    )
  );
  const after1 = (al_truthy(hasRet) ? tail(tail(after)) : after);
  return (pairp(after1) ? (pairp(tail(after1)) ? xaeMacCapSpecP(head(after1)) : null) : null);
}

/** Single pass marking helper functions as blocked if they reference any currently blocked macro or helper. */
export function xaeMacBlockedPass(forms: unknown, blocked: unknown, changed: unknown): unknown {
  if ((forms === null)) {
    return cons(blocked, changed);
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)) && (!(xaeDefHdrName(head(tail(f))) === null)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        pairp(tail(tail(f))) &&
        pairp(tail(tail(tail(f)))))) {
        const nm = stringDowncase(al_str(xaeDefHdrName(head(tail(f)))));
        const hlex = xaeMacBindPs(nth(2n, f), new Map());
        if (((!blocked.has(nm)) &&
          al_truthy(xaeMacUsesCode(xaeMacPushLex(tail(tail(tail(f))), hlex, null), blocked)))) {
          return xaeMacBlockedPass(tail(forms), mapPut(blocked, nm, true), true);
        } else {
          return xaeMacBlockedPass(tail(forms), blocked, changed);
        }
      } else {
        return xaeMacBlockedPass(tail(forms), blocked, changed);
      }
    } else {
      return xaeMacBlockedPass(tail(forms), blocked, changed);
    }
  }
}

/** Computes the transitive closure of definitions depending on active macros so wave expansion orders dependencies. */
export function xaeMacBlockedClosure(forms: unknown, blocked: unknown): unknown {
  const r = xaeMacBlockedPass(forms, blocked, null);
  if (al_truthy(tail(r))) {
    return xaeMacBlockedClosure(forms, head(r));
  } else {
    return head(r);
  }
}

/** Evaluates a pure helper or type form into the sandboxed macro env, skipping forms that depend on unexpanded macro types. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacTryEval(f: unknown, menv: unknown): unknown {
  const res = (() => {
    try {
      const [_v, ng] = xaeEval(f, menv);
      return cons(xaeOkSentinel, ng);
    } catch (_rv) {
      return _rv;
    }
  })();
  if ((pairp(res) && al_eq(head(res), xaeOkSentinel))) {
    return tail(res);
  } else {
    return menv;
  }
}

/** Registers unblocked defmacros (consuming `mac:` authcounts and rejecting forged `/` macros) and evaluates pure helpers into the macro env. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacPrepWave(forms: unknown, blocked: unknown, menv: unknown, mmap: unknown, privmap: unknown, hasauth: unknown, authcounts: unknown): unknown {
  if ((forms === null)) {
    return [menv, mmap, authcounts];
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "defmacro")) {
        const mname = stringDowncase(al_str(head(tail(f))));
        const rawBody = tail(tail(tail(f)));
        const body0 = ((tail(rawBody) === null) ? head(rawBody) : cons(sym("progn"), rawBody));
        const mlex = xaeMacBindPs(nth(2n, f), new Map());
        if (al_truthy(xaeMacUsesCode([cons(body0, mlex)], blocked))) {
          return xaeMacPrepWave(tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts);
        } else {
          const _nx = xaeMacChkNoXam([f]);
          const ps = xaeMacParseParams(nth(2n, f), new Map(), null, mname);
          const body1 = xaeMacRwGs(body0, null, 0n);
          const own0 = xaeModPrivOfFn(mname);
          const mkey = (((!(own0 === null)) && al_truthy(hasauth)) ? ("mac:" + mname) : "");
          const hasMkey = (al_bool((al_len(mkey) > 0n)) && al_bool(authcounts.has(mkey)));
          const mcnt = (al_truthy(hasMkey) ? (authcounts.get(mkey) ?? null) : 0n);
          const _redef = (
            (al_truthy(hasMkey) && (mcnt <= 0n))
              ? xaeRaise(("Module error: identifier cannot contain '/': " + al_str(head(tail(f)))))
              : true
          );
          const macOwn = ((al_truthy(hasMkey) && (mcnt > 0n)) ? own0 : null);
          const ac2 = ((macOwn === null) ? authcounts : mapPut(authcounts, mkey, al_wrap((mcnt - 1n))));
          return xaeMacPrepWave(tail(forms), blocked, menv, mapPut(mmap, mname, [mname, head(ps), tail(ps), body1, xaeMacMgIds([body0], null), privmap, macOwn]), privmap, hasauth, ac2);
        }
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun-local"))) {
        const fnm = (pairp(tail(f)) ? xaeDefHdrName(head(tail(f))) : null);
        const nm = ((!(fnm === null)) ? stringDowncase(al_str(fnm)) : "");
        if ((al_truthy(xaeMacXamPfxP(nm)) ||
          al_truthy(xaeMacDefHasCapP(f)) ||
          (pairp(tail(tail(f))) &&
            pairp(tail(tail(tail(f)))) &&
            al_truthy(xaeMacUsesCode(xaeMacPushLex(tail(tail(tail(f))), xaeMacBindPs(nth(2n, f), new Map()), null), blocked))))) {
          return xaeMacPrepWave(tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts);
        } else {
          return xaeMacPrepWave(tail(forms), blocked, xaeMacTryEval(f, menv), mmap, privmap, hasauth, authcounts);
        }
      } else if ((al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type"))) {
        if (al_truthy(xaeMacUsesCode([cons(f, new Map())], blocked))) {
          return xaeMacPrepWave(tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts);
        } else {
          return xaeMacPrepWave(tail(forms), blocked, xaeMacTryEval(f, menv), mmap, privmap, hasauth, authcounts);
        }
      } else {
        return xaeMacPrepWave(tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts);
      }
    } else {
      return xaeMacPrepWave(tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts);
    }
  }
}

/** Rejects programs that define the same symbol as both a function and a defmacro. */
export function xaeMacChkFnClash(forms: unknown, mset: unknown): unknown {
  if ((!pairp(forms))) {
    return true;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)) && (!(xaeDefHdrName(head(tail(f))) === null)))) {
      const hn = stringDowncase(al_str(head(f)));
      const nm = stringDowncase(al_str(xaeDefHdrName(head(tail(f)))));
      if (((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        mset.has(nm))) {
        return xaeRaise(("Name defined as both a function and a macro: " + nm));
      } else {
        return xaeMacChkFnClash(tail(forms), mset);
      }
    } else {
      return xaeMacChkFnClash(tail(forms), mset);
    }
  }
}

/**
 * Iterates multi-wave macro expansion (up to 16 meta-passes), consuming `mac:` authcounts per wave, enforcing
 * per-expansion module privacy, and returning `(values final-forms remaining-authcounts)`.
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeMacRunWavesAcc(forms: unknown, startId: unknown, passNum: unknown, seenMacs: unknown, unqual: unknown, privmap: unknown, hasauth: unknown, authcounts: unknown): unknown {
  const seen2 = xaeTraitMacroNames(forms, seenMacs);
  const _tchk = (
    al_truthy(xaeHasTraitP(forms))
      ? (() => {
        if ((al_len(seen2) > 0n)) {
          xaeTraitChkMacros(forms, seen2);
        } else {
          true;
        }
        if ((al_len(unqual) > 0n)) {
          xaeTraitChkUnqualImports(forms, unqual);
        } else {
          true;
        }
        if ((al_len(unqual) > 0n)) {
          return xaeTraitChkUnqualNames(forms, unqual);
        } else {
          return true;
        }
      })()
      : true
  );
  if ((!al_truthy(xaeHasDefmacroP(forms)))) {
    return [forms, authcounts];
  } else if ((passNum >= 16n)) {
    return xaeRaise("Macro expansion meta-pass limit exceeded (max 16)");
  } else {
    const allMset = xaeMacCollectSet(forms, new Map());
    const _clash = xaeMacChkFnClash(forms, allMset);
    const blocked = xaeMacBlockedClosure(forms, allMset);
    const menv0 = xaeMakePureEnv();
    const menv1 = xaeGenvWithStructs(menv0, xaePrescanTypeDeclsSoft(forms, xaeGenvStructs(menv0)));
    const [menv, mmap, ac2] = xaeMacPrepWave(forms, blocked, menv1, new Map(), privmap, hasauth, authcounts);
    if ((al_len(mmap) === 0n)) {
      return xaeRaise("Macro dependency cycle: no defmacro can expand without another active defmacro");
    } else {
      const [nforms, nid, _tot] = xaeMacExpTopLoop(forms, mmap, startId, cons(0n, xaeMacMgCollect([forms], new Map())), menv, null, null, xaeMresCands(forms));
      return xaeMacRunWavesAcc(nforms, nid, al_wrap((passNum + 1n)), seen2, unqual, privmap, hasauth, ac2);
    }
  }
}

/**
 * Rejects a top-level `(export ...)` of a private module symbol (impl helpers and specializations included, through
 * `xae-mod-priv-hit`) with the compiler's `xa-mod-chk-export-priv` diagnostic.
 */
export function xaeModChkExportPriv(syms: unknown, privmap: XaeStrMap): boolean {
  if ((!pairp(syms))) {
    return true;
  } else if ((symbolp(head(syms)) &&
    (!(head(syms) === null)) &&
    (!(xaeModPrivHit(stringDowncase(al_str(head(syms))), privmap) === null)))) {
    return xaeRaise(("Module error: cannot export private module symbol " + al_str(head(syms))));
  } else {
    return xaeModChkExportPriv(tail(syms), privmap);
  }
}

/**
 * Normalize f64 literals in code position -> (quote <f64>) before macro expansion
 * (matching the compiler's xa-norm-vec-lits AST view while keeping vecp as vecp).
 * Iteratively scans an AST to check whether any f64 literal is present before running normalization.
 */
export function xaeNflHasF64(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    if (pairp(x)) {
      return xaeNflHasF64(cons(head(x), cons(tail(x), tail(stk))));
    } else if (vecp(x)) {
      return xaeNflHasF64(xaePushVecWork(x, al_wrap((al_len(x) - 1n)), tail(stk)));
    } else if (f64p(x)) {
      return true;
    } else {
      return xaeNflHasF64(tail(stk));
    }
  }
}

/** Pushes vector elements in index order paired with their normalization mode onto the iterative f64-literal stack. */
export function xaeNflPushVecElems(v: unknown, i: unknown, mode: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    return xaeNflPushVecElems(v, al_wrap((i - 1n)), mode, cons(cons(mode, al_at(v, i)), acc));
  }
}

/** Collects pair-chain elements in reverse order for iterative f64-literal AST traversal. */
export function xaeNflRevKids(x: unknown, acc: unknown): unknown {
  if (pairp(x)) {
    return xaeNflRevKids(tail(x), cons(head(x), acc));
  } else {
    return acc;
  }
}

/** Pushes reversed list children onto the f64-literal normalization stack with distinct modes for positions 0, 1, and >=2. */
export function xaeNflPk3(rev: unknown, i: unknown, ma: unknown, mb: unknown, mc: unknown, stk: unknown): unknown {
  if ((rev === null)) {
    return stk;
  } else {
    const m = ((i === 0n) ? ma : ((i === 1n) ? mb : mc));
    return xaeNflPk3(tail(rev), al_wrap((i - 1n)), ma, mb, mc, cons(cons(m, head(rev)), stk));
  }
}

/** Counts cons cells along the spine of a possibly improper list for iterative f64-literal reconstruction. */
export function xaeNflListLen(x: unknown, n: unknown): unknown {
  if (pairp(x)) {
    return xaeNflListLen(tail(x), al_wrap((n + 1n)));
  } else {
    return n;
  }
}

/** Returns the terminating tail (nil or dotted cdr) of a pair chain for f64-literal reconstruction. */
export function xaeNflListTail(x: unknown): unknown {
  if (pairp(x)) {
    return xaeNflListTail(tail(x));
  } else {
    return x;
  }
}

/** Pops n reconstructed child values from a value stack onto a target tail (list or dotted atom). */
export function xaeNflPopN(n: bigint, vals: readonly unknown[], acc: unknown): [unknown, unknown] {
  if ((n === 0n)) {
    return cons(acc, vals);
  } else {
    return xaeNflPopN(al_wrap((n - 1n)), tail(vals), cons(head(vals), acc));
  }
}

/** True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (for O(n) copy-on-write). */
export function xaeNflSameP(a: unknown, b: unknown): unknown {
  if (al_eq(a, b)) {
    return true;
  } else if ((pairp(a) && pairp(b) && al_eq(head(a), head(b)))) {
    return xaeNflSameP(tail(a), tail(b));
  } else {
    return null;
  }
}

/** True when rebuilt element list `xs` matches vector `v` from index `i` elementwise by `eq`. */
export function xaeNflVecSameP(xs: unknown, v: unknown, i: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else {
    return (al_eq(head(xs), al_at(v, i)) ? xaeNflVecSameP(tail(xs), v, al_wrap((i + 1n))) : null);
  }
}

/** Wraps an f64 literal as (quote x) in code position, leaves it bare in quoted data and quasiquote templates, and rejects it as a case key. */
export function xaeNflF64Atom(kind: unknown, x: unknown): unknown {
  if (((kind === 4n) || (kind >= 10n))) {
    return x;
  } else if ((kind === 6n)) {
    return xaeRaise("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)");
  } else {
    return [sym("quote"), x];
  }
}

/** Keeps case-key rejection mode and quasiquote nesting mode inside vectors while treating other vector contents as quoted data. */
export function xaeNflVecMode(kind: unknown): unknown {
  if ((kind === 6n)) {
    return kind;
  } else if ((kind >= 10n)) {
    return kind;
  } else {
    return 4n;
  }
}

/** Selects child traversal modes (code, quoted data, quasiquote template, case clause, case key) based on parent mode and head symbol. */
export function xaeNflModes(kind: unknown, hn: unknown): unknown {
  if ((kind === 4n)) {
    return [4n, 4n, 4n];
  } else if ((kind === 6n)) {
    return [6n, 6n, 6n];
  } else if ((kind === 5n)) {
    return [6n, 1n, 1n];
  } else if (al_equal(hn, "quote")) {
    return [1n, 4n, 4n];
  } else if (al_equal(hn, "quasiquote")) {
    return [1n, 10n, 10n];
  } else if (al_equal(hn, "case")) {
    return [1n, 1n, 5n];
  } else if (al_equal(hn, "__xa_vec_lit")) {
    return [4n, 4n, 4n];
  } else {
    return [1n, 1n, 1n];
  }
}

/**
 * Schedules child normalization for a pair inside a quasiquote template (kind >= 10), keeping __xa_vec_lit
 * elements at kind, stepping depth on 1-arg unquote/unquote-splicing/quasiquote, and walking ordinary pairs cons-by-cons.
 */
export function xaeNflVisitQqPair(kind: unknown, x: unknown, stk: unknown, vals: unknown): unknown {
  const hd = head(x);
  const tl = tail(x);
  const hn = (symbolp(hd) ? stringDowncase(al_str(hd)) : "");
  if (al_equal(hn, "__xa_vec_lit")) {
    const n = xaeNflListLen(x, 0n);
    const dtl = xaeNflListTail(x);
    const stk1 = (
      (!(dtl === null))
        ? cons(cons(kind, dtl), cons(cons(7n, cons(n, x)), stk))
        : cons(cons(2n, [n, null, x]), stk)
    );
    return xaeNflLoop(xaeNflPk3(xaeNflRevKids(x, null), al_wrap((n - 1n)), kind, kind, kind, stk1), vals);
  } else if (((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) &&
    pairp(tl) &&
    (tail(tl) === null))) {
    const nk = ((kind === 10n) ? 1n : al_wrap((kind - 1n)));
    return xaeNflLoop(cons(cons(1n, hd), cons(cons(nk, head(tl)), cons(cons(2n, [2n, null, x]), stk))), vals);
  } else if ((al_equal(hn, "quasiquote") && pairp(tl) && (tail(tl) === null))) {
    return xaeNflLoop(cons(cons(1n, hd), cons(cons(al_wrap((kind + 1n)), head(tl)), cons(cons(2n, [2n, null, x]), stk))), vals);
  } else {
    return xaeNflLoop(cons(cons(kind, hd), cons(cons(kind, tl), cons(cons(8n, x), stk))), vals);
  }
}

/** Expands a pair node into child work items and a reconstruction frame on the iterative f64-literal normalizer stack. */
export function xaeNflVisitPair(kind: unknown, x: unknown, stk: unknown, vals: unknown): unknown {
  if ((kind >= 10n)) {
    return xaeNflVisitQqPair(kind, x, stk, vals);
  } else {
    const n = xaeNflListLen(x, 0n);
    const tl = xaeNflListTail(x);
    const hn = (symbolp(head(x)) ? stringDowncase(al_str(head(x))) : "");
    const md = xaeNflModes(kind, hn);
    const stk1 = (
      ((!(tl === null)) && ((kind === 4n) || ((kind === 6n) && f64p(tl))))
        ? cons(cons(nth(2n, md), tl), cons(cons(7n, cons(n, x)), stk))
        : cons(cons(2n, [n, tl, x]), stk)
    );
    return xaeNflLoop(xaeNflPk3(xaeNflRevKids(x, null), al_wrap((n - 1n)), head(md), nth(1n, md), nth(2n, md), stk1), vals);
  }
}

/** Dispatches a single node (pair, vector, f64, or other atom) during iterative f64-literal normalization. */
export function xaeNflVisit(kind: unknown, x: unknown, stk: unknown, vals: unknown): unknown {
  if (pairp(x)) {
    return xaeNflVisitPair(kind, x, stk, vals);
  } else if (vecp(x)) {
    const n = al_len(x);
    return xaeNflLoop(xaeNflPushVecElems(x, al_wrap((n - 1n)), xaeNflVecMode(kind), cons(cons(3n, cons(n, x)), stk)), vals);
  } else if (f64p(x)) {
    return xaeNflLoop(stk, cons(xaeNflF64Atom(kind, x), vals));
  } else {
    return xaeNflLoop(stk, cons(x, vals));
  }
}

/**
 * Iterative stack machine normalizing code-position f64 literals to (quote <f64>) and rejecting float case keys,
 * reusing unchanged pairs and vectors by identity (`eq`) so shared datums never split.
 */
export function xaeNflLoop(stk: unknown, vals: unknown): unknown {
  if ((stk === null)) {
    return head(vals);
  } else {
    const fr = head(stk);
    const kind = head(fr);
    const x = tail(fr);
    if ((kind === 2n)) {
      const pr = xaeNflPopN(head(x), vals, nth(1n, x));
      return xaeNflLoop(tail(stk), cons((al_truthy(xaeNflSameP(head(pr), nth(2n, x))) ? nth(2n, x) : head(pr)), tail(pr)));
    } else if ((kind === 3n)) {
      const pr = xaeNflPopN(head(x), vals, null);
      return xaeNflLoop(tail(stk), cons((al_truthy(xaeNflVecSameP(head(pr), tail(x), 0n)) ? tail(x) : vec(...head(pr))), tail(pr)));
    } else if ((kind === 7n)) {
      const pr = xaeNflPopN(head(x), tail(vals), head(vals));
      return xaeNflLoop(tail(stk), cons((al_truthy(xaeNflSameP(head(pr), tail(x))) ? tail(x) : head(pr)), tail(pr)));
    } else if ((kind === 8n)) {
      const a = head(tail(vals));
      const d = head(vals);
      return xaeNflLoop(tail(stk), cons(((al_eq(a, head(x)) && al_eq(d, tail(x))) ? x : cons(a, d)), tail(tail(vals))));
    } else {
      return xaeNflVisit(kind, x, tail(stk), vals);
    }
  }
}

/** Fast-path entry normalizing code-position f64 literals only when the program actually contains an f64 value. */
export function xaeNormF64Lits(forms: unknown): unknown {
  if (al_truthy(xaeNflHasF64([forms]))) {
    return xaeNflLoop([cons(1n, forms)], null);
  } else {
    return forms;
  }
}

/** macro-time helper copies only serve the macro expansion: drop them from the expanded program */
export function xaeMhCopyFormP(f: unknown): unknown {
  const fnm = ((pairp(f) && symbolp(head(f)) && pairp(tail(f))) ? xaeDefHdrName(head(tail(f))) : null);
  return (
    (!(fnm === null))
      ? (
        al_truthy((() => {
          const hn = stringDowncase(al_str(head(f)));
          return (
            al_equal(hn, "def") ||
            (al_equal(hn, "defun") || (al_equal(hn, "def-") || al_equal(hn, "defun-local")))
          );
        })())
          ? al_bool((stringFind(stringDowncase(al_str(fnm)), "/__xa_mh_", 0n) >= 0n))
          : null
      )
      : null
  );
}

/** Strips temporary /__xa_mh_* macro-time helper copies out of the form list after macro expansion completes. */
export function xaeMhStripLoop(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else if (al_truthy(xaeMhCopyFormP(head(forms)))) {
    return xaeMhStripLoop(tail(forms), acc);
  } else {
    return xaeMhStripLoop(tail(forms), cons(head(forms), acc));
  }
}

