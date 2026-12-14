// [Alien pure view (js) | 66 fns, 0 structs | 0 effectful]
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
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Surface parse node cap per linear length expression (Wave-T21 Section 4.2). */
/** @returns {bigint} */
function xalT21cMaxNodes() {
  return 32n;
}

/** Surface parse nesting depth cap per linear length expression. */
/** @returns {bigint} */
function xalT21cMaxDepth() {
  return 8n;
}

/** Distinct length variable cap per linear length expression. */
/** @returns {bigint} */
function xalT21cMaxVars() {
  return 8n;
}

/** Surface literal and final canonical coefficient bound ([-1048576, 1048576]). */
/** @returns {bigint} */
function xalT21cMaxLit() {
  return 1048576n;
}

/** Intermediate exact arithmetic work bound ([-2^30, 2^30]). */
/** @returns {bigint} */
function xalT21cMaxWork() {
  return 1073741824n;
}

/** True when a type-position length expression is a compound list rather than an atom. */
/** @param {unknown} x @returns {boolean} */
function xalT21cLinShapeP(x) {
  return (
    pairp(x)
      ? (
        al_truthy(xalProperListP(x))
          ? (symbolp(head(x)) && (al_bool((!(head(x) === null))) && al_bool((!(al_eq(head(x), true))))))
          : null
      )
      : null
  );
}

/** Build a C10 fail-closed diagnostic for an unmodelled linear-length obligation. */
/** @param {string} ctx @param {string} reason @returns {[boolean, unknown]} */
function xalT21cC10(ctx, reason) {
  return cons(null, ("Unmodelled length obligation in " + ctx + ": " + reason));
}

/** Test whether an exact integer lies within [-lim, lim]. */
// local
/** @param {unknown} v @param {bigint} lim @returns {boolean} */
function xalT21cInBoundP(v, lim) {
  return (al_bool((v >= (0n - lim))) && al_bool((v <= lim)));
}

/** Compare two symbols by lowercased string name. */
// local
/** @param {string} a @param {string} b @returns {boolean} */
function xalT21cSymLtP(a, b) {
  const sa = stringDowncase(al_str(a));
  const sb = stringDowncase(al_str(b));
  return xalT12StrLtLoop(sa, sb, 0n, al_len(sa), al_len(sb));
}

/** Merge two sorted (sym . coeff) lists with exact addition, checking intermediate bounds. */
// local
/** @param {unknown} as @param {unknown} bs @param {readonly unknown[]} acc @returns {[boolean, unknown]} */
function xalT21cMergeTerms(as, bs, acc) {
  if (((as === null) && (bs === null))) {
    return cons(true, reverse(acc));
  } else if ((as === null)) {
    return cons(true, xalRevAppend(acc, bs));
  } else if ((bs === null)) {
    return cons(true, xalRevAppend(acc, as));
  } else {
    const a = head(as);
    const b = head(bs);
    const va = head(a);
    const vb = head(b);
    if (al_eq(va, vb)) {
      const c = (tail(a) + tail(b));
      if ((!(al_truthy(xalT21cInBoundP(c, xalT21cMaxWork()))))) {
        return cons(null, "budget");
      } else {
        return xalT21cMergeTerms(tail(as), tail(bs), ((c === 0n) ? acc : cons(cons(va, c), acc)));
      }
    } else if (al_truthy(xalT21cSymLtP(va, vb))) {
      return xalT21cMergeTerms(tail(as), bs, cons(a, acc));
    } else {
      return xalT21cMergeTerms(as, tail(bs), cons(b, acc));
    }
  }
}

/** Scale every coefficient in a term list by non-negative integer k. */
// local
/** @param {unknown} ts @param {unknown} k @param {readonly unknown[]} acc @returns {[boolean, unknown]} */
function xalT21cScaleTerms(ts, k, acc) {
  if ((ts === null)) {
    return cons(true, reverse(acc));
  } else if ((k === 0n)) {
    return cons(true, null);
  } else {
    const c = (tail(head(ts)) * k);
    if ((!(al_truthy(xalT21cInBoundP(c, xalT21cMaxWork()))))) {
      return cons(null, "budget");
    } else {
      return xalT21cScaleTerms(tail(ts), k, cons(cons(head(head(ts)), c), acc));
    }
  }
}

/** Negate every coefficient in a term list, checking intermediate bounds. */
// local
/** @param {unknown} ts @param {readonly unknown[]} acc @returns {[boolean, unknown]} */
function xalT21cNegTerms(ts, acc) {
  if ((ts === null)) {
    return cons(true, reverse(acc));
  } else {
    const c = (0n - tail(head(ts)));
    if ((!(al_truthy(xalT21cInBoundP(c, xalT21cMaxWork()))))) {
      return cons(null, "budget");
    } else {
      return xalT21cNegTerms(tail(ts), cons(cons(head(head(ts)), c), acc));
    }
  }
}

/** Add two canonical linear forms (c0 . terms) within intermediate work and variable caps. */
// local
/** @param {unknown} l1 @param {unknown} l2 @returns {[boolean, unknown]} */
function xalT21cLinAdd(l1, l2) {
  const c0 = (head(l1) + head(l2));
  if ((!(al_truthy(xalT21cInBoundP(c0, xalT21cMaxWork()))))) {
    return cons(null, "budget");
  } else {
    return xalLetOk(
      (ts(xalT21cMergeTerms(tail(l1), tail(l2), null)))(),
      ((xalProperListLen(ts) > xalT21cMaxVars()) ? cons(null, "budget") : cons(true, cons(c0, ts)))
    );
  }
}

/** Subtract canonical linear form l2 from l1. */
// local
/** @param {unknown} l1 @param {unknown} l2 @returns {[boolean, unknown]} */
function xalT21cLinSub(l1, l2) {
  const c0 = (0n - head(l2));
  if ((!(al_truthy(xalT21cInBoundP(c0, xalT21cMaxWork()))))) {
    return cons(null, "budget");
  } else {
    return xalLetOk((nts(xalT21cNegTerms(tail(l2), null)))(), xalT21cLinAdd(l1, cons(c0, nts)));
  }
}

/** Scale canonical linear form l by non-negative integer k. */
// local
/** @param {unknown} l @param {unknown} k @returns {[boolean, unknown]} */
function xalT21cLinScale(l, k) {
  const c0 = (head(l) * k);
  if ((!(al_truthy(xalT21cInBoundP(c0, xalT21cMaxWork()))))) {
    return cons(null, "budget");
  } else {
    return xalLetOk((ts(xalT21cScaleTerms(tail(l), k, null)))(), cons(true, cons(c0, ts)));
  }
}

/** Check that every final canonical coefficient lies within [-1048576, 1048576]. */
// local
/** @param {unknown} ts @returns {boolean} */
function xalT21cCanonBoundsOkP(ts) {
  if ((ts === null)) {
    return true;
  } else if ((!(al_truthy(xalT21cInBoundP(tail(head(ts)), xalT21cMaxLit()))))) {
    return null;
  } else {
    return xalT21cCanonBoundsOkP(tail(ts));
  }
}

/** Parse + operands and accumulate their canonical sum and AST node count. */
// local
/** @param {unknown} args @param {unknown} tparams @param {bigint} depth @param {bigint} nodes @param {unknown} acc @param {unknown} root @returns {[boolean, unknown]} */
function xalT21cParseSum(args, tparams, depth, nodes, acc, root) {
  if ((args === null)) {
    return cons(true, cons(acc, nodes));
  } else {
    return xalLetOk(
      (r(xalT21cParseRec(head(args), tparams, depth, nodes, root)))(),
      (() => {
        const sr = xalT21cLinAdd(acc, head(r));
        if ((head(sr) === null)) {
          return cons(null, ("Type error: length " + formatSexp(root) + " exceeds the length budget"));
        } else {
          return xalT21cParseSum(tail(args), tparams, depth, tail(r), tail(sr), root);
        }
      })()
    );
  }
}

