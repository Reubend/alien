// [Alien pure view (ts) | 163 fns, 0 structs | 0 effectful]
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
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Scans all module functions to detect whether any raw unboxed struct is constructed. */
export function xaO2HasRawStructDefuns(names: unknown, funs: unknown): unknown {
  if ((names === null)) {
    return null;
  } else {
    const frec = tail(xaSbGet(head(names), funs));
    if (al_truthy(xaO2HasRawStructLoop(nth(3n, frec)))) {
      return true;
    } else {
      return xaO2HasRawStructDefuns(tail(names), funs);
    }
  }
}

/**
 * Reports whether the module (or separate `.xao` build) may hold raw unboxed structs, guarding generic
 * `vec-ref` assumptions.
 */
export function xaO2ModHasRawStructP(mod: unknown): unknown {
  return (
    (al_len(xaCmodXcmobjpfx(mod)) > 0n)
      ? true
      : al_or(
        xaO2HasRawStructDefuns(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod)),
        () => xaO2HasRawStructLoop(xaCmodXcmtops(mod))
      )
  );
}

/** Unary builtins guaranteed never to allocate heap memory or trigger GC. */
export function xaO2NoallocBuiltin1P(hn: unknown): unknown {
  return xaStrIn(
    hn,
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
    "slicep",
    "pidp",
    "f64p",
    "i64-vecp",
    "f64-vecp",
    "f32-vecp",
    "i32-vecp",
    "u8-vecp",
    "functionp",
    "futurep",
    "fx-",
    "string-length",
    "vec-len",
    "map-len",
    "slice-len",
    "i64-vec-len",
    "f64-vec-len",
    "f32-vec-len",
    "i32-vec-len",
    "u8-vec-len",
    "u8-vec-sum",
    "len",
    "length",
    "char-code"
  );
}

/**
 * Binary builtins guaranteed never to allocate heap memory (limiting `vec-ref` to slot 0 tag reads where
 * boxing cannot occur).
 */
export function xaO2NoallocBuiltin2P(hn: unknown, args: unknown, hasraw: unknown): unknown {
  if (al_equal(hn, "vec-ref")) {
    return al_equal(nth(1n, args), 0n);
  } else {
    return al_or(
      xaWordPure2P(hn),
      () => xaStrIn(
        hn,
        "eq",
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
        "char-code-at",
        "byte",
        "bytes-skip-ws",
        "bytes-scan-atom",
        "bytes-find-html-special",
        "i32-vec-ref",
        "u8-vec-ref"
      )
    );
  }
}

/** Dispatches non-allocating builtin checks by arity (1-arg, 2-arg, and 3-arg byte/u8-vec find). */
export function xaO2NoallocBuiltinP(hn: unknown, args: unknown, hasraw: unknown): unknown {
  const argc = xaListLen(args);
  if (al_equal(argc, 1n)) {
    return xaO2NoallocBuiltin1P(hn);
  } else if (al_equal(argc, 2n)) {
    return xaO2NoallocBuiltin2P(hn, args, hasraw);
  } else if ((al_equal(argc, 5n) && al_equal(hn, "u8-vec-eq-range"))) {
    return true;
  } else {
    return (
      al_equal(argc, 3n)
        ? xaStrIn(hn, "bytes-find-byte", "u8-vec-find", "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p")
        : null
    );
  }
}

/** Validates and pushes all `cond` test and body expressions onto the `-O2` non-allocating checker stack. */
export function xaO2NoallocPushCond(cls: unknown, shad: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return cons(true, stk);
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return null;
    } else {
      return xaO2NoallocPushCond(tail(cls), shad, xaPushExprsWith(shad, stk, cl));
    }
  }
}

/** Validates and pushes all `case` clause bodies onto the `-O2` non-allocating checker stack. */
export function xaO2NoallocPushCase(cls: unknown, shad: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return cons(true, stk);
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return null;
    } else {
      return xaO2NoallocPushCase(tail(cls), shad, xaPushExprsWith(shad, stk, tail(cl)));
    }
  }
}

/** Sequentially pushes `let*` RHSs and extends `shad` for `-O2` non-allocating body analysis. */
export function xaO2NoallocLetstarStep(bnds: unknown, lbody: unknown, shad: unknown, rem: unknown): unknown {
  if ((bnds === null)) {
    return cons(true, xaPushExprsWith(shad, rem, lbody));
  } else {
    const b0 = head(bnds);
    if (((pairp(b0) === null) || (symbolp(head(b0)) === null) || (pairp(tail(b0)) === null))) {
      return null;
    } else {
      const nshad = xaAvlPut(al_str(head(b0)), true, shad);
      return xaO2NoallocLetstarStep(tail(bnds), lbody, nshad, cons(cons(nth(1n, b0), shad), rem));
    }
  }
}

/** Explicit-stack verifier checking that every call in a function body is a non-allocating builtin or in `curset`. */
export function xaO2NoallocBodyLoop(stk: unknown, funs: unknown, curset: unknown, hasraw: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const expr = head(top);
    const shad = tail(top);
    if ((pairp(expr) === null)) {
      return xaO2NoallocBodyLoop(rem, funs, curset, hasraw);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return null;
      } else {
        const hn = al_str(hd);
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaO2NoallocBodyLoop(rem, funs, curset, hasraw);
        } else if ((al_equal(hn, "if") ||
          al_equal(hn, "progn") ||
          al_equal(hn, "and") ||
          al_equal(hn, "or") ||
          al_equal(hn, "values") ||
          al_equal(hn, "__xa_while"))) {
          return xaO2NoallocBodyLoop(xaPushExprsWith(shad, rem, args), funs, curset, hasraw);
        } else if (al_equal(hn, "cond")) {
          const cr = xaO2NoallocPushCond(args, shad, rem);
          if ((cr === null)) {
            return null;
          } else {
            return xaO2NoallocBodyLoop(tail(cr), funs, curset, hasraw);
          }
        } else if (al_equal(hn, "case")) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return null;
          } else {
            const cr = xaO2NoallocPushCase(tail(args), shad, cons(cons(head(args), shad), rem));
            if ((cr === null)) {
              return null;
            } else {
              return xaO2NoallocBodyLoop(tail(cr), funs, curset, hasraw);
            }
          }
        } else if (al_equal(hn, "let")) {
          if (((pairp(args) === null) ||
            (pairp(tail(args)) === null) ||
            (xaO2VlinLetBndsOkP(head(args)) === null))) {
            return null;
          } else {
            const bnds = head(args);
            const s1 = xaPushLetRhss(bnds, shad, rem);
            const nshad = xaSymSetAddList(xaCapLetNames(bnds, null), shad);
            return xaO2NoallocBodyLoop(xaPushExprsWith(nshad, s1, tail(args)), funs, curset, hasraw);
          }
        } else if (al_equal(hn, "let*")) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return null;
          } else {
            const lr = xaO2NoallocLetstarStep(head(args), tail(args), shad, rem);
            if ((lr === null)) {
              return null;
            } else {
              return xaO2NoallocBodyLoop(tail(lr), funs, curset, hasraw);
            }
          }
        } else if (al_equal(hn, "mv-let")) {
          if (((pairp(args) === null) ||
            (pairp(tail(args)) === null) ||
            (pairp(tail(tail(args))) === null) ||
            (xaO2ScAllSymsP(head(args)) === null))) {
            return null;
          } else {
            const nshad = xaSymSetAddList(head(args), shad);
            const s1 = xaPushExprsWith(nshad, cons(cons(nth(1n, args), shad), rem), tail(tail(args)));
            return xaO2NoallocBodyLoop(s1, funs, curset, hasraw);
          }
        } else if (al_equal(hn, "__xa_setq")) {
          if (((pairp(args) === null) ||
            (symbolp(head(args)) === null) ||
            (pairp(tail(args)) === null) ||
            (!(tail(tail(args)) === null)))) {
            return null;
          } else {
            return xaO2NoallocBodyLoop(cons(cons(nth(1n, args), shad), rem), funs, curset, hasraw);
          }
        } else if ((al_equal(hn, "lambda") ||
          al_equal(hn, "catch-return") ||
          al_equal(hn, "return-val") ||
          al_equal(hn, "funcall") ||
          al_equal(hn, "apply"))) {
          return null;
        } else if ((!(xaSbHasP(hn, shad) === null))) {
          return null;
        } else {
          const frec = xaSbGetVal(hn, funs);
          if ((!(frec === null))) {
            if ((!(al_equal(xaListLen(args), nth(1n, frec))))) {
              return null;
            } else if ((curset === null)) {
              if (((!(al_equal(head(frec), 0n))) && (!(nth(3n, frec) === null)))) {
                return xaO2NoallocBodyLoop(xaPushExprsWith(shad, rem, args), funs, curset, hasraw);
              } else {
                return null;
              }
            } else if (al_truthy(xaSbHasP(hn, curset))) {
              return xaO2NoallocBodyLoop(xaPushExprsWith(shad, rem, args), funs, curset, hasraw);
            } else {
              return null;
            }
          } else if (al_truthy(xaO2NoallocBuiltinP(hn, args, hasraw))) {
            return xaO2NoallocBodyLoop(xaPushExprsWith(shad, rem, args), funs, curset, hasraw);
          } else {
            return null;
          }
        }
      }
    }
  }
}

/** Checks whether a function body performs zero heap allocations under the current candidate `noalloc` set. */
export function xaO2NoallocBodyOkP(params: unknown, body: unknown, funs: unknown, curset: unknown, hasraw: unknown): unknown {
  const shad0 = xaSymSetAddList(params, null);
  return xaO2NoallocBodyLoop(xaPushExprsWith(shad0, null, body), funs, curset, hasraw);
}

/** Builds a per-function `(boxed cset mset)` cache table once for all non-empty function bodies in the module. */
export function xaO2MresBuild(names: unknown, funs: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    const body = ((frec === null) ? null : nth(3n, frec));
    if ((body === null)) {
      return xaO2MresBuild(tail(names), funs, acc);
    } else {
      return xaO2MresBuild(tail(names), funs, xaSbPut(fn, xaAnalyzeFnBodyWith(nth(2n, frec), body), acc));
    }
  }
}

/**
 * Optimistically seeds unmutated, uncaptured functions whose bodies use only non-allocating builtins and
 * direct user calls, reusing precomputed `mres-tbl` entries when available.
 */
export function xaO2NoallocSeedWith(names: unknown, funs: unknown, hasraw: unknown, mresTbl: unknown, cands: unknown, candlist: unknown): unknown {
  if ((names === null)) {
    return cons(cands, candlist);
  } else {
    const fn = head(names);
    if (al_equal(al_len(fn), 0n)) {
      return xaO2NoallocSeedWith(tail(names), funs, hasraw, mresTbl, cands, candlist);
    } else {
      const frec = xaSbGetVal(fn, funs);
      if ((al_equal(head(frec), 0n) || (nth(3n, frec) === null))) {
        return xaO2NoallocSeedWith(tail(names), funs, hasraw, mresTbl, cands, candlist);
      } else {
        const params = nth(2n, frec);
        const body = nth(3n, frec);
        const mhit = xaSbGetVal(fn, mresTbl);
        const mres = ((!(mhit === null)) ? mhit : xaAnalyzeFnBodyWith(params, body));
        if (((head(mres) === null) &&
          (nth(1n, mres) === null) &&
          al_truthy(xaO2NoallocBodyOkP(params, body, funs, null, hasraw)))) {
          return xaO2NoallocSeedWith(tail(names), funs, hasraw, mresTbl, xaSbPut(fn, true, cands), cons(fn, candlist));
        } else {
          return xaO2NoallocSeedWith(tail(names), funs, hasraw, mresTbl, cands, candlist);
        }
      }
    }
  }
}

/** Prunes any candidate function that calls a callee no longer in the `noalloc` set, tracking whether the set shrank. */
export function xaO2NoallocFixptStep(todo: unknown, funs: unknown, curset: unknown, hasraw: unknown, nextset: unknown, nextlist: unknown, changed: unknown): unknown {
  if ((todo === null)) {
    if (al_truthy(changed)) {
      return xaO2NoallocFixpt(nextlist, funs, nextset, hasraw);
    } else {
      return curset;
    }
  } else {
    const fn = head(todo);
    const frec = xaSbGetVal(fn, funs);
    if (al_truthy(xaO2NoallocBodyOkP(nth(2n, frec), nth(3n, frec), funs, curset, hasraw))) {
      return xaO2NoallocFixptStep(tail(todo), funs, curset, hasraw, xaSbPut(fn, true, nextset), cons(fn, nextlist), changed);
    } else {
      return xaO2NoallocFixptStep(tail(todo), funs, curset, hasraw, nextset, nextlist, true);
    }
  }
}

/** Greatest-fixpoint loop converging on the exact set of inter-procedurally non-allocating functions. */
export function xaO2NoallocFixpt(candlist: unknown, funs: unknown, curset: unknown, hasraw: unknown): unknown {
  if ((candlist === null)) {
    return null;
  } else {
    return xaO2NoallocFixptStep(candlist, funs, curset, hasraw, null, null, null);
  }
}

/** Top-level `-O2` non-allocating function analysis (`noalloc`) reusing precomputed `mres-tbl` entries. */
export function xaO2ComputeNoallocWith(mod: unknown, hasraw: unknown, mresTbl: unknown): unknown {
  const sr = xaO2NoallocSeedWith(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), hasraw, mresTbl, null, null);
  return xaO2NoallocFixpt(tail(sr), xaCmodXcmfuns(mod), head(sr), hasraw);
}

/**
 * Seeds pure, unmutated, uncaptured functions whose return types match their bodies into the totality worklist,
 * reusing precomputed `mres-tbl` entries when available.
 */
export function xaO2TotalSeedCandsWith(names: unknown, funs: unknown, fncaps: unknown, globs: unknown, tfn: unknown, ftypes: unknown, stypes: unknown, mresTbl: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const fn = head(names);
    if ((xaO2FunsPureRawP(fn, funs, fncaps, globs, tfn) === null)) {
      return xaO2TotalSeedCandsWith(tail(names), funs, fncaps, globs, tfn, ftypes, stypes, mresTbl, acc);
    } else {
      const frec = xaSbGetVal(fn, funs);
      const params = nth(2n, frec);
      const body = nth(3n, frec);
      if ((xaAsmProperListP(body) === null)) {
        return xaO2TotalSeedCandsWith(tail(names), funs, fncaps, globs, tfn, ftypes, stypes, mresTbl, acc);
      } else {
        const mhit = xaSbGetVal(fn, mresTbl);
        const mres = ((!(mhit === null)) ? mhit : xaAnalyzeFnBodyWith(params, body));
        if (((!(head(mres) === null)) || (!(nth(1n, mres) === null)) || (!(nth(2n, mres) === null)))) {
          return xaO2TotalSeedCandsWith(tail(names), funs, fncaps, globs, tfn, ftypes, stypes, mresTbl, acc);
        } else {
          const fhit = xaSbGetVal(fn, ftypes);
          const ptypes = ((fhit === null) ? null : head(fhit));
          const rtype = ((fhit === null) ? 0n : tail(fhit));
          const tenv0 = xaTypEnvBindParams(params, ptypes, null);
          const retok = (
            ((rtype === null) || al_equal(rtype, 0n) || al_equal(rtype, "bool"))
              ? true
              : al_equal(xaTypInferVal(xaTypLastExpr(body), tenv0, [fn, ftypes, stypes, nth(2n, mres), sym("sound"), funs]), rtype)
          );
          if ((retok === null)) {
            return xaO2TotalSeedCandsWith(tail(names), funs, fncaps, globs, tfn, ftypes, stypes, mresTbl, acc);
          } else {
            const lex0 = xaSymSetAddList(params, null);
            const allowbig = xaO2RawI64CtorBodyP(fn, body, [ftypes, stypes]);
            const sfenv0 = xaO2SfenvInitParams(params, ptypes, allowbig, null, null);
            return xaO2TotalSeedCandsWith(tail(names), funs, fncaps, globs, tfn, ftypes, stypes, mresTbl, cons([fn, body, lex0, tenv0, sfenv0, rtype], acc));
          }
        }
      }
    }
  }
}

/** Build a lookup set of all candidate function names for monotonic upper-bound filtering before least-fixpoint iteration. */
export function xaO2TotalCandsetLoop(cands: unknown, acc: unknown): unknown {
  if ((cands === null)) {
    return acc;
  } else {
    return xaO2TotalCandsetLoop(tail(cands), xaSbPut(nth(0n, head(cands)), true, acc));
  }
}

/** Test whether one totality candidate is trap-free (and strict-fixnum if returning `i64`) under `tset`. */
export function xaO2TotalCandOkP(it: unknown, tset: unknown, funs: unknown, ftypes: unknown, stypes: unknown, globs: unknown): unknown {
  const fn = nth(0n, it);
  const body = nth(1n, it);
  const lex0 = nth(2n, it);
  const tenv0 = nth(3n, it);
  const sfenv0 = nth(4n, it);
  const rtype = nth(5n, it);
  const tstate = [fn, ftypes, stypes, null, sym("sound"), funs];
  return (
    al_truthy(xaO2TfLoop(
      xaO2TfPushXs(body, lex0, tenv0, sfenv0, null),
      tset,
      tstate,
      funs,
      ftypes,
      stypes,
      globs,
      null
    ))
      ? (
        (!(al_equal(rtype, 1n)))
          ? true
          : xaO2StrictFixnumP(xaTypLastExpr(body), sfenv0, lex0, tenv0, tstate, tset, globs)
      )
      : null
  );
}

/**
 * Single-pass monotonic upper-bound pre-filter: excludes self-calls (via `tstate` `curfn`) and drops every
 * permanently-trapping or self-recursive candidate in one walk instead of up to 8 fixpoint rounds.
 */
export function xaO2TotalPrefilter(cands: unknown, candset: unknown, funs: unknown, ftypes: unknown, stypes: unknown, globs: unknown, acc: unknown): unknown {
  if ((cands === null)) {
    return reverse(acc);
  } else {
    const it = head(cands);
    if (al_truthy(xaO2TotalCandOkP(it, candset, funs, ftypes, stypes, globs))) {
      return xaO2TotalPrefilter(tail(cands), candset, funs, ftypes, stypes, globs, cons(it, acc));
    } else {
      return xaO2TotalPrefilter(tail(cands), candset, funs, ftypes, stypes, globs, acc);
    }
  }
}

/**
 * Promotes candidate functions whose bodies are provably trap-free (and strict-fixnum if returning `i64`)
 * into `totaltbl`.
 */
export function xaO2TotalRoundStep(todo: unknown, curset: unknown, funs: unknown, ftypes: unknown, stypes: unknown, globs: unknown, nextset: unknown, remcands: unknown, changed: unknown): unknown {
  if ((todo === null)) {
    return [changed, nextset, reverse(remcands)];
  } else {
    const it = head(todo);
    const fn = nth(0n, it);
    if (al_truthy(xaO2TotalCandOkP(it, curset, funs, ftypes, stypes, globs))) {
      return xaO2TotalRoundStep(tail(todo), curset, funs, ftypes, stypes, globs, xaSbPut(fn, true, nextset), remcands, true);
    } else {
      return xaO2TotalRoundStep(tail(todo), curset, funs, ftypes, stypes, globs, nextset, cons(it, remcands), changed);
    }
  }
}

/** Least-fixpoint loop (up to 8 rounds) growing the set of inter-procedurally total, trap-free pure functions. */
export function xaO2TotalRounds(todo: unknown, curset: unknown, round: unknown, funs: unknown, ftypes: unknown, stypes: unknown, globs: unknown): unknown {
  if (((todo === null) || (round >= 8n))) {
    return curset;
  } else {
    const sr = xaO2TotalRoundStep(todo, curset, funs, ftypes, stypes, globs, curset, null, null);
    if ((nth(0n, sr) === null)) {
      return nth(1n, sr);
    } else {
      return xaO2TotalRounds(nth(2n, sr), nth(1n, sr), (round + 1n), funs, ftypes, stypes, globs);
    }
  }
}

/**
 * Top-level `-O2` totality analysis (`totaltbl`) using two-pass self-excluding monotonic upper-bound pre-filtering
 * before least-fixpoint rounds.
 */
export function xaO2ComputeTotaltblWith(mod: unknown, mresTbl: unknown): unknown {
  const names = xaCmodXcmfunord(mod);
  const funs = xaCmodXcmfuns(mod);
  const globs = xaCmodXcmglobs(mod);
  const tt = xaCmodTyptbl(mod);
  const ftypes = ((tt === null) ? null : head(tt));
  const stypes = ((tt === null) ? null : head(tail(tt)));
  const cands = xaO2TotalSeedCandsWith(names, funs, xaCmodFncaps(mod), globs, xaCmodTraceFn(mod), ftypes, stypes, mresTbl, null);
  if ((cands === null)) {
    return null;
  } else {
    const candset = xaO2TotalCandsetLoop(cands, null);
    const viable1 = xaO2TotalPrefilter(cands, candset, funs, ftypes, stypes, globs, null);
    if ((viable1 === null)) {
      return null;
    } else {
      const candset2 = xaO2TotalCandsetLoop(viable1, null);
      const viable2 = xaO2TotalPrefilter(viable1, candset2, funs, ftypes, stypes, globs, null);
      if ((viable2 === null)) {
        return null;
      } else {
        return xaO2TotalRounds(viable2, null, 0n, funs, ftypes, stypes, globs);
      }
    }
  }
}

/**
 * True iff no declared parameter type in `ptypes` carries a runtime guard: absent or `0` is `any`, and `bool`
 * accepts every value, so the compiled entry checks nothing.
 */
