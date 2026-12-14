// [Alien pure view (ts) | 99 fns, 0 structs | 0 effectful]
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
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Remove one layer of wrapping parentheses around a Kotlin condition string when safe (string-aware balanced check). */
// local
function xarKtStripOuterParens(s: string): string {
  if (al_truthy(xarBalancedWrapP(s, 40n, 41n))) {
    return al_sub(s, 1n, al_wrap((al_len(s) - 1n)));
  } else {
    return s;
  }
}

/** Emit a rendered Kotlin expression as a `return` statement, a tail expression (in `run`/lambda), or a bare statement. */
// local
function xarKtEmitRetStr(s: string, mode: string, lvl: bigint): string {
  const pad = xarKtIndent(lvl);
  const s2 = xarIndentCont(s, pad);
  if ((al_equal(mode, "void") || al_equal(mode, "expr") || al_equal(mode, "expr-typed"))) {
    return (pad + s2 + "\n");
  } else {
    return (pad + "return " + s2 + "\n");
  }
}

/** Emit a fallback statement for empty return/expression blocks, or empty text in void mode. */
// local
function xarKtEmitPass(mode: string, lvl: bigint): string {
  if (al_equal(mode, "void")) {
    return "";
  } else if (al_equal(mode, "expr")) {
    return (xarKtIndent(lvl) + "null\n");
  } else if ((al_equal(mode, "ret-typed") || al_equal(mode, "expr-typed"))) {
    return (xarKtIndent(lvl) + "error(\"non-exhaustive\")\n");
  } else {
    return (xarKtIndent(lvl) + "return null\n");
  }
}

/** Format a single Kotlin local `val` or mutable `var` binding line, emitting a bare expression for `_` discards. */
// local
function xarKtEmitLetLine(nm: string, rstr: string, tyS: unknown, isMut: boolean, isU: boolean, pad: string): string {
  const r2 = xarIndentCont(rstr, pad);
  const kw = (al_truthy(isMut) ? "var " : "val ");
  const ucmt = (al_truthy(isU) ? " // !unique" : "");
  if (al_equal(nm, "_")) {
    return (pad + r2 + ucmt + "\n");
  } else if ((!(tyS === null))) {
    return (pad + kw + nm + ": " + tyS + " = " + r2 + ucmt + "\n");
  } else {
    return (pad + kw + nm + " = " + r2 + ucmt + "\n");
  }
}

/** Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Kotlin names. */
// local
function xarKtLetPrepLoop(bnds: unknown, body: unknown, outerEnv: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [reverse(acc), env, stbl];
  } else {
    const b = head(bnds);
    const lhs = (pairp(b) ? head(b) : b);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const rstr = xarKtRenderExpr(rhs, outerEnv, stbl);
    const [sym_2, hasTy, ty] = xarSplitLetLhs(lhs);
    const [nm, env2] = xarKtEnvAllocWild(sym_2, env);
    const tyS = (al_truthy(hasTy) ? xarKtRenderType(ty, xarEnvKw(env), outerEnv, stbl) : null);
    const isMut = xarSkSymMutP(sym_2, body, "__kt_muts", stbl);
    const isU = (al_truthy(hasTy) ? xarTyIsUniqueP(ty) : null);
    const isStr = (
      (!(al_equal(nm, "_")))
        ? (stringp(tyS) ? xarKtIsStringTyP(tyS) : xarKtStrExprP(rhs, outerEnv, stbl))
        : null
    );
    const stbl2 = xarT15SkBindVarTy(
      (al_truthy(isStr) ? xarKtPutIn(stbl, "__kt_lstrs", nm, true) : stbl),
      sym_2,
      hasTy,
      ty,
      rhs
    );
    return xarKtLetPrepLoop(tail(bnds), body, outerEnv, env2, stbl2, cons([nm, rstr, tyS, isMut, isU], acc));
  }
}

/** Emit prepared Kotlin `val`/`var` declarations at the requested indentation level. */
// local
function xarKtEmitLetBnds(pbnds: unknown, lvl: bigint, acc: unknown): string {
  if ((pbnds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const b = head(pbnds);
    const line = xarKtEmitLetLine(al_at(b, 0n), al_at(b, 1n), al_at(b, 2n), al_at(b, 3n), al_at(b, 4n), xarKtIndent(lvl));
    return xarKtEmitLetBnds(tail(pbnds), lvl, cons(line, acc));
  }
}

/** Emit sequential `let*` bindings in Kotlin, extending lexical scope and string-type tracking after each binding. */
// local
function xarKtLetstarEmitLoop(bnds: unknown, body: unknown, lvl: bigint, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [env, stbl, bytesConcat(reverse(acc))];
  } else {
    const b = head(bnds);
    const lhs = (pairp(b) ? head(b) : b);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const rstr = xarKtRenderExpr(rhs, env, stbl);
    const [sym_2, hasTy, ty] = xarSplitLetLhs(lhs);
    const tyS = (al_truthy(hasTy) ? xarKtRenderType(ty, xarEnvKw(env), env, stbl) : null);
    const isMut = xarSkSymMutP(sym_2, cons(tail(bnds), body), "__kt_muts", stbl);
    const isU = (al_truthy(hasTy) ? xarTyIsUniqueP(ty) : null);
    const [nm, env2] = xarKtEnvAllocWild(sym_2, env);
    const isStr = (
      (!(al_equal(nm, "_")))
        ? (stringp(tyS) ? xarKtIsStringTyP(tyS) : xarKtStrExprP(rhs, env, stbl))
        : null
    );
    const stbl2 = xarT15SkBindVarTy(
      (al_truthy(isStr) ? xarKtPutIn(stbl, "__kt_lstrs", nm, true) : stbl),
      sym_2,
      hasTy,
      ty,
      rhs
    );
    const line = xarKtEmitLetLine(nm, rstr, tyS, isMut, isU, xarKtIndent(lvl));
    return xarKtLetstarEmitLoop(tail(bnds), body, lvl, env2, stbl2, cons(line, acc));
  }
}

/** Check whether any `mv-let`/`bind` target symbol is mutated by `setq` inside `body`. */
// local
function xarKtMvletAnyMutP(vars: unknown, body: unknown, stbl: unknown): boolean {
  if ((vars === null)) {
    return null;
  } else {
    const [sym_2, _ht, _ty] = xarSplitLetLhs(head(vars));
    if (al_truthy(xarSkSymMutP(sym_2, body, "__kt_muts", stbl))) {
      return true;
    } else {
      return xarKtMvletAnyMutP(tail(vars), body, stbl);
    }
  }
}

/** Allocate Kotlin destructuring target variable names for `mv-let`/`bind`. */
// local
function xarKtMvletBindLoop(vars: unknown, env: unknown, acc: unknown): unknown {
  if ((vars === null)) {
    return [reverse(acc), env];
  } else {
    const [sym_2, _ht, _ty] = xarSplitLetLhs(head(vars));
    const [nm, env2] = xarKtEnvAllocWild(sym_2, env);
    return xarKtMvletBindLoop(tail(vars), env2, cons(nm, acc));
  }
}

/** Emit a Kotlin destructuring `val (a, b) = ...` (or `var` when mutated) declaration for `mv-let`/`bind`. */
// local
function xarKtEmitMvlet(vars: unknown, prod: unknown, body: unknown, lvl: bigint, env: unknown, stbl: unknown): unknown {
  const pad = xarKtIndent(lvl);
  if (((vars === null) || (!al_truthy(xarProperListP(vars))))) {
    return [env, xarKtEmitRetStr(xarKtRenderExpr(prod, env, stbl), "void", lvl)];
  } else {
    const [nms, env2] = xarKtMvletBindLoop(vars, env, null);
    const rhs = xarIndentCont(xarKtRenderExpr(prod, env, stbl), pad);
    const kw = (al_truthy(xarKtMvletAnyMutP(vars, body, stbl)) ? "var " : "val ");
    const lhs = ((tail(nms) === null) ? head(nms) : ("(" + stringJoin(nms, ", ") + ")"));
    return [env2, (pad + kw + lhs + " = " + rhs + "\n")];
  }
}

/** Tail-recursively render arbitrarily deep nested Kotlin `if`/`when` statements in O(1) stack and O(N) time. */
// local
function xarKtIfcondLoop(work: unknown, mode: string, env: unknown, stbl: unknown, acc: unknown): string {
  if ((work === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const fr = head(work);
    const rem = tail(work);
    const tag = al_at(fr, 0n);
    if (al_eq(tag, sym("raw"))) {
      return xarKtIfcondLoop(rem, mode, env, stbl, cons(al_at(fr, 1n), acc));
    } else if (al_eq(tag, sym("stmts"))) {
      return xarKtIfcondLoop(rem, mode, env, stbl, cons(xarKtRenderStmts(al_at(fr, 1n), mode, al_at(fr, 2n), env, stbl, null), acc));
    } else if (al_eq(tag, sym("stmt"))) {
      const e = al_at(fr, 1n);
      const lvl = al_at(fr, 2n);
      const ip = xarIfParts(e);
      if ((!(ip === null))) {
        return xarKtIfcondLoop(cons([sym("if-chain"), al_at(ip, 0n), al_at(ip, 1n), al_at(ip, 2n), lvl, true], rem), mode, env, stbl, acc);
      } else if ((pairp(e) && symbolp(head(e)) && al_eq(head(e), sym("cond")))) {
        const pad = xarKtIndent(lvl);
        return xarKtIfcondLoop(cons([sym("cond-br"), tail(e), al_wrap((lvl + 1n)), null], cons([sym("raw"), (pad + "}\n")], rem)), mode, env, stbl, cons((pad + "when {\n"), acc));
      } else {
        return xarKtIfcondLoop(rem, mode, env, stbl, cons(xarKtRenderStmts([e], mode, lvl, env, stbl, null), acc));
      }
    } else if (al_eq(tag, sym("if-chain"))) {
      const tst = al_at(fr, 1n);
      const thn = al_at(fr, 2n);
      const els = al_at(fr, 3n);
      const lvl = al_at(fr, 4n);
      const isFirst = al_at(fr, 5n);
      const pad = xarKtIndent(lvl);
      const cstr = xarIndentCont(xarKtStripOuterParens(xarKtRenderCond(tst, env, stbl)), pad);
      const hdr = (pad + (al_truthy(isFirst) ? "if (" : "} else if (") + cstr + ") {\n");
      const eip = xarIfParts(els);
      const after = ((!(eip === null)) ? cons([sym("if-chain"), al_at(eip, 0n), al_at(eip, 1n), al_at(eip, 2n), lvl, null], rem) : (((els === null) && al_equal(mode, "void")) ? cons([sym("raw"), (pad + "}\n")], rem) : cons(
        [sym("raw"), (pad + "} else {\n")],
        cons([sym("stmt"), els, al_wrap((lvl + 1n))], cons([sym("raw"), (pad + "}\n")], rem))
      )));
      return xarKtIfcondLoop(cons([sym("stmt"), thn, al_wrap((lvl + 1n))], after), mode, env, stbl, cons(hdr, acc));
    } else {
      const clauses = al_at(fr, 1n);
      const lvl = al_at(fr, 2n);
      const hasDef = al_at(fr, 3n);
      if ((!pairp(clauses))) {
        const acc2 = (
          (al_truthy(hasDef) || al_equal(mode, "void"))
            ? acc
            : (() => {
              const pad = xarKtIndent(lvl);
              return cons((pad + "else -> {\n" + xarKtEmitPass(mode, al_wrap((lvl + 1n))) + pad + "}\n"), acc);
            })()
        );
        return xarKtIfcondLoop(rem, mode, env, stbl, acc2);
      } else {
        const cl = head(clauses);
        const crem = tail(clauses);
        if ((!pairp(cl))) {
          return xarKtIfcondLoop(cons([sym("cond-br"), crem, lvl, hasDef], rem), mode, env, stbl, acc);
        } else {
          const tst = head(cl);
          const body = ((tail(cl) === null) ? [tst] : tail(cl));
          const isElse = (
            (al_eq(tst, true) && al_bool(((xarEnvRmap(env).get("t") ?? null) === null))) ||
            (pairp(tst) && (al_eq(head(tst), sym("quote")) && al_eq(head(tail(tst)), true)))
          );
          const pad = xarKtIndent(lvl);
          const lhs = (al_truthy(isElse) ? "else" : xarIndentCont(xarKtRenderCond(tst, env, stbl), pad));
          const nextBr = [sym("cond-br"), (al_truthy(isElse) ? null : crem), lvl, (al_truthy(hasDef) ? hasDef : isElse)];
          return xarKtIfcondLoop(xarIfcondPushBody(body, al_wrap((lvl + 1n)), cons([sym("raw"), (pad + "}\n")], cons(nextBr, rem))), mode, env, stbl, cons((pad + lhs + " -> {\n"), acc));
        }
      }
    }
  }
}

/** Render nested `(if ...)` trees as flat Kotlin `if (...) { ... } else if (...) { ... } else { ... }` chains. */
// local
function xarKtRenderIfChain(tst: unknown, thn: unknown, els: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown, isFirst: boolean, acc: unknown): string {
  return xarKtIfcondLoop([[sym("if-chain"), tst, thn, els, lvl, isFirst]], mode, env, stbl, acc);
}

/** Render `(cond ...)` as an idiomatic Kotlin `when { ... }` block in O(1) stack and O(N) time. */
// local
function xarKtRenderCondStmt(clauses: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown): string {
  const pad = xarKtIndent(lvl);
  return xarKtIfcondLoop([[sym("cond-br"), clauses, al_wrap((lvl + 1n)), null], [sym("raw"), (pad + "}\n")]], mode, env, stbl, [(pad + "when {\n")]);
}

/** Render a list of `(case ...)` datum keys as comma-separated Kotlin `when` branch keys. */
// local
function xarKtCaseKeysList(ks: unknown, acc: unknown): string {
  if ((!pairp(ks))) {
    return stringJoin(reverse(acc), ", ");
  } else {
    return xarKtCaseKeysList(tail(ks), cons(xarKtRenderQuote(head(ks)), acc));
  }
}

/** Emit Kotlin `when (key)` arms for `(case ...)`, adding `else ->` when needed in value-returning modes. */
// local
function xarKtRenderCaseClauses(clauses: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown, hasDef: boolean, acc: unknown): string {
  if ((!pairp(clauses))) {
    const pad = xarKtIndent(lvl);
    const acc2 = (
      (al_truthy(hasDef) || al_equal(mode, "void"))
        ? acc
        : cons((pad + "else -> {\n" + xarKtEmitPass(mode, al_wrap((lvl + 1n))) + pad + "}\n"), acc)
    );
    return bytesConcat(reverse(acc2));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarKtRenderCaseClauses(rem, mode, lvl, env, stbl, hasDef, acc);
    } else {
      const kpat = head(cl);
      const body = ((tail(cl) === null) ? [null] : tail(cl));
      const isElse = xarCaseDefaultP(kpat);
      const pad = xarKtIndent(lvl);
      const keys = (al_truthy(isElse) ? null : xarCaseKeys(kpat));
      if (((!al_truthy(isElse)) && (keys === null))) {
        return xarKtRenderCaseClauses(rem, mode, lvl, env, stbl, hasDef, acc);
      } else if ((al_truthy(isElse) && al_truthy(hasDef))) {
        return xarKtRenderCaseClauses(null, mode, lvl, env, stbl, hasDef, acc);
      } else {
        const lhs = (al_truthy(isElse) ? "else" : xarKtCaseKeysList(keys, null));
        const bstr = xarKtRenderStmts(body, mode, al_wrap((lvl + 1n)), env, stbl, null);
        return xarKtRenderCaseClauses((al_truthy(isElse) ? null : rem), mode, lvl, env, stbl, (al_truthy(hasDef) ? hasDef : isElse), cons((pad + lhs + " -> {\n" + bstr + pad + "}\n"), acc));
      }
    }
  }
}