/** Parse (* a b): at least one operand must be a non-negative integer literal within budget. */
// local
/** @param {unknown} a @param {unknown} b @param {unknown} tparams @param {bigint} depth @param {bigint} nodes @param {unknown} root @returns {[boolean, unknown]} */
function xalT21cParseMul(a, b, tparams, depth, nodes, root) {
  const aLit = (numberp(a) && al_bool((!f64p(a))));
  const bLit = (numberp(b) && al_bool((!f64p(b))));
  if (((!al_truthy(aLit)) && (!al_truthy(bLit)))) {
    return cons(
      null,
      ("Type error: nonlinear length " + formatSexp(root) + ": a length may multiply a variable only by a non-negative integer literal")
    );
  } else if (((al_truthy(aLit) && (a < 0n)) || (al_truthy(bLit) && (b < 0n)))) {
    return cons(
      null,
      ("Type error: nonlinear length " + formatSexp(root) + ": a length may multiply a variable only by a non-negative integer literal")
    );
  } else if (((al_truthy(aLit) && (a > xalT21cMaxLit())) || (al_truthy(bLit) && (b > xalT21cMaxLit())))) {
    return cons(null, ("Type error: length " + formatSexp(root) + " exceeds the length budget"));
  } else if (al_truthy(aLit)) {
    return xalLetOk(
      (r(xalT21cParseRec(b, tparams, depth, al_wrap((nodes + 1n)), root)))(),
      (() => {
        const sr = xalT21cLinScale(head(r), a);
        if ((head(sr) === null)) {
          return cons(null, ("Type error: length " + formatSexp(root) + " exceeds the length budget"));
        } else {
          return cons(true, cons(tail(sr), tail(r)));
        }
      })()
    );
  } else {
    return xalLetOk(
      (r(xalT21cParseRec(a, tparams, depth, al_wrap((nodes + 1n)), root)))(),
      (() => {
        const sr = xalT21cLinScale(head(r), b);
        if ((head(sr) === null)) {
          return cons(null, ("Type error: length " + formatSexp(root) + " exceeds the length budget"));
        } else {
          return cons(true, cons(tail(sr), tail(r)));
        }
      })()
    );
  }
}

/** Recursively parse and fold one length expression under node and depth caps. */
// local
/** @param {unknown} e @param {unknown} tparams @param {bigint} depth @param {bigint} nodes @param {unknown} root @returns {[boolean, unknown]} */
function xalT21cParseRec(e, tparams, depth, nodes, root) {
  const n1 = al_wrap((nodes + 1n));
  if (((depth > xalT21cMaxDepth()) || (n1 > xalT21cMaxNodes()))) {
    return cons(null, ("Type error: length " + formatSexp(root) + " exceeds the length budget"));
  } else if (f64p(e)) {
    return cons(null, ("Type error: length " + formatSexp(root) + " exceeds the length budget"));
  } else if (numberp(e)) {
    if ((e < 0n)) {
      return cons(null, ("Type error: length " + formatSexp(e) + " is negative"));
    } else if ((e > xalT21cMaxLit())) {
      return cons(null, ("Type error: length " + formatSexp(root) + " exceeds the length budget"));
    } else {
      return cons(true, cons(cons(e, null), n1));
    }
  } else if ((symbolp(e) && (!(e === null)) && (!(al_eq(e, true))) && (!(al_eq(e, sym("_")))))) {
    if ((!(member(e, tparams) === null))) {
      return cons(true, cons(cons(0n, [cons(e, 1n)]), n1));
    } else {
      return cons(null, ("Type error: undeclared length parameter " + al_str(e)));
    }
  } else if ((!al_truthy(xalT21cLinShapeP(e)))) {
    return cons(null, ("Type error: invalid length expression " + formatSexp(e)));
  } else {
    const op = head(e);
    const args = tail(e);
    const argc = xalProperListLen(args);
    const d1 = al_wrap((depth + 1n));
    if (al_eq(op, sym("+"))) {
      if (((argc < 2n) || (argc > 8n))) {
        return cons(null, ("Type error: length " + formatSexp(root) + " exceeds the length budget"));
      } else {
        return xalT21cParseSum(args, tparams, d1, n1, cons(0n, null), root);
      }
    } else if (al_eq(op, sym("-"))) {
      if ((!(argc === 2n))) {
        return cons(null, ("Type error: length " + formatSexp(root) + " exceeds the length budget"));
      } else {
        return xalLetOk(
          (r1(xalT21cParseRec(nth(0n, args), tparams, d1, n1, root)))(r2(xalT21cParseRec(nth(1n, args), tparams, d1, tail(r1), root))),
          (() => {
            const sr = xalT21cLinSub(head(r1), head(r2));
            if ((head(sr) === null)) {
              return cons(null, ("Type error: length " + formatSexp(root) + " exceeds the length budget"));
            } else {
              return cons(true, cons(tail(sr), tail(r2)));
            }
          })()
        );
      }
    } else if (al_eq(op, sym("*"))) {
      if ((!(argc === 2n))) {
        return cons(null, ("Type error: length " + formatSexp(root) + " exceeds the length budget"));
      } else {
        return xalT21cParseMul(nth(0n, args), nth(1n, args), tparams, d1, n1, root);
      }
    } else {
      return cons(
        null,
        ("Type error: " + al_str(op) + " is not a length operator; lengths use +, - and * by an integer literal")
      );
    }
  }
}

/** Parse and canonicalize a surface length expression, enforcing final bounds and non-negative constants. */
/** @param {unknown} expr @param {unknown} tparams @returns {[boolean, unknown]} */
function xalT21cParseLin(expr, tparams) {
  return xalLetOk(
    (r(xalT21cParseRec(expr, tparams, 0n, 0n, expr)))(),
    (() => {
      const lin = head(r);
      const c0 = head(lin);
      const ts = tail(lin);
      if (((!(al_truthy(xalT21cInBoundP(c0, xalT21cMaxLit())))) ||
        (!al_truthy(xalT21cCanonBoundsOkP(ts))) ||
        (xalProperListLen(ts) > xalT21cMaxVars()))) {
        return cons(null, ("Type error: length " + formatSexp(expr) + " exceeds the length budget"));
      } else if (((ts === null) && (c0 < 0n))) {
        return cons(null, ("Type error: length " + formatSexp(expr) + " is negative"));
      } else {
        return cons(true, lin);
      }
    })()
  );
}

/** Collect all 0-arity type-parameter symbols from tmap for type-expression validation. */
// local
/** @param {unknown} ks @param {unknown} tmap @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT21cTmapZeroSyms(ks, tmap, acc) {
  if ((!pairp(ks))) {
    return acc;
  } else {
    return xalT21cTmapZeroSyms(tail(ks), tmap, (al_truthy(xalTmapEntryIsZeroP((tmap.get(head(ks)) ?? null))) ? cons(head(ks), acc) : acc));
  }
}

/** True when x is a valid compound linear length slot under tmap (admitted by xal-t12-vlen-slot-ok-p). */
/** @param {unknown} x @param {unknown} tmap @returns {boolean} */
function xalT21cLinSlotOkP(x, tmap) {
  if ((!al_truthy(xalT21cLinShapeP(x)))) {
    return null;
  } else {
    const tps = ((tmap === null) ? null : xalT21cTmapZeroSyms(mapKeys(tmap), tmap, null));
    return al_bool((!(head(xalT21cParseLin(x, tps)) === null)));
  }
}

/** True when a type expression contains a compound linear vector length anywhere (used to fail closed on let/mv-let). */
/** @param {unknown} ty @returns {boolean} */
function xalT21cTypeHasLinP(ty) {
  if ((!pairp(ty))) {
    return null;
  } else if ((!al_truthy(xalProperListP(ty)))) {
    return null;
  } else if (al_truthy((() => {
    const p = xalT12VecTypeParts(ty);
    return ((!(p === null)) ? xalT21cLinShapeP(tail(p)) : null);
  })())) {
    return true;
  } else {
    return xalT21cListHasLinP(tail(ty));
  }
}

/** True when any element of a type-argument list contains a compound linear vector length. */
// local
/** @param {unknown} xs @returns {boolean} */
function xalT21cListHasLinP(xs) {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xalT21cTypeHasLinP(head(xs)))) {
    return true;
  } else {
    return xalT21cListHasLinP(tail(xs));
  }
}

/** True when a length slot is a literal, symbolic variable, or compound linear expression. */
/** @param {unknown} x @returns {boolean} */
function xalT21cLenSlotKP(x) {
  return ((!(xalVecLenLitP(x) === null)) ? true : al_or(xalT12LenSymP(x), () => xalT21cLinShapeP(x)));
}

