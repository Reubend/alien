// [Alien pure view (ts) | 180 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Explicit-stack symbol collector gathering all existing names in scope so SRA temporaries never collide. */
export function xaO2SraUsedLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      return xaO2SraUsedLoop(rem, xaAvlPut(al_str(x), true, acc));
    } else if (pairp(x)) {
      return xaO2SraUsedLoop(cons(head(x), cons(tail(x), rem)), acc);
    } else {
      return xaO2SraUsedLoop(rem, acc);
    }
  }
}

/** Initializes the collision-avoidance symbol set for `-O2` scalar replacement of aggregates (SRA). */
export function xaO2SraUsedInit(exprs: unknown, bnds: unknown, kept: unknown): unknown {
  return xaO2SraUsedLoop([exprs, bnds, kept], null);
}

/** Allocates a fresh `__sra_<n>` temporary symbol disjoint from local names, functions, and globals. */
export function xaO2SraFreshSym(ctr: unknown, used: unknown, eshad: unknown, funs: unknown, globs: unknown): unknown {
  const nm = ("__sra_" + al_str(ctr));
  if (((!(xaSbHasP(nm, used) === null)) ||
    (!(xaSbHasP(nm, eshad) === null)) ||
    (!(xaSbGet(nm, funs) === null)) ||
    (!(xaSbGet(nm, globs) === null)) ||
    (!(xaSbGet(stringDowncase(nm), globs) === null)))) {
    return xaO2SraFreshSym((ctr + 1n), used, eshad, funs, globs);
  } else {
    return cons(stringToSymbol(nm), cons((ctr + 1n), xaAvlPut(nm, true, used)));
  }
}

/** Allocates one `__sra_<n>` binding per field of a scalar-replaced `cons`, `vec`, or raw struct constructor. */
export function xaO2SraMkSyms(elems: unknown, ctr: unknown, used: unknown, eshad: unknown, funs: unknown, globs: unknown, syms_acc: unknown, rev_bnds: unknown): unknown {
  if ((elems === null)) {
    return [reverse(syms_acc), rev_bnds, ctr, used];
  } else {
    const fr = xaO2SraFreshSym(ctr, used, eshad, funs, globs);
    const s = head(fr);
    const nctr = head(tail(fr));
    const nused = tail(tail(fr));
    return xaO2SraMkSyms(tail(elems), nctr, nused, eshad, funs, globs, cons(s, syms_acc), cons([s, head(elems)], rev_bnds));
  }
}

/** Runs gradual type inference inside the `-O2` AST rewriter using the current `tenv`, `mset`, and `ctxinfo`. */
export function xaO2RwInferTyp(expr: unknown, tenv: unknown, mset: unknown, ctxinfo: unknown): unknown {
  const typtbl = nth(3n, ctxinfo);
  const ftypes = ((typtbl === null) ? null : head(typtbl));
  const stypes = ((typtbl === null) ? null : head(tail(typtbl)));
  return xaTypInferVal(expr, tenv, [nth(0n, ctxinfo), ftypes, stypes, mset, sym("sound"), nth(1n, ctxinfo)]);
}

/**
 * Verifies every field expression of a raw-f64/raw-i64 struct has the exact required element type before
 * SRA eliminates its tag check.
 */
export function xaO2SraAllTypP(es: unknown, want: unknown, tenv: unknown, mset: unknown, ctxinfo: unknown): unknown {
  if ((es === null)) {
    return true;
  } else if (al_equal(xaO2RwInferTyp(head(es), tenv, mset, ctxinfo), want)) {
    return xaO2SraAllTypP(tail(es), want, tenv, mset, ctxinfo);
  } else {
    return null;
  }
}

/** Verifies slot 0 of a raw struct constructor is a constant quoted symbol or symbol before SRA. */
export function xaO2SraTagConstP(e: unknown): unknown {
  return (al_bool((!(xaO2EqSymQ(e) === null))) || symbolp(e));
}

/**
 * Recognizes an SRA-eligible constructor RHS (`cons`, `vec`, or type-verified raw-f64/raw-i64 struct) and
 * returns its layout spec.
 */
export function xaO2SraRhsSpec(rhs: unknown, shad: unknown, rhsTenv: unknown, mset: unknown, ctxinfo: unknown): unknown {
  if (((pairp(rhs) === null) || (symbolp(head(rhs)) === null))) {
    return null;
  } else {
    const hn = al_str(head(rhs));
    const args = tail(rhs);
    if ((!(xaO2ShadowedP(hn, shad) === null))) {
      return null;
    } else if ((al_equal(hn, "cons") && al_equal(xaListLen(args), 2n))) {
      return [sym("cons"), 0n, 2n, args];
    } else if (al_equal(hn, "vec")) {
      return [sym("vec"), 0n, xaListLen(args), args];
    } else if (al_equal(hn, "__xa_raw_f64_struct")) {
      const nlen = xaListLen(args);
      if (((nlen >= 2n) &&
        (nlen <= 7n) &&
        al_truthy(xaO2SraTagConstP(head(args))) &&
        al_truthy(xaO2SraAllTypP(tail(args), "f64", rhsTenv, mset, ctxinfo)))) {
        return [sym("__xa_raw_f64_struct"), 0n, nlen, args];
      } else {
        return null;
      }
    } else if (al_equal(hn, "__xa_raw_i64_struct")) {
      const nlen = xaListLen(args);
      if (((nlen >= 2n) &&
        (nlen <= 7n) &&
        al_truthy(xaO2SraTagConstP(head(args))) &&
        al_truthy(xaO2SraAllTypP(tail(args), 1n, rhsTenv, mset, ctxinfo)))) {
        return [sym("__xa_raw_i64_struct"), 0n, nlen, args];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Checks whether a consumer call on an SRA candidate is a statically in-bounds field read, length, or type predicate. */
export function xaO2SraValidReadP(kind: unknown, minidx: unknown, n: unknown, elemsOrCnt: unknown, hn: unknown, args: unknown, argc: unknown): unknown {
  if (al_eq(kind, sym("cons"))) {
    return (
      al_equal(argc, 1n) &&
      (
        al_equal(hn, "car") ||
        (
          al_equal(hn, "cdr") ||
          (al_equal(hn, "pairp") || (al_equal(hn, "null") || al_equal(hn, "not")))
        )
      )
    );
  } else if ((al_equal(argc, 1n) && (al_equal(hn, "vecp") || al_equal(hn, "null") || al_equal(hn, "not")))) {
    return true;
  } else if ((al_equal(argc, 1n) && (al_equal(hn, "vec-len") || al_equal(hn, "len")))) {
    return true;
  } else if ((al_equal(argc, 2n) && (al_equal(hn, "vec-ref") || al_equal(hn, "at")))) {
    const ci = nth(1n, args);
    return (numberp(ci) && (al_bool((ci >= minidx)) && al_bool((ci < elemsOrCnt))));
  } else {
    return (
      al_equal(argc, 2n)
        ? (
          ((al_eq(kind, sym("__xa_raw_f64_struct")) && al_equal(hn, "__xa_raw_f64_ref")) ||
            (al_eq(kind, sym("__xa_raw_i64_struct")) && al_equal(hn, "__xa_raw_i64_ref")))
            ? (() => {
              const ci = nth(1n, args);
              return (numberp(ci) && (al_bool((ci >= 1n)) && al_bool((ci < elemsOrCnt))));
            })()
            : null
        )
        : null
    );
  }
}

/** Pushes expressions with `(imm-shad op-shad in-lam)` onto the `-O2` SRA non-escape verifier stack. */
export function xaO2SraPushCheck(es: unknown, imm: unknown, op: unknown, inLam: unknown, stk: unknown): unknown {
  if ((es === null)) {
    return stk;
  } else {
    return xaO2SraPushCheck(tail(es), imm, op, inLam, cons([head(es), imm, op, inLam], stk));
  }
}

/** Queues all `cond` test and body expressions onto the SRA non-escape check stack. */
export function xaO2SraPushCondChk(cls: unknown, imm: unknown, op: unknown, inLam: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      return xaO2SraPushCondChk(tail(cls), imm, op, inLam, xaO2SraPushCheck(cl, imm, op, inLam, stk));
    } else {
      return xaO2SraPushCondChk(tail(cls), imm, op, inLam, stk);
    }
  }
}

/** Queues all `case` clause bodies onto the SRA non-escape check stack. */
export function xaO2SraPushCaseChk(cls: unknown, imm: unknown, op: unknown, inLam: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      return xaO2SraPushCaseChk(tail(cls), imm, op, inLam, xaO2SraPushCheck(tail(cl), imm, op, inLam, stk));
    } else {
      return xaO2SraPushCaseChk(tail(cls), imm, op, inLam, stk);
    }
  }
}

/** Queues `let*` initializers and body with incrementally updated shadow sets for SRA non-escape checking. */
export function xaO2SraLetstarChk(bnds: unknown, body: unknown, imm: unknown, op: unknown, inLam: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return cons(true, xaO2SraPushCheck(body, imm, op, inLam, stk));
  } else {
    const b0 = head(bnds);
    if (((pairp(b0) === null) || (symbolp(head(b0)) === null) || (pairp(tail(b0)) === null))) {
      return null;
    } else {
      const bnm = al_str(head(b0));
      const nimm = xaAvlPut(bnm, true, imm);
      const nop = xaAvlPut(bnm, true, op);
      return xaO2SraLetstarChk(tail(bnds), body, nimm, nop, inLam, cons([nth(1n, b0), imm, op, inLam], stk));
    }
  }
}

/**
 * Explicit-stack non-escape check proving an aggregate binding is only used in valid non-escaping reads,
 * predicates, or `if` truthiness.
 */
export function xaO2SraCheckLoop(stk: unknown, vname: unknown, kind: unknown, minidx: unknown, nlen: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const expr = nth(0n, it);
    const imm = nth(1n, it);
    const op = nth(2n, it);
    const inLam = nth(3n, it);
    if (symbolp(expr)) {
      if ((al_equal(al_str(expr), vname) && (xaSbHasP(vname, imm) === null))) {
        return null;
      } else {
        return xaO2SraCheckLoop(rem, vname, kind, minidx, nlen);
      }
    } else if ((pairp(expr) === null)) {
      return xaO2SraCheckLoop(rem, vname, kind, minidx, nlen);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaO2SraCheckLoop(xaO2SraPushCheck(expr, imm, op, inLam, rem), vname, kind, minidx, nlen);
      } else {
        const hn = al_str(hd);
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaO2SraCheckLoop(rem, vname, kind, minidx, nlen);
        } else if ((al_equal(hn, vname) && (xaSbHasP(vname, imm) === null))) {
          return null;
        } else if (al_equal(hn, "lambda")) {
          if (((pairp(args) === null) || (xaO2ScAllSymsP(head(args)) === null))) {
            return null;
          } else {
            const nimm = xaSymSetAddList(head(args), imm);
            const nop = xaSymSetAddList(head(args), op);
            return xaO2SraCheckLoop(xaO2SraPushCheck(tail(args), nimm, nop, true, rem), vname, kind, minidx, nlen);
          }
        } else if (al_equal(hn, "let")) {
          if (((pairp(args) === null) ||
            (pairp(tail(args)) === null) ||
            (xaO2ScLetBndsOkP(head(args)) === null))) {
            return null;
          } else {
            const bnds = head(args);
            const bnames = xaO2LetBndNames(bnds, null);
            const nimm = xaSymSetAddList(bnames, imm);
            const nop = xaSymSetAddList(bnames, op);
            const s1 = xaO2SraPushCheck(tail(args), nimm, nop, inLam, rem);
            return xaO2SraCheckLoop(xaO2SraPushCheck(xaO2CollectRhss(bnds, null), imm, op, inLam, s1), vname, kind, minidx, nlen);
          }
        } else if (al_equal(hn, "let*")) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return null;
          } else {
            const lr = xaO2SraLetstarChk(head(args), tail(args), imm, op, inLam, rem);
            if ((lr === null)) {
              return null;
            } else {
              return xaO2SraCheckLoop(tail(lr), vname, kind, minidx, nlen);
            }
          }
        } else if (al_equal(hn, "mv-let")) {
          if (((pairp(args) === null) ||
            (pairp(tail(args)) === null) ||
            (pairp(tail(tail(args))) === null) ||
            (xaO2ScAllSymsP(head(args)) === null))) {
            return null;
          } else {
            const nimm = xaSymSetAddList(head(args), imm);
            const nop = xaSymSetAddList(head(args), op);
            const s1 = xaO2SraPushCheck(tail(tail(args)), nimm, nop, inLam, rem);
            return xaO2SraCheckLoop(cons([nth(1n, args), imm, op, inLam], s1), vname, kind, minidx, nlen);
          }
        } else if (al_equal(hn, "cond")) {
          return xaO2SraCheckLoop(xaO2SraPushCondChk(args, imm, op, inLam, rem), vname, kind, minidx, nlen);
        } else if (al_equal(hn, "case")) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return null;
          } else {
            return xaO2SraCheckLoop(cons([head(args), imm, op, inLam], xaO2SraPushCaseChk(tail(args), imm, op, inLam, rem)), vname, kind, minidx, nlen);
          }
        } else if (al_equal(hn, "__xa_setq")) {
          if (((pairp(args) === null) || (symbolp(head(args)) === null) || (pairp(tail(args)) === null))) {
            return null;
          } else if ((al_equal(al_str(head(args)), vname) && (xaSbHasP(vname, imm) === null))) {
            return null;
          } else {
            return xaO2SraCheckLoop(xaO2SraPushCheck(tail(args), imm, op, inLam, rem), vname, kind, minidx, nlen);
          }
        } else {
          const argc = xaListLen(args);
          if (((inLam === null) &&
            (xaSbHasP(vname, imm) === null) &&
            al_equal(hn, "if") &&
            (al_equal(argc, 2n) || al_equal(argc, 3n)) &&
            al_truthy(xaO2IsVarP(head(args), vname)))) {
            return xaO2SraCheckLoop(xaO2SraPushCheck(tail(args), imm, op, inLam, rem), vname, kind, minidx, nlen);
          } else if (((inLam === null) &&
            (xaSbHasP(vname, imm) === null) &&
            (xaO2ShadowedP(hn, op) === null) &&
            pairp(args) &&
            al_truthy(xaO2IsVarP(head(args), vname)) &&
            al_truthy(xaO2SraValidReadP(kind, minidx, nlen, nlen, hn, args, argc)))) {
            return xaO2SraCheckLoop(rem, vname, kind, minidx, nlen);
          } else {
            return xaO2SraCheckLoop(xaO2SraPushCheck(args, imm, op, inLam, rem), vname, kind, minidx, nlen);
          }
        }
      }
    }
  }
}

/**
 * Maps each SRA-eligible read (`car`/`cdr`/`vec-ref`/`len`/`pairp`/`vecp`/`null`) to its replacement scalar
 * temp or constant.
 */
export function xaO2SraReplVal(hn: unknown, args: unknown, kind: unknown, nlen: unknown, syms: unknown): unknown {
  if (al_eq(kind, sym("cons"))) {
    if (al_equal(hn, "car")) {
      return nth(0n, syms);
    } else if (al_equal(hn, "cdr")) {
      return nth(1n, syms);
    } else if (al_equal(hn, "pairp")) {
      return [sym("quote"), true];
    } else {
      return null;
    }
  } else if (al_equal(hn, "vecp")) {
    return [sym("quote"), true];
  } else if ((al_equal(hn, "null") || al_equal(hn, "not"))) {
    return null;
  } else if ((al_equal(hn, "vec-len") || al_equal(hn, "len"))) {
    return nlen;
  } else {
    return nth(nth(1n, args), syms);
  }
}

/** Explicit-stack list rewriter replacing reads of a scalar-replaced aggregate with scalar temps or constants. */
export function xaO2SraRwList(xs: unknown, imm: unknown, op: unknown, kstk: unknown, vname: unknown, kind: unknown, minidx: unknown, nlen: unknown, syms: unknown): unknown {
  if ((xs === null)) {
    return xaO2SraRwCont(null, kstk, vname, kind, minidx, nlen, syms);
  } else {
    return xaO2SraRwEval(head(xs), imm, op, cons([0n, null, tail(xs), imm, op], kstk), vname, kind, minidx, nlen, syms);
  }
}

/** Explicit-stack SRA rewriter processing `case` clause bodies. */
export function xaO2SraRwClauses(cls: unknown, imm: unknown, op: unknown, kstk: unknown, vname: unknown, kind: unknown, minidx: unknown, nlen: unknown, syms: unknown): unknown {
  if ((cls === null)) {
    return xaO2SraRwCont(null, kstk, vname, kind, minidx, nlen, syms);
  } else {
    const cl0 = head(cls);
    return xaO2SraRwList(tail(cl0), imm, op, cons([4n, null, tail(cls), head(cl0), imm, op], kstk), vname, kind, minidx, nlen, syms);
  }
}

/** Explicit-stack SRA rewriter threading shadow sets across `let*` bindings and body. */
export function xaO2SraRwLetstar(bnds: unknown, body: unknown, imm: unknown, op: unknown, kstk: unknown, vname: unknown, kind: unknown, minidx: unknown, nlen: unknown, syms: unknown): unknown {
  if ((bnds === null)) {
    return xaO2SraRwList(body, imm, op, cons([1n, [sym("let*"), null]], kstk), vname, kind, minidx, nlen, syms);
  } else {
    const b0 = head(bnds);
    return xaO2SraRwEval(nth(1n, b0), imm, op, cons([2n, sym("let*"), null, tail(bnds), body, head(b0), imm, op, true], kstk), vname, kind, minidx, nlen, syms);
  }
}

/** Explicit-stack SRA AST rewriter replacing field reads with `__sra_*` temps and `(if v ...)` tests with `(if 't ...)`. */
export function xaO2SraRwEval(expr: unknown, imm: unknown, op: unknown, kstk: unknown, vname: unknown, kind: unknown, minidx: unknown, nlen: unknown, syms: unknown): unknown {
  if ((pairp(expr) === null)) {
    return xaO2SraRwCont(expr, kstk, vname, kind, minidx, nlen, syms);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((symbolp(hd) === null)) {
      return xaO2SraRwList(expr, imm, op, kstk, vname, kind, minidx, nlen, syms);
    } else {
      const hn = al_str(hd);
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaO2SraRwCont(expr, kstk, vname, kind, minidx, nlen, syms);
      } else {
        const argc = xaListLen(args);
        if (((xaSbHasP(vname, imm) === null) &&
          (xaO2ShadowedP(hn, op) === null) &&
          pairp(args) &&
          al_truthy(xaO2IsVarP(head(args), vname)) &&
          al_truthy(xaO2SraValidReadP(kind, minidx, nlen, nlen, hn, args, argc)))) {
          return xaO2SraRwCont(xaO2SraReplVal(hn, args, kind, nlen, syms), kstk, vname, kind, minidx, nlen, syms);
        } else if (((xaSbHasP(vname, imm) === null) &&
          al_equal(hn, "if") &&
          (al_equal(argc, 2n) || al_equal(argc, 3n)) &&
          al_truthy(xaO2IsVarP(head(args), vname)))) {
          return xaO2SraRwList(tail(args), imm, op, cons([1n, [sym("if"), [sym("quote"), true]]], kstk), vname, kind, minidx, nlen, syms);
        } else if (al_equal(hn, "let")) {
          const bnds = head(args);
          if ((bnds === null)) {
            return xaO2SraRwList(tail(args), imm, op, cons([1n, [hd, null]], kstk), vname, kind, minidx, nlen, syms);
          } else {
            const b0 = head(bnds);
            return xaO2SraRwEval(nth(1n, b0), imm, op, cons([2n, hd, null, tail(bnds), tail(args), head(b0), imm, op, null], kstk), vname, kind, minidx, nlen, syms);
          }
        } else if (al_equal(hn, "let*")) {
          return xaO2SraRwLetstar(head(args), tail(args), imm, op, kstk, vname, kind, minidx, nlen, syms);
        } else if (al_equal(hn, "cond")) {
          if ((args === null)) {
            return xaO2SraRwCont([hd], kstk, vname, kind, minidx, nlen, syms);
          } else {
            return xaO2SraRwList(head(args), imm, op, cons([3n, null, tail(args), imm, op], cons([1n, [hd]], kstk)), vname, kind, minidx, nlen, syms);
          }
        } else if (al_equal(hn, "case")) {
          return xaO2SraRwEval(head(args), imm, op, cons([5n, hd, tail(args), imm, op], kstk), vname, kind, minidx, nlen, syms);
        } else if (al_equal(hn, "mv-let")) {
          const vars = head(args);
          const nimm = xaSymSetAddList(vars, imm);
          const nop = xaSymSetAddList(vars, op);
          return xaO2SraRwEval(nth(1n, args), imm, op, cons([8n, vars, tail(tail(args)), nimm, nop], kstk), vname, kind, minidx, nlen, syms);
        } else if (al_equal(hn, "lambda")) {
          const nimm = xaSymSetAddList(head(args), imm);
          const nop = xaSymSetAddList(head(args), op);
          return xaO2SraRwList(tail(args), nimm, nop, cons([1n, [hd, head(args)]], kstk), vname, kind, minidx, nlen, syms);
        } else if (al_equal(hn, "__xa_setq")) {
          return xaO2SraRwList(tail(args), imm, op, cons([1n, [hd, head(args)]], kstk), vname, kind, minidx, nlen, syms);
        } else {
          return xaO2SraRwList(args, imm, op, cons([1n, [hd]], kstk), vname, kind, minidx, nlen, syms);
        }
      }
    }
  }
}

/** Continuation handler for `xa-o2-sra-rw-eval` rebuilding rewritten forms after scalar replacement. */
export function xaO2SraRwCont(val: unknown, kstk: unknown, vname: unknown, kind: unknown, minidx: unknown, nlen: unknown, syms: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const fk = head(fr);
    if (al_equal(fk, 0n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaO2SraRwCont(reverse(ndone), rem, vname, kind, minidx, nlen, syms);
      } else {
        return xaO2SraRwEval(head(todo), nth(3n, fr), nth(4n, fr), cons([0n, ndone, tail(todo), nth(3n, fr), nth(4n, fr)], rem), vname, kind, minidx, nlen, syms);
      }
    } else if (al_equal(fk, 1n)) {
      return xaO2SraRwCont(xaAppendFast(nth(1n, fr), val), rem, vname, kind, minidx, nlen, syms);
    } else if (al_equal(fk, 2n)) {
      const hd = nth(1n, fr);
      const vsym = nth(5n, fr);
      const ndone = cons([vsym, val], nth(2n, fr));
      const btodo = nth(3n, fr);
      const body = nth(4n, fr);
      const cimm = nth(6n, fr);
      const cop = nth(7n, fr);
      const isstar = nth(8n, fr);
      const bnm = al_str(xaMacBndVar([vsym, null]));
      const nimm = (al_truthy(isstar) ? xaAvlPut(bnm, true, cimm) : cimm);
      const nop = (al_truthy(isstar) ? xaAvlPut(bnm, true, cop) : cop);
      if ((btodo === null)) {
        const rbnds = reverse(ndone);
        const bnames = xaO2LetBndNames(rbnds, null);
        const fimm = (al_truthy(isstar) ? nimm : xaSymSetAddList(bnames, cimm));
        const fop = (al_truthy(isstar) ? nop : xaSymSetAddList(bnames, cop));
        return xaO2SraRwList(body, fimm, fop, cons([1n, [hd, rbnds]], rem), vname, kind, minidx, nlen, syms);
      } else {
        const bn = head(btodo);
        return xaO2SraRwEval(nth(1n, bn), nimm, nop, cons([2n, hd, ndone, tail(btodo), body, head(bn), nimm, nop, isstar], rem), vname, kind, minidx, nlen, syms);
      }
    } else if (al_equal(fk, 3n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaO2SraRwCont(reverse(ndone), rem, vname, kind, minidx, nlen, syms);
      } else {
        return xaO2SraRwList(head(todo), nth(3n, fr), nth(4n, fr), cons([3n, ndone, tail(todo), nth(3n, fr), nth(4n, fr)], rem), vname, kind, minidx, nlen, syms);
      }
    } else if (al_equal(fk, 4n)) {
      const ncl = cons(nth(3n, fr), val);
      const ndone = cons(ncl, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaO2SraRwCont(reverse(ndone), rem, vname, kind, minidx, nlen, syms);
      } else {
        const nxt = head(todo);
        return xaO2SraRwList(tail(nxt), nth(4n, fr), nth(5n, fr), cons([4n, ndone, tail(todo), head(nxt), nth(4n, fr), nth(5n, fr)], rem), vname, kind, minidx, nlen, syms);
      }
    } else if (al_equal(fk, 5n)) {
      return xaO2SraRwClauses(nth(2n, fr), nth(3n, fr), nth(4n, fr), cons([1n, [nth(1n, fr), val]], rem), vname, kind, minidx, nlen, syms);
    } else {
      return xaO2SraRwList(nth(2n, fr), nth(3n, fr), nth(4n, fr), cons([1n, [sym("mv-let"), nth(1n, fr), val]], rem), vname, kind, minidx, nlen, syms);
    }
  }
}

/**
 * Attempts `-O2` SRA on a `cons`/`vec`/raw-struct binding: checks non-escape, allocates scalar temps, and
 * rewrites all reads.
 */
export function xaO2TrySra(vname: unknown, rhs: unknown, scope: unknown, allb: unknown, kept: unknown, mset: unknown, globs: unknown, rhsShad: unknown, bodyShad: unknown, rhsTenv: unknown, ctxinfo: unknown): unknown {
  if ((!(xaSbHasP(vname, mset) === null))) {
    return null;
  } else {
    const sp = xaO2SraRhsSpec(rhs, rhsShad, rhsTenv, mset, ctxinfo);
    if ((sp === null)) {
      return null;
    } else {
      const kind = nth(0n, sp);
      const minidx = nth(1n, sp);
      const nlen = nth(2n, sp);
      const elems = nth(3n, sp);
      if ((xaO2SraCheckLoop(xaO2SraPushCheck(scope, null, bodyShad, null, null), vname, kind, minidx, nlen) === null)) {
        return null;
      } else {
        const used = xaO2SraUsedInit(scope, allb, kept);
        const funs = ((ctxinfo === null) ? null : nth(1n, ctxinfo));
        const mk = xaO2SraMkSyms(elems, 0n, used, bodyShad, funs, globs, null, null);
        const syms = nth(0n, mk);
        const revBnds = nth(1n, mk);
        const rw = xaO2SraRwList(scope, null, bodyShad, null, vname, kind, minidx, nlen, syms);
        return cons(revBnds, rw);
      }
    }
  }
}

/** Wrapper invoking `xa-o2-strict-fixnum-p` inside the `-O2` AST rewriter from `ctxinfo`. */
export function xaO2RwStrictFixnumP(expr: unknown, sfenv: unknown, shad: unknown, tenv: unknown, mset: unknown, ctxinfo: unknown): unknown {
  const curfn = nth(0n, ctxinfo);
  const funs = nth(1n, ctxinfo);
  const typtbl = nth(3n, ctxinfo);
  const totalset = xaNthSafe(4n, ctxinfo);
  const globs = xaNthSafe(7n, ctxinfo);
  const ftypes = ((typtbl === null) ? null : head(typtbl));
  const stypes = ((typtbl === null) ? null : head(tail(typtbl)));
  const tstate = [curfn, ftypes, stypes, mset, sym("sound"), funs];
  return xaO2StrictFixnumP(expr, sfenv, shad, tenv, tstate, totalset, globs);
}

/** Evaluates sound gradual types for each element of a `(vec ...)` constructor expression. */
export function xaO2RwElemTypesLoop(xs: unknown, tenv: unknown, mset: unknown, ctxinfo: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaO2RwElemTypesLoop(tail(xs), tenv, mset, ctxinfo, cons(xaO2RwInferTyp(head(xs), tenv, mset, ctxinfo), acc));
  }
}

/** Returns the list of sound element types when `rhs` is an unshadowed `(vec ...)` constructor, else nil. */
export function xaO2RwVecElemTypes(rhs: unknown, shad: unknown, tenv: unknown, mset: unknown, ctxinfo: unknown): unknown {
  if ((pairp(rhs) &&
    symbolp(head(rhs)) &&
    al_equal(al_str(head(rhs)), "vec") &&
    (xaO2ShadowedP("vec", shad) === null) &&
    pairp(tail(rhs)))) {
    return xaO2RwElemTypesLoop(tail(rhs), tenv, mset, ctxinfo, null);
  } else {
    return null;
  }
}

/** Extends `cvenv` across parallel `let` bindings with sound `(vec ...)` element types for unmutated, non-duplicate bindings. */
export function xaO2RwBindLetCvenv(rbnds: unknown, allb: unknown, oshad: unknown, otenv: unknown, ocv: unknown, mset: unknown, ctxinfo: unknown, acc: unknown): unknown {
  if ((rbnds === null)) {
    return acc;
  } else {
    const b = head(rbnds);
    const bnm = al_str(xaMacBndVar(b));
    const cv = (
      ((!(xaSbHasP(bnm, mset) === null)) || (xaO2BceCountBnd(allb, bnm, 0n) > 1n))
        ? null
        : xaO2RwVecElemTypes(nth(1n, b), oshad, otenv, mset, ctxinfo)
    );
    return xaO2RwBindLetCvenv(tail(rbnds), allb, oshad, otenv, ocv, mset, ctxinfo, xaAvlPut(bnm, cv, acc));
  }
}

