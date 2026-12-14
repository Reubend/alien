// [Alien pure view (ts) | 70 fns, 0 structs | 0 effectful]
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Emit a rendered Go expression as a `return` statement in return mode or a bare call / `_ =` statement in void mode. */
export function xarGoEmitRetStr(s: unknown, mode: unknown, lvl: unknown, _multiRet: unknown): unknown {
  const pad = xarGoIndent(lvl);
  const s2 = xarIndentCont(s, pad);
  if (al_equal(mode, "void")) {
    if (al_truthy(xarGoCallStmtP(s))) {
      return (pad + s2 + "\n");
    } else {
      return (pad + "_ = " + s2 + "\n");
    }
  } else {
    return (pad + "return " + s2 + "\n");
  }
}

/** Emit a fallback return statement for empty return-mode blocks, or empty text in void mode. */
export function xarGoEmitPass(mode: unknown, lvl: unknown, multiRet: unknown): unknown {
  return xarGoEmitNilFallback(mode, lvl, multiRet);
}

/** Format a single Go local binding as `_ =`, typed `var`, or short `:=` declaration with optional `// !unique` marker. */
export function xarGoEmitLetLine(nm: unknown, rstr: unknown, tyS: unknown, isU: unknown, pad: unknown): unknown {
  const r2 = xarIndentCont(rstr, pad);
  const ucmt = (al_truthy(isU) ? " // !unique" : "");
  if (al_equal(nm, "_")) {
    return (pad + "_ = " + r2 + ucmt + "\n");
  } else if ((!(tyS === null))) {
    return (pad + "var " + nm + " " + tyS + " = " + r2 + ucmt + "\n");
  } else {
    return (pad + nm + " := " + r2 + ucmt + "\n");
  }
}

/** Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Go names for the LHS bindings. */
export function xarGoLetPrepLoop(bnds: unknown, outerEnv: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [reverse(acc), env, stbl];
  } else {
    const b = head(bnds);
    const lhs = (pairp(b) ? head(b) : b);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const rstr = xarGoRenderExpr(rhs, outerEnv, stbl);
    const [sym_2, hasTy, ty] = xarSplitLetLhs(lhs);
    const [nm, env2] = xarGoEnvAllocWild(sym_2, env);
    const tyS = (al_truthy(hasTy) ? xarGoRenderType(ty, xarEnvKw(env), outerEnv, stbl) : null);
    const ity = (
      (tyS === null)
        ? al_or(
          xarT18GoLetType(sym_2, rhs, outerEnv, stbl),
          () => xarT15GoLetInferredTy(rhs, outerEnv, stbl)
        )
        : tyS
    );
    const stbl2 = (
      ((!(stbl === null)) && stringp(ity) && (!(al_equal(nm, "_"))) && (!(al_equal(ity, "any"))))
        ? mapPut(stbl, ("__go_ltype_" + nm), ity)
        : stbl
    );
    const isU = (al_truthy(hasTy) ? xarTyIsUniqueP(ty) : null);
    return xarGoLetPrepLoop(tail(bnds), outerEnv, env2, stbl2, cons([nm, rstr, tyS, isU], acc));
  }
}

/** Emit prepared `let`/`par-let` variable declarations at the requested Go indentation level. */
export function xarGoEmitLetBnds(pbnds: unknown, lvl: unknown, acc: unknown): unknown {
  if ((pbnds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const b = head(pbnds);
    const line = xarGoEmitLetLine(al_at(b, 0n), al_at(b, 1n), al_at(b, 2n), al_at(b, 3n), xarGoIndent(lvl));
    return xarGoEmitLetBnds(tail(pbnds), lvl, cons(line, acc));
  }
}

/** Emit sequential `let*` bindings in Go, extending the lexical scope after each binding so later RHS forms see earlier names. */
export function xarGoLetstarEmitLoop(bnds: unknown, lvl: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [env, stbl, bytesConcat(reverse(acc))];
  } else {
    const b = head(bnds);
    const lhs = (pairp(b) ? head(b) : b);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const rstr = xarGoRenderExpr(rhs, env, stbl);
    const [sym_2, hasTy, ty] = xarSplitLetLhs(lhs);
    const tyS = (al_truthy(hasTy) ? xarGoRenderType(ty, xarEnvKw(env), env, stbl) : null);
    const isU = (al_truthy(hasTy) ? xarTyIsUniqueP(ty) : null);
    const [nm, env2] = xarGoEnvAllocWild(sym_2, env);
    const ity = ((tyS === null) ? xarT15GoLetInferredTy(rhs, env, stbl) : tyS);
    const stbl2 = (
      ((!(stbl === null)) && stringp(ity) && (!(al_equal(nm, "_"))) && (!(al_equal(ity, "any"))))
        ? mapPut(stbl, ("__go_ltype_" + nm), ity)
        : stbl
    );
    const line = xarGoEmitLetLine(nm, rstr, tyS, isU, xarGoIndent(lvl));
    return xarGoLetstarEmitLoop(tail(bnds), lvl, env2, stbl2, cons(line, acc));
  }
}

/** Check whether raw symbol `sym` appears anywhere inside AST `x` so unused Go `bind` variables can emit `_`. */
// local
function xarGoSymInBodyP(sym_2: unknown, x: unknown): boolean {
  if (symbolp(x)) {
    return al_eq(x, sym_2);
  } else if (pairp(x)) {
    return al_or(xarGoSymInBodyP(sym_2, head(x)), () => xarGoSymInBodyP(sym_2, tail(x)));
  } else {
    return null;
  }
}

/** Allocate Go target variable names for `mv-let`/`bind` and track whether at least one non-blank variable requires `:=`. */
export function xarGoMvletBindLoop(vars: unknown, body: unknown, env: unknown, acc: unknown, hasNonwild: unknown): unknown {
  if ((vars === null)) {
    return [reverse(acc), env, hasNonwild];
  } else {
    const [sym_2, _ht, _ty] = xarSplitLetLhs(head(vars));
    const useSym = (
      (symbolp(sym_2) &&
        (!(al_equal(al_str(sym_2), "_"))) &&
        (!(al_truthy(xarGoSymInBodyP(sym_2, body)))))
        ? sym("_")
        : sym_2
    );
    const [nm, env2] = xarGoEnvAllocWild(useSym, env);
    return xarGoMvletBindLoop(tail(vars), body, env2, cons(nm, acc), (al_truthy(hasNonwild) ? hasNonwild : al_bool((!(al_equal(nm, "_"))))));
  }
}

/** Emit a Go multi-value destructuring assignment for `mv-let`/`bind`, unpacking direct `(values ...)` producers cleanly. */
export function xarGoEmitMvlet(vars: unknown, prod: unknown, body: unknown, lvl: unknown, env: unknown, stbl: unknown): unknown {
  const pad = xarGoIndent(lvl);
  if (((vars === null) || (!al_truthy(xarProperListP(vars))))) {
    return [env, xarGoEmitRetStr(xarGoRenderExpr(prod, env, stbl), "void", lvl, null)];
  } else {
    const [nms, env2, hasNw] = xarGoMvletBindLoop(vars, body, env, null, null);
    const op = (al_truthy(hasNw) ? " := " : " = ");
    const rhs = (
      (pairp(prod) &&
        symbolp(head(prod)) &&
        al_eq(head(prod), sym("values")) &&
        (xarProperListLen(tail(prod)) === xarProperListLen(nms)))
        ? stringJoin(xarGoRenderExprList(tail(prod), env, stbl, null), ", ")
        : xarGoRenderExpr(prod, env, stbl)
    );
    return [env2, (pad + stringJoin(nms, ", ") + op + rhs + "\n")];
  }
}

/** Tail-recursively render arbitrarily deep nested Go `if`/`cond` statements in O(1) stack and O(N) time. */
// local
function xarGoIfcondLoop(work: unknown, mode: unknown, stbl: unknown, multiRet: unknown, acc: unknown): string {
  if ((work === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const fr = head(work);
    const rem = tail(work);
    const tag = al_at(fr, 0n);
    if (al_eq(tag, sym("raw"))) {
      return xarGoIfcondLoop(rem, mode, stbl, multiRet, cons(al_at(fr, 1n), acc));
    } else if (al_eq(tag, sym("stmts"))) {
      return xarGoIfcondLoop(rem, mode, stbl, multiRet, cons(xarGoRenderStmts(al_at(fr, 1n), mode, al_at(fr, 2n), al_at(fr, 3n), stbl, multiRet, null), acc));
    } else if (al_eq(tag, sym("stmt"))) {
      const e = al_at(fr, 1n);
      const lvl = al_at(fr, 2n);
      const env = al_at(fr, 3n);
      const ip = xarIfParts(e);
      if ((!(ip === null))) {
        return xarGoIfcondLoop(cons([sym("if-chain"), al_at(ip, 0n), al_at(ip, 1n), al_at(ip, 2n), lvl, true, env], rem), mode, stbl, multiRet, acc);
      } else if ((pairp(e) && symbolp(head(e)) && al_eq(head(e), sym("cond")))) {
        return xarGoIfcondLoop(cons([sym("cond-chain"), tail(e), lvl, true, env], rem), mode, stbl, multiRet, acc);
      } else {
        return xarGoIfcondLoop(rem, mode, stbl, multiRet, cons(xarGoRenderStmts([e], mode, lvl, env, stbl, multiRet, null), acc));
      }
    } else if (al_eq(tag, sym("if-chain"))) {
      const tst = al_at(fr, 1n);
      const thn = al_at(fr, 2n);
      const els = al_at(fr, 3n);
      const lvl = al_at(fr, 4n);
      const isFirst = al_at(fr, 5n);
      const env = al_at(fr, 6n);
      const pad = xarGoIndent(lvl);
      const cstr = xarIndentCont(xarGoRenderCond(tst, env, stbl), pad);
      const hdr = (pad + (al_truthy(isFirst) ? "if " : "} else if ") + cstr + " {\n");
      const eip = xarIfParts(els);
      const after = ((!(eip === null)) ? cons([sym("if-chain"), al_at(eip, 0n), al_at(eip, 1n), al_at(eip, 2n), lvl, null, env], rem) : (((els === null) && al_equal(mode, "void")) ? cons([sym("raw"), (pad + "}\n")], rem) : (((els === null) && al_equal(mode, "ret-typed")) ? cons(
        [
          sym("raw"),
          (pad + "} else {\n" + xarGoEmitNilFallback(mode, al_wrap((lvl + 1n)), multiRet) + pad + "}\n")
        ],
        rem
      ) : cons(
        [sym("raw"), (pad + "} else {\n")],
        cons([sym("stmt"), els, al_wrap((lvl + 1n)), env], cons([sym("raw"), (pad + "}\n")], rem))
      ))));
      return xarGoIfcondLoop(cons([sym("stmt"), thn, al_wrap((lvl + 1n)), env], after), mode, stbl, multiRet, cons(hdr, acc));
    } else {
      const clauses = al_at(fr, 1n);
      const lvl = al_at(fr, 2n);
      const isFirst = al_at(fr, 3n);
      const env = al_at(fr, 4n);
      if ((!pairp(clauses))) {
        const tail_2 = ((!(al_equal(mode, "void"))) ? (() => {
          const pad = xarGoIndent(lvl);
          if (al_truthy(isFirst)) {
            return xarGoEmitNilFallback(mode, lvl, multiRet);
          } else {
            return (pad + "} else {\n" + xarGoEmitNilFallback(mode, al_wrap((lvl + 1n)), multiRet) + pad + "}\n");
          }
        })() : (al_truthy(isFirst) ? "" : (xarGoIndent(lvl) + "}\n")));
        return xarGoIfcondLoop(rem, mode, stbl, multiRet, ((al_len(tail_2) === 0n) ? acc : cons(tail_2, acc)));
      } else {
        const cl = head(clauses);
        const crem = tail(clauses);
        if ((!pairp(cl))) {
          return xarGoIfcondLoop(cons([sym("cond-chain"), crem, lvl, isFirst, env], rem), mode, stbl, multiRet, acc);
        } else {
          const tst = head(cl);
          const noBody = al_bool((tail(cl) === null));
          const body = (al_truthy(noBody) ? [tst] : tail(cl));
          const isElse = (
            (al_eq(tst, true) && al_bool(((xarEnvRmap(env).get("t") ?? null) === null))) ||
            (pairp(tst) && (al_eq(head(tst), sym("quote")) && al_eq(head(tail(tst)), true)))
          );
          const pad = xarGoIndent(lvl);
          const bfr = (
            (pairp(body) && (tail(body) === null))
              ? [
                sym("stmt"),
                head(body),
                ((al_truthy(isElse) && al_truthy(isFirst)) ? lvl : al_wrap((lvl + 1n))),
                env
              ]
              : [sym("stmts"), body, ((al_truthy(isElse) && al_truthy(isFirst)) ? lvl : al_wrap((lvl + 1n))), env]
          );
          if (al_truthy(isElse)) {
            if (al_truthy(isFirst)) {
              return xarGoIfcondLoop(cons(bfr, rem), mode, stbl, multiRet, acc);
            } else {
              return xarGoIfcondLoop(cons(bfr, cons([sym("raw"), (pad + "}\n")], rem)), mode, stbl, multiRet, cons((pad + "} else {\n"), acc));
            }
          } else if (al_truthy(noBody)) {
            const [cv, env2] = xarGoEnvAlloc(sym("__xar_cond"), env);
            const tstr = xarIndentCont(xarGoRenderExpr(tst, env, stbl), pad);
            const hdr = (pad + (al_truthy(isFirst) ? "if " : "} else if ") + cv + " := " + tstr + "; alTruthy(" + cv + ") {\n");
            const bstr = xarGoEmitRetStr(cv, mode, al_wrap((lvl + 1n)), multiRet);
            return xarGoIfcondLoop(cons([sym("cond-chain"), crem, lvl, null, env2], rem), mode, stbl, multiRet, cons(bstr, cons(hdr, acc)));
          } else {
            const cstr = xarIndentCont(xarGoRenderCond(tst, env, stbl), pad);
            const hdr = (pad + (al_truthy(isFirst) ? "if " : "} else if ") + cstr + " {\n");
            return xarGoIfcondLoop(cons(bfr, cons([sym("cond-chain"), crem, lvl, null, env], rem)), mode, stbl, multiRet, cons(hdr, acc));
          }
        }
      }
    }
  }
}

/** Render nested `(if ...)` trees as flat Go `if` / `else if` / `else` chains, omitting empty `else` blocks in void mode. */
export function xarGoRenderIfChain(tst: unknown, thn: unknown, els: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, isFirst: unknown, multiRet: unknown, acc: unknown): unknown {
  return xarGoIfcondLoop([[sym("if-chain"), tst, thn, els, lvl, isFirst, env]], mode, stbl, multiRet, acc);
}

/** Render `(cond ...)` clauses as Go `if` / `else if` / `else` statements, preserving single-eval test-only clauses. */
export function xarGoRenderCondChain(clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, isFirst: unknown, multiRet: unknown, acc: unknown): unknown {
  return xarGoIfcondLoop([[sym("cond-chain"), clauses, lvl, isFirst, env]], mode, stbl, multiRet, acc);
}

/** Render a list of `(case ...)` datum keys as comma-separated Go `case` literal expressions. */
export function xarGoSwitchKeysList(ks: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return stringJoin(reverse(acc), ", ");
  } else {
    return xarGoSwitchKeysList(tail(ks), cons(xarGoRenderQuote(head(ks)), acc));
  }
}