/** Render `(case key ...)` as a native Kotlin `when (key) { ... }` statement. */
// local
function xarKtRenderCaseStmt(key: unknown, clauses: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown): string {
  const pad = xarKtIndent(lvl);
  const kstr = xarIndentCont(xarKtRenderExpr(key, env, stbl), pad);
  return (pad + "when (" + kstr + ") {\n" + xarKtRenderCaseClauses(clauses, mode, al_wrap((lvl + 1n)), env, stbl, null, null) + pad + "}\n");
}

/** Test whether a pattern symbol is a plain variable/wildcard binder (not `nil`, `t`, or an ADT constructor). */
// local
function xarKtPlainVarPatP(p: unknown, env: unknown, stbl: unknown): boolean {
  return (
    symbolp(p)
      ? (() => {
        const nm = al_str(p);
        return (
          al_bool((!(al_equal(nm, "nil")))) &&
          (
            al_bool((!(al_equal(nm, "t")))) &&
            al_bool((xarSwPrescanLookup("__kt_adts", nm, env, stbl) === null))
          )
        );
      })()
      : null
  );
}

/** Check whether a single pattern can be used directly as a Kotlin `when (expr)` subject branch (no nested conditions). */
// local
function xarKtWhenSubjPatP(pat: unknown, env: unknown, stbl: unknown): boolean {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat))) {
    return true;
  } else if (symbolp(pat)) {
    return true;
  } else if ((!pairp(pat))) {
    return null;
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("quote")))) {
    return true;
  } else if ((symbolp(head(pat)) &&
    al_truthy(xarProperListP(tail(pat))) &&
    (!(xarSwPrescanLookup("__kt_adts", al_str(head(pat)), env, stbl) === null)))) {
    return xarAllP(
      tail(pat),
      ((p) => {
        return xarKtPlainVarPatP(p, env, stbl);
      })
    );
  } else {
    return null;
  }
}

/** Record unguarded ADT variants covered by one pattern (including `or` alternatives) using bare lowercase names. */
// local
function xarKtCollectPatAdt(pat: unknown, env: unknown, stbl: unknown, ownerKey: unknown, seen: unknown): unknown {
  if ((pairp(pat) && symbolp(head(pat)) && al_eq(head(pat), sym("or")))) {
    return xarKtCollectPatAdtList(tail(pat), env, stbl, ownerKey, seen);
  } else {
    const vraw = (symbolp(pat) ? al_str(pat) : ((pairp(pat) &&
      symbolp(head(pat)) &&
      al_truthy(xarProperListP(tail(pat))) &&
      al_truthy(xarAllP(
        tail(pat),
        ((a) => {
          return xarKtPlainVarPatP(a, env, stbl);
        })
      ))) ? al_str(head(pat)) : null));
    const vinfo = ((vraw === null) ? null : xarSwPrescanLookup("__kt_adts", vraw, env, stbl));
    if ((vinfo === null)) {
      return [ownerKey, seen];
    } else {
      const ok2 = ((ownerKey === null) ? al_at(vinfo, 6n) : ownerKey);
      if ((!(al_equal(ok2, al_at(vinfo, 6n))))) {
        return [ownerKey, seen];
      } else {
        const [_tm, mem] = xarResolveModSym(vraw, null, env, stbl);
        const bare = ((mem === null) ? vraw : mem);
        return [ok2, mapPut(seen, stringDowncase(bare), true)];
      }
    }
  }
}

/** Fold `xar-kt-collect-pat-adt` across the alternatives of an unguarded `(or ...)` pattern. */
// local
function xarKtCollectPatAdtList(pats: unknown, env: unknown, stbl: unknown, ownerKey: unknown, seen: unknown): unknown {
  if ((!pairp(pats))) {
    return [ownerKey, seen];
  } else {
    const [ok2, seen2] = xarKtCollectPatAdt(head(pats), env, stbl, ownerKey, seen);
    return xarKtCollectPatAdtList(tail(pats), env, stbl, ok2, seen2);
  }
}

/** Collect unguarded ADT variant names covered by a `(match ...)` clause list to detect exhaustiveness. */
// local
function xarKtCollectAdtCovered(clauses: unknown, env: unknown, stbl: unknown, ownerKey: unknown, seen: unknown): unknown {
  if ((!pairp(clauses))) {
    return [ownerKey, seen];
  } else {
    const cl = head(clauses);
    if ((!pairp(cl))) {
      return xarKtCollectAdtCovered(tail(clauses), env, stbl, ownerKey, seen);
    } else {
      const [pat, hasG, _g, _b] = xarSplitMatchClause(cl);
      if (al_truthy(hasG)) {
        return xarKtCollectAdtCovered(tail(clauses), env, stbl, ownerKey, seen);
      } else {
        const [ok2, seen2] = xarKtCollectPatAdt(pat, env, stbl, ownerKey, seen);
        return xarKtCollectAdtCovered(tail(clauses), env, stbl, ok2, seen2);
      }
    }
  }
}

/** Check whether all variants of the matched ADT are unconditionally covered (so no `else ->` is needed). */
// local
function xarKtAdtExhaustiveP(clauses: unknown, env: unknown, stbl: unknown): boolean {
  const [okey, seen] = xarKtCollectAdtCovered(clauses, env, stbl, null, new Map());
  if (((okey === null) || (stbl === null))) {
    return null;
  } else {
    const vraws = (stbl.get(("__adt_vraws_" + okey)) ?? null);
    return (
      pairp(vraws)
        ? xarAllP(
          vraws,
          ((vr) => {
            return al_bool(seen.has(stringDowncase(al_str(vr))));
          })
        )
        : null
    );
  }
}

/** Extract a canonical deduplication key for a Kotlin `when (expr)` branch head (or nil if wildcard/default). */
// local
function xarKtPatHeadKey(pat: unknown, env: unknown, stbl: unknown): unknown {
  const vraw = (symbolp(pat) ? al_str(pat) : ((pairp(pat) && symbolp(head(pat))) ? al_str(head(pat)) : null));
  const vinfo = ((vraw === null) ? null : xarSwPrescanLookup("__kt_adts", vraw, env, stbl));
  if ((vinfo === null)) {
    return null;
  } else {
    return ("adt:" + al_at(vinfo, 6n) + ":" + al_at(vinfo, 2n));
  }
}

/** Verify that all `match` clauses are unguarded, subject-compatible, and have distinct ADT branch heads. */
// local
function xarKtWhenSubjOkP(clauses: unknown, env: unknown, stbl: unknown, seen: unknown): boolean {
  if ((clauses === null)) {
    return true;
  } else if ((!pairp(clauses))) {
    return null;
  } else {
    const cl = head(clauses);
    if ((!pairp(cl))) {
      return xarKtWhenSubjOkP(tail(clauses), env, stbl, seen);
    } else {
      const [pat, hasG, _g, _b] = xarSplitMatchClause(cl);
      if ((al_truthy(hasG) || (!(al_truthy(xarKtWhenSubjPatP(pat, env, stbl)))))) {
        return null;
      } else {
        const hk = xarKtPatHeadKey(pat, env, stbl);
        if ((hk === null)) {
          return xarKtWhenSubjOkP(tail(clauses), env, stbl, seen);
        } else if (seen.has(hk)) {
          return null;
        } else {
          return xarKtWhenSubjOkP(tail(clauses), env, stbl, mapPut(seen, hk, true));
        }
      }
    }
  }
}

/** Collect Kotlin `val x = scrut.field` bindings for an ADT or struct pattern's positional arguments. */
// local
function xarKtPatFieldBinds(fnames: unknown, pats: unknown, access: string, env: unknown, stbl: unknown, acc: unknown): unknown {
  if (((!pairp(fnames)) || (!pairp(pats)))) {
    return acc;
  } else {
    return xarKtPatFieldBinds(tail(fnames), tail(pats), access, env, stbl, xarKtPatBinds(head(pats), (access + "." + head(fnames)), env, stbl, acc));
  }
}

/** Collect indexed element bindings for `(list ...)` / `(vec ...)` patterns in Kotlin. */
// local
function xarKtPatIdxBinds(pats: unknown, idx: bigint, access: string, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    return acc;
  } else {
    return xarKtPatIdxBinds(tail(pats), al_wrap((idx + 1n)), access, env, stbl, xarKtPatBinds(head(pats), (access + "[" + al_str(idx) + "]"), env, stbl, acc));
  }
}

/** Collect `(sym . access-expr)` bindings from any Alien `match` pattern for Kotlin. */
// local
function xarKtPatBinds(pat: unknown, access: string, env: unknown, stbl: unknown, acc: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat))) {
    return acc;
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    if ((al_equal(nm, "_") ||
      al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      (!(xarSwPrescanLookup("__kt_adts", nm, env, stbl) === null)))) {
      return acc;
    } else {
      return cons(cons(pat, access), acc);
    }
  } else if ((!pairp(pat))) {
    return acc;
  } else if ((symbolp(head(pat)) && (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("or"))))) {
    return acc;
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("cons")) && (xarProperListLen(tail(pat)) === 2n))) {
    return xarKtPatBinds(head(tail(tail(pat))), (access + ".second"), env, stbl, xarKtPatBinds(head(tail(pat)), (access + ".first"), env, stbl, acc));
  } else if ((symbolp(head(pat)) && (al_eq(head(pat), sym("list")) || al_eq(head(pat), sym("vec"))))) {
    return xarKtPatIdxBinds(tail(pat), 0n, access, env, stbl, acc);
  } else if (symbolp(head(pat))) {
    const vinfo = xarSwPrescanLookup("__kt_adts", al_str(head(pat)), env, stbl);
    if ((!(vinfo === null))) {
      return xarKtPatFieldBinds(al_at(vinfo, 5n), tail(pat), access, env, stbl, acc);
    } else if (al_truthy(xarStblHasInP(al_str(head(pat)), env, stbl))) {
      const fnms = xarKtCollectFieldNames(xarStblGetFieldsIn(al_str(head(pat)), env, stbl), xarEnvKw(env), null);
      return xarKtPatFieldBinds(fnms, tail(pat), access, env, stbl, acc);
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/** Emit Kotlin `val x = expr` statements for collected pattern bindings. */
// local
function xarKtEmitPatBinds(bnds: unknown, lvl: bigint, env: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [env, bytesConcat(reverse(acc))];
  } else {
    const [nm, env2] = xarKtEnvAllocWild(head(head(bnds)), env);
    const line = (al_equal(nm, "_") ? "" : (xarKtIndent(lvl) + "val " + nm + " = " + tail(head(bnds)) + "\n"));
    return xarKtEmitPatBinds(tail(bnds), lvl, env2, cons(line, acc));
  }
}

/** Render the Kotlin `when (scrut)` branch header (`is Foo.Bar`, literal, or `else`) for a subject-compatible pattern. */
// local
function xarKtWhenSubjLhs(pat: unknown, env: unknown, stbl: unknown, isAdt: boolean): string {
  const kw = xarEnvKw(env);
  if ((pat === null)) {
    return "null";
  } else if (al_eq(pat, true)) {
    if (al_truthy(isAdt)) {
      return "else";
    } else {
      return "true";
    }
  } else if ((numberp(pat) || f64p(pat) || stringp(pat))) {
    return xarKtRenderExpr(pat, env, stbl);
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    const vinfo = xarSwPrescanLookup("__kt_adts", nm, env, stbl);
    if ((!(vinfo === null))) {
      return ("is " + xarKtQualType(al_at(vinfo, 0n), al_at(vinfo, 1n), env, kw) + "." + al_at(vinfo, 2n));
    } else if (al_equal(nm, "nil")) {
      return "null";
    } else if (al_equal(nm, "t")) {
      if (al_truthy(isAdt)) {
        return "else";
      } else {
        return "true";
      }
    } else {
      return "else";
    }
  } else if ((pairp(pat) && symbolp(head(pat)) && al_eq(head(pat), sym("quote")))) {
    return xarKtRenderQuote(head(tail(pat)));
  } else if ((pairp(pat) && symbolp(head(pat)))) {
    const vinfo = xarSwPrescanLookup("__kt_adts", al_str(head(pat)), env, stbl);
    if ((!(vinfo === null))) {
      return ("is " + xarKtQualType(al_at(vinfo, 0n), al_at(vinfo, 1n), env, kw) + "." + al_at(vinfo, 2n));
    } else {
      return "else";
    }
  } else {
    return "else";
  }
}

/** Emit Kotlin `when (scrut)` branches for unguarded distinct ADT/literal `(match ...)` clauses. */
// local
function xarKtRenderMatchSubjClauses(scrut: string, clauses: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown, isAdt: boolean, isExh: boolean, hasDef: boolean, acc: unknown): string {
  if ((!pairp(clauses))) {
    const pad = xarKtIndent(lvl);
    const acc2 = (
      (al_truthy(hasDef) || al_truthy(isExh) || al_equal(mode, "void"))
        ? acc
        : cons((pad + "else -> {\n" + xarKtEmitPass(mode, al_wrap((lvl + 1n))) + pad + "}\n"), acc)
    );
    return bytesConcat(reverse(acc2));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarKtRenderMatchSubjClauses(scrut, rem, mode, lvl, env, stbl, isAdt, isExh, hasDef, acc);
    } else {
      const [pat, _hg, _g, rawBody] = xarSplitMatchClause(cl);
      const body = ((rawBody === null) ? [null] : rawBody);
      const pad = xarKtIndent(lvl);
      const lhs = xarKtWhenSubjLhs(pat, env, stbl, isAdt);
      const isElse = al_equal(lhs, "else");
      const bnds = reverse(xarKtPatBinds(pat, scrut, env, stbl, null));
      const [env2, bs] = xarKtEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, null);
      const bstr = xarKtRenderStmts(body, mode, al_wrap((lvl + 1n)), env2, stbl, null);
      return xarKtRenderMatchSubjClauses(scrut, (al_truthy(isElse) ? null : rem), mode, lvl, env, stbl, isAdt, isExh, (al_truthy(hasDef) ? hasDef : isElse), cons((pad + lhs + " -> {\n" + bs + bstr + pad + "}\n"), acc));
    }
  }
}