/** Extends `tenv` across parallel `let` bindings with inferred types of unmutated RHSs. */
export function xaO2RwBindLetTenv(rbnds: unknown, otenv: unknown, mset: unknown, ctxinfo: unknown, acc: unknown): unknown {
  if ((rbnds === null)) {
    return acc;
  } else {
    const b = head(rbnds);
    const bnm = al_str(xaMacBndVar(b));
    const bt = ((!(xaSbHasP(bnm, mset) === null)) ? 0n : xaO2RwInferTyp(nth(1n, b), otenv, mset, ctxinfo));
    return xaO2RwBindLetTenv(tail(rbnds), otenv, mset, ctxinfo, xaAvlPut(bnm, bt, acc));
  }
}

/** Extends `sfenv` across parallel `let` bindings with strict-fixnum proofs for unmutated, non-duplicate bindings. */
export function xaO2RwBindLetSfenv(rbnds: unknown, allb: unknown, oshad: unknown, otenv: unknown, osf: unknown, mset: unknown, ctxinfo: unknown, acc: unknown): unknown {
  if ((rbnds === null)) {
    return acc;
  } else {
    const b = head(rbnds);
    const bnm = al_str(xaMacBndVar(b));
    const ok = (
      ((!(xaSbHasP(bnm, mset) === null)) || (xaO2BceCountBnd(allb, bnm, 0n) > 1n))
        ? null
        : xaO2RwStrictFixnumP(nth(1n, b), osf, oshad, otenv, mset, ctxinfo)
    );
    return xaO2RwBindLetSfenv(tail(rbnds), allb, oshad, otenv, osf, mset, ctxinfo, xaAvlPut(bnm, (al_truthy(ok) ? true : null), acc));
  }
}

/**
 * Bottom-up `-O2` optimizer for parallel `let`: tries SRA, slice sinking, copy prop, CSE, and trap-free DCE
 * per binding.
 */
export function xaO2SimplifyLetLoop(bnds: unknown, allb: unknown, idx: unknown, body: unknown, mset: unknown, globs: unknown, shad: unknown, bshad: unknown, otenv: unknown, osf: unknown, ctxinfo: unknown, kept: unknown): unknown {
  if ((bnds === null)) {
    const rk = reverse(kept);
    if ((rk === null)) {
      return xaO2WrapBodyExprs(body);
    } else {
      return cons(sym("let"), cons(rk, body));
    }
  } else {
    const b = head(bnds);
    const vname = al_str(xaMacBndVar(b));
    const rhs = nth(1n, b);
    const keep = (pairp(head(b)) ? true : xaO2LetOtherBindsP(allb, idx, 0n, vname));
    const sra = (
      al_truthy(keep)
        ? null
        : xaO2TrySra(vname, rhs, body, allb, kept, mset, globs, shad, bshad, otenv, ctxinfo)
    );
    if ((!(sra === null))) {
      return xaO2SimplifyLetLoop(tail(bnds), allb, (idx + 1n), tail(sra), mset, globs, shad, bshad, otenv, osf, ctxinfo, xaAppendFast(head(sra), kept));
    } else {
      const sl = (
        ((keep === null) && al_truthy(xaO2AllTrapfreePureRhssP(tail(bnds), shad)))
          ? xaO2SliceCallP(rhs)
          : null
      );
      const rw = (
        ((sl === null) ||
          al_truthy(xaO2LetOtherBindsP(allb, idx, 0n, vname)) ||
          al_truthy(xaO2LetOtherBindsP(allb, idx, 0n, xaO2ImmName(nth(0n, sl)))) ||
          al_truthy(xaO2LetOtherBindsP(allb, idx, 0n, xaO2ImmName(nth(1n, sl)))) ||
          al_truthy(xaO2LetOtherBindsP(allb, idx, 0n, xaO2ImmName(nth(2n, sl)))))
          ? null
          : xaO2TrySinkSlice(vname, rhs, body, mset, globs, shad, bshad)
      );
      if ((!(rw === null))) {
        return xaO2SimplifyLetLoop(tail(bnds), allb, (idx + 1n), rw, mset, globs, shad, bshad, otenv, osf, ctxinfo, kept);
      } else {
        const cp = (
          (al_truthy(keep) || al_truthy(xaO2UniqSymP(rhs, ctxinfo)))
            ? null
            : xaO2TryCopyPropLet(vname, rhs, allb, idx, body, mset, globs, xaSbHasP("t", shad), shad)
        );
        if ((!(cp === null))) {
          return xaO2SimplifyLetLoop(tail(bnds), allb, (idx + 1n), tail(cp), mset, globs, shad, bshad, otenv, osf, ctxinfo, kept);
        } else {
          const cse = (
            al_truthy(keep)
              ? null
              : xaO2TryCseIn(vname, rhs, body, allb, idx, null, shad, otenv, mset, globs, ctxinfo)
          );
          if ((!(cse === null))) {
            return xaO2SimplifyLetLoop(tail(bnds), allb, (idx + 1n), cse, mset, globs, shad, bshad, otenv, osf, ctxinfo, cons(b, kept));
          } else if (((keep === null) &&
            (xaSbHasP(vname, mset) === null) &&
            al_truthy(xaO2TfPureInP(rhs, shad, otenv, osf, mset, ctxinfo)) &&
            (xaExprsUseVarP(body, vname) === null))) {
            return xaO2SimplifyLetLoop(tail(bnds), allb, (idx + 1n), body, mset, globs, shad, bshad, otenv, osf, ctxinfo, kept);
          } else {
            return xaO2SimplifyLetLoop(tail(bnds), allb, (idx + 1n), body, mset, globs, shad, bshad, otenv, osf, ctxinfo, cons(b, kept));
          }
        }
      }
    }
  }
}

/** Bottom-up `-O2` optimizer for `let*` (right-to-left): tries SRA, slice sinking, copy prop, CSE, and trap-free DCE. */
export function xaO2SimplifyLetstarLoop(rbnds: unknown, renvs: unknown, curbody: unknown, kept: unknown, mset: unknown, globs: unknown, ctxinfo: unknown): unknown {
  if ((rbnds === null)) {
    if ((kept === null)) {
      return xaO2WrapBodyExprs(curbody);
    } else {
      return cons(sym("let*"), cons(kept, curbody));
    }
  } else {
    const b = head(rbnds);
    const env = head(renvs);
    const vname = al_str(xaMacBndVar(b));
    const rhs = nth(1n, b);
    const scope = ((kept === null) ? curbody : [cons(sym("let*"), cons(kept, curbody))]);
    const shad = nth(0n, env);
    const rhsTenv = nth(1n, env);
    const rhsSfenv = nth(2n, env);
    const sra = (
      pairp(head(b))
        ? null
        : xaO2TrySra(vname, rhs, scope, rbnds, kept, mset, globs, shad, shad, rhsTenv, ctxinfo)
    );
    if ((!(sra === null))) {
      return xaO2SimplifyLetstarLoop(tail(rbnds), tail(renvs), tail(sra), reverse(head(sra)), mset, globs, ctxinfo);
    } else {
      const rw = (pairp(head(b)) ? null : xaO2TrySinkSlice(vname, rhs, scope, mset, globs, shad, shad));
      if ((!(rw === null))) {
        return xaO2SimplifyLetstarLoop(tail(rbnds), tail(renvs), rw, null, mset, globs, ctxinfo);
      } else {
        const cp = (
          (pairp(head(b)) || al_truthy(xaO2UniqSymP(rhs, ctxinfo)))
            ? null
            : xaO2TryCopyPropLetstar(vname, rhs, scope, mset, globs, xaSbHasP("t", shad), shad)
        );
        if ((!(cp === null))) {
          return xaO2SimplifyLetstarLoop(tail(rbnds), tail(renvs), tail(cp), null, mset, globs, ctxinfo);
        } else {
          const cse = (
            pairp(head(b))
              ? null
              : xaO2TryCseIn(vname, rhs, scope, rbnds, 0n, true, shad, rhsTenv, mset, globs, ctxinfo)
          );
          if ((!(cse === null))) {
            if ((kept === null)) {
              return xaO2SimplifyLetstarLoop(tail(rbnds), tail(renvs), cse, [b], mset, globs, ctxinfo);
            } else {
              return xaO2SimplifyLetstarLoop(tail(rbnds), tail(renvs), tail(tail(head(cse))), cons(b, head(tail(head(cse)))), mset, globs, ctxinfo);
            }
          } else if (((pairp(head(b)) === null) &&
            (xaSbHasP(vname, mset) === null) &&
            al_truthy(xaO2TfPureInP(rhs, shad, rhsTenv, rhsSfenv, mset, ctxinfo)) &&
            (xaExprsUseVarP(scope, vname) === null))) {
            return xaO2SimplifyLetstarLoop(tail(rbnds), tail(renvs), curbody, kept, mset, globs, ctxinfo);
          } else {
            return xaO2SimplifyLetstarLoop(tail(rbnds), tail(renvs), curbody, cons(b, kept), mset, globs, ctxinfo);
          }
        }
      }
    }
  }
}

/** Dispatches `-O2` binding-level simplification for `let` vs `let*`, reusing precomputed reversed `let*` env snapshots. */
export function xaO2SimplifyLetWith(hd: unknown, bnds: unknown, rbnds: unknown, renvs: unknown, body: unknown, mset: unknown, globs: unknown, shad: unknown, otenv: unknown, osf: unknown, ctxinfo: unknown): unknown {
  if (al_equal(al_str(hd), "let*")) {
    return xaO2SimplifyLetstarLoop(rbnds, renvs, body, null, mset, globs, ctxinfo);
  } else {
    const bshad = xaSymSetAddList(xaO2LetBndNames(bnds, null), shad);
    return xaO2SimplifyLetLoop(bnds, bnds, 0n, body, mset, globs, shad, bshad, otenv, osf, ctxinfo, null);
  }
}

/** Explicit-stack list driver for `-O2` bottom-up AST simplification and constructor expansion. */
export function xaO2RwList(xs: unknown, shad: unknown, tenv: unknown, sfenv: unknown, cvenv: unknown, kstk: unknown, mset: unknown, globs: unknown, ctxinfo: unknown): unknown {
  if ((xs === null)) {
    return xaO2RwCont(null, kstk, mset, globs, ctxinfo);
  } else {
    return xaO2RwEval(head(xs), shad, tenv, sfenv, cvenv, cons([0n, null, tail(xs), shad, tenv, sfenv, cvenv], kstk), mset, globs, ctxinfo);
  }
}

/** Explicit-stack rewriter simplifying `case` clause bodies while preserving key datums. */
export function xaO2RwClauses(cls: unknown, shad: unknown, tenv: unknown, sfenv: unknown, cvenv: unknown, kstk: unknown, mset: unknown, globs: unknown, ctxinfo: unknown): unknown {
  if ((cls === null)) {
    return xaO2RwCont(null, kstk, mset, globs, ctxinfo);
  } else {
    const cl0 = head(cls);
    return xaO2RwList(tail(cl0), shad, tenv, sfenv, cvenv, cons([4n, null, tail(cls), head(cl0), shad, tenv, sfenv, cvenv], kstk), mset, globs, ctxinfo);
  }
}

/** Explicit-stack `-O2` rewriter evaluating `let`/`let*` RHSs and threading updated `shad`, `tenv`, `sfenv`, and `cvenv`. */
export function xaO2RwLet(hd: unknown, args: unknown, shad: unknown, tenv: unknown, sfenv: unknown, cvenv: unknown, kstk: unknown, mset: unknown, globs: unknown, ctxinfo: unknown): unknown {
  const bnds = head(args);
  const body = tail(args);
  if ((bnds === null)) {
    return xaO2RwList(body, shad, tenv, sfenv, cvenv, cons([9n, hd, null, shad, tenv, sfenv, null, null], kstk), mset, globs, ctxinfo);
  } else {
    const b0 = head(bnds);
    const isstar = al_eq(hd, sym("let*"));
    return xaO2RwEval(nth(1n, b0), shad, tenv, sfenv, cvenv, cons(
      [
        2n,
        hd,
        null,
        tail(bnds),
        body,
        head(b0),
        shad,
        isstar,
        shad,
        tenv,
        tenv,
        sfenv,
        sfenv,
        cvenv,
        cvenv,
        null
      ],
      kstk
    ), mset, globs, ctxinfo);
  }
}

/** Explicit-stack `-O2` rewriter simplifying every test and body expression of a `cond` form. */
export function xaO2RwCond(hd: unknown, args: unknown, shad: unknown, tenv: unknown, sfenv: unknown, cvenv: unknown, kstk: unknown, mset: unknown, globs: unknown, ctxinfo: unknown): unknown {
  if ((args === null)) {
    return xaO2RwCont([hd], kstk, mset, globs, ctxinfo);
  } else {
    return xaO2RwList(head(args), shad, tenv, sfenv, cvenv, cons([3n, null, tail(args), shad, tenv, sfenv, cvenv], kstk), mset, globs, ctxinfo);
  }
}

/** Core explicit-stack `-O2` bottom-up AST rewriter dispatching special forms, shadowing, and simplification. */
export function xaO2RwEval(expr: unknown, shad: unknown, tenv: unknown, sfenv: unknown, cvenv: unknown, kstk: unknown, mset: unknown, globs: unknown, ctxinfo: unknown): unknown {
  if ((pairp(expr) === null)) {
    return xaO2RwCont(expr, kstk, mset, globs, ctxinfo);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((symbolp(hd) === null)) {
      return xaO2RwList(expr, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo);
    } else {
      switch (hd) {
        case sym("quote"):
        {
          return xaO2RwCont(expr, kstk, mset, globs, ctxinfo);
        }
        case sym("let"):
        case sym("let*"):
        {
          return xaO2RwLet(hd, args, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo);
        }
        case sym("cond"):
        {
          return xaO2RwCond(hd, args, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo);
        }
        case sym("mv-let"):
        {
          return xaO2RwEval(nth(1n, args), shad, tenv, sfenv, cvenv, cons(
            [
              6n,
              head(args),
              tail(tail(args)),
              xaSymSetAddList(head(args), shad),
              xaTypEnvShadow(head(args), tenv),
              xaO2SfenvShadow(head(args), sfenv),
              xaO2SfenvShadow(head(args), cvenv)
            ],
            kstk
          ), mset, globs, ctxinfo);
        }
        case sym("lambda"):
        {
          const nshad = xaSymSetAddList(head(args), shad);
          const ntenv = xaTypEnvShadow(head(args), tenv);
          const nsf = xaO2SfenvShadow(head(args), sfenv);
          const ncv = xaO2SfenvShadow(head(args), cvenv);
          return xaO2RwList(tail(args), nshad, ntenv, nsf, ncv, cons([1n, [hd, head(args)]], kstk), mset, globs, ctxinfo);
        }
        case sym("case"):
        {
          return xaO2RwEval(head(args), shad, tenv, sfenv, cvenv, cons([5n, hd, tail(args), shad, tenv, sfenv, cvenv], kstk), mset, globs, ctxinfo);
        }
        default:
        {
          const hn = al_str(hd);
          if (((al_len(hn) > 0n) && (al_at(hn, 0n) === 95n))) {
            if (al_equal(hn, "__xa_vec_lit")) {
              return xaO2RwCont(expr, kstk, mset, globs, ctxinfo);
            } else if (al_equal(hn, "__xa_setq")) {
              return xaO2RwList(tail(args), shad, tenv, sfenv, cvenv, cons([1n, [hd, head(args)]], kstk), mset, globs, ctxinfo);
            } else {
              if (((args === null) ||
                ((pairp(head(args)) === null) &&
                  ((tail(args) === null) || ((pairp(nth(1n, args)) === null) && (tail(tail(args)) === null)))))) {
                const c1 = xaO2SimplifyCall(hd, args, shad);
                const exp = (
                  (pairp(c1) && al_eq(head(c1), hd))
                    ? xaO2TryExpandCtorCall(hn, args, shad, ctxinfo, tenv, cvenv, mset)
                    : null
                );
                return xaO2RwCont(((exp === null) ? c1 : tail(exp)), kstk, mset, globs, ctxinfo);
              } else {
                return xaO2RwList(args, shad, tenv, sfenv, cvenv, cons([8n, hd, shad, tenv, cvenv], kstk), mset, globs, ctxinfo);
              }
            }
          } else if (((args === null) ||
            ((pairp(head(args)) === null) &&
              ((tail(args) === null) || ((pairp(nth(1n, args)) === null) && (tail(tail(args)) === null)))))) {
            const c1 = xaO2SimplifyCall(hd, args, shad);
            const exp = (
              (pairp(c1) && al_eq(head(c1), hd))
                ? xaO2TryExpandCtorCall(hn, args, shad, ctxinfo, tenv, cvenv, mset)
                : null
            );
            return xaO2RwCont(((exp === null) ? c1 : tail(exp)), kstk, mset, globs, ctxinfo);
          } else {
            return xaO2RwList(args, shad, tenv, sfenv, cvenv, cons([8n, hd, shad, tenv, cvenv], kstk), mset, globs, ctxinfo);
          }
        }
      }
    }
  }
}

/** Continuation handler for `xa-o2-rw-eval` applying call simplification, ctor expansion, `let`/`mv-let`/`case` folding. */
export function xaO2RwCont(val: unknown, kstk: unknown, mset: unknown, globs: unknown, ctxinfo: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = al_vec_ref(fr, 0n);
    switch (kind) {
      case 0n:
      {
        const ndone = cons(val, al_vec_ref(fr, 1n));
        const todo = al_vec_ref(fr, 2n);
        if ((todo === null)) {
          return xaO2RwCont(reverse(ndone), rem, mset, globs, ctxinfo);
        } else {
          return xaO2RwEval(head(todo), al_vec_ref(fr, 3n), al_vec_ref(fr, 4n), al_vec_ref(fr, 5n), al_vec_ref(fr, 6n), cons(
            [
              0n,
              ndone,
              tail(todo),
              al_vec_ref(fr, 3n),
              al_vec_ref(fr, 4n),
              al_vec_ref(fr, 5n),
              al_vec_ref(fr, 6n)
            ],
            rem
          ), mset, globs, ctxinfo);
        }
      }
      case 1n:
      {
        return xaO2RwCont(xaAppendFast(al_vec_ref(fr, 1n), val), rem, mset, globs, ctxinfo);
      }
      case 2n:
      {
        const hd = al_vec_ref(fr, 1n);
        const vsym = al_vec_ref(fr, 5n);
        const ndone = cons([vsym, val], al_vec_ref(fr, 2n));
        const btodo = al_vec_ref(fr, 3n);
        const body = al_vec_ref(fr, 4n);
        const cshad = al_vec_ref(fr, 6n);
        const isstar = al_vec_ref(fr, 7n);
        const oshad = al_vec_ref(fr, 8n);
        const ctenv = al_vec_ref(fr, 9n);
        const otenv = al_vec_ref(fr, 10n);
        const csf = al_vec_ref(fr, 11n);
        const osf = al_vec_ref(fr, 12n);
        const ccv = al_vec_ref(fr, 13n);
        const ocv = al_vec_ref(fr, 14n);
        const renvs = al_vec_ref(fr, 15n);
        const nrenvs = (al_truthy(isstar) ? cons([cshad, ctenv, csf], renvs) : renvs);
        const bnm = (al_truthy(isstar) ? al_str(xaMacBndVar([vsym, null])) : null);
        const inm = (al_truthy(isstar) ? al_bool((!(xaSbHasP(bnm, mset) === null))) : null);
        const nshad = (al_truthy(isstar) ? xaAvlPut(bnm, true, cshad) : cshad);
        const ntenv = (
          al_truthy(isstar)
            ? xaAvlPut(bnm, (al_truthy(inm) ? 0n : xaO2RwInferTyp(val, ctenv, mset, ctxinfo)), ctenv)
            : ctenv
        );
        const nsf = (
          al_truthy(isstar)
            ? xaAvlPut(
              bnm,
              (
                ((inm === null) && al_truthy(xaO2RwStrictFixnumP(val, csf, cshad, ctenv, mset, ctxinfo)))
                  ? true
                  : null
              ),
              csf
            )
            : csf
        );
        const ncv = (
          al_truthy(isstar)
            ? xaAvlPut(bnm, (al_truthy(inm) ? null : xaO2RwVecElemTypes(val, cshad, ctenv, mset, ctxinfo)), ccv)
            : ccv
        );
        if ((btodo === null)) {
          const rbnds = (al_truthy(isstar) ? null : reverse(ndone));
          const fshad = (al_truthy(isstar) ? nshad : xaSymSetAddList(xaO2LetBndNames(rbnds, null), cshad));
          const ftenv = (al_truthy(isstar) ? ntenv : xaO2RwBindLetTenv(rbnds, otenv, mset, ctxinfo, otenv));
          const fsf = (
            al_truthy(isstar)
              ? nsf
              : xaO2RwBindLetSfenv(rbnds, rbnds, oshad, otenv, osf, mset, ctxinfo, osf)
          );
          const fcv = (
            al_truthy(isstar)
              ? ncv
              : xaO2RwBindLetCvenv(rbnds, rbnds, oshad, otenv, ocv, mset, ctxinfo, ocv)
          );
          return xaO2RwList(body, fshad, ftenv, fsf, fcv, cons([9n, hd, rbnds, oshad, otenv, osf, ndone, nrenvs], rem), mset, globs, ctxinfo);
        } else {
          const bn = head(btodo);
          return xaO2RwEval(nth(1n, bn), nshad, ntenv, nsf, ncv, cons(
            [
              2n,
              hd,
              ndone,
              tail(btodo),
              body,
              head(bn),
              nshad,
              isstar,
              oshad,
              ntenv,
              otenv,
              nsf,
              osf,
              ncv,
              ocv,
              nrenvs
            ],
            rem
          ), mset, globs, ctxinfo);
        }
      }
      case 3n:
      {
        const ndone = cons(val, al_vec_ref(fr, 1n));
        const todo = al_vec_ref(fr, 2n);
        if ((todo === null)) {
          return xaO2RwCont(cons(sym("cond"), reverse(ndone)), rem, mset, globs, ctxinfo);
        } else {
          return xaO2RwList(head(todo), al_vec_ref(fr, 3n), al_vec_ref(fr, 4n), al_vec_ref(fr, 5n), al_vec_ref(fr, 6n), cons(
            [
              3n,
              ndone,
              tail(todo),
              al_vec_ref(fr, 3n),
              al_vec_ref(fr, 4n),
              al_vec_ref(fr, 5n),
              al_vec_ref(fr, 6n)
            ],
            rem
          ), mset, globs, ctxinfo);
        }
      }
      case 4n:
      {
        const ncl = cons(al_vec_ref(fr, 3n), val);
        const ndone = cons(ncl, al_vec_ref(fr, 1n));
        const todo = al_vec_ref(fr, 2n);
        if ((todo === null)) {
          return xaO2RwCont(reverse(ndone), rem, mset, globs, ctxinfo);
        } else {
          const nxt = head(todo);
          return xaO2RwList(tail(nxt), al_vec_ref(fr, 4n), al_vec_ref(fr, 5n), al_vec_ref(fr, 6n), al_vec_ref(fr, 7n), cons(
            [
              4n,
              ndone,
              tail(todo),
              head(nxt),
              al_vec_ref(fr, 4n),
              al_vec_ref(fr, 5n),
              al_vec_ref(fr, 6n),
              al_vec_ref(fr, 7n)
            ],
            rem
          ), mset, globs, ctxinfo);
        }
      }
      case 5n:
      {
        return xaO2RwClauses(al_vec_ref(fr, 2n), al_vec_ref(fr, 3n), al_vec_ref(fr, 4n), al_vec_ref(fr, 5n), al_vec_ref(fr, 6n), cons([10n, al_vec_ref(fr, 1n), val, al_vec_ref(fr, 3n)], rem), mset, globs, ctxinfo);
      }
      case 6n:
      {
        return xaO2RwList(al_vec_ref(fr, 2n), al_vec_ref(fr, 3n), al_vec_ref(fr, 4n), al_vec_ref(fr, 5n), al_vec_ref(fr, 6n), cons([7n, al_vec_ref(fr, 1n), val], rem), mset, globs, ctxinfo);
      }
      case 7n:
      {
        return xaO2RwCont(xaO2SimplifyMvlet(al_vec_ref(fr, 1n), al_vec_ref(fr, 2n), val), rem, mset, globs, ctxinfo);
      }
      case 8n:
      {
        const hd = al_vec_ref(fr, 1n);
        const shad = al_vec_ref(fr, 2n);
        const c1 = xaO2SimplifyCall(hd, val, shad);
        const exp = (
          (pairp(c1) && al_eq(head(c1), hd))
            ? xaO2TryExpandCtorCall(al_str(hd), val, shad, ctxinfo, al_vec_ref(fr, 3n), al_vec_ref(fr, 4n), mset)
            : null
        );
        return xaO2RwCont(((exp === null) ? c1 : tail(exp)), rem, mset, globs, ctxinfo);
      }
      case 9n:
      {
        return xaO2RwCont(xaO2SimplifyLetWith(al_vec_ref(fr, 1n), al_vec_ref(fr, 2n), al_vec_ref(fr, 6n), al_vec_ref(fr, 7n), val, mset, globs, al_vec_ref(fr, 3n), al_vec_ref(fr, 4n), al_vec_ref(fr, 5n), ctxinfo), rem, mset, globs, ctxinfo);
      }
      default:
      {
        return xaO2RwCont(xaO2SimplifyCase(al_vec_ref(fr, 1n), al_vec_ref(fr, 2n), val, al_vec_ref(fr, 3n)), rem, mset, globs, ctxinfo);
      }
    }
  }
}

/** Looks up a symbol's 0-based positional index in a constructor/accessor parameter list. */
export function xaO2CtorParamIdx(s: unknown, params: unknown, idx: unknown): unknown {
  if ((params === null)) {
    return null;
  } else if (al_equal(al_str(s), al_str(head(params)))) {
    return idx;
  } else {
    return xaO2CtorParamIdx(s, tail(params), (idx + 1n));
  }
}

/**
 * Explicit-stack parameter-to-argument substitution used when inlining generated struct/ADT constructors
 * and predicates.
 */
export function xaO2CtorSubstEval(expr: unknown, params: unknown, args: unknown, kstk: unknown): unknown {
  if (symbolp(expr)) {
    const pi = xaO2CtorParamIdx(expr, params, 0n);
    return xaO2CtorSubstCont(((pi === null) ? expr : nth(pi, args)), kstk, params, args);
  } else if ((pairp(expr) === null)) {
    return xaO2CtorSubstCont(expr, kstk, params, args);
  } else {
    const hd = head(expr);
    if ((symbolp(hd) && (al_equal(al_str(hd), "quote") || al_equal(al_str(hd), "__xa_vec_lit")))) {
      return xaO2CtorSubstCont(expr, kstk, params, args);
    } else {
      return xaO2CtorSubstList(expr, kstk, params, args);
    }
  }
}

/** Explicit-stack list helper substituting constructor parameters across subexpressions. */
export function xaO2CtorSubstList(xs: unknown, kstk: unknown, params: unknown, args: unknown): unknown {
  if ((xs === null)) {
    return xaO2CtorSubstCont(null, kstk, params, args);
  } else {
    return xaO2CtorSubstEval(head(xs), params, args, cons([null, tail(xs)], kstk));
  }
}

/** Continuation step of `xa-o2-ctor-subst-eval` rebuilding substituted lists. */
export function xaO2CtorSubstCont(val: unknown, kstk: unknown, params: unknown, args: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const ndone = cons(val, head(fr));
    const todo = nth(1n, fr);
    if ((todo === null)) {
      return xaO2CtorSubstCont(reverse(ndone), rem, params, args);
    } else {
      return xaO2CtorSubstEval(head(todo), params, args, cons([ndone, tail(todo)], rem));
    }
  }
}

/** Recognizes a 1-arg `(quote sym)` expression (struct tag marker). */
export function xaO2QuotedSymP(e: unknown): unknown {
  return (
    pairp(e) &&
    (
      symbolp(head(e)) &&
      (
        al_equal(al_str(head(e)), "quote") &&
        (pairp(tail(e)) && (al_bool((tail(tail(e)) === null)) && symbolp(nth(1n, e))))
      )
    )
  );
}

