// [Alien pure view (ts) | 160 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Finalize a lowered expression value for the current tail/multi-value context and invoke the
 * continuation machine.
 */
export function xaAirLReturn(vres: unknown, inTail: unknown, wantMv: unknown, kstk: unknown, st: unknown): unknown {
  const fr = xaAirLFinishVal(vres, inTail, wantMv, st);
  return xaAirLCont(head(fr), kstk, tail(fr));
}

/** Emit a `jump` to a control-flow join block, attaching `catch-result-count` when joining multi-value results. */
export function xaAirLJumpResult(jblk: unknown, vals: unknown, vres: unknown, wantMv: unknown, st: unknown): unknown {
  const jump = xaAirLJumpTerm(jblk, vals, st);
  if ((wantMv <= 1n)) {
    return jump;
  } else {
    return xaAirMkTerm("jump", xaAirTermArgs(jump), null, [["catch-result-count", xaAirLResultCount(vres)]]);
  }
}

/**
 * Open a control-flow join block with fresh result parameters (plus mutable threads) and continue with
 * its merged value(s).
 */
export function xaAirLOpenJoinReturn(jblk: unknown, wantMv: unknown, inTail: unknown, rem: unknown, st: unknown): unknown {
  const vr = xaAirLFreshValsLoop("mr_", wantMv, st, null);
  const pnames = head(vr);
  const jparams = xaAirLParamsAddNilFacts(xaAirLMkDstSpecs(pnames, null), null);
  const st1 = xaAirLOpenBlkMut(jblk, jparams, null, tail(vr));
  return xaAirLReturn(((wantMv === 1n) ? [sym("ok"), head(pnames)] : [sym("mv"), pnames, null, ["join", jblk]]), inTail, wantMv, rem, st1);
}

/**
 * Normalize an `(ok v)` or `(mv vs ...)` result to an exact list of `want-n` SSA variables, padding with
 * `nil` or truncating.
 */
export function xaAirLResToVars(vres: unknown, wantN: unknown, st: unknown): unknown {
  const vs = (al_eq(head(vres), sym("ok")) ? [nth(1n, vres)] : nth(1n, vres));
  const n = xaListLen(vs);
  if ((n === wantN)) {
    return cons(vs, st);
  } else if ((n < wantN)) {
    return xaAirLPadValsLoop(vs, wantN, st, null);
  } else {
    return cons(xaAirLTakeN(vs, wantN, null), st);
  }
}

/**
 * Check whether indirect closure calls may be marked `pure`: the per-function declared caps lack `!dyn`
 * (bit 256) AND either the module-wide pure-clo flag is set or the capability checker already verified
 * this module (pureclop = `'caps-verified`), so per-function declared caps are authoritative.
 */
export function xaAirLPureCloOkP(st: unknown): unknown {
  return (al_bool((!(xaAirLStPureclop(st) === null))) && al_bool(((xaAirLStFncaps(st) & 256n) === 0n)));
}

/** Return `((pure t))` when closure calls are statically known pure, otherwise `nil`. */
export function xaAirLCloCallAttrs(st: unknown): unknown {
  if (al_truthy(xaAirLPureCloOkP(st))) {
    return [["pure", true]];
  } else {
    return null;
  }
}

/** Recognize a `case` catch-all clause key (`t` or `else`). */
export function xaAirLIsCaseDefaultP(hd: unknown): unknown {
  return (al_eq(hd, true) || (symbolp(hd) && al_equal(symbolToString(hd), "else")));
}

/** Recognize an unshadowed `cond` default clause test (`t`, `else`, or `otherwise`). */
export function xaAirLIsCondDefaultP(tst: unknown, env: unknown, fnSigs: unknown): unknown {
  return al_or(
    (al_eq(tst, true) ? xaAirLKwFreeP("t", env, fnSigs) : null),
    () => al_or(
      (
        symbolp(tst)
          ? (al_equal(symbolToString(tst), "else") ? xaAirLKwFreeP("else", env, fnSigs) : null)
          : null
      ),
      () => (
        symbolp(tst)
          ? (al_equal(symbolToString(tst), "otherwise") ? xaAirLKwFreeP("otherwise", env, fnSigs) : null)
          : null
      )
    )
  );
}

/**
 * Emit `n` nested `h.arena.exit` instructions along a local `return-val` exit, promoting surviving
 * result values out of each arena.
 */
export function xaAirLUnwindArenasLoop(n: unknown, vars: unknown, st: unknown): unknown {
  if ((n <= 0n)) {
    return cons(vars, st);
  } else if ((vars === null)) {
    const nr = xaAirLEmitNil(st);
    const er = xaAirLEmit1("ev", "val", "h.arena.exit", [[sym("var"), head(nr)]], tail(nr));
    return xaAirLUnwindArenasLoop(al_wrap((n - 1n)), null, tail(er));
  } else {
    const er = xaAirLEmitMv("ev", xaListLen(vars), "h.arena.exit", xaAirLMapVars(vars, null), null, st);
    return xaAirLUnwindArenasLoop(al_wrap((n - 1n)), head(er), tail(er));
  }
}

/**
 * Lower a sequential expression list (`progn`/body), discarding non-final results and forwarding tail/MV
 * context to the last form.
 */
export function xaAirLEvalSeq(exprs: unknown, env: unknown, inTail: unknown, wantMv: unknown, kstk: unknown, st: unknown): unknown {
  if ((exprs === null)) {
    const nr = xaAirLEmitNil(st);
    return xaAirLReturn([sym("ok"), head(nr)], inTail, wantMv, kstk, tail(nr));
  } else if ((tail(exprs) === null)) {
    return xaAirLEval(head(exprs), env, inTail, wantMv, kstk, st);
  } else {
    return xaAirLEval(
      head(exprs),
      env,
      null,
      1n,
      cons([sym("seq"), tail(exprs), env, inTail, wantMv], kstk),
      st
    );
  }
}

/**
 * Check whether `args` of an `and` condition is the exact shadow-proof 61-bit fixnum guard pattern
 * `((__xa_b_numberp x) (__xa_b_not (__xa_b_f64p x)) (__xa_b_>= x -2^60) (__xa_b_<= x 2^60-1))`, returning `x` or nil.
 */
export function xaAirLCondFixnumAndSym(args: unknown): unknown {
  if ((!(xaListLen(args) === 4n))) {
    return null;
  } else {
    const c0 = nth(0n, args);
    if ((!(pairp(c0) &&
      al_truthy(xaAirProperListP(c0)) &&
      (xaListLen(c0) === 2n) &&
      al_truthy(xaAirLSymEq(head(c0), "__xa_b_numberp")) &&
      symbolp(nth(1n, c0)) &&
      (!(nth(1n, c0) === null)) &&
      (!(al_eq(nth(1n, c0), true)))))) {
      return null;
    } else {
      const vs = nth(1n, c0);
      const cNf = nth(1n, args);
      const cLo = nth(2n, args);
      const cHi = nth(3n, args);
      if ((pairp(cNf) &&
        al_truthy(xaAirProperListP(cNf)) &&
        (xaListLen(cNf) === 2n) &&
        al_truthy(xaAirLSymEq(head(cNf), "__xa_b_not")) &&
        al_truthy((() => {
          const nf1 = nth(1n, cNf);
          return (
            pairp(nf1)
              ? (
                al_truthy(xaAirProperListP(nf1))
                  ? (
                    (xaListLen(nf1) === 2n)
                      ? (al_truthy(xaAirLSymEq(head(nf1), "__xa_b_f64p")) ? al_eq(nth(1n, nf1), vs) : null)
                      : null
                  )
                  : null
              )
              : null
          );
        })()) &&
        pairp(cLo) &&
        al_truthy(xaAirProperListP(cLo)) &&
        (xaListLen(cLo) === 3n) &&
        al_truthy(xaAirLSymEq(head(cLo), "__xa_b_>=")) &&
        al_eq(nth(1n, cLo), vs) &&
        al_equal(nth(2n, cLo), -1152921504606846976n) &&
        pairp(cHi) &&
        al_truthy(xaAirProperListP(cHi)) &&
        (xaListLen(cHi) === 3n) &&
        al_truthy(xaAirLSymEq(head(cHi), "__xa_b_<=")) &&
        al_eq(nth(1n, cHi), vs) &&
        al_equal(nth(2n, cHi), 1152921504606846975n))) {
        return vs;
      } else {
        return null;
      }
    }
  }
}

/** Return the immutable lexical variable name of symbol expression `e` when `allow` is true, else nil. */
export function xaAirLCondRefSym(allow: unknown, e: unknown, env: unknown): unknown {
  if ((al_truthy(allow) && symbolp(e) && (!(e === null)) && (!(al_eq(e, true))))) {
    const sn = symbolToString(e);
    const vh = xaSbGetVal(sn, env);
    if (stringp(vh)) {
      return sn;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Return the proven non-nil refinement kind of an elided `opt:<inner>` parameter named by symbol `e`, else nil. */
export function xaAirLKnownOptKind(e: unknown, env: unknown, st: unknown): unknown {
  const fb = xaAirLStFbip(st);
  if (((!pairp(fb)) ||
    (!pairp(tail(fb))) ||
    (!pairp(tail(tail(fb)))) ||
    (!symbolp(e)) ||
    (e === null) ||
    al_eq(e, true))) {
    return null;
  } else {
    const km = nth(2n, fb);
    const vh = xaSbGetVal(symbolToString(e), env);
    const hit = ((stringp(vh) && (!(km === null))) ? xaSbGetVal(vh, km) : null);
    if ((pairp(hit) && al_eq(head(hit), sym("opt")))) {
      return tail(hit);
    } else {
      return null;
    }
  }
}

/** Lower a boolean condition directly into control-flow branches; under `-g` at the condition's own source line. */
export function xaAirLEvalCond(test: unknown, env: unknown, trueBlk: unknown, falseBlk: unknown, allowT: unknown, allowF: unknown, kstk: unknown, st: unknown): unknown {
  if ((xaAirLStDbg(st) === null)) {
    return xaAirLEvalCondAt(test, env, trueBlk, falseBlk, allowT, allowF, kstk, st);
  } else {
    return xaDwsLEvalCond(test, env, trueBlk, falseBlk, allowT, allowF, kstk, st);
  }
}

/**
 * Lower a boolean condition directly into control-flow branches
 * (`and`/`or`/`not`/`null`/comparisons/`h.is`/plain-vec/raw-struct) with type-refinement propagation.
 */
export function xaAirLEvalCondAt(test: unknown, env: unknown, trueBlk: unknown, falseBlk: unknown, allowT: unknown, allowF: unknown, kstk: unknown, st: unknown): unknown {
  if ((!(pairp(test) && al_truthy(xaAirProperListP(test)) && symbolp(head(test))))) {
    const okind = (al_truthy(allowT) ? xaAirLKnownOptKind(test, env, st) : null);
    const rsym = ((okind === null) ? null : xaAirLCondRefSym(allowT, test, env));
    return xaAirLEval(
      test,
      env,
      null,
      1n,
      cons([sym("cond-val"), trueBlk, falseBlk, env, rsym, okind], kstk),
      st
    );
  } else {
    const hn0 = symbolToString(head(test));
    const isAlias = xaBiAliasP(hn0);
    const hn = (al_truthy(isAlias) ? xaBiName(hn0) : hn0);
    const args = tail(test);
    const fnSigs = xaAirLStFnsigs(st);
    if (((!al_truthy(isAlias)) && al_equal(hn, "and"))) {
      const fxSym = xaAirLCondFixnumAndSym(args);
      if ((!(fxSym === null))) {
        const refSym = xaAirLCondRefSym(allowT, fxSym, env);
        return xaAirLEval(
          fxSym,
          env,
          null,
          1n,
          cons([sym("cond-is"), "fix", refSym, trueBlk, falseBlk, env], kstk),
          st
        );
      } else if ((args === null)) {
        const st1 = xaAirLCloseBlk(xaAirLJumpTerm(trueBlk, null, st), st);
        return xaAirLCont([sym("cond-done"), null, true, null, env, env], kstk, st1);
      } else if ((tail(args) === null)) {
        return xaAirLEvalCond(head(args), env, trueBlk, falseBlk, allowT, allowF, kstk, st);
      } else {
        const br = xaAirLFreshBlk("and_", st);
        const nxt = head(br);
        const st1 = tail(br);
        return xaAirLEvalCond(head(args), env, nxt, falseBlk, true, null, cons([sym("cond-and-next"), nxt, tail(args), env, trueBlk, falseBlk, allowT, allowF], kstk), st1);
      }
    } else if (((!al_truthy(isAlias)) && al_equal(hn, "or"))) {
      if ((args === null)) {
        const st1 = xaAirLCloseBlk(xaAirLJumpTerm(falseBlk, null, st), st);
        return xaAirLCont([sym("cond-done"), null, null, true, env, env], kstk, st1);
      } else if ((tail(args) === null)) {
        return xaAirLEvalCond(head(args), env, trueBlk, falseBlk, allowT, allowF, kstk, st);
      } else {
        const br = xaAirLFreshBlk("or_", st);
        const nxt = head(br);
        const st1 = tail(br);
        return xaAirLEvalCond(head(args), env, trueBlk, nxt, null, true, cons([sym("cond-or-next"), nxt, tail(args), env, trueBlk, falseBlk, allowT, allowF], kstk), st1);
      }
    } else if (((!al_truthy(isAlias)) && al_equal(hn, "progn"))) {
      return xaAirLEvalCondBody(args, env, trueBlk, falseBlk, allowT, allowF, null, kstk, st);
    } else if (((!al_truthy(isAlias)) &&
      (al_equal(hn, "let") || al_equal(hn, "let*")) &&
      al_truthy(xaAirLCondLetOkP(al_equal(hn, "let*"), args, st)))) {
      return xaAirLEvalCondLet(al_equal(hn, "let*"), args, env, trueBlk, falseBlk, allowT, allowF, kstk, st);
    } else if (((!al_truthy(isAlias)) && al_equal(hn, "__xa_plain_vec_p") && (xaListLen(args) === 1n))) {
      const a0 = head(args);
      const refSym = xaAirLCondRefSym(allowT, a0, env);
      return xaAirLEval(
        a0,
        env,
        null,
        1n,
        cons([sym("cond-plain-vec-p"), refSym, trueBlk, falseBlk, env], kstk),
        st
      );
    } else if (((!al_truthy(isAlias)) &&
      (al_equal(hn, "__xa_raw_f64_struct_p") || al_equal(hn, "__xa_raw_i64_struct_p")) &&
      (xaListLen(args) === 3n) &&
      al_truthy((() => {
        const nf = nth(1n, args);
        const tagSym = xaAirLUnwrapTagSym(nth(2n, args));
        return (
          numberp(nf)
            ? (
              (!f64p(nf))
                ? ((nf >= 0n) ? (al_truthy(xaAirLFixnumFits((nf + 1n))) ? symbolp(tagSym) : null) : null)
                : null
            )
            : null
        );
      })()))) {
      const sub = (al_equal(hn, "__xa_raw_f64_struct_p") ? 120n : 152n);
      const a0 = head(args);
      const nf = nth(1n, args);
      const tagSym = xaAirLUnwrapTagSym(nth(2n, args));
      const refSym = xaAirLCondRefSym(allowT, a0, env);
      return xaAirLEval(
        a0,
        env,
        null,
        1n,
        cons([sym("cond-raw-struct-p"), sub, nf, tagSym, refSym, trueBlk, falseBlk, env], kstk),
        st
      );
    } else if (((!al_truthy(isAlias)) && (!(al_truthy(xaAirLKwFreeP(hn, env, fnSigs)))))) {
      return xaAirLEval(
        test,
        env,
        null,
        1n,
        cons([sym("cond-val"), trueBlk, falseBlk, env, null, null], kstk),
        st
      );
    } else if ((al_equal(hn, "not") && (xaListLen(args) === 1n))) {
      return xaAirLEvalCond(head(args), env, falseBlk, trueBlk, allowF, allowT, cons([sym("cond-swap")], kstk), st);
    } else if ((al_equal(hn, "null") && (xaListLen(args) === 1n))) {
      const a0 = head(args);
      const okind = (al_truthy(allowF) ? xaAirLKnownOptKind(a0, env, st) : null);
      const rsym = ((okind === null) ? null : xaAirLCondRefSym(allowF, a0, env));
      return xaAirLEval(
        a0,
        env,
        null,
        1n,
        cons([sym("cond-null"), trueBlk, falseBlk, env, rsym, okind], kstk),
        st
      );
    } else if (((!(xaAirLCmpOp(hn) === null)) && (xaListLen(args) === 2n))) {
      const cop = xaAirLCmpOp(hn);
      return xaAirLEval(
        head(args),
        env,
        null,
        1n,
        cons([sym("cond-cmp-l"), cop, nth(1n, args), env, trueBlk, falseBlk], kstk),
        st
      );
    } else if (((!(xaAirLPredKind(hn) === null)) && (xaListLen(args) === 1n))) {
      const pk = xaAirLPredKind(hn);
      const a0 = head(args);
      const refSym = ((!(al_equal(pk, "number"))) ? xaAirLCondRefSym(allowT, a0, env) : null);
      return xaAirLEval(a0, env, null, 1n, cons([sym("cond-is"), pk, refSym, trueBlk, falseBlk, env], kstk), st);
    } else {
      return xaAirLEval(
        test,
        env,
        null,
        1n,
        cons([sym("cond-val"), trueBlk, falseBlk, env, null, null], kstk),
        st
      );
    }
  }
}

/**
 * Lower a `progn`/`let` body in test position: earlier forms as discarded values, the final form as the condition.
 * `outer-env` is nil when the body binds nothing (its branch scopes then stand), else the scope of the `let` itself:
 * the condition's scopes and refinement mention the `let` names, so the `cond-env-exit` frame reports `outer-env`.
 */
export function xaAirLEvalCondBody(body: unknown, env: unknown, trueBlk: unknown, falseBlk: unknown, allowT: unknown, allowF: unknown, outerEnv: unknown, kstk: unknown, st: unknown): unknown {
  if ((body === null)) {
    const st1 = xaAirLCloseBlk(xaAirLJumpTerm(falseBlk, null, st), st);
    const oe = ((outerEnv === null) ? env : outerEnv);
    return xaAirLCont([sym("cond-done"), null, null, true, oe, oe], kstk, st1);
  } else if ((tail(body) === null)) {
    return xaAirLEvalCond(head(body), env, trueBlk, falseBlk, allowT, allowF, ((outerEnv === null) ? kstk : cons([sym("cond-env-exit"), outerEnv], kstk)), st);
  } else {
    return xaAirLEval(
      head(body),
      env,
      null,
      1n,
      cons([sym("cond-seq"), tail(body), env, trueBlk, falseBlk, allowT, allowF, outerEnv], kstk),
      st
    );
  }
}

/**
 * True for a well-formed `let`/`let*` (proper binding list, every binding parseable, no duplicate `let` names) that
 * binds no `__xa_setq`-assigned name (whose mutable slot would add block arguments to the condition's edges).
 */
export function xaAirLCondLetOkP(seqP: unknown, args: unknown, st: unknown): unknown {
  return (
    pairp(args)
      ? (
        al_truthy(xaAirProperListP(head(args)))
          ? (
            al_truthy(xaAirLCondLetBindsOkP(head(args), xaAirLStSetqnames(st)))
              ? (
                al_truthy(seqP)
                  ? seqP
                  : al_bool((!(al_truthy(xaAirErrP(xaAirLCheckLetBinds(head(args), new Map()))))))
              )
              : null
          )
          : null
      )
      : null
  );
}

/** True when every binding parses and none of the bound names is in the setq name set `sq`. */
export function xaAirLCondLetBindsOkP(bs: unknown, sq: unknown): unknown {
  if ((bs === null)) {
    return true;
  } else {
    const bn = xaAirLLetBindName(head(bs));
    return (
      (!(bn === null))
        ? (
          ((sq === null) || (xaSbHasP(head(bn), sq) === null))
            ? xaAirLCondLetBindsOkP(tail(bs), sq)
            : null
        )
        : null
    );
  }
}

/**
 * Lower a well-formed `let`/`let*` in test position: bindings evaluate exactly as in value position, then the body
 * runs in test position (`xa-air-l-eval-cond-body`) and the branch scopes revert to `env`.
 */
export function xaAirLEvalCondLet(seqP: unknown, args: unknown, env: unknown, trueBlk: unknown, falseBlk: unknown, allowT: unknown, allowF: unknown, kstk: unknown, st: unknown): unknown {
  const bs = head(args);
  const body = tail(args);
  if ((bs === null)) {
    return xaAirLEvalCondBody(body, env, trueBlk, falseBlk, allowT, allowF, null, kstk, st);
  } else {
    const b0 = xaAirLLetBindName(head(bs));
    return xaAirLEval(
      nth(1n, b0),
      env,
      null,
      1n,
      cons(
        (
          al_truthy(seqP)
            ? [sym("cond-letstar-rhs"), head(b0), tail(bs), body, env, trueBlk, falseBlk, allowT, allowF, env]
            : [sym("cond-let-rhs"), head(b0), tail(bs), null, body, env, trueBlk, falseBlk, allowT, allowF]
        ),
        kstk
      ),
      st
    );
  }
}

/** Emit a chain of `h.null?`/`h.eq`/`h.equal` branches testing a `case` subject against one clause's literal keys. */
export function xaAirLEvalCaseKeys(keys: unknown, subj: unknown, hitBlk: unknown, nextBlk: unknown, env: unknown, kstk: unknown, st: unknown): unknown {
  if ((keys === null)) {
    const st1 = xaAirLCloseBlk(xaAirLJumpTerm(nextBlk, null, st), st);
    return xaAirLCont([sym("case-keys-done")], kstk, st1);
  } else {
    const k = head(keys);
    const rem = tail(keys);
    const kr = ((k === null) ? xaAirLEmit1("c", "b1", "h.null?", [[sym("var"), subj]], st) : (al_eq(k, true) ? (() => {
      const r0 = xaAirLEmitT(st);
      const r1 = xaAirLEmit1("c", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(r0)]], tail(r0));
      return r1;
    })() : ((numberp(k) && al_truthy(xaAirLFixnumFits(k))) ? (() => {
      const r0 = xaAirLEmitInt(k, st);
      const r1 = xaAirLEmit1("c", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(r0)]], tail(r0));
      return r1;
    })() : (symbolp(k) ? (() => {
      const r0 = xaAirLEmitSym(symbolToString(k), st);
      const r1 = xaAirLEmit1("c", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(r0)]], tail(r0));
      return r1;
    })() : (() => {
      const r0 = xaAirLQuoteEval(k, st);
      const r1 = xaAirLEmit1("c", "b1", "h.equal", [[sym("var"), subj], [sym("var"), head(r0)]], tail(r0));
      return r1;
    })()))));
    const cvar = head(kr);
    const st1 = tail(kr);
    if ((rem === null)) {
      const st2 = xaAirLCloseBlk(xaAirLBrTerm(cvar, hitBlk, nextBlk, st1), st1);
      return xaAirLCont([sym("case-keys-done")], kstk, st2);
    } else {
      const br = xaAirLFreshBlk("ck_", st1);
      const nk = head(br);
      const __th_1 = br;
      const __th_2 = tail(__th_1);
      const __th_3 = xaAirLCloseBlk(xaAirLBrTerm(cvar, hitBlk, nk, tail(br)), __th_2);
      const __th_4 = xaAirLOpenBlkMut(nk, null, null, __th_3);
      return xaAirLEvalCaseKeys(rem, subj, hitBlk, nextBlk, env, kstk, __th_4);
    }
  }
}

/** Advance lowering through `case` clauses one by one, dispatching key tests or default/fallback `nil` arms. */
export function xaAirLStepCaseClause(cls: unknown, subj: unknown, env: unknown, inTail: unknown, wantMv: unknown, jblk: unknown, jcnt: unknown, kstk: unknown, st: unknown): unknown {
  if ((cls === null)) {
    const nr = xaAirLEmitNil(st);
    return xaAirLReturn([sym("ok"), head(nr)], inTail, wantMv, cons([sym("cond-def-end"), inTail, wantMv, jblk, jcnt], kstk), tail(nr));
  } else {
    const cl = head(cls);
    const rem = tail(cls);
    if ((!(pairp(cl) && al_truthy(xaAirProperListP(cl))))) {
      return xaAirLCont([sym("err"), "air-lower: malformed case clause"], kstk, st);
    } else {
      const hd = head(cl);
      const body = tail(cl);
      if (al_truthy(xaAirLIsCaseDefaultP(hd))) {
        return xaAirLEvalSeq(body, env, inTail, wantMv, cons([sym("cond-def-end"), inTail, wantMv, jblk, jcnt], kstk), st);
      } else if ((pairp(hd) && (!al_truthy(xaAirProperListP(hd))))) {
        return xaAirLCont([sym("err"), "air-lower: malformed case key list"], kstk, st);
      } else {
        const keys = ((hd === null) ? null : (pairp(hd) ? hd : [hd]));
        if ((keys === null)) {
          return xaAirLStepCaseClause(rem, subj, env, inTail, wantMv, jblk, jcnt, kstk, st);
        } else {
          const brh = xaAirLFreshBlk("chit_", st);
          const hitB = head(brh);
          const brn = xaAirLFreshBlk("cnxt_", tail(brh));
          const nxtB = head(brn);
          const st1 = tail(brn);
          return xaAirLEvalCaseKeys(keys, subj, hitB, nxtB, env, cons([sym("case-after-keys"), hitB, nxtB, body, rem, subj, env, inTail, wantMv, jblk, jcnt], kstk), st1);
        }
      }
    }
  }
}

/**
 * Advance lowering through `cond` clauses, handling default clauses, 1-element value-returning tests,
 * and guarded test/body arms.
 */
export function xaAirLStepCondClause(cls: unknown, env: unknown, inTail: unknown, wantMv: unknown, jblk: unknown, jcnt: unknown, kstk: unknown, st: unknown): unknown {
  if ((cls === null)) {
    const nr = xaAirLEmitNil(st);
    return xaAirLReturn([sym("ok"), head(nr)], inTail, wantMv, cons([sym("cond-def-end"), inTail, wantMv, jblk, jcnt], kstk), tail(nr));
  } else {
    const cl = head(cls);
    const rem = tail(cls);
    if ((!(pairp(cl) && al_truthy(xaAirProperListP(cl))))) {
      return xaAirLCont([sym("err"), "air-lower: malformed cond clause"], kstk, st);
    } else {
      const tst = head(cl);
      const body = tail(cl);
      if (al_truthy(xaAirLIsCondDefaultP(tst, env, xaAirLStFnsigs(st)))) {
        if ((body === null)) {
          const tr = xaAirLEmitT(st);
          return xaAirLReturn([sym("ok"), head(tr)], inTail, wantMv, cons([sym("cond-def-end"), inTail, wantMv, jblk, jcnt], kstk), tail(tr));
        } else {
          return xaAirLEvalSeq(body, env, inTail, wantMv, cons([sym("cond-def-end"), inTail, wantMv, jblk, jcnt], kstk), st);
        }
      } else if (((!(body === null)) && (numberp(tst) || stringp(tst)))) {
        return xaAirLEvalSeq(body, env, inTail, wantMv, cons([sym("cond-def-end"), inTail, wantMv, jblk, jcnt], kstk), st);
      } else if ((body === null)) {
        return xaAirLEval(
          tst,
          env,
          null,
          1n,
          cons([sym("cond-1test"), rem, env, inTail, wantMv, jblk, jcnt], kstk),
          st
        );
      } else {
        const brt = xaAirLFreshBlk("cth_", st);
        const thnB = head(brt);
        const bre = xaAirLFreshBlk("cel_", tail(brt));
        const elsB = head(bre);
        const st1 = tail(bre);
        return xaAirLEvalCond(tst, env, thnB, elsB, true, true, cons([sym("cond-after-test"), thnB, elsB, body, rem, env, inTail, wantMv, jblk, jcnt], kstk), st1);
      }
    }
  }
}