export function xaO2PtypesGuardFreeP(ptypes: unknown): unknown {
  if ((ptypes === null)) {
    return true;
  } else if (((head(ptypes) === null) || al_equal(head(ptypes), 0n) || al_equal(head(ptypes), "bool"))) {
    return xaO2PtypesGuardFreeP(tail(ptypes));
  } else {
    return null;
  }
}

/**
 * Restricts `totaltbl` to callees whose declared parameters carry no runtime guard. A `--no-typecheck` rewriter
 * runs without a type table, so it cannot match call arguments against parameter guards that every compiled
 * build still emits; a call to a guarded total function stays (its guard may trap) instead of being dropped.
 */
export function xaO2TotalGuardFree(names: unknown, totaltbl: unknown, ftypes: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const fn = head(names);
    const fhit = xaSbGetVal(fn, ftypes);
    const keep = (
      al_truthy(xaSbHasP(fn, totaltbl))
        ? xaO2PtypesGuardFreeP(((fhit === null) ? null : head(fhit)))
        : null
    );
    return xaO2TotalGuardFree(tail(names), totaltbl, ftypes, (al_truthy(keep) ? xaSbPut(fn, true, acc) : acc));
  }
}

/**
 * Recognizes indexed container types (`str`, `vec`, typed numeric vecs, `slice`) tracked by `-O2`
 * bounds-check elimination.
 */
export function xaO2BceCtrTypP(tp: unknown): unknown {
  return (
    al_equal(tp, "str") ||
    (
      al_equal(tp, "vec") ||
      (
        al_equal(tp, "i64-vec") ||
        (
          al_equal(tp, "f64-vec") ||
          (
            al_equal(tp, "f32-vec") ||
            (al_equal(tp, "i32-vec") || (al_equal(tp, "u8-vec") || al_equal(tp, "slice")))
          )
        )
      )
    )
  );
}

/** Maps each length builtin to the container type whose length it returns (`"any"` for polymorphic `len`). */
export function xaO2BceLenOpTyp(hn: unknown): unknown {
  if (al_equal(hn, "len")) {
    return "any";
  } else if (al_equal(hn, "string-length")) {
    return "str";
  } else if (al_equal(hn, "vec-len")) {
    return "vec";
  } else if (al_equal(hn, "i64-vec-len")) {
    return "i64-vec";
  } else if (al_equal(hn, "f64-vec-len")) {
    return "f64-vec";
  } else if (al_equal(hn, "f32-vec-len")) {
    return "f32-vec";
  } else if (al_equal(hn, "i32-vec-len")) {
    return "i32-vec";
  } else if (al_equal(hn, "u8-vec-len")) {
    return "u8-vec";
  } else if (al_equal(hn, "slice-len")) {
    return "slice";
  } else {
    return null;
  }
}

/** Identifies length builtins (`*-len`, `string-length`, `map-len`) whose result is guaranteed `>= 0`. */
export function xaO2BceGe0LenOpP(hn: unknown): unknown {
  return (al_bool((!(xaO2BceLenOpTyp(hn) === null))) || al_equal(hn, "map-len"));
}

/** Verifies a builtin name is shadowed by neither local binders nor user function definitions during BCE. */
export function xaO2BceUnshadBiP(hn: unknown, shad: unknown, funs: unknown): unknown {
  return (al_bool((xaSbHasP(hn, shad) === null)) && al_bool((xaSbHasP(hn, funs) === null)));
}

/** Tests whether an AVL map entry exists and stores a non-nil boolean fact. */
export function xaO2BceAvlTrue(nm: unknown, set_2: unknown): unknown {
  return al_bool((!(xaSbGetVal(nm, set_2) === null)));
}

/** Removes a key from a BCE fact map if present and collapses an empty result back to `nil` to keep empty tables canonical. */
export function xaO2BceDelKey(m: unknown, nm: unknown): unknown {
  if ((m === null)) {
    return null;
  } else if (m.has(nm)) {
    const m2 = mapDel(m, nm);
    if ((al_len(m2) === 0n)) {
      return null;
    } else {
      return m2;
    }
  } else {
    return m;
  }
}

/** Extracts the shadowed-names AVL set from slot 0 of a BCE refinement environment (`benv`). */
export function xaO2BceEnvShad(benv: unknown): unknown {
  return nth(0n, benv);
}

/** Extracts the local gradual type environment from slot 1 of a BCE environment (`benv`). */
export function xaO2BceEnvTenv(benv: unknown): unknown {
  return nth(1n, benv);
}

/** Extracts the proven non-negative (`>= 0`) variable set from slot 2 of a BCE environment (`benv`). */
export function xaO2BceEnvGe0(benv: unknown): unknown {
  return nth(2n, benv);
}

/** Extracts the `var <= (len ctr)` relation map from slot 3 of a BCE environment (`benv`). */
export function xaO2BceEnvLelen(benv: unknown): unknown {
  return nth(3n, benv);
}

/** Extracts the strict upper-bound (`var < bnd`) map from slot 4 of a BCE environment (`benv`). */
export function xaO2BceEnvLtbnd(benv: unknown): unknown {
  return nth(4n, benv);
}

/** Extracts the proven constant upper-bound (`var <= k`) map from slot 5 of a BCE environment (`benv`). */
export function xaO2BceEnvMaxk(benv: unknown): unknown {
  return nth(5n, benv);
}

/** Constructs a 6-slot BCE path-refinement environment `(shad tenv ge0 lelen ltbnd maxk)`. */
export function xaO2BceEnvMk(shad: unknown, tenv: unknown, ge0: unknown, lelen: unknown, ltbnd: unknown, maxk: unknown): unknown {
  return [shad, tenv, ge0, lelen, ltbnd, maxk];
}

/**
 * Maps container type predicates (`stringp`, `vecp`, `*-vecp`, `slicep`) to the container type they refine
 * on true paths.
 */
export function xaO2BcePredTyp(hn: unknown): unknown {
  if (al_equal(hn, "stringp")) {
    return "str";
  } else if (al_equal(hn, "vecp")) {
    return "vec";
  } else if (al_equal(hn, "i64-vecp")) {
    return "i64-vec";
  } else if (al_equal(hn, "f64p")) {
    return "f64";
  } else if (al_equal(hn, "f64-vecp")) {
    return "f64-vec";
  } else if (al_equal(hn, "f32-vecp")) {
    return "f32-vec";
  } else if (al_equal(hn, "i32-vecp")) {
    return "i32-vec";
  } else if (al_equal(hn, "u8-vecp")) {
    return "u8-vec";
  } else if (al_equal(hn, "slicep")) {
    return "slice";
  } else {
    return null;
  }
}

/** Records a strict upper-bound relation `nm < bnd` (`('var . v)` or `('len . ctr)`) in `ltbnd`. */
export function xaO2BceAddLtbnd(nm: unknown, bnd: unknown, ltbnd: unknown): unknown {
  const cur = xaSbGetVal(nm, ltbnd);
  return xaAvlPut(nm, cons(bnd, cur), ltbnd);
}

/** Records that integer variable `nm <= (len vk)` in `lelen`, deduplicating container names. */
export function xaO2BceAddLelen(nm: unknown, vk: unknown, lelen: unknown): unknown {
  const cur = xaSbGetVal(nm, lelen);
  if (al_truthy(xaStrInListP(vk, cur))) {
    return lelen;
  } else {
    return xaAvlPut(nm, cons(vk, cur), lelen);
  }
}

/** Tightens a variable's proven constant upper bound `nm <= k` in `maxk` when `k` is within safe fixnum limits. */
export function xaO2BceAddMaxk(nm: unknown, k: unknown, maxk: unknown): unknown {
  if (((numberp(k) === null) || (k < -1048576n) || (k > 1000000000n))) {
    return maxk;
  } else {
    const v = xaSbGetVal(nm, maxk);
    if (((!(v === null)) && numberp(v) && (v <= k))) {
      return maxk;
    } else {
      return xaAvlPut(nm, k, maxk);
    }
  }
}

/** Normalizes comparison ops (`<`, `<=`, `>`, `>=`, `=`, and `fx*` variants) under branch truth polarity `wt`. */
export function xaO2BceCmpOp(hn: unknown, wt: unknown): unknown {
  if ((al_equal(hn, "fx<") || al_equal(hn, "<"))) {
    if (al_truthy(wt)) {
      return sym("lt");
    } else {
      return sym("ge");
    }
  } else if ((al_equal(hn, "fx<=") || al_equal(hn, "<="))) {
    if (al_truthy(wt)) {
      return sym("le");
    } else {
      return sym("gt");
    }
  } else if ((al_equal(hn, "fx>") || al_equal(hn, ">"))) {
    if (al_truthy(wt)) {
      return sym("gt");
    } else {
      return sym("le");
    }
  } else if ((al_equal(hn, "fx>=") || al_equal(hn, ">="))) {
    if (al_truthy(wt)) {
      return sym("ge");
    } else {
      return sym("lt");
    }
  } else if ((al_truthy(wt) && (al_equal(hn, "fx=") || al_equal(hn, "=")))) {
    return sym("eq");
  } else {
    return null;
  }
}

/** Tests whether a comparison builtin is a fixnum-only `fx*` comparison (which also refines operands to `i64`). */
export function xaO2BceFxCmpOpP(hn: unknown): unknown {
  return (
    al_equal(hn, "fx<") ||
    (al_equal(hn, "fx<=") || (al_equal(hn, "fx>") || (al_equal(hn, "fx>=") || al_equal(hn, "fx="))))
  );
}

/** Checks whether a variable is already proven to be a fixnum (via `tenv=1` or membership in `ge0`). */
export function xaO2BceKnownFixP(nm: unknown, benv: unknown): unknown {
  return (
    al_equal(xaTypEnvGet(nm, xaO2BceEnvTenv(benv)), 1n)
      ? true
      : xaO2BceAvlTrue(nm, xaO2BceEnvGe0(benv))
  );
}