/** Recognizes a unary call `(fnm pname)` inside generated struct/ADT predicate and accessor bodies. */
export function xaO2VarCall1P(e: unknown, fnm: unknown, pname: unknown): unknown {
  return (
    pairp(e)
      ? (
        symbolp(head(e))
          ? (
            al_equal(al_str(head(e)), fnm)
              ? (pairp(tail(e)) ? ((tail(tail(e)) === null) ? xaO2IsVarP(nth(1n, e), pname) : null) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Recognizes `(vec-ref pname 0)` reading the discriminant tag slot inside generated predicate/accessor bodies. */
export function xaO2VecRef0P(e: unknown, pname: unknown): unknown {
  return (
    pairp(e)
      ? (
        symbolp(head(e))
          ? (
            al_equal(al_str(head(e)), "vec-ref")
              ? (
                al_equal(xaListLen(tail(e)), 2n)
                  ? (al_truthy(xaO2IsVarP(nth(1n, e), pname)) ? al_equal(nth(2n, e), 0n) : null)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Verifies a struct/ADT constructor body passes tag slot 0 followed by formal parameters in exact order. */
export function xaO2CtorDirectElemsP(xs: unknown, params: unknown, idx: unknown): unknown {
  if ((xs === null)) {
    return al_bool((params === null));
  } else {
    const x = head(xs);
    if ((al_equal(idx, 0n) && (numberp(x) || al_truthy(xaO2QuotedSymP(x))))) {
      return xaO2CtorDirectElemsP(tail(xs), params, (idx + 1n));
    } else if ((pairp(params) && symbolp(x) && al_equal(al_str(x), al_str(head(params))))) {
      return xaO2CtorDirectElemsP(tail(xs), tail(params), (idx + 1n));
    } else {
      return null;
    }
  }
}

/**
 * Verifies a call-site argument statically matches a constructor/accessor parameter's exact gradual type
 * before inlining.
 */
export function xaO2CtorArgMatchP(arg: unknown, pt: unknown, tenv: unknown, mset: unknown, curfn: unknown, ftypes: unknown, stypes: unknown, funs: unknown): unknown {
  if (((pt === null) || al_equal(pt, 0n) || al_equal(pt, "bool"))) {
    return true;
  } else {
    const atyp = xaTypEval(arg, tenv, null, [curfn, ftypes, stypes, mset, sym("sound"), funs]);
    return al_equal(atyp, pt);
  }
}

/** Verifies every call argument satisfies `xa-o2-ctor-arg-match-p` so inlining skips no required parameter type check. */
export function xaO2CtorArgsOkP(args: unknown, ptypes: unknown, tenv: unknown, mset: unknown, curfn: unknown, ftypes: unknown, stypes: unknown, funs: unknown): unknown {
  if ((args === null)) {
    return true;
  } else {
    const pt = ((ptypes === null) ? 0n : head(ptypes));
    const rpt = ((ptypes === null) ? null : tail(ptypes));
    if (al_truthy(xaO2CtorArgMatchP(head(args), pt, tenv, mset, curfn, ftypes, stypes, funs))) {
      return xaO2CtorArgsOkP(tail(args), rpt, tenv, mset, curfn, ftypes, stypes, funs);
    } else {
      return null;
    }
  }
}

/** Checks that every builtin/special name required by an inlined body is unshadowed at the call site. */
export function xaO2CtorAllSymsUnshadP(names: unknown, shad: unknown): unknown {
  if ((names === null)) {
    return true;
  } else if (al_truthy(xaO2ShadowedP(head(names), shad))) {
    return null;
  } else {
    return xaO2CtorAllSymsUnshadP(tail(names), shad);
  }
}

/** Checks that names are unshadowed in both `shad` and `tenv` before hygiene-sensitive constructor/predicate expansion. */
export function xaO2CtorSymsUnshadTenvP(names: unknown, shad: unknown, tenv: unknown): unknown {
  if ((names === null)) {
    return true;
  } else if ((al_truthy(xaO2ShadowedP(head(names), shad)) || (!(xaSbHasP(head(names), tenv) === null)))) {
    return null;
  } else {
    return xaO2CtorSymsUnshadTenvP(tail(names), shad, tenv);
  }
}

/** Ensures none of the callee's own parameter names shadow the primitive ops used in its body. */
export function xaO2CtorNoParamCollideP(names: unknown, params: unknown): unknown {
  if ((names === null)) {
    return true;
  } else if ((!(xaO2CtorParamIdx(stringToSymbol(head(names)), params, 0n) === null))) {
    return null;
  } else {
    return xaO2CtorNoParamCollideP(tail(names), params);
  }
}

/** Verifies all free symbols and required ops in a constructor/accessor/predicate body are unshadowed at the call site. */
export function xaO2CtorBodyHygienicP(b0: unknown, params: unknown, ops: unknown, shad: unknown, tenv: unknown): unknown {
  const bnd = xaSymSetAddList(params, null);
  const frees = tail(xaFreeVarsLoop([cons(b0, bnd)], shad, null, null));
  return (
    al_truthy(xaO2CtorNoParamCollideP(ops, params))
      ? (
        al_truthy(xaO2CtorSymsUnshadTenvP(ops, shad, tenv))
          ? xaO2CtorSymsUnshadTenvP(frees, shad, tenv)
          : null
      )
      : null
  );
}

/** Recognizes the `(and (fx= (vec-len x) k) (eq (vec-ref x 0) tag))` shape generated for struct/ADT predicates. */
export function xaO2PredTailMatchP(e: unknown, pname: unknown, numonly: unknown): unknown {
  if (((pairp(e) === null) || (symbolp(head(e)) === null) || (!(al_equal(al_str(head(e)), "and"))))) {
    return null;
  } else {
    const ea = tail(e);
    return (
      al_equal(xaListLen(ea), 2n)
        ? (() => {
          const c1 = nth(0n, ea);
          const c2 = nth(1n, ea);
          return (
            pairp(c1)
              ? (
                symbolp(head(c1))
                  ? (
                    al_equal(al_str(head(c1)), "fx=")
                      ? (
                        al_equal(xaListLen(tail(c1)), 2n)
                          ? (
                            al_truthy(xaO2VarCall1P(nth(1n, c1), "vec-len", pname))
                              ? (
                                numberp(nth(2n, c1))
                                  ? (
                                    (nth(2n, c1) >= 1n)
                                      ? (
                                        pairp(c2)
                                          ? (
                                            symbolp(head(c2))
                                              ? (
                                                al_equal(al_str(head(c2)), "eq")
                                                  ? (
                                                    al_equal(xaListLen(tail(c2)), 2n)
                                                      ? (
                                                        al_truthy(xaO2VecRef0P(nth(1n, c2), pname))
                                                          ? (al_truthy(numonly) ? numberp(nth(2n, c2)) : xaO2QuotedSymP(nth(2n, c2)))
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
        })()
        : null
    );
  }
}

/** Recognizes the tag-and-length-checked `if` shape generated for ADT variant field accessors. */
export function xaO2AdtAccBodyP(b0: unknown, pname: unknown, shad: unknown): unknown {
  if (((pairp(b0) === null) || (symbolp(head(b0)) === null) || (!(al_equal(al_str(head(b0)), "if"))))) {
    return null;
  } else {
    const args = tail(b0);
    if (((!(al_equal(xaListLen(args), 3n))) ||
      (xaO2CtorAllSymsUnshadP(["if", "and", "vecp", "fx=", "vec-len", "eq", "vec-ref"], shad) === null))) {
      return null;
    } else {
      const tst = nth(0n, args);
      const thn = nth(1n, args);
      const els = nth(2n, args);
      const eh = ((pairp(els) && symbolp(head(els))) ? al_str(head(els)) : "");
      return (
        pairp(tst)
          ? (
            symbolp(head(tst))
              ? (
                al_equal(al_str(head(tst)), "and")
                  ? (
                    al_equal(xaListLen(tail(tst)), 2n)
                      ? (
                        al_truthy(xaO2VarCall1P(nth(1n, tst), "vecp", pname))
                          ? (
                            al_truthy(xaO2PredTailMatchP(nth(2n, tst), pname, true))
                              ? (
                                pairp(thn)
                                  ? (
                                    symbolp(head(thn))
                                      ? (
                                        al_equal(al_str(head(thn)), "vec-ref")
                                          ? (
                                            al_equal(xaListLen(tail(thn)), 2n)
                                              ? (
                                                al_truthy(xaO2IsVarP(nth(1n, thn), pname))
                                                  ? (
                                                    numberp(nth(2n, thn)) &&
                                                    (
                                                      al_bool((nth(2n, thn) >= 1n)) &&
                                                      (
                                                        (
                                                          al_equal(eh, "__xa_b_error") ||
                                                          (al_equal(eh, "error") && al_bool((xaO2ShadowedP("error", shad) === null)))
                                                        ) &&
                                                        (
                                                          al_equal(xaListLen(tail(els)), 1n) &&
                                                          (
                                                            stringp(nth(1n, els)) &&
                                                            (
                                                              al_bool((al_len(nth(1n, els)) >= 27n)) &&
                                                              al_equal(al_sub((nth(1n, els)), 0n, 27n), "ADT accessor tag mismatch: ")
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
  }
}

/** Recognizes generated struct (`__xa_raw_*_struct_p` or `and`) and ADT variant (`if`) predicate bodies eligible for AST-level inlining. */
export function xaO2PredBodyP(b0: unknown, pname: unknown, shad: unknown): unknown {
  if (((pairp(b0) === null) || (symbolp(head(b0)) === null))) {
    return null;
  } else {
    const hn = al_str(head(b0));
    if ((al_equal(hn, "__xa_raw_f64_struct_p") || al_equal(hn, "__xa_raw_i64_struct_p"))) {
      return (
        al_equal(xaListLen(tail(b0)), 3n)
          ? (
            al_truthy(xaO2IsVarP(nth(1n, b0), pname))
              ? (numberp(nth(2n, b0)) ? ((nth(2n, b0) >= 1n) ? xaO2QuotedSymP(nth(3n, b0)) : null) : null)
              : null
          )
          : null
      );
    } else if ((xaO2CtorAllSymsUnshadP(["and", "if", "vecp", "fx=", "vec-len", "eq", "vec-ref"], shad) === null)) {
      return null;
    } else if (al_equal(hn, "and")) {
      return (
        al_equal(xaListLen(tail(b0)), 2n)
          ? (
            al_truthy(al_or(
              xaO2VarCall1P(nth(1n, b0), "__xa_plain_vec_p", pname),
              () => xaO2VarCall1P(nth(1n, b0), "vecp", pname)
            ))
              ? xaO2PredTailMatchP(nth(2n, b0), pname, null)
              : null
          )
          : null
      );
    } else if (al_equal(hn, "if")) {
      return (
        al_equal(xaListLen(tail(b0)), 3n)
          ? (
            al_truthy(xaO2VarCall1P(nth(1n, b0), "vecp", pname))
              ? (
                (nth(3n, b0) === null)
                  ? (() => {
                    const sub = nth(2n, b0);
                    return (
                      pairp(sub)
                        ? (
                          symbolp(head(sub))
                            ? (
                              al_equal(al_str(head(sub)), "if")
                                ? (
                                  al_equal(xaListLen(tail(sub)), 3n)
                                    ? (
                                      (nth(3n, sub) === null)
                                        ? (() => {
                                          const c1 = nth(1n, sub);
                                          const c2 = nth(2n, sub);
                                          return (
                                            pairp(c1)
                                              ? (
                                                symbolp(head(c1))
                                                  ? (
                                                    al_equal(al_str(head(c1)), "fx=")
                                                      ? (
                                                        al_equal(xaListLen(tail(c1)), 2n)
                                                          ? (
                                                            al_truthy(xaO2VarCall1P(nth(1n, c1), "vec-len", pname))
                                                              ? (
                                                                numberp(nth(2n, c1))
                                                                  ? (
                                                                    (nth(2n, c1) >= 1n)
                                                                      ? (
                                                                        pairp(c2)
                                                                          ? (
                                                                            symbolp(head(c2))
                                                                              ? (
                                                                                al_equal(al_str(head(c2)), "eq")
                                                                                  ? (
                                                                                    al_equal(xaListLen(tail(c2)), 2n)
                                                                                      ? (al_truthy(xaO2VecRef0P(nth(1n, c2), pname)) ? numberp(nth(2n, c2)) : null)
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
                  })()
                  : null
              )
              : null
          )
          : null
      );
    } else {
      return null;
    }
  }
}

/**
 * Checks that an argument is an unmutated local variable so expanding a predicate/accessor evaluates it
 * without side effects.
 */
export function xaO2CtorLocalImmutSymP(a: unknown, tenv: unknown, mset: unknown): unknown {
  return (
    symbolp(a) &&
    (
      al_bool((!(xaSbHasP(al_str(a), tenv) === null))) &&
      al_bool((xaSbHasP(al_str(a), mset) === null))
    )
  );
}

/**
 * Confirms an expanded constructor/accessor expression statically preserves its declared return type
 * under sound type evaluation (never trusting unchecked boxed-struct fields).
 */
export function xaO2CtorRetOkP(hn: unknown, bh: unknown, b0: unknown, params: unknown, ptypes: unknown, rtype: unknown, ftypes: unknown, stypes: unknown, funs: unknown): unknown {
  if (((rtype === null) || al_equal(rtype, 0n) || al_equal(rtype, "bool"))) {
    return true;
  } else if (al_equal(bh, "vec-ref")) {
    return null;
  } else if ((al_equal(bh, "__xa_raw_i64_ref") && al_equal(rtype, 1n))) {
    return xaTypStypesHasRi64RefP(hn, [b0], stypes);
  } else {
    const cenv = xaTypEnvBindParams(params, ptypes, null);
    return al_equal(xaTypEval(b0, cenv, null, [hn, ftypes, stypes, null, sym("sound"), funs]), rtype);
  }
}

/**
 * Checks whether an accessor's field at `idx` is statically proven to satisfy its declared return type
 * `rtype`, via a trivial return type, an unmutated local constructed via `(vec ...)`, or a direct `(vec ...)`.
 */
export function xaO2CtorFieldProvenP(arg: unknown, idx: unknown, rtype: unknown, shad: unknown, tenv: unknown, cvenv: unknown, mset: unknown, curfn: unknown, ftypes: unknown, stypes: unknown, funs: unknown): unknown {
  if (((rtype === null) || al_equal(rtype, 0n) || al_equal(rtype, "bool"))) {
    return true;
  } else if (symbolp(arg)) {
    if ((!(xaSbHasP(al_str(arg), mset) === null))) {
      return null;
    } else {
      const ets = xaSbGetVal(al_str(arg), cvenv);
      return (
        al_bool((!(ets === null))) &&
        (al_bool((idx >= 0n)) && (al_bool((idx < xaListLen(ets))) && al_equal(nth(idx, ets), rtype)))
      );
    }
  } else if ((pairp(arg) &&
    symbolp(head(arg)) &&
    al_equal(al_str(head(arg)), "vec") &&
    (xaO2ShadowedP("vec", shad) === null))) {
    const elems = tail(arg);
    return (
      al_bool((idx >= 0n)) &&
      (
        al_bool((idx < xaListLen(elems))) &&
        al_equal(xaTypEval(nth(idx, elems), tenv, null, [curfn, ftypes, stypes, mset, sym("sound"), funs]), rtype)
      )
    );
  } else {
    return null;
  }
}

/**
 * Hygienically expands direct calls to generated struct/ADT constructors, accessors, and predicates so
 * `-O2` SRA/CSE can optimize them without dropping required field return guards on forged boxed structs/ADTs.
 */
export function xaO2TryExpandCtorCall(hn: unknown, args: unknown, shad: unknown, ctxinfo: unknown, tenv: unknown, cvenv: unknown, mset: unknown): unknown {
  const curfn = nth(0n, ctxinfo);
  const funs = nth(1n, ctxinfo);
  const tfn = nth(2n, ctxinfo);
  const typtbl = nth(3n, ctxinfo);
  if (((typtbl === null) ||
    al_equal(hn, curfn) ||
    (!(xaO2ShadowedP(hn, shad) === null)) ||
    (!(xaBuiltinInfo(hn) === null)) ||
    al_truthy(xaTraceMatchesP(tfn, hn)))) {
    return null;
  } else {
    const frec = xaSbGetVal(hn, funs);
    if ((frec === null)) {
      return null;
    } else {
      const arity = nth(1n, frec);
      const params = nth(2n, frec);
      const body = nth(3n, frec);
      if (((body === null) || (!(tail(body) === null)) || (!(al_equal(xaListLen(args), arity))))) {
        return null;
      } else {
        const b0 = head(body);
        if (((pairp(b0) === null) || (symbolp(head(b0)) === null))) {
          return null;
        } else {
          const bh = al_str(head(b0));
          const ftypes = head(typtbl);
          const stypes = head(tail(typtbl));
          const fthit = xaSbGetVal(hn, ftypes);
          const ptypes = ((fthit === null) ? null : head(fthit));
          const rtype = ((fthit === null) ? 0n : tail(fthit));
          if (((al_equal(bh, "vec") ||
              al_equal(bh, "__xa_raw_f64_struct") ||
              (al_equal(bh, "__xa_raw_i64_struct") && al_truthy(xaTypStypesHasRi64CtorP(hn, body, stypes)))) &&
            (!(fthit === null)) &&
            al_equal(xaListLen(ptypes), arity) &&
            al_truthy(xaO2CtorDirectElemsP(tail(b0), params, 0n)) &&
            al_truthy(xaO2CtorBodyHygienicP(b0, params, [bh], shad, tenv)) &&
            al_truthy(xaO2CtorArgsOkP(args, ptypes, tenv, mset, curfn, ftypes, stypes, funs)) &&
            al_truthy(xaO2CtorRetOkP(hn, bh, b0, params, ptypes, rtype, ftypes, stypes, funs)))) {
            return cons(sym("expanded"), xaO2CtorSubstEval(b0, params, args, null));
          } else if ((al_equal(arity, 1n) &&
            (!(fthit === null)) &&
            al_equal(xaListLen(ptypes), 1n) &&
            al_truthy(xaO2CtorLocalImmutSymP(head(args), tenv, mset)) &&
            al_truthy(xaO2AdtAccBodyP(b0, al_str(head(params)), shad)) &&
            al_truthy(xaO2CtorBodyHygienicP(b0, params, (
              al_equal(al_str(head(nth(3n, b0))), "__xa_b_error")
                ? ["if", "and", "vecp", "fx=", "vec-len", "eq", "vec-ref"]
                : ["if", "and", "vecp", "fx=", "vec-len", "eq", "vec-ref", "error"]
            ), shad, tenv)) &&
            al_truthy(xaO2CtorArgMatchP(head(args), head(ptypes), tenv, mset, curfn, ftypes, stypes, funs)) &&
            al_truthy(xaO2CtorFieldProvenP(head(args), nth(2n, nth(2n, b0)), rtype, shad, tenv, cvenv, mset, curfn, ftypes, stypes, funs)))) {
            return cons(sym("expanded"), xaO2CtorSubstEval(b0, params, args, null));
          } else if ((al_equal(arity, 1n) &&
            (!(fthit === null)) &&
            al_equal(xaListLen(ptypes), 1n) &&
            al_equal(xaListLen(tail(b0)), 2n) &&
            (al_equal(bh, "vec-ref") ||
              al_equal(bh, "__xa_raw_f64_ref") ||
              al_equal(bh, "__xa_raw_i64_ref")) &&
            al_truthy(xaO2IsVarP(nth(1n, b0), al_str(head(params)))) &&
            numberp(nth(2n, b0)) &&
            (nth(2n, b0) >= 1n) &&
            al_truthy(xaO2CtorBodyHygienicP(b0, params, [bh], shad, tenv)) &&
            al_truthy(xaO2CtorArgMatchP(head(args), head(ptypes), tenv, mset, curfn, ftypes, stypes, funs)) &&
            (al_truthy(xaO2CtorRetOkP(hn, bh, b0, params, ptypes, rtype, ftypes, stypes, funs)) ||
              (al_equal(bh, "vec-ref") &&
                al_truthy(xaO2CtorFieldProvenP(head(args), nth(2n, b0), rtype, shad, tenv, cvenv, mset, curfn, ftypes, stypes, funs)))))) {
            return cons(sym("expanded"), [head(b0), head(args), nth(2n, b0)]);
          } else if ((al_equal(arity, 1n) &&
            ((fthit === null) || al_equal(xaListLen(ptypes), 1n)) &&
            al_truthy(xaO2CtorLocalImmutSymP(head(args), tenv, mset)) &&
            al_truthy(xaO2PredBodyP(b0, al_str(head(params)), shad)) &&
            al_truthy(xaO2CtorBodyHygienicP(b0, params, [
              "and",
              "if",
              "vecp",
              "__xa_plain_vec_p",
              "__xa_raw_f64_struct_p",
              "__xa_raw_i64_struct_p",
              "fx=",
              "vec-len",
              "eq",
              "vec-ref"
            ], shad, tenv)) &&
            al_truthy(xaO2CtorArgMatchP(head(args), ((ptypes === null) ? 0n : head(ptypes)), tenv, mset, curfn, ftypes, stypes, funs)))) {
            return cons(sym("expanded"), xaO2CtorSubstEval(b0, params, args, null));
          } else {
            return null;
          }
        }
      }
    }
  }
}

/** Iterates `-O2` AST rewriting on one function body up to 5 rounds with precomputed parameter shadow set `pseed`, returning `(body . changed-p)`. */
export function xaO2RwFixptPseed(body: unknown, pseed: unknown, funs: unknown, mset: unknown, globs: unknown, ctxinfo: unknown, tenv0: unknown, sfenv0: unknown, iter: unknown, chg: unknown): unknown {
  const nshad = xaO2BshadLoop(body, pseed);
  const nbody = xaO2RwList(body, nshad, tenv0, sfenv0, null, null, mset, globs, ctxinfo);
  if (al_truthy(xaAstEqualP(nbody, body))) {
    return cons(nbody, chg);
  } else if ((iter >= 4n)) {
    return cons(nbody, true);
  } else {
    return xaO2RwFixptPseed(nbody, pseed, funs, mset, globs, ctxinfo, tenv0, sfenv0, (iter + 1n), true);
  }
}

/** Rewrites every module function under `-O2`, reusing and updating cached `mres-tbl` entries, and returns `(list updated-funs changed-p updated-mres-tbl)`. */
export function xaO2RwDefunsLoopMres(names: unknown, funs: unknown, globs: unknown, fseed: unknown, tfn: unknown, typtbl: unknown, totaltbl0: unknown, noalloc0: unknown, fncaps: unknown, hasraw: unknown, retcnts: unknown, mresTbl: unknown, chg: unknown, utbl: unknown): unknown {
  if ((names === null)) {
    return [funs, chg, mresTbl];
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    const params = nth(2n, frec);
    const body = nth(3n, frec);
    const ft0 = ((typtbl === null) ? null : head(typtbl));
    const fhit = xaSbGetVal(fn, ft0);
    const ptypes = ((fhit === null) ? null : head(fhit));
    const mhit = xaSbGetVal(fn, mresTbl);
    const mres = ((!(mhit === null)) ? mhit : xaAnalyzeFnBodyWith(params, body));
    const mset = nth(2n, mres);
    const allowbig = xaO2RawI64CtorBodyP(fn, body, typtbl);
    const tenv0 = xaTypEnvBindParams(params, ptypes, null);
    const sfenv0 = xaO2SfenvInitParams(params, ptypes, allowbig, mset, null);
    const ctxinfo = [
      fn,
      funs,
      tfn,
      typtbl,
      totaltbl0,
      noalloc0,
      fncaps,
      globs,
      hasraw,
      retcnts,
      xaO2FnUniqNames(fn, params, body, utbl)
    ];
    const pseed = xaO2BshadNames(params, xaSymSetAddList(params, fseed));
    const rw = xaO2RwFixptPseed(body, pseed, funs, mset, globs, ctxinfo, tenv0, sfenv0, 0n, null);
    const nbody = head(rw);
    const fchg = tail(rw);
    const nfuns = (al_truthy(fchg) ? xaSbPut(fn, [nth(0n, frec), nth(1n, frec), params, nbody], funs) : funs);
    const nmres = (al_truthy(fchg) ? xaSbPut(fn, xaAnalyzeFnBodyWith(params, nbody), mresTbl) : mresTbl);
    return xaO2RwDefunsLoopMres(tail(names), nfuns, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts, nmres, (al_truthy(chg) ? chg : fchg), utbl);
  }
}

/** Recognizes `(cdr vname)` when tracking FBIP linear-spine list traversal. */
export function xaO2IsCdrOfP(expr: unknown, vname: unknown): unknown {
  return (
    pairp(expr)
      ? (
        symbolp(head(expr))
          ? (
            al_equal(al_str(head(expr)), "cdr")
              ? (al_equal(xaListLen(tail(expr)), 1n) ? xaO2IsVarP(nth(1n, expr), vname) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Initializes `kenv` (`f64` vs `gpr` register class) and `tenv` from a function's formal parameters. */
export function xaO2F64abiBindParams(params: unknown, ptypes: unknown, kenv: unknown, tenv: unknown): unknown {
  if ((params === null)) {
    return cons(kenv, tenv);
  } else {
    const p = al_str(head(params));
    const pt = ((ptypes === null) ? 0n : head(ptypes));
    const rpt = ((ptypes === null) ? null : tail(ptypes));
    return xaO2F64abiBindParams(tail(params), rpt, xaAvlPut(p, (al_equal(pt, "f64") ? sym("f64") : sym("gpr")), kenv), xaAvlPut(p, pt, tenv));
  }
}

/** Returns the field count (1-6) if a concrete struct uses unboxed raw-f64 layout, else `0`. */
export function xaO2F64abiStRawF64Nf(st: unknown, stypes: unknown): unknown {
  if (al_truthy(xaTypStypesGenericP(st, stypes))) {
    return 0n;
  } else {
    const rec = xaTypStypesRec(st, stypes);
    if ((rec === null)) {
      return 0n;
    } else {
      const nf = head(rec);
      if (((nf >= 1n) && (nf <= 6n) && al_truthy(xaTypAllF64FieldsP(tail(rec))))) {
        return nf;
      } else {
        return 0n;
      }
    }
  }
}

/**
 * Recognizes 1-arg generated `__xa_raw_f64_ref` struct accessors and returns `(struct-type . field-idx)`
 * for inline `$f64` lowering.
 */
export function xaO2F64abiRawAccFnInfo(hn: unknown, funs: unknown, ftypes: unknown, stypes: unknown): unknown {
  const frec = xaSbGetVal(hn, funs);
  if ((frec === null)) {
    return null;
  } else {
    const ps = nth(2n, frec);
    const bd = nth(3n, frec);
    if ((pairp(ps) && (tail(ps) === null) && pairp(bd) && (tail(bd) === null))) {
      const b0 = head(bd);
      if ((pairp(b0) && symbolp(head(b0)) && al_equal(xaListLen(tail(b0)), 2n))) {
        const bh = al_str(head(b0));
        const ba0 = nth(1n, b0);
        const ci = nth(2n, b0);
        if ((al_equal(bh, "__xa_raw_f64_ref") &&
          symbolp(ba0) &&
          al_equal(al_str(ba0), al_str(head(ps))) &&
          numberp(ci) &&
          (ci >= 1n) &&
          (ci <= 6n))) {
          const fthit = xaSbGetVal(hn, ftypes);
          const pt = ((fthit === null) ? 0n : head(fthit));
          if ((stringp(pt) && (xaO2F64abiStRawF64Nf(pt, stypes) >= ci))) {
            return cons(pt, ci);
          } else {
            return null;
          }
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Infers an expression's gradual type during `$f64` dual-entry ABI verification. */
export function xaO2F64abiExprTyp(expr: unknown, tenv: unknown, ftypes: unknown, stypes: unknown, funs: unknown, fn: unknown): unknown {
  return xaTypEval(expr, tenv, null, [fn, ftypes, stypes, null, sym("sound"), funs]);
}

/** Verifies an expression evaluates to a tagged fixnum in a GPR during `$f64` ABI checking. */
export function xaO2F64abiFixexprP(expr: unknown, kenv: unknown, tenv: unknown, ftypes: unknown, stypes: unknown, funs: unknown, fn: unknown): unknown {
  if ((numberp(expr) && al_truthy(xaFixnumFits(expr)))) {
    return true;
  } else if (symbolp(expr)) {
    const nm = al_str(expr);
    return (al_equal(tail(xaAvlGet(nm, kenv)), sym("gpr")) && al_equal(tail(xaAvlGet(nm, tenv)), 1n));
  } else {
    return al_equal(xaO2F64abiExprTyp(expr, tenv, ftypes, stypes, funs, fn), 1n);
  }
}

/** Verifies a GPR argument expression matches a `$f64` callee's non-`f64` parameter type. */
export function xaO2F64abiGprArgOkP(arg: unknown, pt: unknown, kenv: unknown, tenv: unknown, ftypes: unknown, stypes: unknown, funs: unknown, fn: unknown): unknown {
  if (((pt === null) || al_equal(pt, 0n) || al_equal(pt, "bool"))) {
    return true;
  } else if (al_equal(pt, 1n)) {
    return xaO2F64abiFixexprP(arg, kenv, tenv, ftypes, stypes, funs, fn);
  } else {
    const at = xaO2F64abiExprTyp(arg, tenv, ftypes, stypes, funs, fn);
    if (al_equal(pt, "vec")) {
      return (
        al_equal(at, "vec")
          ? true
          : (al_truthy(xaTypIsStructP(at)) ? al_bool((!(xaTypStypesRec(at, stypes) === null))) : null)
      );
    } else if (al_equal(pt, "list")) {
      return (
        al_equal(at, "list") ||
        (
          al_equal(at, "pair") ||
          (
            al_bool((arg === null)) ||
            (
              pairp(arg) &&
              (
                symbolp(head(arg)) &&
                (al_equal(al_str(head(arg)), "quote") && al_bool((nth(1n, arg) === null)))
              )
            )
          )
        )
      );
    } else {
      return al_equal(at, pt);
    }
  }
}

/** Pushes a list of subexpressions onto the `$f64` ABI check worklist without native recursion. */
export function xaO2F64abiPushExprs(xs: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaO2F64abiPushExprs(tail(xs), cons(head(xs), stk));
  }
}

/** Explicit-stack verifier confirming every queued expression evaluates to an unboxed `f64` under `$f64` ABI rules. */
export function xaO2F64abiAllF64Loop(stk: unknown, kenv: unknown, tenv: unknown, ftypes: unknown, stypes: unknown, funs: unknown, fn: unknown, curset: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if (symbolp(expr)) {
      if (al_eq(tail(xaAvlGet(al_str(expr), kenv)), sym("f64"))) {
        return xaO2F64abiAllF64Loop(rem, kenv, tenv, ftypes, stypes, funs, fn, curset);
      } else {
        return null;
      }
    } else if (((pairp(expr) === null) || (symbolp(head(expr)) === null))) {
      return null;
    } else {
      const hn = al_str(head(expr));
      const args = tail(expr);
      const argc = xaListLen(args);
      if ((!(xaSbHasP(hn, kenv) === null))) {
        return null;
      } else if ((al_equal(hn, "progn") || al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "cond"))) {
        if (al_equal(xaO2F64abiExprTyp(expr, tenv, ftypes, stypes, funs, fn), "f64")) {
          return xaO2F64abiAllF64Loop(rem, kenv, tenv, ftypes, stypes, funs, fn, curset);
        } else {
          return null;
        }
      } else if ((al_equal(hn, "if") && al_equal(argc, 3n))) {
        return xaO2F64abiAllF64Loop(xaO2F64abiPushExprs(tail(args), rem), kenv, tenv, ftypes, stypes, funs, fn, curset);
      } else {
        const frec = xaSbGetVal(hn, funs);
        if ((!(frec === null))) {
          if ((al_equal(argc, nth(1n, frec)) &&
            (al_truthy(xaSbHasP(hn, curset)) ||
              (!(xaO2F64abiRawAccFnInfo(hn, funs, ftypes, stypes) === null))))) {
            return xaO2F64abiAllF64Loop(rem, kenv, tenv, ftypes, stypes, funs, fn, curset);
          } else {
            return null;
          }
        } else if (((argc >= 2n) &&
          (al_equal(hn, "+") || al_equal(hn, "-") || al_equal(hn, "*") || al_equal(hn, "/")))) {
          return xaO2F64abiAllF64Loop(xaO2F64abiPushExprs(args, rem), kenv, tenv, ftypes, stypes, funs, fn, curset);
        } else if (((al_equal(argc, 1n) &&
            (al_equal(hn, "f64") ||
              al_equal(hn, "f64sqrt") ||
              al_equal(hn, "f64-floor") ||
              al_equal(hn, "f64-ceil") ||
              al_equal(hn, "f64-trunc"))) ||
          (al_equal(argc, 2n) &&
            (al_equal(hn, "f64+") || al_equal(hn, "f64-") || al_equal(hn, "f64*") || al_equal(hn, "f64/"))) ||
          (al_equal(argc, 2n) &&
            al_equal(hn, "__xa_raw_f64_ref") &&
            numberp(nth(1n, args)) &&
            (nth(1n, args) >= 1n) &&
            (nth(1n, args) <= xaO2F64abiStRawF64Nf(xaO2F64abiExprTyp(head(args), tenv, ftypes, stypes, funs, fn), stypes))) ||
          (al_equal(argc, 2n) &&
            (al_equal(hn, "f64-vec-ref") || al_equal(hn, "at")) &&
            al_equal(xaO2F64abiExprTyp(head(args), tenv, ftypes, stypes, funs, fn), "f64-vec")) ||
          (al_equal(argc, 2n) &&
            al_truthy(xaWordF64loadP(hn)) &&
            al_equal(xaO2F64abiExprTyp(head(args), tenv, ftypes, stypes, funs, fn), "str")))) {
          return xaO2F64abiAllF64Loop(rem, kenv, tenv, ftypes, stypes, funs, fn, curset);
        } else {
          return null;
        }
      }
    }
  }
}

/** Verifies every expression in an argument list evaluates to an unboxed `f64` under `$f64` ABI rules. */
export function xaO2F64abiAllF64P(args: unknown, kenv: unknown, tenv: unknown, ftypes: unknown, stypes: unknown, funs: unknown, fn: unknown, curset: unknown): unknown {
  return xaO2F64abiAllF64Loop(args, kenv, tenv, ftypes, stypes, funs, fn, curset);
}

/**
 * Verifies a vector or struct type is boxed (not a raw-f64/raw-i64 struct) so `vec-ref`/`at` stays
 * allocation-free in `$f64` bodies.
 */
export function xaO2F64abiNonrawVecP(at: unknown, stypes: unknown, hasraw: unknown): unknown {
  if (al_equal(at, "vec")) {
    return al_bool((hasraw === null));
  } else if ((stringp(at) && al_truthy(xaTypIsStructP(at)))) {
    if (al_truthy(xaTypStypesGenericP(at, stypes))) {
      return true;
    } else {
      const rec = xaTypStypesRec(at, stypes);
      if ((rec === null)) {
        return null;
      } else {
        const nf = head(rec);
        if ((nf < 0n)) {
          return true;
        } else {
          return al_bool((!((nf >= 1n) &&
            (nf <= 6n) &&
            (al_truthy(xaTypAllF64FieldsP(tail(rec))) || al_truthy(xaTypAllI64FieldsP(tail(rec)))))));
        }
      }
    }
  } else {
    return null;
  }
}

/** Decides whether an expression produces an unboxed `f64` (`xmm`) value under the `$f64` ABI rules. */
export function xaO2F64abiIsF64ExprP(expr: unknown, kenv: unknown, tenv: unknown, ftypes: unknown, stypes: unknown, funs: unknown, fn: unknown, curset: unknown): unknown {
  return xaO2F64abiAllF64Loop([expr], kenv, tenv, ftypes, stypes, funs, fn, curset);
}

/** Builtins that execute strictly in GPRs without boxing or clobbering `$f64` dual-entry invariants. */
export function xaO2F64abiGprBiP(hn: unknown, args: unknown, argc: unknown, kenv: unknown, tenv: unknown, ftypes: unknown, stypes: unknown, funs: unknown, fn: unknown, hasraw: unknown): unknown {
  if (al_equal(argc, 1n)) {
    return xaStrIn(
      hn,
      "fx-",
      "not",
      "null",
      "car",
      "cdr",
      "pairp",
      "symbolp",
      "stringp",
      "numberp",
      "vecp",
      "__xa_plain_vec_p",
      "mapp",
      "slicep",
      "f64p",
      "i64-vecp",
      "f64-vecp",
      "f32-vecp",
      "i32-vecp",
      "u8-vecp",
      "string-length",
      "vec-len",
      "f64-vec-len",
      "i64-vec-len",
      "f32-vec-len",
      "i32-vec-len",
      "u8-vec-len",
      "u8-vec-sum",
      "slice-len",
      "len"
    );
  } else if (al_equal(argc, 2n)) {
    return al_or(
      xaWordPure2P(hn),
      () => al_or(
        xaStrIn(
          hn,
          "fx+",
          "fx-",
          "fx*",
          "fx/",
          "fxmod",
          "fxand",
          "fxor",
          "fxxor",
          "fxshl",
          "fxshr",
          "fx<",
          "fx>",
          "fx<=",
          "fx>=",
          "fx=",
          "eq",
          "u8-vec-ref",
          "i32-vec-ref",
          "char-code-at",
          "byte"
        ),
        () => al_or(
          (
            al_equal(hn, "vec-ref")
              ? (() => {
                const at = xaO2F64abiExprTyp(head(args), tenv, ftypes, stypes, funs, fn);
                return xaO2F64abiNonrawVecP(at, stypes, hasraw);
              })()
              : null
          ),
          () => (
            al_equal(hn, "at")
              ? (() => {
                const at = xaO2F64abiExprTyp(head(args), tenv, ftypes, stypes, funs, fn);
                return al_or(
                  xaStrIn(at, "u8-vec", "i32-vec", "str", "slice", "list", "pair"),
                  () => xaO2F64abiNonrawVecP(at, stypes, hasraw)
                );
              })()
              : null
          )
        )
      )
    );
  } else {
    return (al_equal(argc, 3n) && al_equal(hn, "u8-vec-find"));
  }
}

/** Pushes expressions with uniform demand (`f64`/`gpr`/`cond`/`stmt`) onto the `$f64` ABI body checker stack. */
export function xaO2F64abiPushAll(xs: unknown, dem: unknown, tail_2: unknown, kenv: unknown, tenv: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaO2F64abiPushAll(tail(xs), dem, tail_2, kenv, tenv, cons([head(xs), dem, tail_2, kenv, tenv], stk));
  }
}

/** Pushes a sequence onto the `$f64` ABI stack, demanding `stmt` for intermediate forms and `dem` for the final form. */
export function xaO2F64abiPushSeq(xs: unknown, dem: unknown, tail_2: unknown, kenv: unknown, tenv: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if ((tail(xs) === null)) {
    return cons([head(xs), dem, tail_2, kenv, tenv], stk);
  } else {
    return xaO2F64abiPushSeq(tail(xs), dem, tail_2, kenv, tenv, cons([head(xs), sym("stmt"), null, kenv, tenv], stk));
  }
}

/** Pushes `and`/`or` operands onto the `$f64` ABI stack with `cond` demand on prefix tests. */
export function xaO2F64abiPushAndor(xs: unknown, dem: unknown, kenv: unknown, tenv: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if ((tail(xs) === null)) {
    return cons([head(xs), dem, null, kenv, tenv], stk);
  } else {
    return xaO2F64abiPushAndor(tail(xs), dem, kenv, tenv, cons([head(xs), sym("cond"), null, kenv, tenv], stk));
  }
}

/** Validates `cond` clauses for `$f64` ABI, requiring an unconditional default clause when `dem` is `f64`. */
export function xaO2F64abiPushCond(cls: unknown, dem: unknown, tail_2: unknown, kenv: unknown, tenv: unknown, stk: unknown, hasdef: unknown): unknown {
  if ((cls === null)) {
    if ((al_eq(dem, sym("f64")) && (hasdef === null))) {
      return null;
    } else {
      return cons(true, stk);
    }
  } else {
    const cl = head(cls);
    if (((pairp(cl) === null) || (pairp(tail(cl)) === null))) {
      return null;
    } else {
      const isdef = xaCondIsDefaultP(head(cl), xaAvlGet("t", kenv));
      const s1 = xaO2F64abiPushSeq(tail(cl), dem, tail_2, kenv, tenv, stk);
      const s2 = (al_truthy(isdef) ? s1 : cons([head(cl), sym("cond"), null, kenv, tenv], s1));
      return xaO2F64abiPushCond(tail(cls), dem, tail_2, kenv, tenv, s2, (al_truthy(hasdef) ? hasdef : (al_truthy(isdef) ? al_bool((tail(cls) === null)) : null)));
    }
  }
}

/**
 * Classifies parallel `let` bindings into `f64` vs `gpr` register classes and queues their RHSs for `$f64`
 * ABI checking.
 */
export function xaO2F64abiBindLet(bnds: unknown, okv: unknown, otenv: unknown, ckv: unknown, ctenv: unknown, stk: unknown, ftypes: unknown, stypes: unknown, funs: unknown, fn: unknown, curset: unknown): unknown {
  if ((bnds === null)) {
    return [ckv, ctenv, stk];
  } else {
    const b = head(bnds);
    if (((pairp(b) === null) ||
      (symbolp(head(b)) === null) ||
      (pairp(tail(b)) === null) ||
      (!(tail(tail(b)) === null)))) {
      return null;
    } else {
      const vnm = al_str(head(b));
      if ((al_equal(vnm, "nil") || al_equal(vnm, "t"))) {
        return null;
      } else {
        const rhs = nth(1n, b);
        const isf = xaO2F64abiIsF64ExprP(rhs, okv, otenv, ftypes, stypes, funs, fn, curset);
        const rdem = (al_truthy(isf) ? sym("f64") : sym("gpr"));
        const rt = (al_truthy(isf) ? "f64" : xaO2F64abiExprTyp(rhs, otenv, ftypes, stypes, funs, fn));
        return xaO2F64abiBindLet(tail(bnds), okv, otenv, xaAvlPut(vnm, rdem, ckv), xaAvlPut(vnm, rt, ctenv), cons([rhs, rdem, null, okv, otenv], stk), ftypes, stypes, funs, fn, curset);
      }
    }
  }
}

/** Sequentially classifies `let*` bindings into `f64` vs `gpr` register classes and queues their RHSs. */
export function xaO2F64abiBindLetstar(bnds: unknown, ckv: unknown, ctenv: unknown, stk: unknown, ftypes: unknown, stypes: unknown, funs: unknown, fn: unknown, curset: unknown): unknown {
  if ((bnds === null)) {
    return [ckv, ctenv, stk];
  } else {
    const b = head(bnds);
    if (((pairp(b) === null) ||
      (symbolp(head(b)) === null) ||
      (pairp(tail(b)) === null) ||
      (!(tail(tail(b)) === null)))) {
      return null;
    } else {
      const vnm = al_str(head(b));
      if ((al_equal(vnm, "nil") || al_equal(vnm, "t"))) {
        return null;
      } else {
        const rhs = nth(1n, b);
        const isf = xaO2F64abiIsF64ExprP(rhs, ckv, ctenv, ftypes, stypes, funs, fn, curset);
        const rdem = (al_truthy(isf) ? sym("f64") : sym("gpr"));
        const rt = (al_truthy(isf) ? "f64" : xaO2F64abiExprTyp(rhs, ctenv, ftypes, stypes, funs, fn));
        return xaO2F64abiBindLetstar(tail(bnds), xaAvlPut(vnm, rdem, ckv), xaAvlPut(vnm, rt, ctenv), cons([rhs, rdem, null, ckv, ctenv], stk), ftypes, stypes, funs, fn, curset);
      }
    }
  }
}

/** Validates and queues arguments to a `$f64` ABI callee, demanding `f64` or type-checked `gpr` per parameter. */
export function xaO2F64abiPushCallArgs(args: unknown, ptypes: unknown, kenv: unknown, tenv: unknown, stk: unknown, ftypes: unknown, stypes: unknown, funs: unknown, fn: unknown): unknown {
  if ((args === null)) {
    return cons(true, stk);
  } else {
    const pt = ((ptypes === null) ? 0n : head(ptypes));
    const rpt = ((ptypes === null) ? null : tail(ptypes));
    if (al_equal(pt, "f64")) {
      return xaO2F64abiPushCallArgs(tail(args), rpt, kenv, tenv, cons([head(args), sym("f64"), null, kenv, tenv], stk), ftypes, stypes, funs, fn);
    } else if (al_truthy(xaO2F64abiGprArgOkP(head(args), pt, kenv, tenv, ftypes, stypes, funs, fn))) {
      return xaO2F64abiPushCallArgs(tail(args), rpt, kenv, tenv, cons([head(args), sym("gpr"), null, kenv, tenv], stk), ftypes, stypes, funs, fn);
    } else {
      return null;
    }
  }
}

/**
 * Dispatches `-O2` `$f64` ABI call-step handling when the callee demands `f64` (no funs entry): recognizes
 * `f64sqrt`/`f64`/`f64[+-* /]`/polymorphic arith/`__xa_raw_f64_ref`/`f64-vec-ref`/`at` on `f64-vec`. Returns
 * `(_ . nstk)` to continue, or nil to fail.
 */
export function xaO2F64abiStepCallF64(hn: unknown, args: unknown, argc: unknown, rem: unknown, kenv: unknown, tenv: unknown, ftypes: unknown, stypes: unknown, funs: unknown, fn: unknown, curset: unknown): unknown {
  if ((al_equal(argc, 1n) &&
    (al_equal(hn, "f64sqrt") ||
      al_equal(hn, "f64-floor") ||
      al_equal(hn, "f64-ceil") ||
      al_equal(hn, "f64-trunc")))) {
    return cons(sym("ok"), cons([head(args), sym("f64"), null, kenv, tenv], rem));
  } else if ((al_equal(argc, 1n) && al_equal(hn, "f64"))) {
    if (al_truthy(xaO2F64abiIsF64ExprP(head(args), kenv, tenv, ftypes, stypes, funs, fn, curset))) {
      return cons(sym("ok"), cons([head(args), sym("f64"), null, kenv, tenv], rem));
    } else if (al_truthy(xaO2F64abiFixexprP(head(args), kenv, tenv, ftypes, stypes, funs, fn))) {
      return cons(sym("ok"), cons([head(args), sym("gpr"), null, kenv, tenv], rem));
    } else {
      return null;
    }
  } else if ((al_equal(argc, 2n) &&
    (al_equal(hn, "f64+") || al_equal(hn, "f64-") || al_equal(hn, "f64*") || al_equal(hn, "f64/")))) {
    return cons(
      sym("ok"),
      cons(
        [head(args), sym("f64"), null, kenv, tenv],
        cons([nth(1n, args), sym("f64"), null, kenv, tenv], rem)
      )
    );
  } else if (((argc >= 2n) &&
    (al_equal(hn, "+") || al_equal(hn, "-") || al_equal(hn, "*") || al_equal(hn, "/")))) {
    if ((al_equal(argc, 2n) || al_equal(hn, "+") || al_equal(hn, "*"))) {
      return cons(sym("ok"), xaO2F64abiPushAll(args, sym("f64"), null, kenv, tenv, rem));
    } else {
      return null;
    }
  } else if ((al_equal(argc, 2n) && al_equal(hn, "__xa_raw_f64_ref"))) {
    const ci = nth(1n, args);
    if ((numberp(ci) && (ci >= 1n) && (ci <= 6n))) {
      const at = xaO2F64abiExprTyp(head(args), tenv, ftypes, stypes, funs, fn);
      if ((stringp(at) && (xaO2F64abiStRawF64Nf(at, stypes) >= ci))) {
        return cons(sym("ok"), cons([head(args), sym("gpr"), null, kenv, tenv], rem));
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if ((al_equal(argc, 2n) &&
    (al_equal(hn, "f64-vec-ref") ||
      (al_equal(hn, "at") &&
        al_equal(xaO2F64abiExprTyp(head(args), tenv, ftypes, stypes, funs, fn), "f64-vec"))) &&
    al_equal(xaO2F64abiExprTyp(head(args), tenv, ftypes, stypes, funs, fn), "f64-vec") &&
    al_truthy(xaO2F64abiFixexprP(nth(1n, args), kenv, tenv, ftypes, stypes, funs, fn)))) {
    return cons(
      sym("ok"),
      cons(
        [head(args), sym("gpr"), null, kenv, tenv],
        cons([nth(1n, args), sym("gpr"), null, kenv, tenv], rem)
      )
    );
  } else if ((al_equal(argc, 2n) &&
    al_truthy(xaWordF64loadP(hn)) &&
    al_equal(xaO2F64abiExprTyp(head(args), tenv, ftypes, stypes, funs, fn), "str") &&
    al_truthy(xaO2F64abiFixexprP(nth(1n, args), kenv, tenv, ftypes, stypes, funs, fn)))) {
    return cons(
      sym("ok"),
      cons(
        [head(args), sym("gpr"), null, kenv, tenv],
        cons([nth(1n, args), sym("gpr"), null, kenv, tenv], rem)
      )
    );
  } else {
    return null;
  }
}

/**
 * Dispatches `-O2` `$f64` ABI call-step handling when the callee has no funs entry and the demand is not
 * `f64`: covers polymorphic numeric/boolean comparisons and non-allocating GPR builtins. Returns
 * `(_ . nstk)` to continue, or nil to fail.
 */
export function xaO2F64abiStepCallGpr(hn: unknown, args: unknown, argc: unknown, rem: unknown, kenv: unknown, tenv: unknown, ftypes: unknown, stypes: unknown, funs: unknown, fn: unknown, curset: unknown, hasraw: unknown): unknown {
  if ((al_equal(argc, 2n) && (al_equal(hn, "f64<") || al_equal(hn, "f64>") || al_equal(hn, "f64=")))) {
    return cons(
      sym("ok"),
      cons(
        [head(args), sym("f64"), null, kenv, tenv],
        cons([nth(1n, args), sym("f64"), null, kenv, tenv], rem)
      )
    );
  } else if ((al_equal(argc, 2n) && (al_equal(hn, "<") || al_equal(hn, ">") || al_equal(hn, "=")))) {
    if ((al_truthy(xaO2F64abiIsF64ExprP(head(args), kenv, tenv, ftypes, stypes, funs, fn, curset)) &&
      al_truthy(xaO2F64abiIsF64ExprP(nth(1n, args), kenv, tenv, ftypes, stypes, funs, fn, curset)))) {
      return cons(
        sym("ok"),
        cons(
          [head(args), sym("f64"), null, kenv, tenv],
          cons([nth(1n, args), sym("f64"), null, kenv, tenv], rem)
        )
      );
    } else if ((al_truthy(xaO2F64abiFixexprP(head(args), kenv, tenv, ftypes, stypes, funs, fn)) &&
      al_truthy(xaO2F64abiFixexprP(nth(1n, args), kenv, tenv, ftypes, stypes, funs, fn)))) {
      return cons(
        sym("ok"),
        cons(
          [head(args), sym("gpr"), null, kenv, tenv],
          cons([nth(1n, args), sym("gpr"), null, kenv, tenv], rem)
        )
      );
    } else {
      return null;
    }
  } else if ((al_equal(argc, 2n) && (al_equal(hn, "<=") || al_equal(hn, ">=")))) {
    if ((al_truthy(xaO2F64abiFixexprP(head(args), kenv, tenv, ftypes, stypes, funs, fn)) &&
      al_truthy(xaO2F64abiFixexprP(nth(1n, args), kenv, tenv, ftypes, stypes, funs, fn)))) {
      return cons(
        sym("ok"),
        cons(
          [head(args), sym("gpr"), null, kenv, tenv],
          cons([nth(1n, args), sym("gpr"), null, kenv, tenv], rem)
        )
      );
    } else {
      return null;
    }
  } else if (al_truthy(xaO2F64abiGprBiP(hn, args, argc, kenv, tenv, ftypes, stypes, funs, fn, hasraw))) {
    return cons(sym("ok"), xaO2F64abiPushAll(args, sym("gpr"), null, kenv, tenv, rem));
  } else {
    return null;
  }
}

/**
 * Explicit-stack verifier confirming a function body can execute completely unboxed under the `$f64`
 * dual-entry calling convention.
 */
export function xaO2F64abiBodyLoop(stk: unknown, fn: unknown, arity: unknown, ftypes: unknown, stypes: unknown, funs: unknown, curset: unknown, hasraw: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const expr = nth(0n, it);
    const dem = nth(1n, it);
    const tail_2 = nth(2n, it);
    const kenv = nth(3n, it);
    const tenv = nth(4n, it);
    if (((expr === null) || al_eq(expr, true))) {
      if (al_eq(dem, sym("f64"))) {
        return null;
      } else {
        return xaO2F64abiBodyLoop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw);
      }
    } else if (numberp(expr)) {
      if (((!(al_eq(dem, sym("f64")))) && al_truthy(xaFixnumFits(expr)))) {
        return xaO2F64abiBodyLoop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw);
      } else {
        return null;
      }
    } else if (symbolp(expr)) {
      const nm = al_str(expr);
      const khit = xaAvlGet(nm, kenv);
      if ((khit === null)) {
        if (((!(al_eq(dem, sym("f64")))) && (al_equal(nm, "t") || al_equal(nm, "nil")))) {
          return xaO2F64abiBodyLoop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw);
        } else {
          return null;
        }
      } else {
        const kd = tail(khit);
        if (al_eq(kd, sym("f64"))) {
          if ((al_eq(dem, sym("f64")) || al_eq(dem, sym("stmt")))) {
            return xaO2F64abiBodyLoop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw);
          } else {
            return null;
          }
        } else if (al_eq(dem, sym("f64"))) {
          return null;
        } else {
          return xaO2F64abiBodyLoop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw);
        }
      }
    } else if (((pairp(expr) === null) || (symbolp(head(expr)) === null))) {
      return null;
    } else {
      const hn = al_str(head(expr));
      const args = tail(expr);
      const argc = xaListLen(args);
      if (al_equal(hn, "quote")) {
        if (al_eq(dem, sym("f64"))) {
          return null;
        } else {
          const qv = head(args);
          if (((qv === null) || symbolp(qv) || (numberp(qv) && al_truthy(xaFixnumFits(qv))))) {
            return xaO2F64abiBodyLoop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw);
          } else {
            return null;
          }
        }
      } else if (al_equal(hn, "if")) {
        if ((al_eq(dem, sym("f64")) && (!(al_equal(argc, 3n))))) {
          return null;
        } else if (((argc < 2n) || (argc > 3n))) {
          return null;
        } else {
          const s1 = (al_equal(argc, 3n) ? cons([nth(2n, args), dem, tail_2, kenv, tenv], rem) : rem);
          const s2 = cons([nth(1n, args), dem, tail_2, kenv, tenv], s1);
          const s3 = cons([head(args), sym("cond"), null, kenv, tenv], s2);
          return xaO2F64abiBodyLoop(s3, fn, arity, ftypes, stypes, funs, curset, hasraw);
        }
      } else if (al_equal(hn, "progn")) {
        if ((args === null)) {
          if (al_eq(dem, sym("f64"))) {
            return null;
          } else {
            return xaO2F64abiBodyLoop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw);
          }
        } else {
          return xaO2F64abiBodyLoop(xaO2F64abiPushSeq(args, dem, tail_2, kenv, tenv, rem), fn, arity, ftypes, stypes, funs, curset, hasraw);
        }
      } else if ((al_equal(hn, "and") || al_equal(hn, "or"))) {
        if (al_eq(dem, sym("f64"))) {
          return null;
        } else {
          const ad = (al_eq(dem, sym("stmt")) ? sym("cond") : dem);
          return xaO2F64abiBodyLoop(xaO2F64abiPushAndor(args, ad, kenv, tenv, rem), fn, arity, ftypes, stypes, funs, curset, hasraw);
        }
      } else if (al_equal(hn, "cond")) {
        const cr = xaO2F64abiPushCond(args, dem, tail_2, kenv, tenv, rem, null);
        if ((cr === null)) {
          return null;
        } else {
          return xaO2F64abiBodyLoop(tail(cr), fn, arity, ftypes, stypes, funs, curset, hasraw);
        }
      } else if (al_equal(hn, "let")) {
        if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
          return null;
        } else {
          const lr = xaO2F64abiBindLet(head(args), kenv, tenv, kenv, tenv, rem, ftypes, stypes, funs, fn, curset);
          if ((lr === null)) {
            return null;
          } else {
            return xaO2F64abiBodyLoop(xaO2F64abiPushSeq(tail(args), dem, tail_2, nth(0n, lr), nth(1n, lr), nth(2n, lr)), fn, arity, ftypes, stypes, funs, curset, hasraw);
          }
        }
      } else if (al_equal(hn, "let*")) {
        if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
          return null;
        } else {
          const lr = xaO2F64abiBindLetstar(head(args), kenv, tenv, rem, ftypes, stypes, funs, fn, curset);
          if ((lr === null)) {
            return null;
          } else {
            return xaO2F64abiBodyLoop(xaO2F64abiPushSeq(tail(args), dem, tail_2, nth(0n, lr), nth(1n, lr), nth(2n, lr)), fn, arity, ftypes, stypes, funs, curset, hasraw);
          }
        }
      } else if ((!(xaSbHasP(hn, kenv) === null))) {
        return null;
      } else {
        const cfrec = xaSbGetVal(hn, funs);
        if ((!(cfrec === null))) {
          if ((!(al_equal(argc, nth(1n, cfrec))))) {
            return null;
          } else if ((al_truthy(xaSbHasP(hn, curset)) && (al_eq(dem, sym("f64")) || al_eq(dem, sym("stmt"))))) {
            const cfhit = xaSbGetVal(hn, ftypes);
            const cpt = ((cfhit === null) ? null : head(cfhit));
            const pr = xaO2F64abiPushCallArgs(args, cpt, kenv, tenv, rem, ftypes, stypes, funs, fn);
            if ((pr === null)) {
              return null;
            } else {
              return xaO2F64abiBodyLoop(tail(pr), fn, arity, ftypes, stypes, funs, curset, hasraw);
            }
          } else {
            const rai = xaO2F64abiRawAccFnInfo(hn, funs, ftypes, stypes);
            if ((al_eq(dem, sym("f64")) &&
              (!(rai === null)) &&
              al_truthy(xaO2F64abiGprArgOkP(head(args), head(rai), kenv, tenv, ftypes, stypes, funs, fn)))) {
              return xaO2F64abiBodyLoop(cons([head(args), sym("gpr"), null, kenv, tenv], rem), fn, arity, ftypes, stypes, funs, curset, hasraw);
            } else {
              return null;
            }
          }
        } else if (al_eq(dem, sym("f64"))) {
          const sr = xaO2F64abiStepCallF64(hn, args, argc, rem, kenv, tenv, ftypes, stypes, funs, fn, curset);
          if ((sr === null)) {
            return null;
          } else {
            return xaO2F64abiBodyLoop(tail(sr), fn, arity, ftypes, stypes, funs, curset, hasraw);
          }
        } else {
          const sr = xaO2F64abiStepCallGpr(hn, args, argc, rem, kenv, tenv, ftypes, stypes, funs, fn, curset, hasraw);
          if ((sr === null)) {
            return null;
          } else {
            return xaO2F64abiBodyLoop(tail(sr), fn, arity, ftypes, stypes, funs, curset, hasraw);
          }
        }
      }
    }
  }
}

/** Checks whether a candidate function body satisfies `$f64` dual-entry ABI rules against `curset`. */
export function xaO2F64abiFnOkP(fn: unknown, ftypes: unknown, stypes: unknown, funs: unknown, curset: unknown, hasraw: unknown): unknown {
  const frec = xaSbGetVal(fn, funs);
  const arity = nth(1n, frec);
  const params = nth(2n, frec);
  const body = nth(3n, frec);
  const fhit = xaSbGetVal(fn, ftypes);
  const ptypes = ((fhit === null) ? null : head(fhit));
  const ep = xaO2F64abiBindParams(params, ptypes, null, null);
  return xaO2F64abiBodyLoop(xaO2F64abiPushSeq(body, sym("f64"), true, head(ep), tail(ep), null), fn, arity, ftypes, stypes, funs, curset, hasraw);
}

/**
 * Optimistically seeds unmutated, uncaptured `f64`-returning functions (1-6 params, 1-4 `f64` params) for
 * `$f64` ABI fixpoint.
 */
export function xaO2F64abiSeed(names: unknown, funs: unknown, ftypes: unknown, cands: unknown, candlist: unknown): unknown {
  if ((names === null)) {
    return cons(cands, candlist);
  } else {
    const fn = head(names);
    if (al_equal(al_len(fn), 0n)) {
      return xaO2F64abiSeed(tail(names), funs, ftypes, cands, candlist);
    } else {
      const frec = xaSbGetVal(fn, funs);
      const arity = nth(1n, frec);
      const params = nth(2n, frec);
      const body = nth(3n, frec);
      const fhit = xaSbGetVal(fn, ftypes);
      if ((al_equal(head(frec), 0n) ||
        (body === null) ||
        (arity < 1n) ||
        (arity > 6n) ||
        (fhit === null) ||
        (!(al_equal(tail(fhit), "f64"))))) {
        return xaO2F64abiSeed(tail(names), funs, ftypes, cands, candlist);
      } else if ((xaO2F64abiCountF64(params, head(fhit), null, 0n) === null)) {
        return xaO2F64abiSeed(tail(names), funs, ftypes, cands, candlist);
      } else {
        const mres = xaAnalyzeFnBodyWith(params, body);
        if (((head(mres) === null) && (nth(1n, mres) === null) && (nth(2n, mres) === null))) {
          return xaO2F64abiSeed(tail(names), funs, ftypes, xaSbPut(fn, true, cands), cons(fn, candlist));
        } else {
          return xaO2F64abiSeed(tail(names), funs, ftypes, cands, candlist);
        }
      }
    }
  }
}

/** Prunes any `$f64` ABI candidate whose body fails verification under the current surviving set. */
export function xaO2F64abiFixptStep(todo: unknown, ftypes: unknown, stypes: unknown, funs: unknown, curset: unknown, hasraw: unknown, nextset: unknown, nextlist: unknown, changed: unknown): unknown {
  if ((todo === null)) {
    if (al_truthy(changed)) {
      return xaO2F64abiFixpt(nextlist, ftypes, stypes, funs, nextset, hasraw);
    } else {
      return curset;
    }
  } else {
    const fn = head(todo);
    if (al_truthy(xaO2F64abiFnOkP(fn, ftypes, stypes, funs, curset, hasraw))) {
      return xaO2F64abiFixptStep(tail(todo), ftypes, stypes, funs, curset, hasraw, xaSbPut(fn, true, nextset), cons(fn, nextlist), changed);
    } else {
      return xaO2F64abiFixptStep(tail(todo), ftypes, stypes, funs, curset, hasraw, nextset, nextlist, true);
    }
  }
}

/** Greatest-fixpoint loop converging on the set of functions eligible for unboxed `$f64` cross-call entry points. */
export function xaO2F64abiFixpt(candlist: unknown, ftypes: unknown, stypes: unknown, funs: unknown, curset: unknown, hasraw: unknown): unknown {
  if ((candlist === null)) {
    return null;
  } else {
    return xaO2F64abiFixptStep(candlist, ftypes, stypes, funs, curset, hasraw, null, null, null);
  }
}

/**
 * Computes the `$f64` dual-entry ABI table (when whole-program `-O2`, untraced, non-sandbox, no
 * contracts/retguard) and stores it in `lintbl` slot 7.
 */
export function xaO2AttachF64abi(mod: unknown): unknown {
  if (((xaCmodO2P(mod) === null) ||
    (!(al_equal(al_len(xaCmodXcmobjpfx(mod)), 0n))) ||
    (!(xaCmodXcmprof(mod) === null)) ||
    al_truthy(xaCmodSandboxP(mod)) ||
    al_truthy((() => {
      const tfn = xaCmodTraceFn(mod);
      if ((tfn === null)) {
        return null;
      } else {
        return al_bool((al_len(tfn) > 0n));
      }
    })()) ||
    al_truthy(xaCmodContractsP(mod)) ||
    (!(xaCmodRetguard(mod) === null)))) {
    return mod;
  } else {
    const tt = xaCmodTyptbl(mod);
    const ft = ((tt === null) ? null : head(tt));
    const st = ((tt === null) ? null : head(tail(tt)));
    const hasraw = xaO2ModHasRawStructP(mod);
    const sr = xaO2F64abiSeed(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), ft, null, null);
    const f64t = xaO2F64abiFixpt(tail(sr), ft, st, xaCmodXcmfuns(mod), head(sr), hasraw);
    if ((f64t === null)) {
      return mod;
    } else {
      const lt = xaCmodLintbl(mod);
      const nlt = [
        xaLintblCons(lt),
        xaLintblVec(lt),
        xaLintblMap(lt),
        xaLintblRev(lt),
        xaLintblNoalloc(lt),
        xaLintblTotal(lt),
        xaLintblBce(lt),
        f64t
      ];
      return xaCmodSetLintbl(mod, nlt);
    }
  }
}

/**
 * --- -O2 Exact Multi-Value Producer Detector ---
 * Returns the tail (result-producing) expression of a non-empty sequence for multi-value return analysis.
 */
export function xaO2MvLastExpr(xs: unknown): unknown {
  if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xaO2MvLastExpr(tail(xs));
  }
}

/** Recognizes an unshadowed `t` catch-all test in a `cond` clause. */
export function xaCondIsDefaultP(test: unknown, shadowT: unknown): unknown {
  return (al_equal(test, true) && al_bool((shadowT === null)));
}

/** Recognizes an `else` or `t` default arm head in a `case` form. */
export function xaCaseIsDefHeadP(hd: unknown): unknown {
  if ((symbolp(hd) === null)) {
    return null;
  } else {
    const nm = al_str(hd);
    return (al_equal(nm, "else") || al_equal(nm, "t"));
  }
}

/** Queues `cond` clause tail expressions for exact multi-value checking, failing if the final clause lacks `t`. */
export function xaO2MvPushCond(cls: unknown, curfn: unknown, depth: unknown, shad: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return null;
  } else {
    const cl = head(cls);
    if (((pairp(cl) === null) || (pairp(tail(cl)) === null))) {
      return null;
    } else {
      const nstk = cons([xaO2MvLastExpr(tail(cl)), curfn, depth, shad], stk);
      if ((tail(cls) === null)) {
        if (al_truthy(xaCondIsDefaultP(head(cl), xaAvlGet("t", shad)))) {
          return cons(true, nstk);
        } else {
          return null;
        }
      } else {
        return xaO2MvPushCond(tail(cls), curfn, depth, shad, nstk);
      }
    }
  }
}

/** Queues `case` clause tail expressions for exact multi-value checking, failing if no `else`/`t` default arm exists. */
export function xaO2MvPushCase(cls: unknown, hasdef: unknown, curfn: unknown, depth: unknown, shad: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    if (al_truthy(hasdef)) {
      return cons(true, stk);
    } else {
      return null;
    }
  } else {
    const cl = head(cls);
    if (((pairp(cl) === null) || (pairp(tail(cl)) === null))) {
      return null;
    } else {
      const isdef = (al_truthy(hasdef) ? hasdef : xaCaseIsDefHeadP(head(cl)));
      const nstk = cons([xaO2MvLastExpr(tail(cl)), curfn, depth, shad], stk);
      return xaO2MvPushCase(tail(cls), isdef, curfn, depth, shad, nstk);
    }
  }
}

/** Forms (`funcall`, `apply`, `catch-return`, `return-val`) treated as opaque/multi-value in single-return inference. */
export function xaO2SingleRetOpaqueP(hn: unknown): unknown {
  const bn = xaBiName(hn);
  return (
    al_equal(bn, "funcall") ||
    (al_equal(bn, "apply") || (al_equal(bn, "catch-return") || al_equal(bn, "return-val")))
  );
}

/** Checks whether a direct/known-fn tail call provably returns 1 value via declared arity or cycle-guarded body check. */
export function xaO2SingleRetCallTarget(hn: unknown, checkArity: unknown, argc: unknown, stk: unknown, seen: unknown, tables: unknown): unknown {
  const frec = xaSbGetVal(hn, head(tables));
  const declared = xaSbGetVal(hn, nth(2n, tables));
  if ((frec === null)) {
    return (
      (!(al_truthy(xaSbHasP(stringDowncase(hn), nth(1n, tables)))))
        ? (al_truthy(xaBuiltinInfo(xaBiName(hn))) ? xaO2SingleRetLoop(stk, seen, tables) : null)
        : null
    );
  } else if ((!(declared === null))) {
    if (al_equal(declared, 1n)) {
      return xaO2SingleRetLoop(stk, seen, tables);
    } else {
      return null;
    }
  } else if ((!(xaSbHasP(hn, seen) === null))) {
    return xaO2SingleRetLoop(stk, seen, tables);
  } else if ((((checkArity === null) || al_equal(argc, nth(1n, frec))) && pairp(nth(3n, frec)))) {
    return xaO2SingleRetLoop(cons([xaO2MvLastExpr(nth(3n, frec)), hn, 0n, xaSymSetAddList(nth(2n, frec), null)], stk), xaAvlPut(hn, true, seen), tables);
  } else {
    return null;
  }
}

/** Checks whether a direct tail call provably returns 1 value via declared arity or transitive body inspection. */
export function xaO2SingleRetCall(hn: unknown, args: unknown, stk: unknown, seen: unknown, tables: unknown): unknown {
  return xaO2SingleRetCallTarget(hn, true, xaListLen(args), stk, seen, tables);
}

/** Check every operand that short-circuit evaluation may return. */
export function xaO2SingleRetPush(args: unknown, curfn: unknown, shad: unknown, stk: unknown): unknown {
  if ((args === null)) {
    return stk;
  } else {
    return xaO2SingleRetPush(tail(args), curfn, shad, cons([head(args), curfn, 0n, shad], stk));
  }
}

/** Explicit-stack verifier proving every tail leaf of an undeclared callee returns 1 value (failing closed on opaque ops). */
export function xaO2SingleRetLoop(stk: unknown, seen: unknown, tables: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const item = head(stk);
    const rem = tail(stk);
    const expr = head(item);
    const curfn = nth(1n, item);
    const shad = nth(3n, item);
    if ((pairp(expr) === null)) {
      return xaO2SingleRetLoop(rem, seen, tables);
    } else if ((symbolp(head(expr)) === null)) {
      return null;
    } else {
      const hn = al_str(head(expr));
      const bn = xaBiName(hn);
      const args = tail(expr);
      if ((!(xaSbHasP(hn, shad) === null))) {
        return null;
      } else if ((al_equal(hn, "quote") || al_equal(hn, "lambda"))) {
        return xaO2SingleRetLoop(rem, seen, tables);
      } else if (al_equal(hn, "values")) {
        if (al_equal(xaListLen(args), 1n)) {
          return xaO2SingleRetLoop(rem, seen, tables);
        } else {
          return null;
        }
      } else if (al_equal(hn, "__xa_uniq")) {
        if (pairp(tail(args))) {
          return xaO2SingleRetLoop(cons([nth(1n, args), curfn, 0n, shad], rem), seen, tables);
        } else {
          return null;
        }
      } else if (((al_equal(bn, "funcall") || al_equal(bn, "apply")) && (xaSbHasP(hn, head(tables)) === null))) {
        if ((pairp(args) && symbolp(head(args)) && (!(head(args) === null)) && (!(al_eq(head(args), true))))) {
          const tnm = al_str(head(args));
          const ta = xaBiAliasP(tnm);
          const tb = (al_truthy(ta) ? xaBiName(tnm) : tnm);
          if ((al_equal(tb, "funcall") || al_equal(tb, "apply"))) {
            return null;
          } else if (((!al_truthy(ta)) && (!(xaSbHasP(tb, shad) === null)))) {
            return null;
          } else if (al_truthy(ta)) {
            if ((!(xaBuiltinInfo(tb) === null))) {
              return xaO2SingleRetLoop(rem, seen, tables);
            } else {
              return null;
            }
          } else if (al_truthy(xaSbHasP(tb, head(tables)))) {
            return xaO2SingleRetCallTarget(tb, null, 0n, rem, seen, tables);
          } else if (((!(al_truthy(xaSbHasP(stringDowncase(tb), nth(1n, tables))))) &&
            (!(xaBuiltinInfo(tb) === null)))) {
            return xaO2SingleRetLoop(rem, seen, tables);
          } else {
            return null;
          }
        } else {
          return null;
        }
      } else if ((al_truthy(xaO2SingleRetOpaqueP(hn)) && (xaSbHasP(hn, head(tables)) === null))) {
        return null;
      } else if (al_equal(hn, "if")) {
        if ((pairp(tail(args)) === null)) {
          return null;
        } else {
          const s1 = (pairp(tail(tail(args))) ? cons([nth(2n, args), curfn, 0n, shad], rem) : rem);
          const s2 = cons([nth(1n, args), curfn, 0n, shad], s1);
          return xaO2SingleRetLoop(s2, seen, tables);
        }
      } else if ((al_equal(hn, "and") || al_equal(hn, "or"))) {
        return xaO2SingleRetLoop(xaO2SingleRetPush(args, curfn, shad, rem), seen, tables);
      } else if ((al_equal(hn, "progn") || al_equal(hn, "with-arena"))) {
        if ((pairp(args) === null)) {
          return xaO2SingleRetLoop(rem, seen, tables);
        } else {
          return xaO2SingleRetLoop(cons([xaO2MvLastExpr(args), curfn, 0n, shad], rem), seen, tables);
        }
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
        if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
          return null;
        } else {
          const nshad = xaSymSetAddList(xaO2LetBndNames(head(args), null), shad);
          return xaO2SingleRetLoop(cons([xaO2MvLastExpr(tail(args)), curfn, 0n, nshad], rem), seen, tables);
        }
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
        if (((pairp(args) === null) || (pairp(tail(args)) === null) || (pairp(tail(tail(args))) === null))) {
          return null;
        } else {
          const nshad = xaSymSetAddList(head(args), shad);
          return xaO2SingleRetLoop(cons([xaO2MvLastExpr(tail(tail(args))), curfn, 0n, nshad], rem), seen, tables);
        }
      } else if (al_equal(hn, "cond")) {
        const res = xaO2MvPushCond(args, curfn, 0n, shad, rem);
        if ((res === null)) {
          return null;
        } else {
          return xaO2SingleRetLoop(tail(res), seen, tables);
        }
      } else if (al_equal(hn, "case")) {
        if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
          return null;
        } else {
          const res = xaO2MvPushCase(tail(args), null, curfn, 0n, shad, rem);
          if ((res === null)) {
            return null;
          } else {
            return xaO2SingleRetLoop(tail(res), seen, tables);
          }
        }
      } else if (al_equal(hn, "->>")) {
        if ((pairp(args) === null)) {
          return null;
        } else if ((tail(args) === null)) {
          return xaO2SingleRetLoop(cons([head(args), curfn, 0n, shad], rem), seen, tables);
        } else {
          const ls = xaO2MvLastExpr(tail(args));
          if (symbolp(ls)) {
            const lhn = al_str(ls);
            if (((!(xaSbHasP(lhn, shad) === null)) ||
              (al_truthy(xaO2SingleRetOpaqueP(lhn)) && (xaSbHasP(lhn, head(tables)) === null)))) {
              return null;
            } else {
              return xaO2SingleRetCallTarget(lhn, null, 0n, rem, seen, tables);
            }
          } else if ((pairp(ls) && symbolp(head(ls)))) {
            const lhn = al_str(head(ls));
            if (((!(xaSbHasP(lhn, shad) === null)) ||
              (al_truthy(xaO2SingleRetOpaqueP(lhn)) && (xaSbHasP(lhn, head(tables)) === null)))) {
              return null;
            } else {
              return xaO2SingleRetCallTarget(lhn, null, 0n, rem, seen, tables);
            }
          } else {
            return null;
          }
        }
      } else {
        return xaO2SingleRetCall(hn, args, rem, seen, tables);
      }
    }
  }
}

/** Proves a direct call can replace its primary value with a scalar temporary without losing secondary values. */
export function xaO2FunctionSingleRetP(callee: unknown, funs: unknown, globs: unknown, retcnts: unknown): unknown {
  const declared = xaSbGetVal(callee, retcnts);
  const frec = xaSbGetVal(callee, funs);
  if (al_equal(declared, 1n)) {
    return true;
  } else if ((!(declared === null))) {
    return null;
  } else if (((frec === null) || (pairp(nth(3n, frec)) === null))) {
    return null;
  } else {
    return xaO2SingleRetLoop([[xaO2MvLastExpr(nth(3n, frec)), callee, 0n, xaSymSetAddList(nth(2n, frec), null)]], xaAvlPut(callee, true, null), [funs, globs, retcnts]);
  }
}

/**
 * === Post-PWF R1-D: Derived block-param elimination (`xa-air-opt-r1-dedup-phi-fn`) & loop-header fixnum unboxing (`xa-air-opt-r1-unbox-lh-fn`) ===
 * Drop element at index `drop-i` from list `xs`.
 */
// local
function xaAirR1DropNth(xs: unknown, i: bigint, dropI: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirR1DropNth(tail(xs), al_wrap((i + 1n)), dropI, ((i === dropI) ? acc : cons(head(xs), acc)));
  }
}

/** Collect single-dst defs across all blocks into `def-m`. */
// local
function xaAirR1DefmInsts(insts: readonly unknown[], i: bigint, n: bigint, defM: unknown): unknown {
  if ((i >= n)) {
    return defM;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    return xaAirR1DefmInsts(insts, al_wrap((i + 1n)), n, ((pairp(ds) && (tail(ds) === null)) ? mapPut(defM, xaAirVDstName(head(ds)), ins) : defM));
  }
}

// local
function xaAirR1DefmBlks(blocks: readonly unknown[], b: bigint, nb: bigint, defM: unknown): unknown {
  if ((b >= nb)) {
    return defM;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirR1DefmBlks(blocks, al_wrap((b + 1n)), nb, xaAirR1DefmInsts(insts, 0n, al_len(insts), defM));
  }
}

/** Classify `arg-j` as a pure derivation of `arg-k`: `('fixw)`, `('shl K)`, or `('fw-and-shl3 M)`, else nil. */
// local
function xaAirR1DeriveKind(aj: unknown, ak: unknown, defM: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(aj), sym("var")) && al_eq(xaAirVOpTag(ak), sym("var"))))) {
    return null;
  } else {
    const ins = (defM.get(xaAirVOpArg1(aj)) ?? null);
    if ((ins === null)) {
      return null;
    } else {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      const kn = xaAirVOpArg1(ak);
      if ((al_equal(op, "l.fix.word") &&
        (xaListLen(as) === 1n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))) {
        const w0 = xaAirVOpArg1(nth(0n, as));
        if (al_equal(w0, kn)) {
          return [sym("fixw")];
        } else {
          const ai = (defM.get(w0) ?? null);
          if (((ai === null) || (!(al_equal(al_str(xaAirInstOp(ai)), "l.and"))))) {
            return null;
          } else {
            const aas = xaAirInstArgs(ai);
            if ((!((xaListLen(aas) === 2n) &&
              al_eq(xaAirVOpTag(nth(0n, aas)), sym("var")) &&
              al_eq(xaAirVOpTag(nth(1n, aas)), sym("imm-i")) &&
              al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, aas))))))) {
              return null;
            } else {
              const si = (defM.get(xaAirVOpArg1(nth(0n, aas))) ?? null);
              if (((!(si === null)) &&
                al_equal(al_str(xaAirInstOp(si)), "l.shl") &&
                (xaListLen(xaAirInstArgs(si)) === 2n) &&
                al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(si))), sym("var")) &&
                al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(si))), kn) &&
                al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(si))), sym("imm-i")) &&
                al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(si))), 3n))) {
                return [sym("fw-and-shl3"), xaAirVOpArg1(nth(1n, aas))];
              } else {
                return null;
              }
            }
          }
        }
      } else if ((al_equal(op, "l.shl") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, as)), kn) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
        (xaAirVOpArg1(nth(1n, as)) >= 1n) &&
        (xaAirVOpArg1(nth(1n, as)) <= 63n))) {
        return [sym("shl"), xaAirVOpArg1(nth(1n, as))];
      } else {
        return null;
      }
    }
  }
}

// local
function xaAirR1EdgesDerive(edges: unknown, j: bigint, k: bigint, defM: unknown, spec: unknown): unknown {
  if ((edges === null)) {
    return spec;
  } else {
    const es = head(edges);
    const n = xaListLen(es);
    if (((j >= n) || (k >= n))) {
      return null;
    } else {
      const d = xaAirR1DeriveKind(nth(j, es), nth(k, es), defM);
      if ((d === null)) {
        return null;
      } else if ((spec === null)) {
        return xaAirR1EdgesDerive(tail(edges), j, k, defM, d);
      } else if (al_equal(d, spec)) {
        return xaAirR1EdgesDerive(tail(edges), j, k, defM, spec);
      } else {
        return null;
      }
    }
  }
}

// local
function xaAirR1FindK(k: bigint, np: bigint, j: bigint, edges: unknown, defM: unknown): unknown {
  if ((k >= np)) {
    return null;
  } else if ((k === j)) {
    return xaAirR1FindK(al_wrap((k + 1n)), np, j, edges, defM);
  } else {
    const d = xaAirR1EdgesDerive(edges, j, k, defM, null);
    if ((!(d === null))) {
      return cons(k, d);
    } else {
      return xaAirR1FindK(al_wrap((k + 1n)), np, j, edges, defM);
    }
  }
}

// local
function xaAirR1FindPhiPair(j: bigint, np: bigint, ps: unknown, insts: readonly unknown[], edges: unknown, defM: unknown): unknown {
  if ((j >= np)) {
    return null;
  } else {
    const pjn = xaAirVDstName(nth(j, ps));
    const hit = (
      al_truthy(xaAirR1PinnedUsesVarP(insts, 0n, al_len(insts), pjn))
        ? null
        : xaAirR1FindK(0n, np, j, edges, defM)
    );
    if ((!(hit === null))) {
      return [j, head(hit), tail(hit)];
    } else {
      return xaAirR1FindPhiPair(al_wrap((j + 1n)), np, ps, insts, edges, defM);
    }
  }
}

// local
function xaAirR1DedupOps(tas: unknown, tnm: unknown, dropJ: bigint, acc: unknown): unknown {
  if ((tas === null)) {
    return reverse(acc);
  } else {
    const a = head(tas);
    if ((al_eq(xaAirVOpTag(a), sym("blk-ref")) && al_equal(xaAirVOpArg1(a), tnm))) {
      return xaAirR1DedupOps(tail(tas), tnm, dropJ, cons([sym("blk-ref"), tnm, xaAirR1DropNth(xaAirVOpArg2(a), 0n, dropJ, null)], acc));
    } else {
      return xaAirR1DedupOps(tail(tas), tnm, dropJ, cons(a, acc));
    }
  }
}

// local
function xaAirR1DedupApply(blocks: readonly unknown[], b: bigint, nb: bigint, tid: bigint, tnm: unknown, dropJ: bigint, pinsList: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm0 = xaAirBlkTerm(blk);
    const tm1 = (
      (tm0 === null)
        ? null
        : xaAirMkTerm(
          xaAirTermOp(tm0),
          xaAirR1DedupOps(xaAirTermArgs(tm0), tnm, dropJ, null),
          xaAirTermSrc(tm0),
          xaAirTermAttrs(tm0)
        )
    );
    const ps1 = ((b === tid) ? xaAirR1DropNth(xaAirBlkParams(blk), 0n, dropJ, null) : xaAirBlkParams(blk));
    const i0 = xaAirBlkInsts(blk);
    const i1 = ((b === tid) ? xaAirR1PrependVec(pinsList, i0, 0n, al_len(i0), reverse(pinsList)) : i0);
    const nblk = xaAirMkBlk(b, xaAirBlkName(blk), ps1, i1, tm1, xaAirBlkAttrs(blk));
    return xaAirR1DedupApply(blocks, al_wrap((b + 1n)), nb, tid, tnm, dropJ, pinsList, cons(nblk, acc));
  }
}

// local
function xaAirR1DedupScan(blocks: readonly unknown[], b: bigint, nb: bigint, inM: unknown, defM: unknown, vt: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const ps = xaAirBlkParams(blk);
    const np = xaListLen(ps);
    const es = (inM.get(b) ?? null);
    if (((b === 0n) ||
      (np < 2n) ||
      (es === null) ||
      al_eq(es, sym("sw")) ||
      al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "loop-header")))) {
      return xaAirR1DedupScan(blocks, al_wrap((b + 1n)), nb, inM, defM, vt);
    } else {
      const hit = xaAirR1FindPhiPair(0n, np, ps, xaAirBlkInsts(blk), es, defM);
      if ((hit === null)) {
        return xaAirR1DedupScan(blocks, al_wrap((b + 1n)), nb, inM, defM, vt);
      } else {
        const j = nth(0n, hit);
        const k = nth(1n, hit);
        const spec = nth(2n, hit);
        const pj = nth(j, ps);
        const pk = nth(k, ps);
        const pjn = xaAirVDstName(pj);
        const pkn = xaAirVDstName(pk);
        const pinsL = (al_eq(head(spec), sym("fixw")) ? [xaAirMkInst([[pjn, xaAirVDstType(pj)]], "l.fix.word", [[sym("var"), pkn]], null, null, null)] : (al_eq(head(spec), sym("fw-and-shl3")) ? (() => {
          const t0 = xaAirOptLoopFreshBlk(("_r1ds_" + pjn + "_"), "", j, vt, new Map());
          const t1 = xaAirOptLoopFreshBlk(("_r1da_" + pjn + "_"), "", j, vt, mapPut(new Map(), t0, true));
          return [
            xaAirMkInst([[t0, "i64"]], "l.shl", [[sym("var"), pkn], [sym("imm-i"), 3n]], null, null, null),
            xaAirMkInst(
              [[t1, "i64"]],
              "l.and",
              [[sym("var"), t0], [sym("imm-i"), nth(1n, spec)]],
              null,
              null,
              null
            ),
            xaAirMkInst([[pjn, xaAirVDstType(pj)]], "l.fix.word", [[sym("var"), t1]], null, null, null)
          ];
        })() : [
          xaAirMkInst(
            [[pjn, xaAirVDstType(pj)]],
            "l.shl",
            [[sym("var"), pkn], [sym("imm-i"), nth(1n, spec)]],
            null,
            null,
            null
          )
        ]));
        return [b, xaAirBlkName(blk), j, pinsL];
      }
    }
  }
}

// local
function xaAirR1DedupLoop(fn: unknown, rounds: bigint): unknown {
  if ((rounds <= 0n)) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const blkidx = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    const inM = xaAirR1CollectIn(blocks, 0n, nb, blkidx, new Map());
    const defM = xaAirR1DefmBlks(blocks, 0n, nb, new Map());
    const hit = xaAirR1DedupScan(blocks, 1n, nb, inM, defM, vt);
    if ((hit === null)) {
      return fn;
    } else {
      const nfn = xaAirOptLCfgDce(
        xaAirOptRebuildFn(
          fn,
          xaAirR1DedupApply(blocks, 0n, nb, nth(0n, hit), nth(1n, hit), nth(2n, hit), nth(3n, hit), null)
        )
      );
      return xaAirR1DedupLoop(nfn, al_wrap((rounds - 1n)));
    }
  }
}

/** Public entry: Eliminate redundant derived `l.shl` / `l.fix.word` / `fw-and-shl3` block parameters (up to 6 rounds). */
export function xaAirOptR1DedupPhiFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR1DedupLoop(fn, 6n);
  }
}

/**
 * --- General non-counted loop-header `val (fix)` -> `i64` raw parameter unboxer ---
 * Check that `pnm` is ONLY used in `l.val.bits pnm` or pass-through into `hnm` at any `fix`-typed slot in `ok-slots`.
 */
// local
function xaAirR1LhOpsOkP(as: unknown, pnm: unknown, hnm: unknown, okSlots: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if ((al_eq(xaAirVOpTag(head(as)), sym("var")) && al_equal(xaAirVOpArg1(head(as)), pnm))) {
    return null;
  } else if (al_eq(xaAirVOpTag(head(as)), sym("blk-ref"))) {
    const tn = xaAirVOpArg1(head(as));
    const bargs = xaAirVOpArg2(head(as));
    return (
      al_truthy(xaAirR1LhBargsOkP(bargs, 0n, pnm, al_equal(tn, hnm), okSlots))
        ? xaAirR1LhOpsOkP(tail(as), pnm, hnm, okSlots)
        : null
    );
  } else if (al_eq(xaAirVOpTag(head(as)), sym("sw-arm"))) {
    const br = xaAirVOpArg2(head(as));
    return (
      al_eq(xaAirVOpTag(br), sym("blk-ref"))
        ? (
          (!(al_truthy(xaAirSbbBrefUsesAnyP(xaAirVOpArg2(br), mapPut(new Map(), pnm, true)))))
            ? xaAirR1LhOpsOkP(tail(as), pnm, hnm, okSlots)
            : null
        )
        : null
    );
  } else {
    return xaAirR1LhOpsOkP(tail(as), pnm, hnm, okSlots);
  }
}

// local
function xaAirR1LhBargsOkP(bargs: unknown, i: bigint, pnm: unknown, sameH: unknown, okSlots: unknown): unknown {
  if ((bargs === null)) {
    return true;
  } else if ((al_eq(xaAirVOpTag(head(bargs)), sym("var")) && al_equal(xaAirVOpArg1(head(bargs)), pnm))) {
    return (
      al_truthy(sameH)
        ? (okSlots.has(i) ? xaAirR1LhBargsOkP(tail(bargs), al_wrap((i + 1n)), pnm, sameH, okSlots) : null)
        : null
    );
  } else {
    return xaAirR1LhBargsOkP(tail(bargs), al_wrap((i + 1n)), pnm, sameH, okSlots);
  }
}

// local
function xaAirR1LhScanInsts(insts: readonly unknown[], i: bigint, n: bigint, pnm: unknown, hnm: unknown, okSlots: unknown, bmap: unknown): unknown {
  if ((i >= n)) {
    return cons(true, bmap);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "l.val.bits") &&
      pairp(ds) &&
      (tail(ds) === null) &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), pnm))) {
      return xaAirR1LhScanInsts(insts, al_wrap((i + 1n)), n, pnm, hnm, okSlots, mapPut(bmap, xaAirVDstName(head(ds)), true));
    } else if ((!(al_truthy(xaAirR1LhOpsOkP(as, pnm, hnm, okSlots))))) {
      return cons(null, bmap);
    } else {
      return xaAirR1LhScanInsts(insts, al_wrap((i + 1n)), n, pnm, hnm, okSlots, bmap);
    }
  }
}

// local
function xaAirR1LhCheckP(blocks: readonly unknown[], b: bigint, nb: bigint, pnm: unknown, hnm: unknown, okSlots: unknown, bmap: unknown): unknown {
  if ((b >= nb)) {
    return cons(true, bmap);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const r = xaAirR1LhScanInsts(insts, 0n, al_len(insts), pnm, hnm, okSlots, bmap);
    if ((!al_truthy(head(r)))) {
      return r;
    } else if (((!(tm === null)) && (!(al_truthy(xaAirR1LhOpsOkP(xaAirTermArgs(tm), pnm, hnm, okSlots)))))) {
      return cons(null, tail(r));
    } else {
      return xaAirR1LhCheckP(blocks, al_wrap((b + 1n)), nb, pnm, hnm, okSlots, tail(r));
    }
  }
}

/** Profitability: true if any `b in bmap` feeds `(l.sar b 3)`, or an incoming arg cancels `shl 3` with cmp/sar/and uses only. */
// local
function xaAirR1LhArgCancellableP(arg: unknown, defM: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(arg), sym("var"))))) {
    return null;
  } else {
    const ins = (defM.get(xaAirVOpArg1(arg)) ?? null);
    if ((ins === null)) {
      return null;
    } else {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      if (al_equal(op, "h.const")) {
        return true;
      } else if ((al_equal(op, "l.fix.word") &&
        (xaListLen(as) === 1n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))) {
        const w = (defM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
        if ((w === null)) {
          return null;
        } else {
          const wop = al_str(xaAirInstOp(w));
          const was = xaAirInstArgs(w);
          return (
            al_equal(wop, "l.shl")
              ? true
              : (
                al_equal(wop, "l.and")
                  ? (
                    (xaListLen(was) === 2n)
                      ? (
                        al_eq(xaAirVOpTag(nth(0n, was)), sym("var"))
                          ? (() => {
                            const z = (defM.get(xaAirVOpArg1(nth(0n, was))) ?? null);
                            return (
                              al_bool((!(z === null))) &&
                              (al_equal(al_str(xaAirInstOp(z)), "l.shl") || al_equal(al_str(xaAirInstOp(z)), "l.sar"))
                            );
                          })()
                          : null
                      )
                      : null
                  )
                  : null
              )
          );
        }
      } else {
        return null;
      }
    }
  }
}

// local
function xaAirR1LhEdgesScore(edges: unknown, pi: bigint, pnm: unknown, defM: unknown, cancel: bigint, nonSelf: bigint): unknown {
  if ((edges === null)) {
    return cons(cancel, nonSelf);
  } else {
    const es = head(edges);
    const a = ((pi < xaListLen(es)) ? nth(pi, es) : null);
    if ((a === null)) {
      return cons(0n, 99n);
    } else if ((al_eq(xaAirVOpTag(a), sym("var")) && al_equal(xaAirVOpArg1(a), pnm))) {
      return xaAirR1LhEdgesScore(tail(edges), pi, pnm, defM, cancel, nonSelf);
    } else {
      return xaAirR1LhEdgesScore(tail(edges), pi, pnm, defM, (al_truthy(xaAirR1LhArgCancellableP(a, defM)) ? al_wrap((cancel + 1n)) : cancel), al_wrap((nonSelf + 1n)));
    }
  }
}

/** Scan all uses of `bmap`: returns `(cons sc bc)` where `(l.add b (i 8*K))` counts as `sc` when small offset, not `bc`. */
// local
function xaAirR1LhBuseInsts(insts: readonly unknown[], i: bigint, n: bigint, bmap: unknown, isCold: unknown, sc: bigint, bc: bigint): unknown {
  if ((i >= n)) {
    return cons(sc, bc);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const hit = xaAirSbbOpsUsesAnyP(as, bmap);
    if ((!al_truthy(hit))) {
      return xaAirR1LhBuseInsts(insts, al_wrap((i + 1n)), n, bmap, isCold, sc, bc);
    } else if ((al_equal(op, "l.sar") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      return xaAirR1LhBuseInsts(insts, al_wrap((i + 1n)), n, bmap, isCold, al_wrap((sc + 1n)), bc);
    } else if ((al_truthy(xaAirS3CmpOpP(op)) || al_equal(op, "l.and") || al_truthy(isCold))) {
      return xaAirR1LhBuseInsts(insts, al_wrap((i + 1n)), n, bmap, isCold, sc, bc);
    } else {
      return xaAirR1LhBuseInsts(insts, al_wrap((i + 1n)), n, bmap, isCold, sc, al_wrap((bc + 1n)));
    }
  }
}

// local
function xaAirR1LhBuseBlks(blocks: readonly unknown[], b: bigint, nb: bigint, bmap: unknown, sc: bigint, bc: bigint): unknown {
  if ((b >= nb)) {
    return cons(sc, bc);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const isC = xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold");
    const r = xaAirR1LhBuseInsts(insts, 0n, al_len(insts), bmap, isC, sc, bc);
    const tm = xaAirBlkTerm(blk);
    const bc1 = (
      ((!(tm === null)) && al_truthy(xaAirSbbOpsUsesAnyP(xaAirTermArgs(tm), bmap)))
        ? al_wrap((tail(r) + 2n))
        : tail(r)
    );
    return xaAirR1LhBuseBlks(blocks, al_wrap((b + 1n)), nb, bmap, head(r), bc1);
  }
}

/** Emit `(l.sar (l.val.bits arg) 3)` (or `(l.sar w 3)` / `(i K)`) at end of predecessor block for edge arg `a`. */
// local
function xaAirR1LhUnboxArg(a: unknown, pnm: unknown, rnm: unknown, defM: unknown, pfx: unknown, vt: unknown, taken: unknown, exAcc: unknown): unknown {
  if ((al_eq(xaAirVOpTag(a), sym("var")) && al_equal(xaAirVOpArg1(a), pnm))) {
    return [[sym("var"), rnm], exAcc, taken];
  } else if ((al_eq(xaAirVOpTag(a), sym("var")) && (!((defM.get(xaAirVOpArg1(a)) ?? null) === null)))) {
    const ins = (defM.get(xaAirVOpArg1(a)) ?? null);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "h.const") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0n, as)))))) {
      return [[sym("imm-i"), xaAirVOpArg1(nth(0n, as))], exAcc, taken];
    } else if ((al_equal(op, "l.fix.word") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))) {
      const tn = xaAirOptLoopFreshBlk(pfx, "_u", 0n, vt, taken);
      const i0 = xaAirMkInst([[tn, "i64"]], "l.sar", [nth(0n, as), [sym("imm-i"), 3n]], null, null, null);
      return [[sym("var"), tn], cons(i0, exAcc), mapPut(taken, tn, true)];
    } else {
      const t0 = xaAirOptLoopFreshBlk(pfx, "_b", 0n, vt, taken);
      const t1 = xaAirOptLoopFreshBlk(pfx, "_u", 0n, vt, mapPut(taken, t0, true));
      const i0 = xaAirMkInst([[t0, "i64"]], "l.val.bits", [a], null, null, null);
      const i1 = xaAirMkInst([[t1, "i64"]], "l.sar", [[sym("var"), t0], [sym("imm-i"), 3n]], null, null, null);
      return [[sym("var"), t1], cons(i1, cons(i0, exAcc)), mapPut(mapPut(taken, t0, true), t1, true)];
    }
  } else {
    const t0 = xaAirOptLoopFreshBlk(pfx, "_b", 0n, vt, taken);
    const t1 = xaAirOptLoopFreshBlk(pfx, "_u", 0n, vt, mapPut(taken, t0, true));
    const i0 = xaAirMkInst([[t0, "i64"]], "l.val.bits", [a], null, null, null);
    const i1 = xaAirMkInst([[t1, "i64"]], "l.sar", [[sym("var"), t0], [sym("imm-i"), 3n]], null, null, null);
    return [[sym("var"), t1], cons(i1, cons(i0, exAcc)), mapPut(mapPut(taken, t0, true), t1, true)];
  }
}

// local
function xaAirR1LhRepNth(xs: unknown, i: bigint, ti: bigint, nv: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirR1LhRepNth(tail(xs), al_wrap((i + 1n)), ti, nv, cons(((i === ti) ? nv : head(xs)), acc));
  }
}

/** Rewrite every `blk-ref` to `hnm` for unboxed slot map `rmap` (`pi -> rnm`, `pmap`: `pnm -> rnm`). */
// local
function xaAirR1LhUnboxBargs(bargs: unknown, i: bigint, rmap: unknown, pmap: unknown, defM: unknown, pfx: unknown, vt: unknown, taken: unknown, exAcc: unknown, bAcc: unknown): unknown {
  if ((bargs === null)) {
    return [reverse(bAcc), exAcc, taken];
  } else {
    const a = head(bargs);
    if (rmap.has(i)) {
      const aRaw = (
        (al_eq(xaAirVOpTag(a), sym("var")) && pmap.has(xaAirVOpArg1(a)))
          ? [[sym("var"), (pmap.get(xaAirVOpArg1(a)) ?? null)], exAcc, taken]
          : xaAirR1LhUnboxArg(a, "", "", defM, (pfx + "_" + numberToString(i)), vt, taken, exAcc)
      );
      return xaAirR1LhUnboxBargs(tail(bargs), al_wrap((i + 1n)), rmap, pmap, defM, pfx, vt, nth(2n, aRaw), nth(1n, aRaw), cons(nth(0n, aRaw), bAcc));
    } else {
      return xaAirR1LhUnboxBargs(tail(bargs), al_wrap((i + 1n)), rmap, pmap, defM, pfx, vt, taken, exAcc, cons(a, bAcc));
    }
  }
}

/** Rewrite `tas` for `hnm`, splitting conditional `br` arms that need unboxing `ex` into edge blocks off hot loop headers. */
// local
function xaAirR1LhRwTasG(tas: unknown, hnm: unknown, rmap: unknown, pmap: unknown, defM: unknown, pfx: unknown, ei: bigint, isBr: unknown, vt: unknown, taken: unknown, blkidx: unknown, tb: unknown, nid: bigint, exAcc: unknown, tAcc: unknown, ebAcc: unknown): unknown {
  if ((tas === null)) {
    return [reverse(tAcc), exAcc, taken, tb, nid, ebAcc];
  } else {
    const a = head(tas);
    if ((al_eq(xaAirVOpTag(a), sym("blk-ref")) && al_equal(xaAirVOpArg1(a), hnm))) {
      const r = xaAirR1LhUnboxBargs(xaAirVOpArg2(a), 0n, rmap, pmap, defM, (pfx + numberToString(ei)), vt, taken, (al_truthy(isBr) ? null : exAcc), null);
      const nb = [sym("blk-ref"), hnm, nth(0n, r)];
      const rex = nth(1n, r);
      if ((al_truthy(isBr) && pairp(rex))) {
        const enm = xaAirOptLoopFreshBlk((pfx + "e"), "", ei, blkidx, tb);
        const eb = xaAirMkBlk(
          nid,
          enm,
          null,
          xaAirListToVec(reverse(rex)),
          xaAirMkTerm("jump", [nb], null, null),
          null
        );
        return xaAirR1LhRwTasG(tail(tas), hnm, rmap, pmap, defM, pfx, al_wrap((ei + 1n)), isBr, vt, nth(2n, r), blkidx, mapPut(tb, enm, true), al_wrap((nid + 1n)), exAcc, cons([sym("blk-ref"), enm, null], tAcc), cons(eb, ebAcc));
      } else {
        return xaAirR1LhRwTasG(tail(tas), hnm, rmap, pmap, defM, pfx, al_wrap((ei + 1n)), isBr, vt, nth(2n, r), blkidx, tb, nid, (al_truthy(isBr) ? exAcc : rex), cons(nb, tAcc), ebAcc);
      }
    } else {
      return xaAirR1LhRwTasG(tail(tas), hnm, rmap, pmap, defM, pfx, al_wrap((ei + 1n)), isBr, vt, taken, blkidx, tb, nid, exAcc, cons(a, tAcc), ebAcc);
    }
  }
}

// local
function xaAirR1LhRwInstsG(insts: readonly unknown[], i: bigint, n: bigint, pmap: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const rnm = (
      (al_equal(op, "l.val.bits") &&
        (xaListLen(as) === 1n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))
        ? (pmap.get(xaAirVOpArg1(nth(0n, as))) ?? null)
        : null
    );
    const nins = (
      (rnm === null)
        ? ins
        : xaAirMkInst(
          xaAirInstDsts(ins),
          "l.shl",
          [[sym("var"), rnm], [sym("imm-i"), 3n]],
          null,
          xaAirInstSrc(ins),
          null
        )
    );
    return xaAirR1LhRwInstsG(insts, al_wrap((i + 1n)), n, pmap, cons(nins, acc));
  }
}

// local
function xaAirR1LhRepPs(ps: unknown, i: bigint, rmap: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const rnm = (rmap.get(i) ?? null);
    return xaAirR1LhRepPs(tail(ps), al_wrap((i + 1n)), rmap, cons(((rnm === null) ? head(ps) : [rnm, "i64"]), acc));
  }
}

// local
function xaAirR1LhApplyG(blocks: readonly unknown[], b: bigint, nb: bigint, hid: bigint, hnm: unknown, rmap: unknown, pmap: unknown, defM: unknown, vt: unknown, taken: unknown, blkidx: unknown, tb: unknown, nid: bigint, acc: unknown, ebAcc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(xaAppendFast(reverse(acc), reverse(ebAcc)));
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const tm0 = xaAirBlkTerm(blk);
    const isBr = (al_bool((!(tm0 === null))) && al_equal(al_str(xaAirTermOp(tm0)), "br"));
    const ps1 = ((b === hid) ? xaAirR1LhRepPs(xaAirBlkParams(blk), 0n, rmap, null) : xaAirBlkParams(blk));
    const il0 = xaAirR1LhRwInstsG(insts, 0n, al_len(insts), pmap, null);
    const tr = (
      (tm0 === null)
        ? [null, null, taken, tb, nid, ebAcc]
        : xaAirR1LhRwTasG(xaAirTermArgs(tm0), hnm, rmap, pmap, defM, ("_r1u_" + numberToString(b) + "_"), 0n, isBr, vt, taken, blkidx, tb, nid, null, null, ebAcc)
    );
    const tm1 = (
      (tm0 === null)
        ? null
        : xaAirMkTerm(xaAirTermOp(tm0), nth(0n, tr), xaAirTermSrc(tm0), xaAirTermAttrs(tm0))
    );
    const ex = reverse(nth(1n, tr));
    const i1 = xaAirListToVec(((ex === null) ? il0 : xaAppendFast(il0, ex)));
    const nblk = xaAirMkBlk(b, xaAirBlkName(blk), ps1, i1, tm1, xaAirBlkAttrs(blk));
    return xaAirR1LhApplyG(blocks, al_wrap((b + 1n)), nb, hid, hnm, rmap, pmap, defM, vt, nth(2n, tr), blkidx, nth(3n, tr), nth(4n, tr), cons(nblk, acc), nth(5n, tr));
  }
}

