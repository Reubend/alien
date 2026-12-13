// [Alien pure view (ts) | 103 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function mapDel(m: any, k: any): any { const out = new Map(m); out.delete(k); return out; }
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

/**
 * Explicit-stack generic type evaluator implementing bidirectional HM inference, flow-sensitive narrowing,
 * `let*` generalization, `mv-let`/`values` destructuring, `case`/`cond` joins, and lambda inference.
 */
export function xaGtypEval(expr: unknown, env: unknown, kstk: unknown, state: unknown, dyn: unknown): unknown {
  if ((expr === null)) {
    return xaGtypCont("nil", env, kstk, state, dyn);
  } else if (f64p(expr)) {
    return xaGtypCont("f64", env, kstk, state, dyn);
  } else if (numberp(expr)) {
    return xaGtypCont(xaGtypIntLitType(expr), env, kstk, state, dyn);
  } else if (stringp(expr)) {
    return xaGtypCont("str", env, kstk, state, dyn);
  } else if (symbolp(expr)) {
    const sr = xaGtypEvalSym(expr, env, state, dyn);
    return xaGtypCont(head(sr), env, kstk, state, tail(sr));
  } else if ((pairp(expr) === null)) {
    return xaGtypCont(null, env, kstk, state, dyn);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((symbolp(hd) === null)) {
      return xaGtypEval(hd, env, cons([0n, "", expr, null, args, env], kstk), state, dyn);
    } else {
      switch (hd) {
        case sym("quote"):
        {
          const qr = xaGtypQuoteEval(head(args), null, dyn);
          return xaGtypCont(head(qr), env, kstk, state, tail(qr));
        }
        case sym("progn"):
        case sym("with-arena"):
        {
          if ((args === null)) {
            return xaGtypCont(null, env, kstk, state, dyn);
          } else if ((tail(args) === null)) {
            return xaGtypEval(head(args), env, kstk, state, dyn);
          } else {
            return xaGtypEval(head(args), env, cons([4n, xaGtypPushPairsEnv(tail(args), env), true, null], kstk), state, dyn);
          }
        }
        case sym("let"):
        case sym("let*"):
        {
          const bnds = head(args);
          const body = tail(args);
          if ((body === null)) {
            return xaGtypCont(null, env, kstk, state, dyn);
          } else {
            const bprog = xaMacMkProgn(body);
            if ((bnds === null)) {
              return xaGtypEval(bprog, env, kstk, state, dyn);
            } else {
              const b0 = head(bnds);
              const v0 = al_str(xaMacBndVar(b0));
              const r0 = nth(1n, b0);
              const bgid = tail(dyn);
              const fr = (
                al_eq(hd, sym("let*"))
                  ? [3n, v0, tail(bnds), bprog, env, bgid, r0]
                  : [2n, v0, tail(bnds), bprog, env, env, bgid, r0]
              );
              return xaGtypEval(r0, env, cons(fr, kstk), state, dyn);
            }
          }
        }
        case sym("mv-let"):
        {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return xaGtypCont(null, env, kstk, state, dyn);
          } else {
            return xaGtypEval(nth(1n, args), env, cons([14n, head(args), tail(tail(args)), env], kstk), state, dyn);
          }
        }
        case sym("lambda"):
        {
          return xaGtypEvalLambdaArm(args, env, kstk, state, dyn);
        }
        case sym("values"):
        {
          if ((args === null)) {
            return xaGtypCont(["values", null], env, kstk, state, dyn);
          } else if ((tail(args) === null)) {
            return xaGtypEval(head(args), env, kstk, state, dyn);
          } else {
            return xaGtypEval(head(args), env, cons([13n, null, tail(args), env], kstk), state, dyn);
          }
        }
        case sym("future"):
        {
          if (pairp(args)) {
            const _wp = xaGtypChkWorkerEff("future", xaGtypLamEffBody([head(args)], env, state, head(dyn)), state);
            return xaGtypEval(head(args), env, cons([15n, env], kstk), state, dyn);
          } else {
            return xaGtypCont("future", env, kstk, state, dyn);
          }
        }
        case sym("if"):
        {
          if ((args === null)) {
            return xaGtypCont(null, env, kstk, state, dyn);
          } else if ((!pairp(tail(args)))) {
            return xaGtypEval(head(args), env, cons([4n, xaGtypPushPairsEnv(tail(args), env), null, null], kstk), state, dyn);
          } else if ((tail(tail(args)) === null)) {
            return xaGtypEval(head(args), env, cons([5n, [head(args), head(tail(args)), null], env, true], kstk), state, dyn);
          } else if ((pairp(tail(tail(args))) && (tail(tail(tail(args))) === null))) {
            return xaGtypEval(head(args), env, cons([5n, args, env, null], kstk), state, dyn);
          } else {
            return xaGtypEval(head(args), env, cons([4n, xaGtypPushPairsEnv(tail(args), env), null, null], kstk), state, dyn);
          }
        }
        case sym("cond"):
        {
          return xaGtypEvalCond(args, env, null, "__err__", kstk, state, dyn, null);
        }
        case sym("case"):
        {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return xaGtypCont(null, env, kstk, state, dyn);
          } else {
            const scrut = head(args);
            const _lchk = (
              (pairp(scrut) && al_equal(head(scrut), sym("if")))
                ? xaMtyChkLegacyCase(scrut, tail(args), env, state, dyn)
                : true
            );
            const hasdef = xaGtypCaseHasDefP(tail(args), null);
            return xaGtypEval(scrut, env, cons([8n, scrut, tail(args), hasdef, env], kstk), state, dyn);
          }
        }
        case sym("and"):
        {
          if ((args === null)) {
            return xaGtypCont("bool", env, kstk, state, dyn);
          } else if ((tail(args) === null)) {
            return xaGtypEval(head(args), env, cons([9n, env, null], kstk), state, dyn);
          } else {
            const _lchk = (
              (pairp(head(args)) &&
                symbolp(head(head(args))) &&
                al_equal(al_str(head(head(args))), "__xa_plain_vec_p"))
                ? xaMtyChkLegacyAnd(expr, env, state, dyn)
                : true
            );
            const items = xaGtypShortCircuitItems(args, true, env, state, dyn, null);
            return xaGtypEval(head(args), env, cons([4n, tail(items), true, [9n, env, true]], kstk), state, dyn);
          }
        }
        case sym("or"):
        {
          if ((args === null)) {
            return xaGtypCont("nil", env, kstk, state, dyn);
          } else {
            const items = xaGtypShortCircuitItems(args, null, env, state, dyn, null);
            return xaGtypEval(head(args), env, cons([1n, "__err__", tail(items), sym("or")], kstk), state, dyn);
          }
        }
        case sym("catch-return"):
        case sym("return-val"):
        {
          return xaGtypEvalEscape(al_str(hd), args, env, kstk, state, dyn);
        }
        default:
        {
          return xaGtypEvalElseArm(hd, args, expr, env, kstk, state, dyn);
        }
      }
    }
  }
}

/**
 * `xa-gtyp-eval` symbol case helper: resolves a variable reference against the lexical env (instantiating a bound
 * generic type), returns `bool` for `t`, and otherwise looks up a function reference.
 */
// local
function xaGtypEvalSym(expr: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  const nm = al_str(expr);
  const bh = xaAvlGet(nm, head(env));
  if ((!(bh === null))) {
    const typ = tail(bh);
    if ((typ === null)) {
      return cons(null, dyn);
    } else {
      return xaGtypEnvLookupInst(typ, dyn);
    }
  } else if (al_eq(expr, true)) {
    return cons("bool", dyn);
  } else {
    const _n = xaNtChkPredValue(nm, al_vec_ref(state, 3n));
    return xaGtypFnRefType(nm, state, dyn);
  }
}

/**
 * `xa-gtyp-eval` `lambda` arm helper: allocates fresh param uvars, computes the body effect, and directly tail-calls
 * `xa-gtyp-cont` with the computed `(fn ...)` value when the lambda has a declared return, else tail-calls
 * `xa-gtyp-eval` on the body under a vec-6 continuation frame that mints the function type on exit.
 */
// local
function xaGtypEvalLambdaArm(args: unknown, env: unknown, kstk: unknown, state: unknown, dyn: unknown): unknown {
  const lh = xaParseLambdaHdr(args);
  const rawps = nth(0n, lh);
  const hasret = nth(2n, lh);
  const rawret = nth(3n, lh);
  const lbody = nth(4n, lh);
  if ((lbody === null)) {
    return xaGtypCont(["fn", xaGtypMkNils(xaListLen(rawps), null), null], env, kstk, state, dyn);
  } else {
    const isCallArg = (
      pairp(kstk) &&
      (
        al_equal(al_vec_ref(head(kstk), 0n), 0n) &&
        (al_bool((!(al_equal(al_vec_ref(head(kstk), 1n), "")))) || pairp(al_vec_ref(head(kstk), 3n)))
      )
    );
    const al = xaGtypAllocLamParams(rawps, env, tail(dyn), null, state, al_bool((!al_truthy(isCallArg))));
    const nenv = nth(0n, al);
    const puvs = nth(1n, al);
    const dyn1 = cons(head(dyn), nth(2n, al));
    const leff = xaGtypLamEffBody(lbody, nenv, state, head(dyn1));
    if (al_truthy(hasret)) {
      const _rv = xaGtypValidateBodyType(rawret, state);
      const declret = xaGtypRawEval(rawret, al_vec_ref(state, 7n), al_vec_ref(state, 3n), null);
      const dyn2 = xaGtypChkLoop(xaGtypChkPushSeq(lbody, nenv, declret, null), state, dyn1);
      const subst2 = head(dyn2);
      const rparams = xaGtypResolveList(puvs, subst2, null);
      const rret = xaGtypResolveEval(declret, subst2, null);
      const cparams = xaGtypCleanOrphanUvs(puvs, rparams, cons(rret, rparams), subst2, null);
      return xaGtypCont(xaGtypMkFn(cparams, rret, leff), env, kstk, state, dyn2);
    } else {
      return xaGtypEval(xaMacMkProgn(lbody), nenv, cons([6n, env, puvs, leff], kstk), state, dyn1);
    }
  }
}

/**
 * `xa-gtyp-eval` `(else)` arm helper: handles `__xa_vec_lit`, `__xa_uniq`/`__xa_while`/`__xa_setq`, bare `xa-try`
 * (0-arg thunk), nullary calls, and then folds up to three atom arguments into the call site, directly tail-calling
 * `xa-gtyp-cont` / `xa-gtyp-eval` / `xa-gtyp-apply-call` / `xa-gtyp-eval-uniq` / `xa-gtyp-eval-discard-args` to
 * keep the explicit-stack CEK evaluator in O(1) native stack space (zero wrapper cons/vec allocations).
 */
// local
function xaGtypEvalElseArm(hd: unknown, args: unknown, expr: unknown, env: unknown, kstk: unknown, state: unknown, dyn: unknown): unknown {
  const hn = al_str(hd);
  if (al_equal(hn, "__xa_vec_lit")) {
    const qr = (
      al_truthy(xaTypNullaryAdtLiteral(args, al_vec_ref(state, 0n), al_vec_ref(state, 3n)))
        ? xaGtypEvalVec("vec", args, ["i64"], state, dyn)
        : xaGtypQuoteEval(expr, null, dyn)
    );
    return xaGtypCont(head(qr), env, kstk, state, tail(qr));
  } else if (al_equal(hn, "__xa_uniq")) {
    return xaGtypEvalUniq(args, env, kstk, state, dyn);
  } else if (al_equal(hn, "__xa_while")) {
    return xaGtypEvalDiscardArgs(args, env, kstk, state, dyn);
  } else if (al_equal(hn, "__xa_setq")) {
    if (pairp(tail(args))) {
      return xaGtypEval(nth(1n, args), env, kstk, state, dyn);
    } else {
      return xaGtypCont(null, env, kstk, state, dyn);
    }
  } else if (((al_equal(hn, "xa-try") || al_equal(hn, "__xa_b_xa-try")) &&
    (xaSbHasP(hn, head(env)) === null) &&
    (xaSbHasP(hn, al_vec_ref(state, 1n)) === null) &&
    pairp(args) &&
    (tail(args) === null) &&
    pairp(head(args)) &&
    symbolp(head(head(args))) &&
    al_equal(al_str(head(head(args))), "lambda"))) {
    const lps = (pairp(tail(head(args))) ? nth(1n, head(args)) : null);
    if (pairp(lps)) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": xa-try expects a 0-argument thunk, got " + (al_str(xaListLen(lps)) + "-arg lambda")))));
    } else {
      return xaGtypEval(head(args), env, cons([12n, "vec", env, "xa-try"], kstk), state, dyn);
    }
  } else if ((args === null)) {
    return xaGtypApplyCall(hn, null, null, env, kstk, state, dyn);
  } else if ((al_vec_ref(state, 8n) === null)) {
    return xaGtypEvalFoldAtoms(hn, args, env, kstk, state, dyn);
  } else {
    return xaGtypEval(head(args), env, cons([0n, hn, args, null, tail(args), env], kstk), state, dyn);
  }
}

/**
 * Peels off up to three leading atom arguments, folding their types directly into the call site to short-circuit the
 * continuation stack; the first non-atom argument becomes the next eval target (tail-call `xa-gtyp-eval`), else the
 * fully folded call fires (tail-call `xa-gtyp-apply-call`) so the explicit-stack CEK evaluator stays O(1) native stack.
 */
// local
function xaGtypEvalFoldAtoms(hn: unknown, args: unknown, env: unknown, kstk: unknown, state: unknown, dyn: unknown): unknown {
  const lex = head(env);
  const a0 = head(args);
  const r1 = tail(args);
  const v0 = xaGtypTryAtomVal(a0, lex);
  if ((v0 === null)) {
    return xaGtypEval(a0, env, cons([0n, hn, args, null, r1, env], kstk), state, dyn);
  } else if ((r1 === null)) {
    return xaGtypApplyCall(hn, args, [tail(v0)], env, kstk, state, dyn);
  } else {
    const a1 = head(r1);
    const r2 = tail(r1);
    const v1 = xaGtypTryAtomVal(a1, lex);
    if ((v1 === null)) {
      return xaGtypEval(a1, env, cons([0n, hn, args, [tail(v0)], r2, env], kstk), state, dyn);
    } else if ((r2 === null)) {
      return xaGtypApplyCall(hn, args, [tail(v0), tail(v1)], env, kstk, state, dyn);
    } else {
      const a2 = head(r2);
      const r3 = tail(r2);
      const v2 = xaGtypTryAtomVal(a2, lex);
      if ((v2 === null)) {
        return xaGtypEval(a2, env, cons([0n, hn, args, [tail(v1), tail(v0)], r3, env], kstk), state, dyn);
      } else if ((r3 === null)) {
        return xaGtypApplyCall(hn, args, [tail(v0), tail(v1), tail(v2)], env, kstk, state, dyn);
      } else {
        return xaGtypEval(head(r3), env, cons([0n, hn, args, [tail(v2), tail(v1), tail(v0)], tail(r3), env], kstk), state, dyn);
      }
    }
  }
}

/**
 * Continuation machine for `xa-gtyp-eval` managing call args, branch joins, `let*` scoping, `case`/`cond`
 * arms, and `setq` checks; each result type is first charged to the sandbox work clock (`xa-gtyp-charge`).
 */
export function xaGtypCont(val: unknown, env: unknown, kstk: unknown, state: unknown, dyn: unknown): unknown {
  const wlim = al_vec_ref(state, 8n);
  return xaGtypContAt(val, env, kstk, state, ((wlim === null) ? dyn : xaGtypCharge(val, wlim, dyn)));
}

/**
 * Continuation dispatcher of `xa-gtyp-cont` once the sub-expression result has been charged to the work clock. A
 * kind-12 frame `(vec 12 type env hn)` takes a value that escapes into `any` (an `xa-try` thunk, the value a
 * `catch-return` or `return-val` hands over), checks it as an `any` argument of `hn` and continues with `type`.
 */
export function xaGtypContAt(val: unknown, env: unknown, kstk: unknown, state: unknown, dyn: unknown): unknown {
  if ((kstk === null)) {
    return cons(val, dyn);
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = al_vec_ref(fr, 0n);
    switch (kind) {
      case 0n:
      {
        const done = al_vec_ref(fr, 3n);
        const todo = al_vec_ref(fr, 4n);
        const oenv = al_vec_ref(fr, 5n);
        const hn = al_vec_ref(fr, 1n);
        const args_orig = al_vec_ref(fr, 2n);
        if ((todo === null)) {
          const vals = ((done === null) ? [val] : ((tail(done) === null) ? [head(done), val] : xaRevPrepend(done, [val])));
          return xaGtypApplyCall(hn, args_orig, vals, oenv, rem, state, dyn);
        } else {
          return xaGtypEval(head(todo), oenv, cons([0n, hn, args_orig, cons(val, done), tail(todo), oenv], rem), state, dyn);
        }
      }
      case 1n:
      {
        return xaGtypContAt1(val, env, fr, rem, state, dyn);
      }
      case 2n:
      {
        return xaGtypContAt2(val, fr, rem, state, dyn);
      }
      case 3n:
      {
        return xaGtypContAt3(val, fr, rem, state, dyn);
      }
      case 4n:
      {
        const todo = al_vec_ref(fr, 1n);
        const keep = al_vec_ref(fr, 2n);
        const after = al_vec_ref(fr, 3n);
        if ((todo === null)) {
          if ((!(after === null))) {
            return xaGtypCont(val, env, cons(after, rem), state, dyn);
          } else {
            return xaGtypCont((al_truthy(keep) ? val : null), env, rem, state, dyn);
          }
        } else {
          const nx = head(todo);
          if (((tail(todo) === null) && al_truthy(keep) && (after === null))) {
            return xaGtypEval(head(nx), tail(nx), rem, state, dyn);
          } else {
            return xaGtypEval(head(nx), tail(nx), cons([4n, tail(todo), keep, after], rem), state, dyn);
          }
        }
      }
      case 5n:
      {
        const args = al_vec_ref(fr, 1n);
        const oenv = al_vec_ref(fr, 2n);
        const snil = al_vec_ref(fr, 3n);
        const c0 = head(args);
        const e1 = nth(1n, args);
        const e2 = nth(2n, args);
        const yes = xaGtypF64TestEnv(c0, true, oenv, state, head(dyn));
        const no = xaGtypF64TestEnv(c0, null, oenv, state, head(dyn));
        const tenv = (al_truthy(yes) ? xaGtypIfThenEnv(c0, tail(yes), state, dyn) : null);
        const eenv = (al_truthy(no) ? xaGtypIfElseEnv(c0, tail(no), state, dyn) : null);
        if ((yes === null)) {
          if (al_truthy(no)) {
            return xaGtypEval(e2, eenv, rem, state, dyn);
          } else {
            return xaGtypCont("__err__", env, rem, state, dyn);
          }
        } else if ((no === null)) {
          return xaGtypEval(e1, tenv, rem, state, dyn);
        } else {
          return xaGtypEval(e1, tenv, cons([1n, "__err__", [cons(e2, eenv)], (al_truthy(snil) ? sym("if2") : true)], rem), state, dyn);
        }
      }
      case 6n:
      {
        const oenv = al_vec_ref(fr, 1n);
        const puvs = al_vec_ref(fr, 2n);
        const leff = al_vec_ref(fr, 3n);
        const subst = head(dyn);
        const rparams = xaGtypResolveList(puvs, subst, null);
        const rret = (al_equal(val, "__err__") ? null : xaGtypResolveEval(val, subst, null));
        const cparams = xaGtypCleanOrphanUvs(puvs, rparams, cons(rret, rparams), subst, null);
        return xaGtypCont(xaGtypMkFn(cparams, rret, leff), oenv, rem, state, dyn);
      }
      case 7n:
      {
        return xaGtypContAt7(val, fr, rem, state, dyn);
      }
      case 8n:
      {
        const scrut = al_vec_ref(fr, 1n);
        const cls = al_vec_ref(fr, 2n);
        const hasdef = xaSymCaseChkEval(scrut, xaGtypDeref(val, head(dyn)), cls, al_vec_ref(fr, 3n), al_vec_ref(state, 6n));
        const oenv = al_vec_ref(fr, 4n);
        const arms = xaGtypPushCaseItems(scrut, cls, oenv, state, dyn, null);
        if ((arms === null)) {
          return xaGtypCont(null, oenv, rem, state, dyn);
        } else {
          const a0 = head(arms);
          return xaGtypEval(head(a0), tail(a0), cons([1n, "__err__", tail(arms), hasdef], rem), state, dyn);
        }
      }
      case 10n:
      {
        const vnm = al_vec_ref(fr, 1n);
        const vexp = al_vec_ref(fr, 2n);
        const oenv = al_vec_ref(fr, 3n);
        const _bc = (al_equal(val, "__err__") ? true : xaGtrecChkBinderCast(val, vexp, head(dyn), "setq"));
        if ((al_equal(val, "__err__") || ((val === null) && (xaGtypEffCastBadP(vexp, head(dyn)) === null)))) {
          return xaGtypCont(val, oenv, rem, state, dyn);
        } else {
          const ur = xaGtypCompatOne(val, vexp, dyn);
          if (al_truthy(head(ur))) {
            return xaGtypCont(val, oenv, rem, state, tail(ur));
          } else {
            throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": setq " + (vnm + (" expected " + (xaGtypFmtEval(vexp, head(dyn), null) + (", got " + xaGtypFmtEval(val, head(dyn), null)))))))));
          }
        }
      }
      case 11n:
      {
        return xaGtypContAt11(val, fr, rem, state, dyn);
      }
      case 12n:
      {
        return xaGtypContAt12(val, fr, rem, state, dyn);
      }
      case 13n:
      {
        const ndone = cons(xaGtypPrimaryType(val, head(dyn)), al_vec_ref(fr, 1n));
        const todo = al_vec_ref(fr, 2n);
        const oenv = al_vec_ref(fr, 3n);
        if ((todo === null)) {
          return xaGtypCont(["values", reverse(ndone)], oenv, rem, state, dyn);
        } else {
          return xaGtypEval(head(todo), oenv, cons([13n, ndone, tail(todo), oenv], rem), state, dyn);
        }
      }
      case 14n:
      {
        const vars = al_vec_ref(fr, 1n);
        const body = al_vec_ref(fr, 2n);
        const oenv = al_vec_ref(fr, 3n);
        const br = xaGtypBindMvlet(vars, val, oenv, state, dyn);
        const nenv = head(br);
        const dyn1 = tail(br);
        if ((body === null)) {
          return xaGtypCont(null, oenv, rem, state, dyn1);
        } else {
          return xaGtypEval(xaMacMkProgn(body), nenv, rem, state, dyn1);
        }
      }
      case 15n:
      {
        return xaGtypCont(["g", "future", [xaGtypPrimaryType(val, head(dyn))]], al_vec_ref(fr, 1n), rem, state, dyn);
      }
      default:
      {
        const dval = xaGtypDerefRaw(val, head(dyn));
        const multi = al_vec_ref(fr, 2n);
        if ((al_equal(dval, "bool") || al_equal(dval, "nil"))) {
          return xaGtypCont("bool", al_vec_ref(fr, 1n), rem, state, dyn);
        } else if ((al_truthy(multi) && al_truthy(xaGtypEaP(dval)))) {
          return xaGtypCont(["ea"], al_vec_ref(fr, 1n), rem, state, dyn);
        } else if ((al_truthy(multi) && al_truthy(xaGtypJaP(dval)))) {
          return xaGtypCont(xaGtypMkJa([dval, "nil"]), al_vec_ref(fr, 1n), rem, state, dyn);
        } else if ((al_truthy(multi) && (!(dval === null)) && (!(al_equal(dval, "__err__"))))) {
          return xaGtypCont(xaGtypMkOptK(dval, true), al_vec_ref(fr, 1n), rem, state, dyn);
        } else {
          return xaGtypCont((al_truthy(multi) ? null : val), al_vec_ref(fr, 1n), rem, state, dyn);
        }
      }
    }
  }
}