/** True when any parameter or return type has a compound length slot. */
/** @param {unknown} types @param {unknown} rawret @returns {boolean} */
function xalT21cSigHasCompoundP(types, rawret) {
  if (pairp(types)) {
    const p = xalT12VecTypeParts(head(types));
    if (((!(p === null)) && al_truthy(xalT21cLinShapeP(tail(p))))) {
      return true;
    } else {
      return xalT21cSigHasCompoundP(tail(types), rawret);
    }
  } else {
    const p = xalT12VecTypeParts(rawret);
    return ((!(p === null)) ? xalT21cLinShapeP(tail(p)) : null);
  }
}

/** True when canonical form c0 + sum(ci * vi) is syntactically non-negative. */
// local
/** @param {unknown} lin @returns {boolean} */
function xalT21cNonnegSynP(lin) {
  return ((head(lin) >= 0n) ? xalT21cCoeffsNonnegP(tail(lin)) : null);
}

/** True when every coefficient in a canonical term list is non-negative. */
// local
/** @param {unknown} ts @returns {boolean} */
function xalT21cCoeffsNonnegP(ts) {
  if ((ts === null)) {
    return true;
  } else if ((tail(head(ts)) < 0n)) {
    return null;
  } else {
    return xalT21cCoeffsNonnegP(tail(ts));
  }
}

/** Build a positive Alien arithmetic term for (v . c) with c > 0 using anchor-expr. */
// local
/** @param {unknown} c @param {unknown} aexpr @returns {unknown} */
function xalT21cPosTermExpr(c, aexpr) {
  if ((c === 1n)) {
    return aexpr;
  } else {
    return [sym("*"), c, aexpr];
  }
}

/** Partition canonical terms into positive and negated-negative Alien arithmetic operand lists. */
// local
/** @param {unknown} ts @param {ReadonlyMap<unknown, unknown>} amap @param {readonly unknown[]} pos @param {readonly unknown[]} neg @returns {[unknown, unknown]} */
function xalT21cSplitExprTerms(ts, amap, pos, neg) {
  if ((ts === null)) {
    return cons(reverse(pos), reverse(neg));
  } else {
    const v = head(head(ts));
    const c = tail(head(ts));
    const ae = al_at((amap.get(v) ?? null), 2n);
    if ((c > 0n)) {
      return xalT21cSplitExprTerms(tail(ts), amap, cons(xalT21cPosTermExpr(c, ae), pos), neg);
    } else {
      return xalT21cSplitExprTerms(tail(ts), amap, pos, cons(xalT21cPosTermExpr((0n - c), ae), neg));
    }
  }
}

/** Fold a non-empty list of Alien terms into binary + expressions. */
// local
/** @param {unknown} xs @returns {unknown} */
function xalT21cFoldPlus(xs) {
  if ((xs === null)) {
    return 0n;
  } else if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return [sym("+"), head(xs), xalT21cFoldPlus(tail(xs))];
  }
}

/** Instantiate a canonical linear form over the anchor map as an Alien arithmetic expression. */
// local
/** @param {unknown} lin @param {ReadonlyMap<unknown, unknown>} amap @returns {unknown} */
function xalT21cSubstLin(lin, amap) {
  const c0 = head(lin);
  const sp = xalT21cSplitExprTerms(tail(lin), amap, null, null);
  const pos0 = head(sp);
  const neg0 = tail(sp);
  const pos = ((c0 > 0n) ? cons(c0, pos0) : pos0);
  const neg = ((c0 < 0n) ? cons((0n - c0), neg0) : neg0);
  if (((pos === null) && (neg === null))) {
    return 0n;
  } else if ((neg === null)) {
    return xalT21cFoldPlus(pos);
  } else if ((pos === null)) {
    return [sym("-"), 0n, xalT21cFoldPlus(neg)];
  } else {
    return [sym("-"), xalT21cFoldPlus(pos), xalT21cFoldPlus(neg)];
  }
}

/** True when any nested (non-top-level) position carries a vector length slot (atomic or compound). */
// local
/** @param {unknown} ty @param {boolean} topP @param {unknown} tparams @returns {boolean} */
function xalT21cNestedLenP(ty, topP, tparams) {
  if ((!pairp(ty))) {
    return null;
  } else if ((!al_truthy(xalProperListP(ty)))) {
    return null;
  } else {
    const parts = xalT12VecTypeParts(ty);
    if (((!(parts === null)) &&
      (!al_truthy(topP)) &&
      ((!(xalVecLenLitP(tail(parts)) === null)) ||
        al_truthy(xalT21cLinShapeP(tail(parts))) ||
        (symbolp(tail(parts)) && (!(member(tail(parts), tparams) === null)))))) {
      return true;
    } else if (((!(parts === null)) && al_truthy(topP))) {
      if (al_equal(head(parts), "vec")) {
        return xalT21cNestedLenP(head(tail(ty)), null, tparams);
      } else {
        return null;
      }
    } else {
      return xalT21cNestedLenList(tail(ty), tparams);
    }
  }
}

/** Scan a type-argument list for nested vector length indices. */
// local
/** @param {unknown} xs @param {unknown} tparams @returns {boolean} */
function xalT21cNestedLenList(xs, tparams) {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xalT21cNestedLenP(head(xs), null, tparams))) {
    return true;
  } else {
    return xalT21cNestedLenList(tail(xs), tparams);
  }
}

/** Check that no parameter or return type carries a nested length index. */
// local
/** @param {unknown} types @param {unknown} rawret @param {unknown} tparams @returns {(string | null)} */
function xalT21cCheckNoNested(types, rawret, tparams) {
  if (pairp(types)) {
    if (al_truthy(xalT21cNestedLenP(head(types), true, tparams))) {
      return "Type error: a length index is only allowed at the top level of a parameter or return type";
    } else {
      return xalT21cCheckNoNested(tail(types), rawret, tparams);
    }
  } else if (al_truthy(xalT21cNestedLenP(rawret, true, tparams))) {
    return "Type error: a length index is only allowed at the top level of a parameter or return type";
  } else {
    return null;
  }
}

/** Parse every parameter's length slot into entries (vec pname fam op lin is-compound). */
// local
/** @param {unknown} names @param {unknown} types @param {unknown} tparams @param {readonly unknown[]} acc @returns {[boolean, unknown]} */
function xalT21cCollectParamLens(names, types, tparams, acc) {
  if (((!pairp(names)) || (!pairp(types)))) {
    return cons(true, reverse(acc));
  } else {
    const ty = head(types);
    const parts = xalT12VecTypeParts(ty);
    if ((parts === null)) {
      return xalT21cCollectParamLens(tail(names), tail(types), tparams, acc);
    } else {
      return xalLetOk(
        (lin(xalT21cParseLin(tail(parts), tparams)))(),
        (() => {
          const fam = head(parts);
          const op = xalT12FamilyLenop(head(parts));
          return xalT21cCollectParamLens(tail(names), tail(types), tparams, cons([head(names), fam, op, lin, xalT21cLinShapeP(tail(parts))], acc));
        })()
      );
    }
  }
}

/** Collect distinct length variables from all parsed parameter entries and an optional return lin. */
// local
/** @param {unknown} pents @param {unknown} retLin @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT21cCollectAllLvs(pents, retLin, acc) {
  if (pairp(pents)) {
    return xalT21cCollectAllLvs(tail(pents), retLin, xalT21cAddTermVars(tail(al_at(head(pents), 3n)), acc));
  } else if ((!(retLin === null))) {
    return xalT21cAddTermVars(tail(retLin), acc);
  } else {
    return reverse(acc);
  }
}

/** Push variable names from a canonical term list onto acc without duplicates. */
// local
/** @param {unknown} ts @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT21cAddTermVars(ts, acc) {
  if ((ts === null)) {
    return acc;
  } else {
    const v = head(head(ts));
    return xalT21cAddTermVars(tail(ts), ((!(member(v, acc) === null)) ? acc : cons(v, acc)));
  }
}

/** Check whether any collected length variable clashes with an ordinary element/type variable position. */
// local
/** @param {unknown} lvs @param {unknown} types @param {unknown} rawret @returns {(string | null)} */
function xalT21cCheckLvClashes(lvs, types, rawret) {
  if ((lvs === null)) {
    return null;
  } else if (al_truthy(xalT12LenvarElemClash(types, head(lvs), rawret))) {
    return ("Type error: header parameter " + al_str(head(lvs)) + " is used as both a length variable and an element type variable");
  } else {
    return xalT21cCheckLvClashes(tail(lvs), types, rawret);
  }
}