/** Emit Go `switch` `case`/`default` arms, dropping unreachable clauses after the first `t`/`else` default and filling missing returns. */
export function xarGoRenderSwitchClauses(clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, hasDef: unknown, multiRet: unknown, acc: unknown): unknown {
  if ((!pairp(clauses))) {
    const acc2 = (
      ((!al_truthy(hasDef)) && (!(al_equal(mode, "void"))))
        ? cons(
          (xarGoIndent(lvl) + "default:\n" + xarGoEmitNilFallback(mode, al_wrap((lvl + 1n)), multiRet)),
          acc
        )
        : acc
    );
    return bytesConcat(reverse(acc2));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarGoRenderSwitchClauses(rem, mode, lvl, env, stbl, hasDef, multiRet, acc);
    } else {
      const kpat = head(cl);
      const body = ((tail(cl) === null) ? [null] : tail(cl));
      const isElse = xarCaseDefaultP(kpat);
      const pad = xarGoIndent(lvl);
      const keys = (al_truthy(isElse) ? null : xarCaseKeys(kpat));
      if (((!al_truthy(isElse)) && (keys === null))) {
        return xarGoRenderSwitchClauses(rem, mode, lvl, env, stbl, hasDef, multiRet, acc);
      } else if ((al_truthy(isElse) && al_truthy(hasDef))) {
        return xarGoRenderSwitchClauses(null, mode, lvl, env, stbl, hasDef, multiRet, acc);
      } else {
        const lbl = (
          al_truthy(isElse)
            ? (pad + "default:\n")
            : (pad + "case " + xarGoSwitchKeysList(keys, null) + ":\n")
        );
        const bstr = xarGoRenderStmts(body, mode, al_wrap((lvl + 1n)), env, stbl, multiRet, null);
        return xarGoRenderSwitchClauses((al_truthy(isElse) ? null : rem), mode, lvl, env, stbl, (al_truthy(hasDef) ? hasDef : isElse), multiRet, cons(bstr, cons(lbl, acc)));
      }
    }
  }
}

/** Render `(case ...)` as a Go `switch`, binding the key to a local variable first so composite literals cannot collide with `{`. */
export function xarGoRenderCaseStmt(key: unknown, clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, multiRet: unknown): unknown {
  const pad = xarGoIndent(lvl);
  const kstr = xarIndentCont(xarGoRenderExpr(key, env, stbl), pad);
  const [kv, env2] = xarGoEnvAlloc(sym("__xar_case_k"), env);
  return (pad + kv + " := " + kstr + "\n" + pad + "switch " + kv + " {\n" + xarGoRenderSwitchClauses(clauses, mode, lvl, env2, stbl, null, multiRet, null) + pad + "}\n");
}

/**
 * Render `(match ...)` in Go by binding the scrutinee once (widening direct ADT constructor
 * literals to `any` so Go type assertions stay valid), propagating any known local struct type,
 * and emitting the clause `if`/`else if` chain.
 */
export function xarGoRenderMatchStmt(scrut: unknown, clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, multiRet: unknown): unknown {
  const pad = xarGoIndent(lvl);
  const sstr = xarIndentCont(xarGoRenderExpr(scrut, env, stbl), pad);
  const isAdt = xarMatchAdtInP(clauses, env, stbl);
  const isAdtLit = al_or(
    (
      pairp(scrut)
        ? (symbolp(head(scrut)) ? xarAdtCtorHeadP(al_str(head(scrut)), env, stbl) : null)
        : null
    ),
    () => (
      symbolp(scrut)
        ? (
          ((xarEnvRmap(env).get(al_str(scrut)) ?? null) === null)
            ? xarAdtZeroFieldInP(scrut, env, stbl)
            : null
        )
        : null
    )
  );
  const [mv, env2] = xarGoEnvAlloc(sym("__xar_m"), env);
  const slt = ((symbolp(scrut) && (!(stbl === null))) ? (stbl.get(("__go_ltype_" + sstr)) ?? null) : null);
  const stbl2 = (stringp(slt) ? mapPut(stbl, ("__go_ltype_" + mv), slt) : stbl);
  const mstr = xarGoRenderMatchClauses(mv, clauses, mode, lvl, env2, stbl2, true, isAdt, multiRet, null);
  const bindS = ((!(al_truthy(xarStrContainsP(mstr, mv)))) ? (pad + "_ = " + sstr + "\n") : (al_truthy(isAdtLit) ? (pad + "var " + mv + " any = " + sstr + "\n") : (pad + mv + " := " + sstr + "\n")));
  return (bindS + mstr);
}

/** Render `(recv-match ...)` in Go using `alRecv()` or `alRecvTimeout(...)` with timeout and message-matching branches. */
export function xarGoRenderRecvMatchStmt(clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, multiRet: unknown): unknown {
  const [pcls, hasAfter, toE, abody] = xarSplitRecvClauses(clauses, null);
  const pad = xarGoIndent(lvl);
  const isAdt = xarMatchAdtInP(pcls, env, stbl);
  if ((!al_truthy(hasAfter))) {
    const [mv, env2] = xarGoEnvAlloc(sym("__xar_msg"), env);
    return (pad + mv + " := alRecv() // recv-match\n" + (
      (pcls === null)
        ? xarGoEmitPass(mode, lvl, multiRet)
        : xarGoRenderMatchClauses(mv, pcls, mode, lvl, env2, stbl, true, isAdt, multiRet, null)
    ));
  } else {
    const [msgv, env1] = xarGoEnvAlloc(sym("__xar_msg"), env);
    const [mv, env2] = xarGoEnvAlloc(sym("__xar_m"), env1);
    const tstr = xarGoRenderExpr(toE, env, stbl);
    const pad1 = xarGoIndent(al_wrap((lvl + 1n)));
    const astr = xarGoRenderStmts(abody, mode, al_wrap((lvl + 1n)), env1, stbl, multiRet, null);
    const mstr = (
      (pcls === null)
        ? xarGoEmitPass(mode, al_wrap((lvl + 1n)), multiRet)
        : xarGoRenderMatchClauses(
          mv,
          pcls,
          mode,
          al_wrap((lvl + 1n)),
          env2,
          stbl,
          true,
          isAdt,
          multiRet,
          null
        )
    );
    return (pad + msgv + " := alRecvTimeout(" + tstr + ") // recv-match\n" + pad + "if " + msgv + " == nil {\n" + astr + pad + "} else {\n" + ((pcls === null) ? "" : (pad1 + mv + " := alAt(" + msgv + ", 1)\n")) + mstr + pad + "}\n");
  }
}

/**
 * Render a sequence of Alien body forms into Go statements in either `ret` or `void` mode, wrapping
 * non-tail binding blocks in `{ ... }` so sequential `let`/`let*` bindings never redeclare Go locals.
 */
export function xarGoRenderStmts(stmts: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, multiRet: unknown, acc: unknown): unknown {
  if ((!pairp(stmts))) {
    return bytesConcat(reverse(cons(xarGoEmitPass(mode, lvl, multiRet), acc)));
  } else {
    const cur = head(stmts);
    const rem = tail(stmts);
    if (pairp(rem)) {
      const s1 = (
        al_truthy(xarStmtNeedsBlockP(cur, true))
          ? (() => {
            const pad = xarGoIndent(lvl);
            return (pad + "{\n" + xarGoRenderStmts([cur], "void", al_wrap((lvl + 1n)), env, stbl, null, null) + pad + "}\n");
          })()
          : xarGoRenderStmts([cur], "void", lvl, env, stbl, null, null)
      );
      return xarGoRenderStmts(rem, mode, lvl, env, stbl, multiRet, cons(s1, acc));
    } else if ((pairp(cur) && symbolp(head(cur)))) {
      const hn = al_str(head(cur));
      const args = tail(cur);
      if (al_equal(hn, "progn")) {
        if ((args === null)) {
          return bytesConcat(reverse(cons(xarGoEmitPass(mode, lvl, multiRet), acc)));
        } else {
          return xarGoRenderStmts(args, mode, lvl, env, stbl, multiRet, acc);
        }
      } else if (al_equal(hn, "with-arena")) {
        const pad = xarGoIndent(lvl);
        const cbody = ((args === null) ? [null] : args);
        return bytesConcat(reverse(cons((pad + "// with-arena\n" + xarGoRenderStmts(cbody, mode, lvl, env, stbl, multiRet, null)), acc)));
      } else if ((al_truthy(xarStrEq2(hn, "let", "par-let")) && pairp(args))) {
        const bnds = head(args);
        const body = ((tail(args) === null) ? [null] : tail(args));
        const isPar = al_equal(hn, "par-let");
        const pad = xarGoIndent(lvl);
        if ((!al_truthy(xarProperListP(bnds)))) {
          return xarGoRenderStmts(body, mode, lvl, env, stbl, multiRet, acc);
        } else {
          const [pbnds, env2, stbl2] = xarGoLetPrepLoop(bnds, env, env, stbl, null);
          const cmt = (al_truthy(isPar) ? (pad + "// par-let\n") : "");
          const bstr = (cmt + xarGoEmitLetBnds(pbnds, lvl, null));
          return xarGoRenderStmts(body, mode, lvl, env2, stbl2, multiRet, cons(bstr, acc));
        }
      } else if ((al_equal(hn, "let*") && pairp(args))) {
        const bnds = head(args);
        const body = ((tail(args) === null) ? [null] : tail(args));
        if ((!al_truthy(xarProperListP(bnds)))) {
          return xarGoRenderStmts(body, mode, lvl, env, stbl, multiRet, acc);
        } else {
          const [env2, stbl2, bstr] = xarGoLetstarEmitLoop(bnds, lvl, env, stbl, null);
          return xarGoRenderStmts(body, mode, lvl, env2, stbl2, multiRet, cons(bstr, acc));
        }
      } else if ((al_truthy(xarStrEq2(hn, "mv-let", "bind")) && pairp(args) && pairp(tail(args)))) {
        const vars = head(args);
        const prod = head(tail(args));
        const body = ((tail(tail(args)) === null) ? [null] : tail(tail(args)));
        const [env2, bstr] = xarGoEmitMvlet(vars, prod, body, lvl, env, stbl);
        return xarGoRenderStmts(body, mode, lvl, env2, stbl, multiRet, cons(bstr, acc));
      } else if (al_equal(hn, "if")) {
        const n = xarProperListLen(args);
        if ((n < 2n)) {
          return bytesConcat(reverse(cons(xarGoEmitPass(mode, lvl, multiRet), acc)));
        } else {
          const tst = head(args);
          const thn = head(tail(args));
          const els = ((n >= 3n) ? head(tail(tail(args))) : null);
          const s = xarGoRenderIfChain(tst, thn, els, mode, lvl, env, stbl, true, multiRet, null);
          return bytesConcat(reverse(cons(s, acc)));
        }
      } else if (al_equal(hn, "cond")) {
        return bytesConcat(reverse(cons(xarGoRenderCondChain(args, mode, lvl, env, stbl, true, multiRet, null), acc)));
      } else if (al_equal(hn, "->>")) {
        return xarGoRenderStmts([xarDesugarThread(args, env)], mode, lvl, env, stbl, multiRet, acc);
      } else if ((al_equal(hn, "case") && pairp(args))) {
        return bytesConcat(reverse(cons(xarGoRenderCaseStmt(head(args), tail(args), mode, lvl, env, stbl, multiRet), acc)));
      } else if ((al_equal(hn, "match") && pairp(args))) {
        return bytesConcat(reverse(cons(xarGoRenderMatchStmt(head(args), tail(args), mode, lvl, env, stbl, multiRet), acc)));
      } else if ((al_equal(hn, "recv-match") && pairp(args))) {
        return bytesConcat(reverse(cons(xarGoRenderRecvMatchStmt(args, mode, lvl, env, stbl, multiRet), acc)));
      } else if (al_equal(hn, "error")) {
        const pad = xarGoIndent(lvl);
        const vals = xarGoRenderExprList(args, env, stbl, null);
        const argS = al_list_head_or(vals, "\"error\"");
        return bytesConcat(reverse(cons((pad + "panic(" + argS + ")\n"), acc)));
      } else if ((al_equal(hn, "setq") && (xarProperListLen(args) === 2n) && symbolp(head(args)))) {
        const pad = xarGoIndent(lvl);
        const vnm = xarGoEnvLookup(al_str(head(args)), env, stbl);
        const val = xarIndentCont(xarGoRenderExpr(head(tail(args)), env, stbl), pad);
        const asgn = (pad + vnm + " = " + val + "\n");
        const tail_2 = (al_equal(mode, "void") ? "" : (pad + "return " + vnm + "\n"));
        return bytesConcat(reverse(cons((asgn + tail_2), acc)));
      } else if ((al_equal(hn, "while") && pairp(args))) {
        const pad = xarGoIndent(lvl);
        const cstr = xarIndentCont(xarGoRenderCond(head(args), env, stbl), pad);
        const bstr = xarGoRenderStmts(tail(args), "void", al_wrap((lvl + 1n)), env, stbl, null, null);
        const loopS = (pad + "for " + cstr + " {\n" + bstr + pad + "}\n");
        const tail_2 = (al_equal(mode, "void") ? "" : xarGoEmitRetStr("nil", mode, lvl, multiRet));
        return bytesConcat(reverse(cons((loopS + tail_2), acc)));
      } else if (al_equal(hn, "catch-return")) {
        const pad = xarGoIndent(lvl);
        const cbody = ((args === null) ? [null] : args);
        const stblAny = ((stbl === null) ? null : mapPut(stbl, "__go_cur_ret_ty", null));
        const bstr = xarGoRenderStmts(cbody, "ret", al_wrap((lvl + 1n)), env, stblAny, null, null);
        const call = ("alCatchReturn(func() any {\n" + bstr + pad + "})");
        return bytesConcat(reverse(cons(xarGoEmitRetStr(call, mode, lvl, multiRet), acc)));
      } else if (al_equal(hn, "return-val")) {
        const pad = xarGoIndent(lvl);
        const vstr = ((args === null) ? "nil" : xarIndentCont(xarGoRenderExpr(head(args), env, stbl), pad));
        return bytesConcat(reverse(cons((pad + "alReturnVal(" + vstr + ")\n"), acc)));
      } else if (al_equal(hn, "values")) {
        const vals = xarGoRenderExprList(args, env, stbl, null);
        const n = xarProperListLen(vals);
        const pad = xarGoIndent(lvl);
        if (al_equal(mode, "void")) {
          return bytesConcat(reverse(cons((pad + "_ = alValues(" + xarIndentCont(stringJoin(vals, ", "), pad) + ")\n"), acc)));
        } else if ((n === 0n)) {
          return bytesConcat(reverse(cons((pad + "return nil\n"), acc)));
        } else if ((n === 1n)) {
          return bytesConcat(reverse(cons((pad + "return " + xarIndentCont(head(vals), pad) + "\n"), acc)));
        } else if (al_truthy(multiRet)) {
          return bytesConcat(reverse(cons((pad + "return " + xarIndentCont(stringJoin(vals, ", "), pad) + "\n"), acc)));
        } else {
          return bytesConcat(reverse(cons((pad + "return alValues(" + xarIndentCont(stringJoin(vals, ", "), pad) + ")\n"), acc)));
        }
      } else {
        const estr = (al_equal(mode, "void") ? xarGoRenderExpr(cur, env, stbl) : xarGoRenderRetExpr(cur, env, stbl));
        return bytesConcat(reverse(cons(xarGoEmitRetStr(estr, mode, lvl, multiRet), acc)));
      }
    } else {
      const estr = (al_equal(mode, "void") ? xarGoRenderExpr(cur, env, stbl) : xarGoRenderRetExpr(cur, env, stbl));
      return bytesConcat(reverse(cons(xarGoEmitRetStr(estr, mode, lvl, multiRet), acc)));
    }
  }
}