/**
 * `cont-at` kind-1 frame (branch join): widens `or` operands, joins the per-branch value into `nacc` with the current
 * strictness mode, and either finalizes (last branch, preserving non-exhaustive obligations/provenance via
 * `xa-gtyp-join-nonexh`) or evaluates the next queued branch.
 */
// local
function xaGtypContAt1(val: unknown, env: unknown, fr: unknown, rem: unknown, state: unknown, dyn: unknown): unknown {
  const todo = al_vec_ref(fr, 2n);
  const keep = al_vec_ref(fr, 3n);
  const jval = (
    (al_eq(keep, sym("or")) && (!(todo === null)))
      ? (() => {
        const dv = xaGtypDerefRaw(val, head(dyn));
        if (al_equal(dv, "nil")) {
          return "__err__";
        } else if (al_truthy(xaGtypJaP(dv))) {
          return xaGtypJaStripNil(dv);
        } else if ((pairp(dv) && al_equal(head(dv), "?"))) {
          return nth(1n, dv);
        } else {
          return val;
        }
      })()
      : val
  );
  const strictP = al_or(
    al_vec_ref(state, 10n),
    () => (al_eq(keep, sym("if2")) || (al_eq(keep, sym("or")) && al_bool((todo === null))))
  );
  const jr = xaGtypJoin2Strict(al_vec_ref(fr, 1n), jval, dyn, strictP);
  const nacc = head(jr);
  const dyn1 = tail(jr);
  if ((todo === null)) {
    return xaGtypCont((al_truthy(keep) ? ((nacc === null) ? null : nacc) : xaGtypJoinNonexh(nacc, head(dyn1))), env, rem, state, dyn1);
  } else {
    const nx = head(todo);
    return xaGtypEval(head(nx), tail(nx), cons([1n, nacc, tail(todo), keep], rem), state, dyn1);
  }
}

/**
 * `cont-at` kind-2 frame (`let` binding): computes the binding's type from the just-evaluated rhs, extends `cenv`
 * via `xa-gtyp-env-put-alias`, and either evaluates the body or steps to the next binding under `oenv`.
 */
// local
function xaGtypContAt2(val: unknown, fr: unknown, rem: unknown, state: unknown, dyn: unknown): unknown {
  const vn = al_vec_ref(fr, 1n);
  const btodo = al_vec_ref(fr, 2n);
  const bprog = al_vec_ref(fr, 3n);
  const oenv = al_vec_ref(fr, 4n);
  const cenv = al_vec_ref(fr, 5n);
  const bgid = al_vec_ref(fr, 6n);
  const rhs0 = al_vec_ref(fr, 7n);
  const mset = al_vec_ref(state, 4n);
  const pval = xaGtypPrimaryType(val, head(dyn));
  const btyp = xaGtypBindValType(vn, pval, bgid, mset, head(dyn), state);
  const nenv = xaVluEnvBindLen(
    vn,
    rhs0,
    oenv,
    mset,
    state,
    head(dyn),
    xaGtypEnvPutAlias(vn, btyp, rhs0, oenv, mset, cenv)
  );
  if ((btodo === null)) {
    return xaGtypEval(bprog, nenv, rem, state, dyn);
  } else {
    const bn = head(btodo);
    const nvn = al_str(xaMacBndVar(bn));
    const nrhs = nth(1n, bn);
    return xaGtypEval(nrhs, oenv, cons([2n, nvn, tail(btodo), bprog, oenv, nenv, tail(dyn), nrhs], rem), state, dyn);
  }
}

/** `cont-at` kind-3 frame (`let*` binding): like kind 2 but each next rhs is evaluated under the extended `nenv`. */
// local
function xaGtypContAt3(val: unknown, fr: unknown, rem: unknown, state: unknown, dyn: unknown): unknown {
  const vn = al_vec_ref(fr, 1n);
  const btodo = al_vec_ref(fr, 2n);
  const bprog = al_vec_ref(fr, 3n);
  const cenv = al_vec_ref(fr, 4n);
  const bgid = al_vec_ref(fr, 5n);
  const rhs0 = al_vec_ref(fr, 6n);
  const mset = al_vec_ref(state, 4n);
  const pval = xaGtypPrimaryType(val, head(dyn));
  const btyp = xaGtypBindValType(vn, pval, bgid, mset, head(dyn), state);
  const nenv = xaVluEnvBindLen(
    vn,
    rhs0,
    cenv,
    mset,
    state,
    head(dyn),
    xaGtypEnvPutAlias(vn, btyp, rhs0, cenv, mset, cenv)
  );
  if ((btodo === null)) {
    return xaGtypEval(bprog, nenv, rem, state, dyn);
  } else {
    const bn = head(btodo);
    const nvn = al_str(xaMacBndVar(bn));
    const nrhs = nth(1n, bn);
    return xaGtypEval(nrhs, nenv, cons([3n, nvn, tail(btodo), bprog, nenv, tail(dyn), nrhs], rem), state, dyn);
  }
}

/**
 * `cont-at` kind-7 frame (`cond` arm continuation): joins the just-finished test's result into `tacc` (preserving
 * join-synthesized `"ja"` provenance), decides whether the fallthrough is closed, and either runs the next clause or
 * finalizes via `xa-gtyp-join-cond-arms`.
 */
// local
function xaGtypContAt7(val: unknown, fr: unknown, rem: unknown, state: unknown, dyn: unknown): unknown {
  const cls = al_vec_ref(fr, 1n);
  const oenv = al_vec_ref(fr, 2n);
  const arms = al_vec_ref(fr, 3n);
  const oexh = al_vec_ref(fr, 4n);
  const tacc = al_vec_ref(fr, 5n);
  const cl = head(cls);
  const test = head(cl);
  const isdef = xaTypCondCatchAllP(test, head(oenv), al_vec_ref(state, 1n));
  const branch = xaGtypF64TestEnv(test, true, oenv, state, head(dyn));
  const next = xaGtypF64TestEnv(test, null, oenv, state, head(dyn));
  const tenv = (al_truthy(branch) ? xaGtypIfThenEnv(test, tail(branch), state, dyn) : null);
  const eenv = (al_truthy(next) ? xaGtypIfElseEnv(test, tail(next), state, dyn) : null);
  const tonly = (al_truthy(branch) ? al_bool((tail(cl) === null)) : null);
  const narms = (
    (al_truthy(branch) && (!al_truthy(tonly)))
      ? cons(cons(xaMacMkProgn(tail(cl)), tenv), arms)
      : arms
  );
  const strictP = al_vec_ref(state, 10n);
  const dt = xaGtypDerefRaw(xaGtypPrimaryType(val, head(dyn)), head(dyn));
  const vt0 = (al_truthy(isdef) ? "bool" : (al_truthy(xaGtypJaP(dt)) ? xaGtypJaStripNil(dt) : ((pairp(dt) && al_equal(head(dt), "?") && pairp(tail(dt))) ? xaGtypDerefRaw(nth(1n, dt), head(dyn)) : dt)));
  const jr = (
    ((tonly === null) || ((!al_truthy(isdef)) && al_equal(vt0, "nil")))
      ? cons(tacc, dyn)
      : xaGtypJoin2Strict(tacc, vt0, dyn, strictP)
  );
  const ntacc = head(jr);
  const dyn1 = tail(jr);
  const closed = ((next === null) ? true : isdef);
  const exh = (al_truthy(oexh) ? oexh : xaGtypCondLocalNeverNilP(test, oenv, state, head(dyn1)));
  if ((al_truthy(closed) || (tail(cls) === null))) {
    return xaGtypJoinCondArms(narms, ntacc, (al_truthy(closed) ? closed : exh), oenv, rem, state, dyn1);
  } else {
    return xaGtypEvalCond(tail(cls), eenv, narms, ntacc, rem, state, dyn1, exh);
  }
}

/**
 * `cont-at` kind-11 frame (typed `let` binder): checks the rhs type against the declared type `declt`, trying literal
 * fit on mismatch; mismatches raise either a capability (`!e` subtyping) or a type error.
 */
// local
function xaGtypContAt11(val: unknown, fr: unknown, rem: unknown, state: unknown, dyn: unknown): unknown {
  const declt = al_vec_ref(fr, 1n);
  const oenv = al_vec_ref(fr, 2n);
  const cval = xaGtypPrimaryType(val, head(dyn));
  if (((declt === null) || al_truthy(xaGtypEaP(declt)))) {
    return xaGtypCont(((al_truthy(xaGtypEaP(declt)) && (xaGtypDerefRaw(cval, head(dyn)) === null)) ? declt : cval), oenv, rem, state, dyn);
  } else if (al_equal(cval, "__err__")) {
    return xaGtypCont(declt, oenv, rem, state, dyn);
  } else {
    const _bc = xaGtrecChkBinderCast(cval, declt, head(dyn), "let binder");
    const _nt = xaNtGchkRefined(cval, declt, state, dyn);
    const ur0 = xaGtypCompatOne(cval, declt, dyn);
    const ur = (al_truthy(head(ur0)) ? ur0 : xaGtypLitFit(al_vec_ref(fr, 3n), cval, declt, oenv, state, dyn));
    if (al_truthy(head(ur))) {
      const dyn1 = tail(ur);
      return xaGtypCont((
        (stringp(declt) && al_truthy(xaGtypEffEraseBadP(cval, head(dyn1))))
          ? xaGtypResolveEval(cval, head(dyn1), null)
          : xaGtypResolveEval(declt, head(dyn1), null)
      ), oenv, rem, state, dyn1);
    } else {
      const da = xaGtypDeref(cval, head(dyn));
      const dk = xaGtypDeref(declt, head(dyn));
      if ((pairp(da) &&
        al_equal(head(da), "fn") &&
        pairp(dk) &&
        al_equal(head(dk), "fn") &&
        al_equal(xaListLen(nth(1n, da)), xaListLen(nth(1n, dk))) &&
        (!(al_truthy(xaGtypEffSubP(xaGtypFnEff(da), xaGtypFnEff(dk))))))) {
        throw new Error(("Capability error in " + (al_vec_ref(state, 0n) + (": function effect " + (xaGtypFmtEff(xaGtypFnEff(da)) + (" exceeds expected " + xaGtypFmtEff(xaGtypFnEff(dk))))))));
      } else {
        const _w = xaGtrecRaiseWhy(state, cval, declt, head(dyn));
        throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": let binding expected " + (xaGtypFmtEval(declt, head(dyn), null) + (", got " + xaGtypFmtEval(cval, head(dyn), null)))))));
      }
    }
  }
}

/**
 * Evaluates a tail expression in the generic typechecker and checks its result against the declared return type `exp`,
 * supporting `(values ...)`, `(? T)` subtyping, `(tuple ...)`, and `(fn ... eff)` sub-effecting.
 */
export function xaGtypChkRet(expr: unknown, env: unknown, exp: unknown, state: unknown, dyn: unknown): unknown {
  const er = xaGtypEval(expr, env, null, state, dyn);
  const tr = head(er);
  const dyn1 = tail(er);
  const _nt = xaNtGchkRefined(tr, exp, state, dyn1);
  if ((((exp === null) || al_truthy(xaGtypEaP(exp))) && (xaGtypEffClaimNegP(tr, head(dyn1)) === null))) {
    return dyn1;
  } else {
    const dtr = xaGtypDeref(tr, head(dyn1));
    const dexp = xaGtypDeref(exp, head(dyn1));
    const strictP = al_vec_ref(state, 10n);
    const chkTr = (
      ((strictP === null) &&
        pairp(dtr) &&
        al_equal(head(dtr), "values") &&
        (xaNthSafe(2n, dtr) === null) &&
        (!(pairp(dexp) && al_equal(head(dexp), "values"))))
        ? (pairp(nth(1n, dtr)) ? head(nth(1n, dtr)) : "nil")
        : tr
    );
    const ur0 = xaGtypCompatOne(chkTr, exp, dyn1);
    const ur = (al_truthy(head(ur0)) ? ur0 : xaGtypLitFit(expr, chkTr, exp, env, state, dyn1));
    if (al_truthy(head(ur))) {
      return tail(ur);
    } else if ((pairp(dtr) &&
      al_equal(head(dtr), "fn") &&
      pairp(dexp) &&
      al_equal(head(dexp), "fn") &&
      al_equal(xaListLen(nth(1n, dtr)), xaListLen(nth(1n, dexp))) &&
      (!(al_truthy(xaGtypEffSubP(xaGtypFnEff(dtr), xaGtypFnEff(dexp))))))) {
      throw new Error(("Capability error in " + (al_vec_ref(state, 0n) + (": function effect " + (xaGtypFmtEff(xaGtypFnEff(dtr)) + (" exceeds expected " + xaGtypFmtEff(xaGtypFnEff(dexp))))))));
    } else {
      const _w = xaGtrecRaiseWhy(state, tr, exp, head(dyn1));
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": return expected " + (xaGtypFmtEval(exp, head(dyn1), null) + (", got " + xaGtypFmtEval(tr, head(dyn1), null)))))));
    }
  }
}

/**
 * Pushes body expressions onto the generic typecheck stack, forwarding `exp` only to the final tail expression; a
 * variable alone as a statement has no effect to check, so only a tail variable is typed (`xa-gtyp-chk-loop`).
 */
export function xaGtypChkPushSeq(exprs: unknown, env: unknown, exp: unknown, stk: unknown): unknown {
  if ((exprs === null)) {
    return stk;
  } else if ((tail(exprs) === null)) {
    return cons([head(exprs), env, exp], stk);
  } else if (symbolp(head(exprs))) {
    return xaGtypChkPushSeq(tail(exprs), env, exp, stk);
  } else {
    return xaGtypChkPushSeq(tail(exprs), env, exp, cons([head(exprs), env, null], stk));
  }
}

/** Evaluates `let`/`let*` initializers in the generic typechecker and extends `cenv` with inferred/generalized types. */
export function xaGtypChkLetBnds(bnds: unknown, isstar: unknown, oenv: unknown, cenv: unknown, state: unknown, dyn: unknown): unknown {
  if ((bnds === null)) {
    return cons(cenv, dyn);
  } else {
    const b = head(bnds);
    const vn = al_str(xaMacBndVar(b));
    const evalenv = (al_truthy(isstar) ? cenv : oenv);
    const bgid = tail(dyn);
    const er = xaGtypEval(nth(1n, b), evalenv, null, state, dyn);
    const tb = xaGtypPrimaryType(head(er), head(tail(er)));
    const dyn1 = tail(er);
    const tbind = xaGtypBindValType(vn, tb, bgid, al_vec_ref(state, 4n), head(dyn1), state);
    const nenv = xaVluEnvBindLen(
      vn,
      nth(1n, b),
      evalenv,
      al_vec_ref(state, 4n),
      state,
      head(dyn1),
      xaGtypEnvPutAlias(vn, tbind, nth(1n, b), evalenv, al_vec_ref(state, 4n), cenv)
    );
    return xaGtypChkLetBnds(tail(bnds), isstar, oenv, nenv, state, dyn1);
  }
}

/**
 * Checks the value of a reachable test-only `cond` clause, which is its truthy test (`t` for a catch-all keyword): the
 * test's generic type `tt` without a `(? T)` wrapper must fit `exp` (message 18 included, so an `any` test never
 * returns as a refined newtype); a `nil`-typed test never takes the clause.
 */
export function xaGtypChkTestOnly(tt: unknown, exp: unknown, state: unknown, dyn: unknown): unknown {
  const dt = xaGtypDeref(xaGtypPrimaryType(tt, head(dyn)), head(dyn));
  if (((exp === null) || al_equal(dt, "nil") || al_equal(dt, "__err__"))) {
    return dyn;
  } else {
    const vt = (
      (pairp(dt) && al_equal(head(dt), "?") && pairp(tail(dt)))
        ? xaGtypDeref(nth(1n, dt), head(dyn))
        : dt
    );
    const _nt = (al_equal(vt, "nil") ? true : xaNtGchkRefined(vt, exp, state, dyn));
    const ur = (al_equal(vt, "nil") ? cons(true, dyn) : xaGtypCompatOne(vt, exp, dyn));
    if (al_truthy(head(ur))) {
      return tail(ur);
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": return expected " + (xaGtypFmtEval(exp, head(dyn), null) + (", got " + xaGtypFmtEval(vt, head(dyn), null)))))));
    }
  }
}

/**
 * Checks reachable `cond` tests and queues bodies with flow-sensitive `then` and `else` refinements, stopping after a
 * catch-all and checking the implicit `nil` fallthrough against `exp` unless a never-`nil` local test (`exh`) closed it.
 */
export function xaGtypChkCondCls(cls: unknown, env: unknown, exp: unknown, state: unknown, dyn: unknown, stk: unknown, exh: unknown): unknown {
  if ((cls === null)) {
    return cons(dyn, ((al_truthy(exh) || (exp === null)) ? stk : cons([null, env, exp], stk)));
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return xaGtypChkCondCls(tail(cls), env, exp, state, dyn, stk, exh);
    } else {
      const test = head(cl);
      const er = xaGtypEval(test, env, null, state, dyn);
      const dyn0 = tail(er);
      const isdef = xaTypCondCatchAllP(test, head(env), al_vec_ref(state, 1n));
      const branch = xaGtypF64TestEnv(test, true, env, state, head(dyn0));
      const next = xaGtypF64TestEnv(test, null, env, state, head(dyn0));
      const tenv = (al_truthy(branch) ? xaGtypIfThenEnv(test, tail(branch), state, dyn0) : null);
      const eenv = (al_truthy(next) ? xaGtypIfElseEnv(test, tail(next), state, dyn0) : null);
      const tonly = (al_truthy(branch) ? al_bool((tail(cl) === null)) : null);
      const dyn1 = (
        al_truthy(tonly)
          ? xaGtypChkTestOnly((al_truthy(isdef) ? "bool" : head(er)), exp, state, dyn0)
          : dyn0
      );
      const s1 = ((al_truthy(branch) && (!al_truthy(tonly))) ? xaGtypChkPushSeq(tail(cl), tenv, exp, stk) : stk);
      if (((next === null) || al_truthy(isdef))) {
        return cons(dyn1, s1);
      } else {
        return xaGtypChkCondCls(tail(cls), eenv, exp, state, dyn1, s1, (al_truthy(exh) ? exh : xaGtypCondLocalNeverNilP(test, env, state, head(dyn1))));
      }
    }
  }
}

/** Pushes element-wise `(expr env expected_slot)` items onto the check stack for bidirectional `(vec ...)` vs `(tuple ...)` checks. */
export function xaGtypChkPushTupleElems(args: unknown, es: unknown, env: unknown, stk: unknown): unknown {
  if (((args === null) || (es === null))) {
    return stk;
  } else {
    return xaGtypChkPushTupleElems(tail(args), tail(es), env, cons([head(args), env, head(es)], stk));
  }
}

/**
 * Queues `case` clause bodies onto the generic typecheck stack under each arm's ADT-refined environment,
 * checking implicit `nil` fallthrough against `exp` when no `else`/`t` default arm is present.
 */