/** Conjoin non-trivial Kotlin boolean predicates with ` && `, collapsing to `"true"` when empty. */
// local
function xarKtJoinConds(cs: unknown): string {
  const kept = xarFilter(
    cs,
    ((c) => {
      return al_bool((!(al_equal(c, "true"))));
    })
  );
  if ((kept === null)) {
    return "true";
  } else if ((tail(kept) === null)) {
    return head(kept);
  } else {
    return stringJoin(kept, " && ");
  }
}

/** Build element sub-pattern predicates for `(list ...)` / `(vec ...)` patterns in Kotlin. */
// local
function xarKtPatIdxConds(pats: unknown, idx: bigint, scrut: string, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    return reverse(acc);
  } else {
    const c = xarKtPatCond(head(pats), (scrut + "[" + al_str(idx) + "]"), env, stbl);
    return xarKtPatIdxConds(tail(pats), al_wrap((idx + 1n)), scrut, env, stbl, (al_equal(c, "true") ? acc : cons(c, acc)));
  }
}

/** Build field sub-pattern predicates for ADT or struct patterns in Kotlin. */
// local
function xarKtPatFieldConds(fnames: unknown, pats: unknown, scrut: string, env: unknown, stbl: unknown, acc: unknown): unknown {
  if (((!pairp(fnames)) || (!pairp(pats)))) {
    return reverse(acc);
  } else {
    const c = xarKtPatCond(head(pats), (scrut + "." + head(fnames)), env, stbl);
    return xarKtPatFieldConds(tail(fnames), tail(pats), scrut, env, stbl, (al_equal(c, "true") ? acc : cons(c, acc)));
  }
}

/** Compile any Alien `match` pattern (including nested sub-patterns) to a Kotlin boolean predicate over `scrut`. */
// local
function xarKtPatCond(pat: unknown, scrut: string, env: unknown, stbl: unknown): string {
  const kw = xarEnvKw(env);
  if ((pat === null)) {
    return (scrut + " == null");
  } else if (al_eq(pat, true)) {
    return (scrut + " == true");
  } else if ((numberp(pat) || f64p(pat) || stringp(pat))) {
    return (scrut + " == " + xarKtRenderExpr(pat, env, stbl));
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    const vinfo = xarSwPrescanLookup("__kt_adts", nm, env, stbl);
    if ((!(vinfo === null))) {
      return (scrut + " is " + xarKtQualType(al_at(vinfo, 0n), al_at(vinfo, 1n), env, kw) + "." + al_at(vinfo, 2n));
    } else if (al_equal(nm, "nil")) {
      return (scrut + " == null");
    } else if (al_equal(nm, "t")) {
      return (scrut + " == true");
    } else {
      return "true";
    }
  } else if ((!pairp(pat))) {
    return "true";
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("quote")))) {
    return (scrut + " == " + xarKtRenderQuote(head(tail(pat))));
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("or")))) {
    return ("(" + stringJoin(
      xarMapList(
        xarProperPrefix(tail(pat)),
        ((p) => {
          return xarKtPatCond(p, scrut, env, stbl);
        })
      ),
      " || "
    ) + ")");
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("cons")) && (xarProperListLen(tail(pat)) === 2n))) {
    return xarKtJoinConds([
      (scrut + " is Pair<*, *>"),
      xarKtPatCond(head(tail(pat)), (scrut + ".first"), env, stbl),
      xarKtPatCond(head(tail(tail(pat))), (scrut + ".second"), env, stbl)
    ]);
  } else if ((symbolp(head(pat)) && (al_eq(head(pat), sym("list")) || al_eq(head(pat), sym("vec"))))) {
    return xarKtJoinConds(cons(
      (scrut + " is List<*> && " + scrut + ".size == " + al_str(xarProperListLen(tail(pat)))),
      xarKtPatIdxConds(tail(pat), 0n, scrut, env, stbl, null)
    ));
  } else if (symbolp(head(pat))) {
    const vinfo = xarSwPrescanLookup("__kt_adts", al_str(head(pat)), env, stbl);
    if ((!(vinfo === null))) {
      return xarKtJoinConds(cons(
        (scrut + " is " + xarKtQualType(al_at(vinfo, 0n), al_at(vinfo, 1n), env, kw) + "." + al_at(vinfo, 2n)),
        xarKtPatFieldConds(al_at(vinfo, 5n), tail(pat), scrut, env, stbl, null)
      ));
    } else if (al_truthy(xarStblHasInP(al_str(head(pat)), env, stbl))) {
      const fnms = xarKtCollectFieldNames(xarStblGetFieldsIn(al_str(head(pat)), env, stbl), kw, null);
      return xarKtJoinConds(cons(
        (scrut + " is " + xarKtLookupPascal(al_str(head(pat)), env, stbl, kw)),
        xarKtPatFieldConds(fnms, tail(pat), scrut, env, stbl, null)
      ));
    } else {
      return "true";
    }
  } else {
    return "true";
  }
}

/** Emit Kotlin subjectless `when { ... }` branches for guarded or complex `(match ...)` clauses. */
// local
function xarKtRenderMatchWhenClauses(scrut: string, clauses: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown, isAdt: boolean, hasDef: boolean, acc: unknown): string {
  if ((!pairp(clauses))) {
    const pad = xarKtIndent(lvl);
    const acc2 = (
      (al_truthy(hasDef) || al_equal(mode, "void"))
        ? acc
        : cons((pad + "else -> {\n" + xarKtEmitPass(mode, al_wrap((lvl + 1n))) + pad + "}\n"), acc)
    );
    return bytesConcat(reverse(acc2));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarKtRenderMatchWhenClauses(scrut, rem, mode, lvl, env, stbl, isAdt, hasDef, acc);
    } else {
      const [pat, hasG, guard, rawBody] = xarSplitMatchClause(cl);
      const body = ((rawBody === null) ? [null] : rawBody);
      const pad = xarKtIndent(lvl);
      const isWild = (al_eq(pat, sym("_")) ? true : (al_truthy(isAdt) ? al_eq(pat, true) : null));
      const cbase = (al_truthy(isWild) ? "true" : xarKtPatCond(pat, scrut, env, stbl));
      const bnds = (al_truthy(isWild) ? null : reverse(xarKtPatBinds(pat, scrut, env, stbl, null)));
      const isElse = (al_bool((!al_truthy(hasG))) && al_equal(cbase, "true"));
      const genv = (al_truthy(hasG) ? xarSwGuardEnv(bnds, env) : env);
      const gstr = (al_truthy(hasG) ? xarKtRenderCond(guard, genv, stbl) : null);
      const lhs = (al_truthy(isElse) ? "else" : ((!al_truthy(hasG)) ? cbase : (al_equal(cbase, "true") ? gstr : (cbase + " && " + gstr))));
      const [env2, bs] = xarKtEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, null);
      const bstr = xarKtRenderStmts(body, mode, al_wrap((lvl + 1n)), env2, stbl, null);
      return xarKtRenderMatchWhenClauses(scrut, (al_truthy(isElse) ? null : rem), mode, lvl, env, stbl, isAdt, (al_truthy(hasDef) ? hasDef : isElse), cons((pad + lhs + " -> {\n" + bs + bstr + pad + "}\n"), acc));
    }
  }
}

/** Check whether any pattern in `pats` binds a variable in Kotlin matching. */
// local
function xarKtPatsAnyBindP(pats: unknown, env: unknown, stbl: unknown): boolean {
  if ((!pairp(pats))) {
    return null;
  } else if (al_truthy(xarKtPatHasBindP(head(pats), env, stbl))) {
    return true;
  } else {
    return xarKtPatsAnyBindP(tail(pats), env, stbl);
  }
}

/** Return true when a Kotlin match pattern binds at least one variable (excluding wildcards, literals, and ADT constructors). */
// local
function xarKtPatHasBindP(pat: unknown, env: unknown, stbl: unknown): boolean {
  if (symbolp(pat)) {
    const nm = al_str(pat);
    return (
      al_bool((!(al_equal(nm, "_")))) &&
      (
        al_bool((!(al_equal(nm, "nil")))) &&
        (
          al_bool((!(al_equal(nm, "t")))) &&
          al_bool((xarSwPrescanLookup("__kt_adts", nm, env, stbl) === null))
        )
      )
    );
  } else if ((!pairp(pat))) {
    return null;
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("quote")))) {
    return null;
  } else {
    return xarKtPatsAnyBindP(tail(pat), env, stbl);
  }
}

/** Prepend reversed elements of `xs` onto `acc` for tail-safe list concatenation. */
// local
function xarKtRevPrepend(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xarKtRevPrepend(tail(xs), cons(head(xs), acc));
  }
}

/** Flatten expanded alternatives of a binding `(or ...)` pattern for Kotlin matching. */
// local
function xarKtExpandOrAlts(alts: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(alts))) {
    return reverse(acc);
  } else {
    return xarKtExpandOrAlts(tail(alts), env, stbl, xarKtRevPrepend(xarKtExpandBindingOrPat(head(alts), env, stbl), acc));
  }
}

/** Form `(cons h tc)` combinations across `tail-combos` for one head pattern `h`. */
// local
function xarKtPatProdOne(h: unknown, tailCombos: unknown, acc: unknown): unknown {
  if ((tailCombos === null)) {
    return acc;
  } else {
    return xarKtPatProdOne(h, tail(tailCombos), cons(cons(h, head(tailCombos)), acc));
  }
}

/** Compute the Cartesian product of head pattern choices and tail argument combinations. */
// local
function xarKtPatProduct(heads: unknown, tailCombos: unknown, acc: unknown): unknown {
  if ((heads === null)) {
    return reverse(acc);
  } else {
    return xarKtPatProduct(tail(heads), tailCombos, xarKtPatProdOne(head(heads), tailCombos, acc));
  }
}

/** Expand each sub-pattern of a compound pattern into argument-list combinations. */
// local
function xarKtExpandPatArgs(args: unknown, env: unknown, stbl: unknown): unknown {
  if ((!pairp(args))) {
    return [null];
  } else {
    const hs = xarKtExpandBindingOrPat(head(args), env, stbl);
    const tcs = xarKtExpandPatArgs(tail(args), env, stbl);
    if ((pairp(hs) && (tail(hs) === null) && pairp(tcs) && (tail(tcs) === null))) {
      return [cons(head(hs), head(tcs))];
    } else {
      return xarKtPatProduct(hs, tcs, null);
    }
  }
}

/** Expand binding `(or ...)` patterns into per-alternative patterns while keeping non-binding `or` compact. */
// local
function xarKtExpandBindingOrPat(pat: unknown, env: unknown, stbl: unknown): unknown {
  if (((!pairp(pat)) || (!symbolp(head(pat))) || al_eq(head(pat), sym("quote")))) {
    return [pat];
  } else if (al_eq(head(pat), sym("or"))) {
    if (al_truthy(xarKtPatsAnyBindP(tail(pat), env, stbl))) {
      return xarKtExpandOrAlts(tail(pat), env, stbl, null);
    } else {
      return [pat];
    }
  } else if ((!(al_truthy(xarKtPatsAnyBindP(tail(pat), env, stbl))))) {
    return [pat];
  } else {
    const combos = xarKtExpandPatArgs(tail(pat), env, stbl);
    if ((pairp(combos) && (tail(combos) === null))) {
      return [pat];
    } else {
      return xarMapList(
        combos,
        ((as) => {
          return cons(head(pat), as);
        })
      );
    }
  }
}