/** Count how many parameter length entries mention variable v. */
// local
/** @param {unknown} pents @param {unknown} v @param {bigint} n @returns {bigint} */
function xalT21cCountVarParams(pents, v, n) {
  if ((pents === null)) {
    return n;
  } else {
    const hasV = al_bool((!(assoc(v, tail(al_at(head(pents), 3n))) === null)));
    return xalT21cCountVarParams(tail(pents), v, (al_truthy(hasV) ? al_wrap((n + 1n)) : n));
  }
}

/** Find leftmost atomic parameter (c0=0, terms=((v . 1))) for v, preferring modelled families. */
// local
/** @param {unknown} pents @param {unknown} v @param {boolean} wantModelled @returns {unknown} */
function xalT21cFindAtomicAnchor(pents, v, wantModelled) {
  if ((pents === null)) {
    return null;
  } else {
    const e = head(pents);
    const op = al_at(e, 2n);
    const lin = al_at(e, 3n);
    const ts = tail(lin);
    const isAtom = (
      al_bool((head(lin) === 0n)) &&
      (
        pairp(ts) &&
        (al_bool((tail(ts) === null)) && (al_eq(head(head(ts)), v) && al_bool((tail(head(ts)) === 1n))))
      )
    );
    if ((al_truthy(isAtom) && ((!al_truthy(wantModelled)) || (!(op === null))))) {
      return e;
    } else {
      return xalT21cFindAtomicAnchor(tail(pents), v, wantModelled);
    }
  }
}

/** Find a unique self-anchor parameter for v: terms=((v . k)) with k >= 1 and v in no other param. */
// local
/** @param {unknown} pents @param {unknown} v @returns {unknown} */
function xalT21cFindSelfAnchor(pents, v) {
  if ((!(xalT21cCountVarParams(pents, v, 0n) === 1n))) {
    return null;
  } else {
    return xalT21cFindSelfAnchorLoop(pents, v);
  }
}

/** Scan parameter entries for the unique single-variable linear entry mentioning v with k > 0. */
// local
/** @param {unknown} pents @param {unknown} v @returns {unknown} */
function xalT21cFindSelfAnchorLoop(pents, v) {
  if ((pents === null)) {
    return null;
  } else {
    const e = head(pents);
    const ts = tail(al_at(e, 3n));
    if ((pairp(ts) && (tail(ts) === null) && al_eq(head(head(ts)), v) && (tail(head(ts)) > 0n))) {
      return e;
    } else {
      return xalT21cFindSelfAnchorLoop(tail(pents), v);
    }
  }
}

/** Resolve the anchor for one length variable v, failing closed with C10 when unmodelled. */
// local
/** @param {unknown} v @param {unknown} pents @param {string} ctx @returns {[boolean, unknown]} */
function xalT21cResolveOneAnchor(v, pents, ctx) {
  const modAt = xalT21cFindAtomicAnchor(pents, v, true);
  if ((!(modAt === null))) {
    return cons(true, cons([sym("atomic"), al_at(modAt, 0n), [al_at(modAt, 2n), al_at(modAt, 0n)]], null));
  } else {
    const fltAt = xalT21cFindAtomicAnchor(pents, v, null);
    if ((!(fltAt === null))) {
      return cons(true, cons([sym("float"), al_at(fltAt, 0n), null], null));
    } else {
      const sa = xalT21cFindSelfAnchor(pents, v);
      if ((sa === null)) {
        return xalT21cC10(ctx, ("length variable " + al_str(v) + " has no modelled anchor parameter"));
      } else {
        const pname = al_at(sa, 0n);
        const op = al_at(sa, 2n);
        const lin = al_at(sa, 3n);
        const c0 = head(lin);
        const k = tail(head(tail(lin)));
        if ((k > 1n)) {
          return xalT21cC10(ctx, ("self-anchor for " + al_str(v) + " requires divisibility by " + al_str(k)));
        } else if ((op === null)) {
          return xalT21cC10(ctx, ("self-anchor for " + al_str(v) + " depends on an unmodelled float lane"));
        } else {
          const lt = [op, pname];
          const aexpr = ((c0 === 0n) ? lt : ((c0 > 0n) ? [sym("-"), lt, c0] : [sym("+"), lt, (0n - c0)]));
          const req = ((c0 > 0n) ? [[sym(">="), lt, c0]] : null);
          return cons(true, cons([sym("self"), pname, aexpr], req));
        }
      }
    }
  }
}

/** Resolve anchors for all length variables in a signature. */
// local
/** @param {unknown} lvs @param {unknown} pents @param {string} ctx @param {ReadonlyMap<unknown, unknown>} amap @param {readonly unknown[]} reqs @returns {[boolean, unknown]} */
function xalT21cBuildAnchors(lvs, pents, ctx, amap, reqs) {
  if ((lvs === null)) {
    return cons(true, cons(amap, reverse(reqs)));
  } else {
    return xalLetOk(
      (r(xalT21cResolveOneAnchor(head(lvs), pents, ctx)))(),
      xalT21cBuildAnchors(tail(lvs), pents, ctx, mapPut(amap, head(lvs), head(r)), xalRevAppend(tail(r), reqs))
    );
  }
}

/** Verify no variable in a canonical term list depends on a float-lane anchor. */
// local
/** @param {unknown} ts @param {ReadonlyMap<unknown, unknown>} amap @param {string} ctx @returns {[boolean, unknown]} */
function xalT21cCheckNoFloatAnchor(ts, amap, ctx) {
  if ((ts === null)) {
    return cons(true, null);
  } else {
    const v = head(head(ts));
    const a = (amap.get(v) ?? null);
    if (((a === null) || al_eq(al_at(a, 0n), sym("float")))) {
      return xalT21cC10(ctx, ("length variable " + al_str(v) + " depends on an unmodelled float-lane anchor"));
    } else {
      return xalT21cCheckNoFloatAnchor(tail(ts), amap, ctx);
    }
  }
}

/** True when parameter entry e is the atomic or self anchor for its sole variable. */
// local
/** @param {unknown} e @param {ReadonlyMap<unknown, unknown>} amap @returns {boolean} */
function xalT21cIsAnchorParamP(e, amap) {
  const ts = tail(al_at(e, 3n));
  const v = ((pairp(ts) && (tail(ts) === null)) ? head(head(ts)) : null);
  const a = ((v === null) ? null : (amap.get(v) ?? null));
  return (al_bool((!(a === null))) && al_eq(al_at(a, 1n), al_at(e, 0n)));
}

/** Emit implicit linear entry preconditions for each parameter length entry. */
// local
/** @param {unknown} pents @param {ReadonlyMap<unknown, unknown>} amap @param {string} ctx @param {readonly unknown[]} acc @returns {[boolean, unknown]} */
function xalT21cEmitParamFacts(pents, amap, ctx, acc) {
  if ((pents === null)) {
    return cons(true, reverse(acc));
  } else {
    const e = head(pents);
    const pname = al_at(e, 0n);
    const fam = al_at(e, 1n);
    const op = al_at(e, 2n);
    const lin = al_at(e, 3n);
    const isCmp = al_at(e, 4n);
    if ((op === null)) {
      if (al_truthy(isCmp)) {
        return xalT21cC10(ctx, ("compound length on unmodelled float lane " + fam));
      } else {
        return xalT21cEmitParamFacts(tail(pents), amap, ctx, acc);
      }
    } else if (((tail(lin) === null) && (!al_truthy(isCmp)))) {
      return xalT21cEmitParamFacts(tail(pents), amap, ctx, acc);
    } else {
      return xalLetOk(
        (_f(xalT21cCheckNoFloatAnchor(tail(lin), amap, ctx)))(),
        (() => {
          const expr = xalT21cSubstLin(lin, amap);
          const acc1 = (al_truthy(xalT21cIsAnchorParamP(e, amap)) ? acc : cons([sym("="), [op, pname], expr], acc));
          const acc2 = (
            (al_truthy(xalT21cNonnegSynP(lin)) || al_truthy(xalT21cIsAnchorParamP(e, amap)))
              ? acc1
              : cons([sym(">="), expr, 0n], acc1)
          );
          return xalT21cEmitParamFacts(tail(pents), amap, ctx, acc2);
        })()
      );
    }
  }
}