xarCgeMTwin(
  def(
    xarLBindParamsLoop,
    ps(isMacro, env, stbl, accN, accT, accP, accU),
    (() => {
      const kw = xarEnvKw(env);
      if ((ps === null)) {
        return [reverse(accN), reverse(accT), null, reverse(accP), reverse(accU), env];
      } else if ((pairp(ps) && symbolp(head(ps)) && al_equal(stringDowncase(al_str(head(ps))), "&rest"))) {
        if (pairp(tail(ps))) {
          const [sym_2, hasTy, ty, hasPred, pred] = xarSplitTypedParam(head(tail(ps)));
          const [nm, env2] = xarLEnvAllocWild(sym_2, env);
          const tys = (
            al_truthy(hasTy)
              ? xarLRenderType(xarRestElemTy(ty, env, stbl), kw, env, stbl)
              : xarLPick("any", "AlVal")
          );
          const naccP = (al_truthy(hasPred) ? cons(pred, accP) : accP);
          return [reverse(cons(nm, accN)), reverse(cons(tys, accT)), true, reverse(naccP), reverse(accU), env2];
        } else {
          return [reverse(accN), reverse(accT), null, reverse(accP), reverse(accU), env];
        }
      } else if (pairp(ps)) {
        const [sym_2, hasTy, ty, hasPred, pred] = xarSplitTypedParam(head(ps));
        const [nm, env2] = xarLEnvAllocWild(sym_2, env);
        const tys = (
          al_truthy(hasTy)
            ? (xarLPick(xarLRenderType, xarLRenderParamType))(xarLPick(xarT21BorErase(ty), ty), kw, env, stbl)
            : xarLPick("any", "auto")
        );
        const naccP = (al_truthy(hasPred) ? cons(pred, accP) : accP);
        const naccU = (
          (al_truthy(hasTy) && al_truthy(xarTyIsUniqueP(ty)))
            ? cons((nm + ": " + al_str(ty)), accU)
            : accU
        );
        return xarLBindParamsLoop(tail(ps), isMacro, env2, stbl, cons(nm, accN), cons(tys, accT), naccP, naccU);
      } else if (symbolp(ps)) {
        const [nm, env2] = xarLEnvAllocWild(ps, env);
        return [reverse(cons(nm, accN)), reverse(cons(xarLPick("any", "auto"), accT)), isMacro, reverse(accP), reverse(accU), env2];
      } else {
        return [reverse(accN), reverse(accT), null, reverse(accP), reverse(accU), env];
      }
    })()
  )
);

xarCgeMTwin(
  def(
    xarLBindParams,
    params(isMacro, env0, stbl),
    (() => {
      const topUsed = xarEnvUsed(env0);
      const paramEnv0 = xarEnvWithUsed(env0, new Map());
      const [pnames, ptypes, hasRest, preqs, uniqPs, env1Raw] = xarLBindParamsLoop(params, isMacro, paramEnv0, stbl, null, null, null, null);
      const env1 = xarEnvWithUsed(env1Raw, xarMergeUsedLoop(mapKeys(xarEnvUsed(env1Raw)), topUsed));
      return [pnames, ptypes, hasRest, preqs, uniqPs, env1];
    })()
  )
);

/**
 * Record rendered Go parameter types in the function-local symbol table so `match` can recognize
 * concrete 1-variant struct scrutinees.
 */
export function xarGoRecordParamTypes(pnames: unknown, ptypes: unknown, stbl: unknown): unknown {
  if (((pnames === null) || (ptypes === null))) {
    return stbl;
  } else {
    const nm = head(pnames);
    const ty = head(ptypes);
    return xarGoRecordParamTypes(tail(pnames), tail(ptypes), ((stringp(ty) && (!(al_equal(ty, "any")))) ? mapPut(stbl, ("__go_ltype_" + nm), ty) : stbl));
  }
}

/** Format bound parameter names and Go types into a parameter list, emitting `...T` for variadic `&rest` parameters. */
export function xarGoFmtParams(pnames: unknown, ptypes: unknown, hasRest: unknown, acc: unknown): unknown {
  if ((pnames === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const nm = head(pnames);
    const ty = head(ptypes);
    const isLast = al_bool((tail(pnames) === null));
    const entry = ((al_truthy(hasRest) && al_truthy(isLast)) ? (nm + " ..." + ty) : (nm + " " + ty));
    return xarGoFmtParams(tail(pnames), tail(ptypes), hasRest, cons(entry, acc));
  }
}

xarCgeMTwin(
  def(
    xarLRenderContractAsserts,
    exprs(kind, env, stbl, acc),
    (
      (exprs === null)
        ? bytesConcat(reverse(acc))
        : (() => {
          const es = xarLRenderCond(head(exprs), env, stbl);
          const line = (xarLPick("\talAssert(", "  al_assert(") + es + ", \"" + kind + xarLPick("\")\n", "\");\n"));
          return xarLRenderContractAsserts(tail(exprs), kind, env, stbl, cons(line, acc));
        })()
    )
  ),
  def(
    xarLRenderContractComments,
    exprs(kind, env, stbl, acc),
    (
      (exprs === null)
        ? bytesConcat(reverse(acc))
        : (() => {
          const es = (xarLPick(xarSanitizeComment, xarLSanitizeComment))(xarLRenderExpr(head(exprs), env, stbl), null);
          const line = (xarLPick("\t// ", "  // ") + kind + ": " + es + "\n");
          return xarLRenderContractComments(tail(exprs), kind, env, stbl, cons(line, acc));
        })()
    )
  )
);

/** Render a top-level or module `def`/`defun`/`def-`/`defmacro` as a Go `func` (with optional generic type params) or `var` constant. */
export function xarGoRenderDefunEnv(form: unknown, kindTag: unknown, env0: unknown, stbl: unknown): unknown {
  const [_fnSym, fnRaw, tparams0] = xarSplitFnHdr(head(tail(form)));
  const [tparamsAll, evars] = xarPartitionTparams(tparams0);
  const lenvs = xarT12LenTparams(form, tparamsAll);
  const tparams = xarT12StripLenTps(tparamsAll, lenvs, null);
  const params = head(tail(tail(form)));
  const rest = tail(tail(tail(form)));
  const kw = xarEnvKw(env0);
  const cm = xarEnvCurmod(env0);
  const baseFn = xarGoSanitizeIdent(fnRaw, kw);
  const fnName = (
    ((!(cm === null)) && (!(al_truthy(xarGoSoleModP(cm, stbl)))))
      ? xarGoFixHead((xarGoModFlatPfx(cm, kw) + "__" + baseFn), kw)
      : baseFn
  );
  const modCtx = xarEnvToModCtx(env0);
  const [tvars0, tpset0] = xarDisambigTparams(tparams, kw, true);
  const tpset = xarT12TpsetWithLens(tpset0, lenvs);
  const bounds = xarTparamBounds(tparams, xarHdrConstraints(head(tail(form))), null);
  const evset = ((evars === null) ? null : xarTparamStrsToSet(evars, new Map()));
  const stblTp0 = xarStblWithEvset(xarStblWithTpset(stbl, tpset), evset);
  const [tvars, dnames, dtypes, stblTp] = xarT15GoDefunWhere(head(tail(form)), tvars0, tpset, env0, stblTp0);
  const tdecl = xarGoFmtTparamsDecl(tvars, null);
  const reqNote = (
    al_truthy(xarAnyBoundsP(bounds))
      ? ("// requires: " + xarSanitizeComment(xarBoundsNote(tvars0, bounds, stbl, kw, null), null) + " (checked by Alien; Go reaches impls through the trait forwarders)\n")
      : ""
  );
  if ((!((params === null) || pairp(params) || symbolp(params)))) {
    return ("var " + fnName + " = " + xarGoRenderExpr(params, env0, stbl) + "\n\n");
  } else {
    const [hasRet, rawRet, hasCap, capSpec, reqs0, ens0, decs, body] = xarSplitDefunPartsEv(rest, evset);
    const [retTyExpr, hasRpred, rpred] = (
  al_truthy(hasRet)
    ? xarSplitRetRefinementTp(rawRet, stblTp, tpset, modCtx)
    : [null, null, null]
);
    const [pnames0, ptypes0, hasRest, paramReqs, uniqPs, env1Raw] = xarGoBindParams(params, al_equal(kindTag, "macro"), env0, stblTp);
    const pnames = xarAppendFast(dnames, pnames0);
    const ptypes = xarAppendFast(dtypes, ptypes0);
    const env1 = xarT15GoBindDictsEnv(dnames, env1Raw);
    const stblFn0 = xarGoRecordParamTypes(pnames, ptypes, stblTp);
    const stblFn = xarT15GoRecordParamAtys(pnames0, params, stblFn0);
    const reqs = xarAppendFast(paramReqs, reqs0);
    const ens = (al_truthy(hasRpred) ? cons(rpred, ens0) : ens0);
    const inferredMv = (al_truthy(hasRet) ? 0n : xarGoBodyValuesArity(body));
    const multiRet = al_or(
      (al_truthy(hasRet) ? xarGoMultiRetTyP(retTyExpr) : null),
      () => al_bool((inferredMv >= 2n))
    );
    const retAnn = (al_truthy(hasRet) ? xarGoRenderRetTypeTp(retTyExpr, kw, env1, stblFn, tpset) : ((inferredMv >= 2n) ? xarGoAnyTuple(inferredMv, null) : "any"));
    const retMode = ((al_equal(retAnn, "any") || (al_len(retAnn) === 0n)) ? "ret" : "ret-typed");
    const stblBody = (
      (al_equal(retMode, "ret-typed") && (!al_truthy(multiRet)))
        ? mapPut(stblFn, "__go_cur_ret_ty", retAnn)
        : mapPut(stblFn, "__go_cur_ret_ty", null)
    );
    const retSp = ((al_len(retAnn) === 0n) ? "" : (" " + retAnn));
    const uniqAll = (
      (al_truthy(hasRet) && al_truthy(xarTyIsUniqueP(retTyExpr)))
        ? xarAppendFast(uniqPs, [("-> " + al_str(retTyExpr))])
        : uniqPs
    );
    const capS = (al_truthy(hasCap) ? xarFmtCapSpec(capSpec) : ((!(evars === null)) ? stringJoin(evars, " ") : null));
    const kindCmt = (al_equal(kindTag, "local") ? "// local\n" : (al_equal(kindTag, "macro") ? "// macro\n" : ""));
    const capCmt = ((capS === null) ? "" : ("// !caps: " + xarSanitizeComment(capS, null) + "\n"));
    const uniqCmt = (
      (uniqAll === null)
        ? ""
        : ("// !unique: " + xarSanitizeComment(stringJoin(uniqAll, ", "), null) + "\n")
    );
    const borCmt = xarT21BorComment(params, pnames0, "// &borrow: ");
    const decS = xarGoRenderContractComments(decs, "decreases", env1, stblFn, null);
    const reqS = xarGoRenderContractAsserts(reqs, "requires", env1, stblFn, null);
    const pstr = xarGoFmtParams(pnames, ptypes, hasRest, null);
    const bstr = ((ens === null) ? xarGoRenderStmts(body, retMode, 1n, env1, stblBody, multiRet, null) : (al_truthy(multiRet) ? (xarGoRenderContractComments(ens, "ensures", env1, stblFn, null) + xarGoRenderStmts(body, retMode, 1n, env1, stblBody, multiRet, null)) : (() => {
      const [resNm, envEns] = xarGoEnvAlloc(sym("result"), env1);
      const resBind = (
        ((tail(body) === null) && (!al_truthy(xarGoCompoundFormP(head(body)))))
          ? ("\t" + resNm + " := " + xarGoRenderRetExpr(head(body), env1, stblBody) + "\n")
          : ("\t" + resNm + " := func()" + retSp + " {\n" + xarGoRenderStmts(body, retMode, 2n, env1, stblBody, null, null) + "\t}()\n")
      );
      return (resBind + xarGoRenderContractAsserts(ens, "ensures", envEns, stblFn, null) + "\treturn " + resNm + "\n");
    })()));
    return (kindCmt + reqNote + capCmt + uniqCmt + borCmt + "func " + fnName + tdecl + "(" + pstr + ")" + retSp + " {\n" + decS + reqS + bstr + "}\n\n");
  }
}

/** Format Go generic type parameter declarations as `[T any, U any]` when non-empty. */
export function xarGoFmtTparamsDecl(tvars: unknown, acc: unknown): unknown {
  if ((tvars === null)) {
    if ((acc === null)) {
      return "";
    } else {
      return ("[" + stringJoin(reverse(acc), ", ") + "]");
    }
  } else {
    return xarGoFmtTparamsDecl(tail(tvars), cons((head(tvars) + " any"), acc));
  }
}

/**
 * Exported Go name of a trait resolved in `env`, prefixing non-sole inline modules (`M__Ord`)
 * and honoring the declaration's own casing.
 */
export function xarGoTraitNameIn(traw: string, env: unknown, stbl: unknown, kw: unknown): string {
  const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
  const tmod = xarTraitKeyMod(tkey, stbl);
  const tbase = xarTraitKeyBase(tkey, stbl);
  const pbase = xarGoPascalIdent(al_map_get_or(stbl, ("__trait_pascal_" + tkey), tbase), kw);
  if (((!(tmod === null)) && (!(al_truthy(xarGoSoleModP(tmod, stbl)))))) {
    return xarGoFixHead((xarGoModPascalPfx(tmod, kw) + "__" + pbase), kw);
  } else {
    return pbase;
  }
}

/** Format the `name Type` parameters of a Go trait method or generated forwarder. */
export function xarGoSigParams(params: unknown, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: XarStrlist): string {
  if ((!pairp(params))) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const [psym, hasTy, ty] = xarSplitTypedItem(head(params));
    return xarGoSigParams(tail(params), env, stbl, kw, tpset, cons(
      (xarGoSanitizeIdent(al_str(psym), kw) + " " + (al_truthy(hasTy) ? xarGoRenderTypeTp(ty, kw, env, stbl, tpset) : "any")),
      acc
    ));
  }
}