/** Prepend `(cons p tail)` for each expanded pattern `p` onto reversed clause accumulator `acc`. */
// local
function xarKtPrependExpanded(pats: unknown, tail_2: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return acc;
  } else {
    return xarKtPrependExpanded(tail(pats), tail_2, cons(cons(head(pats), tail_2), acc));
  }
}

/** Expand Kotlin match clauses containing binding `(or ...)` patterns into separate per-alternative clauses. */
// local
function xarKtExpandMatchClauses(clauses: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(clauses))) {
    return reverse(acc);
  } else {
    const cl = head(clauses);
    if ((!pairp(cl))) {
      return xarKtExpandMatchClauses(tail(clauses), env, stbl, cons(cl, acc));
    } else {
      const pats = xarKtExpandBindingOrPat(head(cl), env, stbl);
      return xarKtExpandMatchClauses(tail(clauses), env, stbl, xarKtPrependExpanded(pats, tail(cl), acc));
    }
  }
}

/** Render `(match scrut ...)` as Kotlin `when (scrut)` when unguarded/distinct or `when { ... }` otherwise. */
// local
function xarKtRenderMatchStmt(scrut: unknown, rawClauses: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown): string {
  const clauses = xarKtExpandMatchClauses(rawClauses, env, stbl, null);
  const pad = xarKtIndent(lvl);
  const sstr = xarIndentCont(xarKtRenderExpr(scrut, env, stbl), pad);
  const isAdt = xarMatchAdtInP(clauses, env, stbl);
  const isSimpleVar = symbolp(scrut);
  const useSubj = xarKtWhenSubjOkP(clauses, env, stbl, new Map());
  const isExh = (al_truthy(isAdt) ? xarKtAdtExhaustiveP(clauses, env, stbl) : null);
  if (al_truthy(isSimpleVar)) {
    if (al_truthy(useSubj)) {
      return (pad + "when (" + sstr + ") {\n" + xarKtRenderMatchSubjClauses(sstr, clauses, mode, al_wrap((lvl + 1n)), env, stbl, isAdt, isExh, null, null) + pad + "}\n");
    } else {
      return (pad + "when {\n" + xarKtRenderMatchWhenClauses(sstr, clauses, mode, al_wrap((lvl + 1n)), env, stbl, isAdt, null, null) + pad + "}\n");
    }
  } else {
    const [mv, env2] = xarKtEnvAlloc(sym("__match"), env);
    if (al_truthy(useSubj)) {
      return (pad + "val " + mv + " = " + sstr + "\n" + pad + "when (" + mv + ") {\n" + xarKtRenderMatchSubjClauses(mv, clauses, mode, al_wrap((lvl + 1n)), env2, stbl, isAdt, isExh, null, null) + pad + "}\n");
    } else {
      return (pad + "val " + mv + " = " + sstr + "\n" + pad + "when {\n" + xarKtRenderMatchWhenClauses(mv, clauses, mode, al_wrap((lvl + 1n)), env2, stbl, isAdt, null, null) + pad + "}\n");
    }
  }
}

/** Render `(recv-match ...)` in Kotlin via `alRecv()` / `alRecvTimeout(...)` followed by pattern matching. */
// local
function xarKtRenderRecvMatchStmt(clauses: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown): string {
  const [pcls, hasAfter, toE, abody] = xarSplitRecvClauses(clauses, null);
  const pad = xarKtIndent(lvl);
  if ((!al_truthy(hasAfter))) {
    const [mv, env2] = xarKtEnvAlloc(sym("__msg"), env);
    return (pad + "val " + mv + " = alRecv() // recv-match\n" + (
      (pcls === null)
        ? xarKtEmitPass(mode, lvl)
        : xarKtRenderMatchStmt(stringToSymbol(mv), pcls, mode, lvl, env2, stbl)
    ));
  } else {
    const [mv, env2] = xarKtEnvAlloc(sym("__msg"), env);
    const tstr = xarKtRenderExpr(toE, env, stbl);
    const astr = xarKtRenderStmts(abody, mode, al_wrap((lvl + 1n)), env2, stbl, null);
    const mstr = (
      (pcls === null)
        ? xarKtEmitPass(mode, al_wrap((lvl + 1n)))
        : xarKtRenderMatchStmt(stringToSymbol(mv), pcls, mode, al_wrap((lvl + 1n)), env2, stbl)
    );
    return (pad + "val " + mv + " = alRecvTimeout(" + tstr + ") // recv-match\n" + pad + "if (" + mv + " == null) {\n" + astr + pad + "} else {\n" + mstr + pad + "}\n");
  }
}

/** Render a single tail, expression, or void Kotlin statement form. */
// local
function xarKtRenderOneStmt(cur: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown, acc: unknown): string {
  if ((!(pairp(cur) && symbolp(head(cur))))) {
    return bytesConcat(reverse(cons(xarKtEmitRetStr(xarKtRenderExpr(cur, env, stbl), mode, lvl), acc)));
  } else {
    const hn = al_str(head(cur));
    const args = tail(cur);
    if (al_equal(hn, "progn")) {
      if ((args === null)) {
        return bytesConcat(reverse(cons(xarKtEmitPass(mode, lvl), acc)));
      } else {
        return xarKtRenderStmts(args, mode, lvl, env, stbl, acc);
      }
    } else if (al_equal(hn, "with-arena")) {
      const pad = xarKtIndent(lvl);
      return bytesConcat(
        reverse(
          cons(
            (pad + "// with-arena\n" + xarKtRenderStmts(((args === null) ? [null] : args), mode, lvl, env, stbl, null)),
            acc
          )
        )
      );
    } else if (al_truthy(xarStrEq2(hn, "let", "par-let"))) {
      if ((!pairp(args))) {
        return bytesConcat(reverse(cons(xarKtEmitPass(mode, lvl), acc)));
      } else {
        const bnds = head(args);
        const body = ((tail(args) === null) ? [null] : tail(args));
        if ((!al_truthy(xarProperListP(bnds)))) {
          return xarKtRenderStmts(body, mode, lvl, env, stbl, acc);
        } else {
          const [pbnds, env2, stbl2] = xarKtLetPrepLoop(bnds, body, env, env, stbl, null);
          const cmt = (al_equal(hn, "par-let") ? (xarKtIndent(lvl) + "// par-let\n") : "");
          const bstr = (cmt + xarKtEmitLetBnds(pbnds, lvl, null));
          return xarKtRenderStmts(body, mode, lvl, env2, stbl2, cons(bstr, acc));
        }
      }
    } else if (al_equal(hn, "let*")) {
      if ((!pairp(args))) {
        return bytesConcat(reverse(cons(xarKtEmitPass(mode, lvl), acc)));
      } else {
        const bnds = head(args);
        const body = ((tail(args) === null) ? [null] : tail(args));
        if ((!al_truthy(xarProperListP(bnds)))) {
          return xarKtRenderStmts(body, mode, lvl, env, stbl, acc);
        } else {
          const [env2, stbl2, bstr] = xarKtLetstarEmitLoop(bnds, body, lvl, env, stbl, null);
          return xarKtRenderStmts(body, mode, lvl, env2, stbl2, cons(bstr, acc));
        }
      }
    } else if (al_truthy(xarStrEq2(hn, "mv-let", "bind"))) {
      if ((!(pairp(args) && pairp(tail(args))))) {
        return bytesConcat(reverse(cons(xarKtEmitPass(mode, lvl), acc)));
      } else {
        const body = ((tail(tail(args)) === null) ? [null] : tail(tail(args)));
        const [env2, bstr] = xarKtEmitMvlet(head(args), head(tail(args)), body, lvl, env, stbl);
        return xarKtRenderStmts(body, mode, lvl, env2, stbl, cons(bstr, acc));
      }
    } else if ((al_equal(hn, "if") && (xarProperListLen(args) >= 2n))) {
      const els = (pairp(tail(tail(args))) ? head(tail(tail(args))) : null);
      return bytesConcat(reverse(cons(xarKtRenderIfChain(head(args), head(tail(args)), els, mode, lvl, env, stbl, true, null), acc)));
    } else if (al_equal(hn, "cond")) {
      return bytesConcat(reverse(cons(xarKtRenderCondStmt(args, mode, lvl, env, stbl), acc)));
    } else if (al_equal(hn, "->>")) {
      return xarKtRenderStmts([xarDesugarThread(args, env)], mode, lvl, env, stbl, acc);
    } else if (al_equal(hn, "case")) {
      if ((!pairp(args))) {
        return bytesConcat(reverse(cons(xarKtEmitPass(mode, lvl), acc)));
      } else {
        return bytesConcat(reverse(cons(xarKtRenderCaseStmt(head(args), tail(args), mode, lvl, env, stbl), acc)));
      }
    } else if (al_equal(hn, "match")) {
      if ((!pairp(args))) {
        return bytesConcat(reverse(cons(xarKtEmitPass(mode, lvl), acc)));
      } else {
        return bytesConcat(reverse(cons(xarKtRenderMatchStmt(head(args), tail(args), mode, lvl, env, stbl), acc)));
      }
    } else if (al_equal(hn, "recv-match")) {
      return bytesConcat(reverse(cons(xarKtRenderRecvMatchStmt(args, mode, lvl, env, stbl), acc)));
    } else if (al_equal(hn, "error")) {
      const vals = xarKtRenderExprList(args, env, stbl, null);
      return bytesConcat(reverse(cons((xarKtIndent(lvl) + "error(" + al_list_head_or(vals, "\"error\"") + ")\n"), acc)));
    } else if (al_equal(hn, "setq")) {
      if ((!((xarProperListLen(args) === 2n) && symbolp(head(args))))) {
        return bytesConcat(reverse(cons(xarKtEmitPass(mode, lvl), acc)));
      } else {
        const pad = xarKtIndent(lvl);
        const vnm = xarKtEnvLookup(al_str(head(args)), env, stbl);
        const val = xarIndentCont(xarKtRenderExpr(head(tail(args)), env, stbl), pad);
        const tail_2 = (al_equal(mode, "void") ? "" : xarKtEmitRetStr(vnm, mode, lvl));
        return bytesConcat(reverse(cons((pad + vnm + " = " + val + "\n" + tail_2), acc)));
      }
    } else if (al_equal(hn, "while")) {
      if ((!pairp(args))) {
        return bytesConcat(reverse(cons(xarKtEmitPass(mode, lvl), acc)));
      } else {
        const pad = xarKtIndent(lvl);
        const cstr = xarIndentCont(xarKtRenderCond(head(args), env, stbl), pad);
        const bstr = xarKtRenderStmts(tail(args), "void", al_wrap((lvl + 1n)), env, stbl, null);
        const tail_2 = (al_equal(mode, "void") ? "" : xarKtEmitRetStr("null", mode, lvl));
        return bytesConcat(reverse(cons((pad + "while (" + cstr + ") {\n" + bstr + pad + "}\n" + tail_2), acc)));
      }
    } else {
      const es0 = xarKtRenderExpr(cur, env, stbl);
      const es = (
        ((al_equal(mode, "ret-typed") || al_equal(mode, "expr-typed")) &&
          (!(stbl === null)) &&
          al_truthy((stbl.get("__kt_ret_long") ?? null)) &&
          al_truthy(xarT15KtLenCallP(cur)))
          ? (es0 + ".toLong()")
          : es0
      );
      return bytesConcat(reverse(cons(xarKtEmitRetStr(es, mode, lvl), acc)));
    }
  }
}

/** Render a sequence of Alien body forms into Kotlin statements in return, expression, or void mode. */
export function xarKtRenderStmts(stmts: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown, acc: unknown): string {
  if ((!pairp(stmts))) {
    return bytesConcat(reverse(cons(xarKtEmitPass(mode, lvl), acc)));
  } else {
    const cur = head(stmts);
    const rem = tail(stmts);
    if (pairp(rem)) {
      const s1 = xarKtRenderOneStmt(cur, "void", lvl, env, stbl, null);
      return xarKtRenderStmts(rem, mode, lvl, env, stbl, cons(s1, acc));
    } else {
      return xarKtRenderOneStmt(cur, mode, lvl, env, stbl, acc);
    }
  }
}

/** Allocate a Kotlin function parameter name, renaming bare `_` to a valid identifier (`_unused`) since Kotlin forbids `fun f(_: T)`. */
// local
function xarKtAllocFnParam(sym_2: unknown, env: unknown): unknown {
  if ((symbolp(sym_2) && (!(al_equal(al_str(sym_2), "_"))))) {
    return xarKtEnvAlloc(sym_2, env);
  } else {
    return xarKtEnvAlloc(sym("_unused"), env);
  }
}

/** Bind function/lambda parameters into Kotlin scope, collecting names, types, `&rest` flag, refinements, and `!unique`. */
// local
function xarKtBindParamsLoop(ps: unknown, isMacro: unknown, env: unknown, stbl: unknown, accN: unknown, accT: unknown, accP: unknown, accU: unknown): unknown {
  const kw = xarEnvKw(env);
  if ((ps === null)) {
    return [reverse(accN), reverse(accT), null, reverse(accP), reverse(accU), env];
  } else if ((pairp(ps) && symbolp(head(ps)) && al_equal(stringDowncase(al_str(head(ps))), "&rest"))) {
    if (pairp(tail(ps))) {
      const [sym_2, hasTy, ty, hasPred, pred] = xarSplitTypedParam(head(tail(ps)));
      const [nm, env2] = xarKtAllocFnParam(sym_2, env);
      const tys = (al_truthy(hasTy) ? xarKtRenderType(xarRestElemTy(ty, env, stbl), kw, env, stbl) : "Any?");
      const np = (al_truthy(hasPred) ? cons(pred, accP) : accP);
      return [reverse(cons(nm, accN)), reverse(cons(tys, accT)), true, reverse(np), reverse(accU), env2];
    } else {
      return [reverse(accN), reverse(accT), null, reverse(accP), reverse(accU), env];
    }
  } else if (pairp(ps)) {
    const [sym_2, hasTy, ty, hasPred, pred] = xarSplitTypedParam(head(ps));
    const [nm, env2] = xarKtAllocFnParam(sym_2, env);
    const tys = (al_truthy(hasTy) ? xarKtRenderType(xarT21BorErase(ty), kw, env, stbl) : "Any?");
    const np = (al_truthy(hasPred) ? cons(pred, accP) : accP);
    const nu = (
      (al_truthy(hasTy) && al_truthy(xarTyIsUniqueP(ty)))
        ? cons((nm + ": " + al_str(ty)), accU)
        : accU
    );
    return xarKtBindParamsLoop(tail(ps), isMacro, env2, stbl, cons(nm, accN), cons(tys, accT), np, nu);
  } else if (symbolp(ps)) {
    const [nm, env2] = xarKtAllocFnParam(ps, env);
    return [reverse(cons(nm, accN)), reverse(cons("Any?", accT)), isMacro, reverse(accP), reverse(accU), env2];
  } else {
    return [reverse(accN), reverse(accT), null, reverse(accP), reverse(accU), env];
  }
}

