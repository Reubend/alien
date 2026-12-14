// [Alien pure view (ts) | 158 fns, 0 structs | 0 effectful]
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
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Checks whether a variable name appears in a binder symbol list (`mv-let`/`lambda`) so shadowing stops search. */
export function xaEuvSymInListP(syms: unknown, vname: unknown): unknown {
  if ((syms === null)) {
    return null;
  } else if (al_equal(al_str(head(syms)), vname)) {
    return true;
  } else {
    return xaEuvSymInListP(tail(syms), vname);
  }
}

/** Checks whether a `let` binding list shadows `vname` in its body. */
export function xaEuvBndsHasP(bnds: unknown, vname: unknown): unknown {
  if ((bnds === null)) {
    return null;
  } else {
    const b = head(bnds);
    if ((pairp(b) && al_equal(al_str(xaMacBndVar(b)), vname))) {
      return true;
    } else {
      return xaEuvBndsHasP(tail(bnds), vname);
    }
  }
}

/** Queues `let*` initializer RHSs and body onto the variable-use stack, stopping once a binding shadows `vname`. */
export function xaEuvPushLetstar(bnds: unknown, body: unknown, stk: unknown, vname: unknown): unknown {
  if ((bnds === null)) {
    return xaRevPrepend(body, stk);
  } else {
    const b = head(bnds);
    const s1 = cons(nth(1n, b), stk);
    if ((pairp(b) && al_equal(al_str(xaMacBndVar(b)), vname))) {
      return s1;
    } else {
      return xaEuvPushLetstar(tail(bnds), body, s1, vname);
    }
  }
}

/** Lexical-scope-aware explicit-stack scan testing whether `vname` occurs free in any queued expression. */
export function xaEuvLoop(stk: unknown, vname: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if (symbolp(expr)) {
      if (al_equal(al_str(expr), vname)) {
        return true;
      } else {
        return xaEuvLoop(rem, vname);
      }
    } else if ((pairp(expr) === null)) {
      return xaEuvLoop(rem, vname);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaEuvLoop(xaRevPrepend(expr, rem), vname);
      } else {
        const hn = al_str(hd);
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaEuvLoop(rem, vname);
        } else if (al_equal(hn, "let")) {
          const bnds = head(args);
          const s1 = xaPushMcRhss(bnds, rem);
          if (al_truthy(xaEuvBndsHasP(bnds, vname))) {
            return xaEuvLoop(s1, vname);
          } else {
            return xaEuvLoop(xaRevPrepend(tail(args), s1), vname);
          }
        } else if (al_equal(hn, "let*")) {
          return xaEuvLoop(xaEuvPushLetstar(head(args), tail(args), rem, vname), vname);
        } else if (al_equal(hn, "mv-let")) {
          const s1 = cons(nth(1n, args), rem);
          if (al_truthy(xaEuvSymInListP(head(args), vname))) {
            return xaEuvLoop(s1, vname);
          } else {
            return xaEuvLoop(xaRevPrepend(tail(tail(args)), s1), vname);
          }
        } else if (al_equal(hn, "lambda")) {
          if (al_truthy(xaEuvSymInListP(head(args), vname))) {
            return xaEuvLoop(rem, vname);
          } else {
            return xaEuvLoop(xaRevPrepend(tail(args), rem), vname);
          }
        } else if (al_equal(hn, "case")) {
          return xaEuvLoop(cons(head(args), xaRefScanPushCase(tail(args), rem)), vname);
        } else if (al_equal(hn, "cond")) {
          return xaEuvLoop(xaLeafCondPush(args, rem), vname);
        } else if (al_equal(hn, "__xa_setq")) {
          if (al_equal(al_str(head(args)), vname)) {
            return true;
          } else {
            return xaEuvLoop(cons(nth(1n, args), rem), vname);
          }
        } else if (al_equal(hn, "__xa_uniq")) {
          return xaEuvLoop((pairp(tail(args)) ? cons(nth(1n, args), rem) : rem), vname);
        } else if ((al_equal(hn, "if") ||
          al_equal(hn, "and") ||
          al_equal(hn, "or") ||
          al_equal(hn, "progn") ||
          al_equal(hn, "__xa_while") ||
          al_equal(hn, "catch-return") ||
          al_equal(hn, "return-val") ||
          al_equal(hn, "values") ||
          al_equal(hn, "with-arena"))) {
          return xaEuvLoop(xaRevPrepend(args, rem), vname);
        } else if (al_equal(hn, vname)) {
          return true;
        } else {
          return xaEuvLoop(xaRevPrepend(args, rem), vname);
        }
      }
    }
  }
}

/** Entry point testing whether `vname` is referenced free anywhere in an expression list (respecting shadowing). */
export function xaExprsUseVarP(exprs: unknown, vname: unknown): unknown {
  return xaEuvLoop(exprs, vname);
}

/** Queues `let*` initializers with incrementally extended shadowing sets during parameter-use counting. */
export function xaO2OrdPushLetstar(bnds: unknown, shad: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return cons(shad, stk);
  } else {
    const b = head(bnds);
    const s1 = cons(cons(nth(1n, b), shad), stk);
    const nshad = (pairp(b) ? xaAvlPut(al_str(xaMacBndVar(b)), true, shad) : shad);
    return xaO2OrdPushLetstar(tail(bnds), nshad, s1);
  }
}

/** Extracts the ordered list of initializer RHS expressions from a `let` binding list. */
export function xaO2CollectRhss(bnds: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return reverse(acc);
  } else {
    return xaO2CollectRhss(tail(bnds), cons(nth(1n, head(bnds)), acc));
  }
}

/**
 * Control-flow and dynamic-call heads (`lambda`, `__xa_setq`, `__xa_while`, `with-arena`, `catch-return`,
 * `funcall`) barred from `-O2` inlining.
 */
export function xaO2InlineBannedHeadP(hname: unknown): unknown {
  if ((al_equal(hname, "lambda") ||
    al_equal(hname, "__xa_setq") ||
    al_equal(hname, "__xa_while") ||
    al_equal(hname, "with-arena"))) {
    return true;
  } else {
    return (
      al_equal(hname, "catch-return") ||
      (al_equal(hname, "return-val") || al_equal(hname, "funcall"))
    );
  }
}

/** Bounded explicit-stack analyzer counting AST nodes (<=95), self-calls, and user calls for `-O2` inline heuristics. */
export function xaO2InlineAstLoop(stk: unknown, fname: unknown, funs: unknown, nodes: unknown, selfcnt: unknown, ucnt: unknown): unknown {
  if ((nodes > 95n)) {
    return null;
  } else if ((stk === null)) {
    return [nodes, selfcnt, ucnt];
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    const nn = (nodes + 1n);
    if ((nn > 95n)) {
      return null;
    } else if (symbolp(expr)) {
      if ((al_truthy(fname) && al_equal(al_str(expr), fname))) {
        return null;
      } else {
        return xaO2InlineAstLoop(rem, fname, funs, nn, selfcnt, ucnt);
      }
    } else if ((pairp(expr) === null)) {
      return xaO2InlineAstLoop(rem, fname, funs, nn, selfcnt, ucnt);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaO2InlineAstLoop(xaRevPrepend(expr, rem), fname, funs, nn, selfcnt, ucnt);
      } else {
        const hname = al_str(hd);
        if ((al_truthy(fname) && al_equal(hname, fname))) {
          return xaO2InlineAstLoop(xaRevPrepend(args, rem), fname, funs, nn, (selfcnt + 1n), ucnt);
        } else if (al_equal(hname, "__xa_vec_lit")) {
          return null;
        } else if (al_equal(hname, "quote")) {
          if (al_truthy(xaInlineCompoundQuoteP(args))) {
            return null;
          } else {
            return xaO2InlineAstLoop(rem, fname, funs, nn, selfcnt, ucnt);
          }
        } else if (al_truthy(xaO2InlineBannedHeadP(hname))) {
          return null;
        } else if (((al_equal(hname, "let") || al_equal(hname, "let*")) &&
          (xaO2InlineShadowIdx(head(args), fname, 0n) >= 0n))) {
          return xaO2InlineAstShadow(al_equal(hname, "let*"), args, rem, fname, funs, nn, selfcnt, ucnt);
        } else if ((al_equal(hname, "let") || al_equal(hname, "let*"))) {
          const s1 = xaPushMcRhss(head(args), rem);
          return xaO2InlineAstLoop(xaRevPrepend(tail(args), s1), fname, funs, nn, selfcnt, ucnt);
        } else if (al_equal(hname, "case")) {
          return xaO2InlineAstLoop(cons(head(args), xaRefScanPushCase(tail(args), rem)), fname, funs, nn, selfcnt, ucnt);
        } else if (al_equal(hname, "mv-let")) {
          return xaO2InlineAstLoop(xaRevPrepend(tail(args), rem), fname, funs, nn, selfcnt, ucnt);
        } else if (al_equal(hname, "cond")) {
          return xaO2InlineAstLoop(xaLeafCondPush(args, rem), fname, funs, nn, selfcnt, ucnt);
        } else {
          const nuc = ((xaSbGet(hname, funs) === null) ? ucnt : (ucnt + 1n));
          return xaO2InlineAstLoop(xaRevPrepend(args, rem), fname, funs, nn, selfcnt, nuc);
        }
      }
    }
  }
}

/**
 * Index of the first `let`/`let*` binding of `bnds` from `i` whose variable is `fname`, or -1: a local that lexically
 * shadows the inlinee's own name, so references to it in its scope are neither self-calls nor self-references.
 */
export function xaO2InlineShadowIdx(bnds: unknown, fname: unknown, i: bigint): unknown {
  if ((!pairp(bnds))) {
    return -1n;
  } else if ((al_truthy(fname) &&
    pairp(head(bnds)) &&
    symbolp(xaMacBndVar(head(bnds))) &&
    al_equal(al_str(xaMacBndVar(head(bnds))), fname))) {
    return i;
  } else {
    return xaO2InlineShadowIdx(tail(bnds), fname, al_wrap((i + 1n)));
  }
}

/**
 * xa-o2-inline-ast-loop step for a `let` (`seq` nil) or `let*` binding `fname` at xa-o2-inline-shadow-idx `k`: the
 * initializers outside the shadow's scope (all of a `let`'s, a `let*`'s up to its shadowing binding) are scanned
 * against `fname` with the rest of the stack, while the body and the later `let*` initializers are scanned first
 * with a nil name (matching no symbol, not even `||`), keeping the node, self-call and user-call budgets exact.
 */
export function xaO2InlineAstShadow(seq: unknown, args: unknown, rem: unknown, fname: unknown, funs: unknown, nn: unknown, selfcnt: unknown, ucnt: unknown): unknown {
  const bnds = head(args);
  const sp = (
    al_truthy(seq)
      ? xaBeA64ParTakeDrop(bnds, al_wrap((xaO2InlineShadowIdx(bnds, fname, 0n) + 1n)), null)
      : cons(bnds, null)
  );
  const r = xaO2InlineAstLoop(xaPushMcRhss(tail(sp), tail(args)), null, funs, nn, selfcnt, ucnt);
  if ((r === null)) {
    return null;
  } else {
    return xaO2InlineAstLoop(xaPushMcRhss(head(sp), rem), fname, funs, nth(0n, r), nth(1n, r), nth(2n, r));
  }
}

/** Increments a function's external (non-self) call-site count in the `-O2` inline cost table. */
export function xaO2CcInc(nm: unknown, cnts: unknown): unknown {
  const hit = xaSbGetVal(nm, cnts);
  return xaSbPut(nm, ((hit === null) ? 1n : (hit + 1n)), cnts);
}

/** Reads a function's tallied external call-site count (defaulting to 0). */
export function xaO2CcGet(nm: unknown, cnts: unknown): unknown {
  const hit = xaSbGetVal(nm, cnts);
  if ((hit === null)) {
    return 0n;
  } else {
    return hit;
  }
}

/** Explicit-stack call-site counter tallying non-self direct calls to every user function for `-O2` inline budgeting. */
export function xaO2CcScan(stk: unknown, curfn: unknown, funs: unknown, cnts: unknown): unknown {
  if ((stk === null)) {
    return cnts;
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if ((pairp(expr) === null)) {
      return xaO2CcScan(rem, curfn, funs, cnts);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaO2CcScan(xaRevPrepend(expr, rem), curfn, funs, cnts);
      } else {
        const hn = al_str(hd);
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaO2CcScan(rem, curfn, funs, cnts);
        } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
          const s1 = xaPushMcRhss(head(args), rem);
          return xaO2CcScan(xaRevPrepend(tail(args), s1), curfn, funs, cnts);
        } else if (al_equal(hn, "case")) {
          return xaO2CcScan(cons(head(args), xaRefScanPushCase(tail(args), rem)), curfn, funs, cnts);
        } else if (al_equal(hn, "mv-let")) {
          return xaO2CcScan(xaRevPrepend(tail(args), rem), curfn, funs, cnts);
        } else if (al_equal(hn, "cond")) {
          return xaO2CcScan(xaLeafCondPush(args, rem), curfn, funs, cnts);
        } else if (al_equal(hn, "lambda")) {
          return xaO2CcScan(xaRevPrepend(tail(args), rem), curfn, funs, cnts);
        } else {
          const ncnts = (((!(al_equal(hn, curfn))) && al_truthy(xaSbHasP(hn, funs))) ? xaO2CcInc(hn, cnts) : cnts);
          return xaO2CcScan(xaRevPrepend(args, rem), curfn, funs, ncnts);
        }
      }
    }
  }
}

/** Aggregates external call-site counts across all functions in the module. */
export function xaO2CcDefuns(names: unknown, funs: unknown, cnts: unknown): unknown {
  if ((names === null)) {
    return cnts;
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    const ncnts = xaO2CcScan(nth(3n, frec), fn, funs, cnts);
    return xaO2CcDefuns(tail(names), funs, ncnts);
  }
}

/** Predicate checking whether an AST node is a symbol matching `vname`. */
export function xaO2IsVarP(expr: unknown, vname: unknown): unknown {
  return (symbolp(expr) && al_equal(al_str(expr), vname));
}

/** Recognizes a 3-argument `(slice s i j)` call and returns its argument list for slice deforestation analysis. */
export function xaO2SliceCallP(expr: unknown): unknown {
  if ((pairp(expr) === null)) {
    return null;
  } else {
    const hd = head(expr);
    if ((symbolp(hd) && al_equal(al_str(hd), "slice") && al_equal(xaListLen(tail(expr)), 3n))) {
      return tail(expr);
    } else {
      return null;
    }
  }
}

/** Verifies a slice operand is a number or an unmutated, non-global lexical variable safe to sink across code. */
export function xaO2SimpleImmP(x: unknown, slname: unknown, mset: unknown, globs: unknown, lex: unknown): unknown {
  if (numberp(x)) {
    return true;
  } else if (symbolp(x)) {
    const nm = al_str(x);
    if ((al_equal(nm, slname) || al_equal(nm, "t") || al_equal(nm, "nil"))) {
      return null;
    } else {
      return (
        al_bool((al_bool((xaSbHasP(nm, lex) === null)) === null)) &&
        (
          al_bool((xaSbHasP(nm, mset) === null)) &&
          al_bool((xaSbHasP(stringDowncase(nm), globs) === null))
        )
      );
    }
  } else {
    return null;
  }
}

/** Extracts the string name of a symbol operand (or nil for numeric immediates) for shadowing checks. */
export function xaO2ImmName(x: unknown): unknown {
  if (symbolp(x)) {
    return al_str(x);
  } else {
    return null;
  }
}

/** Tests whether any of the slice's base string or index variables `(sn in jn)` has been shadowed in `shad`. */
export function xaO2AnyShadP(shad: unknown, sn: unknown, in_: unknown, jn: unknown): unknown {
  if ((al_truthy(sn) && (!(xaSbHasP(sn, shad) === null)))) {
    return true;
  } else if ((al_truthy(in_) && (!(xaSbHasP(in_, shad) === null)))) {
    return true;
  } else {
    return (al_truthy(jn) ? al_bool((!(xaSbHasP(jn, shad) === null))) : null);
  }
}

/** Adds one newly bound variable name to both the immediate-shadow and op-shadow sets of slice escape analysis. */
export function xaO2ScAddOne(nm: unknown, shads: unknown): unknown {
  return cons(xaAvlPut(nm, true, head(shads)), xaAvlPut(nm, true, tail(shads)));
}

/** Adds a list of bound variable symbols to both shadow sets of slice escape analysis. */
export function xaO2ScAddList(syms: unknown, shads: unknown): unknown {
  return cons(xaSymSetAddList(syms, head(shads)), xaSymSetAddList(syms, tail(shads)));
}

/** Verifies all elements of a binder list are bare symbols before slice escape traversal. */
export function xaO2ScAllSymsP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (symbolp(head(xs))) {
    return xaO2ScAllSymsP(tail(xs));
  } else {
    return null;
  }
}

/** Verifies every `let` binding pair is well-formed with a symbol binder during slice escape analysis. */
export function xaO2ScLetBndsOkP(bnds: unknown): unknown {
  if ((bnds === null)) {
    return true;
  } else {
    const b = head(bnds);
    if ((pairp(b) && pairp(tail(b)) && symbolp(xaMacBndVar(b)))) {
      return xaO2ScLetBndsOkP(tail(bnds));
    } else {
      return null;
    }
  }
}

/** Sequentially combines two `(escape-count . must-check-mode)` results, rejecting if escaping uses exceed 1. */
export function xaO2ScSeqComb(r1: unknown, r2: unknown): unknown {
  if (((r1 === null) || (r2 === null))) {
    return null;
  } else {
    const cnt = (head(r1) + head(r2));
    if ((cnt > 1n)) {
      return null;
    } else {
      const m1 = tail(r1);
      return cons(cnt, (al_equal(m1, 2n) ? 2n : (al_equal(m1, 1n) ? tail(r2) : 0n)));
    }
  }
}

/**
 * Branch-joins two slice escape results taking max escape count and min must-check guarantee (`0`=may-skip,
 * `1`=not-checked, `2`=must-check).
 */
export function xaO2ScBrComb(r1: unknown, r2: unknown): unknown {
  if (((r1 === null) || (r2 === null))) {
    return null;
  } else {
    const c1 = head(r1);
    const c2 = head(r2);
    const m1 = tail(r1);
    const m2 = tail(r2);
    return cons(((c1 > c2) ? c1 : c2), ((m1 < m2) ? m1 : m2));
  }
}

/** Evaluates a sequence of subexpressions in slice escape analysis, downgrading must-check mode on non-trap-free calls. */
export function xaO2ScSeq(xs: unknown, acc: unknown, shads: unknown, inLam: unknown, isCall: unknown, isTf: unknown, kstk: unknown, slname: unknown, sn: unknown, in_: unknown, jn: unknown): unknown {
  if ((xs === null)) {
    const res = (
      al_truthy(isCall)
        ? cons(
          head(acc),
          (al_equal(tail(acc), 2n) ? 2n : ((al_equal(tail(acc), 1n) && al_truthy(isTf)) ? 1n : 0n))
        )
        : acc
    );
    return xaO2ScCont(res, kstk, slname, sn, in_, jn);
  } else {
    return xaO2ScEval(head(xs), shads, inLam, cons([0n, acc, tail(xs), shads, inLam, isCall, isTf], kstk), slname, sn, in_, jn);
  }
}

/** Slice escape analysis dispatcher for `cond`, tracking default-clause presence to preserve must-check soundness. */
export function xaO2ScCond(cls: unknown, shads: unknown, inLam: unknown, kstk: unknown, slname: unknown, sn: unknown, in_: unknown, jn: unknown): unknown {
  if ((cls === null)) {
    return xaO2ScCont(cons(0n, 1n), kstk, slname, sn, in_, jn);
  } else {
    const cl0 = head(cls);
    if ((pairp(cl0) === null)) {
      return null;
    } else {
      const isdef = ((tail(cls) === null) ? xaCondIsDefaultP(head(cl0), xaAvlGet("t", tail(shads))) : null);
      return xaO2ScEval(head(cl0), shads, inLam, cons([7n, tail(cl0), tail(cls), isdef, shads, inLam], kstk), slname, sn, in_, jn);
    }
  }
}

/** Joins slice escape results across `case` arms, combining with `(0 . 1)` when no default arm guarantees coverage. */
export function xaO2ScCaseCls(cls: unknown, acc: unknown, hasdef: unknown, shads: unknown, inLam: unknown, kstk: unknown, slname: unknown, sn: unknown, in_: unknown, jn: unknown): unknown {
  if ((cls === null)) {
    const res = ((acc === null) ? cons(0n, 1n) : (al_truthy(hasdef) ? acc : xaO2ScBrComb(acc, cons(0n, 1n))));
    return xaO2ScCont(res, kstk, slname, sn, in_, jn);
  } else {
    const cl0 = head(cls);
    if (((pairp(cl0) === null) || (pairp(tail(cl0)) === null))) {
      return null;
    } else {
      const nd = (al_truthy(hasdef) ? hasdef : xaCaseIsDefHeadP(head(cl0)));
      return xaO2ScSeq(tail(cl0), cons(0n, 1n), shads, inLam, null, null, cons([10n, acc, tail(cls), nd, shads, inLam], kstk), slname, sn, in_, jn);
    }
  }
}