/** Recognizes an unshadowed `(<len-op> ctr)` call on an unmutated variable and returns `(ctr-type . var-name)`. */
export function xaO2BceLenCallVar(expr: unknown, shad: unknown, funs: unknown, mset: unknown): unknown {
  if ((pairp(expr) && symbolp(head(expr)) && pairp(tail(expr)) && (tail(tail(expr)) === null))) {
    const hn = al_str(head(expr));
    const a0 = nth(1n, expr);
    const ltp = xaO2BceLenOpTyp(hn);
    if (((!(ltp === null)) &&
      al_truthy(xaO2BceUnshadBiP(hn, shad, funs)) &&
      symbolp(a0) &&
      (!(al_equal(al_str(a0), "t"))) &&
      (!(al_equal(al_str(a0), "nil"))) &&
      (xaSbHasP(al_str(a0), mset) === null))) {
      return cons(ltp, al_str(a0));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Path-refines `benv` from an `e1 < e2` or `e1 <= e2` fact (deriving `ge0`, `maxk`, `lelen`, and `ltbnd`
 * including `len - k`).
 */
export function xaO2BceNarrowCmpLt(cop: unknown, isfx: unknown, e1: unknown, e2: unknown, benv: unknown, funs: unknown, mset: unknown): unknown {
  const shad = xaO2BceEnvShad(benv);
  const tenv = xaO2BceEnvTenv(benv);
  const ge0 = xaO2BceEnvGe0(benv);
  const lelen = xaO2BceEnvLelen(benv);
  const ltbnd = xaO2BceEnvLtbnd(benv);
  const maxk = xaO2BceEnvMaxk(benv);
  if ((numberp(e1) && al_truthy(xaFixnumFits(e1)))) {
    if ((symbolp(e2) && (xaSbHasP(al_str(e2), mset) === null))) {
      const nm2 = al_str(e2);
      const ntenv2 = (al_truthy(isfx) ? xaAvlPut(nm2, 1n, tenv) : tenv);
      const nge2 = (
        ((al_truthy(isfx) || al_truthy(xaO2BceKnownFixP(nm2, benv))) &&
          ((al_eq(cop, sym("lt")) && (e1 >= -1n)) || (al_eq(cop, sym("le")) && (e1 >= 0n))))
          ? xaAvlPut(nm2, true, ge0)
          : ge0
      );
      return xaO2BceEnvMk(shad, ntenv2, nge2, lelen, ltbnd, maxk);
    } else {
      return benv;
    }
  } else if (((symbolp(e1) === null) || (!(xaSbHasP(al_str(e1), mset) === null)))) {
    return benv;
  } else {
    const nm = al_str(e1);
    const ntenv = (al_truthy(isfx) ? xaAvlPut(nm, 1n, tenv) : tenv);
    const isfix = (al_truthy(isfx) ? isfx : xaO2BceKnownFixP(nm, benv));
    if ((numberp(e2) && al_truthy(xaFixnumFits(e2)))) {
      const ub = (al_eq(cop, sym("lt")) ? (e2 - 1n) : e2);
      return xaO2BceEnvMk(shad, ntenv, ge0, lelen, ltbnd, (al_truthy(isfix) ? xaO2BceAddMaxk(nm, ub, maxk) : maxk));
    } else if (symbolp(e2)) {
      const nltb = (
        (xaSbHasP(al_str(e2), mset) === null)
          ? xaO2BceAddLtbnd(nm, cons(sym("var"), al_str(e2)), ltbnd)
          : ltbnd
      );
      return xaO2BceEnvMk(shad, ntenv, ge0, lelen, nltb, maxk);
    } else {
      const lc = xaO2BceLenCallVar(e2, shad, funs, mset);
      if ((!(lc === null))) {
        const nlel = (al_truthy(isfix) ? xaO2BceAddLelen(nm, tail(lc), lelen) : lelen);
        return xaO2BceEnvMk(shad, ntenv, ge0, nlel, xaO2BceAddLtbnd(nm, cons(sym("len"), tail(lc)), ltbnd), maxk);
      } else if ((pairp(e2) && symbolp(head(e2)) && al_equal(xaListLen(tail(e2)), 2n))) {
        const rhn = al_str(head(e2));
        if (((al_equal(rhn, "fx-") || al_equal(rhn, "-")) && al_truthy(xaO2BceUnshadBiP(rhn, shad, funs)))) {
          const ra0 = nth(1n, e2);
          const rk = nth(2n, e2);
          if ((numberp(rk) && (rk >= 0n) && al_truthy(xaFixnumFits(rk)))) {
            const rlc = xaO2BceLenCallVar(ra0, shad, funs, mset);
            if ((!(rlc === null))) {
              const nlel = (al_truthy(isfix) ? xaO2BceAddLelen(nm, tail(rlc), lelen) : lelen);
              return xaO2BceEnvMk(shad, ntenv, ge0, nlel, xaO2BceAddLtbnd(nm, cons(sym("len"), tail(rlc)), ltbnd), maxk);
            } else if ((symbolp(ra0) &&
              (xaSbHasP(al_str(ra0), mset) === null) &&
              al_truthy(xaO2BceAvlTrue(al_str(ra0), ge0)))) {
              return xaO2BceEnvMk(shad, ntenv, ge0, lelen, xaO2BceAddLtbnd(nm, cons(sym("var"), al_str(ra0)), ltbnd), maxk);
            } else {
              return xaO2BceEnvMk(shad, ntenv, ge0, lelen, ltbnd, maxk);
            }
          } else {
            return xaO2BceEnvMk(shad, ntenv, ge0, lelen, ltbnd, maxk);
          }
        } else {
          return xaO2BceEnvMk(shad, ntenv, ge0, lelen, ltbnd, maxk);
        }
      } else {
        return xaO2BceEnvMk(shad, ntenv, ge0, lelen, ltbnd, maxk);
      }
    }
  }
}

/** Path-refines `benv` from an `e1 = e2` equality against a non-negative constant or container `(len ctr)`. */
export function xaO2BceNarrowCmpEq(isfx: unknown, e1: unknown, e2: unknown, benv: unknown, funs: unknown, mset: unknown): unknown {
  const shad = xaO2BceEnvShad(benv);
  const tenv = xaO2BceEnvTenv(benv);
  const ge0 = xaO2BceEnvGe0(benv);
  const lelen = xaO2BceEnvLelen(benv);
  const maxk = xaO2BceEnvMaxk(benv);
  if ((symbolp(e1) &&
    (xaSbHasP(al_str(e1), mset) === null) &&
    numberp(e2) &&
    (e2 >= 0n) &&
    al_truthy(xaFixnumFits(e2)))) {
    const nm = al_str(e1);
    const ntenv = (al_truthy(isfx) ? xaAvlPut(nm, 1n, tenv) : tenv);
    if ((al_truthy(isfx) || al_truthy(xaO2BceKnownFixP(nm, benv)))) {
      return xaO2BceEnvMk(shad, ntenv, xaAvlPut(nm, true, ge0), lelen, xaO2BceEnvLtbnd(benv), xaO2BceAddMaxk(nm, e2, maxk));
    } else {
      return benv;
    }
  } else if ((symbolp(e2) &&
    (xaSbHasP(al_str(e2), mset) === null) &&
    numberp(e1) &&
    (e1 >= 0n) &&
    al_truthy(xaFixnumFits(e1)))) {
    const nm = al_str(e2);
    const ntenv = (al_truthy(isfx) ? xaAvlPut(nm, 1n, tenv) : tenv);
    if ((al_truthy(isfx) || al_truthy(xaO2BceKnownFixP(nm, benv)))) {
      return xaO2BceEnvMk(shad, ntenv, xaAvlPut(nm, true, ge0), lelen, xaO2BceEnvLtbnd(benv), xaO2BceAddMaxk(nm, e1, maxk));
    } else {
      return benv;
    }
  } else {
    const lc2 = (
      (symbolp(e1) && (xaSbHasP(al_str(e1), mset) === null))
        ? xaO2BceLenCallVar(e2, shad, funs, mset)
        : null
    );
    if ((!(lc2 === null))) {
      const nm = al_str(e1);
      const ntenv = (al_truthy(isfx) ? xaAvlPut(nm, 1n, tenv) : tenv);
      if ((al_truthy(isfx) || al_truthy(xaO2BceKnownFixP(nm, benv)))) {
        return xaO2BceEnvMk(shad, ntenv, xaAvlPut(nm, true, ge0), xaO2BceAddLelen(nm, tail(lc2), lelen), xaO2BceEnvLtbnd(benv), maxk);
      } else {
        return benv;
      }
    } else {
      const lc1 = (
        (symbolp(e2) && (xaSbHasP(al_str(e2), mset) === null))
          ? xaO2BceLenCallVar(e1, shad, funs, mset)
          : null
      );
      if ((!(lc1 === null))) {
        const nm = al_str(e2);
        const ntenv = (al_truthy(isfx) ? xaAvlPut(nm, 1n, tenv) : tenv);
        if ((al_truthy(isfx) || al_truthy(xaO2BceKnownFixP(nm, benv)))) {
          return xaO2BceEnvMk(shad, ntenv, xaAvlPut(nm, true, ge0), xaO2BceAddLelen(nm, tail(lc1), lelen), xaO2BceEnvLtbnd(benv), maxk);
        } else {
          return benv;
        }
      } else {
        return benv;
      }
    }
  }
}

/** Explicit-stack path-refiner propagating `and`/`or`/`not`, container predicates, and integer comparisons into `benv`. */
export function xaO2BceNarrowLoop(wl: unknown, benv: unknown, funs: unknown, mset: unknown): unknown {
  if ((wl === null)) {
    return benv;
  } else {
    const it = head(wl);
    const rem = tail(wl);
    const e = head(it);
    const wt = tail(it);
    if (((pairp(e) === null) || (symbolp(head(e)) === null))) {
      return xaO2BceNarrowLoop(rem, benv, funs, mset);
    } else {
      const hn = al_str(head(e));
      const args = tail(e);
      const shad = xaO2BceEnvShad(benv);
      if ((al_truthy(wt) && al_equal(hn, "and"))) {
        return xaO2BceNarrowLoop(xaAirOptKdAddRefAliases(reverse(args), true, rem), benv, funs, mset);
      } else if (((wt === null) && al_equal(hn, "or"))) {
        return xaO2BceNarrowLoop(xaAirOptKdAddRefAliases(reverse(args), null, rem), benv, funs, mset);
      } else if (((al_equal(hn, "not") || al_equal(hn, "null")) &&
        pairp(args) &&
        (tail(args) === null) &&
        al_truthy(xaO2BceUnshadBiP(hn, shad, funs)))) {
        return xaO2BceNarrowLoop(cons(cons(head(args), al_bool((wt === null))), rem), benv, funs, mset);
      } else if ((xaO2BceUnshadBiP(hn, shad, funs) === null)) {
        return xaO2BceNarrowLoop(rem, benv, funs, mset);
      } else {
        const pt = ((al_truthy(wt) && pairp(args) && (tail(args) === null)) ? xaO2BcePredTyp(hn) : null);
        if (((!(pt === null)) && symbolp(head(args)) && (xaSbHasP(al_str(head(args)), mset) === null))) {
          const nbenv = xaO2BceEnvMk(shad, xaAvlPut(al_str(head(args)), pt, xaO2BceEnvTenv(benv)), xaO2BceEnvGe0(benv), xaO2BceEnvLelen(benv), xaO2BceEnvLtbnd(benv), xaO2BceEnvMaxk(benv));
          return xaO2BceNarrowLoop(rem, nbenv, funs, mset);
        } else if (al_equal(xaListLen(args), 2n)) {
          const cop = xaO2BceCmpOp(hn, wt);
          if ((cop === null)) {
            return xaO2BceNarrowLoop(rem, benv, funs, mset);
          } else {
            const isfx = xaO2BceFxCmpOpP(hn);
            const nbenv = ((al_eq(cop, sym("lt")) || al_eq(cop, sym("le"))) ? xaO2BceNarrowCmpLt(cop, isfx, head(args), nth(1n, args), benv, funs, mset) : (al_eq(cop, sym("gt")) ? xaO2BceNarrowCmpLt(sym("lt"), isfx, nth(1n, args), head(args), benv, funs, mset) : (al_eq(cop, sym("ge")) ? xaO2BceNarrowCmpLt(sym("le"), isfx, nth(1n, args), head(args), benv, funs, mset) : xaO2BceNarrowCmpEq(isfx, head(args), nth(1n, args), benv, funs, mset))));
            return xaO2BceNarrowLoop(rem, nbenv, funs, mset);
          }
        } else {
          return xaO2BceNarrowLoop(rem, benv, funs, mset);
        }
      }
    }
  }
}

/** Refines `benv` along the true (`wt=t`) or false (`wt=nil`) branch of a condition expression `tst`. */
export function xaO2BceNarrow(tst: unknown, wt: unknown, benv: unknown, funs: unknown, mset: unknown): unknown {
  return xaO2BceNarrowLoop([cons(tst, wt)], benv, funs, mset);
}

/** Checks whether a variable has an upper bound (`lelen`, `maxk`, or `ltbnd`) preventing `i + k` fixnum overflow. */
export function xaO2BceVarBoundedP(nm: unknown, benv: unknown): unknown {
  if ((al_truthy(xaO2BceAvlTrue(nm, xaO2BceEnvLelen(benv))) ||
    al_truthy(xaO2BceAvlTrue(nm, xaO2BceEnvMaxk(benv))))) {
    return true;
  } else {
    const hit = xaAvlGet(nm, xaO2BceEnvLtbnd(benv));
    if (((hit === null) || (tail(hit) === null))) {
      return null;
    } else {
      return xaO2BceLtbndBoundedP(tail(hit), benv);
    }
  }
}

/** Checks whether any `ltbnd` target of a variable is a container length or itself upper-bounded in `lelen`/`maxk`. */
export function xaO2BceLtbndBoundedP(bnds: unknown, benv: unknown): unknown {
  if ((bnds === null)) {
    return null;
  } else {
    const b = head(bnds);
    if (al_eq(head(b), sym("len"))) {
      return true;
    } else {
      const bnm = tail(b);
      if ((al_truthy(xaO2BceAvlTrue(bnm, xaO2BceEnvLelen(benv))) ||
        al_truthy(xaO2BceAvlTrue(bnm, xaO2BceEnvMaxk(benv))))) {
        return true;
      } else {
        return xaO2BceLtbndBoundedP(tail(bnds), benv);
      }
    }
  }
}

/**
 * Checks whether an operand is bounded above (safe fixnum constant, bounded variable, or length call) so `+
 * k` cannot overflow.
 */
export function xaO2BceExprBoundedP(expr: unknown, benv: unknown, funs: unknown, mset: unknown): unknown {
  if (numberp(expr)) {
    return (al_truthy(xaFixnumFits(expr)) ? al_bool((expr <= 1000000000000n)) : null);
  } else if (symbolp(expr)) {
    return xaO2BceVarBoundedP(al_str(expr), benv);
  } else if ((pairp(expr) && symbolp(head(expr)) && pairp(tail(expr)) && (tail(tail(expr)) === null))) {
    const hn = al_str(head(expr));
    return (al_truthy(xaO2BceGe0LenOpP(hn)) ? xaO2BceUnshadBiP(hn, xaO2BceEnvShad(benv), funs) : null);
  } else {
    return null;
  }
}

/** Proves `(+ a k) >= 0` without fixnum overflow when `a` is non-negative/bounded and `0 <= k <= 1024`. */
export function xaO2BceAddGe0PairP(a: unknown, k: unknown, benv: unknown, funs: unknown, mset: unknown): unknown {
  if (((numberp(k) === null) || (k < 0n) || (xaFixnumFits(k) === null))) {
    return null;
  } else if (numberp(a)) {
    return (
      (a >= 0n)
        ? (
          al_truthy(xaFixnumFits(a))
            ? (() => {
              const s = (a + k);
              return ((s >= 0n) ? xaFixnumFits(s) : null);
            })()
            : null
        )
        : null
    );
  } else {
    return (
      (k <= 1024n)
        ? (
          al_truthy(xaO2BceExprBoundedP(a, benv, funs, mset))
            ? (symbolp(a) ? xaO2BceAvlTrue(al_str(a), xaO2BceEnvGe0(benv)) : pairp(a))
            : null
        )
        : null
    );
  }
}

/**
 * Proves an argument expression is statically `>= 0` (non-negative constant, `ge0` var, length call, or
 * bounded `a + k`).
 */
export function xaO2BceArgGe0P(expr: unknown, benv: unknown, funs: unknown, mset: unknown): unknown {
  if (numberp(expr)) {
    return ((expr >= 0n) ? xaFixnumFits(expr) : null);
  } else if (symbolp(expr)) {
    return xaO2BceAvlTrue(al_str(expr), xaO2BceEnvGe0(benv));
  } else if (((pairp(expr) === null) || (symbolp(head(expr)) === null))) {
    return null;
  } else {
    const hn = al_str(head(expr));
    const args = tail(expr);
    const argc = xaListLen(args);
    if ((xaO2BceUnshadBiP(hn, xaO2BceEnvShad(benv), funs) === null)) {
      return null;
    } else if (al_equal(argc, 1n)) {
      return xaO2BceGe0LenOpP(hn);
    } else if ((al_equal(argc, 2n) && (al_equal(hn, "fx+") || al_equal(hn, "+")))) {
      return al_or(
        xaO2BceAddGe0PairP(head(args), nth(1n, args), benv, funs, mset),
        () => xaO2BceAddGe0PairP(nth(1n, args), head(args), benv, funs, mset)
      );
    } else {
      return null;
    }
  }
}

/** Collects `(ctr-type . ctr-var)` pairs proving `expr <= (len ctr)` (handling `(len v)`, `lelen` vars, and `x - c`). */
export function xaO2BceExprLelenPairs(expr: unknown, benv: unknown, funs: unknown, mset: unknown): unknown {
  const lc = xaO2BceLenCallVar(expr, xaO2BceEnvShad(benv), funs, mset);
  if ((!(lc === null))) {
    return [lc];
  } else if (symbolp(expr)) {
    const hit = xaAvlGet(al_str(expr), xaO2BceEnvLelen(benv));
    if ((hit === null)) {
      return null;
    } else {
      return xaO2BceWrapAnyVars(tail(hit), null);
    }
  } else if ((pairp(expr) && symbolp(head(expr)) && al_equal(xaListLen(tail(expr)), 2n))) {
    const hn = al_str(head(expr));
    if (((al_equal(hn, "fx-") || al_equal(hn, "-")) &&
      al_truthy(xaO2BceUnshadBiP(hn, xaO2BceEnvShad(benv), funs)))) {
      const c = nth(2n, expr);
      if ((numberp(c) && (c >= 0n) && (c <= 1024n))) {
        const a0 = nth(1n, expr);
        const lc0 = xaO2BceLenCallVar(a0, xaO2BceEnvShad(benv), funs, mset);
        if ((!(lc0 === null))) {
          return [lc0];
        } else if (symbolp(a0)) {
          const hit = xaAvlGet(al_str(a0), xaO2BceEnvLelen(benv));
          if (((!(hit === null)) && al_truthy(xaO2BceAvlTrue(al_str(a0), xaO2BceEnvGe0(benv))))) {
            return xaO2BceWrapAnyVars(tail(hit), null);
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
  } else {
    return null;
  }
}

/** Wraps bare container variable names as `("any" . var)` pairs for uniform `lelen` matching. */
export function xaO2BceWrapAnyVars(vs: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return acc;
  } else {
    return xaO2BceWrapAnyVars(tail(vs), cons(cons("any", head(vs)), acc));
  }
}

/**
 * Verifies an argument's `lelen` proof matches container argument `vnm` and confirms `vnm` has a valid
 * indexed container type.
 */
export function xaO2BceLelenMatchVkP(pairs: unknown, vnm: unknown, pt_k: unknown, tenv: unknown): unknown {
  if ((pairs === null)) {
    return null;
  } else {
    const p = head(pairs);
    const ltp = head(p);
    const lvn = tail(p);
    if (al_equal(lvn, vnm)) {
      if (al_truthy(xaO2BceCtrTypP(pt_k))) {
        return true;
      } else if (((!(al_equal(ltp, "any"))) && al_truthy(xaO2BceCtrTypP(ltp)))) {
        return true;
      } else {
        const thit = xaAvlGet(vnm, tenv);
        return ((!(thit === null)) ? xaO2BceCtrTypP(tail(thit)) : null);
      }
    } else {
      return xaO2BceLelenMatchVkP(tail(pairs), vnm, pt_k, tenv);
    }
  }
}

/** Builds an AVL set of shadowed variable names to purge stale relational BCE facts. */
export function xaO2BceNamesToSet(names: unknown, acc: unknown): unknown {
  if (((names === null) || (pairp(names) === null))) {
    return acc;
  } else {
    const x = head(names);
    const nacc = (symbolp(x) ? xaAvlPut(al_str(x), true, acc) : (stringp(x) ? xaAvlPut(x, true, acc) : acc));
    return xaO2BceNamesToSet(tail(names), nacc);
  }
}

/** Removes shadowed container variable names from one variable's `lelen` target list. */
export function xaO2BceFilterLelenVals(vs: unknown, badset: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return reverse(acc);
  } else {
    const v = head(vs);
    return xaO2BceFilterLelenVals(tail(vs), badset, ((xaSbHasP(v, badset) === null) ? cons(v, acc) : acc));
  }
}

/** Removes bounds referencing shadowed variables from one variable's `ltbnd` target list. */
export function xaO2BceFilterLtbndVals(bs: unknown, badset: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return reverse(acc);
  } else {
    const b = head(bs);
    return xaO2BceFilterLtbndVals(tail(bs), badset, ((xaSbHasP(tail(b), badset) === null) ? cons(b, acc) : acc));
  }
}

/** Prunes invalidated variables from each key's `ltbnd` or `lelen` fact list in a BCE map, dropping keys whose entries empty out. */
export function xaO2BcePurgeKeys(ks: unknown, tr: unknown, islt: unknown, badset: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const val = (tr.get(k) ?? null);
    if ((val === null)) {
      return xaO2BcePurgeKeys(tail(ks), tr, islt, badset, acc);
    } else {
      const fval = (
        al_truthy(islt)
          ? xaO2BceFilterLtbndVals(val, badset, null)
          : xaO2BceFilterLelenVals(val, badset, null)
      );
      const nacc = (al_equal(fval, val) ? acc : ((fval === null) ? xaO2BceDelKey(acc, k) : xaAvlPut(k, fval, acc)));
      return xaO2BcePurgeKeys(tail(ks), tr, islt, badset, nacc);
    }
  }
}

/** Purges all relational `lelen`/`ltbnd` facts targeting any variable in `names` when those names are rebound. */
export function xaO2BcePurgeTargetsBenv(names: unknown, benv: unknown): unknown {
  const olel = xaO2BceEnvLelen(benv);
  const oltb = xaO2BceEnvLtbnd(benv);
  if (((olel === null) && (oltb === null))) {
    return benv;
  } else {
    const badset = xaO2BceNamesToSet(names, null);
    if ((badset === null)) {
      return benv;
    } else {
      const nlel = ((olel === null) ? null : xaO2BcePurgeKeys(mapKeys(olel), olel, null, badset, olel));
      const nltb = ((oltb === null) ? null : xaO2BcePurgeKeys(mapKeys(oltb), oltb, true, badset, oltb));
      if ((al_eq(nlel, olel) && al_eq(nltb, oltb))) {
        return benv;
      } else {
        return xaO2BceEnvMk(xaO2BceEnvShad(benv), xaO2BceEnvTenv(benv), xaO2BceEnvGe0(benv), nlel, nltb, xaO2BceEnvMaxk(benv));
      }
    }
  }
}

/** Clears all direct `tenv`/`ge0`/`lelen`/`ltbnd`/`maxk` facts for newly bound/shadowed variable names in `benv`. */
export function xaO2BceClearNamesBenv(names: unknown, benv: unknown): unknown {
  if (((names === null) || (pairp(names) === null))) {
    return benv;
  } else {
    const x = head(names);
    const nm = (symbolp(x) ? al_str(x) : (stringp(x) ? x : null));
    if ((nm === null)) {
      return xaO2BceClearNamesBenv(tail(names), benv);
    } else {
      const nshad = xaAvlPut(nm, true, xaO2BceEnvShad(benv));
      const ntenv = xaAvlPut(nm, 0n, xaO2BceEnvTenv(benv));
      const nge0 = xaO2BceDelKey(xaO2BceEnvGe0(benv), nm);
      const nlel = xaO2BceDelKey(xaO2BceEnvLelen(benv), nm);
      const nltb = xaO2BceDelKey(xaO2BceEnvLtbnd(benv), nm);
      const nmx = xaO2BceDelKey(xaO2BceEnvMaxk(benv), nm);
      return xaO2BceClearNamesBenv(tail(names), xaO2BceEnvMk(nshad, ntenv, nge0, nlel, nltb, nmx));
    }
  }
}

/** Soundly updates `benv` on lexical rebinding by clearing direct facts and purging relational bounds on shadowed names. */
export function xaO2BceShadowNamesBenv(names: unknown, mset: unknown, benv: unknown): unknown {
  return xaO2BcePurgeTargetsBenv(names, xaO2BceClearNamesBenv(names, benv));
}

/**
 * Propagates gradual type, `ge0`, `lelen`, `ltbnd`, and `maxk` facts from an unmutated `let`/`let*` RHS
 * into `cur-benv`.
 */
export function xaO2BceBindOneFact(vn: unknown, rhs: unknown, outerBenv: unknown, curBenv: unknown, tstate: unknown, funs: unknown, mset: unknown): unknown {
  if ((!(xaSbHasP(vn, mset) === null))) {
    return curBenv;
  } else {
    const rt = xaTypInferVal(rhs, xaO2BceEnvTenv(outerBenv), tstate);
    const ntenv = xaAvlPut(vn, rt, xaO2BceEnvTenv(curBenv));
    const nge0 = (
      al_truthy(xaO2BceArgGe0P(rhs, outerBenv, funs, mset))
        ? xaAvlPut(vn, true, xaO2BceEnvGe0(curBenv))
        : xaO2BceEnvGe0(curBenv)
    );
    const ps = xaO2BceExprLelenPairs(rhs, outerBenv, funs, mset);
    const nlel = xaO2BceAddLelenList(vn, ps, xaO2BceEnvLelen(curBenv));
    const nltb = (
      (symbolp(rhs) && (xaSbHasP(al_str(rhs), mset) === null))
        ? (() => {
          const rhit = xaAvlGet(al_str(rhs), xaO2BceEnvLtbnd(outerBenv));
          if (((rhit === null) || (tail(rhit) === null))) {
            return xaO2BceEnvLtbnd(curBenv);
          } else {
            return xaAvlPut(vn, tail(rhit), xaO2BceEnvLtbnd(curBenv));
          }
        })()
        : xaO2BceEnvLtbnd(curBenv)
    );
    const nmx = ((numberp(rhs) && al_truthy(xaFixnumFits(rhs))) ? xaO2BceAddMaxk(vn, rhs, xaO2BceEnvMaxk(curBenv)) : ((symbolp(rhs) && (xaSbHasP(al_str(rhs), mset) === null)) ? (() => {
      const mhit = xaAvlGet(al_str(rhs), xaO2BceEnvMaxk(outerBenv));
      if (((!(mhit === null)) && numberp(tail(mhit)))) {
        return xaO2BceAddMaxk(vn, tail(mhit), xaO2BceEnvMaxk(curBenv));
      } else {
        return xaO2BceEnvMaxk(curBenv);
      }
    })() : xaO2BceEnvMaxk(curBenv)));
    return xaO2BceEnvMk(xaO2BceEnvShad(curBenv), ntenv, nge0, nlel, nltb, nmx);
  }
}

/** Inserts every container variable from a list of `lelen` pairs into `vn`'s `lelen` entry. */
export function xaO2BceAddLelenList(vn: unknown, ps: unknown, lelen: unknown): unknown {
  if ((ps === null)) {
    return lelen;
  } else {
    return xaO2BceAddLelenList(vn, tail(ps), xaO2BceAddLelen(vn, tail(head(ps)), lelen));
  }
}

/** Counts occurrences of variable `nm` in a `let` binding list to guard against duplicate-binder unsoundness. */
export function xaO2BceCountBnd(bnds: unknown, nm: unknown, cnt: unknown): unknown {
  if ((bnds === null)) {
    return cnt;
  } else if (al_equal(al_str(xaMacBndVar(head(bnds))), nm)) {
    return xaO2BceCountBnd(tail(bnds), nm, (cnt + 1n));
  } else {
    return xaO2BceCountBnd(tail(bnds), nm, cnt);
  }
}

/** Propagates BCE facts across all non-duplicate parallel `let` bindings. */
export function xaO2BceBindLetFacts(bnds: unknown, allb: unknown, outerBenv: unknown, curBenv: unknown, tstate: unknown, funs: unknown, mset: unknown): unknown {
  if ((bnds === null)) {
    return curBenv;
  } else {
    const b0 = head(bnds);
    if (((pairp(b0) === null) || (pairp(tail(b0)) === null))) {
      return xaO2BceBindLetFacts(tail(bnds), allb, outerBenv, curBenv, tstate, funs, mset);
    } else {
      const vn = al_str(xaMacBndVar(b0));
      const nb = (
        (xaO2BceCountBnd(allb, vn, 0n) > 1n)
          ? curBenv
          : xaO2BceBindOneFact(vn, nth(1n, b0), outerBenv, curBenv, tstate, funs, mset)
      );
      return xaO2BceBindLetFacts(tail(bnds), allb, outerBenv, nb, tstate, funs, mset);
    }
  }
}

/**
 * Checks that a self-recursive call passes both bound parameter `j` and container parameter `k` unchanged
 * and unshadowed.
 */
export function xaO2BceSelfPairOkP(args: unknown, pnames: unknown, j: unknown, k: unknown, pshad: unknown): unknown {
  const pnj = nth(j, pnames);
  const pnk = nth(k, pnames);
  const aj = nth(j, args);
  const ak = nth(k, args);
  return (
    symbolp(aj) &&
    (
      al_equal(al_str(aj), pnj) &&
      (
        al_bool((xaSbHasP(pnj, pshad) === null)) &&
        (symbolp(ak) && (al_equal(al_str(ak), pnk) && al_bool((xaSbHasP(pnk, pshad) === null))))
      )
    )
  );
}

/** Retains only `(j . k)` `lelen` candidate pairs that a self-recursive call preserves unchanged. */
export function xaO2BceSelfFilterLelen(pairs: unknown, args: unknown, pnames: unknown, pshad: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return reverse(acc);
  } else {
    const pr = head(pairs);
    if (al_truthy(xaO2BceSelfPairOkP(args, pnames, head(pr), tail(pr), pshad))) {
      return xaO2BceSelfFilterLelen(tail(pairs), args, pnames, pshad, cons(pr, acc));
    } else {
      return xaO2BceSelfFilterLelen(tail(pairs), args, pnames, pshad, acc);
    }
  }
}

/** Filters `(j . k)` `lelen` candidate pairs against an external call site's proven `arg_j <= (len arg_k)` facts. */
export function xaO2BceFilterExtLelen(pairs: unknown, args: unknown, ptypes: unknown, benv: unknown, funs: unknown, mset: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return reverse(acc);
  } else {
    const pr = head(pairs);
    const j = head(pr);
    const k = tail(pr);
    const ak = nth(k, args);
    const ok = (
      symbolp(ak)
        ? (() => {
          const vnm = al_str(ak);
          return (
            (!(al_equal(vnm, "t")))
              ? (
                (!(al_equal(vnm, "nil")))
                  ? (
                    (xaSbHasP(vnm, mset) === null)
                      ? (() => {
                        const ps = xaO2BceExprLelenPairs(nth(j, args), benv, funs, mset);
                        const pt_k = ((ptypes === null) ? 0n : nth(k, ptypes));
                        return xaO2BceLelenMatchVkP(ps, vnm, pt_k, xaO2BceEnvTenv(benv));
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
    if (al_truthy(ok)) {
      return xaO2BceFilterExtLelen(tail(pairs), args, ptypes, benv, funs, mset, cons(pr, acc));
    } else {
      return xaO2BceFilterExtLelen(tail(pairs), args, ptypes, benv, funs, mset, acc);
    }
  }
}

/** Verifies an incremented loop index `i + k` is guarded by `i < (len ctr)` or `i < bound_j` for a proven `lelen` pair. */
export function xaO2BceSelfLelenUbP(ltb: unknown, pshad: unknown, ge0: unknown, lepairs: unknown, pnames: unknown): unknown {
  if ((ltb === null)) {
    return null;
  } else {
    const b = head(ltb);
    if (al_eq(head(b), sym("len"))) {
      if ((al_truthy(xaStrInListP(tail(b), pnames)) && (xaSbHasP(tail(b), pshad) === null))) {
        return true;
      } else {
        return xaO2BceSelfLelenUbP(tail(ltb), pshad, ge0, lepairs, pnames);
      }
    } else {
      const bj = tail(b);
      if (((xaSbHasP(bj, pshad) === null) &&
        al_truthy(xaO2BceAvlTrue(bj, ge0)) &&
        al_truthy(xaO2BceHasPjInPairsP(bj, pnames, lepairs)))) {
        return true;
      } else {
        return xaO2BceSelfLelenUbP(tail(ltb), pshad, ge0, lepairs, pnames);
      }
    }
  }
}

/** Checks whether parameter name `pj` is the upper-bound variable of any active `(j . k)` `lelen` pair. */
export function xaO2BceHasPjInPairsP(pj: unknown, pnames: unknown, lepairs: unknown): unknown {
  if ((lepairs === null)) {
    return null;
  } else {
    const pr = head(lepairs);
    if (al_equal(nth(head(pr), pnames), pj)) {
      return true;
    } else {
      return xaO2BceHasPjInPairsP(pj, pnames, tail(lepairs));
    }
  }
}

/**
 * Proves a self-recursive step `(fx+ i k)` (`1 <= k <= 1024`) stays `>= 0` without overflow because `i` is
 * `ge0` and upper-bounded (by a parameter's length, a bounded parameter, or a constant `maxk`).
 */
export function xaO2BceSelfStepGe0P(arg: unknown, pn: unknown, pshad: unknown, benv: unknown, lepairs: unknown, funs: unknown, pnames: unknown): unknown {
  if (((pairp(arg) === null) || (symbolp(head(arg)) === null))) {
    return null;
  } else {
    const hn = al_str(head(arg));
    const args = tail(arg);
    if (((!(al_equal(xaListLen(args), 2n))) ||
      (xaO2BceUnshadBiP(hn, xaO2BceEnvShad(benv), funs) === null))) {
      return null;
    } else if ((al_equal(hn, "fx+") || al_equal(hn, "+"))) {
      const a0 = head(args);
      const a1 = nth(1n, args);
      const k = ((symbolp(a0) && al_equal(al_str(a0), pn) && (xaSbHasP(pn, pshad) === null)) ? a1 : ((symbolp(a1) && al_equal(al_str(a1), pn) && (xaSbHasP(pn, pshad) === null)) ? a0 : null));
      if ((numberp(k) && (k >= 1n) && (k <= 1024n))) {
        const lhit = xaAvlGet(pn, xaO2BceEnvLtbnd(benv));
        const ge0 = xaO2BceEnvGe0(benv);
        return (
          al_truthy(xaO2BceAvlTrue(pn, ge0))
            ? al_or(
              xaO2BceAvlTrue(pn, xaO2BceEnvMaxk(benv)),
              () => ((!(lhit === null)) ? xaO2BceSelfLelenUbP(tail(lhit), pshad, ge0, lepairs, pnames) : null)
            )
            : null
        );
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Intersects `ge0` parameter flags on a self-recursive call, allowing unchanged pass-through, `>= 0` const,
 * or guarded `i + k` steps. `ps` walks the parameter names in step with `flags` and `args`; `pnames` stays the
 * whole list, which the step bound check searches.
 */
export function xaO2BceMergeSelfGe0(flags: unknown, args: unknown, ps: unknown, pnames: unknown, pshad: unknown, benv: unknown, lepairs: unknown, funs: unknown, acc: unknown): unknown {
  if ((flags === null)) {
    return reverse(acc);
  } else {
    const flg = head(flags);
    if (al_equal(flg, 0n)) {
      return xaO2BceMergeSelfGe0(tail(flags), tail(args), tail(ps), pnames, pshad, benv, lepairs, funs, cons(0n, acc));
    } else {
      const a0 = head(args);
      const pn = head(ps);
      const ok = (
        (symbolp(a0) && al_equal(al_str(a0), pn) && (xaSbHasP(pn, pshad) === null))
          ? true
          : al_or(
            (numberp(a0) ? ((a0 >= 0n) ? xaFixnumFits(a0) : null) : null),
            () => xaO2BceSelfStepGe0P(a0, pn, pshad, benv, lepairs, funs, pnames)
          )
      );
      return xaO2BceMergeSelfGe0(tail(flags), tail(args), tail(ps), pnames, pshad, benv, lepairs, funs, cons((al_truthy(ok) ? 1n : 0n), acc));
    }
  }
}

/** Intersects `ge0` parameter flags on an external call site using `xa-o2-bce-arg-ge0-p`. */
export function xaO2BceMergeExtGe0(flags: unknown, args: unknown, benv: unknown, funs: unknown, mset: unknown, acc: unknown): unknown {
  if ((flags === null)) {
    return reverse(acc);
  } else {
    const flg = head(flags);
    if (al_equal(flg, 0n)) {
      return xaO2BceMergeExtGe0(tail(flags), tail(args), benv, funs, mset, cons(0n, acc));
    } else {
      const ok = xaO2BceArgGe0P(head(args), benv, funs, mset);
      return xaO2BceMergeExtGe0(tail(flags), tail(args), benv, funs, mset, cons((al_truthy(ok) ? 1n : 0n), acc));
    }
  }
}

/**
 * Marks a function as escaped (first-class value or arity mismatch) in the BCE table, clearing all its
 * range invariants.
 */
export function xaO2BceMarkEsc(nm: unknown, tbl: unknown): unknown {
  const ent = xaSbGetVal(nm, tbl);
  if ((ent === null)) {
    return tbl;
  } else if (al_truthy(nth(0n, ent))) {
    return tbl;
  } else {
    return xaSbPut(nm, [true, nth(1n, ent), null, null, null, null], tbl);
  }
}

/** Return true if every flag in a BCE `ge0` flag list is already `0`. */
export function xaO2BceFlagsAllZeroP(fs: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else if (al_equal(head(fs), 1n)) {
    return null;
  } else {
    return xaO2BceFlagsAllZeroP(tail(fs));
  }
}

/** Records a direct call site against the BCE table in `lelen`, `ge0`, or `both` mode for fixpoint convergence. */
export function xaO2BceRecordCall(hn: unknown, args: unknown, curfn: unknown, mode: unknown, benv: unknown, pshad: unknown, mset: unknown, funs: unknown, finfo: unknown, tstate: unknown, tbl: unknown): unknown {
  const ent = xaSbGetVal(hn, tbl);
  if ((ent === null)) {
    return tbl;
  } else if (al_truthy(nth(0n, ent))) {
    return tbl;
  } else {
    const frec = xaSbGetVal(hn, funs);
    if ((!(al_equal(xaListLen(args), nth(1n, frec))))) {
      return xaO2BceMarkEsc(hn, tbl);
    } else {
      const olel = nth(2n, ent);
      const oge0 = nth(3n, ent);
      const oseen = nth(1n, ent);
      if ((al_truthy(oseen) &&
        (olel === null) &&
        al_truthy(xaO2BceFlagsAllZeroP(oge0)) &&
        (nth(4n, ent) === null) &&
        (nth(5n, ent) === null))) {
        return tbl;
      } else {
        const fi = xaSbGetVal(hn, finfo);
        const pnames = nth(0n, fi);
        const ptypes = nth(1n, fi);
        const rel = xaO2BceRelMerge(hn, args, curfn, ent, pshad, mset, funs, finfo, tstate);
        if (al_eq(mode, sym("both"))) {
          const nlel = ((olel === null) ? null : (al_equal(hn, curfn) ? xaO2BceSelfFilterLelen(olel, args, pnames, pshad, null) : xaO2BceFilterExtLelen(olel, args, ptypes, benv, funs, mset, null)));
          const nge0 = (
            al_equal(hn, curfn)
              ? xaO2BceMergeSelfGe0(oge0, args, pnames, pnames, pshad, benv, nlel, funs, null)
              : xaO2BceMergeExtGe0(oge0, args, benv, funs, mset, null)
          );
          const nseen = (al_truthy(oseen) ? oseen : al_bool((!(al_equal(hn, curfn)))));
          return xaSbPut(hn, xaAppendFast([null, nseen, nlel, nge0], rel), tbl);
        } else if (al_eq(mode, sym("lelen"))) {
          const nlel = ((olel === null) ? null : (al_equal(hn, curfn) ? xaO2BceSelfFilterLelen(olel, args, pnames, pshad, null) : xaO2BceFilterExtLelen(olel, args, ptypes, benv, funs, mset, null)));
          const nseen = (al_truthy(oseen) ? oseen : al_bool((!(al_equal(hn, curfn)))));
          return xaSbPut(hn, xaAppendFast([null, nseen, nlel, oge0], rel), tbl);
        } else {
          const nge0 = (
            al_equal(hn, curfn)
              ? xaO2BceMergeSelfGe0(oge0, args, pnames, pnames, pshad, benv, olel, funs, null)
              : xaO2BceMergeExtGe0(oge0, args, benv, funs, mset, null)
          );
          const nseen = (al_truthy(oseen) ? oseen : al_bool((!(al_equal(hn, curfn)))));
          return xaSbPut(hn, xaAppendFast([null, nseen, olel, nge0], rel), tbl);
        }
      }
    }
  }
}

/** Pushes `and`/`or` operands onto the BCE stack, refining `benv` across short-circuiting left-to-right conditions. */
export function xaO2BcePushAndor(args: unknown, isand: unknown, benv: unknown, pshad: unknown, funs: unknown, mset: unknown, stk: unknown): unknown {
  if ((args === null)) {
    return stk;
  } else if ((tail(args) === null)) {
    return cons([head(args), benv, pshad], stk);
  } else {
    const a0 = head(args);
    const nb = xaO2BceNarrow(a0, isand, benv, funs, mset);
    return xaO2BcePushAndor(tail(args), isand, nb, pshad, funs, mset, cons([a0, benv, pshad], stk));
  }
}

/**
 * Pushes `cond` clauses onto the BCE stack, refining each body with its test true and later clauses with
 * earlier tests false.
 */
export function xaO2BcePushCond(cls: unknown, benv: unknown, pshad: unknown, funs: unknown, globs: unknown, mset: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return xaO2BcePushCond(tail(cls), benv, pshad, funs, globs, mset, stk);
    } else {
      const tst = head(cl);
      const cbody = tail(cl);
      const isdef = xaO2TfCondKwP(tst, xaO2BceEnvShad(benv), funs, globs);
      const tbenv = (al_truthy(isdef) ? benv : xaO2BceNarrow(tst, true, benv, funs, mset));
      const nbenv = (
        (al_truthy(isdef) || al_truthy(xaCondIsDefaultP(tst, xaAvlGet("t", xaO2BceEnvShad(benv)))))
          ? benv
          : xaO2BceNarrow(tst, null, benv, funs, mset)
      );
      const s1 = xaPurePushItems(cbody, tbenv, pshad, stk);
      const s2 = (al_truthy(isdef) ? s1 : cons([tst, benv, pshad], s1));
      return xaO2BcePushCond(tail(cls), nbenv, pshad, funs, globs, mset, s2);
    }
  }
}

/** Pushes `case` clause bodies onto the BCE call-site scanner stack. */
export function xaO2BcePushCase(cls: unknown, benv: unknown, pshad: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    const s1 = (pairp(cl) ? xaPurePushItems(tail(cl), benv, pshad, stk) : stk);
    return xaO2BcePushCase(tail(cls), benv, pshad, s1);
  }
}

/** Sequentially pushes `let*` RHSs, shadowing and propagating BCE facts into each subsequent binding and body. */
export function xaO2BcePushLetstar(bnds: unknown, lbody: unknown, benv: unknown, pshad: unknown, tstate: unknown, funs: unknown, mset: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return xaPurePushItems(lbody, benv, pshad, stk);
  } else {
    const b0 = head(bnds);
    if (((pairp(b0) === null) || (pairp(tail(b0)) === null) || (symbolp(xaMacBndVar(b0)) === null))) {
      return xaO2BcePushLetstar(tail(bnds), lbody, benv, pshad, tstate, funs, mset, stk);
    } else {
      const vsym = xaMacBndVar(b0);
      const vn = al_str(vsym);
      const rhs = nth(1n, b0);
      const s1 = cons([rhs, benv, pshad], stk);
      const b1 = xaO2BceShadowNamesBenv([vsym], mset, benv);
      const nb0 = xaO2BceBindOneFact(vn, rhs, benv, b1, tstate, funs, mset);
      const nb = xaO2BcePurgeTargetsBenv([vn], nb0);
      return xaO2BcePushLetstar(tail(bnds), lbody, nb, xaAvlPut(vn, true, pshad), tstate, funs, mset, s1);
    }
  }
}

/** Pushes only compound expressions and symbols present in `tbl` onto the BCE call-site scanner stack. */
export function xaO2BcePushListTbl(xs: unknown, benv: unknown, pshad: unknown, tbl: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    const x = head(xs);
    return xaO2BcePushListTbl(tail(xs), benv, pshad, tbl, (
      (pairp(x) || (symbolp(x) && al_truthy(xaSbHasP(al_str(x), tbl))))
        ? cons([x, benv, pshad], stk)
        : stk
    ));
  }
}

/**
 * Explicit-stack BCE call-site scanner tracking flow-sensitive `>= 0` and `< (len c)` facts across `if`, `cond`,
 * `and`/`or`, `let`/`let*`, and `while`.
 */
export function xaO2BceScanLoop(stk: unknown, curfn: unknown, mode: unknown, tstate: unknown, funs: unknown, globs: unknown, mset: unknown, finfo: unknown, tbl: unknown): unknown {
  if ((stk === null)) {
    return tbl;
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const expr = nth(0n, top);
    const benv = nth(1n, top);
    const pshad = nth(2n, top);
    const shad = xaO2BceEnvShad(benv);
    if (symbolp(expr)) {
      const nm = al_str(expr);
      if ((al_truthy(xaSbHasP(nm, tbl)) && (xaSbHasP(nm, shad) === null))) {
        return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, xaO2BceMarkEsc(nm, tbl));
      } else {
        return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
      }
    } else if ((pairp(expr) === null)) {
      return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaO2BceScanLoop(xaO2BcePushListTbl(expr, benv, pshad, tbl, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl);
      } else {
        switch (hd) {
          case sym("quote"):
          {
            return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
          }
          case sym("if"):
          {
            const argc = xaListLen(args);
            if (((argc < 2n) || (argc > 3n))) {
              return xaO2BceScanLoop(xaO2BcePushListTbl(args, benv, pshad, tbl, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl);
            } else {
              const tst = head(args);
              const s1 = (
                (argc === 3n)
                  ? (() => {
                    const e2 = nth(2n, args);
                    if ((pairp(e2) || (symbolp(e2) && al_truthy(xaSbHasP(al_str(e2), tbl))))) {
                      return cons([e2, xaO2BceNarrow(tst, null, benv, funs, mset), pshad], rem);
                    } else {
                      return rem;
                    }
                  })()
                  : rem
              );
              const e1 = nth(1n, args);
              const s2 = (
                (pairp(e1) || (symbolp(e1) && al_truthy(xaSbHasP(al_str(e1), tbl))))
                  ? cons([e1, xaO2BceNarrow(tst, true, benv, funs, mset), pshad], s1)
                  : s1
              );
              return xaO2BceScanLoop((
                (pairp(tst) || (symbolp(tst) && al_truthy(xaSbHasP(al_str(tst), tbl))))
                  ? cons([tst, benv, pshad], s2)
                  : s2
              ), curfn, mode, tstate, funs, globs, mset, finfo, tbl);
            }
          }
          case sym("and"):
          {
            return xaO2BceScanLoop(xaO2BcePushAndor(args, true, benv, pshad, funs, mset, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl);
          }
          case sym("or"):
          {
            return xaO2BceScanLoop(xaO2BcePushAndor(args, null, benv, pshad, funs, mset, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl);
          }
          case sym("cond"):
          {
            return xaO2BceScanLoop(xaO2BcePushCond(args, benv, pshad, funs, globs, mset, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl);
          }
          case sym("case"):
          {
            const s1 = (
              pairp(args)
                ? cons([head(args), benv, pshad], xaO2BcePushCase(tail(args), benv, pshad, rem))
                : rem
            );
            return xaO2BceScanLoop(s1, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
          }
          case sym("let"):
          {
            if (((pairp(args) === null) ||
              (pairp(tail(args)) === null) ||
              (xaO2ScLetBndsOkP(head(args)) === null))) {
              return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
            } else {
              const bnds = head(args);
              const bnames = xaCapLetNames(bnds, null);
              const b1 = xaO2BceShadowNamesBenv(bnames, mset, benv);
              const nb0 = xaO2BceBindLetFacts(bnds, bnds, benv, b1, tstate, funs, mset);
              const nb = xaO2BcePurgeTargetsBenv(bnames, nb0);
              const s1 = xaO2BcePushListTbl(tail(args), nb, xaSymSetAddList(bnames, pshad), tbl, rem);
              return xaO2BceScanLoop(xaO2BcePushListTbl(xaO2CollectRhss(bnds, null), benv, pshad, tbl, s1), curfn, mode, tstate, funs, globs, mset, finfo, tbl);
            }
          }
          case sym("let*"):
          {
            if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
              return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
            } else {
              return xaO2BceScanLoop(xaO2BcePushLetstar(head(args), tail(args), benv, pshad, tstate, funs, mset, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl);
            }
          }
          case sym("mv-let"):
          {
            if (((pairp(args) === null) ||
              (pairp(tail(args)) === null) ||
              (xaAsmProperListP(head(args)) === null) ||
              (xaO2ScAllSymsP(head(args)) === null))) {
              return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
            } else {
              const vars = head(args);
              const nb = xaO2BceShadowNamesBenv(vars, mset, benv);
              const s1 = cons(
                [nth(1n, args), benv, pshad],
                xaO2BcePushListTbl(tail(tail(args)), nb, xaSymSetAddList(vars, pshad), tbl, rem)
              );
              return xaO2BceScanLoop(s1, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
            }
          }
          case sym("lambda"):
          {
            if (((pairp(args) === null) ||
              (xaAsmProperListP(head(args)) === null) ||
              (xaO2ScAllSymsP(head(args)) === null))) {
              return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
            } else {
              const ps = head(args);
              const nb = xaO2BceShadowNamesBenv(ps, mset, benv);
              return xaO2BceScanLoop(xaO2BcePushListTbl(tail(args), nb, xaSymSetAddList(ps, pshad), tbl, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl);
            }
          }
          default:
          {
            const hn = al_str(hd);
            if (((al_len(hn) > 0n) && (al_at(hn, 0n) === 95n))) {
              if (al_equal(hn, "__xa_vec_lit")) {
                return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
              } else if (al_equal(hn, "__xa_while")) {
                if ((pairp(args) === null)) {
                  return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl);
                } else {
                  const s1 = xaO2BcePushListTbl(tail(args), xaO2BceNarrow(head(args), true, benv, funs, mset), pshad, tbl, rem);
                  return xaO2BceScanLoop(cons([head(args), benv, pshad], s1), curfn, mode, tstate, funs, globs, mset, finfo, tbl);
                }
              } else if ((al_equal(hn, "__xa_setq") || al_equal(hn, "__xa_uniq"))) {
                return xaO2BceScanLoop((pairp(tail(args)) ? cons([nth(1n, args), benv, pshad], rem) : rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl);
              } else {
                const tbl2 = (
                  (al_truthy(xaSbHasP(hn, tbl)) && (xaSbHasP(hn, shad) === null))
                    ? xaO2BceRecordCall(hn, args, curfn, mode, benv, pshad, mset, funs, finfo, tstate, tbl)
                    : tbl
                );
                return xaO2BceScanLoop(xaO2BcePushListTbl(args, benv, pshad, tbl2, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl2);
              }
            } else {
              const tbl2 = (
                (al_truthy(xaSbHasP(hn, tbl)) && (xaSbHasP(hn, shad) === null))
                  ? xaO2BceRecordCall(hn, args, curfn, mode, benv, pshad, mset, funs, finfo, tstate, tbl)
                  : tbl
              );
              return xaO2BceScanLoop(xaO2BcePushListTbl(args, benv, pshad, tbl2, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl2);
            }
          }
        }
      }
    }
  }
}

/**
 * Generates all candidate `(bound-param-idx . ctr-param-idx)` `lelen` pairs for unmutated parameters of a
 * `def-` function.
 */
export function xaO2BceSeedLelen(pnames: unknown, ptypes: unknown, idx: unknown, allnames: unknown, alltypes: unknown, mset: unknown, seen: unknown, acc: unknown): unknown {
  if ((pnames === null)) {
    return reverse(acc);
  } else {
    const pn = head(pnames);
    const pt = ((ptypes === null) ? 0n : head(ptypes));
    const rpt = ((ptypes === null) ? null : tail(ptypes));
    const okj = (
      al_bool((!(al_equal(pn, "nil")))) &&
      (
        al_bool((!(al_equal(pn, "t")))) &&
        (
          al_bool((xaSbHasP(pn, seen) === null)) &&
          (al_bool((xaSbHasP(pn, mset) === null)) && (al_equal(pt, 0n) || al_equal(pt, 1n)))
        )
      )
    );
    const nacc = (al_truthy(okj) ? xaO2BceSeedLelenK(idx, pn, allnames, alltypes, 0n, mset, acc) : acc);
    return xaO2BceSeedLelen(tail(pnames), rpt, (idx + 1n), allnames, alltypes, mset, xaAvlPut(pn, true, seen), nacc);
  }
}

/** Pairs candidate bound parameter `j` with every distinct unmutated container-compatible parameter `k`. */
export function xaO2BceSeedLelenK(j: unknown, pnj: unknown, klist: unknown, ktypes: unknown, k: unknown, mset: unknown, acc: unknown): unknown {
  if ((klist === null)) {
    return acc;
  } else {
    const pnk = head(klist);
    const ptk = ((ktypes === null) ? 0n : head(ktypes));
    const rptk = ((ktypes === null) ? null : tail(ktypes));
    const okk = (
      (!(al_equal(j, k)))
        ? (
          (!(al_equal(pnk, "nil")))
            ? (
              (!(al_equal(pnk, "t")))
                ? ((xaSbHasP(pnk, mset) === null) ? (al_equal(ptk, 0n) ? true : xaO2BceCtrTypP(ptk)) : null)
                : null
            )
            : null
        )
        : null
    );
    return xaO2BceSeedLelenK(j, pnj, tail(klist), rptk, (k + 1n), mset, (al_truthy(okk) ? cons(cons(j, k), acc) : acc));
  }
}

/** Initializes per-parameter `ge0` candidate flags (`1` for unique unmutated `any`/`i64` params, `0` otherwise). */
export function xaO2BceSeedGe0(pnames: unknown, ptypes: unknown, mset: unknown, seen: unknown, acc: unknown): unknown {
  if ((pnames === null)) {
    return reverse(acc);
  } else {
    const pn = head(pnames);
    const pt = ((ptypes === null) ? 0n : head(ptypes));
    const rpt = ((ptypes === null) ? null : tail(ptypes));
    const ok = (
      al_bool((!(al_equal(pn, "nil")))) &&
      (
        al_bool((!(al_equal(pn, "t")))) &&
        (
          al_bool((xaSbHasP(pn, seen) === null)) &&
          (al_bool((xaSbHasP(pn, mset) === null)) && (al_equal(pt, 0n) || al_equal(pt, 1n)))
        )
      )
    );
    return xaO2BceSeedGe0(tail(pnames), rpt, mset, xaAvlPut(pn, true, seen), cons((al_truthy(ok) ? 1n : 0n), acc));
  }
}

/** True for a parameter type that may hold a vector (untyped, an indexed container, or a length-indexed vector). */
export function xaO2BceVecTypP(pt: unknown): unknown {
  return (
    al_equal(pt, 0n)
      ? true
      : al_or(xaO2BceCtrTypP(pt), () => (stringp(pt) ? xaTypIsVecnP(pt) : null))
  );
}

/** Candidate `eql` pairs over the unique, unmutated vector-typed parameters (none past 8 parameters). */
export function xaO2BceSeedEql(pnames: unknown, ptypes: unknown, mset: unknown): unknown {
  if ((xaListLen(pnames) > 8n)) {
    return null;
  } else {
    return xaO2BceSeedEqlJ(pnames, ptypes, 0n, pnames, ptypes, mset, null);
  }
}

/** Pairs parameter `j` (and each later one) with every later vector-typed parameter. */
export function xaO2BceSeedEqlJ(ps: unknown, pts: unknown, j: unknown, allnames: unknown, alltypes: unknown, mset: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaO2BceSeedEqlJ(tail(ps), (pairp(pts) ? tail(pts) : null), al_wrap((j + 1n)), allnames, alltypes, mset, (
      al_truthy(xaO2BceRelParamOkP(head(ps), (pairp(pts) ? head(pts) : 0n), allnames, mset))
        ? xaO2BceSeedEqlK(tail(ps), (pairp(pts) ? tail(pts) : null), j, al_wrap((j + 1n)), allnames, mset, acc)
        : acc
    ));
  }
}

/** Adds the pairs `(j . k)` for every eligible parameter `k` of `ps`. */
export function xaO2BceSeedEqlK(ps: unknown, pts: unknown, j: unknown, k: unknown, allnames: unknown, mset: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    return xaO2BceSeedEqlK(tail(ps), (pairp(pts) ? tail(pts) : null), j, al_wrap((k + 1n)), allnames, mset, (
      al_truthy(xaO2BceRelParamOkP(head(ps), (pairp(pts) ? head(pts) : 0n), allnames, mset))
        ? cons(cons(j, k), acc)
        : acc
    ));
  }
}

/** A parameter may carry a length relation: a vector-typed name occurring once and never mutated. */
export function xaO2BceRelParamOkP(pn: unknown, pt: unknown, allnames: unknown, mset: unknown): unknown {
  return (
    (!(al_equal(pn, "nil")))
      ? (
        (!(al_equal(pn, "t")))
          ? (
            (xaSbHasP(pn, mset) === null)
              ? ((xaO2BceNameCount(pn, allnames, 0n) === 1n) ? xaO2BceVecTypP(pt) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Occurrences of name `nm` in a parameter name list. */
export function xaO2BceNameCount(nm: unknown, names: unknown, n: unknown): unknown {
  if ((names === null)) {
    return n;
  } else if (al_equal(head(names), nm)) {
    return xaO2BceNameCount(nm, tail(names), al_wrap((n + 1n)));
  } else {
    return xaO2BceNameCount(nm, tail(names), n);
  }
}

/** Candidate `lenk` entries `(j . nil)` over the eligible vector-typed parameters. */
export function xaO2BceSeedLenk(ps: unknown, pts: unknown, j: unknown, allnames: unknown, mset: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaO2BceSeedLenk(tail(ps), (pairp(pts) ? tail(pts) : null), al_wrap((j + 1n)), allnames, mset, (
      al_truthy(xaO2BceRelParamOkP(head(ps), (pairp(pts) ? head(pts) : 0n), allnames, mset))
        ? cons(cons(j, null), acc)
        : acc
    ));
  }
}

/** `(pnames . ptypes)` of the calling definition `curfn` (nil at top level or without a type table). */
export function xaO2BceCallerInfo(curfn: unknown, tstate: unknown, funs: unknown): unknown {
  const frec = (al_equal(curfn, "") ? null : xaSbGetVal(curfn, funs));
  const fth = ((frec === null) ? null : xaSbGetVal(curfn, nth(1n, tstate)));
  if (((frec === null) || (fth === null))) {
    return null;
  } else {
    return cons(xaBeLeafSpTyList(nth(2n, frec), null), head(fth));
  }
}

/**
 * Declared type of the caller parameter that argument `arg` names, when the name is a unique caller parameter that
 * no inner binder (`pshad`) or assignment (`mset`) rebinds; else nil.
 */
export function xaO2BceArgPtype(arg: unknown, pshad: unknown, mset: unknown, cinfo: unknown): unknown {
  if (((cinfo === null) || (symbolp(arg) === null))) {
    return null;
  } else {
    const nm = al_str(arg);
    if ((al_truthy(xaSbHasP(nm, pshad)) ||
      al_truthy(xaSbHasP(nm, mset)) ||
      (!(xaO2BceNameCount(nm, head(cinfo), 0n) === 1n)))) {
      return null;
    } else {
      return xaO2BcePtypeOf(nm, head(cinfo), tail(cinfo));
    }
  }
}

/** Type paired with name `nm` in parallel name/type lists. */
export function xaO2BcePtypeOf(nm: unknown, pnames: unknown, ptypes: unknown): unknown {
  if (((pnames === null) || (!pairp(ptypes)))) {
    return null;
  } else if (al_equal(head(pnames), nm)) {
    return head(ptypes);
  } else {
    return xaO2BcePtypeOf(nm, tail(pnames), tail(ptypes));
  }
}

/** True when two call arguments are the same unmutated variable. */
export function xaO2BceSameVarP(a1: unknown, a2: unknown, mset: unknown): unknown {
  return (
    symbolp(a1) &&
    (
      symbolp(a2) &&
      (
        al_equal(al_str(a1), al_str(a2)) &&
        (
          al_bool((!(al_equal(al_str(a1), "nil")))) &&
          (al_bool((!(al_equal(al_str(a1), "t")))) && al_bool((xaSbHasP(al_str(a1), mset) === null)))
        )
      )
    )
  );
}

/** True when an outside call's arguments `a1`, `a2` are provably equally long (see the section comment). */
export function xaO2BceExtEqlP(a1: unknown, a2: unknown, pshad: unknown, mset: unknown, cinfo: unknown): unknown {
  return al_or(
    xaO2BceSameVarP(a1, a2, mset),
    () => (() => {
      const t1 = xaO2BceArgPtype(a1, pshad, mset, cinfo);
      const t2 = xaO2BceArgPtype(a2, pshad, mset, cinfo);
      return (
        stringp(t1)
          ? (
            stringp(t2)
              ? (() => {
                const s1 = xaVecnDescSymName(t1);
                const s2 = xaVecnDescSymName(t2);
                const l1 = xaTypVecnLen(t1);
                const l2 = xaTypVecnLen(t2);
                return ((stringp(s1) && al_equal(s1, s2)) || (numberp(l1) && (numberp(l2) && al_bool((l1 === l2)))));
              })()
              : null
          )
          : null
      );
    })()
  );
}

/** True when a self call passes parameter `j` through unchanged (its own unrebound name). */
export function xaO2BceSelfPassP(args: unknown, pnames: unknown, j: unknown, pshad: unknown): unknown {
  const a = nth(j, args);
  const pn = nth(j, pnames);
  return (symbolp(a) && (al_equal(al_str(a), pn) && al_bool((xaSbHasP(pn, pshad) === null))));
}

/** `eql` pairs one call keeps. */
export function xaO2BceEqlFilter(prs: unknown, args: unknown, pnames: unknown, self: unknown, pshad: unknown, mset: unknown, cinfo: unknown, acc: unknown): unknown {
  if ((prs === null)) {
    return reverse(acc);
  } else {
    const j = head(head(prs));
    const k = tail(head(prs));
    const ok = (
      al_truthy(self)
        ? al_or(
          (
            al_truthy(xaO2BceSelfPassP(args, pnames, j, pshad))
              ? xaO2BceSelfPassP(args, pnames, k, pshad)
              : null
          ),
          () => xaO2BceSameVarP(nth(j, args), nth(k, args), mset)
        )
        : xaO2BceExtEqlP(nth(j, args), nth(k, args), pshad, mset, cinfo)
    );
    return xaO2BceEqlFilter(tail(prs), args, pnames, self, pshad, mset, cinfo, (al_truthy(ok) ? cons(head(prs), acc) : acc));
  }
}

/**
 * `lenk` entries one call keeps: a self call must pass the parameter through, and an outside call must pass a caller
 * parameter of literal length `L`, which fixes an unset `K` and must equal a set one.
 */
export function xaO2BceLenkFilter(ens: unknown, args: unknown, pnames: unknown, self: unknown, pshad: unknown, mset: unknown, cinfo: unknown, acc: unknown): unknown {
  if ((ens === null)) {
    return reverse(acc);
  } else {
    const j = head(head(ens));
    const k = tail(head(ens));
    const l = (
      al_truthy(self)
        ? null
        : (() => {
          const pt = xaO2BceArgPtype(nth(j, args), pshad, mset, cinfo);
          if (stringp(pt)) {
            return xaTypVecnLen(pt);
          } else {
            return null;
          }
        })()
    );
    const nk = (al_truthy(self) ? (al_truthy(xaO2BceSelfPassP(args, pnames, j, pshad)) ? cons(sym("keep"), k) : null) : ((!numberp(l)) ? null : ((k === null) ? cons(sym("keep"), l) : ((k === l) ? cons(sym("keep"), k) : null))));
    return xaO2BceLenkFilter(tail(ens), args, pnames, self, pshad, mset, cinfo, ((nk === null) ? acc : cons(cons(j, tail(nk)), acc)));
  }
}

/** New `(eql lenk)` slots of callee entry `ent` after one direct call `(hn args...)` from `curfn`. */
export function xaO2BceRelMerge(hn: unknown, args: unknown, curfn: unknown, ent: unknown, pshad: unknown, mset: unknown, funs: unknown, finfo: unknown, tstate: unknown): unknown {
  const oeq = nth(4n, ent);
  const olk = nth(5n, ent);
  if (((oeq === null) && (olk === null))) {
    return [null, null];
  } else {
    const pnames = nth(0n, xaSbGetVal(hn, finfo));
    const self = al_equal(hn, curfn);
    const cinfo = (al_truthy(self) ? null : xaO2BceCallerInfo(curfn, tstate, funs));
    return [
      xaO2BceEqlFilter(oeq, args, pnames, self, pshad, mset, cinfo, null),
      xaO2BceLenkFilter(olk, args, pnames, self, pshad, mset, cinfo, null)
    ];
  }
}

/** Maps finalized `eql` index pairs to parameter-name pairs. */
export function xaO2BceCollectEql(pnames: unknown, prs: unknown, acc: unknown): unknown {
  if ((prs === null)) {
    return reverse(acc);
  } else {
    return xaO2BceCollectEql(pnames, tail(prs), cons(cons(nth(head(head(prs)), pnames), nth(tail(head(prs)), pnames)), acc));
  }
}

/** Maps finalized `lenk` entries with a fixed length to `(param-name . K)`. */
export function xaO2BceCollectLenk(pnames: unknown, ens: unknown, acc: unknown): unknown {
  if ((ens === null)) {
    return reverse(acc);
  } else if (numberp(tail(head(ens)))) {
    return xaO2BceCollectLenk(pnames, tail(ens), cons(cons(nth(head(head(ens)), pnames), tail(head(ens))), acc));
  } else {
    return xaO2BceCollectLenk(pnames, tail(ens), acc);
  }
}

/**
 * Seeds untraced, non-exported `defun-local` functions with initial `lelen` and `ge0` candidate invariants for BCE,
 * skipping functions with no candidate facts and reusing precomputed `mres-tbl` entries when available.
 */
export function xaO2BceInitCandsWith(names: unknown, mod: unknown, hasexps: unknown, expset: unknown, tfn: unknown, funs: unknown, ftypes: unknown, mresTbl: unknown, finfo: unknown, tbl: unknown): unknown {
  if ((names === null)) {
    return cons(finfo, tbl);
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    if ((frec === null)) {
      return xaO2BceInitCandsWith(tail(names), mod, hasexps, expset, tfn, funs, ftypes, mresTbl, finfo, tbl);
    } else {
      const fid = head(frec);
      const arity = nth(1n, frec);
      const params = nth(2n, frec);
      const body = nth(3n, frec);
      const lhit = xaSbGet(fn, xaCmodXcmlocals(mod));
      const isloc = ((!(lhit === null)) ? tail(lhit) : null);
      const isexp = al_bool((!(xaSbHasP(fn, expset) === null)));
      if (((isloc === null) ||
        al_truthy(isexp) ||
        (fid <= 0n) ||
        (arity <= 0n) ||
        (body === null) ||
        al_truthy(xaTraceMatchesP(tfn, fn)) ||
        al_equal(fn, "xa-std-lparen") ||
        al_equal(fn, "xa-std-rparen") ||
        al_truthy(xaAirLCwHookNameP(fn)))) {
        return xaO2BceInitCandsWith(tail(names), mod, hasexps, expset, tfn, funs, ftypes, mresTbl, finfo, tbl);
      } else {
        const mhit = xaSbGetVal(fn, mresTbl);
        const mres = ((!(mhit === null)) ? mhit : xaAnalyzeFnBodyWith(params, body));
        const mset = nth(2n, mres);
        const pnames = xaBeLeafSpTyList(params, null);
        const fthit = xaSbGetVal(fn, ftypes);
        const ptypes = ((fthit === null) ? null : head(fthit));
        const le0 = xaO2BceSeedLelen(pnames, ptypes, 0n, pnames, ptypes, mset, null, null);
        const ge0 = xaO2BceSeedGe0(pnames, ptypes, mset, null, null);
        const eq0 = xaO2BceSeedEql(pnames, ptypes, mset);
        const lk0 = xaO2BceSeedLenk(pnames, ptypes, 0n, pnames, mset, null);
        if (((le0 === null) && (xaTypHasOneP(ge0) === null) && (eq0 === null) && (lk0 === null))) {
          return xaO2BceInitCandsWith(tail(names), mod, hasexps, expset, tfn, funs, ftypes, mresTbl, finfo, tbl);
        } else {
          const shad0 = xaSymSetAddList(params, null);
          const tenv0 = xaTypEnvBindParams(params, ptypes, null);
          const nfinfo = xaSbPut(fn, [pnames, ptypes, mset, shad0, tenv0], finfo);
          const ntbl = xaSbPut(fn, [null, null, le0, ge0, eq0, lk0], tbl);
          return xaO2BceInitCandsWith(tail(names), mod, hasexps, expset, tfn, funs, ftypes, mresTbl, nfinfo, ntbl);
        }
      }
    }
  }
}

/** Populates a function's entry `benv` `lelen` map from its currently proven `(j . k)` parameter pairs. */
export function xaO2BceSeedFnLelen(pairs: unknown, pnames: unknown, lelen: unknown): unknown {
  if ((pairs === null)) {
    return lelen;
  } else {
    const pr = head(pairs);
    return xaO2BceSeedFnLelen(tail(pairs), pnames, xaO2BceAddLelen(nth(head(pr), pnames), nth(tail(pr), pnames), lelen));
  }
}

/** Populates a function's entry `benv` `ge0` set from its currently proven `ge0` parameter flags. */
export function xaO2BceSeedFnGe0(pnames: unknown, flags: unknown, ge0: unknown): unknown {
  if (((pnames === null) || (flags === null))) {
    return ge0;
  } else if (al_equal(head(flags), 1n)) {
    return xaO2BceSeedFnGe0(tail(pnames), tail(flags), xaAvlPut(head(pnames), true, ge0));
  } else {
    return xaO2BceSeedFnGe0(tail(pnames), tail(flags), ge0);
  }
}

/**
 * Constructs a function's entry BCE environment (`benv`) combining parameter types with current
 * inter-procedural `ge0`/`lelen` proofs.
 */
export function xaO2BceFnBenv0(fn: unknown, funs: unknown, ftypes: unknown, tbl: unknown, finfo: unknown): unknown {
  const fi = xaSbGetVal(fn, finfo);
  if ((!(fi === null))) {
    const pnames = nth(0n, fi);
    const shad0 = nth(3n, fi);
    const tenv0 = nth(4n, fi);
    const ent = xaSbGetVal(fn, tbl);
    if (((ent === null) || al_truthy(nth(0n, ent)))) {
      return xaO2BceEnvMk(shad0, tenv0, null, null, null, null);
    } else {
      const ge0 = xaO2BceSeedFnGe0(pnames, nth(3n, ent), null);
      const lelen = xaO2BceSeedFnLelen(nth(2n, ent), pnames, null);
      return xaO2BceEnvMk(shad0, tenv0, ge0, lelen, null, null);
    }
  } else {
    const frec = xaSbGetVal(fn, funs);
    const params = nth(2n, frec);
    const fthit = xaSbGetVal(fn, ftypes);
    const ptypes = ((fthit === null) ? null : head(fthit));
    const shad0 = xaSymSetAddList(params, null);
    const tenv0 = xaTypEnvBindParams(params, ptypes, null);
    return xaO2BceEnvMk(shad0, tenv0, null, null, null, null);
  }
}

/** Runs one BCE call-site/escape scan sweep across function bodies mentioning any BCE candidate, reusing `mres-tbl`. */
export function xaO2BceScanDefunsWith(names: unknown, mode: unknown, funs: unknown, globs: unknown, ftypes: unknown, stypes: unknown, finfo: unknown, mresTbl: unknown, tbl: unknown): unknown {
  if ((names === null)) {
    return tbl;
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    const body = nth(3n, frec);
    if (((body === null) || (xaO2BodyMentionsTblLoop(body, tbl) === null))) {
      return xaO2BceScanDefunsWith(tail(names), mode, funs, globs, ftypes, stypes, finfo, mresTbl, tbl);
    } else {
      const params = nth(2n, frec);
      const fi = xaSbGetVal(fn, finfo);
      const mset = ((!(fi === null)) ? nth(2n, fi) : ((!(xaSbGetVal(fn, mresTbl) === null)) ? nth(2n, xaSbGetVal(fn, mresTbl)) : nth(2n, xaAnalyzeFnBodyWith(params, body))));
      const benv0 = xaO2BceFnBenv0(fn, funs, ftypes, tbl, finfo);
      const tstate = [fn, ftypes, stypes, mset, sym("sound"), funs];
      const ntbl = xaO2BceScanLoop(xaPurePushItems(body, benv0, null, null), fn, mode, tstate, funs, globs, mset, finfo, tbl);
      return xaO2BceScanDefunsWith(tail(names), mode, funs, globs, ftypes, stypes, finfo, mresTbl, ntbl);
    }
  }
}

/** Executes one full BCE analysis sweep across all module functions and top-level forms with optional `mres-tbl`. */
export function xaO2BceRunPassWith(names: unknown, tops: unknown, mode: unknown, funs: unknown, globs: unknown, ftypes: unknown, stypes: unknown, finfo: unknown, mresTbl: unknown, tbl: unknown): unknown {
  const t1 = xaO2BceScanDefunsWith(names, mode, funs, globs, ftypes, stypes, finfo, mresTbl, tbl);
  if (((tops === null) || (xaO2BodyMentionsTblLoop(tops, t1) === null))) {
    return t1;
  } else {
    const tmset = xaTypScanMsetLoop(tops, null);
    const benv0 = xaO2BceEnvMk(null, null, null, null, null, null);
    const tstate = ["", ftypes, stypes, tmset, sym("sound"), funs];
    return xaO2BceScanLoop(xaPurePushItems(tops, benv0, null, null), "", mode, tstate, funs, globs, tmset, finfo, t1);
  }
}

/**
 * Diffs two BCE summary tables over the function list and returns names whose entry-env facts (`esc`, `lelen`, `ge0`)
 * actually changed (ignoring the `called` bit, which does not affect `xa-o2-bce-fn-benv0`).
 */
export function xaO2BceChangedNames(names: unknown, t1: unknown, t2: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const fn = head(names);
    const h1 = xaSbGetVal(fn, t1);
    const h2 = xaSbGetVal(fn, t2);
    if ((al_equal(h1, h2) ||
      ((!(h1 === null)) &&
        (!(h2 === null)) &&
        al_equal(nth(0n, h1), nth(0n, h2)) &&
        al_equal(nth(2n, h1), nth(2n, h2)) &&
        al_equal(nth(3n, h1), nth(3n, h2)) &&
        al_equal(nth(4n, h1), nth(4n, h2)) &&
        al_equal(nth(5n, h1), nth(5n, h2))))) {
      return xaO2BceChangedNames(tail(names), t1, t2, acc);
    } else {
      return xaO2BceChangedNames(tail(names), t1, t2, cons(fn, acc));
    }
  }
}

/** Iterates BCE inter-procedural analysis over only the dirty function subset (up to 64 rounds), reusing `mres-tbl`. */
export function xaO2BceFixptDirtyWith(allnames: unknown, dirty: unknown, mode: unknown, round: unknown, funs: unknown, globs: unknown, ftypes: unknown, stypes: unknown, finfo: unknown, mresTbl: unknown, tbl: unknown): unknown {
  if ((round >= 64n)) {
    return null;
  } else {
    const ntbl = xaO2BceScanDefunsWith(dirty, mode, funs, globs, ftypes, stypes, finfo, mresTbl, tbl);
    const ndirty = xaO2BceChangedNames(allnames, tbl, ntbl, null);
    if ((ndirty === null)) {
      return ntbl;
    } else {
      return xaO2BceFixptDirtyWith(allnames, ndirty, mode, (round + 1n), funs, globs, ftypes, stypes, finfo, mresTbl, ntbl);
    }
  }
}

/** Iterates `xa-o2-bce-run-pass-with` up to 64 rounds until inter-procedural `ge0`/`lelen` invariants stabilize. */
export function xaO2BceFixptWith(names: unknown, tops: unknown, mode: unknown, round: unknown, funs: unknown, globs: unknown, ftypes: unknown, stypes: unknown, finfo: unknown, mresTbl: unknown, tbl: unknown): unknown {
  if ((round >= 64n)) {
    return null;
  } else {
    const ntbl = xaO2BceRunPassWith(names, tops, mode, funs, globs, ftypes, stypes, finfo, mresTbl, tbl);
    const dirty = xaO2BceChangedNames(names, tbl, ntbl, null);
    if ((dirty === null)) {
      return ntbl;
    } else {
      return xaO2BceFixptDirtyWith(names, dirty, mode, (round + 1n), funs, globs, ftypes, stypes, finfo, mresTbl, ntbl);
    }
  }
}

/** Extracts parameter names whose finalized BCE `ge0` flag remained `1`. */
export function xaO2BceCollectGe0(pnames: unknown, flags: unknown, acc: unknown): unknown {
  if (((pnames === null) || (flags === null))) {
    return reverse(acc);
  } else {
    return xaO2BceCollectGe0(tail(pnames), tail(flags), (al_equal(head(flags), 1n) ? cons(head(pnames), acc) : acc));
  }
}

/** Maps finalized `(bound-idx . ctr-idx)` BCE `lelen` pairs into `(bound-name . ctr-name)` pairs. */
export function xaO2BceCollectLelen(pnames: unknown, pairs: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return reverse(acc);
  } else {
    const pr = head(pairs);
    return xaO2BceCollectLelen(pnames, tail(pairs), cons(cons(nth(head(pr), pnames), nth(tail(pr), pnames)), acc));
  }
}

/** Builds the final `bcetbl` mapping called, non-escaped local functions to `(ge0-params lelen-pairs eql-pairs lenk-pairs)`. */
export function xaO2BceFinalize(names: unknown, tbl: unknown, finfo: unknown, out: unknown): unknown {
  if ((names === null)) {
    return out;
  } else {
    const fn = head(names);
    const ent = xaSbGetVal(fn, tbl);
    if ((ent === null)) {
      return xaO2BceFinalize(tail(names), tbl, finfo, out);
    } else if ((al_truthy(nth(0n, ent)) || (nth(1n, ent) === null))) {
      return xaO2BceFinalize(tail(names), tbl, finfo, out);
    } else {
      const pnames = nth(0n, xaSbGetVal(fn, finfo));
      const ge0s = xaO2BceCollectGe0(pnames, nth(3n, ent), null);
      const lelens = xaO2BceCollectLelen(pnames, nth(2n, ent), null);
      const eqls = xaO2BceCollectEql(pnames, nth(4n, ent), null);
      const lenks = xaO2BceCollectLenk(pnames, nth(5n, ent), null);
      if (((ge0s === null) && (lelens === null) && (eqls === null) && (lenks === null))) {
        return xaO2BceFinalize(tail(names), tbl, finfo, out);
      } else {
        return xaO2BceFinalize(tail(names), tbl, finfo, xaSbPut(fn, [ge0s, lelens, eqls, lenks], out));
      }
    }
  }
}

/** Top-level `-O2` inter-procedural BCE analysis reusing precomputed `expset` and `mres-tbl`. */
export function xaO2ComputeBcetblWith(mod: unknown, hasexps: unknown, expset: unknown, mresTbl: unknown): unknown {
  const names = xaCmodXcmfunord(mod);
  const funs = xaCmodXcmfuns(mod);
  const globs = xaCmodXcmglobs(mod);
  const tt = xaCmodTyptbl(mod);
  const ftypes = ((tt === null) ? null : head(tt));
  const stypes = ((tt === null) ? null : head(tail(tt)));
  const sr = xaO2BceInitCandsWith(names, mod, hasexps, expset, xaCmodTraceFn(mod), funs, ftypes, mresTbl, null, null);
  const finfo = head(sr);
  const tbl0 = tail(sr);
  if ((tbl0 === null)) {
    return null;
  } else {
    const tops = xaCmodXcmtops(mod);
    const tbl1 = xaO2BceFixptWith(names, tops, sym("both"), 0n, funs, globs, ftypes, stypes, finfo, mresTbl, tbl0);
    if ((tbl1 === null)) {
      return null;
    } else {
      return xaO2BceFinalize(names, tbl1, finfo, null);
    }
  }
}

/**
 * Single-pass bitmask-filtered FBIP candidate seeder populating `cons`, `vec`, `map`, and `rev` candidate tables
 * simultaneously while reusing `fseed` and cached `mres-tbl`.
 */
export function xaO2FbipSeedAll(names: unknown, mod: unknown, funs: unknown, hasexps: unknown, expset: unknown, fseed: unknown, doC: unknown, doR: unknown, mresTbl: unknown, c0: unknown, v0: unknown, m0: unknown, r0: unknown): unknown {
  if ((names === null)) {
    return [c0, v0, m0, r0];
  } else {
    const fn = head(names);
    if ((xaFpCanSeedP(fn, mod, hasexps, expset) === null)) {
      return xaO2FbipSeedAll(tail(names), mod, funs, hasexps, expset, fseed, doC, doR, mresTbl, c0, v0, m0, r0);
    } else {
      const frec = xaSbGetVal(fn, funs);
      const arity = nth(1n, frec);
      if (al_equal(arity, 0n)) {
        return xaO2FbipSeedAll(tail(names), mod, funs, hasexps, expset, fseed, doC, doR, mresTbl, c0, v0, m0, r0);
      } else {
        const params = nth(2n, frec);
        const body = nth(3n, frec);
        const mask = xaO2FbipBodyMaskLoop(body, fn, 0n);
        const needC = (al_truthy(doC) ? al_bool(((mask & 3n) === 3n)) : null);
        const needV = al_bool(((mask & 5n) === 5n));
        const needM = al_bool(((mask & 9n) === 9n));
        const needR = (al_truthy(doR) ? al_bool((!((mask & 16n) === 0n))) : null);
        if (((al_truthy(needC) ? needC : (al_truthy(needV) ? needV : (al_truthy(needM) ? needM : needR))) === null)) {
          return xaO2FbipSeedAll(tail(names), mod, funs, hasexps, expset, fseed, doC, doR, mresTbl, c0, v0, m0, r0);
        } else {
          const mhit = xaSbGetVal(fn, mresTbl);
          const mres = ((!(mhit === null)) ? mhit : xaAnalyzeFnBodyWith(params, body));
          const cset = nth(1n, mres);
          const mset = nth(2n, mres);
          const nc = (
            al_truthy(needC)
              ? (() => {
                const bs = xaO2BshadLoop(body, xaO2BshadNames(params, fseed));
                const fres = xaO2LinInitFlags(fn, arity, params, 0n, params, body, mset, cset, null, null, bs);
                if ((fres === null)) {
                  return c0;
                } else {
                  return xaSbPut(fn, [0n, 0n, tail(fres)], c0);
                }
              })()
              : c0
          );
          const nv = (
            al_truthy(needV)
              ? (() => {
                const fres = xaO2VlinInitFlags(fn, arity, params, 0n, params, body, mset, cset, null, funs, null);
                if ((fres === null)) {
                  return v0;
                } else {
                  return xaSbPut(fn, [0n, 0n, tail(fres)], v0);
                }
              })()
              : v0
          );
          const bmset = ((al_truthy(needM) || al_truthy(needR)) ? xaO2BorrowMset(fn, params, mod, mset) : mset);
          const nm = (
            al_truthy(needM)
              ? (() => {
                const fres = xaO2MlinInitFlags(fn, arity, params, 0n, params, body, bmset, cset, null, funs, null);
                if ((fres === null)) {
                  return m0;
                } else {
                  return xaSbPut(fn, [0n, 0n, tail(fres)], m0);
                }
              })()
              : m0
          );
          const nr = (
            al_truthy(needR)
              ? (() => {
                const fres = xaO2RlinInitFlags(fn, arity, params, 0n, params, body, bmset, cset, null, null);
                if ((fres === null)) {
                  return r0;
                } else {
                  return xaSbPut(fn, [0n, 0n, tail(fres)], r0);
                }
              })()
              : r0
          );
          return xaO2FbipSeedAll(tail(names), mod, funs, hasexps, expset, fseed, doC, doR, mresTbl, nc, nv, nm, nr);
        }
      }
    }
  }
}

/** Build union lookup table of all seeded FBIP candidates (`ccand`, `vcand`, `mcand`, `rcand`) for single-pass caller filtering. */
export function xaO2FbipUnionCands(names: unknown, ccand: unknown, vcand: unknown, mcand: unknown, rcand: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const fn = head(names);
    if (((al_truthy(ccand) && al_truthy(xaSbHasP(fn, ccand))) ||
      (al_truthy(vcand) && al_truthy(xaSbHasP(fn, vcand))) ||
      (al_truthy(mcand) && al_truthy(xaSbHasP(fn, mcand))) ||
      (al_truthy(rcand) && al_truthy(xaSbHasP(fn, rcand))))) {
      return xaO2FbipUnionCands(tail(names), ccand, vcand, mcand, rcand, xaSbPut(fn, true, acc));
    } else {
      return xaO2FbipUnionCands(tail(names), ccand, vcand, mcand, rcand, acc);
    }
  }
}

/** Pre-filter module functions once to those whose body mentions any FBIP candidate, avoiding up to 4 full-module AST scans. */
export function xaO2FbipFilterCallers(names: unknown, funs: unknown, unionTbl: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    const body = ((frec === null) ? null : nth(3n, frec));
    if (((!(body === null)) && al_truthy(xaO2BodyMentionsTblLoop(body, unionTbl)))) {
      return xaO2FbipFilterCallers(tail(names), funs, unionTbl, cons(fn, acc));
    } else {
      return xaO2FbipFilterCallers(tail(names), funs, unionTbl, acc);
    }
  }
}

/**
 * FBIP linearity tables `(ctbl vtbl mtbl rtbl)` from unified single-pass seeding and caller pre-filtering, reusing the
 * precomputed `fseed`/`mres-tbl`.
 */
export function xaO2LintblFbip(mod: unknown, names: unknown, funs: unknown, tops: unknown, hasexps: unknown, expset: unknown, fseed: unknown, mresTbl: unknown): unknown {
  const doC = al_bool((xaO2LinOpsShadowedP(funs) === null));
  const doR = al_bool((xaO2RlinOpsShadowedP(funs) === null));
  const seeds = xaO2FbipSeedAll(names, mod, funs, hasexps, expset, fseed, doC, doR, mresTbl, null, null, null, null);
  const ccand = nth(0n, seeds);
  const vcand = nth(1n, seeds);
  const mcand = nth(2n, seeds);
  const rcand = nth(3n, seeds);
  const nActive = al_wrap((((ccand === null) ? 0n : 1n) + al_wrap((((vcand === null) ? 0n : 1n) + al_wrap((((mcand === null) ? 0n : 1n) + ((rcand === null) ? 0n : 1n)))))));
  const scanNames = (
    (nActive >= 2n)
      ? xaO2FbipFilterCallers(names, funs, xaO2FbipUnionCands(names, ccand, vcand, mcand, rcand, null), null)
      : names
  );
  const ctbl = (
    (ccand === null)
      ? null
      : (() => {
        const t1 = xaO2LinScanDefuns(scanNames, mod, ccand);
        const t2 = (
          ((tops === null) || (xaO2BodyMentionsTblLoop(tops, t1) === null))
            ? t1
            : xaO2LinScanLoop(xaPushExprsWith(null, null, tops), "", mod, t1)
        );
        return xaO2LinFinalize(names, funs, t2, null);
      })()
  );
  const vtbl = (
    (vcand === null)
      ? null
      : (() => {
        const t1 = xaO2VlinScanDefuns(scanNames, mod, vcand);
        const t2 = (
          ((tops === null) || (xaO2BodyMentionsTblLoop(tops, t1) === null))
            ? t1
            : xaO2VlinScanLoop(xaPurePushItems(tops, null, null, null), "", mod, t1)
        );
        return xaO2LinFinalize(names, funs, t2, null);
      })()
  );
  const mtbl = (
    (mcand === null)
      ? null
      : (() => {
        const t1 = xaO2MlinScanDefuns(scanNames, mod, mcand);
        const t2 = (
          ((tops === null) || (xaO2BodyMentionsTblLoop(tops, t1) === null))
            ? t1
            : xaO2MlinScanLoop(xaPurePushItems(tops, null, null, null), "", mod, t1)
        );
        return xaO2LinFinalize(names, funs, t2, null);
      })()
  );
  const rtbl = (
    (rcand === null)
      ? null
      : (() => {
        const t1 = xaO2RlinScanDefuns(scanNames, mod, rcand);
        const t2 = (
          ((tops === null) || (xaO2BodyMentionsTblLoop(tops, t1) === null))
            ? t1
            : xaO2RlinScanLoop(xaPurePushItems(tops, null, null, null), "", mod, t1)
        );
        return xaO2LinFinalize(names, funs, t2, null);
      })()
  );
  return [ctbl, vtbl, mtbl, rtbl];
}

/**
 * `pmap-vec` worker running one independent `-O2` lintbl analysis: the FBIP tables, `noalloc`, `totaltbl`, the
 * bounds-check table, or a no-op filler (`nil`) that keeps the wave at the pool's 4-task minimum.
 */
export function xaO2LintblTask(task: unknown): unknown {
  const tag = head(task);
  const a = tail(task);
  if (al_eq(tag, sym("fbip"))) {
    return xaO2LintblFbip(nth(0n, a), nth(1n, a), nth(2n, a), nth(3n, a), nth(4n, a), nth(5n, a), nth(6n, a), nth(7n, a));
  } else if (al_eq(tag, sym("na"))) {
    return xaO2ComputeNoallocWith(nth(0n, a), nth(1n, a), nth(2n, a));
  } else if (al_eq(tag, sym("tt"))) {
    return xaO2ComputeTotaltblWith(nth(0n, a), nth(1n, a));
  } else if (al_eq(tag, sym("bce"))) {
    return xaO2ComputeBcetblWith(nth(0n, a), nth(1n, a), nth(2n, a), nth(3n, a));
  } else {
    return null;
  }
}

/**
 * Builds the 7-table `-O2` inter-procedural analysis bundle (FBIP linearity, `noalloc`, `totaltbl`, `bcetbl`),
 * using unified single-pass FBIP seeding and caller pre-filtering, precomputed `fseed`/`hasraw`/`mres-tbl`, and reusing
 * `noalloc`/`totaltbl` when AST rewriting made no changes. The analyses are mutually independent, so non-sandbox
 * modules with >=32 defs run them as one 4-task `pmap-vec` wave (in sequential order, so traps keep their precedence).
 */
export function xaO2ComputeLintblMres(mod: unknown, reuse: unknown, noalloc0: unknown, totaltbl0: unknown, fseed: unknown, hasraw: unknown, mresTbl: unknown): unknown {
  const names = xaCmodXcmfunord(mod);
  const funs = xaCmodXcmfuns(mod);
  const tops = xaCmodXcmtops(mod);
  const exps = xaCmodXcmexports(mod);
  const hasexps = al_bool((al_bool((exps === null)) === null));
  const expset = xaStrListToAvl(exps, null);
  const parP = (al_bool((xaCmodSandboxP(mod) === null)) && al_bool((xaListLen(names) >= 32n)));
  const rv = (
    al_truthy(parP)
      ? pmapVec(
        xaO2LintblTask,
        [
          [sym("fbip"), mod, names, funs, tops, hasexps, expset, fseed, mresTbl],
          (al_truthy(reuse) ? [sym("nop")] : [sym("na"), mod, hasraw, mresTbl]),
          (al_truthy(reuse) ? [sym("nop")] : [sym("tt"), mod, mresTbl]),
          [sym("bce"), mod, hasexps, expset, mresTbl]
        ]
      )
      : null
  );
  const fb = (
    al_truthy(parP)
      ? al_at(rv, 0n)
      : xaO2LintblFbip(mod, names, funs, tops, hasexps, expset, fseed, mresTbl)
  );
  const ctbl = nth(0n, fb);
  const vtbl = nth(1n, fb);
  const mtbl = nth(2n, fb);
  const rtbl = nth(3n, fb);
  const noalloc = (al_truthy(reuse) ? noalloc0 : (al_truthy(parP) ? al_at(rv, 1n) : xaO2ComputeNoallocWith(mod, hasraw, mresTbl)));
  const totaltbl = (al_truthy(reuse) ? totaltbl0 : (al_truthy(parP) ? al_at(rv, 2n) : xaO2ComputeTotaltblWith(mod, mresTbl)));
  const bcetbl = (al_truthy(parP) ? al_at(rv, 3n) : xaO2ComputeBcetblWith(mod, hasexps, expset, mresTbl));
  if (((ctbl === null) &&
    (vtbl === null) &&
    (mtbl === null) &&
    (rtbl === null) &&
    (noalloc === null) &&
    (totaltbl === null) &&
    (bcetbl === null))) {
    return null;
  } else {
    return [ctbl, vtbl, mtbl, rtbl, noalloc, totaltbl, bcetbl];
  }
}

/** Push all elements of a vector onto the depth-check worklist at depth `d`. */
export function xaAstDepthPushVec(v: unknown, i: unknown, d: unknown, stk: unknown): unknown {
  if ((i < 0n)) {
    return stk;
  } else {
    return xaAstDepthPushVec(v, al_wrap((i - 1n)), d, cons(cons(al_at(v, i), d), stk));
  }
}

/**
 * Walk a list spine iteratively at depth `d` (matching `rt_msg_encode`/`rt_w2p_enc_val` spine encoding),
 * pushing nested pair/vector elements at depth `d + 1` onto `stk`.
 */
export function xaAstDepthScanList(xs: unknown, d: unknown, lim: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    const hd = head(xs);
    if ((pairp(hd) || vecp(hd))) {
      if ((d >= lim)) {
        return true;
      } else {
        return xaAstDepthScanList(tail(xs), d, lim, cons(cons(hd, al_wrap((d + 1n))), stk));
      }
    } else {
      return xaAstDepthScanList(tail(xs), d, lim, stk);
    }
  } else if (vecp(xs)) {
    if ((d >= lim)) {
      return true;
    } else {
      return xaAstDepthLoop(cons(cons(xs, al_wrap((d + 1n))), stk), lim);
    }
  } else {
    return xaAstDepthLoop(stk, lim);
  }
}

/** Explicit-stack traversal checking whether an S-expression / vector tree exceeds `lim` IPC nesting depth. */
export function xaAstDepthLoop(stk: unknown, lim: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const x = head(it);
    const d = tail(it);
    if ((d > lim)) {
      return true;
    } else if (pairp(x)) {
      return xaAstDepthScanList(x, d, lim, rem);
    } else if (vecp(x)) {
      if ((d >= lim)) {
        return true;
      } else {
        return xaAstDepthLoop(xaAstDepthPushVec(x, al_wrap((al_len(x) - 1n)), al_wrap((d + 1n)), rem), lim);
      }
    } else {
      return xaAstDepthLoop(rem, lim);
    }
  }
}

/** Return true if `x` exceeds `lim` nesting depth (matching `pmap-vec` IPC's spine-iterative encoding). */
export function xaAstExceedsDepthP(x: unknown, lim: unknown): unknown {
  if ((pairp(x) || vecp(x))) {
    return xaAstDepthLoop([cons(x, 0n)], lim);
  } else {
    return null;
  }
}

/** Explicit-stack structural equality step for arbitrarily deep ASTs, avoiding runtime `equal`'s 512-level cap. */
export function xaAstEqualStep(a: unknown, b: unknown, stk: unknown): unknown {
  if (al_eq(a, b)) {
    if (f64p(a)) {
      if (al_equal(a, b)) {
        if ((stk === null)) {
          return true;
        } else {
          return xaAstEqualStep(head(head(stk)), tail(head(stk)), tail(stk));
        }
      } else {
        return null;
      }
    } else if ((stk === null)) {
      return true;
    } else {
      return xaAstEqualStep(head(head(stk)), tail(head(stk)), tail(stk));
    }
  } else if ((pairp(a) && pairp(b))) {
    const ha = head(a);
    const hb = head(b);
    const ta = tail(a);
    const tb = tail(b);
    if (al_eq(ha, hb)) {
      if (f64p(ha)) {
        if (al_equal(ha, hb)) {
          return xaAstEqualStep(ta, tb, stk);
        } else {
          return null;
        }
      } else {
        return xaAstEqualStep(ta, tb, stk);
      }
    } else if (((pairp(ha) && pairp(hb)) || (vecp(ha) && vecp(hb)))) {
      if (((ta === null) && (tb === null))) {
        return xaAstEqualStep(ha, hb, stk);
      } else {
        return xaAstEqualStep(ha, hb, cons(cons(ta, tb), stk));
      }
    } else if ((pairp(ha) || pairp(hb) || vecp(ha) || vecp(hb))) {
      return null;
    } else if (al_equal(ha, hb)) {
      return xaAstEqualStep(ta, tb, stk);
    } else {
      return null;
    }
  } else if ((vecp(a) && vecp(b))) {
    const na = al_len(a);
    if ((!(na === al_len(b)))) {
      return null;
    } else {
      const nstk = xaStdPushElems(a, b, al_wrap((na - 1n)), stk);
      if ((nstk === null)) {
        return true;
      } else {
        return xaAstEqualStep(head(head(nstk)), tail(head(nstk)), tail(nstk));
      }
    }
  } else if ((pairp(a) || pairp(b) || vecp(a) || vecp(b))) {
    return null;
  } else if (al_equal(a, b)) {
    if ((stk === null)) {
      return true;
    } else {
      return xaAstEqualStep(head(head(stk)), tail(head(stk)), tail(stk));
    }
  } else {
    return null;
  }
}

/** Structural equality for AST expressions and bodies of arbitrary depth without hitting `equal`'s 512-level cap. */
export function xaAstEqualP(a: unknown, b: unknown): unknown {
  return xaAstEqualStep(a, b, null);
}

/**
 * Decide whether a function's 1-expression body may be inlined by `xa-o2-try-inline-ctor-acc` or `xa-typ-fn-returns-raw-i64-p`
 * so `stub-funs` retains it verbatim for parallel `-O2` workers while stripping all other function bodies.
 */
export function xaO2RwKeepFrecP(frec: unknown): unknown {
  const body = nth(3n, frec);
  if (((body === null) || (!(tail(body) === null)))) {
    return null;
  } else {
    const b0 = head(body);
    if (((pairp(b0) === null) || (symbolp(head(b0)) === null))) {
      return null;
    } else {
      const bh = al_str(head(b0));
      const arity = nth(1n, frec);
      const params = nth(2n, frec);
      if ((al_equal(bh, "vec") ||
        al_equal(bh, "__xa_raw_f64_struct") ||
        al_equal(bh, "__xa_raw_i64_struct") ||
        al_equal(bh, "vec-ref") ||
        al_equal(bh, "__xa_raw_f64_ref") ||
        al_equal(bh, "__xa_raw_i64_ref"))) {
        return al_bool((xaAstExceedsDepthP(body, 200n) === null));
      } else if ((al_equal(arity, 1n) &&
        pairp(params) &&
        symbolp(head(params)) &&
        (al_truthy(xaO2AdtAccBodyP(b0, al_str(head(params)), null)) ||
          al_truthy(xaO2PredBodyP(b0, al_str(head(params)), null))))) {
        return al_bool((xaAstExceedsDepthP(body, 200n) === null));
      } else {
        return null;
      }
    }
  }
}

/**
 * Build a compact stub function table for parallel `-O2` rewrite workers (keeping inlineable ctor/acc/pred bodies,
 * stripping all other AST bodies to `(list 0)` so IPC never ships the full module AST to every worker).
 */
export function xaO2RwBuildStubs(names: unknown, funs: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    if ((frec === null)) {
      return xaO2RwBuildStubs(tail(names), funs, acc);
    } else {
      const stub = (
        al_truthy(xaO2RwKeepFrecP(frec))
          ? frec
          : [head(frec), nth(1n, frec), null, ((nth(3n, frec) === null) ? null : [0n])]
      );
      return xaO2RwBuildStubs(tail(names), funs, xaSbPut(fn, stub, acc));
    }
  }
}

/** Precompute single-return status (`1` vs `2`) for every `noalloc0` function so parallel CSE never needs callee AST bodies. */
export function xaO2PrecomputeNoallocRetcnts(names: unknown, noalloc0: unknown, funs: unknown, globs: unknown, retcnts: unknown): unknown {
  if ((names === null)) {
    return retcnts;
  } else {
    const fn = head(names);
    if ((al_truthy(xaSbHasP(fn, noalloc0)) && (xaSbGetVal(fn, retcnts) === null))) {
      const v = (al_truthy(xaO2FunctionSingleRetP(fn, funs, globs, retcnts)) ? 1n : 2n);
      return xaO2PrecomputeNoallocRetcnts(tail(names), noalloc0, funs, globs, xaSbPut(fn, v, retcnts));
    } else {
      return xaO2PrecomputeNoallocRetcnts(tail(names), noalloc0, funs, globs, retcnts);
    }
  }
}

/** Partition functions into depth-safe `(fn frec mres)` items (<=200) for parallel `-O2` rewriting and `deep` names for sequential fallback. */
export function xaO2RwCollectItems(names: unknown, funs: unknown, mresTbl: unknown, safe: unknown, deep: unknown): unknown {
  if ((names === null)) {
    return cons(reverse(safe), reverse(deep));
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    const body = ((frec === null) ? null : nth(3n, frec));
    if (((frec === null) || (body === null))) {
      return xaO2RwCollectItems(tail(names), funs, mresTbl, safe, deep);
    } else if (al_truthy(xaAstExceedsDepthP(body, 200n))) {
      return xaO2RwCollectItems(tail(names), funs, mresTbl, safe, cons(fn, deep));
    } else {
      return xaO2RwCollectItems(tail(names), funs, mresTbl, cons([fn, frec, xaSbGetVal(fn, mresTbl)], safe), deep);
    }
  }
}

/**
 * Worker running `-O2` AST rewrites over one chunk of `(fn frec mres)` items using compact `stub-funs` and computing
 * updated `mres` in parallel; returns `(fn nfrec nmres)` or `(deep . fn)` for >200-deep rewritten bodies.
 */
export function xaO2RwChunkLoop(items: unknown, stubs: unknown, globs: unknown, fseed: unknown, tfn: unknown, typtbl: unknown, totaltbl0: unknown, noalloc0: unknown, fncaps: unknown, hasraw: unknown, retcnts: unknown, utbl: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else {
    const it = head(items);
    const fn = nth(0n, it);
    const frec = nth(1n, it);
    const mhit = nth(2n, it);
    const params = nth(2n, frec);
    const body = nth(3n, frec);
    const ft0 = ((typtbl === null) ? null : head(typtbl));
    const fhit = xaSbGetVal(fn, ft0);
    const ptypes = ((fhit === null) ? null : head(fhit));
    const mset = nth(2n, ((!(mhit === null)) ? mhit : xaAnalyzeFnBodyWith(params, body)));
    const allowbig = xaO2RawI64CtorBodyP(fn, body, typtbl);
    const tenv0 = xaTypEnvBindParams(params, ptypes, null);
    const sfenv0 = xaO2SfenvInitParams(params, ptypes, allowbig, mset, null);
    const ctxinfo = [
      fn,
      stubs,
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
    const rw = xaO2RwFixptPseed(body, pseed, stubs, mset, globs, ctxinfo, tenv0, sfenv0, 0n, null);
    const nbody = head(rw);
    const fchg = tail(rw);
    const nacc = (
      al_truthy(fchg)
        ? (
          al_truthy(xaAstExceedsDepthP(nbody, 200n))
            ? cons(cons(sym("deep"), fn), acc)
            : (() => {
              const nfrec = [nth(0n, frec), nth(1n, frec), params, nbody];
              const nmres = xaAnalyzeFnBodyWith(params, nbody);
              return cons([fn, nfrec, nmres], acc);
            })()
        )
        : acc
    );
    return xaO2RwChunkLoop(tail(items), stubs, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts, utbl, nacc);
  }
}

/** `pmap-vec` worker entry rewriting one slice of functions under `-O2`. */
export function xaO2RwChunkWorker(task: unknown): unknown {
  return xaO2RwChunkLoop(nth(0n, task), nth(1n, task), nth(2n, task), nth(3n, task), nth(4n, task), nth(5n, task), nth(6n, task), nth(7n, task), nth(8n, task), nth(9n, task), nth(10n, task), nth(11n, task), null);
}

/** Split a name list into `k` contiguous slices for parallel `-O2` AST rewriting. */
export function xaO2SplitNamesLoop(names: unknown, remk: unknown, q: unknown, r: unknown, acc: unknown): unknown {
  if ((remk <= 0n)) {
    return reverse(acc);
  } else {
    const sz = al_wrap((q + ((r > 0n) ? 1n : 0n)));
    const sp = xaBeA64ParTakeDrop(names, sz, null);
    return xaO2SplitNamesLoop(tail(sp), al_wrap((remk - 1n)), q, ((r > 0n) ? al_wrap((r - 1n)) : 0n), cons(head(sp), acc));
  }
}

/** Build a vector of parallel worker tasks from split `(fn frec mres)` chunks and compact `stub-funs`. */
export function xaO2MkRwTasksLoop(chunks: unknown, stubs: unknown, globs: unknown, fseed: unknown, tfn: unknown, typtbl: unknown, totaltbl0: unknown, noalloc0: unknown, fncaps: unknown, hasraw: unknown, retcnts: unknown, utbl: unknown, acc: unknown): unknown {
  if ((chunks === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaO2MkRwTasksLoop(tail(chunks), stubs, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts, utbl, cons(
      [head(chunks), stubs, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts, utbl],
      acc
    ));
  }
}

/** Apply one worker's `(fn nfrec nmres)` updates onto `funs` and `mres`, collecting `(deep . fn)` names for sequential fallback. */
export function xaO2ApplyRwUpdatesMres(upds: unknown, funs: unknown, mres: unknown, chg: unknown, deep: unknown): unknown {
  if ((upds === null)) {
    return [funs, chg, deep, mres];
  } else {
    const u = head(upds);
    if (al_eq(head(u), sym("deep"))) {
      return xaO2ApplyRwUpdatesMres(tail(upds), funs, mres, true, cons(tail(u), deep));
    } else {
      const fn = nth(0n, u);
      const nfrec = nth(1n, u);
      const wmr = nth(2n, u);
      const nmres = ((mres === null) ? null : xaSbPut(fn, wmr, mres));
      return xaO2ApplyRwUpdatesMres(tail(upds), xaSbPut(fn, nfrec, funs), nmres, true, deep);
    }
  }
}

/** Merge all parallel `-O2` worker update lists into `funs` and `mres` in deterministic chunk order. */
export function xaO2MergeRwVecMres(resVec: unknown, idx: unknown, n: unknown, funs: unknown, mres: unknown, chg: unknown, deep: unknown): unknown {
  if ((idx >= n)) {
    return [funs, chg, reverse(deep), mres];
  } else {
    const pr = xaO2ApplyRwUpdatesMres(al_at(resVec, idx), funs, mres, chg, deep);
    return xaO2MergeRwVecMres(resVec, al_wrap((idx + 1n)), n, nth(0n, pr), nth(3n, pr), nth(1n, pr), nth(2n, pr));
  }
}

/**
 * Run `-O2` AST rewrites across all functions (parallelizing via `pmap-vec` with compact `stub-funs` and 4/8/16 workers
 * for non-sandbox modules with >=160 defs), reusing and updating `mres-tbl` and returning `(list funs chg mres1)`.
 * The two paths are not interchangeable: the sequential loop lets later functions see earlier rewritten bodies (e.g.
 * generated constructors/accessors), while workers see the original stubs, so moving this threshold changes `-O2` code.
 */
export function xaO2RwDefunsParMres(names: unknown, funs: unknown, globs: unknown, fseed: unknown, tfn: unknown, typtbl: unknown, totaltbl0: unknown, noalloc0: unknown, fncaps: unknown, hasraw: unknown, retcnts: unknown, mresTbl: unknown, sb: unknown, utbl: unknown): unknown {
  const n = xaListLen(names);
  if (((sb === null) && (n >= 160n))) {
    const pr = xaO2RwCollectItems(names, funs, mresTbl, null, null);
    const safe = head(pr);
    const deep0 = tail(pr);
    const ns = xaListLen(safe);
    if ((ns < 80n)) {
      return xaO2RwDefunsLoopMres(
        names,
        funs,
        globs,
        fseed,
        tfn,
        typtbl,
        totaltbl0,
        noalloc0,
        fncaps,
        hasraw,
        retcnts,
        mresTbl,
        null,
        utbl
      );
    } else {
      const stubs = xaO2RwBuildStubs(names, funs, null);
      const retcnts1 = (
        (noalloc0 === null)
          ? retcnts
          : xaO2PrecomputeNoallocRetcnts(names, noalloc0, funs, globs, retcnts)
      );
      const nw = ((ns >= 640n) ? 16n : ((ns >= 320n) ? 8n : 4n));
      const chunks = xaO2SplitNamesLoop(safe, nw, al_wrap(al_div(ns, nw)), al_mod(ns, nw), null);
      const tasks = xaO2MkRwTasksLoop(chunks, stubs, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts1, utbl, null);
      const resVec = pmapVec(xaO2RwChunkWorker, tasks);
      const mr = xaO2MergeRwVecMres(resVec, 0n, al_len(resVec), funs, mresTbl, null, null);
      const funs1 = nth(0n, mr);
      const chg1 = nth(1n, mr);
      const deep = xaAppendFast(deep0, nth(2n, mr));
      const mres1 = nth(3n, mr);
      if ((deep === null)) {
        return [funs1, chg1, mres1];
      } else {
        return xaO2RwDefunsLoopMres(
          deep,
          funs1,
          globs,
          fseed,
          tfn,
          typtbl,
          totaltbl0,
          noalloc0,
          fncaps,
          hasraw,
          retcnts1,
          mres1,
          chg1,
          utbl
        );
      }
    }
  } else {
    return xaO2RwDefunsLoopMres(
      names,
      funs,
      globs,
      fseed,
      tfn,
      typtbl,
      totaltbl0,
      noalloc0,
      fncaps,
      hasraw,
      retcnts,
      mresTbl,
      null,
      utbl
    );
  }
}

/**
 * Top-level `-O2` AST optimization driver reusing precomputed `mres0` (also after a stripping pass that left the function
 * table and order untouched), optionally skipping redundant generic pre-check when callers already ran
 * `xa-o2-precheck-types-with`, and returning `(list mod2 rwchg mres1)`.
 */
export function xaO2TransformModMresOpts(mod0: unknown, mres0: unknown, skipGchk: unknown): unknown {
  const tt0 = xaCmodTyptbl(mod0);
  const st0 = ((tt0 === null) ? null : head(tail(tt0)));
  const notc = al_bool((!(xaNthSafe(6n, xaCmodCflags(mod0)) === null)));
  const hasgen0 = al_or(
    xaCmodStrictTypesP(mod0),
    () => (
      (!(st0 === null))
        ? al_or(
          xaSbHasP(" ?has_gen", st0),
          () => al_or(
            (
              al_truthy(xaSbHasP(" ?has_ho_strong", st0))
                ? (al_bool((!al_truthy(xaTypTableEmptyP(tt0)))) || al_bool((xaCmodSandboxP(mod0) === null)))
                : null
            ),
            () => (al_truthy(xaSbHasP(" ?has_ho", st0)) ? al_bool((!al_truthy(xaTypTableEmptyP(tt0)))) : null)
          )
        )
        : null
    )
  );
  const _gchk = (
    ((skipGchk === null) &&
      (notc === null) &&
      al_truthy(hasgen0) &&
      (xaSbHasP(" ?o2_transformed", st0) === null))
      ? xaInferTypesModOpts(xaInferFixparamsWith(mod0, mres0), true, null)
      : null
  );
  const mod = xaStripLetAnnMod(mod0);
  const names = xaCmodXcmfunord(mod);
  const funs0 = xaCmodXcmfuns(mod);
  const sb = xaCmodSandboxP(mod);
  const mr0 = (
    ((!(mres0 === null)) &&
      (al_eq(mod, mod0) || (al_eq(funs0, xaCmodXcmfuns(mod0)) && al_eq(names, xaCmodXcmfunord(mod0)))))
      ? mres0
      : xaO2MresBuild(names, funs0, null)
  );
  const fseed = xaO2BshadFns(names, null);
  const totaltbl0 = xaO2ComputeTotaltblWith(mod, mr0);
  const rwTotal = (
    al_truthy(notc)
      ? (() => {
        const tt = xaCmodTyptbl(mod);
        return xaO2TotalGuardFree(names, totaltbl0, ((tt === null) ? null : head(tt)), null);
      })()
      : totaltbl0
  );
  const hasraw = xaO2ModHasRawStructP(mod);
  const sr0 = xaO2NoallocSeedWith(names, funs0, hasraw, mr0, null, null);
  const noalloc0 = xaO2NoallocFixpt(tail(sr0), funs0, head(sr0), hasraw);
  const rwr = xaO2RwDefunsParMres(names, funs0, xaCmodXcmglobs(mod), fseed, xaCmodTraceFn(mod), (al_truthy(notc) ? null : xaCmodTyptbl(mod)), rwTotal, noalloc0, xaCmodFncaps(mod), hasraw, xaNthSafe(5n, xaCmodCflags(mod)), mr0, sb, xaCmodUtbl(mod));
  const nfuns = nth(0n, rwr);
  const rwchg = nth(1n, rwr);
  const mres1 = nth(2n, rwr);
  const v = tail(tail(tail(mod)));
  const mod1a = (al_truthy(rwchg) ? xaCmodWithV(mod, mapPut(v, 0n, nfuns)) : mod);
  const tt1 = xaCmodTyptbl(mod1a);
  const st1 = ((tt1 === null) ? null : head(tail(tt1)));
  const mod1 = (
    ((!(st1 === null)) && al_truthy(hasgen0))
      ? xaCmodSetTyptbl(mod1a, [head(tt1), xaSbPut(" ?o2_transformed", true, st1)])
      : mod1a
  );
  const lintbl = xaO2ComputeLintblMres(mod1, al_bool((rwchg === null)), noalloc0, totaltbl0, fseed, hasraw, mres1);
  const mod2 = xaCmodSetLintbl(
    xaCmodSetO2(
      mod1,
      [true, null, xaCmodTyptbl(mod1), xaCmodCflags(mod1), xaCmodRetguard(mod1), xaCmodExtra(mod1)]
    ),
    lintbl
  );
  return [mod2, rwchg, mres1];
}

/**
 * Queries whether a function parameter is certified for FBIP in-place HAMT map updates in `lintbl` (never a `&`
 * borrow parameter, whose caller still owns the map).
 */
export function xaO2ParamMlinP(fname: unknown, pname: unknown, mod: unknown): unknown {
  const mtbl = xaLintblMap(xaCmodLintbl(mod));
  if ((mtbl === null)) {
    return null;
  } else {
    const hit = xaSbGetVal(fname, mtbl);
    return (
      (!(hit === null))
        ? (
          al_truthy(xaStrInListP(pname, hit))
            ? al_bool((xaO2ParamBorrowP(fname, pname, mod) === null))
            : null
        )
        : null
    );
  }
}

/**
 * Queries whether a function parameter is certified for FBIP in-place destructive `reverse` in `lintbl` (never a `&`
 * borrow parameter).
 */
export function xaO2ParamRlinP(fname: unknown, pname: unknown, mod: unknown): unknown {
  const rtbl = xaLintblRev(xaCmodLintbl(mod));
  if ((rtbl === null)) {
    return null;
  } else {
    const hit = xaSbGetVal(fname, rtbl);
    return (
      (!(hit === null))
        ? (
          al_truthy(xaStrInListP(pname, hit))
            ? al_bool((xaO2ParamBorrowP(fname, pname, mod) === null))
            : null
        )
        : null
    );
  }
}

/**
 * True when a declared raw parameter type is a `&` borrow (Wave-T18): a symbol named exactly one of the borrow
 * container types, or a list headed by one. Whole names only, so `&rest`, `&open` and other markers never match.
 */
export function xaO2BorrowRawtP(rawt: unknown): unknown {
  const h = (pairp(rawt) ? head(rawt) : rawt);
  return (
    symbolp(h)
      ? (
        (!(h === null))
          ? xaStrIn(
            stringDowncase(al_str(h)),
            "&vec",
            "&map",
            "&record",
            "&strbuf",
            "&i64-vec",
            "&f64-vec",
            "&f32-vec",
            "&i32-vec",
            "&u8-vec"
          )
          : null
      )
      : null
  );
}

/** Element `i` of a list, or nil past its end (or for a non-list). */
export function xaO2NthOrNil(xs: unknown, i: unknown): unknown {
  if ((pairp(xs) === null)) {
    return null;
  } else if ((i <= 0n)) {
    return head(xs);
  } else {
    return xaO2NthOrNil(tail(xs), (i - 1n));
  }
}

/** Index of the parameter named `pname` in `params` from `i`, or -1. */
export function xaO2ParamIndex(params: unknown, pname: unknown, i: unknown): unknown {
  if ((pairp(params) === null)) {
    return -1n;
  } else if (al_equal(al_str(head(params)), pname)) {
    return i;
  } else {
    return xaO2ParamIndex(tail(params), pname, (i + 1n));
  }
}

/**
 * True when parameter `pname` of module function `fname` is a `&` borrow: its uniqueness slot is `(bor . base)`, or
 * its raw type (kept under `" ?gfn:<name>"` in generic modules) is a borrow type (xa-o2-borrow-rawt-p).
 */
export function xaO2ParamBorrowP(fname: unknown, pname: unknown, mod: unknown): unknown {
  const frec = xaSbGetVal(fname, xaCmodXcmfuns(mod));
  const idx = (pairp(frec) ? xaO2ParamIndex(nth(2n, frec), pname, 0n) : -1n);
  const uh = xaUqUtblGet(fname, xaCmodUtbl(mod));
  const slot = ((pairp(uh) && pairp(tail(uh))) ? xaO2NthOrNil(head(tail(uh)), idx) : null);
  const tt = xaCmodTyptbl(mod);
  const st = (pairp(tt) ? head(tail(tt)) : null);
  const gf = ((st === null) ? null : xaSbGetVal((" ?gfn:" + fname), st));
  return (
    (idx >= 0n)
      ? (
        (pairp(slot) && al_eq(head(slot), sym("bor")))
          ? true
          : (pairp(gf) ? xaO2BorrowRawtP(xaO2NthOrNil(head(gf), idx)) : null)
      )
      : null
  );
}

/**
 * `mset` extended with every `&` borrow parameter of `fname` (xa-o2-param-borrow-p), so the HAMT map and `reverse`
 * linear-ownership seeds (xa-o2-mlin-init-flags, xa-o2-rlin-init-flags) never take a borrowed parameter as a candidate.
 */
export function xaO2BorrowMset(fname: unknown, params: unknown, mod: unknown, mset: unknown): unknown {
  if ((pairp(params) === null)) {
    return mset;
  } else if (al_truthy(xaO2ParamBorrowP(fname, al_str(head(params)), mod))) {
    return xaO2BorrowMset(fname, tail(params), mod, xaAvlPut(al_str(head(params)), true, mset));
  } else {
    return xaO2BorrowMset(fname, tail(params), mod, mset);
  }
}

/** Enforces static `--caps` permission for a builtin during `-O2` precheck to match `-O1` codegen rejections. */
export function xaO2PreCapGuard(hname: unknown, cspec: unknown): unknown {
  if ((cspec === null)) {
    return true;
  } else {
    const rc = xaOpRequiredCap(hname);
    if (((!(rc === null)) && (xaCapAllowedP(rc, tail(cspec)) === null))) {
      throw new Error(("Capability error in codegen: " + (hname + (" requires capability " + rc))));
    } else {
      return true;
    }
  }
}

/** `xa-o2-pre-cap-guard` for a direct builtin call, using its call-site capability (`xa-op-call-required-cap`). */
export function xaO2PreCallCapGuard(hname: unknown, args: unknown, cspec: unknown): unknown {
  if ((cspec === null)) {
    return true;
  } else {
    const rc = xaOpCallRequiredCap(hname, args);
    if (((!(rc === null)) && (xaCapAllowedP(rc, tail(cspec)) === null))) {
      throw new Error(("Capability error in codegen: " + (hname + (" requires capability " + rc))));
    } else {
      return true;
    }
  }
}

/** Validates `let`/`let*` binding lists are proper lists of 2-element `(sym expr)` pairs during `-O2` precheck. */
export function xaO2PreLetBndsOkP(bnds: unknown): unknown {
  if ((bnds === null)) {
    return true;
  } else if ((pairp(bnds) === null)) {
    return null;
  } else {
    const b = head(bnds);
    if ((pairp(b) &&
      al_truthy(xaAsmProperListP(b)) &&
      symbolp(head(b)) &&
      pairp(tail(b)) &&
      (tail(tail(b)) === null))) {
      return xaO2PreLetBndsOkP(tail(bnds));
    } else {
      return null;
    }
  }
}

/** Queues `let*` RHSs and body with sequentially extended lexical scope for `-O2` precheck. */
export function xaO2PrePushLetstar(bnds: unknown, body: unknown, lex: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return xaPushExprsWith(lex, stk, body);
  } else {
    const b = head(bnds);
    const s1 = cons(cons(nth(1n, b), lex), stk);
    return xaO2PrePushLetstar(tail(bnds), body, xaAvlPut(al_str(head(b)), true, lex), s1);
  }
}

/** Validates `cond` clauses and queues expressions up to the first unconditional catch-all (`t`/`else`/`otherwise`). */
export function xaO2PrePushCond(cls: unknown, lex: unknown, funs: unknown, globs: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if (((pairp(cl) === null) || (xaAsmProperListP(cl) === null))) {
      throw new Error("Malformed cond clause");
    } else {
      const tst = head(cl);
      const iscatch = (
        (al_equal(tst, true) && (xaSbHasP("t", lex) === null))
          ? true
          : (
            (al_equal(tst, sym("else")) || al_equal(tst, sym("otherwise")))
              ? xaO2TfCondKwP(tst, lex, funs, globs)
              : null
          )
      );
      if (al_truthy(iscatch)) {
        return xaPushExprsWith(lex, stk, tail(cl));
      } else {
        return xaO2PrePushCond(tail(cls), lex, funs, globs, xaPushExprsWith(lex, stk, cl));
      }
    }
  }
}

/** Validates `case` clauses and queues bodies up to the first default arm (`else`/`t`) during `-O2` precheck. */
export function xaO2PrePushCase(cls: unknown, lex: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if (((pairp(cl) === null) || (xaAsmProperListP(cl) === null))) {
      throw new Error("Malformed case clause");
    } else {
      const s1 = xaPushExprsWith(lex, stk, tail(cl));
      if (al_truthy(xaCaseIsDefHeadP(head(cl)))) {
        return s1;
      } else {
        return xaO2PrePushCase(tail(cls), lex, s1);
      }
    }
  }
}

/** Whitelist of compiler-synthesized internal range/paren/subtag helpers accepted by `-O2` precheck at fixed arities. */
export function xaO2PreSpecialCallP(hn: unknown, argc: unknown): unknown {
  return (
    (al_equal(hn, "xa-std-lparen") && al_equal(argc, 0n)) ||
    (
      (al_equal(hn, "xa-std-rparen") && al_equal(argc, 0n)) ||
      (
        (al_equal(hn, "__xa_plain_vec_p") && al_equal(argc, 1n)) ||
        (
          (al_equal(hn, "__xa_raw_f64_struct_p") && al_equal(argc, 3n)) ||
          (
            (al_equal(hn, "__xa_raw_i64_struct_p") && al_equal(argc, 3n)) ||
            (
              (al_equal(hn, "__xa_str_range_to_sym") && al_equal(argc, 3n)) ||
              (
                (al_equal(hn, "__xa_str_range_to_str") && al_equal(argc, 3n)) ||
                (
                  (al_equal(hn, "__xa_slice_chk") && al_equal(argc, 3n)) ||
                  (
                    (al_equal(hn, "__xa_map_get_str_range") && al_equal(argc, 4n)) ||
                    (al_equal(hn, "__xa_str_range_eq") && al_equal(argc, 4n))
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

/** Validates call arity (<=1030 args), capability permission, and binding existence for `-O2` == `-O1` error parity. */
export function xaO2PreCheckCall(hn: unknown, args: unknown, argc: unknown, lex: unknown, rem: unknown, funs: unknown, globs: unknown, cspec: unknown, intop: unknown): unknown {
  if ((al_equal(hn, "__xa_par_vec") ||
    al_equal(hn, "__xa_par_ref") ||
    al_equal(hn, "__xa_par_run") ||
    al_equal(hn, "__xa_future") ||
    al_equal(hn, "__xa_ffi_cb"))) {
    const _ac = (al_equal(hn, "__xa_par_vec") ? true : (al_equal(hn, "__xa_par_ref") ? xaArityCheck(hn, cons(2n, 2n), argc) : (al_equal(hn, "__xa_ffi_cb") ? (() => {
      xaO2PreCapGuard(hn, cspec);
      return xaArityCheck(hn, cons(3n, 3n), argc);
    })() : xaArityCheck(hn, cons(1n, 1n), argc))));
    return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop);
  } else if ((!(xaSbHasP(hn, lex) === null))) {
    return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop);
  } else if ((al_truthy(xaNtCastHeadP(hn)) && al_equal(argc, 2n))) {
    return xaO2PreLoop(xaPushExprsWith(lex, rem, tail(args)), funs, globs, cspec, intop);
  } else if (al_truthy(xaO2PreSpecialCallP(hn, argc))) {
    return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop);
  } else {
    const fhit = xaSbGet(hn, funs);
    if ((al_bool((fhit === null)) === null)) {
      const frec = tail(fhit);
      const ar = nth(1n, frec);
      const _ac = ((ar < 0n) ? true : xaArityCheck(hn, cons(ar, ar), argc));
      if ((argc > 1030n)) {
        throw new Error("Too many call arguments (max 1030)");
      } else {
        return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop);
      }
    } else {
      const bn = xaBiName(hn);
      const binfo = xaBuiltinInfo(bn);
      if ((al_bool((binfo === null)) === null)) {
        const _cg = xaO2PreCallCapGuard(bn, args, cspec);
        const _ac = xaArityCheck(bn, xaBuiltinArityRange(bn, head(binfo)), argc);
        return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop);
      } else if ((al_equal(hn, "t") || al_equal(hn, "nil"))) {
        return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop);
      } else {
        throw new Error(("Unbound variable: " + hn));
      }
    }
  }
}

/**
 * Single-pass explicit-stack validator matching every `-O1` compile-time rejection before `-O2` DCE/folding
 * can erase dead errors.
 */
export function xaO2PreLoop(stk: unknown, funs: unknown, globs: unknown, cspec: unknown, intop: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const expr = head(top);
    const lex = tail(top);
    if (((expr === null) || numberp(expr) || stringp(expr) || al_eq(expr, true))) {
      return xaO2PreLoop(rem, funs, globs, cspec, intop);
    } else if (symbolp(expr)) {
      const nm = al_str(expr);
      if ((al_truthy(xaSbHasP(nm, lex)) ||
        al_equal(nm, "t") ||
        al_equal(nm, "nil") ||
        al_truthy(xaSbHasP(nm, funs)))) {
        return xaO2PreLoop(rem, funs, globs, cspec, intop);
      } else {
        const bn = xaBiName(nm);
        if ((!(xaBuiltinInfo(bn) === null))) {
          const _cg = xaO2PreCapGuard(bn, cspec);
          return xaO2PreLoop(rem, funs, globs, cspec, intop);
        } else {
          throw new Error(("Unbound variable: " + nm));
        }
      }
    } else if ((pairp(expr) === null)) {
      return xaO2PreLoop(rem, funs, globs, cspec, intop);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      const argc = xaChkPlen(args, 0n);
      if ((argc < 0n)) {
        throw new Error("Malformed form: improper list");
      } else if ((symbolp(hd) === null)) {
        return xaO2PreLoop(xaPushExprsWith(lex, rem, expr), funs, globs, cspec, intop);
      } else {
        switch (hd) {
          case sym("quote"):
          {
            if ((!(argc === 1n))) {
              throw new Error("Malformed quote form");
            } else {
              return xaO2PreLoop(rem, funs, globs, cspec, intop);
            }
          }
          case sym("if"):
          {
            if (((argc < 2n) || (argc > 3n))) {
              throw new Error("Malformed if form");
            } else {
              return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop);
            }
          }
          case sym("let"):
          {
            if (((argc < 1n) || (xaO2PreLetBndsOkP(head(args)) === null))) {
              throw new Error("Malformed let form");
            } else {
              const bnds = head(args);
              const s1 = xaPushLetRhss(bnds, lex, rem);
              const nlex = xaSymSetAddList(xaCapLetNames(bnds, null), lex);
              return xaO2PreLoop(xaPushExprsWith(nlex, s1, tail(args)), funs, globs, cspec, intop);
            }
          }
          case sym("let*"):
          {
            if (((argc < 1n) || (xaO2PreLetBndsOkP(head(args)) === null))) {
              throw new Error("Malformed let* form");
            } else {
              return xaO2PreLoop(xaO2PrePushLetstar(head(args), tail(args), lex, rem), funs, globs, cspec, intop);
            }
          }
          case sym("mv-let"):
          {
            if (((argc < 2n) || (xaAsmProperListP(head(args)) === null))) {
              throw new Error("Malformed mv-let form");
            } else {
              const _idok = xaPureIdChk(head(args));
              const pns = xaPureParamNames(head(args), null);
              const nlex = xaSymSetAddList(pns, lex);
              return xaO2PreLoop(cons(cons(nth(1n, args), lex), xaPushExprsWith(nlex, rem, tail(tail(args)))), funs, globs, cspec, intop);
            }
          }
          case sym("lambda"):
          {
            if (((argc < 1n) || (xaAsmProperListP(head(args)) === null))) {
              throw new Error("Malformed lambda form");
            } else if ((xaListLen(head(args)) > 1030n)) {
              throw new Error("Too many function parameters (max 1030)");
            } else {
              const _idok = xaPureIdChk(head(args));
              const lh = xaParseLambdaHdr(args);
              const pns = nth(1n, lh);
              const lbody = nth(4n, lh);
              const _lmc = (
                al_truthy(intop)
                  ? xaAnalyzeFnBodyWith(xaAppendFast(pns, xaAvlKeysStk([lex], null)), lbody)
                  : null
              );
              if ((al_truthy(intop) && (al_bool((head(_lmc) === null)) === null))) {
                throw new Error("Pure error: TAG_CELL mutable closure box is not supported");
              } else {
                const nlex = xaSymSetAddList(pns, lex);
                return xaO2PreLoop(xaPushExprsWith(nlex, rem, lbody), funs, globs, cspec, intop);
              }
            }
          }
          case sym("case"):
          {
            if ((argc < 1n)) {
              throw new Error("Malformed case form");
            } else {
              return xaO2PreLoop(xaO2PrePushCase(tail(args), lex, cons(cons(head(args), lex), rem)), funs, globs, cspec, intop);
            }
          }
          case sym("cond"):
          {
            return xaO2PreLoop(xaO2PrePushCond(args, lex, funs, globs, rem), funs, globs, cspec, intop);
          }
          case sym("setq"):
          {
            throw new Error("Pure error: Alien is strictly pure; setq is not supported");
          }
          case sym("while"):
          {
            throw new Error("Pure error: Alien is strictly pure; while is not supported");
          }
          case sym("defvar"):
          {
            throw new Error("Pure error: Alien is strictly pure; defvar is not supported");
          }
          case sym("return-val"):
          {
            return xaO2PreLoop((pairp(args) ? cons(cons(head(args), lex), rem) : rem), funs, globs, cspec, intop);
          }
          case sym("progn"):
          case sym("and"):
          case sym("or"):
          case sym("values"):
          case sym("with-arena"):
          case sym("catch-return"):
          {
            return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop);
          }
          default:
          {
            const hn = al_str(hd);
            if (((al_len(hn) > 0n) && (al_at(hn, 0n) === 95n))) {
              if (al_equal(hn, "__xa_vec_lit")) {
                return xaO2PreLoop(rem, funs, globs, cspec, intop);
              } else if (al_equal(hn, "__xa_contract_fail")) {
                return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop);
              } else if (al_equal(hn, "__xa_contract_nonnegative")) {
                const _ac = xaArityCheck(">=", cons(2n, 2n), argc);
                return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop);
              } else if ((al_equal(hn, "__xa_raw_f64_struct") || al_equal(hn, "__xa_raw_i64_struct"))) {
                if ((argc < 1n)) {
                  throw new Error(("Malformed " + hn));
                } else {
                  return xaO2PreLoop(xaPushExprsWith(lex, rem, tail(args)), funs, globs, cspec, intop);
                }
              } else if ((al_equal(hn, "__xa_raw_f64_ref") || al_equal(hn, "__xa_raw_i64_ref"))) {
                if ((!(argc === 2n))) {
                  throw new Error(("Malformed " + hn));
                } else {
                  return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop);
                }
              } else if (al_equal(hn, "__xa_plain_vec_p")) {
                if ((!(argc === 1n))) {
                  throw new Error("Malformed __xa_plain_vec_p");
                } else {
                  return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop);
                }
              } else if ((al_equal(hn, "__xa_raw_f64_struct_p") || al_equal(hn, "__xa_raw_i64_struct_p"))) {
                if ((!(argc === 3n))) {
                  throw new Error(("Malformed " + hn));
                } else {
                  return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop);
                }
              } else if (al_equal(hn, "__xa_lam_ret")) {
                if (((!(argc === 1n)) || (stringp(head(args)) === null))) {
                  throw new Error("Malformed __xa_lam_ret");
                } else {
                  return xaO2PreLoop(rem, funs, globs, cspec, intop);
                }
              } else if (al_equal(hn, "__xa_setq")) {
                if (((!(argc === 2n)) || (symbolp(head(args)) === null))) {
                  throw new Error("Malformed __xa_setq form");
                } else {
                  const vnm = al_str(head(args));
                  if ((xaSbHasP(vnm, lex) === null)) {
                    throw new Error(("Pure error: __xa_setq requires unboxed local slot: " + vnm));
                  } else {
                    return xaO2PreLoop(cons(cons(nth(1n, args), lex), rem), funs, globs, cspec, intop);
                  }
                }
              } else if (al_equal(hn, "__xa_uniq")) {
                if (((argc < 2n) || (argc > 4n))) {
                  throw new Error("Malformed __xa_uniq form");
                } else {
                  return xaO2PreLoop(cons(cons(nth(1n, args), lex), rem), funs, globs, cspec, intop);
                }
              } else if (al_equal(hn, "__xa_while")) {
                if ((argc < 1n)) {
                  throw new Error("Malformed __xa_while form");
                } else {
                  return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop);
                }
              } else {
                return xaO2PreCheckCall(hn, args, argc, lex, rem, funs, globs, cspec, intop);
              }
            } else {
              return xaO2PreCheckCall(hn, args, argc, lex, rem, funs, globs, cspec, intop);
            }
          }
        }
      }
    }
  }
}

/**
 * Validates parameter counts (<=1030), form shapes, `TAG_CELL` bans, and bodies for all module functions in
 * `-O2` precheck, reusing precomputed `mres-tbl` entries when available.
 */
export function xaO2PreCheckDefunsWith(names: unknown, funs: unknown, globs: unknown, cspec: unknown, mresTbl: unknown): unknown {
  if ((names === null)) {
    return true;
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    if ((frec === null)) {
      return xaO2PreCheckDefunsWith(tail(names), funs, globs, cspec, mresTbl);
    } else {
      const params = nth(2n, frec);
      const body = nth(3n, frec);
      if ((body === null)) {
        return xaO2PreCheckDefunsWith(tail(names), funs, globs, cspec, mresTbl);
      } else if ((xaListLen(params) > 1030n)) {
        throw new Error("Too many function parameters (max 1030)");
      } else if (((xaAsmProperListP(params) === null) ||
        (xaO2ScAllSymsP(params) === null) ||
        (xaAsmProperListP(body) === null))) {
        throw new Error(("Malformed defun form: " + fn));
      } else {
        const mhit = xaSbGetVal(fn, mresTbl);
        const mc = ((!(mhit === null)) ? mhit : xaAnalyzeFnBodyWith(params, body));
        if ((al_bool((head(mc) === null)) === null)) {
          throw new Error("Pure error: TAG_CELL mutable closure box is not supported");
        } else {
          const lex0 = xaSymSetAddList(params, null);
          const _ok = xaO2PreLoop(xaPushExprsWith(lex0, null, body), funs, globs, cspec, null);
          return xaO2PreCheckDefunsWith(tail(names), funs, globs, cspec, mresTbl);
        }
      }
    }
  }
}

/** Seed -O2 pre-check function table with (extern-c ...) declarations so FFI calls validate arity cleanly. */
export function xaO2PreSeedFfiExterns(exts: unknown, funs: unknown): unknown {
  if ((exts === null)) {
    return funs;
  } else {
    const d = head(exts);
    const anm = xaFfiExtAlienName(d);
    const ar = xaFfiListLen(xaFfiExtParams(d));
    return xaO2PreSeedFfiExterns(tail(exts), xaSbPut(anm, [null, ar], funs));
  }
}

/** Entry point running `-O1`-equivalent compile-time validation reusing precomputed `mres-tbl`. */
export function xaO2PrecheckModWith(mod: unknown, mresTbl: unknown): unknown {
  const gord = xaCmodXcmglobord(mod);
  if ((!(gord === null))) {
    throw new Error(("Pure error: mutable globals are not supported: " + tail(head(gord))));
  } else {
    const ffi = xaCmodFfi(mod);
    const exts = (pairp(ffi) ? head(ffi) : null);
    const funs = xaO2PreSeedFfiExterns(exts, xaCmodXcmfuns(mod));
    const globs = xaCmodXcmglobs(mod);
    const cspec = xaCmodCaps(mod);
    const _ok1 = xaO2PreCheckDefunsWith(xaCmodXcmfunord(mod), funs, globs, cspec, mresTbl);
    const _ok2 = xaO2PreLoop(xaPushExprsWith(null, null, xaCmodXcmtops(mod)), funs, globs, cspec, true);
    return mod;
  }
}

/**
 * Verifies a function has unique non-reserved parameter names and 1–4 `f64`-typed parameters for `$f64` ABI
 * eligibility.
 */
export function xaO2F64abiCountF64(params: unknown, ptypes: unknown, seen: unknown, nf64: unknown): unknown {
  if ((params === null)) {
    return (al_bool((nf64 >= 1n)) && al_bool((nf64 <= 4n)));
  } else {
    const p = al_str(head(params));
    if ((al_equal(p, "nil") || al_equal(p, "t") || (!(xaSbHasP(p, seen) === null)))) {
      return null;
    } else {
      const pt = ((ptypes === null) ? 0n : head(ptypes));
      const rpt = ((ptypes === null) ? null : tail(ptypes));
      if (al_equal(pt, "f64")) {
        if ((nf64 >= 4n)) {
          return null;
        } else {
          return xaO2F64abiCountF64(tail(params), rpt, xaAvlPut(p, true, seen), (nf64 + 1n));
        }
      } else {
        return xaO2F64abiCountF64(tail(params), rpt, xaAvlPut(p, true, seen), nf64);
      }
    }
  }
}