/** Bind a parameter list in a fresh local used-set and merge bound names into the outer scope. */
export function xarKtBindParams(params: unknown, isMacro: unknown, env0: unknown, stbl: unknown): unknown {
  const topUsed = xarEnvUsed(env0);
  const paramEnv0 = xarEnvWithUsed(env0, new Map());
  const [pnames, ptypes, hasRest, preqs, uniqPs, env1Raw] = xarKtBindParamsLoop(params, isMacro, paramEnv0, stbl, null, null, null, null);
  const env1 = xarEnvWithUsed(env1Raw, xarMergeUsedLoop(mapKeys(xarEnvUsed(env1Raw)), topUsed));
  return [pnames, ptypes, hasRest, preqs, uniqPs, env1];
}

/** Format Kotlin function parameter declarations (`a: Long`, or `vararg rest: T` for `&rest`). */
// local
function xarKtFmtFnParams(pnames: unknown, ptypes: unknown, hasRest: unknown, acc: unknown): string {
  if ((pnames === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const nm = head(pnames);
    const ty = head(ptypes);
    const isLast = al_bool((tail(pnames) === null));
    const entry = ((al_truthy(hasRest) && al_truthy(isLast)) ? ("vararg " + nm + ": " + ty) : (nm + ": " + ty));
    return xarKtFmtFnParams(tail(pnames), tail(ptypes), hasRest, cons(entry, acc));
  }
}

/** Emit Kotlin `require(...)` or `check(...)` contract assertions at indentation `lvl`. */
// local
function xarKtRenderContracts(exprs: unknown, fnNm: string, kind: string, lvl: bigint, env: unknown, stbl: unknown, acc: unknown): string {
  if ((exprs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const es = xarKtRenderCond(head(exprs), env, stbl);
    const line = (xarKtIndent(lvl) + fnNm + "(" + es + ") { \"" + kind + " contract failed\" }\n");
    return xarKtRenderContracts(tail(exprs), fnNm, kind, lvl, env, stbl, cons(line, acc));
  }
}

/** Emit Kotlin `// decreases: ...` contract notes at indentation `lvl`. */
// local
function xarKtRenderContractCmts(exprs: unknown, kind: string, lvl: bigint, env: unknown, stbl: unknown, acc: unknown): string {
  if ((exprs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const es = xarSanitizeComment(xarKtRenderExpr(head(exprs), env, stbl), null);
    const line = (xarKtIndent(lvl) + "// " + kind + ": " + es + "\n");
    return xarKtRenderContractCmts(tail(exprs), kind, lvl, env, stbl, cons(line, acc));
  }
}

/** Render a Kotlin function body, wrapping in a `val result = ...` check block when `ensures` contracts exist. */
// local
function xarKtRenderFnBody(body: unknown, retMode: string, retAnn: string, lvl: bigint, ens: unknown, env1: unknown, stbl: unknown): string {
  if ((ens === null)) {
    return xarKtRenderStmts(body, retMode, lvl, env1, stbl, null);
  } else {
    const [resNm, envEns] = xarKtEnvAlloc(sym("result"), env1);
    const pad = xarKtIndent(lvl);
    const resBind = (
      ((tail(body) === null) && (!al_truthy(xarGoCompoundFormP(head(body)))))
        ? (pad + "val " + resNm + " = " + xarKtRenderExpr(head(body), env1, stbl) + "\n")
        : (pad + "val " + resNm + ": " + retAnn + " = run {\n" + xarKtRenderStmts(body, (al_equal(retMode, "ret-typed") ? "expr-typed" : "expr"), al_wrap((lvl + 1n)), env1, stbl, null) + pad + "}\n")
    );
    return (resBind + xarKtRenderContracts(ens, "check", "ensures", lvl, envEns, stbl, null) + pad + "return " + resNm + "\n");
  }
}

/** Record `Boolean` and `String`-typed Kotlin parameters in `stbl` so conditions and `len` lower natively. */
export function xarKtRecordParamTypes(pnames: unknown, ptypes: unknown, stbl: unknown): unknown {
  if (((pnames === null) || (ptypes === null))) {
    return stbl;
  } else {
    const nm = head(pnames);
    const ty = head(ptypes);
    const s1 = (al_equal(ty, "Boolean") ? xarKtPutIn(stbl, "__kt_lbools", nm, true) : stbl);
    const s2 = (al_truthy(xarKtIsStringTyP(ty)) ? xarKtPutIn(s1, "__kt_lstrs", nm, true) : s1);
    return xarKtRecordParamTypes(tail(pnames), tail(ptypes), s2);
  }
}

/** Render a `def`/`def-`/`defun`/`defmacro` form as an idiomatic Kotlin `fun` or `private fun`. */
// local
function xarKtRenderDefunEnv(form: unknown, kindTag: string, lvl: bigint, env0: unknown, stbl: unknown): string {
  const [_fnSym, fnRaw, tparams0] = xarSplitFnHdr(head(tail(form)));
  const [tparamsAll, evars] = xarPartitionTparams(tparams0);
  const lenvs = xarT12LenTparams(form, tparamsAll);
  const tparams = xarT12StripLenTps(tparamsAll, lenvs, null);
  const params = head(tail(tail(form)));
  const rest = tail(tail(tail(form)));
  const kw = xarEnvKw(env0);
  const pad = xarKtIndent(lvl);
  const fnName = xarKtSanitizeIdent(fnRaw, kw);
  const modCtx = xarEnvToModCtx(env0);
  const [tvars, tpset0] = xarDisambigTparams(tparams, kw, true);
  const tpsetOwn = xarT12TpsetWithLens(tpset0, lenvs);
  const tpset = xarT15SkMergeTpset(((stbl === null) ? null : (stbl.get("__cur_tpset") ?? null)), tpsetOwn);
  const evset = ((evars === null) ? null : xarTparamStrsToSet(evars, new Map()));
  const stblTp = xarStblWithEvset(xarStblWithTpset(stbl, tpset), evset);
  const vis = (al_equal(kindTag, "local") ? "private " : (al_equal(kindTag, "override") ? "override " : ""));
  if ((!((params === null) || pairp(params) || symbolp(params)))) {
    return (pad + vis + "val " + fnName + " = " + xarKtRenderExpr(params, env0, stbl) + "\n\n");
  } else {
    const [tvarsAll, wparams, stblW] = xarT15KtPrepWhere(xarT15Where(head(tail(form))), tvars, params, tpset, env0, stblTp);
    const [hasRet, rawRet, hasCap, capSpec, reqs0, ens0, decs, body] = xarSplitDefunPartsEv(rest, evset);
    const [retTyExpr, hasRpred, rpred] = (al_truthy(hasRet) ? xarSplitRetRefinementTp(rawRet, stblW, tpset, modCtx) : [null, null, null]);
    const [pnames, ptypes, hasRest, paramReqs, uniqPs, env1] = xarKtBindParams(params, al_equal(kindTag, "macro"), env0, stblW);
    const tdecl = ((tvarsAll === null) ? "" : ("<" + stringJoin(tvarsAll, ", ") + "> "));
    const stblM = mapPut(mapPut(mapPut(stblW, "__kt_lbools", new Map()), "__kt_lstrs", new Map()), "__kt_muts", xarSkCollectMuts(body, new Map()));
    const stblFn0 = xarStblWithParamTys(xarKtRecordParamTypes(pnames, ptypes, stblM), params);
    const reqs = xarAppendFast(paramReqs, reqs0);
    const ens = (al_truthy(hasRpred) ? cons(rpred, ens0) : ens0);
    const retAnn = (al_truthy(hasRet) ? xarKtRenderTypeTp(retTyExpr, kw, env1, stblFn0, tpset) : "Any?");
    const stblFn = (al_equal(retAnn, "Long") ? mapPut(stblFn0, "__kt_ret_long", true) : stblFn0);
    const retMode = (al_equal(retAnn, "Any?") ? "ret" : "ret-typed");
    const capS = (al_truthy(hasCap) ? xarFmtCapSpec(capSpec) : ((!(evars === null)) ? stringJoin(evars, " ") : null));
    const mCmt = (al_equal(kindTag, "macro") ? (pad + "// macro\n") : "");
    const cCmt = ((capS === null) ? "" : (pad + "// !caps: " + xarSanitizeComment(capS, null) + "\n"));
    const uAll = (
      (al_truthy(hasRet) && al_truthy(xarTyIsUniqueP(retTyExpr)))
        ? xarAppendFast(uniqPs, [("-> " + al_str(retTyExpr))])
        : uniqPs
    );
    const uCmt = (
      (uAll === null)
        ? ""
        : (pad + "// !unique: " + xarSanitizeComment(stringJoin(uAll, ", "), null) + "\n")
    );
    const pstr = xarT15SkJoinParams(wparams, xarKtFmtFnParams(pnames, ptypes, hasRest, null));
    const blvl = al_wrap((lvl + 1n));
    return (mCmt + cCmt + uCmt + pad + vis + "fun " + tdecl + fnName + "(" + pstr + "): " + retAnn + " {\n" + xarKtRenderContractCmts(decs, "decreases", blvl, env1, stblFn, null) + xarKtRenderContracts(reqs, "require", "requires", blvl, env1, stblFn, null) + xarKtRenderFnBody(body, retMode, retAnn, blvl, ens, env1, stblFn) + pad + "}\n\n");
  }
}

/** Format Kotlin `data class` constructor properties (`val field: Type`). */
// local
function xarKtStructPropList(fields: unknown, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, idx: bigint, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return reverse(acc);
  } else {
    const [fsym, hasTy, ty] = xarSplitTypedItem(head(fields));
    const fnm = (symbolp(fsym) ? xarKtFieldIdent(al_str(fsym), kw) : ("v" + al_str(idx)));
    const fty = (al_truthy(hasTy) ? xarKtRenderTypeTp(ty, kw, env, stbl, tpset) : "Any?");
    return xarKtStructPropList(tail(fields), env, stbl, kw, tpset, al_wrap((idx + 1n)), cons(("val " + fnm + ": " + fty), acc));
  }
}

/** Render `(struct ...)` / `(defstruct ...)` as a Kotlin `data class` (or `class` when empty). */
// local
function xarKtRenderStructEnv(form: unknown, lvl: bigint, env: unknown, stbl: unknown): string {
  const [_ssym, snameRaw, tparams] = xarSplitTypeHdr(head(tail(form)));
  const kw = xarEnvKw(env);
  const pad = xarKtIndent(lvl);
  const cname = xarKtLookupPascal(snameRaw, env, stbl, kw);
  const [tvars, tpset] = xarDisambigTparams(tparams, kw, true);
  const tdecl = ((tvars === null) ? "" : ("<" + stringJoin(tvars, ", ") + ">"));
  const stblTp = xarStblWithHdrParams(stbl, tpset, tparams);
  const fields = xarStructFieldsCtx(form, stblTp, ((tpset === null) ? new Map() : tpset), xarEnvToModCtx(env));
  const props = xarKtStructPropList(fields, env, stblTp, kw, tpset, 0n, null);
  if ((props === null)) {
    return (pad + "class " + cname + tdecl + "\n\n");
  } else if (((xarProperListLen(props) <= 2n) && (al_len(stringJoin(props, ", ")) <= 72n))) {
    return (pad + "data class " + cname + tdecl + "(" + stringJoin(props, ", ") + ")\n\n");
  } else {
    const pad1 = xarKtIndent(al_wrap((lvl + 1n)));
    return (pad + "data class " + cname + tdecl + "(\n" + pad1 + stringJoin(props, (",\n" + pad1)) + "\n" + pad + ")\n\n");
  }
}

/** Check whether a type expression places any declared type variable in a contravariant `(fn (args...) ...)` parameter position. */
// local
function xarKtContraTyP(ty: unknown, tpset: unknown): boolean {
  if ((!pairp(ty))) {
    return null;
  } else if ((symbolp(head(ty)) &&
    al_truthy(xarStrEq2(stringDowncase(al_str(head(ty))), "fn", "function")) &&
    pairp(tail(ty)))) {
    return al_or(
      xarKtMentionsAnyTpP(head(tail(ty)), tpset),
      () => (pairp(tail(tail(ty))) ? xarKtContraTyP(head(tail(tail(ty))), tpset) : null)
    );
  } else {
    return al_or(xarKtContraTyP(head(ty), tpset), () => xarKtContraTyP(tail(ty), tpset));
  }
}

/** Check whether a type expression mentions any type parameter key in `tpset`. */
// local
function xarKtMentionsAnyTpP(ty: unknown, tpset: unknown): boolean {
  if ((tpset === null)) {
    return null;
  } else if (symbolp(ty)) {
    return al_bool(tpset.has(stringDowncase(al_str(ty))));
  } else if (pairp(ty)) {
    return al_or(xarKtMentionsAnyTpP(head(ty), tpset), () => xarKtMentionsAnyTpP(tail(ty), tpset));
  } else {
    return null;
  }
}

/** Build `<out A, out B>` or `<A, B>` type parameter header for a Kotlin `sealed interface`. */
// local
function xarKtFmtSealedTparams(tvars: unknown, covar: boolean): string {
  if ((tvars === null)) {
    return "";
  } else {
    return ("<" + stringJoin(
      xarMapList(
        tvars,
        ((v) => {
          if (al_truthy(covar)) {
            return ("out " + v);
          } else {
            return v;
          }
        })
      ),
      ", "
    ) + ">");
  }
}

/** Build `<Nothing, ...>` supertype arguments for a covariant Kotlin `data object` ADT variant. */
// local
function xarKtNothingArgs(tvars: unknown): string {
  if ((tvars === null)) {
    return "";
  } else {
    return ("<" + stringJoin(
      xarMapList(
        tvars,
        ((_v) => {
          return "Nothing";
        })
      ),
      ", "
    ) + ">");
  }
}

/** Render each variant of a `(data ...)` declaration inside a Kotlin `sealed interface`. */
// local
function xarKtRenderDataVariants(vs: unknown, lvl: bigint, tname: string, tvars: unknown, covar: boolean, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: unknown): string {
  if ((!pairp(vs))) {
    return bytesConcat(reverse(acc));
  } else {
    const v = head(vs);
    const vraw = (pairp(v) ? al_str(head(v)) : al_str(v));
    const vcls = xarKtPascalIdent(vraw, kw);
    const fields = (pairp(v) ? tail(v) : null);
    const pad = xarKtIndent(lvl);
    const tuse = ((tvars === null) ? "" : ("<" + stringJoin(tvars, ", ") + ">"));
    const tdecl = xarKtFmtSealedTparams(tvars, covar);
    const line = (
      (fields === null)
        ? (
          ((tvars === null) || al_truthy(covar))
            ? (pad + "data object " + vcls + " : " + tname + xarKtNothingArgs(tvars) + "\n")
            : (pad + "class " + vcls + tdecl + " : " + tname + tuse + "\n")
        )
        : (() => {
          const props = xarKtStructPropList(fields, env, stbl, kw, tpset, 0n, null);
          return (pad + "data class " + vcls + tdecl + "(" + stringJoin(props, ", ") + ") : " + tname + tuse + "\n");
        })()
    );
    return xarKtRenderDataVariants(tail(vs), lvl, tname, tvars, covar, env, stbl, kw, tpset, cons(line, acc));
  }
}

/** Render `(data ...)` as an idiomatic Kotlin `sealed interface` with nested `data class` / `data object` variants. */
// local
function xarKtRenderDataEnv(form: unknown, lvl: bigint, env: unknown, stbl: unknown): string {
  const [_tsym, tnameRaw, tparams] = xarSplitTypeHdr(head(tail(form)));
  const kw = xarEnvKw(env);
  const pad = xarKtIndent(lvl);
  const tname = xarKtLookupPascal(tnameRaw, env, stbl, kw);
  const vs = tail(tail(form));
  const [tvars, tpset] = xarDisambigTparams(tparams, kw, true);
  const stblTp = xarStblWithHdrParams(stbl, tpset, tparams);
  const covar = (al_bool((!(tvars === null))) && al_bool((!(al_truthy(xarKtContraTyP(vs, tpset))))));
  const tdecl = xarKtFmtSealedTparams(tvars, covar);
  return (pad + "sealed interface " + tname + tdecl + " {\n" + xarKtRenderDataVariants(vs, al_wrap((lvl + 1n)), tname, tvars, covar, env, stblTp, kw, tpset, null) + pad + "}\n\n");
}

/** Render `(type Alias Target)` as a Kotlin `typealias`. */
// local
function xarKtRenderTypeAliasEnv(form: unknown, lvl: bigint, env: unknown, stbl: unknown): string {
  const [_tsym, tnameRaw, tparams] = xarSplitTypeHdr(head(tail(form)));
  const kw = xarEnvKw(env);
  const pad = xarKtIndent(lvl);
  const cname = xarKtLookupPascal(tnameRaw, env, stbl, kw);
  const [tvars, tpset] = xarDisambigTparams(tparams, kw, true);
  const tdecl = ((tvars === null) ? "" : ("<" + stringJoin(tvars, ", ") + ">"));
  const stblTp = xarStblWithHdrParams(stbl, tpset, tparams);
  const rhs = xarKtRenderTypeTp(head(tail(tail(form))), kw, env, stblTp, tpset);
  return (pad + "typealias " + cname + tdecl + " = " + rhs + "\n\n");
}

/** Render trait method signatures inside a Kotlin `interface`. */
// local
function xarKtTraitMethods(ms: unknown, lvl: bigint, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: unknown): string {
  if ((ms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const [mraw, params, hasRet, ret] = xarTraitMethodParts(head(ms));
    const [pn, pt, _hr, _pr, _uq, _e2] = xarKtBindParams(params, null, env, stbl);
    const rty = (al_truthy(hasRet) ? xarKtRenderTypeTp(ret, kw, env, stbl, tpset) : "Any?");
    return xarKtTraitMethods(tail(ms), lvl, env, stbl, kw, tpset, cons(
      (xarKtIndent(lvl) + "fun " + xarKtSanitizeIdent(mraw, kw) + "(" + xarKtFmtFnParams(pn, pt, null, null) + "): " + rty + "\n"),
      acc
    ));
  }
}

/** Render a `(trait ...)` declaration as a Kotlin `interface` (dispatching Wave-T15 traits to multi-param/assoc interfaces). */
// local
function xarKtRenderTraitEnv(f: unknown, lvl: bigint, env: unknown, stbl: unknown): string {
  if (al_truthy(xarT18bTraitIsDynP(f))) {
    return xarT18bKtDynTrait(f, lvl, env, stbl);
  } else if (al_truthy(xarT15TraitP(f))) {
    return (xarT18bTraitEffComment(f, (xarKtIndent(lvl) + "// ")) + xarT15KtRenderTrait(f, lvl, env, stbl));
  } else {
    const [traw, tyvar] = xarTraitHdr(f);
    const kw = xarEnvKw(env);
    const pad = xarKtIndent(lvl);
    const tname = xarKtLookupPascal(traw, env, stbl, kw);
    const tv = (al_equal(tyvar, "") ? "" : xarKtPascalIdent(tyvar, kw));
    const tpset = (al_equal(tyvar, "") ? null : mapPut(new Map(), tyvar, tv));
    const stblTp = xarStblWithTpset(stbl, tpset);
    return (xarT18bTraitEffComment(f, (pad + "// ")) + pad + "interface " + tname + (al_equal(tv, "") ? "" : ("<" + tv + ">")) + " {\n" + xarKtTraitMethods(xarTraitMethods(f), al_wrap((lvl + 1n)), env, stblTp, kw, tpset, null) + pad + "}\n\n");
  }
}

/** Extract bare type-parameter symbols from a parameterized impl's constraint list (`((s Store))` -> `(s)`). */
// local
function xarKtImplTpSyms(cs: unknown, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return reverse(acc);
  } else {
    const c = head(cs);
    const s = (pairp(c) ? head(c) : c);
    return xarKtImplTpSyms(tail(cs), (symbolp(s) ? cons(s, acc) : acc));
  }
}

/** Attach enclosing impl type-parameter symbols onto an impl member's `def` header when non-empty. */
// local
function xarKtImplAddTparams(d: unknown, tps: unknown): unknown {
  if ((tps === null)) {
    return d;
  } else {
    const hdr = head(tail(d));
    if (symbolp(hdr)) {
      return cons(head(d), cons(cons(hdr, tps), tail(tail(d))));
    } else if (pairp(hdr)) {
      return cons(head(d), cons(cons(head(hdr), xarAppendFast(tps, tail(hdr))), tail(tail(d))));
    } else {
      return d;
    }
  }
}

/** Check whether raw Alien type expression `ty` mentions lowercased trait type variable `tyvar`. */
// local
function xarKtMentionsTyvarP(ty: unknown, tyvar: string): boolean {
  if (symbolp(ty)) {
    return al_equal(stringDowncase(al_str(ty)), tyvar);
  } else if (pairp(ty)) {
    return al_or(xarKtMentionsTyvarP(head(ty), tyvar), () => xarKtMentionsTyvarP(tail(ty), tyvar));
  } else {
    return null;
  }
}

/** Return the 0-based index of the first parameter whose raw type equals `tyvar`, or -1 if absent. */
// local
function xarKtFindTyvarParam(ps: unknown, tyvar: string, idx: bigint): bigint {
  if ((!pairp(ps))) {
    return -1n;
  } else {
    const [_psym, hasTy, ty] = xarSplitTypedItem(head(ps));
    if ((al_truthy(hasTy) && symbolp(ty) && al_equal(stringDowncase(al_str(ty)), tyvar))) {
      return idx;
    } else {
      return xarKtFindTyvarParam(tail(ps), tyvar, al_wrap((idx + 1n)));
    }
  }
}

/** Count top-level commas at nesting depth 1 inside `<...>` of a Kotlin type string, or -1 if unbalanced. */
// local
function xarKtCountTargsLoop(s: string, i: bigint, end: bigint, depth: bigint, commas: bigint): bigint {
  if ((i >= end)) {
    if ((depth === 1n)) {
      return commas;
    } else {
      return -1n;
    }
  } else {
    const c = al_at(s, i);
    if ((c === 60n)) {
      return xarKtCountTargsLoop(s, al_wrap((i + 1n)), end, al_wrap((depth + 1n)), commas);
    } else if ((c === 62n)) {
      if ((depth <= 1n)) {
        return -1n;
      } else {
        return xarKtCountTargsLoop(s, al_wrap((i + 1n)), end, al_wrap((depth - 1n)), commas);
      }
    } else if (((c === 44n) && (depth === 1n))) {
      return xarKtCountTargsLoop(s, al_wrap((i + 1n)), end, depth, al_wrap((commas + 1n)));
    } else {
      return xarKtCountTargsLoop(s, al_wrap((i + 1n)), end, depth, commas);
    }
  }
}

/** Build `n` star-projection tokens joined by `", "` (`1` -> `"*"`, `2` -> `"*, *"`). */
// local
function xarKtStars(n: bigint, acc: unknown): string {
  if ((n <= 0n)) {
    return stringJoin(acc, ", ");
  } else {
    return xarKtStars(al_wrap((n - 1n)), cons("*", acc));
  }
}

/** Erase top-level Kotlin generic type arguments to star projections (`Wrap<S>` -> `Wrap<*>`); nil if invalid in `is`. */
// local
function xarKtErasedTy(raw: string): unknown {
  const s = xarTrim(xarStripBlkCmts(raw));
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else if ((al_equal(s, "Any") || al_equal(s, "Any?"))) {
    return "Any?";
  } else if (((al_at(s, 0n) === 40n) || (al_at(s, al_wrap((n - 1n))) === 63n))) {
    return null;
  } else {
    const lt = bytesFindByte(s, 0n, 60n);
    if ((lt < 0n)) {
      return s;
    } else if ((!(al_at(s, al_wrap((n - 1n))) === 62n))) {
      return null;
    } else {
      const commas = xarKtCountTargsLoop(s, al_wrap((lt + 1n)), al_wrap((n - 1n)), 1n, 0n);
      if ((commas < 0n)) {
        return null;
      } else {
        return (al_sub(s, 0n, al_wrap((lt + 1n))) + xarKtStars(al_wrap((commas + 1n)), null) + ">");
      }
    }
  }
}

/** Check whether an impl form defines a member whose lowercased name equals `mlow`. */
// local
function xarKtImplHasMethodP(ifrm: unknown, mlow: string): boolean {
  return al_bool((!(head(xarFilter(
    xarImplMembers(ifrm),
    ((d) => {
      return al_equal(stringDowncase(xarImplMemberName(d)), mlow);
    })
  )) === null)));
}

/** Build argument expressions for one `when` branch of a Kotlin unary-trait fallback dispatcher. */
// local
function xarKtFwdCallArgs(pnames: unknown, rawPs: unknown, ridx: bigint, tyvar: string, fullTy: string, erased: string, isParam: boolean, idx: bigint, acc: unknown): unknown {
  if (((!pairp(pnames)) || (!pairp(rawPs)))) {
    return reverse(acc);
  } else {
    const pnm = head(pnames);
    const [_ps, hasTy, pty] = xarSplitTypedItem(head(rawPs));
    const arg = ((idx === ridx) ? (
      ((!al_truthy(isParam)) && (!(al_equal(erased, fullTy))))
        ? ("(" + pnm + " as " + fullTy + ")")
        : pnm
    ) : ((al_truthy(hasTy) && symbolp(pty) && al_equal(stringDowncase(al_str(pty)), tyvar)) ? ("(" + pnm + " as " + (al_truthy(isParam) ? erased : fullTy) + ")") : pnm));
    return xarKtFwdCallArgs(tail(pnames), tail(rawPs), ridx, tyvar, fullTy, erased, isParam, al_wrap((idx + 1n)), cons(arg, acc));
  }
}

/** Build `is T -> method(...)` branches across all impl records for one unary trait method, or `'skip`. */
// local
function xarKtFwdBranches(recs: unknown, mlow: string, mname: string, ridx: bigint, tyvar: string, pnames: unknown, rawPs: unknown, cm: unknown, pad1: string, env: unknown, stbl: unknown, kw: unknown, seen: unknown, acc: unknown): unknown {
  if ((!pairp(recs))) {
    return reverse(acc);
  } else {
    const r = head(recs);
    const ifrm = xarImplRecForm(r);
    const imod = xarImplRecMod(r);
    if ((!(al_truthy(xarKtImplHasMethodP(ifrm, mlow))))) {
      return xarKtFwdBranches(tail(recs), mlow, mname, ridx, tyvar, pnames, rawPs, cm, pad1, env, stbl, kw, seen, acc);
    } else {
      const [_tr, ity] = xarImplHdr(ifrm);
      const cs = xarImplCons(ifrm);
      const isParam = pairp(cs);
      const rawTps = (al_truthy(isParam) ? xarTparamStrs(xarKtImplTpSyms(cs, null), null) : null);
      const [_tvs, tpset] = xarDisambigTparams(rawTps, kw, true);
      const stblI = ((tpset === null) ? stbl : xarStblWithTpset(stbl, tpset));
      const fullTy = xarTrim(xarStripBlkCmts(xarKtRenderTypeTp(ity, kw, env, stblI, tpset)));
      const erased = xarKtErasedTy(fullTy);
      if (((erased === null) || al_equal(erased, "Any?"))) {
        return sym("skip");
      } else if (seen.has(erased)) {
        return xarKtFwdBranches(tail(recs), mlow, mname, ridx, tyvar, pnames, rawPs, cm, pad1, env, stbl, kw, seen, acc);
      } else {
        const cpfx = (((imod === null) || al_equal(imod, cm)) ? "" : (xarKtModNs(imod, kw) + "."));
        const cargs = xarKtFwdCallArgs(pnames, rawPs, ridx, tyvar, fullTy, erased, isParam, 0n, null);
        const line = (pad1 + "is " + erased + " -> " + cpfx + mname + "(" + stringJoin(cargs, ", ") + ")\n");
        return xarKtFwdBranches(tail(recs), mlow, mname, ridx, tyvar, pnames, rawPs, cm, pad1, env, stbl, kw, mapPut(seen, erased, true), cons(line, acc));
      }
    }
  }
}

/** Build parameter type strings for a Kotlin unary-trait fallback dispatcher (`Any?` wherever `tyvar` appears). */
// local
function xarKtFwdParamTys(rawPs: unknown, tyvar: string, kw: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(rawPs))) {
    return reverse(acc);
  } else {
    const [_ps, hasTy, pty] = xarSplitTypedItem(head(rawPs));
    const tstr = ((!al_truthy(hasTy)) ? "Any?" : (al_truthy(xarKtMentionsTyvarP(pty, tyvar)) ? "Any?" : xarKtRenderTypeTp(pty, kw, env, stbl, null)));
    return xarKtFwdParamTys(tail(rawPs), tyvar, kw, env, stbl, cons(tstr, acc));
  }
}