export function xaGtypChkCaseCls(scrut: unknown, cls: unknown, hasdef: unknown, env: unknown, exp: unknown, state: unknown, dyn: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    if ((al_truthy(hasdef) || (exp === null))) {
      return stk;
    } else {
      return cons([null, env, exp], stk);
    }
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return xaGtypChkCaseCls(scrut, tail(cls), hasdef, env, exp, state, dyn, stk);
    } else {
      const nd = (al_truthy(hasdef) ? hasdef : (pairp(tail(cl)) ? xaCaseIsDefHeadP(head(cl)) : null));
      const aenv = xaGtypCaseArmEnv(scrut, cl, env, state, dyn);
      const s1 = (
        (tail(cl) === null)
          ? ((exp === null) ? stk : cons([null, aenv, exp], stk))
          : xaGtypChkPushSeq(tail(cl), aenv, exp, stk)
      );
      return xaGtypChkCaseCls(scrut, tail(cls), nd, env, exp, state, dyn, s1);
    }
  }
}

/** Pushes every expression in `xs` onto the generic typecheck stack with expected type `nil` (`any`). */
export function xaGtypChkPushAnyList(xs: unknown, env: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaGtypChkPushAnyList(tail(xs), env, cons([head(xs), env, null], stk));
  }
}

/**
 * Explicit-stack bidirectional generic typechecker enforcing polymorphic argument, `let*`, `mv-let`, `lambda`,
 * `(tuple ...)`, `case`, `cond`, `if`, and return constraints.
 */
export function xaGtypChkLoop(stk: unknown, state: unknown, dyn: unknown): unknown {
  if ((stk === null)) {
    return dyn;
  } else {
    const item = head(stk);
    const rem = tail(stk);
    const expr = head(item);
    const env = nth(1n, item);
    const exp = nth(2n, item);
    if ((pairp(expr) === null)) {
      if (((exp === null) && (al_vec_ref(state, 8n) === null) && (symbolp(expr) === null))) {
        return xaGtypChkLoop(rem, state, dyn);
      } else {
        return xaGtypChkLoop(rem, state, xaGtypChkRet(expr, env, exp, state, dyn));
      }
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaGtypChkLoop(rem, state, xaGtypChkRet(expr, env, exp, state, dyn));
      } else {
        switch (hd) {
          case sym("quote"):
          {
            if (((exp === null) && (al_vec_ref(state, 8n) === null))) {
              return xaGtypChkLoop(rem, state, dyn);
            } else {
              return xaGtypChkLoop(rem, state, xaGtypChkRet(expr, env, exp, state, dyn));
            }
          }
          case sym("lambda"):
          {
            const cl = xaGtypChkLambdaArm(args, expr, env, exp, rem, state, dyn);
            return xaGtypChkLoop(head(cl), state, tail(cl));
          }
          case sym("vec"):
          {
            const cv = xaGtypChkVecArm(args, expr, env, exp, rem, state, dyn);
            return xaGtypChkLoop(head(cv), state, tail(cv));
          }
          case sym("list"):
          {
            if (((exp === null) &&
              (al_vec_ref(state, 8n) === null) &&
              (al_vec_ref(state, 10n) === null) &&
              (xaAvlGet("list", head(env)) === null) &&
              (xaSbGet("list", al_vec_ref(state, 1n)) === null))) {
              return xaGtypChkLoop(xaGtypChkPushAnyList(args, env, rem), state, dyn);
            } else {
              return xaGtypChkLoop(rem, state, xaGtypChkRet(expr, env, exp, state, dyn));
            }
          }
          case sym("cons"):
          {
            if (((exp === null) &&
              (al_vec_ref(state, 8n) === null) &&
              (al_vec_ref(state, 10n) === null) &&
              pairp(args) &&
              pairp(tail(args)) &&
              (tail(tail(args)) === null) &&
              (xaAvlGet("cons", head(env)) === null) &&
              (xaSbGet("cons", al_vec_ref(state, 1n)) === null))) {
              return xaGtypChkLoop(cons([head(args), env, null], cons([nth(1n, args), env, null], rem)), state, dyn);
            } else {
              return xaGtypChkLoop(rem, state, xaGtypChkRet(expr, env, exp, state, dyn));
            }
          }
          case sym("values"):
          {
            if (((exp === null) && (al_vec_ref(state, 8n) === null) && (al_vec_ref(state, 10n) === null))) {
              return xaGtypChkLoop(xaGtypChkPushAnyList(args, env, rem), state, dyn);
            } else {
              const dexp = ((exp === null) ? null : xaGtypDeref(exp, head(dyn)));
              if ((pairp(dexp) &&
                al_equal(head(dexp), "values") &&
                al_equal(xaListLen(args), xaListLen(nth(1n, dexp))))) {
                return xaGtypChkLoop(xaGtypChkPushTupleElems(args, nth(1n, dexp), env, rem), state, dyn);
              } else {
                return xaGtypChkLoop(rem, state, xaGtypChkRet(expr, env, exp, state, dyn));
              }
            }
          }
          case sym("error"):
          {
            if (((xaSbHasP("error", head(env)) === null) && (xaSbGet("error", al_vec_ref(state, 1n)) === null))) {
              return xaGtypChkLoop(rem, state, tail(xaGtypEval(expr, env, null, state, dyn)));
            } else {
              return xaGtypChkLoop(rem, state, xaGtypChkRet(expr, env, exp, state, dyn));
            }
          }
          case sym("progn"):
          case sym("with-arena"):
          {
            return xaGtypChkLoop(xaGtypChkPushSeq(args, env, exp, rem), state, dyn);
          }
          case sym("let"):
          case sym("let*"):
          {
            const lr = xaGtypChkLetBnds(head(args), al_eq(hd, sym("let*")), env, env, state, dyn);
            return xaGtypChkLoop(xaGtypChkPushSeq(tail(args), head(lr), exp, rem), state, tail(lr));
          }
          case sym("mv-let"):
          {
            const pr = xaGtypEval(nth(1n, args), env, null, state, dyn);
            const br = xaGtypBindMvlet(head(args), head(pr), env, state, tail(pr));
            return xaGtypChkLoop(xaGtypChkPushSeq(tail(tail(args)), head(br), exp, rem), state, tail(br));
          }
          case sym("if"):
          {
            const ci = xaGtypChkIfArm(args, env, exp, rem, state, dyn);
            return xaGtypChkLoop(head(ci), state, tail(ci));
          }
          case sym("cond"):
          {
            const cr = xaGtypChkCondCls(args, env, exp, state, dyn, rem, null);
            return xaGtypChkLoop(tail(cr), state, head(cr));
          }
          case sym("case"):
          {
            const _lchk = (
              (pairp(args) && pairp(tail(args)) && pairp(head(args)) && al_equal(head(head(args)), sym("if")))
                ? xaMtyChkLegacyCase(head(args), tail(args), env, state, dyn)
                : true
            );
            const sr = (pairp(args) ? xaGtypEval(head(args), env, null, state, dyn) : cons(null, dyn));
            const dyn1 = tail(sr);
            const s1 = (pairp(tail(args)) ? xaGtypChkCaseCls(head(args), tail(args), xaSymCaseChkGen(head(args), xaGtypDeref(head(sr), head(dyn1)), tail(args), null), env, exp, state, dyn1, rem) : ((exp === null) ? rem : cons([null, env, exp], rem)));
            return xaGtypChkLoop(s1, state, dyn1);
          }
          case sym("or"):
          case sym("and"):
          {
            if ((pairp(args) &&
              (al_eq(hd, sym("or")) || (tail(args) === null)) &&
              al_truthy(xaGtypFnExpP(exp, dyn)))) {
              if (al_eq(hd, sym("or"))) {
                return xaGtypChkLoop(xaGtypChkPushAll(args, env, exp, rem), state, dyn);
              } else {
                return xaGtypChkLoop(xaGtypChkPushSeq(args, env, exp, rem), state, dyn);
              }
            } else {
              return xaGtypChkLoop(rem, state, xaGtypChkRet(expr, env, exp, state, dyn));
            }
          }
          default:
          {
            const ce = xaGtypChkElseArm(hd, args, expr, env, exp, rem, state, dyn);
            return xaGtypChkLoop(head(ce), state, tail(ce));
          }
        }
      }
    }
  }
}

/**
 * `chk-loop` `lambda` arm: binds the lambda's parameters against the expected function type `(fn ...)`, validates its
 * declared return and effect (`!e <= expected`), and queues the body under the expected return type.
 */
// local
function xaGtypChkLambdaArm(args: unknown, expr: unknown, env: unknown, exp: unknown, rem: unknown, state: unknown, dyn: unknown): unknown {
  const dexp = xaGtypUnwrapOpt(exp, head(dyn));
  if ((pairp(dexp) && al_equal(head(dexp), "fn") && pairp(args))) {
    const lh = xaParseLambdaHdr(args);
    const rawps = nth(0n, lh);
    const hasret = nth(2n, lh);
    const rawret = nth(3n, lh);
    const lbody = nth(4n, lh);
    const fps = nth(1n, dexp);
    const fret = nth(2n, dexp);
    const deff = xaGtypFnEff(dexp);
    if ((!(al_equal(xaListLen(rawps), xaListLen(fps))))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": return expected " + (xaGtypFmtEval(dexp, head(dyn), null) + (", got " + (al_str(xaListLen(rawps)) + "-arg lambda")))))));
    } else {
      const br = xaGtypBindLamExpected(rawps, fps, env, state, dyn);
      const nenv = head(br);
      const dyn0 = tail(br);
      const leff = xaGtypLamEffBody(lbody, nenv, state, head(dyn0));
      const _efchk = (
        ((!(deff === null)) && (!(al_truthy(xaGtypEffSubP(leff, deff)))))
          ? (() => { throw new Error(("Capability error in " + (al_vec_ref(state, 0n) + (": function effect " + (xaGtypFmtEff(leff) + (" exceeds expected " + xaGtypFmtEff(deff))))))); })()
          : true
      );
      if (al_truthy(hasret)) {
        const _rv = xaGtypValidateBodyType(rawret, state);
        const dret = xaGtypRawEval(rawret, al_vec_ref(state, 7n), al_vec_ref(state, 3n), null);
        const ur = ((fret === null) ? cons(true, dyn0) : xaGtypUnifyOne(dret, fret, dyn0));
        if (al_truthy(head(ur))) {
          return cons(xaGtypChkPushSeq(lbody, nenv, dret, rem), tail(ur));
        } else {
          throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": return expected " + (xaGtypFmtEval(fret, head(dyn0), null) + (", got " + xaGtypFmtEval(dret, head(dyn0), null)))))));
        }
      } else {
        return cons(xaGtypChkPushSeq(lbody, nenv, fret, rem), dyn0);
      }
    }
  } else {
    return cons(rem, xaGtypChkRet(expr, env, exp, state, dyn));
  }
}

/**
 * `chk-loop` `vec` arm: under an unrestricted `vec` builtin, queues each element unconstrained in untyped positions
 * and against each slot of a `(tuple ...)` expectation, otherwise falls back to a normal return check.
 */
// local
function xaGtypChkVecArm(args: unknown, expr: unknown, env: unknown, exp: unknown, rem: unknown, state: unknown, dyn: unknown): unknown {
  if (((exp === null) &&
    (al_vec_ref(state, 8n) === null) &&
    (al_vec_ref(state, 10n) === null) &&
    (xaAvlGet("vec", head(env)) === null) &&
    (xaSbGet("vec", al_vec_ref(state, 1n)) === null))) {
    return cons(xaGtypChkPushAnyList(args, env, rem), dyn);
  } else if (((!(exp === null)) &&
    (xaAvlGet("vec", head(env)) === null) &&
    (xaSbGet("vec", al_vec_ref(state, 1n)) === null) &&
    al_truthy((() => {
      const dexp = xaGtypUnwrapOpt(exp, head(dyn));
      return (pairp(dexp) && (al_equal(head(dexp), "g") && al_equal(nth(1n, dexp), "tuple")));
    })()))) {
    const dexp = xaGtypUnwrapOpt(exp, head(dyn));
    const es = nth(2n, dexp);
    if (al_equal(xaListLen(args), xaListLen(es))) {
      return cons(xaGtypChkPushTupleElems(args, es, env, rem), dyn);
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": return expected " + (xaGtypFmtEval(dexp, head(dyn), null) + (", got " + (al_str(xaListLen(args)) + "-element vec")))))));
    }
  } else {
    return cons(rem, xaGtypChkRet(expr, env, exp, state, dyn));
  }
}

/**
 * `chk-loop` `if` arm: evaluates the test to update `dyn`, then queues each live branch under the test's flow-sensitive
 * `then`/`else` refinement.
 */
// local
function xaGtypChkIfArm(args: unknown, env: unknown, exp: unknown, rem: unknown, state: unknown, dyn: unknown): unknown {
  const dyn1 = (pairp(args) ? tail(xaGtypEval(head(args), env, null, state, dyn)) : dyn);
  const yes = (pairp(args) ? xaGtypF64TestEnv(head(args), true, env, state, head(dyn1)) : cons(true, env));
  const no = (pairp(args) ? xaGtypF64TestEnv(head(args), null, env, state, head(dyn1)) : cons(true, env));
  const tenv = ((al_truthy(yes) && pairp(args)) ? xaGtypIfThenEnv(head(args), tail(yes), state, dyn1) : (al_truthy(yes) ? tail(yes) : env));
  const eenv = ((al_truthy(no) && pairp(args)) ? xaGtypIfElseEnv(head(args), tail(no), state, dyn1) : (al_truthy(no) ? tail(no) : env));
  const s1 = (al_truthy(no) ? cons([(pairp(tail(tail(args))) ? nth(2n, args) : null), eenv, exp], rem) : rem);
  const s2 = ((al_truthy(yes) && pairp(tail(args))) ? cons([nth(1n, args), tenv, exp], s1) : s1);
  return cons(s2, dyn1);
}

/**
 * `chk-loop` `(else)` arm: treats privileged `__xa_*` builtins (`__xa_vec_lit`, `__xa_contract_fail`, `__xa_b_error`,
 * `__xa_uniq`) specially and otherwise falls back to a normal return check.
 */
// local
function xaGtypChkElseArm(hd: unknown, args: unknown, expr: unknown, env: unknown, exp: unknown, rem: unknown, state: unknown, dyn: unknown): unknown {
  const hn = al_str(hd);
  if (((al_len(hn) > 0n) && (al_at(hn, 0n) === 95n))) {
    if (al_equal(hn, "__xa_vec_lit")) {
      if (((exp === null) && (al_vec_ref(state, 8n) === null))) {
        return cons(rem, dyn);
      } else {
        return cons(rem, xaGtypChkRet(expr, env, exp, state, dyn));
      }
    } else if ((al_equal(hn, "__xa_contract_fail") || al_equal(hn, "__xa_b_error"))) {
      return cons(rem, tail(xaGtypEval(expr, env, null, state, dyn)));
    } else if (al_equal(hn, "__xa_uniq")) {
      const mspec = xaMtyMarkerSpec(args);
      if ((pairp(mspec) && al_equal(al_str(head(mspec)), "__xa_mexh") && pairp(tail(args)))) {
        const r = xaMtySync(nth(1n, mspec), env, state, dyn);
        const _a = xaMtyAnalyze(head(r), nth(2n, mspec), nth(3n, mspec), xaMtyCx(state, tail(r)));
        return cons(cons([nth(1n, args), env, exp], rem), tail(r));
      } else if ((pairp(tail(args)) && pairp(tail(tail(args))))) {
        return cons(rem, xaGtypChkRet(expr, env, exp, state, dyn));
      } else {
        return cons((pairp(tail(args)) ? cons([nth(1n, args), env, exp], rem) : rem), dyn);
      }
    } else {
      return cons(rem, xaGtypChkRet(expr, env, exp, state, dyn));
    }
  } else {
    return cons(rem, xaGtypChkRet(expr, env, exp, state, dyn));
  }
}

/** Tests whether the expectation is a function type for bidirectional checking of short-circuit operands. */
export function xaGtypFnExpP(exp: unknown, dyn: unknown): unknown {
  const d = xaGtypDeref(exp, head(dyn));
  return (pairp(d) && al_equal(head(d), "fn"));
}

/**
 * Pushes `or` operands onto the check stack when expecting a function type `exp`: non-last operands may
 * produce `nil` (checked against `(? exp)`), while the final operand must satisfy `exp` directly.
 */
export function xaGtypChkPushAll(xs: unknown, env: unknown, exp: unknown, rem: unknown): unknown {
  if ((pairp(xs) === null)) {
    return rem;
  } else if ((tail(xs) === null)) {
    return cons([head(xs), env, exp], rem);
  } else if ((head(xs) === null)) {
    return xaGtypChkPushAll(tail(xs), env, exp, rem);
  } else {
    return xaGtypChkPushAll(tail(xs), env, exp, cons([head(xs), env, xaGtypMkOpt(exp)], rem));
  }
}

/**
 * Sentinel `grtbl` entry for a function whose inferred return type a later round contradicted: it reads as `any`
 * everywhere and is sticky, so polymorphic recursion can neither keep the stale round-1 type nor oscillate back to it.
 */
export function xaGtypWidenedP(gr: unknown): unknown {
  return al_equal(gr, "__any__");
}

/**
 * Explicit-stack structural equality of two inferred types up to a consistent bijective renaming of `"uv"` variables
 * (fresh ids differ between inference rounds), used to detect the fixed point of `xa-gtyp-infer-fix`.
 */
export function xaGtypAlphaEqLoop(stk: unknown, m1: unknown, m2: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const pr = head(stk);
    const a = head(pr);
    const b = tail(pr);
    const rem = tail(stk);
    if ((pairp(a) &&
      pairp(b) &&
      al_equal(head(a), "uv") &&
      al_equal(head(b), "uv") &&
      pairp(tail(a)) &&
      pairp(tail(b)))) {
      const ka = al_str(nth(1n, a));
      const kb = al_str(nth(1n, b));
      const ha = xaAvlGet(ka, m1);
      const hb = xaAvlGet(kb, m2);
      if (((ha === null) && (hb === null))) {
        return xaGtypAlphaEqLoop(rem, xaAvlPut(ka, kb, m1), xaAvlPut(kb, ka, m2));
      } else if (((!(ha === null)) && (!(hb === null)) && al_equal(tail(ha), kb) && al_equal(tail(hb), ka))) {
        return xaGtypAlphaEqLoop(rem, m1, m2);
      } else {
        return null;
      }
    } else if ((pairp(a) && pairp(b))) {
      return xaGtypAlphaEqLoop(cons(cons(head(a), head(b)), cons(cons(tail(a), tail(b)), rem)), m1, m2);
    } else if ((pairp(a) || pairp(b))) {
      return null;
    } else if (al_equal(a, b)) {
      return xaGtypAlphaEqLoop(rem, m1, m2);
    } else {
      return null;
    }
  }
}

/**
 * Tests whether a function last inferred at stamp `s` (`nil`: never) read a callee entry that changed after it: some
 * callee in `cs` has a change stamp in `ctm` later than `s`.
 */
export function xaGtypStaleP(cs: unknown, ctm: unknown, s: unknown): unknown {
  if ((s === null)) {
    return true;
  } else if ((cs === null)) {
    return null;
  } else {
    const c = (ctm.get(head(cs)) ?? null);
    if (((!(c === null)) && (c > s))) {
      return true;
    } else {
      return xaGtypStaleP(tail(cs), ctm, s);
    }
  }
}

/**
 * Runs one inter-procedural generic return-type inference pass over functions without explicit return annotations,
 * returning `(grtbl w changed clk itm ctm)`: an entry contradicted by this round (now `any`/bottom), or a self-recursive
 * function whose new type is not a fixed point of its own body (polymorphic recursion), is widened to the sticky
 * `"__any__"` sentinel; `changed` lists the names whose entry was added, altered (modulo uv renaming), or widened.
 * With a work budget `wlim` (Tier-1 sandbox) the work clock `w` carries over between functions. Each inference is
 * stamped from clock `clk` in `itm` and each entry change in `ctm`; unless `full`, a function none of whose `deps`
 * callees changed after its last stamp is skipped, since re-inferring it from identical inputs yields an alpha-equal
 * type (its own entry is settled by the self-recursion re-check), so `grtbl` and `changed` match a full round.
 */