/** Collect candidate `val (fix)` param slots of `H` that only use `l.val.bits` or pass into other `fix` slots of `H`. */
// local
function xaAirR1LhFixSlots(ps: unknown, pi: bigint, vt: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const p = head(ps);
    const pnm = xaAirVDstName(p);
    const pty = al_str(xaAirVDstType(p));
    const pfs = xaAirVValFacts(pnm, vt);
    return xaAirR1LhFixSlots(tail(ps), al_wrap((pi + 1n)), vt, ((al_equal(pty, "val") && al_truthy(xaAirOptTagsHasP(pfs, "fix"))) ? mapPut(m, pi, pnm) : m));
  }
}

/** Filter `cand-m` (`pi -> pnm`) to the largest closed set where every `p in cand-m` only passes into slots in `cand-m`. */
// local
function xaAirR1LhPruneOne(blocks: readonly unknown[], nb: bigint, hnm: unknown, ks: unknown, candM: unknown, ncand: unknown, chg: unknown): unknown {
  if ((ks === null)) {
    return cons(ncand, chg);
  } else {
    const pi = head(ks);
    const pnm = (candM.get(pi) ?? null);
    const chk = xaAirR1LhCheckP(blocks, 0n, nb, pnm, hnm, candM, new Map());
    if ((al_truthy(head(chk)) && (al_len(tail(chk)) > 0n))) {
      return xaAirR1LhPruneOne(blocks, nb, hnm, tail(ks), candM, mapPut(ncand, pi, pnm), chg);
    } else {
      return xaAirR1LhPruneOne(blocks, nb, hnm, tail(ks), candM, ncand, true);
    }
  }
}