/** Emit implicit return length obligation and any return-only L >= 0 entry guard. */
// local
/** @param {unknown} rawret @param {unknown} retLin @param {ReadonlyMap<unknown, unknown>} amap @param {string} ctx @returns {[boolean, unknown]} */
function xalT21cEmitRetFacts(rawret, retLin, amap, ctx) {
  if ((retLin === null)) {
    return cons(true, cons(null, null));
  } else {
    const parts = xalT12VecTypeParts(rawret);
    const fam = head(parts);
    const op = xalT12FamilyLenop(fam);
    const isCmp = xalT21cLinShapeP(tail(parts));
    if ((op === null)) {
      return xalT21cC10(ctx, ("return length on unmodelled float lane " + fam));
    } else if (((tail(retLin) === null) && (!al_truthy(isCmp)))) {
      return cons(true, cons(null, null));
    } else {
      return xalLetOk(
        (_f(xalT21cCheckNoFloatAnchor(tail(retLin), amap, ctx)))(),
        (() => {
          const expr = xalT21cSubstLin(retLin, amap);
          const req = (al_truthy(xalT21cNonnegSynP(retLin)) ? null : [[sym(">="), expr, 0n]]);
          const ens = [[sym("="), [op, sym("result")], expr]];
          return cons(true, cons(req, ens));
        })()
      );
    }
  }
}

/** Whole-signature Pillar C length-fact builder called from xal-t12-pass when a compound length appears. */
/** @param {unknown} names @param {unknown} types @param {unknown} rawret @param {unknown} tparams @param {string} ctx @returns {[boolean, unknown]} */
function xalT21cVlenSigFacts(names, types, rawret, tparams, ctx) {
  const nestMsg = xalT21cCheckNoNested(types, rawret, tparams);
  if ((!(nestMsg === null))) {
    return cons(null, nestMsg);
  } else {
    return xalLetOk(
      (pents(xalT21cCollectParamLens(names, types, tparams, null)))(
        retLin(
          (() => {
            const rp = xalT12VecTypeParts(rawret);
            if ((rp === null)) {
              return cons(true, null);
            } else {
              return xalT21cParseLin(tail(rp), tparams);
            }
          })()
        )
      ),
      (() => {
        const lvs = xalT21cCollectAllLvs(pents, retLin, null);
        const clash = xalT21cCheckLvClashes(lvs, types, rawret);
        if ((!(clash === null))) {
          return cons(null, clash);
        } else {
          return xalLetOk(
            (ar(xalT21cBuildAnchors(lvs, pents, ctx, new Map(), null)))(
              preqs(xalT21cEmitParamFacts(pents, head(ar), ctx, null)),
              rres(xalT21cEmitRetFacts(rawret, retLin, head(ar), ctx))
            ),
            cons(true, cons(xalAppendFast(tail(ar), xalAppendFast(preqs, head(rres))), tail(rres)))
          );
        }
      })()
    );
  }
}

/** Emit AVal definitions for vec-append, vec-push, vec-sub, vec-take, vec-drop and vec-tail. */
// local
/** @returns {string} */
function xalEmitPreludeT21cAval() {
  return bytesConcat(
    [
      "@[simp] def aVecAppend : AVal -> AVal -> AVal\n",
      "  | AVal.vec xs, AVal.vec ys => if xs.length + ys.length ≤ 33554432 then AVal.vec (xs ++ ys) else AVal.err \"oob\"\n",
      "  | AVal.i64vec xs, AVal.i64vec ys => if xs.length + ys.length ≤ 33554432 then AVal.i64vec (xs ++ ys) else AVal.err \"oob\"\n",
      "  | AVal.i32vec xs, AVal.i32vec ys => if xs.length + ys.length ≤ 134217724 then AVal.i32vec (xs ++ ys) else AVal.err \"oob\"\n",
      "  | AVal.u8vec xs, AVal.u8vec ys => if xs.length + ys.length ≤ 268435456 then AVal.u8vec (xs ++ ys) else AVal.err \"oob\"\n",
      "  | AVal.f32vec xs, AVal.f32vec ys => if xs.length + ys.length ≤ 134217724 then AVal.f32vec (xs ++ ys) else AVal.err \"oob\"\n",
      "  | AVal.f64vec xs, AVal.f64vec ys => if xs.length + ys.length ≤ 33554432 then AVal.f64vec (xs ++ ys) else AVal.err \"oob\"\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aVecPush : AVal -> AVal -> AVal\n",
      "  | AVal.vec xs, x => if xs.length + 1 ≤ 33554432 then AVal.vec (xs ++ [x]) else AVal.err \"oob\"\n",
      "  | AVal.i64vec xs, AVal.int n =>\n",
      "    if -9223372036854775808 ≤ n ∧ n ≤ 9223372036854775807 then\n",
      "      if xs.length + 1 ≤ 33554432 then AVal.i64vec (xs ++ [n]) else AVal.err \"oob\"\n",
      "    else AVal.err \"type\"\n",
      "  | AVal.i32vec xs, AVal.int n =>\n",
      "    if -2147483648 ≤ n ∧ n ≤ 2147483647 then\n",
      "      if xs.length + 1 ≤ 134217724 then AVal.i32vec (xs ++ [n]) else AVal.err \"oob\"\n",
      "    else AVal.err \"i32-range\"\n",
      "  | AVal.u8vec xs, AVal.int n =>\n",
      "    if 0 ≤ n ∧ n ≤ 255 then\n",
      "      if xs.length + 1 ≤ 268435456 then AVal.u8vec (xs ++ [n]) else AVal.err \"oob\"\n",
      "    else AVal.err \"u8-range\"\n",
      "  | AVal.f32vec xs, x =>\n",
      "    if aIsNum x then\n",
      "      if xs.length + 1 ≤ 134217724 then AVal.f32vec (xs ++ [aValToF32Bits x]) else AVal.err \"oob\"\n",
      "    else AVal.err \"type\"\n",
      "  | AVal.f64vec xs, x =>\n",
      "    if aIsNum x then\n",
      "      if xs.length + 1 ≤ 33554432 then AVal.f64vec (xs ++ [aValToF64Bits x]) else AVal.err \"oob\"\n",
      "    else AVal.err \"type\"\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aVecSub : AVal -> AVal -> AVal -> AVal\n",
      "  | AVal.vec xs, AVal.int lo, AVal.int hi =>\n",
      "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
      "  | AVal.i64vec xs, AVal.int lo, AVal.int hi =>\n",
      "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.i64vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
      "  | AVal.i32vec xs, AVal.int lo, AVal.int hi =>\n",
      "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.i32vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
      "  | AVal.u8vec xs, AVal.int lo, AVal.int hi =>\n",
      "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.u8vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
      "  | AVal.f32vec xs, AVal.int lo, AVal.int hi =>\n",
      "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.f32vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
      "  | AVal.f64vec xs, AVal.int lo, AVal.int hi =>\n",
      "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.f64vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
      "  | _, _, _ => AVal.err \"type\"\n",
      "@[simp] def aVecTake (v k : AVal) : AVal := aVecSub v (AVal.int 0) k\n",
      "@[simp] def aVecDrop (v k : AVal) : AVal := aVecSub v k (aLen v)\n",
      "@[simp] def aVecTail (v : AVal) : AVal := aVecSub v (AVal.int 1) (aLen v)\n"
    ]
  );
}