export function xaGtypInferRound(names: unknown, funs: unknown, ft2: unknown, st0: unknown, hasGen: unknown, msets: unknown, selfs: unknown, grtbl: unknown, wlim: unknown, w: unknown, chg: unknown, full: unknown, deps: unknown, clk: unknown, itm: unknown, ctm: unknown): unknown {
  if ((names === null)) {
    return [grtbl, w, chg, clk, itm, ctm];
  } else {
    const fn = head(names);
    const old = xaSbGetVal(fn, grtbl);
    if ((al_truthy(xaGtypWidenedP(old)) ||
      ((full === null) && (xaGtypStaleP((deps.get(fn) ?? null), ctm, (itm.get(fn) ?? null)) === null)))) {
      return xaGtypInferRound(tail(names), funs, ft2, st0, hasGen, msets, selfs, grtbl, wlim, w, chg, full, deps, clk, itm, ctm);
    } else {
      const frec = (funs.get(fn) ?? null);
      const params = nth(2n, frec);
      const body = nth(3n, frec);
      const midx = (al_truthy(hasGen) ? xaSbGetVal(" ?gfn-mono", st0) : null);
      const mono = ((midx === null) ? null : (midx.get(fn) ?? null));
      const fnidx = ((mono === null) ? xaSbGetVal(" ?ft2-norm", st0) : null);
      const fnent = ((fnidx === null) ? null : (fnidx.get(fn) ?? null));
      const sktmap = ((!(mono === null)) ? null : ((hasGen === null) ? null : (() => {
        const tpidx = xaSbGetVal(" ?gfntp-index", st0);
        const fntps = ((tpidx === null) ? null : (tpidx.get(fn) ?? null));
        if ((fntps === null)) {
          return null;
        } else {
          return xaGtypSkolemTmap(fntps, null);
        }
      })()));
      const ptypes0 = ((!(mono === null)) ? al_at(mono, 1n) : ((!(fnent === null)) ? al_at(fnent, 1n) : (() => {
        const gidx = (al_truthy(hasGen) ? xaSbGetVal(" ?gfn-index", st0) : null);
        const ghit = ((gidx === null) ? null : (gidx.get(fn) ?? null));
        if ((ghit === null)) {
          const fhit = xaSbGetVal(fn, ft2);
          if ((fhit === null)) {
            return null;
          } else {
            return xaGtypNormList(head(fhit), null);
          }
        } else {
          return xaGtypRawList(head(ghit), sktmap, st0, null);
        }
      })()));
      const ptypes = xaRestFixPtypes(fn, st0, ptypes0);
      const mset = (msets.get(fn) ?? null);
      const r1 = xaGtypInferOne(fn, params, body, ptypes, sktmap, funs, ft2, st0, mset, grtbl, wlim, w);
      const inf1 = head(r1);
      const good = (al_bool((!(inf1 === null))) && al_bool((!(al_equal(inf1, "__err__")))));
      const fresh = (
        al_truthy(good)
          ? (
            al_bool((old === null)) ||
            al_bool((xaGtypAlphaEqLoop([cons(old, inf1)], null, null) === null))
          )
          : null
      );
      const selfr = (al_truthy(fresh) ? xaSbHasP(fn, selfs) : null);
      const r2 = (
        al_truthy(selfr)
          ? xaGtypInferOne(fn, params, body, ptypes, sktmap, funs, ft2, st0, mset, xaSbPut(fn, inf1, grtbl), wlim, tail(r1))
          : r1
      );
      const w1 = tail(r2);
      const inf = (
        (al_truthy(selfr) && (xaGtypAlphaEqLoop([cons(inf1, head(r2))], null, null) === null))
          ? "__any__"
          : inf1
      );
      const itm1 = mapPut(itm, fn, clk);
      const clk1 = al_wrap((clk + 1n));
      if ((good === null)) {
        if ((old === null)) {
          return xaGtypInferRound(tail(names), funs, ft2, st0, hasGen, msets, selfs, grtbl, wlim, w1, chg, full, deps, clk1, itm1, ctm);
        } else {
          return xaGtypInferRound(tail(names), funs, ft2, st0, hasGen, msets, selfs, xaSbPut(fn, "__any__", grtbl), wlim, w1, cons(fn, chg), full, deps, clk1, itm1, mapPut(ctm, fn, clk));
        }
      } else if ((fresh === null)) {
        return xaGtypInferRound(tail(names), funs, ft2, st0, hasGen, msets, selfs, grtbl, wlim, w1, chg, full, deps, clk1, itm1, ctm);
      } else {
        return xaGtypInferRound(tail(names), funs, ft2, st0, hasGen, msets, selfs, xaSbPut(fn, inf, grtbl), wlim, w1, cons(fn, chg), full, deps, clk1, itm1, mapPut(ctm, fn, clk));
      }
    }
  }
}

/**
 * Evaluates one function body for return-type inference against `grtbl`, returning `(inferred-type . w)`
 * (an inferred `fn` type with no concrete part collapses to bare `"fn"`).
 */
export function xaGtypInferOne(fn: unknown, params: unknown, body: unknown, ptypes: unknown, sktmap: unknown, funs: unknown, ft2: unknown, st0: unknown, mset: unknown, grtbl: unknown, wlim: unknown, w: unknown): unknown {
  const env0 = xaGtypEnvBindParams(params, ptypes, cons(null, null));
  const state = xaGtypMakeState(fn, funs, ft2, st0, mset, grtbl, true, sktmap, wlim);
  const er = xaGtypEval(xaTypLastExpr(body), env0, null, state, xaVluWithFacts(xaGtypWithFn(fn, xaGtypInitDyn(st0, wlim, w)), ptypes, null));
  const w1 = ((wlim === null) ? w : tail(tail(er)));
  const inf0 = xaGtypResolveEval(head(er), head(tail(er)), null);
  const inf = ((pairp(inf0) &&
    al_equal(head(inf0), "fn") &&
    (xaGtypFnHasConcreteP(inf0, head(tail(er))) === null)) ? "fn" : ((al_equal(inf0, "nil") || (pairp(inf0) && al_equal(head(inf0), "?"))) ? null : xaGtypWidenInfOpt(inf0)));
  return cons(inf, w1);
}

/** Builds a symbol-keyed copy of `nset` mapping exact and lowercased symbols to canonical function names via `!map`. */
/** @unique acc: !map, -> !map */
export function xaGtypNameSymSet(names: unknown, nset: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((names === null)) {
    return acc;
  } else {
    const fn = head(names);
    const low = stringDowncase(al_str(fn));
    const canon = (nset.get(low) ?? null);
    const a1: ReadonlyMap<unknown, unknown> = mapPut(acc, stringToSymbol(fn), canon); // !unique
    return xaGtypNameSymSet(tail(names), nset, (al_equal(low, fn) ? a1 : mapPut(a1, stringToSymbol(low), canon)));
  }
}

/** Keeps the original case-insensitive vertex mapping, including collisions with declared functions. */
/** @unique acc: !map, -> !map */
export function xaGtypNameSet(names: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((names === null)) {
    return acc;
  } else {
    return xaGtypNameSet(tail(names), mapPut(acc, stringDowncase(al_str(head(names))), head(names)));
  }
}

/** Indexes bodies that participate in inference; declared returns and empty bodies have no inference step. */
export function xaGtypInferNames(names: unknown, funs: unknown, st0: unknown, hasGen: unknown, acc: unknown): unknown {
  return xaGtypInferNamesIdx(names, funs, (al_truthy(hasGen) ? xaSbGetVal(" ?gfn-index", st0) : null), acc);
}

/** Indexed worker for `xa-gtyp-infer-names` reading raw return annotations from `" ?gfn-index"`. */
export function xaGtypInferNamesIdx(names: unknown, funs: unknown, gidx: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const fn = head(names);
    const body = nth(3n, (funs.get(fn) ?? null));
    const rawret = ((gidx === null) ? null : tail((gidx.get(fn) ?? null)));
    return xaGtypInferNamesIdx(tail(names), funs, gidx, ((al_truthy(body) && (rawret === null)) ? cons(fn, acc) : acc));
  }
}

/** Advance fused call-graph builder to the next non-empty function body in `ns`. */
// local
/** @unique nsym: !map, seen: !map, deps: !map, selfs: !map */
function xaGtypCgNext(ns: unknown, nset: unknown, funs: unknown, fid: bigint, nsym: ReadonlyMap<unknown, unknown>, seen: ReadonlyMap<unknown, unknown>, deps: ReadonlyMap<unknown, unknown>, selfs: ReadonlyMap<unknown, unknown>): unknown {
  if ((ns === null)) {
    return cons(deps, selfs);
  } else {
    const fn = head(ns);
    const body = nth(3n, (funs.get(fn) ?? null));
    if ((body === null)) {
      return xaGtypCgNext(tail(ns), nset, funs, fid, nsym, seen, deps, selfs);
    } else {
      const low = stringDowncase(fn);
      return xaGtypCgWalk(body, null, [tail(ns), nset, funs, fn, low, stringToSymbol(fn), stringToSymbol(low)], fid, null, null, nsym, seen, deps, selfs);
    }
  }
}

/**
 * Fused body-callee walker across all functions: caches non-function symbol misses as `0` in `!map` `nsym` across the
 * module (eliminating repeated `str`/`xa-str-has-upper-p` scans) and reuses one epoch-stamped `!map` `seen`.
 */
// local
/** @unique nsym: !map, seen: !map, deps: !map, selfs: !map */
function xaGtypCgWalk(x: unknown, stk: unknown, info: unknown, fid: bigint, acc: unknown, selfr: unknown, nsym: ReadonlyMap<unknown, unknown>, seen: ReadonlyMap<unknown, unknown>, deps: ReadonlyMap<unknown, unknown>, selfs: ReadonlyMap<unknown, unknown>): unknown {
  const hasTail = pairp(x);
  const hd = (al_truthy(hasTail) ? head(x) : x);
  const tl = (al_truthy(hasTail) ? tail(x) : null);
  if ((al_truthy(hasTail) && pairp(hd))) {
    return xaGtypCgWalk(hd, ((tl === null) ? stk : cons(tl, stk)), info, fid, acc, selfr, nsym, seen, deps, selfs);
  } else if ((symbolp(hd) && (!(hd === null)))) {
    if ((al_eq(hd, al_vec_ref(info, 5n)) || al_eq(hd, al_vec_ref(info, 6n)))) {
      if (al_truthy(tl)) {
        return xaGtypCgWalk(tl, stk, info, fid, acc, true, nsym, seen, deps, selfs);
      } else if ((stk === null)) {
        const fn = al_vec_ref(info, 3n);
        return xaGtypCgNext(al_vec_ref(info, 0n), al_vec_ref(info, 1n), al_vec_ref(info, 2n), al_wrap((fid + 1n)), nsym, seen, (al_truthy(acc) ? mapPut(deps, fn, acc) : deps), mapPut(selfs, fn, true));
      } else {
        return xaGtypCgWalk(head(stk), tail(stk), info, fid, acc, true, nsym, seen, deps, selfs);
      }
    } else {
      const r0 = (nsym.get(hd) ?? null);
      if (al_eq(r0, 0n)) {
        if (al_truthy(tl)) {
          return xaGtypCgWalk(tl, stk, info, fid, acc, selfr, nsym, seen, deps, selfs);
        } else if ((stk === null)) {
          const fn = al_vec_ref(info, 3n);
          return xaGtypCgNext(al_vec_ref(info, 0n), al_vec_ref(info, 1n), al_vec_ref(info, 2n), al_wrap((fid + 1n)), nsym, seen, (al_truthy(acc) ? mapPut(deps, fn, acc) : deps), (al_truthy(selfr) ? mapPut(selfs, fn, true) : selfs));
        } else {
          return xaGtypCgWalk(head(stk), tail(stk), info, fid, acc, selfr, nsym, seen, deps, selfs);
        }
      } else if ((!(r0 === null))) {
        const add = al_bool((!(al_equal((seen.get(r0) ?? null), fid))));
        const a1 = (al_truthy(add) ? cons(r0, acc) : acc);
        if (al_truthy(tl)) {
          return xaGtypCgWalk(tl, stk, info, fid, a1, selfr, nsym, (al_truthy(add) ? mapPut(seen, r0, fid) : seen), deps, selfs);
        } else if ((stk === null)) {
          const fn = al_vec_ref(info, 3n);
          return xaGtypCgNext(al_vec_ref(info, 0n), al_vec_ref(info, 1n), al_vec_ref(info, 2n), al_wrap((fid + 1n)), nsym, (al_truthy(add) ? mapPut(seen, r0, fid) : seen), (al_truthy(a1) ? mapPut(deps, fn, a1) : deps), (al_truthy(selfr) ? mapPut(selfs, fn, true) : selfs));
        } else {
          return xaGtypCgWalk(head(stk), tail(stk), info, fid, a1, selfr, nsym, (al_truthy(add) ? mapPut(seen, r0, fid) : seen), deps, selfs);
        }
      } else {
        const s = al_str(hd);
        const slen = al_len(s);
        if (al_truthy(xaStrHasUpperP(s, 0n, slen))) {
          const k = stringDowncase(s);
          const isSelf = al_equal(k, al_vec_ref(info, 4n));
          const r = ((!al_truthy(isSelf)) ? ((al_vec_ref(info, 1n)).get(k) ?? null) : null);
          const add = (al_truthy(r) ? al_bool((!(al_equal((seen.get(r) ?? null), fid)))) : null);
          const a1 = (al_truthy(add) ? cons(r, acc) : acc);
          const s1 = (al_truthy(selfr) ? selfr : isSelf);
          if (al_truthy(tl)) {
            return xaGtypCgWalk(tl, stk, info, fid, a1, s1, ((al_truthy(isSelf) || al_truthy(r)) ? nsym : mapPut(nsym, hd, 0n)), (al_truthy(add) ? mapPut(seen, r, fid) : seen), deps, selfs);
          } else if ((stk === null)) {
            const fn = al_vec_ref(info, 3n);
            return xaGtypCgNext(al_vec_ref(info, 0n), al_vec_ref(info, 1n), al_vec_ref(info, 2n), al_wrap((fid + 1n)), ((al_truthy(isSelf) || al_truthy(r)) ? nsym : mapPut(nsym, hd, 0n)), (al_truthy(add) ? mapPut(seen, r, fid) : seen), (al_truthy(a1) ? mapPut(deps, fn, a1) : deps), (al_truthy(s1) ? mapPut(selfs, fn, true) : selfs));
          } else {
            return xaGtypCgWalk(head(stk), tail(stk), info, fid, a1, s1, ((al_truthy(isSelf) || al_truthy(r)) ? nsym : mapPut(nsym, hd, 0n)), (al_truthy(add) ? mapPut(seen, r, fid) : seen), deps, selfs);
          }
        } else if (al_truthy(tl)) {
          return xaGtypCgWalk(tl, stk, info, fid, acc, selfr, mapPut(nsym, hd, 0n), seen, deps, selfs);
        } else if ((stk === null)) {
          const fn = al_vec_ref(info, 3n);
          return xaGtypCgNext(al_vec_ref(info, 0n), al_vec_ref(info, 1n), al_vec_ref(info, 2n), al_wrap((fid + 1n)), mapPut(nsym, hd, 0n), seen, (al_truthy(acc) ? mapPut(deps, fn, acc) : deps), (al_truthy(selfr) ? mapPut(selfs, fn, true) : selfs));
        } else {
          return xaGtypCgWalk(head(stk), tail(stk), info, fid, acc, selfr, mapPut(nsym, hd, 0n), seen, deps, selfs);
        }
      }
    }
  } else if (al_truthy(tl)) {
    return xaGtypCgWalk(tl, stk, info, fid, acc, selfr, nsym, seen, deps, selfs);
  } else if ((stk === null)) {
    const fn = al_vec_ref(info, 3n);
    return xaGtypCgNext(al_vec_ref(info, 0n), al_vec_ref(info, 1n), al_vec_ref(info, 2n), al_wrap((fid + 1n)), nsym, seen, (al_truthy(acc) ? mapPut(deps, fn, acc) : deps), (al_truthy(selfr) ? mapPut(selfs, fn, true) : selfs));
  } else {
    return xaGtypCgWalk(head(stk), tail(stk), info, fid, acc, selfr, nsym, seen, deps, selfs);
  }
}

/**
 * Builds the forward dependency map and the self-mention set, retaining all vertices that can affect the old postorder.
 * A dependency on a declared function can still order inferred functions through its body; the reverse map is
 * rebuilt from `deps` by `xa-gtyp-rdeps-loop` only when a non-converged fixpoint needs it.
 */
/** @unique nsym: !map, deps: !map, selfs: !map */
export function xaGtypCallGraph(ns: unknown, nset: unknown, nsym: ReadonlyMap<unknown, unknown>, funs: unknown, deps: ReadonlyMap<unknown, unknown>, selfs: ReadonlyMap<unknown, unknown>): unknown {
  return xaGtypCgNext(ns, nset, funs, 1n, nsym, new Map(), deps, selfs);
}

/** Records `fn` as a caller of every callee in `cs` in the reverse call map. */
/** @unique rdeps: !map, -> !map */
export function xaGtypAddCallers(cs: unknown, fn: unknown, rdeps: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((cs === null)) {
    return rdeps;
  } else {
    return xaGtypAddCallers(tail(cs), fn, mapPut(rdeps, head(cs), cons(fn, (rdeps.get(head(cs)) ?? null))));
  }
}

/**
 * Rebuilds the reverse call map from the forward `deps` of `xa-gtyp-call-graph`, visiting vertices `ns` in the same
 * order so every callee's caller list matches an eager build.
 */
/** @unique rdeps: !map, -> !map */
export function xaGtypRdepsLoop(ns: unknown, deps: unknown, rdeps: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ns === null)) {
    return rdeps;
  } else {
    return xaGtypRdepsLoop(tail(ns), deps, xaGtypAddCallers((deps.get(head(ns)) ?? null), head(ns), rdeps));
  }
}

/** Marks the exact names to retain after touring the full dependency graph. */
/** @unique acc: !map, -> !map */
export function xaGtypNameSetExact(names: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((names === null)) {
    return acc;
  } else {
    return xaGtypNameSetExact(tail(names), mapPut(acc, head(names), true));
  }
}

/** Explicit-stack DFS in the original edge order, yielding only vertices with an inference step. */
/** @unique seen: !map */
export function xaGtypTopoLoop(todo: unknown, stk: unknown, deps: unknown, seen: ReadonlyMap<unknown, unknown>, active: unknown, acc: unknown): unknown {
  if (pairp(stk)) {
    const fr = head(stk);
    const fn = head(fr);
    const rem = tail(fr);
    const rest = tail(stk);
    if ((rem === null)) {
      return xaGtypTopoLoop(todo, rest, deps, seen, active, (((active === null) || active.has(fn)) ? cons(fn, acc) : acc));
    } else if (seen.has(head(rem))) {
      return xaGtypTopoLoop(todo, cons(cons(fn, tail(rem)), rest), deps, seen, active, acc);
    } else {
      const c = head(rem);
      return xaGtypTopoLoop(todo, cons(cons(c, (deps.get(c) ?? null)), cons(cons(fn, tail(rem)), rest)), deps, mapPut(seen, c, true), active, acc);
    }
  } else if ((todo === null)) {
    return reverse(acc);
  } else if (seen.has(head(todo))) {
    return xaGtypTopoLoop(tail(todo), stk, deps, seen, active, acc);
  } else {
    return xaGtypTopoLoop(tail(todo), [cons(head(todo), (deps.get(head(todo)) ?? null))], deps, mapPut(seen, head(todo), true), active, acc);
  }
}

/**
 * Widens the entries changed in a non-converged last round and every inferred entry that transitively depends on
 * them (it may have been computed from their stale values) to `"__any__"`; unrelated entries keep their types.
 */
export function xaGtypWidenDeps(work: unknown, rdeps: unknown, grtbl: unknown, seen: unknown): unknown {
  if ((work === null)) {
    return grtbl;
  } else if (al_truthy(xaSbHasP(head(work), seen))) {
    return xaGtypWidenDeps(tail(work), rdeps, grtbl, seen);
  } else {
    const fn = head(work);
    const g2 = ((xaSbGetVal(fn, grtbl) === null) ? grtbl : xaSbPut(fn, "__any__", grtbl));
    return xaGtypWidenDeps(xaRevPrepend(xaSbGetVal(fn, rdeps), tail(work)), rdeps, g2, xaSbPut(fn, true, seen));
  }
}

/**
 * Re-runs inference rounds (in call-graph postorder) from `grtbl` until a round changes nothing (a consistent fixed
 * point, so no stale round-1 type survives a later widening); after `left` more rounds without convergence the last
 * round's changes and their transitive dependents (through the reverse map of `deps` over `cgnames`) are widened.
 * Rounds re-infer only stale functions unless `full`. Returns `(grtbl . w)`.
 */
export function xaGtypInferFix(names: unknown, funs: unknown, ft2: unknown, st0: unknown, hasGen: unknown, msets: unknown, selfs: unknown, grtbl: unknown, wlim: unknown, w: unknown, left: unknown, cgnames: unknown, deps: unknown, chg: unknown, full: unknown, clk: unknown, itm: unknown, ctm: unknown): unknown {
  if ((left <= 0n)) {
    return cons(xaGtypWidenDeps(chg, xaGtypRdepsLoop(cgnames, deps, new Map()), grtbl, null), w);
  } else {
    const r = xaGtypInferRound(names, funs, ft2, st0, hasGen, msets, selfs, grtbl, wlim, w, null, full, deps, clk, itm, ctm);
    if ((nth(2n, r) === null)) {
      return cons(nth(0n, r), nth(1n, r));
    } else {
      return xaGtypInferFix(names, funs, ft2, st0, hasGen, msets, selfs, nth(0n, r), wlim, nth(1n, r), (left - 1n), cgnames, deps, nth(2n, r), full, nth(3n, r), nth(4n, r), nth(5n, r));
    }
  }
}

/** True when any element in type list `ts` is a compound pair (`(g ...)`, `(fn ...)`, `(or ...)`, etc.), ignoring `("ea")`. */
export function xaGtypListHasPairP(ts: unknown): unknown {
  if ((ts === null)) {
    return null;
  } else if ((pairp(head(ts)) && (!al_truthy(xaGtypEaP(head(ts)))))) {
    return true;
  } else {
    return xaGtypListHasPairP(tail(ts));
  }
}

/** Predicate returning `t` when every element in an evaluated parameter type list is `nil` or explicit `("ea")`. */
// local
function xaGtypAllAnyP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (((!(head(xs) === null)) && (!al_truthy(xaGtypEaP(head(xs)))))) {
    return null;
  } else {
    return xaGtypAllAnyP(tail(xs));
  }
}

/**
 * Runs generic bidirectional typechecking across every function in the module using inferred `grtbl` return types,
 * carrying the sandbox work clock `w` across functions when `wlim` is set; returns the final clock.
 */
export function xaGtypChkDefuns(names: unknown, funs: unknown, ft2: unknown, st0: unknown, hasGen: unknown, msets: unknown, grtbl: unknown, wlim: unknown, w: unknown): unknown {
  return xaGtypChkDefunsIdx(names, funs, ft2, st0, hasGen, (al_truthy(hasGen) ? xaSbGetVal(" ?gfn-index", st0) : null), (al_truthy(hasGen) ? xaSbGetVal(" ?gfn-mono", st0) : null), (al_truthy(hasGen) ? xaSbGetVal(" ?gfntp-index", st0) : null), (al_truthy(hasGen) ? xaSbGetVal(" ?gfneff-index", st0) : null), xaSbGetVal(" ?ft2-norm", st0), msets, grtbl, wlim, w);
}