/** Fail closed (return empty map) if closure does not reach fixpoint within fuel. */
// local
function xaAirR1LhClose(blocks: readonly unknown[], nb: bigint, hnm: unknown, candM: unknown, fuel: bigint): unknown {
  if ((al_len(candM) === 0n)) {
    return candM;
  } else if ((fuel <= 0n)) {
    return new Map();
  } else {
    const r = xaAirR1LhPruneOne(blocks, nb, hnm, mapKeys(candM), candM, new Map(), null);
    if ((!al_truthy(tail(r)))) {
      return head(r);
    } else {
      return xaAirR1LhClose(blocks, nb, hnm, head(r), al_wrap((fuel - 1n)));
    }
  }
}

/** Check whether candidate group `cand-m` is closed and profitable (requires `(car chk)` for every candidate). */
// local
function xaAirR1LhGroupProf(blocks: readonly unknown[], nb: bigint, hnm: unknown, ks: unknown, candM: unknown, edges: unknown, defM: unknown, totGain: bigint, okAll: boolean): unknown {
  if (((ks === null) || (!al_truthy(okAll)))) {
    return (al_truthy(okAll) ? al_bool((totGain >= 1n)) : null);
  } else {
    const pi = head(ks);
    const pnm = (candM.get(pi) ?? null);
    const chk = xaAirR1LhCheckP(blocks, 0n, nb, pnm, hnm, candM, new Map());
    const bu = xaAirR1LhBuseBlks(blocks, 0n, nb, tail(chk), 0n, 0n);
    const sc = head(bu);
    const bc = tail(bu);
    const es = xaAirR1LhEdgesScore(edges, pi, pnm, defM, 0n, 0n);
    const gain = al_wrap((sc + head(es)));
    const pOk = (
      al_truthy(head(chk))
        ? (
          al_bool((sc >= 1n)) &&
          (al_bool((bc <= 1n)) || (al_bool((bc <= 3n)) && al_bool((head(es) >= 2n))))
        )
        : null
    );
    return xaAirR1LhGroupProf(blocks, nb, hnm, tail(ks), candM, edges, defM, al_wrap((totGain + gain)), (al_truthy(okAll) ? pOk : null));
  }
}