/** Emit proved 0-sorry AVal length lemmas for aVecAppend, aVecPush and aVecSub. */
// local
/** @returns {string} */
function xalEmitPreludeT21cAvalLemmas() {
  return bytesConcat(
    [
      "theorem aVecAppend_vec_len (xs ys : List AVal) (h : xs.length + ys.length ≤ 33554432) :\n",
      "    aLen (aVecAppend (AVal.vec xs) (AVal.vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
      "  simp [aVecAppend, h, aLen]\n",
      "theorem aVecAppend_i64_len (xs ys : List Int) (h : xs.length + ys.length ≤ 33554432) :\n",
      "    aLen (aVecAppend (AVal.i64vec xs) (AVal.i64vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
      "  simp [aVecAppend, h, aLen]\n",
      "theorem aVecAppend_i32_len (xs ys : List Int) (h : xs.length + ys.length ≤ 134217724) :\n",
      "    aLen (aVecAppend (AVal.i32vec xs) (AVal.i32vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
      "  simp [aVecAppend, h, aLen]\n",
      "theorem aVecAppend_u8_len (xs ys : List Int) (h : xs.length + ys.length ≤ 268435456) :\n",
      "    aLen (aVecAppend (AVal.u8vec xs) (AVal.u8vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
      "  simp [aVecAppend, h, aLen]\n",
      "theorem aVecPush_vec_len (xs : List AVal) (x : AVal) (h : xs.length + 1 ≤ 33554432) :\n",
      "    aLen (aVecPush (AVal.vec xs) x) = AVal.int (Int.ofNat xs.length + 1) := by\n",
      "  simp [aVecPush, h, aLen]\n",
      "theorem aVecPush_i64_len (xs : List Int) (n : Int)\n",
      "    (hr : -9223372036854775808 ≤ n ∧ n ≤ 9223372036854775807) (h : xs.length + 1 ≤ 33554432) :\n",
      "    aLen (aVecPush (AVal.i64vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
      "  simp [aVecPush, hr, h, aLen]\n",
      "theorem aVecPush_i32_len (xs : List Int) (n : Int)\n",
      "    (hr : -2147483648 ≤ n ∧ n ≤ 2147483647) (h : xs.length + 1 ≤ 134217724) :\n",
      "    aLen (aVecPush (AVal.i32vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
      "  simp [aVecPush, hr, h, aLen]\n",
      "theorem aVecPush_u8_len (xs : List Int) (n : Int)\n",
      "    (hr : 0 ≤ n ∧ n ≤ 255) (h : xs.length + 1 ≤ 268435456) :\n",
      "    aLen (aVecPush (AVal.u8vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
      "  simp [aVecPush, hr, h, aLen]\n",
      "theorem aVecSub_vec_len (xs : List AVal) (lo hi : Int)\n",
      "    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
      "    aLen (aVecSub (AVal.vec xs) (AVal.int lo) (AVal.int hi)) = AVal.int (hi - lo) := by\n",
      "  simp only [Int.ofNat_eq_natCast] at h; simp [aVecSub, h, aLen]; omega\n",
      "theorem aVecSub_i64_len (xs : List Int) (lo hi : Int)\n",
      "    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
      "    aLen (aVecSub (AVal.i64vec xs) (AVal.int lo) (AVal.int hi)) = AVal.int (hi - lo) := by\n",
      "  simp only [Int.ofNat_eq_natCast] at h; simp [aVecSub, h, aLen]; omega\n"
    ]
  );
}

/** Emit proof-carrying checked typed vector operations and @[simp] .length lemmas discharged by omega. */
// local
/** @returns {string} */
function xalEmitPreludeT21cChecked() {
  return bytesConcat(
    [
      "def aVecAppendChecked {α : Type} (cap : Int) (xs ys : List α)\n",
      "    (_h_size : Int.ofNat xs.length + Int.ofNat ys.length ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
      "  xs ++ ys\n",
      "@[simp] theorem aVecAppendChecked_length {α : Type} (cap : Int) (xs ys : List α)\n",
      "    (h : Int.ofNat xs.length + Int.ofNat ys.length ≤ cap) :\n",
      "    (aVecAppendChecked cap xs ys h).length = xs.length + ys.length := by\n",
      "  simp [aVecAppendChecked]\n",
      "def aVecPushChecked {α : Type} (cap : Int) (xs : List α) (x : α)\n",
      "    (_h_size : Int.ofNat xs.length + 1 ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
      "  xs ++ [x]\n",
      "@[simp] theorem aVecPushChecked_length {α : Type} (cap : Int) (xs : List α) (x : α)\n",
      "    (h : Int.ofNat xs.length + 1 ≤ cap) :\n",
      "    (aVecPushChecked cap xs x h).length = xs.length + 1 := by\n",
      "  simp [aVecPushChecked]\n",
      "def aVecPushIntChecked (cap lo hi : Int) (xs : List Int) (x : Int)\n",
      "    (_h_size : Int.ofNat xs.length + 1 ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega))\n",
      "    (_h_elem : lo ≤ x ∧ x ≤ hi := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List Int :=\n",
      "  xs ++ [x]\n",
      "@[simp] theorem aVecPushIntChecked_length (cap lo hi : Int) (xs : List Int) (x : Int)\n",
      "    (hs : Int.ofNat xs.length + 1 ≤ cap) (he : lo ≤ x ∧ x ≤ hi) :\n",
      "    (aVecPushIntChecked cap lo hi xs x hs he).length = xs.length + 1 := by\n",
      "  simp [aVecPushIntChecked]\n",
      "def aVecSubChecked {α : Type} (xs : List α) (lo hi : Int)\n",
      "    (_h_bounds : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
      "  (xs.drop lo.toNat).take (hi - lo).toNat\n",
      "@[simp] theorem aVecSubChecked_length {α : Type} (xs : List α) (lo hi : Int)\n",
      "    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
      "    (aVecSubChecked xs lo hi h).length = (hi - lo).toNat := by\n",
      "  simp only [aVecSubChecked, List.length_take, List.length_drop]; simp only [Int.ofNat_eq_natCast] at *; omega\n",
      "def aVecTakeChecked {α : Type} (xs : List α) (k : Int)\n",
      "    (_h_bounds : 0 ≤ k ∧ k ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
      "  xs.take k.toNat\n",
      "@[simp] theorem aVecTakeChecked_length {α : Type} (xs : List α) (k : Int)\n",
      "    (h : 0 ≤ k ∧ k ≤ Int.ofNat xs.length) :\n",
      "    (aVecTakeChecked xs k h).length = k.toNat := by\n",
      "  simp only [aVecTakeChecked, List.length_take]; simp only [Int.ofNat_eq_natCast] at *; omega\n",
      "def aVecDropChecked {α : Type} (xs : List α) (k : Int)\n",
      "    (_h_bounds : 0 ≤ k ∧ k ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
      "  xs.drop k.toNat\n",
      "@[simp] theorem aVecDropChecked_length {α : Type} (xs : List α) (k : Int)\n",
      "    (h : 0 ≤ k ∧ k ≤ Int.ofNat xs.length) :\n",
      "    (aVecDropChecked xs k h).length = xs.length - k.toNat := by\n",
      "  simp only [aVecDropChecked, List.length_drop]\n",
      "def aVecTailChecked {α : Type} (xs : List α)\n",
      "    (_h_nonempty : 1 ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
      "  xs.drop 1\n",
      "@[simp] theorem aVecTailChecked_length {α : Type} (xs : List α)\n",
      "    (h : 1 ≤ Int.ofNat xs.length) :\n",
      "    (aVecTailChecked xs h).length = xs.length - 1 := by\n",
      "  simp only [aVecTailChecked, List.length_drop]\n"
    ]
  );
}

/** Concatenates all Pillar C prelude definitions and proved 0-sorry lemmas. */
/** @returns {string} */
function xalEmitPreludeT21c() {
  return bytesConcat([xalEmitPreludeT21cAval(), xalEmitPreludeT21cAvalLemmas(), xalEmitPreludeT21cChecked()]);
}

/** Export list of all Pillar C prelude declarations re-exported into each self-test namespace. */
/** @returns {string} */
function xalEmitPreludeT21cExports() {
  return bytesConcat(
    [
      " aVecAppend aVecPush aVecSub aVecTake aVecDrop aVecTail ",
      "aVecAppend_vec_len aVecAppend_i64_len aVecAppend_i32_len aVecAppend_u8_len ",
      "aVecPush_vec_len aVecPush_i64_len aVecPush_i32_len aVecPush_u8_len ",
      "aVecSub_vec_len aVecSub_i64_len ",
      "aVecAppendChecked aVecAppendChecked_length aVecPushChecked aVecPushChecked_length ",
      "aVecPushIntChecked aVecPushIntChecked_length aVecSubChecked aVecSubChecked_length ",
      "aVecTakeChecked aVecTakeChecked_length aVecDropChecked aVecDropChecked_length ",
      "aVecTailChecked aVecTailChecked_length"
    ]
  );
}