/** Return t when `rt-name` is one of the 13 scalar FFI builtins lowered inline to AIR-L. */
export function xaAirLFfiInlineP(rtName: unknown): unknown {
  return (
    al_equal(rtName, "rt_ffi_ptr_add") ||
    (
      al_equal(rtName, "rt_ffi_read_i64") ||
      (
        al_equal(rtName, "rt_ffi_read_i64_fx") ||
        (
          al_equal(rtName, "rt_ffi_write_i64") ||
          (
            al_equal(rtName, "rt_ffi_read_i32") ||
            (
              al_equal(rtName, "rt_ffi_read_u32") ||
              (
                al_equal(rtName, "rt_ffi_write_i32") ||
                (
                  al_equal(rtName, "rt_ffi_read_u8") ||
                  (
                    al_equal(rtName, "rt_ffi_write_u8") ||
                    (
                      al_equal(rtName, "rt_ffi_read_u32_be") ||
                      (
                        al_equal(rtName, "rt_ffi_write_u32_be") ||
                        (al_equal(rtName, "rt_ffi_read_u64_be") || al_equal(rtName, "rt_ffi_write_u64_be"))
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
 * Shared helper: convert the fixnum-sum result `(sum . st)` from `xa-air-l-emit-ffi-addr-guard` into a
 * cap-ffi-tagged raw foreign pointer; returns `(ptr-var . st)` for the open fast block.
 */
export function xaAirLEmitFfiAddrPtr(gr: unknown): unknown {
  const addr = xaAirLEmit1("ffa", "i64", "l.shr", [[sym("var"), head(gr)], [sym("imm-i"), 3n]], tail(gr));
  return xaAirLEmit1Attrs(
    "ffp",
    "ptr",
    "l.i64.to.ptr",
    [[sym("var"), head(addr)]],
    [["cap", "ffi"]],
    tail(addr)
  );
}

/**
 * Shared helper: from `(sum wp wo st)` produced by `xa-air-l-emit-ffi-addr-guard`, emit base `ptr`
 * (`(l.i64.to.ptr (l.shr wp 3))`) and signed byte offset `(l.sar wo 3)` returning `(list ptr off st)`.
 */
// local
function xaAirLEmitFfiBaseOff(wp: unknown, wo: unknown, st: unknown): unknown {
  const base = xaAirLEmit1("ffb", "i64", "l.shr", [[sym("var"), wp], [sym("imm-i"), 3n]], st);
  const ptr = xaAirLEmit1Attrs(
    "ffp",
    "ptr",
    "l.i64.to.ptr",
    [[sym("var"), head(base)]],
    [["cap", "ffi"]],
    tail(base)
  );
  const off = xaAirLEmit1("ffo", "i64", "l.sar", [[sym("var"), wo], [sym("imm-i"), 3n]], tail(ptr));
  return [head(ptr), head(off), tail(off)];
}

/**
 * Guard inline scalar FFI base pointer and offset as fixnums with `wp > 0` and non-wrapping sum; branch to
 * `b-cold` on any edge case and leave the fast block open returning `(list sum wp wo st)`.
 */
export function xaAirLEmitFfiAddrGuard(pv: unknown, offv: unknown, allowZeroSumP: unknown, bCold: unknown, st: unknown): unknown {
  const wpr = xaAirLEmit1("fpw", "i64", "l.val.bits", [[sym("var"), pv]], st);
  const wp = head(wpr);
  const ptg = xaAirLEmit1("fpt", "i64", "l.and", [[sym("var"), wp], [sym("imm-i"), 7n]], tail(wpr));
  const pfix = xaAirLEmit1("fpf", "b1", "l.eq", [[sym("var"), head(ptg)], [sym("imm-i"), 0n]], tail(ptg));
  const bp1 = xaAirLFreshBlk("ffp_", tail(pfix));
  const st1 = xaAirLCloseBlk(
    xaAirMkTerm(
      "br",
      [[sym("var"), head(pfix)], [sym("blk-ref"), head(bp1), null], [sym("blk-ref"), bCold, null]],
      null,
      null
    ),
    tail(bp1)
  );
  const st1o = xaAirLOpenBlk(head(bp1), null, null, st1);
  const ppos = xaAirLEmit1("fpp", "b1", "l.gt", [[sym("var"), wp], [sym("imm-i"), 0n]], st1o);
  const bp2 = xaAirLFreshBlk("ffo_", tail(ppos));
  const st2 = xaAirLCloseBlk(
    xaAirMkTerm(
      "br",
      [[sym("var"), head(ppos)], [sym("blk-ref"), head(bp2), null], [sym("blk-ref"), bCold, null]],
      null,
      null
    ),
    tail(bp2)
  );
  const st2o = xaAirLOpenBlk(head(bp2), null, null, st2);
  const wor = xaAirLEmit1("fow", "i64", "l.val.bits", [[sym("var"), offv]], st2o);
  const wo = head(wor);
  const otg = xaAirLEmit1("fot", "i64", "l.and", [[sym("var"), wo], [sym("imm-i"), 7n]], tail(wor));
  const ofix = xaAirLEmit1("fof", "b1", "l.eq", [[sym("var"), head(otg)], [sym("imm-i"), 0n]], tail(otg));
  const bp3 = xaAirLFreshBlk("ffs_", tail(ofix));
  const st3 = xaAirLCloseBlk(
    xaAirMkTerm(
      "br",
      [[sym("var"), head(ofix)], [sym("blk-ref"), head(bp3), null], [sym("blk-ref"), bCold, null]],
      null,
      null
    ),
    tail(bp3)
  );
  const st3o = xaAirLOpenBlk(head(bp3), null, null, st3);
  const sumr = xaAirLEmit1("fsu", "i64", "l.add", [[sym("var"), wp], [sym("var"), wo]], st3o);
  const sum_2 = head(sumr);
  const sok = xaAirLEmit1(
    "fsk",
    "b1",
    (al_truthy(allowZeroSumP) ? "l.ge" : "l.gt"),
    [[sym("var"), sum_2], [sym("imm-i"), 0n]],
    tail(sumr)
  );
  const bfast = xaAirLFreshBlk("fff_", tail(sok));
  const st4 = xaAirLCloseBlk(
    xaAirMkTerm(
      "br",
      [[sym("var"), head(sok)], [sym("blk-ref"), head(bfast), null], [sym("blk-ref"), bCold, null]],
      null,
      null
    ),
    tail(bfast)
  );
  return [sum_2, wp, wo, xaAirLOpenBlk(head(bfast), null, null, st4)];
}

/**
 * Guard an inline FFI write value as a fixnum (and in `[0..255]` when `u8-p` is true), branching to
 * `b-cold` on failure and returning `(wv . st)` in the open fast block.
 */
export function xaAirLEmitFfiValGuard(vv: unknown, u8P: unknown, bCold: unknown, st: unknown): unknown {
  const wvr = xaAirLEmit1("fvw", "i64", "l.val.bits", [[sym("var"), vv]], st);
  const wv = head(wvr);
  const vtg = xaAirLEmit1("fvt", "i64", "l.and", [[sym("var"), wv], [sym("imm-i"), 7n]], tail(wvr));
  const vfix = xaAirLEmit1("fvf", "b1", "l.eq", [[sym("var"), head(vtg)], [sym("imm-i"), 0n]], tail(vtg));
  const bv1 = xaAirLFreshBlk("ffv_", tail(vfix));
  const st1 = xaAirLCloseBlk(
    xaAirMkTerm(
      "br",
      [[sym("var"), head(vfix)], [sym("blk-ref"), head(bv1), null], [sym("blk-ref"), bCold, null]],
      null,
      null
    ),
    tail(bv1)
  );
  const st1o = xaAirLOpenBlk(head(bv1), null, null, st1);
  if ((u8P === null)) {
    return cons(wv, st1o);
  } else {
    const vok = xaAirLEmit1("fvu", "b1", "l.ule", [[sym("var"), wv], [sym("imm-i"), 2040n]], st1o);
    const bv2 = xaAirLFreshBlk("ffb_", tail(vok));
    const st2 = xaAirLCloseBlk(
      xaAirMkTerm(
        "br",
        [[sym("var"), head(vok)], [sym("blk-ref"), head(bv2), null], [sym("blk-ref"), bCold, null]],
        null,
        null
      ),
      tail(bv2)
    );
    return cons(wv, xaAirLOpenBlk(head(bv2), null, null, st2));
  }
}

/** Emit the cold `call.rt` fallback block for an inline scalar FFI op and open `b-join` with its `val` result. */
export function xaAirLEmitFfiColdJoin(rtName: unknown, vnames: unknown, bCold: unknown, bJoin: unknown, st: unknown): unknown {
  const stc = xaAirLOpenBlk(bCold, null, ["cold"], st);
  const cargs = cons([sym("imm-sym"), rtName], xaAirLMapVars(vnames, null));
  const cr = xaAirLEmit1Attrs("ffc", "val", "call.rt", cargs, [["cap", "ffi"]], stc);
  const st1 = xaAirLCloseBlk(
    xaAirMkTerm("jump", [[sym("blk-ref"), bJoin, [[sym("var"), head(cr)]]]], null, null),
    tail(cr)
  );
  const resr = xaAirLFreshVal("ffr_", st1);
  return cons(head(resr), xaAirLOpenBlk(bJoin, [[head(resr), "val", null]], null, tail(resr)));
}

/** Lower 32-bit scalar FFI ops (`rt_ffi_read_i32`, `rt_ffi_read_u32`, `rt_ffi_read_u32_be`, `rt_ffi_write_i32`, `rt_ffi_write_u32_be`) to inline AIR-L. */
// local
function xaAirLEmitFfiI32(rtName: unknown, pv: unknown, offv: unknown, vnames: unknown, bCold: unknown, bJoin: unknown, st0: unknown): unknown {
  if ((al_equal(rtName, "rt_ffi_write_i32") || al_equal(rtName, "rt_ffi_write_u32_be"))) {
    const beP = al_equal(rtName, "rt_ffi_write_u32_be");
    const gr = xaAirLEmitFfiAddrGuard(pv, offv, null, bCold, st0);
    const vr = xaAirLEmitFfiValGuard(nth(2n, vnames), null, bCold, nth(3n, gr));
    const iv = xaAirLEmit1("ffi", "i64", "l.sar", [[sym("var"), head(vr)], [sym("imm-i"), 3n]], tail(vr));
    const ok = (
      al_truthy(beP)
        ? xaAirLEmit1("ffq", "b1", "l.ule", [[sym("var"), head(iv)], [sym("imm-i"), 4294967295n]], tail(iv))
        : (() => {
          const adj = xaAirLEmit1("ffa", "i64", "l.add", [[sym("var"), head(iv)], [sym("imm-i"), 2147483648n]], tail(iv));
          return xaAirLEmit1("ffq", "b1", "l.ule", [[sym("var"), head(adj)], [sym("imm-i"), 6442450943n]], tail(adj));
        })()
    );
    const bok = xaAirLFreshBlk("ffok_", tail(ok));
    const st1 = xaAirLCloseBlk(
      xaAirMkTerm(
        "br",
        [[sym("var"), head(ok)], [sym("blk-ref"), head(bok), null], [sym("blk-ref"), bCold, null]],
        null,
        null
      ),
      tail(bok)
    );
    const bo = xaAirLEmitFfiBaseOff(nth(1n, gr), nth(2n, gr), xaAirLOpenBlk(head(bok), null, null, st1));
    const wv0 = xaAirLEmit1(
      "ffw",
      "i32",
      "l.trunc",
      [[sym("imm-type"), "i32"], [sym("var"), head(iv)]],
      nth(2n, bo)
    );
    const wv = (
      al_truthy(beP)
        ? xaAirLEmit1("ffbs", "i32", "l.bswap", [[sym("var"), head(wv0)]], tail(wv0))
        : wv0
    );
    const sts = xaAirLEmit0(
      "l.storex",
      [
        [sym("imm-type"), "i32"],
        [sym("var"), nth(0n, bo)],
        [sym("var"), nth(1n, bo)],
        [sym("imm-i"), 1n],
        [sym("imm-i"), 0n],
        [sym("var"), head(wv)]
      ],
      tail(wv)
    );
    const nr = xaAirLEmitNil(sts);
    const stf = xaAirLCloseBlk(
      xaAirMkTerm("jump", [[sym("blk-ref"), bJoin, [[sym("var"), head(nr)]]]], null, null),
      tail(nr)
    );
    return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf);
  } else {
    const beP = al_equal(rtName, "rt_ffi_read_u32_be");
    const gr = xaAirLEmitFfiAddrGuard(pv, offv, null, bCold, st0);
    const bo = xaAirLEmitFfiBaseOff(nth(1n, gr), nth(2n, gr), nth(3n, gr));
    const wr0 = xaAirLEmit1(
      "ffw",
      "i32",
      "l.loadx",
      [
        [sym("imm-type"), "i32"],
        [sym("var"), nth(0n, bo)],
        [sym("var"), nth(1n, bo)],
        [sym("imm-i"), 1n],
        [sym("imm-i"), 0n]
      ],
      nth(2n, bo)
    );
    const wr = (
      al_truthy(beP)
        ? xaAirLEmit1("ffbs", "i32", "l.bswap", [[sym("var"), head(wr0)]], tail(wr0))
        : wr0
    );
    const exop = (al_equal(rtName, "rt_ffi_read_i32") ? "l.sext" : "l.zext");
    const xr = xaAirLEmit1("ffz", "i64", exop, [[sym("imm-type"), "i64"], [sym("var"), head(wr)]], tail(wr));
    const sh = xaAirLEmit1("ffh", "i64", "l.shl", [[sym("var"), head(xr)], [sym("imm-i"), 3n]], tail(xr));
    const fwr = xaAirLEmit1Attrs("ffx", "val", "l.fix.word", [[sym("var"), head(sh)]], [["tag0", true]], tail(sh));
    const stf = xaAirLCloseBlk(
      xaAirMkTerm("jump", [[sym("blk-ref"), bJoin, [[sym("var"), head(fwr)]]]], null, null),
      tail(fwr)
    );
    return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf);
  }
}

/** Lower big-endian 64-bit unsigned FFI ops (`rt_ffi_read_u64_be`, `rt_ffi_write_u64_be`) to inline AIR-L with `l.bswap`. */
// local
function xaAirLEmitFfiU64Be(rtName: unknown, pv: unknown, offv: unknown, vnames: unknown, bCold: unknown, bJoin: unknown, st0: unknown): unknown {
  if (al_equal(rtName, "rt_ffi_write_u64_be")) {
    const gr = xaAirLEmitFfiAddrGuard(pv, offv, null, bCold, st0);
    const vr = xaAirLEmitFfiValGuard(nth(2n, vnames), null, bCold, nth(3n, gr));
    const ok = xaAirLEmit1("ffq", "b1", "l.ge", [[sym("var"), head(vr)], [sym("imm-i"), 0n]], tail(vr));
    const bok = xaAirLFreshBlk("ffok_", tail(ok));
    const st1 = xaAirLCloseBlk(
      xaAirMkTerm(
        "br",
        [[sym("var"), head(ok)], [sym("blk-ref"), head(bok), null], [sym("blk-ref"), bCold, null]],
        null,
        null
      ),
      tail(bok)
    );
    const bo = xaAirLEmitFfiBaseOff(nth(1n, gr), nth(2n, gr), xaAirLOpenBlk(head(bok), null, null, st1));
    const iv = xaAirLEmit1("ffi", "i64", "l.shr", [[sym("var"), head(vr)], [sym("imm-i"), 3n]], nth(2n, bo));
    const sw = xaAirLEmit1("ffbs", "i64", "l.bswap", [[sym("var"), head(iv)]], tail(iv));
    const sts = xaAirLEmit0(
      "l.storex",
      [
        [sym("imm-type"), "i64"],
        [sym("var"), nth(0n, bo)],
        [sym("var"), nth(1n, bo)],
        [sym("imm-i"), 1n],
        [sym("imm-i"), 0n],
        [sym("var"), head(sw)]
      ],
      tail(sw)
    );
    const nr = xaAirLEmitNil(sts);
    const stf = xaAirLCloseBlk(
      xaAirMkTerm("jump", [[sym("blk-ref"), bJoin, [[sym("var"), head(nr)]]]], null, null),
      tail(nr)
    );
    return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf);
  } else {
    const gr = xaAirLEmitFfiAddrGuard(pv, offv, null, bCold, st0);
    const bo = xaAirLEmitFfiBaseOff(nth(1n, gr), nth(2n, gr), nth(3n, gr));
    const raw0 = xaAirLEmit1(
      "ffv",
      "i64",
      "l.loadx",
      [
        [sym("imm-type"), "i64"],
        [sym("var"), nth(0n, bo)],
        [sym("var"), nth(1n, bo)],
        [sym("imm-i"), 1n],
        [sym("imm-i"), 0n]
      ],
      nth(2n, bo)
    );
    const raw = xaAirLEmit1("ffbs", "i64", "l.bswap", [[sym("var"), head(raw0)]], tail(raw0));
    const fits = xaAirLEmit1(
      "ffq",
      "b1",
      "l.ult",
      [[sym("var"), head(raw)], [sym("imm-i"), 1152921504606846976n]],
      tail(raw)
    );
    const bok = xaAirLFreshBlk("ffok_", tail(fits));
    const st1 = xaAirLCloseBlk(
      xaAirMkTerm(
        "br",
        [[sym("var"), head(fits)], [sym("blk-ref"), head(bok), null], [sym("blk-ref"), bCold, null]],
        null,
        null
      ),
      tail(bok)
    );
    const sh = xaAirLEmit1(
      "ffh",
      "i64",
      "l.shl",
      [[sym("var"), head(raw)], [sym("imm-i"), 3n]],
      xaAirLOpenBlk(head(bok), null, null, st1)
    );
    const fwr = xaAirLEmit1Attrs("ffx", "val", "l.fix.word", [[sym("var"), head(sh)]], [["tag0", true]], tail(sh));
    const stf = xaAirLCloseBlk(
      xaAirMkTerm("jump", [[sym("blk-ref"), bJoin, [[sym("var"), head(fwr)]]]], null, null),
      tail(fwr)
    );
    return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf);
  }
}

/**
 * Lower scalar integer FFI builtins (`ffi-ptr-add`, `ffi-read/write-i64`, `ffi-read-i64-fx`, `ffi-read/write-i32/u32`, `ffi-read/write-u32/u64-be`, `ffi-read/write-u8`) to inline AIR-L fast paths,
 * using `call.rt rt_ffi_*` on edge cases and, for memory accesses, in a Tier-1 sandbox (its entry gate refuses).
 */
export function xaAirLEmitFfiScalar(rtName: unknown, vnames: unknown, st: unknown): unknown {
  const bc = xaAirLFreshBlk("ffcl_", st);
  const bj = xaAirLFreshBlk("ffjn_", tail(bc));
  const bCold = head(bc);
  const bJoin = head(bj);
  const st0 = (al_equal(rtName, "rt_ffi_ptr_add") ? tail(bj) : xaAirLEmitSb2Br(bCold, tail(bj)));
  const pv = nth(0n, vnames);
  const offv = nth(1n, vnames);
  if ((al_equal(rtName, "rt_ffi_read_i32") ||
    al_equal(rtName, "rt_ffi_read_u32") ||
    al_equal(rtName, "rt_ffi_write_i32") ||
    al_equal(rtName, "rt_ffi_read_u32_be") ||
    al_equal(rtName, "rt_ffi_write_u32_be"))) {
    return xaAirLEmitFfiI32(rtName, pv, offv, vnames, bCold, bJoin, st0);
  } else if ((al_equal(rtName, "rt_ffi_read_u64_be") || al_equal(rtName, "rt_ffi_write_u64_be"))) {
    return xaAirLEmitFfiU64Be(rtName, pv, offv, vnames, bCold, bJoin, st0);
  } else if (al_equal(rtName, "rt_ffi_ptr_add")) {
    const gr = xaAirLEmitFfiAddrGuard(pv, offv, true, bCold, st0);
    const fwr = xaAirLEmit1Attrs(
      "ffx",
      "val",
      "l.fix.word",
      [[sym("var"), head(gr)]],
      [["tag0", true]],
      nth(3n, gr)
    );
    const stf = xaAirLCloseBlk(
      xaAirMkTerm("jump", [[sym("blk-ref"), bJoin, [[sym("var"), head(fwr)]]]], null, null),
      tail(fwr)
    );
    return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf);
  } else if ((al_equal(rtName, "rt_ffi_read_i64") || al_equal(rtName, "rt_ffi_read_i64_fx"))) {
    const gr = xaAirLEmitFfiAddrGuard(pv, offv, null, bCold, st0);
    const bo = xaAirLEmitFfiBaseOff(nth(1n, gr), nth(2n, gr), nth(3n, gr));
    const raw = xaAirLEmit1(
      "ffv",
      "i64",
      "l.loadx",
      [
        [sym("imm-type"), "i64"],
        [sym("var"), nth(0n, bo)],
        [sym("var"), nth(1n, bo)],
        [sym("imm-i"), 1n],
        [sym("imm-i"), 0n]
      ],
      nth(2n, bo)
    );
    const sh = xaAirLEmit1("ffh", "i64", "l.shl", [[sym("var"), head(raw)], [sym("imm-i"), 3n]], tail(raw));
    const chk = xaAirLEmit1("ffk", "i64", "l.sar", [[sym("var"), head(sh)], [sym("imm-i"), 3n]], tail(sh));
    const fits = xaAirLEmit1("ffq", "b1", "l.eq", [[sym("var"), head(chk)], [sym("var"), head(raw)]], tail(chk));
    const bok = xaAirLFreshBlk("ffok_", tail(fits));
    const st1 = xaAirLCloseBlk(
      xaAirMkTerm(
        "br",
        [[sym("var"), head(fits)], [sym("blk-ref"), head(bok), null], [sym("blk-ref"), bCold, null]],
        null,
        null
      ),
      tail(bok)
    );
    const fwr = xaAirLEmit1Attrs(
      "ffx",
      "val",
      "l.fix.word",
      [[sym("var"), head(sh)]],
      [["tag0", true]],
      xaAirLOpenBlk(head(bok), null, null, st1)
    );
    const stf = xaAirLCloseBlk(
      xaAirMkTerm("jump", [[sym("blk-ref"), bJoin, [[sym("var"), head(fwr)]]]], null, null),
      tail(fwr)
    );
    return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf);
  } else if (al_equal(rtName, "rt_ffi_write_i64")) {
    const gr = xaAirLEmitFfiAddrGuard(pv, offv, null, bCold, st0);
    const vr = xaAirLEmitFfiValGuard(nth(2n, vnames), null, bCold, nth(3n, gr));
    const bo = xaAirLEmitFfiBaseOff(nth(1n, gr), nth(2n, gr), tail(vr));
    const iv = xaAirLEmit1("ffi", "i64", "l.sar", [[sym("var"), head(vr)], [sym("imm-i"), 3n]], nth(2n, bo));
    const sts = xaAirLEmit0(
      "l.storex",
      [
        [sym("imm-type"), "i64"],
        [sym("var"), nth(0n, bo)],
        [sym("var"), nth(1n, bo)],
        [sym("imm-i"), 1n],
        [sym("imm-i"), 0n],
        [sym("var"), head(iv)]
      ],
      tail(iv)
    );
    const nr = xaAirLEmitNil(sts);
    const stf = xaAirLCloseBlk(
      xaAirMkTerm("jump", [[sym("blk-ref"), bJoin, [[sym("var"), head(nr)]]]], null, null),
      tail(nr)
    );
    return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf);
  } else if (al_equal(rtName, "rt_ffi_read_u8")) {
    const gr = xaAirLEmitFfiAddrGuard(pv, offv, null, bCold, st0);
    const bo = xaAirLEmitFfiBaseOff(nth(1n, gr), nth(2n, gr), nth(3n, gr));
    const br = xaAirLEmit1(
      "ffb",
      "i8",
      "l.loadx",
      [
        [sym("imm-type"), "i8"],
        [sym("var"), nth(0n, bo)],
        [sym("var"), nth(1n, bo)],
        [sym("imm-i"), 1n],
        [sym("imm-i"), 0n]
      ],
      nth(2n, bo)
    );
    const zr = xaAirLEmit1("ffz", "i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(br)]], tail(br));
    const sh = xaAirLEmit1("ffh", "i64", "l.shl", [[sym("var"), head(zr)], [sym("imm-i"), 3n]], tail(zr));
    const fwr = xaAirLEmit1Attrs("ffx", "val", "l.fix.word", [[sym("var"), head(sh)]], [["tag0", true]], tail(sh));
    const stf = xaAirLCloseBlk(
      xaAirMkTerm("jump", [[sym("blk-ref"), bJoin, [[sym("var"), head(fwr)]]]], null, null),
      tail(fwr)
    );
    return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf);
  } else {
    const gr = xaAirLEmitFfiAddrGuard(pv, offv, null, bCold, st0);
    const vr = xaAirLEmitFfiValGuard(nth(2n, vnames), true, bCold, nth(3n, gr));
    const bo = xaAirLEmitFfiBaseOff(nth(1n, gr), nth(2n, gr), tail(vr));
    const iv = xaAirLEmit1("ffi", "i64", "l.shr", [[sym("var"), head(vr)], [sym("imm-i"), 3n]], nth(2n, bo));
    const bv = xaAirLEmit1("ffb", "i8", "l.trunc", [[sym("imm-type"), "i8"], [sym("var"), head(iv)]], tail(iv));
    const sts = xaAirLEmit0(
      "l.storex",
      [
        [sym("imm-type"), "i8"],
        [sym("var"), nth(0n, bo)],
        [sym("var"), nth(1n, bo)],
        [sym("imm-i"), 1n],
        [sym("imm-i"), 0n],
        [sym("var"), head(bv)]
      ],
      tail(bv)
    );
    const nr = xaAirLEmitNil(sts);
    const stf = xaAirLCloseBlk(
      xaAirMkTerm("jump", [[sym("blk-ref"), bJoin, [[sym("var"), head(nr)]]]], null, null),
      tail(nr)
    );
    return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf);
  }
}

/** Finish basic primitives or pass all produced values to the continuation. */
// local
function xaAirLFinishArgsSimple(tag: unknown, data: unknown, vnames: unknown, kstk: unknown, st: unknown): unknown {
  if (al_eq(tag, sym("values"))) {
    const inTail = nth(0n, data);
    const wantMv = nth(1n, data);
    return xaAirLReturn([sym("mv"), vnames], inTail, wantMv, kstk, st);
  } else if (al_eq(tag, sym("prim-h"))) {
    const op = nth(0n, data);
    const r = xaAirLEmit1("v", "val", op, xaAirLMapVars(vnames, null), st);
    const st1 = (al_equal(op, "h.vec.new") ? xaVlinSvPutVs(head(r), 104n, xaListLen(vnames), tail(r)) : tail(r));
    return xaAirLReturn([sym("ok"), head(r)], nth(1n, data), nth(2n, data), kstk, st1);
  } else if (al_eq(tag, sym("prim-pair2"))) {
    const r1 = xaAirLEmit1("v", "val", nth(0n, data), [[sym("var"), head(vnames)]], st);
    const r2 = xaAirLEmit1("v", "val", nth(1n, data), [[sym("var"), head(r1)]], tail(r1));
    return xaAirLReturn([sym("ok"), head(r2)], nth(2n, data), nth(3n, data), kstk, tail(r2));
  } else if (al_eq(tag, sym("prim-null"))) {
    const rc = xaAirLEmit1("c", "b1", "h.null?", [[sym("var"), head(vnames)]], st);
    const rb = xaAirLB1ToVal(head(rc), tail(rc));
    return xaAirLReturn([sym("ok"), head(rb)], nth(0n, data), nth(1n, data), kstk, tail(rb));
  } else if (al_eq(tag, sym("prim-is"))) {
    const rc = xaAirLEmit1("c", "b1", "h.is", [[sym("imm-kind"), nth(0n, data)], [sym("var"), head(vnames)]], st);
    const rb = xaAirLB1ToVal(head(rc), tail(rc));
    return xaAirLReturn([sym("ok"), head(rb)], nth(1n, data), nth(2n, data), kstk, tail(rb));
  } else if (al_eq(tag, sym("val-cmp"))) {
    const rc = xaAirLEmit1("c", "b1", nth(0n, data), xaAirLMapVars(vnames, null), st);
    const rb = xaAirLB1ToVal(head(rc), tail(rc));
    return xaAirLReturn([sym("ok"), head(rb)], nth(1n, data), nth(2n, data), kstk, tail(rb));
  } else {
    return null;
  }
}

/** Arithmetic primitive completion for finished call arguments, folding empty and singleton argument lists. */
// local
function xaAirLFinishArgsArith(tag: unknown, data: unknown, vnames: unknown, kstk: unknown, st: unknown): unknown {
  if (al_eq(tag, sym("prim-add"))) {
    if ((vnames === null)) {
      const r = xaAirLEmitInt(0n, st);
      return xaAirLReturn([sym("ok"), head(r)], nth(0n, data), nth(1n, data), kstk, tail(r));
    } else if ((tail(vnames) === null)) {
      const rz = xaAirLEmitInt(0n, st);
      const r = xaAirLEmit1("v", "val", "h.add", [[sym("var"), head(vnames)], [sym("var"), head(rz)]], tail(rz));
      return xaAirLReturn([sym("ok"), head(r)], nth(0n, data), nth(1n, data), kstk, tail(r));
    } else {
      const r = xaAirLFoldArith("h.add", vnames, st);
      return xaAirLReturn([sym("ok"), head(r)], nth(0n, data), nth(1n, data), kstk, tail(r));
    }
  } else if (al_eq(tag, sym("prim-sub"))) {
    if ((tail(vnames) === null)) {
      const rz = xaAirLEmitInt(0n, st);
      const r = xaAirLEmit1("v", "val", "h.sub", [[sym("var"), head(rz)], [sym("var"), head(vnames)]], tail(rz));
      return xaAirLReturn([sym("ok"), head(r)], nth(0n, data), nth(1n, data), kstk, tail(r));
    } else {
      const r = xaAirLFoldArith("h.sub", vnames, st);
      return xaAirLReturn([sym("ok"), head(r)], nth(0n, data), nth(1n, data), kstk, tail(r));
    }
  } else if (al_eq(tag, sym("prim-mul"))) {
    if ((vnames === null)) {
      const r = xaAirLEmitInt(1n, st);
      return xaAirLReturn([sym("ok"), head(r)], nth(0n, data), nth(1n, data), kstk, tail(r));
    } else if ((tail(vnames) === null)) {
      const ro = xaAirLEmitInt(1n, st);
      const r = xaAirLEmit1("v", "val", "h.mul", [[sym("var"), head(vnames)], [sym("var"), head(ro)]], tail(ro));
      return xaAirLReturn([sym("ok"), head(r)], nth(0n, data), nth(1n, data), kstk, tail(r));
    } else {
      const r = xaAirLFoldArith("h.mul", vnames, st);
      return xaAirLReturn([sym("ok"), head(r)], nth(0n, data), nth(1n, data), kstk, tail(r));
    }
  } else if (al_eq(tag, sym("prim-div"))) {
    const r = xaAirLFoldBinopLoop("h.div", head(vnames), tail(vnames), st);
    return xaAirLReturn([sym("ok"), head(r)], nth(0n, data), nth(1n, data), kstk, tail(r));
  } else if (al_eq(tag, sym("prim-fxsub"))) {
    if ((tail(vnames) === null)) {
      const rz = xaAirLEmitInt(0n, st);
      const r = xaAirLEmit1("v", "val", "h.fx.sub", [[sym("var"), head(rz)], [sym("var"), head(vnames)]], tail(rz));
      return xaAirLReturn([sym("ok"), head(r)], nth(0n, data), nth(1n, data), kstk, tail(r));
    } else {
      const r = xaAirLEmit1("v", "val", "h.fx.sub", xaAirLMapVars(vnames, null), st);
      return xaAirLReturn([sym("ok"), head(r)], nth(0n, data), nth(1n, data), kstk, tail(r));
    }
  } else {
    return null;
  }
}

/** Collection primitive completion for finished call arguments, building lists, strings, and maps. */
// local
function xaAirLFinishArgsColl(tag: unknown, data: unknown, vnames: unknown, kstk: unknown, st: unknown): unknown {
  if (al_eq(tag, sym("prim-list"))) {
    if ((vnames === null)) {
      const rn = xaAirLEmitNil(st);
      return xaAirLReturn([sym("ok"), head(rn)], nth(0n, data), nth(1n, data), kstk, tail(rn));
    } else {
      const rn = xaAirLEmitNil(st);
      const rl = xaAirLBuildListLoop(reverse(vnames), head(rn), tail(rn));
      return xaAirLReturn([sym("ok"), head(rl)], nth(0n, data), nth(1n, data), kstk, tail(rl));
    }
  } else if (al_eq(tag, sym("prim-cat"))) {
    if ((vnames === null)) {
      const r = xaAirLEmitStrConst("", st);
      return xaAirLReturn([sym("ok"), head(r)], nth(0n, data), nth(1n, data), kstk, tail(r));
    } else if ((tail(vnames) === null)) {
      const re = xaAirLEmitStrConst("", st);
      const rc = xaAirLEmit1("s", "val", "h.str.cat", [[sym("var"), head(vnames)], [sym("var"), head(re)]], tail(re));
      return xaAirLReturn([sym("ok"), head(rc)], nth(0n, data), nth(1n, data), kstk, tail(rc));
    } else {
      const r = xaAirLEmit1("v", "val", "h.str.cat", xaAirLMapVars(vnames, null), st);
      return xaAirLReturn([sym("ok"), head(r)], nth(0n, data), nth(1n, data), kstk, tail(r));
    }
  } else if (al_eq(tag, sym("prim-map"))) {
    const rm = xaAirLEmit1("m", "val", "call.rt", [[sym("imm-sym"), "rt_b_make_map"]], st);
    const rp = xaAirLBuildMapLoop(vnames, head(rm), tail(rm));
    return xaAirLReturn([sym("ok"), head(rp)], nth(0n, data), nth(1n, data), kstk, tail(rp));
  } else {
    return null;
  }
}

/** Foreign and external call completion for finished call arguments, including error traps. */
// local
function xaAirLFinishArgsFfiExt(tag: unknown, data: unknown, vnames: unknown, kstk: unknown, st: unknown): unknown {
  if (al_eq(tag, sym("prim-ffi-null-ptr"))) {
    const r = xaAirLEmitInt(0n, st);
    return xaAirLReturn([sym("ok"), head(r)], nth(0n, data), nth(1n, data), kstk, tail(r));
  } else if (al_eq(tag, sym("prim-ffi-ptr-null-p"))) {
    const rz = xaAirLEmitInt(0n, st);
    const rc = xaAirLEmit1("c", "b1", "h.eq", [[sym("var"), head(vnames)], [sym("var"), head(rz)]], tail(rz));
    const rb = xaAirLB1ToVal(head(rc), tail(rc));
    return xaAirLReturn([sym("ok"), head(rb)], nth(0n, data), nth(1n, data), kstk, tail(rb));
  } else if (al_eq(tag, sym("call-ext"))) {
    const csym = nth(0n, data);
    const params = nth(1n, data);
    const rty = nth(2n, data);
    const inTail = nth(3n, data);
    const wantMv = nth(4n, data);
    const st0 = xaAirLEmitFfiSbGate(xaAirLStAddCap(st, 512n));
    const mr = xaAirLExtMarshalArgs(vnames, params, null, 0n, st0);
    const rawOps = nth(0n, mr);
    const cstrCnt = nth(1n, mr);
    const st1 = nth(2n, mr);
    const cargs = cons([sym("imm-sym"), csym], cons([sym("imm-i"), 0n], rawOps));
    const attrs = [["cap", "ffi"]];
    const cr = xaAirLExtEmitCall(rty, cargs, attrs, st1);
    const rawRet = head(cr);
    const st2 = xaAirLExtEmitCleanups(cstrCnt, tail(cr));
    const ur = xaAirLExtUnmarshalRet(rty, rawRet, st2);
    return xaAirLReturn([sym("ok"), head(ur)], inTail, wantMv, kstk, tail(ur));
  } else if (al_eq(tag, sym("prim-error"))) {
    if ((vnames === null)) {
      const rm = xaAirLEmitStrConst("error", st);
      const st1 = xaAirLCloseBlk(
        xaAirMkTerm("trap", [[sym("imm-sym"), "user"], [sym("var"), head(rm)]], null, null),
        tail(rm)
      );
      return xaAirLCont([sym("term")], kstk, st1);
    } else {
      const st1 = xaAirLCloseBlk(
        xaAirMkTerm("trap", cons([sym("imm-sym"), "user"], xaAirLMapVars(vnames, null)), null, null),
        st
      );
      return xaAirLCont([sym("term")], kstk, st1);
    }
  } else {
    return null;
  }
}

/** Raw struct and element reference completion for finished call arguments, using checked or known offsets. */
// local
function xaAirLFinishArgsRaw(tag: unknown, data: unknown, vnames: unknown, kstk: unknown, st: unknown): unknown {
  if (al_eq(tag, sym("raw-f64-struct"))) {
    const r = xaAirLEmitRawF64Struct(nth(0n, data), vnames, st);
    return xaAirLReturn([sym("ok"), head(r)], nth(1n, data), nth(2n, data), kstk, tail(r));
  } else if (al_eq(tag, sym("raw-i64-struct"))) {
    const r = xaAirLEmitRawI64Struct(nth(0n, data), vnames, st);
    return xaAirLReturn([sym("ok"), head(r)], nth(1n, data), nth(2n, data), kstk, tail(r));
  } else if (al_eq(tag, sym("raw-f64-ref"))) {
    const ci = nth(0n, data);
    if (numberp(ci)) {
      const r = (
        al_truthy(nth(3n, data))
          ? xaAirLEmitRawKnownF64Ref(nth(0n, vnames), ci, st)
          : xaAirLEmitRawCheckedRef(120n, nth(0n, vnames), ci, st)
      );
      return xaAirLReturn([sym("ok"), head(r)], nth(1n, data), nth(2n, data), kstk, tail(r));
    } else {
      const r = xaAirLEmit1(
        "rr",
        "val",
        "call.rt",
        cons([sym("imm-sym"), "rt_b_vec_ref"], xaAirLMapVars(vnames, null)),
        st
      );
      return xaAirLReturn([sym("ok"), head(r)], nth(1n, data), nth(2n, data), kstk, tail(r));
    }
  } else if (al_eq(tag, sym("raw-i64-ref"))) {
    const ci = nth(0n, data);
    if (numberp(ci)) {
      const r = (
        al_truthy(nth(3n, data))
          ? xaAirLEmitRawKnownI64Ref(nth(0n, vnames), ci, st)
          : xaAirLEmitRawCheckedRef(152n, nth(0n, vnames), ci, st)
      );
      return xaAirLReturn([sym("ok"), head(r)], nth(1n, data), nth(2n, data), kstk, tail(r));
    } else {
      const r = xaAirLEmit1(
        "rr",
        "val",
        "call.rt",
        cons([sym("imm-sym"), "rt_b_vec_ref"], xaAirLMapVars(vnames, null)),
        st
      );
      return xaAirLReturn([sym("ok"), head(r)], nth(1n, data), nth(2n, data), kstk, tail(r));
    }
  } else {
    return null;
  }
}

/** True when `rt-name` is a provably non-allocating `ext-bytes` or `mut-bytes` runtime leaf eligible for `(attr nogc t)`. */
// local
function xaAirLExtBytesNogcRtP(rtName: unknown): unknown {
  return (
    al_equal(rtName, "rt_ext_bytes_len") ||
    (
      al_equal(rtName, "rt_ext_bytes_u8_at") ||
      (
        al_equal(rtName, "rt_ext_bytes_u16_at") ||
        (
          al_equal(rtName, "rt_ext_bytes_u32_at") ||
          (
            al_equal(rtName, "rt_ext_bytes_eq") ||
            (
              al_equal(rtName, "rt_ext_bytes_eq_str_at") ||
              (
                al_equal(rtName, "rt_ext_bytes_cmp_str_range") ||
                (
                  al_equal(rtName, "rt_ext_bytes_crc32c") ||
                  (
                    al_equal(rtName, "rt_mut_bytes_len") ||
                    (
                      al_equal(rtName, "rt_mut_bytes_u8_at") ||
                      (
                        al_equal(rtName, "rt_mut_bytes_u16_at") ||
                        (
                          al_equal(rtName, "rt_mut_bytes_u32_at") ||
                          (
                            al_equal(rtName, "rt_mut_bytes_set_u8") ||
                            (
                              al_equal(rtName, "rt_mut_bytes_set_u16") ||
                              (
                                al_equal(rtName, "rt_mut_bytes_set_u32") ||
                                (
                                  al_equal(rtName, "rt_mut_bytes_set_i64") ||
                                  (
                                    al_equal(rtName, "rt_mut_bytes_fill") ||
                                    (
                                      al_equal(rtName, "rt_mut_bytes_copy_from") ||
                                      (
                                        al_equal(rtName, "rt_mut_bytes_swizzle4") ||
                                        (
                                          al_equal(rtName, "rt_mut_bytes_color_conv") ||
                                          (
                                            al_equal(rtName, "rt_mut_bytes_png_unfilter") ||
                                            al_equal(rtName, "rt_mut_bytes_yuv420_to_rgba")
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

/** Runtime call completion for finished call arguments, choosing tail, multi-value, FFI, and plain call emission. */
// local
function xaAirLFinishArgsCallRt(data: unknown, vnames: unknown, kstk: unknown, st: unknown): unknown {
  const rtName = nth(0n, data);
  const cap = nth(1n, data);
  const inTail = nth(2n, data);
  const wantMv = nth(3n, data);
  const xattrs0 = xaAirLNthOrNil(data, 4n);
  const xattrs = (al_truthy(xaAirLExtBytesNogcRtP(rtName)) ? cons(["nogc", true], xattrs0) : xattrs0);
  const attrs = ((cap === null) ? xattrs : cons(["cap", cap], xattrs));
  const st1 = ((cap === null) ? st : xaAirLStAddCap(st, xaAirCapBit(cap)));
  const mvRtP = (
    al_equal(rtName, "rt_b_apply") ||
    (al_equal(rtName, "rt_b_funcall") || al_equal(rtName, "rt_ffi_f64_dot_norm_ptr"))
  );
  const rcnt = xaAirLStRetcnt(st1);
  const effMv0 = (
    (al_truthy(inTail) && (xaAirLRetcntCapacity(rcnt) > wantMv))
      ? xaAirLRetcntCapacity(rcnt)
      : wantMv
  );
  const effMv = ((al_equal(rtName, "rt_ffi_f64_dot_norm_ptr") && (effMv0 < 2n)) ? 2n : effMv0);
  const callArgs = cons([sym("imm-sym"), rtName], xaAirLMapVars(vnames, null));
  const tg = xaAirLTailRetguardKind(st1);
  const tgOk = (al_bool((tg === null)) || stringp(tg));
  if ((al_equal(rtName, "rt_ffi_ext_bytes_wrap") &&
    al_truthy(xaSbHasP(" ?wasm", xaAirLStFnsigs(st1))))) {
    return xaAirLCont([sym("err"), "ffi-ext-bytes-wrap is not supported on wasm32"], kstk, st1);
  } else if ((al_equal(rtName, "rt_b_funcall") && pairp(vnames) && (xaListLen(tail(vnames)) > 1030n))) {
    return xaAirLCont([sym("err"), "Too many call arguments (max 1030)"], kstk, st1);
  } else if ((al_equal(rtName, "rt_b_funcall") &&
    pairp(vnames) &&
    al_truthy(inTail) &&
    al_truthy(tgOk) &&
    (xaAirLStAdepth(st1) === 0n) &&
    (xaAirLStCstack(st1) === null))) {
    const a0 = ((cap === null) ? [["pure", true]] : null);
    const a1 = (stringp(tg) ? cons(["ret-guard", tg], a0) : a0);
    const st2 = xaAirLCloseBlk(xaAirMkTerm("tailcall.clo", xaAirLMapVars(vnames, null), null, a1), st1);
    return xaAirLCont([sym("term")], kstk, st2);
  } else if ((al_truthy(mvRtP) &&
    al_truthy(inTail) &&
    al_truthy(tgOk) &&
    (xaAirLStAdepth(st1) === 0n) &&
    (xaAirLStCstack(st1) === null))) {
    const a1 = (stringp(tg) ? cons(["ret-guard", tg], attrs) : attrs);
    const st2 = xaAirLCloseBlk(xaAirMkTerm("tailcall.rt", callArgs, null, a1), st1);
    return xaAirLCont([sym("term")], kstk, st2);
  } else if ((al_truthy(mvRtP) && (effMv > 8n))) {
    return xaAirLCont([sym("err"), "air-lower: call.rt exceeds max 8 return values"], kstk, st1);
  } else if ((al_truthy(mvRtP) && (effMv > 1n))) {
    const r = xaAirLEmitMv("r", effMv, "call.rt", callArgs, attrs, st1);
    return xaAirLReturn([sym("mv"), head(r), null, "call"], inTail, wantMv, kstk, tail(r));
  } else if ((al_truthy(xaAirLFfiInlineP(rtName)) &&
    (!(al_equal(rtName, "rt_ffi_ptr_add") && al_truthy(xaSbHasP(" ?wasm", xaAirLStFnsigs(st1))))))) {
    const r = xaAirLEmitFfiScalar(rtName, vnames, st1);
    return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
  } else {
    const svr = xaVlinSvTryCallRt(rtName, vnames, st1);
    if ((!(svr === null))) {
      return xaAirLReturn([sym("ok"), head(svr)], inTail, wantMv, kstk, tail(svr));
    } else {
      const r = xaAirLEmit1Attrs("r", "val", "call.rt", callArgs, attrs, st1);
      const st2 = xaVlinSvNoteRtRes(rtName, vnames, head(r), tail(r));
      return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, st2);
    }
  }
}

/** Direct function call completion for finished call arguments, covering self tail calls, guarded tail calls, and multi-value returns. */
// local
function xaAirLFinishArgsCallFn(data: unknown, vnames: unknown, kstk: unknown, st: unknown): unknown {
  const fname = nth(0n, data);
  const retcnt = nth(1n, data);
  const fcaps = nth(2n, data);
  const inTail = nth(3n, data);
  const wantMv = nth(4n, data);
  const calleeRg = nth(5n, data);
  const rcc = nth(7n, data);
  const st00 = xaAirLStAddCap(st, fcaps);
  const effTail = (
    al_truthy(inTail)
      ? (al_bool((xaAirLStAdepth(st00) === 0n)) && al_bool((xaAirLStCstack(st00) === null)))
      : null
  );
  const hasRg = al_bool((!(al_truthy(xaAirLRetGuardsCoveredP(xaAirLStRetguards(st00), calleeRg)))));
  const selfTgt = xaAirLStSelftgt(st00);
  const selfP = (
    al_truthy(effTail)
      ? (al_equal(fname, xaAirLStFn(st00)) && al_bool((xaListLen(vnames) === xaAirLStArity(st00))))
      : null
  );
  const cvr = (
    ((rcc === null) || al_truthy(selfP))
      ? cons(xaAirLMapVars(vnames, null), st00)
      : xaAirLRccConvArgs(vnames, head(rcc), st00, null)
  );
  const vargs = head(cvr);
  const st0 = tail(cvr);
  const calleeRty = ((rcc === null) ? "val" : tail(rcc));
  const rtyOk = al_equal(calleeRty, xaAirLRccCurRty(st0));
  const tg = xaAirLTailRetguardKind(st0);
  const bm = xaBorUtblBmask(xaAirLDualRoot(fname, xaAirLStFnsigs(st0)), xaAirLNthOrNil(xaAirLStFbip(st0), 5n));
  const battrs = ((bm > 0n) ? [["bmask", bm]] : null);
  if ((xaListLen(vnames) > 1030n)) {
    return xaAirLCont([sym("err"), "Too many call arguments (max 1030)"], kstk, st0);
  } else if ((retcnt > 8n)) {
    return xaAirLCont(
      [sym("err"), ("air-lower: call exceeds max 8 return values calling " + fname)],
      kstk,
      st0
    );
  } else if (al_truthy(selfP)) {
    const pguards = xaAirLStPguards(st0);
    const pgr = ((pguards === null) ? cons(vnames, st0) : xaAirLApplyPguardsLoop(vnames, pguards, st0, null));
    const sr = (
      (rcc === null)
        ? cons(xaAirLMapVars(head(pgr), null), tail(pgr))
        : xaAirLRccConvArgs(head(pgr), head(rcc), tail(pgr), null)
    );
    const cvargs = head(sr);
    return xaAirLCont([sym("term")], kstk, xaAirLS1SelfJump(vnames, cvargs, selfTgt, tail(sr)));
  } else if ((pairp(xaAirLNthOrNil(data, 8n)) &&
    (retcnt === 1n) &&
    (rcc === null) &&
    (xaListLen(vnames) === 1n))) {
    const r = xaAirLEmitSaccInline(fname, xaAirLNthOrNil(data, 8n), head(vnames), st0);
    return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
  } else if (((retcnt === 1n) &&
    (rcc === null) &&
    (xaListLen(vnames) === 3n) &&
    al_truthy(xaAirLStdGetorCallP(fname, xaAirLStFnsigs(st0))))) {
    const r = xaAirLEmit1Attrs(
      "r",
      "val",
      "call",
      cons([sym("imm-sym"), fname], vargs),
      [["std-getor", true]],
      st0
    );
    return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
  } else if ((al_truthy(effTail) &&
    (!al_truthy(hasRg)) &&
    al_truthy(rtyOk) &&
    ((retcnt === xaAirLStRetcnt(st0)) ||
      ((retcnt >= 0n) && ((xaAirLStRetcnt(st0) < 0n) || (retcnt <= xaAirLStRetcnt(st0))))))) {
    const st1 = xaAirLCloseBlk(xaAirMkTerm("tailcall", cons([sym("imm-sym"), fname], vargs), null, null), st0);
    return xaAirLCont([sym("term")], kstk, st1);
  } else if ((al_truthy(effTail) && stringp(tg) && al_truthy(rtyOk))) {
    const st1 = xaAirLCloseBlk(
      xaAirMkTerm("tailcall", cons([sym("imm-sym"), fname], vargs), null, [["ret-guard", tg]]),
      st0
    );
    return xaAirLCont([sym("term")], kstk, st1);
  } else if ((retcnt === 0n)) {
    const st1 = (
      (battrs === null)
        ? xaAirLEmit0("call", cons([sym("imm-sym"), fname], vargs), st0)
        : xaAirLEmitInst(
          xaAirMkInst(null, "call", cons([sym("imm-sym"), fname], vargs), null, null, battrs),
          st0
        )
    );
    return xaAirLReturn([sym("mv"), null], inTail, wantMv, kstk, st1);
  } else if (((retcnt === 1n) && al_equal(calleeRty, "f64"))) {
    const r = xaAirLEmit1Attrs("rf", "f64", "call", cons([sym("imm-sym"), fname], vargs), battrs, st0);
    const b = xaAirLEmit1Facts("r", "val", "h.f64.box", [[sym("var"), head(r)]], [["kind", "f64"]], tail(r));
    return xaAirLReturn([sym("ok"), head(b)], inTail, wantMv, kstk, tail(b));
  } else if ((retcnt === 1n)) {
    const rg0 = ((pairp(calleeRg) && (tail(calleeRg) === null)) ? head(calleeRg) : null);
    const r = xaAirLEmitCall1Attrs(fname, vargs, rg0, battrs, st0);
    return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, xaVlinSvNoteRetguard(head(r), rg0, xaAirLSaccNote(head(r), rg0, tail(r))));
  } else {
    const r = xaAirLEmitMv(
      "r",
      xaAirLRetcntCapacity(retcnt),
      "call",
      cons([sym("imm-sym"), fname], vargs),
      ((al_truthy(nth(6n, data)) && (retcnt >= 2n)) ? cons(["mv-exact", true], battrs) : battrs),
      st0
    );
    return xaAirLReturn([sym("mv"), head(r), null, ((retcnt < 0n) ? "call" : null)], inTail, wantMv, kstk, tail(r));
  }
}

/** Verifier-valid fact a single-value return guard descriptor proves for every value its callee returns, or nil. */
export function xaAirLRetguardFact(rg0: unknown): unknown {
  if (stringp(rg0)) {
    if (al_equal(rg0, "fix")) {
      return "fix";
    } else if (al_truthy(xaAirLGkIntP(rg0))) {
      return null;
    } else if ((!(xaAirKindInfo(rg0) === null))) {
      return ["kind", rg0];
    } else {
      return null;
    }
  } else if (pairp(rg0)) {
    if ((al_eq(head(rg0), sym("tup")) ||
      al_eq(head(rg0), sym("struct")) ||
      al_eq(head(rg0), sym("adt")) ||
      al_eq(head(rg0), sym("pvec")))) {
      return ["kind", "vec"];
    } else if (al_eq(head(rg0), sym("tvec"))) {
      return ["kind", nth(1n, rg0)];
    } else if (al_truthy(xaAirLGkRecP(rg0))) {
      return ["kind", "map"];
    } else if (al_eq(head(rg0), sym("raw-f64-struct"))) {
      return ["kind", "raw-f64-struct"];
    } else if (al_eq(head(rg0), sym("raw-i64-struct"))) {
      return ["kind", "raw-i64-struct"];
    } else if ((al_truthy(xaAirLGkSymlitP(rg0)) ||
      (al_truthy(xaAirLGkOrP(rg0)) && al_truthy(xaAirLCwAllSymlitP(tail(rg0)))))) {
      return ["kind", "symbol"];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Emit a direct single-value `call` whose result carries the fact its callee's return guard `rg0` proves, plus `attrs`. */
export function xaAirLEmitCall1Attrs(fname: unknown, vargs: unknown, rg0: unknown, attrs: unknown, st: unknown): unknown {
  const rfact = xaAirLRetguardFact(rg0);
  const cargs = cons([sym("imm-sym"), fname], vargs);
  if ((attrs === null)) {
    if ((rfact === null)) {
      return xaAirLEmit1("r", "val", "call", cargs, st);
    } else {
      return xaAirLEmit1Facts("r", "val", "call", cargs, [rfact], st);
    }
  } else if ((rfact === null)) {
    return xaAirLEmit1Attrs("r", "val", "call", cargs, attrs, st);
  } else {
    const vr = xaAirLFreshValLoop("r", xaAirLStVid(st), xaAirLStUsed(st));
    const vn = head(vr);
    const ins = xaAirMkInst([[vn, "val"]], "call", cargs, [rfact], null, attrs);
    return cons(vn, xaAirLStSetVidInst(st, tail(vr), ins));
  }
}

/** Emit a direct single-value `call` whose result carries the fact its callee's return guard `rg0` proves. */
export function xaAirLEmitCall1(fname: unknown, vargs: unknown, rg0: unknown, st: unknown): unknown {
  return xaAirLEmitCall1Attrs(fname, vargs, rg0, null, st);
}

/** Key of the known-struct map entry proving that SSA value `v` is an exact boxed struct `(nf . tag)`. */
export function xaAirLSaccKey(v: unknown): unknown {
  return (v + " st");
}

/**
 * Record that SSA value `v` passed the boxed struct guard `rg0` (a `(struct nf tag)` descriptor), so later -O2
 * accessor inlining on `v` skips its shape test; any other descriptor leaves the state unchanged.
 */
export function xaAirLSaccNote(v: unknown, rg0: unknown, st: unknown): unknown {
  if ((stringp(v) && pairp(rg0) && al_eq(head(rg0), sym("struct")))) {
    const km = xaAirLNthOrNil(xaAirLStFbip(st), 2n);
    return xaAirLStSetFbipAt(
      st,
      2n,
      xaSbPut(xaAirLSaccKey(v), cons(nth(1n, rg0), nth(2n, rg0)), ((km === null) ? new Map() : km))
    );
  } else {
    return st;
  }
}

/** True when SSA value `v` is proven to be a boxed struct with `nf` fields and tag `tag` in the current function. */
export function xaAirLSaccProvenP(v: unknown, nf: unknown, tag: unknown, st: unknown): unknown {
  const km = xaAirLNthOrNil(xaAirLStFbip(st), 2n);
  const hit = (((km === null) || (!stringp(v))) ? null : xaSbGetVal(xaAirLSaccKey(v), km));
  return (pairp(hit) && (al_equal(head(hit), nf) && al_equal(tail(hit), tag)));
}

/**
 * Refine field value `v` at the head of the block its return-guard test `rg0` passed into with the fact that guard
 * proves (pinned `h.refine`), so the accessor's join keeps it. Returns `(value . st)`.
 */
export function xaAirLSaccRefineField(v: unknown, rg0: unknown, st: unknown): unknown {
  const f = xaAirLRetguardFact(rg0);
  if ((f === null)) {
    return cons(v, st);
  } else {
    return xaAirLEmit1("sarf", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), f]], st);
  }
}

/**
 * Load field slot `k` of `obj` (a value of `vec` kind) into a fresh block: the current block jumps to it and its
 * leading pinned `h.refine` gives the constant-offset load an in-bounds `vec` base. Returns `(field . st)`.
 */
export function xaAirLSaccLoad(obj: unknown, k: unknown, st: unknown): unknown {
  const bf = xaAirLFreshBlk("safl_", st);
  const st1 = (() => {
    const __th_1 = tail(bf);
    const __th_2 = xaAirLCloseBlk(xaAirMkTerm("jump", [[sym("blk-ref"), head(bf), null]], null, null), __th_1);
    return xaAirLOpenBlk(head(bf), null, null, __th_2);
  })();
  const rr = xaAirLEmit1("sar", "val", "h.refine", [[sym("var"), obj], [sym("imm-fact"), ["kind", "vec"]]], st1);
  return xaAirLEmit1(
    "saf",
    "val",
    "l.load",
    [
      [sym("imm-type"), "val"],
      [sym("var"), head(rr)],
      [sym("imm-i"), al_wrap((11n + al_wrap((8n * k))))]
    ],
    tail(rr)
  );
}

/**
 * Inline an accessor call on an `obj` proven to be its exact struct: a constant-offset load checked by the accessor's
 * own return guard, whose failure raises the same `Type error` in place. Returns `(result . st)`.
 */
export function xaAirLEmitSaccProven(k: unknown, rg0: unknown, obj: unknown, st: unknown): unknown {
  const fr = xaAirLSaccLoad(obj, k, st);
  const gr = ((rg0 === null) ? fr : xaAirLEmitOneRetguardNonopt(head(fr), rg0, tail(fr)));
  return cons(head(gr), xaAirLSaccNote(head(gr), rg0, tail(gr)));
}

/**
 * Inline an accessor call on an unproven `obj`: the accessor's struct shape test, a constant-offset load and its
 * return-guard test; any failing test calls the accessor itself on a cold path, which raises exactly its own error.
 * Returns `(result . st)`.
 */
export function xaAirLEmitSaccChecked(fname: unknown, k: unknown, nf: unknown, tag: unknown, rg0: unknown, obj: unknown, st: unknown): unknown {
  const bfld = xaAirLFreshBlk("sash_", st);
  const bok = xaAirLFreshBlk("saok_", tail(bfld));
  const bslow = xaAirLFreshBlk("sasl_", tail(bok));
  const bj = xaAirLFreshBlk("saj_", tail(bslow));
  const sr = xaAirLEmitStructRetguard(obj, [sym("struct"), nf, tag], head(bfld), head(bslow), tail(bj));
  const fr = xaAirLSaccLoad(head(sr), k, xaAirLOpenBlk(head(bfld), null, null, tail(sr)));
  const gr = (
    (rg0 === null)
      ? xaAirLEmitGuardJump(head(fr), head(bok), tail(fr))
      : xaAirLEmitGuardTestBr(head(fr), rg0, head(bok), head(bslow), tail(fr))
  );
  const vr = xaAirLSaccRefineField(head(fr), rg0, xaAirLOpenBlk(head(bok), null, null, tail(gr)));
  const st1 = xaAirLCloseBlk(
    xaAirMkTerm("jump", [[sym("blk-ref"), head(bj), [[sym("var"), head(vr)]]]], null, null),
    tail(vr)
  );
  const cr = xaAirLEmitCall1(fname, [[sym("var"), obj]], rg0, xaAirLOpenBlk(head(bslow), null, ["cold"], st1));
  const st2 = xaAirLCloseBlk(
    xaAirMkTerm("jump", [[sym("blk-ref"), head(bj), [[sym("var"), head(cr)]]]], null, null),
    tail(cr)
  );
  const resr = xaAirLFreshVal("sav_", st2);
  const st3 = xaAirLOpenBlk(head(bj), [[head(resr), "val", null]], null, tail(resr));
  return cons(head(resr), xaAirLSaccNote(head(resr), rg0, st3));
}

/**
 * Inline an -O2 call to the boxed struct field accessor `fname` described by `sacc` `(k nf tag rguards)` on `obj`,
 * skipping the struct shape test when `obj` is proven to be that struct. Returns `(result . st)`.
 */
export function xaAirLEmitSaccInline(fname: unknown, sacc: unknown, obj: unknown, st: unknown): unknown {
  const k = nth(0n, sacc);
  const nf = nth(1n, sacc);
  const tag = nth(2n, sacc);
  const rgs = nth(3n, sacc);
  const rg0 = (pairp(rgs) ? head(rgs) : null);
  if (al_truthy(xaAirLSaccProvenP(obj, nf, tag, st))) {
    return xaAirLEmitSaccProven(k, rg0, obj, st);
  } else {
    return xaAirLEmitSaccChecked(fname, k, nf, tag, rg0, obj, st);
  }
}

/** Closure call completion for finished call arguments, choosing tail, multi-value, and plain closure call emission. */
// local
function xaAirLFinishArgsCallClo(data: unknown, vnames: unknown, kstk: unknown, st: unknown): unknown {
  const inTail = nth(0n, data);
  const wantMv = nth(1n, data);
  const pureOk = xaAirLPureCloOkP(st);
  const st0 = (al_truthy(pureOk) ? st : xaAirLStAddCap(st, 256n));
  const effTail = (
    al_truthy(inTail)
      ? (al_bool((xaAirLStAdepth(st0) === 0n)) && al_bool((xaAirLStCstack(st0) === null)))
      : null
  );
  const tg = xaAirLTailRetguardKind(st0);
  const vargs = xaAirLMapVars(vnames, null);
  const cattrs = xaAirLCloCallAttrs(st0);
  if ((pairp(vnames) && (xaListLen(tail(vnames)) > 1030n))) {
    return xaAirLCont([sym("err"), "Too many call arguments (max 1030)"], kstk, st0);
  } else if ((wantMv > 8n)) {
    return xaAirLCont([sym("err"), "air-lower: h.mv.call exceeds max 8 return values"], kstk, st0);
  } else if ((al_truthy(effTail) && ((tg === null) || stringp(tg)))) {
    const tattrs = (stringp(tg) ? cons(["ret-guard", tg], cattrs) : cattrs);
    const st1 = xaAirLCloseBlk(xaAirMkTerm("tailcall.clo", vargs, null, tattrs), st0);
    return xaAirLCont([sym("term")], kstk, st1);
  } else if ((wantMv > 1n)) {
    const r = xaAirLEmitMv("r", wantMv, "h.mv.call", vargs, cattrs, st0);
    return xaAirLReturn([sym("mv"), head(r), null, "call"], inTail, wantMv, kstk, tail(r));
  } else {
    const r = xaAirLEmit1Attrs("r", "val", "call.clo", vargs, cattrs, st0);
    return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
  }
}

/**
 * Emit the AIR-H instruction or terminator for a planned primitive, raw-struct op, direct call, runtime
 * call, or closure call after all arguments are evaluated.
 */
export function xaAirLFinishArgs(tag: unknown, data: unknown, vnames: unknown, env: unknown, kstk: unknown, st: unknown): unknown {
  if ((al_eq(tag, sym("values")) ||
    al_eq(tag, sym("prim-h")) ||
    al_eq(tag, sym("prim-pair2")) ||
    al_eq(tag, sym("prim-null")) ||
    al_eq(tag, sym("prim-is")) ||
    al_eq(tag, sym("val-cmp")))) {
    return xaAirLFinishArgsSimple(tag, data, vnames, kstk, st);
  } else if ((al_eq(tag, sym("prim-add")) ||
    al_eq(tag, sym("prim-sub")) ||
    al_eq(tag, sym("prim-mul")) ||
    al_eq(tag, sym("prim-div")) ||
    al_eq(tag, sym("prim-fxsub")))) {
    return xaAirLFinishArgsArith(tag, data, vnames, kstk, st);
  } else if ((al_eq(tag, sym("prim-list")) || al_eq(tag, sym("prim-cat")) || al_eq(tag, sym("prim-map")))) {
    return xaAirLFinishArgsColl(tag, data, vnames, kstk, st);
  } else if (al_eq(tag, sym("prim-call-rt"))) {
    return xaAirLFinishArgsCallRt(data, vnames, kstk, st);
  } else if ((al_eq(tag, sym("prim-ffi-null-ptr")) ||
    al_eq(tag, sym("prim-ffi-ptr-null-p")) ||
    al_eq(tag, sym("call-ext")) ||
    al_eq(tag, sym("prim-error")))) {
    return xaAirLFinishArgsFfiExt(tag, data, vnames, kstk, st);
  } else if ((al_eq(tag, sym("raw-f64-struct")) ||
    al_eq(tag, sym("raw-i64-struct")) ||
    al_eq(tag, sym("raw-f64-ref")) ||
    al_eq(tag, sym("raw-i64-ref")))) {
    return xaAirLFinishArgsRaw(tag, data, vnames, kstk, st);
  } else if (al_eq(tag, sym("call-fn"))) {
    return xaAirLFinishArgsCallFn(data, vnames, kstk, st);
  } else {
    return xaAirLFinishArgsCallClo(data, vnames, kstk, st);
  }
}

/**
 * Evaluate call argument expressions left-to-right via the continuation stack and append pre-evaluated
 * trailing values (used by `->>`).
 */
export function xaAirLEvalArgsLast(exprs: unknown, lastVs: unknown, env: unknown, tag: unknown, data: unknown, kstk: unknown, st: unknown): unknown {
  if ((exprs === null)) {
    return xaAirLFinishArgs(tag, data, lastVs, env, kstk, st);
  } else {
    return xaAirLEval(
      head(exprs),
      env,
      null,
      1n,
      cons([sym("args-next"), tail(exprs), env, null, tag, data, lastVs], kstk),
      st
    );
  }
}

/** Evaluate call argument expressions left-to-right before dispatching to `xa-air-l-finish-args`. */
export function xaAirLEvalArgs(exprs: unknown, env: unknown, tag: unknown, data: unknown, kstk: unknown, st: unknown): unknown {
  return xaAirLEvalArgsLast(exprs, null, env, tag, data, kstk, st);
}

/**
 * Check whether a symbol passed as the callee to `apply`/`funcall` resolves to a statically known user
 * function or non-higher-order builtin whose exact capabilities are verified directly on `h.clo.new`.
 */
export function xaAirLDirectCalleeSymP(s: unknown, env: unknown, fnSigs: unknown): unknown {
  if (((!symbolp(s)) || al_eq(s, true))) {
    return null;
  } else {
    const raw = symbolToString(s);
    const isAlias = xaBiAliasP(raw);
    const nm = (al_truthy(isAlias) ? xaBiName(raw) : raw);
    if (al_truthy(isAlias)) {
      return (al_truthy(xaAirLBuiltinSymP(nm)) ? al_bool((xaFncapHoKind(nm) === null)) : null);
    } else if (al_truthy(xaSbHasP(nm, env))) {
      return null;
    } else if (al_truthy(xaSbHasP(nm, fnSigs))) {
      return true;
    } else if (al_truthy(xaAirLBuiltinSymP(nm))) {
      return al_bool((xaFncapHoKind(nm) === null));
    } else {
      return null;
    }
  }
}

/**
 * Check whether a `funcall`/`apply` callee expression is a statically known non-HO symbol or unshadowed inline
 * `lambda` whose capabilities are checked directly on its `h.clo.new`.
 */
export function xaAirLDirectCalleeP(s: unknown, env: unknown, fnSigs: unknown): unknown {
  return al_or(
    xaAirLDirectCalleeSymP(s, env, fnSigs),
    () => (
      pairp(s)
        ? (
          al_truthy(xaAirProperListP(s))
            ? (
              al_truthy(xaAirLSymEq(head(s), "lambda"))
                ? (pairp(tail(s)) ? xaAirLKwFreeP("lambda", env, fnSigs) : null)
                : null
            )
            : null
        )
        : null
    )
  );
}

/** Format a compile-time call arity mismatch error. */
export function xaAirLArityErr(name: unknown, lo: unknown, hi: unknown, argc: unknown): unknown {
  return xaAirErr(("Arity mismatch: " + (name + (" expects " + (((lo === hi) ? (numberToString(lo) + ((lo === 1n) ? " argument" : " arguments")) : ((hi < 0n) ? ("at least " + (numberToString(lo) + ((lo === 1n) ? " argument" : " arguments"))) : (numberToString(lo) + (" to " + (numberToString(hi) + " arguments"))))) + (", got " + numberToString(argc)))))));
}

/** Validate arity and select the AIR-H lowering plan (tag + metadata) for a builtin or runtime primitive call. */
export function xaAirLPlanBuiltinOpts(fnName: unknown, argc: unknown, args: unknown, env: unknown, fnSigs: unknown, inTail: unknown, wantMv: unknown, pureCloOk: unknown): unknown {
  if ((al_equal(fnName, "not") || al_equal(fnName, "null"))) {
    if ((!(argc === 1n))) {
      return xaAirLArityErr(fnName, 1n, 1n, argc);
    } else {
      return xaAirOk([sym("prim-null"), [inTail, wantMv]]);
    }
  } else if ((!(xaAirLPredKind(fnName) === null))) {
    if ((!(argc === 1n))) {
      return xaAirLArityErr(fnName, 1n, 1n, argc);
    } else {
      return xaAirOk([sym("prim-is"), [xaAirLPredKind(fnName), inTail, wantMv]]);
    }
  } else if ((!(xaAirLCmpOp(fnName) === null))) {
    if ((!(argc === 2n))) {
      return xaAirLArityErr(fnName, 2n, 2n, argc);
    } else {
      return xaAirOk([sym("val-cmp"), [xaAirLCmpOp(fnName), inTail, wantMv]]);
    }
  } else if (al_equal(fnName, "+")) {
    return xaAirOk([sym("prim-add"), [inTail, wantMv]]);
  } else if (al_equal(fnName, "-")) {
    if ((argc === 0n)) {
      return xaAirLArityErr(fnName, 1n, -1n, argc);
    } else {
      return xaAirOk([sym("prim-sub"), [inTail, wantMv]]);
    }
  } else if (al_equal(fnName, "*")) {
    return xaAirOk([sym("prim-mul"), [inTail, wantMv]]);
  } else if (al_equal(fnName, "/")) {
    if ((!(argc === 2n))) {
      return xaAirLArityErr(fnName, 2n, 2n, argc);
    } else {
      return xaAirOk([sym("prim-div"), [inTail, wantMv]]);
    }
  } else if (al_equal(fnName, "fx-")) {
    if (((argc < 1n) || (argc > 2n))) {
      return xaAirLArityErr(fnName, 1n, 2n, argc);
    } else {
      return xaAirOk([sym("prim-fxsub"), [inTail, wantMv]]);
    }
  } else if ((!(xaAirLUnaryHOp(fnName) === null))) {
    if ((!(argc === 1n))) {
      return xaAirLArityErr(fnName, 1n, 1n, argc);
    } else {
      return xaAirOk([sym("prim-h"), [xaAirLUnaryHOp(fnName), inTail, wantMv]]);
    }
  } else if ((!(xaAirLCompoundPairOps(fnName) === null))) {
    if ((!(argc === 1n))) {
      return xaAirLArityErr(fnName, 1n, 1n, argc);
    } else {
      const ops = xaAirLCompoundPairOps(fnName);
      return xaAirOk([sym("prim-pair2"), [head(ops), tail(ops), inTail, wantMv]]);
    }
  } else if ((!(xaAirLBinaryHOp(fnName) === null))) {
    if ((!(argc === 2n))) {
      return xaAirLArityErr(fnName, 2n, 2n, argc);
    } else {
      return xaAirOk([sym("prim-h"), [xaAirLBinaryHOp(fnName), inTail, wantMv]]);
    }
  } else if ((!(xaAirLTernaryHOp(fnName) === null))) {
    if ((!(argc === 3n))) {
      return xaAirLArityErr(fnName, 3n, 3n, argc);
    } else {
      return xaAirOk([sym("prim-h"), [xaAirLTernaryHOp(fnName), inTail, wantMv]]);
    }
  } else if (al_equal(fnName, "list")) {
    return xaAirOk([sym("prim-list"), [inTail, wantMv]]);
  } else if (al_equal(fnName, "vec")) {
    return xaAirOk([sym("prim-h"), ["h.vec.new", inTail, wantMv]]);
  } else if ((al_equal(fnName, "cat") || al_equal(fnName, "string-append"))) {
    return xaAirOk([sym("prim-cat"), [inTail, wantMv]]);
  } else if (al_equal(fnName, "map")) {
    if ((!(al_mod(argc, 2n) === 0n))) {
      return xaAirErr("air-lower: map literal requires even number of args");
    } else {
      return xaAirOk([sym("prim-map"), [inTail, wantMv]]);
    }
  } else if (al_equal(fnName, "ffi-null-ptr")) {
    if ((!(argc === 0n))) {
      return xaAirLArityErr(fnName, 0n, 0n, argc);
    } else {
      return xaAirOk([sym("prim-ffi-null-ptr"), [inTail, wantMv]]);
    }
  } else if (al_equal(fnName, "ffi-ptr-null?")) {
    if ((!(argc === 1n))) {
      return xaAirLArityErr(fnName, 1n, 1n, argc);
    } else {
      return xaAirOk([sym("prim-ffi-ptr-null-p"), [inTail, wantMv]]);
    }
  } else if ((al_equal(fnName, "error") || al_equal(fnName, "__xa_contract_fail"))) {
    return xaAirOk([sym("prim-error"), null]);
  } else if ((!(xaAirLRtBuiltin(fnName) === null))) {
    const bi = xaAirLRtBuiltin(fnName);
    const mn = nth(0n, bi);
    const mx = nth(1n, bi);
    const rtn = nth(2n, bi);
    const cap0 = (al_truthy(xaOpStdioFdCallP(fnName, args)) ? "io" : nth(3n, bi));
    const cap = (
      (al_equal(cap0, "dyn") &&
        (al_truthy(pureCloOk) ||
          (pairp(args) && al_truthy(xaAirLDirectCalleeP(head(args), env, fnSigs)))))
        ? null
        : cap0
    );
    if (((argc < mn) || ((mx >= 0n) && (argc > mx)))) {
      return xaAirLArityErr(fnName, mn, mx, argc);
    } else if ((al_equal(rtn, "rt_b_funcall") && (al_wrap((argc - 1n)) > 1030n))) {
      return xaAirErr("Too many call arguments (max 1030)");
    } else {
      return xaAirOk([sym("prim-call-rt"), [rtn, cap, inTail, wantMv]]);
    }
  } else {
    if ((xaBuiltinInfo(fnName) === null)) {
      return xaAirErr(("Unbound variable: " + fnName));
    } else {
      return xaAirErr(("air-lower: unknown function " + fnName));
    }
  }
}

/** Plan a builtin call with `pure-clo-ok` disabled. */
export function xaAirLPlanBuiltin(fnName: unknown, argc: unknown, args: unknown, env: unknown, fnSigs: unknown, inTail: unknown, wantMv: unknown): unknown {
  return xaAirLPlanBuiltinOpts(fnName, argc, args, env, fnSigs, inTail, wantMv, null);
}

/**
 * Resolve a symbol call following Lisp-1 precedence: `__xa_b_` aliases, lexical bindings (closure call),
 * user functions, then builtins.
 */
export function xaAirLPlanCallOpts(fnName: unknown, argc: unknown, args: unknown, env: unknown, fnSigs: unknown, inTail: unknown, wantMv: unknown, pureCloOk: unknown): unknown {
  if (((al_len(fnName) > 0n) && (al_at(fnName, 0n) === 95n) && al_truthy(xaBiAliasP(fnName)))) {
    return xaAirLPlanBuiltinOpts(xaBiName(fnName), argc, args, env, fnSigs, inTail, wantMv, pureCloOk);
  } else if (al_truthy(xaSbHasP(fnName, env))) {
    if ((argc > 1030n)) {
      return xaAirErr("Too many call arguments (max 1030)");
    } else {
      return xaAirOk([sym("call-clo-sym"), [inTail, wantMv]]);
    }
  } else {
    const sig = xaSbGetVal(fnName, fnSigs);
    if (pairp(sig)) {
      const arity = head(sig);
      const t1 = tail(sig);
      const retcnt = head(t1);
      const t2 = tail(t1);
      const fcaps = head(t2);
      const t3 = tail(t2);
      const t4 = (pairp(t3) ? tail(t3) : null);
      const t5 = (pairp(t4) ? tail(t4) : null);
      const t6 = (pairp(t5) ? tail(t5) : null);
      if ((!(argc === arity))) {
        return xaAirLArityErr(fnName, arity, arity, argc);
      } else if ((pairp(t6) && al_eq(head(t6), sym("extern-c")))) {
        const t7 = tail(t6);
        const t8 = tail(t7);
        return xaAirOk([sym("call-ext"), [head(t7), head(t8), head(tail(t8)), inTail, wantMv]]);
      } else if ((argc > 1030n)) {
        return xaAirErr("Too many call arguments (max 1030)");
      } else {
        const wn = ((pairp(t6) && al_eq(head(t6), sym("dual")) && pairp(tail(t6))) ? head(tail(t6)) : null);
        const s3 = ((wn === null) ? t3 : tail(tail(tail(xaSbGetVal(wn, fnSigs)))));
        const s4 = tail(s3);
        const s5 = tail(s4);
        const s6 = (pairp(s5) ? tail(s5) : null);
        return xaAirOk(
          [
            sym("call-fn"),
            [
              ((wn === null) ? fnName : wn),
              retcnt,
              fcaps,
              inTail,
              wantMv,
              head(s3),
              head(s4),
              (pairp(s5) ? head(s5) : null),
              ((pairp(s6) && al_eq(head(s6), sym("sacc")) && pairp(tail(s6))) ? head(tail(s6)) : null)
            ]
          ]
        );
      }
    } else if ((al_equal(fnName, "t") || al_equal(fnName, "nil"))) {
      if ((argc > 1030n)) {
        return xaAirErr("Too many call arguments (max 1030)");
      } else {
        return xaAirOk([sym("call-clo-sym"), [inTail, wantMv]]);
      }
    } else {
      return xaAirLPlanBuiltinOpts(fnName, argc, args, env, fnSigs, inTail, wantMv, pureCloOk);
    }
  }
}

/** Plan a symbol call with `pure-clo-ok` disabled. */
export function xaAirLPlanCall(fnName: unknown, argc: unknown, args: unknown, env: unknown, fnSigs: unknown, inTail: unknown, wantMv: unknown): unknown {
  return xaAirLPlanCallOpts(fnName, argc, args, env, fnSigs, inTail, wantMv, null);
}

/**
 * Lower one `->>` pipeline step by planning the step callee with the threaded value appended as its
 * final argument.
 */
export function xaAirLEvalThreadStep(step: unknown, lastV: unknown, env: unknown, inTail: unknown, wantMv: unknown, kstk: unknown, st: unknown): unknown {
  const hd = (symbolp(step) ? step : head(step));
  const explicitArgs = (symbolp(step) ? null : tail(step));
  const argc = al_wrap((xaListLen(explicitArgs) + 1n));
  if ((!symbolp(hd))) {
    return xaAirLEvalArgsLast(cons(hd, explicitArgs), [lastV], env, sym("call-clo"), [inTail, wantMv], kstk, st);
  } else {
    const fnName = symbolToString(hd);
    const pr = xaAirLPlanCallOpts(fnName, argc, explicitArgs, env, xaAirLStFnsigs(st), inTail, wantMv, xaAirLPureCloOkP(st));
    if (al_truthy(xaAirErrP(pr))) {
      return xaAirLCont([sym("err"), tail(pr)], kstk, st);
    } else {
      const plan = tail(pr);
      const tag = nth(0n, plan);
      const data = nth(1n, plan);
      if (al_eq(tag, sym("call-clo-sym"))) {
        return xaAirLEvalArgsLast(cons(hd, explicitArgs), [lastV], env, sym("call-clo"), data, kstk, st);
      } else {
        return xaAirLEvalArgsLast(explicitArgs, [lastV], env, tag, data, kstk, st);
      }
    }
  }
}

/**
 * Push all elements of a list onto an iterative AST scan worklist, optionally pairing each with an extra
 * tag/context.
 */
export function xaAirLPushListItems(xs: unknown, itemTag: unknown, extra: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirLPushListItems(tail(xs), itemTag, extra, cons(((itemTag === null) ? head(xs) : [head(xs), extra]), acc));
  }
}

/** Queue pair children of `xs` while validating proper-list termination in one pass, returning `orig` if improper. */
// local
function xaAirLPushSetqProper(xs: unknown, orig: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if ((!pairp(xs))) {
    return orig;
  } else {
    const e = head(xs);
    return xaAirLPushSetqProper(tail(xs), orig, (pairp(e) ? cons(e, acc) : acc));
  }
}

/** Queue all `cond` clause test and body forms onto the `__xa_setq` scanner worklist. */
export function xaAirLPushCondScan(cls: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else {
    const cl = head(cls);
    return xaAirLPushCondScan(tail(cls), (pairp(cl) ? xaAirLPushSetqProper(cl, acc, acc) : acc));
  }
}

/** Queue all `case` clause body forms onto the `__xa_setq` scanner worklist. */
export function xaAirLPushCaseScan(cls: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else {
    const cl = head(cls);
    return xaAirLPushCaseScan(tail(cls), (pairp(cl) ? xaAirLPushSetqProper(tail(cl), acc, acc) : acc));
  }
}

/** Find `__xa_setq` targets without descending into quoted data or nested lambdas. */
export function xaAirLScanSetqLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((!pairp(e))) {
      return xaAirLScanSetqLoop(rem, acc);
    } else if ((!symbolp(head(e)))) {
      return xaAirLScanSetqLoop(xaAirLPushSetqProper(e, rem, rem), acc);
    } else {
      const hn = head(e);
      const args = tail(e);
      if ((al_eq(hn, sym("quote")) || al_eq(hn, sym("lambda")) || al_eq(hn, sym("__xa_vec_lit")))) {
        return xaAirLScanSetqLoop(rem, acc);
      } else if (al_eq(hn, sym("__xa_setq"))) {
        if ((!al_truthy(xaAirProperListP(args)))) {
          return xaAirLScanSetqLoop(rem, acc);
        } else {
          const nm = ((pairp(args) && symbolp(head(args))) ? symbolToString(head(args)) : null);
          const nacc = ((nm === null) ? acc : xaSbPut(nm, true, acc));
          const rhs = nth(1n, args);
          return xaAirLScanSetqLoop((pairp(rhs) ? cons(rhs, rem) : rem), nacc);
        }
      } else if (al_eq(hn, sym("case"))) {
        if ((!al_truthy(xaAirProperListP(args)))) {
          return xaAirLScanSetqLoop(rem, acc);
        } else {
          const tail_2 = xaAirLPushCaseScan(tail(args), rem);
          return xaAirLScanSetqLoop((pairp(head(args)) ? cons(head(args), tail_2) : tail_2), acc);
        }
      } else if (al_eq(hn, sym("cond"))) {
        if ((!al_truthy(xaAirProperListP(args)))) {
          return xaAirLScanSetqLoop(rem, acc);
        } else {
          return xaAirLScanSetqLoop(xaAirLPushCondScan(args, rem), acc);
        }
      } else {
        return xaAirLScanSetqLoop(xaAirLPushSetqProper(args, rem, rem), acc);
      }
    }
  }
}

/** Pre-scan a function or lambda body (which may be entirely immutable) for `__xa_setq` targets. */
export function xaAirLScanSetqNames(body: unknown): unknown {
  return xaAirLScanSetqLoop(body, null);
}

/** Push every expression in a list onto a scope-aware AST worklist paired with the current bound-names set. */
export function xaAirLPushBoundAll(xs: unknown, bnd: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirLPushBoundAll(tail(xs), bnd, cons([head(xs), bnd], acc));
  }
}

/**
 * Queue `let`/`let*` RHS expressions with their active bound-name set and return the extended sequential
 * binding set.
 */
export function xaAirLPushLetBnd(bs: unknown, seqP: unknown, bnd: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return cons(bnd, acc);
  } else {
    const bn = xaAirLLetBindName(head(bs));
    if ((bn === null)) {
      return xaAirLPushLetBnd(tail(bs), seqP, bnd, acc);
    } else {
      const s1 = cons([nth(1n, bn), bnd], acc);
      const nb = (al_truthy(seqP) ? xaSbPut(head(bn), true, bnd) : bnd);
      return xaAirLPushLetBnd(tail(bs), seqP, nb, s1);
    }
  }
}

/** Queue `cond` clause test and body forms paired with the current lexical bound-name set. */
export function xaAirLPushCondBnd(cls: unknown, bnd: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xaAirProperListP(cl))))) {
      return xaAirLPushCondBnd(tail(cls), bnd, acc);
    } else {
      return xaAirLPushCondBnd(tail(cls), bnd, xaAirLPushBoundAll(tail(cl), bnd, cons([head(cl), bnd], acc)));
    }
  }
}

/** Queue `case` clause body forms paired with the current lexical bound-name set. */
export function xaAirLPushCaseBnd(cls: unknown, bnd: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xaAirProperListP(cl))))) {
      return xaAirLPushCaseBnd(tail(cls), bnd, acc);
    } else {
      return xaAirLPushCaseBnd(tail(cls), bnd, xaAirLPushBoundAll(tail(cl), bnd, acc));
    }
  }
}

/** Walk expressions tracking lexical shadowing to find outer mutable-variable keys written by `__xa_setq`. */
export function xaAirLCollectMkeysLoop(stk: unknown, env: unknown, seen: unknown, accRev: unknown): unknown {
  if ((stk === null)) {
    return reverse(accRev);
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const e = nth(0n, it);
    const bnd = nth(1n, it);
    if ((!(pairp(e) && al_truthy(xaAirProperListP(e))))) {
      return xaAirLCollectMkeysLoop(rem, env, seen, accRev);
    } else if ((!symbolp(head(e)))) {
      return xaAirLCollectMkeysLoop(xaAirLPushBoundAll(e, bnd, rem), env, seen, accRev);
    } else {
      const hn = symbolToString(head(e));
      const args = tail(e);
      if ((al_equal(hn, "quote") || al_equal(hn, "lambda") || al_equal(hn, "__xa_vec_lit"))) {
        return xaAirLCollectMkeysLoop(rem, env, seen, accRev);
      } else if (al_equal(hn, "__xa_setq")) {
        const nm = ((pairp(args) && symbolp(head(args))) ? symbolToString(head(args)) : null);
        const vh = (((!(nm === null)) && (xaSbHasP(nm, bnd) === null)) ? xaSbGetVal(nm, env) : null);
        const mkey = ((pairp(vh) && al_eq(head(vh), sym("mut"))) ? nth(1n, vh) : null);
        const addP = (al_bool((!(mkey === null))) && al_bool((xaSbHasP(mkey, seen) === null)));
        const nseen = (al_truthy(addP) ? xaSbPut(mkey, true, seen) : seen);
        const nacc = (al_truthy(addP) ? cons(mkey, accRev) : accRev);
        const nstk = (pairp(tail(args)) ? cons([nth(1n, args), bnd], rem) : rem);
        return xaAirLCollectMkeysLoop(nstk, env, nseen, nacc);
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
        if (((args === null) || (!al_truthy(xaAirProperListP(head(args)))))) {
          return xaAirLCollectMkeysLoop(rem, env, seen, accRev);
        } else {
          const seqP = al_equal(hn, "let*");
          const pr = xaAirLPushLetBnd(head(args), seqP, bnd, rem);
          const nbnd = (al_truthy(seqP) ? head(pr) : xaAirLBindLetNames(head(args), bnd));
          return xaAirLCollectMkeysLoop(xaAirLPushBoundAll(tail(args), nbnd, tail(pr)), env, seen, accRev);
        }
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
        if (((args === null) || (tail(args) === null) || (!al_truthy(xaAirProperListP(head(args)))))) {
          return xaAirLCollectMkeysLoop(rem, env, seen, accRev);
        } else {
          const nbnd = xaAirLBindSymNames(head(args), bnd);
          const s1 = cons([nth(1n, args), bnd], rem);
          return xaAirLCollectMkeysLoop(xaAirLPushBoundAll(tail(tail(args)), nbnd, s1), env, seen, accRev);
        }
      } else if (al_equal(hn, "case")) {
        const nstk = (pairp(args) ? cons([head(args), bnd], xaAirLPushCaseBnd(tail(args), bnd, rem)) : rem);
        return xaAirLCollectMkeysLoop(nstk, env, seen, accRev);
      } else if (al_equal(hn, "cond")) {
        return xaAirLCollectMkeysLoop(xaAirLPushCondBnd(args, bnd, rem), env, seen, accRev);
      } else {
        return xaAirLCollectMkeysLoop(xaAirLPushBoundAll(args, bnd, rem), env, seen, accRev);
      }
    }
  }
}

/** Deduplicate and append mutable-variable keys while preserving first-seen order. */
export function xaAirLUnionMkeysLoop(xs: unknown, seen: unknown, accRev: unknown): unknown {
  if ((xs === null)) {
    return reverse(accRev);
  } else {
    const k = head(xs);
    if (al_truthy(xaSbHasP(k, seen))) {
      return xaAirLUnionMkeysLoop(tail(xs), seen, accRev);
    } else {
      return xaAirLUnionMkeysLoop(tail(xs), xaSbPut(k, true, seen), cons(k, accRev));
    }
  }
}

/** Collect the ordered union of outer mutable-variable keys and any keys mutated within a list of expressions. */
export function xaAirLCollectSetqMkeys(exprs: unknown, env: unknown, outerMkeys: unknown): unknown {
  const initStk = xaAirLPushBoundAll(exprs, new Map(), null);
  const found = xaAirLCollectMkeysLoop(initStk, env, new Map(), null);
  return xaAirLUnionMkeysLoop(found, new Map(), reverse(xaAirLUnionMkeysLoop(outerMkeys, new Map(), null)));
}

/**
 * Queue `->>` step symbols and subexpressions paired with the current lexical bound-name set for
 * free-variable analysis.
 */
export function xaAirLPushThreadBnd(steps: unknown, bnd: unknown, acc: unknown): unknown {
  if ((steps === null)) {
    return acc;
  } else {
    const s = head(steps);
    const s1 = (symbolp(s) ? cons([s, bnd], acc) : ((pairp(s) && al_truthy(xaAirProperListP(s))) ? xaAirLPushBoundAll(s, bnd, acc) : acc));
    return xaAirLPushThreadBnd(tail(steps), bnd, s1);
  }
}

/** Compute the ordered list of captured `(name . outer-ssa)` free variables referenced inside a `lambda` body. */
export function xaAirLFreeVarsLoop(stk: unknown, env: unknown, st: unknown, seen: unknown, accRev: unknown): unknown {
  if ((stk === null)) {
    return reverse(accRev);
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const e = nth(0n, it);
    const bnd = nth(1n, it);
    if (symbolp(e)) {
      const nm = symbolToString(e);
      if (((!al_truthy(xaBiAliasP(nm))) && (xaSbHasP(nm, bnd) === null) && (xaSbHasP(nm, seen) === null))) {
        const ev = xaSbGetVal(nm, env);
        if ((!(ev === null))) {
          const ssa = xaAirLLookupVar(ev, st);
          return xaAirLFreeVarsLoop(rem, env, st, xaSbPut(nm, true, seen), cons(cons(nm, ssa), accRev));
        } else {
          return xaAirLFreeVarsLoop(rem, env, st, seen, accRev);
        }
      } else {
        return xaAirLFreeVarsLoop(rem, env, st, seen, accRev);
      }
    } else if ((!(pairp(e) && al_truthy(xaAirProperListP(e))))) {
      return xaAirLFreeVarsLoop(rem, env, st, seen, accRev);
    } else if ((!symbolp(head(e)))) {
      return xaAirLFreeVarsLoop(xaAirLPushBoundAll(e, bnd, rem), env, st, seen, accRev);
    } else {
      const hn = symbolToString(head(e));
      const args = tail(e);
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaAirLFreeVarsLoop(rem, env, st, seen, accRev);
      } else if (al_equal(hn, "lambda")) {
        if (((args === null) || (!al_truthy(xaAirProperListP(head(args)))))) {
          return xaAirLFreeVarsLoop(rem, env, st, seen, accRev);
        } else {
          const pr = xaAirLParseParamsFull(head(args));
          if (al_truthy(xaAirErrP(pr))) {
            return xaAirLFreeVarsLoop(rem, env, st, seen, accRev);
          } else {
            const rns = nth(2n, tail(pr));
            const nbnd = xaAirLSeedParamNamesSet(rns, bnd);
            return xaAirLFreeVarsLoop(xaAirLPushBoundAll(tail(args), nbnd, rem), env, st, seen, accRev);
          }
        }
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
        if (((args === null) || (!al_truthy(xaAirProperListP(head(args)))))) {
          return xaAirLFreeVarsLoop(rem, env, st, seen, accRev);
        } else {
          const seqP = al_equal(hn, "let*");
          const pr = xaAirLPushLetBnd(head(args), seqP, bnd, rem);
          const nbnd = (al_truthy(seqP) ? head(pr) : xaAirLBindLetNames(head(args), bnd));
          return xaAirLFreeVarsLoop(xaAirLPushBoundAll(tail(args), nbnd, tail(pr)), env, st, seen, accRev);
        }
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
        if (((args === null) || (tail(args) === null) || (!al_truthy(xaAirProperListP(head(args)))))) {
          return xaAirLFreeVarsLoop(rem, env, st, seen, accRev);
        } else {
          const nbnd = xaAirLBindSymNames(head(args), bnd);
          const s1 = cons([nth(1n, args), bnd], rem);
          return xaAirLFreeVarsLoop(xaAirLPushBoundAll(tail(tail(args)), nbnd, s1), env, st, seen, accRev);
        }
      } else if (al_equal(hn, "case")) {
        const nstk = (pairp(args) ? cons([head(args), bnd], xaAirLPushCaseBnd(tail(args), bnd, rem)) : rem);
        return xaAirLFreeVarsLoop(nstk, env, st, seen, accRev);
      } else if (al_equal(hn, "cond")) {
        return xaAirLFreeVarsLoop(xaAirLPushCondBnd(args, bnd, rem), env, st, seen, accRev);
      } else if (al_equal(hn, "->>")) {
        if ((args === null)) {
          return xaAirLFreeVarsLoop(rem, env, st, seen, accRev);
        } else {
          return xaAirLFreeVarsLoop(cons([head(args), bnd], xaAirLPushThreadBnd(tail(args), bnd, rem)), env, st, seen, accRev);
        }
      } else if ((al_truthy(xaAirLSpecialFormP(hn)) || al_truthy(xaBiAliasP(hn)))) {
        return xaAirLFreeVarsLoop(xaAirLPushBoundAll(args, bnd, rem), env, st, seen, accRev);
      } else {
        return xaAirLFreeVarsLoop(xaAirLPushBoundAll(e, bnd, rem), env, st, seen, accRev);
      }
    }
  }
}

/**
 * Seed a function or lambda entry environment from parameters, allocating mutable slots for any
 * parameter mutated by `__xa_setq`.
 */
export function xaAirLSeedParamEnvMut(params: unknown, rawPnames: unknown, env: unknown, used: unknown, st: unknown): unknown {
  if ((params === null)) {
    return [env, used, st];
  } else {
    const ssaNm = nth(0n, head(params));
    const rawNm = (pairp(rawPnames) ? head(rawPnames) : ssaNm);
    const br = xaAirLBindLex(rawNm, ssaNm, env, st);
    return xaAirLSeedParamEnvMut(tail(params), (pairp(rawPnames) ? tail(rawPnames) : null), head(br), xaSbPut(ssaNm, true, used), tail(br));
  }
}

/**
 * Bind post-guard `body_0` SSA block parameters back to source parameter names, creating mutable slots
 * where needed.
 */
export function xaAirLBindBodyParamsMut(rawPnames: unknown, bnames: unknown, env: unknown, bparamsAcc: unknown, st: unknown): unknown {
  if ((rawPnames === null)) {
    return [env, reverse(bparamsAcc), st];
  } else {
    const rawNm = head(rawPnames);
    const bnm = head(bnames);
    const br = xaAirLBindLex(rawNm, bnm, env, st);
    return xaAirLBindBodyParamsMut(tail(rawPnames), tail(bnames), head(br), cons([bnm, "val", null], bparamsAcc), tail(br));
  }
}

/**
 * Emit `l.load` instructions at offsets `36 + 8*i` from `l.clo.self` to unpack captured closure
 * variables into the lambda entry environment.
 */
export function xaAirLEmitLamCapsLoop(caps: unknown, selfClo: unknown, idx: unknown, env: unknown, st: unknown): unknown {
  if ((caps === null)) {
    return cons(env, st);
  } else {
    const origNm = head(head(caps));
    const off = al_wrap((36n + al_wrap((8n * idx))));
    const lr = xaAirLEmit1(
      "cap",
      "val",
      "l.load",
      [[sym("imm-type"), "val"], [sym("var"), selfClo], [sym("imm-i"), off]],
      st
    );
    const br = xaAirLBindLex(origNm, head(lr), env, tail(lr));
    return xaAirLEmitLamCapsLoop(tail(caps), selfClo, al_wrap((idx + 1n)), head(br), tail(br));
  }
}

/** Mint a unique lifted lambda function name `__air_lam_<root>_<id>` avoiding collisions with existing signatures. */
export function xaAirLFreshLamName(rootFn: unknown, lamId: unknown, fnSigs: unknown): unknown {
  const cand = xaCat4("__air_lam_", rootFn, "_", numberToString(lamId));
  if ((xaSbHasP(cand, fnSigs) === null)) {
    return cons(cand, al_wrap((lamId + 1n)));
  } else {
    return xaAirLFreshLamName(rootFn, al_wrap((lamId + 1n)), fnSigs);
  }
}

/** Extract `(var <ssa>)` operands for captured outer values to pass into `h.clo.new`. */
export function xaAirLCapVarsLoop(caps: unknown, acc: unknown): unknown {
  if ((caps === null)) {
    return reverse(acc);
  } else {
    return xaAirLCapVarsLoop(tail(caps), cons([sym("var"), tail(head(caps))], acc));
  }
}

/**
 * Extract a compiler-injected leading `(__xa_lam_ret "<kind>")` return-guard directive from a lambda body,
 * returning `(cons kind-str remaining-body)` or `(cons nil body0)` when absent.
 */
export function xaAirLExtractLamRet(body0: unknown): unknown {
  if ((pairp(body0) && pairp(tail(body0)))) {
    const hd = head(body0);
    if ((pairp(hd) &&
      al_truthy(xaAirProperListP(hd)) &&
      (xaListLen(hd) === 2n) &&
      al_truthy(xaAirLSymEq(head(hd), "__xa_lam_ret")) &&
      stringp(nth(1n, hd)))) {
      return cons(nth(1n, hd), tail(body0));
    } else {
      return cons(null, body0);
    }
  } else {
    return cons(null, body0);
  }
}

/**
 * Lambda-lift an anonymous `(lambda params body...)` into a top-level AIR function, record it in module
 * state, and emit `h.clo.new` with its captures.
 */
export function xaAirLLowerLambda(pforms: unknown, body0: unknown, env: unknown, st: unknown): unknown {
  if ((!al_truthy(xaAirProperListP(pforms)))) {
    return cons(xaAirErr("air-lower: lambda params must be proper list"), st);
  } else {
    const pr = xaAirLParseParamsFull(pforms);
    if (al_truthy(xaAirErrP(pr))) {
      return cons(pr, st);
    } else {
      const pinfo = tail(pr);
      const params = nth(0n, pinfo);
      const pguards = nth(1n, pinfo);
      const rawPnames = nth(2n, pinfo);
      const lret = xaAirLExtractLamRet(body0);
      const lamRetGk = head(lret);
      const body = xaAirLStripContracts(tail(lret));
      if ((xaListLen(params) > 1030n)) {
        return cons(xaAirErr("air-lower: Too many function parameters (max 1030)"), st);
      } else if ((body === null)) {
        return cons(xaAirErr("air-lower: empty lambda body"), st);
      } else {
        const bnd0 = xaAirLSeedParamNamesSet(rawPnames, new Map());
        const caps = xaAirLFreeVarsLoop(xaAirLPushBoundAll(body, bnd0, null), env, st, new Map(), null);
        const fnSigs0 = xaAirLStFnsigs(st);
        const root0 = (() => {
          const rf = xaAirLStRootfn(st);
          if ((stringp(rf) && (al_len(rf) > 0n))) {
            return rf;
          } else {
            const cf = xaAirLStFn(st);
            if (stringp(cf)) {
              return cf;
            } else {
              return "fn";
            }
          }
        })();
        const lnr = xaAirLFreshLamName(root0, xaAirLStLamid(st), fnSigs0);
        const lamName = head(lnr);
        const nlamId = tail(lnr);
        const retcnt = (
          (!(lamRetGk === null))
            ? 1n
            : xaAirLInferFnRetcnt(body, xaAppendFast(rawPnames, caps), cons(fnSigs0, true))
        );
        const rguards = (
          ((lamRetGk === null) || al_equal(lamRetGk, "any"))
            ? null
            : (() => {
              const gk = xaAirLGuardKindSym(lamRetGk);
              if ((gk === null)) {
                return null;
              } else {
                return [gk];
              }
            })()
        );
        if ((retcnt > 8n)) {
          return cons(xaAirErr("values: more than 8 return values not supported"), st);
        } else {
          const hasPguards = xaAirLHasNonnilP(pguards);
          const selfTgt = (al_truthy(hasPguards) ? "body_0" : "entry");
          const sq = xaAirLScanSetqNames(body);
          const eu = xaAirLSeedParamEnv(params, new Map(), new Map());
          const used0 = tail(eu);
          const stLam1 = xaAirLStInheritUret(
            st,
            xaAirLStMkLam(
              st,
              lamName,
              xaListLen(params),
              retcnt,
              fnSigs0,
              rguards,
              selfTgt,
              (al_truthy(hasPguards) ? pguards : null),
              nlamId,
              sq,
              root0,
              used0
            )
          );
          const stEnt0 = xaAirLOpenBlk("entry", params, null, stLam1);
          const capRes = (
            (caps === null)
              ? cons(new Map(), stEnt0)
              : (() => {
                const scr = xaAirLEmit1("sclo", "val", "l.clo.self", null, stEnt0);
                return xaAirLEmitLamCapsLoop(caps, head(scr), 0n, new Map(), tail(scr));
              })()
          );
          const env1 = head(capRes);
          const stEnt1 = tail(capRes);
          const prep = (
            (!al_truthy(hasPguards))
              ? (() => {
                const se = xaAirLSeedParamEnvMut(params, rawPnames, env1, used0, stEnt1);
                return cons(nth(0n, se), nth(2n, se));
              })()
              : (() => {
                const gr = xaAirLEmitParamGuardsLoop(params, pguards, stEnt1, null);
                const gvars = head(gr);
                const st1 = xaAirLCloseBlk(xaAirLJumpTerm("body_0", gvars, tail(gr)), tail(gr));
                const bvr = xaAirLFreshValsLoop("bp_", xaListLen(params), st1, null);
                const bpnames = head(bvr);
                const bpSpecs = xaAirLParamsAddNilFacts(xaAirLMkDstSpecs(bpnames, null), null);
                const st2 = xaAirLOpenBlkMut("body_0", bpSpecs, null, tail(bvr));
                const bb = xaAirLBindBodyParamsMut(rawPnames, bpnames, env1, null, st2);
                return cons(nth(0n, bb), nth(2n, bb));
              })()
          );
          const res = xaAirLEvalSeq(body, head(prep), true, xaAirLRetcntCapacity(retcnt), null, tail(prep));
          const vres = head(res);
          const stEnd = tail(res);
          if (al_eq(head(vres), sym("err"))) {
            return cons(xaAirErr(nth(1n, vres)), st);
          } else {
            const rawBlks = reverse(xaAirLStFblks(stEnd));
            const bi = xaAirLBuildBlksLoop(
              rawBlks,
              0n,
              xaAirLStLoophdr(stEnd),
              selfTgt,
              null,
              new Map(),
              null,
              0n,
              new Map()
            );
            const rets = xaAirLNVals(xaAirLRetcntCapacity(retcnt), null);
            const lamCaps = xaAirLStRcaps(stEnd);
            const lamFn = xaAirMkFn(
              lamName,
              params,
              rets,
              0n,
              lamCaps,
              xaAirListToVec(nth(0n, bi)),
              nth(1n, bi),
              nth(2n, bi),
              nth(3n, bi),
              ((retcnt < 0n) ? ["var-results"] : null)
            );
            const fnSigs1 = xaSbPut(lamName, [xaListLen(params), retcnt, lamCaps, rguards], xaAirLStFnsigs(stEnd));
            const nlifted = cons(lamFn, xaAirLStLifted(stEnd));
            const stBack = xaAirLStRestoreLam(st, stEnd, fnSigs1, nlifted);
            const cattrs = xaAirLCapsAttrs(lamCaps);
            const stCap = xaAirLStAddCap(stBack, lamCaps);
            const cloArgs = cons([sym("imm-sym"), lamName], xaAirLCapVarsLoop(caps, null));
            const cr = xaAirLEmit1Attrs("clo", "val", "h.clo.new", cloArgs, cattrs, stCap);
            return cons(xaAirOk(head(cr)), tail(cr));
          }
        }
      }
    }
  }
}

/**
 * Unbox raw-f64-struct constructor fields: an `h.check` of kind `f64` (trapping with `type` like a field type guard;
 * dropped when the field is proven f64) then `h.f64.unbox`, which reuses the raw register of a same-block f64 result
 * whose box H->L lowering then elides.
 */
export function xaAirLUnboxF64Loop(vnames: unknown, st: unknown, acc: unknown): unknown {
  if ((vnames === null)) {
    return cons(reverse(acc), st);
  } else {
    const v = head(vnames);
    const cr = xaAirLEmit1("fc", "val", "h.check", [[sym("imm-kind"), "f64"], [sym("var"), v]], st);
    const ur = xaAirLEmit1("fu", "f64", "h.f64.unbox", [[sym("var"), head(cr)]], tail(cr));
    return xaAirLUnboxF64Loop(tail(vnames), tail(ur), cons(head(ur), acc));
  }
}

/**
 * Store unboxed `f64` or `i64` field values sequentially at byte offsets `16 + 8*i` of a freshly
 * allocated raw struct.
 */
export function xaAirLStoreRawFields(mty: unknown, p: unknown, uvars: unknown, idx: unknown, st: unknown): unknown {
  if ((uvars === null)) {
    return st;
  } else {
    const st1 = xaAirLEmit0(
      "l.store",
      [
        [sym("imm-type"), mty],
        [sym("var"), p],
        [sym("imm-i"), al_wrap((16n + al_wrap((idx * 8n))))],
        [sym("var"), head(uvars)]
      ],
      st
    );
    return xaAirLStoreRawFields(mty, p, tail(uvars), al_wrap((idx + 1n)), st1);
  }
}

/** Strip an outer `(quote sym)` wrapper from a raw-struct tag argument if present. */
export function xaAirLUnwrapTagSym(tagQ: unknown): unknown {
  if ((pairp(tagQ) &&
    al_truthy(xaAirProperListP(tagQ)) &&
    al_truthy(xaAirLSymEq(head(tagQ), "quote")) &&
    pairp(tail(tagQ)))) {
    return nth(1n, tagQ);
  } else {
    return tagQ;
  }
}

/**
 * Lower `__xa_raw_f64_struct`: unbox f64 fields, allocate a subtag-120 object, store its tag and unboxed
 * fields, and tag as pointer 5.
 */
export function xaAirLEmitRawF64Struct(tagQ: unknown, vnames: unknown, st: unknown): unknown {
  const ur = xaAirLUnboxF64Loop(vnames, st, null);
  const uvars = head(ur);
  const st1 = tail(ur);
  const tr = xaAirLQuoteEval(xaAirLUnwrapTagSym(tagQ), st1);
  const tagV = head(tr);
  const st2 = tail(tr);
  const k = xaListLen(uvars);
  const totb = al_wrap((16n + al_wrap((k * 8n))));
  const hdr = al_wrap((al_wrap((totb * 256n)) + 120n));
  const pr = xaAirLEmit1("rs", "ptr", "l.alloc", [[sym("imm-i"), totb], [sym("imm-i"), hdr]], st2);
  const p = head(pr);
  const __th_1 = xaAirLEmit0(
    "l.store",
    [[sym("imm-type"), "val"], [sym("var"), p], [sym("imm-i"), 8n], [sym("var"), tagV]],
    tail(pr)
  );
  const __th_2 = xaAirLStoreRawFields("f64", p, uvars, 0n, __th_1);
  return xaAirLEmit1("rfs", "val", "l.tag", [[sym("var"), p], [sym("imm-i"), 5n]], __th_2);
}

/**
 * Emit inline fixnum-shift fast paths plus bignum `rt_val_to_raw_i64` / `trap i64` slow paths to unbox
 * raw-i64-struct fields.
 */
export function xaAirLUnboxI64Loop(vnames: unknown, st: unknown, acc: unknown): unknown {
  if ((vnames === null)) {
    return cons(reverse(acc), st);
  } else {
    const v = head(vnames);
    const wr = xaAirLEmit1("iw", "i64", "l.val.bits", [[sym("var"), v]], st);
    const w = head(wr);
    const tgr = xaAirLEmit1("itg", "i64", "l.and", [[sym("var"), w], [sym("imm-i"), 7n]], tail(wr));
    const isf = xaAirLEmit1("ifx", "b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 0n]], tail(tgr));
    const bf = xaAirLFreshBlk("rif_", tail(isf));
    const bs = xaAirLFreshBlk("ris_", tail(bf));
    const bd = xaAirLFreshBlk("rid_", tail(bs));
    const bt = xaAirLFreshBlk("rit_", tail(bd));
    const bb = xaAirLFreshBlk("rib_", tail(bt));
    const st1 = xaAirLCloseBlk(
      xaAirMkTerm(
        "br",
        [[sym("var"), head(isf)], [sym("blk-ref"), head(bf), null], [sym("blk-ref"), head(bs), null]],
        null,
        null
      ),
      tail(bb)
    );
    const st2 = xaAirLOpenBlk(head(bf), null, null, st1);
    const rfr = xaAirLEmit1("irf", "i64", "l.sar", [[sym("var"), w], [sym("imm-i"), 3n]], st2);
    const st3 = xaAirLCloseBlk(
      xaAirMkTerm("jump", [[sym("blk-ref"), head(bd), [[sym("var"), head(rfr)]]]], null, null),
      tail(rfr)
    );
    const st4 = xaAirLOpenBlk(head(bs), null, ["cold"], st3);
    const is6 = xaAirLEmit1("ib6", "b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 6n]], st4);
    const st4a = xaAirLCloseBlk(
      xaAirMkTerm(
        "br",
        [[sym("var"), head(is6)], [sym("blk-ref"), head(bb), null], [sym("blk-ref"), head(bt), null]],
        null,
        null
      ),
      tail(is6)
    );
    const st4b = xaAirLOpenBlk(head(bt), null, ["cold"], st4a);
    const st4c = xaAirLCloseBlk(xaAirMkTerm("trap", [[sym("imm-sym"), "i64"], [sym("var"), v]], null, null), st4b);
    const st4d = xaAirLOpenBlk(head(bb), null, ["cold"], st4c);
    const rsr = xaAirLEmit1("irs", "i64", "call.rt", [[sym("imm-sym"), "rt_val_to_raw_i64"], [sym("var"), v]], st4d);
    const st5 = xaAirLCloseBlk(
      xaAirMkTerm("jump", [[sym("blk-ref"), head(bd), [[sym("var"), head(rsr)]]]], null, null),
      tail(rsr)
    );
    const rvr = xaAirLFreshVal("iru_", st5);
    const st6 = xaAirLOpenBlk(head(bd), [[head(rvr), "i64", null]], null, tail(rvr));
    return xaAirLUnboxI64Loop(tail(vnames), st6, cons(head(rvr), acc));
  }
}

/**
 * Lower `__xa_raw_i64_struct`: unbox i64 fields, allocate a subtag-152 object, store its tag and unboxed
 * fields, and tag as pointer 5.
 */
export function xaAirLEmitRawI64Struct(tagQ: unknown, vnames: unknown, st: unknown): unknown {
  const ur = xaAirLUnboxI64Loop(vnames, st, null);
  const rvars = head(ur);
  const st1 = tail(ur);
  const tr = xaAirLQuoteEval(xaAirLUnwrapTagSym(tagQ), st1);
  const tagV = head(tr);
  const st2 = tail(tr);
  const k = xaListLen(rvars);
  const totb = al_wrap((16n + al_wrap((k * 8n))));
  const hdr = al_wrap((al_wrap((totb * 256n)) + 152n));
  const pr = xaAirLEmit1("rs", "ptr", "l.alloc", [[sym("imm-i"), totb], [sym("imm-i"), hdr]], st2);
  const p = head(pr);
  const __th_1 = xaAirLEmit0(
    "l.store",
    [[sym("imm-type"), "val"], [sym("var"), p], [sym("imm-i"), 8n], [sym("var"), tagV]],
    tail(pr)
  );
  const __th_2 = xaAirLStoreRawFields("i64", p, rvars, 0n, __th_1);
  return xaAirLEmit1("ris", "val", "l.tag", [[sym("var"), p], [sym("imm-i"), 5n]], __th_2);
}

/**
 * Lower constant-index `__xa_raw_f64_ref` on a raw f64 struct known to hold field `ci`: load the field and box it with
 * `h.f64.box` (elided by H->L lowering when only same-block f64 consumers use it).
 */
export function xaAirLEmitRawKnownF64Ref(objV: unknown, ci: unknown, st: unknown): unknown {
  const fvr = xaAirLEmit1(
    "rfv",
    "f64",
    "l.load",
    [
      [sym("imm-type"), "f64"],
      [sym("var"), objV],
      [sym("imm-i"), al_wrap((11n + al_wrap((al_wrap((ci - 1n)) * 8n))))]
    ],
    st
  );
  return xaAirLEmit1("rfb", "val", "h.f64.box", [[sym("var"), head(fvr)]], tail(fvr));
}

/**
 * Lower constant-index `__xa_raw_i64_ref` on a raw i64 struct known to hold field `ci`: load the field and box it as a
 * fixnum, or as a bignum through cold `rt_i64_to_val` when it does not fit.
 */
export function xaAirLEmitRawKnownI64Ref(objV: unknown, ci: unknown, st: unknown): unknown {
  const rvr = xaAirLEmit1(
    "rrv",
    "i64",
    "l.load",
    [
      [sym("imm-type"), "i64"],
      [sym("var"), objV],
      [sym("imm-i"), al_wrap((11n + al_wrap((al_wrap((ci - 1n)) * 8n))))]
    ],
    st
  );
  const rv = head(rvr);
  const shr = xaAirLFreshVal("rsh_", tail(rvr));
  const ovfr = xaAirLFreshVal("rov_", tail(shr));
  const st1 = xaAirLEmitInst(
    xaAirMkInst(
      [[head(shr), "i64"], [head(ovfr), "b1"]],
      "l.mul.ovf",
      [[sym("var"), rv], [sym("imm-i"), 8n]],
      null,
      null,
      null
    ),
    tail(ovfr)
  );
  const bo = xaAirLFreshBlk("rso_", st1);
  const bv = xaAirLFreshBlk("rsv_", tail(bo));
  const bj = xaAirLFreshBlk("rsj_", tail(bv));
  const st2 = xaAirLCloseBlk(
    xaAirMkTerm(
      "br",
      [[sym("var"), head(ovfr)], [sym("blk-ref"), head(bv), null], [sym("blk-ref"), head(bo), null]],
      null,
      null
    ),
    tail(bj)
  );
  const fwr = xaAirLEmit1(
    "rfx",
    "val",
    "l.fix.word",
    [[sym("var"), head(shr)]],
    xaAirLOpenBlk(head(bo), null, null, st2)
  );
  const st3 = xaAirLCloseBlk(
    xaAirMkTerm("jump", [[sym("blk-ref"), head(bj), [[sym("var"), head(fwr)]]]], null, null),
    tail(fwr)
  );
  const bvr = xaAirLEmit1(
    "rbg",
    "val",
    "call.rt",
    [[sym("imm-sym"), "rt_i64_to_val"], [sym("var"), rv]],
    xaAirLOpenBlk(head(bv), null, ["cold"], st3)
  );
  const st4 = xaAirLCloseBlk(
    xaAirMkTerm("jump", [[sym("blk-ref"), head(bj), [[sym("var"), head(bvr)]]]], null, null),
    tail(bvr)
  );
  const resr = xaAirLFreshVal("rr_", st4);
  return cons(head(resr), xaAirLOpenBlk(head(bj), [[head(resr), "val", null]], null, tail(resr)));
}

/**
 * Field count of the raw struct (subtag `sub`) that symbol `e` names in `env` when it is a struct parameter whose
 * guard dominates the whole body (or was elided as proven): the third table of the function's FBIP slot. Else nil.
 */
export function xaAirLKnownRawStructNf(sub: unknown, e: unknown, env: unknown, st: unknown): unknown {
  const fb = xaAirLStFbip(st);
  if (((!pairp(fb)) || (!pairp(tail(fb))) || (!pairp(tail(tail(fb)))) || (!symbolp(e)))) {
    return null;
  } else {
    const km = nth(2n, fb);
    const vh = xaSbGetVal(symbolToString(e), env);
    const hit = ((stringp(vh) && (!(km === null))) ? xaSbGetVal(vh, km) : null);
    if ((pairp(hit) && al_equal(head(hit), sub))) {
      return tail(hit);
    } else {
      return null;
    }
  }
}

/**
 * Map `(pname sub nf)` struct/tuple, `(pname 'opt kind)` optional and `(pname 'st (nf . tag))` exact boxed struct
 * parameter entries through the entry environment to SSA name -> `(sub . nf)` or `('opt . kind)`, and
 * `xa-air-l-sacc-key` of the SSA name -> `(nf . tag)`.
 */
export function xaAirLKnownStructMap(kst: unknown, env: unknown, acc: unknown): unknown {
  if ((kst === null)) {
    return acc;
  } else {
    const it = head(kst);
    const vh = xaSbGetVal(nth(0n, it), env);
    const tag = nth(1n, it);
    return xaAirLKnownStructMap(tail(kst), env, (al_eq(tag, sym("notc")) ? xaSbPut(" ?notc", true, acc) : ((!stringp(vh)) ? acc : (al_eq(tag, sym("st")) ? xaSbPut(xaAirLSaccKey(vh), nth(2n, it), acc) : (al_eq(tag, sym("vs")) ? xaSbPut(xaVlinSvVsKey(vh), nth(2n, it), acc) : ((numberp(tag) || al_eq(tag, sym("opt"))) ? xaSbPut(vh, cons(tag, nth(2n, it)), acc) : acc))))));
  }
}

/**
 * Map `(pname uniq base)` unique (`!T`) parameter entries through the entry environment to ownership entries at arena
 * depth 0 (the `__u:<param>` seeds).
 */
export function xaAirLUniqParamMap(kst: unknown, env: unknown, acc: unknown): unknown {
  if ((kst === null)) {
    return acc;
  } else {
    const vh = xaSbGetVal(nth(0n, head(kst)), env);
    return xaAirLUniqParamMap(tail(kst), env, (
      (stringp(vh) && al_eq(nth(1n, head(kst)), sym("uniq")))
        ? xaSbPut(xaAirLUniqKey(nth(0n, head(kst)), vh), cons(nth(2n, head(kst)), 0n), acc)
        : acc
    ));
  }
}

/**
 * Explicit-stack walk behind xa-air-l-uniq-expr-base over `(expr . shadow)` items; `shadow` maps each name a walked
 * `let`/`let*`/`mv-let` binds to its `!T` kind ("" for a plain binder). Every value leaf must yield the one kind `acc`: a leaf
 * with no unique kind, or a second kind, fails the walk with nil, and a diverging leaf (`error`) adds no kind.
 */
export function xaAirLUniqWalk(stk: unknown, acc: unknown, env: unknown, st: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const step = xaAirLUniqStep(head(head(stk)), tail(head(stk)), env, st);
    if ((step === null)) {
      return null;
    } else if (al_eq(step, sym("div"))) {
      return xaAirLUniqWalk(tail(stk), acc, env, st);
    } else if (stringp(step)) {
      if (((acc === null) || al_equal(acc, step))) {
        return xaAirLUniqWalk(tail(stk), step, env, st);
      } else {
        return null;
      }
    } else {
      return xaAirLUniqWalk(xaAppendFast(step, tail(stk)), acc, env, st);
    }
  }
}

/**
 * One xa-air-l-uniq-walk step: the unique container kind leaf `e` yields, `'div` for a form that never returns, the
 * `(expr . shadow)` items (join arms, an update target, a `__xa_uniq` initializer) that decide its kind, or nil.
 */
export function xaAirLUniqStep(e: unknown, sh: unknown, env: unknown, st: unknown): unknown {
  if (symbolp(e)) {
    return xaAirLUniqSymSh(e, sh, env, st);
  } else if ((!(pairp(e) && symbolp(head(e)) && (!(head(e) === null)) && al_truthy(xaAirProperListP(e))))) {
    return null;
  } else {
    return xaAirLUniqFormStep(symbolToString(head(e)), tail(e), sh, env, st);
  }
}

/**
 * Kind a symbol leaf owns: a walked `let` binder shadows the function scope (a `!T` binder owns its kind, a plain
 * binder none); any other name owns what xa-air-l-uniq-sym-base finds for it in the function scope.
 */
export function xaAirLUniqSymSh(e: unknown, sh: unknown, env: unknown, st: unknown): unknown {
  const nm = (((e === null) || al_eq(e, true)) ? "" : symbolToString(e));
  if (((!(al_equal(nm, ""))) && al_truthy(xaSbHasP(nm, sh)))) {
    const k = xaSbGetVal(nm, sh);
    if (al_equal(k, "")) {
      return null;
    } else {
      return k;
    }
  } else {
    return xaAirLUniqSymBase(e, env, st);
  }
}

/**
 * Step for a call form `(hn . args)`: a join yields its value arms (a two-armed `if`, which falls through to a shared
 * nil, yields none), `__xa_uniq` its initializer (a contract `cc-borrow` read, or the nil-based marker of a typed match,
 * whose third slot is not `cc-borrow`, is entered or refused accordingly), `return-val` diverges, a local head yields no
 * kind and a module function head its `!T` return kind, else the builtin step.
 */
export function xaAirLUniqFormStep(hn: unknown, args: unknown, sh: unknown, env: unknown, st: unknown): unknown {
  const argc = xaListLen(args);
  if (al_equal(hn, "if")) {
    if ((argc === 3n)) {
      return [cons(nth(1n, args), sh), cons(nth(2n, args), sh)];
    } else {
      return null;
    }
  } else if (al_equal(hn, "cond")) {
    return xaAirLUniqCondArms(args, sh, env, st, null);
  } else if (al_equal(hn, "case")) {
    if ((argc >= 2n)) {
      return xaAirLUniqCaseArms(tail(args), sh, null);
    } else {
      return null;
    }
  } else if (al_equal(hn, "progn")) {
    if ((argc >= 1n)) {
      return [cons(xaAirLUniqLast(args), sh)];
    } else {
      return null;
    }
  } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
    return xaAirLUniqLetArm(args, sh, st);
  } else if (al_equal(hn, "mv-let")) {
    return xaAirLUniqMvletArm(args, sh);
  } else if (al_equal(hn, "__xa_uniq")) {
    if (((argc >= 2n) && (!((argc >= 3n) && al_eq(nth(2n, args), sym("cc-borrow")))))) {
      return [cons(nth(1n, args), sh)];
    } else {
      return null;
    }
  } else if (al_equal(hn, "return-val")) {
    return sym("div");
  } else if (((!al_truthy(xaBiAliasP(hn))) && (al_truthy(xaSbHasP(hn, sh)) || al_truthy(xaSbHasP(hn, env))))) {
    return null;
  } else if (((!al_truthy(xaBiAliasP(hn))) && al_truthy(xaSbHasP(hn, xaAirLStFnsigs(st))))) {
    return xaAirLUniqCallBase(hn, st);
  } else {
    return xaAirLUniqBiStep(xaBiName(hn), args, argc, sh, env, st);
  }
}

/**
 * Builtin step: a fresh container's kind, an ownership-preserving update's target arm, `'div` for `error` (also its
 * `__xa_b_error` alias, the `match` fallthrough), or nil.
 */
export function xaAirLUniqBiStep(bn: unknown, args: unknown, argc: unknown, sh: unknown, env: unknown, st: unknown): unknown {
  const fp = xaAirLUniqFreshBase(bn, argc);
  const ui = ((fp === null) ? xaAirLUniqUpdIdx(bn, argc) : -1n);
  if ((!(fp === null))) {
    return fp;
  } else if ((ui >= 0n)) {
    return [cons(nth(ui, args), sh)];
  } else if ((al_equal(bn, "error") || al_equal(bn, "__xa_contract_fail"))) {
    return sym("div");
  } else if ((al_truthy(xaAirLApplyVecP(bn, args, env, st)) &&
    (!(al_truthy(xaSbHasP(symbolToString(head(args)), sh)))))) {
    return "vec";
  } else {
    return null;
  }
}

/**
 * Value arms of a `cond` whose every clause has a body and whose last test is an unshadowed `t`, `else` or
 * `otherwise` (a catch-all for codegen and the uniqueness checker alike, so no fallthrough yields nil), else nil.
 */
export function xaAirLUniqCondArms(cls: unknown, sh: unknown, env: unknown, st: unknown, acc: unknown): unknown {
  if ((!(pairp(cls) &&
    pairp(head(cls)) &&
    al_truthy(xaAirProperListP(head(cls))) &&
    pairp(tail(head(cls)))))) {
    return null;
  } else if (pairp(tail(cls))) {
    return xaAirLUniqCondArms(tail(cls), sh, env, st, cons(cons(xaAirLUniqLast(tail(head(cls))), sh), acc));
  } else if (al_truthy(xaAirLUniqCatchAllP(head(head(cls)), sh, env, st))) {
    return cons(cons(xaAirLUniqLast(tail(head(cls))), sh), acc);
  } else {
    return null;
  }
}

/**
 * True for a `cond` test codegen (xa-air-l-is-cond-default-p) and the uniqueness checker both take as unconditional,
 * with no walked `let` binder shadowing the keyword.
 */
export function xaAirLUniqCatchAllP(tst: unknown, sh: unknown, env: unknown, st: unknown): unknown {
  return (
    symbolp(tst)
      ? (
        (!(tst === null))
          ? (
            al_truthy(xaAirLIsCondDefaultP(tst, env, xaAirLStFnsigs(st)))
              ? al_bool((!(al_truthy(xaSbHasP(symbolToString(tst), sh)))))
              : null
          )
          : null
      )
      : null
  );
}

/** Value arms of `case` clauses that all have a body, the last one a `t`/`else` default, else nil. */
export function xaAirLUniqCaseArms(cls: unknown, sh: unknown, acc: unknown): unknown {
  if ((!(pairp(cls) &&
    pairp(head(cls)) &&
    al_truthy(xaAirProperListP(head(cls))) &&
    pairp(tail(head(cls)))))) {
    return null;
  } else if (pairp(tail(cls))) {
    return xaAirLUniqCaseArms(tail(cls), sh, cons(cons(xaAirLUniqLast(tail(head(cls))), sh), acc));
  } else if (al_truthy(xaAirLIsCaseDefaultP(head(head(cls))))) {
    return cons(cons(xaAirLUniqLast(tail(head(cls))), sh), acc);
  } else {
    return null;
  }
}

/** Body value of a walked `let`/`let*` as one arm whose shadow adds the binders, else nil for a malformed form. */
export function xaAirLUniqLetArm(args: unknown, sh: unknown, st: unknown): unknown {
  if ((pairp(args) && pairp(tail(args)) && al_truthy(xaAirProperListP(head(args))))) {
    const sh2 = xaAirLUniqLetShadow(head(args), sh, xaAirLStSetqnames(st));
    if (al_eq(sh2, sym("bad"))) {
      return null;
    } else {
      return [cons(xaAirLUniqLast(tail(args)), sh2)];
    }
  } else {
    return null;
  }
}

/**
 * Last body form of a walked `mv-let` as one arm whose shadow adds its binders as plain names (the uniqueness checker
 * binds them shared), else nil for a malformed form or an empty body.
 */
export function xaAirLUniqMvletArm(args: unknown, sh: unknown): unknown {
  if ((pairp(args) &&
    pairp(tail(args)) &&
    pairp(tail(tail(args))) &&
    al_truthy(xaAirProperListP(head(args))))) {
    const sh2 = xaAirLUniqPlainShadow(head(args), sh);
    if (al_eq(sh2, sym("bad"))) {
      return null;
    } else {
      return [cons(xaAirLUniqLast(tail(tail(args))), sh2)];
    }
  } else {
    return null;
  }
}

/** Shadow map extended with symbol binders that own nothing (""), or `'bad` for a non-symbol binder. */
export function xaAirLUniqPlainShadow(vars: unknown, sh: unknown): unknown {
  if ((vars === null)) {
    return sh;
  } else if (((!symbolp(head(vars))) || (head(vars) === null))) {
    return sym("bad");
  } else {
    return xaAirLUniqPlainShadow(tail(vars), xaSbPut(symbolToString(head(vars)), "", sh));
  }
}

/**
 * Shadow map extended with a binding list in order: a binder whose initializer is a `(__xa_uniq "kind" ...)` cast (a
 * `!T` binding the uniqueness checker verified) owns that kind; any other binder, or a name `__xa_setq` mutates, owns
 * none (""); `'bad` for a malformed binding.
 */
export function xaAirLUniqLetShadow(bnds: unknown, sh: unknown, sq: unknown): unknown {
  if ((bnds === null)) {
    return sh;
  } else {
    const b0 = xaAirLLetBindName(head(bnds));
    if ((b0 === null)) {
      return sym("bad");
    } else {
      return xaAirLUniqLetShadow(tail(bnds), xaSbPut(head(b0), (al_truthy(xaSbHasP(head(b0), sq)) ? "" : xaAirLUniqInitKind(nth(1n, b0))), sh), sq);
    }
  }
}

/**
 * Kind a `!T` binder's `(__xa_uniq "kind" init ...)` initializer casts to, else "" (a contract's non-copying rebind of
 * a `cc-borrow` read owns nothing, see xa-cc-borrow-read-p).
 */
export function xaAirLUniqInitKind(rhs: unknown): unknown {
  if ((pairp(rhs) &&
    symbolp(head(rhs)) &&
    (!(head(rhs) === null)) &&
    al_equal(symbolToString(head(rhs)), "__xa_uniq") &&
    pairp(tail(rhs)) &&
    pairp(tail(tail(rhs))) &&
    stringp(nth(1n, rhs)) &&
    (!(al_truthy(xaCcBorrowReadP(nth(2n, rhs))))))) {
    return nth(1n, rhs);
  } else {
    return "";
  }
}

/** Last element of a non-empty proper list. */
export function xaAirLUniqLast(xs: unknown): unknown {
  if (pairp(tail(xs))) {
    return xaAirLUniqLast(tail(xs));
  } else {
    return head(xs);
  }
}

/**
 * Lower constant-index `__xa_raw_{f64,i64}_ref`: check tag/subtag via `h.is`, refine to the exact raw-struct kind
 * after the subtag check, verify header size, load and box the raw field (with overflow-to-bignum for i64), or
 * fall back to `rt_b_vec_ref`.
 */
export function xaAirLEmitRawCheckedRef(sub: unknown, objV: unknown, ci: unknown, st: unknown): unknown {
  const reqb = al_wrap((16n + al_wrap((ci * 8n))));
  const off = al_wrap((11n + al_wrap((al_wrap((ci - 1n)) * 8n))));
  const kstr = ((sub === 120n) ? "raw-f64-struct" : "raw-i64-struct");
  const kr = xaAirLEmit1("rsk", "b1", "h.is", [[sym("imm-kind"), kstr], [sym("var"), objV]], st);
  const bl = xaAirLFreshBlk("rsl_", tail(kr));
  const bf = xaAirLFreshBlk("rsf_", tail(bl));
  const bs = xaAirLFreshBlk("rss_", tail(bf));
  const bj = xaAirLFreshBlk("rsj_", tail(bs));
  const st1 = xaAirLCloseBlk(
    xaAirMkTerm(
      "br",
      [[sym("var"), head(kr)], [sym("blk-ref"), head(bl), null], [sym("blk-ref"), head(bs), null]],
      null,
      null
    ),
    tail(bj)
  );
  const st2 = xaAirLOpenBlk(head(bl), null, null, st1);
  const vrv = xaAirLEmit1("rsr", "val", "h.refine", [[sym("var"), objV], [sym("imm-fact"), ["kind", kstr]]], st2);
  const rv = head(vrv);
  const hdrr = xaAirLEmit1(
    "rhdr",
    "i64",
    "l.load",
    [[sym("imm-type"), "i64"], [sym("var"), rv], [sym("imm-i"), -5n]],
    tail(vrv)
  );
  const szr = xaAirLEmit1("rsz", "i64", "l.shr", [[sym("var"), head(hdrr)], [sym("imm-i"), 8n]], tail(hdrr));
  const szok = xaAirLEmit1("rlen", "b1", "l.uge", [[sym("var"), head(szr)], [sym("imm-i"), reqb]], tail(szr));
  const st3 = xaAirLCloseBlk(
    xaAirMkTerm(
      "br",
      [[sym("var"), head(szok)], [sym("blk-ref"), head(bf), null], [sym("blk-ref"), head(bs), null]],
      null,
      null
    ),
    tail(szok)
  );
  const st4 = xaAirLOpenBlk(head(bf), null, null, st3);
  const st5 = (
    (sub === 120n)
      ? (() => {
        const fvr = xaAirLEmit1(
          "rfv",
          "f64",
          "l.load",
          [[sym("imm-type"), "f64"], [sym("var"), rv], [sym("imm-i"), off]],
          st4
        );
        const bpr = xaAirLEmit1("fbp", "ptr", "l.alloc", [[sym("imm-i"), 16n], [sym("imm-i"), 4312n]], tail(fvr));
        const st4a = xaAirLEmit0(
          "l.store",
          [[sym("imm-type"), "f64"], [sym("var"), head(bpr)], [sym("imm-i"), 8n], [sym("var"), head(fvr)]],
          tail(bpr)
        );
        const bxr = xaAirLEmit1("fbx", "val", "l.tag", [[sym("var"), head(bpr)], [sym("imm-i"), 5n]], st4a);
        return xaAirLCloseBlk(
          xaAirMkTerm("jump", [[sym("blk-ref"), head(bj), [[sym("var"), head(bxr)]]]], null, null),
          tail(bxr)
        );
      })()
      : (() => {
        const rvr = xaAirLEmit1(
          "rrv",
          "i64",
          "l.load",
          [[sym("imm-type"), "i64"], [sym("var"), rv], [sym("imm-i"), off]],
          st4
        );
        const iv = head(rvr);
        const shr = xaAirLFreshVal("rsh_", tail(rvr));
        const ovfr = xaAirLFreshVal("rov_", tail(shr));
        const st4a = xaAirLEmitInst(
          xaAirMkInst(
            [[head(shr), "i64"], [head(ovfr), "b1"]],
            "l.mul.ovf",
            [[sym("var"), iv], [sym("imm-i"), 8n]],
            null,
            null,
            null
          ),
          tail(ovfr)
        );
        const bo = xaAirLFreshBlk("rso_", st4a);
        const bv = xaAirLFreshBlk("rsv_", tail(bo));
        const st4b = xaAirLCloseBlk(
          xaAirMkTerm(
            "br",
            [[sym("var"), head(ovfr)], [sym("blk-ref"), head(bv), null], [sym("blk-ref"), head(bo), null]],
            null,
            null
          ),
          tail(bv)
        );
        const st4c = xaAirLOpenBlk(head(bo), null, null, st4b);
        const fwr = xaAirLEmit1("rfx", "val", "l.fix.word", [[sym("var"), head(shr)]], st4c);
        const st4d = xaAirLCloseBlk(
          xaAirMkTerm("jump", [[sym("blk-ref"), head(bj), [[sym("var"), head(fwr)]]]], null, null),
          tail(fwr)
        );
        const st4e = xaAirLOpenBlk(head(bv), null, ["cold"], st4d);
        const bvr = xaAirLEmit1("rbg", "val", "call.rt", [[sym("imm-sym"), "rt_i64_to_val"], [sym("var"), iv]], st4e);
        return xaAirLCloseBlk(
          xaAirMkTerm("jump", [[sym("blk-ref"), head(bj), [[sym("var"), head(bvr)]]]], null, null),
          tail(bvr)
        );
      })()
  );
  const st6 = xaAirLOpenBlk(head(bs), null, ["cold"], st5);
  const cir = xaAirLEmitInt(ci, st6);
  const svr = xaAirLEmit1(
    "rsv",
    "val",
    "call.rt",
    [[sym("imm-sym"), "rt_b_vec_ref"], [sym("var"), objV], [sym("var"), head(cir)]],
    tail(cir)
  );
  const st7 = xaAirLCloseBlk(
    xaAirMkTerm("jump", [[sym("blk-ref"), head(bj), [[sym("var"), head(svr)]]]], null, null),
    tail(svr)
  );
  const resr = xaAirLFreshVal("rr_", st7);
  const st8 = xaAirLOpenBlk(head(bj), [[head(resr), "val", null]], null, tail(resr));
  return cons(head(resr), st8);
}

/** Return true when every byte of `s` from index `i` through `n - 1` is 7-bit ASCII (< 128). */
export function xaAirLSymcaseAsciiP(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if ((al_at(s, i) >= 128n)) {
    return null;
  } else {
    return xaAirLSymcaseAsciiP(s, al_wrap((i + 1n)), n);
  }
}

/** Sample one discriminating byte from a symbol name (`>= 0` fixed offset, `-1` last, `-2` mid, `<= -100` clamped). */
export function xaAirLSymcaseByteAt(s: unknown, sel: unknown): unknown {
  if ((sel >= 0n)) {
    return al_at(s, sel);
  } else if ((sel === -1n)) {
    return al_at(s, al_wrap((al_len(s) - 1n)));
  } else if ((sel <= -100n)) {
    const k = al_wrap((-100n - sel));
    const lst = al_wrap((al_len(s) - 1n));
    return al_at(s, ((k < lst) ? k : lst));
  } else {
    return al_at(s, (al_len(s) >> 1n));
  }
}

/** Pack symbol length and up to two sampled bytes into a compact hash pre-key. */
export function xaAirLSymcaseKey(s: unknown, sel1: unknown, sel2: unknown): unknown {
  const n = al_len(s);
  const b1 = ((sel1 === null) ? 0n : xaAirLSymcaseByteAt(s, sel1));
  const b2 = ((sel2 === null) ? 0n : xaAirLSymcaseByteAt(s, sel2));
  return al_wrap((al_wrap((n << 16n)) + al_wrap((al_wrap((b1 << 8n)) + b2))));
}

/** Combine symbol length and three sampled bytes via shifts and XOR when two bytes cannot disambiguate all keys. */
export function xaAirLSymcaseKey3(s: unknown, sel1: unknown, sel2: unknown, sel3: unknown): unknown {
  const n = al_len(s);
  const b1 = xaAirLSymcaseByteAt(s, sel1);
  const b2 = xaAirLSymcaseByteAt(s, sel2);
  const b3 = xaAirLSymcaseByteAt(s, sel3);
  return (((al_wrap((n << 18n)) ^ al_wrap((b1 << 11n))) ^ al_wrap((b2 << 5n))) ^ b3);
}

/** Build candidate byte-offset selectors `0..lim-1` plus `-1` (last byte) and `-2` (midpoint). */
export function xaAirLSymcaseCandsLoop(cur: unknown, lim: unknown, acc: unknown): unknown {
  if ((cur >= lim)) {
    return reverse(cons(-2n, cons(-1n, acc)));
  } else {
    return xaAirLSymcaseCandsLoop(al_wrap((cur + 1n)), lim, cons(cur, acc));
  }
}

/** Build clamped byte-offset selectors `-100 - k` for offsets `k` in `cur..lim-1` to distinguish mixed-length names. */
export function xaAirLSymcaseClampCandsLoop(cur: unknown, lim: unknown, acc: unknown): unknown {
  if ((cur >= lim)) {
    return reverse(acc);
  } else {
    return xaAirLSymcaseClampCandsLoop(al_wrap((cur + 1n)), lim, cons(al_wrap((-100n - cur)), acc));
  }
}

/** Take at most `n` leading elements of `xs` to bound the 3-byte selector triple search. */
export function xaAirLSymcaseTake(xs: unknown, n: unknown, acc: unknown): unknown {
  if (((xs === null) || (n <= 0n))) {
    return reverse(acc);
  } else {
    return xaAirLSymcaseTake(tail(xs), al_wrap((n - 1n)), cons(head(xs), acc));
  }
}

/** Test whether a 0-, 1-, or 2-byte selector tuple assigns a unique pre-key to every symbol entry. */
export function xaAirLSymcasePairKeys(syms: unknown, sel1: unknown, sel2: unknown, seen: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return reverse(acc);
  } else {
    const it = head(syms);
    const k = xaAirLSymcaseKey(head(it), sel1, sel2);
    if (al_truthy(xaSbHasP(k, seen))) {
      return null;
    } else {
      return xaAirLSymcasePairKeys(tail(syms), sel1, sel2, xaSbPut(k, true, seen), cons(cons(k, it), acc));
    }
  }
}

/** Test whether a 3-byte selector triple assigns a unique pre-key to every symbol entry. */
export function xaAirLSymcasePairKeys3(syms: unknown, sel1: unknown, sel2: unknown, sel3: unknown, seen: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return reverse(acc);
  } else {
    const it = head(syms);
    const k = xaAirLSymcaseKey3(head(it), sel1, sel2, sel3);
    if (al_truthy(xaSbHasP(k, seen))) {
      return null;
    } else {
      return xaAirLSymcasePairKeys3(tail(syms), sel1, sel2, sel3, xaSbPut(k, true, seen), cons(cons(k, it), acc));
    }
  }
}

/** Search pairs of byte-offset selectors for a collision-free symbol pre-key. */
export function xaAirLSymcaseFindSels2(syms: unknown, c1: unknown, rem2: unknown, allc: unknown): unknown {
  if ((c1 === null)) {
    return null;
  } else if ((rem2 === null)) {
    const nx = tail(c1);
    if (((nx === null) || (tail(nx) === null))) {
      return null;
    } else {
      return xaAirLSymcaseFindSels2(syms, nx, tail(nx), allc);
    }
  } else {
    const res = xaAirLSymcasePairKeys(syms, head(c1), head(rem2), null, null);
    if ((!(res === null))) {
      return [head(c1), head(rem2), res];
    } else {
      return xaAirLSymcaseFindSels2(syms, c1, tail(rem2), allc);
    }
  }
}

/** Try single byte-offset selectors first before falling back to 2-byte selector pairs. */
export function xaAirLSymcaseFindSels1(syms: unknown, cands: unknown, allc: unknown): unknown {
  if ((cands === null)) {
    return xaAirLSymcaseFindSels2(syms, allc, (pairp(allc) ? tail(allc) : null), allc);
  } else {
    const res = xaAirLSymcasePairKeys(syms, head(cands), null, null, null);
    if ((!(res === null))) {
      return [head(cands), null, res];
    } else {
      return xaAirLSymcaseFindSels1(syms, tail(cands), allc);
    }
  }
}

/** Search ordered selector triples from the candidate list for a collision-free 3-byte pre-key. */
export function xaAirLSymcaseFindSels3(syms: unknown, c1: unknown, c2: unknown, c3: unknown): unknown {
  if ((c1 === null)) {
    return null;
  } else if (((c2 === null) || (tail(c2) === null))) {
    if ((tail(c1) === null)) {
      return null;
    } else {
      const n2 = tail(tail(c1));
      return xaAirLSymcaseFindSels3(syms, tail(c1), n2, (pairp(n2) ? tail(n2) : null));
    }
  } else if ((c3 === null)) {
    return xaAirLSymcaseFindSels3(syms, c1, tail(c2), tail(tail(c2)));
  } else {
    const r = xaAirLSymcasePairKeys3(syms, head(c1), head(c2), head(c3), null, null);
    if ((!(r === null))) {
      return [head(c1), head(c2), head(c3), r];
    } else {
      return xaAirLSymcaseFindSels3(syms, c1, c2, tail(c3));
    }
  }
}

/** Find the simplest collision-free byte-selector tuple (0, 1, 2, or 3 bytes) distinguishing all case symbols. */
export function xaAirLSymcaseFindSels(syms: unknown, minlen: unknown, maxlen: unknown): unknown {
  const res0 = xaAirLSymcasePairKeys(syms, null, null, null, null);
  if ((!(res0 === null))) {
    return [null, null, null, res0];
  } else {
    const lim = ((minlen < 16n) ? minlen : 16n);
    const clim = ((maxlen < 16n) ? maxlen : 16n);
    const cands = xaAppendFast(xaAirLSymcaseCandsLoop(0n, lim, null), xaAirLSymcaseClampCandsLoop(lim, clim, null));
    const r12 = xaAirLSymcaseFindSels1(syms, cands, cands);
    if ((!(r12 === null))) {
      return [head(r12), nth(1n, r12), null, nth(2n, r12)];
    } else {
      const r3 = xaAirLSymcasePairKeys3(syms, 0n, -2n, -1n, null, null);
      if ((!(r3 === null))) {
        return [0n, -2n, -1n, r3];
      } else {
        const tc = xaAirLSymcaseTake(cands, 12n, null);
        return xaAirLSymcaseFindSels3(syms, tc, (pairp(tc) ? tail(tc) : null), ((pairp(tc) && pairp(tail(tc))) ? tail(tail(tc)) : null));
      }
    }
  }
}

/** Round a symbol count up to the next power of two (minimum `p`) for perfect-hash table sizing. */
export function xaAirLSymcaseNextPow2(n: unknown, p: unknown): unknown {
  if ((p >= n)) {
    return p;
  } else {
    return xaAirLSymcaseNextPow2(n, al_wrap((p * 2n)));
  }
}

/** Test whether `((key * mult) >> sh) & mask` maps every symbol pre-key to a distinct table slot. */
export function xaAirLSymcaseTrySlots(klist: unknown, mask: unknown, mult: unknown, sh: unknown, smap: unknown): unknown {
  if ((klist === null)) {
    return smap;
  } else {
    const it = head(klist);
    const key = head(it);
    const slot = ((al_wrap((key * mult)) >> (sh & 63n)) & mask);
    if (al_truthy(xaSbHasP(slot, smap))) {
      return null;
    } else {
      return xaAirLSymcaseTrySlots(tail(klist), mask, mult, sh, xaSbPut(slot, tail(it), smap));
    }
  }
}

/** Search candidate right-shift amounts for a collision-free multiplicative perfect hash. */
export function xaAirLSymcaseTryShifts(klist: unknown, mask: unknown, mult: unknown, shifts: unknown): unknown {
  if ((shifts === null)) {
    return null;
  } else {
    const sh = head(shifts);
    const hit = xaAirLSymcaseTrySlots(klist, mask, mult, sh, null);
    if ((!(hit === null))) {
      return cons(sh, hit);
    } else {
      return xaAirLSymcaseTryShifts(klist, mask, mult, tail(shifts));
    }
  }
}

/** Search candidate hash multipliers for a collision-free slot mapping. */
export function xaAirLSymcaseTryMults(klist: unknown, mask: unknown, mults: unknown, shifts: unknown): unknown {
  if ((mults === null)) {
    return null;
  } else {
    const mult = head(mults);
    const hit = xaAirLSymcaseTryShifts(klist, mask, mult, shifts);
    if ((!(hit === null))) {
      return cons(mult, hit);
    } else {
      return xaAirLSymcaseTryMults(klist, mask, tail(mults), shifts);
    }
  }
}

/** Search candidate power-of-two table sizes (up to 256) for a minimal collision-free perfect hash. */
export function xaAirLSymcaseTryMs(klist: unknown, ms: unknown, mults: unknown, shifts: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else {
    const m = head(ms);
    const hit = xaAirLSymcaseTryMults(klist, al_wrap((m - 1n)), mults, shifts);
    if ((!(hit === null))) {
      return [m, head(hit), head(tail(hit)), tail(tail(hit))];
    } else {
      return xaAirLSymcaseTryMs(klist, tail(ms), mults, shifts);
    }
  }
}

/** Solve an O(1) multiplicative perfect hash `(sel1 sel2 msz mult sh smap sel3)` for a symbol `case`, or nil. */
export function xaAirLSymcaseSolve(syms: unknown, cnt: unknown, minlen: unknown, maxlen: unknown): unknown {
  const sels = xaAirLSymcaseFindSels(syms, minlen, maxlen);
  if ((sels === null)) {
    return null;
  } else {
    const sel1 = head(sels);
    const sel2 = nth(1n, sels);
    const sel3 = nth(2n, sels);
    const klist = nth(3n, sels);
    const m0 = xaAirLSymcaseNextPow2(cnt, 4n);
    const m1 = ((al_wrap((m0 * 2n)) < 256n) ? al_wrap((m0 * 2n)) : 256n);
    const m2 = ((al_wrap((m0 * 4n)) < 256n) ? al_wrap((m0 * 4n)) : 256n);
    const ms = ((m0 > 256n) ? null : ((m0 === 256n) ? [256n] : ((m1 === m2) ? [m0, m1] : [m0, m1, m2])));
    const s1 = [16n, 8n, 0n, 12n, 4n, 20n, 24n, 28n, 22n, 18n, 14n, 10n, 6n, 2n, 26n, 30n, 32n, 34n, 36n];
    const h1 = xaAirLSymcaseTryMs(klist, ms, [1n], [0n, 8n, 16n, 1n, 2n, 4n, 12n, 20n]);
    const sol = (
      (!(h1 === null))
        ? h1
        : xaAirLSymcaseTryMs(klist, ms, [
          1103515245n,
          1664525n,
          2147483629n,
          1597334677n,
          2050157723n,
          1839767929n,
          134775813n,
          2000000033n,
          1013904223n,
          48271n
        ], s1)
    );
    if ((sol === null)) {
      return null;
    } else {
      return [sel1, sel2, head(sol), nth(1n, sol), nth(2n, sol), nth(3n, sol), sel3];
    }
  }
}

/** Bucket canonical symbol names by first byte and length. Reject skewed tables rather than growing a linear search. */
export function xaAirLSymcasePrefixSlots(syms: unknown, mask: unknown, slots: unknown): unknown {
  if ((syms === null)) {
    return slots;
  } else {
    const it = head(syms);
    const s = head(it);
    const k = (al_wrap((al_at(s, 0n) + al_wrap((al_len(s) << 2n)))) & mask);
    const bucket = xaSbGetVal(k, slots);
    if ((pairp(bucket) && pairp(tail(bucket)) && pairp(tail(tail(bucket))))) {
      return null;
    } else {
      return xaAirLSymcasePrefixSlots(tail(syms), mask, xaSbPut(k, cons(tail(it), bucket), slots));
    }
  }
}

/** Prefer a cheap bounded prefix dispatch on medium-sized, well-distributed cases; keep the PHF for skewed names. */
export function xaAirLSymcasePrefix(syms: unknown, cnt: unknown): unknown {
  if (((cnt >= 12n) && (cnt <= 64n))) {
    const n = xaAirLSymcaseNextPow2(al_wrap((cnt * 2n)), 32n);
    const slots = xaAirLSymcasePrefixSlots(syms, al_wrap((n - 1n)), new Map());
    if ((slots === null)) {
      return null;
    } else {
      return [sym("prefix"), n, slots];
    }
  } else {
    return null;
  }
}

/** Classify and deduplicate one `case` clause's keys (nil, t, PHF/non-PHF symbol, fixnum, other), keeping first match. */
export function xaAirLCaseScanKeys(keys: unknown, armIdx: unknown, pst: unknown, keptP: unknown): unknown {
  if ((keys === null)) {
    return cons(keptP, pst);
  } else {
    const k = head(keys);
    const rem = tail(keys);
    const seenSym = nth(0n, pst);
    const seenFx = nth(1n, pst);
    const seenNil = nth(2n, pst);
    const tArm = nth(3n, pst);
    const pi = nth(4n, pst);
    const nonphf = nth(5n, pst);
    const fi = nth(6n, pst);
    const allRev = nth(7n, pst);
    if ((k === null)) {
      if (al_truthy(seenNil)) {
        return xaAirLCaseScanKeys(rem, armIdx, pst, keptP);
      } else {
        return xaAirLCaseScanKeys(rem, armIdx, [seenSym, seenFx, true, tArm, pi, nonphf, fi, cons([null, null, armIdx], allRev)], true);
      }
    } else if ((al_eq(k, true) || (symbolp(k) && al_equal(stringDowncase(symbolToString(k)), "t")))) {
      if ((!(tArm === null))) {
        return xaAirLCaseScanKeys(rem, armIdx, pst, keptP);
      } else {
        return xaAirLCaseScanKeys(rem, armIdx, [seenSym, seenFx, seenNil, armIdx, pi, nonphf, fi, cons([true, true, armIdx], allRev)], true);
      }
    } else if (symbolp(k)) {
      const orig = symbolToString(k);
      const low = stringDowncase(orig);
      if (al_truthy(xaSbHasP(low, seenSym))) {
        return xaAirLCaseScanKeys(rem, armIdx, pst, keptP);
      } else {
        const nsym = xaSbPut(low, true, seenSym);
        const slen = al_len(low);
        if (((slen >= 1n) && (slen < 256n) && al_truthy(xaAirLSymcaseAsciiP(low, 0n, slen)))) {
          const pc = nth(1n, pi);
          const nmin = ((pc === 0n) ? slen : ((slen < nth(2n, pi)) ? slen : nth(2n, pi)));
          const nmax = ((pc === 0n) ? slen : ((slen > nth(3n, pi)) ? slen : nth(3n, pi)));
          const npi = [cons([low, orig, armIdx], nth(0n, pi)), al_wrap((pc + 1n)), nmin, nmax];
          return xaAirLCaseScanKeys(rem, armIdx, [nsym, seenFx, seenNil, tArm, npi, nonphf, fi, cons([sym("phf-sym"), orig, armIdx], allRev)], true);
        } else {
          return xaAirLCaseScanKeys(rem, armIdx, [
            nsym,
            seenFx,
            seenNil,
            tArm,
            pi,
            cons([orig, armIdx], nonphf),
            fi,
            cons([sym("nonphf-sym"), orig, armIdx], allRev)
          ], true);
        }
      }
    } else if ((numberp(k) && (!f64p(k)) && al_truthy(xaAirLFixnumFits(k)))) {
      if (al_truthy(xaSbHasP(k, seenFx))) {
        return xaAirLCaseScanKeys(rem, armIdx, pst, keptP);
      } else {
        const nfx = xaSbPut(k, true, seenFx);
        const fc = nth(1n, fi);
        const nmin = ((fc === 0n) ? k : ((k < nth(2n, fi)) ? k : nth(2n, fi)));
        const nmax = ((fc === 0n) ? k : ((k > nth(3n, fi)) ? k : nth(3n, fi)));
        const nfi = [cons(cons(k, armIdx), nth(0n, fi)), al_wrap((fc + 1n)), nmin, nmax];
        return xaAirLCaseScanKeys(rem, armIdx, [seenSym, nfx, seenNil, tArm, pi, nonphf, nfi, cons([sym("fix"), k, armIdx], allRev)], true);
      }
    } else {
      return xaAirLCaseScanKeys(rem, armIdx, [seenSym, seenFx, seenNil, tArm, pi, nonphf, fi, cons([sym("other"), k, armIdx], allRev)], true);
    }
  }
}

/** Scan `case` clauses up to the first default clause; return `(pst arms def-body)` or nil on malformed syntax. */
export function xaAirLCaseScanClauses(cls: unknown, pst: unknown, armsRev: unknown, nextArm: unknown): unknown {
  if ((cls === null)) {
    return [pst, reverse(armsRev), null];
  } else {
    const cl = head(cls);
    const rem = tail(cls);
    if ((!(pairp(cl) && al_truthy(xaAirProperListP(cl))))) {
      return null;
    } else {
      const hd = head(cl);
      const body = tail(cl);
      if (al_truthy(xaAirLIsCaseDefaultP(hd))) {
        return [pst, reverse(armsRev), body];
      } else if ((pairp(hd) && (!al_truthy(xaAirProperListP(hd))))) {
        return null;
      } else {
        const keys = ((hd === null) ? null : (pairp(hd) ? hd : [hd]));
        if ((keys === null)) {
          return xaAirLCaseScanClauses(rem, pst, armsRev, nextArm);
        } else {
          const kr = xaAirLCaseScanKeys(keys, nextArm, pst, null);
          if (al_truthy(head(kr))) {
            return xaAirLCaseScanClauses(rem, tail(kr), cons(cons(nextArm, body), armsRev), al_wrap((nextArm + 1n)));
          } else {
            return xaAirLCaseScanClauses(rem, tail(kr), armsRev, nextArm);
          }
        }
      }
    }
  }
}

/** Keep only keys that can still match in the fallback chain after tag-partitioned symbol PHF and/or fixnum dispatch. */
export function xaAirLCaseFilterRem(items: unknown, useSym: unknown, useFx: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else {
    const it = head(items);
    const kd = nth(0n, it);
    const rem = tail(items);
    if ((al_eq(kd, sym("phf-sym")) || al_eq(kd, sym("nonphf-sym")))) {
      if (al_truthy(useSym)) {
        return xaAirLCaseFilterRem(rem, useSym, useFx, acc);
      } else {
        return xaAirLCaseFilterRem(rem, useSym, useFx, cons([sym("sym"), nth(1n, it), nth(2n, it)], acc));
      }
    } else if (al_eq(kd, true)) {
      if (al_truthy(useSym)) {
        return xaAirLCaseFilterRem(rem, useSym, useFx, acc);
      } else {
        return xaAirLCaseFilterRem(rem, useSym, useFx, cons(it, acc));
      }
    } else if (al_eq(kd, sym("fix"))) {
      if (al_truthy(useFx)) {
        return xaAirLCaseFilterRem(rem, useSym, useFx, acc);
      } else {
        return xaAirLCaseFilterRem(rem, useSym, useFx, cons(it, acc));
      }
    } else {
      return xaAirLCaseFilterRem(rem, useSym, useFx, cons(it, acc));
    }
  }
}

/** Plan fast-path `case` lowering (symbol PHF and/or fixnum switch/BST plus remaining chain), or nil to use the linear chain. */
export function xaAirLCasePlan(cls: unknown): unknown {
  const initPst = [new Map(), new Map(), null, null, [null, 0n, 0n, 0n], null, [null, 0n, 0n, 0n], null];
  const sc = xaAirLCaseScanClauses(cls, initPst, null, 0n);
  if ((sc === null)) {
    return null;
  } else {
    const pst = nth(0n, sc);
    const arms = nth(1n, sc);
    const defBody = nth(2n, sc);
    const tArm = nth(3n, pst);
    const pi = nth(4n, pst);
    const phfSyms = reverse(nth(0n, pi));
    const phfCnt = nth(1n, pi);
    const phfMin = nth(2n, pi);
    const phfMax = nth(3n, pi);
    const nonphf = reverse(nth(5n, pst));
    const fi = nth(6n, pst);
    const fxItems = reverse(nth(0n, fi));
    const fxCnt = nth(1n, fi);
    const fxMin = nth(2n, fi);
    const fxMax = nth(3n, fi);
    const allItems = reverse(nth(7n, pst));
    const prefix = xaAirLSymcasePrefix(phfSyms, phfCnt);
    const sol = (al_truthy(prefix) ? prefix : (((phfCnt >= 4n) && (phfCnt <= 256n)) ? xaAirLSymcaseSolve(phfSyms, phfCnt, phfMin, phfMax) : null));
    const useSym = al_bool((!(sol === null)));
    const useFx = al_bool((fxCnt >= 4n));
    if (((!al_truthy(useSym)) && (!al_truthy(useFx)))) {
      return null;
    } else {
      const symSpec = (al_truthy(useSym) ? [sol, phfMin, phfMax, tArm, nonphf] : null);
      const fxSpec = (al_truthy(useFx) ? [fxItems, fxCnt, fxMin, fxMax] : null);
      const remItems = xaAirLCaseFilterRem(allItems, useSym, useFx, null);
      return [arms, defBody, symSpec, fxSpec, remItems];
    }
  }
}

/** Allocate one shared arm block per reachable `case` clause and return `(arm-blk-map arm-blks st)`. */
export function xaAirLCaseAllocArms(arms: unknown, abMap: unknown, abAcc: unknown, st: unknown): unknown {
  if ((arms === null)) {
    return [abMap, reverse(abAcc), st];
  } else {
    const a = head(arms);
    const br = xaAirLFreshBlk("csa_", st);
    const ab = head(br);
    return xaAirLCaseAllocArms(tail(arms), xaSbPut(head(a), ab, abMap), cons(cons(ab, tail(a)), abAcc), tail(br));
  }
}

/** Emit AIR-L instructions loading and zero-extending one discriminating byte from symbol name `nm` (length `ln`). */
export function xaAirLSymcaseEmitByte(nm: unknown, ln: unknown, lm1Opt: unknown, sel: unknown, st: unknown): unknown {
  if ((sel >= 0n)) {
    const rb = xaAirLEmit1(
      "csb",
      "i8",
      "l.load",
      [[sym("imm-type"), "i8"], [sym("var"), nm], [sym("imm-i"), al_wrap((14n + sel))]],
      st
    );
    return xaAirLEmit1("csbz", "i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(rb)]], tail(rb));
  } else if ((sel === -1n)) {
    const ri = (
      (lm1Opt === null)
        ? xaAirLEmit1("csi", "i64", "l.sub", [[sym("var"), ln], [sym("imm-i"), 1n]], st)
        : cons(lm1Opt, st)
    );
    const rb = xaAirLEmit1(
      "csb",
      "i8",
      "l.loadx",
      [
        [sym("imm-type"), "i8"],
        [sym("var"), nm],
        [sym("var"), head(ri)],
        [sym("imm-i"), 1n],
        [sym("imm-i"), 14n]
      ],
      tail(ri)
    );
    return xaAirLEmit1("csbz", "i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(rb)]], tail(rb));
  } else if ((sel <= -100n)) {
    const k = al_wrap((-100n - sel));
    const rl = (
      (lm1Opt === null)
        ? xaAirLEmit1("csl", "i64", "l.sub", [[sym("var"), ln], [sym("imm-i"), 1n]], st)
        : cons(lm1Opt, st)
    );
    const rc = xaAirLEmit1("csc", "b1", "l.ult", [[sym("var"), head(rl)], [sym("imm-i"), k]], tail(rl));
    const ri = xaAirLEmit1(
      "csi",
      "i64",
      "l.select",
      [[sym("var"), head(rc)], [sym("var"), head(rl)], [sym("imm-i"), k]],
      tail(rc)
    );
    const rb = xaAirLEmit1(
      "csb",
      "i8",
      "l.loadx",
      [
        [sym("imm-type"), "i8"],
        [sym("var"), nm],
        [sym("var"), head(ri)],
        [sym("imm-i"), 1n],
        [sym("imm-i"), 14n]
      ],
      tail(ri)
    );
    return xaAirLEmit1("csbz", "i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(rb)]], tail(rb));
  } else {
    const ri = xaAirLEmit1("csi", "i64", "l.shr", [[sym("var"), ln], [sym("imm-i"), 1n]], st);
    const rb = xaAirLEmit1(
      "csb",
      "i8",
      "l.loadx",
      [
        [sym("imm-type"), "i8"],
        [sym("var"), nm],
        [sym("var"), head(ri)],
        [sym("imm-i"), 1n],
        [sym("imm-i"), 14n]
      ],
      tail(ri)
    );
    return xaAirLEmit1("csbz", "i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(rb)]], tail(rb));
  }
}

/** Emit AIR-L instructions computing the packed length+bytes hash pre-key matching `xa-air-l-symcase-key`/`key3`. */
export function xaAirLSymcaseEmitKey(nm: unknown, ln: unknown, lm1Opt: unknown, sel1: unknown, sel2: unknown, sel3: unknown, st: unknown): unknown {
  if ((!(sel3 === null))) {
    const k0 = xaAirLEmit1("csk", "i64", "l.shl", [[sym("var"), ln], [sym("imm-i"), 18n]], st);
    const b1 = xaAirLSymcaseEmitByte(nm, ln, lm1Opt, sel1, tail(k0));
    const s1 = xaAirLEmit1("css", "i64", "l.shl", [[sym("var"), head(b1)], [sym("imm-i"), 11n]], tail(b1));
    const k1 = xaAirLEmit1("csk", "i64", "l.xor", [[sym("var"), head(k0)], [sym("var"), head(s1)]], tail(s1));
    const b2 = xaAirLSymcaseEmitByte(nm, ln, lm1Opt, sel2, tail(k1));
    const s2 = xaAirLEmit1("css", "i64", "l.shl", [[sym("var"), head(b2)], [sym("imm-i"), 5n]], tail(b2));
    const k2 = xaAirLEmit1("csk", "i64", "l.xor", [[sym("var"), head(k1)], [sym("var"), head(s2)]], tail(s2));
    const b3 = xaAirLSymcaseEmitByte(nm, ln, lm1Opt, sel3, tail(k2));
    return xaAirLEmit1("csk", "i64", "l.xor", [[sym("var"), head(k2)], [sym("var"), head(b3)]], tail(b3));
  } else {
    const k0 = xaAirLEmit1("csk", "i64", "l.shl", [[sym("var"), ln], [sym("imm-i"), 16n]], st);
    const k1 = (
      (sel1 === null)
        ? k0
        : (() => {
          const b1 = xaAirLSymcaseEmitByte(nm, ln, lm1Opt, sel1, tail(k0));
          const s1 = xaAirLEmit1("css", "i64", "l.shl", [[sym("var"), head(b1)], [sym("imm-i"), 8n]], tail(b1));
          return xaAirLEmit1("csk", "i64", "l.or", [[sym("var"), head(k0)], [sym("var"), head(s1)]], tail(s1));
        })()
    );
    if ((sel2 === null)) {
      return k1;
    } else {
      const b2 = xaAirLSymcaseEmitByte(nm, ln, lm1Opt, sel2, tail(k1));
      return xaAirLEmit1("csk", "i64", "l.or", [[sym("var"), head(k1)], [sym("var"), head(b2)]], tail(b2));
    }
  }
}

/** Build dense `sw-arm` entries for all `0..lim-1` PHF slots, allocating a verification block for each occupied slot. */
export function xaAirLSymcaseBuildSlots(idx: unknown, lim: unknown, smap: unknown, abMap: unknown, missB: unknown, margs: unknown, swAcc: unknown, sbAcc: unknown, st: unknown): unknown {
  if ((idx >= lim)) {
    return [reverse(swAcc), reverse(sbAcc), st];
  } else {
    const hit = xaSbGetVal(idx, smap);
    if ((hit === null)) {
      return xaAirLSymcaseBuildSlots(al_wrap((idx + 1n)), lim, smap, abMap, missB, margs, cons([sym("sw-arm"), idx, [sym("blk-ref"), missB, margs]], swAcc), sbAcc, st);
    } else {
      const br = xaAirLFreshBlk("css_", st);
      const sb = head(br);
      const ab = xaSbGetVal(nth(2n, hit), abMap);
      return xaAirLSymcaseBuildSlots(al_wrap((idx + 1n)), lim, smap, abMap, missB, margs, cons([sym("sw-arm"), idx, [sym("blk-ref"), sb, margs]], swAcc), cons([sb, nth(1n, hit), ab], sbAcc), tail(br));
    }
  }
}

/** Emit exact `h.eq` symbol verification blocks for every occupied PHF slot. */
export function xaAirLSymcaseEmitSlotBlks(sblks: unknown, subj: unknown, missB: unknown, st: unknown): unknown {
  if ((sblks === null)) {
    return st;
  } else {
    const it = head(sblks);
    const sb = nth(0n, it);
    const orig = nth(1n, it);
    const ab = nth(2n, it);
    const st1 = xaAirLOpenBlkMut(sb, null, null, st);
    const sr = xaAirLEmitSym(orig, st1);
    const er = xaAirLEmit1("cse", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(sr)]], tail(sr));
    const st2 = xaAirLCloseBlk(xaAirLBrTerm(head(er), ab, missB, tail(er)), tail(er));
    return xaAirLSymcaseEmitSlotBlks(tail(sblks), subj, missB, st2);
  }
}

/** Emit the linear `h.eq` tail chain for excluded non-PHF symbol keys (empty, >= 256 bytes, or non-ASCII). */
export function xaAirLSymcaseEmitNonphf(items: unknown, subj: unknown, abMap: unknown, defB: unknown, st: unknown): unknown {
  const it = head(items);
  const rem = tail(items);
  const ab = xaSbGetVal(nth(1n, it), abMap);
  const sr = xaAirLEmitSym(nth(0n, it), st);
  const er = xaAirLEmit1("csne", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(sr)]], tail(sr));
  if ((rem === null)) {
    return xaAirLCloseBlk(xaAirLBrTerm(head(er), ab, defB, tail(er)), tail(er));
  } else {
    const br = xaAirLFreshBlk("csnt_", tail(er));
    const nb = head(br);
    const __th_1 = br;
    const __th_2 = tail(__th_1);
    const __th_3 = xaAirLCloseBlk(xaAirLBrTerm(head(er), ab, nb, tail(br)), __th_2);
    const __th_4 = xaAirLOpenBlkMut(nb, null, null, __th_3);
    return xaAirLSymcaseEmitNonphf(rem, subj, abMap, defB, __th_4);
  }
}

/** Build a dense switch with one exact-match chain per nonempty bucket; misses keep the non-PHF fallback. */
export function xaAirLSymcasePrefixArms(idx: unknown, n: unknown, slots: unknown, missB: unknown, margs: unknown, arms: unknown, checks: unknown, st: unknown): unknown {
  if ((idx >= n)) {
    return [reverse(arms), checks, st];
  } else {
    const bucket = xaSbGetVal(idx, slots);
    const b = ((bucket === null) ? cons(missB, st) : xaAirLFreshBlk("csp_", st));
    return xaAirLSymcasePrefixArms(al_wrap((idx + 1n)), n, slots, missB, margs, cons([sym("sw-arm"), idx, [sym("blk-ref"), head(b), margs]], arms), ((bucket === null) ? checks : cons(cons(head(b), bucket), checks)), tail(b));
  }
}

/** Compare the interned symbol, not just the hash, so an unlisted name can never select a case body. */
export function xaAirLSymcasePrefixChecks(checks: unknown, subj: unknown, abMap: unknown, missB: unknown, st: unknown): unknown {
  if ((checks === null)) {
    return st;
  } else {
    const entry = head(checks);
    const __th_1 = st;
    const __th_2 = xaAirLOpenBlkMut(head(entry), null, null, __th_1);
    const __th_3 = xaAirLSymcaseEmitNonphf(reverse(tail(entry)), subj, abMap, missB, __th_2);
    return xaAirLSymcasePrefixChecks(tail(checks), subj, abMap, missB, __th_3);
  }
}

/** Dispatch on a canonical name's first byte and length. Even an empty name has a NUL byte at offset zero. */
export function xaAirLSymcaseEmitPrefix(nm: unknown, ln: unknown, subj: unknown, sol: unknown, abMap: unknown, missB: unknown, st: unknown): unknown {
  const n = nth(1n, sol);
  const br = xaAirLSymcaseEmitByte(nm, ln, null, 0n, st);
  const lr = xaAirLEmit1("cspl", "i64", "l.shl", [[sym("var"), ln], [sym("imm-i"), 2n]], tail(br));
  const kr = xaAirLEmit1("cspk", "i64", "l.add", [[sym("var"), head(br)], [sym("var"), head(lr)]], tail(lr));
  const sr = xaAirLEmit1(
    "csps",
    "i64",
    "l.and",
    [[sym("var"), head(kr)], [sym("imm-i"), al_wrap((n - 1n))]],
    tail(kr)
  );
  const margs = xaAirLMutBlkArgs(tail(sr));
  const ar = xaAirLSymcasePrefixArms(0n, n, nth(2n, sol), missB, margs, null, null, tail(sr));
  const sw = xaAirMkTerm(
    "switch",
    cons([sym("var"), head(sr)], xaAppendFast(nth(0n, ar), [[sym("blk-ref"), missB, margs]])),
    null,
    null
  );
  const st1 = xaAirLCloseBlk(sw, nth(2n, ar));
  return xaAirLSymcasePrefixChecks(nth(1n, ar), subj, abMap, missB, st1);
}

/** Emit the O(1) symbol dispatch subgraph and check its candidate names by identity. */
export function xaAirLSymcaseEmit(symB: unknown, subj: unknown, symSpec: unknown, abMap: unknown, defB: unknown, st: unknown): unknown {
  const sol = nth(0n, symSpec);
  const tArm = nth(3n, symSpec);
  const nonphf = nth(4n, symSpec);
  const mr = ((nonphf === null) ? cons(defB, st) : xaAirLFreshBlk("csnp_", st));
  const missB = head(mr);
  const st0 = xaAirLOpenBlkMut(symB, null, null, tail(mr));
  const st1 = (
    (tArm === null)
      ? st0
      : (() => {
        const tab = xaSbGetVal(tArm, abMap);
        const tv = xaAirLEmitT(st0);
        const te = xaAirLEmit1("cst", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(tv)]], tail(tv));
        const bp = xaAirLFreshBlk("csph_", tail(te));
        const __th_1 = bp;
        const __th_2 = tail(__th_1);
        const __th_3 = xaAirLCloseBlk(xaAirLBrTerm(head(te), tab, head(bp), tail(bp)), __th_2);
        return xaAirLOpenBlkMut(head(bp), null, null, __th_3);
      })()
  );
  const subjr = xaAirLEmit1(
    "cssr",
    "val",
    "h.refine",
    [[sym("var"), subj], [sym("imm-fact"), ["kind", "symbol"]]],
    st1
  );
  const nmr = xaAirLEmit1(
    "csnm",
    "val",
    "l.load",
    [[sym("imm-type"), "val"], [sym("var"), head(subjr)], [sym("imm-i"), 5n]],
    tail(subjr)
  );
  const nm = head(nmr);
  const lnr = xaAirLEmit1(
    "csln",
    "i64",
    "l.load",
    [[sym("imm-type"), "i64"], [sym("var"), nm], [sym("imm-i"), 6n]],
    tail(nmr)
  );
  const ln = head(lnr);
  const st2 = (
    al_eq(head(sol), sym("prefix"))
      ? xaAirLSymcaseEmitPrefix(nm, ln, subj, sol, abMap, missB, tail(lnr))
      : xaAirLSymcaseEmitPhf(nm, ln, subj, symSpec, abMap, missB, tail(lnr))
  );
  if ((nonphf === null)) {
    return st2;
  } else {
    return xaAirLSymcaseEmitNonphf(nonphf, subj, abMap, defB, xaAirLOpenBlkMut(missB, null, null, st2));
  }
}

/** Emit the multiplicative PHF when the bounded prefix buckets are unsuitable. */
export function xaAirLSymcaseEmitPhf(nm: unknown, ln: unknown, subj: unknown, symSpec: unknown, abMap: unknown, missB: unknown, st: unknown): unknown {
  const sol = nth(0n, symSpec);
  const minlen = nth(1n, symSpec);
  const maxlen = nth(2n, symSpec);
  const sel1 = nth(0n, sol);
  const sel2 = nth(1n, sol);
  const msz = nth(2n, sol);
  const mult = nth(3n, sol);
  const sh = nth(4n, sol);
  const smap = nth(5n, sol);
  const sel3 = nth(6n, sol);
  const lres = (
    (minlen === maxlen)
      ? (() => {
        const r = xaAirLEmit1("cslk", "b1", "l.eq", [[sym("var"), ln], [sym("imm-i"), minlen]], st);
        return [null, head(r), tail(r)];
      })()
      : (() => {
        const dr = xaAirLEmit1("csld", "i64", "l.sub", [[sym("var"), ln], [sym("imm-i"), minlen]], st);
        const r = xaAirLEmit1(
          "cslk",
          "b1",
          "l.ule",
          [[sym("var"), head(dr)], [sym("imm-i"), al_wrap((maxlen - minlen))]],
          tail(dr)
        );
        return [((minlen === 1n) ? head(dr) : null), head(r), tail(r)];
      })()
  );
  const lm1Opt = nth(0n, lres);
  const lokV = nth(1n, lres);
  const bh = xaAirLFreshBlk("csh_", nth(2n, lres));
  const st2 = (() => {
    const __th_1 = bh;
    const __th_2 = tail(__th_1);
    const __th_3 = xaAirLCloseBlk(xaAirLBrTerm(lokV, head(bh), missB, tail(bh)), __th_2);
    return xaAirLOpenBlkMut(head(bh), null, null, __th_3);
  })();
  const sr = (
    ((sel1 === null) && (sel2 === null) && (sel3 === null) && (mult === 1n) && (sh === 16n))
      ? cons(ln, st2)
      : (() => {
        const kr = xaAirLSymcaseEmitKey(nm, ln, lm1Opt, sel1, sel2, sel3, st2);
        const pr = (
          (mult === 1n)
            ? kr
            : xaAirLEmit1("csm", "i64", "l.mul", [[sym("var"), head(kr)], [sym("imm-i"), mult]], tail(kr))
        );
        if ((sh === 0n)) {
          return pr;
        } else {
          return xaAirLEmit1("csh", "i64", "l.shr", [[sym("var"), head(pr)], [sym("imm-i"), sh]], tail(pr));
        }
      })()
  );
  const slr = xaAirLEmit1(
    "cssl",
    "i64",
    "l.and",
    [[sym("var"), head(sr)], [sym("imm-i"), al_wrap((msz - 1n))]],
    tail(sr)
  );
  const margs = xaAirLMutBlkArgs(tail(slr));
  const slb = xaAirLSymcaseBuildSlots(0n, msz, smap, abMap, missB, margs, null, null, tail(slr));
  const swArms = nth(0n, slb);
  const sblks = nth(1n, slb);
  const swTerm = xaAirMkTerm(
    "switch",
    cons([sym("var"), head(slr)], xaAppendFast(swArms, [[sym("blk-ref"), missB, margs]])),
    null,
    null
  );
  const st3 = xaAirLCloseBlk(swTerm, nth(2n, slb));
  return xaAirLSymcaseEmitSlotBlks(sblks, subj, missB, st3);
}

/** Wrap each `(key . arm-idx)` pair into a singleton sorted run for bottom-up tail-recursive merge sort. */
export function xaAirLCaseFxRuns(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirLCaseFxRuns(tail(xs), cons([head(xs)], acc));
  }
}

/** Merge two sorted lists of `(key . arm-idx)` pairs by ascending fixnum key. */
export function xaAirLCaseFxMerge(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return xaRevPrepend(acc, b);
  } else if ((b === null)) {
    return xaRevPrepend(acc, a);
  } else if ((head(head(a)) < head(head(b)))) {
    return xaAirLCaseFxMerge(tail(a), b, cons(head(a), acc));
  } else {
    return xaAirLCaseFxMerge(a, tail(b), cons(head(b), acc));
  }
}

/** Perform one pairwise merge pass over a list of sorted fixnum-key runs. */
export function xaAirLCaseFxMergePass(runs: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xaAirLCaseFxMergePass(tail(tail(runs)), cons(xaAirLCaseFxMerge(head(runs), head(tail(runs)), null), acc));
  }
}

/** Sort `(key . arm-idx)` runs to a single ascending list using bottom-up merge sort. */
export function xaAirLCaseFxSortLoop(runs: unknown): unknown {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xaAirLCaseFxSortLoop(xaAirLCaseFxMergePass(runs, null));
  }
}