/** Threads sequential binding shadowing and escape counts across `let*` bindings and body during slice analysis. */
export function xaO2ScLetstar(acc: unknown, bnds: unknown, body: unknown, shads: unknown, inLam: unknown, kstk: unknown, slname: unknown, sn: unknown, in_: unknown, jn: unknown): unknown {
  if ((bnds === null)) {
    return xaO2ScSeq(body, cons(0n, 1n), shads, inLam, null, null, cons([4n, acc], kstk), slname, sn, in_, jn);
  } else {
    const b0 = head(bnds);
    if (((pairp(b0) === null) || (pairp(tail(b0)) === null) || (symbolp(xaMacBndVar(b0)) === null))) {
      return null;
    } else {
      const nshads = xaO2ScAddOne(al_str(xaMacBndVar(b0)), shads);
      return xaO2ScEval(nth(1n, b0), shads, inLam, cons([11n, acc, tail(bnds), body, nshads, inLam], kstk), slname, sn, in_, jn);
    }
  }
}

/**
 * Recognizes deforestable slice consumers (`slice-to-symbol`, `slice-to-string`, `sym`, `str`,
 * `map-get`/`get` key, `slice-eq`).
 */
export function xaO2ScConsumerP(hn: unknown, args: unknown, slname: unknown, immShad: unknown, opShad: unknown): unknown {
  if (((!(xaO2ShadowedP(hn, opShad) === null)) || (!(xaSbHasP(slname, immShad) === null)))) {
    return null;
  } else {
    const argc = xaListLen(args);
    if ((al_equal(argc, 1n) &&
      (al_equal(hn, "slice-to-symbol") ||
        al_equal(hn, "slice-to-string") ||
        al_equal(hn, "sym") ||
        al_equal(hn, "str")))) {
      return xaO2IsVarP(head(args), slname);
    } else if ((al_equal(argc, 2n) && (al_equal(hn, "map-get") || al_equal(hn, "get")))) {
      return xaO2IsVarP(nth(1n, args), slname);
    } else if ((al_equal(argc, 2n) && al_equal(hn, "slice-eq"))) {
      return al_or(xaO2IsVarP(head(args), slname), () => xaO2IsVarP(nth(1n, args), slname));
    } else {
      return null;
    }
  }
}

/**
 * Analyzes a deforestable slice consumer, ensuring `sn`/`in`/`jn` are unshadowed and marking guaranteed
 * bounds-check (`mode=2`).
 */
export function xaO2ScConsumer(hn: unknown, args: unknown, shads: unknown, inLam: unknown, kstk: unknown, slname: unknown, sn: unknown, in_: unknown, jn: unknown): unknown {
  const immShad = head(shads);
  if ((al_truthy(inLam) || al_truthy(xaO2AnyShadP(immShad, sn, in_, jn)))) {
    return null;
  } else if ((al_equal(hn, "slice-to-symbol") ||
    al_equal(hn, "slice-to-string") ||
    al_equal(hn, "sym") ||
    al_equal(hn, "str"))) {
    return xaO2ScCont(cons(0n, 2n), kstk, slname, sn, in_, jn);
  } else if ((al_equal(hn, "map-get") || al_equal(hn, "get"))) {
    return xaO2ScEval(head(args), shads, inLam, cons([12n], kstk), slname, sn, in_, jn);
  } else if (al_truthy(xaO2IsVarP(head(args), slname))) {
    return xaO2ScEval(nth(1n, args), shads, inLam, cons([12n], kstk), slname, sn, in_, jn);
  } else {
    return xaO2ScEval(head(args), shads, inLam, cons([12n], kstk), slname, sn, in_, jn);
  }
}

/**
 * Explicit-stack slice escape analyzer determining whether a `(slice s i j)` binding can be deforested or
 * sunk to <=1 escaping use.
 */
export function xaO2ScEval(expr: unknown, shads: unknown, inLam: unknown, kstk: unknown, slname: unknown, sn: unknown, in_: unknown, jn: unknown): unknown {
  const immShad = head(shads);
  const opShad = tail(shads);
  if (symbolp(expr)) {
    if ((al_equal(al_str(expr), slname) && (xaSbHasP(slname, immShad) === null))) {
      if ((al_truthy(inLam) ||
        al_truthy(xaO2AnyShadP(immShad, sn, in_, jn)) ||
        (!(xaO2ShadowedP("slice", opShad) === null)))) {
        return null;
      } else {
        return xaO2ScCont(cons(1n, 2n), kstk, slname, sn, in_, jn);
      }
    } else {
      return xaO2ScCont(cons(0n, 1n), kstk, slname, sn, in_, jn);
    }
  } else if ((pairp(expr) === null)) {
    return xaO2ScCont(cons(0n, 1n), kstk, slname, sn, in_, jn);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((symbolp(hd) === null)) {
      return xaO2ScSeq(expr, cons(0n, 1n), shads, inLam, true, null, kstk, slname, sn, in_, jn);
    } else {
      const hn = al_str(hd);
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaO2ScCont(cons(0n, 1n), kstk, slname, sn, in_, jn);
      } else if ((al_equal(hn, slname) && (xaSbHasP(slname, immShad) === null))) {
        return null;
      } else if (al_truthy(xaO2ScConsumerP(hn, args, slname, immShad, opShad))) {
        return xaO2ScConsumer(hn, args, shads, inLam, kstk, slname, sn, in_, jn);
      } else {
        return xaO2ScForm(hn, args, shads, inLam, kstk, slname, sn, in_, jn);
      }
    }
  }
}

/** Special-form dispatcher for `-O2` slice escape analysis across branches, `let*`, `mv-let`, `lambda`, and calls. */
export function xaO2ScForm(hn: unknown, args: unknown, shads: unknown, inLam: unknown, kstk: unknown, slname: unknown, sn: unknown, in_: unknown, jn: unknown): unknown {
  const immShad = head(shads);
  const opShad = tail(shads);
  if (al_equal(hn, "if")) {
    const argc = xaListLen(args);
    if (al_equal(argc, 2n)) {
      return xaO2ScEval(head(args), shads, inLam, cons([1n, nth(1n, args), null, null, shads, inLam], kstk), slname, sn, in_, jn);
    } else if (al_equal(argc, 3n)) {
      return xaO2ScEval(head(args), shads, inLam, cons([1n, nth(1n, args), nth(2n, args), true, shads, inLam], kstk), slname, sn, in_, jn);
    } else {
      return null;
    }
  } else if (al_equal(hn, "progn")) {
    return xaO2ScSeq(args, cons(0n, 1n), shads, inLam, null, null, kstk, slname, sn, in_, jn);
  } else if ((al_equal(hn, "and") || al_equal(hn, "or"))) {
    if ((args === null)) {
      return xaO2ScCont(cons(0n, 1n), kstk, slname, sn, in_, jn);
    } else if ((tail(args) === null)) {
      return xaO2ScEval(head(args), shads, inLam, kstk, slname, sn, in_, jn);
    } else {
      return xaO2ScEval(head(args), shads, inLam, cons([6n, cons(stringToSymbol(hn), tail(args)), shads, inLam], kstk), slname, sn, in_, jn);
    }
  } else if (al_equal(hn, "cond")) {
    return xaO2ScCond(args, shads, inLam, kstk, slname, sn, in_, jn);
  } else if (al_equal(hn, "case")) {
    if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
      return null;
    } else {
      return xaO2ScEval(head(args), shads, inLam, cons([9n, tail(args), shads, inLam], kstk), slname, sn, in_, jn);
    }
  } else if (al_equal(hn, "let")) {
    if (((pairp(args) === null) ||
      (pairp(tail(args)) === null) ||
      (xaO2ScLetBndsOkP(head(args)) === null))) {
      return null;
    } else {
      const bnds = head(args);
      const nshads = xaO2ScAddList(xaCapLetNames(bnds, null), shads);
      return xaO2ScSeq(xaO2CollectRhss(bnds, null), cons(0n, 1n), shads, inLam, null, null, cons([5n, tail(args), nshads, inLam], kstk), slname, sn, in_, jn);
    }
  } else if (al_equal(hn, "let*")) {
    if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
      return null;
    } else {
      return xaO2ScLetstar(cons(0n, 1n), head(args), tail(args), shads, inLam, kstk, slname, sn, in_, jn);
    }
  } else if (al_equal(hn, "mv-let")) {
    if (((pairp(args) === null) ||
      (pairp(tail(args)) === null) ||
      (pairp(tail(tail(args))) === null) ||
      (xaO2ScAllSymsP(head(args)) === null))) {
      return null;
    } else {
      const nshads = xaO2ScAddList(head(args), shads);
      return xaO2ScEval(nth(1n, args), shads, inLam, cons([5n, tail(tail(args)), nshads, inLam], kstk), slname, sn, in_, jn);
    }
  } else if (al_equal(hn, "lambda")) {
    if (((pairp(args) === null) || (xaO2ScAllSymsP(head(args)) === null))) {
      return null;
    } else {
      const nshads = xaO2ScAddList(head(args), shads);
      return xaO2ScSeq(tail(args), cons(0n, 1n), nshads, true, null, null, cons([13n], kstk), slname, sn, in_, jn);
    }
  } else if ((al_equal(hn, "__xa_while") || al_equal(hn, "with-arena"))) {
    return null;
  } else if (al_equal(hn, "__xa_uniq")) {
    if (pairp(tail(args))) {
      return xaO2ScEval(nth(1n, args), shads, inLam, kstk, slname, sn, in_, jn);
    } else {
      return null;
    }
  } else if ((al_equal(hn, "catch-return") || al_equal(hn, "return-val"))) {
    if ((pairp(args) === null)) {
      return null;
    } else {
      return xaO2ScSeq(tail(args), cons(0n, 1n), shads, true, null, null, cons([14n], kstk), slname, sn, in_, jn);
    }
  } else if (al_equal(hn, "__xa_setq")) {
    if (((pairp(args) === null) || (symbolp(head(args)) === null) || (pairp(tail(args)) === null))) {
      return null;
    } else if ((al_equal(al_str(head(args)), slname) && (xaSbHasP(slname, immShad) === null))) {
      return null;
    } else {
      return xaO2ScSeq(tail(args), cons(0n, 1n), shads, inLam, true, null, kstk, slname, sn, in_, jn);
    }
  } else if (al_equal(hn, "values")) {
    return xaO2ScSeq(args, cons(0n, 1n), shads, inLam, true, true, kstk, slname, sn, in_, jn);
  } else {
    const istf = ((xaO2ShadowedP(hn, opShad) === null) ? xaO2TrapfreeOpP(hn, xaListLen(args)) : null);
    return xaO2ScSeq(args, cons(0n, 1n), shads, inLam, true, istf, kstk, slname, sn, in_, jn);
  }
}

/** Continuation machine for `xa-o2-sc-eval` combining sequential and branch `(escape-count . must-check)` summaries. */
export function xaO2ScCont(val: unknown, kstk: unknown, slname: unknown, sn: unknown, in_: unknown, jn: unknown): unknown {
  if ((val === null)) {
    return null;
  } else if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const nacc = xaO2ScSeqComb(nth(1n, fr), val);
      if ((nacc === null)) {
        return null;
      } else {
        const todo = nth(2n, fr);
        if ((todo === null)) {
          const res = (
            al_truthy(nth(5n, fr))
              ? cons(
                head(nacc),
                (al_equal(tail(nacc), 2n) ? 2n : ((al_equal(tail(nacc), 1n) && al_truthy(nth(6n, fr))) ? 1n : 0n))
              )
              : nacc
          );
          return xaO2ScCont(res, rem, slname, sn, in_, jn);
        } else {
          return xaO2ScEval(head(todo), nth(3n, fr), nth(4n, fr), cons([0n, nacc, tail(todo), nth(3n, fr), nth(4n, fr), nth(5n, fr), nth(6n, fr)], rem), slname, sn, in_, jn);
        }
      }
    } else if (al_equal(kind, 1n)) {
      if ((nth(3n, fr) === null)) {
        return xaO2ScEval(nth(1n, fr), nth(4n, fr), nth(5n, fr), cons([15n, val], rem), slname, sn, in_, jn);
      } else {
        return xaO2ScEval(nth(1n, fr), nth(4n, fr), nth(5n, fr), cons([2n, val, nth(2n, fr), nth(4n, fr), nth(5n, fr)], rem), slname, sn, in_, jn);
      }
    } else if (al_equal(kind, 2n)) {
      return xaO2ScEval(nth(2n, fr), nth(3n, fr), nth(4n, fr), cons([3n, nth(1n, fr), val], rem), slname, sn, in_, jn);
    } else if (al_equal(kind, 3n)) {
      return xaO2ScCont(xaO2ScSeqComb(nth(1n, fr), xaO2ScBrComb(nth(2n, fr), val)), rem, slname, sn, in_, jn);
    } else if (al_equal(kind, 4n)) {
      return xaO2ScCont(xaO2ScSeqComb(nth(1n, fr), val), rem, slname, sn, in_, jn);
    } else if (al_equal(kind, 5n)) {
      return xaO2ScSeq(nth(1n, fr), cons(0n, 1n), nth(2n, fr), nth(3n, fr), null, null, cons([4n, val], rem), slname, sn, in_, jn);
    } else if (al_equal(kind, 6n)) {
      return xaO2ScEval(nth(1n, fr), nth(2n, fr), nth(3n, fr), cons([15n, val], rem), slname, sn, in_, jn);
    } else if (al_equal(kind, 7n)) {
      if (al_truthy(nth(3n, fr))) {
        return xaO2ScSeq(nth(1n, fr), cons(0n, 1n), nth(4n, fr), nth(5n, fr), null, null, cons([4n, val], rem), slname, sn, in_, jn);
      } else {
        return xaO2ScSeq(nth(1n, fr), cons(0n, 1n), nth(4n, fr), nth(5n, fr), null, null, cons([8n, val, nth(2n, fr), nth(4n, fr), nth(5n, fr)], rem), slname, sn, in_, jn);
      }
    } else if (al_equal(kind, 8n)) {
      return xaO2ScCond(nth(2n, fr), nth(3n, fr), nth(4n, fr), cons([3n, nth(1n, fr), val], rem), slname, sn, in_, jn);
    } else if (al_equal(kind, 9n)) {
      return xaO2ScCaseCls(nth(1n, fr), null, null, nth(2n, fr), nth(3n, fr), cons([4n, val], rem), slname, sn, in_, jn);
    } else if (al_equal(kind, 10n)) {
      const nacc = ((nth(1n, fr) === null) ? val : xaO2ScBrComb(nth(1n, fr), val));
      if ((nacc === null)) {
        return null;
      } else {
        return xaO2ScCaseCls(nth(2n, fr), nacc, nth(3n, fr), nth(4n, fr), nth(5n, fr), rem, slname, sn, in_, jn);
      }
    } else if (al_equal(kind, 11n)) {
      const nacc = xaO2ScSeqComb(nth(1n, fr), val);
      if ((nacc === null)) {
        return null;
      } else {
        return xaO2ScLetstar(nacc, nth(2n, fr), nth(3n, fr), nth(4n, fr), nth(5n, fr), rem, slname, sn, in_, jn);
      }
    } else if (al_equal(kind, 12n)) {
      return xaO2ScCont(xaO2ScSeqComb(val, cons(0n, 2n)), rem, slname, sn, in_, jn);
    } else if (al_equal(kind, 13n)) {
      return xaO2ScCont(cons(head(val), 1n), rem, slname, sn, in_, jn);
    } else if (al_equal(kind, 14n)) {
      return xaO2ScCont(cons(head(val), 0n), rem, slname, sn, in_, jn);
    } else {
      return xaO2ScCont(xaO2ScSeqComb(nth(1n, fr), xaO2ScBrComb(val, cons(0n, 1n))), rem, slname, sn, in_, jn);
    }
  }
}

/** Explicit-stack list rewriter used during `-O2` slice deforestation and slice sinking. */
export function xaO2SrwList(xs: unknown, shads: unknown, kstk: unknown, slname: unknown, s: unknown, i: unknown, j: unknown): unknown {
  if ((xs === null)) {
    return xaO2SrwCont(null, kstk, slname, s, i, j);
  } else {
    return xaO2SrwEval(head(xs), shads, cons([0n, null, tail(xs), shads], kstk), slname, s, i, j);
  }
}

/** Explicit-stack rewriter substituting slice consumers across `case` clause bodies. */
export function xaO2SrwClauses(cls: unknown, shads: unknown, kstk: unknown, slname: unknown, s: unknown, i: unknown, j: unknown): unknown {
  if ((cls === null)) {
    return xaO2SrwCont(null, kstk, slname, s, i, j);
  } else {
    const cl0 = head(cls);
    return xaO2SrwList(tail(cl0), shads, cons([4n, null, tail(cls), head(cl0), shads], kstk), slname, s, i, j);
  }
}

/** Explicit-stack slice rewriter for `let*` threading sequential shadowing across bindings and body. */
export function xaO2SrwLetstar(bnds: unknown, body: unknown, shads: unknown, kstk: unknown, slname: unknown, s: unknown, i: unknown, j: unknown): unknown {
  if ((bnds === null)) {
    return xaO2SrwList(body, shads, cons([1n, [sym("let*"), null]], kstk), slname, s, i, j);
  } else {
    const b0 = head(bnds);
    return xaO2SrwEval(nth(1n, b0), shads, cons([2n, sym("let*"), null, tail(bnds), body, head(b0), shads, true], kstk), slname, s, i, j);
  }
}

/**
 * Explicit-stack `-O2` slice rewriter replacing escaping refs with `(slice s i j)` and consumers with
 * zero-alloc range ops.
 */
export function xaO2SrwEval(expr: unknown, shads: unknown, kstk: unknown, slname: unknown, s: unknown, i: unknown, j: unknown): unknown {
  const immShad = head(shads);
  const opShad = tail(shads);
  if (symbolp(expr)) {
    if ((al_equal(al_str(expr), slname) && (xaSbHasP(slname, immShad) === null))) {
      return xaO2SrwCont([sym("slice"), s, i, j], kstk, slname, s, i, j);
    } else {
      return xaO2SrwCont(expr, kstk, slname, s, i, j);
    }
  } else if ((pairp(expr) === null)) {
    return xaO2SrwCont(expr, kstk, slname, s, i, j);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((symbolp(hd) === null)) {
      return xaO2SrwList(expr, shads, kstk, slname, s, i, j);
    } else {
      const hn = al_str(hd);
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaO2SrwCont(expr, kstk, slname, s, i, j);
      } else if (al_truthy(xaO2ScConsumerP(hn, args, slname, immShad, opShad))) {
        return xaO2SrwConsumer(hn, args, shads, kstk, slname, s, i, j);
      } else {
        return xaO2SrwForm(hd, hn, args, shads, kstk, slname, s, i, j);
      }
    }
  }
}

/**
 * Rewrites a deforestable slice consumer into `__xa_str_range_to_sym`, `__xa_str_range_to_str`,
 * `__xa_map_get_str_range`, or `__xa_str_range_eq`.
 */
export function xaO2SrwConsumer(hn: unknown, args: unknown, shads: unknown, kstk: unknown, slname: unknown, s: unknown, i: unknown, j: unknown): unknown {
  if ((al_equal(hn, "slice-to-symbol") || al_equal(hn, "sym"))) {
    return xaO2SrwCont([sym("__xa_str_range_to_sym"), s, i, j], kstk, slname, s, i, j);
  } else if ((al_equal(hn, "slice-to-string") || al_equal(hn, "str"))) {
    return xaO2SrwCont([sym("__xa_str_range_to_str"), s, i, j], kstk, slname, s, i, j);
  } else if ((al_equal(hn, "map-get") || al_equal(hn, "get"))) {
    return xaO2SrwEval(head(args), shads, cons([6n, s, i, j], kstk), slname, s, i, j);
  } else if (al_truthy(xaO2IsVarP(head(args), slname))) {
    return xaO2SrwEval(nth(1n, args), shads, cons([7n, s, i, j], kstk), slname, s, i, j);
  } else {
    return xaO2SrwEval(head(args), shads, cons([7n, s, i, j], kstk), slname, s, i, j);
  }
}

/**
 * Special-form dispatcher for `-O2` slice sinking/deforestation preserving lexical shadowing across `let*`,
 * `mv-let`, and `lambda`.
 */
export function xaO2SrwForm(hd: unknown, hn: unknown, args: unknown, shads: unknown, kstk: unknown, slname: unknown, s: unknown, i: unknown, j: unknown): unknown {
  if (al_equal(hn, "let")) {
    const bnds = head(args);
    if ((bnds === null)) {
      return xaO2SrwList(tail(args), shads, cons([1n, [hd, null]], kstk), slname, s, i, j);
    } else {
      const b0 = head(bnds);
      return xaO2SrwEval(nth(1n, b0), shads, cons([2n, hd, null, tail(bnds), tail(args), head(b0), shads, null], kstk), slname, s, i, j);
    }
  } else if (al_equal(hn, "let*")) {
    return xaO2SrwLetstar(head(args), tail(args), shads, kstk, slname, s, i, j);
  } else if (al_equal(hn, "cond")) {
    if ((args === null)) {
      return xaO2SrwCont([hd], kstk, slname, s, i, j);
    } else {
      return xaO2SrwList(head(args), shads, cons([3n, null, tail(args), shads], cons([1n, [hd]], kstk)), slname, s, i, j);
    }
  } else if (al_equal(hn, "case")) {
    return xaO2SrwEval(head(args), shads, cons([5n, hd, tail(args), shads], kstk), slname, s, i, j);
  } else if (al_equal(hn, "mv-let")) {
    const vars = head(args);
    const nshads = xaO2ScAddList(vars, shads);
    return xaO2SrwEval(nth(1n, args), shads, cons([8n, vars, tail(tail(args)), nshads], kstk), slname, s, i, j);
  } else if (al_equal(hn, "lambda")) {
    const nshads = xaO2ScAddList(head(args), shads);
    return xaO2SrwList(tail(args), nshads, cons([1n, [hd, head(args)]], kstk), slname, s, i, j);
  } else if ((al_equal(hn, "__xa_setq") || al_equal(hn, "__xa_uniq"))) {
    return xaO2SrwList(tail(args), shads, cons([1n, [hd, head(args)]], kstk), slname, s, i, j);
  } else {
    return xaO2SrwList(args, shads, cons([1n, [hd]], kstk), slname, s, i, j);
  }
}