/** Indexed worker for `xa-gtyp-chk-defuns` reusing precomputed monomorphic and normalized signature tables. */
export function xaGtypChkDefunsIdx(names: unknown, funs: unknown, ft2: unknown, st0: unknown, hasGen: unknown, gidx: unknown, midx: unknown, tpidx: unknown, efidx: unknown, fnidx: unknown, msets: unknown, grtbl: unknown, wlim: unknown, w: unknown): unknown {
  if ((names === null)) {
    return w;
  } else {
    const fn = head(names);
    const frec = (funs.get(fn) ?? null);
    const params = nth(2n, frec);
    const body = nth(3n, frec);
    if ((body === null)) {
      return xaGtypChkDefunsIdx(tail(names), funs, ft2, st0, hasGen, gidx, midx, tpidx, efidx, fnidx, msets, grtbl, wlim, w);
    } else {
      const mono = ((midx === null) ? null : (midx.get(fn) ?? null));
      const fnent = (((mono === null) && (!(fnidx === null))) ? (fnidx.get(fn) ?? null) : null);
      const ghit = (((!(mono === null)) || (gidx === null)) ? null : (gidx.get(fn) ?? null));
      const rawps = ((ghit === null) ? null : head(ghit));
      const rawret = ((ghit === null) ? null : tail(ghit));
      const fntps = (((!(mono === null)) || (tpidx === null)) ? null : (tpidx.get(fn) ?? null));
      const sktmap0 = ((fntps === null) ? null : xaGtypSkolemTmap(fntps, null));
      const sktmap = (
        ((mono === null) && (!(efidx === null)) && efidx.has(fn))
          ? xaGtypRetOnlyTmap(fn, rawps, st0, sktmap0)
          : sktmap0
      );
      const fhit = (((!(mono === null)) || (!(fnent === null))) ? null : xaSbGetVal(fn, ft2));
      const ptypes0 = ((!(mono === null)) ? al_at(mono, 1n) : ((!(fnent === null)) ? al_at(fnent, 1n) : ((ghit === null) ? ((fhit === null) ? null : xaGtypNormList(head(fhit), null)) : xaGtypRawList(rawps, sktmap, st0, null))));
      const ptypes = xaRestFixPtypes(fn, st0, ptypes0);
      const ret = ((!(mono === null)) ? (
        al_truthy(al_at(mono, 2n))
          ? al_at(mono, 3n)
          : (() => {
            const fh = xaSbGetVal(fn, ft2);
            const rb = ((fh === null) ? null : xaGtypNormBase(tail(fh)));
            if ((al_truthy(hasGen) && al_truthy(xaTypStypesGenericP(rb, st0)))) {
              return null;
            } else {
              return rb;
            }
          })()
      ) : ((!(fnent === null)) ? al_at(fnent, 2n) : ((!(rawret === null)) ? xaGtypRawEval(rawret, sktmap, st0, null) : (() => {
        const rbase = ((fhit === null) ? null : xaGtypNormBase(tail(fhit)));
        if ((al_truthy(hasGen) && al_truthy(xaTypStypesGenericP(rbase, st0)))) {
          return null;
        } else {
          return rbase;
        }
      })())));
      const mset = (msets.get(fn) ?? null);
      const env0 = xaGtypEnvBindParams(params, ptypes, cons(null, null));
      const state = xaGtypMakeState(fn, funs, ft2, st0, mset, grtbl, null, sktmap, wlim);
      const dyn0 = xaGtypChkLoop(xaGtypChkPushSeq(body, env0, ret, null), state, xaVluWithFacts(xaGtypWithFn(fn, xaGtypInitDyn(st0, wlim, w)), ptypes, ret));
      const dyn = xaGtypEffTpDrain(state, dyn0);
      return xaGtypChkDefunsIdx(tail(names), funs, ft2, st0, hasGen, gidx, midx, tpidx, efidx, fnidx, msets, grtbl, wlim, ((wlim === null) ? w : tail(dyn)));
    }
  }
}

/**
 * Single-pass index builder over `st0` keys collecting raw signatures, function type/effect params, `" ?user_std:"`,
 * and whether any `struct:`/`data:` entries exist.
 */
export function xaGtypIndexAll(keys: unknown, st0: unknown, gidx: unknown, tpidx: unknown, efidx: unknown, hasUstd: unknown, hasSd: unknown): unknown {
  if ((keys === null)) {
    return [gidx, tpidx, efidx, hasUstd, hasSd];
  } else {
    const k = head(keys);
    const n = al_len(k);
    if (((n >= 6n) && al_truthy(stringEqAt(k, 0n, " ?gfn:")))) {
      return xaGtypIndexAll(tail(keys), st0, mapPut(gidx, al_sub(k, 6n, n), (st0.get(k) ?? null)), tpidx, efidx, hasUstd, hasSd);
    } else if (((n >= 8n) && al_truthy(stringEqAt(k, 0n, " ?gfntp:")))) {
      return xaGtypIndexAll(tail(keys), st0, gidx, mapPut(tpidx, al_sub(k, 8n, n), (st0.get(k) ?? null)), efidx, hasUstd, hasSd);
    } else if (((n >= 9n) && al_truthy(stringEqAt(k, 0n, " ?gfneff:")))) {
      return xaGtypIndexAll(tail(keys), st0, gidx, tpidx, mapPut(efidx, al_sub(k, 9n, n), (st0.get(k) ?? null)), hasUstd, hasSd);
    } else if (((hasUstd === null) && (n >= 11n) && al_truthy(stringEqAt(k, 0n, " ?user_std:")))) {
      return xaGtypIndexAll(tail(keys), st0, gidx, tpidx, efidx, true, hasSd);
    } else if (((hasSd === null) &&
      (((n >= 7n) && al_truthy(stringEqAt(k, 0n, "struct:"))) ||
        ((n >= 5n) && al_truthy(stringEqAt(k, 0n, "data:")))))) {
      return xaGtypIndexAll(tail(keys), st0, gidx, tpidx, efidx, hasUstd, true);
    } else {
      return xaGtypIndexAll(tail(keys), st0, gidx, tpidx, efidx, hasUstd, hasSd);
    }
  }
}

/**
 * Precomputes evaluated monomorphic signatures `#(argc iptypes has-rawret iret has-compound all-nil-p)` for every
 * non-generic, non-effect-poly function in `gidx` so call sites and body checks skip raw-type re-evaluation.
 */
export function xaGtypBuildMono(ks: unknown, gidx: unknown, tpidx: unknown, efidx: unknown, alltp: unknown, st0: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const fn = head(ks);
    const ghit = (gidx.get(fn) ?? null);
    const rawps = head(ghit);
    const rawret = tail(ghit);
    if (((al_truthy(tpidx) && tpidx.has(fn)) || (al_truthy(efidx) && efidx.has(fn)))) {
      return xaGtypBuildMono(tail(ks), gidx, tpidx, efidx, alltp, st0, acc);
    } else if (((rawret === null) && al_truthy(xaGtypAllNilP(rawps)))) {
      return xaGtypBuildMono(tail(ks), gidx, tpidx, efidx, alltp, st0, mapPut(acc, fn, [xaListLen(rawps), rawps, null, null, null, true]));
    } else if (((!(alltp === null)) &&
      (!(head(xaGtypFreshTmapLoop([rawps, rawret], alltp, null, 0n, st0)) === null)))) {
      return xaGtypBuildMono(tail(ks), gidx, tpidx, efidx, alltp, st0, acc);
    } else {
      const iptypes = xaGtypRawList(rawps, null, st0, null);
      const hasret = al_bool((!(rawret === null)));
      const iret = (al_truthy(hasret) ? xaGtypRawEval(rawret, null, st0, null) : null);
      const bigret = (
        al_truthy(hasret)
          ? (pairp(iret) && al_bool((xaGtypSizeN([iret], null, 0n, xaGtypSizeLim()) > xaGtypSizeLim())))
          : null
      );
      if (al_truthy(bigret)) {
        return xaGtypBuildMono(tail(ks), gidx, tpidx, efidx, alltp, st0, acc);
      } else {
        const hasc = xaGtypListHasPairP(iptypes);
        const allnil = xaGtypAllAnyP(iptypes);
        return xaGtypBuildMono(tail(ks), gidx, tpidx, efidx, alltp, st0, mapPut(acc, fn, [xaListLen(rawps), iptypes, hasret, iret, hasc, allnil]));
      }
    }
  }
}

/** Pre-normalizes `ft2` signatures not covered by `gidx` into `#(argc ptypes ret has-compound all-nil-p)`. */
export function xaGtypBuildFt2Norm(ks: unknown, ft2: unknown, gidx: unknown, hasGen: unknown, st0: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const fn = head(ks);
    if ((al_truthy(gidx) && gidx.has(fn))) {
      return xaGtypBuildFt2Norm(tail(ks), ft2, gidx, hasGen, st0, acc);
    } else {
      const fhit = (ft2.get(fn) ?? null);
      const ptypes = xaGtypNormList(head(fhit), null);
      const rbase = xaGtypNormBase(tail(fhit));
      const rt = ((al_truthy(hasGen) && al_truthy(xaTypStypesGenericP(rbase, st0))) ? null : rbase);
      const hasc = xaGtypListHasPairP(ptypes);
      const allnil = xaGtypAllAnyP(ptypes);
      return xaGtypBuildFt2Norm(tail(ks), ft2, gidx, hasGen, st0, mapPut(acc, fn, [xaListLen(ptypes), ptypes, rt, hasc, allnil]));
    }
  }
}

/** Pre-indexes raw signatures once for this checker invocation, including cross-module signatures. */
export function xaGtypIndexRaws(keys: unknown, st0: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    const n = al_len(k);
    const a1 = (
      ((n >= 6n) && al_truthy(stringEqAt(k, 0n, " ?gfn:")))
        ? xaSbPut(al_sub(k, 6n, n), (st0.get(k) ?? null), acc)
        : acc
    );
    return xaGtypIndexRaws(tail(keys), st0, a1);
  }
}

/**
 * Runs postorder return inference and bottom-flag discovery before checking each definition.
 * The sandbox keeps the original order of every charged inference, probe, and body check. A module with generics
 * also records its mutation sets (for generic re-checks) and its nominal effect-claim table in `st0`.
 */
export function xaGtypCheckModLim(names: unknown, funs: unknown, tops: unknown, ft2: unknown, st0: unknown, msets: unknown, wlim: unknown): unknown {
  const hasGen = xaSbHasP(" ?has_gen", st0);
  const st1 = ((st0 === null) ? new Map() : st0);
  const keys = mapKeys(st1);
  const ix = xaGtypIndexAll(keys, st1, new Map(), new Map(), new Map(), null, null);
  const gidx0 = nth(0n, ix);
  const tpidx0 = nth(1n, ix);
  const efidx0 = nth(2n, ix);
  const hasUstd = nth(3n, ix);
  const hasSd = nth(4n, ix);
  const gidx = ((al_truthy(hasGen) && (al_len(gidx0) > 0n)) ? gidx0 : null);
  const tpidx = ((al_truthy(hasGen) && (al_len(tpidx0) > 0n)) ? tpidx0 : null);
  const efidx = ((al_truthy(hasGen) && (al_len(efidx0) > 0n)) ? efidx0 : null);
  const alltp = ((gidx === null) ? null : xaSbGetVal(" ?all_tparams", st1));
  const midx = (
    (gidx === null)
      ? null
      : xaGtypBuildMono(mapKeys(gidx), gidx, tpidx, efidx, alltp, st1, new Map())
  );
  const fnidx = ((ft2 === null) ? null : xaGtypBuildFt2Norm(mapKeys(ft2), ft2, gidx, hasGen, st1, new Map()));
  const st0a = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(st1, " ?gfn-index", gidx), " ?gfntp-index", tpidx), " ?gfneff-index", efidx), " ?gfn-mono", midx), " ?ft2-norm", fnidx), " ?has-user-std", hasUstd), " ?has-struct-data", hasSd);
  const st0b = xaGtypWithNtNoms(
    keys,
    (
      al_truthy(hasGen)
        ? xaGtypWithFnNoms(
          keys,
          xaGtypWithPidNoms(
            keys,
            xaGtypWithClaimNoms(keys, xaGtypWithTvarNoms(keys, mapPut(st0a, " ?gtyp-msets", msets)))
          )
        )
        : st0a
    )
  );
  const evtbl = (al_truthy(hasGen) ? xaGtypEffvarTbl(keys, st0b) : null);
  const st0_2 = ((evtbl === null) ? st0b : mapPut(st0b, " ?effcov", evtbl));
  const eligible = xaGtypInferNames(names, funs, st0_2, hasGen, null);
  const c1 = (al_truthy(hasGen) ? xaGtypFlagCands(names, funs, st0_2, null, true, null) : null);
  const f1 = (
    (c1 === null)
      ? cons(null, 1n)
      : xaGtypFlagsFix(c1, funs, ft2, st0_2, msets, xaGtypFlagsSeed(c1, null), 0n, wlim, 1n)
  );
  const r3 = (
    (eligible === null)
      ? f1
      : xaGtypInferMod(names, eligible, funs, ft2, st0_2, hasGen, msets, wlim, f1)
  );
  const gr3 = head(r3);
  const w3 = xaGtypChkDefuns(names, funs, ft2, st0_2, hasGen, msets, gr3, wlim, tail(r3));
  if ((tops === null)) {
    return true;
  } else {
    const tmset = xaTypScanMsetLoop(tops, null);
    const tstate = xaGtypMakeState("<top>", funs, ft2, st0_2, tmset, gr3, null, null, wlim);
    const tdyn = xaGtypChkLoop(xaGtypChkPushSeq(tops, cons(null, null), null, null), tstate, xaGtypWithFn("<top>", xaGtypInitDyn(st0_2, wlim, w3)));
    const _dr = xaGtypEffTpDrain(tstate, tdyn);
    return true;
  }
}

/**
 * Inference keeps the postorder of the full dependency graph, even through non-inferred definitions. Fixpoint rounds
 * re-infer only stale functions (see `xa-gtyp-infer-round`) except under a sandbox work budget, whose clock must
 * charge every body, or when two definitions share a case-folded name (the case-insensitive edges could then miss a
 * read entry).
 */
export function xaGtypInferMod(names: unknown, eligible: unknown, funs: unknown, ft2: unknown, st0: unknown, hasGen: unknown, msets: unknown, wlim: unknown, f1: unknown): unknown {
  const nset = xaGtypNameSet(names, new Map());
  const nsym: ReadonlyMap<unknown, unknown> = xaGtypNameSymSet(names, nset, new Map()); // !unique
  const nn = al_len(names);
  const cg = xaGtypCallGraph(names, nset, nsym, funs, new Map(), new Map());
  const deps = head(cg);
  const selfs = tail(cg);
  const full = (al_bool((!(wlim === null))) || al_bool((!(al_len(nset) === nn))));
  const active = (al_eq(al_len(eligible), nn) ? null : xaGtypNameSetExact(eligible, new Map()));
  const inames = xaGtypTopoLoop(names, null, deps, new Map(), active, null);
  const r1 = xaGtypInferRound(inames, funs, ft2, st0, hasGen, msets, selfs, head(f1), wlim, tail(f1), null, true, deps, 0n, new Map(), new Map());
  const gr1 = nth(0n, r1);
  const ch1 = nth(2n, r1);
  const r2 = (
    ((gr1 === null) || ((wlim === null) && (ch1 === null)))
      ? cons(gr1, nth(1n, r1))
      : xaGtypInferFix(inames, funs, ft2, st0, hasGen, msets, selfs, gr1, wlim, nth(1n, r1), 4n, names, deps, ch1, full, nth(3n, r1), nth(4n, r1), nth(5n, r1))
  );
  const gr2 = head(r2);
  const c2 = (
    (al_truthy(hasGen) && al_truthy(gr2))
      ? xaGtypFlagCands(eligible, funs, st0, gr2, null, null)
      : null
  );
  if ((c2 === null)) {
    return r2;
  } else {
    const f2 = xaGtypFlagsFix(c2, funs, ft2, st0, msets, xaGtypFlagsSeed(c2, gr2), 0n, wlim, tail(r2));
    const r3a = xaGtypInferRound(inames, funs, ft2, st0, hasGen, msets, selfs, head(f2), wlim, tail(f2), null, true, deps, 0n, new Map(), new Map());
    if ((nth(2n, r3a) === null)) {
      return cons(nth(0n, r3a), nth(1n, r3a));
    } else {
      return xaGtypInferFix(inames, funs, ft2, st0, hasGen, msets, selfs, nth(0n, r3a), wlim, nth(1n, r3a), 4n, names, deps, nth(2n, r3a), full, nth(3n, r3a), nth(4n, r3a), nth(5n, r3a));
    }
  }
}

/** `pmap-vec` worker entry checking gradual types on one slice of functions (`t` or `nil`, trapping on first error). */
export function xaTypChkChunkWorker(task: unknown): unknown {
  return xaTypChkDefuns(al_at(task, 0n), al_at(task, 1n), al_at(task, 2n), al_at(task, 3n), al_at(task, 4n));
}