/** Argument list of a generated Go forwarder, the parameter names in declaration order. */
export function xarGoSigArgs(params: unknown, kw: unknown, acc: XarStrlist): string {
  if ((!pairp(params))) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const [psym, _ht, _ty] = xarSplitTypedItem(head(params));
    return xarGoSigArgs(tail(params), kw, cons(xarGoSanitizeIdent(al_str(psym), kw), acc));
  }
}

/** Emit the method set of a Go trait interface. */
export function xarGoTraitMethods(ms: unknown, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: XarStrlist): string {
  if ((ms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const [mraw, params, hasRet, ret] = xarTraitMethodParts(head(ms));
    return xarGoTraitMethods(tail(ms), env, stbl, kw, tpset, cons(
      ("\t" + xarGoSanitizeIdent(mraw, kw) + "(" + xarGoSigParams(params, env, stbl, kw, tpset, null) + ") " + (al_truthy(hasRet) ? xarGoRenderRetTypeTp(ret, kw, env, stbl, tpset) : "any") + "\n"),
      acc
    ));
  }
}

/**
 * Render a Wave-T9C trait as a Go constraint interface embedding its supertraits, plus the defaults
 * struct its impls embed.
 */
export function xarGoRenderTraitEnv(f: unknown, env: unknown, stbl: unknown): unknown {
  if (al_truthy(xarT15TraitP(f))) {
    return (xarT18bTraitEffComment(f, "// ") + xarT15GoRenderTrait(f, env, stbl) + xarT18bGoT15DynIface(f, env, stbl));
  } else if (al_truthy(xarT18bTraitIsDynP(f))) {
    return xarT18bGoDynTrait(f, env, stbl);
  } else {
    const [traw, tyvar] = xarTraitHdr(f);
    const kw = xarEnvKw(env);
    const tname = xarGoTraitNameIn(traw, env, stbl, kw);
    const tv = (al_equal(tyvar, "") ? "" : xarGoPascalIdent(tyvar, kw));
    const tpset = (al_equal(tyvar, "") ? null : mapPut(new Map(), tyvar, tv));
    const stblTp = xarStblWithTpset(stbl, tpset);
    const body = xarGoTraitMethods(xarTraitMethods(f), env, stblTp, kw, tpset, null);
    const sups = xarMapList(
      xarTraitSuperRaws(f),
      ((r) => {
        return ("\t" + xarGoTraitNameIn(r, env, stbl, kw) + (al_equal(tv, "") ? "" : ("[" + tv + "]")) + "\n");
      })
    );
    return ("// " + xarSanitizeComment(xarTraitNote(tname), null) + "\n" + xarT18bTraitEffComment(f, "// ") + "type " + tname + (al_equal(tv, "") ? "" : ("[" + tv + " any]")) + " interface {\n" + bytesConcat(sups) + body + "}\n\n" + xarGoTraitDefaults(f, tname, tv, env, stblTp, kw, tpset));
  }
}

/**
 * Go spelling of the reference a trait's defaults struct makes to one default's shared function,
 * resolved through the scope like any call so a module-homed function gets its flattened name.
 */
export function xarGoDefaultRef(tf: unknown, mlow: string, env: unknown, stbl: unknown, kw: unknown): string {
  return xarGoRenderExpr(xarTraitDefaultRef(tf, mlow), env, stbl);
}

/** Collision-free Go name of the struct carrying a trait's default methods (`OrdDefaults`). */
export function xarGoDefaultsName(tname: string, stbl: unknown): string {
  return xarT11Fresh((tname + "Defaults"), stbl);
}

/**
 * Emit a trait's Go default-method helper: an empty generic struct whose methods forward to the
 * shared default functions, which every impl struct embeds so an omitted method is promoted from it.
 */
export function xarGoTraitDefaults(f: unknown, tname: string, tv: string, env: unknown, stbl: unknown, kw: unknown, tpset: unknown): string {
  const ds = xarFilter(
    xarTraitDefaults(f),
    ((d) => {
      return al_bool((!(al_truthy(xarDefaultMonoP(f, d)))));
    })
  );
  if ((ds === null)) {
    return "";
  } else {
    const [traw, _tyv] = xarTraitHdr(f);
    const dn = xarGoDefaultsName(tname, stbl);
    const recv = (al_equal(tv, "") ? dn : (dn + "[" + tv + "]"));
    const tlow = stringDowncase(traw);
    return ("// " + dn + " supplies " + tname + "'s default methods: an impl struct embeds it and inherits each method it omits.\n" + "type " + dn + (al_equal(tv, "") ? "" : ("[" + tv + " any]")) + " struct{}\n\n" + bytesConcat(
      xarMapList(
        ds,
        ((d) => {
          const [params, hasRet, ret, _body] = xarDefaultParts(d);
          return ("func (" + recv + ") " + xarGoSanitizeIdent(al_str(head(tail(d))), kw) + "(" + xarGoSigParams(params, env, stbl, kw, tpset, null) + ") " + (al_truthy(hasRet) ? xarGoRenderRetTypeTp(ret, kw, env, stbl, tpset) : "any") + " {\n" + "\treturn " + xarGoDefaultRef(f, stringDowncase(al_str(head(tail(d)))), env, stbl, kw) + "(" + xarGoSigArgs(params, kw, null) + ")\n}\n\n");
        })
      )
    ));
  }
}

/**
 * Resolve a per-impl or forwarder function name in Go for module `mod`, applying the flattened
 * inline-module prefix when `mod` is non-nil and not the sole package module.
 */
export function xarGoModFnNameFor(raw: string, mod: unknown, stbl: unknown, kw: unknown): string {
  const base = xarGoSanitizeIdent(raw, kw);
  if (((!(mod === null)) && (!(al_truthy(xarGoSoleModP(mod, stbl)))))) {
    return xarGoFixHead((xarGoModFlatPfx(mod, kw) + "__" + base), kw);
  } else {
    return base;
  }
}

/** Resolve a per-impl function name in Go using the active scope's enclosing module. */
export function xarGoModFnName(raw: string, env: unknown, stbl: unknown, kw: unknown): string {
  return xarGoModFnNameFor(raw, xarEnvCurmod(env), stbl, kw);
}

/**
 * Emit the Go dictionary methods of one impl, each forwarding to the per-impl function that carries
 * the rendered body (instantiated explicitly with a parameterized impl's type parameters).
 */
export function xarGoImplMethods(ds: unknown, recv: string, base: string, env: unknown, stbl: unknown, kw: unknown, acc: XarStrlist): string {
  if ((ds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const d = head(ds);
    const mlow = stringDowncase(xarImplMemberName(d));
    const lb = stringFind(recv, "[", 0n);
    const fn = (xarGoModFnName((base + "-" + mlow), env, stbl, kw) + ((lb < 0n) ? "" : al_sub(recv, lb, al_len(recv))));
    const [params, hasRet, ret] = xarDefSigParts(d);
    return xarGoImplMethods(tail(ds), recv, base, env, stbl, kw, cons(
      ("func (" + recv + ") " + xarGoSanitizeIdent(mlow, kw) + "(" + xarGoSigParams(params, env, stbl, kw, null, null) + ") " + (al_truthy(hasRet) ? xarGoRenderRetType(ret, kw, env, stbl) : "any") + " {\n" + "\treturn " + fn + "(" + xarGoSigArgs(params, kw, null) + ")\n}\n\n"),
      acc
    ));
  }
}

/**
 * Format the `x any, y any` parameter list a Go forwarder declares: one forwarder spans every impl
 * of the method, so its parameters stay dynamically typed and each clause asserts its own types.
 */
export function xarGoAnyParams(params: unknown, kw: unknown, acc: XarStrlist): string {
  if ((!pairp(params))) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const [psym, _ht, _ty] = xarSplitTypedItem(head(params));
    return xarGoAnyParams(tail(params), kw, cons((xarGoSanitizeIdent(al_str(psym), kw) + " any"), acc));
  }
}

/**
 * Format one impl clause's arguments using the forwarder's own parameter names `fnames`, asserting
 * each argument to the type that impl declares so impls with different parameter names stay valid.
 */
export function xarGoAssertArgs(fnames: XarStrlist, params: unknown, env: unknown, stbl: unknown, kw: unknown, acc: XarStrlist): string {
  if (((fnames === null) || (!pairp(params)))) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const [_psym, hasTy, ty] = xarSplitTypedItem(head(params));
    const nm = head(fnames);
    return xarGoAssertArgs(tail(fnames), tail(params), env, stbl, kw, cons((al_truthy(hasTy) ? (nm + ".(" + xarGoRenderType(ty, kw, env, stbl) + ")") : nm), acc));
  }
}

/**
 * Emit one type-asserted `if` clause per impl record in a Go multi-impl forwarder, resolving each
 * impl's helper function and target type in that impl's own module scope, adding a `len(...)` check
 * for a length-indexed vector impl, instantiating a parameterized impl's function at `any` explicitly
 * (Go cannot infer it through a generic interface ADT), and leaving the last impl unguarded.
 */
