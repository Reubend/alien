// [Alien pure view (js) | 108 fns, 0 structs | 11 effectful]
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
function al_list_head_or(xs, d) { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
function al_div(a, b) { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Hygienic Result short-circuiting binders for (cons t val) / (cons nil err). */
// macro
function xaoLetOk(bnds, ...body) {
  if ((bnds === null)) {
    if ((body === null)) {
      return null;
    } else if ((tail(body) === null)) {
      return head(body);
    } else {
      return [sym("progn"), ...body];
    }
  } else {
    const b = head(bnds);
    return [sym("let"), [[sym("res#"), nth(1n, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], sym("res#"), [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xao-let-ok"), tail(bnds), ...body]]]];
  }
}

/** Hygienic Result short-circuiting binder that invokes a custom error handler on failure. */
// macro
function xaoLetOkOr(errFn, bnds, ...body) {
  if ((bnds === null)) {
    if ((body === null)) {
      return null;
    } else if ((tail(body) === null)) {
      return head(body);
    } else {
      return [sym("progn"), ...body];
    }
  } else {
    const b = head(bnds);
    return [sym("let"), [[sym("res#"), nth(1n, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], [errFn, [sym("cdr"), sym("res#")]], [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xao-let-ok-or"), errFn, tail(bnds), ...body]]]];
  }
}

/** Checked fixnum binary constant-folding helper (single-eval, zero capture). */
// macro
function xaoFoldFxBin(op, a, b) {
  return [sym("let"), [[sym("a#"), a], [sym("b#"), b]], [sym("if"), [sym("and"), [sym("xao-fixnum-fits"), sym("a#")], [sym("xao-fixnum-fits"), sym("b#")]], [sym("xao-fold-fixnum-result"), [op, sym("a#"), sym("b#")]], [sym("cons"), null, null]]];
}

/** Concise law builder: quotes name, vars, lhs, rhs, fwd-pure, bwd-pure. */
// macro
function xaoDefLaw(name, isBidi, vars, lhs, rhs, ...opts) {
  const fp = al_list_head_or(opts, null);
  const bp = ((pairp(opts) && pairp(tail(opts))) ? head(tail(opts)) : null);
  const fr = ((pairp(opts) && pairp(tail(opts)) && pairp(tail(tail(opts)))) ? nth(2n, opts) : null);
  const br = (
    (pairp(opts) && pairp(tail(opts)) && pairp(tail(tail(opts))) && pairp(tail(tail(tail(opts)))))
      ? nth(3n, opts)
      : null
  );
  return [sym("xao-make-law-ex"), [sym("quote"), name], isBidi, [sym("quote"), vars], [sym("quote"), lhs], [sym("quote"), rhs], [sym("quote"), fp], [sym("quote"), bp], fr, br];
}

/** Eager self-test runner (runs every form without short-circuiting) + kept check. */
// macro
function xaoAllPass(...forms) {
  if ((forms === null)) {
    return [sym("not"), null];
  } else if ((tail(forms) === null)) {
    return head(forms);
  } else {
    return [sym("let"), [[sym("ok#"), head(forms)], [sym("rest#"), [sym("xao-all-pass"), ...tail(forms)]]], [sym("and"), sym("ok#"), sym("rest#")]];
  }
}

/** Self-test helper asserting that an expression survives optimization unchanged. */
// macro
function xaoStKept(name, expr, laws) {
  return [sym("let"), [[sym("e#"), expr]], [sym("xao-st-check-opt"), name, sym("e#"), sym("e#"), laws]];
}

/**
 * Discovered pure macro (via alien-fmt --discover-macros)
 * Check that a form is a proper list of an exact length.
 */
// macro
function xaoListLenEq(xs, n) {
  return [sym("fx="), [sym("xao-proper-list-len"), xs], n];
}

/** List of strings. */
/** @typedef {readonly string[]} XaoStrList */

/** List of symbols. */
/** @typedef {readonly string[]} XaoSymList */

/** List of integer e-node / e-class IDs. */
/** @typedef {readonly bigint[]} XaoIntList */

/** List of rewrite guard requirements ((var . kind) pairs). */
/** @typedef {readonly [string, string][]} XaoReqList */

/** Set of string keys (type parameter scopes, seen theorem/binder names, visited module paths). */
/** @typedef {ReadonlyMap<string, boolean>} XaoStrSet */

/** Unique linear builder for string sets. */
/** @typedef {ReadonlyMap<string, boolean>} XaoUniqStrSet */

/** Set of symbol keys (built-in law names, relevant ops, impure functions, macro names). */
/** @typedef {ReadonlyMap<string, boolean>} XaoSymSet */

/** Unique linear builder for symbol sets. */
/** @typedef {ReadonlyMap<string, boolean>} XaoUniqSymSet */

/**
 * Lexical/top-level shadow set: key present means the name is not the builtin; value `t` marks a genuine value
 * binding, `'type` a struct/ADT type name that names no runtime value (referencing it traps).
 */
/** @typedef {ReadonlyMap<unknown, unknown>} XaoShadowSet */

/** Unique linear builder for lexical/top-level shadow sets (same `t` vs `'type` value convention). */
/** @typedef {ReadonlyMap<unknown, unknown>} XaoUniqShadowSet */

/** Set of integer node/class IDs (reduced markers, visited extraction classes). */
/** @typedef {ReadonlyMap<bigint, boolean>} XaoIntSet */

/** Unique linear builder for integer ID sets. */
/** @typedef {ReadonlyMap<bigint, boolean>} XaoUniqIntSet */

/** Union-find parent table mapping e-node/e-class IDs to parent IDs. */
/** @typedef {ReadonlyMap<bigint, bigint>} XaoIntMap */

/** Unique linear builder for union-find parent tables. */
/** @typedef {ReadonlyMap<bigint, bigint>} XaoUniqIntMap */

/** Substitution environment mapping pattern variable symbols to e-class/e-node IDs. */
/** @typedef {ReadonlyMap<string, bigint>} XaoSymIntMap */

/** Unique linear builder for pattern-variable-to-ID environments. */
/** @typedef {ReadonlyMap<string, bigint>} XaoUniqSymIntMap */

/** Symbol-keyed map to strings (Lean 4 certificate variable-to-term environment). */
/** @typedef {ReadonlyMap<string, string>} XaoSymStrMap */

/** Symbol-keyed map to arbitrary values (known int/fix/list var info, sexp substitution envs, pred envs). */
/** @typedef {ReadonlyMap<string, unknown>} XaoSymAnyMap */

/** Name-indexed map of compiled rewrite law vectors. */
/** @typedef {ReadonlyMap<string, readonly unknown[]>} XaoLawMap */

/** Unique linear builder for name-indexed law maps. */
/** @typedef {ReadonlyMap<string, readonly unknown[]>} XaoUniqLawMap */

/** E-graph raw node table mapping e-node IDs to node-data vectors. */
/** @typedef {ReadonlyMap<bigint, readonly unknown[]>} XaoRawTable */

/** E-graph hash-cons table mapping canonical e-nodes to canonical e-node IDs. */
/** @typedef {ReadonlyMap<unknown, bigint>} XaoHconsMap */

/** Unique linear builder for e-graph hash-cons tables. */
/** @typedef {ReadonlyMap<unknown, bigint>} XaoUniqHconsMap */

/** E-graph class membership table mapping root class IDs to member node ID lists. */
/** @typedef {ReadonlyMap<bigint, XaoIntList>} XaoClassMap */

/** Unique linear builder for e-graph class membership tables. */
/** @typedef {ReadonlyMap<bigint, XaoIntList>} XaoUniqClassMap */

/** Operator index mapping operator symbols to lists of canonical e-node IDs. */
/** @typedef {ReadonlyMap<string, XaoIntList>} XaoOpnidsMap */

/** Unique linear builder for operator-to-node-ID indices. */
/** @typedef {ReadonlyMap<string, XaoIntList>} XaoUniqOpnidsMap */

/** Operator index mapping operator symbols to lists of directed rewrite rule vectors. */
/** @typedef {ReadonlyMap<string, readonly (readonly unknown[])[]>} XaoOpRulesMap */

/** Sparse extraction costs for graphs too large for the packed table. */
/** @typedef {ReadonlyMap<bigint, [bigint, bigint]>} XaoSparseCosts */

/** Unique builder preserves the same cost and node tie-breaks beyond the packed capacity. */
/** @typedef {ReadonlyMap<bigint, [bigint, bigint]>} XaoUniqSparseCosts */

/** Proof-graph adjacency table mapping e-node IDs to incident edge records. */
/** @typedef {ReadonlyMap<bigint, readonly (readonly unknown[])[]>} XaoAdjMap */

/** Unique linear builder for proof-graph adjacency tables. */
/** @typedef {ReadonlyMap<bigint, readonly (readonly unknown[])[]>} XaoUniqAdjMap */

/** BFS parent table mapping visited e-node IDs to (parent-nid . (fwd-p . edge)) records. */
/** @typedef {ReadonlyMap<bigint, [bigint, [boolean, readonly unknown[]]]>} XaoBfsParMap */

/** Unique linear builder for BFS parent tables. */
/** @typedef {ReadonlyMap<bigint, [bigint, [boolean, readonly unknown[]]]>} XaoUniqBfsParMap */

/** Module export table mapping lowercased module names to exported shadow symbol sets. */
/** @typedef {ReadonlyMap<string, XaoShadowSet>} XaoModExports */

/** CLI options map keyed by option name strings. */
/** @typedef {ReadonlyMap<string, unknown>} XaoOptsMap */

/** Write text to stdout without duplicating a trailing newline. */
/** @param {string} s @caps !io */
function xaoWriteStdout(s) {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else if ((al_at(s, -1n) === 10n)) {
    return print(al_sub(s, 0n, al_wrap((n - 1n))));
  } else {
    return print(s);
  }
}

/** Write text to stderr, falling back to stdout if /dev/stderr is absent. */
/** @param {string} s @caps (!io !fs) */
function xaoWriteStderr(s) {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else if ((!(sysStat("/dev/stderr") === null))) {
    if ((al_at(s, -1n) === 10n)) {
      return printErr(al_sub(s, 0n, al_wrap((n - 1n))));
    } else {
      return printErr(s);
    }
  } else {
    return xaoWriteStdout(s);
  }
}

/** Report a fatal xa_opt CLI error to stderr and return exit code 1. */
/** @param {string} msg @caps (!io !fs) @returns {bigint} */
function xaoErr(msg) {
  xaoWriteStderr(("xa_opt: error: " + msg + "\n"));
  return 1n;
}

/** Tail-recursively prepend reversed list elements onto a tail (proper list or dotted atom) without stack growth. */
function xaoRevAppend(rxs, tail_2) {
  if ((rxs === null)) {
    return tail_2;
  } else {
    return xaoRevAppend(tail(rxs), cons(head(rxs), tail_2));
  }
}

/** Concatenate two proper lists in O(n) via tail-recursive reverse-append. */
/** @template A @param {readonly A[]} xs @param {readonly A[]} ys @returns {readonly A[]} */
function xaoAppendFast(xs, ys) {
  return xaoRevAppend(reverse(xs), ys);
}

/** Check that a value is a proper list whose every element satisfies a checked predicate. */
/** @param {((a0: unknown) => boolean)} pred @returns {boolean} */
function xaoProperListAllP(xs, pred) {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && al_truthy(pred(head(xs))))) {
    return xaoProperListAllP(tail(xs), pred);
  } else {
    return null;
  }
}

/** Tail-recursive proper-list length counter returning -1 on dotted lists. */
/** @param {bigint} acc @returns {bigint} */
function xaoProperListLenLoop(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else if (pairp(xs)) {
    return xaoProperListLenLoop(tail(xs), al_wrap((acc + 1n)));
  } else {
    return -1n;
  }
}

/** Return the length of a proper list, or -1 if the value is improper/dotted. */
/** @returns {bigint} */
function xaoProperListLen(xs) {
  return xaoProperListLenLoop(xs, 0n);
}

/** Return true if a value is a non-nil symbol. */
/** @returns {boolean} */
function xaoNonNilSymP(x) {
  return (symbolp(x) && al_bool((!(x === null))));
}

/** Verify that every element of a proper list is a symbol (used for law variable lists). */
/** @returns {boolean} */
function xaoAllSymbolsP(xs) {
  return xaoProperListAllP(xs, symbolp);
}

/** Return true if a symbol is a valid effect parameter (!e, not a builtin cap, !pure, unique base, or containing '/'). */
/** @returns {boolean} */
function xaoEparamSymP(x) {
  return (
    al_truthy(xaoNonNilSymP(x))
      ? (() => {
        const raw = al_str(x);
        return (
          (al_len(raw) > 1n)
            ? (
              (al_at(raw, 0n) === 33n)
                ? (
                  (!al_truthy(xaoStrHasSlash(raw)))
                    ? (() => {
                      const low = stringDowncase(al_sub(raw, 1n, al_len(raw)));
                      return (
                        al_bool((!al_truthy(xaoCapNameValidP(low)))) &&
                        (al_bool((!(al_equal(low, "pure")))) && al_bool((!al_truthy(xaoTypeFbipBaseP(low)))))
                      );
                    })()
                    : null
                )
                : null
            )
            : null
        );
      })()
      : null
  );
}

/**
 * Trait names name a Wave-T9C trait, never a builtin type, effect sigil or module-qualified symbol, so a constraint
 * naming one of those is malformed and must fail closed rather than silently type-check.
 */
/** @returns {boolean} */
function xaoTraitNameP(x) {
  return (
    al_truthy(xaoNonNilSymP(x))
      ? (() => {
        const low = stringDowncase(al_str(x));
        return (
          al_bool((al_len(low) > 0n)) &&
          (
            al_bool((!(al_at(low, 0n) === 33n))) &&
            (
              al_bool((!al_truthy(xaoStrHasSlash(low)))) &&
              al_bool((!al_truthy(xaoReservedTypeAliasNameP(low))))
            )
          )
        );
      })()
      : null
  );
}

/**
 * Validate every trait name in a constrained generic binder `(tyvar Trait1 Trait2 ...)`, rejecting
 * non-trait names and duplicate trait bounds on the same type variable.
 */
// local
/** @returns {boolean} */
function xaoTraitNamesValidLoop(xs, seen) {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if ((!al_truthy(xaoTraitNameP(head(xs))))) {
    return null;
  } else {
    const low = stringDowncase(al_str(head(xs)));
    if (seen.has(low)) {
      return null;
    } else {
      return xaoTraitNamesValidLoop(tail(xs), mapPut(seen, low, true));
    }
  }
}

/**
 * Recognize a Wave-T9C constrained generic binder `(tyvar Trait1 ...)` in a def header tail; empty or
 * 1-element lists, non-symbol members, builtin types in trait position, or duplicate trait bounds are rejected.
 */
/** @returns {boolean} */
function xaoFnHdrConstraintP(x) {
  return (
    pairp(x)
      ? (
        al_truthy(xaoProperListP(x))
          ? (
            pairp(tail(x))
              ? (al_truthy(xaoNonNilSymP(head(x))) ? xaoTraitNamesValidLoop(tail(x), new Map()) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Reduce a header-tail entry to the binder it introduces: the tyvar of a `(tyvar TraitName)` constraint, else itself. */
function xaoFnHdrParamBinder(p) {
  if (pairp(p)) {
    return head(p);
  } else {
    return p;
  }
}

/**
 * Validate generic type, constrained `(tyvar TraitName)`, and effect parameter symbols in a function header,
 * rejecting empty, duplicate, and invalid ! names.
 */
/** @returns {boolean} */
function xaoFnHdrParamsValidLoop(xs, seen) {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else {
    const p0 = head(xs);
    const cstr = pairp(p0);
    const p = xaoFnHdrParamBinder(p0);
    if (((al_truthy(cstr) && (!al_truthy(xaoFnHdrConstraintP(p0)))) || (!al_truthy(xaoNonNilSymP(p))))) {
      return null;
    } else {
      const low = stringDowncase(al_str(p));
      if ((al_len(low) === 0n)) {
        return null;
      } else if ((al_at(low, 0n) === 58n)) {
        return null;
      } else if (al_truthy(xaoStrHasSlash(low))) {
        return null;
      } else if (seen.has(low)) {
        return null;
      } else if ((al_at(low, 0n) === 33n)) {
        if (((!al_truthy(cstr)) && al_truthy(xaoEparamSymP(p)))) {
          return xaoFnHdrParamsValidLoop(tail(xs), mapPut(seen, low, true));
        } else {
          return null;
        }
      } else if (al_truthy(xaoReservedTypeAliasNameP(low))) {
        return null;
      } else {
        return xaoFnHdrParamsValidLoop(tail(xs), mapPut(seen, low, true));
      }
    }
  }
}

/**
 * Tail-recursively extract either value type params (want-eff=nil) or effect params (want-eff=t) from a header tail,
 * reporting a constrained `(tyvar TraitName)` binder as the plain value type param `tyvar`.
 */
/** @param {boolean} wantEff */
function xaoFnHdrFilterParamsLoop(xs, wantEff, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const p0 = head(xs);
    const isEff = ((!pairp(p0)) ? xaoSymBangP(p0) : null);
    return xaoFnHdrFilterParamsLoop(tail(xs), wantEff, (al_eq(isEff, wantEff) ? cons(xaoFnHdrParamBinder(p0), acc) : acc));
  }
}

/**
 * Validate a def/def-/defun/defun-local header: a non-empty symbol or (name p1 ...) of unique type, constrained
 * `(tyvar TraitName)`, and effect params, optionally followed by a non-empty Wave-T15 `:where` constraint tail.
 */
function xaoFnHdrValidP(hdr) {
  if ((al_truthy(xaoNonNilSymP(hdr)) && (al_len(al_str(hdr)) > 0n))) {
    return true;
  } else if ((pairp(hdr) &&
    al_truthy(xaoProperListP(hdr)) &&
    al_truthy(xaoNonNilSymP(head(hdr))) &&
    (al_len(al_str(head(hdr))) > 0n) &&
    pairp(tail(hdr)) &&
    pairp(xaoT15HdrPre(tail(hdr))) &&
    al_truthy(xaoFnHdrParamsValidLoop(xaoT15HdrPre(tail(hdr)), new Map())) &&
    al_truthy(xaoT15HdrWhereOkP(tail(hdr))))) {
    return true;
  } else {
    return null;
  }
}

/** Extract the function name symbol from a plain or parameterized (name p1 ...) function header, or nil if invalid. */
function xaoFnHdrName(hdr) {
  if (al_truthy(xaoFnHdrValidP(hdr))) {
    if (pairp(hdr)) {
      return head(hdr);
    } else {
      return hdr;
    }
  } else {
    return null;
  }
}

/**
 * Extract value type parameters (excluding !e effect params, constrained binders reduced to their tyvar) from a
 * parameterized function header, or nil.
 */
function xaoFnHdrTparams(hdr) {
  if ((pairp(hdr) && al_truthy(xaoFnHdrValidP(hdr)))) {
    return xaoFnHdrFilterParamsLoop(xaoT15HdrPre(tail(hdr)), null, null);
  } else {
    return null;
  }
}

/** Extract !e effect parameters from a parameterized function header, or nil. */
function xaoFnHdrEparams(hdr) {
  if ((pairp(hdr) && al_truthy(xaoFnHdrValidP(hdr)))) {
    return xaoFnHdrFilterParamsLoop(xaoT15HdrPre(tail(hdr)), true, null);
  } else {
    return null;
  }
}

/** Prepend an element onto a list only if not already present (preserving membership uniqueness). */
/** @template A @param {A} x @param {readonly A[]} xs @returns {readonly A[]} */
function xaoAddUniqElem(x, xs) {
  if (al_truthy(member(x, xs))) {
    return xs;
  } else {
    return cons(x, xs);
  }
}

/** Prepend a symbol onto a list only if not already present. */
/** @param {string} s @param {XaoSymList} xs @returns {XaoSymList} */
function xaoAddUniqSym(s, xs) {
  return xaoAddUniqElem(s, xs);
}

/** Check whether an integer falls within Alien's signed 61-bit tagged fixnum range. */
function xaoFixnumFits(n) {
  return (numberp(n) && (al_bool((n >= -1152921504606846976n)) && al_bool((n <= 1152921504606846975n))));
}

/** Compute clamped non-negative elapsed milliseconds since a sys-time-ns timestamp. */
/** @caps !io */
function xaoMsSince(t0) {
  const dt = (sysTimeNs() - t0);
  if ((dt < 0n)) {
    return 0n;
  } else {
    return al_div(dt, 1000000n);
  }
}

/** Format a nanosecond duration as milliseconds with one decimal place. */
function xaoFormatMs(dtNs) {
  const safeDt = ((dtNs < 0n) ? 0n : dtNs);
  const tenths = al_div((safeDt + 50000n), 100000n);
  const whole = al_div(tenths, 10n);
  const frac = al_mod(tenths, 10n);
  return (al_str(whole) + "." + al_str(frac));
}

/** Accumulate an unsigned decimal integer in signed 61-bit fixnum range, returning nil on invalid bytes or overflow. */
function xaoParseUintLoop(s, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      const d = al_wrap((c - 48n));
      if (((acc > 115292150460684697n) || ((acc === 115292150460684697n) && (d > 5n)))) {
        return null;
      } else {
        return xaoParseUintLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + d)));
      }
    } else {
      return null;
    }
  }
}

/** Parse a non-empty unsigned decimal string for CLI integer flags (--iters, --node-cap). */
function xaoParseUint(s) {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else {
    return xaoParseUintLoop(s, 0n, n, 0n);
  }
}

/** Find the index of the final '/' byte in a path string, or -1 if none. */
function xaoLastSlash(s, i) {
  if ((i < 0n)) {
    return -1n;
  } else if ((al_at(s, i) === 47n)) {
    return i;
  } else {
    return xaoLastSlash(s, al_wrap((i - 1n)));
  }
}

/** Return the parent directory of a file path (used to locate sibling imported modules). */
function xaoDirname(path) {
  const n = al_len(path);
  const idx = xaoLastSlash(path, al_wrap((n - 1n)));
  if ((idx < 0n)) {
    return ".";
  } else if ((idx === 0n)) {
    return "/";
  } else {
    return al_sub(path, 0n, idx);
  }
}

/** Join a directory path and filename with a single slash separator. */
function xaoPathJoin(dir, name) {
  const n = al_len(dir);
  if ((n === 0n)) {
    return name;
  } else if ((al_at(dir, -1n) === 47n)) {
    return (dir + name);
  } else {
    return (dir + "/" + name);
  }
}

/** Return true if path exists and is not a directory according to sys-stat. */
/** @caps !fs-ro */
function xaoRegularFileP(path) {
  const st = sysStat(path);
  return (al_bool((!(st === null))) && al_bool((!(al_truthy(nth(3n, st))))));
}

/** Stat a path safely under xa-try, returning #(ok stat) on success or #(err msg) on I/O errors (EACCES/ELOOP). */
/** @param {string} path @caps (!fs-ro !try) */
function xaoTryStat(path) {
  return xaTry(
    (() => {
      return sysStat(path);
    })
  );
}

/** Probe whether path is an existing regular file, returning t, nil, or 'err on a stat I/O failure. */
/** @param {string} path @caps (!fs-ro !try) */
function xaoModFileProbe(path) {
  const r = xaoTryStat(path);
  if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
    return sym("err");
  } else {
    const st = al_at(r, 1n);
    return (al_bool((!(st === null))) && al_bool(((nth(2n, st) & 61440n) === 32768n)));
  }
}

/** Return true if path exists and is a regular file (S_IFREG) according to sys-stat. */
/** @param {string} path @caps (!fs-ro !try) @returns {boolean} */
function xaoModFileP(path) {
  return al_eq(xaoModFileProbe(path), true);
}

/** Return true if path exists and is a directory according to sys-stat, failing closed on stat I/O errors. */
/** @param {string} path @caps (!fs-ro !try) @returns {boolean} */
function xaoDirP(path) {
  const r = xaoTryStat(path);
  if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
    return null;
  } else {
    const st = al_at(r, 1n);
    return (al_bool((!(st === null))) && al_bool((!(nth(3n, st) === null))));
  }
}

/** Byte-scan loop checking for ASCII control bytes (< 32 or 127) in CLI paths. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xaoHasBadPathCtrlLoop(s, i, n) {
  if ((i >= n)) {
    return null;
  } else {
    const c = al_at(s, i);
    if (((c < 32n) || (c === 127n))) {
      return true;
    } else {
      return xaoHasBadPathCtrlLoop(s, al_wrap((i + 1n)), n);
    }
  }
}

/** Return true if a CLI path contains ASCII control bytes. */
/** @param {string} s @returns {boolean} */
function xaoHasBadPathCtrlP(s) {
  return xaoHasBadPathCtrlLoop(s, 0n, al_len(s));
}

/** Validate every --lib-dir entry is non-empty, control-char-free, and an existing directory; return nil or an error message. */
/** @param {XaoStrList} dirs @caps (!fs-ro !try) @returns {unknown} */
function xaoValidateLibDirs(dirs) {
  if ((dirs === null)) {
    return null;
  } else {
    const ld = head(dirs);
    if (((al_len(ld) === 0n) || al_truthy(xaoHasBadPathCtrlP(ld)))) {
      return ("--lib-dir is invalid: " + ld);
    } else if ((!al_truthy(xaoDirP(ld)))) {
      return ("--lib-dir is not an existing directory: " + ld);
    } else {
      return xaoValidateLibDirs(tail(dirs));
    }
  }
}

/** Return true if path is a regular file with at least one execute permission bit set. */
/** @caps !fs-ro */
function xaoExecutableP(path) {
  const st = sysStat(path);
  return (
    al_bool((!(st === null))) &&
    (al_bool((!(al_truthy(nth(3n, st))))) && al_bool((!((nth(2n, st) & 73n) === 0n))))
  );
}

/** Push vector elements in reverse index order onto an explicit traversal stack. */
/** @template A @param {readonly A[]} v @param {bigint} idx @param {readonly A[]} stk @returns {readonly A[]} */
function xaoPushVecElems(v, idx, stk) {
  if ((idx < 0n)) {
    return stk;
  } else {
    return xaoPushVecElems(v, al_wrap((idx - 1n)), cons(al_at(v, idx), stk));
  }
}

/** Count atom children directly and queue only nested lists, treating a dotted tail as another atom. */
/** @param {bigint} acc @returns {bigint} */
function xaoAstSizeSpine(xs, stk, acc) {
  if ((xs === null)) {
    return xaoAstSizeLoop(stk, acc);
  } else if ((!pairp(xs))) {
    return xaoAstSizeLoop(stk, al_wrap((acc + 1n)));
  } else {
    const e = head(xs);
    if ((pairp(e) && (!(al_eq(head(e), sym("quote")))))) {
      return xaoAstSizeSpine(tail(xs), cons(e, stk), acc);
    } else {
      return xaoAstSizeSpine(tail(xs), stk, al_wrap((acc + 1n)));
    }
  }
}

/** Count queued, unquoted lists without allocating worklist cells for their atoms. */
/** @param {bigint} acc @returns {bigint} */
function xaoAstSizeLoop(stk, acc) {
  if ((stk === null)) {
    return acc;
  } else {
    return xaoAstSizeSpine(head(stk), tail(stk), acc);
  }
}

/** Compute the AST node count of a single expression for cost and stats reporting. */
/** @returns {bigint} */
function xaoAstSize(expr) {
  if ((pairp(expr) && (!(al_eq(head(expr), sym("quote")))))) {
    return xaoAstSizeSpine(expr, null, 0n);
  } else {
    return 1n;
  }
}

/** Sum AST node counts across a list of top-level forms. */
function xaoProgAstSizeLoop(forms, acc) {
  if ((forms === null)) {
    return acc;
  } else {
    return xaoProgAstSizeLoop(tail(forms), al_wrap((acc + xaoAstSize(head(forms)))));
  }
}

/** Compute total AST node count across an entire program for --stats. */
function xaoProgAstSize(forms) {
  return xaoProgAstSizeLoop(forms, 0n);
}

/**
 * f64 literals. The e-graph hash-conses leaves with `equal`, which identifies 0.0 with -0.0 (and never matches NaN), so
 * a raw f64 atom would let two different literals share one e-class. Literals are therefore carried through the
 * optimizer as the pure private call (%f64 "<canonical text>") -- distinct text, distinct leaf -- and turned back into
 * f64 atoms by xao-fl-dec before anything is printed. No built-in law rewrites an f64 expression: every arithmetic law
 * demands a proven fixnum/integer operand, and the folder only folds integer literals.
 */
function xaoFlEnc(s) {
  return [sym("%f64"), f64ToStr(f64(s))];
}

/** Recognize the internal (%f64 "<text>") wrapper used to keep float leaves distinct in the e-graph. */
function xaoFlFormP(x) {
  return (
    pairp(x) &&
    (
      al_eq(head(x), sym("%f64")) &&
      (pairp(tail(x)) && (stringp(head(tail(x))) && al_bool((tail(tail(x)) === null))))
    )
  );
}

/**
 * The encoding must be unforgeable: user symbols whose name starts with "%f64" are escaped by inserting a "~" after that
 * prefix ("%f64" -> "%f64~", "%f64~" -> "%f64~~", "%f64x" -> "%f64~x"), so the bare symbol %f64 (and the print-time
 * sentinels %f64pinf / %f64ninf) can only ever come from the encoder itself. Escaping is injective and undone on decode.
 */
function xaoF64PfxP(n, k) {
  return (
    stringp(n) &&
    (
      al_bool((al_len(n) >= k)) &&
      (
        al_bool((al_at(n, 0n) === 37n)) &&
        (
          al_bool((al_at(n, 1n) === 102n)) &&
          (
            al_bool((al_at(n, 2n) === 54n)) &&
            (al_bool((al_at(n, 3n) === 52n)) && (al_bool((k === 4n)) || al_bool((al_at(n, 4n) === 126n))))
          )
        )
      )
    )
  );
}

/** Fast byte-scan helper looking for any `%f64` substring starting at `i` via `bytes-find-byte` on `'%'`. */
function xaoStrHasF64PfxLoop(s, i, n) {
  if ((al_wrap((i + 4n)) > n)) {
    return null;
  } else {
    const hit = bytesFindByte(s, i, 37n);
    if (((hit < 0n) || (al_wrap((hit + 4n)) > n))) {
      return null;
    } else if (((al_at(s, al_wrap((hit + 1n))) === 102n) &&
      (al_at(s, al_wrap((hit + 2n))) === 54n) &&
      (al_at(s, al_wrap((hit + 3n))) === 52n))) {
      return true;
    } else {
      return xaoStrHasF64PfxLoop(s, al_wrap((hit + 1n)), n);
    }
  }
}

/** Quick pre-check for whether serialized text contains `%f64` so the print-mode float fixup pass can be skipped when absent. */
function xaoStrHasF64PfxP(s) {
  return xaoStrHasF64PfxLoop(s, 0n, al_len(s));
}

/** Escape user symbols starting with "%f64" by inserting '~' so the internal float wrapper is unforgeable. */
function xaoEscSym(x) {
  const n = al_str(x);
  if (al_truthy(xaoF64PfxP(n, 4n))) {
    return stringToSymbol(("%f64~" + al_sub(n, 4n, al_len(n))));
  } else {
    return x;
  }
}

/** Undo the "%f64~" escape on user symbols when decoding ASTs back to external form. */
function xaoUnescSym(x) {
  const n = al_str(x);
  if (al_truthy(xaoF64PfxP(n, 5n))) {
    return stringToSymbol(("%f64" + al_sub(n, 5n, al_len(n))));
  } else {
    return x;
  }
}

/**
 * Decoders. mode 1 ("compare"): real f64 atoms (inf included), symbols unescaped -- equals the compiler reader's output.
 * mode 0 ("print"): +-inf become the symbols %f64pinf / %f64ninf and escaped symbols stay escaped; xao-format-out then
 * prints and rewrites those tokens to the literals 1e999 / -1e999 (format-program would print a bare, unreadable inf).
 */
function xaoFlLit(text, mode) {
  if (((mode === 0n) && al_equal(text, "inf"))) {
    return sym("%f64pinf");
  } else if (((mode === 0n) && al_equal(text, "-inf"))) {
    return sym("%f64ninf");
  } else {
    return f64(text);
  }
}

/** Check whether any element of a vector AST node requires float-wrapper decoding or `%f64~` symbol unescaping. */
function xaoNeedsDecVecP(v, i, mode) {
  if ((i < 0n)) {
    return null;
  } else if (al_truthy(xaoNeedsDecLoop([al_at(v, i)], mode))) {
    return true;
  } else {
    return xaoNeedsDecVecP(v, al_wrap((i - 1n)), mode);
  }
}

/** Worklist scan checking whether an AST contains any `%f64` float wrapper (or escaped `%f64~` symbol in compare mode) so unchanged trees avoid rebuilding. */
function xaoNeedsDecLoop(stk, mode) {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (al_truthy(xaoFlFormP(x))) {
      return true;
    } else if (pairp(x)) {
      return xaoNeedsDecLoop(cons(head(x), cons(tail(x), rem)), mode);
    } else if (vecp(x)) {
      if (al_truthy(xaoNeedsDecVecP(x, al_wrap((al_len(x) - 1n)), mode))) {
        return true;
      } else {
        return xaoNeedsDecLoop(rem, mode);
      }
    } else if (((mode === 1n) && symbolp(x) && al_truthy(xaoF64PfxP(al_str(x), 5n)))) {
      return true;
    } else {
      return xaoNeedsDecLoop(rem, mode);
    }
  }
}

/**
 * Self-tail-recursive O(1)-stack float-wrapper decoder over explicit list/vector continuation frames.
 * Frame kinds: 0 list spine #(0 tail rev-acc), 1 dotted tail #(1 rev-acc), 2 vector #(2 vec idx rev-acc).
 */
// local
/** @param {boolean} retP @param {readonly (readonly unknown[])[]} stk @param {bigint} mode */
function xaoFlDecWork(retP, val, stk, mode) {
  if (al_truthy(retP)) {
    if ((stk === null)) {
      return val;
    } else {
      const fr = head(stk);
      const rest = tail(stk);
      const k = al_at(fr, 0n);
      if ((k === 0n)) {
        const tail_2 = al_at(fr, 1n);
        const acc = cons(val, al_at(fr, 2n));
        if (al_truthy(xaoFlFormP(tail_2))) {
          return xaoFlDecWork(true, xaoRevAppend(acc, xaoFlLit(head(tail(tail_2)), mode)), rest, mode);
        } else if (pairp(tail_2)) {
          return xaoFlDecWork(null, head(tail_2), cons([0n, tail(tail_2), acc], rest), mode);
        } else if ((tail_2 === null)) {
          return xaoFlDecWork(true, reverse(acc), rest, mode);
        } else {
          return xaoFlDecWork(null, tail_2, cons([1n, acc], rest), mode);
        }
      } else if ((k === 1n)) {
        return xaoFlDecWork(true, xaoRevAppend(al_at(fr, 1n), val), rest, mode);
      } else {
        const v = al_at(fr, 1n);
        const i = al_at(fr, 2n);
        const acc = cons(val, al_at(fr, 3n));
        if ((i < 0n)) {
          return xaoFlDecWork(true, vec(...acc), rest, mode);
        } else {
          return xaoFlDecWork(null, al_at(v, i), cons([2n, v, al_wrap((i - 1n)), acc], rest), mode);
        }
      }
    }
  } else if (al_truthy(xaoFlFormP(val))) {
    return xaoFlDecWork(true, xaoFlLit(head(tail(val)), mode), stk, mode);
  } else if (pairp(val)) {
    return xaoFlDecWork(null, head(val), cons([0n, tail(val), null], stk), mode);
  } else if (vecp(val)) {
    const n = al_len(val);
    if ((n === 0n)) {
      return xaoFlDecWork(true, val, stk, mode);
    } else {
      return xaoFlDecWork(null, al_at(val, al_wrap((n - 1n))), cons([2n, val, al_wrap((n - 2n)), null], stk), mode);
    }
  } else if (((mode === 1n) && symbolp(val))) {
    return xaoFlDecWork(true, xaoUnescSym(val), stk, mode);
  } else {
    return xaoFlDecWork(true, val, stk, mode);
  }
}

/** Decode `(%f64 <text>)` wrappers back into `f64` literals (or print sentinels) and unescape `%f64~` symbols in O(1) stack. */
function xaoFlDecMCore(x, mode) {
  return xaoFlDecWork(null, x, null, mode);
}

/** Recursively decode internal float wrappers and symbol escapes in compare (1) or print (0) mode. */
function xaoFlDecM(x, mode) {
  if (al_truthy(xaoNeedsDecLoop([x], mode))) {
    return xaoFlDecMCore(x, mode);
  } else {
    return x;
  }
}

/** Decode an optimizer AST back into compiler-equivalent S-expressions with real f64 atoms. */
function xaoFlDec(x) {
  return xaoFlDecM(x, 1n);
}

/**
 * ---- print-back: format-program on the print-mode tree, then a string/|sym|-aware token rewrite ----
 * Return true if a byte delimits S-expression atoms during print-back token fixup.
 */
function xaoTokDelimP(c) {
  return (
    al_bool((c === 32n)) ||
    (
      al_bool((c === 9n)) ||
      (
        al_bool((c === 10n)) ||
        (
          al_bool((c === 13n)) ||
          (
            al_bool((c === 40n)) ||
            (
              al_bool((c === 41n)) ||
              (
                al_bool((c === 59n)) ||
                (
                  al_bool((c === 34n)) ||
                  (al_bool((c === 39n)) || (al_bool((c === 44n)) || al_bool((c === 96n))))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Advance past a line comment up to the terminating newline or end of text. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xaoSkipComment(s, i, n) {
  if ((i >= n)) {
    return n;
  } else if ((al_at(s, i) === 10n)) {
    return i;
  } else {
    return xaoSkipComment(s, al_wrap((i + 1n)), n);
  }
}

/** Scan forward to the next delimiter byte to isolate one printed atom token. */
function xaoTokEnd(s, i, n) {
  if (((i < n) && (!(al_truthy(xaoTokDelimP(al_at(s, i))))))) {
    return xaoTokEnd(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Scan past a double-quoted string literal (honoring backslash escapes) during print-back fixup. */
function xaoStrEnd(s, i, n) {
  if ((i >= n)) {
    return n;
  } else if ((al_at(s, i) === 92n)) {
    return xaoStrEnd(s, al_wrap((i + 2n)), n);
  } else if ((al_at(s, i) === 34n)) {
    return al_wrap((i + 1n));
  } else {
    return xaoStrEnd(s, al_wrap((i + 1n)), n);
  }
}

/** Scan past a |...| bar-quoted symbol (honoring backslash escapes), returning -1 if unterminated. */
function xaoBarEnd(s, i, n) {
  if ((i >= n)) {
    return -1n;
  } else if ((al_at(s, i) === 92n)) {
    return xaoBarEnd(s, al_wrap((i + 2n)), n);
  } else if ((al_at(s, i) === 124n)) {
    return al_wrap((i + 1n));
  } else {
    return xaoBarEnd(s, al_wrap((i + 1n)), n);
  }
}

/** Rewrite print-mode inf sentinels to readable 1e999/-1e999 literals and unescape %f64~ atoms. */
function xaoRewriteAtom(tok) {
  if (al_equal(tok, "%f64pinf")) {
    return "1e999";
  } else if (al_equal(tok, "%f64ninf")) {
    return "-1e999";
  } else if (al_truthy(xaoF64PfxP(tok, 5n))) {
    return ("%f64" + al_sub(tok, 5n, al_len(tok)));
  } else {
    return tok;
  }
}

/** Append the pending unmodified source slice followed by a rewritten token into the string-builder accumulator. */
function xaoFixupFlush(s, start, end, repl, acc) {
  const acc1 = ((end > start) ? cons(al_sub(s, start, end), acc) : acc);
  return cons(repl, acc1);
}

/** String- and |sym|-aware post-pass rewriting print-mode float sentinels without altering literal text. */
function xaoFixupLoop(s, i, n, start, acc) {
  if ((i >= n)) {
    if (((acc === null) && (start === 0n))) {
      return s;
    } else {
      const acc1 = ((start < n) ? cons(al_sub(s, start, n), acc) : acc);
      return bytesConcat(reverse(acc1));
    }
  } else {
    const c = al_at(s, i);
    if ((c === 34n)) {
      return xaoFixupLoop(s, xaoStrEnd(s, al_wrap((i + 1n)), n), n, start, acc);
    } else if ((c === 59n)) {
      return xaoFixupLoop(s, xaoSkipComment(s, al_wrap((i + 1n)), n), n, start, acc);
    } else if ((c === 124n)) {
      const e = xaoBarEnd(s, al_wrap((i + 1n)), n);
      if ((e < 0n)) {
        return xaoFixupLoop(s, n, n, start, acc);
      } else if (((al_wrap((e - i)) >= 7n) &&
        (al_at(s, al_wrap((i + 1n))) === 37n) &&
        (al_at(s, al_wrap((i + 2n))) === 102n) &&
        (al_at(s, al_wrap((i + 3n))) === 54n) &&
        (al_at(s, al_wrap((i + 4n))) === 52n) &&
        (al_at(s, al_wrap((i + 5n))) === 126n))) {
        const repl = ("|%f64" + al_sub(s, al_wrap((i + 6n)), al_wrap((e - 1n))) + "|");
        return xaoFixupLoop(s, e, n, e, xaoFixupFlush(s, start, i, repl, acc));
      } else {
        return xaoFixupLoop(s, e, n, start, acc);
      }
    } else if (al_truthy(xaoTokDelimP(c))) {
      return xaoFixupLoop(s, al_wrap((i + 1n)), n, start, acc);
    } else if ((c === 37n)) {
      const e = xaoTokEnd(s, i, n);
      const tok = al_sub(s, i, e);
      const rtok = xaoRewriteAtom(tok);
      if (al_eq(rtok, tok)) {
        return xaoFixupLoop(s, e, n, start, acc);
      } else {
        return xaoFixupLoop(s, e, n, e, xaoFixupFlush(s, start, i, rtok, acc));
      }
    } else {
      return xaoFixupLoop(s, xaoTokEnd(s, i, n), n, start, acc);
    }
  }
}

/** Render optimized AST forms to readable Alien source with exact f64 and escaped-symbol round-tripping. */
function xaoFormatOut(forms) {
  const txt = formatProgram(xaoFlDecM(forms, 0n));
  if (al_truthy(xaoStrHasF64PfxP(txt))) {
    return xaoFixupLoop(txt, 0n, al_len(txt), 0n, null);
  } else {
    return txt;
  }
}

/**
 * Reader: the compiler's own builtin parse-lisp (authoritative: |...| symbols, strings, comments, #( ), quotes, dots and
 * f64 literals all tokenize exactly as the compiler does). f64 atoms are then carried as (%f64 "text") leaves (see above).
 */
function xaoNeedsEncVecP(v, i, checkSym) {
  if ((i < 0n)) {
    return null;
  } else if (al_truthy(xaoNeedsEncLoop([al_at(v, i)], checkSym))) {
    return true;
  } else {
    return xaoNeedsEncVecP(v, al_wrap((i - 1n)), checkSym);
  }
}

/** Worklist scan checking whether an AST contains any `f64` value (or `%f64`-prefixed symbol when `check-sym` is set) so float-free trees skip encoding. */
function xaoNeedsEncLoop(stk, checkSym) {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (pairp(x)) {
      return xaoNeedsEncLoop(cons(head(x), cons(tail(x), rem)), checkSym);
    } else if (f64p(x)) {
      return true;
    } else if ((al_truthy(checkSym) && symbolp(x))) {
      if (al_truthy(xaoF64PfxP(al_str(x), 4n))) {
        return true;
      } else {
        return xaoNeedsEncLoop(rem, checkSym);
      }
    } else if (vecp(x)) {
      if (al_truthy(xaoNeedsEncVecP(x, al_wrap((al_len(x) - 1n)), checkSym))) {
        return true;
      } else {
        return xaoNeedsEncLoop(rem, checkSym);
      }
    } else {
      return xaoNeedsEncLoop(rem, checkSym);
    }
  }
}

/**
 * Self-tail-recursive O(1)-stack float-wrapper encoder over explicit list/vector continuation frames.
 * Frame kinds: 0 list spine #(0 tail rev-acc), 1 dotted tail #(1 rev-acc), 2 vector #(2 vec idx rev-acc).
 */
// local
/** @param {boolean} retP @param {readonly (readonly unknown[])[]} stk */
function xaoEncWork(retP, val, stk) {
  if (al_truthy(retP)) {
    if ((stk === null)) {
      return val;
    } else {
      const fr = head(stk);
      const rest = tail(stk);
      const k = al_at(fr, 0n);
      if ((k === 0n)) {
        const tail_2 = al_at(fr, 1n);
        const acc = cons(val, al_at(fr, 2n));
        if (pairp(tail_2)) {
          return xaoEncWork(null, head(tail_2), cons([0n, tail(tail_2), acc], rest));
        } else if ((tail_2 === null)) {
          return xaoEncWork(true, reverse(acc), rest);
        } else if (f64p(tail_2)) {
          return xaoEncWork(true, xaoRevAppend(acc, xaoFlEnc(tail_2)), rest);
        } else {
          return xaoEncWork(null, tail_2, cons([1n, acc], rest));
        }
      } else if ((k === 1n)) {
        return xaoEncWork(true, xaoRevAppend(al_at(fr, 1n), val), rest);
      } else {
        const v = al_at(fr, 1n);
        const i = al_at(fr, 2n);
        const acc = cons(val, al_at(fr, 3n));
        if ((i < 0n)) {
          return xaoEncWork(true, vec(...acc), rest);
        } else {
          return xaoEncWork(null, al_at(v, i), cons([2n, v, al_wrap((i - 1n)), acc], rest));
        }
      }
    }
  } else if (pairp(val)) {
    return xaoEncWork(null, head(val), cons([0n, tail(val), null], stk));
  } else if (vecp(val)) {
    const n = al_len(val);
    if ((n === 0n)) {
      return xaoEncWork(true, val, stk);
    } else {
      return xaoEncWork(null, al_at(val, al_wrap((n - 1n))), cons([2n, val, al_wrap((n - 2n)), null], stk));
    }
  } else if (f64p(val)) {
    return xaoEncWork(true, [sym("%f64"), f64ToStr(val)], stk);
  } else if (symbolp(val)) {
    return xaoEncWork(true, xaoEscSym(val), stk);
  } else {
    return xaoEncWork(true, val, stk);
  }
}

/** Wrap `f64` literals as `(%f64 <text>)` and escape `%f64`-prefixed user symbols in O(1) call stack. */
function xaoEncCore(x) {
  return xaoEncWork(null, x, null);
}

/** Encode an AST for e-graph rewriting only when a fast pre-scan finds floats or (if `check-sym`) `%f64`-prefixed symbols. */
function xaoEncWithHint(x, checkSym) {
  if (al_truthy(xaoNeedsEncLoop([x], checkSym))) {
    return xaoEncCore(x);
  } else {
    return x;
  }
}

/** Unquoted dotted code (a . b) is not a program the optimizer can walk: return the first offending form, else nil. */
function xaoProperListP(l) {
  if ((l === null)) {
    return true;
  } else if (pairp(l)) {
    return xaoProperListP(tail(l));
  } else {
    return null;
  }
}

/** Push the elements of a list onto the improper-check worklist as (form . qq-depth) items. */
/** @param {bigint} d */
function xaoImproperPush(xs, d, stk) {
  if (pairp(xs)) {
    return xaoImproperPush(tail(xs), d, cons(cons(head(xs), d), stk));
  } else {
    return stk;
  }
}

/** Push the elements of a vector (quasiquote templates evaluate unquotes inside #(...)) at qq depth d. */
/** @param {bigint} i @param {bigint} d */
function xaoImproperPushVec(v, i, d, stk) {
  if ((i < 0n)) {
    return stk;
  } else {
    return xaoImproperPushVec(v, al_wrap((i - 1n)), d, cons(cons(al_at(v, i), d), stk));
  }
}

/** True when a code list spine is proper and does not end in an encoded dotted float tail (the reader's (a . 1.5)). */
/** @returns {boolean} */
function xaoCodeSpineOkP(l) {
  if ((l === null)) {
    return true;
  } else if ((!pairp(l))) {
    return null;
  } else if (al_truthy(xaoFlFormP(l))) {
    return null;
  } else {
    return xaoCodeSpineOkP(tail(l));
  }
}

/**
 * Accept a defmacro parameter list that is proper or ends in a dotted rest symbol `(a . rest)`, as the compiler does
 * (an encoded dotted float tail `(a . 1.5)` is not a rest symbol).
 */
function xaoMacroParamsOkP(ps) {
  if ((ps === null)) {
    return true;
  } else if (al_truthy(xaoFlFormP(ps))) {
    return null;
  } else if (pairp(ps)) {
    return xaoMacroParamsOkP(tail(ps));
  } else {
    return (symbolp(ps) && al_bool((!(al_eq(ps, true)))));
  }
}

/**
 * Push case/match/recv-match clauses as code while skipping their data slots (case keys, match patterns); a
 * recv-match `((:after ms) ...)` head is code. Returns the new worklist, or (nil . clause) for a malformed clause.
 */
/** @param {string} kind */
function xaoImproperPushClauses(cls, kind, stk) {
  if ((!pairp(cls))) {
    return cons(true, stk);
  } else if ((!pairp(head(cls)))) {
    return xaoImproperPushClauses(tail(cls), kind, stk);
  } else {
    const cl = head(cls);
    const afterP = (
      al_eq(kind, sym("recv-match")) &&
      (
        pairp(head(cl)) &&
        (symbolp(head(head(cl))) && al_equal(stringDowncase(al_str(head(head(cl)))), ":after"))
      )
    );
    if ((!al_truthy(xaoCodeSpineOkP(cl)))) {
      return cons(null, cl);
    } else {
      const s0 = (
        (al_eq(kind, sym("match")) || (al_eq(kind, sym("recv-match")) && (!al_truthy(afterP))))
          ? xaoT18ImproperPushPat(head(cl), stk)
          : stk
      );
      return xaoImproperPushClauses(tail(cls), kind, xaoImproperPush((al_truthy(afterP) ? cl : tail(cl)), 0n, s0));
    }
  }
}

/** Check one quasiquote template node at depth d >= 1: dotted data is fine, (unquote x) at depth 1 is code again. */
/** @param {bigint} d @param {unknown} macros */
function xaoImproperQq(x, d, rest, macros) {
  const hd = head(x);
  if (al_eq(hd, sym("quasiquote"))) {
    if (al_truthy(xaoCodeSpineOkP(tail(x)))) {
      return xaoImproperLoop(xaoImproperPush(tail(x), al_wrap((d + 1n)), rest), macros);
    } else {
      return x;
    }
  } else if ((al_eq(hd, sym("unquote")) || al_eq(hd, sym("unquote-splicing")))) {
    if (al_truthy(xaoCodeSpineOkP(tail(x)))) {
      return xaoImproperLoop(xaoImproperPush(tail(x), al_wrap((d - 1n)), rest), macros);
    } else {
      return x;
    }
  } else {
    return xaoImproperLoop(cons(cons(head(x), d), cons(cons(tail(x), d), rest)), macros);
  }
}

/**
 * Iterative worklist of (form . qq-depth) items: depth 0 is code where dotted lists are rejected, depth > 0 is
 * quasiquote template data (dotted allowed). Data slots are skipped: quote, case keys, match patterns, defmacro rest
 * params and the arguments of calls headed by a name in `macros`.
 */
/** @param {unknown} macros */
function xaoImproperLoop(stack, macros) {
  if ((stack === null)) {
    return null;
  } else {
    const it = head(stack);
    const x = head(it);
    const d = tail(it);
    const rest = tail(stack);
    if (vecp(x)) {
      return xaoImproperLoop(((d > 0n) ? xaoImproperPushVec(x, al_wrap((al_len(x) - 1n)), d, rest) : rest), macros);
    } else if ((!pairp(x))) {
      return xaoImproperLoop(rest, macros);
    } else if (al_truthy(xaoFlFormP(x))) {
      return xaoImproperLoop(rest, macros);
    } else if ((d > 0n)) {
      return xaoImproperQq(x, d, rest, macros);
    } else if (al_eq(head(x), sym("quote"))) {
      if (al_truthy(xaoCodeSpineOkP(tail(x)))) {
        return xaoImproperLoop(rest, macros);
      } else {
        return x;
      }
    } else if (al_eq(head(x), sym("quasiquote"))) {
      return xaoImproperQq(x, 0n, rest, macros);
    } else if ((al_eq(head(x), sym("defmacro")) &&
      al_truthy(xaoCodeSpineOkP(x)) &&
      pairp(tail(x)) &&
      pairp(tail(tail(x))))) {
      if (al_truthy(xaoMacroParamsOkP(nth(2n, x)))) {
        return xaoImproperLoop(xaoImproperPush(tail(tail(tail(x))), 0n, rest), macros);
      } else {
        return nth(2n, x);
      }
    } else if ((al_eq(head(x), sym("case")) ||
      al_eq(head(x), sym("match")) ||
      al_eq(head(x), sym("recv-match")))) {
      if ((!al_truthy(xaoCodeSpineOkP(x)))) {
        return x;
      } else {
        const recv = al_eq(head(x), sym("recv-match"));
        const stk1 = (((!al_truthy(recv)) && pairp(tail(x))) ? cons(cons(head(tail(x)), 0n), rest) : rest);
        const pc = xaoImproperPushClauses((al_truthy(recv) ? tail(x) : (pairp(tail(x)) ? tail(tail(x)) : null)), head(x), stk1);
        if (al_truthy(head(pc))) {
          return xaoImproperLoop(tail(pc), macros);
        } else {
          return tail(pc);
        }
      }
    } else if ((al_eq(head(x), sym("if-match")) || al_eq(head(x), sym("when-match")))) {
      if ((!al_truthy(xaoCodeSpineOkP(x)))) {
        return x;
      } else {
        const s1 = (
          pairp(tail(x))
            ? xaoT18ImproperPushPat(head(tail(x)), xaoImproperPush(tail(tail(x)), 0n, rest))
            : rest
        );
        return xaoImproperLoop(s1, macros);
      }
    } else if ((symbolp(head(x)) && al_truthy(xaoReaderMacroP(head(x), macros)))) {
      if (al_truthy(xaoCodeSpineOkP(x))) {
        return xaoImproperLoop(rest, macros);
      } else {
        return x;
      }
    } else {
      return xaoImproperWalk(x, rest, x, macros);
    }
  }
}

/** Traverse one code list spine looking for a non-nil dotted tail outside quote. */
/** @param {unknown} macros */
function xaoImproperWalk(l, rest, whole, macros) {
  if (pairp(l)) {
    if (al_truthy(xaoFlFormP(l))) {
      return whole;
    } else {
      return xaoImproperWalk(tail(l), cons(cons(head(l), 0n), rest), whole, macros);
    }
  } else if ((l === null)) {
    return xaoImproperLoop(rest, macros);
  } else {
    return whole;
  }
}

/** Return the first improper (dotted) code form in a program treating calls to `macros` as data, or nil if none. */
/** @param {readonly unknown[]} forms @param {unknown} macros */
function xaoImproperCodeM(forms, macros) {
  return xaoImproperLoop(xaoImproperPush(forms, 0n, null), macros);
}

/** Return the first unquoted improper (dotted) code form in a program (no macro knowledge), or nil if none. */
function xaoImproperCode(forms) {
  return xaoImproperCodeM(forms, new Map());
}

/** the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording) */
function xaoLcFirst(msg) {
  if ((stringp(msg) && (al_len(msg) > 0n))) {
    return (stringDowncase(al_sub(msg, 0n, 1n)) + al_sub(msg, 1n, al_len(msg)));
  } else {
    return msg;
  }
}

/** Parse Alien source via pure builtin try-parse-lisp and encode f64 leaves for the e-graph. */
/** @param {string} src @returns {[boolean, unknown]} */
function xaoParseLisp(src) {
  const r = tryParseLisp(src);
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    return cons(true, xaoEncWithHint(al_at(r, 1n), al_bool((bytesFindByte(src, 0n, 37n) >= 0n))));
  } else {
    return cons(null, xaoLcFirst(al_at(r, 1n)));
  }
}

/**
 * Thread-last (->>) step heads the compiler's xa-mac-thread-bad-head-p rejects (One Reader parity; a bound `t` is a
 * valid step, only `nil` is refused separately).
 */
/** @param {string} hn @returns {boolean} */
function xaoThreadBadHeadP(hn) {
  return (
    al_equal(hn, "quote") ||
    (
      al_equal(hn, "__xa_vec_lit") ||
      (
        al_equal(hn, "if") ||
        (
          al_equal(hn, "cond") ||
          (
            al_equal(hn, "pack-dyn") ||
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
                                                      al_equal(hn, "struct") ||
                                                      (
                                                        al_equal(hn, "defstruct") ||
                                                        (
                                                          al_equal(hn, "data") ||
                                                          (
                                                            al_equal(hn, "newtype") ||
                                                            (
                                                              al_equal(hn, "module") ||
                                                              (
                                                                al_equal(hn, "import") ||
                                                                (
                                                                  al_equal(hn, "export") ||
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
                                                                                        al_equal(hn, "quasiquote") ||
                                                                                        (al_equal(hn, "unquote") || (al_equal(hn, "unquote-splicing") || al_equal(hn, "defmacro")))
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

/** Validate ->> steps across a list of expressions, returning the first error string or nil. */
/** @param {unknown} macros */
function xaoCheckThreadList(xs, macros) {
  if ((xs === null)) {
    return null;
  } else {
    const err = xaoCheckThreadExpr(head(xs), macros);
    if ((err === null)) {
      return xaoCheckThreadList(tail(xs), macros);
    } else {
      return err;
    }
  }
}

/** Validate ->> steps inside unquoted expressions nested within a quasiquoted vector literal. */
/** @param {bigint} i @param {bigint} n @param {bigint} depth @param {unknown} macros */
function xaoCheckThreadQqVec(v, i, n, depth, macros) {
  if ((i >= n)) {
    return null;
  } else {
    const err = xaoCheckThreadQq(al_at(v, i), depth, macros);
    if ((err === null)) {
      return xaoCheckThreadQqVec(v, al_wrap((i + 1n)), n, depth, macros);
    } else {
      return err;
    }
  }
}

/** Validate ->> steps inside unquoted expressions nested within a quasiquoted list. */
/** @param {bigint} depth @param {unknown} macros */
function xaoCheckThreadQqList(xs, depth, macros) {
  if ((xs === null)) {
    return null;
  } else {
    const err = xaoCheckThreadQq(head(xs), depth, macros);
    if ((err === null)) {
      return xaoCheckThreadQqList(tail(xs), depth, macros);
    } else {
      return err;
    }
  }
}

/** Track quasiquote nesting depth and validate ->> forms only when unquoted back to depth 0. */
/** @param {bigint} depth @param {unknown} macros */
function xaoCheckThreadQq(e, depth, macros) {
  if (vecp(e)) {
    return xaoCheckThreadQqVec(e, 0n, al_len(e), depth, macros);
  } else if ((!pairp(e))) {
    return null;
  } else if (al_truthy(xaoFlFormP(e))) {
    return null;
  } else if ((symbolp(head(e)) && al_eq(head(e), sym("quasiquote")))) {
    if (al_truthy(xaoProperListP(tail(e)))) {
      return xaoCheckThreadQqList(tail(e), al_wrap((depth + 1n)), macros);
    } else {
      return null;
    }
  } else if ((symbolp(head(e)) &&
    (al_eq(head(e), sym("unquote")) || al_eq(head(e), sym("unquote-splicing"))))) {
    if (al_truthy(xaoProperListP(tail(e)))) {
      if ((depth <= 1n)) {
        return xaoCheckThreadList(tail(e), macros);
      } else {
        return xaoCheckThreadQqList(tail(e), al_wrap((depth - 1n)), macros);
      }
    } else {
      return null;
    }
  } else {
    const err = xaoCheckThreadQq(head(e), depth, macros);
    if ((err === null)) {
      return xaoCheckThreadQq(tail(e), depth, macros);
    } else {
      return err;
    }
  }
}

/**
 * Validate every pipeline step of a ->> form against forbidden heads and malformed step shapes. The compiler never
 * macro-expands a step head, so step arguments are code even when the head names a macro.
 */
/** @param {unknown} macros */
function xaoCheckThreadSteps(steps, macros) {
  if ((steps === null)) {
    return null;
  } else {
    const st = head(steps);
    if (symbolp(st)) {
      if (((st === null) || al_truthy(xaoThreadBadHeadP(stringDowncase(al_str(st)))))) {
        return ("Invalid ->> step: " + formatSexp(xaoFlDec(st)));
      } else {
        return xaoCheckThreadSteps(tail(steps), macros);
      }
    } else if ((pairp(st) && (!al_truthy(xaoFlFormP(st))) && al_truthy(xaoProperListP(st)))) {
      const shd = head(st);
      if (((pairp(shd) && (!al_truthy(xaoFlFormP(shd)))) ||
        (symbolp(shd) &&
          (!(shd === null)) &&
          (!al_truthy(xaoThreadBadHeadP(stringDowncase(al_str(shd)))))))) {
        const err = xaoCheckThreadList(st, macros);
        if ((err === null)) {
          return xaoCheckThreadSteps(tail(steps), macros);
        } else {
          return err;
        }
      } else {
        return ("Invalid ->> step: " + formatSexp(xaoFlDec(st)));
      }
    } else {
      return ("Invalid ->> step: " + formatSexp(xaoFlDec(st)));
    }
  }
}

/** Validate ->> steps in the RHS expressions of let/let* /par-let bindings. */
/** @param {unknown} macros */
function xaoCheckThreadBnds(bnds, macros) {
  if ((bnds === null)) {
    return null;
  } else {
    const b = head(bnds);
    if ((pairp(b) && al_truthy(xaoProperListP(b)) && (xaoProperListLen(b) === 2n))) {
      const err = xaoCheckThreadExpr(head(tail(b)), macros);
      if ((err === null)) {
        return xaoCheckThreadBnds(tail(bnds), macros);
      } else {
        return err;
      }
    } else {
      return xaoCheckThreadBnds(tail(bnds), macros);
    }
  }
}

/** Validate ->> steps across all clauses of a cond form. */
/** @param {unknown} macros */
function xaoCheckThreadCond(cls, macros) {
  if ((cls === null)) {
    return null;
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xaoProperListP(cl)))) {
      const err = xaoCheckThreadList(cl, macros);
      if ((err === null)) {
        return xaoCheckThreadCond(tail(cls), macros);
      } else {
        return err;
      }
    } else {
      return xaoCheckThreadCond(tail(cls), macros);
    }
  }
}

/** Validate ->> steps across case branch bodies while skipping match key lists. */
/** @param {unknown} macros */
function xaoCheckThreadCase(cls, macros) {
  if ((cls === null)) {
    return null;
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xaoProperListP(cl)))) {
      const err = xaoCheckThreadList(tail(cl), macros);
      if ((err === null)) {
        return xaoCheckThreadCase(tail(cls), macros);
      } else {
        return err;
      }
    } else {
      return xaoCheckThreadCase(tail(cls), macros);
    }
  }
}

/** Validate ->> steps across match :when guards and clause bodies while skipping patterns. */
/** @param {unknown} macros */
function xaoCheckThreadMatch(cls, macros) {
  if ((cls === null)) {
    return null;
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xaoProperListP(cl)) && pairp(tail(cl)))) {
      const de = xaoT18CheckThreadPat(head(cl), macros);
      if ((!(de === null))) {
        return de;
      } else {
        const rest = tail(cl);
        if ((symbolp(head(rest)) &&
          al_equal(stringDowncase(al_str(head(rest))), ":when") &&
          pairp(tail(rest)) &&
          pairp(tail(tail(rest))))) {
          const err = xaoCheckThreadExpr(head(tail(rest)), macros);
          if ((err === null)) {
            const err2 = xaoCheckThreadList(tail(tail(rest)), macros);
            if ((err2 === null)) {
              return xaoCheckThreadMatch(tail(cls), macros);
            } else {
              return err2;
            }
          } else {
            return err;
          }
        } else {
          const err = xaoCheckThreadList(rest, macros);
          if ((err === null)) {
            return xaoCheckThreadMatch(tail(cls), macros);
          } else {
            return err;
          }
        }
      }
    } else {
      return xaoCheckThreadMatch(tail(cls), macros);
    }
  }
}

/** Validate ->> steps across recv-match timeout expressions, :when guards, and branch bodies. */
/** @param {unknown} macros */
function xaoCheckThreadRecv(cls, macros) {
  if ((cls === null)) {
    return null;
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xaoProperListP(cl))))) {
      return xaoCheckThreadRecv(tail(cls), macros);
    } else if ((pairp(head(cl)) &&
      symbolp(head(head(cl))) &&
      al_truthy((() => {
        const kw = stringDowncase(al_str(head(head(cl))));
        return (al_equal(kw, ":after") || al_equal(kw, ":timeout"));
      })()))) {
      const err = (pairp(tail(head(cl))) ? xaoCheckThreadExpr(head(tail(head(cl))), macros) : null);
      if ((err === null)) {
        const err2 = xaoCheckThreadList(tail(cl), macros);
        if ((err2 === null)) {
          return xaoCheckThreadRecv(tail(cls), macros);
        } else {
          return err2;
        }
      } else {
        return err;
      }
    } else {
      const err = xaoCheckThreadMatch([cl], macros);
      if ((err === null)) {
        return xaoCheckThreadRecv(tail(cls), macros);
      } else {
        return err;
      }
    }
  }
}

/**
 * Validate ->> forms recursively within an expression, respecting quoting and special binding forms; the
 * arguments of a known macro call are unevaluated syntax handed to the macro, so they are never checked.
 */
/** @param {unknown} macros */
function xaoCheckThreadExpr(expr, macros) {
  if ((!pairp(expr))) {
    return null;
  } else if (al_truthy(xaoFlFormP(expr))) {
    return null;
  } else if ((!al_truthy(xaoProperListP(expr)))) {
    return null;
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((!symbolp(hd))) {
      return xaoCheckThreadList(expr, macros);
    } else if (al_truthy(xaoReaderMacroP(hd, macros))) {
      return null;
    } else {
      const hn = stringDowncase(al_str(hd));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return null;
      } else if (al_equal(hn, "quasiquote")) {
        if (pairp(args)) {
          return xaoCheckThreadQq(head(args), 1n, macros);
        } else {
          return null;
        }
      } else if (al_equal(hn, "->>")) {
        if ((args === null)) {
          return "Syntax error: ->> requires at least 1 argument";
        } else {
          const err = xaoCheckThreadExpr(head(args), macros);
          if ((err === null)) {
            return xaoCheckThreadSteps(tail(args), macros);
          } else {
            return err;
          }
        }
      } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        pairp(args) &&
        al_truthy(xaoProperListP(head(args))))) {
        const err = xaoCheckThreadBnds(head(args), macros);
        if ((err === null)) {
          return xaoCheckThreadList(tail(args), macros);
        } else {
          return err;
        }
      } else if (((al_equal(hn, "mv-let") || al_equal(hn, "bind")) && pairp(args) && pairp(tail(args)))) {
        const err = xaoCheckThreadExpr(head(tail(args)), macros);
        if ((err === null)) {
          return xaoCheckThreadList(tail(tail(args)), macros);
        } else {
          return err;
        }
      } else if ((al_equal(hn, "lambda") && pairp(args))) {
        const rest = tail(args);
        if ((pairp(rest) &&
          symbolp(head(rest)) &&
          al_equal(stringDowncase(al_str(head(rest))), "->") &&
          pairp(tail(rest)) &&
          pairp(tail(tail(rest))))) {
          return xaoCheckThreadList(tail(tail(rest)), macros);
        } else {
          return xaoCheckThreadList(rest, macros);
        }
      } else if (al_equal(hn, "cond")) {
        return xaoCheckThreadCond(args, macros);
      } else if ((al_equal(hn, "case") && pairp(args))) {
        const err = xaoCheckThreadExpr(head(args), macros);
        if ((err === null)) {
          return xaoCheckThreadCase(tail(args), macros);
        } else {
          return err;
        }
      } else if ((al_equal(hn, "pack-dyn") && al_truthy(xaoListLenEqFast(args, 2n)))) {
        return xaoCheckThreadExpr(head(tail(args)), macros);
      } else if ((al_equal(hn, "match") && pairp(args))) {
        const err = xaoCheckThreadExpr(head(args), macros);
        if ((err === null)) {
          return xaoCheckThreadMatch(tail(args), macros);
        } else {
          return err;
        }
      } else if (al_equal(hn, "recv-match")) {
        return xaoCheckThreadRecv(args, macros);
      } else if ((al_equal(hn, "if-some") || al_equal(hn, "when-some"))) {
        return xaoT18CheckThreadSome(args, macros);
      } else if ((al_equal(hn, "if-match") || al_equal(hn, "when-match"))) {
        return xaoT18CheckThreadIfmatch(args, macros);
      } else {
        return xaoCheckThreadList(args, macros);
      }
    }
  }
}

/** Validate ->> steps inside inline parameter refinement predicates. */
/** @param {unknown} macros */
function xaoCheckThreadParams(ps, macros) {
  if ((ps === null)) {
    return null;
  } else {
    const p = head(ps);
    if ((pairp(p) && al_truthy(xaoProperListP(p)) && (xaoProperListLen(p) === 3n))) {
      const err = xaoCheckThreadExpr(nth(2n, p), macros);
      if ((err === null)) {
        return xaoCheckThreadParams(tail(ps), macros);
      } else {
        return err;
      }
    } else {
      return xaoCheckThreadParams(tail(ps), macros);
    }
  }
}

/**
 * Validate ->> steps in a defun tail with in-scope type/effect params: at most one `-> ret` (its refinement predicate
 * checked) and one capability slot are skipped exactly like xao-split-def-parts, then the whole remaining tail is code.
 */
/** @param {unknown} macros */
function xaoCheckThreadDefRestWithEff(rest, tpset, epset, macros) {
  const hasRet = (
    pairp(rest) &&
    (
      symbolp(head(rest)) &&
      (
        al_equal(stringDowncase(al_str(head(rest))), "->") &&
        (pairp(tail(rest)) && pairp(tail(tail(rest))))
      )
    )
  );
  const pred = (al_truthy(hasRet) ? tail(xaoSplitRetRefinementWithEff(head(tail(rest)), tpset, epset)) : null);
  const err0 = ((pred === null) ? null : xaoCheckThreadExpr(pred, macros));
  const rem0 = (al_truthy(hasRet) ? tail(tail(rest)) : rest);
  const rem1 = ((pairp(rem0) && pairp(tail(rem0)) && al_truthy(xaoCapSlotP(head(rem0)))) ? tail(rem0) : rem0);
  if ((err0 === null)) {
    return xaoCheckThreadList(rem1, macros);
  } else {
    return err0;
  }
}

/**
 * Validate ->> steps across all top-level and module forms, skipping type/struct/data/import/export declarations
 * and the unevaluated arguments of calls to the known macros in `macros`.
 */
/** @param {unknown} macros */
function xaoCheckThreadTop(forms, macros) {
  if ((forms === null)) {
    return null;
  } else {
    const f = head(forms);
    const err = (((!pairp(f)) || (!al_truthy(xaoProperListP(f))) || (!symbolp(head(f)))) ? xaoCheckThreadExpr(f, macros) : (() => {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "newtype") ||
        al_equal(hn, "type") ||
        al_equal(hn, "import") ||
        al_equal(hn, "export"))) {
        return null;
      } else if ((al_equal(hn, "module") && pairp(tail(f)))) {
        return xaoCheckThreadTop(tail(tail(f)), macros);
      } else if (((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        (xaoProperListLen(f) >= 4n) &&
        al_truthy(xaoFnHdrValidP(head(tail(f)))) &&
        al_truthy(xaoProperListP(nth(2n, f))))) {
        const tpset = xaoTparamsSet(xaoFnHdrTparams(head(tail(f))), new Map());
        const epset = xaoEparamsSet(xaoFnHdrEparams(head(tail(f))), new Map());
        const pe = xaoCheckThreadParams(nth(2n, f), macros);
        if ((pe === null)) {
          return xaoCheckThreadDefRestWithEff(tail(tail(tail(f))), tpset, epset, macros);
        } else {
          return pe;
        }
      } else if ((al_equal(hn, "defmacro") && (xaoProperListLen(f) >= 4n))) {
        return xaoCheckThreadList(tail(tail(tail(f))), macros);
      } else if (((al_equal(hn, "law") || al_equal(hn, "bidi-law") || al_equal(hn, "verify-theorem")) &&
        (xaoProperListLen(f) >= 5n))) {
        return xaoCheckThreadList(tail(tail(tail(f))), macros);
      } else if ((al_equal(hn, "defvar") && (xaoProperListLen(f) === 3n))) {
        return xaoCheckThreadExpr(nth(2n, f), macros);
      } else {
        return xaoCheckThreadExpr(f, macros);
      }
    })());
    if ((err === null)) {
      return xaoCheckThreadTop(tail(forms), macros);
    } else {
      return err;
    }
  }
}

/** Clean error message for the first improper (dotted) code form found by xao-improper-code-m. */
/** @returns {string} */
function xaoImproperMsg(bad) {
  if ((pairp(bad) && al_eq(head(bad), sym("quote")))) {
    return "malformed quote: improper argument list";
  } else {
    return ("improper (dotted) list outside quote: " + formatSexp(xaoFlDec(bad)));
  }
}

/**
 * The lenient reader treats every non-reserved symbol in the input as a possible macro head.
 * Check that case on demand rather than collecting, sorting and filtering the whole symbol set.
 */
/** @param {unknown} macros @returns {boolean} */
function xaoReaderMacroP(hd, macros) {
  if ((macros === null)) {
    return (al_bool((!(hd === null))) && al_bool((!al_truthy(xaoMacroReservedP(hd)))));
  } else {
    return al_bool(macros.has(hd));
  }
}

/**
 * Reader core: builtin parse plus a first, lenient dotted-code check (any non-reserved head may be a macro, so only
 * special-form structure is checked), enough for import resolution to walk the forms safely.
 */
/** @param {string} src @returns {[boolean, unknown]} */
function xaoParseProgramRaw(src) {
  const r = xaoParseLisp(src);
  if ((head(r) === null)) {
    return r;
  } else {
    const bad = xaoImproperCodeM(tail(r), null);
    if ((bad === null)) {
      return r;
    } else {
      return cons(null, xaoImproperMsg(bad));
    }
  }
}

/** Names the compiler refuses as defmacro names (xa-umac-reserved-p), so a call headed by one is never a macro call. */
/** @returns {boolean} */
function xaoMacroReservedP(s) {
  const hn = stringDowncase(al_str(s));
  const n = al_len(hn);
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
                    al_equal(hn, "pack-dyn") ||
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
                                                                                                              (al_bool((n >= 5n)) && al_equal(al_sub(hn, 0n, 5n), "__xa_")) ||
                                                                                                              (
                                                                                                                (al_bool((n >= 6n)) && al_equal(al_sub(hn, 0n, 6n), "__xam_")) ||
                                                                                                                (al_bool((n >= 7n)) && al_equal(al_sub(hn, 0n, 7n), "xa-std-"))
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

/**
 * Post-resolution source checks (dotted code, then ->> shapes) outside macro-call arguments; returns an error or nil.
 * When the guard keeps the program verbatim (unresolved import, external or local strict mode) any non-reserved head
 * may be an unseen macro, so only special-form structure is checked.
 */
/** @param {readonly unknown[]} forms @param {string} src @param {readonly unknown[]} res @returns {unknown} */
function xaoCheckRes(forms, src, res) {
  const sc = xaoMgScanToplevel(forms, null, al_at(res, 0n));
  const fc = al_or(al_at(res, 1n), () => al_or(al_at(res, 4n), () => head(sc)));
  const macros = (al_truthy(fc) ? null : tail(sc));
  const bad = (al_truthy(fc) ? null : xaoImproperCodeM(forms, macros));
  if ((!(bad === null))) {
    return xaoImproperMsg(bad);
  } else if ((!(al_truthy(xaoStrContainsP(src, ">>")) || al_truthy(xaoStrContainsP(src, "|"))))) {
    return null;
  } else {
    return xaoCheckThreadTop(forms, macros);
  }
}

/**
 * Program reader: like xao-parse-lisp, but unquoted dotted code and malformed ->> are clean errors. File-system
 * free: in-file macros are known and any import counts as unresolved (the CLI uses xao-parse-program-file).
 */
/** @param {string} src @returns {[boolean, unknown]} */
function xaoParseProgram(src) {
  const r = xaoParseProgramRaw(src);
  if ((head(r) === null)) {
    return r;
  } else {
    const forms = tail(r);
    const res = [
      xaoMgCollect(forms, null, null, new Map()),
      al_bool((!(xaoMgImports(forms, null) === null))),
      null,
      null,
      null
    ];
    const err = xaoCheckRes(forms, src, res);
    if ((err === null)) {
      return r;
    } else {
      return cons(null, err);
    }
  }
}

