// [Alien pure view (ts) | 94 fns, 0 structs | 0 effectful]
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

/** Tests whether a quasiquote-lowered expression is a compile-time constant eligible for `quote` folding. */
export function xaQqConstP(e: unknown): unknown {
  return (
    al_bool((e === null)) ||
    (
      al_eq(e, true) ||
      (
        numberp(e) ||
        (
          stringp(e) ||
          (
            pairp(e) &&
            (al_eq(head(e), sym("quote")) && (pairp(tail(e)) && al_bool((tail(tail(e)) === null))))
          )
        )
      )
    )
  );
}

/** Extracts the runtime datum from a `quote` form or self-evaluating literal during quasiquote folding. */
export function xaQqConstVal(e: unknown): unknown {
  if ((pairp(e) && al_eq(head(e), sym("quote")))) {
    return nth(1n, e);
  } else {
    return e;
  }
}

/**
 * Smart quasiquote list constructor folding constant pairs into `quote` and coalescing into shadow-proof
 * `__xa_b_list` (<=64 args) or `__xa_b_append`.
 */
export function xaQqMkCons(a: unknown, b: unknown): unknown {
  if ((al_truthy(xaQqConstP(a)) && al_truthy(xaQqConstP(b)))) {
    return [sym("quote"), cons(xaQqConstVal(a), xaQqConstVal(b))];
  } else if ((b === null)) {
    return [sym("__xa_b_list"), a];
  } else if ((pairp(b) && al_eq(head(b), sym("__xa_b_list")) && (xaListLen(tail(b)) < 64n))) {
    return cons(sym("__xa_b_list"), cons(a, tail(b)));
  } else if ((pairp(b) && al_eq(head(b), sym("__xa_b_list")))) {
    return [sym("__xa_b_append"), [sym("__xa_b_list"), a], b];
  } else if ((pairp(b) &&
    al_eq(head(b), sym("__xa_b_append")) &&
    pairp(tail(b)) &&
    pairp(tail(tail(b))) &&
    (tail(tail(tail(b))) === null) &&
    pairp(nth(1n, b)) &&
    al_eq(head(nth(1n, b)), sym("__xa_b_list")))) {
    if ((xaListLen(tail(nth(1n, b))) < 64n)) {
      return [sym("__xa_b_append"), cons(sym("__xa_b_list"), cons(a, tail(nth(1n, b)))), nth(2n, b)];
    } else {
      return [sym("__xa_b_append"), [sym("__xa_b_list"), a], b];
    }
  } else if ((pairp(b) && al_eq(head(b), sym("__xa_b_append")))) {
    return [sym("__xa_b_append"), [sym("__xa_b_list"), a], b];
  } else if ((pairp(b) &&
    al_eq(head(b), sym("quote")) &&
    pairp(tail(b)) &&
    (tail(tail(b)) === null) &&
    al_truthy(xaAsmProperListP(nth(1n, b))))) {
    return [sym("__xa_b_append"), [sym("__xa_b_list"), a], b];
  } else {
    return [sym("__xa_b_cons"), a, b];
  }
}

/** Checks that `quasiquote`, `unquote`, or `unquote-splicing` carries exactly one operand. */
export function xaQqOneArgP(tl: unknown): unknown {
  return (pairp(tl) && al_bool((tail(tl) === null)));
}

/** Converts a raw vector into a list of its elements for quasiquote lowering. */
export function xaQqVecToList(v: unknown, i: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    return xaQqVecToList(v, (i - 1n), cons(al_vec_ref(v, i), acc));
  }
}

/**
 * Explicit-stack quasiquote element walker for `__xa_vec_lit` templates; handles depth-0 `,@` splicing
 * element-by-element without misinterpreting tail sublists as dotted unquote/quasiquote forms.
 */
export function xaQqVecEval(elems: unknown, depth: unknown, kstk: unknown): unknown {
  if ((elems === null)) {
    return xaQqCont(null, kstk);
  } else {
    const el = head(elems);
    const rest = tail(elems);
    if ((al_equal(depth, 0n) &&
      pairp(el) &&
      symbolp(head(el)) &&
      al_equal(stringDowncase(al_str(head(el))), "unquote-splicing"))) {
      if ((xaQqOneArgP(tail(el)) === null)) {
        throw new Error("Malformed unquote-splicing: expects 1 argument");
      } else {
        return xaQqVecEval(rest, 0n, cons([2n, nth(1n, el)], kstk));
      }
    } else {
      return xaQqEval(el, depth, cons([5n, rest, depth], kstk));
    }
  }
}

/** Explicit-stack quasiquote compiler tracking nesting depth and lowering `,`, `,@`, and `__xa_vec_lit` templates. */
export function xaQqEval(form: unknown, depth: unknown, kstk: unknown): unknown {
  if (vecp(form)) {
    return xaQqVecEval(xaQqVecToList(form, (al_len(form) - 1n), null), depth, cons([4n, null], kstk));
  } else if ((pairp(form) === null)) {
    const lit = (
      ((form === null) || al_eq(form, true) || numberp(form) || stringp(form))
        ? form
        : [sym("quote"), form]
    );
    return xaQqCont(lit, kstk);
  } else {
    const hd = head(form);
    const tl = tail(form);
    if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "__xa_vec_lit"))) {
      if ((xaAsmProperListP(tl) === null)) {
        throw new Error("Malformed vector literal");
      } else {
        return xaQqVecEval(tl, depth, cons([4n, null], kstk));
      }
    } else if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "unquote"))) {
      if ((xaQqOneArgP(tl) === null)) {
        throw new Error("Malformed unquote: expects 1 argument");
      } else if (al_equal(depth, 0n)) {
        return xaQqCont(head(tl), kstk);
      } else {
        return xaQqEval(head(tl), (depth - 1n), cons([3n, sym("unquote")], kstk));
      }
    } else if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "unquote-splicing"))) {
      if ((xaQqOneArgP(tl) === null)) {
        throw new Error("Malformed unquote-splicing: expects 1 argument");
      } else if (al_equal(depth, 0n)) {
        throw new Error("unquote-splicing (,@) only valid inside list quasiquote");
      } else {
        return xaQqEval(head(tl), (depth - 1n), cons([3n, sym("unquote-splicing")], kstk));
      }
    } else if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "quasiquote"))) {
      if ((xaQqOneArgP(tl) === null)) {
        throw new Error("Malformed quasiquote: expects 1 argument");
      } else {
        return xaQqEval(head(tl), (depth + 1n), cons([3n, sym("quasiquote")], kstk));
      }
    } else if ((al_equal(depth, 0n) &&
      pairp(hd) &&
      symbolp(head(hd)) &&
      al_equal(stringDowncase(al_str(head(hd))), "unquote-splicing"))) {
      if ((xaQqOneArgP(tail(hd)) === null)) {
        throw new Error("Malformed unquote-splicing: expects 1 argument");
      } else {
        return xaQqEval(tl, 0n, cons([2n, nth(1n, hd)], kstk));
      }
    } else {
      return xaQqEval(hd, depth, cons([0n, tl, depth], kstk));
    }
  }
}

/** Continuation handler for `xa-qq-eval` assembling folded cons/list/append trees, splice checks, and vector builds. */
export function xaQqCont(val: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      return xaQqEval(nth(1n, fr), nth(2n, fr), cons([1n, val], rem));
    } else if (al_equal(kind, 1n)) {
      return xaQqCont(xaQqMkCons(nth(1n, fr), val), rem);
    } else if (al_equal(kind, 2n)) {
      const spl = xaQqSpliceChk(nth(1n, fr));
      return xaQqCont(((val === null) ? spl : [sym("__xa_b_append"), spl, val]), rem);
    } else if (al_equal(kind, 4n)) {
      const vres = (
        al_truthy(xaQqConstP(val))
          ? cons(sym("__xa_vec_lit"), xaQqConstVal(val))
          : [sym("__xa_b_apply"), sym("__xa_b_vec"), val]
      );
      return xaQqCont(vres, rem);
    } else if (al_equal(kind, 5n)) {
      return xaQqVecEval(nth(1n, fr), nth(2n, fr), cons([1n, val], rem));
    } else {
      return xaQqCont(xaQqMkCons([sym("quote"), nth(1n, fr)], xaQqMkCons(val, null)), rem);
    }
  }
}

/** run-time check of a ,@ operand: one non-allocating pass over the list (xa-std-proper-list-p), same error text as alien-eval */
export function xaQqSpliceChk(x: unknown): unknown {
  return [
    sym("let"),
    [[sym("__xa_qs"), x]],
    [
      sym("if"),
      [sym("xa-std-proper-list-p"), sym("__xa_qs")],
      sym("__xa_qs"),
      [
        sym("__xa_b_error"),
        [
          sym("__xa_b_cat"),
          "unquote-splicing: expected proper list, got ",
          [sym("__xa_b_format-sexp"), sym("__xa_qs")]
        ]
      ]
    ]
  ];
}

/** Entry point validating 1-arg `quasiquote` and lowering its template via `xa-qq-eval`. */
export function xaQqExpandArgs(args: unknown): unknown {
  if ((xaQqOneArgP(args) === null)) {
    throw new Error("Malformed quasiquote: expects 1 argument");
  } else {
    return xaQqEval(head(args), 0n, null);
  }
}

/** Expands a `quasiquote` form, checks sandbox size limits, and recursively macro-expands the lowered AST. */
export function xaMacRwQq(args: unknown, kstk: unknown, stbl: unknown, gid: unknown): unknown {
  const form = xaQqExpandArgs(args);
  const _sbx = xaMacSbxChk(form, stbl);
  return xaMacRwEval(form, kstk, stbl, gid);
}

/** True when `x` is the symbol `map` (case-insensitive). */
export function xaMacSymIsMapP(x: unknown): unknown {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), "map")));
}

/** True when a parameter list (`x`, `(x T ...)`, or dotted rest) binds the name `map`. */
export function xaMacParamsBindMapP(ps: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (symbolp(ps)) {
    return xaMacSymIsMapP(ps);
  } else if ((pairp(ps) === null)) {
    return null;
  } else if (al_truthy((() => {
    const p = head(ps);
    return al_or(xaMacSymIsMapP(p), () => (pairp(p) ? xaMacSymIsMapP(head(p)) : null));
  })())) {
    return true;
  } else {
    return xaMacParamsBindMapP(tail(ps));
  }
}

/** True when any binding in a `let`/`let*`/`par-let` binding list binds `map`. */
export function xaMacBndsBindMapP(bs: unknown): unknown {
  if ((pairp(bs) === null)) {
    return null;
  } else if (al_truthy((() => {
    const b = head(bs);
    return (pairp(b) ? xaMacSymIsMapP(xaMacBndVar(b)) : null);
  })())) {
    return true;
  } else {
    return xaMacBndsBindMapP(tail(bs));
  }
}

/** True when a `match`/`recv-match` pattern may bind `map` (plain binder or `:map` pun). */
export function xaMacPatBindsMapP(pat: unknown): unknown {
  return al_bool((!(xaSbHasP("map", xaMacPatSymsAvl([pat], null)) === null)));
}

/** True when any top-level definition in `forms` defines a bare function or global named `map`. */
export function xaMacFormsDefMapP(forms: unknown): unknown {
  if ((pairp(forms) === null)) {
    return null;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      pairp(tail(f)) &&
      al_truthy(xaStrIn(stringDowncase(al_str(head(f))), "def", "def-", "defun", "defun-local", "defvar")) &&
      al_truthy(xaMacSymIsMapP(xaDefHdrName(nth(1n, f)))))) {
      return true;
    } else {
      return xaMacFormsDefMapP(tail(forms));
    }
  }
}

/**
 * Returns `(stbl' . kstk')`: when `cond-p` holds and `map` is not already shadowed in `stbl`, marks
 * `" ?map_shad"` and pushes a restore frame (`kind 13`) onto `kstk`.
 */