export function xarGoForwarderClauses(recs: unknown, tkey: string, mlow: string, fnames: XarStrlist, vn: string, env: unknown, stbl: unknown, kw: unknown, acc: XarStrlist): string {
  if ((recs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const rec = head(recs);
    const f = xarImplRecForm(rec);
    const imod = xarImplRecMod(rec);
    const ienv = xarImplRecEnv(rec, env);
    const [_traw, ty] = xarImplHdr(f);
    const last = al_bool((tail(recs) === null));
    const d = head(xarFilter(
      xarImplMembers(f),
      ((m) => {
        return al_equal(stringDowncase(xarImplMemberName(m)), mlow);
      })
    ));
    const cs = xarImplCons(f);
    const fn = (xarGoModFnNameFor((xarImplBaseRawIn(tkey, imod, ty) + "-" + mlow), imod, stbl, kw) + (
      (cs === null)
        ? ""
        : ("[" + stringJoin(
          xarMapList(
            cs,
            ((_c) => {
              return "any";
            })
          ),
          ", "
        ) + "]")
    ));
    const stblA = xarGoAnyTparamsStbl(f, stbl);
    const gty = xarGoRenderType(ty, kw, ienv, stblA);
    const vlen = xarTySizedLen(ty);
    const lchk = ((vlen >= 0n) ? (" && len(" + vn + ".(" + gty + ")) == " + al_str(vlen)) : "");
    const [params, _hr, _rt] = xarDefSigParts(d);
    const pclause = xarT18bGoPstructFwdClause(f, d, tkey, mlow, fnames, vn, last, ienv, stbl, kw);
    const call = (fn + "(" + xarGoAssertArgs(fnames, params, ienv, stblA, kw, null) + ")");
    return xarGoForwarderClauses(tail(recs), tkey, mlow, fnames, vn, env, stbl, kw, cons(
      ((!(pclause === null)) ? pclause : (al_truthy(last) ? ("\treturn " + call + "\n") : ("\tif _, ok := " + vn + ".(" + gty + "); ok" + lchk + " {\n" + "\t\treturn " + call + "\n\t}\n"))),
      acc
    ));
  }
}

/**
 * Symbol table spelling a parameterized impl's type parameters as `any`, the element type a Go
 * forwarder asserts (`x.([]any)`) since a type switch cannot name a generic instantiation.
 */
export function xarGoAnyTparamsStbl(impl: unknown, stbl: unknown): unknown {
  const cs = xarImplCons(impl);
  if ((cs === null)) {
    return stbl;
  } else {
    return xarStblWithTpset(
      stbl,
      xarGoImplTpset(cs, xarMapList(
        cs,
        ((_c) => {
          return "any";
        })
      ), new Map())
    );
  }
}

/**
 * Check whether every impl record in `recs` renders the same Go return type for `mlow`; return that
 * common type, or `"any"` when impls disagree (such as a method returning the trait's type parameter `a`).
 */
export function xarGoCommonRetType(recs: unknown, mlow: string, cur: string, env: unknown, stbl: unknown, kw: unknown): string {
  if ((recs === null)) {
    return cur;
  } else {
    const rec = head(recs);
    const f = xarImplRecForm(rec);
    const ienv = xarImplRecEnv(rec, env);
    const d = head(xarFilter(
      xarImplMembers(f),
      ((m) => {
        return al_equal(stringDowncase(xarImplMemberName(m)), mlow);
      })
    ));
    const [_p, hasRet, ret] = xarDefSigParts(d);
    const rty = (al_truthy(hasRet) ? xarGoRenderRetType(ret, kw, ienv, xarGoAnyTparamsStbl(f, stbl)) : "any");
    if (al_equal(cur, "")) {
      return xarGoCommonRetType(tail(recs), mlow, rty, env, stbl, kw);
    } else if (al_equal(xarStripBlkCmts(cur), xarStripBlkCmts(rty))) {
      return xarGoCommonRetType(tail(recs), mlow, cur, env, stbl, kw);
    } else {
      return "any";
    }
  }
}

/**
 * Emit the Go monomorphic forwarders of a trait: one package-level function per method (prefixed with
 * the trait's declaring module when non-sole), forwarding to the single impl or asserting types across several.
 */
export function xarGoTraitForwarders(mlows: unknown, tkey: string, tf: unknown, recs: unknown, env: unknown, stbl: unknown, kw: unknown, acc: XarStrlist): string {
  if ((mlows === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const mlow = head(mlows);
    const tmod = xarTraitKeyMod(tkey, stbl);
    const defs = xarFilter(
      recs,
      ((r) => {
        return xarImplHasMemberP(xarImplRecForm(r), mlow);
      })
    );
    const skip = (al_bool((defs === null)) || al_bool((!(al_truthy(xarTraitOwnsMethodP(tkey, mlow, stbl))))));
    return xarGoTraitForwarders(tail(mlows), tkey, tf, recs, env, stbl, kw, (
      al_truthy(skip)
        ? acc
        : (() => {
          const r0 = head(defs);
          const f0 = xarImplRecForm(r0);
          const d = head(xarFilter(
            xarImplMembers(f0),
            ((m) => {
              return al_equal(stringDowncase(xarImplMemberName(m)), mlow);
            })
          ));
          const [params, _hasRet, _ret] = xarDefSigParts(d);
          const didx = xarTraitDispatchIdx(mlow, tf);
          const names = xarMapList(
            xarParamSyms(params, null),
            ((ps) => {
              return xarGoSanitizeIdent(al_str(ps), kw);
            })
          );
          const vn = (((didx < 0n) || (didx >= xarProperListLen(names))) ? "" : nth(didx, names));
          const ordered = ((tail(defs) === null) ? defs : (al_equal(vn, "") ? [r0] : defs));
          const retS = xarGoCommonRetType(ordered, mlow, "", env, stbl, kw);
          const fwdNm = xarGoModFnNameFor(mlow, tmod, stbl, kw);
          return cons(
            ("// " + xarSanitizeComment(
              ("Alien resolves trait method " + mlow + " statically; this view forwards to the impls."),
              null
            ) + "\n" + "func " + fwdNm + "(" + xarGoAnyParams(params, kw, null) + ") " + retS + " {\n" + xarGoForwarderClauses(ordered, tkey, mlow, names, vn, env, stbl, kw, null) + "}\n\n"),
            acc
          );
        })()
    ));
  }
}

/**
 * Flatten an impl target type into a Go label resolved in `env`/`stbl`, qualifying non-sole module
 * types (`m-pt` -> `MPt`, `n-pt` -> `NPt`) so Go impl dict types never collide across modules.
 */
export function xarGoImplTyLabel(ty: unknown, env: unknown, stbl: unknown): string {
  if (symbolp(ty)) {
    const raw = al_str(ty);
    if (((env === null) || (stbl === null))) {
      return stringDowncase(raw);
    } else {
      const [tmod, mem] = xarResolveModSym(raw, true, env, stbl);
      if ((tmod === null)) {
        return stringDowncase(raw);
      } else if (al_truthy(xarGoSoleModP(tmod, stbl))) {
        return stringDowncase(mem);
      } else {
        return (xarSlashToDash(tmod) + "-" + stringDowncase(mem));
      }
    }
  } else if ((ty === null)) {
    return "nil";
  } else if (pairp(ty)) {
    return stringJoin(
      xarMapList(
        ty,
        ((x) => {
          return xarGoImplTyLabel(x, env, stbl);
        })
      ),
      "-"
    );
  } else {
    return stringDowncase(al_str(ty));
  }
}

/**
 * Render a Wave-T9C impl in Go: the per-impl functions, a dictionary type (generic for a parameterized
 * impl, embedding supertrait impls and inherited defaults) carrying the trait methods and prefixed by
 * the trait's and target type's modules when non-sole, a compile-time conformance check (concrete
 * impls of declared traits), and the monomorphic forwarders.
 */
export function xarGoRenderImplEnv(f: unknown, env: unknown, stbl: unknown): unknown {
  if (al_truthy(xarT15ImplP(f, env, stbl))) {
    return (xarT15GoRenderImpl(f, env, stbl) + xarT18bGoDynImplExtra(f, env, stbl));
  } else {
    const [traw, ty] = xarImplHdr(f);
    const kw = xarEnvKw(env);
    const cm = xarEnvCurmod(env);
    const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
    const tname = xarGoTraitNameIn(traw, env, stbl, kw);
    const base = xarImplBaseRawIn(tkey, cm, ty);
    const cs = xarImplCons(f);
    const tvars = xarMapList(
      cs,
      ((c) => {
        return xarGoPascalIdent(stringDowncase(al_str(head(c))), kw);
      })
    );
    const tpset = xarGoImplTpset(cs, tvars, new Map());
    const stblIp = ((cs === null) ? stbl : xarStblWithTpset(stbl, tpset));
    const recv0 = xarGoImplRecvIn(f, env, stbl, kw);
    const recv = ((tvars === null) ? recv0 : (recv0 + "[" + stringJoin(tvars, ", ") + "]"));
    const ds = xarFilter(
      xarImplMembers(f),
      ((d) => {
        return (
          (!(al_truthy(xarImplMemberStubP(f, d))))
            ? true
            : xarStrInListP(stringDowncase(xarImplMemberName(d)), xarImplMonoStubLows(f))
        );
      })
    );
    const bodies = xarGoRenderImplBodies(xarImplRenamedMembersIn(f, tkey, cm), env, stbl, null);
    const tf = xarTraitFormOf(tkey, stbl);
    const isDyn = ((!(tf === null)) ? xarT18bTraitIsDynP(tf) : null);
    const recs = xarTraitImplRecs(tkey, stbl);
    const gen = (
      (tf === null)
        ? null
        : (() => {
          const [_tr, tyv] = xarTraitHdr(tf);
          return al_bool((!(al_equal(tyv, ""))));
        })()
    );
    const tystr = xarGoRenderType(ty, kw, env, stblIp);
    const embeds = ((tf === null) ? null : xarGoImplEmbeds(f, tf, ty, tystr, gen, tpset, env, stbl, kw));
    const conf = (
      ((tf === null) || (!(cs === null)) || al_truthy(isDyn))
        ? ""
        : ("var _ " + tname + (al_truthy(gen) ? ("[" + tystr + "]") : "") + " = " + recv0 + "{}\n\n")
    );
    const dynExtra = (al_truthy(isDyn) ? xarT18bGoDynImplExtra(f, env, stbl) : "");
    const pstructExtra = xarT18bGoPstructMethods(f, tkey, base, tvars, stblIp, env, stbl, kw);
    const fwd = (
      al_truthy(xarImplIsLastRecP(f, cm, recs))
        ? xarGoTraitForwarders(xarTraitMethodLows(tf, xarTraitImpls(tkey, stbl)), tkey, tf, recs, env, stbl, kw, null)
        : ""
    );
    return (bodies + pstructExtra + "// " + xarSanitizeComment(("Alien impl (" + tname + " " + xarTyExprLabel(ty) + ")"), null) + "\n" + (
      al_truthy(isDyn)
        ? ""
        : ("type " + recv0 + (
          (tvars === null)
            ? ""
            : ("[" + stringJoin(
              xarMapList(
                tvars,
                ((v) => {
                  return (v + " any");
                })
              ),
              ", "
            ) + "]")
        ) + (
          (embeds === null)
            ? " struct{}\n\n"
            : (" struct {\n" + bytesConcat(
              xarMapList(
                embeds,
                ((e) => {
                  return ("\t" + e + "\n");
                })
              )
            ) + "}\n\n")
        ) + xarGoImplMethods(ds, recv, base, env, stblIp, kw, null))
    ) + conf + dynExtra + fwd);
  }
}

/** Map each lowercased parameterized-impl type parameter to its Go name. */
// local
function xarGoImplTpset(cs: unknown, tvars: unknown, m: unknown): unknown {
  if (((cs === null) || (tvars === null))) {
    return m;
  } else {
    return xarGoImplTpset(tail(cs), tail(tvars), mapPut(m, stringDowncase(al_str(head(head(cs)))), head(tvars)));
  }
}

/**
 * Fields a Go impl struct embeds: the same type's impl structs of every supertrait (so the struct
 * satisfies the embedded interfaces) and the trait's defaults struct when the impl inherits a default.
 */
export function xarGoImplEmbeds(f: unknown, tf: unknown, ty: unknown, tystr: string, gen: unknown, tpset: unknown, env: unknown, stbl: unknown, kw: unknown): unknown {
  const lab = xarTyExprLabel(ty);
  const supRecs = xarGoSuperImplRecs(xarTraitSuperRaws(tf), lab, env, stbl, null);
  const supFields = xarMapList(
    supRecs,
    ((r) => {
      const i = xarImplRecForm(r);
      const ienv = xarImplRecEnv(r, env);
      const cs = xarImplCons(i);
      return (xarGoImplRecvIn(i, ienv, stbl, kw) + (
        (cs === null)
          ? ""
          : ("[" + stringJoin(
            xarMapList(
              cs,
              ((c) => {
                const v = stringDowncase(al_str(head(c)));
                return al_map_get_or(tpset, v, xarGoPascalIdent(v, kw));
              })
            ),
            ", "
          ) + "]")
      ));
    })
  );
  const dflt = (
    (xarProperListLen(xarImplDefaultStubLows(f)) === xarProperListLen(xarImplMonoStubLows(f)))
      ? null
      : (() => {
        const [traw, _tv] = xarTraitHdr(tf);
        return [(xarGoDefaultsName(xarGoTraitNameIn(traw, env, stbl, kw), stbl) + (al_truthy(gen) ? ("[" + tystr + "]") : ""))];
      })()
  );
  return xarAppendFast(supFields, dflt);
}

/**
 * For each supertrait, the impl record of it for the same type (matched by type label) resolved in
 * `env`, when one exists, so a module-scoped supertrait's impl is found under its canonical key.
 */
// local
function xarGoSuperImplRecs(raws: unknown, lab: string, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((raws === null)) {
    return reverse(acc);
  } else {
    const hit = head(xarFilter(
      xarTraitImplRecs(xarResolveTraitKeyEnv(head(raws), env, stbl), stbl),
      ((r) => {
        const [_t, ity] = xarImplHdr(xarImplRecForm(r));
        return al_equal(xarTyExprLabel(ity), lab);
      })
    ));
    return xarGoSuperImplRecs(tail(raws), lab, env, stbl, ((hit === null) ? acc : cons(hit, acc)));
  }
}

/**
 * Collision-free Go name of an impl's dictionary struct resolved in `env` (`OrdI64`, `M__OrdPt`),
 * qualifying a non-sole module's trait and target type so dict types never collide across modules.
 */
export function xarGoImplRecvIn(impl: unknown, env: unknown, stbl: unknown, kw: unknown): string {
  const [traw, ty] = xarImplHdr(impl);
  return xarT11Fresh(
    xarGoFixHead(
      (xarGoTraitNameIn(traw, env, stbl, kw) + xarGoPascalIdent(xarGoImplTyLabel(ty, env, stbl), kw)),
      kw
    ),
    stbl
  );
}

/** Render the per-impl member functions of an impl with the ordinary Go function renderer. */
export function xarGoRenderImplBodies(ds: unknown, env: unknown, stbl: unknown, acc: XarStrlist): string {
  if ((ds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarGoRenderImplBodies(tail(ds), env, stbl, cons(xarGoRenderDefunEnv(head(ds), "pub", env, stbl), acc));
  }
}

/** Format Go generic type argument applications as `[T, U]` when non-empty. */
export function xarGoFmtTparamsUse(tvars: unknown): unknown {
  if ((tvars === null)) {
    return "";
  } else {
    return ("[" + stringJoin(tvars, ", ") + "]");
  }
}

/** Prepare deduplicated exported Go field names, constructor param names, and field types, adding `*` on direct self-recursive fields. */
export function xarGoPrepStructFields(fields: unknown, env: unknown, stbl: unknown, kw: unknown, slow: unknown, tpset: unknown, accFn: unknown, accPn: unknown, accT: unknown, seenF: unknown): unknown {
  if ((!pairp(fields))) {
    return [reverse(accFn), reverse(accPn), reverse(accT)];
  } else {
    const [fsym, hasTy, ty] = xarSplitTypedItem(head(fields));
    const fbase = xarGoFieldName(al_str(fsym), kw);
    const fnm = (seenF.has(fbase) ? xarMangleFresh(fbase, 2n, seenF, seenF) : fbase);
    const pnm = xarGoSanitizeIdent(al_str(fsym), kw);
    const fty0 = (al_truthy(hasTy) ? xarGoRenderTypeTp(ty, kw, env, stbl, tpset) : "any");
    const isSelf = (
      al_truthy(hasTy)
        ? (
          al_bool((!(slow === null))) &&
          (
            (symbolp(ty) && al_equal(stringDowncase(al_str(ty)), slow)) ||
            (pairp(ty) && (symbolp(head(ty)) && al_equal(stringDowncase(al_str(head(ty))), slow)))
          )
        )
        : null
    );
    const fty = (al_truthy(isSelf) ? ("*" + fty0) : fty0);
    return xarGoPrepStructFields(tail(fields), env, stbl, kw, slow, tpset, cons(fnm, accFn), cons(pnm, accPn), cons(fty, accT), mapPut(seenF, fnm, true));
  }
}

/** Format Go struct field declarations as tab-indented `Field Type` lines. */
export function xarGoStructFieldLines(fnames: unknown, ftypes: unknown, acc: unknown): unknown {
  if ((fnames === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarGoStructFieldLines(tail(fnames), tail(ftypes), cons(("\t" + head(fnames) + " " + head(ftypes) + "\n"), acc));
  }
}

xarCgeMTwin(
  def(
    xarLCtorParams,
    pnames(ftypes, acc),
    (
      (pnames === null)
        ? stringJoin(reverse(acc), ", ")
        : xarLCtorParams(
          tail(pnames),
          tail(ftypes),
          cons(xarLPick((head(pnames) + " " + head(ftypes)), (head(ftypes) + " " + head(pnames))), acc)
        )
    )
  )
);

/** Render `(struct ...)` / `(defstruct ...)` as a Go `type ... struct` declaration plus a `make*` constructor unless user-defined. */
export function xarGoRenderDefstructEnv(form: unknown, env: unknown, stbl: unknown): unknown {
  const [_ssym, snameRaw, tparams] = xarSplitTypeHdr(head(tail(form)));
  const kw = xarEnvKw(env);
  const cm = xarEnvCurmod(env);
  const slow = stringDowncase(snameRaw);
  const cname = xarGoLookupPascal(snameRaw, env, stbl, kw);
  const [tvars, tpset] = xarDisambigTparams(tparams, kw, true);
  const tdecl = xarGoFmtTparamsDecl(tvars, null);
  const tuse = xarGoFmtTparamsUse(tvars);
  const stblTp = xarStblWithHdrParams(stbl, tpset, tparams);
  const fields = xarStructFieldsCtx(form, stblTp, ((tpset === null) ? new Map() : tpset), xarEnvToModCtx(env));
  const [fnames, pnames, ftypes] = xarGoPrepStructFields(fields, env, stblTp, kw, slow, tpset, null, null, null, new Map());
  const tdef = (
    (fnames === null)
      ? ("type " + cname + tdecl + " struct{}\n\n")
      : ("type " + cname + tdecl + " struct {\n" + xarGoStructFieldLines(fnames, ftypes, null) + "}\n\n")
  );
  const makeRaw = ("make-" + snameRaw);
  const userHasMake = al_bool((!((xarEnvRmap(env).get(makeRaw) ?? null) === null)));
  const makeBase = xarGoSanitizeIdent(makeRaw, kw);
  const makeFn = (
    ((!(cm === null)) && (!(al_truthy(xarGoSoleModP(cm, stbl)))))
      ? xarGoFixHead((xarGoModFlatPfx(cm, kw) + "__" + makeBase), kw)
      : makeBase
  );
  const ctor = (
    al_truthy(userHasMake)
      ? ""
      : ("func " + makeFn + tdecl + "(" + xarGoCtorParams(pnames, ftypes, null) + ") " + cname + tuse + " {\n" + "\treturn " + cname + tuse + "{" + xarFmtRustClosureParams(fnames, pnames, null) + "}\n" + "}\n\n")
  );
  return (tdef + ctor);
}

/**
 * Render each `(data ...)` ADT variant as a Go struct type, omitting the marker method for 1-variant
 * same-name ADTs and disambiguating any colliding variant struct name in multi-variant ADTs.
 */
export function xarGoRenderDataVariants(variants: unknown, env: unknown, tname: unknown, tvars: unknown, tpset: unknown, stbl: unknown, kw: unknown, omitIface: unknown, acc: unknown): unknown {
  if ((variants === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const v = head(variants);
    const vraw = (pairp(v) ? al_str(head(v)) : al_str(v));
    const vname0 = xarGoLookupPascal(vraw, env, stbl, kw);
    const vname = (((!al_truthy(omitIface)) && al_equal(vname0, tname)) ? (vname0 + "Variant") : vname0);
    const fields = (pairp(v) ? tail(v) : null);
    const tdecl = xarGoFmtTparamsDecl(tvars, null);
    const tuse = xarGoFmtTparamsUse(tvars);
    const marker = ("is" + tname + "()");
    const [fnames, _pnames, ftypes] = xarGoPrepStructFields(fields, env, stbl, kw, null, tpset, null, null, null, new Map());
    const mdef = (al_truthy(omitIface) ? "" : ("func (" + vname + tuse + ") " + marker + " {}\n\n"));
    const vdef = (
      (fnames === null)
        ? ("type " + vname + tdecl + " struct{}\n\n" + mdef)
        : ("type " + vname + tdecl + " struct {\n" + xarGoStructFieldLines(fnames, ftypes, null) + "}\n\n" + mdef)
    );
    return xarGoRenderDataVariants(tail(variants), env, tname, tvars, tpset, stbl, kw, omitIface, cons(vdef, acc));
  }
}

/**
 * Render an algebraic `(data ...)` type as a Go sealed marker interface followed by concrete variant
 * struct types, or directly as a concrete struct when a single variant shares the ADT's exact name.
 */
export function xarGoRenderDataEnv(form: unknown, env: unknown, stbl: unknown): unknown {
  const [_tsym, tnameRaw, tparams] = xarSplitTypeHdr(head(tail(form)));
  const kw = xarEnvKw(env);
  const tname = xarGoLookupPascal(tnameRaw, env, stbl, kw);
  const [tvars, tpset] = xarDisambigTparams(tparams, kw, true);
  const stblTp = xarStblWithHdrParams(stbl, tpset, tparams);
  const tdecl = xarGoFmtTparamsDecl(tvars, null);
  const vs = tail(tail(form));
  const singleSame = (
    pairp(vs)
      ? (
        (tail(vs) === null)
          ? (() => {
            const v0 = head(vs);
            const vraw = (pairp(v0) ? al_str(head(v0)) : al_str(v0));
            return al_equal(xarGoLookupPascal(vraw, env, stbl, kw), tname);
          })()
          : null
      )
      : null
  );
  const iface = (
    al_truthy(singleSame)
      ? ""
      : ("type " + tname + tdecl + " interface {\n\tis" + tname + "()\n}\n\n")
  );
  const vdefs = xarGoRenderDataVariants(vs, env, tname, tvars, tpset, stblTp, kw, singleSame, null);
  return (iface + vdefs);
}

/** Render a `(type Alias Target)` or generic `(type (Alias tp1 ...) Target)` declaration as a Go type alias. */
export function xarGoRenderTypeAliasEnv(form: unknown, env: unknown, stbl: unknown): unknown {
  const [_tsym, tnameRaw, tparams] = xarSplitTypeHdr(head(tail(form)));
  const kw = xarEnvKw(env);
  const cname = xarGoLookupPascal(tnameRaw, env, stbl, kw);
  const [tvars, tpset] = xarDisambigTparams(tparams, kw, true);
  const tdecl = xarGoFmtTparamsDecl(tvars, null);
  const stblTp = xarStblWithHdrParams(stbl, tpset, tparams);
  const rhs = xarGoRenderTypeTp(head(tail(tail(form))), kw, env, stblTp, tpset);
  return ("type " + cname + tdecl + " = " + rhs + "\n\n");
}

/** Render external `(import ...)` forms as Go comments while eliding imports of inline modules defined in the same file. */
export function xarGoRenderImport(args: unknown, stbl: unknown): unknown {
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
      return ("// import " + xarSanitizeComment((mraw + ap + op), null) + "\n\n");
    }
  }
}

/** Render a `(module ...)` block in Go by seeding a module-scoped environment and emitting its comment header and flattened body. */
export function xarGoRenderModuleEnv(form: unknown, env: unknown, stbl: unknown, annotate: unknown, docmap: unknown, docPfx: unknown): unknown {
  const mname = al_str(head(tail(form)));
  const mlow = stringDowncase(mname);
  const body = tail(tail(form));
  const menv0 = xarEnvWithMod(xarEnvWithUsed(xarGoEnvEmpty(stbl), xarEnvUsed(env)), mlow, new Map(), new Map());
  const menv = xarGoEnvSeedTopDefs(body, menv0, stbl);
  const bstr = xarGoRenderTopLoop(body, stbl, annotate, menv, docmap, docPfx, 0n, null);
  return ("// module " + xarSanitizeComment(mname, null) + "\n\n" + bstr);
}

/** Dispatch a top-level or module form to its Go renderer, wrapping bare expressions in `func init()` blocks. */
export function xarGoRenderTopForm(f: unknown, env: unknown, stbl: unknown, annotate: unknown, docmap: unknown, docPfx: unknown, idx: unknown): unknown {
  if ((pairp(f) && symbolp(head(f)))) {
    const hn = al_str(head(f));
    const flen = xarProperListLen(f);
    if (((flen >= 3n) &&
      (((al_equal(hn, "defun") ||
            al_equal(hn, "defun-local") ||
            al_equal(hn, "def") ||
            al_equal(hn, "def-")) &&
          al_truthy(xarFnHdrP(head(tail(f))))) ||
        (al_equal(hn, "defmacro") && symbolp(head(tail(f))))))) {
      const ktag = (al_truthy(xarStrEq2(hn, "defun-local", "def-")) ? "local" : (al_equal(hn, "defmacro") ? "macro" : "pub"));
      return xarGoRenderDefunEnv(f, ktag, env, stbl);
    } else if ((al_truthy(xarStrEq2(hn, "defstruct", "struct")) &&
      (flen >= 2n) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      return xarGoRenderDefstructEnv(f, env, stbl);
    } else if ((al_equal(hn, "data") &&
      (flen >= 2n) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      return xarGoRenderDataEnv(f, env, stbl);
    } else if (((al_equal(hn, "type") || al_equal(hn, "newtype")) &&
      (flen >= 3n) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      if (al_equal(hn, "newtype")) {
        return xarT21aRenderGoDecl(f, env, stbl);
      } else {
        return xarGoRenderTypeAliasEnv(f, env, stbl);
      }
    } else if ((al_equal(hn, "defvar") && (flen >= 2n) && symbolp(head(tail(f))))) {
      const vnm = xarGoSanitizeIdent(al_str(head(tail(f))), xarEnvKw(env));
      const vval = ((flen >= 3n) ? xarGoRenderExpr(head(tail(tail(f))), env, stbl) : "nil");
      return ("var " + vnm + " = " + vval + "\n\n");
    } else if (al_equal(hn, "export")) {
      return ("// export: " + xarSanitizeComment(stringJoin(xarExportNames(tail(f), null), ", "), null) + "\n\n");
    } else if (al_equal(hn, "extern-c")) {
      return xarRenderExternC(f, env, "go");
    } else if (al_equal(hn, "export-c")) {
      return xarRenderExportC(f, env, "go");
    } else if (al_equal(hn, "import")) {
      return xarGoRenderImport(tail(f), stbl);
    } else if ((al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))) {
      const cpfx = (al_equal(docPfx, "t:") ? ("m:" + al_str(idx) + ":") : "");
      return xarGoRenderModuleEnv(f, env, stbl, annotate, docmap, cpfx);
    } else if (al_truthy(xarTraitFormP(f))) {
      return xarGoRenderTraitEnv(f, env, stbl);
    } else if (al_truthy(xarImplFormP(f))) {
      return xarGoRenderImplEnv(f, env, stbl);
    } else {
      return ("func init() {\n" + xarGoRenderStmts([f], "void", 1n, env, stbl, null, null) + "}\n\n");
    }
  } else {
    return ("func init() {\n" + xarGoRenderStmts([f], "void", 1n, env, stbl, null, null) + "}\n\n");
  }
}

/** Walk top-level or module forms in order, applying imports to the scope and prepending positional docblocks and optional `--annotate` lines. */
export function xarGoRenderTopLoop(forms: unknown, stbl: unknown, annotate: unknown, env: unknown, docmap: unknown, docPfx: unknown, idx: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const f = head(forms);
    const isImp = (pairp(f) && (symbolp(head(f)) && al_equal(al_str(head(f)), "import")));
    const env2 = (al_truthy(isImp) ? xarGoEnvApplyImport(env, f, stbl) : env);
    const code = xarGoRenderTopForm(f, env, stbl, annotate, docmap, docPfx, idx);
    if ((al_truthy(isImp) && (al_len(code) === 0n))) {
      return xarGoRenderTopLoop(tail(forms), stbl, annotate, env2, docmap, docPfx, al_wrap((idx + 1n)), acc);
    } else {
      const ann = (al_truthy(annotate) ? xarAnnotateLine(f, "go") : "");
      const doc = xarRenderDocblockFor(f, docmap, docPfx, idx, "go");
      return xarGoRenderTopLoop(tail(forms), stbl, annotate, env2, docmap, docPfx, al_wrap((idx + 1n)), cons(code, cons(doc, cons(ann, acc))));
    }
  }
}

/**
 * ---- Selective Zero-Import Go Prelude ----
 * Emit Go value types, truthiness, equality and fixnum helpers.
 */
// local
function xarGoPreludeValues(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "AlSym"("alSym")("type AlSym string\n\n"),
    "AlPid"("type AlPid[M any] any\n\n"),
    ("AlPair"("alCons", "alHead", "alTail", "alIsPair"))("type AlPair struct {\n\tHead any\n\tTail any\n}\n\n"),
    "alSym"("func alSym(s string) AlSym { return AlSym(s) }\n"),
    "alTruthy"("func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, \"\", [] are true)\n"),
    "alAnd"("func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }\n"),
    "alOr"("func alOr(a any, b func() any) any { if alTruthy(a) { return a }; return b() }\n"),
    "alEq"(
      "func alEq(a, b any) (eq bool) {\n",
      "\tswitch a.(type) {\n",
      "\tcase []any, map[any]any:\n",
      "\t\treturn false\n",
      "\t}\n",
      "\tdefer func() {\n",
      "\t\tif recover() != nil {\n",
      "\t\t\teq = false\n",
      "\t\t}\n",
      "\t}()\n",
      "\treturn a == b\n",
      "}\n"
    ),
    "alEqual"(
      "func alEqual(a, b any) bool { // structural equality\n",
      "\tswitch x := a.(type) {\n",
      "\tcase []any:\n",
      "\t\ty, ok := b.([]any)\n",
      "\t\tif !ok || len(x) != len(y) {\n",
      "\t\t\treturn false\n",
      "\t\t}\n",
      "\t\tfor i := range x {\n",
      "\t\t\tif !alEqual(x[i], y[i]) {\n",
      "\t\t\t\treturn false\n",
      "\t\t\t}\n",
      "\t\t}\n",
      "\t\treturn true\n",
      "\tcase map[any]any:\n",
      "\t\ty, ok := b.(map[any]any)\n",
      "\t\tif !ok || len(x) != len(y) {\n",
      "\t\t\treturn false\n",
      "\t\t}\n",
      "\t\tfor k, v := range x {\n",
      "\t\t\tyv, exists := y[k]\n",
      "\t\t\tif !exists || !alEqual(v, yv) {\n",
      "\t\t\t\treturn false\n",
      "\t\t\t}\n",
      "\t\t}\n",
      "\t\treturn true\n",
      "\tcase AlPair:\n",
      "\t\ty, ok := b.(AlPair)\n",
      "\t\treturn ok && alEqual(x.Head, y.Head) && alEqual(x.Tail, y.Tail)\n",
      "\tdefault:\n",
      "\t\treturn alEq(a, b)\n",
      "\t}\n",
      "}\n"
    ),
    "alDiv"("func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored\n"),
    "alMod"("func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored\n"),
    "alWrap"("func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap\n"),
    "alShl"("func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }\n"),
    "alShr"("func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }\n")
  );
}

/** Emit indexing and vector construction before vector operations. */
// local
function xarGoPreludeVectorAccess(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "alAt"(
      "func alAt(v any, i int64) any {\n",
      "\tswitch x := v.(type) {\n",
      "\tcase string:\n",
      "\t\tif i < 0 { i += int64(len(x)) }\n",
      "\t\treturn int64(x[i])\n",
      "\tcase []any:\n",
      "\t\tif i < 0 { i += int64(len(x)) }\n",
      "\t\treturn x[i]\n",
      "\tcase []float64:\n",
      "\t\tif i < 0 { i += int64(len(x)) }\n",
      "\t\treturn x[i]\n",
      "\tcase []int64:\n",
      "\t\tif i < 0 { i += int64(len(x)) }\n",
      "\t\treturn x[i]\n",
      "\tcase []float32:\n",
      "\t\tif i < 0 { i += int64(len(x)) }\n",
      "\t\treturn float64(x[i])\n",
      "\tcase []int32:\n",
      "\t\tif i < 0 { i += int64(len(x)) }\n",
      "\t\treturn int64(x[i])\n",
      "\tcase []uint8:\n",
      "\t\tif i < 0 { i += int64(len(x)) }\n",
      "\t\treturn int64(x[i])\n",
      "\tdefault:\n",
      "\t\treturn nil\n",
      "\t}\n",
      "}\n"
    ),
    "alVecRef"("func alVecRef(v any, i int64) any { return alAt(v, i) }\n"),
    "alVecFromList"(
      "func alVecFromList(xs any) []any {\n",
      "\tif s, ok := xs.([]any); ok {\n",
      "\t\tout := make([]any, len(s))\n",
      "\t\tcopy(out, s)\n",
      "\t\treturn out\n",
      "\t}\n",
      "\tvar out []any\n",
      "\tfor p, ok := xs.(AlPair); ok; p, ok = xs.(AlPair) {\n",
      "\t\tout = append(out, p.Head)\n",
      "\t\txs = p.Tail\n",
      "\t}\n",
      "\treturn out\n",
      "}\n"
    )
  );
}

/** Emit vector reduction, safe lookup, length and slicing helpers. */
// local
function xarGoPreludeVectorOps(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "alVecSum"(
      "func alVecSum(v any) any {\n",
      "\tswitch xs := v.(type) {\n",
      "\tcase []float64:\n",
      "\t\tvar s float64\n",
      "\t\tfor _, x := range xs {\n",
      "\t\t\ts += x\n",
      "\t\t}\n",
      "\t\treturn s\n",
      "\tcase []float32:\n",
      "\t\tvar s float64\n",
      "\t\tfor _, x := range xs {\n",
      "\t\t\ts += float64(x)\n",
      "\t\t}\n",
      "\t\treturn s\n",
      "\tcase []int64:\n",
      "\t\tvar s int64\n",
      "\t\tfor _, x := range xs {\n",
      "\t\t\ts += x\n",
      "\t\t}\n",
      "\t\treturn s\n",
      "\tcase []int32:\n",
      "\t\tvar s int64\n",
      "\t\tfor _, x := range xs {\n",
      "\t\t\ts += int64(x)\n",
      "\t\t}\n",
      "\t\treturn s\n",
      "\tcase []uint8:\n",
      "\t\tvar s int64\n",
      "\t\tfor _, x := range xs {\n",
      "\t\t\ts += int64(x)\n",
      "\t\t}\n",
      "\t\treturn s\n",
      "\tcase []any:\n",
      "\t\tvar sf float64\n",
      "\t\tvar si int64\n",
      "\t\tisF := false\n",
      "\t\tfor _, e := range xs {\n",
      "\t\t\tswitch n := e.(type) {\n",
      "\t\t\tcase float64:\n",
      "\t\t\t\tif !isF {\n",
      "\t\t\t\t\tsf = float64(si)\n",
      "\t\t\t\t\tisF = true\n",
      "\t\t\t\t}\n",
      "\t\t\t\tsf += n\n",
      "\t\t\tcase int64:\n",
      "\t\t\t\tif isF {\n",
      "\t\t\t\t\tsf += float64(n)\n",
      "\t\t\t\t} else {\n",
      "\t\t\t\t\tsi += n\n",
      "\t\t\t\t}\n",
      "\t\t\tcase int:\n",
      "\t\t\t\tif isF {\n",
      "\t\t\t\t\tsf += float64(n)\n",
      "\t\t\t\t} else {\n",
      "\t\t\t\t\tsi += int64(n)\n",
      "\t\t\t\t}\n",
      "\t\t\t}\n",
      "\t\t}\n",
      "\t\tif isF {\n",
      "\t\t\treturn sf\n",
      "\t\t}\n",
      "\t\treturn si\n",
      "\tdefault:\n",
      "\t\treturn int64(0)\n",
      "\t}\n",
      "}\n"
    ),
    "alVecGetOr"(
      "func alVecGetOr(v any, i any, d any) any {\n",
      "\txs, ok := v.([]any)\n",
      "\tif !ok {\n",
      "\t\tpanic(\"vec-get-or: expected vec\")\n",
      "\t}\n",
      "\tvar idx int64\n",
      "\tswitch iv := i.(type) {\n",
      "\tcase int64:\n",
      "\t\tidx = iv\n",
      "\tcase int:\n",
      "\t\tidx = int64(iv)\n",
      "\tdefault:\n",
      "\t\tpanic(\"vec-get-or: expected integer index\")\n",
      "\t}\n",
      "\tif idx < 0 {\n",
      "\t\tidx += int64(len(xs))\n",
      "\t}\n",
      "\tif idx < 0 || idx >= int64(len(xs)) {\n",
      "\t\treturn d\n",
      "\t}\n",
      "\treturn xs[idx]\n",
      "}\n"
    ),
    "alLen"(
      "func alLen(v any) int64 {\n",
      "\tswitch x := v.(type) {\n",
      "\tcase string:\n",
      "\t\treturn int64(len(x))\n",
      "\tcase []any:\n",
      "\t\treturn int64(len(x))\n",
      "\tcase []float64:\n",
      "\t\treturn int64(len(x))\n",
      "\tcase []int64:\n",
      "\t\treturn int64(len(x))\n",
      "\tcase []float32:\n",
      "\t\treturn int64(len(x))\n",
      "\tcase []int32:\n",
      "\t\treturn int64(len(x))\n",
      "\tcase []uint8:\n",
      "\t\treturn int64(len(x))\n",
      "\tcase map[any]any:\n",
      "\t\treturn int64(len(x))\n",
      "\tcase AlPair:\n",
      "\t\tvar n int64\n",
      "\t\tcur := v\n",
      "\t\tfor p, ok := cur.(AlPair); ok; p, ok = cur.(AlPair) {\n",
      "\t\t\tn++\n",
      "\t\t\tcur = p.Tail\n",
      "\t\t}\n",
      "\t\tif s, ok := cur.([]any); ok {\n",
      "\t\t\tn += int64(len(s))\n",
      "\t\t}\n",
      "\t\treturn n\n",
      "\tdefault:\n",
      "\t\treturn 0\n",
      "\t}\n",
      "}\n"
    ),
    "alSub"(
      "func alSub(s any, i, j int64) any {\n",
      "\tswitch x := s.(type) {\n",
      "\tcase string:\n",
      "\t\treturn x[i:j]\n",
      "\tcase []any:\n",
      "\t\treturn x[i:j]\n",
      "\tdefault:\n",
      "\t\treturn nil\n",
      "\t}\n",
      "}\n"
    )
  );
}

/** Emit conversions, list/map operations and control helpers. */
// local
function xarGoPreludeRuntime(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "alInt"(
      "func alInt(x any) int64 {\n",
      "\tswitch v := x.(type) {\n",
      "\tcase int64:\n",
      "\t\treturn v\n",
      "\tcase int:\n",
      "\t\treturn int64(v)\n",
      "\tcase float64:\n",
      "\t\treturn int64(v)\n",
      "\tcase string:\n",
      "\t\tvar n int64\n",
      "\t\tneg := false\n",
      "\t\ti := 0\n",
      "\t\tif i < len(v) && v[i] == '-' { neg = true; i++ }\n",
      "\t\tfor ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }\n",
      "\t\tif neg { return -n }\n",
      "\t\treturn n\n",
      "\tdefault:\n",
      "\t\treturn 0\n",
      "\t}\n",
      "}\n"
    ),
    "alStr"(
      "func alStr(x any) string {\n",
      "\tswitch v := x.(type) {\n",
      "\tcase string:\n",
      "\t\treturn v\n",
      "\tcase int64:\n",
      "\t\tif v == 0 { return \"0\" }\n",
      "\t\tneg := v < 0\n",
      "\t\tvar u uint64\n",
      "\t\tif neg { u = uint64(-v) } else { u = uint64(v) }\n",
      "\t\tvar buf [20]byte\n",
      "\t\ti := len(buf)\n",
      "\t\tfor u > 0 { i--; buf[i] = byte('0' + u%10); u /= 10 }\n",
      "\t\tif neg { i--; buf[i] = '-' }\n",
      "\t\treturn string(buf[i:])\n",
      "\tcase int:\n",
      "\t\treturn alStr(int64(v))\n",
      "\tcase bool:\n",
      "\t\tif v { return \"t\" }\n",
      "\t\treturn \"nil\"\n",
      "\tcase nil:\n",
      "\t\treturn \"nil\"\n",
      "\tdefault:\n",
      "\t\treturn \"\"\n",
      "\t}\n",
      "}\n"
    ),
    "alCat"("func alCat(parts ...any) string { out := \"\"; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }\n"),
    "alCons"("func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }\n"),
    "alHead"("func alHead(x any) any { return x.(AlPair).Head }\n"),
    "alListHeadOr"(
      "func alListHeadOr(xs any, d any) any {\n",
      "\tif xs == nil {\n",
      "\t\treturn d\n",
      "\t}\n",
      "\tswitch v := xs.(type) {\n",
      "\tcase AlPair:\n",
      "\t\treturn v.Head\n",
      "\tcase []any:\n",
      "\t\tif len(v) == 0 {\n",
      "\t\t\treturn d\n",
      "\t\t}\n",
      "\t\treturn v[0]\n",
      "\tdefault:\n",
      "\t\tpanic(\"list-head-or: expected list\")\n",
      "\t}\n",
      "}\n"
    ),
    "alTail"("func alTail(x any) any { return x.(AlPair).Tail }\n"),
    "alIsPair"("func alIsPair(x any) bool { _, ok := x.(AlPair); return ok }\n"),
    "alIsVec"("func alIsVec(x any) bool { _, ok := x.([]any); return ok }\n"),
    "alList"("func alList(xs ...any) []any { return xs }\n"),
    "alGet"("func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic(\"get: expected map[any]any\") }\n"),
    "alMapGetOr"(
      "func alMapGetOr(m any, k any, d any) any {\n",
      "\tmp, ok := m.(map[any]any)\n",
      "\tif !ok {\n",
      "\t\tpanic(\"map-get-or: expected map\")\n",
      "\t}\n",
      "\tif v, found := mp[k]; found {\n",
      "\t\treturn v\n",
      "\t}\n",
      "\treturn d\n",
      "}\n"
    ),
    "alMapFold"(
      "func alMapFold[A any, K comparable, V any](fn func(A, K, V) A, init A, m map[K]V) A {\n",
      "\tacc := init\n",
      "\tfor k, v := range m {\n",
      "\t\tacc = fn(acc, k, v)\n",
      "\t}\n",
      "\treturn acc\n",
      "}\n"
    ),
    "alPut"(
      "func alPut(m any, k, v any) any {\n",
      "\tif mp, ok := m.(map[any]any); ok {\n",
      "\t\tout := make(map[any]any, len(mp)+1)\n",
      "\t\tfor mk, mv := range mp { out[mk] = mv }\n",
      "\t\tout[k] = v\n",
      "\t\treturn out\n",
      "\t}\n",
      "\treturn m\n",
      "}\n"
    ),
    "alHas"("func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic(\"map-has: expected map\") }\n"),
    "alDel"(
      "func alDel(m any, k any) map[any]any {\n",
      "\tmp, ok := m.(map[any]any)\n",
      "\tif !ok { panic(\"map-del: expected map\") }\n",
      "\tout := make(map[any]any, len(mp))\n",
      "\tfor mk, mv := range mp { if mk != k { out[mk] = mv } }\n",
      "\treturn out\n",
      "}\n"
    ),
    "alApply"("func alApply(fn any, args any) any { _ = args; return fn }\n"),
    "alAssert"("func alAssert(ok bool, kind string) { if !ok { panic(kind + \" contract failed\") } }\n"),
    "alBigInt"("func alBigInt(s string) any { panic(\"Alien integer literal \" + s + \" exceeds the Go view's 64-bit range\") }\n"),
    "alNaN"("func alNaN() float64 { var z float64; return z / z }\n"),
    "alInf"("func alInf(sign float64) float64 { var z float64; return sign / z }\n"),
    "alNegZero"("func alNegZero() float64 { var z float64; return -z }\n"),
    "alCatchReturn"(
      "func alCatchReturn(fn func() any) (res any) {\n",
      "\tdefer func() {\n",
      "\t\tif r := recover(); r != nil {\n",
      "\t\t\tres = r\n",
      "\t\t}\n",
      "\t}()\n",
      "\treturn fn()\n",
      "}\n"
    ),
    "alReturnVal"("func alReturnVal(v any) any { panic(v) }\n"),
    "alFuture"("func alFuture(fn func() any) chan any { ch := make(chan any, 1); go func() { ch <- fn() }(); return ch }\n"),
    "alForce"("func alForce(ch chan any) any { return <-ch }\n"),
    "alRecv"("func alRecv() any { return nil }\n"),
    "alRecvTimeout"("func alRecvTimeout(ms int64) any { _ = ms; return nil }\n"),
    "alQuasiquote"("func alQuasiquote(x any) any { return x }\n"),
    "alUnquote"("func alUnquote(x any) any { return x }\n"),
    "alUnquoteSplice"("func alUnquoteSplice(x any) any { return x }\n"),
    "alValues"("func alValues(xs ...any) []any { return xs }\n")
  );
}