/** Find the trait method declaration matching lowercased name `mlow` inside `ms`, or `nil`. */
// local
function xarKtFindTraitMethod(ms: unknown, mlow: string): unknown {
  if ((!pairp(ms))) {
    return null;
  } else if (al_equal(stringDowncase(al_str(head(head(ms)))), mlow)) {
    return head(ms);
  } else {
    return xarKtFindTraitMethod(tail(ms), mlow);
  }
}

/** Emit `when`-based `Any?` fallback dispatchers for a unary trait's methods so generic callers resolve in Kotlin. */
// local
function xarKtTraitForwarders(mlows: unknown, tf: unknown, recs: unknown, lvl: bigint, env: unknown, stbl: unknown, kw: unknown, acc: unknown): string {
  if (((!pairp(mlows)) || (tf === null))) {
    return bytesConcat(reverse(acc));
  } else {
    const mlow = head(mlows);
    const md = xarKtFindTraitMethod(xarTraitMethods(tf), mlow);
    if ((md === null)) {
      return xarKtTraitForwarders(tail(mlows), tf, recs, lvl, env, stbl, kw, acc);
    } else {
      const [_tr, tyvar] = xarTraitHdr(tf);
      const [mraw, params, hasRet, ret] = xarTraitMethodParts(md);
      const ridx = (al_equal(tyvar, "") ? -1n : xarKtFindTyvarParam(params, tyvar, 0n));
      if ((ridx < 0n)) {
        return xarKtTraitForwarders(tail(mlows), tf, recs, lvl, env, stbl, kw, acc);
      } else {
        const [pn, _pt, _hr, _pr, _uq, _e2] = xarKtBindParams(params, null, env, stbl);
        const mname = xarKtSanitizeIdent(mraw, kw);
        const ptys = xarKtFwdParamTys(params, tyvar, kw, env, stbl, null);
        const rty = ((!al_truthy(hasRet)) ? "Any?" : (al_truthy(xarKtMentionsTyvarP(ret, tyvar)) ? "Any?" : xarKtRenderTypeTp(ret, kw, env, stbl, null)));
        const pad = xarKtIndent(lvl);
        const pad1 = xarKtIndent(al_wrap((lvl + 1n)));
        const cm = xarEnvCurmod(env);
        const rnm = nth(ridx, pn);
        const brs = xarKtFwdBranches(recs, mlow, mname, ridx, tyvar, pn, params, cm, pad1, env, stbl, kw, new Map(), null);
        if ((al_eq(brs, sym("skip")) || (brs === null))) {
          return xarKtTraitForwarders(tail(mlows), tf, recs, lvl, env, stbl, kw, acc);
        } else {
          const fnS = (pad + "fun " + mname + "(" + xarKtFmtFnParams(pn, ptys, null, null) + "): " + rty + " = when (" + rnm + ") {\n" + bytesConcat(brs) + pad1 + "else -> error(\"no impl for " + mname + "\")\n" + pad + "}\n\n");
          return xarKtTraitForwarders(tail(mlows), tf, recs, lvl, env, stbl, kw, cons(fnS, acc));
        }
      }
    }
  }
}