export function xaMacWithMapShad(condP: unknown, stbl: unknown, kstk: unknown): unknown {
  if ((al_truthy(condP) && (xaSbGetVal(" ?map_shad", stbl) === null))) {
    return cons(xaAvlPut(" ?map_shad", true, stbl), cons([13n, stbl], kstk));
  } else {
    return cons(stbl, kstk);
  }
}

/**
 * Main explicit-stack macro-expansion evaluator dispatching special forms, `match`, `recv-match`,
 * `par-let`, `->>`, and `map`.
 */
export function xaMacRwEval(expr: unknown, kstk: unknown, stbl: unknown, gid: unknown): unknown {
  if ((pairp(expr) === null)) {
    return xaMacRwCont(expr, kstk, stbl, gid);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((symbolp(hd) === null)) {
      return xaMacRwList(expr, kstk, stbl, gid);
    } else {
      const hn = stringDowncase(al_str(hd));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaMacRwCont(expr, kstk, stbl, gid);
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
        return xaMacRwLet(hd, args, kstk, stbl, gid);
      } else if (al_equal(hn, "par-let")) {
        return xaMacRwParLet(args, kstk, stbl, gid);
      } else if (al_equal(hn, "future")) {
        return xaMacRwFuture(args, kstk, stbl, gid);
      } else if (al_equal(hn, "->>")) {
        return xaMacRwThread(args, kstk, stbl, gid);
      } else if (al_equal(hn, "quasiquote")) {
        return xaMacRwQq(args, kstk, stbl, gid);
      } else if (al_equal(hn, "unquote")) {
        throw new Error("Syntax error: unquote outside quasiquote");
      } else if (al_equal(hn, "unquote-splicing")) {
        throw new Error("Syntax error: unquote-splicing outside quasiquote");
      } else if (al_equal(hn, "cond")) {
        return xaMacRwCond(hd, args, kstk, stbl, gid);
      } else if (al_equal(hn, "lambda")) {
        const lh = xaParseLambdaHdr(args);
        const pfx = (al_truthy(nth(2n, lh)) ? [hd, nth(0n, lh), sym("->"), nth(3n, lh)] : [hd, nth(0n, lh)]);
        const sc = xaMacWithMapShad(xaMacParamsBindMapP(nth(0n, lh)), stbl, cons([1n, pfx], kstk));
        return xaMacRwList(nth(4n, lh), tail(sc), head(sc), gid);
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
        const nhd = (al_equal(hn, "bind") ? sym("mv-let") : hd);
        if ((pairp(args) && pairp(tail(args)) && al_truthy(xaMacParamsBindMapP(head(args))))) {
          return xaMacRwEval(nth(1n, args), cons([14n, nhd, head(args), tail(tail(args))], kstk), stbl, gid);
        } else {
          return xaMacRwList(tail(args), cons([1n, [nhd, head(args)]], kstk), stbl, gid);
        }
      } else if (al_equal(hn, "__xa_setq")) {
        return xaMacRwList(tail(args), cons([1n, [hd, head(args)]], kstk), stbl, gid);
      } else if (al_equal(hn, "case")) {
        return xaMacRwEval(head(args), cons([5n, hd, tail(args)], kstk), stbl, gid);
      } else if (al_equal(hn, "match")) {
        return xaMacRwEval(head(args), cons([6n, tail(args)], kstk), stbl, gid);
      } else if (al_truthy(xaStrIn(hn, "if-some", "when-some", "if-match", "when-match"))) {
        const bf = xaMpatBindingForm(hn, args, gid);
        return xaMacRwEval(head(bf), kstk, stbl, tail(bf));
      } else if (al_equal(hn, "recv-match")) {
        const parsed = xaMacParseRecvRaw(args, null, null, null);
        return xaMacRwClausesMode(xaMacRecvToClauses(parsed), true, cons([9n], kstk), stbl, gid);
      } else if ((al_equal(hn, "map") &&
        al_truthy(xaMacEvenLenP(args)) &&
        (xaSbGetVal(" ?map_shad", stbl) === null))) {
        if ((args === null)) {
          return xaMacRwCont([sym("__xa_b_make-map")], kstk, stbl, gid);
        } else {
          return xaMacRwList(args, cons([8n], kstk), stbl, gid);
        }
      } else {
        return xaMacRwList(args, cons([1n, [hd]], kstk), stbl, gid);
      }
    }
  }
}

/**
 * Continuation machine for `xa-mac-rw-eval` rebuilding rewritten forms, `__xa_uniq` tags, match trees, and
 * parallel thunks.
 */
export function xaMacRwCont(val: unknown, kstk: unknown, stbl: unknown, gid: unknown): unknown {
  if ((kstk === null)) {
    return cons(val, gid);
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaMacRwCont(reverse(ndone), rem, stbl, gid);
      } else {
        return xaMacRwEval(head(todo), cons([0n, ndone, tail(todo)], rem), stbl, gid);
      }
    } else if (al_equal(kind, 1n)) {
      return xaMacRwCont(xaAppendFast(nth(1n, fr), val), rem, stbl, gid);
    } else if (al_equal(kind, 2n)) {
      const hd = nth(1n, fr);
      const tinfo = nth(6n, fr);
      const bval = ((tinfo === null) ? val : [sym("__xa_uniq"), head(tinfo), val, [sym("quote"), tail(tinfo)]]);
      const ndone = cons([nth(5n, fr), bval], nth(2n, fr));
      const btodo = nth(3n, fr);
      const body = nth(4n, fr);
      const isStar = al_equal(stringDowncase(al_str(hd)), "let*");
      if ((btodo === null)) {
        const sc = xaMacWithMapShad((al_truthy(isStar) ? xaMacSymIsMapP(nth(5n, fr)) : xaMacBndsBindMapP(ndone)), stbl, cons([1n, [hd, reverse(ndone)]], rem));
        return xaMacRwList(body, tail(sc), head(sc), gid);
      } else {
        const bn = head(btodo);
        const sc = xaMacWithMapShad((al_truthy(isStar) ? xaMacSymIsMapP(nth(5n, fr)) : null), stbl, rem);
        return xaMacRwEval(nth(1n, bn), cons([2n, hd, ndone, tail(btodo), body, xaMacBndVar(bn), xaMacRwBndTypeIn(bn, head(sc))], tail(sc)), head(sc), gid);
      }
    } else if (al_equal(kind, 3n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaMacRwCont(reverse(ndone), rem, stbl, gid);
      } else {
        return xaMacRwList(head(todo), cons([3n, ndone, tail(todo)], rem), stbl, gid);
      }
    } else if (al_equal(kind, 4n)) {
      const ncl = cons(nth(3n, fr), val);
      const ndone = cons(ncl, nth(1n, fr));
      const todo = nth(2n, fr);
      const patP = xaNthSafe(4n, fr);
      if ((todo === null)) {
        return xaMacRwCont(reverse(ndone), rem, stbl, gid);
      } else {
        const nxt = head(todo);
        const k1 = cons([4n, ndone, tail(todo), head(nxt), patP], rem);
        const sc = xaMacWithMapShad((al_truthy(patP) ? xaMacPatBindsMapP(head(nxt)) : null), stbl, k1);
        return xaMacRwList(tail(nxt), tail(sc), head(sc), gid);
      }
    } else if (al_equal(kind, 5n)) {
      return xaMacRwClauses(nth(2n, fr), cons([1n, [nth(1n, fr), val]], rem), stbl, gid);
    } else if (al_equal(kind, 6n)) {
      return xaMacRwClausesMode(nth(1n, fr), true, cons([7n, val], rem), stbl, gid);
    } else if (al_equal(kind, 7n)) {
      const mr = xaMacExpandMatch(nth(1n, fr), val, stbl, gid);
      return xaMacRwCont(head(mr), rem, stbl, tail(mr));
    } else if (al_equal(kind, 8n)) {
      return xaMacRwCont(xaMacBuildMapPut(val, [sym("__xa_b_make-map")]), rem, stbl, gid);
    } else if (al_equal(kind, 9n)) {
      const mr = xaMacExpandRecvMatch(val, stbl, gid);
      return xaMacRwCont(head(mr), rem, stbl, tail(mr));
    } else if (al_equal(kind, 10n)) {
      const form = [sym("__xa_future"), [sym("lambda"), null, val]];
      const _chk = xaMacSbxChk(form, stbl);
      return xaMacRwCont(form, rem, stbl, gid);
    } else if (al_equal(kind, 11n)) {
      const ndone = cons(val, nth(1n, fr));
      const btodo = nth(2n, fr);
      const lhss = nth(3n, fr);
      const body = nth(4n, fr);
      if ((btodo === null)) {
        const sc = xaMacWithMapShad(xaMacParamsBindMapP(lhss), stbl, cons([12n, reverse(lhss), reverse(ndone)], rem));
        return xaMacRwList(body, tail(sc), head(sc), gid);
      } else {
        const bn = head(btodo);
        return xaMacRwEval(nth(1n, bn), cons([11n, ndone, tail(btodo), cons(head(bn), lhss), body], rem), stbl, gid);
      }
    } else if (al_equal(kind, 13n)) {
      return xaMacRwCont(val, rem, nth(1n, fr), gid);
    } else if (al_equal(kind, 14n)) {
      const sc = xaMacWithMapShad(true, stbl, cons([1n, [nth(1n, fr), nth(2n, fr), val]], rem));
      return xaMacRwList(nth(3n, fr), tail(sc), head(sc), gid);
    } else {
      const lhss = nth(1n, fr);
      const vals = nth(2n, fr);
      if ((lhss === null)) {
        const form = cons(sym("let"), cons(null, val));
        const _chk = xaMacSbxChk(form, stbl);
        return xaMacRwCont(form, rem, stbl, gid);
      } else {
        const gs = xaMacGensymPfx("__pl_", gid);
        const gsym = head(gs);
        const gid1 = tail(gs);
        const thunks = xaMacParBuildThunks(lhss, vals, stbl, null);
        const extbnds = xaMacParBuildExtracts(lhss, gsym, 0n, stbl, null);
        const inner = cons(sym("let"), cons(extbnds, val));
        const form = [sym("let"), [[gsym, [sym("__xa_par_run"), cons(sym("__xa_par_vec"), thunks)]]], inner];
        const _chk = xaMacSbxChk(form, stbl);
        return xaMacRwCont(form, rem, stbl, gid1);
      }
    }
  }
}

/** Macro-expands any refinement predicate expressions attached to typed `defun` parameters. */
export function xaMacRwParamPreds(ps: unknown, stbl: unknown, gid: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(acc), gid);
  } else {
    const p = head(ps);
    if ((pairp(p) && pairp(tail(p)) && pairp(tail(tail(p))))) {
      const pred = nth(2n, p);
      if (al_truthy(xaMacHasMatchLoop([pred]))) {
        const rw = xaMacRwEval(pred, null, stbl, gid);
        return xaMacRwParamPreds(tail(ps), stbl, tail(rw), cons([nth(0n, p), nth(1n, p), head(rw)], acc));
      } else {
        return xaMacRwParamPreds(tail(ps), stbl, gid, cons(p, acc));
      }
    } else {
      return xaMacRwParamPreds(tail(ps), stbl, gid, cons(p, acc));
    }
  }
}

/**
 * Macro-expands the parameter and return refinement predicates of the helpers a `struct` / `data` expansion just
 * emitted, the forms of `nacc` ahead of `prev`, as the definition arm does for a written `def`. A field invariant
 * holding a typed `let`, `bind`, `match` or other sugar reached the generated constructor, accessor and updater
 * contracts raw, and `-O2` rejected them ("Malformed let form"). Returns `(forms . gid)`.
 */
