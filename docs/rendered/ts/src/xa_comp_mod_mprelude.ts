// [Alien pure view (ts) | 220 fns, 0 structs | 39 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Record `<mod>/<sym>` entries from a module `(export ...)` clause into the unit's exported-symbol AVL set. */
export function xaXaoAddModExps(mname: unknown, syms: unknown, acc: unknown): unknown {
  if ((pairp(syms) === null)) {
    return acc;
  } else {
    const s = head(syms);
    if (symbolp(s)) {
      return xaXaoAddModExps(mname, tail(syms), xaAvlPut((mname + ("/" + stringDowncase(al_str(s)))), true, acc));
    } else {
      return xaXaoAddModExps(mname, tail(syms), acc);
    }
  }
}

/** Scan a `(module <name> ...)` body for `(export ...)` clauses to determine which macros are exported. */
export function xaXaoScanModExps(mname: unknown, body: unknown, acc: unknown): unknown {
  if ((pairp(body) === null)) {
    return acc;
  } else {
    const f = head(body);
    if ((pairp(f) && symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "export"))) {
      return xaXaoScanModExps(mname, tail(body), xaXaoAddModExps(mname, tail(f), acc));
    } else {
      return xaXaoScanModExps(mname, tail(body), acc);
    }
  }
}

/** Collect all exported `<mod>/<sym>` names across every `(module ...)` block in a compilation unit. */
export function xaXaoUnitModExports(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "module") &&
      pairp(tail(f)) &&
      symbolp(nth(1n, f)))) {
      return xaXaoUnitModExports(tail(forms), xaXaoScanModExps(stringDowncase(al_str(nth(1n, f))), tail(tail(f)), acc));
    } else {
      return xaXaoUnitModExports(tail(forms), acc);
    }
  }
}

/** Build the per-unit mangling map (`name -> __xam_p<uid>_<name>`) for pure private helpers (`def-`/`defun-local`). */
export function xaXaoCollectPrivRmap(forms: unknown, uid: unknown, rmap: unknown): unknown {
  if ((pairp(forms) === null)) {
    return rmap;
  } else {
    const f = head(forms);
    const fn = (
      (pairp(f) && al_truthy(xaProperListP(f)) && symbolp(head(f)) && (xaListLen(f) >= 4n))
        ? xaDefHdrName(nth(1n, f))
        : null
    );
    if ((!(fn === null))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "def-") || al_equal(hn, "defun-local"))) {
        const sig = xaSplitDefunSig(tail(tail(tail(f))));
        const nm = stringDowncase(al_str(fn));
        if (al_truthy(nth(2n, sig))) {
          return xaXaoCollectPrivRmap(tail(forms), uid, rmap);
        } else {
          const mangled = stringToSymbol(("__xam_p" + (al_str(uid) + ("_" + nm))));
          return xaXaoCollectPrivRmap(tail(forms), uid, xaAvlPut(nm, mangled, rmap));
        }
      } else {
        return xaXaoCollectPrivRmap(tail(forms), uid, rmap);
      }
    } else {
      return xaXaoCollectPrivRmap(tail(forms), uid, rmap);
    }
  }
}

/** CPS helper alpha-renaming elements of a proper or dotted list during cross-unit XAO macro prelude mangling. */
export function xaXaoArwList(xs: unknown, rmap: unknown, lex: unknown, kstk: unknown): unknown {
  if ((xs === null)) {
    return xaXaoArwCo(null, kstk);
  } else if (pairp(xs)) {
    return xaXaoArwEv(head(xs), rmap, lex, cons([0n, null, tail(xs), rmap, lex], kstk));
  } else {
    return xaXaoArwEv(xs, rmap, lex, kstk);
  }
}

/** Element-by-element XAO alpha-renamer for `__xa_vec_lit` inside quasiquote templates. */
export function xaXaoArwQqVec(xs: unknown, depth: unknown, rmap: unknown, lex: unknown, kstk: unknown): unknown {
  if ((pairp(xs) === null)) {
    return xaXaoArwCo(xs, kstk);
  } else {
    return xaXaoArwQq(head(xs), depth, rmap, lex, cons([14n, tail(xs), depth, rmap, lex], kstk));
  }
}

/** CPS helper alpha-renaming only unquoted expressions inside `quasiquote` templates for XAO macro preludes. */
export function xaXaoArwQq(form: unknown, depth: unknown, rmap: unknown, lex: unknown, kstk: unknown): unknown {
  if ((pairp(form) === null)) {
    return xaXaoArwCo(form, kstk);
  } else {
    const hd = head(form);
    const tl = tail(form);
    if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "__xa_vec_lit"))) {
      return xaXaoArwQqVec(tl, depth, rmap, lex, cons([4n, hd], kstk));
    } else if ((symbolp(hd) &&
      (al_equal(stringDowncase(al_str(hd)), "unquote") ||
        al_equal(stringDowncase(al_str(hd)), "unquote-splicing")) &&
      pairp(tl) &&
      (tail(tl) === null))) {
      if (al_equal(depth, 0n)) {
        return xaXaoArwEv(head(tl), rmap, lex, cons([5n, hd], kstk));
      } else {
        return xaXaoArwQq(head(tl), (depth - 1n), rmap, lex, cons([5n, hd], kstk));
      }
    } else if ((symbolp(hd) &&
      al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
      pairp(tl) &&
      (tail(tl) === null))) {
      return xaXaoArwQq(head(tl), (depth + 1n), rmap, lex, cons([5n, hd], kstk));
    } else {
      return xaXaoArwQq(hd, depth, rmap, lex, cons([3n, tl, depth, rmap, lex], kstk));
    }
  }
}

/** CPS helper alpha-renaming `let`/`let*`/`par-let` binding RHSs and bodies while respecting lexical shadowing. */
export function xaXaoArwLetStep(hd: unknown, nd: unknown, td: unknown, body: unknown, blex: unknown, isSt: unknown, olex: unknown, rmap: unknown, kstk: unknown): unknown {
  if ((td === null)) {
    return xaXaoArwList(body, rmap, blex, cons([1n, [hd, reverse(nd)]], kstk));
  } else {
    const b0 = head(td);
    const nlex = (al_truthy(isSt) ? blex : olex);
    if ((pairp(b0) && pairp(tail(b0)) && (tail(tail(b0)) === null))) {
      return xaXaoArwEv(nth(1n, b0), rmap, nlex, cons(
        [2n, hd, nd, tail(td), body, head(b0), xaUmacBindOneAvl(head(b0), blex), isSt, olex, rmap],
        kstk
      ));
    } else if ((pairp(b0) && (tail(b0) === null))) {
      return xaXaoArwLetStep(hd, cons(b0, nd), tail(td), body, xaUmacBindOneAvl(head(b0), blex), isSt, olex, rmap, kstk);
    } else if (symbolp(b0)) {
      return xaXaoArwLetStep(hd, cons(b0, nd), tail(td), body, xaUmacBindOneAvl(b0, blex), isSt, olex, rmap, kstk);
    } else {
      return xaXaoArwList(body, rmap, blex, cons([1n, [hd, xaAppendFast(reverse(nd), td)]], kstk));
    }
  }
}

/** CPS helper alpha-renaming `case` clause bodies while leaving datum heads untouched. */
export function xaXaoArwCase(cls: unknown, rmap: unknown, lex: unknown, kstk: unknown): unknown {
  if ((pairp(cls) === null)) {
    return xaXaoArwCo(cls, kstk);
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      return xaXaoArwList(tail(cl), rmap, lex, cons([6n, null, tail(cls), head(cl), rmap, lex], kstk));
    } else {
      return xaXaoArwCo(cls, kstk);
    }
  }
}

/** CPS helper alpha-renaming `match`/`recv-match` clauses while shadowing pattern-bound variables. */
export function xaXaoArwMatchCl(cl: unknown, done: unknown, rest: unknown, isrecv: unknown, rmap: unknown, lex: unknown, kstk: unknown): unknown {
  if (((pairp(cl) === null) || (pairp(tail(cl)) === null))) {
    return xaXaoArwCo(cl, cons([8n, done, rest, isrecv, rmap, lex], kstk));
  } else {
    const pat = head(cl);
    const crem = tail(cl);
    if ((al_truthy(isrecv) &&
      pairp(pat) &&
      symbolp(head(pat)) &&
      al_equal(stringDowncase(al_str(head(pat))), ":after") &&
      pairp(tail(pat)))) {
      return xaXaoArwEv(nth(1n, pat), rmap, lex, cons([9n, done, rest, head(pat), crem, isrecv, rmap, lex], kstk));
    } else {
      const nlex = xaUmacClausePatLexAvl(pat, lex);
      return xaXaoArwList(crem, rmap, nlex, cons([7n, done, rest, pat, isrecv, rmap, lex], kstk));
    }
  }
}

/** CPS-style AST alpha-renamer substituting unit-mangled `__xam_p<uid>_<name>` helper names across macro/helper bodies. */
export function xaXaoArwEv(expr: unknown, rmap: unknown, lex: unknown, kstk: unknown): unknown {
  if (symbolp(expr)) {
    const sn = stringDowncase(al_str(expr));
    if ((xaAvlGet(sn, lex) === null)) {
      const hit = xaAvlGet(sn, rmap);
      return xaXaoArwCo(((hit === null) ? expr : tail(hit)), kstk);
    } else {
      return xaXaoArwCo(expr, kstk);
    }
  } else if ((pairp(expr) === null)) {
    return xaXaoArwCo(expr, kstk);
  } else if ((symbolp(head(expr)) === null)) {
    return xaXaoArwList(expr, rmap, lex, kstk);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    const hn = stringDowncase(al_str(head(expr)));
    if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return xaXaoArwCo(expr, kstk);
    } else if ((al_equal(hn, "quasiquote") && pairp(args) && (tail(args) === null))) {
      return xaXaoArwQq(head(args), 0n, rmap, lex, cons([5n, hd], kstk));
    } else if (((al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*")) && pairp(args))) {
      if (pairp(head(args))) {
        return xaXaoArwLetStep(hd, null, head(args), tail(args), lex, al_equal(hn, "let*"), lex, rmap, kstk);
      } else {
        return xaXaoArwList(tail(args), rmap, lex, cons([1n, [hd, head(args)]], kstk));
      }
    } else if (((al_equal(hn, "bind") || al_equal(hn, "mv-let")) && pairp(args) && pairp(tail(args)))) {
      const nlex = xaUmacBindPsAvl(head(args), lex);
      return xaXaoArwEv(nth(1n, args), rmap, lex, cons([10n, hd, head(args), tail(tail(args)), rmap, nlex], kstk));
    } else if ((al_equal(hn, "lambda") && pairp(args))) {
      const nlex = xaUmacBindPsAvl(head(args), lex);
      return xaXaoArwList(tail(args), rmap, nlex, cons([1n, [hd, head(args)]], kstk));
    } else if ((al_equal(hn, "case") && pairp(args))) {
      return xaXaoArwEv(head(args), rmap, lex, cons([11n, hd, tail(args), rmap, lex], kstk));
    } else if ((al_equal(hn, "match") && pairp(args))) {
      return xaXaoArwEv(head(args), rmap, lex, cons([12n, hd, tail(args), rmap, lex], kstk));
    } else if (al_equal(hn, "recv-match")) {
      if (pairp(args)) {
        return xaXaoArwMatchCl(head(args), null, tail(args), true, rmap, lex, cons([1n, [hd]], kstk));
      } else {
        return xaXaoArwCo(expr, kstk);
      }
    } else {
      const hit = ((xaAvlGet(hn, lex) === null) ? xaAvlGet(hn, rmap) : null);
      const nhd = ((hit === null) ? hd : tail(hit));
      return xaXaoArwList(args, rmap, lex, cons([1n, [nhd]], kstk));
    }
  }
}

/** Continuation dispatcher for the CPS XAO macro-prelude alpha-renamer. */
export function xaXaoArwCo(val: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const k = head(fr);
    if (al_equal(k, 0n)) {
      const nd = cons(val, nth(1n, fr));
      const td = nth(2n, fr);
      if ((td === null)) {
        return xaXaoArwCo(reverse(nd), rem);
      } else if (pairp(td)) {
        return xaXaoArwEv(head(td), nth(3n, fr), nth(4n, fr), cons([0n, nd, tail(td), nth(3n, fr), nth(4n, fr)], rem));
      } else {
        return xaXaoArwEv(td, nth(3n, fr), nth(4n, fr), cons([13n, reverse(nd)], rem));
      }
    } else if (al_equal(k, 1n)) {
      return xaXaoArwCo(xaAppendFast(nth(1n, fr), val), rem);
    } else if (al_equal(k, 2n)) {
      return xaXaoArwLetStep(nth(1n, fr), cons([nth(5n, fr), val], nth(2n, fr)), nth(3n, fr), nth(4n, fr), nth(6n, fr), nth(7n, fr), nth(8n, fr), nth(9n, fr), rem);
    } else if (al_equal(k, 3n)) {
      return xaXaoArwQq(nth(1n, fr), nth(2n, fr), nth(3n, fr), nth(4n, fr), cons([4n, val], rem));
    } else if (al_equal(k, 4n)) {
      return xaXaoArwCo(cons(nth(1n, fr), val), rem);
    } else if (al_equal(k, 5n)) {
      return xaXaoArwCo([nth(1n, fr), val], rem);
    } else if (al_equal(k, 6n)) {
      const nd = cons(cons(nth(3n, fr), val), nth(1n, fr));
      const td = nth(2n, fr);
      if ((pairp(td) === null)) {
        return xaXaoArwCo(reverse(nd), rem);
      } else {
        const cl = head(td);
        if (pairp(cl)) {
          return xaXaoArwList(tail(cl), nth(4n, fr), nth(5n, fr), cons([6n, nd, tail(td), head(cl), nth(4n, fr), nth(5n, fr)], rem));
        } else {
          return xaXaoArwCo(xaAppendFast(reverse(nd), td), rem);
        }
      }
    } else if (al_equal(k, 7n)) {
      const nd = cons(cons(nth(3n, fr), val), nth(1n, fr));
      const td = nth(2n, fr);
      if ((pairp(td) === null)) {
        return xaXaoArwCo(reverse(nd), rem);
      } else {
        return xaXaoArwMatchCl(head(td), nd, tail(td), nth(4n, fr), nth(5n, fr), nth(6n, fr), rem);
      }
    } else if (al_equal(k, 8n)) {
      const nd = cons(val, nth(1n, fr));
      const td = nth(2n, fr);
      if ((pairp(td) === null)) {
        return xaXaoArwCo(reverse(nd), rem);
      } else {
        return xaXaoArwMatchCl(head(td), nd, tail(td), nth(3n, fr), nth(4n, fr), nth(5n, fr), rem);
      }
    } else if (al_equal(k, 9n)) {
      return xaXaoArwList(nth(4n, fr), nth(6n, fr), nth(7n, fr), cons([7n, nth(1n, fr), nth(2n, fr), [nth(3n, fr), val], nth(5n, fr), nth(6n, fr), nth(7n, fr)], rem));
    } else if (al_equal(k, 10n)) {
      return xaXaoArwList(nth(3n, fr), nth(4n, fr), nth(5n, fr), cons([1n, [nth(1n, fr), nth(2n, fr), val]], rem));
    } else if (al_equal(k, 11n)) {
      return xaXaoArwCase(nth(2n, fr), nth(3n, fr), nth(4n, fr), cons([1n, [nth(1n, fr), val]], rem));
    } else if (al_equal(k, 12n)) {
      const cls = nth(2n, fr);
      if (pairp(cls)) {
        return xaXaoArwMatchCl(head(cls), null, tail(cls), null, nth(3n, fr), nth(4n, fr), cons([1n, [nth(1n, fr), val]], rem));
      } else {
        return xaXaoArwCo([nth(1n, fr), val], rem);
      }
    } else if (al_equal(k, 14n)) {
      return xaXaoArwQqVec(nth(1n, fr), nth(2n, fr), nth(3n, fr), nth(4n, fr), cons([4n, val], rem));
    } else {
      return xaXaoArwCo(xaXaoAppendDotted(nth(1n, fr), val), rem);
    }
  }
}

/** Prepend a proper list prefix onto an arbitrary (possibly dotted) tail. */
export function xaXaoAppendDotted(xs: unknown, tl: unknown): unknown {
  return xaXaoRevDotted(reverse(xs), tl);
}

/** Tail-recursive helper reversing a prefix onto a possibly improper tail. */
export function xaXaoRevDotted(rxs: unknown, acc: unknown): unknown {
  if ((rxs === null)) {
    return acc;
  } else {
    return xaXaoRevDotted(tail(rxs), cons(head(rxs), acc));
  }
}

/** Alpha-rename a sequence of expressions under a unit's mangling map and lexical scope. */
export function xaXaoArwExprs(exprs: unknown, rmap: unknown, lex: unknown, acc: unknown): unknown {
  if ((exprs === null)) {
    return reverse(acc);
  } else {
    return xaXaoArwExprs(tail(exprs), rmap, lex, cons(xaXaoArwEv(head(exprs), rmap, lex, null), acc));
  }
}

/** Alpha-rename refinement-predicate expressions inside a parameter list while preserving dotted tails. */
export function xaXaoArwParamsLoop(ps: unknown, rmap: unknown, lex: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    if ((ps === null)) {
      return reverse(acc);
    } else {
      return xaXaoAppendDotted(reverse(acc), ps);
    }
  } else {
    const p = head(ps);
    if ((pairp(p) && pairp(tail(p)) && pairp(tail(tail(p))))) {
      const np = [head(p), nth(1n, p), xaXaoArwEv(nth(2n, p), rmap, lex, null)];
      return xaXaoArwParamsLoop(tail(ps), rmap, lex, cons(np, acc));
    } else {
      return xaXaoArwParamsLoop(tail(ps), rmap, lex, cons(p, acc));
    }
  }
}

/** Alpha-rename a return-type refinement predicate (with `result` shadowed). */
export function xaXaoArwRet(rt: unknown, rmap: unknown, lex: unknown): unknown {
  if (al_truthy(xaUmacRetRefP(rt))) {
    return [head(rt), xaXaoArwEv(nth(1n, rt), rmap, xaAvlPut("result", true, lex), null)];
  } else {
    return rt;
  }
}

/** Rewrite a unit helper function definition to its mangled `__xam_p<uid>_<name>` symbol and alpha-rename its body. */
export function xaXaoArwDefForm(f: unknown, rmap: unknown): unknown {
  if ((rmap === null)) {
    return f;
  } else {
    const hdr = nth(1n, f);
    const fn = xaDefHdrName(hdr);
    const nm = stringDowncase(al_str(fn));
    const hit = xaAvlGet(nm, rmap);
    const outHd = ((hit === null) ? head(f) : sym("def"));
    const outHdr = ((hit === null) ? hdr : (pairp(hdr) ? cons(tail(hit), tail(hdr)) : tail(hit)));
    const ps = nth(2n, f);
    const lex = xaUmacBindPsAvl(ps, null);
    const nps = xaXaoArwParamsLoop(ps, rmap, lex, null);
    const sig = xaSplitDefunSig(tail(tail(tail(f))));
    const nret = (al_truthy(head(sig)) ? xaXaoArwRet(nth(1n, sig), rmap, lex) : null);
    const nbody = xaXaoArwExprs(nth(4n, sig), rmap, lex, null);
    const withcap = (al_truthy(nth(2n, sig)) ? cons(nth(3n, sig), nbody) : nbody);
    const nrest = (al_truthy(head(sig)) ? cons(sym("->"), cons(nret, withcap)) : withcap);
    return cons(outHd, cons(outHdr, cons(nps, nrest)));
  }
}

/** Alpha-rename a `defmacro` body so references to unit helpers target their mangled prelude copies. */
export function xaXaoArwMacForm(mf: unknown, rmap: unknown): unknown {
  if ((rmap === null)) {
    return mf;
  } else {
    const ps = nth(2n, mf);
    const lex = xaUmacBindPsAvl(ps, null);
    const nbody = xaXaoArwExprs(tail(tail(tail(mf))), rmap, lex, null);
    return cons(sym("defmacro"), cons(nth(1n, mf), cons(ps, nbody)));
  }
}

/** Check whether a `defmacro` is globally visible (top-level or explicitly exported from its `module`). */
export function xaXaoMacExportedP(mf: unknown, modExps: unknown): unknown {
  const mnm = stringDowncase(al_str(nth(1n, mf)));
  const sl = stringFind(mnm, "/", 0n);
  if ((sl < 0n)) {
    return true;
  } else {
    return al_bool((!(xaAvlGet(mnm, modExps) === null)));
  }
}

/** Build the mangling map (`name -> __xam_p<uid>_<name>`) for pure public functions across XAO units. */
export function xaXaoCollectPubRmap(forms: unknown, uid: unknown, rmap: unknown): unknown {
  if ((pairp(forms) === null)) {
    return rmap;
  } else {
    const f = head(forms);
    const fn = (
      (pairp(f) && al_truthy(xaProperListP(f)) && symbolp(head(f)) && (xaListLen(f) >= 4n))
        ? xaDefHdrName(nth(1n, f))
        : null
    );
    if ((!(fn === null))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "def") || al_equal(hn, "defun"))) {
        const sig = xaSplitDefunSig(tail(tail(tail(f))));
        const nm = stringDowncase(al_str(fn));
        if (al_truthy(nth(2n, sig))) {
          return xaXaoCollectPubRmap(tail(forms), uid, rmap);
        } else {
          const mangled = stringToSymbol(("__xam_p" + (al_str(uid) + ("_" + nm))));
          return xaXaoCollectPubRmap(tail(forms), uid, xaAvlPut(nm, mangled, rmap));
        }
      } else {
        return xaXaoCollectPubRmap(tail(forms), uid, rmap);
      }
    } else {
      return xaXaoCollectPubRmap(tail(forms), uid, rmap);
    }
  }
}

/** Copy entries for `ks` from one AVL map into another. */
export function xaXaoMergeAvlKeys(ks: unknown, src: unknown, dst: unknown): unknown {
  if ((ks === null)) {
    return dst;
  } else {
    const k = head(ks);
    const hit = xaAvlGet(k, src);
    return xaXaoMergeAvlKeys(tail(ks), src, ((hit === null) ? dst : xaAvlPut(k, tail(hit), dst)));
  }
}

/** Overlay a unit's private mangling map on top of the shared public mangling map. */
export function xaXaoMergeAvl(over: unknown, base: unknown): unknown {
  if ((over === null)) {
    return base;
  } else {
    return xaXaoMergeAvlKeys(xaAvlKeysStk([over], null), over, base);
  }
}

/** Partition a unit's forms into module-private macros, exported macros, and non-macro forms. */
export function xaXaoSplitUnitMacs(forms: unknown, modExps: unknown, privMacs: unknown, expMacs: unknown, otherForms: unknown): unknown {
  if ((forms === null)) {
    return [reverse(privMacs), reverse(expMacs), reverse(otherForms)];
  } else {
    const f = head(forms);
    if ((al_truthy(xaUmacFormIsDefmacroP(f)) &&
      al_truthy(xaProperListP(f)) &&
      (xaListLen(f) >= 4n) &&
      symbolp(nth(1n, f)))) {
      if (al_truthy(xaXaoMacExportedP(f, modExps))) {
        return xaXaoSplitUnitMacs(tail(forms), modExps, privMacs, cons(f, expMacs), otherForms);
      } else {
        return xaXaoSplitUnitMacs(tail(forms), modExps, cons(f, privMacs), expMacs, otherForms);
      }
    } else {
      return xaXaoSplitUnitMacs(tail(forms), modExps, privMacs, expMacs, cons(f, otherForms));
    }
  }
}

/** Filter a form list down to `defmacro` forms whose names appear in `mset`. */
export function xaXaoPickMsetMacs(forms: unknown, mset: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((al_truthy(xaUmacFormIsDefmacroP(f)) &&
      pairp(tail(f)) &&
      symbolp(nth(1n, f)) &&
      (!(xaAvlGet(stringDowncase(al_str(nth(1n, f))), mset) === null)))) {
      return xaXaoPickMsetMacs(tail(forms), mset, cons(f, acc));
    } else {
      return xaXaoPickMsetMacs(tail(forms), mset, acc);
    }
  }
}

/** Iteratively expand a fixed subset (`base-mset`) of macros in sandbox waves until none of them remain active. */
/** @caps !jit */
export function xaXaoRunBaseWaves(forms: unknown, baseMset: unknown, startId: unknown, passNum: unknown, allowPre: unknown, left: unknown): unknown {
  const actMacs = xaXaoPickMsetMacs(forms, baseMset, null);
  if ((actMacs === null)) {
    return cons(true, forms);
  } else if ((passNum >= 16n)) {
    return cons(null, "Macro expansion meta-pass limit exceeded (max 16)");
  } else {
    const col = xaUmacCollectMacros(actMacs, null, null);
    const allMset = head(col);
    const macs = tail(col);
    const hm = xaUmacIndexHelpersIn(forms, null, null, allowPre);
    const sp = xaUmacSplitReady(macs, allMset, head(hm), tail(hm), null, null, cons(null, null), null);
    const ready = nth(0n, sp);
    const helpers = nth(2n, sp);
    if ((ready === null)) {
      return cons(
        null,
        "Macro dependency cycle: no defmacro can compile without expanding another active defmacro"
      );
    } else {
      const _xchk1 = xaUmacChkNoXamIn(ready, allowPre);
      const _xchk2 = xaUmacChkNoXamIn(helpers, allowPre);
      const pmInfo = xaModFindPrivmeta(forms, null, null, null, null);
      const privmap = nth(1n, pmInfo);
      const hasauth = nth(2n, pmInfo);
      const authcounts = (al_truthy(hasauth) ? nth(3n, pmInfo) : null);
      const preMset = (al_truthy(allowPre) ? xaXaoBeforeSepMacs(forms, null) : null);
      const crMacs = xaUmacCompileReady(
        ready,
        0n,
        null,
        null,
        null,
        null,
        privmap,
        hasauth,
        authcounts,
        preMset,
        null,
        xaUmacMresTable(forms, ready, preMset)
      );
      const macFns = head(crMacs);
      const forms2 = (al_truthy(hasauth) ? xaModUpdatePrivmeta(forms, tail(crMacs), null) : forms);
      const walker = xaStdParseLisp(xaUmacWalkerSrc());
      const bundle = xaAppendFast(helpers, xaAppendFast(macFns, walker));
      const rset = xaUmacReadySet(ready, null);
      const part = xaUmacPartition(forms2, rset, 0n, null, null);
      const smgs = xaUmacMgUniqLoop([forms], null, null);
      const bres = xaUmacExecBatches(bundle, tail(part), startId, 0n, null, true, 512n, left, rset, smgs);
      if ((head(bres) === null)) {
        return bres;
      } else {
        const bo = tail(bres);
        const nforms = xaUmacSpliceSkel(head(part), nth(0n, bo), null);
        const nid = nth(1n, bo);
        return xaXaoRunBaseWaves(nforms, baseMset, nid, (passNum + 1n), allowPre, nth(3n, bo));
      }
    }
  }
}