/** Builds chunk task vector for parallel `xa-typ-chk-defuns-par`. */
export function xaTypChkMkTasks(chunks: unknown, funs: unknown, ftypes: unknown, stypes: unknown, msets: unknown, acc: unknown): unknown {
  if ((chunks === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaTypChkMkTasks(tail(chunks), funs, ftypes, stypes, msets, cons([head(chunks), funs, ftypes, stypes, msets], acc));
  }
}

/** Verifies every worker chunk in `res-vec` returned non-nil. */
export function xaTypChkAllOkP(rv: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if ((al_at(rv, i) === null)) {
    return null;
  } else {
    return xaTypChkAllOkP(rv, al_wrap((i + 1n)), n);
  }
}

/** Runs gradual typechecking over `names`, parallelizing via `pmap-vec` only for large non-sandbox modules (>=1024 defs). */
export function xaTypChkDefunsPar(names: unknown, funs: unknown, ftypes: unknown, stypes: unknown, msets: unknown, sb: unknown): unknown {
  const n = xaListLen(names);
  if (((sb === null) && (n >= 1024n))) {
    const nw = 8n;
    const chunks = xaO2SplitNamesLoop(names, nw, al_wrap(al_div(n, nw)), al_mod(n, nw), null);
    const tasks = xaTypChkMkTasks(chunks, funs, ftypes, stypes, msets, null);
    const rv = pmapVec(xaTypChkChunkWorker, tasks);
    return xaTypChkAllOkP(rv, 0n, al_len(rv));
  } else {
    return xaTypChkDefuns(names, funs, ftypes, stypes, msets);
  }
}

/** Runs non-generic gradual bidirectional typechecking over all module functions against their declared signatures. */
export function xaTypChkDefuns(names: unknown, funs: unknown, ftypes: unknown, stypes: unknown, msets: unknown): unknown {
  if ((names === null)) {
    return true;
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    const params = nth(2n, frec);
    const body = nth(3n, frec);
    if ((body === null)) {
      return xaTypChkDefuns(tail(names), funs, ftypes, stypes, msets);
    } else {
      const fhit = xaSbGetVal(fn, ftypes);
      const ptypes = ((fhit === null) ? null : head(fhit));
      const ret = ((fhit === null) ? 0n : tail(fhit));
      const mset = (msets.get(fn) ?? null);
      const env0 = xaTypEnvBindParams(params, ptypes, null);
      const state = [fn, ftypes, stypes, mset, null, funs];
      if (al_truthy(xaTypChkLoop(xaTypChkPushSeq(body, env0, ret, null), state))) {
        return xaTypChkDefuns(tail(names), funs, ftypes, stypes, msets);
      } else {
        return null;
      }
    }
  }
}

/**
 * Tests whether `stypes` holds no real type/generic/struct/data metadata, ignoring the soft `" ?has_ho"` /
 * `" ?has_ho_strong"` pre-scan flags and the `" ?rest_none"` marker `xa-rstl-lower-cmod` leaves on a module
 * without `&rest`.
 */
export function xaTypStHasOnlyHoP(st: unknown): unknown {
  return (
    al_bool((st === null)) ||
    (
      mapp(st) &&
      al_equal(al_len(st), ((st.has(" ?has_ho") ? 1n : 0n) + ((st.has(" ?has_ho_strong") ? 1n : 0n) + (st.has(" ?rest_none") ? 1n : 0n))))
    )
  );
}

/** Fast-path check testing whether both `ftypes` and `stypes` have no type/generic metadata (ignoring HO pre-scan flags). */
export function xaTypTableEmptyP(tt: unknown): unknown {
  return ((tt === null) ? true : ((head(tt) === null) ? xaTypStHasOnlyHoP(head(tail(tt))) : null));
}

/**
 * Builds a shadow-proof `__xa_b_*` boolean predicate AST validating non-nullable runtime value `vsym` against `pt`
 * (matching `defun` guards on 61-bit fixnum `i64`, `pvec` invariants, plain subtag-104 tuples/boxed structs/ADTs, and raw `f64`/`i64` structs).
 */
export function xaInlineTypeGuardBase(vsym: unknown, pt: unknown, st0: unknown): unknown {
  if (((pt === null) || al_equal(pt, 0n) || al_equal(pt, "bool"))) {
    return null;
  } else if (al_truthy(xaNormOrDescP(pt))) {
    return xaInlineOrGuard(tail(pt), vsym, st0, null);
  } else if (al_equal(pt, 1n)) {
    return [
      sym("and"),
      [sym("__xa_b_numberp"), vsym],
      [sym("__xa_b_not"), [sym("__xa_b_f64p"), vsym]],
      [sym("__xa_b_>="), vsym, -1152921504606846976n],
      [sym("__xa_b_<="), vsym, 1152921504606846975n]
    ];
  } else if (al_equal(pt, "f64")) {
    return [sym("__xa_b_f64p"), vsym];
  } else if (al_equal(pt, "int")) {
    return [sym("and"), [sym("__xa_b_numberp"), vsym], [sym("__xa_b_not"), [sym("__xa_b_f64p"), vsym]]];
  } else if (al_equal(pt, "num")) {
    return [sym("or"), [sym("__xa_b_numberp"), vsym], [sym("__xa_b_f64p"), vsym]];
  } else if (al_equal(pt, "str")) {
    return [sym("__xa_b_stringp"), vsym];
  } else if (al_equal(pt, "sym")) {
    return [sym("__xa_b_symbolp"), vsym];
  } else if (al_truthy(xaSymLitP(pt))) {
    return xaSymGuardAst(vsym, xaSymLitName(pt));
  } else if (al_equal(pt, "pair")) {
    return [sym("__xa_b_pairp"), vsym];
  } else if (al_equal(pt, "fn")) {
    return [sym("__xa_b_functionp"), vsym];
  } else if (al_equal(pt, "list")) {
    return [sym("or"), [sym("__xa_b_null"), vsym], [sym("__xa_b_pairp"), vsym]];
  } else if (al_equal(pt, "vec")) {
    return [sym("__xa_b_vecp"), vsym];
  } else if (al_equal(pt, "map")) {
    return [sym("__xa_b_mapp"), vsym];
  } else if (al_truthy(xaTypRecCodeP(pt))) {
    return xaRecGuardAst(vsym, pt, sym("inline"), st0);
  } else if (al_equal(pt, "slice")) {
    return [sym("__xa_b_slicep"), vsym];
  } else if (al_equal(pt, "strbuf")) {
    return [sym("__xa_b_strbufp"), vsym];
  } else if (al_equal(pt, "ext-bytes")) {
    return [sym("__xa_b_ext-bytes-p"), vsym];
  } else if (al_equal(pt, "mut-bytes")) {
    return [sym("__xa_b_mut-bytes-p"), vsym];
  } else if (al_equal(pt, "pid")) {
    return [sym("__xa_b_pidp"), vsym];
  } else if (al_equal(pt, "future")) {
    return [sym("__xa_b_futurep"), vsym];
  } else if (al_equal(pt, "i64-vec")) {
    return [sym("__xa_b_i64-vecp"), vsym];
  } else if (al_equal(pt, "f64-vec")) {
    return [sym("__xa_b_f64-vecp"), vsym];
  } else if (al_equal(pt, "f32-vec")) {
    return [sym("__xa_b_f32-vecp"), vsym];
  } else if (al_equal(pt, "i32-vec")) {
    return [sym("__xa_b_i32-vecp"), vsym];
  } else if (al_equal(pt, "u8-vec")) {
    return [sym("__xa_b_u8-vecp"), vsym];
  } else if (al_equal(pt, "pvec")) {
    return [
      sym("and"),
      [sym("__xa_plain_vec_p"), vsym],
      [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vsym], 5n],
      [sym("__xa_b_symbolp"), [sym("__xa_b_vec-ref"), vsym, 0n]],
      [sym("__xa_b_equal"), [sym("__xa_b_str"), [sym("__xa_b_vec-ref"), vsym, 0n]], "__pvec"],
      [
        sym("let"),
        [
          [sym("__xa_pv_c"), [sym("__xa_b_vec-ref"), vsym, 1n]],
          [sym("__xa_pv_s"), [sym("__xa_b_vec-ref"), vsym, 2n]],
          [sym("__xa_pv_r"), [sym("__xa_b_vec-ref"), vsym, 3n]],
          [sym("__xa_pv_t"), [sym("__xa_b_vec-ref"), vsym, 4n]]
        ],
        [
          sym("and"),
          [sym("__xa_b_numberp"), sym("__xa_pv_c")],
          [sym("__xa_b_not"), [sym("__xa_b_f64p"), sym("__xa_pv_c")]],
          [sym("__xa_b_>="), sym("__xa_pv_c"), 0n],
          [sym("__xa_b_<="), sym("__xa_pv_c"), 1152921504606846975n],
          [sym("__xa_b_numberp"), sym("__xa_pv_s")],
          [sym("__xa_b_not"), [sym("__xa_b_f64p"), sym("__xa_pv_s")]],
          [sym("__xa_b_>="), sym("__xa_pv_s"), 5n],
          [sym("__xa_b_<="), sym("__xa_pv_s"), 60n],
          [sym("__xa_b_fx="), [sym("__xa_b_fxmod"), sym("__xa_pv_s"), 5n], 0n],
          [sym("__xa_plain_vec_p"), sym("__xa_pv_t")],
          [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), sym("__xa_pv_t")], 32n],
          [
            sym("or"),
            [sym("__xa_b_null"), sym("__xa_pv_r")],
            [
              sym("and"),
              [sym("__xa_plain_vec_p"), sym("__xa_pv_r")],
              [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), sym("__xa_pv_r")], 32n]
            ]
          ]
        ]
      ]
    ];
  } else if (al_truthy(xaTypIsVecnP(pt))) {
    const k = xaTypVecnKind(pt);
    const n = xaTypVecnLen(pt);
    if (al_equal(k, "vec")) {
      return xaVecnGuardAndLen([sym("__xa_plain_vec_p"), vsym], [sym("__xa_b_vec-len"), vsym], n);
    } else if (al_equal(k, "f64-vec")) {
      return xaVecnGuardAndLen([sym("__xa_b_f64-vecp"), vsym], [sym("__xa_b_f64-vec-len"), vsym], n);
    } else if (al_equal(k, "i64-vec")) {
      return xaVecnGuardAndLen([sym("__xa_b_i64-vecp"), vsym], [sym("__xa_b_i64-vec-len"), vsym], n);
    } else if (al_equal(k, "f32-vec")) {
      return xaVecnGuardAndLen([sym("__xa_b_f32-vecp"), vsym], [sym("__xa_b_f32-vec-len"), vsym], n);
    } else if (al_equal(k, "i32-vec")) {
      return xaVecnGuardAndLen([sym("__xa_b_i32-vecp"), vsym], [sym("__xa_b_i32-vec-len"), vsym], n);
    } else {
      return xaVecnGuardAndLen([sym("__xa_b_u8-vecp"), vsym], [sym("__xa_b_u8-vec-len"), vsym], n);
    }
  } else if (al_truthy(xaTypIsTupP(pt))) {
    const n = xaParseUintStr(al_sub(pt, 4n, al_len(pt)), 0n, 0n);
    return [sym("and"), [sym("__xa_plain_vec_p"), vsym], [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vsym], n]];
  } else if ((stringp(pt) && al_truthy(xaTypIsStructP(pt)) && (!(st0 === null)))) {
    const srec = xaSbGetVal(pt, st0);
    if ((srec === null)) {
      return null;
    } else if ((numberp(head(srec)) && (head(srec) >= 0n))) {
      const sn = al_sub(pt, 7n, al_len(pt));
      const tsym = stringToSymbol(("__struct_" + sn));
      const tm = xaSbGetVal((" ?typmeta:" + sn), st0);
      const ntp = ((tm === null) ? 0n : nth(0n, tm));
      const isf64 = (al_equal(ntp, 0n) ? xaTypAllF64FieldsP(tail(srec)) : null);
      const isi64 = (al_truthy(isf64) ? null : (al_equal(ntp, 0n) ? xaTypAllI64FieldsP(tail(srec)) : null));
      if (al_truthy(isf64)) {
        return [sym("__xa_raw_f64_struct_p"), vsym, head(srec), [sym("quote"), tsym]];
      } else if (al_truthy(isi64)) {
        return [sym("__xa_raw_i64_struct_p"), vsym, head(srec), [sym("quote"), tsym]];
      } else {
        return [
          sym("and"),
          [sym("__xa_plain_vec_p"), vsym],
          [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vsym], (head(srec) + 1n)],
          [sym("__xa_b_eq"), [sym("__xa_b_vec-ref"), vsym, 0n], [sym("quote"), tsym]]
        ];
      }
    } else if ((numberp(head(srec)) && al_equal(head(srec), -1n) && pairp(tail(srec)))) {
      const drec = tail(srec);
      const base = head(drec);
      const nvars = xaListLen(nth(1n, drec));
      return [
        sym("and"),
        [sym("__xa_plain_vec_p"), vsym],
        [sym("__xa_b_>="), [sym("__xa_b_vec-len"), vsym], 1n],
        [
          sym("let"),
          [[sym("__xa_adt_t"), [sym("__xa_b_vec-ref"), vsym, 0n]]],
          [
            sym("and"),
            [sym("__xa_b_numberp"), sym("__xa_adt_t")],
            [sym("__xa_b_not"), [sym("__xa_b_f64p"), sym("__xa_adt_t")]],
            [sym("__xa_b_>="), sym("__xa_adt_t"), base],
            [sym("__xa_b_<"), sym("__xa_adt_t"), (base + nvars)]
          ]
        ]
      ];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Builds a shadow-proof `__xa_b_*` boolean predicate AST validating runtime value `vsym` against normalized type `pt`
 * (including nullable `"opt:..."` / `(opt . union)` wrappers and closed unions without direct self-recursion).
 */
export function xaInlineTypeGuardCore(vsym: unknown, pt: unknown, st0: unknown): unknown {
  if ((stringp(pt) && al_truthy(xaTypIsOptP(pt)))) {
    const ig = xaInlineTypeGuardBase(vsym, xaTypOptInner(pt), st0);
    if ((ig === null)) {
      return null;
    } else {
      return [sym("or"), [sym("__xa_b_null"), vsym], ig];
    }
  } else if ((pairp(pt) && al_eq(head(pt), sym("opt")))) {
    const ig = xaInlineTypeGuardBase(vsym, tail(pt), st0);
    if ((ig === null)) {
      return null;
    } else {
      return [sym("or"), [sym("__xa_b_null"), vsym], ig];
    }
  } else {
    return xaInlineTypeGuardBase(vsym, pt, st0);
  }
}

/**
 * Builds the `(or <m1-guard> <m2-guard> ...)` runtime check of a closed union, or `nil` when any member
 * is unguardable (an unguardable member makes the whole union unconstrained).
 */
export function xaInlineOrGuard(ms: unknown, vsym: unknown, st0: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    if ((acc === null)) {
      return null;
    } else {
      return cons(sym("or"), reverse(acc));
    }
  } else {
    const g = xaInlineTypeGuardCore(vsym, head(ms), st0);
    if ((g === null)) {
      return null;
    } else {
      return xaInlineOrGuard(tail(ms), vsym, st0, cons(g, acc));
    }
  }
}

/**
 * Normalizes a raw surface type inside a `lambda` parameter or return annotation for runtime guard emission
 * (passing `isstypes = t` for `st0` and treating function type parameters in `tpset` as erased `0`).
 */
export function xaInlineNormLamType(rawt: unknown, st0: unknown, tpset: unknown): unknown {
  return xaNormTypeIn(rawt, st0, true, tpset, true);
}

/** Builds a guard statement `(if <pred> nil (__xa_b_error msg))` for `vsym` against `rawt`, or `nil` if unconstrained. */
export function xaInlineTypeGuardStmt(vsym: unknown, rawt: unknown, msg: unknown, st0: unknown, tpset: unknown): unknown {
  const pt = xaInlineNormLamType(rawt, st0, tpset);
  const pred = xaInlineTypeGuardCore(vsym, pt, st0);
  if ((pred === null)) {
    return null;
  } else {
    return [sym("if"), pred, null, [sym("__xa_b_error"), msg]];
  }
}

/** Collects inline runtime parameter guard statements for all typed parameters `(x T)` of a `lambda`. */
export function xaWrapLamParamGuards(rawps: unknown, st0: unknown, tpset: unknown, acc: unknown): unknown {
  if ((rawps === null)) {
    return reverse(acc);
  } else {
    const p = head(rawps);
    if ((pairp(p) && pairp(tail(p)))) {
      const psym = head(p);
      const rawt = nth(1n, p);
      const g = xaInlineTypeGuardStmt(psym, rawt, ("Type error: lambda parameter " + (al_str(psym) + " failed runtime type check")), st0, tpset);
      return xaWrapLamParamGuards(tail(rawps), st0, tpset, ((g === null) ? acc : cons(g, acc)));
    } else {
      return xaWrapLamParamGuards(tail(rawps), st0, tpset, acc);
    }
  }
}

/** Collects temporary symbols and inline runtime return guard statements for `(values T1 ... TN)` lambda return types. */
export function xaWrapLamMvRetLoop(ts: unknown, idx: unknown, st0: unknown, tpset: unknown, syms: unknown, guards: unknown): unknown {
  if ((ts === null)) {
    return cons(reverse(syms), reverse(guards));
  } else {
    const vs = stringToSymbol(("__xa_lr" + al_str(idx)));
    const g = xaInlineTypeGuardStmt(vs, head(ts), ("Type error: lambda return slot " + (al_str(idx) + " failed runtime type check")), st0, tpset);
    return xaWrapLamMvRetLoop(tail(ts), (idx + 1n), st0, tpset, cons(vs, syms), ((g === null) ? guards : cons(g, guards)));
  }
}

/**
 * Maps a normalized single-value lambda return type `pt` to its O(1)-stack `rt_tail_guard` AIR kind
 * (`"any"` for unconstrained/bool/type-param, scalar/built-in kind string, or `nil` for composite guards).
 */
export function xaLamRtTailGuardKind(pt: unknown): unknown {
  if (((pt === null) || al_equal(pt, 0n) || al_equal(pt, "bool"))) {
    return "any";
  } else if (al_equal(pt, 1n)) {
    return "fix";
  } else if (al_equal(pt, "str")) {
    return "string";
  } else if (al_equal(pt, "sym")) {
    return "symbol";
  } else if (al_equal(pt, "fn")) {
    return "closure";
  } else if ((stringp(pt) &&
    al_truthy(xaStrIn(
      pt,
      "f64",
      "pair",
      "list",
      "vec",
      "map",
      "slice",
      "ext-bytes",
      "mut-bytes",
      "pid",
      "future",
      "i64-vec",
      "f64-vec",
      "f32-vec",
      "i32-vec",
      "u8-vec"
    )))) {
    return pt;
  } else {
    return null;
  }
}

/**
 * Wraps a single-value (or 1-slot `(values T)`) lambda return, selecting O(1)-stack AIR `rt_tail_guard`
 * via `(cons gk body)` for `any`/bool/type-param/scalar/built-in types and an inline guard for composite types.
 */
export function xaWrapLamSingleRetGuard(body: unknown, rawt: unknown, st0: unknown, tpset: unknown): unknown {
  const pt = xaInlineNormLamType(rawt, st0, tpset);
  const tgk = xaLamRtTailGuardKind(pt);
  if ((!(tgk === null))) {
    return cons(tgk, body);
  } else {
    const pred = xaInlineTypeGuardCore(sym("__xa_lr"), pt, st0);
    if ((pred === null)) {
      return cons("any", body);
    } else {
      return cons(
        null,
        [
          [
            sym("let"),
            [[sym("__xa_lr"), xaMacMkProgn(body)]],
            [sym("if"), pred, sym("__xa_lr"), [sym("__xa_b_error"), "Runtime type error\n"]]
          ]
        ]
      );
    }
  }
}

/**
 * Wraps a stripped `lambda` body with return-guard metadata (`(cons tail-gk body)`): single-value and
 * 1-slot `(values T)` scalar/any/bool returns use O(1)-stack `rt_tail_guard`; composite single returns and
 * guarded 2+-slot `(values ...)` use inline guards; unguarded 2+-slot `(values ...)` stays unwrapped for TCO.
 */
export function xaWrapLamRetGuard(body: unknown, hasret: unknown, rawret: unknown, st0: unknown, tpset: unknown): unknown {
  if (((hasret === null) || (body === null))) {
    return cons(null, body);
  } else if ((pairp(rawret) &&
    symbolp(head(rawret)) &&
    al_equal(stringDowncase(al_str(head(rawret))), "values") &&
    pairp(tail(rawret)))) {
    const slots = tail(rawret);
    if ((tail(slots) === null)) {
      return xaWrapLamSingleRetGuard(body, head(slots), st0, tpset);
    } else {
      const mvr = xaWrapLamMvRetLoop(slots, 0n, st0, tpset, null, null);
      const syms = head(mvr);
      const guards = tail(mvr);
      if ((guards === null)) {
        return cons(null, body);
      } else {
        return cons(
          null,
          [
            cons(
              sym("mv-let"),
              cons(syms, cons(xaMacMkProgn(body), xaAppendFast(guards, [cons(sym("values"), syms)])))
            )
          ]
        );
      }
    }
  } else {
    return xaWrapLamSingleRetGuard(body, rawret, st0, tpset);
  }
}

/** Explicit-stack list walker helper for `xa-strip-la-eval` removing post-typecheck let/bind/lambda annotations. */
export function xaStripLaList(xs: unknown, kstk: unknown, st0: unknown, tpset: unknown): unknown {
  if ((xs === null)) {
    return xaStripLaCont(null, kstk, st0, tpset);
  } else {
    return xaStripLaEval(head(xs), cons([0n, null, tail(xs)], kstk), st0, tpset);
  }
}

/** Explicit-stack `case` clause walker helper for `xa-strip-la-eval`. */
export function xaStripLaClauses(cls: unknown, kstk: unknown, st0: unknown, tpset: unknown): unknown {
  if ((cls === null)) {
    return xaStripLaCont(null, kstk, st0, tpset);
  } else {
    const cl0 = head(cls);
    return xaStripLaList(tail(cl0), cons([4n, null, tail(cls), head(cl0)], kstk), st0, tpset);
  }
}

/**
 * Strips 3-arg `(__xa_uniq ...)` wrappers, typed `mv-let` binders, and typed `lambda` headers after type checking,
 * injecting shadow-proof `__xa_b_*` runtime parameter/return guards on typed lambdas. A contract's non-copying `!T`
 * rebind of a `cc-borrow` read (xa-cc-borrow-read-p) loses its cast too, so AIR lowering grants the rebound name no
 * in-place ownership of the parameter an `ensures` reads after the body.
 */
export function xaStripLaEval(expr: unknown, kstk: unknown, st0: unknown, tpset: unknown): unknown {
  if ((pairp(expr) === null)) {
    return xaStripLaCont(expr, kstk, st0, tpset);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((symbolp(hd) === null)) {
      return xaStripLaList(expr, kstk, st0, tpset);
    } else {
      const hn = al_str(hd);
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaStripLaCont(expr, kstk, st0, tpset);
      } else if (al_equal(hn, "__xa_uniq")) {
        if ((pairp(tail(args)) === null)) {
          return xaStripLaCont(expr, kstk, st0, tpset);
        } else if (((head(args) === null) || al_truthy(xaCcBorrowReadP(nth(1n, args))))) {
          return xaStripLaEval(nth(1n, args), kstk, st0, tpset);
        } else {
          return xaStripLaEval(nth(1n, args), cons([5n, hd, head(args)], kstk), st0, tpset);
        }
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
        const bnds = head(args);
        const body = tail(args);
        if ((bnds === null)) {
          return xaStripLaList(body, cons([1n, [hd, null]], kstk), st0, tpset);
        } else {
          const b0 = head(bnds);
          return xaStripLaEval(nth(1n, b0), cons([2n, hd, null, tail(bnds), body, head(b0)], kstk), st0, tpset);
        }
      } else if (al_equal(hn, "cond")) {
        if ((args === null)) {
          return xaStripLaCont(expr, kstk, st0, tpset);
        } else {
          return xaStripLaList(head(args), cons([3n, null, tail(args)], cons([1n, [hd]], kstk)), st0, tpset);
        }
      } else if (al_equal(hn, "case")) {
        if ((pairp(args) === null)) {
          return xaStripLaCont(expr, kstk, st0, tpset);
        } else {
          return xaStripLaEval(head(args), cons([6n, hd, tail(args)], kstk), st0, tpset);
        }
      } else if (al_equal(hn, "mv-let")) {
        if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
          return xaStripLaCont(expr, kstk, st0, tpset);
        } else {
          const vnames = xaPureParamNames(head(args), null);
          return xaStripLaEval(nth(1n, args), cons([7n, hd, vnames, tail(tail(args))], kstk), st0, tpset);
        }
      } else if (al_equal(hn, "lambda")) {
        if ((pairp(args) === null)) {
          return xaStripLaCont(expr, kstk, st0, tpset);
        } else {
          const lh = xaParseLambdaHdr(args);
          const rawps = nth(0n, lh);
          const pnames = nth(1n, lh);
          const hasret = nth(2n, lh);
          const rawret = nth(3n, lh);
          const lbody = nth(4n, lh);
          return xaStripLaList(lbody, cons([8n, hd, rawps, pnames, hasret, rawret], kstk), st0, tpset);
        }
      } else if (al_equal(hn, "__xa_setq")) {
        if ((pairp(tail(args)) === null)) {
          return xaStripLaCont(expr, kstk, st0, tpset);
        } else {
          return xaStripLaEval(nth(1n, args), cons([5n, hd, head(args)], kstk), st0, tpset);
        }
      } else {
        return xaStripLaList(args, cons([1n, [hd]], kstk), st0, tpset);
      }
    }
  }
}