export function xaMacRwGenPreds(nacc: unknown, prev: unknown, stbl: unknown, gid: unknown, racc: unknown): unknown {
  if ((al_eq(nacc, prev) || (pairp(nacc) === null))) {
    return cons(xaRevPrepend(racc, nacc), gid);
  } else {
    const r = xaMacRwGenDefun(head(nacc), stbl, gid);
    return xaMacRwGenPreds(tail(nacc), prev, stbl, tail(r), cons(head(r), racc));
  }
}

/**
 * One generated helper `(defun hdr params -> ret body)` with its parameter and return predicates macro-expanded under
 * the helper's own type parameters, or the form itself when none needs it. Returns `(form . gid)`.
 */
export function xaMacRwGenDefun(f: unknown, stbl: unknown, gid: unknown): unknown {
  if (((
    pairp(f) &&
    (
      symbolp(head(f)) &&
      (al_equal(al_str(head(f)), "defun") && (pairp(tail(f)) && pairp(tail(tail(f)))))
    )
  ) === null)) {
    return cons(f, gid);
  } else {
    const sig = xaSplitDefunSig(tail(tail(tail(f))));
    const hasret = nth(0n, sig);
    if (((xaMacParamsNeedP(nth(2n, f)) === null) && (xaMacRetNeedsP(hasret, nth(1n, sig)) === null))) {
      return cons(f, gid);
    } else {
      const hdr = nth(1n, f);
      const tps = (pairp(hdr) ? nth(2n, xaParseFnHdr(hdr, "Function error")) : null);
      const fnstbl = (pairp(hdr) ? xaAvlPut("__fn_tparams", xaStrListToAvl(tps, null), stbl) : stbl);
      const rwp = xaMacRwParamPreds(nth(2n, f), fnstbl, gid, null);
      const rwr = xaMacRwRetPred(hasret, nth(1n, sig), fnstbl, tail(rwp));
      const withcap = (al_truthy(nth(2n, sig)) ? cons(nth(3n, sig), nth(4n, sig)) : nth(4n, sig));
      const nrest = (al_truthy(hasret) ? cons(sym("->"), cons(head(rwr), withcap)) : withcap);
      return cons(cons(head(f), cons(hdr, cons(head(rwp), nrest))), tail(rwr));
    }
  }
}

/** Macro-expands an optional return-type refinement predicate while leaving plain/generic return types untouched. */
export function xaMacRwRetPred(hasret: unknown, rawret: unknown, stbl: unknown, gid: unknown): unknown {
  if ((hasret === null)) {
    return cons(rawret, gid);
  } else {
    const fntp = (
      (stbl === null)
        ? null
        : (() => {
          const h = xaAvlGet("__fn_tparams", stbl);
          if ((h === null)) {
            return null;
          } else {
            return tail(h);
          }
        })()
    );
    const sp = xaSplitRetRefinementTp(rawret, stbl, null, fntp);
    if ((tail(sp) === null)) {
      return cons(rawret, gid);
    } else if (al_truthy(xaMacHasMatchLoop([tail(sp)]))) {
      const rw = xaMacRwEval(tail(sp), null, stbl, gid);
      return cons([head(sp), head(rw)], tail(rw));
    } else {
      return cons(rawret, gid);
    }
  }
}

/** Adds the names bound by a parameter list (bare symbols and `(name T ...)` entries) to an AVL set. */
export function xaMacParamNamesAvl(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    if ((symbolp(ps) && (!(ps === null)))) {
      return xaAvlPut(stringDowncase(al_str(ps)), true, acc);
    } else {
      return acc;
    }
  } else {
    const p = head(ps);
    return xaMacParamNamesAvl(tail(ps), ((symbolp(p) && (!(p === null))) ? xaAvlPut(stringDowncase(al_str(p)), true, acc) : ((pairp(p) && symbolp(head(p)) && (!(head(p) === null))) ? xaAvlPut(stringDowncase(al_str(head(p))), true, acc) : acc)));
  }
}

/** Adds the binder names of a `let`/`let*`/`par-let` binding list (plain or typed binders) to an AVL set. */
export function xaMacBndNamesAvl(bnds: unknown, acc: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return acc;
  } else {
    const b = head(bnds);
    const v = (symbolp(b) ? b : (pairp(b) ? xaMacBndVar(b) : null));
    return xaMacBndNamesAvl(tail(bnds), ((symbolp(v) && (!(v === null))) ? xaAvlPut(stringDowncase(al_str(v)), true, acc) : acc));
  }
}

/** Adds every symbol of a pattern (any of them may be a pattern variable, including `:kw` puns) to an AVL set. */
export function xaMacPatSymsAvl(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const p = head(stk);
    if (pairp(p)) {
      return xaMacPatSymsAvl(cons(head(p), cons(tail(p), tail(stk))), acc);
    } else if ((symbolp(p) && (!(p === null)))) {
      const s = stringDowncase(al_str(p));
      const acc1 = xaAvlPut(s, true, acc);
      const acc2 = (
        ((al_len(s) >= 2n) && al_equal(al_at(s, 0n), 58n))
          ? xaAvlPut(al_sub(s, 1n, al_len(s)), true, acc1)
          : acc1
      );
      return xaMacPatSymsAvl(tail(stk), acc2);
    } else {
      return xaMacPatSymsAvl(tail(stk), acc);
    }
  }
}

/** Adds the pattern symbols of every `match`/`recv-match` clause to an AVL set. */
export function xaMacClsPatSymsAvl(cls: unknown, acc: unknown): unknown {
  if ((pairp(cls) === null)) {
    return acc;
  } else if (pairp(head(cls))) {
    return xaMacClsPatSymsAvl(tail(cls), xaMacPatSymsAvl([head(head(cls))], acc));
  } else {
    return xaMacClsPatSymsAvl(tail(cls), acc);
  }
}

/**
 * Explicit-stack scan collecting every name a definition body may rebind or assign: let/lambda/bind binders,
 * nested definition names and parameters, match/recv-match pattern symbols, and setq/defvar targets.
 */
export function xaMacBodyBinders(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((pairp(e) === null)) {
      return xaMacBodyBinders(rem, acc);
    } else {
      const hd = head(e);
      const args = tail(e);
      const hn = ((symbolp(hd) && (!(hd === null))) ? stringDowncase(al_str(hd)) : "");
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaMacBodyBinders(rem, acc);
      } else {
        const nacc = ((pairp(args) === null) ? acc : ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) ? xaMacBndNamesAvl(head(args), acc) : ((al_equal(hn, "lambda") || al_equal(hn, "mv-let") || al_equal(hn, "bind")) ? xaMacParamNamesAvl(head(args), acc) : ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "defmacro")) ? xaMacParamNamesAvl((pairp(tail(args)) ? nth(1n, args) : null), xaMacParamNamesAvl([head(args)], acc)) : ((al_equal(hn, "setq") || al_equal(hn, "__xa_setq") || al_equal(hn, "defvar")) ? xaMacParamNamesAvl([head(args)], acc) : ((al_equal(hn, "if-some") ||
          al_equal(hn, "when-some") ||
          al_equal(hn, "if-match") ||
          al_equal(hn, "when-match") ||
          al_equal(hn, "for") ||
          al_equal(hn, "dotimes") ||
          al_equal(hn, "dolist")) ? xaMacPatSymsAvl([head(args)], acc) : (al_equal(hn, "match") ? xaMacClsPatSymsAvl(tail(args), acc) : (al_equal(hn, "recv-match") ? xaMacClsPatSymsAvl(args, acc) : acc))))))));
        return xaMacBodyBinders(xaFfiPushAny(e, rem), nacc);
      }
    }
  }
}

/** Collects `name -> raw type` for the typed parameters `(name T ...)` that the body never rebinds. */
export function xaMacTypedParams(params: unknown, rebound: unknown, acc: unknown): unknown {
  if ((pairp(params) === null)) {
    return acc;
  } else {
    const p = head(params);
    const nacc = (
      (pairp(p) &&
        symbolp(head(p)) &&
        (!(head(p) === null)) &&
        pairp(tail(p)) &&
        (xaSbHasP(stringDowncase(al_str(head(p))), rebound) === null))
        ? xaAvlPut(stringDowncase(al_str(head(p))), nth(1n, p), acc)
        : acc
    );
    return xaMacTypedParams(tail(params), rebound, nacc);
  }
}

/**
 * Scopes a definition body's macro table with typed parameters that are never rebound. Untyped definitions
 * cannot contribute an ADT type argument, so they do not need a whole-body binder scan.
 */
export function xaMacDefScopeStbl(params: unknown, body: unknown, stbl: unknown): unknown {
  const typed = xaMacTypedParams(params, null, null);
  const scoped = (
    (typed === null)
      ? null
      : (() => {
        const rebound = xaMacBodyBinders(body, null);
        if ((rebound === null)) {
          return typed;
        } else {
          return xaMacTypedParams(params, rebound, null);
        }
      })()
  );
  return xaAvlPut(" ?mtparams", scoped, stbl);
}

/** Count only the new output spine cells and their forms. Its unchanged suffix is already counted. */
export function xaMacTopCountNew(acc: unknown, prev: unknown, cnt: unknown, lim: unknown): unknown {
  if ((cnt > lim)) {
    throw new Error("Sandbox error: expanded expression too large");
  } else if (al_eq(acc, prev)) {
    return cnt;
  } else {
    return xaMacTopCountNew(tail(acc), prev, xaMacCountNodesSpine(head(acc), null, (cnt + 1n), lim), lim);
  }
}

/**
 * Scopes `stbl` with `__fn_tparams` when a `__xa_mod_top` form wraps a generic `def`/`defun`, so `let` binder
 * validation inside module-scoped generics sees the function's type parameters.
 */
export function xaMacModTopStbl(inner: unknown, stbl: unknown): unknown {
  if ((pairp(inner) &&
    symbolp(head(inner)) &&
    pairp(tail(inner)) &&
    pairp(nth(1n, inner)) &&
    al_truthy(xaStrIn(stringDowncase(al_str(head(inner))), "def", "def-", "defun", "defun-local")))) {
    const hi = xaParseFnHdr(nth(1n, inner), "Function error");
    return xaAvlPut("__fn_tparams", xaStrListToAvl(nth(2n, hi), null), stbl);
  } else {
    return stbl;
  }
}

/** Check the size of newly emitted forms before expanding the next top-level form. */
export function xaMacTopNext(forms: unknown, stbl: unknown, gid: unknown, acc: unknown, prev: unknown, lim: unknown, cnt: unknown): unknown {
  const n = ((lim === null) ? cnt : xaMacTopCountNew(acc, prev, cnt, lim));
  return xaMacExpandTopCounted(forms, stbl, gid, acc, lim, n);
}