/** Expand module-private macros inside their defining XAO unit with optional sibling pure helpers (`sib-forms`) bound. */
/** @caps !jit */
export function xaXaoExpandPrivModMacsWith(um: unknown, modExps: unknown, sibForms: unknown): unknown {
  const sp = xaXaoSplitUnitMacs(um, modExps, null, null, null);
  const pmacs = nth(0n, sp);
  const emacs = nth(1n, sp);
  const others = nth(2n, sp);
  if ((pmacs === null)) {
    return um;
  } else {
    const pmset = head(xaUmacCollectMacros(pmacs, null, null));
    if ((al_or(xaUmacMentionsAny(emacs, pmset), () => xaUmacMentionsAny(others, pmset)) === null)) {
      return um;
    } else {
      const startId = (xaUmacMaxMgLoop([sibForms, um], 0n) + 1n);
      const pre = ((sibForms === null) ? pmacs : xaAppendFast(sibForms, pmacs));
      const comb = xaAppendFast(pre, cons([sym("__xa_xao_unit_sep__")], xaAppendFast(others, emacs)));
      const res = xaXaoRunBaseWaves(comb, pmset, startId, 0n, al_bool((!(sibForms === null))), xaUmacTotalFuel());
      if ((head(res) === null)) {
        throw new Error(("Macro expansion error: " + tail(res)));
      } else {
        const newAfter = xaXaoAfterSep(tail(res));
        return xaAppendFast(pmacs, newAfter);
      }
    }
  }
}

/** Expand module-private macros inside their defining XAO unit before exporting the unit's macros to sibling units. */
/** @caps !jit */
export function xaXaoExpandPrivModMacs(um: unknown, modExps: unknown): unknown {
  return xaXaoExpandPrivModMacsWith(um, modExps, null);
}

/** Index one XAO unit's mangled `def`/`struct`/`data` helpers and raw alias metadata for cross-unit macro prelude construction. */
export function xaXaoIndexUnitHelpers(forms: unknown, uid: unknown, rmap: unknown, hmap: unknown, tmap: unknown, privRaw: unknown, pubRaw: unknown): unknown {
  if ((forms === null)) {
    return [hmap, tmap, cons(privRaw, pubRaw)];
  } else {
    const f = head(forms);
    if ((pairp(f) && al_truthy(xaProperListP(f)) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        (xaListLen(f) >= 4n) &&
        (!(xaDefHdrName(nth(1n, f)) === null)))) {
        const sig = xaSplitDefunSig(tail(tail(tail(f))));
        if (al_truthy(nth(2n, sig))) {
          return xaXaoIndexUnitHelpers(tail(forms), uid, rmap, hmap, tmap, privRaw, pubRaw);
        } else {
          const origNm = stringDowncase(al_str(xaDefHdrName(nth(1n, f))));
          const isPub = (al_equal(hn, "def") || al_equal(hn, "defun"));
          const isModPriv = (al_bool((isPub === null)) && al_bool((stringFind(origNm, "/", 0n) >= 0n)));
          const nf = xaXaoArwDefForm(f, rmap);
          const nfn = xaDefHdrName(nth(1n, nf));
          const nm = stringDowncase(al_str(nfn));
          const entry = [uid, origNm, nth(2n, f), nfn];
          const pr1 = (
            (al_truthy(isPub) || al_truthy(isModPriv))
              ? privRaw
              : xaAvlPut((al_str(uid) + (":" + origNm)), entry, privRaw)
          );
          const pu1 = (al_truthy(isPub) ? xaAvlPut(origNm, entry, pubRaw) : pubRaw);
          return xaXaoIndexUnitHelpers(tail(forms), uid, rmap, xaAvlPut(nm, cons(uid, nf), hmap), tmap, pr1, pu1);
        }
      } else if (((al_equal(hn, "struct") || al_equal(hn, "defstruct")) &&
        (symbolp(nth(1n, f)) || (pairp(nth(1n, f)) && symbolp(head(nth(1n, f))))))) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Struct error");
        const sn = nth(0n, hinfo);
        const tpset = xaStrListToAvl(nth(2n, hinfo), null);
        const fields = xaMacStructFieldsInWith(f, null, tpset);
        const tagf = cons(uid, f);
        const h1 = xaAvlPut(("make-" + sn), tagf, xaAvlPut((sn + "-p"), tagf, hmap));
        const h2 = xaUmacAddStructOps(sn, fields, tagf, h1);
        const t1 = xaAvlPut(sn, tagf, tmap);
        return xaXaoIndexUnitHelpers(tail(forms), uid, rmap, h2, t1, privRaw, pubRaw);
      } else if ((al_equal(hn, "data") &&
        (xaListLen(f) >= 3n) &&
        (symbolp(nth(1n, f)) || (pairp(nth(1n, f)) && symbolp(head(nth(1n, f))))))) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Data error");
        const tn = nth(0n, hinfo);
        const tagf = cons(uid, f);
        const h1 = xaAvlPut((tn + "-p"), tagf, hmap);
        const h2 = xaUmacAddDataOps(tail(tail(f)), tagf, h1);
        const t1 = xaAvlPut(tn, tagf, tmap);
        return xaXaoIndexUnitHelpers(tail(forms), uid, rmap, h2, t1, privRaw, pubRaw);
      } else if ((al_equal(hn, "type") &&
        al_equal(xaListLen(f), 3n) &&
        (symbolp(nth(1n, f)) || (pairp(nth(1n, f)) && symbolp(head(nth(1n, f))))))) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Type error");
        const tn = nth(0n, hinfo);
        const tagf = cons(uid, f);
        const t1 = xaAvlPut(tn, tagf, tmap);
        return xaXaoIndexUnitHelpers(tail(forms), uid, rmap, hmap, t1, privRaw, pubRaw);
      } else {
        return xaXaoIndexUnitHelpers(tail(forms), uid, rmap, hmap, tmap, privRaw, pubRaw);
      }
    } else {
      return xaXaoIndexUnitHelpers(tail(forms), uid, rmap, hmap, tmap, privRaw, pubRaw);
    }
  }
}

/** Validate and collect exported `defmacro` definitions from one XAO unit with their bodies alpha-renamed. */
export function xaXaoCollectUnitMacs(forms: unknown, uid: unknown, modExps: unknown, rmap: unknown, mset: unknown, macsAcc: unknown): unknown {
  if ((forms === null)) {
    return cons(mset, macsAcc);
  } else {
    const f = head(forms);
    if (al_truthy(xaUmacFormIsDefmacroP(f))) {
      if (((xaProperListP(f) === null) || (xaListLen(f) < 4n) || (symbolp(nth(1n, f)) === null))) {
        throw new Error("Malformed defmacro: expected (defmacro name (params...) body...)");
      } else {
        const mnm = stringDowncase(al_str(nth(1n, f)));
        const body = tail(tail(tail(f)));
        if (al_truthy(xaUmacReservedP(mnm))) {
          throw new Error(("Cannot define defmacro with reserved name: " + mnm));
        } else if ((!(xaAvlGet(mnm, mset) === null))) {
          throw new Error(("Duplicate defmacro: " + mnm));
        } else if ((pairp(tail(body)) && al_truthy(xaUmacCapSpecP(head(body))))) {
          throw new Error(("defmacro must be pure; capability annotations are not allowed on " + mnm));
        } else {
          const _pchk = xaUmacParseParamsLoop(nth(2n, f), null, null, mnm);
          if (al_truthy(xaXaoMacExportedP(f, modExps))) {
            const nf = xaXaoArwMacForm(f, rmap);
            return xaXaoCollectUnitMacs(tail(forms), uid, modExps, rmap, xaAvlPut(mnm, true, mset), cons(cons(uid, nf), macsAcc));
          } else {
            return xaXaoCollectUnitMacs(tail(forms), uid, modExps, rmap, mset, macsAcc);
          }
        }
      }
    } else {
      return xaXaoCollectUnitMacs(tail(forms), uid, modExps, rmap, mset, macsAcc);
    }
  }
}

/** Collect global type headers before the macro pass flattens any unit's modules. */
export function xaXaoPrescanTypes(units: unknown, acc: unknown): unknown {
  if ((units === null)) {
    return acc;
  } else {
    return xaXaoPrescanTypes(tail(units), xaModPrescanTypes(head(units), acc));
  }
}

/** Convert a list of `(__xa_mod_meta mname exps typs nullaries macs)` records into prelude-safe tuples without internal symbols. */
export function xaXaoModMetasToEntries(ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    const m = head(ms);
    return xaXaoModMetasToEntries(tail(ms), cons(tail(m), acc));
  }
}

/** Merge one unit's extracted module interfaces into the manifest-wide `seed-mods` AVL map, rejecting duplicate module names. */
export function xaXaoMergeUnitMods(ms: unknown, seen: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return cons(seen, acc);
  } else {
    const m = head(ms);
    const mnm = stringDowncase(nth(1n, m));
    if ((!(xaSbHasP(mnm, seen) === null))) {
      throw new Error(("Module error: duplicate module " + mnm));
    } else {
      return xaXaoMergeUnitMods(tail(ms), xaAvlPut(mnm, true, seen), cons(m, acc));
    }
  }
}

/** Prescan every unit in a macro-prelude manifest to collect all `(module ...)` interfaces for cross-unit `(import ...)`. */
export function xaXaoPrescanMods(units: unknown, seen: unknown, acc: unknown): unknown {
  if ((units === null)) {
    return reverse(acc);
  } else {
    const u = head(units);
    if (al_truthy(xaModHasFormsP(u))) {
      const uif = xaModUnitIface(u, null);
      const mr = xaXaoMergeUnitMods(head(uif), seen, acc);
      return xaXaoPrescanMods(tail(units), head(mr), tail(mr));
    } else {
      return xaXaoPrescanMods(tail(units), seen, acc);
    }
  }
}

/** Filter `all-mods` to sibling `__xa_mod_meta` records not declared directly in `forms`. */
export function xaXaoOtherModMetas(forms: unknown, allMods: unknown, acc: unknown): unknown {
  if ((allMods === null)) {
    return reverse(acc);
  } else {
    const m = head(allMods);
    const mnm = stringDowncase(nth(1n, m));
    if (al_truthy(xaXaoUnitDefinesModP(forms, mnm))) {
      return xaXaoOtherModMetas(forms, tail(allMods), acc);
    } else {
      return xaXaoOtherModMetas(forms, tail(allMods), cons(m, acc));
    }
  }
}

/** Build a `seed-mods` AVL map containing every sibling module interface except those defined locally in `forms`. */
export function xaXaoOtherModsForUnit(forms: unknown, allMods: unknown, acc: unknown): unknown {
  return xaModIfmMods(xaXaoOtherModMetas(forms, allMods, acc), null);
}

/** Check whether `forms` directly declares a top-level `(module <mnm> ...)`. */
export function xaXaoUnitDefinesModP(forms: unknown, mnm: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "module") &&
      pairp(tail(f)) &&
      symbolp(nth(1n, f)) &&
      al_equal(stringDowncase(al_str(nth(1n, f))), mnm))) {
      return true;
    } else {
      return xaXaoUnitDefinesModP(tail(forms), mnm);
    }
  }
}

/** Collect alpha-renamed module-private `defmacro` definitions from one XAO unit as `(uid . form)` pairs. */
export function xaXaoCollectUnitPrivMacs(forms: unknown, uid: unknown, modExps: unknown, rmap: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((al_truthy(xaUmacFormIsDefmacroP(f)) &&
      al_truthy(xaProperListP(f)) &&
      (xaListLen(f) >= 4n) &&
      symbolp(nth(1n, f)) &&
      (xaXaoMacExportedP(f, modExps) === null))) {
      return xaXaoCollectUnitPrivMacs(tail(forms), uid, modExps, rmap, cons(cons(uid, xaXaoArwMacForm(f, rmap)), acc));
    } else {
      return xaXaoCollectUnitPrivMacs(tail(forms), uid, modExps, rmap, acc);
    }
  }
}

/** Keep only tagged `(uid . form)` helpers owned by a unit other than `self-uid`. */
export function xaXaoFilterOtherUid(tforms: unknown, selfUid: unknown, acc: unknown): unknown {
  if ((tforms === null)) {
    return reverse(acc);
  } else {
    const it = head(tforms);
    return xaXaoFilterOtherUid(tail(tforms), selfUid, (al_equal(head(it), selfUid) ? acc : cons(it, acc)));
  }
}

/** Extract the raw `def` form from each `(xao-pre-alias uid name form)` record. */
export function xaXaoStripAliasDefs(aliases: unknown, acc: unknown): unknown {
  if ((aliases === null)) {
    return reverse(acc);
  } else {
    return xaXaoStripAliasDefs(tail(aliases), cons(nth(3n, head(aliases)), acc));
  }
}

/** Deduplicate `(uid . form)` helper entries by `(kind:uid:name)` (separating type and value namespaces) in order. */
export function xaXaoDedupTaggedHelpers(tforms: unknown, seen: unknown, acc: unknown): unknown {
  if ((tforms === null)) {
    return cons(seen, reverse(acc));
  } else {
    const it = head(tforms);
    const uid = head(it);
    const hf = tail(it);
    const hhd = ((pairp(hf) && symbolp(head(hf))) ? stringDowncase(al_str(head(hf))) : "");
    const kind = (
      (al_equal(hhd, "struct") ||
        al_equal(hhd, "defstruct") ||
        al_equal(hhd, "data") ||
        al_equal(hhd, "type"))
        ? "T:"
        : "V:"
    );
    const hnm0 = (
      (pairp(hf) && pairp(tail(hf)))
        ? (() => {
          const h1 = nth(1n, hf);
          return stringDowncase(al_str((pairp(h1) ? head(h1) : h1)));
        })()
        : ""
    );
    const k = (kind + (al_str(uid) + (":" + hnm0)));
    if ((!(xaAvlGet(k, seen) === null))) {
      return xaXaoDedupTaggedHelpers(tail(tforms), seen, acc);
    } else {
      return xaXaoDedupTaggedHelpers(tail(tforms), xaAvlPut(k, true, seen), cons(it, acc));
    }
  }
}

/** Compute raw sibling pure helper defs + forwarding aliases needed by unit `uid`'s private macros `pmacs`. */
export function xaXaoSibFormsForUnit(uid: unknown, pmacs: unknown, hmap: unknown, tmap: unknown, pubRaw: unknown): unknown {
  if ((pmacs === null)) {
    return null;
  } else {
    const mmap = xaXaoIndexMacMap(pmacs, null);
    const todo = xaXaoSeedMacSyms(pmacs, hmap, tmap, null);
    const h0 = xaXaoReachAll(todo, hmap, tmap, mmap, cons(null, null), cons(null, null), null, null);
    const sibH = xaXaoFilterOtherUid(h0, uid, null);
    if ((sibH === null)) {
      return null;
    } else {
      const pal = tail(xaXaoCollectPubAliases(sibH, pubRaw, null, null));
      return xaAppendFast(xaXaoStripTags(sibH, null), xaXaoStripAliasDefs(pal, null));
    }
  }
}

/**
 * Pass 1a of XAO macro-prelude extraction: normalize, module-flatten, and collect initial mangling maps without
 * expanding private module macros yet (so sibling pure helpers from all units can be indexed first).
 */
export function xaXaoPass1aUnits(units: unknown, uid: unknown, pubRmap: unknown, uinfoAcc: unknown, outerTypes: unknown, outerMods: unknown): unknown {
  if ((units === null)) {
    return cons(pubRmap, reverse(uinfoAcc));
  } else {
    const u0 = xaNormVecLits(head(units));
    const _chk1 = xaCheckNoInternalSymsOnly(u0);
    const _chk2 = xaModChkNestedModimp(u0);
    const _chk3 = xaUmacChkNoXamPreOnly(u0);
    const hasm = xaModHasFormsP(u0);
    const modExps = (al_truthy(hasm) ? xaXaoUnitModExports(u0, null) : null);
    const seedMods = (
      (al_truthy(hasm) && (!(outerMods === null)))
        ? xaXaoOtherModsForUnit(u0, outerMods, null)
        : null
    );
    const um0 = (
      al_truthy(hasm)
        ? xaModEnforcePrivs(xaExpandModulesWithModsOpt(u0, outerTypes, seedMods, null))
        : u0
    );
    const privRmap = xaXaoCollectPrivRmap(um0, uid, null);
    const pubRmap1 = xaXaoCollectPubRmap(um0, uid, pubRmap);
    return xaXaoPass1aUnits(tail(units), (uid + 1n), pubRmap1, cons([uid, modExps, um0, privRmap, hasm], uinfoAcc), outerTypes, outerMods);
  }
}

/** Index pure helpers across all Pass-1a flattened units so private macros can call imported sibling pure helpers. */
export function xaXaoIndexPass1a(uinfos: unknown, pubRmap: unknown, hmap: unknown, tmap: unknown, pubRaw: unknown): unknown {
  if ((uinfos === null)) {
    return [hmap, tmap, pubRaw];
  } else {
    const ui = head(uinfos);
    const uid = nth(0n, ui);
    const um0 = nth(2n, ui);
    const rmap = xaXaoMergeAvl(nth(3n, ui), pubRmap);
    const hr = xaXaoIndexUnitHelpers(um0, uid, rmap, hmap, tmap, null, pubRaw);
    return xaXaoIndexPass1a(tail(uinfos), pubRmap, nth(0n, hr), nth(1n, hr), tail(nth(2n, hr)));
  }
}

/** Collect unit ids whose pure helpers are reached by any other unit's macros (exported or private). */
export function xaXaoMarkUids(tforms: unknown, selfUid: unknown, acc: unknown): unknown {
  if ((tforms === null)) {
    return acc;
  } else {
    const u = head(head(tforms));
    return xaXaoMarkUids(tail(tforms), selfUid, (al_equal(u, selfUid) ? acc : xaAvlPut(al_str(u), true, acc)));
  }
}

/** Collect every unit id that either exports a macro or supplies a pure helper reached by another unit's macro. */
export function xaXaoPass1bNeededUids(uinfos: unknown, pubRmap0: unknown, hmap: unknown, tmap: unknown, acc: unknown): unknown {
  if ((uinfos === null)) {
    return acc;
  } else {
    const ui = head(uinfos);
    const uid = nth(0n, ui);
    const modExps = nth(1n, ui);
    const um0 = nth(2n, ui);
    const rmap = xaXaoMergeAvl(nth(3n, ui), pubRmap0);
    const sp = xaXaoSplitUnitMacs(um0, modExps, null, null, null);
    const emacsRaw = nth(1n, sp);
    const acc1 = ((emacsRaw === null) ? acc : xaAvlPut(al_str(uid), true, acc));
    const pmacs = xaXaoCollectUnitPrivMacs(um0, uid, modExps, rmap, null);
    const emacs = xaXaoArwMacList(emacsRaw, uid, rmap, null);
    const allm = xaAppendFast(pmacs, emacs);
    if ((allm === null)) {
      return xaXaoPass1bNeededUids(tail(uinfos), pubRmap0, hmap, tmap, acc1);
    } else {
      const mmap = xaXaoIndexMacMap(allm, null);
      const todo = xaXaoSeedMacSyms(allm, hmap, tmap, null);
      const h0 = xaXaoReachAll(todo, hmap, tmap, mmap, cons(null, null), cons(null, null), null, null);
      return xaXaoPass1bNeededUids(tail(uinfos), pubRmap0, hmap, tmap, xaXaoMarkUids(h0, uid, acc1));
    }
  }
}

/** Alpha-rename a list of `defmacro` forms under `rmap` and tag each with `uid`. */
export function xaXaoArwMacList(ms: unknown, uid: unknown, rmap: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    return xaXaoArwMacList(tail(ms), uid, rmap, cons(cons(uid, xaXaoArwMacForm(head(ms), rmap)), acc));
  }
}

/** True if any tagged helper in `tforms` is owned by a unit still pending expansion in `pending` (other than `self-uid`). */
export function xaXaoHasPendingSibP(tforms: unknown, selfUid: unknown, pending: unknown): unknown {
  if ((tforms === null)) {
    return null;
  } else if (((!(al_equal(head(head(tforms)), selfUid))) &&
    (!(xaAvlGet(al_str(head(head(tforms))), pending) === null)))) {
    return true;
  } else {
    return xaXaoHasPendingSibP(tail(tforms), selfUid, pending);
  }
}

/** Return the subset of `need-uids` whose units actually have module-private macros requiring Pass-1b expansion. */
export function xaXaoPass1bPendingInit(uinfos: unknown, needUids: unknown, acc: unknown): unknown {
  if ((uinfos === null)) {
    return acc;
  } else {
    const ui = head(uinfos);
    const uid = nth(0n, ui);
    const modExps = nth(1n, ui);
    const um0 = nth(2n, ui);
    const hasm = nth(4n, ui);
    const hasPm = (
      al_truthy(hasm)
        ? (
          al_bool((!(xaAvlGet(al_str(uid), needUids) === null))) &&
          al_bool((!(nth(0n, xaXaoSplitUnitMacs(um0, modExps, null, null, null)) === null)))
        )
        : null
    );
    return xaXaoPass1bPendingInit(tail(uinfos), needUids, (al_truthy(hasPm) ? xaAvlPut(al_str(uid), true, acc) : acc));
  }
}

/**
 * One wave of Pass 1b: expand every pending unit whose sibling helpers are already expanded (or all remaining if `force`).
 * Returns `(list uinfos2 new-pending changed-p)`.
 */
/** @caps !jit */
export function xaXaoPass1bWave(uinfos: unknown, pubRmap0: unknown, hmap: unknown, tmap: unknown, pubRaw: unknown, pending: unknown, force_2: unknown, pendAcc: unknown, chg: unknown, acc: unknown): unknown {
  if ((uinfos === null)) {
    return [reverse(acc), pendAcc, chg];
  } else {
    const ui = head(uinfos);
    const uid = nth(0n, ui);
    const modExps = nth(1n, ui);
    const um0 = nth(2n, ui);
    const privRmap0 = nth(3n, ui);
    const hasm = nth(4n, ui);
    if ((xaAvlGet(al_str(uid), pending) === null)) {
      return xaXaoPass1bWave(tail(uinfos), pubRmap0, hmap, tmap, pubRaw, pending, force_2, pendAcc, chg, cons(ui, acc));
    } else {
      const rmap = xaXaoMergeAvl(privRmap0, pubRmap0);
      const pmacs = xaXaoCollectUnitPrivMacs(um0, uid, modExps, rmap, null);
      const mmap = xaXaoIndexMacMap(pmacs, null);
      const todo = xaXaoSeedMacSyms(pmacs, hmap, tmap, null);
      const h0 = head(xaXaoReachAllExt(todo, hmap, tmap, mmap, cons(null, null), cons(null, null), null, null, null, rmap));
      const blocked = ((force_2 === null) ? xaXaoHasPendingSibP(h0, uid, pending) : null);
      if (al_truthy(blocked)) {
        return xaXaoPass1bWave(tail(uinfos), pubRmap0, hmap, tmap, pubRaw, pending, force_2, xaAvlPut(al_str(uid), true, pendAcc), chg, cons(ui, acc));
      } else {
        const sibH = xaXaoFilterOtherUid(h0, uid, null);
        const sibForms = (
          (sibH === null)
            ? null
            : (() => {
              const pal = tail(xaXaoCollectPubAliases(sibH, pubRaw, null, null));
              return xaAppendFast(xaXaoStripTags(sibH, null), xaXaoStripAliasDefs(pal, null));
            })()
        );
        const um = xaXaoExpandPrivModMacsWith(um0, modExps, sibForms);
        const privRmap1 = (al_eq(um, um0) ? privRmap0 : xaXaoCollectPrivRmap(um, uid, null));
        return xaXaoPass1bWave(tail(uinfos), pubRmap0, hmap, tmap, pubRaw, pending, force_2, pendAcc, true, cons([uid, modExps, um, privRmap1, hasm], acc));
      }
    }
  }
}

/** Rebuild the shared public mangling map across all units after Pass 1b waves finish. */
export function xaXaoPass1bFinish(uinfos: unknown, pubRmap: unknown, acc: unknown): unknown {
  if ((uinfos === null)) {
    return cons(pubRmap, reverse(acc));
  } else {
    const ui = head(uinfos);
    const uid = nth(0n, ui);
    const um = nth(2n, ui);
    return xaXaoPass1bFinish(tail(uinfos), xaXaoCollectPubRmap(um, uid, pubRmap), cons([uid, nth(1n, ui), um, nth(3n, ui)], acc));
  }
}

/**
 * Iterate Pass-1b waves in dependency order, re-indexing expanded supplier helpers between waves so a private macro
 * can call a sibling helper whose own body relies on that sibling's private macro.
 */
/** @caps !jit */
export function xaXaoPass1bFixpt(uinfos: unknown, pubRmap0: unknown, hmap: unknown, tmap: unknown, pubRaw: unknown, pending: unknown, round: unknown): unknown {
  if (((pending === null) || (round >= 16n))) {
    return uinfos;
  } else {
    const w = xaXaoPass1bWave(uinfos, pubRmap0, hmap, tmap, pubRaw, pending, null, null, null, null);
    const uinfos1 = nth(0n, w);
    const pend1 = nth(1n, w);
    const chg = nth(2n, w);
    if ((pend1 === null)) {
      return uinfos1;
    } else if ((chg === null)) {
      return nth(0n, xaXaoPass1bWave(uinfos, pubRmap0, hmap, tmap, pubRaw, pending, true, null, null, null));
    } else {
      const pub1 = head(xaXaoPass1bFinish(uinfos1, null, null));
      const idx1 = xaXaoIndexPass1a(uinfos1, pub1, null, null, null);
      return xaXaoPass1bFixpt(uinfos1, pub1, nth(0n, idx1), nth(1n, idx1), nth(2n, idx1), pend1, (round + 1n));
    }
  }
}

/**
 * Pass 1 of XAO macro-prelude extraction: normalize, expand modules and needed private macros in dependency order
 * (with cross-unit pure helpers visible), and collect per-unit/public mangling maps.
 */