/**
 * Continuation handler for `xa-o2-srw-eval` rebuilding rewritten forms and range-specialized
 * `map-get`/`slice-eq` calls.
 */
export function xaO2SrwCont(val: unknown, kstk: unknown, slname: unknown, s: unknown, i: unknown, j: unknown): unknown {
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
        return xaO2SrwCont(reverse(ndone), rem, slname, s, i, j);
      } else {
        return xaO2SrwEval(head(todo), nth(3n, fr), cons([0n, ndone, tail(todo), nth(3n, fr)], rem), slname, s, i, j);
      }
    } else if (al_equal(kind, 1n)) {
      return xaO2SrwCont(xaAppendFast(nth(1n, fr), val), rem, slname, s, i, j);
    } else if (al_equal(kind, 2n)) {
      const hd = nth(1n, fr);
      const vsym = nth(5n, fr);
      const ndone = cons([vsym, val], nth(2n, fr));
      const btodo = nth(3n, fr);
      const body = nth(4n, fr);
      const cshads = nth(6n, fr);
      const isstar = nth(7n, fr);
      const bname = al_str(xaMacBndVar([vsym, null]));
      const nshads = (al_truthy(isstar) ? xaO2ScAddOne(bname, cshads) : cshads);
      if ((btodo === null)) {
        const rbnds = reverse(ndone);
        const fshads = (al_truthy(isstar) ? nshads : xaO2ScAddList(xaCapLetNames(rbnds, null), cshads));
        return xaO2SrwList(body, fshads, cons([1n, [hd, rbnds]], rem), slname, s, i, j);
      } else {
        const bn = head(btodo);
        return xaO2SrwEval(nth(1n, bn), nshads, cons([2n, hd, ndone, tail(btodo), body, head(bn), nshads, isstar], rem), slname, s, i, j);
      }
    } else if (al_equal(kind, 3n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaO2SrwCont(reverse(ndone), rem, slname, s, i, j);
      } else {
        return xaO2SrwList(head(todo), nth(3n, fr), cons([3n, ndone, tail(todo), nth(3n, fr)], rem), slname, s, i, j);
      }
    } else if (al_equal(kind, 4n)) {
      const ncl = cons(nth(3n, fr), val);
      const ndone = cons(ncl, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaO2SrwCont(reverse(ndone), rem, slname, s, i, j);
      } else {
        const nxt = head(todo);
        return xaO2SrwList(tail(nxt), nth(4n, fr), cons([4n, ndone, tail(todo), head(nxt), nth(4n, fr)], rem), slname, s, i, j);
      }
    } else if (al_equal(kind, 5n)) {
      return xaO2SrwClauses(nth(2n, fr), nth(3n, fr), cons([1n, [nth(1n, fr), val]], rem), slname, s, i, j);
    } else if (al_equal(kind, 6n)) {
      return xaO2SrwCont([sym("__xa_map_get_str_range"), val, nth(1n, fr), nth(2n, fr), nth(3n, fr)], rem, slname, s, i, j);
    } else if (al_equal(kind, 7n)) {
      return xaO2SrwCont([sym("__xa_str_range_eq"), nth(1n, fr), nth(2n, fr), nth(3n, fr), val], rem, slname, s, i, j);
    } else {
      return xaO2SrwList(nth(2n, fr), nth(3n, fr), cons([1n, [sym("mv-let"), nth(1n, fr), val]], rem), slname, s, i, j);
    }
  }
}

/** Tests whether an AST expression is statically falsy (`nil` or `'nil`). */
export function xaO2IsFalseLitP(x: unknown): unknown {
  if ((x === null)) {
    return true;
  } else {
    return (
      pairp(x) &&
      (symbolp(head(x)) && (al_equal(al_str(head(x)), "quote") && al_bool((nth(1n, x) === null))))
    );
  }
}

/** Recognizes syntactically pure atomic expressions (literals, symbols, `quote`, and `__xa_vec_lit`). */
export function xaO2PureAtomP(e: unknown): unknown {
  return (
    al_bool((e === null)) ||
    (
      numberp(e) ||
      (
        stringp(e) ||
        (
          symbolp(e) ||
          (
            pairp(e) &&
            (
              symbolp(head(e)) &&
              (al_equal(al_str(head(e)), "quote") || al_equal(al_str(head(e)), "__xa_vec_lit"))
            )
          )
        )
      )
    )
  );
}

/** Verifies an atomic expression is pure and (if a symbol) lexically bound or `t`, avoiding unbound-variable traps. */
export function xaO2PureAtomLexP(e: unknown, lex: unknown): unknown {
  if (symbolp(e)) {
    const nm = al_str(e);
    return (al_equal(nm, "t") || al_bool((!(xaSbHasP(nm, lex) === null))));
  } else {
    return xaO2PureAtomP(e);
  }
}

/** Checks that every element in an argument list satisfies `xa-o2-pure-atom-lex-p`. */
export function xaO2AllPureLexP(xs: unknown, lex: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xaO2PureAtomLexP(head(xs), lex))) {
    return xaO2AllPureLexP(tail(xs), lex);
  } else {
    return null;
  }
}

/** Tests whether an AST literal is an integer fitting in Alien's 61-bit tagged fixnum range. */
export function xaO2FixnumLitP(x: unknown): unknown {
  return (numberp(x) ? xaFixnumFits(x) : null);
}

/** Extracts the inner operand of an unshadowed 1-arg `(not x)` or `(null x)` call for `if` branch inversion. */
export function xaO2NotCallArg(c: unknown, shad: unknown): unknown {
  if ((pairp(c) && symbolp(head(c)) && pairp(tail(c)) && (tail(tail(c)) === null))) {
    const hn = al_str(head(c));
    if (((al_equal(hn, "not") || al_equal(hn, "null")) && (xaO2ShadowedP(hn, shad) === null))) {
      return tail(c);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Tests whether an AST expression is statically truthy (unshadowed `t`, number, string, vector lit, or non-nil quote). */
export function xaO2IsTrueLitP(x: unknown, shad: unknown): unknown {
  if ((((xaSbHasP("t", shad) === null) && al_eq(x, true)) || numberp(x) || stringp(x))) {
    return true;
  } else {
    return (
      pairp(x) &&
      (
        symbolp(head(x)) &&
        (
          al_equal(al_str(head(x)), "__xa_vec_lit") ||
          (al_equal(al_str(head(x)), "quote") && al_bool((!(nth(1n, x) === null))))
        )
      )
    );
  }
}

/**
 * Bottom-up `-O2` `if` simplifier folding constant conditions and eliminating `(not ...)`/`(null ...)` by
 * swapping branches.
 */
export function xaO2SimplifyIf(hd: unknown, args: unknown, argc: unknown, shad: unknown): unknown {
  if (al_equal(argc, 2n)) {
    const tst = head(args);
    const thn = nth(1n, args);
    if (al_truthy(xaO2IsTrueLitP(tst, shad))) {
      return thn;
    } else if (al_truthy(xaO2IsFalseLitP(tst))) {
      return null;
    } else {
      const na = xaO2NotCallArg(tst, shad);
      if ((na === null)) {
        return cons(hd, args);
      } else {
        const x = head(na);
        if (al_truthy(xaO2IsTrueLitP(x, shad))) {
          return null;
        } else if (al_truthy(xaO2IsFalseLitP(x))) {
          return thn;
        } else {
          return [sym("if"), x, null, thn];
        }
      }
    }
  } else if (al_equal(argc, 3n)) {
    const tst = head(args);
    const thn = nth(1n, args);
    const els = nth(2n, args);
    if (al_truthy(xaO2IsTrueLitP(tst, shad))) {
      return thn;
    } else if (al_truthy(xaO2IsFalseLitP(tst))) {
      return els;
    } else {
      const na = xaO2NotCallArg(tst, shad);
      if ((na === null)) {
        return cons(hd, args);
      } else {
        const x = head(na);
        if (al_truthy(xaO2IsTrueLitP(x, shad))) {
          return els;
        } else if (al_truthy(xaO2IsFalseLitP(x))) {
          return thn;
        } else {
          return [sym("if"), x, els, thn];
        }
      }
    }
  } else {
    return cons(hd, args);
  }
}

/** Bottom-up `-O2` constant folder for 2-arg `fx*` arithmetic, comparisons, bitwise ops, and overflow-checked shifts. */
export function xaO2SimplifyFx2(hd: unknown, hn: unknown, a: unknown, b: unknown, shad: unknown): unknown {
  if ((al_equal(hn, "fx+") || al_equal(hn, "fx-") || al_equal(hn, "fx*"))) {
    if ((al_truthy(xaO2FixnumLitP(a)) && al_truthy(xaO2FixnumLitP(b)))) {
      const r = (al_equal(hn, "fx+") ? (a + b) : (al_equal(hn, "fx-") ? (a - b) : (a * b)));
      if (al_truthy(xaFixnumFits(r))) {
        return r;
      } else {
        return [hd, a, b];
      }
    } else {
      return [hd, a, b];
    }
  } else if ((al_equal(hn, "fx<") ||
    al_equal(hn, "fx>") ||
    al_equal(hn, "fx<=") ||
    al_equal(hn, "fx>=") ||
    al_equal(hn, "fx="))) {
    if ((al_truthy(xaO2FixnumLitP(a)) && al_truthy(xaO2FixnumLitP(b)))) {
      if (al_equal(hn, "fx<")) {
        if ((a < b)) {
          return [sym("quote"), true];
        } else {
          return null;
        }
      } else if (al_equal(hn, "fx>")) {
        if ((a > b)) {
          return [sym("quote"), true];
        } else {
          return null;
        }
      } else if (al_equal(hn, "fx<=")) {
        if ((a <= b)) {
          return [sym("quote"), true];
        } else {
          return null;
        }
      } else if (al_equal(hn, "fx>=")) {
        if ((a >= b)) {
          return [sym("quote"), true];
        } else {
          return null;
        }
      } else if ((a === b)) {
        return [sym("quote"), true];
      } else {
        return null;
      }
    } else {
      return [hd, a, b];
    }
  } else if ((al_equal(hn, "fxand") || al_equal(hn, "fxor") || al_equal(hn, "fxxor"))) {
    if ((al_truthy(xaO2FixnumLitP(a)) && al_truthy(xaO2FixnumLitP(b)))) {
      const r = (al_equal(hn, "fxand") ? (a & b) : (al_equal(hn, "fxor") ? (a | b) : (a ^ b)));
      if (al_truthy(xaFixnumFits(r))) {
        return r;
      } else {
        return [hd, a, b];
      }
    } else {
      return [hd, a, b];
    }
  } else if ((al_equal(hn, "fxshl") || al_equal(hn, "fxshr"))) {
    if ((al_truthy(xaO2FixnumLitP(a)) && al_truthy(xaO2FixnumLitP(b)) && (b >= 0n) && (b <= 60n))) {
      if (al_equal(hn, "fxshl")) {
        const r = al_wrap((a << (b & 63n)));
        if ((al_truthy(xaFixnumFits(r)) && al_equal((r >> (b & 63n)), a))) {
          return r;
        } else {
          return [hd, a, b];
        }
      } else {
        const r = (a >> (b & 63n));
        if (al_truthy(xaFixnumFits(r))) {
          return r;
        } else {
          return [hd, a, b];
        }
      }
    } else {
      return [hd, a, b];
    }
  } else {
    return [hd, a, b];
  }
}

/**
 * Bottom-up `-O2` scalar replacement (SRA): folds `car`/`cdr` of `cons`, `vec-ref`/`at`/raw-ref of
 * constructors, and `vec-len`/`len` when discarded args are pure.
 */
export function xaO2SimplifySra(hd: unknown, hn: unknown, args: unknown, argc: unknown, shad: unknown): unknown {
  if ((al_equal(argc, 1n) && (al_equal(hn, "car") || al_equal(hn, "cdr")))) {
    const inner = head(args);
    if ((pairp(inner) &&
      symbolp(head(inner)) &&
      (xaO2ShadowedP(al_str(head(inner)), shad) === null) &&
      al_equal(al_str(head(inner)), "cons") &&
      al_equal(xaListLen(tail(inner)), 2n))) {
      const a = nth(1n, inner);
      const b = nth(2n, inner);
      if (al_equal(hn, "car")) {
        if (al_truthy(xaO2PureAtomLexP(b, shad))) {
          return a;
        } else {
          return cons(hd, args);
        }
      } else if (al_truthy(xaO2PureAtomLexP(a, shad))) {
        return b;
      } else {
        return cons(hd, args);
      }
    } else {
      return cons(hd, args);
    }
  } else if ((al_equal(argc, 2n) &&
    (al_equal(hn, "vec-ref") ||
      al_equal(hn, "at") ||
      al_equal(hn, "__xa_raw_f64_ref") ||
      al_equal(hn, "__xa_raw_i64_ref")))) {
    const varg = head(args);
    const idx = nth(1n, args);
    if ((pairp(varg) &&
      symbolp(head(varg)) &&
      (xaO2ShadowedP(al_str(head(varg)), shad) === null) &&
      al_truthy((al_equal(hn, "__xa_raw_f64_ref") ? al_equal(al_str(head(varg)), "__xa_raw_f64_struct") : (al_equal(hn, "__xa_raw_i64_ref") ? al_equal(al_str(head(varg)), "__xa_raw_i64_struct") : al_equal(al_str(head(varg)), "vec")))))) {
      const vargs = tail(varg);
      const minidx = ((al_equal(hn, "__xa_raw_f64_ref") || al_equal(hn, "__xa_raw_i64_ref")) ? 1n : 0n);
      if ((numberp(idx) &&
        (idx >= minidx) &&
        (idx < xaListLen(vargs)) &&
        al_truthy(xaO2AllPureLexP(vargs, shad)))) {
        return nth(idx, vargs);
      } else {
        return cons(hd, args);
      }
    } else {
      return cons(hd, args);
    }
  } else if ((al_equal(argc, 1n) && (al_equal(hn, "vec-len") || al_equal(hn, "len")))) {
    const varg = head(args);
    if ((pairp(varg) &&
      symbolp(head(varg)) &&
      (xaO2ShadowedP(al_str(head(varg)), shad) === null) &&
      (al_equal(al_str(head(varg)), "vec") ||
        al_equal(al_str(head(varg)), "__xa_raw_f64_struct") ||
        al_equal(al_str(head(varg)), "__xa_raw_i64_struct")))) {
      const vargs = tail(varg);
      if (al_truthy(xaO2AllPureLexP(vargs, shad))) {
        return xaListLen(vargs);
      } else {
        return cons(hd, args);
      }
    } else {
      return cons(hd, args);
    }
  } else {
    return cons(hd, args);
  }
}

/** Recognizes compile-time constant atomic expressions (nil, numbers, strings, `quote`, `__xa_vec_lit`). */
export function xaO2ConstAtomP(e: unknown): unknown {
  return (
    al_bool((e === null)) ||
    (
      numberp(e) ||
      (
        stringp(e) ||
        (
          pairp(e) &&
          (
            symbolp(head(e)) &&
            (al_equal(al_str(head(e)), "quote") || al_equal(al_str(head(e)), "__xa_vec_lit"))
          )
        )
      )
    )
  );
}

/** Checks whether a builtin/special name is shadowed either lexically (`hn`) or flow-insensitively (`" b:<hn>"`). */
export function xaO2ShadowedP(hn: unknown, shad: unknown): unknown {
  return (
    al_bool((!(xaSbHasP(hn, shad) === null))) ||
    al_bool((!(xaSbHasP((" b:" + hn), shad) === null)))
  );
}

/**
 * Builtin-name shadowing, flow-insensitive per function: every parameter / let / let* / mv-let / lambda binder
 * named like a builtin and every user function named like a builtin is recorded under " b:<name>", so no
 * -O2 rewrite or analysis keyed on a builtin name fires where a local or user definition wins (Lisp-1).
 * Marks a builtin name under `" b:<name>"` in the flow-insensitive shadow set if it matches an entry in
 * `xa-builtin-info`.
 */
export function xaO2BshadPut(nm: unknown, acc: unknown): unknown {
  if ((xaBuiltinInfo(nm) === null)) {
    return acc;
  } else {
    return xaAvlPut((" b:" + nm), true, acc);
  }
}

/** Records any parameter or binder names that shadow builtins into the `" b:"` shadow set. */
export function xaO2BshadNames(nms: unknown, acc: unknown): unknown {
  if ((nms === null)) {
    return acc;
  } else {
    const p = head(nms);
    return xaO2BshadNames(tail(nms), xaO2BshadPut(al_str((pairp(p) ? head(p) : p)), acc));
  }
}

/** Records any `let`/`let*` binding variable names that shadow builtins into the `" b:"` shadow set. */
export function xaO2BshadBnds(bnds: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return acc;
  } else {
    return xaO2BshadBnds(tail(bnds), xaO2BshadPut(al_str(xaMacBndVar(head(bnds))), acc));
  }
}

/** Records all top-level user function names that shadow builtins into the `" b:"` shadow set. */
export function xaO2BshadFns(fnames: unknown, acc: unknown): unknown {
  if ((fnames === null)) {
    return acc;
  } else {
    return xaO2BshadFns(tail(fnames), xaO2BshadPut(al_str(head(fnames)), acc));
  }
}

/** Explicit-stack scan collecting every local binder in a function body that shadows a builtin name (Lisp-1 hygiene). */
export function xaO2BshadLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if ((pairp(expr) === null)) {
      return xaO2BshadLoop(rem, acc);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaO2BshadLoop(xaRevPrepend(expr, rem), acc);
      } else {
        const hn = al_str(hd);
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaO2BshadLoop(rem, acc);
        } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
          return xaO2BshadLoop(xaRevPrepend(tail(args), xaPushMcRhss(head(args), rem)), xaO2BshadBnds(head(args), acc));
        } else if (al_equal(hn, "mv-let")) {
          return xaO2BshadLoop(cons(nth(1n, args), xaRevPrepend(tail(tail(args)), rem)), xaO2BshadNames(head(args), acc));
        } else if (al_equal(hn, "lambda")) {
          return xaO2BshadLoop(xaRevPrepend(tail(args), rem), xaO2BshadNames(head(args), acc));
        } else if (al_equal(hn, "cond")) {
          return xaO2BshadLoop(xaLeafCondPush(args, rem), acc);
        } else if (al_equal(hn, "case")) {
          return xaO2BshadLoop(cons(head(args), xaRefScanPushCase(tail(args), rem)), acc);
        } else {
          return xaO2BshadLoop(xaRevPrepend(args, rem), acc);
        }
      }
    }
  }
}

/** Matches a 3-arg `(slice s i j)` subexpression only when neither the consumer op nor `slice` is shadowed. */
export function xaO2SliceCallSh(expr: unknown, hn: unknown, shad: unknown): unknown {
  if ((al_truthy(xaO2ShadowedP(hn, shad)) || al_truthy(xaO2ShadowedP("slice", shad)))) {
    return null;
  } else {
    return xaO2SliceCallP(expr);
  }
}

/**
 * Fuses immediate `(consumer (slice s i j))` calls directly into zero-allocation `__xa_str_range_*` /
 * `__xa_map_get_str_range` ops.
 */
export function xaO2SimplifySliceCall(hd: unknown, hn: unknown, args: unknown, argc: unknown, shad: unknown): unknown {
  if ((al_equal(argc, 1n) && (al_equal(hn, "slice-to-symbol") || al_equal(hn, "sym")))) {
    const sl = xaO2SliceCallSh(head(args), hn, shad);
    if ((sl === null)) {
      return cons(hd, args);
    } else {
      return cons(sym("__xa_str_range_to_sym"), sl);
    }
  } else if ((al_equal(argc, 1n) && (al_equal(hn, "slice-to-string") || al_equal(hn, "str")))) {
    const sl = xaO2SliceCallSh(head(args), hn, shad);
    if ((sl === null)) {
      return cons(hd, args);
    } else {
      return cons(sym("__xa_str_range_to_str"), sl);
    }
  } else if ((al_equal(argc, 2n) && (al_equal(hn, "map-get") || al_equal(hn, "get")))) {
    const sl = xaO2SliceCallSh(nth(1n, args), hn, shad);
    if ((sl === null)) {
      return cons(hd, args);
    } else {
      return cons(sym("__xa_map_get_str_range"), cons(head(args), sl));
    }
  } else if ((al_equal(argc, 2n) && al_equal(hn, "slice-eq"))) {
    const sl1 = xaO2SliceCallSh(head(args), hn, shad);
    if (((al_bool((sl1 === null)) === null) && al_truthy(xaO2TrapfreePureP(nth(1n, args), shad)))) {
      return xaAppendFast(cons(sym("__xa_str_range_eq"), sl1), [nth(1n, args)]);
    } else {
      const sl2 = xaO2SliceCallSh(nth(1n, args), hn, shad);
      if (((al_bool((sl2 === null)) === null) && al_truthy(xaO2ConstAtomP(head(args))))) {
        return xaAppendFast(cons(sym("__xa_str_range_eq"), sl2), [head(args)]);
      } else {
        return cons(hd, args);
      }
    }
  } else {
    return cons(hd, args);
  }
}