// local
function xaAirR1LhBuildRmaps(ks: unknown, candM: unknown, vt: unknown, taken: unknown, rmap: unknown, pmap: unknown): unknown {
  if ((ks === null)) {
    return cons(rmap, pmap);
  } else {
    const pi = head(ks);
    const pnm = (candM.get(pi) ?? null);
    const rnm = xaAirOptLoopFreshBlk((pnm + "_raw"), "", pi, vt, taken);
    return xaAirR1LhBuildRmaps(tail(ks), candM, vt, mapPut(taken, rnm, true), mapPut(rmap, pi, rnm), mapPut(pmap, pnm, rnm));
  }
}

// local
function xaAirR1LhScan(blocks: readonly unknown[], b: bigint, nb: bigint, inM: unknown, defM: unknown, vt: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const ps = xaAirBlkParams(blk);
    const es = (inM.get(b) ?? null);
    if (((b === 0n) ||
      (ps === null) ||
      (es === null) ||
      al_eq(es, sym("sw")) ||
      (!(al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "loop-header")))))) {
      return xaAirR1LhScan(blocks, al_wrap((b + 1n)), nb, inM, defM, vt);
    } else {
      const hnm = xaAirBlkName(blk);
      const c0 = xaAirR1LhFixSlots(ps, 0n, vt, new Map());
      const cm = xaAirR1LhClose(blocks, nb, hnm, c0, al_wrap((al_len(c0) + 1n)));
      if (((al_len(cm) > 0n) &&
        al_truthy(xaAirR1LhGroupProf(blocks, nb, hnm, mapKeys(cm), cm, es, defM, 0n, true)))) {
        const rm = xaAirR1LhBuildRmaps(mapKeys(cm), cm, vt, new Map(), new Map(), new Map());
        return [b, hnm, head(rm), tail(rm)];
      } else {
        return xaAirR1LhScan(blocks, al_wrap((b + 1n)), nb, inM, defM, vt);
      }
    }
  }
}

// local
function xaAirR1LhLoop(fn: unknown, rounds: bigint): unknown {
  if ((rounds <= 0n)) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const blkidx = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    const inM = xaAirR1CollectIn(blocks, 0n, nb, blkidx, new Map());
    const defM = xaAirR1DefmBlks(blocks, 0n, nb, new Map());
    const hit = xaAirR1LhScan(blocks, 1n, nb, inM, defM, vt);
    if ((hit === null)) {
      return fn;
    } else {
      const nfn = xaAirOptRebuildFn(
        fn,
        xaAirR1LhApplyG(blocks, 0n, nb, nth(0n, hit), nth(1n, hit), nth(2n, hit), nth(3n, hit), defM, vt, new Map(), blkidx, new Map(), nb, null, null)
      );
      return xaAirR1LhLoop(nfn, al_wrap((rounds - 1n)));
    }
  }
}

/** Public entry: Unbox profitable `loop-header` `(p val (fix))` param groups into raw `i64` (`l.val.bits p -> l.shl p_raw 3`). */
export function xaAirOptR1UnboxLhFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR1LhLoop(fn, 4n);
  }
}

/** === R1-E: LCA-dominator pure non-val-arg branch sinking (`xa-air-opt-r1-sink-br-fn`, sinks `l.shl/add/sub/and/fix.word` to use LCA) === */
// local
function xaAirR1Lca2(a: bigint, b: bigint, idom: unknown, nb: bigint): bigint {
  if ((a === b)) {
    return a;
  } else if (al_truthy(xaAirR1DomP(a, b, idom, nb))) {
    return a;
  } else if (al_truthy(xaAirR1DomP(b, a, idom, nb))) {
    return b;
  } else if ((a <= 0n)) {
    return 0n;
  } else {
    const p = (idom.get(a) ?? null);
    if (((p === null) || (p === a))) {
      return 0n;
    } else {
      return xaAirR1Lca2(p, b, idom, nb);
    }
  }
}

/** True when no block strictly below `top` up to and including `cur` carries `loop-header`. */
// local
function xaAirR1NoLhPathP(cur: bigint, top: bigint, idom: unknown, lhM: unknown, fuel: bigint): unknown {
  if ((cur === top)) {
    return true;
  } else if (((fuel <= 0n) || (cur <= 0n) || lhM.has(cur))) {
    return null;
  } else {
    const p = (idom.get(cur) ?? null);
    if (((p === null) || (p === cur))) {
      return null;
    } else {
      return xaAirR1NoLhPathP(p, top, idom, lhM, al_wrap((fuel - 1n)));
    }
  }
}

// local
function xaAirR1LcaMark(v: unknown, b: bigint, lm: unknown, idom: unknown, nb: bigint): unknown {
  const cur = (lm.get(v) ?? null);
  return mapPut(lm, v, ((cur === null) ? b : xaAirR1Lca2(cur, b, idom, nb)));
}

// local
function xaAirR1LcaBargs(as: unknown, b: bigint, lm: unknown, idom: unknown, nb: bigint): unknown {
  if ((as === null)) {
    return lm;
  } else {
    const a = head(as);
    return xaAirR1LcaBargs(tail(as), b, (al_eq(xaAirVOpTag(a), sym("var")) ? xaAirR1LcaMark(xaAirVOpArg1(a), b, lm, idom, nb) : lm), idom, nb);
  }
}

// local
function xaAirR1LcaOps(as: unknown, b: bigint, lm: unknown, idom: unknown, nb: bigint): unknown {
  if ((as === null)) {
    return lm;
  } else {
    const a = head(as);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("var"))) {
      return xaAirR1LcaOps(tail(as), b, xaAirR1LcaMark(xaAirVOpArg1(a), b, lm, idom, nb), idom, nb);
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR1LcaOps(tail(as), b, xaAirR1LcaBargs(xaAirVOpArg2(a), b, lm, idom, nb), idom, nb);
    } else if (al_eq(tg, sym("sw-arm"))) {
      const br = xaAirVOpArg2(a);
      return xaAirR1LcaOps(tail(as), b, (
        al_eq(xaAirVOpTag(br), sym("blk-ref"))
          ? xaAirR1LcaBargs(xaAirVOpArg2(br), b, lm, idom, nb)
          : lm
      ), idom, nb);
    } else {
      return xaAirR1LcaOps(tail(as), b, lm, idom, nb);
    }
  }
}

// local
function xaAirR1LcaInsts(insts: readonly unknown[], i: bigint, n: bigint, b: bigint, lm: unknown, idom: unknown, nb: bigint): unknown {
  if ((i >= n)) {
    return lm;
  } else {
    return xaAirR1LcaInsts(insts, al_wrap((i + 1n)), n, b, xaAirR1LcaOps(xaAirInstArgs(al_vec_ref(insts, i)), b, lm, idom, nb), idom, nb);
  }
}

// local
function xaAirR1LcaBlks(blocks: readonly unknown[], b: bigint, nb: bigint, lm: unknown, idom: unknown): unknown {
  if ((b >= nb)) {
    return lm;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const lm1 = xaAirR1LcaInsts(insts, 0n, al_len(insts), b, lm, idom, nb);
    const lm2 = ((tm === null) ? lm1 : xaAirR1LcaOps(xaAirTermArgs(tm), b, lm1, idom, nb));
    return xaAirR1LcaBlks(blocks, al_wrap((b + 1n)), nb, lm2, idom);
  }
}

// local
function xaAirR1LhSet(blocks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const isLh = xaAirOptLicmTagP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "loop-header");
    return xaAirR1LhSet(blocks, al_wrap((b + 1n)), nb, (al_truthy(isLh) ? mapPut(m, b, true) : m));
  }
}

/** True when an inst in `tb` (`insts[i..n)`) reads `dset` and is itself a sink candidate with use LCA outside `tb`. */
// local
function xaAirR1SbrUserMovesP(insts: readonly unknown[], i: bigint, n: bigint, tb: bigint, dset: unknown, lm: unknown, vt: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const l = ((pairp(ds) && (tail(ds) === null)) ? (lm.get(xaAirVDstName(head(ds))) ?? null) : null);
    if (((!(l === null)) &&
      (!(l === tb)) &&
      al_truthy(xaAirSbbOpsUsesAnyP(as, dset)) &&
      al_truthy(xaAirR1PureSinkOpP(al_str(xaAirInstOp(ins)))) &&
      al_truthy(xaAirR1NoValArgsP(as, vt)))) {
      return true;
    } else {
      return xaAirR1SbrUserMovesP(insts, al_wrap((i + 1n)), n, tb, dset, lm, vt);
    }
  }
}