/** @caps !jit */
export function xaXaoPass1Units(units: unknown, uid: unknown, pubRmap: unknown, uinfoAcc: unknown, outerTypes: unknown, outerMods: unknown): unknown {
  const p1a = xaXaoPass1aUnits(units, uid, pubRmap, null, outerTypes, outerMods);
  const pub0 = head(p1a);
  const uinfos0 = tail(p1a);
  const idx = xaXaoIndexPass1a(uinfos0, pub0, null, null, null);
  const needUids = xaXaoPass1bNeededUids(uinfos0, pub0, nth(0n, idx), nth(1n, idx), null);
  const pending0 = xaXaoPass1bPendingInit(uinfos0, needUids, null);
  const uinfos1 = xaXaoPass1bFixpt(uinfos0, pub0, nth(0n, idx), nth(1n, idx), nth(2n, idx), pending0, 0n);
  const fin = xaXaoPass1bFinish(uinfos1, pubRmap, null);
  return cons(head(fin), xaAppendFast(reverse(uinfoAcc), tail(fin)));
}

/**
 * Collect deduplicated cross-unit helpers reachable from any unit's module-private `defmacro`s, expanding sibling
 * exported macros (`emmap`) a private macro's helpers call while being defined.
 */
export function xaXaoCollectPrivExtHelpers(uinfos: unknown, rmaps: unknown, hmap: unknown, tmap: unknown, emmap: unknown, seen: unknown, acc: unknown): unknown {
  if ((uinfos === null)) {
    return acc;
  } else {
    const ui = head(uinfos);
    const uid = nth(0n, ui);
    const modExps = nth(1n, ui);
    const um = nth(2n, ui);
    const rhit = xaAvlGet(al_str(uid), rmaps);
    const rmap = ((rhit === null) ? null : tail(rhit));
    const pmacs = xaXaoCollectUnitPrivMacs(um, uid, modExps, rmap, null);
    if ((pmacs === null)) {
      return xaXaoCollectPrivExtHelpers(tail(uinfos), rmaps, hmap, tmap, emmap, seen, acc);
    } else {
      const mmap = xaXaoMergeAvl(xaXaoIndexMacMap(pmacs, null), emmap);
      const todo = xaXaoSeedMacSyms(pmacs, hmap, tmap, null);
      const h0 = head(xaXaoReachAllExt(todo, hmap, tmap, mmap, cons(null, null), cons(null, null), null, null, null, rmap));
      const sibH = xaXaoFilterOtherUid(h0, uid, null);
      const dd = xaXaoDedupTaggedHelpers(sibH, seen, null);
      return xaXaoCollectPrivExtHelpers(tail(uinfos), rmaps, hmap, tmap, emmap, head(dd), xaAppendFast(acc, tail(dd)));
    }
  }
}

/**
 * Collect non-local evaluated references of module-private `defmacro`s (and their local pure helpers and reached
 * local macros) in one unit, plus whether full-prelude extraction is required; returns `(cons ext-refs need-full)`.
 */
export function xaXaoPrivMacExtRefs(u0: unknown, typesAvl: unknown): unknown {
  const um0 = xaExpandModulesWithModsOpt(u0, typesAvl, null, true);
  const modExps = xaXaoUnitModExports(u0, null);
  const hr = xaXaoIndexUnitHelpers(um0, 0n, null, null, null, null, null);
  const hmap = nth(0n, hr);
  const tmap = nth(1n, hr);
  const pmacs = xaXaoCollectUnitPrivMacs(um0, 0n, modExps, null, null);
  if ((pmacs === null)) {
    return cons(null, null);
  } else {
    const mmap = xaXaoIndexMacMap(pmacs, null);
    const todo = xaXaoSeedMacSyms(pmacs, hmap, tmap, null);
    const rr = xaXaoReachAllExt(todo, hmap, tmap, mmap, cons(null, null), cons(null, null), null, null, null, null);
    const helpers = head(rr);
    const ext0 = xaXaoCollectMacTypeExtRefs(pmacs, hmap, tmap, tail(rr));
    const extRefs = xaXaoCollectHelpersExtRefs(helpers, hmap, tmap, mmap, ext0);
    const needFull = (
      (!(xaXaoMacgenSet(pmacs, null) === null))
        ? true
        : ((!(extRefs === null)) ? xaXaoUnitHasUnqualImportStk([u0]) : null)
    );
    return cons(extRefs, needFull);
  }
}

/** Tail-recursively test whether a unit contains any unqualified `(import M)` (without `:as` alias). */
export function xaXaoUnitHasUnqualImportStk(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((pairp(head(stk)) === null)) {
    return xaXaoUnitHasUnqualImportStk(tail(stk));
  } else {
    const f = head(head(stk));
    const rest = tail(head(stk));
    if ((pairp(f) && symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "import"))) {
      if (al_truthy(xaXaoImpHasAsP(tail(tail(f))))) {
        return xaXaoUnitHasUnqualImportStk(cons(rest, tail(stk)));
      } else {
        return true;
      }
    } else if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "module") &&
      pairp(tail(f)))) {
      return xaXaoUnitHasUnqualImportStk(cons(tail(tail(f)), cons(rest, tail(stk))));
    } else {
      return xaXaoUnitHasUnqualImportStk(cons(rest, tail(stk)));
    }
  }
}

/** True when an `(import M ...)` option list carries `:as`. */
export function xaXaoImpHasAsP(opts: unknown): unknown {
  if ((pairp(opts) === null)) {
    return null;
  } else if ((symbolp(head(opts)) && al_equal(stringDowncase(al_str(head(opts))), ":as"))) {
    return true;
  } else {
    return xaXaoImpHasAsP(tail(opts));
  }
}

/** Pass 2 of XAO macro-prelude extraction: index all unit helpers and collect all alpha-renamed exported macros. */
export function xaXaoPass2Units(uinfos: unknown, pubRmap: unknown, mset: unknown, macsAcc: unknown, hmap: unknown, tmap: unknown, rawPair: unknown, rmapsAcc: unknown): unknown {
  if ((uinfos === null)) {
    return [reverse(macsAcc), hmap, tmap, rawPair, rmapsAcc];
  } else {
    const ui = head(uinfos);
    const uid = nth(0n, ui);
    const modExps = nth(1n, ui);
    const um = nth(2n, ui);
    const privRmap = nth(3n, ui);
    const rmap = xaXaoMergeAvl(privRmap, pubRmap);
    const hr = xaXaoIndexUnitHelpers(um, uid, rmap, hmap, tmap, head(rawPair), tail(rawPair));
    const mr = xaXaoCollectUnitMacs(um, uid, modExps, rmap, mset, macsAcc);
    return xaXaoPass2Units(tail(uinfos), pubRmap, head(mr), tail(mr), nth(0n, hr), nth(1n, hr), nth(2n, hr), xaAvlPut(al_str(uid), rmap, rmapsAcc));
  }
}

/** Index tagged `(uid . defmacro)` entries by lowercase macro name into an AVL map. */
export function xaXaoIndexMacMap(tmacs: unknown, acc: unknown): unknown {
  if ((tmacs === null)) {
    return acc;
  } else {
    const mf = tail(head(tmacs));
    const mnm = stringDowncase(al_str(nth(1n, mf)));
    return xaXaoIndexMacMap(tail(tmacs), xaAvlPut(mnm, mf, acc));
  }
}

/** Linear membership test checking whether `target` occurs in a list of lowercase symbol strings. */
export function xaXaoSymInListP(target: string, xs: XaCompStrList): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), target)) {
    return true;
  } else {
    return xaXaoSymInListP(target, tail(xs));
  }
}

/** Filter symbols down to ADT constructors registered in the unit-tagged helper map. */
export function xaXaoFilterTaggedDataSyms(syms: unknown, hmap: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return acc;
  } else {
    const nm = head(syms);
    const hit = xaAvlGet(nm, hmap);
    if (((!(hit === null)) &&
      pairp(tail(hit)) &&
      pairp(tail(tail(hit))) &&
      symbolp(head(tail(tail(hit)))) &&
      al_equal(stringDowncase(al_str(head(tail(tail(hit))))), "data"))) {
      return xaXaoFilterTaggedDataSyms(tail(syms), hmap, cons(cons(null, nm), acc));
    } else {
      return xaXaoFilterTaggedDataSyms(tail(syms), hmap, acc);
    }
  }
}

/** Gather initial helper and type-alias dependency symbols from all exported macros (pulling all symbols if a macro generates `defmacro`). */
export function xaXaoSeedMacSyms(tmacs: unknown, hmap: unknown, tmap: unknown, acc: unknown): unknown {
  if ((tmacs === null)) {
    return acc;
  } else {
    const mf = tail(head(tmacs));
    const body = tail(tail(tail(mf)));
    const mlex = xaUmacBindPsAvl(nth(2n, mf), null);
    const bsyms = xaUmacScanEvalSyms(xaUmacPushLexList(body, mlex, null), null);
    const allS = xaUmacAllSymsLoop([body], null);
    const acc0 = xaUmacTagValSyms(bsyms, acc);
    const acc1 = xaXaoFilterTaggedDataSyms(allS, hmap, acc0);
    const acc1b = xaUmacFilterTypeSyms(allS, tmap, acc1);
    const acc2 = (al_truthy(xaXaoSymInListP("defmacro", allS)) ? xaUmacTagValSyms(allS, acc1b) : acc1b);
    return xaXaoSeedMacSyms(tail(tmacs), hmap, tmap, acc2);
  }
}

/** Collect type, refinement, and ADT-constructor dependencies for a unit-tagged helper form. */
export function xaXaoTaggedExtraSyms(hf: unknown, hmap: unknown): unknown {
  const hhd = stringDowncase(al_str(head(hf)));
  if ((al_equal(hhd, "struct") || al_equal(hhd, "defstruct"))) {
    return xaUmacStructFieldTypeSyms(tail(tail(hf)), null);
  } else if (al_equal(hhd, "data")) {
    return xaUmacDataVarTypeSyms(tail(tail(hf)), null);
  } else if (al_equal(hhd, "type")) {
    return xaUmacTagTypeSyms(xaUmacAllSymsLoop([nth(2n, hf)], null), null);
  } else if ((al_equal(hhd, "def") ||
    al_equal(hhd, "defun") ||
    al_equal(hhd, "def-") ||
    al_equal(hhd, "defun-local"))) {
    const sig = xaSplitDefunSig(tail(tail(tail(hf))));
    const hlex = xaUmacBindPsAvl(nth(2n, hf), null);
    const ts1 = xaUmacParamTypeSyms(nth(2n, hf), null);
    const ts2 = (al_truthy(head(sig)) ? xaUmacRetTypeSyms(nth(1n, sig), ts1) : ts1);
    const rstk0 = xaUmacParamRefEvals(nth(2n, hf), hlex, null);
    const rstk = (al_truthy(head(sig)) ? xaUmacRetRefEvals(nth(1n, sig), hlex, rstk0) : rstk0);
    const rsyms = xaUmacTagValSyms(xaUmacScanEvalSyms(rstk, null), ts2);
    const hbody = nth(4n, sig);
    return xaXaoFilterTaggedDataSyms(xaUmacAllSymsLoop([hbody], null), hmap, rsyms);
  } else {
    return null;
  }
}

/** Record an unresolved type reference into `ext` unless it is a builtin type name. */
// local
function xaXaoExtPutType(nm: unknown, ext: unknown): unknown {
  if (al_truthy(xaStrIn(
    nm,
    "i64",
    "f64",
    "bool",
    "str",
    "sym",
    "any",
    "vec",
    "list",
    "map",
    "pair",
    "pvec",
    "slice",
    "fn"
  ))) {
    return ext;
  } else {
    return xaAvlPut(nm, true, ext);
  }
}

/** Record an unresolved value reference into `ext` unless it is a non-overridable special form. */
// local
function xaXaoExtPutVal(nm: unknown, ext: unknown): unknown {
  if (al_truthy(xaXaoSpecialFormP(nm))) {
    return ext;
  } else {
    return xaAvlPut(nm, true, ext);
  }
}

/** Tag macro body symbols as value requirements, resolving unmangled quoted names through `rmap` into `hmap` keys. */
// local
function xaXaoTagMacSyms(syms: unknown, mmap: unknown, rmap: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return acc;
  } else {
    const nm = head(syms);
    const rhit = ((rmap === null) ? null : xaAvlGet(nm, rmap));
    if ((rhit === null)) {
      return xaXaoTagMacSyms(tail(syms), mmap, rmap, cons(cons(null, nm), acc));
    } else if ((xaAvlGet(nm, mmap) === null)) {
      return xaXaoTagMacSyms(tail(syms), mmap, rmap, cons(cons(null, stringDowncase(al_str(tail(rhit)))), acc));
    } else {
      return xaXaoTagMacSyms(tail(syms), mmap, rmap, cons(cons(null, stringDowncase(al_str(tail(rhit)))), cons(cons(null, nm), acc)));
    }
  }
}

/**
 * Transitive reachability closure collecting reached helpers/types and all unresolved external refs (including symbols
 * surfaced when expanding macros in `mmap`, resolved through `rmap`), returning `(cons helpers ext-avl)`.
 */
export function xaXaoReachAllExt(todo: unknown, hmap: unknown, tmap: unknown, mmap: unknown, vseen: unknown, tseen: unknown, mseen: unknown, facc: unknown, ext: unknown, rmap: unknown): unknown {
  if ((todo === null)) {
    return cons(reverse(facc), ext);
  } else {
    const it = head(todo);
    const isTreq = head(it);
    const nm = tail(it);
    const rem = tail(todo);
    if (al_truthy(isTreq)) {
      const tvis = head(tseen);
      const temit = tail(tseen);
      if ((!(xaAvlGet(nm, tvis) === null))) {
        return xaXaoReachAllExt(rem, hmap, tmap, mmap, vseen, tseen, mseen, facc, ext, rmap);
      } else {
        const hit = xaAvlGet(nm, tmap);
        if ((hit === null)) {
          return xaXaoReachAllExt(rem, hmap, tmap, mmap, vseen, cons(xaAvlPut(nm, true, tvis), temit), mseen, facc, xaXaoExtPutType(nm, ext), rmap);
        } else {
          const tagf = tail(hit);
          const uid = head(tagf);
          const hf = tail(tagf);
          const hnm0 = stringDowncase(al_str((pairp(nth(1n, hf)) ? head(nth(1n, hf)) : nth(1n, hf))));
          const tkey = (al_str(uid) + (":" + hnm0));
          const already = al_bool((!(xaAvlGet(tkey, temit) === null)));
          const tseen1 = cons(xaAvlPut(nm, true, tvis), xaAvlPut(tkey, true, temit));
          const facc1 = (al_truthy(already) ? facc : cons(tagf, facc));
          const hsyms = (al_truthy(already) ? null : xaXaoTaggedExtraSyms(hf, hmap));
          return xaXaoReachAllExt(xaRevPrepend(hsyms, rem), hmap, tmap, mmap, vseen, tseen1, mseen, facc1, ext, rmap);
        }
      }
    } else {
      const vvis = head(vseen);
      const vemit = tail(vseen);
      if ((!(xaAvlGet(nm, vvis) === null))) {
        return xaXaoReachAllExt(rem, hmap, tmap, mmap, vseen, tseen, mseen, facc, ext, rmap);
      } else {
        const mhit = xaAvlGet(nm, mmap);
        if (((!(mhit === null)) && (xaAvlGet(nm, mseen) === null))) {
          const mf = tail(mhit);
          const msyms = xaXaoTagMacSyms(xaUmacAllSymsLoop([tail(tail(tail(mf)))], null), mmap, rmap, null);
          const dhit = xaAvlGet(nm, hmap);
          const isData = (
            al_bool((!(dhit === null))) &&
            (
              pairp(tail(dhit)) &&
              (
                pairp(tail(tail(dhit))) &&
                (
                  symbolp(head(tail(tail(dhit)))) &&
                  al_equal(stringDowncase(al_str(head(tail(tail(dhit))))), "data")
                )
              )
            )
          );
          const todo1 = xaRevPrepend(msyms, rem);
          return xaXaoReachAllExt((al_truthy(isData) ? cons(it, todo1) : todo1), hmap, tmap, mmap, (al_truthy(isData) ? vseen : cons(xaAvlPut(nm, true, vvis), vemit)), tseen, xaAvlPut(nm, true, mseen), facc, ext, rmap);
        } else {
          const hit = xaAvlGet(nm, hmap);
          if ((hit === null)) {
            return xaXaoReachAllExt(rem, hmap, tmap, mmap, cons(xaAvlPut(nm, true, vvis), vemit), tseen, mseen, facc, xaXaoExtPutVal(nm, ext), rmap);
          } else {
            const tagf = tail(hit);
            const uid = head(tagf);
            const hf = tail(tagf);
            const hhd = stringDowncase(al_str(head(hf)));
            const isType = (
              al_equal(hhd, "struct") ||
              (al_equal(hhd, "defstruct") || (al_equal(hhd, "data") || al_equal(hhd, "type")))
            );
            const hnm0 = stringDowncase(al_str((pairp(nth(1n, hf)) ? head(nth(1n, hf)) : nth(1n, hf))));
            const fkey = (al_str(uid) + (":" + hnm0));
            if (al_truthy(isType)) {
              const tvis = head(tseen);
              const temit = tail(tseen);
              const already = al_bool((!(xaAvlGet(fkey, temit) === null)));
              const vseen1 = cons(xaAvlPut(nm, true, vvis), vemit);
              const tseen1 = cons(tvis, xaAvlPut(fkey, true, temit));
              const facc1 = (al_truthy(already) ? facc : cons(tagf, facc));
              const hsyms = (al_truthy(already) ? null : xaXaoTaggedExtraSyms(hf, hmap));
              return xaXaoReachAllExt(xaRevPrepend(hsyms, rem), hmap, tmap, mmap, vseen1, tseen1, mseen, facc1, ext, rmap);
            } else {
              const already = al_bool((!(xaAvlGet(fkey, vemit) === null)));
              const vseen1 = cons(xaAvlPut(nm, true, vvis), xaAvlPut(fkey, true, vemit));
              const facc1 = (al_truthy(already) ? facc : cons(tagf, facc));
              const isDef = (
                al_equal(hhd, "def") ||
                (al_equal(hhd, "defun") || (al_equal(hhd, "def-") || al_equal(hhd, "defun-local")))
              );
              const hbody = (
                (al_truthy(isDef) && (already === null))
                  ? nth(4n, xaSplitDefunSig(tail(tail(tail(hf)))))
                  : null
              );
              const hlex = ((al_truthy(isDef) && (already === null)) ? xaUmacBindPsAvl(nth(2n, hf), null) : null);
              const hsyms0 = (
                al_truthy(already)
                  ? null
                  : xaUmacTagValSyms(xaUmacScanEvalSyms(xaUmacPushLexList(hbody, hlex, null), null), null)
              );
              const hsyms = (al_truthy(already) ? null : xaRevPrepend(xaXaoTaggedExtraSyms(hf, hmap), hsyms0));
              return xaXaoReachAllExt(xaRevPrepend(hsyms, rem), hmap, tmap, mmap, vseen1, tseen, mseen, facc1, ext, rmap);
            }
          }
        }
      }
    }
  }
}

/** Transitive reachability closure across all XAO units collecting every helper and type needed by exported macros. */
export function xaXaoReachAll(todo: unknown, hmap: unknown, tmap: unknown, mmap: unknown, vseen: unknown, tseen: unknown, mseen: unknown, facc: unknown): unknown {
  return head(xaXaoReachAllExt(todo, hmap, tmap, mmap, vseen, tseen, mseen, facc, null, null));
}

/** Identify macro-generating macros (macros whose bodies mention `defmacro`) requiring pre-harvesting across units. */
export function xaXaoMacgenSet(tmacs: unknown, acc: unknown): unknown {
  if ((tmacs === null)) {
    return acc;
  } else {
    const mf = tail(head(tmacs));
    const mnm = stringDowncase(al_str(nth(1n, mf)));
    const allS = xaUmacAllSymsLoop([tail(tail(tail(mf)))], null);
    if (al_truthy(xaXaoSymInListP("defmacro", allS))) {
      return xaXaoMacgenSet(tail(tmacs), xaAvlPut(mnm, true, acc));
    } else {
      return xaXaoMacgenSet(tail(tmacs), acc);
    }
  }
}

/** Find top-level calls to macro-generating macros in a unit so their generated `defmacro`s can be harvested. */
export function xaXaoPickTopCalls(forms: unknown, mgset: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && (!(xaAvlGet(stringDowncase(al_str(head(f))), mgset) === null)))) {
      return xaXaoPickTopCalls(tail(forms), mgset, cons(f, acc));
    } else {
      return xaXaoPickTopCalls(tail(forms), mgset, acc);
    }
  }
}

/** Strip leading unit-id tags from `(uid . form)` pairs. */
export function xaXaoStripTags(tforms: unknown, acc: unknown): unknown {
  if ((tforms === null)) {
    return reverse(acc);
  } else {
    return xaXaoStripTags(tail(tforms), cons(tail(head(tforms)), acc));
  }
}

/** Validate and collect exported `defmacro` forms produced by expanding macro-generating calls in a unit. */
export function xaXaoPickGenMacs(forms: unknown, uid: unknown, modExps: unknown, rmap: unknown, mset: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return cons(mset, acc);
  } else {
    const f = head(forms);
    if (al_truthy(xaUmacFormIsDefmacroP(f))) {
      if (((xaProperListP(f) === null) || (xaListLen(f) < 4n) || (symbolp(nth(1n, f)) === null))) {
        throw new Error("Malformed defmacro: expected (defmacro name (params...) body...)");
      } else {
        const mnm = stringDowncase(al_str(nth(1n, f)));
        const body = tail(tail(tail(f)));
        if (al_truthy(xaUmacReservedP(mnm))) {
          throw new Error(("Cannot define defmacro with reserved name: " + mnm));
        } else if ((!(xaAvlGet(mnm, mset) === null))) {
          throw new Error(("Duplicate defmacro: " + mnm));
        } else if ((pairp(tail(body)) && al_truthy(xaUmacCapSpecP(head(body))))) {
          throw new Error(("defmacro must be pure; capability annotations are not allowed on " + mnm));
        } else {
          const _pchk = xaUmacParseParamsLoop(nth(2n, f), null, null, mnm);
          if (al_truthy(xaXaoMacExportedP(f, modExps))) {
            const nf = xaXaoArwMacForm(f, rmap);
            return xaXaoPickGenMacs(tail(forms), uid, modExps, rmap, xaAvlPut(mnm, true, mset), cons(cons(uid, nf), acc));
          } else {
            return xaXaoPickGenMacs(tail(forms), uid, modExps, rmap, mset, acc);
          }
        }
      }
    } else {
      return xaXaoPickGenMacs(tail(forms), uid, modExps, rmap, mset, acc);
    }
  }
}

/** Expand top-level macro-generating calls across all XAO units to harvest dynamically generated cross-unit `defmacro`s. */
/** @caps !jit */
export function xaXaoHarvestMacgenUnits(uinfos: unknown, mgset: unknown, baseForms: unknown, baseMset: unknown, rmaps: unknown, mset: unknown, acc: unknown): unknown {
  if ((uinfos === null)) {
    return acc;
  } else {
    const ui = head(uinfos);
    const uid = nth(0n, ui);
    const modExps = nth(1n, ui);
    const uforms = nth(2n, ui);
    const calls = xaXaoPickTopCalls(uforms, mgset, null);
    if ((calls === null)) {
      return xaXaoHarvestMacgenUnits(tail(uinfos), mgset, baseForms, baseMset, rmaps, mset, acc);
    } else {
      const startId = (xaUmacMaxMgLoop([baseForms, calls], 0n) + 1n);
      const combined = xaAppendFast(baseForms, cons([sym("__xa_xao_unit_sep__")], calls));
      const res = xaXaoRunBaseWaves(combined, baseMset, startId, 0n, true, xaUmacTotalFuel());
      if ((head(res) === null)) {
        throw new Error(("Macro expansion error: " + tail(res)));
      } else {
        const out = xaXaoAfterSep(tail(res));
        const rhit = xaAvlGet(al_str(uid), rmaps);
        const urmap = ((rhit === null) ? null : tail(rhit));
        const pk = xaXaoPickGenMacs(out, uid, modExps, urmap, mset, acc);
        return xaXaoHarvestMacgenUnits(tail(uinfos), mgset, baseForms, baseMset, rmaps, head(pk), tail(pk));
      }
    }
  }
}

/** Strip type/refinement wrappers from a parameter list to build forwarding alias definitions. */
export function xaXaoParamNamesOnly(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaXaoParamNamesOnly(tail(ps), cons((pairp(p) ? head(p) : p), acc));
  }
}

/**
 * Argument list a forwarding alias passes on: the bound parameter names only. The `&rest` marker names no
 * value, so it is dropped here while the alias keeps it in its own parameter list, and the rest parameter
 * (`&rest (xs (list T))` -> `xs`) forwards as the one positional slot that holds its list.
 */
export function xaXaoParamArgsOnly(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else if (al_truthy(xaXifRestMarkerP(head(ps)))) {
    return xaXaoParamArgsOnly(tail(ps), acc);
  } else {
    const p = head(ps);
    return xaXaoParamArgsOnly(tail(ps), cons((pairp(p) ? head(p) : p), acc));
  }
}

/**
 * Body a forwarding alias calls its target with. A variadic alias forwards through `apply` so the rest
 * list it received is spread back into the target's rest slot; a plain call would hand that list on as
 * one more extra argument and the variadic lowering would pack it a second time.
 */
export function xaXaoAliasCall(msym: unknown, ps: unknown, pargs: unknown): unknown {
  if ((xaRestMarkerIdx(ps, 0n) < 0n)) {
    return cons(msym, pargs);
  } else {
    return cons(sym("apply"), cons(msym, pargs));
  }
}

/** Generate `xao-pre-alias` forwarding stubs for public helpers referenced by macro-generating macros. */
export function xaXaoCollectMgPubSyms(syms: unknown, pubRaw: unknown, seen: unknown, extraTodo: unknown, aliases: unknown): unknown {
  if ((syms === null)) {
    return [seen, extraTodo, aliases];
  } else {
    const nm = head(syms);
    if ((!(xaAvlGet(nm, seen) === null))) {
      return xaXaoCollectMgPubSyms(tail(syms), pubRaw, seen, extraTodo, aliases);
    } else {
      const hit = xaAvlGet(nm, pubRaw);
      if ((hit === null)) {
        return xaXaoCollectMgPubSyms(tail(syms), pubRaw, seen, extraTodo, aliases);
      } else {
        const info = tail(hit);
        const huid = nth(0n, info);
        const onm = nth(1n, info);
        const ps = xaXaoParamNamesOnly(nth(2n, info), null);
        const pargs = xaXaoParamArgsOnly(nth(2n, info), null);
        const msym = nth(3n, info);
        const fdef = [sym("def"), stringToSymbol(onm), ps, xaXaoAliasCall(msym, ps, pargs)];
        const aitem = [sym("xao-pre-alias"), huid, onm, fdef];
        return xaXaoCollectMgPubSyms(tail(syms), pubRaw, xaAvlPut(nm, true, seen), cons(cons(null, stringDowncase(al_str(msym))), extraTodo), cons(aitem, aliases));
      }
    }
  }
}