/** Extracts the quoted symbol from a 1-arg `(quote sym)` expression, or nil otherwise. */
export function xaO2EqSymQ(e: unknown): unknown {
  if ((pairp(e) &&
    symbolp(head(e)) &&
    al_equal(al_str(head(e)), "quote") &&
    pairp(tail(e)) &&
    (tail(tail(e)) === null) &&
    symbolp(nth(1n, e)))) {
    return nth(1n, e);
  } else {
    return null;
  }
}

/**
 * Normalizes an `eq`-comparable constant (`nil`, unshadowed `t`, fixnum, or quoted nil/symbol/fixnum) into
 * a tagged key.
 */
export function xaO2ConstEqKey(e: unknown, shad: unknown): unknown {
  if ((e === null)) {
    return cons(null, 0n);
  } else if ((al_eq(e, true) && (xaSbHasP("t", shad) === null))) {
    return cons(sym("sym"), "t");
  } else if ((numberp(e) && al_truthy(xaFixnumFits(e)))) {
    return cons(sym("fix"), e);
  } else if ((pairp(e) &&
    symbolp(head(e)) &&
    al_equal(al_str(head(e)), "quote") &&
    pairp(tail(e)) &&
    (tail(tail(e)) === null))) {
    const qv = nth(1n, e);
    if ((qv === null)) {
      return cons(null, 0n);
    } else if (symbolp(qv)) {
      return cons(sym("sym"), stringDowncase(al_str(qv)));
    } else if ((numberp(qv) && al_truthy(xaFixnumFits(qv)))) {
      return cons(sym("fix"), qv);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Constant-folds `(eq k1 k2)` when both operands normalize to constant `eq` keys. */
export function xaO2SimplifyEq(hd: unknown, args: unknown, argc: unknown, shad: unknown): unknown {
  if ((!(al_equal(argc, 2n)))) {
    return cons(hd, args);
  } else {
    const k1 = xaO2ConstEqKey(head(args), shad);
    if ((k1 === null)) {
      return cons(hd, args);
    } else {
      const k2 = xaO2ConstEqKey(nth(1n, args), shad);
      if ((k2 === null)) {
        return cons(hd, args);
      } else if (al_equal(k1, k2)) {
        return [sym("quote"), true];
      } else {
        return null;
      }
    }
  }
}

/** Simplifies `and` operands by dropping constant truthy prefixes and truncating at the first constant `nil`. */
export function xaO2SimplifyAndLoop(xs: unknown, acc: unknown, shad: unknown): unknown {
  if ((xs === null)) {
    return [sym("quote"), true];
  } else {
    const x = head(xs);
    if ((tail(xs) === null)) {
      if ((acc === null)) {
        return x;
      } else {
        return cons(sym("and"), reverse(cons(x, acc)));
      }
    } else if (al_truthy(xaO2IsTrueLitP(x, shad))) {
      return xaO2SimplifyAndLoop(tail(xs), acc, shad);
    } else if (al_truthy(xaO2IsFalseLitP(x))) {
      if ((acc === null)) {
        return null;
      } else {
        return cons(sym("and"), reverse(cons(null, acc)));
      }
    } else {
      return xaO2SimplifyAndLoop(tail(xs), cons(x, acc), shad);
    }
  }
}

/** Bottom-up `-O2` short-circuit simplifier for `(and ...)`. */
export function xaO2SimplifyAnd(args: unknown, shad: unknown): unknown {
  return xaO2SimplifyAndLoop(args, null, shad);
}

/** Simplifies `or` operands by dropping constant `nil` prefixes and truncating at the first constant truthy literal. */
export function xaO2SimplifyOrLoop(xs: unknown, acc: unknown, shad: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const x = head(xs);
    if ((tail(xs) === null)) {
      if ((acc === null)) {
        return x;
      } else {
        return cons(sym("or"), reverse(cons(x, acc)));
      }
    } else if (al_truthy(xaO2IsFalseLitP(x))) {
      return xaO2SimplifyOrLoop(tail(xs), acc, shad);
    } else if (al_truthy(xaO2IsTrueLitP(x, shad))) {
      if ((acc === null)) {
        return x;
      } else {
        return cons(sym("or"), reverse(cons(x, acc)));
      }
    } else {
      return xaO2SimplifyOrLoop(tail(xs), cons(x, acc), shad);
    }
  }
}

/** Bottom-up `-O2` short-circuit simplifier for `(or ...)`. */
export function xaO2SimplifyOr(args: unknown, shad: unknown): unknown {
  return xaO2SimplifyOrLoop(args, null, shad);
}

/** Encodes a `case` clause key datum (nil, fixnum, symbol) into the same tagged key space as `xa-o2-const-eq-key`. */
export function xaO2CaseDatumKey(d: unknown): unknown {
  if ((d === null)) {
    return cons(null, 0n);
  } else if ((numberp(d) && al_truthy(xaFixnumFits(d)))) {
    return cons(sym("fix"), d);
  } else if (symbolp(d)) {
    return cons(sym("sym"), stringDowncase(al_str(d)));
  } else {
    return null;
  }
}

/** Checks whether a constant scrutinee key matches any datum in a `case` arm's key list (bailing on unanalyzable keys). */
export function xaO2CaseDatumsMatch(k: unknown, ds: unknown): unknown {
  if ((ds === null)) {
    return cons(true, null);
  } else {
    const dk = xaO2CaseDatumKey(head(ds));
    if ((dk === null)) {
      return null;
    } else if (al_equal(k, dk)) {
      return cons(true, true);
    } else {
      return xaO2CaseDatumsMatch(k, tail(ds));
    }
  }
}

/** Resolves a constant `case` scrutinee against clauses in order to select the matching arm or `else`/`t` default. */
export function xaO2CaseFindLoop(k: unknown, cls: unknown): unknown {
  if ((cls === null)) {
    return cons(true, [null]);
  } else {
    const cl = head(cls);
    if (((pairp(cl) === null) || (pairp(tail(cl)) === null))) {
      return null;
    } else {
      const hd = head(cl);
      const body = tail(cl);
      if ((symbolp(hd) && (al_equal(al_str(hd), "else") || al_equal(al_str(hd), "t")))) {
        return cons(true, body);
      } else {
        const ds = ((hd === null) ? null : (pairp(hd) ? hd : [hd]));
        const mr = xaO2CaseDatumsMatch(k, ds);
        if ((mr === null)) {
          return null;
        } else if (al_truthy(tail(mr))) {
          return cons(true, body);
        } else {
          return xaO2CaseFindLoop(k, tail(cls));
        }
      }
    }
  }
}

/**
 * Constant-folds `(case const-key ...)` into the selected clause body when `case` is unshadowed and keys
 * are analyzable.
 */
export function xaO2SimplifyCase(hd: unknown, keye: unknown, cls: unknown, shad: unknown): unknown {
  if (((cls === null) || (!(xaO2ShadowedP("case", shad) === null)))) {
    return cons(hd, cons(keye, cls));
  } else {
    const k = xaO2ConstEqKey(keye, shad);
    if ((k === null)) {
      return cons(hd, cons(keye, cls));
    } else {
      const hit = xaO2CaseFindLoop(k, cls);
      if ((hit === null)) {
        return cons(hd, cons(keye, cls));
      } else {
        return xaMacMkProgn(tail(hit));
      }
    }
  }
}

/** Entry point for `-O2` bottom-up call simplification, bypassing non-special calls when the head is shadowed. */
export function xaO2SimplifyCall(hd: unknown, args: unknown, shad: unknown): unknown {
  const hn = al_str(hd);
  if (((al_equal(hn, "if") === null) &&
    (al_equal(hn, "and") === null) &&
    (al_equal(hn, "or") === null) &&
    al_truthy(xaO2ShadowedP(hn, shad)))) {
    return cons(hd, args);
  } else {
    return xaO2SimplifyCallCore(hd, args, shad);
  }
}

/** Dispatches bottom-up `-O2` simplifications across `if`, `and`, `or`, `eq`, `fx*` folding, SRA, and slice fusion. */
export function xaO2SimplifyCallCore(hd: unknown, args: unknown, shad: unknown): unknown {
  const hn = al_str(hd);
  const argc = xaListLen(args);
  if (al_equal(hn, "if")) {
    return xaO2SimplifyIf(hd, args, argc, shad);
  } else if (al_equal(hn, "and")) {
    return xaO2SimplifyAnd(args, shad);
  } else if (al_equal(hn, "or")) {
    return xaO2SimplifyOr(args, shad);
  } else if (al_truthy(xaAvlGet(hn, shad))) {
    return cons(hd, args);
  } else if (al_equal(hn, "eq")) {
    return xaO2SimplifyEq(hd, args, argc, shad);
  } else if ((al_equal(argc, 2n) &&
    (al_equal(hn, "fx+") ||
      al_equal(hn, "fx-") ||
      al_equal(hn, "fx*") ||
      al_equal(hn, "fx<") ||
      al_equal(hn, "fx>") ||
      al_equal(hn, "fx<=") ||
      al_equal(hn, "fx>=") ||
      al_equal(hn, "fx=") ||
      al_equal(hn, "fxand") ||
      al_equal(hn, "fxor") ||
      al_equal(hn, "fxxor") ||
      al_equal(hn, "fxshl") ||
      al_equal(hn, "fxshr")))) {
    return xaO2SimplifyFx2(hd, hn, head(args), nth(1n, args), shad);
  } else if ((al_equal(hn, "car") ||
    al_equal(hn, "cdr") ||
    al_equal(hn, "vec-ref") ||
    al_equal(hn, "at") ||
    al_equal(hn, "vec-len") ||
    al_equal(hn, "len") ||
    al_equal(hn, "__xa_raw_f64_ref") ||
    al_equal(hn, "__xa_raw_i64_ref"))) {
    return xaO2SimplifySra(hd, hn, args, argc, shad);
  } else {
    return xaO2SimplifySliceCall(hd, hn, args, argc, shad);
  }
}

/** Lowers `(mv-let (v1 ... vn) (values e1 ... en) body...)` with matching arity directly into a plain `let`. */
export function xaO2SimplifyMvlet(vars: unknown, prod: unknown, body: unknown): unknown {
  if ((pairp(prod) && symbolp(head(prod)) && al_equal(al_str(head(prod)), "values"))) {
    if (al_equal(xaListLen(vars), xaListLen(tail(prod)))) {
      return cons(sym("let"), cons(xaAirLApBinds(vars, tail(prod), null), body));
    } else {
      return cons(sym("mv-let"), cons(vars, cons(prod, body)));
    }
  } else {
    return cons(sym("mv-let"), cons(vars, cons(prod, body)));
  }
}

/**
 * Checks whether any sibling `let` binding other than index `idx` binds `nm` (guarding against
 * duplicate-binder hazards).
 */
export function xaO2LetOtherBindsP(bnds: unknown, idx: unknown, cur: unknown, nm: unknown): unknown {
  if ((nm === null)) {
    return null;
  } else if ((bnds === null)) {
    return null;
  } else if (al_equal(cur, idx)) {
    return xaO2LetOtherBindsP(tail(bnds), idx, (cur + 1n), nm);
  } else if (al_equal(al_str(xaMacBndVar(head(bnds))), nm)) {
    return true;
  } else {
    return xaO2LetOtherBindsP(tail(bnds), idx, (cur + 1n), nm);
  }
}

/**
 * Builtins (`list`, `vec`, `cons`, `eq`, type predicates) guaranteed never to raise a runtime error
 * regardless of operand values.
 */
export function xaO2TrapfreeOpP(hn: unknown, argc: unknown): unknown {
  if (al_truthy(xaStrIn(hn, "list", "vec"))) {
    return true;
  } else if (al_equal(argc, 1n)) {
    return xaStrIn(
      hn,
      "null",
      "not",
      "pairp",
      "symbolp",
      "stringp",
      "numberp",
      "vecp",
      "__xa_plain_vec_p",
      "mapp",
      "f64p",
      "slicep",
      "pidp",
      "futurep"
    );
  } else if (al_equal(argc, 3n)) {
    return xaStrIn(hn, "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p");
  } else {
    return (al_equal(argc, 2n) ? xaStrIn(hn, "cons", "eq") : null);
  }
}

/** Checks whether an expression is a trap-free pure atom or single-level trap-free builtin call over pure lexical atoms. */
export function xaO2TrapfreePureP(expr: unknown, lex: unknown): unknown {
  if (al_truthy(xaO2PureAtomLexP(expr, lex))) {
    return true;
  } else if ((pairp(expr) && symbolp(head(expr)))) {
    const hn = al_str(head(expr));
    const args = tail(expr);
    return (
      (xaO2ShadowedP(hn, lex) === null)
        ? (al_truthy(xaO2TrapfreeOpP(hn, xaListLen(args))) ? xaO2AllPureLexP(args, lex) : null)
        : null
    );
  } else {
    return null;
  }
}

/** Shared user-function purity check (fid > 0, non-nil body, untraced, cmask = 0, no fncaps, not !dyn). */
export function xaO2FunsPureRawP(fname: unknown, funs: unknown, fncaps: unknown, globs: unknown, tfn: unknown): unknown {
  if (((fname === null) || al_equal(al_len(fname), 0n))) {
    return null;
  } else if (al_truthy(xaTraceMatchesP(tfn, fname))) {
    return null;
  } else {
    const frec = xaSbGetVal(fname, funs);
    if ((frec === null)) {
      return null;
    } else if (((head(frec) <= 0n) || (nth(3n, frec) === null))) {
      return null;
    } else {
      const chit = xaSbGet(fname, fncaps);
      const cspec = (((chit === null) || (tail(chit) === null)) ? null : tail(chit));
      const dcaps = ((cspec === null) ? null : head(cspec));
      if ((!(dcaps === null))) {
        return null;
      } else {
        const xhit = ((globs === null) ? null : xaSbGet((" ?xf " + stringDowncase(fname)), globs));
        if ((xhit === null)) {
          return true;
        } else {
          return (numberp(tail(xhit)) && al_equal(tail(xhit), 0n));
        }
      }
    }
  }
}

/** Verifies an inferred argument type satisfies a callee parameter type without risking a runtime type trap. */
export function xaO2TfTypMatchP(arg: unknown, atyp: unknown, pt: unknown, stypes: unknown): unknown {
  if (((pt === null) || al_equal(pt, 0n) || al_equal(pt, "bool"))) {
    return true;
  } else if (al_equal(atyp, pt)) {
    return true;
  } else if ((al_equal(pt, "vec") &&
    al_truthy(xaTypIsStructP(atyp)) &&
    (!(xaTypStypesRec(atyp, stypes) === null)))) {
    return true;
  } else {
    return (al_equal(pt, "list") && (al_equal(atyp, "pair") || al_bool((arg === null))));
  }
}

/**
 * Checks whether a type denotes a non-generic 1–6 field all-`i64` raw struct (whose fields can hold full
 * 64-bit ints, not just 61-bit fixnums).
 */
export function xaO2RawI64StructP(tp: unknown, stypes: unknown): unknown {
  if (((stringp(tp) === null) || (stypes === null) || al_truthy(xaTypStypesGenericP(tp, stypes)))) {
    return null;
  } else {
    const rec = xaTypStypesRec(tp, stypes);
    if (((rec === null) || (head(rec) < 0n))) {
      return null;
    } else {
      const nf = head(rec);
      return ((nf >= 1n) ? ((nf <= 6n) ? xaTypAllI64FieldsP(tail(rec)) : null) : null);
    }
  }
}

/**
 * Detects pre-`-O2` generated constructors/updaters of raw-i64 structs whose `i64` parameters may legitimately
 * receive full 64-bit bigints.
 */
export function xaO2RawI64CtorBodyP(fname: unknown, body: unknown, typtbl: unknown): unknown {
  if (((typtbl === null) || al_equal(al_len(fname), 0n))) {
    return null;
  } else {
    const ftypes = head(typtbl);
    const stypes = head(tail(typtbl));
    const fhit = xaSbGetVal(fname, ftypes);
    const rt = ((fhit === null) ? 0n : tail(fhit));
    return (
      (!(xaO2RawI64StructP(rt, stypes) === null))
        ? xaTypStypesHasRi64CtorP(fname, body, stypes)
        : null
    );
  }
}

/**
 * Seeds the strict-61-bit-fixnum environment (`sfenv`) from unmutated `i64` parameters (disabled for
 * raw-i64 struct ctors).
 */
export function xaO2SfenvInitParams(params: unknown, ptypes: unknown, allowbig: unknown, mset: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const pn = al_str(head(params));
    const pt = ((ptypes === null) ? 0n : head(ptypes));
    const rpt = ((ptypes === null) ? null : tail(ptypes));
    const ok = (al_bool((allowbig === null)) && (al_bool((xaSbHasP(pn, mset) === null)) && al_equal(pt, 1n)));
    return xaO2SfenvInitParams(tail(params), rpt, allowbig, mset, xaAvlPut(pn, (al_truthy(ok) ? true : null), acc));
  }
}

/** Clears strict-fixnum knowledge for newly bound local variables (`mv-let`) in `sfenv`. */
export function xaO2SfenvShadow(syms: unknown, sfenv: unknown): unknown {
  if (((syms === null) || (pairp(syms) === null))) {
    return sfenv;
  } else {
    const s = head(syms);
    const nsf = (symbolp(s) ? xaAvlPut(al_str(s), null, sfenv) : (stringp(s) ? xaAvlPut(s, null, sfenv) : sfenv));
    return xaO2SfenvShadow(tail(syms), nsf);
  }
}

/**
 * Length builtins guaranteed to return a non-negative 61-bit fixnum whenever their argument has the
 * matching container type.
 */
export function xaO2SfLenOpP(hn: unknown): unknown {
  return xaStrIn(
    hn,
    "len",
    "string-length",
    "vec-len",
    "map-len",
    "slice-len",
    "i64-vec-len",
    "f64-vec-len",
    "f32-vec-len",
    "i32-vec-len",
    "u8-vec-len"
  );
}

/** Fixnum arithmetic/bitwise ops whose outputs remain strict 61-bit fixnums when all operands are strict fixnums. */
export function xaO2SfFxOpP(hn: unknown, argc: unknown): unknown {
  if (al_equal(hn, "fx-")) {
    return (al_equal(argc, 1n) || al_equal(argc, 2n));
  } else {
    return (
      al_equal(argc, 2n)
        ? xaStrIn(hn, "fx+", "fx*", "fxand", "fxor", "fxxor", "fxshl", "fxshr", "fxmulhi")
        : null
    );
  }
}

/** Small-integer element/char-code builtins whose results always fit in a 61-bit tagged fixnum. */
export function xaO2SfSmallIntBiP(hn: unknown, argc: unknown): unknown {
  return (
    (al_equal(argc, 1n) && al_equal(hn, "char-code"))
      ? true
      : (
        al_equal(argc, 2n)
          ? al_or(xaWordPure2P(hn), () => xaStrIn(hn, "i32-vec-ref", "u8-vec-ref", "char-code-at", "byte"))
          : null
      )
  );
}

/** Collects `cond` branch tails up to an unconditional default (`t`/`else`/`otherwise`) for strict-fixnum proof. */
export function xaO2SfCondExprs(cls: unknown, lex: unknown, funs: unknown, globs: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return null;
  } else {
    const cl = head(cls);
    if (((pairp(cl) === null) || (xaAsmProperListP(cl) === null) || (pairp(tail(cl)) === null))) {
      return null;
    } else {
      const tst = head(cl);
      const nacc = cons(xaTypLastExpr(tail(cl)), acc);
      if ((al_truthy(xaCondIsDefaultP(tst, xaAvlGet("t", lex))) ||
        al_truthy(xaO2TfCondKwP(tst, lex, funs, globs)))) {
        return reverse(nacc);
      } else {
        return xaO2SfCondExprs(tail(cls), lex, funs, globs, nacc);
      }
    }
  }
}

/**
 * Explicit-stack analyzer proving an expression is strictly a 61-bit fixnum (never a heap bigint), ensuring
 * `fx*` ops cannot trap.
 */