/** Also allow cloning `(l.shl x (i 3))` out of loop-header `B` when used solely in 2 strictly-dominated non-header blocks. */
// local
function xaAirR1SbrScan(blocks: readonly unknown[], insts: readonly unknown[], i: bigint, b: bigint, lm: unknown, um: unknown, idom: unknown, lhM: unknown, vt: unknown, rawM: unknown, nb: bigint, taken: unknown, sinkM: unknown, csubM: unknown, sunkFrom: unknown, kept: unknown, chg: unknown): unknown {
  if ((i < 0n)) {
    return [xaAirListToVec(kept), taken, sinkM, csubM, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const op = al_str(xaAirInstOp(ins));
    const dn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    const lca = ((dn === null) ? null : (lm.get(dn) ?? null));
    const can = (
      (!(dn === null))
        ? (
          (!csubM.has(b))
            ? (
              al_truthy(xaAirR1PureSinkOpP(op))
                ? (
                  al_truthy(xaAirR1NoValArgsP(xaAirInstArgs(ins), vt))
                    ? al_bool((!(al_truthy(xaAirR3sdOpsInP(xaAirInstArgs(ins), rawM)))))
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    if ((al_truthy(can) &&
      (!(lca === null)) &&
      (!(lca === b)) &&
      (!csubM.has(lca)) &&
      al_truthy(xaAirR1DomP(b, lca, idom, nb)) &&
      al_truthy(xaAirR1NoLhPathP(lca, b, idom, lhM, nb)) &&
      (!(al_truthy(xaAirR1BlkPinnedUsesP(blocks, lca, dn)))))) {
      return xaAirR1SbrScan(blocks, insts, al_wrap((i - 1n)), b, lm, um, idom, lhM, vt, rawM, nb, taken, mapPut(sinkM, lca, cons(ins, (sinkM.get(lca) ?? null))), csubM, sunkFrom, kept, true);
    } else if ((al_truthy(can) &&
      lhM.has(b) &&
      al_equal(op, "l.shl") &&
      al_truthy((() => {
        const us = (um.get(dn) ?? null);
        return (
          pairp(us)
            ? (
              (!(al_eq(us, sym("many"))))
                ? (
                  pairp(tail(us))
                    ? (
                      (tail(tail(us)) === null)
                        ? (
                          (!(head(us) === b))
                            ? (
                              (!(head(tail(us)) === b))
                                ? (
                                  (!sunkFrom.has(head(us)))
                                    ? (
                                      (!sunkFrom.has(head(tail(us))))
                                        ? (
                                          (!sinkM.has(head(us)))
                                            ? (
                                              (!sinkM.has(head(tail(us))))
                                                ? (
                                                  (!csubM.has(head(us)))
                                                    ? (
                                                      (!csubM.has(head(tail(us))))
                                                        ? (
                                                          al_truthy(xaAirR1DomP(b, head(us), idom, nb))
                                                            ? (
                                                              al_truthy(xaAirR1DomP(b, head(tail(us)), idom, nb))
                                                                ? (
                                                                  al_truthy(xaAirR1NoLhPathP(head(us), b, idom, lhM, nb))
                                                                    ? (
                                                                      al_truthy(xaAirR1NoLhPathP(head(tail(us)), b, idom, lhM, nb))
                                                                        ? (
                                                                          (!(al_truthy(xaAirR1BlkPinnedUsesP(blocks, head(us), dn))))
                                                                            ? (
                                                                              (!(al_truthy(xaAirR1BlkPinnedUsesP(blocks, head(tail(us)), dn))))
                                                                                ? (() => {
                                                                                  const ti = xaAirBlkInsts(al_vec_ref(blocks, head(tail(us))));
                                                                                  return al_bool((!(al_truthy(xaAirR1SbrUserMovesP(ti, 0n, al_len(ti), head(tail(us)), mapPut(new Map(), dn, true), lm, vt)))));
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
      })()))) {
      const us = (um.get(dn) ?? null);
      const t0 = head(us);
      const t1 = head(tail(us));
      const dn2 = xaAirOptLoopFreshBlk(("_r1h_" + dn + "_"), "", t1, vt, taken);
      const ins2 = xaAirMkInst(
        [[dn2, xaAirVDstType(head(ds))]],
        op,
        xaAirInstArgs(ins),
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      const sm1 = mapPut(sinkM, t0, cons(ins, (sinkM.get(t0) ?? null)));
      const sm2 = mapPut(sm1, t1, cons(ins2, (sm1.get(t1) ?? null)));
      const cs1 = mapPut(csubM, t1, mapPut((csubM.has(t1) ? (csubM.get(t1) ?? null) : new Map()), dn, [sym("var"), dn2]));
      return xaAirR1SbrScan(blocks, insts, al_wrap((i - 1n)), b, lm, um, idom, lhM, vt, rawM, nb, mapPut(taken, dn2, true), sm2, cs1, sunkFrom, kept, true);
    } else {
      return xaAirR1SbrScan(blocks, insts, al_wrap((i - 1n)), b, lm, um, idom, lhM, vt, rawM, nb, taken, sinkM, csubM, sunkFrom, cons(ins, kept), chg);
    }
  }
}

// local
function xaAirR1SbrBlks(blocks: readonly unknown[], rrpo: unknown, nb: bigint, lm: unknown, um: unknown, idom: unknown, lhM: unknown, vt: unknown, rawM: unknown, taken: unknown, sinkM: unknown, csubM: unknown, sunkFrom: unknown, edits: unknown, chg: unknown): unknown {
  if ((rrpo === null)) {
    return [edits, sinkM, csubM, chg];
  } else {
    const b = head(rrpo);
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirR1SbrScan(blocks, insts, al_wrap((al_len(insts) - 1n)), b, lm, um, idom, lhM, vt, rawM, nb, taken, sinkM, csubM, sunkFrom, null, null);
    const bchg = nth(4n, r);
    const ed1 = (
      al_truthy(bchg)
        ? mapPut(edits, b, xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          nth(0n, r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        ))
        : edits
    );
    return xaAirR1SbrBlks(blocks, tail(rrpo), nb, lm, um, idom, lhM, vt, rawM, nth(1n, r), nth(2n, r), nth(3n, r), (al_truthy(bchg) ? mapPut(sunkFrom, b, true) : sunkFrom), ed1, (al_truthy(chg) ? chg : bchg));
  }
}

// local
function xaAirOptR1SinkBrOnce(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  const vt = xaAirFnValtbl(fn);
  if ((nb < 3n)) {
    return fn;
  } else {
    const pri = xaAirOptBlksPri(blocks, blkidx);
    const rpo = nth(1n, pri);
    const idom = nth(2n, pri);
    if ((!(xaListLen(rpo) === nb))) {
      return fn;
    } else {
      const lhM = xaAirR1LhSet(blocks, 0n, nb, new Map());
      const lm = xaAirR1LcaBlks(blocks, 0n, nb, new Map(), idom);
      const um = xaAirR1UsesBlks(blocks, 0n, nb, new Map());
      const rawM = xaAirR3sdRawBlks(rpo, blocks, vt, new Map());
      const r = xaAirR1SbrBlks(blocks, reverse(rpo), nb, lm, um, idom, lhM, vt, rawM, new Map(), new Map(), new Map(), new Map(), new Map(), null);
      if ((!(al_truthy(nth(3n, r))))) {
        return fn;
      } else {
        return xaAirOptRebuildFn(fn, xaAirR1SinkApply(blocks, 0n, nb, nth(0n, r), nth(1n, r), nth(2n, r), null));
      }
    }
  }
}

/**
 * === R1-F: Exact `l.ult`-guarded `(l.sar (l.add (l.shl x 3) (i 8*K)) 3) -> (l.add x (i K))` for `sw(x)<=61, 1<=K<=16, lim<2^56` ===
 * True when `v` is proven in `[0, 2^56)` (directly in `len-m` or saturating `l.select (l.uge ln rhs) (l.sub ln rhs) 0`).
 */
// local
function xaAirR1Lim56P(v: unknown, lenM: unknown, defM: unknown): unknown {
  return (
    lenM.has(v)
      ? true
      : (() => {
        const ins = (defM.get(v) ?? null);
        if (((ins === null) || (!(al_equal(al_str(xaAirInstOp(ins)), "l.select"))))) {
          return null;
        } else {
          const as = xaAirInstArgs(ins);
          return (
            (xaListLen(as) === 3n)
              ? (
                al_eq(xaAirVOpTag(nth(0n, as)), sym("var"))
                  ? (
                    al_eq(xaAirVOpTag(nth(1n, as)), sym("var"))
                      ? (
                        al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i"))
                          ? (
                            al_equal(xaAirVOpArg1(nth(2n, as)), 0n)
                              ? (() => {
                                const ci = (defM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
                                const si = (defM.get(xaAirVOpArg1(nth(1n, as))) ?? null);
                                return (
                                  (!(ci === null))
                                    ? (
                                      al_equal(al_str(xaAirInstOp(ci)), "l.uge")
                                        ? (
                                          (!(si === null))
                                            ? (
                                              al_equal(al_str(xaAirInstOp(si)), "l.sub")
                                                ? (() => {
                                                  const cas = xaAirInstArgs(ci);
                                                  const sas = xaAirInstArgs(si);
                                                  return (
                                                    al_bool((xaListLen(cas) === 2n)) &&
                                                    (
                                                      al_bool((xaListLen(sas) === 2n)) &&
                                                      (
                                                        al_eq(xaAirVOpTag(nth(0n, sas)), sym("var")) &&
                                                        (
                                                          al_bool(lenM.has(xaAirVOpArg1(nth(0n, sas)))) &&
                                                          (al_equal(nth(0n, cas), nth(0n, sas)) && al_equal(nth(1n, cas), nth(1n, sas)))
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
      })()
  );
}

/** True when `b` only uses `dn` safely (dominated by `safe-m` or only in `l.ult dn lim56` / wrap-len check + true-arm pass). */
// local
function xaAirR1UaBlkOkP(blocks: readonly unknown[], nb: bigint, blk: readonly unknown[], b: bigint, dn: unknown, safeM: unknown, lenM: unknown, defM: unknown): unknown {
  if (safeM.has(b)) {
    return true;
  } else {
    const insts = xaAirBlkInsts(blk);
    const n = al_len(insts);
    const tm = xaAirBlkTerm(blk);
    const okI = xaAirR1UaInstsOkP(blocks, nb, b, insts, 0n, n, tm, dn, lenM, defM);
    if ((!al_truthy(okI))) {
      return null;
    } else if (((tm === null) ||
      (!(al_truthy(xaAirSbbOpsUsesAnyP(xaAirTermArgs(tm), mapPut(new Map(), dn, true))))))) {
      return true;
    } else {
      const tas = xaAirTermArgs(tm);
      return (
        al_equal(al_str(xaAirTermOp(tm)), "br")
          ? (
            (xaListLen(tas) === 3n)
              ? (
                al_eq(xaAirVOpTag(nth(0n, tas)), sym("var"))
                  ? (
                    al_truthy((() => {
                      const ci = (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null);
                      return (
                        (!(ci === null))
                          ? (
                            al_equal(al_str(xaAirInstOp(ci)), "l.ult")
                              ? (
                                (xaListLen(xaAirInstArgs(ci)) === 2n)
                                  ? (
                                    al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(ci))), sym("var"))
                                      ? (
                                        al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(ci))), dn)
                                          ? (
                                            al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(ci))), sym("var"))
                                              ? xaAirR1Lim56P(xaAirVOpArg1(nth(1n, xaAirInstArgs(ci))), lenM, defM)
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
                    })())
                      ? al_bool((!(al_truthy(xaAirSbbOpsUsesAnyP([nth(2n, tas)], mapPut(new Map(), dn, true))))))
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
    }
  }
}

// local
function xaAirR1UaInstsOkP(blocks: readonly unknown[], nb: bigint, b: bigint, insts: readonly unknown[], i: bigint, n: bigint, tm: unknown, dn: unknown, lenM: unknown, defM: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const as = xaAirInstArgs(ins);
    if ((!(al_truthy(xaAirSbbOpsUsesAnyP(as, mapPut(new Map(), dn, true)))))) {
      return xaAirR1UaInstsOkP(blocks, nb, b, insts, al_wrap((i + 1n)), n, tm, dn, lenM, defM);
    } else {
      const op = al_str(xaAirInstOp(ins));
      const ds = xaAirInstDsts(ins);
      if ((al_equal(op, "l.ult") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, as)), dn) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        al_truthy(xaAirR1Lim56P(xaAirVOpArg1(nth(1n, as)), lenM, defM)))) {
        return xaAirR1UaInstsOkP(blocks, nb, b, insts, al_wrap((i + 1n)), n, tm, dn, lenM, defM);
      } else if (((i === 0n) &&
        (n === 2n) &&
        (!(tm === null)) &&
        al_equal(al_str(xaAirTermOp(tm)), "br") &&
        al_equal(op, "l.add") &&
        pairp(ds) &&
        (tail(ds) === null) &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, as)), dn) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        lenM.has(xaAirVOpArg1(nth(1n, as))) &&
        al_truthy((() => {
          const ad = xaAirVDstName(head(ds));
          const ln = xaAirVOpArg1(nth(1n, as));
          const nx = al_vec_ref(insts, 1n);
          const nds = xaAirInstDsts(nx);
          const nas = xaAirInstArgs(nx);
          const tas = xaAirTermArgs(tm);
          return (
            al_equal(al_str(xaAirInstOp(nx)), "l.ult")
              ? (
                pairp(nds)
                  ? (
                    (tail(nds) === null)
                      ? (
                        (xaListLen(nas) === 2n)
                          ? (
                            al_eq(xaAirVOpTag(nth(0n, nas)), sym("var"))
                              ? (
                                al_equal(xaAirVOpArg1(nth(0n, nas)), ad)
                                  ? (
                                    al_eq(xaAirVOpTag(nth(1n, nas)), sym("var"))
                                      ? (
                                        al_equal(xaAirVOpArg1(nth(1n, nas)), ln)
                                          ? (
                                            (xaListLen(tas) === 3n)
                                              ? (
                                                al_eq(xaAirVOpTag(nth(0n, tas)), sym("var"))
                                                  ? (
                                                    al_equal(xaAirVOpArg1(nth(0n, tas)), xaAirVDstName(head(nds)))
                                                      ? (
                                                        (!(al_truthy(xaAirSbbOpsUsesAnyP([nth(2n, tas)], mapPut(new Map(), ad, true)))))
                                                          ? xaAirSbbNoEscapeP(blocks, 0n, nb, mapPut(new Map(), b, true), mapPut(new Map(), ad, true))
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
        })()))) {
        return xaAirR1UaInstsOkP(blocks, nb, b, insts, al_wrap((i + 1n)), n, tm, dn, lenM, defM);
      } else {
        return null;
      }
    }
  }
}

/** Mark all blocks strictly dominated by a single-pred true-arm of `(br (l.ult dn lim56) T F)`. */
// local
function xaAirR1UaSafeBlks(blocks: readonly unknown[], b: bigint, nb: bigint, tb: bigint, idom: unknown, sm: unknown): unknown {
  if ((b >= nb)) {
    return sm;
  } else {
    return xaAirR1UaSafeBlks(blocks, al_wrap((b + 1n)), nb, tb, idom, (al_truthy(xaAirR1DomP(tb, b, idom, nb)) ? mapPut(sm, b, true) : sm));
  }
}

// local
function xaAirR1UaAllOkP(blocks: readonly unknown[], b: bigint, nb: bigint, dn: unknown, safeM: unknown, lenM: unknown, defM: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else if ((!(al_truthy(xaAirR1UaBlkOkP(blocks, nb, al_vec_ref(blocks, b), b, dn, safeM, lenM, defM))))) {
    return null;
  } else {
    return xaAirR1UaAllOkP(blocks, al_wrap((b + 1n)), nb, dn, safeM, lenM, defM);
  }
}

/** Scan `b` for `dn = (l.sar (l.add (l.shl x 3) (i 8*K)) 3)` with `sw(x)<=61, 1<=K<=16` ending in `(br (l.ult dn lim56) T F)`. */
// local
function xaAirR1UaRwBlk(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, predCnt: unknown, idom: unknown, lenM: unknown, defM: unknown, swM: unknown): unknown {
  const blk = al_vec_ref(blocks, b);
  const insts = xaAirBlkInsts(blk);
  const n = al_len(insts);
  const tm = xaAirBlkTerm(blk);
  if (((n < 2n) || (tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
    return null;
  } else {
    const last = al_vec_ref(insts, al_wrap((n - 1n)));
    const ld = xaAirInstDsts(last);
    const la = xaAirInstArgs(last);
    const tas = xaAirTermArgs(tm);
    const okT = (
      al_equal(al_str(xaAirInstOp(last)), "l.ult")
        ? (
          pairp(ld)
            ? (
              (tail(ld) === null)
                ? (
                  (xaListLen(la) === 2n)
                    ? (
                      al_eq(xaAirVOpTag(nth(0n, la)), sym("var"))
                        ? (
                          al_eq(xaAirVOpTag(nth(1n, la)), sym("var"))
                            ? (
                              al_truthy(xaAirR1Lim56P(xaAirVOpArg1(nth(1n, la)), lenM, defM))
                                ? (
                                  al_bool((xaListLen(tas) === 3n)) &&
                                  (
                                    al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
                                    (
                                      al_equal(xaAirVOpArg1(nth(0n, tas)), xaAirVDstName(head(ld))) &&
                                      al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref"))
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
                )
                : null
            )
            : null
        )
        : null
    );
    if ((!al_truthy(okT))) {
      return null;
    } else {
      const dn = xaAirVOpArg1(nth(0n, la));
      const si = (defM.get(dn) ?? null);
      const sas = (((!(si === null)) && al_equal(al_str(xaAirInstOp(si)), "l.sar")) ? xaAirInstArgs(si) : null);
      const ai = (
        ((xaListLen(sas) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, sas)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, sas)), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(1n, sas)), 3n))
          ? (defM.get(xaAirVOpArg1(nth(0n, sas))) ?? null)
          : null
      );
      const aas = (((!(ai === null)) && al_equal(al_str(xaAirInstOp(ai)), "l.add")) ? xaAirInstArgs(ai) : null);
      const k8 = (
        ((xaListLen(aas) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, aas)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, aas)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, aas)))))
          ? xaAirVOpArg1(nth(1n, aas))
          : -1n
      );
      const x = (
        ((k8 >= 8n) && (k8 <= 128n) && ((k8 & 7n) === 0n))
          ? xaAirR1Shl3Var(nth(0n, aas), defM, swM)
          : null
      );
      if ((x === null)) {
        return null;
      } else {
        const tid = (blkidx.get(xaAirVOpArg1(nth(1n, tas))) ?? null);
        const sm = (
          ((!(tid === null)) && al_equal((predCnt.get(tid) ?? null), 1n))
            ? xaAirR1UaSafeBlks(blocks, 0n, nb, tid, idom, new Map())
            : new Map()
        );
        if ((!(al_truthy(xaAirR1UaAllOkP(blocks, 0n, nb, dn, sm, lenM, defM))))) {
          return null;
        } else {
          const nins = xaAirMkInst(
            xaAirInstDsts(si),
            "l.add",
            [[sym("var"), x], [sym("imm-i"), (k8 >> 3n)]],
            xaAirInstFacts(si),
            xaAirInstSrc(si),
            xaAirInstAttrs(si)
          );
          const ni = xaAirR1UaRepInsts(insts, 0n, n, dn, nins, null, null);
          if ((!al_truthy(tail(ni)))) {
            return null;
          } else {
            return xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), head(ni), tm, xaAirBlkAttrs(blk));
          }
        }
      }
    }
  }
}

// local
function xaAirR1UaRepInsts(insts: readonly unknown[], i: bigint, n: bigint, dn: unknown, nins: unknown, acc: unknown, hitp: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirListToVec(reverse(acc)), hitp);
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const hit = (pairp(ds) && (al_bool((tail(ds) === null)) && al_equal(xaAirVDstName(head(ds)), dn)));
    return xaAirR1UaRepInsts(insts, al_wrap((i + 1n)), n, dn, nins, cons((al_truthy(hit) ? nins : ins), acc), (al_truthy(hitp) ? hitp : hit));
  }
}

// local
function xaAirR1UaScan(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, predCnt: unknown, idom: unknown, lenM: unknown, defM: unknown, swM: unknown, edits: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(edits, chg);
  } else {
    const nb1 = xaAirR1UaRwBlk(blocks, b, nb, blkidx, predCnt, idom, lenM, defM, swM);
    if ((nb1 === null)) {
      return xaAirR1UaScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, idom, lenM, defM, swM, edits, chg);
    } else {
      return xaAirR1UaScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, idom, lenM, defM, swM, mapPut(edits, b, nb1), true);
    }
  }
}

/** Public entry R1-F: Exact `l.ult`-guarded `(l.sar (l.add (l.shl x 3) (i 8*K)) 3) -> (l.add x (i K))`. */
export function xaAirOptR1UltAddFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const blkidx = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    const lenM = xaAirBpObjlenDefBlk(blocks, 0n, nb, vt, new Map());
    if (((nb < 2n) || (al_len(lenM) === 0n))) {
      return fn;
    } else {
      const pri = xaAirOptBlksPri(blocks, blkidx);
      const idom = nth(2n, pri);
      const defM = xaAirR1DefmBlks(blocks, 0n, nb, new Map());
      const inM = xaAirR1CollectIn(blocks, 0n, nb, blkidx, new Map());
      const p1 = xaAirR1PropBlks(blocks, 0n, nb, new Map(), new Map(), vt);
      const sw1 = xaAirR1PropBparams(blocks, 0n, nb, inM, head(p1));
      const p2 = xaAirR1PropBlks(blocks, 0n, nb, sw1, tail(p1), vt);
      const sw2 = xaAirR1PropBparams(blocks, 0n, nb, inM, head(p2));
      const predCnt = xaAirOptLDpPredCounts(blocks, 0n, nb, blkidx, new Map());
      const r = xaAirR1UaScan(blocks, 0n, nb, blkidx, predCnt, idom, lenM, defM, sw2, new Map(), null);
      if ((!al_truthy(tail(r)))) {
        return fn;
      } else {
        return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, xaAirOptHMergeBlks(blocks, 0n, nb, head(r), null)));
      }
    }
  }
}

/** Public entry R1-E: Sink pure non-val-arg instructions to lowest-common-dominator across non-loop branches (2 rounds). */
export function xaAirOptR1SinkBrFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const f1 = xaAirOptR1SinkBrOnce(fn);
    if (al_eq(f1, fn)) {
      return fn;
    } else {
      return xaAirOptR1SinkBrOnce(f1);
    }
  }
}

/** === R1-G: Multi-use untagged-mirror rewrite (`xa-air-opt-r1-untag-use-fn`, rewrites dominated `l.and/xor v 8*M` to `s=sar v 3`) === */
// local
function xaAirR1UtOkInsts(insts: readonly unknown[], i: bigint, n: bigint, v: unknown, s: unknown, b: bigint, db: bigint, idom: unknown, nb: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const as = xaAirInstArgs(ins);
    if ((!(al_truthy(xaAirSbbOpsUsesAnyP(as, mapPut(new Map(), v, true)))))) {
      return xaAirR1UtOkInsts(insts, al_wrap((i + 1n)), n, v, s, b, db, idom, nb);
    } else {
      const ds = xaAirInstDsts(ins);
      const op = al_str(xaAirInstOp(ins));
      if ((pairp(ds) && (tail(ds) === null) && al_equal(xaAirVDstName(head(ds)), s))) {
        return xaAirR1UtOkInsts(insts, al_wrap((i + 1n)), n, v, s, b, db, idom, nb);
      } else if ((al_equal(op, "l.sar") &&
        pairp(ds) &&
        (tail(ds) === null) &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, as)), v) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, as)), 3n) &&
        (!(b === db)) &&
        al_truthy(xaAirR1DomP(db, b, idom, nb)))) {
        return xaAirR1UtOkInsts(insts, al_wrap((i + 1n)), n, v, s, b, db, idom, nb);
      } else if (((al_equal(op, "l.and") || al_equal(op, "l.xor")) &&
        pairp(ds) &&
        (tail(ds) === null) &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, as)), v) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
        ((xaAirVOpArg1(nth(1n, as)) & 7n) === 0n) &&
        (!(b === db)) &&
        al_truthy(xaAirR1DomP(db, b, idom, nb)))) {
        return xaAirR1UtOkInsts(insts, al_wrap((i + 1n)), n, v, s, b, db, idom, nb);
      } else {
        return null;
      }
    }
  }
}

// local
function xaAirR1UtAllOkP(blocks: readonly unknown[], b: bigint, nb: bigint, v: unknown, s: unknown, db: bigint, idom: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    if ((((!(tm === null)) &&
        al_truthy(xaAirSbbOpsUsesAnyP(xaAirTermArgs(tm), mapPut(new Map(), v, true)))) ||
      (!(al_truthy(xaAirR1UtOkInsts(insts, 0n, al_len(insts), v, s, b, db, idom, nb)))))) {
      return null;
    } else {
      return xaAirR1UtAllOkP(blocks, al_wrap((b + 1n)), nb, v, s, db, idom);
    }
  }
}

/** Find first multi-use `(v, s, db)` where `v` is `l.add`/`l.sub` with `m8(v)`, `sw(v) <= 62`, `s = (l.sar v 3)` in `db`. */
// local
function xaAirR1UtFindInsts(insts: readonly unknown[], i: bigint, n: bigint, b: bigint, blocks: unknown, nb: bigint, defM: unknown, swM: unknown, m8M: unknown, ucnt: unknown, idom: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    if ((!(al_equal(al_str(xaAirInstOp(ins)), "l.sar") &&
      pairp(ds) &&
      (tail(ds) === null) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n)))) {
      return xaAirR1UtFindInsts(insts, al_wrap((i + 1n)), n, b, blocks, nb, defM, swM, m8M, ucnt, idom);
    } else {
      const v = xaAirVOpArg1(nth(0n, as));
      const s = xaAirVDstName(head(ds));
      const vi = (defM.get(v) ?? null);
      const vop = ((vi === null) ? "" : al_str(xaAirInstOp(vi)));
      const sw = (swM.get(v) ?? null);
      if (((al_equal(vop, "l.add") || al_equal(vop, "l.sub")) &&
        m8M.has(v) &&
        (!(sw === null)) &&
        (sw <= 62n) &&
        al_equal((ucnt.get(v) ?? null), 2n) &&
        al_truthy(xaAirR1UtAllOkP(blocks, 0n, nb, v, s, b, idom)))) {
        return [v, s, b];
      } else {
        return xaAirR1UtFindInsts(insts, al_wrap((i + 1n)), n, b, blocks, nb, defM, swM, m8M, ucnt, idom);
      }
    }
  }
}

// local
function xaAirR1UtFindBlks(blocks: readonly unknown[], b: bigint, nb: bigint, defM: unknown, swM: unknown, m8M: unknown, ucnt: unknown, idom: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    const hit = xaAirR1UtFindInsts(insts, 0n, al_len(insts), b, blocks, nb, defM, swM, m8M, ucnt, idom);
    if ((!(hit === null))) {
      return hit;
    } else {
      return xaAirR1UtFindBlks(blocks, al_wrap((b + 1n)), nb, defM, swM, m8M, ucnt, idom);
    }
  }
}

// local
function xaAirR1UtRwInsts(insts: readonly unknown[], i: bigint, n: bigint, b: bigint, db: bigint, v: unknown, s: unknown, vt: unknown, taken: unknown, subM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [xaAirListToVec(reverse(acc)), taken, subM];
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const op = al_str(xaAirInstOp(ins));
    if (((!(b === db)) &&
      al_equal(op, "l.sar") &&
      pairp(ds) &&
      (tail(ds) === null) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), v) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      return xaAirR1UtRwInsts(insts, al_wrap((i + 1n)), n, b, db, v, s, vt, taken, mapPut(subM, xaAirVDstName(head(ds)), [sym("var"), s]), acc);
    } else if (((!(b === db)) &&
      (al_equal(op, "l.and") || al_equal(op, "l.xor")) &&
      pairp(ds) &&
      (tail(ds) === null) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), v) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      ((xaAirVOpArg1(nth(1n, as)) & 7n) === 0n))) {
      const tn = xaAirOptLoopFreshBlk(("_r1ut_" + numberToString(b) + "_"), "", i, vt, taken);
      const i0 = xaAirMkInst(
        [[tn, "i64"]],
        op,
        [[sym("var"), s], [sym("imm-i"), (xaAirVOpArg1(nth(1n, as)) >> 3n)]],
        null,
        null,
        null
      );
      const i1 = xaAirMkInst(
        ds,
        "l.shl",
        [[sym("var"), tn], [sym("imm-i"), 3n]],
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirR1UtRwInsts(insts, al_wrap((i + 1n)), n, b, db, v, s, vt, mapPut(taken, tn, true), subM, cons(i1, cons(i0, acc)));
    } else {
      return xaAirR1UtRwInsts(insts, al_wrap((i + 1n)), n, b, db, v, s, vt, taken, subM, cons(ins, acc));
    }
  }
}

// local
function xaAirR1UtRwBlks(blocks: readonly unknown[], b: bigint, nb: bigint, db: bigint, v: unknown, s: unknown, vt: unknown, taken: unknown, subM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return cons(xaAirListToVec(reverse(acc)), subM);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirR1UtRwInsts(insts, 0n, al_len(insts), b, db, v, s, vt, taken, subM, null);
    const nblk = xaAirMkBlk(
      b,
      xaAirBlkName(blk),
      xaAirBlkParams(blk),
      nth(0n, r),
      xaAirBlkTerm(blk),
      xaAirBlkAttrs(blk)
    );
    return xaAirR1UtRwBlks(blocks, al_wrap((b + 1n)), nb, db, v, s, vt, nth(1n, r), nth(2n, r), cons(nblk, acc));
  }
}

// local
function xaAirR1UtLoop(fn: unknown, rounds: bigint): unknown {
  if ((rounds <= 0n)) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const blkidx = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    if ((nb < 3n)) {
      return fn;
    } else {
      const pri = xaAirOptBlksPri(blocks, blkidx);
      const idom = nth(2n, pri);
      const sc = xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map());
      const inM = xaAirR1CollectIn(blocks, 0n, nb, blkidx, new Map());
      const p1 = xaAirR1PropBlks(blocks, 0n, nb, new Map(), new Map(), vt);
      const sw1 = xaAirR1PropBparams(blocks, 0n, nb, inM, head(p1));
      const p2 = xaAirR1PropBlks(blocks, 0n, nb, sw1, tail(p1), vt);
      const sw2 = xaAirR1PropBparams(blocks, 0n, nb, inM, head(p2));
      const ur = xaAirR1UcntBlks(blocks, 0n, nb, new Map(), new Map());
      const hit = xaAirR1UtFindBlks(blocks, 0n, nb, nth(0n, sc), sw2, tail(p2), head(ur), idom);
      if ((hit === null)) {
        return fn;
      } else {
        const r = xaAirR1UtRwBlks(blocks, 0n, nb, nth(2n, hit), nth(0n, hit), nth(1n, hit), vt, new Map(), new Map(), null);
        const blks1 = head(r);
        const sm = tail(r);
        const blks2 = ((al_len(sm) === 0n) ? blks1 : xaAirOptApplySubstBlks(blks1, 0n, nb, sm, null));
        return xaAirR1UtLoop(xaAirOptRebuildFn(fn, blks2), al_wrap((rounds - 1n)));
      }
    }
  }
}

/** Public entry R1-G: Rewrite dominated `l.and`/`l.xor` uses of a multiple-of-8 `v` to use `s = (l.sar v 3)`. */
export function xaAirOptR1UntagUseFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR1UtLoop(fn, 4n);
  }
}

/**
 * === R1-H: Speculative 2-load window fusion (`xa-air-opt-r1-load2-win-fn`, fuses B1->B2->B3 checks into `x <u max(len-K, 0)`) ===
 * Match `(ld = l.loadx ty m p S D; ex = l.sext/l.zext i64 ld)` at indices `off, off+1` of `insts`.
 */
// local
function xaAirR1L2MatchLd2At(insts: readonly unknown[], off: bigint, pnm: unknown): unknown {
  if ((al_len(insts) < al_wrap((off + 2n)))) {
    return null;
  } else {
    const i0 = al_vec_ref(insts, off);
    const i1 = al_vec_ref(insts, al_wrap((off + 1n)));
    const d0 = xaAirInstDsts(i0);
    const d1 = xaAirInstDsts(i1);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    const op1 = al_str(xaAirInstOp(i1));
    if ((al_equal(al_str(xaAirInstOp(i0)), "l.loadx") &&
      pairp(d0) &&
      (tail(d0) === null) &&
      (xaListLen(a0) === 5n) &&
      al_eq(xaAirVOpTag(nth(1n, a0)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, a0)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(2n, a0)), pnm) &&
      al_eq(xaAirVOpTag(nth(3n, a0)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(3n, a0)))) &&
      al_eq(xaAirVOpTag(nth(4n, a0)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4n, a0)))) &&
      (al_equal(op1, "l.sext") || al_equal(op1, "l.zext")) &&
      pairp(d1) &&
      (tail(d1) === null) &&
      (xaListLen(a1) === 2n) &&
      al_equal(al_str(xaAirVDstType(head(d1))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, a1)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, a1)), xaAirVDstName(head(d0))))) {
      return [
        nth(0n, a0),
        xaAirVOpArg1(nth(1n, a0)),
        xaAirVOpArg1(nth(3n, a0)),
        xaAirVOpArg1(nth(4n, a0)),
        xaAirVDstName(head(d0)),
        xaAirVDstType(head(d0)),
        op1,
        nth(0n, a1),
        xaAirVDstName(head(d1)),
        off
      ];
    } else {
      return null;
    }
  }
}

// local
function xaAirR1L2MatchLd2(insts: readonly unknown[], pnm: unknown): unknown {
  return xaAirR1L2MatchLd2At(insts, 0n, pnm);
}

/** Match `loadx; ext` in `B3` at index `0` or after 1 pure non-`pnm` prefix inst (e.g., sunk `l.shl` at index 0). */
// local
function xaAirR1L2MatchB3(insts: readonly unknown[], pnm: unknown): unknown {
  const m0 = xaAirR1L2MatchLd2At(insts, 0n, pnm);
  if ((!(m0 === null))) {
    return m0;
  } else if (((al_len(insts) >= 3n) &&
    al_truthy(xaAirR1PureSinkOpP(al_str(xaAirInstOp(al_vec_ref(insts, 0n))))) &&
    (!(al_truthy(xaAirSbbOpsUsesAnyP(xaAirInstArgs(al_vec_ref(insts, 0n)), mapPut(new Map(), pnm, true))))))) {
    return xaAirR1L2MatchLd2At(insts, 1n, pnm);
  } else {
    return null;
  }
}

/** Match `B2`: 1 param `(p1 i64)`, 4 insts (`loadx; ext; x2=add x K; c2=ult x2 ln`), `br c2 (B3 x2) F2`. */
// local
function xaAirR1L2MatchB2(blk: unknown, x: unknown, ln: unknown): unknown {
  const ps = xaAirBlkParams(blk);
  const insts = xaAirBlkInsts(blk);
  const tm = xaAirBlkTerm(blk);
  if (((!(xaListLen(ps) === 1n)) ||
    (!(al_equal(al_str(xaAirVDstType(head(ps))), "i64"))) ||
    (!(al_len(insts) === 4n)) ||
    (tm === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
    return null;
  } else {
    const p1 = xaAirVDstName(head(ps));
    const ml = xaAirR1L2MatchLd2(insts, p1);
    const i2 = al_vec_ref(insts, 2n);
    const i3 = al_vec_ref(insts, 3n);
    const d2 = xaAirInstDsts(i2);
    const d3 = xaAirInstDsts(i3);
    const a2 = xaAirInstArgs(i2);
    const a3 = xaAirInstArgs(i3);
    const tas = xaAirTermArgs(tm);
    if (((!(ml === null)) &&
      al_equal(al_str(xaAirInstOp(i2)), "l.add") &&
      pairp(d2) &&
      (tail(d2) === null) &&
      (xaListLen(a2) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, a2)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, a2)), x) &&
      al_eq(xaAirVOpTag(nth(1n, a2)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, a2)))) &&
      (xaAirVOpArg1(nth(1n, a2)) >= 1n) &&
      (xaAirVOpArg1(nth(1n, a2)) <= 8n) &&
      al_equal(al_str(xaAirInstOp(i3)), "l.ult") &&
      pairp(d3) &&
      (tail(d3) === null) &&
      (xaListLen(a3) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, a3)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, a3)), xaAirVDstName(head(d2))) &&
      al_eq(xaAirVOpTag(nth(1n, a3)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, a3)), ln) &&
      (xaListLen(tas) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, tas)), xaAirVDstName(head(d3))) &&
      al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
      (xaListLen(xaAirVOpArg2(nth(1n, tas))) === 1n) &&
      al_eq(xaAirVOpTag(head(xaAirVOpArg2(nth(1n, tas)))), sym("var")) &&
      al_equal(xaAirVOpArg1(head(xaAirVOpArg2(nth(1n, tas)))), xaAirVDstName(head(d2))) &&
      al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))) {
      return [
        p1,
        ml,
        xaAirVOpArg1(nth(1n, a2)),
        xaAirVDstName(head(d2)),
        xaAirVDstName(head(d3)),
        xaAirVOpArg1(nth(1n, tas)),
        nth(2n, tas)
      ];
    } else {
      return null;
    }
  }
}