/** Continuation step rebuilding rewritten AST forms (including guarded stripped lambdas) for `xa-strip-la-eval`. */
export function xaStripLaCont(val: unknown, kstk: unknown, st0: unknown, tpset: unknown): unknown {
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
        return xaStripLaCont(reverse(ndone), rem, st0, tpset);
      } else {
        return xaStripLaEval(head(todo), cons([0n, ndone, tail(todo)], rem), st0, tpset);
      }
    } else if (al_equal(kind, 1n)) {
      return xaStripLaCont(xaAppendFast(nth(1n, fr), val), rem, st0, tpset);
    } else if (al_equal(kind, 2n)) {
      const hd = nth(1n, fr);
      const ndone = cons([nth(5n, fr), val], nth(2n, fr));
      const btodo = nth(3n, fr);
      const body = nth(4n, fr);
      if ((btodo === null)) {
        return xaStripLaList(body, cons([1n, [hd, reverse(ndone)]], rem), st0, tpset);
      } else {
        const bn = head(btodo);
        return xaStripLaEval(nth(1n, bn), cons([2n, hd, ndone, tail(btodo), body, head(bn)], rem), st0, tpset);
      }
    } else if (al_equal(kind, 3n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaStripLaCont(reverse(ndone), rem, st0, tpset);
      } else {
        return xaStripLaList(head(todo), cons([3n, ndone, tail(todo)], rem), st0, tpset);
      }
    } else if (al_equal(kind, 4n)) {
      const ncl = cons(nth(3n, fr), val);
      const ndone = cons(ncl, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaStripLaCont(reverse(ndone), rem, st0, tpset);
      } else {
        const nxt = head(todo);
        return xaStripLaList(tail(nxt), cons([4n, ndone, tail(todo), head(nxt)], rem), st0, tpset);
      }
    } else if (al_equal(kind, 5n)) {
      return xaStripLaCont([nth(1n, fr), nth(2n, fr), val], rem, st0, tpset);
    } else if (al_equal(kind, 6n)) {
      return xaStripLaClauses(nth(2n, fr), cons([1n, [nth(1n, fr), val]], rem), st0, tpset);
    } else if (al_equal(kind, 7n)) {
      return xaStripLaList(nth(3n, fr), cons([1n, [nth(1n, fr), nth(2n, fr), val]], rem), st0, tpset);
    } else {
      const hd = nth(1n, fr);
      const rawps = nth(2n, fr);
      const pnames = nth(3n, fr);
      const hasret = nth(4n, fr);
      const rawret = nth(5n, fr);
      const rg = xaWrapLamRetGuard(val, hasret, rawret, st0, tpset);
      const retgk = head(rg);
      const b1 = tail(rg);
      const pgs = xaWrapLamParamGuards(rawps, st0, tpset, null);
      const b2 = ((pgs === null) ? b1 : xaAppendFast(pgs, b1));
      const b3 = ((retgk === null) ? b2 : cons([sym("__xa_lam_ret"), retgk], b2));
      return xaStripLaCont(cons(hd, cons(pnames, b3)), rem, st0, tpset);
    }
  }
}

/**
 * Read-only mirror of an AST rewriter's traversal: walks the current item list `xs` of `kind` (0: expressions,
 * 1: checked `let` bindings, 2: `cond` clauses, 3: `case` clauses, 4: a `case` scrutinee then its clauses) and the
 * suspended `(kind . items)` frames in `stk`, dispatching heads as `xa-strip-la-eval` (mode 0) or
 * `xa-ta-rw-expr-eval` (mode 1) does: returns t when the rewrite could rebuild a node differently (a form it rewrites,
 * a shape it normalizes, or a malformed list it rejects).
 */
export function xaRwNeedLoop(kind: unknown, xs: unknown, stk: unknown, mode: unknown): unknown {
  if ((xs === null)) {
    if ((stk === null)) {
      return null;
    } else {
      const fr = head(stk);
      return xaRwNeedLoop(head(fr), tail(fr), tail(stk), mode);
    }
  } else if ((pairp(xs) === null)) {
    return true;
  } else {
    const x = head(xs);
    const rest = tail(xs);
    if (al_equal(kind, 1n)) {
      return xaRwNeedStep(head(tail(x)), 1n, rest, stk, mode);
    } else if (al_equal(kind, 2n)) {
      if ((x === null)) {
        return xaRwNeedLoop(2n, rest, stk, mode);
      } else if (pairp(x)) {
        return xaRwNeedLoop(0n, x, xaRwNeedPush(2n, rest, stk), mode);
      } else {
        return true;
      }
    } else if (al_equal(kind, 3n)) {
      if ((pairp(x) && (xaMpatRichP(head(x)) === null))) {
        return xaRwNeedLoop(0n, tail(x), xaRwNeedPush(3n, rest, stk), mode);
      } else {
        return true;
      }
    } else if (al_equal(kind, 4n)) {
      return xaRwNeedStep(x, 3n, rest, stk, mode);
    } else {
      return xaRwNeedStep(x, 0n, rest, stk, mode);
    }
  }
}

/** Suspends the remaining items `rest` of `kind` on `stk` (an exhausted list needs no frame). */
export function xaRwNeedPush(kind: unknown, rest: unknown, stk: unknown): unknown {
  if ((rest === null)) {
    return stk;
  } else {
    return cons(cons(kind, rest), stk);
  }
}

/** Examines one expression `x` for `xa-rw-need-loop`, then resumes with the remaining items `rest` of `kind`. */
export function xaRwNeedStep(x: unknown, kind: unknown, rest: unknown, stk: unknown, mode: unknown): unknown {
  if ((pairp(x) === null)) {
    return xaRwNeedLoop(kind, rest, stk, mode);
  } else if (al_equal(mode, 0n)) {
    return xaStripLaNeedExpr(x, kind, rest, stk);
  } else {
    return xaTaRwNeedExpr(x, kind, rest, stk);
  }
}

/**
 * Compound-expression step of `xa-rw-need-loop` mode 0, dispatching on the head exactly as `xa-strip-la-eval` does
 * (symbols are interned case-folded, so `case` keys match its name comparisons).
 */
export function xaStripLaNeedExpr(x: unknown, kind: unknown, rest: unknown, stk: unknown): unknown {
  const hd = head(x);
  const args = tail(x);
  if ((symbolp(hd) === null)) {
    return xaRwNeedLoop(0n, x, xaRwNeedPush(kind, rest, stk), 0n);
  } else {
    switch (hd) {
      case sym("quote"):
      {
        return xaRwNeedLoop(kind, rest, stk, 0n);
      }
      case sym("let"):
      case sym("let*"):
      {
        if ((pairp(args) && al_truthy(xaModBndsPairListP(head(args))))) {
          return xaRwNeedLoop(1n, head(args), xaRwNeedPush(0n, tail(args), xaRwNeedPush(kind, rest, stk)), 0n);
        } else {
          return true;
        }
      }
      case sym("cond"):
      {
        if ((args === null)) {
          return xaRwNeedLoop(kind, rest, stk, 0n);
        } else {
          return xaRwNeedLoop(2n, args, xaRwNeedPush(kind, rest, stk), 0n);
        }
      }
      case sym("case"):
      {
        if (pairp(args)) {
          return xaRwNeedLoop(4n, args, xaRwNeedPush(kind, rest, stk), 0n);
        } else {
          return xaRwNeedLoop(kind, rest, stk, 0n);
        }
      }
      case sym("mv-let"):
      {
        if ((pairp(args) && pairp(tail(args)))) {
          return true;
        } else {
          return xaRwNeedLoop(kind, rest, stk, 0n);
        }
      }
      case sym("lambda"):
      {
        if (pairp(args)) {
          return true;
        } else {
          return xaRwNeedLoop(kind, rest, stk, 0n);
        }
      }
      default:
      {
        const hn = al_str(hd);
        if (al_equal(hn, "__xa_vec_lit")) {
          return xaRwNeedLoop(kind, rest, stk, 0n);
        } else if ((al_equal(hn, "__xa_uniq") || al_equal(hn, "__xa_setq"))) {
          if (pairp(tail(args))) {
            return true;
          } else {
            return xaRwNeedLoop(kind, rest, stk, 0n);
          }
        } else {
          return xaRwNeedLoop(0n, args, xaRwNeedPush(kind, rest, stk), 0n);
        }
      }
    }
  }
}

/**
 * Applies `xa-strip-la-list` across all module `defun` bodies so downstream `-O2` and codegen see clean guarded ASTs;
 * a 4-slot record whose body stripping would rebuild unchanged (`xa-rw-need-loop` mode 0) is kept as is.
 */
export function xaStripLaDefuns(names: unknown, funs: unknown, st0: unknown): unknown {
  if ((names === null)) {
    return funs;
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    if (((frec === null) ||
      (nth(3n, frec) === null) ||
      ((tail(tail(tail(tail(frec)))) === null) &&
        (xaRwNeedLoop(0n, nth(3n, frec), null, 0n) === null)))) {
      return xaStripLaDefuns(tail(names), funs, st0);
    } else {
      const fntps = ((st0 === null) ? null : xaSbGetVal((" ?gfntp:" + fn), st0));
      const tpset = ((fntps === null) ? null : xaStrListToAvl(fntps, null));
      const nbody = xaStripLaList(nth(3n, frec), null, st0, tpset);
      const nrec = [nth(0n, frec), nth(1n, frec), nth(2n, frec), nbody];
      return xaStripLaDefuns(tail(names), xaSbPut(fn, nrec, funs), st0);
    }
  }
}

/** Strips typed-let/bind/lambda annotation wrappers from `mod` when `" ?has_let_ann"` is set, emitting lambda runtime guards. */
export function xaStripLetAnnMod(mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const st = ((tt === null) ? null : head(tail(tt)));
  if (((st === null) || (xaSbGetVal(" ?has_let_ann", st) === null))) {
    return mod;
  } else {
    const names = (
      al_truthy(xaSbHasP(" ?let_ann_fns", st))
        ? xaSbGetVal(" ?let_ann_fns", st)
        : xaCmodXcmfunord(mod)
    );
    const nfuns = xaStripLaDefuns(names, xaCmodXcmfuns(mod), st);
    const ntops = (() => {
      const ts = xaCmodXcmtops(mod);
      if (((ts === null) || (xaRwNeedLoop(0n, ts, null, 0n) === null))) {
        return ts;
      } else {
        return xaStripLaList(ts, null, st, null);
      }
    })();
    const v = tail(tail(tail(mod)));
    const mod1 = xaCmodWithV(mod, mapPut(mapPut(v, 0n, nfuns), 4n, ntops));
    const nst = xaSbPut(
      " ?has_let_ann",
      null,
      (al_truthy(xaSbHasP(" ?let_ann_fns", st)) ? mapDel(st, " ?let_ann_fns") : st)
    );
    return xaCmodSetTyptbl(mod1, [head(tt), nst]);
  }
}

/**
 * Explicit-stack validator enforcing `--strict-types` on one raw type expression: rejects explicit `any` and
 * bare unparameterized containers (`vec`, `list`, `map`, `pair`, `pvec`, `fn`, `future`, `tuple`, generic user types).
 */
export function xaStrictCheckRawTypeLoop(stk: unknown, st0: unknown, ctx: unknown, what: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const t0 = head(stk);
    const rem = tail(stk);
    if ((t0 === null)) {
      return xaStrictCheckRawTypeLoop(rem, st0, ctx, what);
    } else if (al_truthy(xaBorTypeP(t0))) {
      return xaStrictCheckRawTypeLoop(cons(xaBorErase(t0), rem), st0, ctx, what);
    } else if ((!(xaEffTokenName(t0) === null))) {
      return xaStrictCheckRawTypeLoop(rem, st0, ctx, what);
    } else if (symbolp(t0)) {
      const raws = stringDowncase(al_str(t0));
      const low = (al_truthy(xaTypeIsUniqueP(t0)) ? xaTypeUniqueBase(t0) : raws);
      if ((al_equal(low, "any") || al_equal(low, "t"))) {
        throw new Error(("Strict type error in " + (ctx + (": explicit '" + (low + ("' is forbidden in " + what))))));
      } else if (al_equal(low, "pid")) {
        throw new Error(("Strict type error in " + (ctx + (": bare pid requires a message type argument (pid M) in " + what))));
      } else if (al_truthy(xaStrIn(low, "vec", "vector", "list", "map", "pair", "pvec", "fn", "function", "future", "tuple"))) {
        throw new Error(("Strict type error in " + (ctx + (": unparameterized container '" + (low + ("' is forbidden in " + what))))));
      } else if (al_truthy((() => {
        const tm = ((st0 === null) ? null : xaSbGetVal((" ?typmeta:" + low), st0));
        return (al_bool((!(tm === null))) && al_bool((nth(0n, tm) > 0n)));
      })())) {
        throw new Error(("Strict type error in " + (ctx + (": unparameterized generic type '" + (low + ("' is forbidden in " + what))))));
      } else {
        return xaStrictCheckRawTypeLoop(rem, st0, ctx, what);
      }
    } else if ((pairp(t0) && symbolp(head(t0)))) {
      const hs = stringDowncase(al_str(head(t0)));
      if (al_equal(hs, "quote")) {
        return xaStrictCheckRawTypeLoop(rem, st0, ctx, what);
      } else if (al_equal(hs, "fn")) {
        const args = tail(t0);
        const fps = (pairp(args) ? head(args) : null);
        const fret = ((pairp(args) && pairp(tail(args))) ? nth(1n, args) : null);
        const s1 = (al_truthy(xaProperListP(fps)) ? xaRevPrepend(fps, rem) : rem);
        return xaStrictCheckRawTypeLoop(cons(fret, s1), st0, ctx, what);
      } else {
        return xaStrictCheckRawTypeLoop((al_truthy(xaProperListP(tail(t0))) ? xaRevPrepend(tail(t0), rem) : cons(tail(t0), rem)), st0, ctx, what);
      }
    } else if (pairp(t0)) {
      return xaStrictCheckRawTypeLoop(cons(head(t0), cons(tail(t0), rem)), st0, ctx, what);
    } else {
      return xaStrictCheckRawTypeLoop(rem, st0, ctx, what);
    }
  }
}

/**
 * Pushes post-expansion `let`/`let*` initializer expressions onto the `--strict-types` body walk stack without
 * rejecting compiler-synthesized `__xa_*` bindings.
 */
export function xaStrictPushLetBnds(bnds: unknown, rem: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return rem;
  } else {
    const b = head(bnds);
    return xaStrictPushLetBnds(tail(bnds), ((pairp(b) && pairp(tail(b))) ? cons(nth(1n, b), rem) : rem));
  }
}

/** Pushes `case` clause bodies (skipping key datums like `quote`) onto the `--strict-types` body walk stack. */
export function xaStrictPushCaseCls(cls: unknown, rem: unknown): unknown {
  if ((pairp(cls) === null)) {
    return rem;
  } else {
    const cl = head(cls);
    return xaStrictPushCaseCls(tail(cls), (pairp(cl) ? xaRevPrepend(tail(cl), rem) : rem));
  }
}

/** Pushes all `cond` clause test and body expressions onto the `--strict-types` body walk stack. */
export function xaStrictPushCondCls(cls: unknown, rem: unknown): unknown {
  if ((pairp(cls) === null)) {
    return rem;
  } else {
    const cl = head(cls);
    return xaStrictPushCondCls(tail(cls), (pairp(cl) ? xaRevPrepend(cl, rem) : rem));
  }
}

/** Validates all inline surface type annotations inside `exprs` (`let`, `lambda`, `mv-let`/`bind`) under `--strict-types`. */
export function xaStrictCheckBodyLoop(stk: unknown, st0: unknown, fn: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((pairp(e) === null)) {
      return xaStrictCheckBodyLoop(rem, st0, fn);
    } else {
      const hd = head(e);
      const args = tail(e);
      if ((symbolp(hd) === null)) {
        return xaStrictCheckBodyLoop(xaRevPrepend(e, rem), st0, fn);
      } else {
        const hn = al_str(hd);
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaStrictCheckBodyLoop(rem, st0, fn);
        } else if ((al_equal(hn, "__xa_uniq") &&
          pairp(tail(args)) &&
          pairp(tail(tail(args))) &&
          pairp(nth(2n, args)) &&
          al_equal(head(nth(2n, args)), sym("quote")) &&
          pairp(tail(nth(2n, args))))) {
          const _ok = xaStrictCheckRawTypeLoop([nth(1n, nth(2n, args))], st0, fn, "let binding");
          return xaStrictCheckBodyLoop(cons(nth(1n, args), rem), st0, fn);
        } else if ((al_equal(hn, "lambda") && pairp(args))) {
          const lh = xaParseLambdaHdr(args);
          const _pk = xaStrictCheckTypedBinders(nth(0n, lh), st0, fn, "lambda parameter");
          const _rk = (
            al_truthy(nth(2n, lh))
              ? xaStrictCheckRawTypeLoop([nth(3n, lh)], st0, fn, "lambda return type")
              : true
          );
          return xaStrictCheckBodyLoop(xaRevPrepend(nth(4n, lh), rem), st0, fn);
        } else if ((al_equal(hn, "mv-let") && pairp(args) && pairp(tail(args)))) {
          const _bk = xaStrictCheckTypedBinders(head(args), st0, fn, "bind variable");
          return xaStrictCheckBodyLoop(cons(nth(1n, args), xaRevPrepend(tail(tail(args)), rem)), st0, fn);
        } else if (((al_equal(hn, "let") || al_equal(hn, "let*")) && pairp(args))) {
          return xaStrictCheckBodyLoop(xaRevPrepend(tail(args), xaStrictPushLetBnds(head(args), rem)), st0, fn);
        } else if ((al_equal(hn, "case") && pairp(args))) {
          return xaStrictCheckBodyLoop(cons(head(args), xaStrictPushCaseCls(tail(args), rem)), st0, fn);
        } else if (al_equal(hn, "cond")) {
          return xaStrictCheckBodyLoop(xaStrictPushCondCls(args, rem), st0, fn);
        } else {
          return xaStrictCheckBodyLoop(xaRevPrepend(args, rem), st0, fn);
        }
      }
    }
  }
}

/**
 * Checks every explicitly typed binder `(x T)` in a `lambda` or `mv-let` binder list under `--strict-types`; the
 * reserved element binder `__xa_re` of a generated element-refinement check is exempt (user code cannot bind it).
 */
export function xaStrictCheckTypedBinders(bs: unknown, st0: unknown, fn: unknown, what: unknown): unknown {
  if ((pairp(bs) === null)) {
    return true;
  } else {
    const b = head(bs);
    if ((pairp(b) && pairp(tail(b)) && (!(al_eq(head(b), sym("__xa_re")))))) {
      const _ok = xaStrictCheckRawTypeLoop([nth(1n, b)], st0, fn, (what + (" " + al_str(head(b)))));
      return xaStrictCheckTypedBinders(tail(bs), st0, fn, what);
    } else {
      return xaStrictCheckTypedBinders(tail(bs), st0, fn, what);
    }
  }
}

/** Checks all parameter annotations of user function `fn` under `--strict-types`. */
export function xaStrictCheckFnParams(fn: unknown, params: unknown, rawps: unknown, st0: unknown): unknown {
  if ((params === null)) {
    return true;
  } else {
    const p = head(params);
    const rt = (pairp(rawps) ? head(rawps) : null);
    if (al_truthy(xaRestMarkerP(p))) {
      return xaStrictCheckFnParams(fn, tail(params), (pairp(rawps) ? tail(rawps) : null), st0);
    } else if ((rt === null)) {
      throw new Error(("Strict type error in " + (fn + (": missing type annotation for parameter " + al_str(p)))));
    } else {
      const _ok = xaStrictCheckRawTypeLoop([rt], st0, fn, ("parameter " + al_str(p)));
      return xaStrictCheckFnParams(fn, tail(params), (pairp(rawps) ? tail(rawps) : null), st0);
    }
  }
}

/** Checks all field type annotations of a user `struct` or `data` variant list under `--strict-types`. */
export function xaStrictCheckFields(fts: unknown, st0: unknown, ctx: unknown): unknown {
  if ((fts === null)) {
    return true;
  } else if (((head(fts) === null) || al_equal(head(fts), 0n))) {
    throw new Error(("Strict type error in " + (ctx + ": missing field type annotation")));
  } else {
    const _ok = xaStrictCheckRawTypeLoop([head(fts)], st0, ctx, "field");
    return xaStrictCheckFields(tail(fts), st0, ctx);
  }
}

/** Checks every variant of a user `data` declaration under `--strict-types`. */
export function xaStrictCheckDataVars(vars: unknown, st0: unknown, ctx: unknown): unknown {
  if ((vars === null)) {
    return true;
  } else {
    const v = head(vars);
    const _ok = (pairp(v) ? xaStrictCheckFields(tail(v), st0, ctx) : true);
    return xaStrictCheckDataVars(tail(vars), st0, ctx);
  }
}

/**
 * Checks all user `struct` and `data` definitions recorded under `" ?user_types"` for `--strict-types` (the
 * compiler's metadata-only dyn structs, whose internal receiver slot is unnameable, are exempt).
 */
export function xaStrictCheckUserTypes(names: unknown, st0: unknown): unknown {
  if ((names === null)) {
    return true;
  } else {
    const nm = head(names);
    const tm = xaSbGetVal((" ?typmeta:" + nm), st0);
    if (((tm === null) || al_truthy(xaTrdynNameP(nm)))) {
      return xaStrictCheckUserTypes(tail(names), st0);
    } else {
      const _ok = (
        al_truthy(nth(3n, tm))
          ? xaStrictCheckDataVars(nth(2n, tm), st0, ("data " + nm))
          : xaStrictCheckFields(nth(2n, tm), st0, ("struct " + nm))
      );
      return xaStrictCheckUserTypes(tail(names), st0);
    }
  }
}