export function xaO2SfEval(expr: unknown, sfenv: unknown, lex: unknown, tenv: unknown, kstk: unknown, sfctx: unknown): unknown {
  if (numberp(expr)) {
    return xaO2SfCont(xaFixnumFits(expr), kstk, sfctx);
  } else if (((expr === null) || stringp(expr) || al_eq(expr, true))) {
    return xaO2SfCont(null, kstk, sfctx);
  } else if (symbolp(expr)) {
    const nm = al_str(expr);
    const mset = nth(3n, nth(1n, sfctx));
    return xaO2SfCont(((xaSbHasP(nm, mset) === null) ? xaO2BceAvlTrue(nm, sfenv) : null), kstk, sfctx);
  } else if (((pairp(expr) === null) || (xaAsmProperListP(expr) === null) || (symbolp(head(expr)) === null))) {
    return xaO2SfCont(null, kstk, sfctx);
  } else {
    const hn = al_str(head(expr));
    const args = tail(expr);
    const argc = xaListLen(args);
    if (al_equal(hn, "quote")) {
      return xaO2SfCont((al_equal(argc, 1n) ? (numberp(head(args)) ? xaFixnumFits(head(args)) : null) : null), kstk, sfctx);
    } else if ((al_equal(hn, "progn") || al_equal(hn, "with-arena"))) {
      if ((args === null)) {
        return xaO2SfCont(null, kstk, sfctx);
      } else {
        return xaO2SfEval(xaTypLastExpr(args), sfenv, lex, tenv, kstk, sfctx);
      }
    } else if (al_equal(hn, "__xa_uniq")) {
      if (pairp(tail(args))) {
        return xaO2SfEval(nth(1n, args), sfenv, lex, tenv, kstk, sfctx);
      } else {
        return xaO2SfCont(null, kstk, sfctx);
      }
    } else if (al_equal(hn, "if")) {
      if (al_equal(argc, 3n)) {
        return xaO2SfEval(nth(1n, args), sfenv, lex, tenv, cons([0n, [nth(2n, args)], sfenv, lex, tenv], kstk), sfctx);
      } else {
        return xaO2SfCont(null, kstk, sfctx);
      }
    } else if (al_equal(hn, "cond")) {
      const tstate = nth(1n, sfctx);
      const es = xaO2SfCondExprs(args, lex, nth(5n, tstate), nth(2n, sfctx), null);
      if ((es === null)) {
        return xaO2SfCont(null, kstk, sfctx);
      } else {
        return xaO2SfEval(head(es), sfenv, lex, tenv, cons([0n, tail(es), sfenv, lex, tenv], kstk), sfctx);
      }
    } else if (al_equal(hn, "case")) {
      if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
        return xaO2SfCont(null, kstk, sfctx);
      } else {
        const es = xaTypCaseExprs(tail(args), null, null);
        if ((es === null)) {
          return xaO2SfCont(null, kstk, sfctx);
        } else {
          return xaO2SfEval(head(es), sfenv, lex, tenv, cons([0n, tail(es), sfenv, lex, tenv], kstk), sfctx);
        }
      }
    } else if (al_equal(hn, "let")) {
      if (((pairp(args) === null) ||
        (pairp(tail(args)) === null) ||
        (xaO2ScLetBndsOkP(head(args)) === null))) {
        return xaO2SfCont(null, kstk, sfctx);
      } else {
        const bnds = head(args);
        const lastb = xaTypLastExpr(tail(args));
        if ((bnds === null)) {
          return xaO2SfEval(lastb, sfenv, lex, tenv, kstk, sfctx);
        } else {
          const b0 = head(bnds);
          const v0 = al_str(xaMacBndVar(b0));
          const rhs0 = nth(1n, b0);
          return xaO2SfEval(rhs0, sfenv, lex, tenv, cons([1n, v0, rhs0, tail(bnds), bnds, lastb, sfenv, lex, tenv, sfenv, lex, tenv], kstk), sfctx);
        }
      }
    } else if (al_equal(hn, "let*")) {
      if (((pairp(args) === null) ||
        (pairp(tail(args)) === null) ||
        (xaO2ScLetBndsOkP(head(args)) === null))) {
        return xaO2SfCont(null, kstk, sfctx);
      } else {
        const bnds = head(args);
        const lastb = xaTypLastExpr(tail(args));
        if ((bnds === null)) {
          return xaO2SfEval(lastb, sfenv, lex, tenv, kstk, sfctx);
        } else {
          const b0 = head(bnds);
          const v0 = al_str(xaMacBndVar(b0));
          const rhs0 = nth(1n, b0);
          return xaO2SfEval(rhs0, sfenv, lex, tenv, cons([2n, v0, rhs0, tail(bnds), lastb, sfenv, lex, tenv], kstk), sfctx);
        }
      }
    } else if (al_equal(hn, "mv-let")) {
      if (((pairp(args) === null) ||
        (pairp(tail(args)) === null) ||
        (pairp(tail(tail(args))) === null) ||
        (xaAsmProperListP(head(args)) === null) ||
        (xaO2ScAllSymsP(head(args)) === null))) {
        return xaO2SfCont(null, kstk, sfctx);
      } else {
        const vars = head(args);
        const nsf = xaO2SfenvShadow(vars, sfenv);
        const nlex = xaSymSetAddList(vars, lex);
        const ntenv = xaTypEnvShadow(vars, tenv);
        return xaO2SfEval(xaTypLastExpr(tail(tail(args))), nsf, nlex, ntenv, kstk, sfctx);
      }
    } else if ((al_equal(hn, "or") ||
      (al_truthy(xaO2SfFxOpP(hn, argc)) &&
        (xaSbHasP(hn, lex) === null) &&
        (xaSbHasP(hn, nth(5n, nth(1n, sfctx))) === null)))) {
      if ((args === null)) {
        return xaO2SfCont(null, kstk, sfctx);
      } else {
        return xaO2SfEval(head(args), sfenv, lex, tenv, cons([0n, tail(args), sfenv, lex, tenv], kstk), sfctx);
      }
    } else if ((al_truthy(xaO2SpecialHeadP(hn)) || (!(xaSbHasP(hn, lex) === null)))) {
      return xaO2SfCont(null, kstk, sfctx);
    } else {
      const totalset = nth(0n, sfctx);
      const tstate = nth(1n, sfctx);
      const funs = nth(5n, tstate);
      const frec = xaSbGetVal(hn, funs);
      if ((!(frec === null))) {
        const ftypes = nth(1n, tstate);
        const fthit = xaSbGetVal(hn, ftypes);
        const okfn = (
          (!(totalset === null))
            ? (
              (!(al_equal(hn, head(tstate))))
                ? (
                  al_truthy(xaSbHasP(hn, totalset))
                    ? (al_equal(argc, nth(1n, frec)) && (al_bool((!(fthit === null))) && al_equal(tail(fthit), 1n)))
                    : null
                )
                : null
            )
            : null
        );
        return xaO2SfCont(okfn, kstk, sfctx);
      } else if (al_truthy(xaO2ShadowedP(hn, lex))) {
        return xaO2SfCont(null, kstk, sfctx);
      } else if ((al_equal(argc, 1n) && al_truthy(xaO2SfLenOpP(hn)))) {
        return xaO2SfCont(xaO2TfLenTypP(hn, xaTypInferVal(head(args), tenv, tstate)), kstk, sfctx);
      } else {
        return xaO2SfCont(xaO2SfSmallIntBiP(hn, argc), kstk, sfctx);
      }
    }
  }
}

/** Continuation handler for `xa-o2-sf-eval` conjoining branch fixnum proofs and tracking `let`/`let*` bindings. */
export function xaO2SfCont(val: unknown, kstk: unknown, sfctx: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      if ((val === null)) {
        return xaO2SfCont(null, rem, sfctx);
      } else {
        const todo = nth(1n, fr);
        if ((todo === null)) {
          return xaO2SfCont(true, rem, sfctx);
        } else {
          return xaO2SfEval(head(todo), nth(2n, fr), nth(3n, fr), nth(4n, fr), cons([0n, tail(todo), nth(2n, fr), nth(3n, fr), nth(4n, fr)], rem), sfctx);
        }
      }
    } else {
      const tstate = nth(1n, sfctx);
      const mset = nth(3n, tstate);
      if (al_equal(kind, 1n)) {
        const vn = nth(1n, fr);
        const rhs = nth(2n, fr);
        const btodo = nth(3n, fr);
        const allb = nth(4n, fr);
        const lastb = nth(5n, fr);
        const osf = nth(6n, fr);
        const olex = nth(7n, fr);
        const otenv = nth(8n, fr);
        const dupp = al_bool((xaO2BceCountBnd(allb, vn, 0n) > 1n));
        const ismut = al_bool((!(xaSbHasP(vn, mset) === null)));
        const nsf = xaAvlPut(vn, (((dupp === null) && (ismut === null) && al_truthy(val)) ? true : null), nth(9n, fr));
        const nlex = xaAvlPut(vn, true, nth(10n, fr));
        const ntenv = xaAvlPut(vn, (al_truthy(ismut) ? 0n : xaTypInferVal(rhs, otenv, tstate)), nth(11n, fr));
        if ((btodo === null)) {
          return xaO2SfEval(lastb, nsf, nlex, ntenv, rem, sfctx);
        } else {
          const bn = head(btodo);
          const nvn = al_str(xaMacBndVar(bn));
          const nrhs = nth(1n, bn);
          return xaO2SfEval(nrhs, osf, olex, otenv, cons([1n, nvn, nrhs, tail(btodo), allb, lastb, osf, olex, otenv, nsf, nlex, ntenv], rem), sfctx);
        }
      } else {
        const vn = nth(1n, fr);
        const rhs = nth(2n, fr);
        const btodo = nth(3n, fr);
        const lastb = nth(4n, fr);
        const ismut = al_bool((!(xaSbHasP(vn, mset) === null)));
        const nsf = xaAvlPut(vn, (((ismut === null) && al_truthy(val)) ? true : null), nth(5n, fr));
        const nlex = xaAvlPut(vn, true, nth(6n, fr));
        const ntenv = xaAvlPut(vn, (al_truthy(ismut) ? 0n : xaTypInferVal(rhs, nth(7n, fr), tstate)), nth(7n, fr));
        if ((btodo === null)) {
          return xaO2SfEval(lastb, nsf, nlex, ntenv, rem, sfctx);
        } else {
          const bn = head(btodo);
          const nvn = al_str(xaMacBndVar(bn));
          const nrhs = nth(1n, bn);
          return xaO2SfEval(nrhs, nsf, nlex, ntenv, cons([2n, nvn, nrhs, tail(btodo), lastb, nsf, nlex, ntenv], rem), sfctx);
        }
      }
    }
  }
}

/** Entry point proving an expression evaluates to a strict 61-bit tagged fixnum under `sfenv`/`tenv`/`totalset`. */
export function xaO2StrictFixnumP(expr: unknown, sfenv: unknown, lex: unknown, tenv: unknown, tstate: unknown, totalset: unknown, globs: unknown): unknown {
  return xaO2SfEval(expr, sfenv, lex, tenv, null, [totalset, tstate, globs]);
}

/**
 * Verifies every call argument satisfies a total callee's parameter types (requiring strict 61-bit fixnum
 * for `i64` params).
 */
export function xaO2TfArgsMatchP(args: unknown, ptypes: unknown, sfenv: unknown, lex: unknown, tenv: unknown, tstate: unknown, totalset: unknown, globs: unknown): unknown {
  if ((args === null)) {
    return true;
  } else {
    const pt = ((ptypes === null) ? 0n : head(ptypes));
    const rpt = ((ptypes === null) ? null : tail(ptypes));
    const a0 = head(args);
    const ok = (((pt === null) || al_equal(pt, 0n) || al_equal(pt, "bool")) ? true : (al_equal(pt, 1n) ? xaO2StrictFixnumP(a0, sfenv, lex, tenv, tstate, totalset, globs) : xaO2TfTypMatchP(a0, xaTypInferVal(a0, tenv, tstate), pt, nth(2n, tstate))));
    if (al_truthy(ok)) {
      return xaO2TfArgsMatchP(tail(args), rpt, sfenv, lex, tenv, tstate, totalset, globs);
    } else {
      return null;
    }
  }
}

/**
 * Fixnum arithmetic, comparison, and bitwise ops that are trap-free when every operand is proven a strict
 * 61-bit fixnum.
 */
export function xaO2TfFxOpP(hn: unknown, argc: unknown): unknown {
  if (al_equal(hn, "fx-")) {
    return (al_equal(argc, 1n) || al_equal(argc, 2n));
  } else {
    return (
      al_equal(argc, 2n)
        ? xaStrIn(
          hn,
          "fx+",
          "fx*",
          "fx<",
          "fx>",
          "fx<=",
          "fx>=",
          "fx=",
          "fxand",
          "fxor",
          "fxxor",
          "fxshl",
          "fxshr",
          "fxmulhi"
        )
        : null
    );
  }
}

/** Matches each `*-len`/`len` builtin to the container types for which it is guaranteed never to raise a type error. */
export function xaO2TfLenTypP(hn: unknown, ty: unknown): unknown {
  return xaStrCase(
    hn,
    "len"(xaStrIn(ty, "str", "vec", "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec", "map", "slice")),
    "string-length"(al_equal(ty, "str")),
    "vec-len"(al_equal(ty, "vec")),
    "map-len"(al_equal(ty, "map")),
    "slice-len"(al_equal(ty, "slice")),
    "i64-vec-len"(al_equal(ty, "i64-vec")),
    "f64-vec-len"(al_equal(ty, "f64-vec")),
    "f32-vec-len"(al_equal(ty, "f32-vec")),
    "i32-vec-len"(al_equal(ty, "i32-vec")),
    t((al_equal(hn, "u8-vec-len") && al_equal(ty, "u8-vec")))
  );
}

/**
 * Structural equal may raise when it exceeds the comparison depth limit.
 * Checks whether a builtin call is statically trap-free given its argument types and strict-fixnum proofs
 * (excluding `equal`).
 */
export function xaO2TfSafeBiP(hn: unknown, args: unknown, argc: unknown, sfenv: unknown, lex: unknown, tenv: unknown, tstate: unknown, totalset: unknown, globs: unknown): unknown {
  if (al_truthy(xaO2TrapfreeOpP(hn, argc))) {
    return true;
  } else if ((al_equal(argc, 1n) &&
    al_truthy(xaStrIn(hn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp", "functionp")))) {
    return true;
  } else if ((al_equal(argc, 1n) && al_truthy(xaO2TfLenTypP(hn, xaTypInferVal(head(args), tenv, tstate))))) {
    return true;
  } else if (al_truthy(xaO2TfFxOpP(hn, argc))) {
    return xaO2TfAllFixnumP(args, sfenv, lex, tenv, tstate, totalset, globs);
  } else {
    return null;
  }
}

/** Verifies every argument in a list is proven a strict 61-bit fixnum via `xa-o2-strict-fixnum-p`. */
export function xaO2TfAllFixnumP(args: unknown, sfenv: unknown, lex: unknown, tenv: unknown, tstate: unknown, totalset: unknown, globs: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if (al_truthy(xaO2StrictFixnumP(head(args), sfenv, lex, tenv, tstate, totalset, globs))) {
    return xaO2TfAllFixnumP(tail(args), sfenv, lex, tenv, tstate, totalset, globs);
  } else {
    return null;
  }
}

/** Recognizes unshadowed `else`/`otherwise` default-clause keywords in `cond` during totality analysis. */
export function xaO2TfCondKwP(tst: unknown, lex: unknown, funs: unknown, globs: unknown): unknown {
  return (
    symbolp(tst)
      ? (() => {
        const nm = al_str(tst);
        return (
          (al_equal(nm, "else") || al_equal(nm, "otherwise")) &&
          (
            al_bool((xaSbHasP(nm, lex) === null)) &&
            (
              al_bool((xaSbHasP(nm, funs) === null)) &&
              al_bool((xaSbHasP(stringDowncase(nm), globs) === null))
            )
          )
        );
      })()
      : null
  );
}

/** Pushes expressions paired with `(lex tenv sfenv)` onto the trap-free/totality analysis stack. */
export function xaO2TfPushXs(xs: unknown, lex: unknown, tenv: unknown, sfenv: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaO2TfPushXs(tail(xs), lex, tenv, sfenv, cons([head(xs), lex, tenv, sfenv], stk));
  }
}

/** Validates and pushes all `cond` test and body expressions onto the trap-free analysis stack. */
export function xaO2TfPushCond(cls: unknown, lex: unknown, tenv: unknown, sfenv: unknown, funs: unknown, globs: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return cons(true, stk);
  } else {
    const cl = head(cls);
    if (((pairp(cl) === null) || (xaAsmProperListP(cl) === null))) {
      return null;
    } else {
      const s1 = (
        al_truthy(xaO2TfCondKwP(head(cl), lex, funs, globs))
          ? xaO2TfPushXs(tail(cl), lex, tenv, sfenv, stk)
          : xaO2TfPushXs(cl, lex, tenv, sfenv, stk)
      );
      return xaO2TfPushCond(tail(cls), lex, tenv, sfenv, funs, globs, s1);
    }
  }
}

/** Validates and pushes all `case` clause bodies onto the trap-free analysis stack. */
export function xaO2TfPushCase(cls: unknown, lex: unknown, tenv: unknown, sfenv: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return cons(true, stk);
  } else {
    const cl = head(cls);
    if (((pairp(cl) === null) || (xaAsmProperListP(cl) === null))) {
      return null;
    } else {
      return xaO2TfPushCase(tail(cls), lex, tenv, sfenv, xaO2TfPushXs(tail(cl), lex, tenv, sfenv, stk));
    }
  }
}

/** Extends `(lex tenv sfenv)` across `let` bindings and queues initializers for trap-free verification. */
export function xaO2TfBindLet(bnds: unknown, allb: unknown, olex: unknown, otenv: unknown, osf: unknown, nlex: unknown, ntenv: unknown, nsf: unknown, tstate: unknown, mset: unknown, totalset: unknown, globs: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return [true, nlex, ntenv, nsf, stk];
  } else {
    const b0 = head(bnds);
    if (((pairp(b0) === null) ||
      (xaAsmProperListP(b0) === null) ||
      (pairp(tail(b0)) === null) ||
      (!(tail(tail(b0)) === null)) ||
      (symbolp(xaMacBndVar(b0)) === null))) {
      return null;
    } else {
      const vn = al_str(xaMacBndVar(b0));
      const rhs = nth(1n, b0);
      const ismut = al_bool((!(xaSbHasP(vn, mset) === null)));
      const isdup = al_bool((xaO2BceCountBnd(allb, vn, 0n) > 1n));
      const vt = (al_truthy(ismut) ? 0n : xaTypInferVal(rhs, otenv, tstate));
      const vsf = (
        (al_truthy(ismut) || al_truthy(isdup))
          ? null
          : xaO2StrictFixnumP(rhs, osf, olex, otenv, tstate, totalset, globs)
      );
      return xaO2TfBindLet(tail(bnds), allb, olex, otenv, osf, xaAvlPut(vn, true, nlex), xaAvlPut(vn, vt, ntenv), xaAvlPut(vn, (al_truthy(vsf) ? true : null), nsf), tstate, mset, totalset, globs, cons([rhs, olex, otenv, osf], stk));
    }
  }
}

/**
 * Sequentially extends `(lex tenv sfenv)` across `let*` bindings and queues initializers and body for
 * trap-free verification.
 */
export function xaO2TfPushLetstar(bnds: unknown, body: unknown, lex: unknown, tenv: unknown, sfenv: unknown, tstate: unknown, mset: unknown, totalset: unknown, globs: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return cons(true, xaO2TfPushXs(body, lex, tenv, sfenv, stk));
  } else {
    const b0 = head(bnds);
    if (((pairp(b0) === null) ||
      (xaAsmProperListP(b0) === null) ||
      (pairp(tail(b0)) === null) ||
      (!(tail(tail(b0)) === null)) ||
      (symbolp(xaMacBndVar(b0)) === null))) {
      return null;
    } else {
      const vn = al_str(xaMacBndVar(b0));
      const rhs = nth(1n, b0);
      const ismut = al_bool((!(xaSbHasP(vn, mset) === null)));
      const vt = (al_truthy(ismut) ? 0n : xaTypInferVal(rhs, tenv, tstate));
      const vsf = (al_truthy(ismut) ? null : xaO2StrictFixnumP(rhs, sfenv, lex, tenv, tstate, totalset, globs));
      return xaO2TfPushLetstar(tail(bnds), body, xaAvlPut(vn, true, lex), xaAvlPut(vn, vt, tenv), xaAvlPut(vn, (al_truthy(vsf) ? true : null), sfenv), tstate, mset, totalset, globs, cons([rhs, lex, tenv, sfenv], stk));
    }
  }
}