/** Build `sw-arm` operands mapping each fixnum `(key . arm-idx)` entry to its shared arm block. */
export function xaAirLCaseFxMkArms(items: unknown, abMap: unknown, margs: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else {
    const it = head(items);
    const ab = xaSbGetVal(tail(it), abMap);
    return xaAirLCaseFxMkArms(tail(items), abMap, margs, cons([sym("sw-arm"), head(it), [sym("blk-ref"), ab, margs]], acc));
  }
}

/** Emit a balanced binary search tree of `l.lt`/`l.eq` compares over sorted vector `arr` using an explicit worklist. */
export function xaAirLCaseFxEmitBst(work: unknown, arr: unknown, kv: unknown, abMap: unknown, defB: unknown, st: unknown): unknown {
  if ((work === null)) {
    return st;
  } else {
    const item = head(work);
    const rem = tail(work);
    const blk = nth(0n, item);
    const lo = nth(1n, item);
    const hi = nth(2n, item);
    const openP = nth(3n, item);
    const n = al_wrap((hi - lo));
    const st0 = (al_truthy(openP) ? st : xaAirLOpenBlkMut(blk, null, null, st));
    if ((n === 1n)) {
      const e0 = al_vec_ref(arr, lo);
      const ab0 = xaSbGetVal(tail(e0), abMap);
      const cr = xaAirLEmit1("csbe", "b1", "l.eq", [[sym("var"), kv], [sym("imm-i"), head(e0)]], st0);
      const st1 = xaAirLCloseBlk(xaAirLBrTerm(head(cr), ab0, defB, tail(cr)), tail(cr));
      return xaAirLCaseFxEmitBst(rem, arr, kv, abMap, defB, st1);
    } else if ((n === 2n)) {
      const e0 = al_vec_ref(arr, lo);
      const ab0 = xaSbGetVal(tail(e0), abMap);
      const br1 = xaAirLFreshBlk("csb_", st0);
      const cr = xaAirLEmit1("csbe", "b1", "l.eq", [[sym("var"), kv], [sym("imm-i"), head(e0)]], tail(br1));
      const st1 = xaAirLCloseBlk(xaAirLBrTerm(head(cr), ab0, head(br1), tail(cr)), tail(cr));
      return xaAirLCaseFxEmitBst(cons([head(br1), al_wrap((lo + 1n)), hi, null], rem), arr, kv, abMap, defB, st1);
    } else {
      const mid = al_wrap((lo + (n >> 1n)));
      const piv = head(al_vec_ref(arr, mid));
      const brl = xaAirLFreshBlk("csbl_", st0);
      const brr = xaAirLFreshBlk("csbr_", tail(brl));
      const cr = xaAirLEmit1("csbl", "b1", "l.lt", [[sym("var"), kv], [sym("imm-i"), piv]], tail(brr));
      const st1 = xaAirLCloseBlk(xaAirLBrTerm(head(cr), head(brl), head(brr), tail(cr)), tail(cr));
      return xaAirLCaseFxEmitBst(cons([head(brl), lo, mid, null], cons([head(brr), mid, hi, null], rem)), arr, kv, abMap, defB, st1);
    }
  }
}