/** Render an `(impl ...)` block in Kotlin (dispatching Wave-T15 impls to witness `object` or generic `class` declarations). */
// local
function xarKtRenderImplEnv(f: unknown, lvl: bigint, env: unknown, stbl: unknown): string {
  if (al_truthy(xarT15ImplP(f, env, stbl))) {
    const tkey = xarResolveTraitKeyEnv(al_str(xarT15ImplTrait(f)), env, stbl);
    const tf = xarTraitFormOf(tkey, stbl);
    if (((!(tf === null)) && al_truthy(xarT18bTraitIsDynP(tf)))) {
      return xarT18bKtDynT15Impl(f, lvl, env, stbl);
    } else {
      return xarT15KtRenderImpl(f, lvl, env, stbl);
    }
  } else {
    const [traw, ty] = xarImplHdr(f);
    const kw = xarEnvKw(env);
    const cm = xarEnvCurmod(env);
    const pad = xarKtIndent(lvl);
    const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
    const tf = xarTraitFormOf(tkey, stbl);
    const recs = xarTraitImplRecs(tkey, stbl);
    const tps = xarKtImplTpSyms(xarImplCons(f), null);
    const hdr = (pad + "// impl (" + xarSanitizeComment((traw + " " + xarTyExprLabel(ty)), null) + ")\n");
    const bodies = xarKtRenderImplBodies(xarImplMembers(f), tps, lvl, env, stbl, null);
    const fwd = (
      ((!(tf === null)) && al_truthy(xarImplIsLastRecP(f, cm, recs)))
        ? xarKtTraitForwarders(xarTraitMethodLows(tf, xarTraitImpls(tkey, stbl)), tf, recs, lvl, env, stbl, kw, null)
        : ""
    );
    return (hdr + bodies + fwd);
  }
}