/** Iterate the top-level expansion, retaining the sandbox node count across steps. */
export function xaMacExpandTopCounted(forms: unknown, stbl: unknown, gid: unknown, acc: unknown, lim: unknown, cnt: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = al_str(head(f));
      if (al_truthy(xaNtCarrierP(f))) {
        const r = xaMacRwGenPreds(xaNtExpandDecl(f, stbl, acc), acc, stbl, gid, null);
        return xaMacTopNext(rem, stbl, tail(r), head(r), acc, lim, cnt);
      } else if ((al_equal(hn, "defstruct") || al_equal(hn, "struct"))) {
        const r = xaMacRwGenPreds(xaMacExpandDefstruct(f, stbl, acc), acc, stbl, gid, null);
        return xaMacTopNext(rem, stbl, tail(r), head(r), acc, lim, cnt);
      } else if (al_equal(hn, "data")) {
        const r = xaMacRwGenPreds(xaMacExpandData(f, stbl, acc), acc, stbl, gid, null);
        return xaMacTopNext(rem, stbl, tail(r), head(r), acc, lim, cnt);
      } else if ((al_equal(hn, "export") ||
        al_equal(hn, "extern-c") ||
        al_equal(hn, "export-c") ||
        al_equal(hn, "__xa_mod_priv_meta") ||
        al_equal(hn, "__xa_struct_meta") ||
        al_equal(hn, "__xa_data_meta") ||
        al_equal(hn, "__xa_type_meta") ||
        al_equal(hn, "__xa_newtype_meta"))) {
        return xaMacTopNext(rem, stbl, gid, cons(f, acc), acc, lim, cnt);
      } else if (al_equal(hn, "__xa_mod_top")) {
        const inner = nth(2n, f);
        if ((xaMacHasMatchLoop([inner]) === null)) {
          return xaMacTopNext(rem, stbl, gid, cons(f, acc), acc, lim, cnt);
        } else {
          const rw = xaMacRwEval(inner, null, xaMacModTopStbl(inner, stbl), gid);
          return xaMacTopNext(rem, stbl, tail(rw), cons([sym("__xa_mod_top"), nth(1n, f), head(rw)], acc), acc, lim, cnt);
        }
      } else if ((al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "def") ||
        al_equal(hn, "def-"))) {
        const normhd = ((al_equal(hn, "def") || al_equal(hn, "defun")) ? sym("defun") : sym("defun-local"));
        const hdr = nth(1n, f);
        const fnstbl = (
          pairp(hdr)
            ? (() => {
              const hi = xaParseFnHdr(hdr, "Function error");
              return xaAvlPut("__fn_tparams", xaStrListToAvl(nth(2n, hi), null), stbl);
            })()
            : stbl
        );
        const sig = xaSplitDefunSig(tail(tail(tail(f))));
        const hasret = nth(0n, sig);
        const rawret = nth(1n, sig);
        const hascap = nth(2n, sig);
        const rawcap = nth(3n, sig);
        const body = nth(4n, sig);
        const bodyNeeds = xaMacHasMatchLoop(body);
        if (((bodyNeeds === null) &&
          (xaMacParamsNeedP(nth(2n, f)) === null) &&
          (xaMacRetNeedsP(hasret, rawret) === null))) {
          const nf = ((al_equal(hn, "def") || al_equal(hn, "def-")) ? cons(normhd, tail(f)) : f);
          return xaMacTopNext(rem, stbl, gid, cons(nf, acc), acc, lim, cnt);
        } else {
          const rwp = xaMacRwParamPreds(nth(2n, f), fnstbl, gid, null);
          const rwr = xaMacRwRetPred(hasret, rawret, fnstbl, tail(rwp));
          const bodyStbl = (() => {
            const s0 = xaMacDefScopeStbl(nth(2n, f), body, fnstbl);
            if ((al_truthy(xaMacParamsBindMapP(nth(2n, f))) && (xaSbGetVal(" ?map_shad", s0) === null))) {
              return xaAvlPut(" ?map_shad", true, s0);
            } else {
              return s0;
            }
          })();
          const rw = (al_truthy(bodyNeeds) ? xaMacRwList(body, null, bodyStbl, tail(rwr)) : cons(body, tail(rwr)));
          const withcap = (al_truthy(hascap) ? cons(rawcap, head(rw)) : head(rw));
          const nrest = (al_truthy(hasret) ? cons(sym("->"), cons(head(rwr), withcap)) : withcap);
          const nf = cons(normhd, cons(hdr, cons(head(rwp), nrest)));
          return xaMacTopNext(rem, stbl, tail(rw), cons(nf, acc), acc, lim, cnt);
        }
      } else if ((xaMacHasMatchLoop([f]) === null)) {
        return xaMacTopNext(rem, stbl, gid, cons(f, acc), acc, lim, cnt);
      } else {
        const rw = xaMacRwEval(f, null, stbl, gid);
        return xaMacTopNext(rem, stbl, tail(rw), cons(head(rw), acc), acc, lim, cnt);
      }
    } else if ((xaMacHasMatchLoop([f]) === null)) {
      return xaMacTopNext(rem, stbl, gid, cons(f, acc), acc, lim, cnt);
    } else {
      const rw = xaMacRwEval(f, null, stbl, gid);
      return xaMacTopNext(rem, stbl, tail(rw), cons(head(rw), acc), acc, lim, cnt);
    }
  }
}

/** Lower top-level sugar and enforce the same size bound after each step, without rescanning prior output. */
export function xaMacExpandTopLoop(forms: unknown, stbl: unknown, gid: unknown, acc: unknown): unknown {
  const stbl1 = (
    (al_truthy(xaMacFormsDefMapP(forms)) && (xaSbGetVal(" ?map_shad", stbl) === null))
      ? xaAvlPut(" ?map_shad", true, stbl)
      : stbl
  );
  const hit = xaAvlGet("__sbx_nodelim", stbl1);
  const lim = tail(hit);
  const cnt = ((hit === null) ? 0n : xaMacCountNodesSpine(acc, null, 0n, lim));
  if ((al_truthy(hit) && (cnt > lim))) {
    throw new Error("Sandbox error: expanded expression too large");
  } else {
    return xaMacExpandTopCounted(forms, stbl1, gid, acc, lim, cnt);
  }
}

/** Whitelist of compiler-synthesized `__xa_*` internal ops forbidden in raw user source code. */
export function xaInternalOpNameP(hn: unknown): unknown {
  return xaStrIn(
    hn,
    "__xa_raw_f64_struct",
    "__xa_raw_f64_ref",
    "__xa_raw_i64_struct",
    "__xa_raw_i64_ref",
    "__xa_raw_f64_struct_p",
    "__xa_raw_i64_struct_p",
    "__xa_plain_vec_p",
    "__xa_lam_ret",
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
    "__xa_mod_meta",
    "__xa_mod_top",
    "__xa_contract_fail",
    "__xa_contract_nonnegative",
    "__xa_contract_assert",
    "__xa_contract_check",
    "__xa_str_range_eq",
    "__xa_str_range_to_str",
    "__xa_slice_chk",
    "__xa_struct_meta",
    "__xa_data_meta",
    "__xa_type_meta",
    "__xa_par_run",
    "__xa_future",
    "__xa_par_vec",
    "__xa_par_ref",
    "__xa_ffi_cb",
    "__xa_ntbase",
    "__xa_ntu",
    "__xa_ntb",
    "__xa_ntwrap",
    "__xa_ntunwrap",
    "__xa_newtype_meta"
  );
}

/** Tests whether an identifier uses the `__xa_licm_` prefix exempted for compiler-hoisted LICM bindings. */
export function xaChkLicmPfxP(s: unknown): unknown {
  return (
    al_bool((al_len(s) >= 10n)) &&
    (
      al_bool((al_at(s, 0n) === 95n)) &&
      (al_bool((al_at(s, 1n) === 95n)) && al_equal(al_sub(stringDowncase(s), 0n, 10n), "__xa_licm_"))
    )
  );
}

/** Tests whether an identifier starts with the reserved `xa-std-` embedded-stdlib prefix (case-insensitive). */
export function xaChkStdBindP(s: unknown): unknown {
  return (
    (al_len(s) >= 7n)
      ? (
        al_truthy((() => {
          const c0 = al_at(s, 0n);
          return (al_bool((c0 === 120n)) || al_bool((c0 === 88n)));
        })())
          ? al_equal(al_sub(stringDowncase(s), 0n, 7n), "xa-std-")
          : null
      )
      : null
  );
}

/** Rejects local binders naming reserved `__xa_*` compiler internals, `quote`, or `xa-std-*` stdlib hooks. */
export function xaChkBadLocalBindP(s: unknown, allowLicm: unknown): unknown {
  return al_or(xaChkBadBindP(s, allowLicm), () => xaChkStdBindP(s));
}

/**
 * Rejects binding `quote`, `__xa_vec_lit`, internal compiler ops, or reserved `__xa_` names (optionally
 * allowing `__xa_licm_` while also rejecting `xa-std-*` local binders when `allow-licm` is true).
 */
export function xaChkBadBindP(s: unknown, allowLicm: unknown): unknown {
  const n = al_len(s);
  if ((n < 5n)) {
    return null;
  } else {
    const c0 = al_at(s, 0n);
    if ((c0 === 95n)) {
      if ((al_at(s, 1n) === 95n)) {
        const low = stringDowncase(s);
        if (al_equal(low, "__xa_vec_lit")) {
          return true;
        } else if (al_truthy(xaInternalOpNameP(low))) {
          return true;
        } else if (al_equal(al_sub(low, 0n, 5n), "__xa_")) {
          if (al_truthy(allowLicm)) {
            return al_bool((xaChkLicmPfxP(low) === null));
          } else {
            return true;
          }
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if ((al_truthy(allowLicm) && ((c0 === 120n) || (c0 === 88n)) && (n >= 7n))) {
      return al_equal(al_sub(stringDowncase(s), 0n, 7n), "xa-std-");
    } else if (((n === 5n) && ((c0 === 113n) || (c0 === 81n)))) {
      return al_equal(stringDowncase(s), "quote");
    } else {
      return null;
    }
  }
}

/** Rejects value-position references to internal compiler ops or reserved `__xa_` symbols outside LICM temps. */
export function xaChkBadValSymP(s: unknown): unknown {
  if (((al_len(s) >= 5n) && (al_at(s, 0n) === 95n) && (al_at(s, 1n) === 95n))) {
    const low = stringDowncase(s);
    if ((al_equal(low, "__xa_vec_lit") || al_truthy(xaInternalOpNameP(low)))) {
      return true;
    } else {
      return (al_equal(al_sub(low, 0n, 5n), "__xa_") && al_bool((xaChkLicmPfxP(low) === null)));
    }
  } else {
    return null;
  }
}

/**
 * Recognizes unshadowable control/effectful builtins that module macro templates shield via `__xa_b_*`
 * aliases (`error` plus every non-internal capability-bearing builtin in `xa-op-required-cap`).
 */
export function xaMtpShieldedBiP(nm: unknown): unknown {
  return (
    al_equal(nm, "error") ||
    (
      al_bool((!((al_len(nm) >= 5n) && al_equal(al_sub(nm, 0n, 5n), "__xa_")))) &&
      al_bool((!(xaOpRequiredCap(nm) === null)))
    )
  );
}

/**
 * Rejects call-head uses of internal compiler ops or reserved `__xa_` symbols (allowing reader-generated
 * `__xa_vec_lit`, shielded hygienic macro builtin aliases, and stash hooks only in trusted evaluator builds).
 */
export function xaChkBadOpHeadOpts(s: unknown, allowStash: unknown): unknown {
  if (((al_len(s) >= 5n) && (al_at(s, 0n) === 95n) && (al_at(s, 1n) === 95n))) {
    const low = stringDowncase(s);
    if ((al_truthy(allowStash) &&
      (al_equal(low, "__xa_recv_stash_take") || al_equal(low, "__xa_recv_stash_put")))) {
      return null;
    } else if (al_truthy(xaInternalOpNameP(low))) {
      return true;
    } else if (al_equal(low, "__xa_vec_lit")) {
      return null;
    } else if (((al_len(low) > 7n) &&
      al_equal(al_sub(low, 0n, 7n), "__xa_b_") &&
      al_truthy(xaMtpShieldedBiP(al_sub(low, 7n, al_len(low)))))) {
      return null;
    } else {
      return al_equal(al_sub(low, 0n, 5n), "__xa_");
    }
  } else {
    return null;
  }
}

/** Pushes expressions tagged with top-level flag onto the internal-op preflight validation stack. */
export function xaChkPushExprs(xs: unknown, istop: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if (pairp(xs)) {
    return xaChkPushExprs(tail(xs), istop, cons(cons(head(xs), istop), acc));
  } else {
    return cons(cons(xs, istop), acc);
  }
}

/** Pushes all elements of a proper expression list onto the validation worklist, rejecting dotted tails. */
export function xaChkPushProperList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if (pairp(xs)) {
    return xaChkPushProperList(tail(xs), cons(head(xs), acc));
  } else {
    throw new Error("Malformed expression: improper argument list");
  }
}

/** Pushes expressions of a proper list tagged with top-level flag onto the validation stack, rejecting dotted tails. */
export function xaChkPushProperExprs(xs: unknown, istop: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if (pairp(xs)) {
    return xaChkPushProperExprs(tail(xs), istop, cons(cons(head(xs), istop), acc));
  } else {
    throw new Error("Malformed expression: improper argument list");
  }
}

/**
 * Explicit-stack check ensuring struct/data/type declarations contain no forbidden internal compiler symbols. A
 * `#(...)` vector literal in a refinement predicate (the `__xa_vec_lit` form, or a vector object from the daemon's
 * reader) has only its elements checked: data, and the holes of a quasiquoted template.
 */
export function xaChkDeclLoop(dstk: unknown): unknown {
  if ((dstk === null)) {
    return true;
  } else {
    const d = head(dstk);
    const rem = tail(dstk);
    if (symbolp(d)) {
      const dn = al_str(d);
      if (al_truthy(xaChkBadBindP(dn, null))) {
        throw new Error(("Forbidden internal compiler op in user code: " + dn));
      } else {
        return xaChkDeclLoop(rem);
      }
    } else if (al_truthy(xaSymTypeQuoteP(d))) {
      return xaChkDeclLoop(rem);
    } else if ((pairp(d) && symbolp(head(d)) && al_equal(al_str(head(d)), "__xa_vec_lit"))) {
      return xaChkDeclLoop(xaFfiPushAny(tail(d), rem));
    } else if (vecp(d)) {
      return xaChkDeclLoop(xaAppendFast(xaQqVecToList(d, (al_len(d) - 1n), null), rem));
    } else if (pairp(d)) {
      return xaChkDeclLoop(xaFfiPushAny(d, rem));
    } else {
      return xaChkDeclLoop(rem);
    }
  }
}

/**
 * Validates `let`/`let*`/`par-let` binding names and type specs against reserved internal ops while
 * queueing RHS expressions.
 */
export function xaChkLetBnds(bnds: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return acc;
  } else if ((pairp(bnds) === null)) {
    return cons(cons(bnds, null), acc);
  } else {
    const b = head(bnds);
    if (pairp(b)) {
      const v = head(b);
      const _ok = (symbolp(v) ? (
        al_truthy(xaChkBadLocalBindP(al_str(v), true))
          ? (() => { throw new Error(("Forbidden internal compiler op in user code: " + al_str(v))); })()
          : true
      ) : (pairp(v) ? (() => {
        const vn = head(v);
        if (symbolp(vn)) {
          const _vok = (
            al_truthy(xaChkBadLocalBindP(al_str(vn), true))
              ? (() => { throw new Error(("Forbidden internal compiler op in user code: " + al_str(vn))); })()
              : true
          );
          return xaChkDeclLoop(xaFfiPushAny(tail(v), null));
        } else {
          return xaChkDeclLoop([v]);
        }
      })() : true));
      return xaChkLetBnds(tail(bnds), xaChkPushExprs(tail(b), null, acc));
    } else {
      const _ok = (
        (symbolp(b) && al_truthy(xaChkBadLocalBindP(al_str(b), true)))
          ? (() => { throw new Error(("Forbidden internal compiler op in user code: " + al_str(b))); })()
          : true
      );
      return xaChkLetBnds(tail(bnds), acc);
    }
  }
}

/** Queues all test and body subexpressions of `cond` clauses for internal-op and shape validation. */
export function xaChkCondCls(cls: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else if ((pairp(cls) === null)) {
    return cons(cons(cls, null), acc);
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      return xaChkCondCls(tail(cls), xaChkPushExprs(cl, null, acc));
    } else {
      return xaChkCondCls(tail(cls), cons(cons(cl, null), acc));
    }
  }
}