/** Emit fixnum `case` dispatch inside `int-b`: unbox `k`, then emit a dense/small `switch` or O(log n) balanced BST. */
export function xaAirLCaseFxEmit(intB: unknown, subj: unknown, bitsOpt: unknown, fxSpec: unknown, abMap: unknown, defB: unknown, st: unknown): unknown {
  const fxItems = nth(0n, fxSpec);
  const fxCnt = nth(1n, fxSpec);
  const fxMin = nth(2n, fxSpec);
  const fxMax = nth(3n, fxSpec);
  const span = ((fxMax - fxMin) + 1n);
  const denseP = (
    al_bool((span > 0n)) &&
    (al_bool((span <= 256n)) && al_bool((span <= (al_wrap((2n * fxCnt)) + 8n))))
  );
  const st0 = xaAirLOpenBlkMut(intB, null, null, st);
  const wr = (
    (bitsOpt === null)
      ? xaAirLEmit1("sww", "i64", "l.val.bits", [[sym("var"), subj]], st0)
      : cons(bitsOpt, st0)
  );
  const kr = xaAirLEmit1("swk", "i64", "l.sar", [[sym("var"), head(wr)], [sym("imm-i"), 3n]], tail(wr));
  if ((al_truthy(denseP) || (fxCnt < 8n))) {
    const margs = xaAirLMutBlkArgs(tail(kr));
    const swArms = xaAirLCaseFxMkArms(fxItems, abMap, margs, null);
    const swTerm = xaAirMkTerm(
      "switch",
      cons([sym("var"), head(kr)], xaAppendFast(swArms, [[sym("blk-ref"), defB, margs]])),
      null,
      null
    );
    return xaAirLCloseBlk(swTerm, tail(kr));
  } else {
    const sorted = xaAirLCaseFxSortLoop(xaAirLCaseFxRuns(fxItems, null));
    const arr = xaAirListToVec(sorted);
    return xaAirLCaseFxEmitBst([[intB, 0n, fxCnt, true]], arr, head(kr), abMap, defB, tail(kr));
  }
}