/** Checks all user `(type Name ...)` alias targets recorded under `" ?user_taliases"` for `--strict-types`. */
export function xaStrictCheckUserTaliases(aliases: unknown, st0: unknown): unknown {
  if ((aliases === null)) {
    return true;
  } else {
    const al = head(aliases);
    const _ok = xaStrictCheckRawTypeLoop([tail(al)], st0, ("type " + head(al)), "alias target");
    return xaStrictCheckUserTaliases(tail(aliases), st0);
  }
}

/** Checks all non-stdlib, non-generated user `def`/`def-` declarations in `mod` under `--strict-types`. */
export function xaStrictCheckDefuns(names: unknown, funs: unknown, st0: unknown): unknown {
  if ((names === null)) {
    return true;
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    const skip = (
      al_bool((frec === null)) ||
      (
        al_bool((nth(3n, frec) === null)) ||
        (
          (al_bool((al_len(fn) >= 5n)) && al_equal(al_sub(fn, 0n, 5n), "__xa_")) ||
          (
            al_bool((!(xaSbGetVal((" ?std_fn:" + fn), st0) === null))) ||
            al_bool((!(xaSbGetVal((" ?genfn:" + fn), st0) === null)))
          )
        )
      )
    );
    if (al_truthy(skip)) {
      return xaStrictCheckDefuns(tail(names), funs, st0);
    } else {
      const params = nth(2n, frec);
      const body = nth(3n, frec);
      const ghit = xaSbGetVal((" ?gfn:" + fn), st0);
      const rawps = ((ghit === null) ? null : head(ghit));
      const rawret = ((ghit === null) ? null : tail(ghit));
      const _pk = xaStrictCheckFnParams(fn, params, rawps, st0);
      const _rk = (
        (rawret === null)
          ? (() => { throw new Error(("Strict type error in " + (fn + ": missing return type annotation"))); })()
          : xaStrictCheckRawTypeLoop([rawret], st0, fn, "return type")
      );
      const _bk = xaStrictCheckBodyLoop(body, st0, fn);
      return xaStrictCheckDefuns(tail(names), funs, st0);
    }
  }
}

/**
 * Top-level `--strict-types` structural verifier enforcing explicit parameter/return/field types and forbidding
 * `any` and bare unparameterized container types across user declarations and bodies.
 */
export function xaStrictCheckMod(mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const st0 = ((tt === null) ? null : head(tail(tt)));
  const _ut = xaStrictCheckUserTypes(((st0 === null) ? null : xaSbGetVal(" ?user_types", st0)), st0);
  const _ua = xaStrictCheckUserTaliases(((st0 === null) ? null : xaSbGetVal(" ?user_taliases", st0)), st0);
  const _ud = xaStrictCheckDefuns(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), st0);
  const tops = xaCmodXcmtops(mod);
  if ((tops === null)) {
    return true;
  } else {
    return xaStrictCheckBodyLoop(tops, st0, "<top-level>");
  }
}

/**
 * Validation-only gradual/generic check for dropped dead functions: infers return types across `mod`'s reachable
 * closure (`names`), then checks only `chk-names` (`dead`), skipping unused AST annotation-strip/f64abi materialization.
 */
export function xaInferTypesModChkSubset(mod: unknown, chkNames: unknown): unknown {
  const _cf = xaCheckStrictNotcConflict(mod);
  const strictP = xaCmodStrictTypesP(mod);
  const tt0 = xaCmodTyptbl(mod);
  const hasexp = (al_truthy(strictP) ? strictP : al_bool((!al_truthy(xaTypTableEmptyP(tt0)))));
  const st0pre = ((tt0 === null) ? null : head(tail(tt0)));
  const untyped_ho = (
    (hasexp === null)
      ? (
        (!(st0pre === null))
          ? (
            al_truthy(xaSbHasP(" ?has_ho_strong", st0pre))
              ? (
                al_bool((xaCmodSandboxP(mod) === null)) &&
                al_bool((xaSbHasP(" ?o2_transformed", st0pre) === null))
              )
              : null
          )
          : null
      )
      : null
  );
  if (((hasexp === null) &&
    (untyped_ho === null) &&
    (xaCmodO2P(mod) === null) &&
    (xaNteNeededP(st0pre) === null))) {
    return true;
  } else {
    const ft0 = ((tt0 === null) ? null : head(tt0));
    const st0 = ((tt0 === null) ? null : head(tail(tt0)));
    const names = xaCmodXcmfunord(mod);
    const funs = xaCmodXcmfuns(mod);
    const synced = xaTypSyncFixLoop(names, funs, ft0, xaCmodXcmfixparams(mod));
    const ft0s = head(synced);
    const notc = al_bool((!(xaNthSafe(6n, xaCmodCflags(mod)) === null)));
    const _sck = (
      (al_truthy(strictP) &&
        (notc === null) &&
        ((st0 === null) || (xaSbHasP(" ?o2_transformed", st0) === null)))
        ? xaStrictCheckMod(mod)
        : true
    );
    const runGtyp = (
      (notc === null)
        ? (
          al_truthy(untyped_ho)
            ? untyped_ho
            : (
              al_truthy(hasexp)
                ? (
                  al_truthy((
                    al_truthy(strictP)
                      ? strictP
                      : al_or(
                        xaSbHasP(" ?has_gen", st0),
                        () => al_or(
                          xaSbHasP(" ?has_ho", st0),
                          () => al_or(
                            xaSbHasP(" ?has_ho_strong", st0),
                            () => (al_truthy(xaNteNeededP(st0)) ? al_bool((xaSbHasP(" ?nt_erased", st0) === null)) : null)
                          )
                        )
                      )
                  ))
                    ? (al_bool((st0 === null)) || al_bool((xaSbHasP(" ?o2_transformed", st0) === null)))
                    : null
                )
                : null
            )
        )
        : null
    );
    const ut0 = xaCmodUtbl(mod);
    const msets = (al_truthy(notc) ? new Map() : (((!(ut0 === null)) && al_truthy(xaSbHasP(" ?saw_setq_scan", ut0))) ? (() => {
      const sfns = xaSbGetVal(" ?setq_fns", ut0);
      if ((sfns === null)) {
        return new Map();
      } else {
        return xaTypBuildMsets(sfns, funs, new Map());
      }
    })() : xaTypBuildMsets(names, funs, new Map())));
    const ft1 = (al_truthy(notc) ? ft0s : xaTypInferRound(names, funs, ft0s, st0, msets));
    const ft2 = ((al_truthy(notc) || al_eq(ft1, ft0s)) ? ft1 : xaTypInferRound(names, funs, ft1, st0, msets));
    const ftc0 = (
      (al_truthy(notc) || al_eq(ft0s, ft0))
        ? ft2
        : (() => {
          const fc1 = xaTypInferRound(names, funs, ft0, st0, msets);
          if (al_eq(fc1, ft0)) {
            return fc1;
          } else {
            return xaTypInferRound(names, funs, fc1, st0, msets);
          }
        })()
    );
    const ftc = (al_truthy(notc) ? ft2 : xaXifMergeExtft(ftc0, st0));
    const stg0 = (
      al_truthy(runGtyp)
        ? (() => {
          const s1 = xaSbPut(" ?xfglobs", xaCmodXcmglobs(mod), st0);
          if (al_truthy(strictP)) {
            return xaSbPut(" ?strict_tc", true, s1);
          } else {
            return s1;
          }
        })()
        : st0
    );
    if ((al_truthy(hasexp) && (notc === null))) {
      if (al_truthy(xaTypChkDefunsPar(chkNames, funs, ftc, st0, msets, xaCmodSandboxP(mod)))) {
        if (al_truthy(runGtyp)) {
          return xaGtypCheckModLimSub(names, chkNames, funs, null, ftc, stg0, msets, xaGtypWorkLim(mod));
        } else {
          return true;
        }
      } else {
        return null;
      }
    } else if (al_truthy(runGtyp)) {
      return xaGtypCheckModLimSub(names, chkNames, funs, null, ftc, stg0, msets, xaGtypWorkLim(mod));
    } else {
      return true;
    }
  }
}

/**
 * Core gradual/generic type inference and checking pass with optional type-check and `$f64` ABI gates,
 * enforcing `--strict-types`, syncing fixparams, stripping let/bind/lambda annotations, and honoring `--no-typecheck`.
 */
export function xaInferTypesModOpts(mod: unknown, doChk: unknown, doF64abi: unknown): unknown {
  return head(xaInferTypesModCore(mod, doChk, doF64abi, null));
}

/**
 * Runs the generic checker now, or with `defer` returns it as a deferred `(gtyp names funs tops ft2 st0 msets wlim)`
 * check: the checker only validates (it returns `t` or raises), so its verdict never changes the typed module. The
 * check keeps the pre-strip `funs`/`tops`, so `xa-strip-let-ann-mod` never changes what it sees. A sandbox work budget
 * (`wlim`) always checks inline.
 */
export function xaTypGtypRunOrDefer(defer: unknown, names: unknown, funs: unknown, tops: unknown, ft2: unknown, st0: unknown, msets: unknown, wlim: unknown): unknown {
  if ((al_truthy(defer) && (wlim === null))) {
    return cons(true, [sym("gtyp"), names, funs, tops, ft2, st0, msets, wlim]);
  } else {
    return cons(xaGtypCheckModLim(names, funs, tops, ft2, st0, msets, wlim), null);
  }
}

/**
 * `xa-infer-types-mod-opts` returning `(module . deferred-check)`: with `defer`, the generic checker is handed back as
 * a `(gtyp ...)` check (see `xa-typ-gtyp-run-or-defer`) for the caller to run, else the check slot is `nil`. A deferred
 * check has not run when the annotation strip raises, so a deferring caller must fall back to the canonical order.
 */
export function xaInferTypesModCore(mod: unknown, doChk: unknown, doF64abi: unknown, defer: unknown): unknown {
  const _cf = xaCheckStrictNotcConflict(mod);
  const strictP = xaCmodStrictTypesP(mod);
  const tt0 = xaCmodTyptbl(mod);
  const hasexp = (al_truthy(strictP) ? strictP : al_bool((!al_truthy(xaTypTableEmptyP(tt0)))));
  const st0pre = ((tt0 === null) ? null : head(tail(tt0)));
  const untyped_ho = (
    (hasexp === null)
      ? (
        (!(st0pre === null))
          ? (
            al_truthy(xaSbHasP(" ?has_ho_strong", st0pre))
              ? (
                al_bool((xaCmodSandboxP(mod) === null)) &&
                al_bool((xaSbHasP(" ?o2_transformed", st0pre) === null))
              )
              : null
          )
          : null
      )
      : null
  );
  const fixp0 = xaCmodXcmfixparams(mod);
  if (((hasexp === null) &&
    (untyped_ho === null) &&
    (xaCmodO2P(mod) === null) &&
    (xaNteNeededP(st0pre) === null))) {
    if ((fixp0 === null)) {
      return cons(mod, null);
    } else {
      const names = xaCmodXcmfunord(mod);
      const funs = xaCmodXcmfuns(mod);
      const synced = xaTypSyncFixLoop(names, funs, null, fixp0);
      const v = tail(tail(tail(mod)));
      const mod1 = xaCmodWithV(mod, mapPut(v, 17n, tail(synced)));
      return cons(xaCmodSetTyptbl(mod1, [head(synced), null]), null);
    }
  } else {
    const ft0 = ((tt0 === null) ? null : head(tt0));
    const st0 = ((tt0 === null) ? null : head(tail(tt0)));
    const names = xaCmodXcmfunord(mod);
    const funs = xaCmodXcmfuns(mod);
    const synced = xaTypSyncFixLoop(names, funs, ft0, fixp0);
    const ft0s = head(synced);
    const notc = al_bool((!(xaNthSafe(6n, xaCmodCflags(mod)) === null)));
    const _sck = (
      (al_truthy(doChk) &&
        al_truthy(strictP) &&
        (notc === null) &&
        ((st0 === null) || (xaSbHasP(" ?o2_transformed", st0) === null)))
        ? xaStrictCheckMod(mod)
        : true
    );
    const runGtyp = (
      al_truthy(doChk)
        ? (
          (notc === null)
            ? (
              al_truthy(untyped_ho)
                ? untyped_ho
                : (
                  al_truthy(hasexp)
                    ? (
                      al_truthy((
                        al_truthy(strictP)
                          ? strictP
                          : al_or(
                            xaSbHasP(" ?has_gen", st0),
                            () => al_or(
                              xaSbHasP(" ?has_ho", st0),
                              () => al_or(
                                xaSbHasP(" ?has_ho_strong", st0),
                                () => (al_truthy(xaNteNeededP(st0)) ? al_bool((xaSbHasP(" ?nt_erased", st0) === null)) : null)
                              )
                            )
                          )
                      ))
                        ? (al_bool((st0 === null)) || al_bool((xaSbHasP(" ?o2_transformed", st0) === null)))
                        : null
                    )
                    : null
                )
            )
            : null
        )
        : null
    );
    const ut0 = xaCmodUtbl(mod);
    const msets = (al_truthy(notc) ? new Map() : (((!(ut0 === null)) && al_truthy(xaSbHasP(" ?saw_setq_scan", ut0))) ? (() => {
      const sfns = xaSbGetVal(" ?setq_fns", ut0);
      if ((sfns === null)) {
        return new Map();
      } else {
        return xaTypBuildMsets(sfns, funs, new Map());
      }
    })() : xaTypBuildMsets(names, funs, new Map())));
    const ft1 = (al_truthy(notc) ? ft0s : xaTypInferRound(names, funs, ft0s, st0, msets));
    const ft2 = ((al_truthy(notc) || al_eq(ft1, ft0s)) ? ft1 : xaTypInferRound(names, funs, ft1, st0, msets));
    const ftc0 = (
      (al_truthy(notc) || (doChk === null) || al_eq(ft0s, ft0))
        ? ft2
        : (() => {
          const fc1 = xaTypInferRound(names, funs, ft0, st0, msets);
          if (al_eq(fc1, ft0)) {
            return fc1;
          } else {
            return xaTypInferRound(names, funs, fc1, st0, msets);
          }
        })()
    );
    const ftc = ((al_truthy(notc) || (doChk === null)) ? ft2 : xaXifMergeExtft(ftc0, st0));
    const stg0 = (
      al_truthy(runGtyp)
        ? (() => {
          const s1 = xaSbPut(" ?xfglobs", xaCmodXcmglobs(mod), st0);
          if (al_truthy(strictP)) {
            return xaSbPut(" ?strict_tc", true, s1);
          } else {
            return s1;
          }
        })()
        : st0
    );
    const okc = ((al_truthy(doChk) && al_truthy(hasexp) && (notc === null)) ? (
      al_truthy(xaTypChkDefunsPar(names, funs, ftc, st0, msets, xaCmodSandboxP(mod)))
        ? (() => {
          const tops = xaCmodXcmtops(mod);
          const oktop = (
            (tops === null)
              ? true
              : (() => {
                const tmset = xaTypScanMsetLoop(tops, null);
                return xaTypChkLoop(xaTypChkPushAll0(tops, null, null), ["<top>", ftc, st0, tmset, null, funs]);
              })()
          );
          if ((al_truthy(oktop) && al_truthy(runGtyp))) {
            return xaTypGtypRunOrDefer(defer, names, funs, tops, ftc, stg0, msets, xaGtypWorkLim(mod));
          } else {
            return cons(oktop, null);
          }
        })()
        : cons(null, null)
    ) : (al_truthy(runGtyp) ? xaTypGtypRunOrDefer(defer, names, funs, xaCmodXcmtops(mod), ftc, stg0, msets, xaGtypWorkLim(mod)) : cons(true, null)));
    if (al_truthy(head(okc))) {
      const v = tail(tail(tail(mod)));
      const mod1 = xaCmodWithV(mod, mapPut(v, 17n, tail(synced)));
      const mod2 = (
        (al_truthy(xaNteNeededP(st0)) && (xaSbHasP(" ?nt_erased", st0) === null))
          ? xaNteFinish(xaNteCmodWith(mod1, ft2, st0))
          : xaCmodSetTyptbl(mod1, [ft2, st0])
      );
      const mod3 = xaStripLetAnnMod(mod2);
      return cons(
        xaNteAssertDone(((al_truthy(doF64abi) && (notc === null)) ? xaO2AttachF64abi(mod3) : mod3)),
        tail(okc)
      );
    } else {
      return cons(mod, null);
    }
  }
}

/**
 * Top-level gradual/generic type inference and checking pass syncing fixparams, running 2 infer rounds,
 * checking, and attaching `$f64` ABI.
 */
export function xaInferTypesMod(mod: unknown): unknown {
  return xaInferTypesModOpts(mod, true, true);
}

/**
 * Extern (sibling-module) function types recorded by the linker interface live
 * under " ?extft" in the struct table. They only feed the static type check (so
 * cross-module calls are checked like whole-program builds); they never enter
 * the fn-type table that drives code generation / calling conventions.
 * Merges sibling-module `" ?extft"` function signatures into a temporary checker `ft` map without
 * overwriting local defs.
 */
export function xaXifMergeExtftLoop(es: unknown, ft: unknown): unknown {
  if ((es === null)) {
    return ft;
  } else {
    const e = head(es);
    return xaXifMergeExtftLoop(tail(es), ((xaSbGet(head(e), ft) === null) ? xaSbPut(head(e), tail(e), ft) : ft));
  }
}

/**
 * Augments the static checker's `ft` map with cross-module extern signatures from `" ?extft"` while keeping
 * codegen `ftypes` clean.
 */
export function xaXifMergeExtft(ft: unknown, st: unknown): unknown {
  const h = xaSbGet(" ?extft", st);
  if ((h === null)) {
    return ft;
  } else {
    return xaXifMergeExtftLoop(tail(h), ft);
  }
}

/** Runs postorder return inference and bottom-flag discovery across `names`, then body-checks `chk-names` (subset or all). */
export function xaGtypCheckModLimSub(names: unknown, chkNames: unknown, funs: unknown, tops: unknown, ft2: unknown, st0: unknown, msets: unknown, wlim: unknown): unknown {
  const hasGen = xaSbHasP(" ?has_gen", st0);
  const st1 = ((st0 === null) ? new Map() : st0);
  const keys = mapKeys(st1);
  const ix = xaGtypIndexAll(keys, st1, new Map(), new Map(), new Map(), null, null);
  const gidx0 = nth(0n, ix);
  const tpidx0 = nth(1n, ix);
  const efidx0 = nth(2n, ix);
  const hasUstd = nth(3n, ix);
  const hasSd = nth(4n, ix);
  const gidx = ((al_truthy(hasGen) && (al_len(gidx0) > 0n)) ? gidx0 : null);
  const tpidx = ((al_truthy(hasGen) && (al_len(tpidx0) > 0n)) ? tpidx0 : null);
  const efidx = ((al_truthy(hasGen) && (al_len(efidx0) > 0n)) ? efidx0 : null);
  const alltp = ((gidx === null) ? null : xaSbGetVal(" ?all_tparams", st1));
  const midx = (
    (gidx === null)
      ? null
      : xaGtypBuildMono(mapKeys(gidx), gidx, tpidx, efidx, alltp, st1, new Map())
  );
  const fnidx = ((ft2 === null) ? null : xaGtypBuildFt2Norm(mapKeys(ft2), ft2, gidx, hasGen, st1, new Map()));
  const st0a = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(st1, " ?gfn-index", gidx), " ?gfntp-index", tpidx), " ?gfneff-index", efidx), " ?gfn-mono", midx), " ?ft2-norm", fnidx), " ?has-user-std", hasUstd), " ?has-struct-data", hasSd);
  const st0b = xaGtypWithNtNoms(
    keys,
    (
      al_truthy(hasGen)
        ? xaGtypWithFnNoms(
          keys,
          xaGtypWithPidNoms(
            keys,
            xaGtypWithClaimNoms(keys, xaGtypWithTvarNoms(keys, mapPut(st0a, " ?gtyp-msets", msets)))
          )
        )
        : st0a
    )
  );
  const evtbl = (al_truthy(hasGen) ? xaGtypEffvarTbl(keys, st0b) : null);
  const st0_2 = ((evtbl === null) ? st0b : mapPut(st0b, " ?effcov", evtbl));
  const eligible = xaGtypInferNames(names, funs, st0_2, hasGen, null);
  const c1 = (al_truthy(hasGen) ? xaGtypFlagCands(names, funs, st0_2, null, true, null) : null);
  const f1 = (
    (c1 === null)
      ? cons(null, 1n)
      : xaGtypFlagsFix(c1, funs, ft2, st0_2, msets, xaGtypFlagsSeed(c1, null), 0n, wlim, 1n)
  );
  const r3 = (
    (eligible === null)
      ? f1
      : xaGtypInferMod(names, eligible, funs, ft2, st0_2, hasGen, msets, wlim, f1)
  );
  const gr3 = head(r3);
  const w3 = xaGtypChkDefuns(chkNames, funs, ft2, st0_2, hasGen, msets, gr3, wlim, tail(r3));
  if ((tops === null)) {
    return true;
  } else {
    const tmset = xaTypScanMsetLoop(tops, null);
    const tstate = xaGtypMakeState("<top>", funs, ft2, st0_2, tmset, gr3, null, null, wlim);
    const tdyn = xaGtypChkLoop(xaGtypChkPushSeq(tops, cons(null, null), null, null), tstate, xaGtypWithFn("<top>", xaGtypInitDyn(st0_2, wlim, w3)));
    const _dr = xaGtypEffTpDrain(tstate, tdyn);
    return true;
  }
}