/** Collect public helper forwarding aliases across all macro-generating macros. */
export function xaXaoCollectMgPub(tmacs: unknown, mgset: unknown, pubRaw: unknown, seen: unknown, extraTodo: unknown, aliases: unknown): unknown {
  if ((tmacs === null)) {
    return [seen, extraTodo, aliases];
  } else {
    const tm = head(tmacs);
    const mf = tail(tm);
    const mnm = stringDowncase(al_str(nth(1n, mf)));
    if ((xaAvlGet(mnm, mgset) === null)) {
      return xaXaoCollectMgPub(tail(tmacs), mgset, pubRaw, seen, extraTodo, aliases);
    } else {
      const allS = xaUmacAllSymsLoop([tail(tail(tail(mf)))], null);
      const r = xaXaoCollectMgPubSyms(allS, pubRaw, seen, extraTodo, aliases);
      return xaXaoCollectMgPub(tail(tmacs), mgset, pubRaw, nth(0n, r), nth(1n, r), nth(2n, r));
    }
  }
}

/** Generate `xao-pre-alias` forwarding stubs for unambiguous unit-private helpers referenced by macro-generating macros. */
export function xaXaoCollectMgPrivSyms(syms: unknown, muid: unknown, privRaw: unknown, pubRaw: unknown, seen: unknown, privOwners: unknown, extraTodo: unknown, aliases: unknown): unknown {
  if ((syms === null)) {
    return [seen, privOwners, extraTodo, aliases];
  } else {
    const nm = head(syms);
    const phit = xaAvlGet((al_str(muid) + (":" + nm)), privRaw);
    if (((phit === null) || (!(xaAvlGet(nm, pubRaw) === null)))) {
      return xaXaoCollectMgPrivSyms(tail(syms), muid, privRaw, pubRaw, seen, privOwners, extraTodo, aliases);
    } else {
      const info = tail(phit);
      const huid = nth(0n, info);
      const ohit = xaAvlGet(nm, privOwners);
      if (((!(ohit === null)) && (!(al_equal(tail(ohit), huid))))) {
        throw new Error(("Ambiguous cross-unit private macro-generator helper: " + nm));
      } else if ((!(xaAvlGet(nm, seen) === null))) {
        return xaXaoCollectMgPrivSyms(tail(syms), muid, privRaw, pubRaw, seen, privOwners, extraTodo, aliases);
      } else {
        const onm = nth(1n, info);
        const ps = xaXaoParamNamesOnly(nth(2n, info), null);
        const pargs = xaXaoParamArgsOnly(nth(2n, info), null);
        const msym = nth(3n, info);
        const fdef = [sym("def"), stringToSymbol(onm), ps, xaXaoAliasCall(msym, ps, pargs)];
        const aitem = [sym("xao-pre-alias"), huid, onm, fdef];
        return xaXaoCollectMgPrivSyms(tail(syms), muid, privRaw, pubRaw, xaAvlPut(nm, true, seen), xaAvlPut(nm, huid, privOwners), cons(cons(null, stringDowncase(al_str(msym))), extraTodo), cons(aitem, aliases));
      }
    }
  }
}

/** Collect private helper forwarding aliases across all macro-generating macros. */
export function xaXaoCollectMgPriv(tmacs: unknown, mgset: unknown, privRaw: unknown, pubRaw: unknown, seen: unknown, privOwners: unknown, extraTodo: unknown, aliases: unknown): unknown {
  if ((tmacs === null)) {
    return cons(extraTodo, reverse(aliases));
  } else {
    const tm = head(tmacs);
    const muid = head(tm);
    const mf = tail(tm);
    const mnm = stringDowncase(al_str(nth(1n, mf)));
    if ((xaAvlGet(mnm, mgset) === null)) {
      return xaXaoCollectMgPriv(tail(tmacs), mgset, privRaw, pubRaw, seen, privOwners, extraTodo, aliases);
    } else {
      const allS = xaUmacAllSymsLoop([tail(tail(tail(mf)))], null);
      const r = xaXaoCollectMgPrivSyms(allS, muid, privRaw, pubRaw, seen, privOwners, extraTodo, aliases);
      return xaXaoCollectMgPriv(tail(tmacs), mgset, privRaw, pubRaw, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r));
    }
  }
}

/** Collect both public and private forwarding aliases needed by macro-generating macros. */
export function xaXaoCollectMgAliases(tmacs: unknown, mgset: unknown, privRaw: unknown, pubRaw: unknown): unknown {
  const pr = xaXaoCollectMgPub(tmacs, mgset, pubRaw, null, null, null);
  return xaXaoCollectMgPriv(tmacs, mgset, privRaw, pubRaw, nth(0n, pr), null, nth(1n, pr), nth(2n, pr));
}

/** Wrap unit-tagged prelude forms as `(xao-pre-item uid form)` records for per-unit filtering. */
export function xaXaoWrapPreItems(tforms: unknown, acc: unknown): unknown {
  if ((tforms === null)) {
    return reverse(acc);
  } else {
    const it = head(tforms);
    return xaXaoWrapPreItems(tail(tforms), cons([sym("xao-pre-item"), head(it), tail(it)], acc));
  }
}

/** Build an AVL set of lowercase macro names from unit-tagged macro records. */
export function xaXaoMacNamesSet(tmacs: unknown, acc: unknown): unknown {
  if ((tmacs === null)) {
    return acc;
  } else {
    const mnm = stringDowncase(al_str(nth(1n, tail(head(tmacs)))));
    return xaXaoMacNamesSet(tail(tmacs), xaAvlPut(mnm, true, acc));
  }
}

/** Recover the original unmangled function name from a `__xam_p<uid>_<name>` prelude helper symbol. */
export function xaXaoMangledOrigName(s: unknown): unknown {
  const low = stringDowncase(s);
  const n = al_len(low);
  if (al_truthy(xaUmacXamPreP(low))) {
    const us = stringFind(low, "_", 7n);
    if (((us > 7n) && ((us + 1n) < n))) {
      return al_sub(low, (us + 1n), n);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Build `xao-pre-alias` stubs so unmangled public helper names remain callable in macro-expanded code across units. */
export function xaXaoCollectPubAliases(helpers: unknown, pubRaw: unknown, seen: unknown, acc: unknown): unknown {
  if ((helpers === null)) {
    return cons(seen, reverse(acc));
  } else {
    const it = head(helpers);
    const hf = tail(it);
    if (al_truthy(xaXaoIsMangledHelperP(hf))) {
      const onm = xaXaoMangledOrigName(al_str(xaDefHdrName(nth(1n, hf))));
      if (((onm === null) || (!(xaAvlGet(onm, seen) === null)))) {
        return xaXaoCollectPubAliases(tail(helpers), pubRaw, seen, acc);
      } else {
        const hit = xaAvlGet(onm, pubRaw);
        if (((hit === null) || (!(al_equal(nth(0n, tail(hit)), head(it)))))) {
          return xaXaoCollectPubAliases(tail(helpers), pubRaw, seen, acc);
        } else {
          const info = tail(hit);
          const huid = nth(0n, info);
          const ps = xaXaoParamNamesOnly(nth(2n, info), null);
          const pargs = xaXaoParamArgsOnly(nth(2n, info), null);
          const msym = nth(3n, info);
          const fdef = [sym("def"), stringToSymbol(onm), ps, xaXaoAliasCall(msym, ps, pargs)];
          const aitem = [sym("xao-pre-alias"), huid, onm, fdef];
          return xaXaoCollectPubAliases(tail(helpers), pubRaw, xaAvlPut(onm, true, seen), cons(aitem, acc));
        }
      }
    } else {
      return xaXaoCollectPubAliases(tail(helpers), pubRaw, seen, acc);
    }
  }
}

/** Encode the outer namespace as plain reader data: module flattening needs names/arities, not an AVL object. */
export function xaXaoPreTypeEntries(keys: unknown, types: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return reverse(acc);
  } else {
    const key = head(keys);
    return xaXaoPreTypeEntries(tail(keys), types, cons([key, tail(xaAvlGet(key, types))], acc));
  }
}

/** Include the outer type and module headers in the prelude so consumers use the same struct field syntax and cross-unit imports as prelude extraction. */
/** @caps !jit */
export function xaXaoMacroPrelude(units: unknown): unknown {
  const outerTypes = xaXaoPrescanTypes(units, null);
  const outerMods = xaXaoPrescanMods(units, null, null);
  const items0 = xaXaoMacroPreludeWithTypes(units, outerTypes, outerMods);
  const items1 = (
    (al_truthy(items0) && al_truthy(outerMods))
      ? cons([sym("xao-pre-mods"), xaXaoModMetasToEntries(outerMods, null)], items0)
      : items0
  );
  if ((al_truthy(items1) && al_truthy(outerTypes))) {
    return cons(
      [sym("xao-pre-types"), xaXaoPreTypeEntries(xaAvlKeysStk([outerTypes], null), outerTypes, null)],
      items1
    );
  } else {
    return items1;
  }
}

/**
 * Build the shared cross-unit macro prelude (`xao-pre-item`/`xao-pre-alias` records) for incremental multi-file XAO builds,
 * including cross-unit pure helpers called by module-private `defmacro`s.
 */
/** @caps !jit */
export function xaXaoMacroPreludeWithTypes(units: unknown, outerTypes: unknown, outerMods: unknown): unknown {
  const p1 = xaXaoPass1Units(units, 0n, null, null, outerTypes, outerMods);
  const pubRmap = head(p1);
  const uinfos = tail(p1);
  const p2 = xaXaoPass2Units(uinfos, pubRmap, null, null, null, null, cons(null, null), null);
  const tmacs0 = nth(0n, p2);
  const hmap = nth(1n, p2);
  const tmap = nth(2n, p2);
  const rawPair = nth(3n, p2);
  const privRaw = head(rawPair);
  const pubRaw = tail(rawPair);
  const rmaps = nth(4n, p2);
  const mmap0 = xaXaoIndexMacMap(tmacs0, null);
  const privExtH = xaXaoCollectPrivExtHelpers(uinfos, rmaps, hmap, tmap, mmap0, null, null);
  if (((tmacs0 === null) && (privExtH === null))) {
    return null;
  } else {
    const todo0 = xaXaoSeedMacSyms(tmacs0, hmap, tmap, null);
    const helpers0a = head(xaXaoReachAllExt(todo0, hmap, tmap, mmap0, cons(null, null), cons(null, null), null, null, null, pubRmap));
    const helpers0 = (
      (privExtH === null)
        ? helpers0a
        : tail(xaXaoDedupTaggedHelpers(xaAppendFast(helpers0a, privExtH), null, null))
    );
    const mgset = xaXaoMacgenSet(tmacs0, null);
    if ((mgset === null)) {
      const pal = xaXaoCollectPubAliases(helpers0, pubRaw, null, null);
      const items = xaXaoWrapPreItems(xaAppendFast(helpers0, tmacs0), null);
      return xaAppendFast(items, tail(pal));
    } else {
      const alr = xaXaoCollectMgAliases(tmacs0, mgset, privRaw, pubRaw);
      const alTodo = head(alr);
      const mgAliases = tail(alr);
      const baseForms = xaAppendFast(xaXaoStripTags(helpers0, null), xaXaoStripTags(tmacs0, null));
      const mset0 = xaXaoMacNamesSet(tmacs0, null);
      const extraTmacs = xaXaoHarvestMacgenUnits(uinfos, mgset, baseForms, mset0, rmaps, mset0, null);
      const tmacs1 = ((extraTmacs === null) ? tmacs0 : xaAppendFast(tmacs0, reverse(extraTmacs)));
      const mmap1 = xaXaoIndexMacMap(tmacs1, null);
      const todo1 = xaRevPrepend(alTodo, xaXaoSeedMacSyms(tmacs1, hmap, tmap, null));
      const helpers1a = head(xaXaoReachAllExt(todo1, hmap, tmap, mmap1, cons(null, null), cons(null, null), null, null, null, pubRmap));
      const helpers1 = (
        (privExtH === null)
          ? helpers1a
          : tail(xaXaoDedupTaggedHelpers(xaAppendFast(helpers1a, privExtH), null, null))
      );
      const mgSeen = xaXaoAliasNamesSet(mgAliases, null);
      const pal = xaXaoCollectPubAliases(helpers1, pubRaw, mgSeen, null);
      const items = xaXaoWrapPreItems(xaAppendFast(helpers1, tmacs1), null);
      return xaAppendFast(items, xaAppendFast(mgAliases, tail(pal)));
    }
  }
}

/** Validate that every entry in `srcs` is a string and count the list length before parallel parsing. */
export function xaXaoCheckUnitSrcs(srcs: unknown, n: unknown): unknown {
  if ((srcs === null)) {
    return n;
  } else if ((pairp(srcs) === null)) {
    throw new Error("Malformed XAO unit source entry");
  } else if ((stringp(head(srcs)) === null)) {
    throw new Error("Malformed XAO unit source entry");
  } else {
    return xaXaoCheckUnitSrcs(tail(srcs), al_wrap((n + 1n)));
  }
}

/** Worker parsing one XAO unit source string, returning sentinel `'__xa_deep_unit` when AST nesting exceeds safe IPC depth 200. */
export function xaXaoParseUnitWorker(s: unknown): unknown {
  const parsed = xaStdParseLisp(s);
  if (al_truthy(xaAstExceedsDepthP(parsed, 200n))) {
    return sym("__xa_deep_unit");
  } else {
    return parsed;
  }
}

/** Reconstruct parsed unit list from worker results, sequentially re-parsing any unit flagged `'__xa_deep_unit` on the main thread. */
export function xaXaoVecToListRev(v: unknown, srcv: unknown, i: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    const it = al_at(v, i);
    const val = (al_eq(it, sym("__xa_deep_unit")) ? xaStdParseLisp(al_at(srcv, i)) : it);
    return xaXaoVecToListRev(v, srcv, al_wrap((i - 1n)), cons(val, acc));
  }
}

/** Parse a list of unit source strings into S-expression lists for `xa-xao-macro-prelude-srcs`, using `pmap-vec` for >=4 units. */
export function xaXaoParseUnitSrcs(srcs: unknown, acc: unknown): unknown {
  if (((acc === null) && pairp(srcs))) {
    const n = xaXaoCheckUnitSrcs(srcs, 0n);
    if ((n >= 4n)) {
      const srcv = xaAirListToVec(srcs);
      const pv = pmapVec(xaXaoParseUnitWorker, srcv);
      return xaXaoVecToListRev(pv, srcv, al_wrap((al_len(pv) - 1n)), null);
    } else {
      return xaXaoParseUnitSrcsSeq(srcs, null);
    }
  } else {
    return xaXaoParseUnitSrcsSeq(srcs, acc);
  }
}

/** Sequential fallback parsing unit source strings into S-expression lists. */
export function xaXaoParseUnitSrcsSeq(srcs: unknown, acc: unknown): unknown {
  if ((srcs === null)) {
    return reverse(acc);
  } else if ((pairp(srcs) === null)) {
    throw new Error("Malformed XAO unit source entry");
  } else {
    const s = head(srcs);
    if ((stringp(s) === null)) {
      throw new Error("Malformed XAO unit source entry");
    } else {
      return xaXaoParseUnitSrcsSeq(tail(srcs), cons(xaStdParseLisp(s), acc));
    }
  }
}

/** Convenience entrypoint building the cross-unit XAO macro prelude directly from raw source strings. */
/** @caps !jit */
export function xaXaoMacroPreludeSrcs(unitSrcs: unknown): unknown {
  return xaXaoMacroPrelude(xaXaoParseUnitSrcs(unitSrcs, null));
}

/** Build an AVL set of original function names covered by a list of `xao-pre-alias` items. */
export function xaXaoAliasNamesSet(aliases: unknown, acc: unknown): unknown {
  if ((aliases === null)) {
    return acc;
  } else {
    return xaXaoAliasNamesSet(tail(aliases), xaAvlPut(nth(2n, head(aliases)), true, acc));
  }
}

/** Slice a combined prelude+unit form list to return only the expanded forms following `__xa_xao_unit_sep__`. */
export function xaXaoAfterSep(forms: unknown): unknown {
  if ((forms === null)) {
    throw new Error("Internal error: XAO macro unit separator missing");
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "__xa_xao_unit_sep__"))) {
      return tail(forms);
    } else {
      return xaXaoAfterSep(tail(forms));
    }
  }
}

/** Collect all function, struct-op, and data-op names locally defined in a unit to avoid colliding with prelude aliases. */
export function xaXaoUnitFnNames(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) && al_truthy(xaProperListP(f)) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        (!(xaDefHdrName(nth(1n, f)) === null)))) {
        return xaXaoUnitFnNames(tail(forms), xaAvlPut(stringDowncase(al_str(xaDefHdrName(nth(1n, f)))), true, acc));
      } else if (((al_equal(hn, "struct") || al_equal(hn, "defstruct")) &&
        (symbolp(nth(1n, f)) || (pairp(nth(1n, f)) && symbolp(head(nth(1n, f))))))) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Struct error");
        const sn = nth(0n, hinfo);
        const tpset = xaStrListToAvl(nth(2n, hinfo), null);
        const fields = xaMacStructFieldsInWith(f, null, tpset);
        const __th_1 = xaAvlPut(("make-" + sn), true, xaAvlPut((sn + "-p"), true, acc));
        const __th_2 = xaUmacAddStructOps(sn, fields, true, __th_1);
        return xaXaoUnitFnNames(tail(forms), __th_2);
      } else if ((al_equal(hn, "data") &&
        (xaListLen(f) >= 3n) &&
        (symbolp(nth(1n, f)) || (pairp(nth(1n, f)) && symbolp(head(nth(1n, f))))))) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Data error");
        const tn = nth(0n, hinfo);
        const __th_1 = acc;
        const __th_2 = xaAvlPut((tn + "-p"), true, __th_1);
        const __th_3 = xaUmacAddDataOps(tail(tail(f)), true, __th_2);
        return xaXaoUnitFnNames(tail(forms), __th_3);
      } else {
        return xaXaoUnitFnNames(tail(forms), acc);
      }
    } else {
      return xaXaoUnitFnNames(tail(forms), acc);
    }
  }
}

/** Check whether a form is a mangled `(def __xam_p<uid>_<name> ...)` prelude helper definition. */
export function xaXaoIsMangledHelperP(f: unknown): unknown {
  const fn = (
    (pairp(f) &&
      symbolp(head(f)) &&
      pairp(tail(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "def"))
      ? xaDefHdrName(nth(1n, f))
      : null
  );
  return ((!(fn === null)) ? xaUmacXamPreP(al_str(fn)) : null);
}

/** Filter cross-unit prelude items for a specific unit, dropping its own non-mangled items and any shadowed aliases. */
export function xaXaoExtractOtherPrelude(pitems: unknown, uidStr: unknown, ufnNames: unknown, acc: unknown): unknown {
  if ((pitems === null)) {
    return reverse(acc);
  } else {
    const it = head(pitems);
    if ((pairp(it) && al_truthy(xaProperListP(it)) && symbolp(head(it)))) {
      const tag = stringDowncase(al_str(head(it)));
      if ((al_equal(tag, "xao-pre-item") && al_equal(xaListLen(it), 3n))) {
        const form = nth(2n, it);
        if ((al_equal(al_str(nth(1n, it)), uidStr) && (xaXaoIsMangledHelperP(form) === null))) {
          return xaXaoExtractOtherPrelude(tail(pitems), uidStr, ufnNames, acc);
        } else {
          return xaXaoExtractOtherPrelude(tail(pitems), uidStr, ufnNames, cons(form, acc));
        }
      } else if ((al_equal(tag, "xao-pre-alias") && al_equal(xaListLen(it), 4n))) {
        if ((al_equal(al_str(nth(1n, it)), uidStr) ||
          (!(xaAvlGet(stringDowncase(al_str(nth(2n, it))), ufnNames) === null)))) {
          return xaXaoExtractOtherPrelude(tail(pitems), uidStr, ufnNames, acc);
        } else {
          return xaXaoExtractOtherPrelude(tail(pitems), uidStr, ufnNames, cons(nth(3n, it), acc));
        }
      } else {
        throw new Error("Malformed XAO macro prelude item");
      }
    } else {
      throw new Error("Malformed XAO macro prelude item");
    }
  }
}

/** Decode only well-formed (name arity) headers before the macro pass uses them for field disambiguation. */
export function xaXaoReadPreTypes(entries: unknown, acc: unknown): unknown {
  if ((entries === null)) {
    return acc;
  } else if ((!pairp(entries))) {
    throw new Error("Malformed XAO macro prelude type headers");
  } else {
    const e = head(entries);
    if ((pairp(e) &&
      stringp(head(e)) &&
      pairp(tail(e)) &&
      (tail(tail(e)) === null) &&
      numberp(nth(1n, e)) &&
      al_truthy(xaFixnumFits(nth(1n, e))) &&
      (nth(1n, e) >= 0n))) {
      return xaXaoReadPreTypes(tail(entries), xaAvlPut(stringDowncase(head(e)), nth(1n, e), acc));
    } else {
      throw new Error("Malformed XAO macro prelude type header");
    }
  }
}

/** Decode validated `(mname exps typs nullaries macs)` entries from `xao-pre-mods` back into `__xa_mod_meta` records. */
export function xaXaoReadPreMods(entries: unknown, acc: unknown): unknown {
  if ((entries === null)) {
    return reverse(acc);
  } else if ((!pairp(entries))) {
    throw new Error("Malformed XAO macro prelude module headers");
  } else {
    const m = cons(sym("__xa_mod_meta"), head(entries));
    if (al_truthy(xaModValidMetaP(m))) {
      return xaXaoReadPreMods(tail(entries), cons(m, acc));
    } else {
      throw new Error("Malformed XAO macro prelude module header");
    }
  }
}

/**
 * Expand all macros in one XAO compilation unit against the shared cross-unit macro prelude, checking per-wave and
 * post-wave trait collisions against all active macros and unqualified imports; returns `(forms mac-names imp-names)`.
 */
/** @caps !jit */
export function xaXaoExpandUnitCore(unitForms: unknown, preludeItems: unknown, unitIdxStr: unknown): unknown {
  const uforms = xaNormVecLits(unitForms);
  const prelude = xaNormVecLits(preludeItems);
  const _chk1 = xaCheckNoInternalSymsOnly(uforms);
  const _chk2 = xaCheckNoInternalSymsOnly(prelude);
  const hasTypes = (
    pairp(prelude) &&
    (pairp(head(prelude)) && al_equal(head(head(prelude)), sym("xao-pre-types")))
  );
  const _thdr = (
    (al_truthy(hasTypes) && (!(pairp(tail(head(prelude))) && (tail(tail(head(prelude))) === null))))
      ? (() => { throw new Error("Malformed XAO macro prelude type headers"); })()
      : true
  );
  const outerTypes = (al_truthy(hasTypes) ? xaXaoReadPreTypes(nth(1n, head(prelude)), null) : null);
  const pitems0 = (al_truthy(hasTypes) ? tail(prelude) : prelude);
  const hasMods = (pairp(pitems0) && (pairp(head(pitems0)) && al_equal(head(head(pitems0)), sym("xao-pre-mods"))));
  const _mhdr = (
    (al_truthy(hasMods) && (!(pairp(tail(head(pitems0))) && (tail(tail(head(pitems0))) === null))))
      ? (() => { throw new Error("Malformed XAO macro prelude module headers"); })()
      : true
  );
  const outerMods = (al_truthy(hasMods) ? xaXaoReadPreMods(nth(1n, head(pitems0)), null) : null);
  const pitems = (al_truthy(hasMods) ? tail(pitems0) : pitems0);
  const _chk3 = xaUmacChkNoXamPreOnly(uforms);
  const _chk3b = xaUmacChkNoXamDefs(uforms);
  const _chk3p = xaUmacChkNoXamIn(pitems, true);
  const _nchk = xaModChkNestedModimp(uforms);
  const hasm = xaModHasFormsP(uforms);
  const otherMods = (
    (al_truthy(hasm) && (!(outerMods === null)))
      ? xaXaoOtherModMetas(uforms, outerMods, null)
      : null
  );
  const seedMods = ((otherMods === null) ? null : xaModIfmMods(otherMods, null));
  const mres = (
    al_truthy(hasm)
      ? xaExpandModulesWithModsExt(uforms, outerTypes, seedMods, null, null)
      : cons(uforms, null)
  );
  const umforms = head(mres);
  const topUnqual = tail(mres);
  const impNames = ((topUnqual === null) ? null : xaAvlKeysStk([topUnqual], null));
  const umchk = (al_truthy(hasm) ? xaModEnforcePrivs(umforms) : umforms);
  const ufnNames = xaXaoUnitFnNames(umchk, null);
  const otherP = xaXaoExtractOtherPrelude(pitems, unitIdxStr, ufnNames, null);
  const pcol = xaUmacCollectMacros(otherP, null, null);
  const pmset = head(pcol);
  if (((xaUmacHasDefmacroP(uforms) === null) &&
    (hasm === null) &&
    (xaUmacMentionsAny(uforms, pmset) === null))) {
    return [uforms, null, null, null, null];
  } else {
    const _clash0 = xaUmacChkFnMacroClash(umforms, xaUmacTopMacroNames(umforms, null));
    const startId = (xaUmacMaxMgLoop([otherP, umforms], 0n) + 1n);
    const combined = xaAppendFast(otherP, cons([sym("__xa_xao_unit_sep__")], umforms));
    const res = xaUmacRunPassCore(combined, startId, 0n, true, null, xaUmacTotalFuel(), null, null, topUnqual);
    if ((head(res) === null)) {
      throw new Error(("Macro expansion error: " + tail(res)));
    } else {
      const uout0 = xaXaoAfterSep(nth(0n, tail(res)));
      const hset = nth(1n, tail(res));
      const seenUnit = nth(2n, tail(res));
      const macNames = ((seenUnit === null) ? null : xaAvlKeysStk([seenUnit], null));
      const uout1 = (al_truthy(hasm) ? xaModEnforcePrivs(xaMhStrip(uout0)) : uout0);
      const _chk4 = xaCheckNoInternalOps(uout1);
      return [
        xaUmacPruneDeadHelpers(uout1, hset),
        macNames,
        impNames,
        xaUmacOutPrivmap(hasm, uout0),
        (al_truthy(hasm) ? head(xaModUnitIface(uforms, otherMods)) : null)
      ];
    }
  }
}

/**
 * Add `"@t:<sym>"` tags for every symbol in `syms` that is not a unit-local helper or type, constructors named like a
 * special form, builtin type or local macro included, so slicing takes the full prelude whenever a sibling defines it.
 * A unit-local `type` alias declares no constructor, so its name still records `"@c:<sym>"` for a sibling constructor.
 */
export function xaXaoPutTypeExtSyms(syms: unknown, hmap: unknown, tmap: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return acc;
  } else {
    const nm = head(syms);
    const thit = xaAvlGet(nm, tmap);
    const tag = ((!(xaAvlGet(nm, hmap) === null)) ? null : ((thit === null) ? ("@t:" + nm) : (al_truthy(xaXaoAliasHitP(thit)) ? ("@c:" + nm) : null)));
    return xaXaoPutTypeExtSyms(tail(syms), hmap, tmap, ((tag === null) ? acc : xaAvlPut(tag, true, acc)));
  }
}