/** True when a typed function body contains a proof-carrying Pillar C checked vector call. */
/** @param {string} s @returns {boolean} */
function xalT21cCheckedBodyP(s) {
  return al_or(
    xalStrContainsP(s, "aVecAppendChecked"),
    () => al_or(
      xalStrContainsP(s, "aVecPushChecked"),
      () => al_or(
        xalStrContainsP(s, "aVecPushIntChecked"),
        () => al_or(
          xalStrContainsP(s, "aVecSubChecked"),
          () => al_or(
            xalStrContainsP(s, "aVecTakeChecked"),
            () => al_or(xalStrContainsP(s, "aVecDropChecked"), () => xalStrContainsP(s, "aVecTailChecked"))
          )
        )
      )
    )
  );
}

/** True when op is one of the six Wave-T21 Pillar C vector builtins. */
/** @param {unknown} op @returns {boolean} */
function xalT21cVecxOpP(op) {
  return (
    al_eq(op, sym("vec-append")) ||
    (
      al_eq(op, sym("vec-push")) ||
      (
        al_eq(op, sym("vec-sub")) ||
        (al_eq(op, sym("vec-take")) || (al_eq(op, sym("vec-drop")) || al_eq(op, sym("vec-tail"))))
      )
    )
  );
}

/** Maximum runtime vector length cap for a typed vector kind, or 0 for unmodelled/non-vector kinds. */
// local
/** @param {unknown} k @returns {bigint} */
function xalT21cKindCap(k) {
  if ((al_eq(k, sym("i64vec")) || al_eq(k, sym("bvec")))) {
    return xalI64vecMaxLen();
  } else if ((al_eq(k, sym("i32vec")) || al_eq(k, sym("f32vec")))) {
    return xalI32vecMaxLen();
  } else if (al_eq(k, sym("u8vec"))) {
    return xalU8vecMaxLen();
  } else {
    return 0n;
  }
}

/** True when k is one of the five modelled typed-vector kinds (f64vec fails closed with C10). */
// local
/** @param {unknown} k @returns {boolean} */
function xalT21cModelledVecKindP(k) {
  return (
    al_eq(k, sym("i64vec")) ||
    (
      al_eq(k, sym("i32vec")) ||
      (al_eq(k, sym("u8vec")) || (al_eq(k, sym("f32vec")) || al_eq(k, sym("bvec"))))
    )
  );
}

/** Translate a subexpression in either contract mode (in-c = t) or typed-body mode (in-c = nil). */
// local
/** @param {unknown} e @param {unknown} vt @param {unknown} tsigs @param {unknown} tenv @param {unknown} expK @param {boolean} inC @returns {unknown} */
function xalT21cSub(e, vt, tsigs, tenv, expK, inC) {
  if (al_truthy(inC)) {
    return xalContractTerm(e, vt, tsigs, tenv, expK);
  } else {
    return xalTypedExpr(e, vt, tsigs, tenv, null, expK);
  }
}

/** Lower (vec-push v x) onto the exact checked helper for each vector family. */
// local
/** @param {unknown} vExpr @param {unknown} xExpr @param {unknown} rv @param {unknown} vt @param {unknown} tsigs @param {unknown} tenv @param {boolean} inC @returns {unknown} */
function xalT21cLowerPush(vExpr, xExpr, rv, vt, tsigs, tenv, inC) {
  const vk = head(rv);
  const vs = tail(rv);
  if (al_eq(vk, sym("i64vec"))) {
    const rx = xalT21cSub(xExpr, vt, tsigs, tenv, sym("int"), inC);
    if (((rx === null) || (!(al_truthy(xalnTagP(rx, sym("int"))))))) {
      return null;
    } else if (al_truthy(xalFix61ExprP(xExpr, vt))) {
      return cons(sym("i64vec"), ("(aVecPushChecked 33554432 " + vs + " " + tail(rx) + ")"));
    } else {
      return cons(
        sym("i64vec"),
        ("(aVecPushIntChecked 33554432 (-9223372036854775808) 9223372036854775807 " + vs + " " + tail(rx) + ")")
      );
    }
  } else if (al_eq(vk, sym("i32vec"))) {
    const rx = xalT21cSub(xExpr, vt, tsigs, tenv, sym("int"), inC);
    if (((rx === null) || (!(al_truthy(xalnTagP(rx, sym("int"))))))) {
      return null;
    } else {
      return cons(
        sym("i32vec"),
        ("(aVecPushIntChecked 134217724 (-2147483648) 2147483647 " + vs + " " + tail(rx) + ")")
      );
    }
  } else if (al_eq(vk, sym("u8vec"))) {
    const rx = xalT21cSub(xExpr, vt, tsigs, tenv, sym("int"), inC);
    if (((rx === null) || (!(al_truthy(xalnTagP(rx, sym("int"))))))) {
      return null;
    } else {
      return cons(sym("u8vec"), ("(aVecPushIntChecked 268435456 0 255 " + vs + " " + tail(rx) + ")"));
    }
  } else if (al_eq(vk, sym("f32vec"))) {
    const fx = (
      al_truthy(inC)
        ? xalContractAsFloat(xExpr, vt, tsigs, tenv)
        : xalTypedAsFloat(xExpr, vt, tsigs, tenv)
    );
    if ((fx === null)) {
      return null;
    } else {
      return cons(sym("f32vec"), ("(aVecPushChecked 134217724 " + vs + " (aF32Cast " + fx + "))"));
    }
  } else if (al_eq(vk, sym("bvec"))) {
    const rx = xalT21cSub(xExpr, vt, tsigs, tenv, null, inC);
    if ((rx === null)) {
      return null;
    } else {
      const bx = xalT18Box(head(rx), tail(rx));
      if ((bx === null)) {
        return null;
      } else {
        return cons(sym("bvec"), ("(aVecPushChecked 33554432 " + vs + " " + bx + ")"));
      }
    }
  } else {
    return null;
  }
}