/** Queues `case` clause bodies for validation while skipping literal datum key lists. */
export function xaChkCaseCls(cls: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else if ((pairp(cls) === null)) {
    return cons(cons(cls, null), acc);
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      return xaChkCaseCls(tail(cls), xaChkPushExprs(tail(cl), null, acc));
    } else {
      return xaChkCaseCls(tail(cls), cons(cons(cl, null), acc));
    }
  }
}

/** Explicit-stack validator rejecting forbidden `__xa_*` binders or op heads inside `match`/`recv-match` patterns. */
export function xaChkPatLoop(pstk: unknown): unknown {
  if ((pstk === null)) {
    return true;
  } else {
    const p = head(pstk);
    const rem = tail(pstk);
    if (symbolp(p)) {
      const pn = al_str(p);
      if (al_truthy(xaChkBadLocalBindP(pn, null))) {
        throw new Error(("Forbidden internal compiler op in user code: " + pn));
      } else {
        return xaChkPatLoop(rem);
      }
    } else if ((pairp(p) === null)) {
      return xaChkPatLoop(rem);
    } else {
      const hd = head(p);
      if (symbolp(hd)) {
        const hn = stringDowncase(al_str(hd));
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaChkPatLoop(rem);
        } else if (al_truthy(xaChkBadBindP(hn, null))) {
          throw new Error(("Forbidden internal compiler op in user code: " + al_str(hd)));
        } else {
          return xaChkPatLoop(xaFfiPushAny(tail(p), rem));
        }
      } else {
        return xaChkPatLoop(xaFfiPushAny(p, rem));
      }
    }
  }
}

/** Validates patterns and queues guard/body expressions for every clause of a `match` form. */
export function xaChkMatchCls(cls: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else if ((pairp(cls) === null)) {
    return cons(cons(cls, null), acc);
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      const _pok = xaChkPatLoop([head(cl)]);
      return xaChkMatchCls(tail(cls), xaChkPushExprs(tail(cl), null, acc));
    } else {
      return xaChkMatchCls(tail(cls), cons(cons(cl, null), acc));
    }
  }
}

/** Validates `recv-match` patterns, `:when` guards, bodies, and `:after` timeout clauses against internal compiler ops. */
export function xaChkRecvCls(cls: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else if ((pairp(cls) === null)) {
    return cons(cons(cls, null), acc);
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return xaChkRecvCls(tail(cls), cons(cons(cl, null), acc));
    } else {
      const pat = head(cl);
      if ((pairp(pat) && symbolp(head(pat)) && al_equal(stringDowncase(al_str(head(pat))), ":after"))) {
        return xaChkRecvCls(tail(cls), xaChkPushExprs(tail(cl), null, xaChkPushExprs(tail(pat), null, acc)));
      } else {
        const _pok = xaChkPatLoop([pat]);
        const rest = tail(cl);
        const exprs = (
          (pairp(rest) && symbolp(head(rest)) && al_equal(stringDowncase(al_str(head(rest))), ":when"))
            ? tail(rest)
            : rest
        );
        return xaChkRecvCls(tail(cls), xaChkPushExprs(exprs, null, acc));
      }
    }
  }
}

/** Validates symbol elements as non-internal binders and queues any compound elements for expression checking. */
export function xaChkSymsOrExprs(xs: unknown, allowLicm: unknown, rem: unknown): unknown {
  if ((xs === null)) {
    return rem;
  } else if ((pairp(xs) === null)) {
    if (symbolp(xs)) {
      if (al_truthy(xaChkBadLocalBindP(al_str(xs), allowLicm))) {
        throw new Error(("Forbidden internal compiler op in user code: " + al_str(xs)));
      } else {
        return rem;
      }
    } else {
      return cons(cons(xs, null), rem);
    }
  } else {
    const x = head(xs);
    if (symbolp(x)) {
      if (al_truthy(xaChkBadLocalBindP(al_str(x), allowLicm))) {
        throw new Error(("Forbidden internal compiler op in user code: " + al_str(x)));
      } else {
        return xaChkSymsOrExprs(tail(xs), allowLicm, rem);
      }
    } else {
      return xaChkSymsOrExprs(tail(xs), allowLicm, cons(cons(x, null), rem));
    }
  }
}

/**
 * Checks whether a `defun` parameter list consists exclusively of symbols or `(name type ...)` specs
 * (an inline refinement spec `(x i64 (> x 0))` included), so parameter and `&rest` validation still runs
 * on a signature whose earlier parameters carry refinements.
 */
export function xaChkParamListP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) === null)) {
    return null;
  } else {
    const p = head(ps);
    if (symbolp(p)) {
      return xaChkParamListP(tail(ps));
    } else if ((pairp(p) && symbolp(head(p)) && al_truthy(xaAsmProperListP(p)) && pairp(tail(p)))) {
      return xaChkParamListP(tail(ps));
    } else {
      return null;
    }
  }
}

/**
 * Recognizes the `&rest` variadic marker in a `defun`/`lambda` parameter list. Every reader and
 * `string-to-symbol` fold ASCII case on interning, so `&REST` and `|&Rest|` are this very symbol and one
 * identity test replaces the per-symbol string copies the whole-program `&rest` scans used to pay.
 */
export function xaRestMarkerP(p: unknown): unknown {
  return al_eq(p, sym("&rest"));
}

/** Returns the 0-based position of the `&rest` marker in a parameter list (names or specs), or `-1`. */
export function xaRestMarkerIdx(ps: unknown, i: unknown): unknown {
  if ((pairp(ps) === null)) {
    return -1n;
  } else if (al_truthy(xaRestMarkerP(head(ps)))) {
    return i;
  } else {
    return xaRestMarkerIdx(tail(ps), (i + 1n));
  }
}

/**
 * Tests whether a raw `&rest` annotation denotes a list type (`list` or `(list T)`); a missing annotation
 * stays gradual and is accepted.
 */
export function xaRestListTypeP(rawt: unknown): unknown {
  if ((rawt === null)) {
    return true;
  } else if (symbolp(rawt)) {
    return al_equal(stringDowncase(al_str(rawt)), "list");
  } else if ((pairp(rawt) && symbolp(head(rawt)))) {
    return al_equal(stringDowncase(al_str(head(rawt))), "list");
  } else {
    return null;
  }
}

/**
 * Validates a `&rest` annotation that has already been through type-alias expansion: a list type is
 * required and `!unique` is rejected.
 */
export function xaChkRestType(rawt: unknown): unknown {
  if (al_truthy(xaTypeIsUniqueP(rawt))) {
    throw new Error("Type error: &rest parameter cannot be unique");
  } else if (al_truthy(xaBorTypeP(rawt))) {
    throw new Error(xaBorPosMsg());
  } else if (al_truthy(xaRestListTypeP(rawt))) {
    return true;
  } else {
    throw new Error("Type error: &rest parameter annotation must be a list type");
  }
}

/** Validates the raw annotation of the rest parameter following a `&rest` marker, if any. */
export function xaChkRestTailType(rest: unknown): unknown {
  if ((pairp(rest) && pairp(head(rest)) && pairp(tail(head(rest))))) {
    return xaChkRestType(nth(1n, head(rest)));
  } else {
    return true;
  }
}

/**
 * Validates the shape of a parameter list after `&rest`: exactly one rest parameter, bare or `(name T)`,
 * and never `!unique` (the list-type requirement is enforced after type-alias expansion).
 */
export function xaChkRestTail(rest: unknown): unknown {
  if ((pairp(rest) === null)) {
    throw new Error("Type error: &rest must be followed by a rest parameter");
  } else if ((!(tail(rest) === null))) {
    throw new Error("Type error: no parameters may follow &rest");
  } else if (symbolp(head(rest))) {
    if (al_truthy(xaChkBadLocalBindP(al_str(head(rest)), null))) {
      throw new Error(("Forbidden internal compiler op in user code: " + al_str(head(rest))));
    } else {
      return true;
    }
  } else if ((pairp(head(rest)) &&
    al_truthy(xaAsmProperListP(head(rest))) &&
    symbolp(head(head(rest))) &&
    pairp(tail(head(rest))) &&
    (tail(tail(head(rest))) === null))) {
    if (al_truthy(xaChkBadLocalBindP(al_str(head(head(rest))), null))) {
      throw new Error(("Forbidden internal compiler op in user code: " + al_str(head(head(rest)))));
    } else if (al_truthy(xaTypeIsUniqueP(nth(1n, head(rest))))) {
      throw new Error("Type error: &rest parameter cannot be unique");
    } else {
      return xaChkDeclLoop([head(rest)]);
    }
  } else {
    throw new Error("Type error: invalid &rest parameter specification");
  }
}