/** Render each method of an `(impl ...)` block as a Kotlin `fun`, carrying enclosing impl type parameters. */
// local
function xarKtRenderImplBodies(ds: unknown, tps: unknown, lvl: bigint, env: unknown, stbl: unknown, acc: unknown): string {
  if ((ds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarKtRenderImplBodies(tail(ds), tps, lvl, env, stbl, cons(xarKtRenderDefunEnv(xarKtImplAddTparams(head(ds), tps), "pub", lvl, env, stbl), acc));
  }
}

/** Render an external `(import ...)` form as a Kotlin comment while eliding inline module imports. */
// local
function xarKtRenderImport(args: unknown, lvl: bigint, stbl: unknown): string {
  if (((args === null) || (!symbolp(head(args))))) {
    return "";
  } else {
    const mraw = al_str(head(args));
    const mlow = stringDowncase(mraw);
    if (al_truthy(xarInlineModP(mlow, stbl))) {
      return "";
    } else {
      const [hasAl, alias, hasOn, onlys] = xarParseImportOpts(tail(args), null, null, null, null);
      const ap = (al_truthy(hasAl) ? (" as " + al_str(alias)) : "");
      const op = (
        (al_truthy(hasOn) && al_truthy(xarProperListP(onlys)))
          ? (" (" + stringJoin(xarExportNames(onlys, null), ", ") + ")")
          : ""
      );
      return (xarKtIndent(lvl) + "// import " + xarSanitizeComment((mraw + ap + op), null) + "\n\n");
    }
  }
}

/** Render an inline `(module M ...)` block as a Kotlin `object ModName { ... }` namespace. */
// local
function xarKtRenderModuleEnv(form: unknown, lvl: bigint, env: unknown, stbl: unknown, annotate: unknown, docmap: unknown, docPfx: unknown): string {
  const mname = al_str(head(tail(form)));
  const mlow = stringDowncase(mname);
  const kw = xarEnvKw(env);
  const pad = xarKtIndent(lvl);
  const ns = xarKtModNs(mlow, kw);
  const body = tail(tail(form));
  const menv0 = xarEnvWithMod(xarEnvWithUsed(xarKtEnvEmpty(stbl), xarEnvUsed(env)), mlow, new Map(), new Map());
  const menv = xarKtEnvSeedTopDefs(body, menv0, stbl);
  const bstr = xarKtRenderTopLoop(body, stbl, annotate, menv, docmap, docPfx, al_wrap((lvl + 1n)), 0n, null);
  return (pad + "object " + ns + " {\n" + bstr + pad + "}\n\n");
}

/** Dispatch a top-level or module form to its Kotlin declaration renderer. */
// local
function xarKtRenderTopForm(f: unknown, lvl: bigint, env: unknown, stbl: unknown, annotate: unknown, docmap: unknown, docPfx: unknown, idx: unknown): string {
  if ((pairp(f) && symbolp(head(f)))) {
    const hn = al_str(head(f));
    const flen = xarProperListLen(f);
    const pad = xarKtIndent(lvl);
    if (((flen >= 3n) &&
      (((al_equal(hn, "defun") ||
            al_equal(hn, "defun-local") ||
            al_equal(hn, "def") ||
            al_equal(hn, "def-")) &&
          al_truthy(xarFnHdrP(head(tail(f))))) ||
        (al_equal(hn, "defmacro") && symbolp(head(tail(f))))))) {
      const ktag = (al_truthy(xarStrEq2(hn, "defun-local", "def-")) ? "local" : (al_equal(hn, "defmacro") ? "macro" : "pub"));
      return xarKtRenderDefunEnv(f, ktag, lvl, env, stbl);
    } else if ((al_truthy(xarStrEq2(hn, "defstruct", "struct")) &&
      (flen >= 2n) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      return xarKtRenderStructEnv(f, lvl, env, stbl);
    } else if ((al_equal(hn, "data") &&
      (flen >= 2n) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      return xarKtRenderDataEnv(f, lvl, env, stbl);
    } else if ((al_equal(hn, "type") &&
      (flen >= 3n) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      return xarKtRenderTypeAliasEnv(f, lvl, env, stbl);
    } else if (al_truthy(xarT21aNewtypeFormP(f))) {
      return xarT21aRenderKtDecl(f, lvl, env, stbl);
    } else if ((al_equal(hn, "defvar") && (flen >= 2n) && symbolp(head(tail(f))))) {
      const vnm = xarKtSanitizeIdent(al_str(head(tail(f))), xarEnvKw(env));
      const vval = ((flen >= 3n) ? xarKtRenderExpr(head(tail(tail(f))), env, stbl) : "null");
      return (pad + "var " + vnm + " = " + vval + "\n\n");
    } else if (al_equal(hn, "export")) {
      return (pad + "// export: " + xarSanitizeComment(stringJoin(xarExportNames(tail(f), null), ", "), null) + "\n\n");
    } else if (al_equal(hn, "extern-c")) {
      return xarKtIndentBlock(xarRenderExternC(f, env, "kotlin"), pad);
    } else if (al_equal(hn, "export-c")) {
      return xarKtIndentBlock(xarRenderExportC(f, env, "kotlin"), pad);
    } else if (al_equal(hn, "import")) {
      return xarKtRenderImport(tail(f), lvl, stbl);
    } else if ((al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))) {
      const cpfx = (al_equal(docPfx, "t:") ? ("m:" + al_str(idx) + ":") : "");
      return xarKtRenderModuleEnv(f, lvl, env, stbl, annotate, docmap, cpfx);
    } else if (al_truthy(xarTraitFormP(f))) {
      return xarKtRenderTraitEnv(f, lvl, env, stbl);
    } else if (al_truthy(xarImplFormP(f))) {
      return xarKtRenderImplEnv(f, lvl, env, stbl);
    } else {
      return xarKtRenderBareTop(f, lvl, idx, env, stbl);
    }
  } else {
    return xarKtRenderBareTop(f, lvl, idx, env, stbl);
  }
}

/** Wrap a bare top-level or module-level expression in Kotlin (`init { ... }` inside an `object`, `private fun alInit<idx>()` at file top level). */
// local
function xarKtRenderBareTop(f: unknown, lvl: bigint, idx: bigint, env: unknown, stbl: unknown): string {
  const pad = xarKtIndent(lvl);
  const hdr = ((lvl > 0n) ? "init {\n" : ("private fun alInit" + al_str(idx) + "() {\n"));
  return (pad + hdr + xarKtRenderStmts([f], "void", al_wrap((lvl + 1n)), env, stbl, null) + pad + "}\n\n");
}

/** Indent each line of a docblock or annotation comment block by `pad` when rendering inside a Kotlin module object. */
// local
function xarKtIndentBlock(s: string, pad: string): string {
  if (((al_len(s) === 0n) || (al_len(pad) === 0n))) {
    return s;
  } else {
    return (pad + xarIndentCont(
      ((al_at(s, al_wrap((al_len(s) - 1n))) === 10n) ? al_sub(s, 0n, al_wrap((al_len(s) - 1n))) : s),
      pad
    ) + "\n");
  }
}

/** Walk top-level or module forms in order, applying imports and prepending docblocks and optional `--annotate` lines. */
// local
function xarKtRenderTopLoop(forms: unknown, stbl: unknown, annotate: unknown, env: unknown, docmap: unknown, docPfx: unknown, lvl: bigint, idx: bigint, acc: unknown): string {
  if ((forms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const f = head(forms);
    const isImp = (pairp(f) && (symbolp(head(f)) && al_equal(al_str(head(f)), "import")));
    const env2 = (al_truthy(isImp) ? xarKtEnvApplyImport(env, f, stbl) : env);
    const code = xarKtRenderTopForm(f, lvl, env, stbl, annotate, docmap, docPfx, idx);
    if ((al_truthy(isImp) && (al_len(code) === 0n))) {
      return xarKtRenderTopLoop(tail(forms), stbl, annotate, env2, docmap, docPfx, lvl, al_wrap((idx + 1n)), acc);
    } else {
      const pad = xarKtIndent(lvl);
      const ann = (al_truthy(annotate) ? xarKtIndentBlock(xarAnnotateLine(f, "kotlin"), pad) : "");
      const doc = xarKtIndentBlock(xarRenderDocblockFor(f, docmap, docPfx, idx, "kotlin"), pad);
      return xarKtRenderTopLoop(tail(forms), stbl, annotate, env2, docmap, docPfx, lvl, al_wrap((idx + 1n)), cons(code, cons(doc, cons(ann, acc))));
    }
  }
}

/** Insert `key -> val` into nested prescan table `stbl[tbl]`. */
// local
function xarKtPutIn(stbl: unknown, tbl: string, key: string, val: unknown): unknown {
  const m0 = (stbl.get(tbl) ?? null);
  return mapPut(stbl, tbl, mapPut(((m0 === null) ? new Map() : m0), key, val));
}

/** Collect rendered Kotlin property names from a struct or ADT variant field list. */
export function xarKtCollectFieldNames(fields: unknown, kw: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return reverse(acc);
  } else {
    const [fsym, _ht, _ty] = xarSplitTypedItem(head(fields));
    const fnm = (symbolp(fsym) ? xarKtFieldIdent(al_str(fsym), kw) : ("v" + al_str(xarProperListLen(acc))));
    return xarKtCollectFieldNames(tail(fields), kw, cons(fnm, acc));
  }
}

/** Check whether a raw Alien type expression denotes a `String` type (including refined `(str ...)` and `'sym`). */
// local
function xarKtAlienStrTyP(ty: unknown): boolean {
  if (symbolp(ty)) {
    const [_b, nm] = xarStripBang(stringDowncase(al_str(ty)));
    return (
      al_equal(nm, "str") ||
      (
        al_equal(nm, "string") ||
        (al_equal(nm, "slice") || (al_equal(nm, "sym") || al_equal(nm, "symbol")))
      )
    );
  } else if (al_truthy(xarT12SymLitP(ty))) {
    return true;
  } else if ((pairp(ty) && symbolp(head(ty)))) {
    const hn = stringDowncase(al_str(head(ty)));
    if ((al_equal(hn, "str") ||
      al_equal(hn, "string") ||
      al_equal(hn, "slice") ||
      al_equal(hn, "sym") ||
      al_equal(hn, "symbol"))) {
      return true;
    } else if ((al_equal(hn, "?") && pairp(tail(ty)))) {
      return xarKtAlienStrTyP(head(tail(ty)));
    } else if (al_equal(hn, "or")) {
      return al_bool((!(xarT12SymUnionNames(xarFlattenOrArgs(tail(ty))) === null)));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Register Kotlin `<struct>-<field>` accessors, string-field markers, and `<struct>-with-<field>` `.copy(...)` updaters in `stbl`. */
// local
function xarKtPrescanStructFields(modPfx: unknown, slow: string, fields: unknown, kw: unknown, stbl: unknown): unknown {
  if ((!pairp(fields))) {
    return stbl;
  } else {
    const [fsym, hasTy, ty] = xarSplitTypedItem(head(fields));
    const flow = stringDowncase(al_str(fsym));
    const fnm = xarKtFieldIdent(al_str(fsym), kw);
    const akey = ((modPfx === null) ? (slow + "-" + flow) : (modPfx + "/" + slow + "-" + flow));
    const ukey = ((modPfx === null) ? (slow + "-with-" + flow) : (modPfx + "/" + slow + "-with-" + flow));
    const s1 = xarKtPutIn(stbl, "__kt_accs", akey, fnm);
    const s2 = xarKtPutIn(s1, "__kt_upds", ukey, fnm);
    const s3 = (
      (al_truthy(hasTy) && al_truthy(xarKtAlienStrTyP(ty)))
        ? xarKtPutIn(s2, "__kt_saccs", akey, true)
        : s2
    );
    return xarKtPrescanStructFields(modPfx, slow, tail(fields), kw, s3);
  }
}

/** Register Kotlin ADT variant constructors `(vec mod owner variant-class is-zero is-data-object field-names owner-key)` in `stbl`. */
// local
function xarKtPrescanDataVariants(vs: unknown, modPfx: unknown, tname: string, okey: string, isObjOk: boolean, kw: unknown, stbl: unknown): unknown {
  if ((!pairp(vs))) {
    return stbl;
  } else {
    const v = head(vs);
    const vraw = (pairp(v) ? al_str(head(v)) : al_str(v));
    const vlow = stringDowncase(vraw);
    const vkey = ((modPfx === null) ? vlow : (modPfx + "/" + vlow));
    const vcls = xarKtPascalIdent(vraw, kw);
    const fields = (pairp(v) ? tail(v) : null);
    const isZero = al_bool((fields === null));
    const fnms = xarKtCollectFieldNames(fields, kw, null);
    const s1 = xarKtPutIn(stbl, "__kt_adts", vkey, [modPfx, tname, vcls, isZero, (al_truthy(isZero) ? isObjOk : null), fnms, okey]);
    return xarKtPrescanDataVariants(tail(vs), modPfx, tname, okey, isObjOk, kw, s1);
  }
}

/** Register `-> bool` and `-> str` trait method signatures in `stbl` for Kotlin expression type tracking. */
// local
function xarKtPrescanTraitMethods(ms: unknown, modPfx: unknown, stbl: unknown): unknown {
  if ((ms === null)) {
    return stbl;
  } else {
    const [mraw, _ps, hasRet, ret] = xarTraitMethodParts(head(ms));
    const mkey = ((modPfx === null) ? stringDowncase(mraw) : (modPfx + "/" + stringDowncase(mraw)));
    const isB = (
      al_truthy(hasRet)
        ? (symbolp(ret) ? xarStrEq2(stringDowncase(al_str(ret)), "bool", "boolean") : null)
        : null
    );
    const isS = (al_truthy(hasRet) ? xarKtAlienStrTyP(ret) : null);
    const s1 = (al_truthy(isB) ? xarKtPutIn(stbl, "__kt_bfns", mkey, true) : stbl);
    const s2 = (al_truthy(isS) ? xarKtPutIn(s1, "__kt_sfns", mkey, true) : s1);
    return xarKtPrescanTraitMethods(tail(ms), modPfx, s2);
  }
}

/** Prescan structs, ADTs, traits/impls, and `-> bool`/`-> str` functions across top-level and inline module forms. */
// local
function xarKtPrescanExtras(forms: unknown, modPfx: unknown, kw: unknown, stbl: unknown): unknown {
  if ((forms === null)) {
    return stbl;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarKtPrescanExtras(rem, modPfx, kw, stbl);
    } else {
      const hn = al_str(head(f));
      const flen = xarProperListLen(f);
      if ((al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))) {
        const s1 = xarKtPrescanExtras(tail(tail(f)), stringDowncase(al_str(head(tail(f)))), kw, stbl);
        return xarKtPrescanExtras(rem, modPfx, kw, s1);
      } else if (al_truthy(xarImplFormP(f))) {
        const s1 = xarKtPrescanExtras(xarImplMembers(f), modPfx, kw, stbl);
        return xarKtPrescanExtras(rem, modPfx, kw, s1);
      } else if (al_truthy(xarTraitFormP(f))) {
        const s1 = xarKtPrescanTraitMethods(xarTraitMethods(f), modPfx, stbl);
        return xarKtPrescanExtras(rem, modPfx, kw, s1);
      } else if (((flen >= 3n) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        al_truthy(xarFnHdrP(head(tail(f)))))) {
        const [_fsym, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
        const [hasRet, rawRet, _hc, _cs, _rq, _en, _dc, _bd] = xarSplitDefunPartsEv(tail(tail(tail(f))), null);
        const isB = (
          al_truthy(hasRet)
            ? (symbolp(rawRet) ? xarStrEq2(stringDowncase(al_str(rawRet)), "bool", "boolean") : null)
            : null
        );
        const isS = (al_truthy(hasRet) ? xarKtAlienStrTyP(rawRet) : null);
        const fkey = ((modPfx === null) ? stringDowncase(fraw) : (modPfx + "/" + stringDowncase(fraw)));
        const s1 = (al_truthy(isB) ? xarKtPutIn(stbl, "__kt_bfns", fkey, true) : stbl);
        const s2 = (al_truthy(isS) ? xarKtPutIn(s1, "__kt_sfns", fkey, true) : s1);
        const s3 = (al_truthy(hasRet) ? mapPut(s2, ("__t15_ret_" + fkey), rawRet) : s2);
        return xarKtPrescanExtras(rem, modPfx, kw, s3);
      } else if ((al_truthy(xarStrEq2(hn, "struct", "defstruct")) &&
        (flen >= 2n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const [_ssym, sraw, _tps] = xarSplitTypeHdr(head(tail(f)));
        const slow = stringDowncase(sraw);
        const menv = xarEnvWithMod(xarKtEnvEmpty(stbl), modPfx, new Map(), new Map());
        const sname = xarKtLookupPascal(sraw, menv, stbl, kw);
        const fields = xarStructFieldsCtx(f, stbl, new Map(), xarEnvToModCtx(menv));
        const mkey = ((modPfx === null) ? ("make-" + slow) : (modPfx + "/make-" + slow));
        const pkey = ((modPfx === null) ? (slow + "-p") : (modPfx + "/" + slow + "-p"));
        const s1 = xarKtPutIn(stbl, "__kt_ctors", mkey, [modPfx, sname]);
        const __th_1 = sname;
        const __th_2 = [modPfx, __th_1];
        const __th_3 = xarKtPutIn(s1, "__kt_preds", pkey, __th_2);
        const __th_4 = xarKtPrescanStructFields(modPfx, slow, fields, kw, __th_3);
        return xarKtPrescanExtras(rem, modPfx, kw, __th_4);
      } else if ((al_equal(hn, "data") &&
        (flen >= 3n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const [_tsym, traw, tparams] = xarSplitTypeHdr(head(tail(f)));
        const [tvars, tpset] = xarDisambigTparams(tparams, kw, true);
        const menv = xarEnvWithMod(xarKtEnvEmpty(stbl), modPfx, new Map(), new Map());
        const tname = xarKtLookupPascal(traw, menv, stbl, kw);
        const tlow = stringDowncase(traw);
        const okey = ((modPfx === null) ? tlow : (modPfx + "/" + tlow));
        const vs = tail(tail(f));
        const isObjOk = (al_bool((tvars === null)) || al_bool((!(al_truthy(xarKtContraTyP(vs, tpset))))));
        const s1 = xarKtPrescanDataVariants(vs, modPfx, tname, okey, isObjOk, kw, stbl);
        return xarKtPrescanExtras(rem, modPfx, kw, s1);
      } else {
        return xarKtPrescanExtras(rem, modPfx, kw, stbl);
      }
    }
  }
}

/** Emit the Kotlin header banner comment with function/struct/effect counts. */
// local
function xarKtRenderBanner(stats: unknown): string {
  const df = al_at(stats, 0n);
  const st = al_at(stats, 1n);
  const ef = al_at(stats, 2n);
  const eff = xarFormatEffects(stats);
  const effLine = ((eff === null) ? "" : ("// effects: " + eff + "\n"));
  return ("// Generated by alien-render --lang kotlin\n" + "// [Alien pure view (kotlin) | " + al_str(df) + " fns, " + al_str(st) + " structs | " + al_str(ef) + " effectful]\n" + effLine + "\n");
}

/** Full Kotlin rendering pipeline combining prescan, injective mangling, native struct/ADT lowering, and UTF-8 hygiene. */
export function xarRenderKotlinProgramFull(forms0: unknown, annotate: unknown, cases: unknown, docs: unknown): unknown {
  const r = (() => {
    const [forms, info] = xarT11Prepare(forms0, "kotlin");
    const stats = xarPrescanWithCases(forms, cases);
    const kw = xarKtBuildMangle(forms, al_at(stats, 7n));
    const stbl0 = xarT11Stbl(xarFixPascalCollisions(mapPut(al_at(stats, 7n), "__kw_kotlin", kw)), info, "kotlin");
    const stbl = xarKtPrescanExtras(forms, null, kw, stbl0);
    const env0 = xarKtEnvSeedTopDefs(forms, xarKtEnvEmpty(stbl), stbl);
    const banner = xarKtRenderBanner(stats);
    const body = xarKtRenderTopLoop(forms, stbl, annotate, env0, docs, "t:", 0n, 0n, null);
    const out = xarGoFixUtf8((banner + xarT21KotlinPrelude(body) + body));
    return [out, al_at(stats, 0n), al_at(stats, 1n), al_at(stats, 2n), xarCountLines(out)];
  })();
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n), al_at(r, 4n)];
}