/** Emit one condition check (`h.null?`, `h.eq`, or `h.equal`) for a fallback-chain `case` key item. */
export function xaAirLCaseEmitRemTest(it: unknown, subj: unknown, st: unknown): unknown {
  const kd = nth(0n, it);
  const k = nth(1n, it);
  if (al_eq(kd, null)) {
    return xaAirLEmit1("c", "b1", "h.null?", [[sym("var"), subj]], st);
  } else if (al_eq(kd, true)) {
    const r0 = xaAirLEmitT(st);
    return xaAirLEmit1("c", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(r0)]], tail(r0));
  } else if (al_eq(kd, sym("sym"))) {
    const r0 = xaAirLEmitSym(k, st);
    return xaAirLEmit1("c", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(r0)]], tail(r0));
  } else if (al_eq(kd, sym("fix"))) {
    const r0 = xaAirLEmitInt(k, st);
    return xaAirLEmit1("c", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(r0)]], tail(r0));
  } else {
    const r0 = xaAirLQuoteEval(k, st);
    return xaAirLEmit1("c", "b1", "h.equal", [[sym("var"), subj], [sym("var"), head(r0)]], tail(r0));
  }
}

/** Emit the remaining linear chain over keys not handled by symbol PHF or fixnum dispatch, falling through to `def-b`. */
export function xaAirLCaseEmitRemChain(items: unknown, subj: unknown, abMap: unknown, defB: unknown, st: unknown): unknown {
  const it = head(items);
  const rem = tail(items);
  const ab = xaSbGetVal(nth(2n, it), abMap);
  const cr = xaAirLCaseEmitRemTest(it, subj, st);
  if ((rem === null)) {
    return xaAirLCloseBlk(xaAirLBrTerm(head(cr), ab, defB, tail(cr)), tail(cr));
  } else {
    const br = xaAirLFreshBlk("csr_", tail(cr));
    const nb = head(br);
    const __th_1 = br;
    const __th_2 = tail(__th_1);
    const __th_3 = xaAirLCloseBlk(xaAirLBrTerm(head(cr), ab, nb, tail(br)), __th_2);
    const __th_4 = xaAirLOpenBlkMut(nb, null, null, __th_3);
    return xaAirLCaseEmitRemChain(rem, subj, abMap, defB, __th_4);
  }
}