/** Validates typed `defun`/`lambda` parameter specs, rejecting internal compiler ops and malformed `&rest` tails. */
export function xaChkTypedParams(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) === null)) {
    if ((symbolp(ps) && al_truthy(xaChkBadLocalBindP(al_str(ps), null)))) {
      throw new Error(("Forbidden internal compiler op in user code: " + al_str(ps)));
    } else {
      return true;
    }
  } else {
    const p = head(ps);
    if (al_truthy(xaRestMarkerP(p))) {
      return xaChkRestTail(tail(ps));
    } else if (symbolp(p)) {
      if (al_truthy(xaChkBadLocalBindP(al_str(p), null))) {
        throw new Error(("Forbidden internal compiler op in user code: " + al_str(p)));
      } else {
        return xaChkTypedParams(tail(ps));
      }
    } else if (pairp(p)) {
      const _sp = (
        (symbolp(head(p)) && al_truthy(xaChkStdBindP(al_str(head(p)))))
          ? (() => { throw new Error(("Forbidden internal compiler op in user code: " + al_str(head(p)))); })()
          : true
      );
      const _ok = xaChkDeclLoop([p]);
      return xaChkTypedParams(tail(ps));
    } else {
      return xaChkTypedParams(tail(ps));
    }
  }
}

/**
 * Duplicate binder / case-key checks (run on the raw user forms before expansion).
 * Extracts the bound symbol from a bare binder or typed `(name ...)` binder spec for duplicate checking.
 */
export function xaChkBinderName(b: unknown): unknown {
  if (symbolp(b)) {
    return b;
  } else if ((pairp(b) && symbolp(head(b)))) {
    return head(b);
  } else {
    return null;
  }
}

/** Rejects case-insensitive duplicate parameter or variable names in `defun`, `lambda`, `bind`, and `mv-let`. */
export function xaChkDupBinders(xs: unknown, seen: unknown, what: unknown, ctx: unknown): unknown {
  if ((pairp(xs) === null)) {
    return true;
  } else {
    const nm = xaChkBinderName(head(xs));
    if ((nm === null)) {
      return xaChkDupBinders(tail(xs), seen, what, ctx);
    } else {
      const key = stringDowncase(al_str(nm));
      if ((al_bool((xaSbHasP(key, seen) === null)) === null)) {
        throw new Error(("Duplicate " + (what + (" " + (al_str(nm) + (" in " + ctx))))));
      } else {
        return xaChkDupBinders(tail(xs), xaAvlPut(key, true, seen), what, ctx);
      }
    }
  }
}

/** Rejects duplicate variable bindings within parallel `let` and `par-let` binding lists. */
export function xaChkDupLetBnds(bnds: unknown, seen: unknown, hn: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return true;
  } else {
    const b = head(bnds);
    const nm = (pairp(b) ? xaChkBinderName(head(b)) : xaChkBinderName(b));
    if ((nm === null)) {
      return xaChkDupLetBnds(tail(bnds), seen, hn);
    } else {
      const key = stringDowncase(al_str(nm));
      if ((al_bool((xaSbHasP(key, seen) === null)) === null)) {
        throw new Error(("Duplicate binding " + (al_str(nm) + (" in " + hn))));
      } else {
        return xaChkDupLetBnds(tail(bnds), xaAvlPut(key, true, seen), hn);
      }
    }
  }
}

/** Encodes a `case` key datum with a type prefix (`y:`, `n:`, `s:`, `o:`) so distinct types never falsely collide. */
export function xaChkCaseKeyTag(k: unknown): unknown {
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

/** Inserts `case` clause keys into an AVL set and raises on any duplicate key across arms. */
export function xaChkCaseKeys(ks: unknown, seen: unknown): unknown {
  if ((pairp(ks) === null)) {
    return seen;
  } else {
    const tag = xaChkCaseKeyTag(head(ks));
    if ((al_bool((xaSbHasP(tag, seen) === null)) === null)) {
      throw new Error(("Duplicate case key " + ((head(ks) === null) ? "nil" : al_str(head(ks)))));
    } else {
      return xaChkCaseKeys(tail(ks), xaAvlPut(tag, true, seen));
    }
  }
}

/** Walks all non-default `case` arms to enforce uniqueness of every match key before lowering. */
export function xaChkCaseDups(cls: unknown, seen: unknown): unknown {
  if ((pairp(cls) === null)) {
    return true;
  } else {
    const cl = head(cls);
    if ((pairp(cl) && (xaCaseIsDefHeadP(head(cl)) === null))) {
      const hd = head(cl);
      return xaChkCaseDups(tail(cls), xaChkCaseKeys((pairp(hd) ? hd : ((hd === null) ? null : [hd])), seen));
    } else {
      return xaChkCaseDups(tail(cls), seen);
    }
  }
}

/** Dispatches pre-expansion duplicate-binder and duplicate-case-key checks by special-form head. */
export function xaChkDupForm(hn: unknown, args: unknown): unknown {
  if ((al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local"))) {
    const fn0 = (pairp(args) ? xaDefHdrName(head(args)) : null);
    if (((!(fn0 === null)) && pairp(tail(args)))) {
      return xaChkDupBinders(nth(1n, args), null, "parameter", al_str(fn0));
    } else {
      return true;
    }
  } else if (al_equal(hn, "lambda")) {
    if (pairp(args)) {
      return xaChkDupBinders(head(args), null, "parameter", "lambda");
    } else {
      return true;
    }
  } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
    if (pairp(args)) {
      return xaChkDupBinders(head(args), null, "variable", hn);
    } else {
      return true;
    }
  } else if ((al_equal(hn, "let") || al_equal(hn, "par-let"))) {
    if (pairp(args)) {
      return xaChkDupLetBnds(head(args), null, hn);
    } else {
      return true;
    }
  } else if ((al_equal(hn, "case") && pairp(args))) {
    return xaChkCaseDups(tail(args), null);
  } else {
    return true;
  }
}

/**
 * Special-form shape checks (run on the raw user forms, so every pipeline -- AOT, JIT, sandbox, --eval-fast -- rejects
 * malformed special forms with a clear message instead of silently compiling them to nil / the first argument).
 * The messages mirror the reference evaluator's.
 * Computes the length of a proper list or returns `-1` if the list is improper (dotted).
 */
export function xaChkPlen(xs: unknown, n: unknown): unknown {
  if (pairp(xs)) {
    return xaChkPlen(tail(xs), (n + 1n));
  } else if ((xs === null)) {
    return n;
  } else {
    return -1n;
  }
}

/** Identifies special forms whose argument list shape and arity are strictly checked before expansion. */
export function xaChkShapeSpecialP(hn: unknown): unknown {
  return xaStrIn(
    hn,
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
    "->>",
    "quasiquote",
    "unquote",
    "unquote-splicing"
  );
}

/** Validates that a `let`/`let*`/`par-let` binding list is a proper list of 2-element `(binder init)` pairs. */
export function xaChkShapeLetBnds(bnds: unknown, hn: unknown): unknown {
  if ((bnds === null)) {
    return true;
  } else if ((pairp(bnds) === null)) {
    throw new Error(("Malformed " + (hn + " bindings list")));
  } else {
    const b = head(bnds);
    const n = (pairp(b) ? xaChkPlen(b, 0n) : -1n);
    if ((al_equal(n, 2n) &&
      (al_bool((head(b) === null)) === null) &&
      (symbolp(head(b)) || (pairp(head(b)) && symbolp(head(head(b))))))) {
      return xaChkShapeLetBnds(tail(bnds), hn);
    } else {
      throw new Error(("Invalid " + (hn + (" binding: " + formatSexp(b)))));
    }
  }
}

/** Validates that a parameter list is a proper list of non-nil symbols or `(symbol ...)` typed specs. */
export function xaChkShapeParams(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) === null)) {
    throw new Error("Malformed argument list");
  } else {
    const p = head(ps);
    if (((symbolp(p) && (al_bool((p === null)) === null)) || (pairp(p) && symbolp(head(p))))) {
      return xaChkShapeParams(tail(ps));
    } else {
      throw new Error("Malformed argument list");
    }
  }
}

/** Validates that a `lambda`/`bind`/`mv-let` parameter list contains only non-nil symbols or 2-element `(sym Type)` pairs without `!` unique types. */
export function xaChkShapeLamBindParams(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) === null)) {
    throw new Error("Malformed argument list");
  } else {
    const p = head(ps);
    if ((symbolp(p) && (al_bool((p === null)) === null))) {
      return xaChkShapeLamBindParams(tail(ps));
    } else if ((pairp(p) &&
      al_equal(xaChkPlen(p, 0n), 2n) &&
      symbolp(head(p)) &&
      (al_bool((head(p) === null)) === null))) {
      if (al_truthy(xaTypeIsUniqueP(nth(1n, p)))) {
        throw new Error("Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)");
      } else {
        const _b = xaBorChkLambdaParam(nth(1n, p));
        return xaChkShapeLamBindParams(tail(ps));
      }
    } else {
      throw new Error("Malformed argument list");
    }
  }
}

/** Validates `case` clause syntax, rejecting improper datum lists and duplicate `else`/`t` default arms. */
export function xaChkShapeCaseCls(cls: unknown, seen: unknown): unknown {
  if ((cls === null)) {
    return true;
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      throw new Error("Malformed case clauses");
    } else if ((xaChkPlen(cl, 0n) < 1n)) {
      throw new Error("Malformed case clauses");
    } else if ((pairp(head(cl)) && (xaChkPlen(head(cl), 0n) < 0n))) {
      throw new Error("Malformed case datum list");
    } else if (al_truthy(xaCaseIsDefHeadP(head(cl)))) {
      if (al_truthy(seen)) {
        throw new Error("Duplicate else clause in case");
      } else {
        return xaChkShapeCaseCls(tail(cls), true);
      }
    } else {
      return xaChkShapeCaseCls(tail(cls), seen);
    }
  }
}

/** Validates that every `cond` clause is a non-empty proper list. */
export function xaChkShapeCondCls(cls: unknown): unknown {
  if ((cls === null)) {
    return true;
  } else {
    const cl = head(cls);
    if ((cl === null)) {
      throw new Error("Empty cond clause");
    } else if ((xaChkPlen(cl, 0n) < 1n)) {
      throw new Error("Malformed cond clauses");
    } else {
      return xaChkShapeCondCls(tail(cls));
    }
  }
}

/** Validates that every `match` clause is a non-empty proper list. */
export function xaChkShapeMatchCls(cls: unknown): unknown {
  if ((cls === null)) {
    return true;
  } else {
    const cl = head(cls);
    if ((xaChkPlen(cl, 0n) < 1n)) {
      throw new Error("Malformed match clauses");
    } else {
      return xaChkShapeMatchCls(tail(cls));
    }
  }
}

/**
 * Second half of special-form shape validation covering `case`, `cond`, `defvar`, `match`, `def*`,
 * `return-val`, `future`, and `->>`.
 */