/** Emit selected Go helpers in declaration dependency order. */
export function xarGoPreludeCode(used: unknown): unknown {
  return (xarGoPreludeValues(used) + xarGoPreludeVectorAccess(used) + xarGoPreludeVectorOps(used) + xarGoPreludeRuntime(used) + xarGoFpxPrelude(used) + xarT15GoPreludeNarrow(used));
}

/** Emit native binary64 FMA, exact binary32 FMA via round-to-odd, and binary16 bit converters. */
// local
function xarGoFpxPrelude(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "alF64Fma"("func alF64Fma(a, b, c float64) float64 { return alMath.FMA(a, b, c) }\n"),
    "alF64Floor"("func alF64Floor(x float64) float64 { return alMath.Floor(x) }\n"),
    "alF64Ceil"("func alF64Ceil(x float64) float64 { return alMath.Ceil(x) }\n"),
    "alF64Trunc"("func alF64Trunc(x float64) float64 { return alMath.Trunc(x) }\n"),
    "alF32Fma"(
      "func alF32Fma(a, b, c float64) float64 {\n",
      "\ta, b, c = float64(float32(a)), float64(float32(b)), float64(float32(c))\n",
      "\tp := a * b // The binary32 product is exact in binary64.\n",
      "\tif alMath.Abs(p) < alMath.Abs(c) { p, c = c, p }\n",
      "\ts := p + c\n",
      "\tif alMath.IsInf(s, 0) || alMath.IsNaN(s) { return s }\n",
      "\terr := c - (s - p) // FastTwoSum residual.\n",
      "\tif err != 0 && alMath.Float64bits(s)&1 == 0 { s = alMath.Nextafter(s, alMath.Copysign(alMath.Inf(1), err)) }\n",
      "\treturn float64(float32(s)) // Round-to-odd above prevents double rounding.\n}\n"
    ),
    "alF16Widen"(
      "func alF16Widen(h int64) float64 {\n",
      "\tsign, exp, frac := (uint64(h)&0x8000)<<48, (uint64(h)>>10)&31, uint64(h)&1023\n",
      "\tif exp == 0 { return alMath.Float64frombits(sign | alMath.Float64bits(float64(frac) * 0x1p-24)) }\n",
      "\tif exp == 31 {\n",
      "\t\texp = 2047\n",
      "\t\tif frac != 0 { frac |= 512 } // Quiet, preserving sign and payload.\n",
      "\t} else { exp += 1008 }\n",
      "\treturn alMath.Float64frombits(sign | exp<<52 | frac<<42)\n}\n"
    ),
    "alF16Narrow"(
      "func alF16Narrow(x float64) int64 {\n",
      "\tbits := alMath.Float32bits(float32(x))\n",
      "\tsign, exp, frac := (bits>>16)&0x8000, (bits>>23)&255, bits&0x7fffff\n",
      "\tif exp == 255 && frac != 0 { return 0x7e00 }\n",
      "\tif exp >= 143 { return int64(sign | 0x7c00) }\n",
      "\tif exp < 102 { return int64(sign) }\n",
      "\tvar base, shift, mant uint32 = 0, 126 - exp, frac | 0x800000\n",
      "\tif exp >= 113 { base, shift, mant = (exp-112)<<10, 13, frac }\n",
      "\t// Add half minus one, plus the retained bit for ties-to-even.\n",
      "\trounded := (mant + ((1<<(shift-1))-1) + ((mant>>shift)&1)) >> shift\n",
      "\treturn int64(sign | (base + rounded))\n}\n"
    )
  );
}