/** True when a unit-local `tmap` hit is a `type` alias (no generated constructor or predicate that could clash at link). */
export function xaXaoAliasHitP(hit: unknown): unknown {
  return (
    pairp(hit) &&
    (
      pairp(tail(hit)) &&
      (
        pairp(tail(tail(hit))) &&
        (
          symbolp(head(tail(tail(hit)))) &&
          al_equal(stringDowncase(al_str(head(tail(tail(hit))))), "type")
        )
      )
    )
  );
}

/** Collect `"@t:<sym>"` tags over every symbol in exported macro bodies for cross-unit ADT/type fallback matching. */
export function xaXaoCollectMacTypeExtRefs(tmacs: unknown, hmap: unknown, tmap: unknown, acc: unknown): unknown {
  if ((tmacs === null)) {
    return acc;
  } else {
    const allS = xaUmacAllSymsLoop([tail(tail(tail(tail(head(tmacs)))))], null);
    return xaXaoCollectMacTypeExtRefs(tail(tmacs), hmap, tmap, xaXaoPutTypeExtSyms(allS, hmap, tmap, acc));
  }
}

/** Add `"@t:<ctor>"` and constructor-only `"@c:<ctor>"` tags for every ADT variant of a top-level `data` form. */
export function xaXaoAddDataTypeTags(vars: unknown, acc: unknown): unknown {
  if ((vars === null)) {
    return acc;
  } else {
    const v = head(vars);
    const vn = stringDowncase(al_str((pairp(v) ? head(v) : v)));
    return xaXaoAddDataTypeTags(tail(vars), xaAvlPut(("@c:" + vn), true, xaAvlPut(("@t:" + vn), true, acc)));
  }
}

/** Expand all macros in one XAO compilation unit against the shared cross-unit macro prelude and prune dead helpers. */
/** @caps !jit */
export function xaXaoExpandUnit(unitForms: unknown, preludeItems: unknown, unitIdxStr: unknown): unknown {
  return nth(0n, xaXaoExpandUnitCore(unitForms, preludeItems, unitIdxStr));
}

/** Concatenate a list or single AIR verification/lowering error into a semicolon-separated diagnostic string. */
export function xaAirDrvJoinErrs(errs: unknown, acc: unknown): unknown {
  if ((errs === null)) {
    return acc;
  } else if (pairp(errs)) {
    const hd = head(errs);
    const s = (stringp(hd) ? hd : al_str(hd));
    const nxt = (al_equal(acc, "") ? s : xaCat3(acc, "; ", s));
    return xaAirDrvJoinErrs(tail(errs), nxt);
  } else {
    const s = (stringp(errs) ? errs : al_str(errs));
    if (al_equal(acc, "")) {
      return s;
    } else {
      return xaCat3(acc, "; ", s);
    }
  }
}

/** Pick a collision-free synthetic top-level init function name (`__air_top_init[_N]`) not present in `funs`. */
export function xaAirPickTopFn(funs: unknown, idx: unknown): unknown {
  const cand = ((idx === 0n) ? "__air_top_init" : ("__air_top_init_" + al_str(idx)));
  if ((xaSbGet(cand, funs) === null)) {
    return cand;
  } else {
    return xaAirPickTopFn(funs, al_wrap((idx + 1n)));
  }
}

/**
 * Pick a collision-free XAO top-level init name (`pfx`, then `pfx_N`) absent from both the module's own `funs`
 * and the external-label map, so a user def or import named like the synthetic `xa_top_<obj>` never aliases it.
 */
export function xaAirPickTopFnPfx(funs: unknown, extMap: unknown, pfx: unknown, idx: unknown): unknown {
  const cand = ((idx === 0n) ? pfx : (pfx + ("_" + al_str(idx))));
  if (((xaSbGet(cand, funs) === null) && ((extMap === null) || (xaSbGet(cand, extMap) === null)))) {
    return cand;
  } else {
    return xaAirPickTopFnPfx(funs, extMap, pfx, al_wrap((idx + 1n)));
  }
}

/** Build a map from function name to `(fn-label clo-label arity)` for AIR code generation. */
export function xaAirBuildFnLblMapLoop(names: unknown, cmod: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const fname = head(names);
    const fhit = xaSbGet(fname, xaCmodXcmfuns(cmod));
    if ((fhit === null)) {
      return xaAirBuildFnLblMapLoop(tail(names), cmod, acc);
    } else {
      const frec = tail(fhit);
      const fid = head(frec);
      const arity = nth(1n, frec);
      const flbl = xaFnLblOf(fid, fname, cmod);
      const clbl = xaCloLblOf(fid, fname, cmod);
      return xaAirBuildFnLblMapLoop(tail(names), cmod, xaSbPut(fname, [flbl, clbl, arity, fid], acc));
    }
  }
}

/** Build the complete AIR function-label map, adding the synthetic top-level init function when top-level forms exist. */
export function xaAirBuildFnLblMap(cmod: unknown, topFn: unknown): unknown {
  const m0 = xaAirBuildFnLblMapLoop(xaCmodXcmfunord(cmod), cmod, new Map());
  if ((xaCmodXcmtops(cmod) === null)) {
    return m0;
  } else {
    return xaSbPut(topFn, [("xfn_" + topFn), ("xclo_" + topFn), 0n, null], m0);
  }
}

/**
 * Gives every scanned definition missing from a function-label map (the Wave-T15 record guard predicates
 * `__xa_recg_*` the scan synthesizes, the dual-entry workers) a global label, so a parallel fused chunk never
 * mistakes one for a chunk-local lifted lambda that callers in other chunks cannot reach. An error scan is ignored.
 */
export function xaAirAddScanDefLbls(sr: unknown, lblMap: unknown): unknown {
  if (al_truthy(xaAirErrP(sr))) {
    return lblMap;
  } else {
    return xaAirAddDefLblsLoop(nth(1n, tail(sr)), nth(0n, tail(sr)), lblMap);
  }
}

/**
 * Worker of `xa-air-add-scan-def-lbls` over scanned `(name params ...)` definitions (signatures `sigs`): `xfn_<name>` /
 * `xclo_<name>`, but a dual-entry worker of an owner with function id `f` gets the lambda pair `xfn_lam_<f>` /
 * `xclo_lam_f<f>_<f>`, whose closure record (xa-air-emit-lam-clos-loop) gives backtraces and `-g` symbols the owner's
 * name wherever the chunks place it.
 */
export function xaAirAddDefLblsLoop(defs: unknown, sigs: unknown, m: unknown): unknown {
  if ((defs === null)) {
    return m;
  } else if (al_truthy(xaSbHasP(nth(0n, head(defs)), m))) {
    return xaAirAddDefLblsLoop(tail(defs), sigs, m);
  } else {
    const n = nth(0n, head(defs));
    const o = (stringp(n) ? xaAirLamOwner(n) : null);
    const oe = ((stringp(o) && al_equal(xaAirLDualTarget(xaSbGetVal(o, sigs)), n)) ? xaSbGetVal(o, m) : null);
    const f = (pairp(oe) ? xaAirLNthOrNil(oe, 3n) : null);
    const k = (numberp(f) ? al_str(f) : null);
    return xaAirAddDefLblsLoop(tail(defs), sigs, xaSbPut(
      n,
      [
        ((k === null) ? ("xfn_" + n) : ("xfn_lam_" + k)),
        ((k === null) ? ("xclo_" + n) : xaCat4("xclo_lam_f", k, "_", k)),
        xaListLen(nth(1n, head(defs))),
        null
      ],
      m
    ));
  }
}

/** Index AIR module data items by label into `(kind payload)` entries for backend data lowering. */
export function xaAirBuildDataMapLoop(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    const it = head(items);
    const lbl = nth(0n, it);
    const kind = nth(1n, it);
    const payload = nth(2n, it);
    return xaAirBuildDataMapLoop(tail(items), xaSbPut(lbl, [kind, payload], acc));
  }
}

/** Identify the six additional public stdlib result/lookup helpers retained when referenced in AIR builds. */
export function xaAirExtraPubStdP(nm: unknown): unknown {
  return (
    al_equal(nm, "map-get-or") ||
    (
      al_equal(nm, "get-or") ||
      (
        al_equal(nm, "vec-get-or") ||
        (
          al_equal(nm, "pvec-get-or") ||
          (al_equal(nm, "list-head-or") || al_equal(nm, "try-parse-lisp"))
        )
      )
    )
  );
}

/**
 * Identify embedded stdlib (`xa-std-*`, private `xa-pvec-*` locals or library entry points, or public stdlib)
 * functions vs user-defined roots.
 */
export function xaAirEmbeddedStdFnP(nm: unknown, locals: unknown): unknown {
  const n = al_len(nm);
  return (
    ((n >= 7n) && al_equal(al_sub(nm, 0n, 7n), "xa-std-"))
      ? true
      : al_or(
        ((n >= 8n) ? (al_equal(al_sub(nm, 0n, 8n), "xa-pvec-") ? xaSbGetVal(nm, locals) : null) : null),
        () => al_or(xaStdTwinNameP(nm), () => al_or(xaPubStdNameP(nm), () => xaAirExtraPubStdP(nm)))
      )
  );
}

/** Collect non-stdlib user function names as reachability roots for AIR dead-function shaking. */
export function xaAirCollectUserRoots(names: unknown, locals: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const nm = head(names);
    return xaAirCollectUserRoots(tail(names), locals, (al_truthy(xaAirEmbeddedStdFnP(nm, locals)) ? acc : cons(nm, acc)));
  }
}

/**
 * Set bit flags indicating which runtime-to-stdlib hooks (`parse-lisp`, `format-program`, `map-keys`, `eval`/`xa-jit-*`, `pvec`) a
 * symbol needs; 64 marks a direct reference to an embedded stdlib function (`xa-std-*`), which needs the stdlib embedded.
 */
export function xaAirHookMaskSym(sn0: unknown, mask: unknown): unknown {
  const sn = xaBiName(sn0);
  if (al_equal(sn, "parse-lisp")) {
    return (mask | 1n);
  } else if (al_equal(sn, "format-program")) {
    return (mask | 2n);
  } else if (al_equal(sn, "map-keys")) {
    return (mask | 4n);
  } else if ((al_equal(sn, "eval") || ((al_len(sn) >= 7n) && al_equal(al_sub(sn, 0n, 7n), "xa-jit-")))) {
    return (mask | 16n);
  } else if ((al_equal(sn, "try-parse-lisp") || al_equal(sn, "xa-std-parse-lisp-try"))) {
    return (mask | 33n);
  } else if (al_truthy(xaStdTwinNameP(sn))) {
    return (mask | 32n);
  } else if ((al_truthy(xaPubStdNameP(sn)) ||
    al_truthy(xaAirExtraPubStdP(sn)) ||
    al_equal(sn, "unquote-splicing"))) {
    return (mask | 32n);
  } else if (((al_len(sn) >= 7n) && al_equal(al_sub(sn, 0n, 7n), "xa-std-"))) {
    return (mask | 64n);
  } else {
    return mask;
  }
}

/** Walk expanded forms (including raw `#(...)` vector literals) until all requested hooks are found, caching each symbol's name-only bits in `memo`. */
export function xaAirHookMaskWalk(x: unknown, stk: unknown, mask: unknown, want: unknown, memo: unknown): unknown {
  if (((mask & want) === want)) {
    return mask;
  } else if (pairp(x)) {
    return xaAirHookMaskWalk(head(x), cons(tail(x), stk), mask, want, memo);
  } else if (vecp(x)) {
    return xaAirHookMaskWalk(xaQqVecToList(x, (al_len(x) - 1n), null), stk, mask, want, memo);
  } else {
    const hit = ((symbolp(x) && (!(x === null))) ? (memo.get(x) ?? null) : 0n);
    const bits = ((hit === null) ? xaAirHookMaskSym(al_str(x), 0n) : hit);
    if ((stk === null)) {
      return (mask | bits);
    } else {
      return xaAirHookMaskWalk(head(stk), tail(stk), (mask | bits), want, ((hit === null) ? mapPut(memo, x, bits) : memo));
    }
  }
}

/** Scan just the hooks this backend can use; explicit stdlib definitions make the scan unnecessary. */
export function xaAirNeededHookMask(forms: unknown, noStdHooksP: unknown, hasUserStd: unknown): unknown {
  if (al_truthy(hasUserStd)) {
    return 0n;
  } else {
    return xaAirHookMaskWalk(forms, null, 0n, (al_truthy(noStdHooksP) ? 96n : 117n), new Map());
  }
}

/**
 * Walks forms (including raw `#(...)` vectors before normalization) for a reference to `apply`, the only head
 * whose variadic lowering can emit a runtime proper-list guard; quasiquoted vector templates evaluate unquoted
 * elements, so raw vectors are searched too.
 */
export function xaAirHasApplyLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (al_eq(e, sym("apply"))) {
      return true;
    } else if (pairp(e)) {
      return xaAirHasApplyLoop(cons(head(e), cons(tail(e), rem)));
    } else if (vecp(e)) {
      return xaAirHasApplyLoop(cons(xaQqVecToList(e, (al_len(e) - 1n), null), rem));
    } else {
      return xaAirHasApplyLoop(rem);
    }
  }
}

/**
 * True when a program can make the variadic lowering emit its runtime proper-list guard, which calls the
 * embedded `xa-std-proper-list-p`: that happens only for an `apply` whose callee is a `&rest` function or
 * lambda, so a program carrying both a `&rest` marker and an `apply` has to keep the prelude alive.
 */
export function xaAirRestApplyPlpP(forms: unknown): unknown {
  return (al_truthy(xaRstlHasRestLoop([forms])) ? xaAirHasApplyLoop([forms]) : null);
}

/** Derive the minimal list of embedded stdlib root functions to keep alive during AIR tree-shaking. */
export function xaAirStdRoots(noStdHooksP: unknown, mask: unknown, tfn: unknown): unknown {
  const r0 = (((!(tfn === null)) && (al_len(tfn) > 0n)) ? ["xa-std-json-str"] : null);
  const r1 = (
    ((noStdHooksP === null) && ((!((mask & 4n) === 0n)) || (!((mask & 16n) === 0n))))
      ? cons("xa-std-sort-keys", r0)
      : r0
  );
  const r2 = ((noStdHooksP === null) ? cons("xa-std-format-program", r1) : r1);
  const r3 = (
    ((noStdHooksP === null) && ((!((mask & 1n) === 0n)) || (!((mask & 16n) === 0n))))
      ? cons("xa-std-parse-lisp", r2)
      : r2
  );
  const r4 = ((noStdHooksP === null) ? cons("xa-std-f64-parse", cons("xa-std-format-sexp", r3)) : r3);
  if ((!((mask & 32n) === 0n))) {
    return cons(
      "pvec-empty",
      cons(
        "pvecp",
        cons(
          "pvec-len",
          cons(
            "pvec-ref",
            cons(
              "pvec-set",
              cons(
                "pvec-push",
                cons(
                  "map-get-or",
                  cons(
                    "get-or",
                    cons("vec-get-or", cons("pvec-get-or", cons("list-head-or", cons("try-parse-lisp", r4))))
                  )
                )
              )
            )
          )
        )
      )
    );
  } else {
    return r4;
  }
}

/** Seed and visit public roots, stopping when every definition is already proven reachable. */
export function xaAirShakeAllLoop(work: unknown, funs: unknown, vis: unknown, remaining: unknown): unknown {
  if ((al_len(vis) === remaining)) {
    return null;
  } else if ((work === null)) {
    return vis;
  } else {
    const frec = xaSbGetVal(head(work), funs);
    const res = xaRefScanLoop(nth(3n, frec), funs, vis, tail(work));
    return xaAirShakeAllLoop(tail(res), funs, head(res), remaining);
  }
}

/**
 * Use a saturated reachable set to retain the original function order without walking every public body.
 * Delegates reachability scanning to the symbol-cached `!map` BFS helper `xa-air-shake-seed2-u`.
 */
export function xaAirShakeAllStd(mod: unknown): unknown {
  const funs = xaCmodXcmfuns(mod);
  if ((funs === null)) {
    return mod;
  } else {
    const names = xaCmodXcmfunord(mod);
    const pubs = xaAppendFast(xaShakeCollectPub(names, xaCmodXcmlocals(mod), null), xaTrmImplRoots(names, null));
    const stds = [
      "xa-std-parse-lisp",
      "xa-std-format-sexp",
      "xa-std-format-program",
      "xa-std-sort-keys",
      "xa-std-f64-parse"
    ];
    const tfn = xaCmodTraceFn(mod);
    const roots = (((!(tfn === null)) && (al_len(tfn) > 0n)) ? cons("xa-std-json-str", stds) : stds);
    const vis = xaAirShakeSeed2U(roots, pubs, xaCmodXcmtops(mod), funs, new Map(), null, al_len(funs));
    if ((vis === null)) {
      return mod;
    } else {
      const kept = xaShakeFilterOrd(names, vis, null);
      const v = tail(tail(tail(mod)));
      return xaCmodWithV(mod, mapPut(v, 1n, kept));
    }
  }
}

/**
 * Root user exports and implicit trait dispatch, but not compiler-injected stdlib helpers merely because
 * their definitions are public. A user override of a public stdlib name remains a normal export.
 */
export function xaAirShakePubRoots(names: unknown, locals: unknown, st: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const nm = head(names);
    const localP = xaSbGetVal(nm, locals);
    const keep = al_or(
      xaTrmImplFnP(nm),
      () => (
        (localP === null)
          ? (
            (!(al_truthy(xaAirEmbeddedStdFnP(nm, locals))))
              ? true
              : (al_truthy(xaPubStdNameP(nm)) ? xaSbGetVal((" ?user_std:" + nm), st) : null)
          )
          : null
      )
    );
    return xaAirShakePubRoots(tail(names), locals, st, (al_truthy(keep) ? cons(nm, acc) : acc));
  }
}

/**
 * Tree-shake a scanned module for AIR compilation, retaining user roots (or explicit exports) plus required
 * stdlib hook roots, and every lowered Wave-T9C impl method the unit defines.
 */
export function xaAirShakeMod(mod: unknown, force_2: unknown, stdRoots: unknown, keepAllStdP: unknown): unknown {
  const mod1 = xaTrmKeepImpls(mod);
  if (al_truthy(keepAllStdP)) {
    if ((al_truthy(force_2) && (xaCmodXcmexports(mod1) === null) && (!(xaCmodXcmfuns(mod1) === null)))) {
      return xaAirShakeAllStd(mod1);
    } else {
      return xaShakeModOpts(mod1, force_2, true);
    }
  } else {
    const exps = xaCmodXcmexports(mod1);
    if (((exps === null) && (force_2 === null))) {
      return xaAirShakeFinishU(mod1, xaAirCollectUserRoots(xaCmodXcmfunord(mod1), xaCmodXcmlocals(mod1), null), stdRoots);
    } else if ((exps === null)) {
      const tt = xaCmodTyptbl(mod1);
      const st = ((tt === null) ? null : head(tail(tt)));
      const pubs = xaAirShakePubRoots(xaCmodXcmfunord(mod1), xaCmodXcmlocals(mod1), st, null);
      return xaAirShakeFinishU(mod1, pubs, stdRoots);
    } else {
      return xaAirShakeFinishU(mod1, exps, stdRoots);
    }
  }
}

/**
 * Collect, in source order, user functions missing from the retained subsequence. A user override of a
 * prelude name is still user code and must go through the same dead-definition checking.
 */
export function xaAirDroppedUserFns(names: unknown, kept: unknown, locals: unknown, st: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else if ((pairp(kept) && al_equal(head(names), head(kept)))) {
    return xaAirDroppedUserFns(tail(names), tail(kept), locals, st, acc);
  } else if ((al_truthy(xaAirEmbeddedStdFnP(head(names), locals)) &&
    (!(al_truthy(xaSbGetVal((" ?user_std:" + head(names)), st)))))) {
    return xaAirDroppedUserFns(tail(names), kept, locals, st, acc);
  } else {
    return xaAirDroppedUserFns(tail(names), kept, locals, st, cons(head(names), acc));
  }
}

/**
 * Check user defs the reachability shake dropped (`-O1` name/arity checks, static types, `--strict-types`) like
 * `--no-shake` and `--jit-aln`; an explicit `(export ...)` list drops unexported defs in every mode, so it is skipped.
 * The type pass also covers every function the dropped defs reach (in source order), so their callees' inferred
 * results and body-proven bottom slots (`" ?bot:<fn>"`) match the whole-module pass: without them `(Ok "x")` left
 * its error slot `any`, which no effect-annotated function type admits.
 */
/** @caps !try */
export function xaAirCheckDroppedUserFns(mod1u: unknown, mod1s: unknown): unknown {
  const names = xaCmodXcmfunord(mod1u);
  const kept = xaCmodXcmfunord(mod1s);
  if ((al_eq(names, kept) || (!(xaCmodXcmexports(mod1u) === null)))) {
    return true;
  } else {
    const tt = xaCmodTyptbl(mod1u);
    const st = ((tt === null) ? null : head(tail(tt)));
    const dead = xaAirDroppedUserFns(names, kept, xaCmodXcmlocals(mod1u), st, null);
    if ((dead === null)) {
      return true;
    } else {
      const funs = xaCmodXcmfuns(mod1u);
      const _pre = xaO2PreCheckDefunsWith(dead, funs, xaCmodXcmglobs(mod1u), null, new Map());
      const seed = xaShakeSeedNames(dead, funs, null, null);
      const reach = xaShakeFilterOrd(names, xaShakeBfsLoop(tail(seed), funs, head(seed)), null);
      const v = tail(tail(tail(mod1u)));
      const rmod = xaCmodWithV(mod1u, mapPut(mapPut(v, 1n, reach), 4n, null));
      const r = xaTry(
        (() => {
          return xaInferTypesModChkSubset(rmod, dead);
        })
      );
      if ((al_equal(al_at(r, 0n), sym("ok")) && (!(al_at(r, 1n) === null)))) {
        return true;
      } else {
        const _ty = xaInferTypesModOpts(rmod, true, null);
        return true;
      }
    }
  }
}

/** Typecheck mode from process argv: `nil`, `t` (`--no-typecheck`) or `'strict` (`--strict-types`), rejecting both. */
/** @caps (!io !try) */
export function xaAirCliTcMode(): unknown {
  const noTc = xaCliNoTypecheckP();
  const strictTc = xaCliStrictTypesP();
  if ((al_truthy(noTc) && al_truthy(strictTc))) {
    throw new Error("CLI error: --strict-types cannot be combined with --no-typecheck");
  } else if (al_truthy(noTc)) {
    return true;
  } else if (al_truthy(strictTc)) {
    return sym("strict");
  } else {
    return null;
  }
}

/** Run the shared frontend (macro expand, conditional stdlib embed, scan, uniqueness/caps, shake, `-O2` precheck/transforms, types) for AIR. */
/** @caps (!jit !io !try) */
export function xaAirPrepCmodOpts(forms: unknown, capsStr: unknown, shk: unknown, prof: unknown, pure: unknown, o2: unknown, contracts: unknown, traceFn: unknown, noStdHooksP: unknown): unknown {
  return xaXaoCmodFpContract(xaAirPrepCmodTc(forms, capsStr, shk, prof, pure, o2, contracts, traceFn, noStdHooksP, xaAirCliTcMode(), null));
}

/**
 * `xa-air-prep-cmod-opts` with an explicit typecheck mode (`nil`, `t` for `--no-typecheck`, or `'strict` for `--strict-types`)
 * instead of reading process argv (so it needs no `!io`), and a non-nil `pre-p` for pre-macro-expanded forms: `t`, or
 * the module privacy map their expansion enforced (`xa-expand-user-macros-try`).
 */
/** @caps (!jit !try) */
export function xaAirPrepCmodTc(forms: unknown, capsStr: unknown, shk: unknown, prof: unknown, pure: unknown, o2: unknown, contracts: unknown, traceFn: unknown, noStdHooksP: unknown, tcMode: unknown, preP: unknown): unknown {
  return xaAirPrepCmodCore(forms, capsStr, shk, prof, pure, o2, contracts, traceFn, noStdHooksP, tcMode, preP, null, null);
}

/**
 * AIR frontend preparation shared by every x86-64 / AArch64 build; `allow-stash` admits the host actor stash ops
 * (`__xa_recv_stash_take` / `__xa_recv_stash_put`) for the trusted `tools/xa_eval_ext.aln` evaluator build only;
 * `mt-opts` (xa-mt-opts-mk, or nil for a stock static ELF64) selects a multi-target object build.
 */
/** @caps (!jit !try) */
export function xaAirPrepCmodCore(forms: unknown, capsStr: unknown, shk: unknown, prof: unknown, pure: unknown, o2: unknown, contracts: unknown, traceFn: unknown, noStdHooksP: unknown, tcMode: unknown, preP: unknown, allowStash: unknown, mtOpts: unknown): unknown {
  const hd = xaAirPrepCmodHead(forms, capsStr, shk, prof, pure, o2, contracts, traceFn, noStdHooksP, tcMode, preP, allowStash, mtOpts);
  return xaAirPrepCmodCanonTail(al_at(hd, 0n), al_at(hd, 1n), o2);
}

/**
 * Canonical frontend after `xa-air-prep-cmod-head`: the `-O2` declared-type precheck, then `-O2` precheck/transforms and
 * the final type pass with every check inline, in sequential order. Besides `xa-air-prep-cmod-core`, it is the fallback
 * that gives `xa-compile-air-m4b-elf-full-prof` its canonical errors.
 */