export function xaChkShapeFormB(hn: unknown, args: unknown, n: unknown): unknown {
  if (al_equal(hn, "case")) {
    if ((n < 1n)) {
      throw new Error("case requires a key expression");
    } else {
      return xaChkShapeCaseCls(tail(args), null);
    }
  } else if (al_equal(hn, "cond")) {
    return xaChkShapeCondCls(args);
  } else if (al_equal(hn, "defvar")) {
    if ((al_equal(n, 2n) && symbolp(head(args)) && (al_bool((head(args) === null)) === null))) {
      return true;
    } else {
      throw new Error("defvar requires name and value");
    }
  } else if (al_equal(hn, "match")) {
    if ((n < 1n)) {
      throw new Error("match requires a scrutinee expression");
    } else {
      return xaChkShapeMatchCls(tail(args));
    }
  } else if (al_equal(hn, "recv-match")) {
    if ((n < 1n)) {
      throw new Error("recv-match: expected at least one clause");
    } else {
      return xaChkShapeMatchCls(args);
    }
  } else if ((al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local"))) {
    if (((n >= 3n) && symbolp(head(args)) && (al_bool((head(args) === null)) === null))) {
      return xaChkShapeParams(nth(1n, args));
    } else if (((n >= 3n) &&
      pairp(head(args)) &&
      al_truthy(xaAsmProperListP(head(args))) &&
      symbolp(head(head(args))) &&
      (al_bool((head(head(args)) === null)) === null))) {
      const hi = xaParseFnHdr(head(args), "Function error");
      const _rl = xaVecnChkSigRoles(hi, args);
      return xaChkShapeParams(nth(1n, args));
    } else {
      throw new Error("defun requires name, params, and body");
    }
  } else if (al_equal(hn, "return-val")) {
    if ((n > 1n)) {
      throw new Error("return-val expects at most 1 arg");
    } else {
      return true;
    }
  } else if (al_equal(hn, "future")) {
    if (al_equal(n, 1n)) {
      return true;
    } else {
      throw new Error("future expects 1 arg");
    }
  } else if (al_equal(hn, "->>")) {
    if ((n < 1n)) {
      throw new Error("Syntax error: ->> requires at least 1 argument");
    } else {
      return xaChkShapeThreadSteps(tail(args));
    }
  } else {
    return true;
  }
}

/**
 * Reports whether a lambda return type (or any slot of `(values ...)`) contains an unsupported `!` uniqueness annotation;
 * a dotted `(values i64 . str)` tail is no slot, so it is left to type validation's clean error.
 */
export function xaLamRetHasUniqListP(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xaTypeIsUniqueP(head(xs)))) {
    return true;
  } else {
    return xaLamRetHasUniqListP(tail(xs));
  }
}

/** Reports whether a lambda `-> RetType` annotation uses `!` uniqueness (including inside `(values ...)`). */
export function xaLamRetHasUniqP(rt: unknown): unknown {
  if (al_truthy(xaTypeIsUniqueP(rt))) {
    return true;
  } else if ((pairp(rt) &&
    symbolp(head(rt)) &&
    al_equal(stringDowncase(al_str(head(rt))), "values") &&
    pairp(tail(rt)))) {
    return xaLamRetHasUniqListP(tail(rt));
  } else {
    return null;
  }
}

/**
 * First half of special-form shape validation covering `if`, `let*`, quote/quasiquote forms, `setq`,
 * `while`, `lambda`, and `mv-let`.
 */
export function xaChkShapeFormA(hn: unknown, args: unknown, n: unknown): unknown {
  if (al_equal(hn, "if")) {
    if (((n < 2n) || (n > 3n))) {
      throw new Error("Malformed if");
    } else {
      return true;
    }
  } else if ((al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*"))) {
    if ((n < 2n)) {
      throw new Error(("Malformed " + hn));
    } else {
      return xaChkShapeLetBnds(head(args), hn);
    }
  } else if (al_equal(hn, "quote")) {
    if (al_equal(n, 1n)) {
      return true;
    } else {
      throw new Error("quote expects 1 arg");
    }
  } else if (al_equal(hn, "quasiquote")) {
    if (al_equal(n, 1n)) {
      return true;
    } else {
      throw new Error("quasiquote expects 1 arg");
    }
  } else if (al_equal(hn, "unquote")) {
    if (al_equal(n, 1n)) {
      return true;
    } else {
      throw new Error("unquote expects 1 arg");
    }
  } else if (al_equal(hn, "unquote-splicing")) {
    if (al_equal(n, 1n)) {
      return true;
    } else {
      throw new Error("unquote-splicing expects 1 arg");
    }
  } else if (al_equal(hn, "setq")) {
    if ((al_equal(n, 2n) === null)) {
      throw new Error("Malformed setq");
    } else if ((symbolp(head(args)) && (al_bool((head(args) === null)) === null))) {
      return true;
    } else {
      throw new Error(("setq target must be symbol: " + formatSexp(head(args))));
    }
  } else if (al_equal(hn, "while")) {
    if ((n < 1n)) {
      throw new Error("Malformed while");
    } else {
      return true;
    }
  } else if (al_equal(hn, "lambda")) {
    if ((n < 2n)) {
      throw new Error("lambda requires params and body");
    } else if ((pairp(tail(args)) &&
      symbolp(nth(1n, args)) &&
      al_equal(al_str(nth(1n, args)), "->") &&
      (n < 4n))) {
      throw new Error("Malformed lambda: -> return type requires a body");
    } else if ((pairp(tail(args)) &&
      symbolp(nth(1n, args)) &&
      al_equal(al_str(nth(1n, args)), "->") &&
      al_truthy(xaLamRetHasUniqP(nth(2n, args))))) {
      throw new Error("Type error: uniqueness annotation ! is not supported in lambda return type");
    } else {
      return xaChkShapeLamBindParams(xaRefLamStripPreds(head(args)));
    }
  } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
    if ((n < 3n)) {
      throw new Error("mv-let requires vars, producer, and body");
    } else {
      return xaChkShapeLamBindParams(head(args));
    }
  } else {
    return xaChkShapeFormB(hn, args, n);
  }
}

/** Enforces proper argument list and arity/shape invariants for all recognized special forms before expansion. */
export function xaChkShapeForm(hn: unknown, args: unknown): unknown {
  if (al_truthy(xaChkShapeSpecialP(hn))) {
    const n = xaChkPlen(args, 0n);
    if ((n < 0n)) {
      throw new Error(("Malformed " + (hn + ": improper argument list")));
    } else {
      return xaChkShapeFormA(hn, args, n);
    }
  } else {
    return true;
  }
}

/** Runs shape, duplicate-binder, and internal-op checks on a compound user form before macro expansion. */
export function xaChkInternalForm(hd: unknown, hn: unknown, args: unknown, istop: unknown, rem: unknown, allowStash: unknown): unknown {
  const _shape = xaChkShapeForm(hn, args);
  if (al_equal(hn, "quote")) {
    return xaCheckInternalLoop(rem, allowStash);
  } else if (al_equal(hn, "__xa_vec_lit")) {
    if ((xaChkPlen(args, 0n) < 0n)) {
      throw new Error("Malformed vector literal: improper argument list");
    } else {
      return xaCheckInternalLoop(rem, allowStash);
    }
  } else {
    const _dup = xaChkDupForm(hn, args);
    return xaChkInternalFormB(hd, hn, args, istop, rem, allowStash);
  }
}

/**
 * Extracts depth-0 `,` and `,@` unquoted expressions from a `quasiquote` template onto the top-level-tagged
 * check stack.
 */
export function xaChkPushQqUnq(stk: unknown, out: unknown): unknown {
  if ((stk === null)) {
    return out;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const e = head(it);
    const d = tail(it);
    if ((pairp(e) === null)) {
      return xaChkPushQqUnq(rem, out);
    } else {
      const hd = head(e);
      const tl = tail(e);
      if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "__xa_vec_lit"))) {
        return xaChkPushQqUnq(xaFfiPushEnvExprs(tl, d, rem), out);
      } else if ((symbolp(hd) &&
        (al_equal(stringDowncase(al_str(hd)), "unquote") ||
          al_equal(stringDowncase(al_str(hd)), "unquote-splicing")) &&
        pairp(tl) &&
        (tail(tl) === null))) {
        if (al_equal(d, 0n)) {
          return xaChkPushQqUnq(rem, cons(cons(head(tl), null), out));
        } else {
          return xaChkPushQqUnq(cons(cons(head(tl), (d - 1n)), rem), out);
        }
      } else if ((symbolp(hd) &&
        al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
        pairp(tl) &&
        (tail(tl) === null))) {
        return xaChkPushQqUnq(cons(cons(head(tl), (d + 1n)), rem), out);
      } else {
        return xaChkPushQqUnq(cons(cons(hd, d), cons(cons(tl, d), rem)), out);
      }
    }
  }
}

/** Extracts depth-0 `,` and `,@` unquoted expressions from a `quasiquote` template onto a flat symbol-check stack. */
export function xaChkPushQqUnqRaw(stk: unknown, out: unknown): unknown {
  if ((stk === null)) {
    return out;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const e = head(it);
    const d = tail(it);
    if ((pairp(e) === null)) {
      return xaChkPushQqUnqRaw(rem, out);
    } else {
      const hd = head(e);
      const tl = tail(e);
      if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "__xa_vec_lit"))) {
        return xaChkPushQqUnqRaw(xaFfiPushEnvExprs(tl, d, rem), out);
      } else if ((symbolp(hd) &&
        (al_equal(stringDowncase(al_str(hd)), "unquote") ||
          al_equal(stringDowncase(al_str(hd)), "unquote-splicing")) &&
        pairp(tl) &&
        (tail(tl) === null))) {
        if (al_equal(d, 0n)) {
          return xaChkPushQqUnqRaw(rem, cons(head(tl), out));
        } else {
          return xaChkPushQqUnqRaw(cons(cons(head(tl), (d - 1n)), rem), out);
        }
      } else if ((symbolp(hd) &&
        al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
        pairp(tl) &&
        (tail(tl) === null))) {
        return xaChkPushQqUnqRaw(cons(cons(head(tl), (d + 1n)), rem), out);
      } else {
        return xaChkPushQqUnqRaw(cons(cons(hd, d), cons(cons(tl, d), rem)), out);
      }
    }
  }
}

/** Validates `defmacro` parameter lists (including dotted rest params) against forbidden internal compiler names. */
export function xaChkDefmacroParamsBad(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (symbolp(ps)) {
    if (al_truthy(xaChkBadLocalBindP(al_str(ps), null))) {
      throw new Error(("Forbidden internal compiler op in user code: " + al_str(ps)));
    } else {
      return true;
    }
  } else if (pairp(ps)) {
    const p = head(ps);
    const _ok = (
      (symbolp(p) && al_truthy(xaChkBadLocalBindP(al_str(p), null)))
        ? (() => { throw new Error(("Forbidden internal compiler op in user code: " + al_str(p))); })()
        : true
    );
    return xaChkDefmacroParamsBad(tail(ps));
  } else {
    return true;
  }
}

/**
 * Dispatches per-special-form traversal rules for the pre-expansion internal-op security and hygiene check; a top-level
 * `module` body is walked as top-level forms (as in the frontend scan), so its definitions get definition rules.
 */