/** Scan rendered Go body text for referenced helpers and types before emitting the selective prelude. */
export function xarGoRenderPrelude(body: unknown): unknown {
  const names = xarHelpersUsedLoop(xarGoHelperNames(), body, null);
  const u0 = xarListToSet(names);
  const u0b = (al_truthy(xarStrContainsP(body, "alNarrow[")) ? mapPut(u0, "alNarrow", true) : u0);
  const u1 = ((u0b.has("alAnd") || u0b.has("alOr")) ? mapPut(u0b, "alTruthy", true) : u0b);
  const u2 = (u1.has("alVecRef") ? mapPut(u1, "alAt", true) : u1);
  const u2b = (u2.has("alEqual") ? mapPut(u2, "alEq", true) : u2);
  const u3 = (al_truthy(xarStrContainsP(body, "AlSym")) ? mapPut(u2b, "AlSym", true) : u2b);
  const u4 = (al_truthy(xarStrContainsP(body, "AlPid")) ? mapPut(u3, "AlPid", true) : u3);
  const u5 = (
    (al_truthy(xarStrContainsP(body, "AlPair")) ||
      u4.has("alListHeadOr") ||
      u4.has("alVecFromList") ||
      u4.has("alLen") ||
      u4.has("alEqual"))
      ? mapPut(u4, "AlPair", true)
      : u4
  );
  const t21 = xarT21GoPrelude(body);
  if (((al_len(mapKeys(u5)) === 0n) && (al_len(t21) === 0n))) {
    return "";
  } else {
    return ("// Alien semantics helpers used below\n" + xarGoPreludeCode(u5) + t21 + "\n");
  }
}