/** Lower any of the six Pillar C vector builtins in typed expressions or contract terms. */
/** @param {string} hd @param {unknown} args @param {bigint} alen @param {unknown} vt @param {unknown} tsigs @param {unknown} tenv @param {boolean} inC @returns {unknown} */
function xalT21cTypedExpr(hd, args, alen, vt, tsigs, tenv, inC) {
  if ((al_eq(hd, sym("vec-append")) && (alen === 2n))) {
    const ra = xalT21cSub(nth(0n, args), vt, tsigs, tenv, null, inC);
    const rb = xalT21cSub(nth(1n, args), vt, tsigs, tenv, null, inC);
    if (((!(ra === null)) &&
      (!(rb === null)) &&
      al_eq(head(ra), head(rb)) &&
      al_truthy(xalT21cModelledVecKindP(head(ra))))) {
      return cons(
        head(ra),
        ("(aVecAppendChecked " + al_str(xalT21cKindCap(head(ra))) + " " + tail(ra) + " " + tail(rb) + ")")
      );
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("vec-push")) && (alen === 2n))) {
    const rv = xalT21cSub(nth(0n, args), vt, tsigs, tenv, null, inC);
    if ((rv === null)) {
      return null;
    } else {
      return xalT21cLowerPush(nth(0n, args), nth(1n, args), rv, vt, tsigs, tenv, inC);
    }
  } else if ((al_eq(hd, sym("vec-sub")) && (alen === 3n))) {
    const rv = xalT21cSub(nth(0n, args), vt, tsigs, tenv, null, inC);
    const rlo = xalT21cSub(nth(1n, args), vt, tsigs, tenv, sym("int"), inC);
    const rhi = xalT21cSub(nth(2n, args), vt, tsigs, tenv, sym("int"), inC);
    if (((!(rv === null)) &&
      al_truthy(xalT21cModelledVecKindP(head(rv))) &&
      (!(rlo === null)) &&
      al_truthy(xalnTagP(rlo, sym("int"))) &&
      (!(rhi === null)) &&
      al_truthy(xalnTagP(rhi, sym("int"))))) {
      return cons(head(rv), ("(aVecSubChecked " + tail(rv) + " " + tail(rlo) + " " + tail(rhi) + ")"));
    } else {
      return null;
    }
  } else if (((al_eq(hd, sym("vec-take")) || al_eq(hd, sym("vec-drop"))) && (alen === 2n))) {
    const rv = xalT21cSub(nth(0n, args), vt, tsigs, tenv, null, inC);
    const rk = xalT21cSub(nth(1n, args), vt, tsigs, tenv, sym("int"), inC);
    if (((!(rv === null)) &&
      al_truthy(xalT21cModelledVecKindP(head(rv))) &&
      (!(rk === null)) &&
      al_truthy(xalnTagP(rk, sym("int"))))) {
      return cons(
        head(rv),
        ("(" + (al_eq(hd, sym("vec-take")) ? "aVecTakeChecked" : "aVecDropChecked") + " " + tail(rv) + " " + tail(rk) + ")")
      );
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("vec-tail")) && (alen === 1n))) {
    const rv = xalT21cSub(nth(0n, args), vt, tsigs, tenv, null, inC);
    if (((!(rv === null)) && al_truthy(xalT21cModelledVecKindP(head(rv))))) {
      return cons(head(rv), ("(aVecTailChecked " + tail(rv) + ")"));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Infer the vector kind of a simple expression during the standalone safety audit. */
// local
/** @param {unknown} e @param {unknown} vt @returns {unknown} */
function xalT21cAuditVecKind(e, vt) {
  if (symbolp(e)) {
    return (vt.get(e) ?? null);
  } else if ((pairp(e) && al_truthy(xalProperListP(e)) && symbolp(head(e)))) {
    const h = head(e);
    if ((al_eq(h, sym("i64-vec-make")) ||
      al_eq(h, sym("i64-vec-from-list")) ||
      al_eq(h, sym("i64-vec-set")))) {
      return sym("i64vec");
    } else if ((al_eq(h, sym("i32-vec-make")) ||
      al_eq(h, sym("i32-vec-from-list")) ||
      al_eq(h, sym("i32-vec-set")) ||
      al_eq(h, sym("i32-vec-add")))) {
      return sym("i32vec");
    } else if ((al_eq(h, sym("u8-vec-make")) ||
      al_eq(h, sym("u8-vec-from-list")) ||
      al_eq(h, sym("u8-vec-set")) ||
      al_eq(h, sym("u8-vec-set-u16")) ||
      al_eq(h, sym("u8-vec-set-u32")) ||
      al_eq(h, sym("u8-vec-set-u56")) ||
      al_eq(h, sym("u8-vec-copy")) ||
      al_eq(h, sym("u8-vec-fill")))) {
      return sym("u8vec");
    } else if ((al_eq(h, sym("f32-vec-make")) ||
      al_eq(h, sym("f32-vec-from-list")) ||
      al_eq(h, sym("f32-vec-set")) ||
      al_eq(h, sym("f32-vec-add")) ||
      al_eq(h, sym("f32-vec-scale")))) {
      return sym("f32vec");
    } else if ((al_eq(h, sym("f64-vec-make")) ||
      al_eq(h, sym("f64-vec-from-list")) ||
      al_eq(h, sym("f64-vec-set")))) {
      return sym("f64vec");
    } else if ((al_truthy(xalT21cVecxOpP(h)) && pairp(tail(e)))) {
      return xalT21cAuditVecKind(head(tail(e)), vt);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Standalone safety audit for Pillar C vector builtins: fail closed C10 on f64-vec and obvious mismatches. */
/** @param {string} hd @param {unknown} args @param {unknown} vt @param {string} fnName @returns {[boolean, unknown]} */
function xalT21cAuditVecxExpr(hd, args, vt, fnName) {
  const k0 = (pairp(args) ? xalT21cAuditVecKind(nth(0n, args), vt) : null);
  const k1 = ((pairp(args) && pairp(tail(args))) ? xalT21cAuditVecKind(nth(1n, args), vt) : null);
  if ((al_eq(k0, sym("f64vec")) || (al_eq(hd, sym("vec-append")) && al_eq(k1, sym("f64vec"))))) {
    return xalT21cC10(fnName, "f64-vec is an unmodelled float lane");
  } else if ((al_eq(hd, sym("vec-append")) && (!(k0 === null)) && (!(k1 === null)) && (!(al_eq(k0, k1))))) {
    return cons(
      null,
      ("Lean verify error: vec-append family mismatch in " + fnName + ": " + al_str(k0) + " vs " + al_str(k1))
    );
  } else if ((al_eq(hd, sym("vec-push")) &&
    pairp(tail(args)) &&
    (al_eq(k0, sym("i64vec")) ||
      al_eq(k0, sym("i32vec")) ||
      al_eq(k0, sym("u8vec")) ||
      al_eq(k0, sym("f32vec"))) &&
    (stringp(nth(1n, args)) || (nth(1n, args) === null) || al_eq(nth(1n, args), true)))) {
    return cons(
      null,
      ("Lean verify error: vec-push element type mismatch in " + fnName + " for " + al_str(k0))
    );
  } else {
    return cons(true, null);
  }
}

/** Propagate exact constant length for literal-length return checks (xal-expr-exact-vec-len). */
/** @param {string} hd @param {unknown} args @param {unknown} vt @param {unknown} tsigs @returns {unknown} */
function xalT21cExactVecLen(hd, args, vt, tsigs) {
  const alen = xalProperListLen(args);
  if ((al_eq(hd, sym("vec-append")) && (alen === 2n))) {
    const la = xalExprExactVecLen(nth(0n, args), vt, tsigs);
    const lb = xalExprExactVecLen(nth(1n, args), vt, tsigs);
    if (((!(la === null)) && (!(lb === null)))) {
      return (la + lb);
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("vec-push")) && (alen === 2n))) {
    const lv = xalExprExactVecLen(nth(0n, args), vt, tsigs);
    if ((!(lv === null))) {
      return (lv + 1n);
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("vec-sub")) && (alen === 3n))) {
    const lv = xalExprExactVecLen(nth(0n, args), vt, tsigs);
    const lo = xalExprIbound(nth(1n, args), vt);
    const hi = xalExprIbound(nth(2n, args), vt);
    if (((!(lv === null)) &&
      (!(head(lo) === null)) &&
      al_equal(head(lo), tail(lo)) &&
      (!(head(hi) === null)) &&
      al_equal(head(hi), tail(hi)) &&
      (head(lo) >= 0n) &&
      (head(lo) <= head(hi)) &&
      (head(hi) <= lv))) {
      return (head(hi) - head(lo));
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("vec-take")) && (alen === 2n))) {
    const lv = xalExprExactVecLen(nth(0n, args), vt, tsigs);
    const kb = xalExprIbound(nth(1n, args), vt);
    if (((!(lv === null)) &&
      (!(head(kb) === null)) &&
      al_equal(head(kb), tail(kb)) &&
      (head(kb) >= 0n) &&
      (head(kb) <= lv))) {
      return head(kb);
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("vec-drop")) && (alen === 2n))) {
    const lv = xalExprExactVecLen(nth(0n, args), vt, tsigs);
    const kb = xalExprIbound(nth(1n, args), vt);
    if (((!(lv === null)) &&
      (!(head(kb) === null)) &&
      al_equal(head(kb), tail(kb)) &&
      (head(kb) >= 0n) &&
      (head(kb) <= lv))) {
      return (lv - head(kb));
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("vec-tail")) && (alen === 1n))) {
    const lv = xalExprExactVecLen(nth(0n, args), vt, tsigs);
    if (((!(lv === null)) && (lv >= 1n))) {
      return (lv - 1n);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Compute (min-len . exact-len) for Pillar C vector builtins in xal-vec-known-len-range. */
/** @param {string} hd @param {unknown} args @param {unknown} vt @returns {[unknown, unknown]} */
function xalT21cVecKnownLenRange(hd, args, vt) {
  const alen = xalProperListLen(args);
  if ((al_eq(hd, sym("vec-append")) && (alen === 2n))) {
    const ra = xalVecKnownLenRange(nth(0n, args), vt);
    const rb = xalVecKnownLenRange(nth(1n, args), vt);
    return cons(
      (head(ra) + head(rb)),
      (((!(tail(ra) === null)) && (!(tail(rb) === null))) ? (tail(ra) + tail(rb)) : null)
    );
  } else if ((al_eq(hd, sym("vec-push")) && (alen === 2n))) {
    const rv = xalVecKnownLenRange(nth(0n, args), vt);
    return cons((head(rv) + 1n), ((!(tail(rv) === null)) ? (tail(rv) + 1n) : null));
  } else if ((al_eq(hd, sym("vec-tail")) && (alen === 1n))) {
    const rv = xalVecKnownLenRange(nth(0n, args), vt);
    return cons(
      ((head(rv) >= 1n) ? (head(rv) - 1n) : 0n),
      (((!(tail(rv) === null)) && (tail(rv) >= 1n)) ? (tail(rv) - 1n) : null)
    );
  } else {
    return cons(0n, null);
  }
}