export function xaChkInternalFormB(hd: unknown, hn: unknown, args: unknown, istop: unknown, rem: unknown, allowStash: unknown): unknown {
  if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
    return xaCheckInternalLoop(rem, allowStash);
  } else if (al_equal(hn, "quasiquote")) {
    if ((pairp(args) && (tail(args) === null))) {
      return xaCheckInternalLoop(xaChkPushQqUnq([cons(head(args), 0n)], rem), allowStash);
    } else {
      return xaCheckInternalLoop(rem, allowStash);
    }
  } else if ((al_truthy(istop) && al_equal(hn, "defmacro"))) {
    if ((pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))))) {
      const _mok = (
        (symbolp(head(args)) && al_truthy(xaChkBadBindP(al_str(head(args)), null)))
          ? (() => { throw new Error(("Forbidden internal compiler op in user code: " + al_str(head(args)))); })()
          : true
      );
      const _pok = xaChkDefmacroParamsBad(nth(1n, args));
      return xaCheckInternalLoop(xaChkPushExprs(tail(tail(args)), null, rem), allowStash);
    } else {
      return xaCheckInternalLoop(rem, allowStash);
    }
  } else if (al_truthy(xaChkBadOpHeadOpts(hn, allowStash))) {
    throw new Error(("Forbidden internal compiler op in user code: " + al_str(hd)));
  } else if ((al_truthy(istop) && al_equal(hn, "trait"))) {
    return xaCheckInternalLoop(xaChkTraitArgs(args, rem), allowStash);
  } else if ((al_truthy(istop) && al_equal(hn, "impl"))) {
    if (pairp(args)) {
      const _dok = xaChkDeclLoop([head(args)]);
      return xaCheckInternalLoop(xaChkPushExprs(tail(args), true, rem), allowStash);
    } else {
      return xaCheckInternalLoop(rem, allowStash);
    }
  } else if ((al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*"))) {
    if (pairp(args)) {
      return xaCheckInternalLoop(xaChkPushExprs(tail(args), null, xaChkLetBnds(head(args), rem)), allowStash);
    } else {
      return xaCheckInternalLoop(xaChkPushExprs(args, null, rem), allowStash);
    }
  } else if (al_equal(hn, "cond")) {
    return xaCheckInternalLoop(xaChkCondCls(args, rem), allowStash);
  } else if (al_equal(hn, "case")) {
    if (pairp(args)) {
      return xaCheckInternalLoop(cons(cons(head(args), null), xaChkCaseCls(tail(args), rem)), allowStash);
    } else {
      return xaCheckInternalLoop(xaChkPushExprs(args, null, rem), allowStash);
    }
  } else if (al_equal(hn, "match")) {
    if (pairp(args)) {
      return xaCheckInternalLoop(cons(cons(head(args), null), xaChkMatchCls(tail(args), rem)), allowStash);
    } else {
      return xaCheckInternalLoop(xaChkPushExprs(args, null, rem), allowStash);
    }
  } else if (al_equal(hn, "recv-match")) {
    return xaCheckInternalLoop(xaChkRecvCls(args, rem), allowStash);
  } else if (al_equal(hn, "lambda")) {
    if (pairp(args)) {
      const _pok = xaChkTypedParams(head(args));
      const lh = xaParseLambdaHdr(args);
      const _rok = (al_truthy(nth(2n, lh)) ? xaChkDeclLoop([nth(3n, lh)]) : true);
      return xaCheckInternalLoop(xaChkPushExprs(nth(4n, lh), null, rem), allowStash);
    } else {
      return xaCheckInternalLoop(xaChkPushExprs(args, null, rem), allowStash);
    }
  } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
    if (pairp(args)) {
      const _pok = xaChkTypedParams(head(args));
      return xaCheckInternalLoop(xaChkPushExprs(tail(args), null, rem), allowStash);
    } else {
      return xaCheckInternalLoop(xaChkPushExprs(args, null, rem), allowStash);
    }
  } else if ((al_equal(hn, "setq") || al_equal(hn, "defvar"))) {
    if (pairp(args)) {
      const vn = head(args);
      if (symbolp(vn)) {
        if (al_truthy(xaChkBadLocalBindP(al_str(vn), al_equal(hn, "setq")))) {
          throw new Error(("Forbidden internal compiler op in user code: " + al_str(vn)));
        } else {
          return xaCheckInternalLoop(xaChkPushExprs(tail(args), null, rem), allowStash);
        }
      } else {
        return xaCheckInternalLoop(xaChkPushExprs(args, null, rem), allowStash);
      }
    } else {
      return xaCheckInternalLoop(xaChkPushExprs(args, null, rem), allowStash);
    }
  } else if ((al_truthy(istop) &&
    (al_equal(hn, "defun") ||
      al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun-local")))) {
    const fn = (pairp(args) ? xaDefHdrName(head(args)) : null);
    if (((!(fn === null)) && pairp(tail(args)) && al_truthy(xaChkParamListP(nth(1n, args))))) {
      const _fnok = (
        al_truthy(xaChkBadBindP(al_str(fn), null))
          ? (() => { throw new Error(("Forbidden internal compiler op in user code: " + al_str(fn))); })()
          : true
      );
      const _hdok = (pairp(head(args)) ? xaChkDeclLoop([head(args)]) : true);
      const _pok = xaChkTypedParams(nth(1n, args));
      const rest = tail(tail(args));
      if (al_truthy(xaDefunHasRetP(rest))) {
        const _rok = xaChkDeclLoop([nth(1n, rest)]);
        return xaCheckInternalLoop(xaChkPushExprs(tail(tail(rest)), null, rem), allowStash);
      } else {
        return xaCheckInternalLoop(xaChkPushExprs(rest, null, rem), allowStash);
      }
    } else {
      return xaCheckInternalLoop(xaChkPushExprs(args, null, rem), allowStash);
    }
  } else if ((al_truthy(istop) &&
    (al_equal(hn, "defstruct") ||
      al_equal(hn, "struct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type")))) {
    const _dok = xaChkDeclLoop(xaFfiPushAny(xaNtDeclArgs(hn, args), null));
    return xaCheckInternalLoop(rem, allowStash);
  } else if ((al_truthy(istop) && al_equal(hn, "export"))) {
    return xaCheckInternalLoop(xaChkSymsOrExprs(args, null, rem), allowStash);
  } else if ((al_truthy(istop) && (al_equal(hn, "extern-c") || al_equal(hn, "export-c")))) {
    const _dok = xaChkDeclLoop(xaFfiPushAny(args, null));
    return xaCheckInternalLoop(rem, allowStash);
  } else if ((al_truthy(istop) && al_equal(hn, "module") && pairp(args) && al_truthy(xaAsmProperListP(args)))) {
    return xaCheckInternalLoop(cons(cons(head(args), null), xaChkPushExprs(tail(args), true, rem)), allowStash);
  } else {
    return xaCheckInternalLoop(xaChkPushProperExprs(args, null, rem), allowStash);
  }
}

/**
 * Explicit-stack driver checking all user forms for malformed special forms, duplicate binders, and
 * forbidden `__xa_*` ops.
 */
export function xaCheckInternalLoop(stk: unknown, allowStash: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const expr = head(top);
    const istop = tail(top);
    if (symbolp(expr)) {
      const sn = al_str(expr);
      if (al_truthy(xaChkBadValSymP(sn))) {
        throw new Error(("Forbidden internal compiler op in user code: " + sn));
      } else {
        return xaCheckInternalLoop(rem, allowStash);
      }
    } else if ((pairp(expr) === null)) {
      return xaCheckInternalLoop(rem, allowStash);
    } else {
      const hd = head(expr);
      if (symbolp(hd)) {
        return xaChkInternalForm(hd, stringDowncase(al_str(hd)), tail(expr), istop, rem, allowStash);
      } else {
        return xaCheckInternalLoop(xaChkPushProperExprs(expr, null, rem), allowStash);
      }
    }
  }
}

/**
 * Preflight gate ensuring forms contain no malformed special forms, duplicate binders, or internal ops
 * (optionally allowing host stash ops in trusted evaluator builds).
 */
export function xaCheckNoInternalOpsOpts(forms: unknown, allowStash: unknown): unknown {
  return xaCheckInternalLoop(xaChkPushExprs(forms, true, null), allowStash);
}

/**
 * Preflight gate ensuring raw user code contains no malformed special forms, duplicate binders, or internal
 * `__xa_*` ops.
 */
export function xaCheckNoInternalOps(forms: unknown): unknown {
  return xaCheckNoInternalOpsOpts(forms, null);
}

/**
 * Zero-alloc spine walker for `xa-chk-int-syms-loop`, walking list tails in place and filtering heads by identity
 * and first byte before calling `string-downcase`.
 */
// local
function xaChkIntSymsSpine(xs: unknown, rem: unknown, allowStash: unknown): unknown {
  if (pairp(xs)) {
    const e = head(xs);
    const tl = tail(xs);
    if (pairp(e)) {
      return xaChkIntSymsLoop(cons(e, ((tl === null) ? rem : cons(cons(0n, tl), rem))), allowStash);
    } else if (symbolp(e)) {
      const sn = al_str(e);
      if (al_truthy(xaChkBadValSymP(sn))) {
        throw new Error(("Forbidden internal compiler op in user code: " + sn));
      } else {
        return xaChkIntSymsSpine(tl, rem, allowStash);
      }
    } else {
      return xaChkIntSymsSpine(tl, rem, allowStash);
    }
  } else if (symbolp(xs)) {
    const sn = al_str(xs);
    if (al_truthy(xaChkBadValSymP(sn))) {
      throw new Error(("Forbidden internal compiler op in user code: " + sn));
    } else {
      return xaChkIntSymsLoop(rem, allowStash);
    }
  } else {
    return xaChkIntSymsLoop(rem, allowStash);
  }
}

/**
 * Lightweight explicit-stack scan rejecting forbidden `__xa_*` symbols without re-running full special-form
 * shape checks.
 */
export function xaChkIntSymsLoop(stk: unknown, allowStash: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (symbolp(e)) {
      const sn = al_str(e);
      if (al_truthy(xaChkBadValSymP(sn))) {
        throw new Error(("Forbidden internal compiler op in user code: " + sn));
      } else {
        return xaChkIntSymsLoop(rem, allowStash);
      }
    } else if ((pairp(e) === null)) {
      return xaChkIntSymsLoop(rem, allowStash);
    } else if (al_eq(head(e), 0n)) {
      return xaChkIntSymsSpine(tail(e), rem, allowStash);
    } else {
      const hd = head(e);
      const tl = tail(e);
      if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")))) {
        return xaChkIntSymsLoop(rem, allowStash);
      } else if (al_eq(hd, sym("quasiquote"))) {
        if ((pairp(tl) && (tail(tl) === null))) {
          return xaChkIntSymsLoop(xaChkPushQqUnqRaw([cons(head(tl), 0n)], rem), allowStash);
        } else {
          return xaChkIntSymsLoop(rem, allowStash);
        }
      } else if (symbolp(hd)) {
        const raw = al_str(hd);
        const n = al_len(raw);
        const c0 = ((n > 0n) ? al_at(raw, 0n) : 0n);
        if ((((n >= 5n) && (c0 === 95n) && (al_at(raw, 1n) === 95n)) ||
          (((n === 5n) || (n === 10n)) && ((c0 === 113n) || (c0 === 81n))) ||
          ((n === 6n) && ((c0 === 115n) || (c0 === 83n))) ||
          ((n === 9n) && ((c0 === 100n) || (c0 === 68n))))) {
          const hn = stringDowncase(raw);
          if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
            return xaChkIntSymsLoop(rem, allowStash);
          } else if (al_equal(hn, "quasiquote")) {
            if ((pairp(tl) && (tail(tl) === null))) {
              return xaChkIntSymsLoop(xaChkPushQqUnqRaw([cons(head(tl), 0n)], rem), allowStash);
            } else {
              return xaChkIntSymsLoop(rem, allowStash);
            }
          } else if (al_truthy(xaChkBadOpHeadOpts(hn, allowStash))) {
            throw new Error(("Forbidden internal compiler op in user code: " + al_str(hd)));
          } else {
            return xaChkIntSymsSpine(xaNtDeclArgs(hn, tl), rem, allowStash);
          }
        } else {
          return xaChkIntSymsSpine(tl, rem, allowStash);
        }
      } else {
        return xaChkIntSymsSpine(e, rem, allowStash);
      }
    }
  }
}

/**
 * Post-module/macro guard ensuring expanded code introduces no forbidden `__xa_*` references
 * (optionally allowing host stash ops in trusted evaluator builds).
 */
export function xaCheckNoInternalSymsOnlyOpts(forms: unknown, allowStash: unknown): unknown {
  return xaChkIntSymsLoop(xaFfiPushAny(forms, null), allowStash);
}

/** Post-module/macro guard ensuring expanded code introduces no forbidden user-facing `__xa_*` symbol references. */
export function xaCheckNoInternalSymsOnly(forms: unknown): unknown {
  return xaCheckNoInternalSymsOnlyOpts(forms, null);
}