/** Slice vector `v` from index `i` to `n`. */
// local
function xaAirR1VecSlice(v: readonly unknown[], i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirR1VecSlice(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), acc));
  }
}

/** Map every SSA var (block params + inst dsts) to its defining block id. */
// local
function xaAirR1VdbPs(ps: unknown, b: bigint, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    return xaAirR1VdbPs(tail(ps), b, mapPut(m, xaAirVDstName(head(ps)), b));
  }
}

// local
function xaAirR1VdbInsts(insts: readonly unknown[], i: bigint, n: bigint, b: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ds = xaAirInstDsts(al_vec_ref(insts, i));
    return xaAirR1VdbInsts(insts, al_wrap((i + 1n)), n, b, ((pairp(ds) && (tail(ds) === null)) ? mapPut(m, xaAirVDstName(head(ds)), b) : m));
  }
}

// local
function xaAirR1VdbBlks(blocks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blocks, b);
    const m1 = xaAirR1VdbPs(xaAirBlkParams(blk), b, m);
    const insts = xaAirBlkInsts(blk);
    return xaAirR1VdbBlks(blocks, al_wrap((b + 1n)), nb, xaAirR1VdbInsts(insts, 0n, al_len(insts), b, m1));
  }
}

/** True when no predecessor in `ps` lies inside `dom-m` (rejects backedges from `b3`'s dominated subtree into `b2`/`b3`). */
// local
function xaAirR1L2NoBackP(ps: unknown, domM: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (domM.has(head(ps))) {
    return null;
  } else {
    return xaAirR1L2NoBackP(tail(ps), domM);
  }
}

/** True when block `blk` is neither a loop header, exception handler, nor abnormal instruction-edge target. */
// local
function xaAirR1L2PlainBlkP(blk: unknown, instTgts: unknown): unknown {
  return (
    al_bool((!(blk === null))) &&
    (
      al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "loop-header"))))) &&
      (
        al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))) &&
        al_bool((!instTgts.has(al_str(xaAirBlkName(blk)))))
      )
    )
  );
}

/** Find one `B1 -> B2 -> B3` 2-load window candidate (dominance, non-loop/non-reentered B2/B3, and B3-dominated ex1/ex2 uses). */
// local
function xaAirR1L2Find(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, idom: unknown, predsM: unknown, instTgts: unknown, lenM: unknown, vdb: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const n = al_len(insts);
    const tm = xaAirBlkTerm(blk);
    if (((n < 1n) ||
      (tm === null) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
      al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold")))) {
      return xaAirR1L2Find(blocks, al_wrap((b + 1n)), nb, blkidx, idom, predsM, instTgts, lenM, vdb);
    } else {
      const last = al_vec_ref(insts, al_wrap((n - 1n)));
      const ld = xaAirInstDsts(last);
      const la = xaAirInstArgs(last);
      const tas = xaAirTermArgs(tm);
      const ok1 = (
        al_equal(al_str(xaAirInstOp(last)), "l.ult") &&
        (
          pairp(ld) &&
          (
            al_bool((tail(ld) === null)) &&
            (
              al_bool((xaListLen(la) === 2n)) &&
              (
                al_eq(xaAirVOpTag(nth(0n, la)), sym("var")) &&
                (
                  al_eq(xaAirVOpTag(nth(1n, la)), sym("var")) &&
                  (
                    al_bool(lenM.has(xaAirVOpArg1(nth(1n, la)))) &&
                    (
                      al_bool((xaListLen(tas) === 3n)) &&
                      (
                        al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
                        (
                          al_equal(xaAirVOpArg1(nth(0n, tas)), xaAirVDstName(head(ld))) &&
                          (
                            al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
                            (
                              al_bool((xaListLen(xaAirVOpArg2(nth(1n, tas))) === 1n)) &&
                              (
                                al_eq(xaAirVOpTag(head(xaAirVOpArg2(nth(1n, tas)))), sym("var")) &&
                                (
                                  al_equal(xaAirVOpArg1(head(xaAirVOpArg2(nth(1n, tas)))), xaAirVOpArg1(nth(0n, la))) &&
                                  al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref"))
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
      const x = (al_truthy(ok1) ? xaAirVOpArg1(nth(0n, la)) : null);
      const ln = (al_truthy(ok1) ? xaAirVOpArg1(nth(1n, la)) : null);
      const b2id = (al_truthy(ok1) ? (blkidx.get(xaAirVOpArg1(nth(1n, tas))) ?? null) : null);
      const b2 = (
        ((!(b2id === null)) && (!(b2id === b)) && al_truthy(xaAirR1DomP(b, b2id, idom, nb)))
          ? al_vec_ref(blocks, b2id)
          : null
      );
      const m2 = (al_truthy(xaAirR1L2PlainBlkP(b2, instTgts)) ? xaAirR1L2MatchB2(b2, x, ln) : null);
      const b3id = ((m2 === null) ? null : (blkidx.get(nth(5n, m2)) ?? null));
      const b3 = (
        ((!(b3id === null)) &&
          (!(b3id === b)) &&
          (!(b3id === b2id)) &&
          al_truthy(xaAirR1DomP(b2id, b3id, idom, nb)))
          ? al_vec_ref(blocks, b3id)
          : null
      );
      const b3ps = (al_truthy(xaAirR1L2PlainBlkP(b3, instTgts)) ? xaAirBlkParams(b3) : null);
      const m3 = (
        ((xaListLen(b3ps) === 1n) &&
          al_equal(al_str(xaAirVDstType(head(b3ps))), "i64") &&
          (al_len(xaAirBlkInsts(b3)) >= 2n))
          ? xaAirR1L2MatchB3(xaAirBlkInsts(b3), xaAirVDstName(head(b3ps)))
          : null
      );
      if ((m3 === null)) {
        return xaAirR1L2Find(blocks, al_wrap((b + 1n)), nb, blkidx, idom, predsM, instTgts, lenM, vdb);
      } else {
        const ml1 = nth(1n, m2);
        const k = nth(2n, m2);
        const s1 = nth(2n, ml1);
        const d1 = nth(3n, ml1);
        const d2 = al_wrap((d1 + al_wrap((s1 * k))));
        const p2nm = xaAirVDstName(head(b3ps));
        const o3 = nth(9n, m3);
        const f2id = (blkidx.get(xaAirVOpArg1(nth(6n, m2))) ?? null);
        const ex1 = nth(8n, ml1);
        const ex2 = nth(8n, m3);
        const mdb = (vdb.get(nth(1n, ml1)) ?? null);
        const b3dom = xaAirR1DomSet(blocks, 0n, nb, b3id, idom, new Map());
        const b3tail = xaAirR1VecSlice(xaAirBlkInsts(b3), al_wrap((o3 + 2n)), al_len(xaAirBlkInsts(b3)), null);
        const b2f2 = (
          (f2id === null)
            ? mapPut(new Map(), b2id, true)
            : mapPut(mapPut(new Map(), b2id, true), f2id, true)
        );
        const noEsc = (
          al_equal(nth(1n, ml1), nth(1n, m3))
            ? (
              (s1 === nth(2n, m3))
                ? (
                  (d1 === nth(3n, m3))
                    ? (
                      (!(mdb === null))
                        ? (
                          al_truthy(xaAirR1DomP(mdb, b, idom, nb))
                            ? (
                              al_truthy(xaAirR1L2NoBackP((predsM.get(b2id) ?? null), b3dom))
                                ? (
                                  al_truthy(xaAirR1L2NoBackP((predsM.get(b3id) ?? null), b3dom))
                                    ? (
                                      ((s1 === 1n) || (s1 === 2n) || (s1 === 4n) || (s1 === 8n))
                                        ? (
                                          (d1 >= 0n)
                                            ? (
                                              (d2 <= 255n)
                                                ? (
                                                  (!(al_truthy(xaAirSbbBrefUsesAnyP(xaAirVOpArg2(nth(2n, tas)), mapPut(new Map(), xaAirVDstName(head(ld)), true)))))
                                                    ? (
                                                      (!(al_truthy(xaAirSbbBrefUsesAnyP(xaAirVOpArg2(nth(6n, m2)), mapPut(new Map(), ex1, true)))))
                                                        ? (
                                                          al_truthy(xaAirSbbNoEscapeP(
                                                            blocks,
                                                            0n,
                                                            nb,
                                                            mapPut(new Map(), b, true),
                                                            mapPut(new Map(), xaAirVDstName(head(ld)), true)
                                                          ))
                                                            ? (
                                                              al_truthy(xaAirSbbNoEscapeP(
                                                                blocks,
                                                                0n,
                                                                nb,
                                                                mapPut(new Map(), b2id, true),
                                                                mapPut(mapPut(mapPut(new Map(), nth(0n, m2), true), nth(4n, ml1), true), nth(4n, m2), true)
                                                              ))
                                                                ? (
                                                                  al_truthy(xaAirSbbNoEscapeP(blocks, 0n, nb, b2f2, mapPut(new Map(), nth(3n, m2), true)))
                                                                    ? (
                                                                      al_truthy(xaAirSbbNoEscapeP(
                                                                        blocks,
                                                                        0n,
                                                                        nb,
                                                                        mapPut(new Map(), b3id, true),
                                                                        mapPut(mapPut(new Map(), p2nm, true), nth(4n, m3), true)
                                                                      ))
                                                                        ? (
                                                                          al_truthy(xaAirSbbNoEscapeP(blocks, 0n, nb, b3dom, mapPut(mapPut(new Map(), ex1, true), ex2, true)))
                                                                            ? (
                                                                              al_bool((!(al_truthy(xaAirSbbInstsUsesAnyP(
                                                                                b3tail,
                                                                                0n,
                                                                                al_len(b3tail),
                                                                                mapPut(mapPut(new Map(), p2nm, true), nth(4n, m3), true)
                                                                              ))))) &&
                                                                              (
                                                                                al_bool((xaAirBlkTerm(b3) === null)) ||
                                                                                al_bool((!(al_truthy(xaAirSbbOpsUsesAnyP(
                                                                                  xaAirTermArgs(xaAirBlkTerm(b3)),
                                                                                  mapPut(mapPut(new Map(), p2nm, true), nth(4n, m3), true)
                                                                                )))))
                                                                              )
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
        if (al_truthy(noEsc)) {
          return [b, b2id, b3id, x, ln, m2, m3, b3dom];
        } else {
          return xaAirR1L2Find(blocks, al_wrap((b + 1n)), nb, blkidx, idom, predsM, instTgts, lenM, vdb);
        }
      }
    }
  }
}

/** Apply one 2-load window fusion `(b1 b2 b3 x ln m2 m3)`. */
// local
function xaAirR1L2Apply(fn: unknown, blocks: readonly unknown[], nb: bigint, blkidx: unknown, vt: unknown, lenM: unknown, hit: unknown): unknown {
  const b1id = nth(0n, hit);
  const b2id = nth(1n, hit);
  const b3id = nth(2n, hit);
  const x = nth(3n, hit);
  const ln = nth(4n, hit);
  const m2 = nth(5n, hit);
  const m3 = nth(6n, hit);
  const ml1 = nth(1n, m2);
  const k = nth(2n, m2);
  const s1 = nth(2n, ml1);
  const d1 = nth(3n, ml1);
  const d2 = al_wrap((d1 + al_wrap((s1 * k))));
  const mvar = nth(1n, ml1);
  const ex1 = nth(8n, ml1);
  const ex2 = nth(8n, m3);
  const b1 = al_vec_ref(blocks, b1id);
  const b3 = al_vec_ref(blocks, b3id);
  const i1 = xaAirBlkInsts(b1);
  const n1 = al_len(i1);
  const tm1 = xaAirBlkTerm(b1);
  const tas1 = xaAirTermArgs(tm1);
  const i3 = xaAirBlkInsts(b3);
  const n3 = al_len(i3);
  const geNm = xaAirOptLoopFreshBlk(("_r12g_" + ln + "_"), "", k, vt, new Map());
  const dmNm = xaAirOptLoopFreshBlk(("_r12d_" + ln + "_"), "", k, vt, mapPut(new Map(), geNm, true));
  const lmNm = xaAirOptLoopFreshBlk(
    ("_r12l_" + ln + "_"),
    "",
    k,
    vt,
    mapPut(mapPut(new Map(), geNm, true), dmNm, true)
  );
  const tk0 = mapPut(mapPut(mapPut(new Map(), geNm, true), dmNm, true), lmNm, true);
  const cfNm = xaAirOptLoopFreshBlk(("_r12f_" + numberToString(b1id) + "_"), "", k, vt, tk0);
  const csNm = xaAirOptLoopFreshBlk(("_r12s_" + numberToString(b1id) + "_"), "", k, vt, mapPut(tk0, cfNm, true));
  const fld1 = xaAirOptLoopFreshBlk(
    ("_r12a_" + numberToString(b1id) + "_"),
    "",
    k,
    vt,
    mapPut(mapPut(tk0, cfNm, true), csNm, true)
  );
  const fex1 = xaAirOptLoopFreshBlk(
    ("_r12b_" + numberToString(b1id) + "_"),
    "",
    k,
    vt,
    mapPut(mapPut(mapPut(tk0, cfNm, true), csNm, true), fld1, true)
  );
  const fld2 = xaAirOptLoopFreshBlk(
    ("_r12c_" + numberToString(b1id) + "_"),
    "",
    k,
    vt,
    mapPut(mapPut(mapPut(mapPut(tk0, cfNm, true), csNm, true), fld1, true), fex1, true)
  );
  const fex2 = xaAirOptLoopFreshBlk(
    ("_r12e_" + numberToString(b1id) + "_"),
    "",
    k,
    vt,
    mapPut(mapPut(mapPut(mapPut(mapPut(tk0, cfNm, true), csNm, true), fld1, true), fex1, true), fld2, true)
  );
  const p1j = xaAirOptLoopFreshBlk(
    ("_r12p1_" + numberToString(b3id) + "_"),
    "",
    k,
    vt,
    mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(tk0, cfNm, true), csNm, true), fld1, true), fex1, true), fld2, true), fex2, true)
  );
  const p2j = xaAirOptLoopFreshBlk(
    ("_r12p2_" + numberToString(b3id) + "_"),
    "",
    k,
    vt,
    mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(tk0, cfNm, true), csNm, true), fld1, true), fex1, true), fld2, true), fex2, true), p1j, true)
  );
  const bfNm = xaAirOptLoopFreshBlk(("r12_f_" + numberToString(b1id) + "_"), "", k, blkidx, new Map());
  const bsNm = xaAirOptLoopFreshBlk(
    ("r12_s_" + numberToString(b1id) + "_"),
    "",
    k,
    blkidx,
    mapPut(new Map(), bfNm, true)
  );
  const bjNm = xaAirOptLoopFreshBlk(
    ("r12_j_" + numberToString(b3id) + "_"),
    "",
    k,
    blkidx,
    mapPut(mapPut(new Map(), bfNm, true), bsNm, true)
  );
  const hoist = [
    xaAirMkInst([[geNm, "b1"]], "l.uge", [[sym("var"), ln], [sym("imm-i"), k]], null, null, null),
    xaAirMkInst([[dmNm, "i64"]], "l.sub", [[sym("var"), ln], [sym("imm-i"), k]], null, null, null),
    xaAirMkInst(
      [[lmNm, "i64"]],
      "l.select",
      [[sym("var"), geNm], [sym("var"), dmNm], [sym("imm-i"), 0n]],
      null,
      null,
      null
    )
  ];
  const nlast = xaAirMkInst([[cfNm, "b1"]], "l.ult", [[sym("var"), x], [sym("var"), lmNm]], null, null, null);
  const hoistLocal = al_bool((nb > 80n));
  const nb1I0 = reverse(
    cons(
      nlast,
      (
        al_truthy(hoistLocal)
          ? xaRevPrepend(hoist, xaAirOptGvnPrefix(i1, 0n, al_wrap((n1 - 1n)), null))
          : xaAirOptGvnPrefix(i1, 0n, al_wrap((n1 - 1n)), null)
      )
    )
  );
  const nb1 = xaAirMkBlk(
    b1id,
    xaAirBlkName(b1),
    xaAirBlkParams(b1),
    xaAirListToVec(nb1I0),
    xaAirMkTerm(
      "br",
      [[sym("var"), cfNm], [sym("blk-ref"), bfNm, null], [sym("blk-ref"), bsNm, null]],
      xaAirTermSrc(tm1),
      xaAirTermAttrs(tm1)
    ),
    xaAirBlkAttrs(b1)
  );
  const o3 = nth(9n, m3);
  const nb3 = xaAirMkBlk(
    b3id,
    xaAirBlkName(b3),
    xaAirBlkParams(b3),
    xaAirListToVec([al_vec_ref(i3, o3), al_vec_ref(i3, al_wrap((o3 + 1n)))]),
    xaAirMkTerm("jump", [[sym("blk-ref"), bjNm, [[sym("var"), ex1], [sym("var"), ex2]]]], null, null),
    ["cold"]
  );
  const bf = xaAirMkBlk(
    -1n,
    bfNm,
    null,
    xaAirListToVec(
      [
        xaAirMkInst(
          [[fld1, nth(5n, ml1)]],
          "l.loadx",
          [nth(0n, ml1), [sym("var"), mvar], [sym("var"), x], [sym("imm-i"), s1], [sym("imm-i"), d1]],
          null,
          null,
          null
        ),
        xaAirMkInst([[fex1, "i64"]], nth(6n, ml1), [nth(7n, ml1), [sym("var"), fld1]], null, null, null),
        xaAirMkInst(
          [[fld2, nth(5n, m3)]],
          "l.loadx",
          [nth(0n, m3), [sym("var"), mvar], [sym("var"), x], [sym("imm-i"), s1], [sym("imm-i"), d2]],
          null,
          null,
          null
        ),
        xaAirMkInst([[fex2, "i64"]], nth(6n, m3), [nth(7n, m3), [sym("var"), fld2]], null, null, null)
      ]
    ),
    xaAirMkTerm("jump", [[sym("blk-ref"), bjNm, [[sym("var"), fex1], [sym("var"), fex2]]]], null, null),
    null
  );
  const bs = xaAirMkBlk(
    -1n,
    bsNm,
    null,
    xaAirListToVec([xaAirMkInst([[csNm, "b1"]], "l.ult", [[sym("var"), x], [sym("var"), ln]], null, null, null)]),
    xaAirMkTerm(
      "br",
      [[sym("var"), csNm], nth(1n, tas1), nth(2n, tas1)],
      xaAirTermSrc(tm1),
      xaAirTermAttrs(tm1)
    ),
    ["cold"]
  );
  const sm = mapPut(mapPut(new Map(), ex1, [sym("var"), p1j]), ex2, [sym("var"), p2j]);
  const bjI = (() => {
    const sl = xaAirR1VecSlice(i3, al_wrap((o3 + 2n)), n3, null);
    if ((o3 === 0n)) {
      return sl;
    } else {
      return xaAirR1PrependVec([al_vec_ref(i3, 0n)], sl, 0n, al_len(sl), null);
    }
  })();
  const bj = xaAirR1L2SubstBlk(xaAirMkBlk(-1n, bjNm, [[p1j, "i64"], [p2j, "i64"]], bjI, xaAirBlkTerm(b3), xaAirBlkAttrs(b3)), sm);
  const db = (al_truthy(hoistLocal) ? -1n : (lenM.get(ln) ?? null));
  const blks1 = xaAirR1L2SubstAll(blocks, 0n, nb, b1id, b2id, b3id, nb1, nb3, db, ln, hoist, sm, nth(7n, hit), null);
  const blks2 = xaAirOptLAppendBlks(blks1, 0n, nb, [bf, bs, bj], null);
  return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, blks2));
}

// local
function xaAirR1L2SubstBlk(blk: unknown, sm: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const tm = xaAirBlkTerm(blk);
  const ni = xaAirR1L2SubInsts(insts, 0n, al_len(insts), sm, null);
  const nt = (
    (tm === null)
      ? null
      : xaAirMkTerm(
        xaAirTermOp(tm),
        xaAirOptSubstOps(xaAirTermArgs(tm), sm, null),
        xaAirTermSrc(tm),
        xaAirTermAttrs(tm)
      )
  );
  return xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), xaAirBlkParams(blk), ni, nt, xaAirBlkAttrs(blk));
}

// local
function xaAirR1L2SubInsts(insts: readonly unknown[], i: bigint, n: bigint, sm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    return xaAirR1L2SubInsts(insts, al_wrap((i + 1n)), n, sm, cons(
      xaAirMkInst(
        xaAirInstDsts(ins),
        xaAirInstOp(ins),
        xaAirOptSubstOps(xaAirInstArgs(ins), sm, null),
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      ),
      acc
    ));
  }
}

// local
function xaAirR1L2SubstAll(blocks: readonly unknown[], b: bigint, nb: bigint, b1id: bigint, b2id: bigint, b3id: bigint, nb1: unknown, nb3: unknown, db: bigint, ln: unknown, hoist: unknown, sm: unknown, b3dom: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const b0 = ((b === b1id) ? nb1 : ((b === b3id) ? nb3 : ((b === b2id) ? (() => {
      const bk = al_vec_ref(blocks, b);
      return xaAirMkBlk(b, xaAirBlkName(bk), xaAirBlkParams(bk), xaAirBlkInsts(bk), xaAirBlkTerm(bk), ["cold"]);
    })() : (b3dom.has(b) ? xaAirR1L2SubstBlk(al_vec_ref(blocks, b), sm) : al_vec_ref(blocks, b)))));
    const b1 = (
      (!(b === db))
        ? b0
        : xaAirMkBlk(
          xaAirBlkId(b0),
          xaAirBlkName(b0),
          xaAirBlkParams(b0),
          xaAirBpApplyIns(xaAirBlkInsts(b0), [cons(ln, hoist)]),
          xaAirBlkTerm(b0),
          xaAirBlkAttrs(b0)
        )
    );
    return xaAirR1L2SubstAll(blocks, al_wrap((b + 1n)), nb, b1id, b2id, b3id, nb1, nb3, db, ln, hoist, sm, b3dom, cons(b1, acc));
  }
}

/** Public entry R1-H: Speculative 2-load window fusion (up to 3 rounds). */
// local
function xaAirR1L2Loop(fn: unknown, rounds: bigint): unknown {
  if ((rounds <= 0n)) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const blkidx = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    const lenM = xaAirBpObjlenDefBlk(blocks, 0n, nb, vt, new Map());
    if (((nb < 4n) || (al_len(lenM) === 0n))) {
      return fn;
    } else {
      const pri = xaAirOptBlksPri(blocks, blkidx);
      const predsM = nth(0n, pri);
      const idom = nth(2n, pri);
      const instTgts = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
      const vdb = xaAirR1VdbBlks(blocks, 0n, nb, new Map());
      const hit = xaAirR1L2Find(blocks, 0n, nb, blkidx, idom, predsM, instTgts, lenM, vdb);
      if ((hit === null)) {
        return fn;
      } else {
        return xaAirR1L2Loop(xaAirR1L2Apply(fn, blocks, nb, blkidx, vt, lenM, hit), al_wrap((rounds - 1n)));
      }
    }
  }
}

export function xaAirOptR1Load2WinFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR1L2Loop(fn, 3n);
  }
}