/** Explicit-stack totality/trap-free verifier proving an expression cannot raise runtime errors or perform side effects. */
export function xaO2TfLoop(stk: unknown, totalset: unknown, tstate: unknown, funs: unknown, ftypes: unknown, stypes: unknown, globs: unknown, mset: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const expr = nth(0n, top);
    const lex = nth(1n, top);
    const tenv = nth(2n, top);
    const sfenv = nth(3n, top);
    if (((expr === null) || numberp(expr) || stringp(expr) || al_eq(expr, true))) {
      return xaO2TfLoop(rem, totalset, tstate, funs, ftypes, stypes, globs, mset);
    } else if (symbolp(expr)) {
      const nm = al_str(expr);
      if ((al_equal(nm, "t") || al_equal(nm, "nil") || (!(xaSbHasP(nm, lex) === null)))) {
        return xaO2TfLoop(rem, totalset, tstate, funs, ftypes, stypes, globs, mset);
      } else {
        return null;
      }
    } else if (((pairp(expr) === null) || (xaAsmProperListP(expr) === null) || (symbolp(head(expr)) === null))) {
      return null;
    } else {
      const hn = al_str(head(expr));
      const args = tail(expr);
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        if ((al_equal(hn, "quote") && ((pairp(args) === null) || (!(tail(args) === null))))) {
          return null;
        } else {
          return xaO2TfLoop(rem, totalset, tstate, funs, ftypes, stypes, globs, mset);
        }
      } else if ((al_equal(hn, "progn") || al_equal(hn, "and") || al_equal(hn, "or") || al_equal(hn, "values"))) {
        return xaO2TfLoop(xaO2TfPushXs(args, lex, tenv, sfenv, rem), totalset, tstate, funs, ftypes, stypes, globs, mset);
      } else if (al_equal(hn, "if")) {
        const argc = xaListLen(args);
        if (((argc < 2n) || (argc > 3n))) {
          return null;
        } else {
          return xaO2TfLoop(xaO2TfPushXs(args, lex, tenv, sfenv, rem), totalset, tstate, funs, ftypes, stypes, globs, mset);
        }
      } else if (al_equal(hn, "cond")) {
        const cr = xaO2TfPushCond(args, lex, tenv, sfenv, funs, globs, rem);
        if ((cr === null)) {
          return null;
        } else {
          return xaO2TfLoop(tail(cr), totalset, tstate, funs, ftypes, stypes, globs, mset);
        }
      } else if (al_equal(hn, "case")) {
        if ((pairp(args) === null)) {
          return null;
        } else {
          const cr = xaO2TfPushCase(tail(args), lex, tenv, sfenv, cons([head(args), lex, tenv, sfenv], rem));
          if ((cr === null)) {
            return null;
          } else {
            return xaO2TfLoop(tail(cr), totalset, tstate, funs, ftypes, stypes, globs, mset);
          }
        }
      } else if (al_equal(hn, "let")) {
        if (((pairp(args) === null) || (xaAsmProperListP(head(args)) === null))) {
          return null;
        } else {
          const lr = xaO2TfBindLet(head(args), head(args), lex, tenv, sfenv, lex, tenv, sfenv, tstate, mset, totalset, globs, rem);
          if ((lr === null)) {
            return null;
          } else {
            return xaO2TfLoop(xaO2TfPushXs(tail(args), nth(1n, lr), nth(2n, lr), nth(3n, lr), nth(4n, lr)), totalset, tstate, funs, ftypes, stypes, globs, mset);
          }
        }
      } else if (al_equal(hn, "let*")) {
        if (((pairp(args) === null) || (xaAsmProperListP(head(args)) === null))) {
          return null;
        } else {
          const lr = xaO2TfPushLetstar(head(args), tail(args), lex, tenv, sfenv, tstate, mset, totalset, globs, rem);
          if ((lr === null)) {
            return null;
          } else {
            return xaO2TfLoop(tail(lr), totalset, tstate, funs, ftypes, stypes, globs, mset);
          }
        }
      } else if (al_equal(hn, "mv-let")) {
        if (((pairp(args) === null) ||
          (pairp(tail(args)) === null) ||
          (xaAsmProperListP(head(args)) === null) ||
          (xaO2ScAllSymsP(head(args)) === null))) {
          return null;
        } else {
          const vars = head(args);
          const nlex = xaSymSetAddList(vars, lex);
          const ntenv = xaTypEnvShadow(vars, tenv);
          const nsf = xaO2SfenvShadow(vars, sfenv);
          return xaO2TfLoop(cons([nth(1n, args), lex, tenv, sfenv], xaO2TfPushXs(tail(tail(args)), nlex, ntenv, nsf, rem)), totalset, tstate, funs, ftypes, stypes, globs, mset);
        }
      } else if ((al_equal(hn, "lambda") ||
        al_equal(hn, "funcall") ||
        al_equal(hn, "apply") ||
        al_equal(hn, "catch-return") ||
        al_equal(hn, "return-val") ||
        al_equal(hn, "with-arena") ||
        al_equal(hn, "__xa_while") ||
        al_equal(hn, "__xa_setq") ||
        al_equal(hn, "__xa_uniq") ||
        al_truthy(xaInternalOpNameP(hn)))) {
        return null;
      } else if ((!(xaSbHasP(hn, lex) === null))) {
        return null;
      } else {
        const frec = xaSbGetVal(hn, funs);
        const argc = xaListLen(args);
        if ((!(frec === null))) {
          if (((totalset === null) ||
            al_equal(hn, head(tstate)) ||
            (xaSbHasP(hn, totalset) === null) ||
            (!(al_equal(argc, nth(1n, frec)))))) {
            return null;
          } else {
            const fthit = xaSbGetVal(hn, ftypes);
            const ptypes = ((fthit === null) ? null : head(fthit));
            if (al_truthy(xaO2TfArgsMatchP(args, ptypes, sfenv, lex, tenv, tstate, totalset, globs))) {
              return xaO2TfLoop(xaO2TfPushXs(args, lex, tenv, sfenv, rem), totalset, tstate, funs, ftypes, stypes, globs, mset);
            } else {
              return null;
            }
          }
        } else if (((xaO2ShadowedP(hn, lex) === null) &&
          al_truthy(xaO2TfSafeBiP(hn, args, argc, sfenv, lex, tenv, tstate, totalset, globs)))) {
          return xaO2TfLoop(xaO2TfPushXs(args, lex, tenv, sfenv, rem), totalset, tstate, funs, ftypes, stypes, globs, mset);
        } else {
          return null;
        }
      }
    }
  }
}

/** Entry point testing whether an expression is provably pure and trap-free (enabling DCE and CSE/LICM hoisting). */
export function xaO2TfPureInP(expr: unknown, lex: unknown, tenv: unknown, sfenv: unknown, mset: unknown, ctxinfo: unknown): unknown {
  if ((ctxinfo === null)) {
    return xaO2TrapfreePureP(expr, lex);
  } else {
    const curfn = nth(0n, ctxinfo);
    const funs = nth(1n, ctxinfo);
    const typtbl = nth(3n, ctxinfo);
    const totalset = xaNthSafe(4n, ctxinfo);
    const globs = xaNthSafe(7n, ctxinfo);
    const ftypes = ((typtbl === null) ? null : head(typtbl));
    const stypes = ((typtbl === null) ? null : head(tail(typtbl)));
    const tstate = [curfn, ftypes, stypes, mset, sym("sound"), funs];
    return xaO2TfLoop([[expr, lex, tenv, sfenv]], totalset, tstate, funs, ftypes, stypes, globs, mset);
  }
}

/**
 * Dominating Pure-Call & Pure-Read Common Subexpression Elimination (-O2 CSE)
 * Checks whether a type is a non-generic unboxed raw-f64 or raw-i64 struct (which cannot be read via
 * generic `vec-ref` CSE).
 */
export function xaO2CseRawStructP(tp: unknown, typtbl: unknown): unknown {
  if (((stringp(tp) === null) || (typtbl === null))) {
    return null;
  } else {
    const stypes = head(tail(typtbl));
    if (((stypes === null) || al_truthy(xaTypStypesGenericP(tp, stypes)))) {
      return null;
    } else {
      const rec = xaTypStypesRec(tp, stypes);
      if (((rec === null) || (head(rec) < 0n))) {
        return null;
      } else {
        return al_or(xaTypAllF64FieldsP(tail(rec)), () => xaTypAllI64FieldsP(tail(rec)));
      }
    }
  }
}

/** Checks whether a type is a boxed struct or ADT whose `vec-ref`/`at` reads are pure and safe for `-O2` CSE. */
export function xaO2CseBoxedStructOrAdtP(tp: unknown, typtbl: unknown): unknown {
  if (((stringp(tp) === null) || (typtbl === null))) {
    return null;
  } else {
    const stypes = head(tail(typtbl));
    if ((stypes === null)) {
      return null;
    } else {
      const rec = xaTypStypesRec(tp, stypes);
      if ((!(rec === null))) {
        if ((head(rec) < 0n)) {
          return true;
        } else {
          return al_bool((xaO2CseRawStructP(tp, typtbl) === null));
        }
      } else {
        const low = stringDowncase(tp);
        const dkey = (((al_len(low) >= 5n) && al_equal(al_sub(low, 0n, 5n), "data:")) ? low : (((al_len(low) >= 7n) && al_equal(al_sub(low, 0n, 7n), "struct:")) ? ("data:" + al_sub(low, 7n, al_len(low))) : ("data:" + low)));
        return xaSbHasP(dkey, stypes);
      }
    }
  }
}

/** Queries slot 8 of `ctxinfo` for whether the module defines any raw unboxed structs (conservative `t` if absent). */
export function xaO2CtxHasrawP(ctxinfo: unknown): unknown {
  if ((xaListLen(ctxinfo) < 9n)) {
    return true;
  } else {
    return al_bool((!(xaNthSafe(8n, ctxinfo) === null)));
  }
}

/** Unary pure builtins (`*-len`, `car`/`cdr`, predicates, `fx-`) eligible for dominating `-O2` CSE. */
export function xaO2CseBi1P(hn: unknown): unknown {
  return xaStrIn(
    hn,
    "len",
    "string-length",
    "vec-len",
    "i64-vec-len",
    "f64-vec-len",
    "f32-vec-len",
    "i32-vec-len",
    "u8-vec-len",
    "slice-len",
    "map-len",
    "car",
    "cdr",
    "cadr",
    "cddr",
    "caar",
    "cdar",
    "null",
    "not",
    "pairp",
    "symbolp",
    "stringp",
    "numberp",
    "vecp",
    "__xa_plain_vec_p",
    "mapp",
    "f64p",
    "slicep",
    "pidp",
    "fx-",
    "i64-vecp",
    "f64-vecp",
    "f32-vecp",
    "i32-vecp",
    "u8-vecp",
    "functionp",
    "futurep"
  );
}

/**
 * Binary pure builtins and container reads (`at`/`vec-ref` on boxed types, `map-get`, `fx*`, comparisons)
 * eligible for `-O2` CSE.
 */
export function xaO2CseBi2P(hn: unknown, args: unknown, rtenv: unknown, mset: unknown, ctxinfo: unknown): unknown {
  if (al_equal(hn, "at")) {
    const t0 = xaO2RwInferTyp(head(args), rtenv, mset, ctxinfo);
    const hasraw = xaO2CtxHasrawP(ctxinfo);
    return al_or(
      xaStrIn(t0, "str", "slice", "i32-vec", "u8-vec", "map"),
      () => (
        (al_equal(t0, "vec") && (hasraw === null))
          ? true
          : xaO2CseBoxedStructOrAdtP(t0, nth(3n, ctxinfo))
      )
    );
  } else if (al_equal(hn, "vec-ref")) {
    const t0 = xaO2RwInferTyp(head(args), rtenv, mset, ctxinfo);
    const hasraw = xaO2CtxHasrawP(ctxinfo);
    return (
      (al_equal(t0, "vec") && (hasraw === null))
        ? true
        : xaO2CseBoxedStructOrAdtP(t0, nth(3n, ctxinfo))
    );
  } else {
    return al_or(
      xaWordPure2P(hn),
      () => xaStrIn(
        hn,
        "char-code-at",
        "byte",
        "i32-vec-ref",
        "u8-vec-ref",
        "map-get",
        "get",
        "map-has",
        "has",
        "fx+",
        "fx-",
        "fx*",
        "fx/",
        "fxmod",
        "fx<",
        "fx>",
        "fx<=",
        "fx>=",
        "fx=",
        "fxand",
        "fxor",
        "fxxor",
        "fxshl",
        "fxshr",
        "eq",
        "equal",
        "<",
        ">",
        "<=",
        ">=",
        "=",
        "bytes-skip-ws",
        "bytes-scan-atom",
        "bytes-u32-at",
        "bytes-crc32c",
        "bytes-find-html-special"
      )
    );
  }
}

/** Limits `-O2` CSE to scalar, pure non-allocating calls so a temporary cannot drop secondary values. */
export function xaO2CseOpOkP(opname: unknown, args: unknown, argc: unknown, oshad: unknown, rtenv: unknown, mset: unknown, ctxinfo: unknown): unknown {
  if (((ctxinfo === null) ||
    al_truthy(xaO2SpecialHeadP(opname)) ||
    al_truthy(xaO2NoncallHeadP(opname)) ||
    (!(xaSbHasP(opname, oshad) === null)))) {
    return null;
  } else {
    const funs = nth(1n, ctxinfo);
    const frec = xaSbGetVal(opname, funs);
    if ((!(frec === null))) {
      if ((!(al_equal(argc, nth(1n, frec))))) {
        return null;
      } else if ((xaO2FunsPureRawP(opname, funs, xaNthSafe(6n, ctxinfo), xaNthSafe(7n, ctxinfo), nth(2n, ctxinfo)) === null)) {
        return null;
      } else {
        const noalloc0 = xaNthSafe(5n, ctxinfo);
        return (
          al_truthy(xaSbHasP(opname, noalloc0))
            ? xaO2FunctionSingleRetP(opname, funs, nth(7n, ctxinfo), xaNthSafe(9n, ctxinfo))
            : null
        );
      }
    } else if (al_truthy(xaO2ShadowedP(opname, oshad))) {
      return null;
    } else {
      const binfo = xaBuiltinInfo(opname);
      if ((binfo === null)) {
        return null;
      } else {
        const rng = xaBuiltinArityRange(opname, head(binfo));
        if (((argc < head(rng)) || ((tail(rng) >= 0n) && (argc > tail(rng))))) {
          return null;
        } else if (al_equal(argc, 1n)) {
          return xaO2CseBi1P(opname);
        } else if (al_equal(argc, 2n)) {
          return xaO2CseBi2P(opname, args, rtenv, mset, ctxinfo);
        } else {
          return (al_equal(argc, 3n) && al_equal(opname, "bytes-find-byte"));
        }
      }
    }
  }
}

/**
 * Validates that all arguments to a CSE candidate are unmutated lexical vars or simple literals and
 * collects watched names.
 */
export function xaO2CseArgsInfo(args: unknown, vname: unknown, rtenv: unknown, oshad: unknown, mset: unknown, globs: unknown, watched: unknown): unknown {
  if ((args === null)) {
    return cons(true, watched);
  } else {
    const a = head(args);
    if (((a === null) || stringp(a) || al_truthy(xaO2FixnumLitP(a)))) {
      const nw = ((a === null) ? ((xaSbHasP("nil", oshad) === null) ? cons("nil", watched) : null) : watched);
      if (((a === null) && (!(xaSbHasP("nil", oshad) === null)))) {
        return null;
      } else {
        return xaO2CseArgsInfo(tail(args), vname, rtenv, oshad, mset, globs, nw);
      }
    } else if (symbolp(a)) {
      const nm = al_str(a);
      if (al_equal(nm, "t")) {
        if ((!(xaSbHasP("t", oshad) === null))) {
          return null;
        } else {
          return xaO2CseArgsInfo(tail(args), vname, rtenv, oshad, mset, globs, cons("t", watched));
        }
      } else if (al_equal(nm, "nil")) {
        if ((!(xaSbHasP("nil", oshad) === null))) {
          return null;
        } else {
          return xaO2CseArgsInfo(tail(args), vname, rtenv, oshad, mset, globs, cons("nil", watched));
        }
      } else if ((al_equal(nm, vname) ||
        al_truthy(xaO2SpecialHeadP(nm)) ||
        al_truthy(xaO2NoncallHeadP(nm)) ||
        (!(xaSbHasP(nm, mset) === null)))) {
        return null;
      } else if (((xaSbHasP(nm, rtenv) === null) || (!(xaSbGet(stringDowncase(nm), globs) === null)))) {
        return null;
      } else {
        return xaO2CseArgsInfo(tail(args), vname, rtenv, oshad, mset, globs, cons(nm, watched));
      }
    } else if ((pairp(a) &&
      symbolp(head(a)) &&
      al_equal(al_str(head(a)), "quote") &&
      pairp(tail(a)) &&
      (tail(tail(a)) === null))) {
      const qv = nth(1n, a);
      if (((qv === null) || symbolp(qv) || stringp(qv) || al_truthy(xaO2FixnumLitP(qv)))) {
        return xaO2CseArgsInfo(tail(args), vname, rtenv, oshad, mset, globs, watched);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Checks whether any sibling parallel `let` binding shadows one of a CSE candidate's watched names. */
export function xaO2CseOtherBindsP(watched: unknown, allb: unknown, idx: unknown, cur: unknown): unknown {
  if ((watched === null)) {
    return null;
  } else if (al_truthy(xaO2LetOtherBindsP(allb, idx, cur, head(watched)))) {
    return true;
  } else {
    return xaO2CseOtherBindsP(tail(watched), allb, idx, cur);
  }
}

/** Tests whether any variable or operator name in a CSE candidate's watched list is shadowed in `shad`. */
export function xaO2CseAnyShadP(watched: unknown, shad: unknown): unknown {
  if ((watched === null)) {
    return null;
  } else if ((!(xaSbHasP(head(watched), shad) === null))) {
    return true;
  } else {
    return xaO2CseAnyShadP(tail(watched), shad);
  }
}

/** Queues `let*` RHSs and body for CSE occurrence search, stopping once a sequential binding shadows a watched name. */
export function xaO2CsePushLetstar(bnds: unknown, body: unknown, shad: unknown, stk: unknown, watched: unknown): unknown {
  if ((bnds === null)) {
    return xaPushExprsWith(shad, stk, body);
  } else {
    const b0 = head(bnds);
    const s1 = cons(cons(nth(1n, b0), shad), stk);
    const nshad = xaAvlPut(al_str(xaMacBndVar(b0)), true, shad);
    if (al_truthy(xaO2CseAnyShadP(watched, nshad))) {
      return s1;
    } else {
      return xaO2CsePushLetstar(tail(bnds), body, nshad, s1, watched);
    }
  }
}

/** Explicit-stack scan checking whether a dominating CSE RHS expression recurs unshadowed in its scope. */
export function xaO2CseOccursLoop(stk: unknown, rhs: unknown, watched: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const expr = head(top);
    const shad = tail(top);
    if (((pairp(expr) === null) || al_truthy(xaO2CseAnyShadP(watched, shad)))) {
      return xaO2CseOccursLoop(rem, rhs, watched);
    } else if (al_truthy(xaAstEqualP(expr, rhs))) {
      return true;
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaO2CseOccursLoop(xaPushExprsWith(shad, rem, expr), rhs, watched);
      } else {
        const hn = al_str(hd);
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaO2CseOccursLoop(rem, rhs, watched);
        } else if (al_equal(hn, "let")) {
          const bnds = head(args);
          const nshad = xaSymSetAddList(xaCapLetNames(bnds, null), shad);
          const s1 = xaPushLetRhss(bnds, shad, rem);
          const s2 = (al_truthy(xaO2CseAnyShadP(watched, nshad)) ? s1 : xaPushExprsWith(nshad, s1, tail(args)));
          return xaO2CseOccursLoop(s2, rhs, watched);
        } else if (al_equal(hn, "let*")) {
          return xaO2CseOccursLoop(xaO2CsePushLetstar(head(args), tail(args), shad, rem, watched), rhs, watched);
        } else if (al_equal(hn, "mv-let")) {
          const nshad = xaSymSetAddList(head(args), shad);
          const s1 = cons(cons(nth(1n, args), shad), rem);
          const s2 = (al_truthy(xaO2CseAnyShadP(watched, nshad)) ? s1 : xaPushExprsWith(nshad, s1, tail(tail(args))));
          return xaO2CseOccursLoop(s2, rhs, watched);
        } else if (al_equal(hn, "lambda")) {
          const nshad = xaSymSetAddList(head(args), shad);
          const s1 = (al_truthy(xaO2CseAnyShadP(watched, nshad)) ? rem : xaPushExprsWith(nshad, rem, tail(args)));
          return xaO2CseOccursLoop(s1, rhs, watched);
        } else if (al_equal(hn, "cond")) {
          return xaO2CseOccursLoop(xaPushCondClauses(args, shad, rem), rhs, watched);
        } else if (al_equal(hn, "case")) {
          return xaO2CseOccursLoop(cons(cons(head(args), shad), xaPushCaseClauses(tail(args), shad, rem)), rhs, watched);
        } else if (al_equal(hn, "__xa_setq")) {
          return xaO2CseOccursLoop((pairp(tail(args)) ? cons(cons(nth(1n, args), shad), rem) : rem), rhs, watched);
        } else {
          return xaO2CseOccursLoop(xaPushExprsWith(shad, rem, args), rhs, watched);
        }
      }
    }
  }
}

/** Explicit-stack CSE list rewriter replacing repeated pure expressions with their dominating binding variable. */
export function xaO2CseRwList(xs: unknown, shad: unknown, kstk: unknown, rhs: unknown, repl: unknown, watched: unknown): unknown {
  if ((xs === null)) {
    return xaO2CseRwCont(null, kstk, rhs, repl, watched);
  } else {
    return xaO2CseRwEval(head(xs), shad, cons([0n, null, tail(xs), shad], kstk), rhs, repl, watched);
  }
}

/** Explicit-stack CSE rewriter processing `case` clause bodies while skipping datum keys. */
export function xaO2CseRwClauses(cls: unknown, shad: unknown, kstk: unknown, rhs: unknown, repl: unknown, watched: unknown): unknown {
  if ((cls === null)) {
    return xaO2CseRwCont(null, kstk, rhs, repl, watched);
  } else {
    const cl0 = head(cls);
    return xaO2CseRwList(tail(cl0), shad, cons([4n, null, tail(cls), head(cl0), shad], kstk), rhs, repl, watched);
  }
}

/** Explicit-stack CSE rewriter for `let*` stopping substitution once any watched name is shadowed. */
export function xaO2CseRwLetstar(bnds: unknown, body: unknown, shad: unknown, kstk: unknown, rhs: unknown, repl: unknown, watched: unknown): unknown {
  if ((bnds === null)) {
    if (al_truthy(xaO2CseAnyShadP(watched, shad))) {
      return xaO2CseRwCont(cons(sym("let*"), cons(null, body)), kstk, rhs, repl, watched);
    } else {
      return xaO2CseRwList(body, shad, cons([1n, [sym("let*"), null]], kstk), rhs, repl, watched);
    }
  } else {
    const b0 = head(bnds);
    return xaO2CseRwEval(nth(1n, b0), shad, cons([2n, sym("let*"), null, tail(bnds), body, head(b0), shad, true], kstk), rhs, repl, watched);
  }
}

/**
 * Explicit-stack `-O2` CSE rewriter substituting matching unshadowed subexpressions with the dominating
 * variable `repl`.
 */
export function xaO2CseRwEval(expr: unknown, shad: unknown, kstk: unknown, rhs: unknown, repl: unknown, watched: unknown): unknown {
  if (((pairp(expr) === null) || al_truthy(xaO2CseAnyShadP(watched, shad)))) {
    return xaO2CseRwCont(expr, kstk, rhs, repl, watched);
  } else if (al_truthy(xaAstEqualP(expr, rhs))) {
    return xaO2CseRwCont(repl, kstk, rhs, repl, watched);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((symbolp(hd) === null)) {
      return xaO2CseRwList(expr, shad, kstk, rhs, repl, watched);
    } else {
      const hn = al_str(hd);
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaO2CseRwCont(expr, kstk, rhs, repl, watched);
      } else {
        return xaO2CseRwForm(hd, hn, args, shad, kstk, rhs, repl, watched);
      }
    }
  }
}