/** Lower each fast-path `case` arm block sequentially, finishing with the default block once all arms are emitted. */
export function xaAirLStepSwArm(armBlks: unknown, defB: unknown, defBody: unknown, env: unknown, inTail: unknown, wantMv: unknown, jblk: unknown, jcnt: unknown, kstk: unknown, st: unknown): unknown {
  if ((armBlks === null)) {
    const st1 = xaAirLOpenBlkMut(defB, null, null, st);
    if ((defBody === null)) {
      const nr = xaAirLEmitNil(st1);
      return xaAirLReturn([sym("ok"), head(nr)], inTail, wantMv, cons([sym("cond-def-end"), inTail, wantMv, jblk, jcnt], kstk), tail(nr));
    } else {
      return xaAirLEvalSeq(defBody, env, inTail, wantMv, cons([sym("cond-def-end"), inTail, wantMv, jblk, jcnt], kstk), st1);
    }
  } else {
    const arm = head(armBlks);
    const ab = head(arm);
    const body = tail(arm);
    const rem = tail(armBlks);
    const st1 = xaAirLOpenBlkMut(ab, null, null, st);
    if ((body === null)) {
      const nr = xaAirLEmitNil(st1);
      return xaAirLReturn([sym("ok"), head(nr)], inTail, wantMv, cons([sym("switch-after-arm"), rem, defB, defBody, env, inTail, wantMv, jblk, jcnt], kstk), tail(nr));
    } else {
      return xaAirLEvalSeq(body, env, inTail, wantMv, cons([sym("switch-after-arm"), rem, defB, defBody, env, inTail, wantMv, jblk, jcnt], kstk), st1);
    }
  }
}