/** @caps (!jit !try) */
export function xaAirPrepCmodCanonTail(mod1c: unknown, mres0: unknown, o2: unknown): unknown {
  const prety = (al_truthy(o2) ? xaO2PrecheckTypesWith(mod1c, mres0) : null);
  return head(xaAirPrepCmodTail(mod1c, mres0, o2, al_bool((!(prety === null))), null));
}

/**
 * Frontend through the caps check (plus the `-O2` `mres` table), returning `#(mod1c mres0)` for `xa-air-prep-cmod-tail`;
 * the declared-type `-O2` precheck sits between the two halves so a caller may run it later. A non-nil `mt-opts` records
 * the object target (FFI validation, target capability denials) and roots export-c / ffi-callback functions like
 * `xa-air-prep-cmod-mt`.
 */
/** @caps (!jit !try) */
export function xaAirPrepCmodHead(forms: unknown, capsStr: unknown, shk: unknown, prof: unknown, pure: unknown, o2: unknown, contracts: unknown, traceFn: unknown, noStdHooksP: unknown, tcMode: unknown, preP: unknown, allowStash: unknown, mtOpts: unknown): unknown {
  const cspec = xaParseCapsSpec(capsStr);
  const tfn = ((stringp(traceFn) && (al_len(traceFn) > 0n)) ? traceFn : null);
  const cflags0 = (
    (al_truthy(contracts) || (!(cspec === null)) || (!(tfn === null)))
      ? [contracts, cspec, null, tfn]
      : null
  );
  const strictTc = al_eq(tcMode, sym("strict"));
  const noTc = (al_bool((!al_truthy(strictTc))) && al_bool((!(tcMode === null))));
  const cflags = xaCflagsWithMt(xaCflagsWithTc(cflags0, noTc, strictTc), mtOpts);
  const upm = (
    al_truthy(preP)
      ? cons(xaNtDesugarForms(forms), (al_eq(preP, true) ? null : preP))
      : xaExpandUserMacrosPm(forms, allowStash, null)
  );
  const uforms = head(upm);
  const hasUserStd = al_bool((!(xaPrepUserStdDefs(uforms, null) === null)));
  const hmask = xaAirNeededHookMask(uforms, noStdHooksP, hasUserStd);
  const needsPlp = xaAirRestApplyPlpP(uforms);
  const needEmbed = (
    (noStdHooksP === null)
      ? true
      : (
        al_truthy(hasUserStd)
          ? hasUserStd
          : (
            al_truthy(needsPlp)
              ? needsPlp
              : (al_bool((!(tfn === null))) || al_bool((!((hmask & 96n) === 0n))))
          )
      )
  );
  const pforms = xaModLocalizeGenPrivs(xaPrepFormsOpts(uforms, needEmbed, allowStash), tail(upm));
  const stdRoots0 = xaAirStdRoots(noStdHooksP, ((al_truthy(shk) && al_truthy(noStdHooksP)) ? 0n : hmask), tfn);
  const stdRoots = (al_truthy(needsPlp) ? cons("xa-std-proper-list-p", stdRoots0) : stdRoots0);
  const mod0a = xaCmodNew();
  const xcmo2 = ((al_truthy(o2) || (!(cflags === null))) ? [o2, null, null, cflags] : null);
  const mod0 = xaCmodUpd(mod0a, _prof, prof, _pure, (al_truthy(pure) ? true : true), _o2, xcmo2);
  const mod1r = xaScanTopLoopPre(pforms, mod0);
  const mod1 = xaRstlLowerCmod(mod1r);
  const mod1u = xaCheckUniqueMod(xaCheckFnCapsMod(mod1, al_bool((shk === null))));
  const mod1s = xaAirShakeMod(mod1u, shk, xaAirMtStdRoots(mtOpts, mod1, stdRoots), hasUserStd);
  const _dead = xaAirCheckDroppedUserFns(mod1u, mod1s);
  const mod1c = xaCheckCapsMod((((shk === null) || (xaCmodCaps(mod1s) === null)) ? mod1s : xaCheckFnCapsMod(mod1s, true)));
  const mres0 = (al_truthy(o2) ? xaO2MresBuild(xaCmodXcmfunord(mod1c), xaCmodXcmfuns(mod1c), null) : null);
  return [mod1c, mres0];
}

/**
 * Shake roots for a multi-target object frontend: export-c and ffi-callback functions (plus the CLI entry points for
 * non-library objects), as in `xa-air-prep-cmod-mt`; a stock build (nil mt-opts) keeps std-roots.
 */
export function xaAirMtStdRoots(mtOpts: unknown, mod: unknown, stdRoots: unknown): unknown {
  if ((mtOpts === null)) {
    return stdRoots;
  } else {
    const ffi = xaCmodFfi(mod);
    const exps = (pairp(ffi) ? tail(ffi) : null);
    const expRoots = xaObjExportFnNames(exps, null);
    const cbRoots = xaObjCbFnNames(xaFfiCollectCallbacks(mod), null);
    const entRoots = ((nth(2n, mtOpts) === null) ? ["xa-cli-main", "main"] : null);
    return xaAppendFast(entRoots, xaAppendFast(cbRoots, xaAppendFast(expRoots, stdRoots)));
  }
}

/**
 * Frontend after the `-O2` declared-type precheck (`pre-done` tells whether it ran or is deferred): `-O2` precheck and
 * transforms, then the final type pass; returns `(module . deferred-check)`, where `defer-gtyp` hands back the
 * final pass's generic checker (see `xa-infer-types-mod-core`). A deferred check has not run yet when the annotation
 * strip and later steps here raise, so only a caller that falls back to the canonical order may defer.
 */
/** @caps (!jit !try) */
export function xaAirPrepCmodTail(mod1c: unknown, mres0: unknown, o2: unknown, preDone: unknown, deferGtyp: unknown): unknown {
  const tr = xaNteStage(mod1c, mres0, o2, preDone, deferGtyp);
  return cons(xaTraceCacheRetcounts(head(tr)), tail(tr));
}

/** Standard AIR frontend preparation wrapper with stdlib hooks enabled. */
/** @caps (!jit !io !try) */
export function xaAirPrepCmod(forms: unknown, capsStr: unknown, shk: unknown, prof: unknown, pure: unknown, o2: unknown, contracts: unknown, traceFn: unknown): unknown {
  return xaAirPrepCmodOpts(forms, capsStr, shk, prof, pure, o2, contracts, traceFn, null);
}

/** Fused per-function AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L opt over a module's functions. */
export function xaAirOptHlFnsLoop(fns: unknown, dataKinds: unknown, kdCtx: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptHlFnsLoop(tail(fns), dataKinds, kdCtx, cons(
      xaAirOptLFnPre(xaAirOptKdApplyOne(xaAirH2lFnWithData(xaAirOptHFnDk(head(fns), dataKinds), dataKinds), kdCtx)),
      acc
    ));
  }
}

/** Worker inner loop running fused AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L pre-opt on one LPT bucket. */
// local
function xaAirOptHlParLoop(items: unknown, dk: unknown, kdCtx: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return cons(true, reverse(acc));
  } else {
    const it = head(items);
    const nfn = xaAirOptLFnPre(xaAirOptKdApplyOne(xaAirH2lFnWithData(xaAirOptHFnDk(tail(it), dk), dk), kdCtx));
    return xaAirOptHlParLoop(tail(items), dk, kdCtx, cons(cons(head(it), nfn), acc));
  }
}

/** Parallel worker running fused AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L opt over one LPT bucket. */
export function xaAirOptHlParChunk(task: unknown): unknown {
  const sh = tail(task);
  return xaAirOptHlParLoop(head(task), head(sh), tail(sh), null);
}

/** Build contiguous order-preserving chunks of functions paired with shared payload `shared` for `pmap-vec`. */
export function xaAirOptHlSplitLoop(fns: unknown, k: unknown, nworkers: unknown, q: unknown, r: unknown, shared: unknown, acc: unknown): unknown {
  if ((k >= nworkers)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ck = al_wrap((q + ((k < r) ? 1n : 0n)));
    const pr = xaTakeDrop(fns, ck, null);
    return xaAirOptHlSplitLoop(tail(pr), al_wrap((k + 1n)), nworkers, q, r, shared, cons(cons(head(pr), shared), acc));
  }
}

/** Flatten ordered chunk result lists back into module function order. */
export function xaAirOptHlMergeLoop(resVec: unknown, idx: unknown, n: unknown, accRev: unknown): unknown {
  if ((idx >= n)) {
    return reverse(accRev);
  } else {
    return xaAirOptHlMergeLoop(resVec, al_wrap((idx + 1n)), n, xaRevPrepend(al_at(resVec, idx), accRev));
  }
}

/**
 * True when function `fn` carries an attribute or worker name incompatible with Proven-Writable Fast Twin wrapping
 * (`raw-f64-v2`/`raw-mv` non-legacy ABIs, W13-C `wproof-body` twins, `no-tc`/`isr`/`noguard`/`abi-entry`, or profiling).
 */