/** Emit the Go view summary header comment, optional effect list, and `package <name>` declaration. */
export function xarGoRenderBanner(stats: unknown, pkgName: unknown): unknown {
  const df = al_at(stats, 0n);
  const st = al_at(stats, 1n);
  const ef = al_at(stats, 2n);
  const head_2 = ("// [Alien pure view (go) | " + al_str(df) + " fns, " + al_str(st) + " structs | " + al_str(ef) + " effectful]\n");
  const eff = xarFormatEffects(stats);
  const effLine = ((eff === null) ? "" : ("// effects: " + eff + "\n"));
  return (head_2 + effLine + "package " + pkgName + "\n\n");
}

/** Extract raw parameter type annotations (or nil for untyped params) from a Go function parameter list. */
export function xarGoExtractParamTys(ps: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else if ((symbolp(head(ps)) && al_equal(stringDowncase(al_str(head(ps))), "&rest"))) {
    if (pairp(tail(ps))) {
      const [_sym, hasTy, ty, _hp, _pred] = xarSplitTypedParam(head(tail(ps)));
      return reverse(cons((al_truthy(hasTy) ? xarRestElemTy(ty, null, stbl) : null), acc));
    } else {
      return reverse(acc);
    }
  } else {
    const [_sym, hasTy, ty, _hp, _pred] = xarSplitTypedParam(head(ps));
    return xarGoExtractParamTys(tail(ps), stbl, cons((al_truthy(hasTy) ? ty : null), acc));
  }
}

/**
 * Record Go generic-ADT parent links and colliding multi-variant `<Name>Variant` renames for every
 * variant of a `(data ...)` declaration in `stbl`.
 */
export function xarGoPrescanDataVariants(vs: unknown, modPfx: unknown, tlow: unknown, tname: unknown, isMulti: unknown, isGen: unknown, menv: unknown, kw: unknown, stbl: unknown): unknown {
  if ((!pairp(vs))) {
    return stbl;
  } else {
    const v = head(vs);
    const vraw = (pairp(v) ? al_str(head(v)) : al_str(v));
    const vlow = stringDowncase(vraw);
    const vkey = ((modPfx === null) ? vlow : (modPfx + "/" + vlow));
    const vname = xarGoLookupPascal(vraw, menv, stbl, kw);
    const same = (al_equal(tlow, vlow) || al_equal(tname, vname));
    const s1 = ((al_truthy(same) && (!al_truthy(isMulti))) ? mapPut(stbl, ("__go_single___adt_" + vkey), true) : ((al_truthy(same) && al_truthy(isMulti)) ? mapPut(stbl, ("__go_vrename___adt_" + vkey), (vname + "Variant")) : stbl));
    const s2 = (al_truthy(isGen) ? mapPut(s1, ("__go_vgeneric___adt_" + vkey), tname) : s1);
    return xarGoPrescanDataVariants(tail(vs), modPfx, tlow, tname, isMulti, isGen, menv, kw, s2);
  }
}

/**
 * Prescan Go single-variant and multi-variant same-name ADTs, generic ADT variant links, and function
 * parameter type lists into `stbl` so constructors and matches emit `go vet`-clean Go code.
 */
export function xarGoPrescanExtras(forms: unknown, modPfx: unknown, kw: unknown, stbl: unknown): unknown {
  if ((forms === null)) {
    return stbl;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarGoPrescanExtras(rem, modPfx, kw, stbl);
    } else {
      const hn = al_str(head(f));
      const flen = xarProperListLen(f);
      if ((al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))) {
        const mpfx = stringDowncase(al_str(head(tail(f))));
        const s1 = xarGoPrescanExtras(tail(tail(f)), mpfx, kw, stbl);
        return xarGoPrescanExtras(rem, modPfx, kw, s1);
      } else if ((al_equal(hn, "data") &&
        (flen >= 3n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const [_tsym, traw, tps] = xarSplitTypeHdr(head(tail(f)));
        const vs = tail(tail(f));
        const tlow = stringDowncase(traw);
        const menv = xarEnvWithMod(xarGoEnvEmpty(stbl), modPfx, new Map(), new Map());
        const tname = xarGoLookupPascal(traw, menv, stbl, kw);
        const isMulti = (pairp(vs) && pairp(tail(vs)));
        const isGen = al_bool((!(tps === null)));
        const s1 = xarGoPrescanDataVariants(vs, modPfx, tlow, tname, isMulti, isGen, menv, kw, stbl);
        return xarGoPrescanExtras(rem, modPfx, kw, s1);
      } else if (((flen >= 3n) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        al_truthy(xarFnHdrP(head(tail(f)))))) {
        const [_fsym, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
        const params = head(tail(tail(f)));
        const ptys = (pairp(params) ? xarGoExtractParamTys(params, stbl, null) : null);
        const flow = stringDowncase(fraw);
        const fkey = ((modPfx === null) ? flow : (modPfx + "/" + flow));
        const wcs = xarT15Where(head(tail(f)));
        const s0 = ((ptys === null) ? stbl : mapPut(stbl, ("__go_fn_ptys_" + fkey), ptys));
        const s1 = ((wcs === null) ? s0 : mapPut(s0, ("__go_fn_where_" + fkey), wcs));
        return xarGoPrescanExtras(rem, modPfx, kw, s1);
      } else {
        return xarGoPrescanExtras(rem, modPfx, kw, stbl);
      }
    }
  }
}

/**
 * Full Go rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling, sole-module package
 * detection, selective prelude, the checked exact-numeric preamble, and UTF-8 sanitization.
 */
export function xarRenderGoProgramFull(forms0: unknown, annotate: unknown, cases: unknown, docs: unknown): unknown {
  const r = (() => {
    const [forms, info] = xarT11Prepare(forms0, "go");
    const stats = xarPrescanWithCases(forms, cases);
    const kw = xarGoBuildMangle(forms, al_at(stats, 7n));
    const soleMod = xarGoDetectSoleMod(forms);
    const pkgName = xarGoPkgName(soleMod, kw);
    const stbl0 = xarT11Stbl(xarFixPascalCollisions(mapPut(al_at(stats, 7n), "__kw_go", kw)), info, "go");
    const stbl1 = ((soleMod === null) ? stbl0 : mapPut(stbl0, "__go_sole_mod", soleMod));
    const stbl = xarGoPrescanExtras(forms, null, kw, stbl1);
    const banner = xarGoRenderBanner(stats, pkgName);
    const env0 = xarGoEnvSeedTopDefs(forms, xarGoEnvEmpty(stbl), stbl);
    const body = xarGoRenderTopLoop(forms, stbl, annotate, env0, docs, "t:", 0n, null);
    const prelude = xarGoRenderPrelude(body);
    const numpre = xarT11NumPrelude("go", stbl);
    const out = xarGoFixUtf8(
      (
        (al_len(body) === 0n)
          ? banner
          : (banner + (al_truthy(xarStrContainsP(prelude, "alMath.")) ? "import alMath \"math\"\n\n" : "") + prelude + numpre + body)
      )
    );
    return [out, al_at(stats, 0n), al_at(stats, 1n), al_at(stats, 2n), xarCountLines(out)];
  })();
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n), al_at(r, 4n)];
}

/** Render an Alien file to Go using raw source text to preserve declaration casing and `;;` docblocks. */
export function xarRenderGoProgramSrc(src: unknown, forms: unknown, annotate: unknown): unknown {
  return xarRenderGoProgramFull(forms, annotate, xarScanDeclCases(src), xarScanDocblocks(src));
}