/**
 * Lower a planned fast-path `case`: partition by scrutinee tag into symbol PHF, fixnum switch/BST, and remaining chain.
 * The symbol branch tests `h.is (kind symbol)`, so a constant scrutinee such as an inlined `nil` folds it away instead
 * of leaving the symbol name loads in a dead block that the AIR verifier rejects.
 */
export function xaAirLEmitCasePlan(subj: unknown, plan: unknown, env: unknown, inTail: unknown, wantMv: unknown, kstk: unknown, st: unknown): unknown {
  const arms = nth(0n, plan);
  const defBody = nth(1n, plan);
  const symSpec = nth(2n, plan);
  const fxSpec = nth(3n, plan);
  const remItems = nth(4n, plan);
  const hasSym = al_bool((!(symSpec === null)));
  const hasFx = al_bool((!(fxSpec === null)));
  const hasRem = al_bool((!(remItems === null)));
  const ar = xaAirLCaseAllocArms(arms, new Map(), null, st);
  const abMap = nth(0n, ar);
  const armBlks = nth(1n, ar);
  const brd = xaAirLFreshBlk("csd_", nth(2n, ar));
  const defB = head(brd);
  const brj = xaAirLFreshBlk("csj_", tail(brd));
  const jblk = head(brj);
  const brn = (al_truthy(hasRem) ? xaAirLFreshBlk("csn_", tail(brj)) : cons(defB, tail(brj)));
  const nextB = head(brn);
  const brs = (al_truthy(hasSym) ? xaAirLFreshBlk("cssy_", tail(brn)) : cons(null, tail(brn)));
  const symB = head(brs);
  const bri = (al_truthy(hasFx) ? xaAirLFreshBlk("csi_", tail(brs)) : cons(null, tail(brs)));
  const intB = head(bri);
  const st1 = tail(bri);
  const st2 = ((al_truthy(hasSym) && al_truthy(hasFx)) ? (() => {
    const brc = xaAirLFreshBlk("csci_", st1);
    const chkB = head(brc);
    const wr = xaAirLEmit1("csw", "i64", "l.val.bits", [[sym("var"), subj]], tail(brc));
    const tgr = xaAirLEmit1("cstg", "i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
    const iss = xaAirLEmit1("cssm", "b1", "h.is", [[sym("imm-kind"), "symbol"], [sym("var"), subj]], tail(tgr));
    const sa = xaAirLCloseBlk(xaAirLBrTerm(head(iss), symB, chkB, tail(iss)), tail(iss));
    const sb = xaAirLSymcaseEmit(symB, subj, symSpec, abMap, defB, sa);
    const sc = xaAirLOpenBlkMut(chkB, null, null, sb);
    const isf = xaAirLEmit1("csfx", "b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 0n]], sc);
    const sd = xaAirLCloseBlk(xaAirLBrTerm(head(isf), intB, nextB, tail(isf)), tail(isf));
    return xaAirLCaseFxEmit(intB, subj, head(wr), fxSpec, abMap, defB, sd);
  })() : (al_truthy(hasSym) ? (() => {
    const iss = xaAirLEmit1("cssm", "b1", "h.is", [[sym("imm-kind"), "symbol"], [sym("var"), subj]], st1);
    const sa = xaAirLCloseBlk(xaAirLBrTerm(head(iss), symB, nextB, tail(iss)), tail(iss));
    return xaAirLSymcaseEmit(symB, subj, symSpec, abMap, defB, sa);
  })() : (() => {
    const isf = xaAirLEmit1("csfx", "b1", "h.is", [[sym("imm-kind"), "fix"], [sym("var"), subj]], st1);
    const sa = xaAirLCloseBlk(xaAirLBrTerm(head(isf), intB, nextB, tail(isf)), tail(isf));
    return xaAirLCaseFxEmit(intB, subj, null, fxSpec, abMap, defB, sa);
  })()));
  const st3 = (
    al_truthy(hasRem)
      ? xaAirLCaseEmitRemChain(remItems, subj, abMap, defB, xaAirLOpenBlkMut(nextB, null, null, st2))
      : st2
  );
  return xaAirLStepSwArm(armBlks, defB, defBody, env, inTail, wantMv, jblk, 0n, kstk, st3);
}

/**
 * Test TC `sandbox` == 2, the Tier-1 mode in which AOT code runs for a host closure handed to `xa-jit-sandbox`;
 * no sandbox holds `ffi`, so foreign code must not run there. Returns `(b1-var . st)`.
 */
export function xaAirLEmitSb2Test(st: unknown): unknown {
  const sr = xaAirLEmit1("sbm", "i64", "l.tc.load", [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]], st);
  return xaAirLEmit1("sbc", "b1", "l.eq", [[sym("var"), head(sr)], [sym("imm-i"), 2n]], tail(sr));
}

/**
 * Emit the Tier-1 gate ahead of an `extern-c` call or an `ffi-callback` address: under a Tier-1 sandbox a cold block
 * traps "Capability violation" (trap kind `cap`). The normal path is one TC load, a compare and a not-taken branch;
 * returns the state positioned in the passing block.
 */
export function xaAirLEmitFfiSbGate(st: unknown): unknown {
  const cr = xaAirLEmitSb2Test(st);
  const bt = xaAirLFreshBlk("sbt_", tail(cr));
  const bo = xaAirLFreshBlk("sbo_", tail(bt));
  const __th_1 = tail(bo);
  const __th_2 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(cr), head(bt), head(bo)), __th_1);
  const __th_3 = xaAirLOpenBlk(head(bt), null, ["cold"], __th_2);
  const __th_4 = xaAirLCloseBlk(xaAirMkTerm("trap", [[sym("imm-sym"), "cap"]], null, null), __th_3);
  return xaAirLOpenBlk(head(bo), null, null, __th_4);
}

/**
 * Under a Tier-1 sandbox, branch to block `b-tier1` (an inline FFI op's cold `call.rt` path, whose runtime entry gate
 * raises "Capability violation"); returns the state positioned in a fresh fall-through block.
 */
export function xaAirLEmitSb2Br(bTier1: unknown, st: unknown): unknown {
  const cr = xaAirLEmitSb2Test(st);
  const bo = xaAirLFreshBlk("sbo_", tail(cr));
  const __th_1 = tail(bo);
  const __th_2 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(cr), bTier1, head(bo)), __th_1);
  return xaAirLOpenBlk(head(bo), null, null, __th_2);
}