/**
 * Special-form dispatcher for `-O2` CSE rewriting maintaining shadow sets across `let*`, `mv-let`,
 * `lambda`, and `case`.
 */
export function xaO2CseRwForm(hd: unknown, hn: unknown, args: unknown, shad: unknown, kstk: unknown, rhs: unknown, repl: unknown, watched: unknown): unknown {
  if (al_equal(hn, "let")) {
    const bnds = head(args);
    if ((bnds === null)) {
      return xaO2CseRwList(tail(args), shad, cons([1n, [hd, null]], kstk), rhs, repl, watched);
    } else {
      const b0 = head(bnds);
      return xaO2CseRwEval(nth(1n, b0), shad, cons([2n, hd, null, tail(bnds), tail(args), head(b0), shad, null], kstk), rhs, repl, watched);
    }
  } else if (al_equal(hn, "let*")) {
    return xaO2CseRwLetstar(head(args), tail(args), shad, kstk, rhs, repl, watched);
  } else if (al_equal(hn, "cond")) {
    if ((args === null)) {
      return xaO2CseRwCont([hd], kstk, rhs, repl, watched);
    } else {
      return xaO2CseRwList(head(args), shad, cons([3n, null, tail(args), shad], cons([1n, [hd]], kstk)), rhs, repl, watched);
    }
  } else if (al_equal(hn, "case")) {
    return xaO2CseRwEval(head(args), shad, cons([5n, hd, tail(args), shad], kstk), rhs, repl, watched);
  } else if (al_equal(hn, "mv-let")) {
    const vars = head(args);
    const nshad = xaSymSetAddList(vars, shad);
    return xaO2CseRwEval(nth(1n, args), shad, cons([8n, vars, tail(tail(args)), nshad], kstk), rhs, repl, watched);
  } else if (al_equal(hn, "lambda")) {
    const nshad = xaSymSetAddList(head(args), shad);
    if (al_truthy(xaO2CseAnyShadP(watched, nshad))) {
      return xaO2CseRwCont(cons(hd, args), kstk, rhs, repl, watched);
    } else {
      return xaO2CseRwList(tail(args), nshad, cons([1n, [hd, head(args)]], kstk), rhs, repl, watched);
    }
  } else if (al_equal(hn, "__xa_setq")) {
    return xaO2CseRwList(tail(args), shad, cons([1n, [hd, head(args)]], kstk), rhs, repl, watched);
  } else {
    return xaO2CseRwList(args, shad, cons([1n, [hd]], kstk), rhs, repl, watched);
  }
}

/** Continuation machine for `xa-o2-cse-rw-eval` rebuilding rewritten ASTs after CSE substitution. */
export function xaO2CseRwCont(val: unknown, kstk: unknown, rhs: unknown, repl: unknown, watched: unknown): unknown {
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
        return xaO2CseRwCont(reverse(ndone), rem, rhs, repl, watched);
      } else {
        return xaO2CseRwEval(head(todo), nth(3n, fr), cons([0n, ndone, tail(todo), nth(3n, fr)], rem), rhs, repl, watched);
      }
    } else if (al_equal(kind, 1n)) {
      return xaO2CseRwCont(xaAppendFast(nth(1n, fr), val), rem, rhs, repl, watched);
    } else if (al_equal(kind, 2n)) {
      const hd = nth(1n, fr);
      const vsym = nth(5n, fr);
      const ndone = cons([vsym, val], nth(2n, fr));
      const btodo = nth(3n, fr);
      const body = nth(4n, fr);
      const cshad = nth(6n, fr);
      const isstar = nth(7n, fr);
      const nshad = (al_truthy(isstar) ? xaAvlPut(al_str(xaMacBndVar([vsym, null])), true, cshad) : cshad);
      if ((btodo === null)) {
        const rbnds = reverse(ndone);
        const fshad = (al_truthy(isstar) ? nshad : xaSymSetAddList(xaCapLetNames(rbnds, null), cshad));
        if (al_truthy(xaO2CseAnyShadP(watched, fshad))) {
          return xaO2CseRwCont(cons(hd, cons(rbnds, body)), rem, rhs, repl, watched);
        } else {
          return xaO2CseRwList(body, fshad, cons([1n, [hd, rbnds]], rem), rhs, repl, watched);
        }
      } else {
        const bn = head(btodo);
        return xaO2CseRwEval(nth(1n, bn), nshad, cons([2n, hd, ndone, tail(btodo), body, head(bn), nshad, isstar], rem), rhs, repl, watched);
      }
    } else if (al_equal(kind, 3n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaO2CseRwCont(reverse(ndone), rem, rhs, repl, watched);
      } else {
        return xaO2CseRwList(head(todo), nth(3n, fr), cons([3n, ndone, tail(todo), nth(3n, fr)], rem), rhs, repl, watched);
      }
    } else if (al_equal(kind, 4n)) {
      const ncl = cons(nth(3n, fr), val);
      const ndone = cons(ncl, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaO2CseRwCont(reverse(ndone), rem, rhs, repl, watched);
      } else {
        const nxt = head(todo);
        return xaO2CseRwList(tail(nxt), nth(4n, fr), cons([4n, ndone, tail(todo), head(nxt), nth(4n, fr)], rem), rhs, repl, watched);
      }
    } else if (al_equal(kind, 5n)) {
      return xaO2CseRwClauses(nth(2n, fr), nth(3n, fr), cons([1n, [nth(1n, fr), val]], rem), rhs, repl, watched);
    } else {
      const vars = nth(1n, fr);
      const body = nth(2n, fr);
      const nshad = nth(3n, fr);
      if (al_truthy(xaO2CseAnyShadP(watched, nshad))) {
        return xaO2CseRwCont(cons(sym("mv-let"), cons(vars, cons(val, body))), rem, rhs, repl, watched);
      } else {
        return xaO2CseRwList(body, nshad, cons([1n, [sym("mv-let"), vars, val]], rem), rhs, repl, watched);
      }
    }
  }
}

/** Collect RHS expressions of binding list `bnds` (each `(var rhs)` or `((var : T) rhs)`), prepending onto `acc`. */
// local
function xaO2CseBndRhses(bnds: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return acc;
  } else {
    const b = head(bnds);
    return xaO2CseBndRhses(tail(bnds), ((pairp(b) && pairp(tail(b))) ? cons(nth(1n, b), acc) : acc));
  }
}

/** Collect RHS expressions of parallel-`let` sibling bindings evaluated strictly after index `idx`. */
// local
function xaO2CseLaterRhses(allb: unknown, idx: unknown, cur: unknown, acc: unknown): unknown {
  if ((allb === null)) {
    return reverse(acc);
  } else {
    const b = head(allb);
    return xaO2CseLaterRhses(tail(allb), idx, al_wrap((cur + 1n)), (((cur > idx) && pairp(b) && pairp(tail(b))) ? cons(nth(1n, b), acc) : acc));
  }
}

/** Collect expression lists from `cond` clauses onto `acc` without treating clause heads as call symbols. */
// local
function xaO2CseCondExprs(clauses: unknown, acc: unknown): unknown {
  if ((clauses === null)) {
    return acc;
  } else {
    const cl = head(clauses);
    return xaO2CseCondExprs(tail(clauses), (pairp(cl) ? xaRevPrepend(cl, acc) : acc));
  }
}

/** Collect body expressions from `case` clauses onto `acc` without treating datum lists as calls. */
// local
function xaO2CseCaseExprs(clauses: unknown, acc: unknown): unknown {
  if ((clauses === null)) {
    return acc;
  } else {
    const cl = head(clauses);
    return xaO2CseCaseExprs(tail(clauses), ((pairp(cl) && pairp(tail(cl))) ? xaRevPrepend(tail(cl), acc) : acc));
  }
}

/**
 * Explicit-stack check returning `t` when `stk` contains any `!ffi`, `extern-c`, indirect, or impure user call that
 * could alter external host state (such as revoking an `ext-bytes` mapping), invalidating pure user-fn CSE.
 */
// local
function xaO2CseScopeHasFfiP(stk: unknown, funs: unknown, ctxinfo: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((pairp(x) === null)) {
      return xaO2CseScopeHasFfiP(rem, funs, ctxinfo);
    } else if ((symbolp(head(x)) &&
      (al_equal(al_str(head(x)), "quote") || al_equal(al_str(head(x)), "__xa_vec_lit")))) {
      return xaO2CseScopeHasFfiP(rem, funs, ctxinfo);
    } else if (symbolp(head(x))) {
      const hn = al_str(head(x));
      const cap = xaOpRequiredCap(hn);
      const frec = xaSbGetVal(hn, funs);
      if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
        const bnds = (pairp(tail(x)) ? nth(1n, x) : null);
        const body = (pairp(tail(x)) ? tail(tail(x)) : null);
        return xaO2CseScopeHasFfiP(xaO2CseBndRhses(bnds, xaRevPrepend(body, rem)), funs, ctxinfo);
      } else if (al_equal(hn, "mv-let")) {
        const rhs = ((pairp(tail(x)) && pairp(tail(tail(x)))) ? nth(2n, x) : null);
        const body = ((pairp(tail(x)) && pairp(tail(tail(x)))) ? tail(tail(tail(x))) : null);
        return xaO2CseScopeHasFfiP(cons(rhs, xaRevPrepend(body, rem)), funs, ctxinfo);
      } else if (al_equal(hn, "cond")) {
        return xaO2CseScopeHasFfiP(xaO2CseCondExprs(tail(x), rem), funs, ctxinfo);
      } else if (al_equal(hn, "case")) {
        const scr = (pairp(tail(x)) ? nth(1n, x) : null);
        const cls = (pairp(tail(x)) ? tail(tail(x)) : null);
        return xaO2CseScopeHasFfiP(cons(scr, xaO2CseCaseExprs(cls, rem)), funs, ctxinfo);
      } else if ((al_equal(hn, "lambda") || al_equal(hn, "fn"))) {
        const body = (pairp(tail(x)) ? tail(tail(x)) : null);
        return xaO2CseScopeHasFfiP(xaRevPrepend(body, rem), funs, ctxinfo);
      } else if (al_equal(hn, "set!")) {
        const val = ((pairp(tail(x)) && pairp(tail(tail(x)))) ? nth(2n, x) : null);
        return xaO2CseScopeHasFfiP(cons(val, rem), funs, ctxinfo);
      } else if ((al_equal(hn, "funcall") || al_equal(hn, "apply"))) {
        return true;
      } else if ((al_equal(cap, "ffi") || al_equal(cap, "io+ffi"))) {
        return true;
      } else if (((!(frec === null)) &&
        (xaO2FunsPureRawP(hn, funs, xaNthSafe(6n, ctxinfo), xaNthSafe(7n, ctxinfo), nth(2n, ctxinfo)) === null))) {
        return true;
      } else if (((frec === null) &&
        (xaO2SpecialHeadP(hn) === null) &&
        (xaO2NoncallHeadP(hn) === null) &&
        (xaBuiltinInfo(hn) === null))) {
        return true;
      } else {
        return xaO2CseScopeHasFfiP(xaRevPrepend(tail(x), rem), funs, ctxinfo);
      }
    } else {
      return xaO2CseScopeHasFfiP(xaRevPrepend(x, rem), funs, ctxinfo);
    }
  }
}

/**
 * Attempts dominating CSE for one `let`/`let*` binding: checks eligibility, verifies recurrence, and
 * rewrites the scope.
 */
export function xaO2TryCseIn(vname: unknown, rhs: unknown, scope: unknown, allb: unknown, idx: unknown, isstar: unknown, oshad: unknown, rtenv: unknown, mset: unknown, globs: unknown, ctxinfo: unknown): unknown {
  if ((al_equal(vname, "nil") ||
    al_equal(vname, "t") ||
    (!(xaSbHasP(vname, mset) === null)) ||
    (!(xaSbGet(stringDowncase(vname), globs) === null)))) {
    return null;
  } else if (((pairp(rhs) === null) || (symbolp(head(rhs)) === null))) {
    return null;
  } else {
    const opname = al_str(head(rhs));
    const args = tail(rhs);
    const argc = xaListLen(args);
    if ((al_equal(opname, vname) ||
      (xaO2CseOpOkP(opname, args, argc, oshad, rtenv, mset, ctxinfo) === null))) {
      return null;
    } else {
      const ai = xaO2CseArgsInfo(args, vname, rtenv, oshad, mset, globs, [vname, opname]);
      if ((ai === null)) {
        return null;
      } else {
        const watched = tail(ai);
        if (((isstar === null) && al_truthy(xaO2CseOtherBindsP(watched, allb, idx, 0n)))) {
          return null;
        } else if (((!(ctxinfo === null)) &&
          (!(xaSbGetVal(opname, nth(1n, ctxinfo)) === null)) &&
          al_truthy((() => {
            const chk = ((isstar === null) ? xaAppendFast(xaO2CseLaterRhses(allb, idx, 0n, null), scope) : scope);
            return xaO2CseScopeHasFfiP(chk, nth(1n, ctxinfo), ctxinfo);
          })()))) {
          return null;
        } else if (al_truthy(xaO2CseOccursLoop(xaPushExprsWith(null, null, scope), rhs, watched))) {
          return xaO2CseRwList(scope, null, null, rhs, stringToSymbol(vname), watched);
        } else {
          return null;
        }
      }
    }
  }
}

/**
 * Tests whether a binding RHS is a cheap constant (nil, fixnum, quoted sym) or unmutated lexical var safe
 * for copy propagation.
 */
export function xaO2CopyPropRhsP(rhs: unknown, vname: unknown, mset: unknown, globs: unknown, tshad: unknown, lex: unknown): unknown {
  if ((rhs === null)) {
    return true;
  } else if (al_truthy(xaO2FixnumLitP(rhs))) {
    return true;
  } else if ((pairp(rhs) &&
    symbolp(head(rhs)) &&
    al_equal(al_str(head(rhs)), "quote") &&
    pairp(tail(rhs)) &&
    (tail(tail(rhs)) === null) &&
    symbolp(nth(1n, rhs)))) {
    return true;
  } else if (symbolp(rhs)) {
    const yn = al_str(rhs);
    if ((al_equal(yn, "nil") || (al_equal(yn, "t") && (tshad === null)))) {
      return true;
    } else if ((al_equal(yn, vname) || al_truthy(xaO2SpecialHeadP(yn)))) {
      return null;
    } else {
      return (
        al_bool((xaSbHasP(yn, mset) === null)) &&
        (
          al_bool((xaSbGet(stringDowncase(yn), globs) === null)) &&
          al_bool((!(xaSbHasP(yn, lex) === null)))
        )
      );
    }
  } else {
    return null;
  }
}

/** Recognizes core special-form heads that cannot be treated as ordinary variables or call targets in `-O2` rewrites. */
export function xaO2SpecialHeadP(hn: unknown): unknown {
  return xaStrIn(
    hn,
    "if",
    "and",
    "or",
    "progn",
    "__xa_while",
    "catch-return",
    "return-val",
    "values",
    "with-arena",
    "let",
    "let*",
    "cond",
    "case",
    "mv-let",
    "lambda",
    "__xa_setq",
    "quote",
    "__xa_vec_lit",
    "__xa_uniq"
  );
}

/** Extracts the variable name of a symbol copy-prop RHS (returning nil for `nil` or non-symbols) for capture checking. */
export function xaO2CopyPropSymName(rhs: unknown): unknown {
  if (symbolp(rhs)) {
    const yn = al_str(rhs);
    if (al_equal(yn, "nil")) {
      return null;
    } else {
      return yn;
    }
  } else {
    return null;
  }
}

/**
 * Names the `-O2` rewriter must never copy-propagate (ctxinfo slot 10): the function's `!T` parameters (from `utbl`)
 * and every `let`/`let*` binder initialized by a `(__xa_uniq base ...)` cast anywhere in its body (by name).
 */
export function xaO2FnUniqNames(fn: unknown, params: unknown, body: unknown, utbl: unknown): unknown {
  const uhit = ((utbl === null) ? null : xaUqUtblGet(fn, utbl));
  const pu = (((uhit === null) || (tail(uhit) === null)) ? null : head(tail(uhit)));
  return xaO2UniqBindersLoop([body], xaO2UniqParamNames(params, pu, null));
}

/** Adds every parameter whose `utbl` uniqueness slot is non-nil to the unique-name set. */
export function xaO2UniqParamNames(params: unknown, pu: unknown, acc: unknown): unknown {
  if (((params === null) || (pu === null))) {
    return acc;
  } else {
    return xaO2UniqParamNames(tail(params), tail(pu), ((head(pu) === null) ? acc : xaAvlPut(al_str(head(params)), true, acc)));
  }
}

/** Recognize a compiler-internal `(__xa_uniq ...)` wrapper marking a uniquely owned FBIP value. */
export function xaUqWrapP(expr: unknown): unknown {
  return (
    pairp(expr) &&
    (
      symbolp(head(expr)) &&
      (al_equal(al_str(head(expr)), "__xa_uniq") && (pairp(tail(expr)) && pairp(tail(tail(expr)))))
    )
  );
}

/** Adds the binders of a `let`/`let*` binding list whose initializer is a `(__xa_uniq <base> ...)` cast. */
export function xaO2UniqBndsAdd(bnds: unknown, acc: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return acc;
  } else {
    const b = head(bnds);
    return xaO2UniqBndsAdd(tail(bnds), (
      (pairp(b) &&
        pairp(tail(b)) &&
        al_truthy(xaUqWrapP(nth(1n, b))) &&
        (!(nth(1n, nth(1n, b)) === null)))
        ? xaAvlPut(al_str(xaMacBndVar(b)), true, acc)
        : acc
    ));
  }
}

/** Explicit-stack walk collecting every unique (`__xa_uniq`-initialized) `let`/`let*` binder in a function body. */
export function xaO2UniqBindersLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((pairp(x) === null)) {
      return xaO2UniqBindersLoop(rem, acc);
    } else if ((symbolp(head(x)) &&
      (al_equal(al_str(head(x)), "quote") || al_equal(al_str(head(x)), "__xa_vec_lit")))) {
      return xaO2UniqBindersLoop(rem, acc);
    } else if ((symbolp(head(x)) &&
      (al_equal(al_str(head(x)), "let") || al_equal(al_str(head(x)), "let*")) &&
      pairp(tail(x)))) {
      return xaO2UniqBindersLoop(cons(head(tail(x)), cons(tail(tail(x)), rem)), xaO2UniqBndsAdd(head(tail(x)), acc));
    } else {
      return xaO2UniqBindersLoop(cons(head(x), cons(tail(x), rem)), acc);
    }
  }
}

/**
 * Copy-propagating a unique variable would let every later use of its shared alias reach the consumed `!T`
 * value, which codegen still updates in place (`rt_fbip_*`), so such bindings are kept as real copies.
 */
export function xaO2UniqSymP(rhs: unknown, ctxinfo: unknown): unknown {
  return (
    symbolp(rhs)
      ? (() => {
        const uset = xaNthSafe(10n, ctxinfo);
        return (al_bool((!(uset === null))) && al_bool((!(xaSbHasP(al_str(rhs), uset) === null))));
      })()
      : null
  );
}