export function xaAirPtwForbidAttrP(fn: unknown): unknown {
  const attrs = xaAirFnAttrs(fn);
  const fname = xaAirFnName(fn);
  return al_or(
    xaAirVHasAttrP(attrs, "raw-f64-v2"),
    () => al_or(
      xaAirVHasAttrP(attrs, "raw-mv"),
      () => al_or(
        xaAirVHasAttrP(attrs, "wproof-body"),
        () => al_or(
          xaAirVHasAttrP(attrs, "no-tc"),
          () => al_or(
            xaAirVHasAttrP(attrs, "isr"),
            () => al_or(
              xaAirVHasAttrP(attrs, "noguard"),
              () => al_or(
                xaAirVHasAttrP(attrs, "abi-entry"),
                () => al_or(
                  xaAirVHasAttrP(attrs, "prof"),
                  () => al_or(
                    xaAirVHasAttrP(attrs, "prof-id"),
                    () => al_or(
                      xaAirVHasAttrP(attrs, "prof-fid"),
                      () => al_or(xaAirVHasAttrP(attrs, "trace"), () => xaAirWproofWorkerSymP(fname))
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
 * Mask PTW-incompatible functions with a temporary `ffi-export` attribute before `xa-air-ptw-mod-pass`, returning
 * `(masked-fns . orig-map)` so name collision tables and callee pruning stay exact.
 */
// local
function xaAirPtwMaskFns(fns: unknown, acc: unknown, origs: unknown): unknown {
  if ((fns === null)) {
    return cons(reverse(acc), origs);
  } else {
    const fn = head(fns);
    const attrs = xaAirFnAttrs(fn);
    if ((al_truthy(xaAirPtwForbidAttrP(fn)) && (!(al_truthy(xaAirVHasAttrP(attrs, "ffi-export")))))) {
      const mfn = xaAirMkFn(
        xaAirFnName(fn),
        xaAirFnParams(fn),
        xaAirFnRets(fn),
        xaAirFnEffects(fn),
        xaAirFnCaps(fn),
        xaAirFnBlocks(fn),
        xaAirFnValtbl(fn),
        xaAirFnValord(fn),
        xaAirFnBlkidx(fn),
        cons("ffi-export", attrs)
      );
      return xaAirPtwMaskFns(tail(fns), cons(mfn, acc), mapPut(origs, xaAirFnName(fn), fn));
    } else {
      return xaAirPtwMaskFns(tail(fns), cons(fn, acc), origs);
    }
  }
}

/** Restore the original untouched function records for every function masked by `xa-air-ptw-mask-fns`. */
// local
function xaAirPtwUnmaskFns(fns: unknown, origs: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const orig = (origs.get(xaAirFnName(fn)) ?? null);
    return xaAirPtwUnmaskFns(tail(fns), origs, cons(((orig === null) ? fn : orig), acc));
  }
}

/**
 * Guarded entry to `xa-air-ptw-mod-pass` that keeps non-legacy ABI (`raw-f64-v2`/`raw-mv`), W13-C `wproof-body`
 * twins, and TC-free/instrumented functions untouched so synthesized `ptw_go` tailcalls never violate ABI or wproof rules.
 */
export function xaAirPtwModPassSafe(fns: unknown, modData: unknown): unknown {
  const mr = xaAirPtwMaskFns(fns, null, new Map());
  const origs = tail(mr);
  if ((al_len(origs) === 0n)) {
    return xaAirPtwModPass(fns, modData);
  } else {
    return xaAirPtwUnmaskFns(xaAirPtwModPass(head(mr), modData), origs, null);
  }
}

/** Run fused AIR-H opt -> H-to-L -> AIR-L opt across functions with configurable LPT parallel thresholds. */
export function xaAirOptHlFnsOpts(fns0: unknown, dataKinds0: unknown, modData: unknown, minN: bigint, minW: bigint): unknown {
  const wcr = xaAirWproofCertifyFnsOpt(fns0, dataKinds0);
  const fns = head(wcr);
  const dataKinds = tail(wcr);
  const kdCtx = xaAirOptKdCollectSeeds(fns, modData);
  const tg = xaAirOptParTagAll(fns, 0n, null, 0n);
  const n = nth(1n, tg);
  const tw = nth(2n, tg);
  const pre = (
    ((n < minN) || (tw < minW))
      ? xaAirOptHlFnsLoop(fns, dataKinds, kdCtx, null)
      : (() => {
        const buckets = xaAirOptParLptBuckets(nth(0n, tg), xaAirChooseNchunks(n, null));
        const tasks = xaAirOptParMkTasks(buckets, cons(dataKinds, kdCtx), null);
        const m = xaAirOptParMergeRes(pmapVec(xaAirOptHlParChunk, tasks));
        return xaAirOptParStripIdx(tail(m), null);
      })()
  );
  return xaAirPtwPostFnsData(xaAirPtwModPassSafe(pre, modData), modData);
}

/**
 * Run fused AIR-H opt -> H-to-L -> AIR-L opt across functions, using LPT `pmap-vec` for >= 24 functions and >= 200 inst weight;
 * the module-wide W13-C certifier and closed-world `mod-local` seed scan run first, before any split.
 */
export function xaAirOptHlFns(fns0: unknown, dataKinds0: unknown, modData: unknown): unknown {
  return xaAirOptHlFnsOpts(fns0, dataKinds0, modData, 24n, 200n);
}

/**
 * Run AIR-H optimization, H-to-L lowering, and AIR-L optimization (skipping opt passes when `fast-p` is set).
 * The optimizing path fuses the per-function passes and runs the interprocedural effect fixpoint once on the
 * final AIR-L functions: the intermediate H/H2L fixpoints only rewrite function effect masks, which no pass
 * before the final fixpoint reads and which the fixpoint recomputes from instructions alone.
 */
export function xaAirOptCompileHmodOpts(fastP: unknown, hmod: unknown, noInlineP: unknown): unknown {
  if (al_truthy(fastP)) {
    const hlr = xaAirH2lMod(hmod);
    if (al_truthy(xaAirErrP(hlr))) {
      throw new Error(tail(hlr));
    } else {
      return tail(hlr);
    }
  } else if ((!(pairp(hmod) && al_eq(head(hmod), sym("air-mod"))))) {
    throw new Error("xa-air-opt-h-mod: expected air-mod record");
  } else {
    const hmod1 = (al_truthy(noInlineP) ? hmod : xaAirOptHInlineMod(hmod));
    const dataKinds = xaAirH2lBuildDataKinds(xaAirModData(hmod1), new Map());
    const privP = xaAirVHasAttrP(xaAirModAttrs(hmod1), "privileged");
    const lfns = xaAirLFixEffectsOpts(xaAirOptHlFns(xaAirModFuncs(hmod1), dataKinds, xaAirModData(hmod1)), privP);
    return xaAirMkMod(xaAirModName(hmod1), xaAirModData(hmod1), lfns, xaAirModAttrs(hmod1));
  }
}

/** Optimize and lower an AIR-H module to AIR-L with inlining enabled. */
export function xaAirOptCompileHmod(fastP: unknown, hmod: unknown): unknown {
  return xaAirOptCompileHmodOpts(fastP, hmod, null);
}

/** Optimize, verify AIR-H, lower H-to-L, optimize AIR-L, and verify AIR-L (enforcing verifier checks for sandbox/caps builds). */
export function xaAirOptVerifyHmodOpts(sb: unknown, hmod: unknown, noInlineP: unknown): unknown {
  const hor = (al_truthy(sb) ? xaAirOk(hmod) : xaAirOptHModOpts(hmod, noInlineP));
  if (al_truthy(xaAirErrP(hor))) {
    throw new Error(tail(hor));
  } else {
    const hmod1 = tail(hor);
    const vr1 = xaAirVerifyMod(hmod1);
    if ((head(vr1) === null)) {
      throw new Error(xaAirDrvJoinErrs(nth(1n, vr1), ""));
    } else {
      const hlr = xaAirH2lMod(hmod1);
      if (al_truthy(xaAirErrP(hlr))) {
        throw new Error(tail(hlr));
      } else {
        const lor = (al_truthy(sb) ? hlr : xaAirOptLMod(tail(hlr)));
        if (al_truthy(xaAirErrP(lor))) {
          throw new Error(tail(lor));
        } else {
          const lmod = tail(lor);
          const vr2 = xaAirVerifyMod(lmod);
          if ((head(vr2) === null)) {
            throw new Error(xaAirDrvJoinErrs(nth(1n, vr2), ""));
          } else {
            return lmod;
          }
        }
      }
    }
  }
}

/** Optimize, lower, and verify an AIR-H module with inlining enabled. */
export function xaAirOptVerifyHmod(sb: unknown, hmod: unknown): unknown {
  return xaAirOptVerifyHmodOpts(sb, hmod, null);
}

/** Find the last index `<= i` in `s` whose byte equals `ch`, returning `-1` if absent. */
export function xaStrLastByte(s: unknown, ch: unknown, i: unknown): unknown {
  if ((i < 0n)) {
    return -1n;
  } else if (al_equal(al_at(s, i), ch)) {
    return i;
  } else {
    return xaStrLastByte(s, ch, (i - 1n));
  }
}

/** True when every byte of `s` from `i` to `n - 1` is an ASCII decimal digit (`0`..`9`). */
export function xaStrDigitsFromP(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy((() => {
    const c = al_at(s, i);
    return (al_bool((c >= 48n)) && al_bool((c <= 57n)));
  })())) {
    return xaStrDigitsFromP(s, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** Strip any trailing `__sroa_env<digits>` suffix(es) from `fname`, returning the base name. */
export function xaAirStripSroaEnv(fname: unknown): unknown {
  const n = al_len(fname);
  const us = xaStrLastByte(fname, 95n, al_wrap((n - 1n)));
  const p = al_wrap((us - 6n));
  if (((p > 0n) &&
    (al_wrap((us + 4n)) < n) &&
    al_truthy(stringEqAt(fname, p, "__sroa_env")) &&
    al_truthy(xaStrDigitsFromP(fname, al_wrap((us + 4n)), n)))) {
    return xaAirStripSroaEnv(al_sub(fname, 0n, p));
  } else {
    return fname;
  }
}

/** Extract the enclosing owner function name from a lifted-lambda symbol `__air_lam_<owner>_<id>`, or `nil`. */
export function xaAirLamOwner(fname: unknown): unknown {
  const base = xaAirStripSroaEnv(fname);
  const n = al_len(base);
  if (((n > 10n) && al_equal(al_sub(base, 0n, 10n), "__air_lam_"))) {
    const us = xaStrLastByte(base, 95n, al_wrap((n - 1n)));
    if ((us > 10n)) {
      return al_sub(base, 10n, us);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Return the integer function id for `name` in `fn-lbl-map` when it is a user function, else `nil`. */
export function xaAirLblUserFid(name: unknown, fnLblMap: unknown): unknown {
  const hit = (((name === null) || (fnLblMap === null)) ? null : xaSbGet(name, fnLblMap));
  if (((!(hit === null)) && pairp(tail(tail(tail(tail(hit))))))) {
    return nth(3n, tail(hit));
  } else {
    return null;
  }
}

/**
 * Extract the originating source function name from an AIR function's `(ipa-owner ...)` attribute or lifted-lambda
 * name, skipping `xa-air-lam-owner` stripping whenever the name is a user function in `funs`.
 */
export function xaAirFnBtOwner(afn: unknown, funs: unknown): unknown {
  const fname = xaAirFnName(afn);
  const a = xaAirVGetAttr(xaAirFnAttrs(afn), "ipa-owner");
  const io = ((pairp(a) && stringp(tail(a))) ? tail(a) : null);
  if (stringp(io)) {
    if (((!(funs === null)) && (!(xaSbGet(io, funs) === null)))) {
      return io;
    } else {
      const lo = xaAirLamOwner(io);
      if (stringp(lo)) {
        return lo;
      } else {
        return io;
      }
    }
  } else if (((!(funs === null)) && (!(xaSbGet(fname, funs) === null)))) {
    return null;
  } else {
    return xaAirLamOwner(fname);
  }
}

/** Assign `(xfn_lam_*, xclo_lam_*, arity)` entries in `fn-lbl-map` for lambda functions lifted by AIR lowering. */
export function xaAirRegLiftedLamsPfxLoop(funcs: unknown, fnLblMap: unknown, objpfx: unknown, idx: unknown): unknown {
  if ((funcs === null)) {
    return fnLblMap;
  } else {
    const afn = head(funcs);
    const fname = xaAirFnName(afn);
    if ((xaSbGet(fname, fnLblMap) === null)) {
      const a = xaAirVGetAttr(xaAirFnAttrs(afn), "ipa-owner");
      const io = ((pairp(a) && stringp(tail(a))) ? tail(a) : null);
      const ofid0 = (stringp(io) ? xaAirLblUserFid(io, fnLblMap) : null);
      const owner = ((!(ofid0 === null)) ? io : (stringp(io) ? xaAirLamOwner(io) : xaAirLamOwner(fname)));
      const ofid = ((!(ofid0 === null)) ? ofid0 : xaAirLblUserFid(owner, fnLblMap));
      const flbl = xaCat3(objpfx, "xfn_lam_", al_str(idx));
      const clbl = (
        (ofid === null)
          ? xaCat3(objpfx, "xclo_lam_t_", al_str(idx))
          : xaCat4(objpfx, "xclo_lam_f", al_str(ofid), ("_" + al_str(idx)))
      );
      const arity = xaListLen(xaAirFnParams(afn));
      return xaAirRegLiftedLamsPfxLoop(tail(funcs), xaSbPut(fname, [flbl, clbl, arity], fnLblMap), objpfx, (idx + 1n));
    } else {
      return xaAirRegLiftedLamsPfxLoop(tail(funcs), fnLblMap, objpfx, idx);
    }
  }
}

/** Register lifted AIR lambda labels with an empty object prefix. */
export function xaAirRegLiftedLamsLoop(funcs: unknown, fnLblMap: unknown, idx: unknown): unknown {
  return xaAirRegLiftedLamsPfxLoop(funcs, fnLblMap, "", idx);
}

/**
 * Emit static closure records (`xclo_lam_*`) in `.data` for lifted AIR lambda functions, and for the functions of
 * `funs` given a global lambda pair (the dual-entry workers of xa-air-add-def-lbls-loop).
 */
export function xaAirEmitLamClosLoop(funcs: unknown, fnLblMap: unknown, topFn: unknown, funs: unknown, dacc: unknown): unknown {
  if ((funcs === null)) {
    return dacc;
  } else {
    const afn = head(funcs);
    const fname = xaAirFnName(afn);
    if ((((xaSbGet(fname, funs) === null) || al_truthy(xaAirLamPairP(xaSbGetVal(fname, fnLblMap)))) &&
      (!(al_equal(fname, topFn))))) {
      const hit = xaSbGet(fname, fnLblMap);
      if ((hit === null)) {
        return xaAirEmitLamClosLoop(tail(funcs), fnLblMap, topFn, funs, dacc);
      } else {
        const spec = tail(hit);
        const flbl = nth(0n, spec);
        const clbl = nth(1n, spec);
        const arity = nth(2n, spec);
        return xaAirEmitLamClosLoop(tail(funcs), fnLblMap, topFn, funs, xaRtDataBclo(clbl, flbl, arity, dacc));
      }
    } else {
      return xaAirEmitLamClosLoop(tail(funcs), fnLblMap, topFn, funs, dacc);
    }
  }
}

/** True when label entry `e` (`(fn-label clo-label arity ...)`) carries an unprefixed lambda closure label. */
export function xaAirLamPairP(e: unknown): unknown {
  return (
    pairp(e)
      ? (
        pairp(tail(e))
          ? (
            stringp(nth(1n, e))
              ? ((al_len(nth(1n, e)) > 10n) ? stringEqAt(nth(1n, e), 0n, "xclo_lam_f") : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Append static closure records for all lifted AIR lambdas onto `cmod`'s data section. */
export function xaAirEmitLamClos(funcs: unknown, fnLblMap: unknown, topFn: unknown, cmod: unknown): unknown {
  const dacc = xaAirEmitLamClosLoop(funcs, fnLblMap, topFn, xaCmodXcmfuns(cmod), xaCmodXcmdata(cmod));
  return xaCmodUpd(cmod, _data, dacc);
}

/** Attach a `("prof-fid" fid)` attribute to an AIR function so the x86-64 AIR backend emits `--profile` counters. */
export function xaAirAttachProfFidOne(afn: unknown, funs: unknown, topFn: unknown): unknown {
  const fname = xaAirFnName(afn);
  const fhit = (al_equal(fname, topFn) ? null : xaSbGet(fname, funs));
  if ((fhit === null)) {
    return afn;
  } else {
    return xaAirMkFn(
      xaAirFnName(afn),
      xaAirFnParams(afn),
      xaAirFnRets(afn),
      xaAirFnEffects(afn),
      xaAirFnCaps(afn),
      xaAirFnBlocks(afn),
      xaAirFnValtbl(afn),
      xaAirFnValord(afn),
      xaAirFnBlkidx(afn),
      cons(["prof-fid", head(tail(fhit))], xaAirFnAttrs(afn))
    );
  }
}

/** Attach profiling function IDs across a list of AIR functions. */
export function xaAirAttachProfFidsLoop(funcs: unknown, funs: unknown, topFn: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return reverse(acc);
  } else {
    return xaAirAttachProfFidsLoop(tail(funcs), funs, topFn, cons(xaAirAttachProfFidOne(head(funcs), funs, topFn), acc));
  }
}

/** Pre-intern AIR module strings, symbols, bignums and quoted vectors (one quote per `vec` label) before workers fork. */
export function xaAirPreinternDataLoop(items: unknown, mod: unknown): unknown {
  if ((items === null)) {
    return mod;
  } else {
    const it = head(items);
    const kind = nth(1n, it);
    const payload = nth(2n, it);
    if ((al_equal(kind, "string") || (al_equal(kind, "bytes") && stringp(payload)))) {
      if ((al_len(payload) > 0n)) {
        return xaAirPreinternDataLoop(tail(items), tail(xaCmodInternStr(payload, mod)));
      } else {
        return xaAirPreinternDataLoop(tail(items), mod);
      }
    } else if (al_equal(kind, "symbol")) {
      const low = stringDowncase(al_str(payload));
      if (al_equal(low, "t")) {
        return xaAirPreinternDataLoop(tail(items), mod);
      } else {
        return xaAirPreinternDataLoop(tail(items), tail(xaCmodInternSym(low, mod)));
      }
    } else if (al_equal(kind, "bigint")) {
      const dec = (stringp(payload) ? payload : numberToString(payload));
      return xaAirPreinternDataLoop(tail(items), tail(xaCmodInternBig(dec, mod)));
    } else {
      return xaAirPreinternDataLoop(tail(items), xaCmodPreregQuoteItem(it, mod));
    }
  }
}

/** Compile forms through the AIR frontend, verify AIR-H, and print the textual AIR-H module (`--emit-air`). */
/** @caps (!jit !io !try) */
export function xaEmitAirText(forms: unknown, capsStr: unknown, shk: unknown, o2: unknown): unknown {
  const cmod = xaAirPrepCmodOpts(forms, capsStr, shk, null, true, o2, null, null, true);
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod), 0n);
  const lr = xaAirLLowerModCmodOpts(cmod, topFn, ["module", true, null]);
  if (al_truthy(xaAirErrP(lr))) {
    throw new Error(tail(lr));
  } else {
    const hmod = tail(lr);
    const vr = xaAirVerifyMod(hmod);
    if ((head(vr) === null)) {
      throw new Error(xaAirDrvJoinErrs(nth(1n, vr), ""));
    } else {
      return xaAirPrintMod(hmod);
    }
  }
}

/** Compile forms through AIR-H, H-to-L lowering, optimization, and verification, printing textual AIR-L (`--emit-air-l`). */
/** @caps (!jit !io !try) */
export function xaEmitAirLText(forms: unknown, capsStr: unknown, shk: unknown, o2: unknown): unknown {
  const cmod = xaAirPrepCmodOpts(forms, capsStr, shk, null, true, o2, null, null, true);
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod), 0n);
  const lr = xaAirLLowerModCmodOpts(cmod, topFn, ["module", true, null]);
  if (al_truthy(xaAirErrP(lr))) {
    throw new Error(tail(lr));
  } else {
    const lmod = xaAirOptVerifyHmod(xaCmodSandboxP(cmod), tail(lr));
    return xaAirPrintMod(lmod);
  }
}

/** Parse textual AIR-H, verify it, lower to AIR-L, verify AIR-L, and print the resulting AIR-L text. */
export function xaAirH2lText(src: unknown): unknown {
  const pr = xaAirParseStr(src);
  if ((head(pr) === null)) {
    throw new Error(tail(pr));
  } else {
    const hmod = tail(pr);
    const vr1 = xaAirVerifyMod(hmod);
    if ((head(vr1) === null)) {
      throw new Error(xaAirDrvJoinErrs(nth(1n, vr1), ""));
    } else {
      const lr = xaAirH2lMod(hmod);
      if (al_truthy(xaAirErrP(lr))) {
        throw new Error(tail(lr));
      } else {
        const lmod = tail(lr);
        const vr2 = xaAirVerifyMod(lmod);
        if ((head(vr2) === null)) {
          throw new Error(xaAirDrvJoinErrs(nth(1n, vr2), ""));
        } else {
          return xaAirPrintMod(lmod);
        }
      }
    }
  }
}

/** Convenience wrapper lowering raw Alien source text directly to textual AIR-H. */
export function xaAirLowerSrcHText(src: unknown): unknown {
  const r = xaAirLowerToText("src_mod", src);
  if (al_truthy(xaAirErrP(r))) {
    throw new Error(tail(r));
  } else {
    return tail(r);
  }
}

/** Convenience wrapper lowering raw Alien source text directly to textual AIR-L. */
export function xaAirLowerSrcLText(src: unknown): unknown {
  const r = xaAirLowerToLText("src_mod", src);
  if (al_truthy(xaAirErrP(r))) {
    throw new Error(tail(r));
  } else {
    return tail(r);
  }
}

/**
 * Walk newly prepended cmod .data entries (from cur down to stop-tail) and extract each emitted `xjtbl_*`
 * jump table as `(jtbl-lbl slot0 slot1 ...)` preserving every slot in `.data` emission order (including duplicates)
 * so `alien-ir-verify` derives exact table span from the slot manifest length.
 */
export function xaDumpAirMirExtractJtbls(cur: unknown, stopTail: unknown, tgts: unknown, tseen: unknown, acc: unknown): unknown {
  if (((cur === null) || al_eq(cur, stopTail))) {
    return acc;
  } else {
    const it = head(cur);
    const op = ((pairp(it) && numberp(head(it))) ? head(it) : -1n);
    if (((op === 47n) && pairp(tail(it)) && stringp(nth(1n, it)))) {
      const tgt = nth(1n, it);
      return xaDumpAirMirExtractJtbls(tail(cur), stopTail, cons(tgt, tgts), tseen, acc);
    } else if (((op === 0n) &&
      pairp(tail(it)) &&
      stringp(nth(1n, it)) &&
      al_truthy((() => {
        const s = nth(1n, it);
        return (al_bool((al_len(s) >= 6n)) && al_equal(al_sub(s, 0n, 6n), "xjtbl_"));
      })()))) {
      return xaDumpAirMirExtractJtbls(tail(cur), stopTail, null, new Map(), cons(cons(nth(1n, it), tgts), acc));
    } else {
      return xaDumpAirMirExtractJtbls(tail(cur), stopTail, null, new Map(), acc);
    }
  }
}

/** Serialize a list of escaped string labels as space-separated S-expression elements, closing with `)`. */
export function xaDumpAirMirJtblStrs(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaJoinRev(cons(")", acc));
  } else {
    return xaDumpAirMirJtblStrs(tail(xs), cons(xaIrSexpEsc(head(xs)), cons(" ", acc)));
  }
}

/** Serialize extracted jump-table entries `((jtbl-lbl tgt ...) ...)` for one MIR function entry. */
export function xaDumpAirMirJtblsSexpLoop(jtbls: unknown, acc: unknown): unknown {
  if ((jtbls === null)) {
    return xaJoinRev(cons(")", acc));
  } else {
    const jt = head(jtbls);
    const item = xaCat3("(", xaIrSexpEsc(head(jt)), xaDumpAirMirJtblStrs(tail(jt), null));
    return xaDumpAirMirJtblsSexpLoop(tail(jtbls), cons(item, ((tail(acc) === null) ? acc : cons(" ", acc))));
  }
}

/** Serialize a function's emitted jump-table target lists (`nil` when none) for `(xa-air-mir-dump ...)`. */
export function xaDumpAirMirJtblsSexp(jtbls: unknown): unknown {
  if ((jtbls === null)) {
    return "nil";
  } else {
    return xaDumpAirMirJtblsSexpLoop(jtbls, ["("]);
  }
}

/**
 * Dump AIR-H, AIR-L, and AIR-lowered x86-64 MIR for external machine verification (alien-ir-verify --file).
 * Format:
 *   (xa-air-mir-dump <mode-str> <air-h-mod> <air-l-mod> ((<fn-lbl> <n-gc-slots> <tot-bytes> <noguard-p> <insts> <jtbls>) ...))
 */
export function xaDumpAirMirFnsLoop(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, facts: unknown, ipra: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return xaJoinRev(cons(")", acc));
  } else {
    const afn = head(funcs);
    const oldData = xaCmodXcmdata(cmod);
    const res = (
      (facts === null)
        ? xaBeX64CompileFnOpts(afn, fnLblMap, dataMap, cmod, null, true)
        : xaBeX64CompileFnWithFactsIpra(
          afn,
          fnLblMap,
          dataMap,
          cmod,
          null,
          true,
          nth(0n, facts),
          nth(1n, facts),
          nth(2n, facts),
          nth(3n, facts),
          ((ipra === null) ? null : al_at(ipra, 1n))
        )
    );
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const payload = tail(res);
      const irList = nth(0n, payload);
      const newCmod = nth(1n, payload);
      const meta = nth(2n, payload);
      const nGcSlots = nth(1n, meta);
      const totBytes = nth(2n, meta);
      const noguardP = xaAirVHasAttrP(xaAirFnAttrs(afn), "noguard");
      const opt = xaPeepholeForMod(xaBeX64IpraAlign(ipra, afn, irList), newCmod);
      const ninsts = xaNormInsts(opt);
      const flbl = xaBeX64FnLbl(xaAirFnName(afn), fnLblMap);
      const jtbls = xaDumpAirMirExtractJtbls(xaCmodXcmdata(newCmod), oldData, null, new Map(), null);
      const entry = xaCat5(
        xaCat5("(", xaIrSexpEsc(flbl), " ", al_str(nGcSlots), " "),
        al_str(totBytes),
        (al_truthy(noguardP) ? " t\n" : " nil\n"),
        xaIrSexpList(ninsts),
        xaCat4(
          " ",
          xaDumpAirMirJtblsSexp(jtbls),
          xaBeX64Tier2DumpEvData(afn, ninsts, xaCmodXcmdata(newCmod)),
          ")\n"
        )
      );
      return xaDumpAirMirFnsLoop(tail(funcs), fnLblMap, dataMap, newCmod, facts, xaBeX64IpraRecord(ipra, afn, irList), cons(entry, acc));
    }
  }
}

/** Lower and optimize a module through AIR-H, AIR-L, and x86-64 MIR, returning chunk strings for streaming output. */
/** @caps (!jit !io !try) */
export function xaDumpAirMirSexpChunks(forms: unknown, m4bP: unknown, o2: unknown): unknown {
  const cmod0 = (
    al_truthy(m4bP)
      ? xaAirPrepCmodOpts(forms, "all", true, null, true, o2, null, null, true)
      : xaAirPrepCmod(forms, "all", null, null, true, o2, null, null)
  );
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0n);
  const fnLblMap0 = xaAirBuildFnLblMap(cmod0, topFn);
  const lr = xaAirLLowerModCmodOpts(cmod0, topFn, ["module", true, null]);
  const hmod = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
  const modData = xaAirModData(hmod);
  const dataMap = xaAirBuildDataMapLoop(modData, new Map());
  const lmod0 = xaAirOptCompileHmod(null, hmod);
  const lfuncs0 = xaAirModFuncs(lmod0);
  const fnLblMap = xaAirRegLiftedLamsLoop(lfuncs0, fnLblMap0, 0n);
  const cmod0b = xaAirEmitLamClos(lfuncs0, fnLblMap, topFn, cmod0);
  const lmod = (
    (al_truthy(m4bP) &&
      (xaCmodSandboxP(cmod0b) === null) &&
      (!(al_truthy(xaAirM4bModUsesJitP(lmod0, xaAirRtCollectBcloRefs(lmod0, cmod0b))))))
      ? xaAirOptNoSb2Mod(lmod0)
      : lmod0
  );
  const lfuncs = xaAirModFuncs(lmod);
  const sh = xaAirPrintMod(hmod);
  const sl = xaAirPrintMod(lmod);
  const productionP = (al_truthy(m4bP) ? o2 : null);
  const target = xaAirRaTargetX64();
  const nhr = (al_truthy(productionP) ? xaBeX64MkNhrCtx(lfuncs, target) : null);
  const facts = (
    al_truthy(productionP)
      ? [target, xaBeX64ComputeSvLbls(lfuncs, fnLblMap), xaBeX64ComputeNogcFns(lfuncs), nhr]
      : null
  );
  const smir = xaDumpAirMirFnsLoop(lfuncs, fnLblMap, dataMap, cmod0b, facts, (al_truthy(productionP) ? xaBeX64IpraInit(lfuncs, nhr) : null), cons("(\n", null));
  const modeStr = (al_truthy(m4bP) ? (al_truthy(o2) ? "\"air-m4b-o2\"" : "\"air-m4b\"") : (al_truthy(o2) ? "\"air-o2\"" : "\"air\""));
  return [
    xaCat5("(", xaBeX64MirDumpRoot(), " ", modeStr, "\n"),
    sh,
    "\n",
    sl,
    "\n",
    smir,
    xaBeX64MirDumpRtAir(lmod),
    ")\n"
  ];
}

/** Lower and optimize a module through AIR-H, AIR-L, and x86-64 MIR, serializing into one S-expression string. */
/** @caps (!jit !io !try) */
export function xaDumpAirMirSexpCore(forms: unknown, m4bP: unknown, o2: unknown): unknown {
  const cs = xaDumpAirMirSexpChunks(forms, m4bP, o2);
  return xaCat5(
    xaCat3(nth(0n, cs), nth(1n, cs), nth(2n, cs)),
    nth(3n, cs),
    nth(4n, cs),
    nth(5n, cs),
    (nth(6n, cs) + nth(7n, cs))
  );
}

/** Dump default `-O1` AIR-H/AIR-L/MIR verification S-expressions to `out-path` (used by `alien-ir-verify`). */
/** @caps (!fs-rw !jit !io !try) */
export function xaDumpAirMirTo(forms: unknown, outPath: unknown): unknown {
  return xaDumpAirA64Write(outPath, xaDumpAirMirSexpChunks(forms, null, null));
}

/** Dump `-O2` AIR-H/AIR-L/MIR verification S-expressions to `out-path` for independent `-O2` auditing. */
/** @caps (!fs-rw !jit !io !try) */
export function xaDumpAirMirO2To(forms: unknown, outPath: unknown): unknown {
  return xaDumpAirA64Write(outPath, xaDumpAirMirSexpChunks(forms, null, true));
}

/** Dump M4b-enabled AIR-H/AIR-L/MIR verification S-expressions to `out-path` for M4b backend checks. */
/** @caps (!fs-rw !jit !io !try) */
export function xaDumpAirM4bMirTo(forms: unknown, outPath: unknown): unknown {
  return xaDumpAirA64Write(outPath, xaDumpAirMirSexpChunks(forms, true, null));
}

/** Dump the shaken M4b -O2 path for independent production AIR/MIR checks. */
/** @caps (!fs-rw !jit !io !try) */
export function xaDumpAirM4bMirO2To(forms: unknown, outPath: unknown): unknown {
  return xaDumpAirA64Write(outPath, xaDumpAirMirSexpChunks(forms, true, true));
}

/** Format one symbolic AArch64 MIR instruction tuple as a single-line S-expression. */
export function xaDumpAirA64Inst(ins: unknown): unknown {
  const op = head(ins);
  const args = tail(ins);
  if ((args === null)) {
    return xaCat3("(", al_str(op), ")\n");
  } else {
    return xaIrSexpArgsLoop(args, cons(al_str(op), cons("(", null)));
  }
}

/** Serialize a list of symbolic AArch64 MIR instructions into an S-expression list body. */
export function xaDumpAirA64InstsLoop(insts: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return xaJoinRev(cons(")", acc));
  } else {
    return xaDumpAirA64InstsLoop(tail(insts), cons(xaDumpAirA64Inst(head(insts)), acc));
  }
}

/** Serialize a symbolic AArch64 MIR instruction sequence as a parenthesized S-expression list. */
export function xaDumpAirA64Insts(insts: unknown): unknown {
  if ((insts === null)) {
    return "()";
  } else {
    return xaDumpAirA64InstsLoop(insts, cons("(\n", null));
  }
}

/**
 * Compile each AIR-L function to symbolic AArch64 MIR (with module no-heap-regs facts `nhr`, nil to disable) and
 * serialize `(fn-lbl n-gc tot-bytes noguard insts jtbls)`.
 */
export function xaDumpAirA64FnsLoop(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, target: unknown, svM: unknown, nhr: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return xaJoinRev(cons(")", acc));
  } else {
    const afn = head(funcs);
    const oldData = xaCmodXcmdata(cmod);
    const res = xaBeA64CompileFnWithTgtSvNhr(afn, fnLblMap, dataMap, cmod, null, true, target, svM, nhr);
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const payload = tail(res);
      const irList = nth(0n, payload);
      const newCmod = nth(1n, payload);
      const meta = nth(2n, payload);
      const nGcSlots = nth(1n, meta);
      const totBytes = nth(2n, meta);
      const noguardP = xaAirVHasAttrP(xaAirFnAttrs(afn), "noguard");
      const flbl = xaBeA64FnLbl(xaAirFnName(afn), fnLblMap);
      const jtbls = xaDumpAirMirExtractJtbls(xaCmodXcmdata(newCmod), oldData, null, new Map(), null);
      const entry = xaCat5(
        xaCat5("(", xaIrSexpEsc(flbl), " ", al_str(nGcSlots), " "),
        al_str(totBytes),
        (al_truthy(noguardP) ? " t\n" : " nil\n"),
        xaDumpAirA64Insts(irList),
        xaCat4(
          " ",
          xaDumpAirMirJtblsSexp(jtbls),
          xaBeA64MirDumpEvData(afn, irList, xaCmodXcmdata(newCmod)),
          ")\n"
        )
      );
      return xaDumpAirA64FnsLoop(tail(funcs), fnLblMap, dataMap, newCmod, target, svM, nhr, cons(entry, acc));
    }
  }
}

/**
 * Evidence-bound variant of xa-dump-air-a64-fns-loop for a `-v2` dump with AIR-L: each function is compiled with
 * xa-be-a64-compile-fn-ev, so its entry carries the `csp-v1` binding to the compiled AIR-L function; returns
 * `(entry-texts-reversed . compiled-fns)`, the compiled functions in order for the dump's AIR-L section.
 */
export function xaDumpAirA64FnsEvLoop(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, target: unknown, svM: unknown, nhr: unknown, acc: unknown, fns: unknown): unknown {
  if ((funcs === null)) {
    return cons(acc, reverse(fns));
  } else {
    const afn = head(funcs);
    const oldData = xaCmodXcmdata(cmod);
    const res = xaBeA64CompileFnEv(afn, fnLblMap, dataMap, cmod, target, svM, nhr);
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const payload = tail(res);
      const irList = nth(0n, payload);
      const newCmod = nth(1n, payload);
      const flbl = xaBeA64FnLbl(xaAirFnName(afn), fnLblMap);
      const jtbls = xaDumpAirMirExtractJtbls(xaCmodXcmdata(newCmod), oldData, null, new Map(), null);
      const entry = xaCat5(
        xaCat5("(", xaIrSexpEsc(flbl), " ", al_str(nth(1n, nth(2n, payload))), " "),
        al_str(nth(2n, nth(2n, payload))),
        (al_truthy(xaAirVHasAttrP(xaAirFnAttrs(afn), "noguard")) ? " t\n" : " nil\n"),
        xaDumpAirA64Insts(irList),
        xaCat4(" ", xaDumpAirMirJtblsSexp(jtbls), nth(3n, payload), ")\n")
      );
      return xaDumpAirA64FnsEvLoop(tail(funcs), fnLblMap, dataMap, newCmod, target, svM, nhr, cons(entry, acc), cons(nth(4n, payload), fns));
    }
  }
}

/**
 * Lower and optimize a module through AIR-H, AIR-L, and AArch64 MIR, serializing all three stages into one
 * `(xa-air-a64-mir-dump-v2 <mode> <air-h> <air-l> <mir-fns>)` S-expression for `alien-ir-verify`, returned as its text
 * chunks in order (a large module's dump exceeds the single-string limit; xa-dump-air-a64-write writes the chunks).
 */
/** @caps (!jit !io !try) */
export function xaDumpAirA64MirSexpCore(forms: unknown, o2: unknown): unknown {
  const cmod0 = xaAirPrepCmodOpts(forms, "all", true, null, true, o2, null, null, true);
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0n);
  const fnLblMap0 = xaAirBuildFnLblMap(cmod0, topFn);
  const lr = xaAirLLowerModCmodOpts(cmod0, topFn, ["module", true, null]);
  const hmod = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
  const modData = xaAirModData(hmod);
  const dataMap = xaAirBuildDataMapLoop(modData, new Map());
  const lmod = xaAirOptCompileHmod(null, hmod);
  const lfuncs = xaAirModFuncs(lmod);
  const fnLblMap = xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0n);
  const cmod0b = xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0);
  const svM = xaBeA64ComputeSvLbls(lfuncs, fnLblMap);
  const sh = xaAirPrintMod(hmod);
  const er = xaDumpAirA64FnsEvLoop(lfuncs, fnLblMap, dataMap, cmod0b, xaAirRaTargetA64(), svM, xaBeA64UserNhrFns(lfuncs, cmod0b), null, null);
  const sl = xaAirPrintMod(xaAirMkMod(xaAirModName(lmod), xaAirModData(lmod), tail(er), xaAirModAttrs(lmod)));
  const modeStr = (al_truthy(o2) ? "\"a64-o2\"" : "\"a64\"");
  return cons(
    xaCat5("(", xaBeA64MirDumpRoot(), " ", modeStr, "\n"),
    cons(sh, cons("\n", cons(sl, cons("\n(\n", reverse(cons("))\n", head(er)))))))
  );
}

/** Write the dump text chunks `chunks` to `out-path` in order. */
/** @caps (!fs-rw !io !try) */
export function xaDumpAirA64Write(outPath: unknown, chunks: unknown): unknown {
  const _w = writeFile(outPath, "");
  return xaDumpAirA64Append(outPath, chunks);
}

/** Append each chunk of `chunks` to `out-path`, returning "OK". */
/** @caps (!fs-rw !io !try) */
export function xaDumpAirA64Append(outPath: unknown, chunks: unknown): unknown {
  if ((chunks === null)) {
    return "OK";
  } else {
    const _a = appendFile(outPath, head(chunks));
    return xaDumpAirA64Append(outPath, tail(chunks));
  }
}

/** Dump default `-O1` AIR-H/AIR-L/AArch64-MIR S-expressions to `out-path` (used by `alien-ir-verify --arch aarch64`). */
/** @caps (!fs-rw !jit !io !try) */
export function xaDumpAirA64MirTo(forms: unknown, outPath: unknown): unknown {
  return xaDumpAirA64Write(outPath, xaDumpAirA64MirSexpCore(forms, null));
}

/** Dump `-O2` AIR-H/AIR-L/AArch64-MIR S-expressions to `out-path` for independent AArch64 `-O2` auditing. */
/** @caps (!fs-rw !jit !io !try) */
export function xaDumpAirA64MirO2To(forms: unknown, outPath: unknown): unknown {
  return xaDumpAirA64Write(outPath, xaDumpAirA64MirSexpCore(forms, true));
}

/** Build a direct `(name -> (name nil arity))` label map for a Typed Alien-S routine list. */
export function xaDumpAirA64SLbls(routines: unknown, m: unknown): unknown {
  if ((routines === null)) {
    return m;
  } else {
    const hdr = xaAirRtParseRoutineHdr(head(routines));
    const nm = nth(0n, hdr);
    const arity = xaListLen(nth(1n, hdr));
    return xaDumpAirA64SLbls(tail(routines), xaSbPut(nm, [nm, null, arity], m));
  }
}

/** Expand, lower, optimize, AIR-verify (Layer-0 privileged leaves), and dump a Typed Alien-S module's AArch64 MIR. */
/** @caps (!fs-rw !jit !io !try) */
export function xaDumpAirA64SMirTo(sForms: unknown, outPath: unknown): unknown {
  const routines = xaAirRtSExpandMod(sForms);
  const m0 = xaAirRtLowerMod("alien_s_a64", routines, "aarch64");
  const opt = xaAirOptLMod(m0);
  const lmod = (al_truthy(xaAirErrP(opt)) ? (() => { throw new Error(tail(opt)); })() : tail(opt));
  const vr = xaAirVerifyModOpts(lmod, true);
  const _chk = ((head(vr) === null) ? (() => { throw new Error(xaAirDrvJoinErrs(nth(1n, vr), "")); })() : true);
  const lfuncs = xaAirModFuncs(lmod);
  const fnLblMap = xaDumpAirA64SLbls(routines, new Map());
  const smir = xaDumpAirA64FnsLoop(lfuncs, fnLblMap, new Map(), xaCmodNew(), xaAirRaTargetA64(), null, null, cons("(\n", null));
  const src = xaCat3(xaBeA64MirDumpHead("a64-alien-s", null, lmod), smir, ")\n");
  const _ = writeFile(outPath, src);
  return "OK";
}

/**
 * AIR-L fixture typing each reserved W13-D op once, plus a reserved trailing clause, attr key or function attribute
 * selected by `variant` (0: clean, 3: mistyped `v.sdot`, others: see `xa-w13-st-fn-attrs` / `xa-w13-st-ret-line`).
 */
export function xaW13StSrc(variant: unknown): unknown {
  return ("(air-module w13st (attrs privileged)\n" + "  (func w13_ops ((p ptr) (h i64) (x f32)) -> (i64)\n" + "    (attrs (effects read write) noguard" + xaW13StFnAttrs(variant) + ")\n" + "    (block b0 ((p ptr) (h i64) (x f32))\n" + "      (= (acc (vec i32 4)) (v.load (type (vec i32 4)) p (i 0)))\n" + "      (= (a (vec i16 8)) (v.load (type (vec i16 8)) p (i 16)))\n" + "      (= (b (vec i8 16)) (v.load (type (vec i8 16)) p (i 32)))\n" + (
    (variant === 3n)
      ? "      (= (d (vec i32 4)) (v.sdot acc a b))\n"
      : "      (= (d (vec i32 4)) (v.sdot acc a a))\n"
  ) + "      (= (w (vec f32 4)) (v.f16.widen a (i 1)))\n" + "      (= (n (vec i16 8)) (v.f16.narrow w w))\n" + "      (v.store (type (vec i32 4)) p (i 48) d)\n" + "      (v.store (type (vec i16 8)) p (i 64) n)\n" + "      (= (s f32) (l.f16.widen h))\n" + "      (= (r i64) (l.f16.narrow s)" + xaW13StRetLine(variant) + ")\n" + "      (ret r))))\n");
}

/**
 * Reserved function attribute appended to the fixture's `(attrs ...)` (2: `h-final`, 6: `(h-final)`, 7: `fpre`,
 * 8: `wproof-body`), else none.
 */
export function xaW13StFnAttrs(variant: unknown): unknown {
  if ((variant === 2n)) {
    return " h-final";
  } else if ((variant === 6n)) {
    return " (h-final)";
  } else if ((variant === 7n)) {
    return " fpre";
  } else if ((variant === 8n)) {
    return " wproof-body";
  } else {
    return "";
  }
}

/** Reserved trailing clause on the `l.f16.narrow` line (1: `(abi ...)`, 4: `(attr wproof (1))`, 5: `(attr fma3 t)`). */
export function xaW13StRetLine(variant: unknown): unknown {
  if ((variant === 1n)) {
    return " (abi (raw-mv))";
  } else if ((variant === 4n)) {
    return " (attr wproof (1))";
  } else if ((variant === 5n)) {
    return " (attr fma3 t)";
  } else {
    return "";
  }
}

/** Failing labels of the reserved-input fixtures `cases` (`(variant needle label)`) that parse or miss `needle`. */
export function xaW13StRejectChecks(cases: unknown, bad: unknown): unknown {
  if ((cases === null)) {
    return bad;
  } else {
    const c = head(cases);
    const p = xaAirParseStr(xaW13StSrc(nth(0n, c)));
    return xaW13StRejectChecks(tail(cases), (
      (al_truthy(xaAirErrP(p)) && al_truthy(xaW13StHasP(al_str(tail(p)), nth(1n, c))))
        ? bad
        : cons(nth(2n, c), bad)
    ));
  }
}

/** Failing check labels of the W13-0 op table, fact schema, reserved parser clauses and verifier typing, onto `bad`. */
export function xaW13StAirChecks(bad: unknown): unknown {
  const ops = [
    cons("v.sdot", 3n),
    cons("v.f16.widen", 2n),
    cons("v.f16.narrow", 2n),
    cons("l.f16.widen", 1n),
    cons("l.f16.narrow", 1n)
  ];
  const b0 = (al_truthy(xaW13StOpsOkP(ops)) ? bad : cons(sym("op-table"), bad));
  const good = [["len-lin", 3n], ["len-lin", -4n, [2n, "n"], [1n, "m"]], ["shape", "pt"]];
  const badf = [
    ["len-lin", -1n],
    ["len-lin", 1099511627776n],
    ["len-lin", 0n, [0n, "n"]],
    ["len-lin", 0n, [1n, "a"], [1n, "b"], [1n, "c"], [1n, "d"], [1n, "e"]],
    ["shape", ""]
  ];
  const b1 = (
    (al_truthy(xaW13StAllP(good, true)) && al_truthy(xaW13StAllP(badf, null)))
      ? b0
      : cons(sym("fact-schema"), b0)
  );
  const b2 = (
    (al_truthy(xaAirFactDynP(["shape", "pt"])) &&
      (!(al_truthy(xaAirFactDynP(["len-lin", 3n])))) &&
      al_truthy(xaAirFactPeerP(["len-lin", 0n, [1n, "n"]])) &&
      (!(al_truthy(xaAirFactPeerP(["len-lin", 3n])))))
      ? b1
      : cons(sym("fact-dyn-peer"), b1)
  );
  const p0 = xaAirParseStr(xaW13StSrc(0n));
  const b3 = (
    (al_truthy(head(p0)) && al_truthy(head(xaAirVerifyModOpts(tail(p0), true))))
      ? b2
      : cons(sym("clean-fixture"), b2)
  );
  const b5 = xaW13StRejectChecks([
    [1n, "reserved (abi ...) clause", sym("abi-clause")],
    [2n, "reserved (h-final ...) clause", sym("h-final")],
    [4n, "reserved attr key wproof", sym("attr-wproof")],
    [5n, "reserved attr key fma3", sym("attr-fma3")],
    [6n, "reserved (h-final ...) clause", sym("h-final-list")],
    [7n, "reserved (fpre ...) clause", sym("fpre-atom")],
    [8n, "reserved (wproof-body ...) clause", sym("wproof-body-atom")]
  ], b3);
  const p3 = xaAirParseStr(xaW13StSrc(3n));
  if ((al_truthy(head(p3)) && (!(al_truthy(head(xaAirVerifyModOpts(tail(p3), true))))))) {
    return b5;
  } else {
    return cons(sym("sdot-typing"), b5);
  }
}

/** True when every reserved op of `ops` has its op-table arity. */
export function xaW13StOpsOkP(ops: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else if (al_truthy((() => {
    const oi = xaAirOpInfo(head(head(ops)));
    return (pairp(oi) && al_equal(nth(2n, oi), tail(head(ops))));
  })())) {
    return xaW13StOpsOkP(tail(ops));
  } else {
    return null;
  }
}

/** True when every fact of `fs` has validity `want`. */
export function xaW13StAllP(fs: unknown, want: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else if (al_eq(al_bool((!(xaAirFactValidP(head(fs)) === null))), want)) {
    return xaW13StAllP(tail(fs), want);
  } else {
    return null;
  }
}

/** True when `s` contains `needle`. */
export function xaW13StHasP(s: string, needle: string): boolean {
  return al_bool((stringFind(s, needle, 0n) >= 0n));
}

/** True when thunk `f` raises an error whose text contains `needle` (the fail-closed backend and encoder stubs). */
/** @caps (!try) */
export function xaW13StRaisesP(f: unknown, needle: string): unknown {
  const r = xaTry(f);
  return ((!(al_eq(al_at(r, 0n), sym("ok")))) ? xaW13StHasP(al_str(al_at(r, 1n)), needle) : null);
}

/** Checks that the W13-D instruction shapes reach the size table, encoder and GAS printer. */
export function xaW13StMirFormsP(forms: unknown): unknown {
  if ((forms === null)) {
    return true;
  } else {
    const ins = head(forms);
    return (
      (xaBeX64ChkOneInst(ins, 0n, null) === null)
        ? (
          (xaInstSize(ins, 0n) > 0n)
            ? (
              pairp(xaEncInstRaw(ins, 0n, new Map(), null))
                ? ((al_len(xaGasInst(ins)) > 0n) ? xaW13StMirFormsP(tail(forms)) : null)
                : null
            )
            : null
        )
        : null
    );
  }
}

/** Check MIR integration and ABI layouts; lowered FP16 and signed dot are covered by the end-to-end fixture. */
/** @caps (!io !try) */
export function xaW13StBeChecks(bad: unknown): unknown {
  const b2 = (
    (al_equal(xaOpId("vfnmadd231sd-xxx"), 215n) &&
      al_equal(xaOpId("pmaddwd-xx"), 217n) &&
      al_equal(xaOpId("shufps-xxi"), 221n) &&
      al_equal(xaOpId("cmpps-xxi"), 223n) &&
      al_equal(xaOpId("vcvtps2ph-xxi"), 226n))
      ? bad
      : cons(sym("mir-names"), bad)
  );
  const forms = [
    [215n, 15n, 8n, 2n],
    [216n, 2n, 9n, 12n],
    [217n, 10n, 1n],
    [218n, 11n, 3n],
    [219n, 2n, 12n],
    [220n, 13n, 8n],
    [221n, 0n, 15n, 221n],
    [222n, 15n, 14n],
    [223n, 8n, 9n, 3n],
    [224n, 9n, 15n],
    [225n, 10n, 2n],
    [226n, 15n, 8n, 0n]
  ];
  const b3 = (
    (al_truthy(xaW13StMirFormsP(forms)) &&
      pairp(xaBeX64ChkOneInst([215n, 0n, 1n], 0n, null)) &&
      pairp(xaBeX64ChkOneInst([217n, 0n, 16n], 0n, null)) &&
      pairp(xaBeX64ChkOneInst([220n, 0n, 256n], 0n, null)) &&
      pairp(xaBeX64ChkOneInst([221n, 0n, 1n, -1n], 0n, null)) &&
      pairp(xaBeX64ChkOneInst([223n, 0n, 1n, 3n, 4n], 0n, null)) &&
      pairp(xaBeX64ChkOneInst(cons(225n, cons(0n, 1n)), 0n, null)) &&
      pairp(xaBeX64ChkOneInst([226n, 0n, 1n, 1n], 0n, null)) &&
      pairp(xaBeX64ChkOneInst([999n, 0n, 1n], 0n, null)))
      ? b2
      : cons(sym("mir-shapes"), b2)
  );
  const b4 = (
    (al_truthy(xaW13StRaisesP((() => {
        return xaInstSize([999n, 0n, 1n], 0n);
      }), "Unknown x86-64 MIR opcode: 999")) &&
      al_truthy(xaW13StRaisesP((() => {
        return xaEncInstRaw([999n, 0n, 1n, 0n], 0n, new Map(), null);
      }), "Unknown x86-64 MIR opcode")) &&
      al_truthy(xaW13StRaisesP((() => {
        return xaEncInstRaw([146n, 0n, 1n], 0n, new Map(), null);
      }), "Unknown x86-64 MIR opcode")) &&
      al_truthy(xaW13StRaisesP((() => {
        return xaEncInstRaw([-1n, 0n], 0n, new Map(), null);
      }), "Unknown x86-64 MIR opcode")) &&
      al_truthy(xaW13StRaisesP((() => {
        return xaGasInst([999n, 0n, 1n, 2n]);
      }), "Unknown x86-64 MIR opcode")) &&
      (xaInstSize([66n, 1n], 0n) === 3n) &&
      (xaEncChunksLen(xaEncInstRaw([66n, 1n], 0n, new Map(), null), 0n) === 3n) &&
      al_equal(xaGasInst([37n, 1n, 2n]), "  imul rcx, rdx\n"))
      ? b3
      : cons(sym("mir-unknown"), b3)
  );
  return xaW13StHookChecks(xaW13StLayoutChecks(b4));
}

/** Failing check labels of the legacy argument and result layouts (GPR, FP and SIMD overflow, mixed order) onto `bad`. */
export function xaW13StLayoutChecks(bad: unknown): unknown {
  const a64 = xaAirRaTargetA64();
  const x64 = xaAirRaTargetX64();
  const reps = [
    "val",
    "f64",
    "i64",
    "simd",
    "f64",
    "f64",
    "f64",
    "f64",
    "f64",
    "f64",
    "simd",
    "f64",
    "val",
    "val",
    "val",
    "val",
    "val",
    "val",
    "val"
  ];
  const la = xaAirIntArgLayout(a64, sym("legacy"), reps, ["val", "f64", "i64"]);
  const lx = xaAirIntArgLayout(x64, sym("raw-f64-v2"), reps, ["val", "val", "val", "val", "val", "f64"]);
  const ok = (
    al_equal(xaAirIntArgSlot(la, 0n), [sym("gpr"), 0n])
      ? (
        al_equal(xaAirIntArgSlot(la, 1n), [sym("fp"), "d0"])
          ? (
            al_equal(xaAirIntArgSlot(la, 3n), [sym("fp"), "d1"])
              ? (
                al_equal(xaAirIntArgSlot(la, 9n), [sym("fp"), "d7"])
                  ? (
                    al_equal(xaAirIntArgSlot(la, 10n), [sym("extra"), 0n, sym("simd")])
                      ? (
                        al_equal(xaAirIntArgSlot(la, 11n), [sym("extra"), 2n, sym("fp")])
                          ? (
                            al_equal(xaAirIntArgSlot(la, 17n), [sym("gpr"), 7n])
                              ? (
                                al_equal(xaAirIntArgSlot(la, 18n), [sym("extra"), 3n, sym("gpr")])
                                  ? (
                                    al_equal(xaAirIntArgSlot(lx, 16n), [sym("extra"), 3n, sym("gpr")])
                                      ? (
                                        al_equal(xaAirIntArgSlot(lx, 18n), [sym("extra"), 5n, sym("gpr")])
                                          ? (
                                            al_equal(xaAirIntRetSlot(la, 1n), [sym("fp"), "d0"])
                                              ? (
                                                al_equal(xaAirIntRetSlot(la, 2n), [sym("gpr"), "x1"])
                                                  ? (
                                                    al_equal(xaAirIntRetSlot(lx, 4n), [sym("mv-root"), 0n])
                                                      ? (
                                                        al_equal(xaAirIntRetSlot(lx, 5n), [sym("fp"), "xmm0"])
                                                          ? (
                                                            al_truthy(xaAirIntFpArgRegP(null, 7n))
                                                              ? (
                                                                (!(al_truthy(xaAirIntFpArgRegP(null, 8n))))
                                                                  ? (
                                                                    al_truthy(xaAirIntFpArgRegP(la, 7n))
                                                                      ? (
                                                                        al_bool((!(al_truthy(xaAirIntFpRetRegP(la, 8n))))) &&
                                                                        al_bool((xaAirIntCallLayout(null, a64) === null))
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
      )
      : null
  );
  if (al_truthy(ok)) {
    return bad;
  } else {
    return cons(sym("legacy-layout"), bad);
  }
}

/**
 * Failing check labels of the R1 hook plumbing (function and terminator layouts, the Win64 FP bound, frame Tier-2
 * slots, the `--fp-contract` cmod record and the XAO descriptor / stale-record hooks) onto `bad`.
 */
/** @caps (!io !try) */
export function xaW13StHookChecks(bad: unknown): unknown {
  const a64 = xaAirRaTargetA64();
  const fn = head(xaAirModFuncs(tail(xaAirParseStr(xaW13StSrc(0n)))));
  const fl = xaAirIntFnLayout(fn, a64);
  const w7 = xaAirIntArgLayout(
    xaAirRaTargetWin64(),
    sym("legacy"),
    ["f64", "f64", "f64", "f64", "f64", "f64", "f64"],
    null
  );
  const fr26 = xaAirListToVec(cons(sym("x64-frame"), xaW13StNils(25n, null)));
  const frs = xaBeX64FrWithScratch(fr26, xaAirRaTargetX64());
  const ok = (
    al_equal(xaAirIntArgSlot(fl, 0n), [sym("gpr"), 0n]) &&
    (
      al_equal(xaAirIntArgSlot(fl, 2n), [sym("fp"), "d0"]) &&
      (
        al_equal(xaAirIntRetSlot(fl, 0n), [sym("gpr"), "x0"]) &&
        (
          al_bool((xaAirIntFnLayout(fn, null) === null)) &&
          (
            al_eq(xaAirIntTermLayout(null, "ret", fl, a64), fl) &&
            (
              al_bool((xaAirIntTermLayout(null, "tailcall.rt", fl, a64) === null)) &&
              (
                al_equal(xaAirIntArgSlot(w7, 5n), [sym("fp"), "xmm5"]) &&
                (
                  al_equal(xaAirIntArgSlot(w7, 6n), [sym("extra"), 0n, sym("fp")]) &&
                  (
                    al_bool((xaBeX64FrTier2OutBytes(fr26) === 0n)) &&
                    (
                      al_bool((al_len(frs) === 29n)) &&
                      (
                        al_bool((al_vec_ref(frs, 27n) === 0n)) &&
                        (
                          al_bool((xaBeA64FrTier2OutBytes(fr26) === 0n)) &&
                          (
                            al_equal(xaCmodFpContractKey(xaXaoCmodFpContract(xaCmodNew())), "") &&
                            (
                              al_equal(xaNthSafe(11n, xaXaoCflagsPut11([1n, 2n], 0n, "fp-contract=fast", null)), "fp-contract=fast") &&
                              (
                                al_equal(xaXaoAbiDescEmit(null, null, true, "obj"), "obj") &&
                                al_equal(xaXaoAbiEntryStaleRebuild([1n, 2n]), [1n, 2n])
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
  return xaW13StCflagsChecks((al_truthy(ok) ? bad : cons(sym("hook-plumbing"), bad)));
}

/**
 * Failing check label when a `cflags` rebuilder (declared return counts, pending contracts, type-check, multi-target,
 * strict-drop or ACR preemption slots) drops slot 10 (`acr-preempt`) or slot 11 (`fp-contract=fast`), or grows a default flag list, onto `bad`.
 */
export function xaW13StCflagsChecks(bad: unknown): unknown {
  const fk = "fp-contract=fast";
  const cf = xaXaoCflagsPut11(null, 0n, fk, null);
  const mf = xaCmodSetCflags(xaCmodNew(), cf);
  const ma = xaCmodWithAcrPreempt(xaCmodNew());
  const ok = (
    al_equal(xaCmodFpContractKey(xaScanRecordDeclaredRetcnt("f", true, sym("f64"), mf)), fk)
      ? (
        al_equal(xaCmodFpContractKey(xaScanRecordPendingContract("f", [null, null], mf)), fk)
          ? (
            al_truthy(xaCmodAcrPreemptP(xaScanRecordDeclaredRetcnt("f", true, sym("f64"), ma)))
              ? (
                al_truthy(xaCmodAcrPreemptP(xaScanRecordPendingContract("f", [null, null], ma)))
                  ? (
                    al_equal(xaCmodFpContractKey(xaCmodSetCflags(mf, xaCflagsWithTc(cf, true, null))), fk) &&
                    (
                      al_equal(xaCmodFpContractKey(xaCmodSetCflags(mf, xaCflagsWithTc(cf, null, true))), fk) &&
                      (
                        al_equal(xaCmodFpContractKey(xaCmodSetCflags(mf, xaCflagsWithMt(cf, [null]))), fk) &&
                        (
                          al_equal(xaCmodFpContractKey(xaCmodSetCflags(mf, xaCflagsDropStrict(cf))), fk) &&
                          (
                            al_equal(xaCmodFpContractKey(xaCmodWithAcrPreempt(mf)), fk) &&
                            (
                              al_bool((xaListLen(xaCflagsWithTc(null, true, null)) === 7n)) &&
                              al_bool((xaListLen(xaCflagsDropStrict([1n, 2n])) === 8n))
                            )
                          )
                        )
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
  if (al_truthy(ok)) {
    return bad;
  } else {
    return cons(sym("cflags-slot11"), bad);
  }
}

/** `acc` with `n` nil elements prepended. */
export function xaW13StNils(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaW13StNils(al_wrap((n - 1n)), cons(null, acc));
  }
}

/**
 * W13 scaffolding selftest: check AIR typing, fail-closed parsing, x86-64 MIR
 * opcode integration, unknown-opcode rejection, and legacy ABI layout conventions.
 * Returns t or raises with the failing labels.
 */
/** @caps (!io !try) */
export function xaW13ScaffoldSelftest(): unknown {
  const bad = xaW13StBeChecks(xaW13StAirChecks(null));
  if ((bad === null)) {
    return true;
  } else {
    throw new Error(("W13-0 scaffold selftest failed: " + formatSexp(reverse(bad))));
  }
}

/** Push every element of `xs` onto `stk` without reversing (order-independent reachability walk). */
// local
function xaAirShakePushAll(xs: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaAirShakePushAll(tail(xs), cons(head(xs), stk));
  } else {
    return stk;
  }
}

/** Push `case` clause bodies onto `stk`, skipping datum keys. */
// local
function xaAirShakePushCase(cls: unknown, stk: unknown): unknown {
  if (pairp(cls)) {
    const cl = head(cls);
    return xaAirShakePushCase(tail(cls), (pairp(cl) ? xaAirShakePushAll(tail(cl), stk) : stk));
  } else {
    return stk;
  }
}

/** Push `cond` clause forms onto `stk`. */
// local
function xaAirShakePushCond(cls: unknown, stk: unknown): unknown {
  if (pairp(cls)) {
    const cl = head(cls);
    return xaAirShakePushCond(tail(cls), (pairp(cl) ? xaAirShakePushAll(cl, stk) : stk));
  } else {
    return stk;
  }
}

/** Push `let`/`let*` binding RHSs onto `stk` matching `xa-push-mc-rhss`. */
// local
function xaAirShakePushLetRhss(bnds: unknown, stk: unknown): unknown {
  if (pairp(bnds)) {
    const b = head(bnds);
    return xaAirShakePushLetRhss(tail(bnds), ((pairp(b) && pairp(tail(b))) ? cons(nth(1n, b), stk) : stk));
  } else {
    return stk;
  }
}

/**
 * Fast `!map`-backed reachability scanner caching every checked symbol pointer in `seen` so each distinct symbol
 * undergoes `symbol-to-string` and `funs` lookup at most once across the entire module; tail-calls `xa-air-shake-bfs-u`.
 */
// local
/** @unique vis: !map, seen: !map */
function xaAirShakeScanU(stk: unknown, work: unknown, funs: unknown, vis: ReadonlyMap<unknown, unknown>, seen: ReadonlyMap<unknown, unknown>, stopAt: bigint): unknown {
  if ((stk === null)) {
    return xaAirShakeBfsU(work, funs, vis, seen, stopAt);
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if (symbolp(expr)) {
      if (((expr === null) || seen.has(expr))) {
        return xaAirShakeScanU(rem, work, funs, vis, seen, stopAt);
      } else {
        const nm = symbolToString(expr);
        const ns: ReadonlyMap<unknown, unknown> = mapPut(seen, expr, true); // !unique
        if ((al_truthy(xaSbHasP(nm, funs)) && (!vis.has(nm)))) {
          return xaAirShakeScanU(rem, cons(nm, work), funs, mapPut(vis, nm, true), ns, stopAt);
        } else {
          return xaAirShakeScanU(rem, work, funs, vis, ns, stopAt);
        }
      }
    } else if ((!pairp(expr))) {
      return xaAirShakeScanU(rem, work, funs, vis, seen, stopAt);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((!symbolp(hd))) {
        return xaAirShakeScanU(xaAirShakePushAll(expr, rem), work, funs, vis, seen, stopAt);
      } else if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")))) {
        return xaAirShakeScanU(rem, work, funs, vis, seen, stopAt);
      } else if ((al_eq(hd, sym("__xa_ffi_cb")) && pairp(args) && stringp(head(args)))) {
        const nm = head(args);
        if ((al_truthy(xaSbHasP(nm, funs)) && (!vis.has(nm)))) {
          return xaAirShakeScanU(rem, cons(nm, work), funs, mapPut(vis, nm, true), seen, stopAt);
        } else {
          return xaAirShakeScanU(rem, work, funs, vis, seen, stopAt);
        }
      } else if (al_eq(hd, sym("__xa_uniq"))) {
        return xaAirShakeScanU((pairp(tail(args)) ? cons(nth(1n, args), rem) : rem), work, funs, vis, seen, stopAt);
      } else if (al_eq(hd, sym("case"))) {
        return xaAirShakeScanU(cons(head(args), xaAirShakePushCase(tail(args), rem)), work, funs, vis, seen, stopAt);
      } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("let*")))) {
        return xaAirShakeScanU(xaAirShakePushAll(tail(args), xaAirShakePushLetRhss(head(args), rem)), work, funs, vis, seen, stopAt);
      } else if (al_eq(hd, sym("mv-let"))) {
        return xaAirShakeScanU(xaAirShakePushAll(tail(args), rem), work, funs, vis, seen, stopAt);
      } else if (al_eq(hd, sym("lambda"))) {
        return xaAirShakeScanU(xaAirShakePushAll(nth(4n, xaParseLambdaHdr(args)), rem), work, funs, vis, seen, stopAt);
      } else if (al_eq(hd, sym("cond"))) {
        return xaAirShakeScanU(xaAirShakePushCond(args, rem), work, funs, vis, seen, stopAt);
      } else {
        const s1 = xaAirShakePushAll(args, rem);
        if (((hd === null) || seen.has(hd))) {
          return xaAirShakeScanU(s1, work, funs, vis, seen, stopAt);
        } else {
          const nm = symbolToString(hd);
          const ns: ReadonlyMap<unknown, unknown> = mapPut(seen, hd, true); // !unique
          if ((al_truthy(xaSbHasP(nm, funs)) && (!vis.has(nm)))) {
            return xaAirShakeScanU(s1, cons(nm, work), funs, mapPut(vis, nm, true), ns, stopAt);
          } else {
            return xaAirShakeScanU(s1, work, funs, vis, ns, stopAt);
          }
        }
      }
    }
  }
}

/** Seed `names1` then `names2` present in `funs` into `(vis !map)` and `work`, then start scanning `tops`. */
// local
/** @unique vis: !map */
function xaAirShakeSeed2U(names1: unknown, names2: unknown, tops: unknown, funs: unknown, vis: ReadonlyMap<unknown, unknown>, work: unknown, stopAt: bigint): unknown {
  if (pairp(names1)) {
    const nm = head(names1);
    if ((al_truthy(xaSbHasP(nm, funs)) && (!vis.has(nm)))) {
      return xaAirShakeSeed2U(tail(names1), names2, tops, funs, mapPut(vis, nm, true), cons(nm, work), stopAt);
    } else {
      return xaAirShakeSeed2U(tail(names1), names2, tops, funs, vis, work, stopAt);
    }
  } else if (pairp(names2)) {
    const nm = head(names2);
    if ((al_truthy(xaSbHasP(nm, funs)) && (!vis.has(nm)))) {
      return xaAirShakeSeed2U(null, tail(names2), tops, funs, mapPut(vis, nm, true), cons(nm, work), stopAt);
    } else {
      return xaAirShakeSeed2U(null, tail(names2), tops, funs, vis, work, stopAt);
    }
  } else {
    return xaAirShakeScanU(tops, work, funs, vis, new Map(), stopAt);
  }
}

/** BFS reachability closure over `funs` with early stop when all `stop-at` functions are visited (`stop-at > 0`). */
// local
/** @unique vis: !map, seen: !map */
function xaAirShakeBfsU(work: unknown, funs: unknown, vis: ReadonlyMap<unknown, unknown>, seen: ReadonlyMap<unknown, unknown>, stopAt: bigint): unknown {
  if (((stopAt > 0n) && (al_len(vis) === stopAt))) {
    return null;
  } else if ((work === null)) {
    return vis;
  } else {
    const frec = xaSbGetVal(head(work), funs);
    if ((frec === null)) {
      return xaAirShakeBfsU(tail(work), funs, vis, seen, stopAt);
    } else {
      return xaAirShakeScanU(nth(3n, frec), tail(work), funs, vis, seen, stopAt);
    }
  }
}

/** Finish AIR tree-shaking from root lists `roots` and `std-roots` using the symbol-cached `!map` BFS scanner. */
// local
function xaAirShakeFinishU(mod: unknown, roots: unknown, stdRoots: unknown): unknown {
  const funs = xaCmodXcmfuns(mod);
  if ((funs === null)) {
    return mod;
  } else {
    const names = xaCmodXcmfunord(mod);
    const vis = xaAirShakeSeed2U(stdRoots, roots, xaCmodXcmtops(mod), funs, new Map(), null, al_len(funs));
    if ((vis === null)) {
      return mod;
    } else {
      const kept = xaShakeFilterOrd(names, vis, null);
      const v = tail(tail(tail(mod)));
      return xaCmodWithV(mod, mapPut(v, 1n, kept));
    }
  }
}