/** Explicit-stack check ensuring a copy-propagated symbol `yn` is never shadowed or mutated inside the target scope. */
export function xaO2VarNotBoundLoop(stk: unknown, yn: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if ((pairp(expr) === null)) {
      return xaO2VarNotBoundLoop(rem, yn);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaO2VarNotBoundLoop(xaRevPrepend(expr, rem), yn);
      } else {
        const hn = al_str(hd);
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaO2VarNotBoundLoop(rem, yn);
        } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
          if (al_truthy(xaEuvBndsHasP(head(args), yn))) {
            return null;
          } else {
            return xaO2VarNotBoundLoop(xaRevPrepend(tail(args), xaPushMcRhss(head(args), rem)), yn);
          }
        } else if (al_equal(hn, "mv-let")) {
          if (al_truthy(xaEuvSymInListP(head(args), yn))) {
            return null;
          } else {
            return xaO2VarNotBoundLoop(cons(nth(1n, args), xaRevPrepend(tail(tail(args)), rem)), yn);
          }
        } else if (al_equal(hn, "lambda")) {
          if (al_truthy(xaEuvSymInListP(head(args), yn))) {
            return null;
          } else {
            return xaO2VarNotBoundLoop(xaRevPrepend(tail(args), rem), yn);
          }
        } else if (al_equal(hn, "cond")) {
          return xaO2VarNotBoundLoop(xaLeafCondPush(args, rem), yn);
        } else if (al_equal(hn, "case")) {
          return xaO2VarNotBoundLoop(cons(head(args), xaRefScanPushCase(tail(args), rem)), yn);
        } else if (al_equal(hn, "__xa_setq")) {
          if ((pairp(args) && symbolp(head(args)) && al_equal(al_str(head(args)), yn))) {
            return null;
          } else {
            return xaO2VarNotBoundLoop((pairp(tail(args)) ? cons(nth(1n, args), rem) : rem), yn);
          }
        } else {
          return xaO2VarNotBoundLoop(xaRevPrepend(args, rem), yn);
        }
      }
    }
  }
}

/** Capture-avoidance guard verifying `yn` is neither rebound nor assigned anywhere in `exprs`. */
export function xaO2VarNotBoundInP(exprs: unknown, yn: unknown): unknown {
  return xaO2VarNotBoundLoop(exprs, yn);
}

/** Explicit-stack list substitution helper for `-O2` copy propagation. */
export function xaO2SubstList(xs: unknown, shad: unknown, kstk: unknown, vname: unknown, repl: unknown): unknown {
  if ((xs === null)) {
    return xaO2SubstCont(null, kstk, vname, repl);
  } else {
    return xaO2SubstEval(head(xs), shad, cons([0n, null, tail(xs), shad], kstk), vname, repl);
  }
}

/** Explicit-stack substitution helper rewriting `case` clause bodies during `-O2` copy propagation. */
export function xaO2SubstClauses(cls: unknown, shad: unknown, kstk: unknown, vname: unknown, repl: unknown): unknown {
  if ((cls === null)) {
    return xaO2SubstCont(null, kstk, vname, repl);
  } else {
    const cl0 = head(cls);
    return xaO2SubstList(tail(cl0), shad, cons([4n, null, tail(cls), head(cl0), shad], kstk), vname, repl);
  }
}

/** Explicit-stack `let*` substitution helper tracking sequential shadowing during `-O2` copy propagation. */
export function xaO2SubstLetstar(bnds: unknown, body: unknown, shad: unknown, kstk: unknown, vname: unknown, repl: unknown): unknown {
  if ((bnds === null)) {
    return xaO2SubstList(body, shad, cons([1n, [sym("let*"), null]], kstk), vname, repl);
  } else {
    const b0 = head(bnds);
    return xaO2SubstEval(nth(1n, b0), shad, cons([2n, sym("let*"), null, tail(bnds), body, head(b0), shad, true], kstk), vname, repl);
  }
}

/** Explicit-stack capture-avoiding variable substitution engine replacing unshadowed `vname` with `repl`. */
export function xaO2SubstEval(expr: unknown, shad: unknown, kstk: unknown, vname: unknown, repl: unknown): unknown {
  if (symbolp(expr)) {
    if ((al_equal(al_str(expr), vname) && (xaSbHasP(vname, shad) === null))) {
      return xaO2SubstCont(repl, kstk, vname, repl);
    } else {
      return xaO2SubstCont(expr, kstk, vname, repl);
    }
  } else if ((pairp(expr) === null)) {
    return xaO2SubstCont(expr, kstk, vname, repl);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((symbolp(hd) === null)) {
      return xaO2SubstList(expr, shad, kstk, vname, repl);
    } else {
      const hn = al_str(hd);
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaO2SubstCont(expr, kstk, vname, repl);
      } else {
        return xaO2SubstForm(hd, hn, args, shad, kstk, vname, repl);
      }
    }
  }
}

/**
 * Identifies control/internal heads (`if`, `progn`, `and`, `or`, `__xa_*`) that are never substituted as
 * call-position variables.
 */
export function xaO2NoncallHeadP(hn: unknown): unknown {
  return al_or(
    xaStrIn(
      hn,
      "if",
      "progn",
      "and",
      "or",
      "__xa_while",
      "values",
      "with-arena",
      "catch-return",
      "return-val"
    ),
    () => xaInternalOpNameP(hn)
  );
}

/**
 * Special-form dispatcher for `-O2` substitution; wraps call-head variable replacements in `(progn repl)`
 * to preserve call syntax.
 */
export function xaO2SubstForm(hd: unknown, hn: unknown, args: unknown, shad: unknown, kstk: unknown, vname: unknown, repl: unknown): unknown {
  if (al_equal(hn, "let")) {
    const bnds = head(args);
    if ((bnds === null)) {
      return xaO2SubstList(tail(args), shad, cons([1n, [hd, null]], kstk), vname, repl);
    } else {
      const b0 = head(bnds);
      return xaO2SubstEval(nth(1n, b0), shad, cons([2n, hd, null, tail(bnds), tail(args), head(b0), shad, null], kstk), vname, repl);
    }
  } else if (al_equal(hn, "let*")) {
    return xaO2SubstLetstar(head(args), tail(args), shad, kstk, vname, repl);
  } else if (al_equal(hn, "cond")) {
    if ((args === null)) {
      return xaO2SubstCont([hd], kstk, vname, repl);
    } else {
      return xaO2SubstList(head(args), shad, cons([3n, null, tail(args), shad], cons([1n, [hd]], kstk)), vname, repl);
    }
  } else if (al_equal(hn, "case")) {
    return xaO2SubstEval(head(args), shad, cons([5n, hd, tail(args), shad], kstk), vname, repl);
  } else if (al_equal(hn, "mv-let")) {
    const vars = head(args);
    const nshad = xaSymSetAddList(vars, shad);
    return xaO2SubstEval(nth(1n, args), shad, cons([8n, vars, tail(tail(args)), nshad], kstk), vname, repl);
  } else if (al_equal(hn, "lambda")) {
    const nshad = xaSymSetAddList(head(args), shad);
    return xaO2SubstList(tail(args), nshad, cons([1n, [hd, head(args)]], kstk), vname, repl);
  } else if (al_equal(hn, "__xa_setq")) {
    return xaO2SubstList(tail(args), shad, cons([1n, [hd, head(args)]], kstk), vname, repl);
  } else {
    const operator = (
      (al_equal(hn, vname) &&
        (xaSbHasP(hn, shad) === null) &&
        (xaO2SpecialHeadP(hn) === null) &&
        (xaO2NoncallHeadP(hn) === null))
        ? [sym("progn"), repl]
        : hd
    );
    return xaO2SubstList(args, shad, cons([1n, [operator]], kstk), vname, repl);
  }
}

/** Continuation handler for `xa-o2-subst-eval` rebuilding substituted lists, bindings, and clauses. */
export function xaO2SubstCont(val: unknown, kstk: unknown, vname: unknown, repl: unknown): unknown {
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
        return xaO2SubstCont(reverse(ndone), rem, vname, repl);
      } else {
        return xaO2SubstEval(head(todo), nth(3n, fr), cons([0n, ndone, tail(todo), nth(3n, fr)], rem), vname, repl);
      }
    } else if (al_equal(kind, 1n)) {
      return xaO2SubstCont(xaAppendFast(nth(1n, fr), val), rem, vname, repl);
    } else if (al_equal(kind, 2n)) {
      const hd = nth(1n, fr);
      const vsym = nth(5n, fr);
      const ndone = cons([vsym, val], nth(2n, fr));
      const btodo = nth(3n, fr);
      const body = nth(4n, fr);
      const cshad = nth(6n, fr);
      const isstar = nth(7n, fr);
      const nshad = (al_truthy(isstar) ? xaAvlPut(al_str(vsym), true, cshad) : cshad);
      if ((btodo === null)) {
        const rbnds = reverse(ndone);
        const fshad = (al_truthy(isstar) ? nshad : xaSymSetAddList(xaLetBindNames(rbnds, null), cshad));
        return xaO2SubstList(body, fshad, cons([1n, [hd, rbnds]], rem), vname, repl);
      } else {
        const bn = head(btodo);
        return xaO2SubstEval(nth(1n, bn), nshad, cons([2n, hd, ndone, tail(btodo), body, head(bn), nshad, isstar], rem), vname, repl);
      }
    } else if (al_equal(kind, 3n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaO2SubstCont(reverse(ndone), rem, vname, repl);
      } else {
        return xaO2SubstList(head(todo), nth(3n, fr), cons([3n, ndone, tail(todo), nth(3n, fr)], rem), vname, repl);
      }
    } else if (al_equal(kind, 4n)) {
      const ncl = cons(nth(3n, fr), val);
      const ndone = cons(ncl, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaO2SubstCont(reverse(ndone), rem, vname, repl);
      } else {
        const nxt = head(todo);
        return xaO2SubstList(tail(nxt), nth(4n, fr), cons([4n, ndone, tail(todo), head(nxt), nth(4n, fr)], rem), vname, repl);
      }
    } else if (al_equal(kind, 5n)) {
      return xaO2SubstClauses(nth(2n, fr), nth(3n, fr), cons([1n, [nth(1n, fr), val]], rem), vname, repl);
    } else {
      return xaO2SubstList(nth(2n, fr), nth(3n, fr), cons([1n, [sym("mv-let"), nth(1n, fr), val]], rem), vname, repl);
    }
  }
}

/** Top-level entry point substituting `vname -> repl` across a list of expressions. */
export function xaO2SubstExprs(exprs: unknown, vname: unknown, repl: unknown): unknown {
  return xaO2SubstList(exprs, null, null, vname, repl);
}

/** Tests whether a binding list introduces a binding for `nm`. */
export function xaO2BndNamesHasP(bnds: unknown, nm: unknown): unknown {
  if ((bnds === null)) {
    return null;
  } else if (al_equal(al_str(xaMacBndVar(head(bnds))), nm)) {
    return true;
  } else {
    return xaO2BndNamesHasP(tail(bnds), nm);
  }
}

/** Attempts `-O2` copy/constant propagation for a single parallel `let` binding, respecting shadowing and mutation. */
export function xaO2TryCopyPropLet(vname: unknown, rhs: unknown, allb: unknown, idx: unknown, body: unknown, mset: unknown, globs: unknown, tshad: unknown, lex: unknown): unknown {
  if (((!(xaSbHasP(vname, mset) === null)) || al_truthy(xaO2LetOtherBindsP(allb, idx, 0n, vname)))) {
    return null;
  } else if ((xaO2CopyPropRhsP(rhs, vname, mset, globs, tshad, lex) === null)) {
    return null;
  } else {
    const yn = xaO2CopyPropSymName(rhs);
    if (((yn === null) ||
      ((xaO2LetOtherBindsP(allb, idx, 0n, yn) === null) && al_truthy(xaO2VarNotBoundInP(body, yn))))) {
      return cons(true, xaO2SubstExprs(body, vname, rhs));
    } else {
      return null;
    }
  }
}

/** Attempts `-O2` copy/constant propagation for a `let*` binding into its remaining bindings and body. */
export function xaO2TryCopyPropLetstar(vname: unknown, rhs: unknown, scope: unknown, mset: unknown, globs: unknown, tshad: unknown, lex: unknown): unknown {
  if ((!(xaSbHasP(vname, mset) === null))) {
    return null;
  } else if ((xaO2CopyPropRhsP(rhs, vname, mset, globs, tshad, lex) === null)) {
    return null;
  } else {
    const yn = xaO2CopyPropSymName(rhs);
    if (((yn === null) || al_truthy(xaO2VarNotBoundInP(scope, yn)))) {
      return cons(true, xaO2SubstExprs(scope, vname, rhs));
    } else {
      return null;
    }
  }
}

/** Verifies every binding RHS in a list satisfies `xa-o2-trapfree-pure-p`. */
export function xaO2AllTrapfreePureRhssP(bnds: unknown, shad: unknown): unknown {
  if ((bnds === null)) {
    return true;
  } else {
    const b = head(bnds);
    if ((pairp(b) && pairp(tail(b)) && al_truthy(xaO2TrapfreePureP(nth(1n, b), shad)))) {
      return xaO2AllTrapfreePureRhssP(tail(bnds), shad);
    } else {
      return null;
    }
  }
}

/**
 * Attempts `-O2` slice deforestation/sinking for `(v (slice s i j))`, prepending `__xa_slice_chk` unless
 * all paths check bounds.
 */
export function xaO2TrySinkSlice(vname: unknown, rhs: unknown, scope: unknown, mset: unknown, globs: unknown, rhsShad: unknown, bodyShad: unknown): unknown {
  if ((!(xaO2ShadowedP("slice", rhsShad) === null))) {
    return null;
  } else {
    const sl = xaO2SliceCallP(rhs);
    if ((sl === null)) {
      return null;
    } else {
      const s = nth(0n, sl);
      const i = nth(1n, sl);
      const j = nth(2n, sl);
      if ((al_truthy(xaO2SimpleImmP(s, vname, mset, globs, rhsShad)) &&
        al_truthy(xaO2SimpleImmP(i, vname, mset, globs, rhsShad)) &&
        al_truthy(xaO2SimpleImmP(j, vname, mset, globs, rhsShad)))) {
        const sn = xaO2ImmName(s);
        const in_ = xaO2ImmName(i);
        const jn = xaO2ImmName(j);
        const shads = cons(null, xaAvlPut(vname, true, bodyShad));
        const sc = xaO2ScSeq(scope, cons(0n, 1n), shads, null, null, null, null, vname, sn, in_, jn);
        if (((!(sc === null)) && (head(sc) <= 1n))) {
          const rw = xaO2SrwList(scope, shads, null, vname, s, i, j);
          if (al_equal(tail(sc), 2n)) {
            return rw;
          } else {
            return cons([sym("__xa_slice_chk"), s, i, j], rw);
          }
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** Lowercase constructor name of a parameterized impl's target `(C a ...)`, or nil when the target is not one. */
export function xaTrBimplChead(ty: unknown): unknown {
  if ((pairp(ty) && al_truthy(xaAsmProperListP(ty)) && symbolp(head(ty)) && (!(head(ty) === null)))) {
    return stringDowncase(al_str(head(ty)));
  } else {
    return null;
  }
}

/**
 * Metadata record of one `(impl ...)` form for the unit's XIF1 interface: a concrete impl keys its record by the
 * target type, a parameterized one by the target constructor plus its own constraint slot, which is what lets the
 * linker reject two units implementing one trait for one whole constructor.
 */
export function xaTrImplAnyMeta(f: unknown, hdr: unknown): unknown {
  if (al_truthy(xaTrPimplFormP(f))) {
    const th = nth(2n, f);
    return xaTrImplMeta(
      f,
      stringDowncase(al_str(head(th))),
      xaTrBimplChead((pairp(tail(th)) ? nth(1n, th) : null)),
      nth(1n, f)
    );
  } else if ((pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null)) && pairp(tail(hdr)))) {
    return xaTrImplMeta(f, stringDowncase(al_str(head(hdr))), xaTrTyname(nth(1n, hdr)), null);
  } else {
    return null;
  }
}

/**
 * Pass A fact a 1-argument numeric predicate yields about its argument along one branch: the proved scalar when it
 * holds (`numberp` proves `int` for a `num` local only), else `"!f64"` / `"!int"` for a failed `f64p` / `integerp`
 * or `numberp`, which split a `num` local exactly as they split `(or int f64)`; nil for every other builtin.
 */
export function xaTypScalarPredFact(name: unknown, truth: unknown): unknown {
  if (al_truthy(truth)) {
    if (al_equal(name, "numberp")) {
      return "#int";
    } else {
      return xaTypScalarPredTarget(name);
    }
  } else if (al_equal(name, "f64p")) {
    return "!f64";
  } else if ((al_equal(name, "integerp") || al_equal(name, "numberp"))) {
    return "!int";
  } else {
    return null;
  }
}

/**
 * Refined Pass A descriptor of a local under one predicate fact. The `num` facts of `xa-typ-scalar-pred-fact` only
 * ever narrow a `num` / `(? num)` local and leave any other type unchanged (never dead); the rest are proved scalars.
 */
export function xaTypPredRefineFact(tp: unknown, tgt: unknown): unknown {
  if (al_equal(tgt, "!f64")) {
    if (al_equal(tp, "num")) {
      return "int";
    } else if (al_equal(tp, "opt:num")) {
      return "opt:int";
    } else {
      return tp;
    }
  } else if (al_equal(tgt, "!int")) {
    if (al_equal(tp, "num")) {
      return "f64";
    } else if (al_equal(tp, "opt:num")) {
      return "opt:f64";
    } else {
      return tp;
    }
  } else if (al_equal(tgt, "#int")) {
    if ((al_equal(tp, "num") || al_equal(tp, "opt:num"))) {
      return "int";
    } else {
      return tp;
    }
  } else {
    return xaTypPredRefineOne(tp, tgt);
  }
}

/**
 * Generic-pass predicate narrowing that partitions a `num` (or `(? num)`) local like the union `(or int f64)` it
 * denotes: a failed `f64p` leaves `int`, a failed `numberp` / `integerp` leaves `f64`, and a held `numberp` proves the
 * exact `int`, as `integerp` already does. Every other type, closed unions included (`xa-gtyp-or-refine-mem` refines
 * their `num` members the same way), goes to `xa-gtyp-narrow-pred-type` in its `xa-gtyp-narrow-canon` form.
 */
export function xaGtypNarrowPredNum(bn: unknown, cur0: unknown, truth: unknown, st0: unknown): unknown {
  const cur = xaGtypNarrowCanon(cur0, null);
  const isopt = (pairp(cur) && al_equal(head(cur), "?"));
  const inner = (al_truthy(isopt) ? nth(1n, cur) : cur);
  if (((!(al_equal(inner, "num"))) || (xaGtypNarrowPredBnP(bn) === null))) {
    return xaGtypNarrowPredType(bn, cur, truth, st0);
  } else if ((truth === null)) {
    return xaGtypNarrowOrPred(bn, ["int", "f64"], isopt, null, st0);
  } else if (al_equal(bn, "numberp")) {
    return cons(true, "int");
  } else {
    return xaGtypNarrowPredType(bn, cur, truth, st0);
  }
}

/**
 * Canonical form of a local's type before predicate narrowing: a gradual `0` / `any` is the unknown `nil`, and nested
 * nullable wrappers collapse through `xa-gtyp-mk-opt`, so every spelling of a type narrows like its canonical form.
 */
export function xaGtypNarrowCanon(cur: unknown, opt: unknown): unknown {
  if ((pairp(cur) && al_equal(head(cur), "?") && pairp(tail(cur)))) {
    return xaGtypNarrowCanon(nth(1n, cur), true);
  } else if ((al_equal(cur, 0n) || al_equal(cur, "any"))) {
    return null;
  } else if (al_truthy(opt)) {
    return xaGtypMkOpt(cur);
  } else {
    return cur;
  }
}

/**
 * Classifies a held `f64p` on a local of generic type `tp0` for `xa-gtyp-f64-refine`: `'f64` refines it to `f64`,
 * `'keep` leaves it to `xa-gtyp-narrow-pred-num` (type parameters, unresolved variables, unions, newtypes, which it
 * reads through their erased base), and `'dead` prunes the branch, only for a type with no f64 value. `nil` is never
 * an f64, so a nullable `(? T)` is dead exactly when `T` is.
 */
export function xaGtypF64pKind(tp0: unknown, subst: unknown): unknown {
  const tp = xaGtypDeref(tp0, subst);
  const isopt = (pairp(tp) && al_equal(head(tp), "?"));
  const in_ = (al_truthy(isopt) ? xaGtypDeref(nth(1n, tp), subst) : tp);
  if ((al_truthy(isopt) && pairp(in_) && al_equal(head(in_), "?"))) {
    return xaGtypF64pKind(in_, subst);
  } else if (al_truthy(xaMtyNtMemberP(in_, xaSbGetVal(" ?st0", subst)))) {
    return sym("keep");
  } else if (((in_ === null) ||
    al_equal(in_, 0n) ||
    al_truthy(xaStrIn(in_, "f64", "float", "any", "__err__", "__unk__", "num")))) {
    return sym("f64");
  } else if ((pairp(in_) && al_equal(head(in_), "uv"))) {
    if (al_truthy(isopt)) {
      return sym("f64");
    } else {
      return sym("keep");
    }
  } else if (pairp(in_)) {
    if (al_truthy(xaStrIn(head(in_), "g", "fn", "h", "values"))) {
      return sym("dead");
    } else {
      return sym("keep");
    }
  } else {
    return sym("dead");
  }
}

