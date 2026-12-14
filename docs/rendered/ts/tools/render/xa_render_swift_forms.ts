// [Alien pure view (ts) | 89 fns, 0 structs | 0 effectful]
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

/** Emit a rendered Swift expression as a `return` statement in return mode or a bare statement in void mode (eliding bare `nil`). */
// local
function xarSwEmitRetStr(s: string, mode: string, lvl: bigint): string {
  const pad = xarSwIndent(lvl);
  const s2 = xarIndentCont(s, pad);
  if ((al_equal(mode, "void") && al_equal(s, "nil"))) {
    return "";
  } else if (al_equal(mode, "void")) {
    return (pad + s2 + "\n");
  } else {
    return (pad + "return " + s2 + "\n");
  }
}

/** Ensure a Swift `case:` / `default:` arm body contains at least one executable statement (emitting `break` if empty). */
// local
function xarSwNonemptyCaseBody(bstr: string, lvl: bigint): string {
  if ((al_len(bstr) === 0n)) {
    return (xarSwIndent(lvl) + "break\n");
  } else {
    return bstr;
  }
}

/** Emit a fallback statement for empty return-mode blocks (`return nil` or `fatalError`), or empty in void mode. */
// local
function xarSwEmitPass(mode: string, lvl: bigint): string {
  if (al_equal(mode, "void")) {
    return "";
  } else if (al_equal(mode, "ret-typed")) {
    return (xarSwIndent(lvl) + "fatalError(\"non-exhaustive\")\n");
  } else {
    return (xarSwIndent(lvl) + "return nil\n");
  }
}

/** Format a single Swift local `let` or mutable `var` binding line, using `_ =` for wildcards and optional `: Type`. */
// local
function xarSwEmitLetLine(nm: string, rstr: string, tyS: unknown, isMut: boolean, isU: boolean, pad: string): string {
  const r2 = xarIndentCont(rstr, pad);
  const kw = (al_truthy(isMut) ? "var " : "let ");
  const ucmt = (al_truthy(isU) ? " // !unique" : "");
  if (al_equal(nm, "_")) {
    return (pad + "_ = " + r2 + ucmt + "\n");
  } else if ((!(tyS === null))) {
    return (pad + kw + nm + ": " + tyS + " = " + r2 + ucmt + "\n");
  } else {
    return (pad + kw + nm + " = " + r2 + ucmt + "\n");
  }
}

/** Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Swift names. */
// local
function xarSwLetPrepLoop(bnds: unknown, body: unknown, outerEnv: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [reverse(acc), env, stbl];
  } else {
    const b = head(bnds);
    const lhs = (pairp(b) ? head(b) : b);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const rstr = xarSwRenderExpr(rhs, outerEnv, stbl);
    const [sym_2, hasTy, ty] = xarSplitLetLhs(lhs);
    const [nm, env2] = xarSwEnvAllocWild(sym_2, env);
    const tyS = (al_truthy(hasTy) ? xarSwRenderType(ty, xarEnvKw(env), outerEnv, stbl) : null);
    const isMut = xarSkSymMutP(sym_2, body, "__sw_muts", stbl);
    const isU = (al_truthy(hasTy) ? xarTyIsUniqueP(ty) : null);
    const stbl2 = xarT15SkBindVarTy(stbl, sym_2, hasTy, ty, rhs);
    return xarSwLetPrepLoop(tail(bnds), body, outerEnv, env2, stbl2, cons([nm, rstr, tyS, isMut, isU], acc));
  }
}

/** Emit prepared Swift `let`/`var` declarations at the requested indentation level. */
// local
function xarSwEmitLetBnds(pbnds: unknown, lvl: bigint, acc: unknown): string {
  if ((pbnds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const b = head(pbnds);
    const line = xarSwEmitLetLine(al_at(b, 0n), al_at(b, 1n), al_at(b, 2n), al_at(b, 3n), al_at(b, 4n), xarSwIndent(lvl));
    return xarSwEmitLetBnds(tail(pbnds), lvl, cons(line, acc));
  }
}

/** Emit sequential `let*` bindings in Swift, extending scope after each binding. */
// local
function xarSwLetstarEmitLoop(bnds: unknown, body: unknown, lvl: bigint, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [env, stbl, bytesConcat(reverse(acc))];
  } else {
    const b = head(bnds);
    const lhs = (pairp(b) ? head(b) : b);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const rstr = xarSwRenderExpr(rhs, env, stbl);
    const [sym_2, hasTy, ty] = xarSplitLetLhs(lhs);
    const tyS = (al_truthy(hasTy) ? xarSwRenderType(ty, xarEnvKw(env), env, stbl) : null);
    const isMut = xarSkSymMutP(sym_2, cons(tail(bnds), body), "__sw_muts", stbl);
    const isU = (al_truthy(hasTy) ? xarTyIsUniqueP(ty) : null);
    const stbl2 = xarT15SkBindVarTy(stbl, sym_2, hasTy, ty, rhs);
    const [nm, env2] = xarSwEnvAllocWild(sym_2, env);
    const line = xarSwEmitLetLine(nm, rstr, tyS, isMut, isU, xarSwIndent(lvl));
    return xarSwLetstarEmitLoop(tail(bnds), body, lvl, env2, stbl2, cons(line, acc));
  }
}

/** Check whether any `mv-let`/`bind` target symbol is mutated by `setq` inside `body`. */
// local
function xarSwMvletAnyMutP(vars: unknown, body: unknown, stbl: unknown): boolean {
  if ((vars === null)) {
    return null;
  } else {
    const [sym_2, _ht, _ty] = xarSplitLetLhs(head(vars));
    if (al_truthy(xarSkSymMutP(sym_2, body, "__sw_muts", stbl))) {
      return true;
    } else {
      return xarSwMvletAnyMutP(tail(vars), body, stbl);
    }
  }
}

/** Allocate Swift local variable names for `mv-let`/`bind` tuple destructuring. */
// local
function xarSwMvletBindLoop(vars: unknown, env: unknown, acc: unknown): unknown {
  if ((vars === null)) {
    return [reverse(acc), env];
  } else {
    const [sym_2, _ht, _ty] = xarSplitLetLhs(head(vars));
    const [nm, env2] = xarSwEnvAllocWild(sym_2, env);
    return xarSwMvletBindLoop(tail(vars), env2, cons(nm, acc));
  }
}

/** Emit a Swift tuple destructuring `let (a, b) = ...` (or `var` when mutated) for `mv-let`/`bind`. */
// local
function xarSwEmitMvlet(vars: unknown, prod: unknown, body: unknown, lvl: bigint, env: unknown, stbl: unknown): unknown {
  const pad = xarSwIndent(lvl);
  if (((vars === null) || (!al_truthy(xarProperListP(vars))))) {
    return [env, xarSwEmitRetStr(xarSwRenderExpr(prod, env, stbl), "void", lvl)];
  } else {
    const [nms, env2] = xarSwMvletBindLoop(vars, env, null);
    const rhs = xarIndentCont(xarSwRenderExpr(prod, env, stbl), pad);
    const kw = (al_truthy(xarSwMvletAnyMutP(vars, body, stbl)) ? "var " : "let ");
    const lhs = ((tail(nms) === null) ? head(nms) : ("(" + stringJoin(nms, ", ") + ")"));
    return [env2, (pad + kw + lhs + " = " + rhs + "\n")];
  }
}

/** Tail-recursively render arbitrarily deep nested Swift `if`/`cond` statements in O(1) stack and O(N) time. */
// local
function xarSwIfcondLoop(work: unknown, mode: string, env: unknown, stbl: unknown, acc: unknown): string {
  if ((work === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const fr = head(work);
    const rem = tail(work);
    const tag = al_at(fr, 0n);
    if (al_eq(tag, sym("raw"))) {
      return xarSwIfcondLoop(rem, mode, env, stbl, cons(al_at(fr, 1n), acc));
    } else if (al_eq(tag, sym("stmts"))) {
      return xarSwIfcondLoop(rem, mode, env, stbl, cons(xarSwRenderStmts(al_at(fr, 1n), mode, al_at(fr, 2n), env, stbl, null), acc));
    } else if (al_eq(tag, sym("stmt"))) {
      const e = al_at(fr, 1n);
      const lvl = al_at(fr, 2n);
      const ip = xarIfParts(e);
      if ((!(ip === null))) {
        return xarSwIfcondLoop(cons([sym("if-chain"), al_at(ip, 0n), al_at(ip, 1n), al_at(ip, 2n), lvl, true], rem), mode, env, stbl, acc);
      } else if ((pairp(e) && symbolp(head(e)) && al_eq(head(e), sym("cond")))) {
        return xarSwIfcondLoop(cons([sym("cond-chain"), tail(e), lvl, true], rem), mode, env, stbl, acc);
      } else {
        return xarSwIfcondLoop(rem, mode, env, stbl, cons(xarSwRenderStmts([e], mode, lvl, env, stbl, null), acc));
      }
    } else if (al_eq(tag, sym("if-chain"))) {
      const tst = al_at(fr, 1n);
      const thn = al_at(fr, 2n);
      const els = al_at(fr, 3n);
      const lvl = al_at(fr, 4n);
      const isFirst = al_at(fr, 5n);
      const pad = xarSwIndent(lvl);
      const cstr = xarIndentCont(xarSwRenderCond(tst, env, stbl), pad);
      const hdr = (pad + (al_truthy(isFirst) ? "if " : "} else if ") + cstr + " {\n");
      const eip = xarIfParts(els);
      const after = ((!(eip === null)) ? cons([sym("if-chain"), al_at(eip, 0n), al_at(eip, 1n), al_at(eip, 2n), lvl, null], rem) : (((els === null) && al_equal(mode, "void")) ? cons([sym("raw"), (pad + "}\n")], rem) : cons(
        [sym("raw"), (pad + "} else {\n")],
        cons([sym("stmt"), els, al_wrap((lvl + 1n))], cons([sym("raw"), (pad + "}\n")], rem))
      )));
      return xarSwIfcondLoop(cons([sym("stmt"), thn, al_wrap((lvl + 1n))], after), mode, env, stbl, cons(hdr, acc));
    } else {
      const clauses = al_at(fr, 1n);
      const lvl = al_at(fr, 2n);
      const isFirst = al_at(fr, 3n);
      if ((!pairp(clauses))) {
        const tail_2 = ((!(al_equal(mode, "void"))) ? (() => {
          const pad = xarSwIndent(lvl);
          if (al_truthy(isFirst)) {
            return xarSwEmitPass(mode, lvl);
          } else {
            return (pad + "} else {\n" + xarSwEmitPass(mode, al_wrap((lvl + 1n))) + pad + "}\n");
          }
        })() : (al_truthy(isFirst) ? "" : (xarSwIndent(lvl) + "}\n")));
        return xarSwIfcondLoop(rem, mode, env, stbl, ((al_len(tail_2) === 0n) ? acc : cons(tail_2, acc)));
      } else {
        const cl = head(clauses);
        const crem = tail(clauses);
        if ((!pairp(cl))) {
          return xarSwIfcondLoop(cons([sym("cond-chain"), crem, lvl, isFirst], rem), mode, env, stbl, acc);
        } else {
          const tst = head(cl);
          const body = ((tail(cl) === null) ? [tst] : tail(cl));
          const isElse = (
            (al_eq(tst, true) && al_bool(((xarEnvRmap(env).get("t") ?? null) === null))) ||
            (pairp(tst) && (al_eq(head(tst), sym("quote")) && al_eq(head(tail(tst)), true)))
          );
          const pad = xarSwIndent(lvl);
          if (al_truthy(isElse)) {
            if (al_truthy(isFirst)) {
              return xarSwIfcondLoop(xarIfcondPushBody(body, lvl, rem), mode, env, stbl, acc);
            } else {
              return xarSwIfcondLoop(xarIfcondPushBody(body, al_wrap((lvl + 1n)), cons([sym("raw"), (pad + "}\n")], rem)), mode, env, stbl, cons((pad + "} else {\n"), acc));
            }
          } else {
            const cstr = xarIndentCont(xarSwRenderCond(tst, env, stbl), pad);
            const hdr = (pad + (al_truthy(isFirst) ? "if " : "} else if ") + cstr + " {\n");
            return xarSwIfcondLoop(xarIfcondPushBody(body, al_wrap((lvl + 1n)), cons([sym("cond-chain"), crem, lvl, null], rem)), mode, env, stbl, cons(hdr, acc));
          }
        }
      }
    }
  }
}

/** Render nested `(if ...)` trees as flat Swift `if` / `else if` / `else` chains. */
// local
function xarSwRenderIfChain(tst: unknown, thn: unknown, els: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown, isFirst: boolean, acc: unknown): string {
  return xarSwIfcondLoop([[sym("if-chain"), tst, thn, els, lvl, isFirst]], mode, env, stbl, acc);
}

/** Render `(cond ...)` clauses as Swift `if` / `else if` / `else` statements. */
// local
function xarSwRenderCondChain(clauses: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown, isFirst: boolean, acc: unknown): string {
  return xarSwIfcondLoop([[sym("cond-chain"), clauses, lvl, isFirst]], mode, env, stbl, acc);
}

/** Render a list of `(case ...)` datum keys as comma-separated Swift `case` literals. */
// local
function xarSwCaseKeysList(ks: unknown, acc: unknown): string {
  if ((!pairp(ks))) {
    return stringJoin(reverse(acc), ", ");
  } else {
    return xarSwCaseKeysList(tail(ks), cons(xarSwRenderQuote(head(ks)), acc));
  }
}

/** Emit Swift `switch` `case`/`default` arms for `(case ...)`, filling a `default:` arm for exhaustiveness. */
// local
function xarSwRenderCaseClauses(clauses: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown, hasDef: boolean, acc: unknown): string {
  if ((!pairp(clauses))) {
    const pad = xarSwIndent(lvl);
    const acc2 = (
      al_truthy(hasDef)
        ? acc
        : cons(
          (pad + "default:\n" + (
            al_equal(mode, "void")
              ? (xarSwIndent(al_wrap((lvl + 1n))) + "break\n")
              : xarSwEmitPass(mode, al_wrap((lvl + 1n)))
          )),
          acc
        )
    );
    return bytesConcat(reverse(acc2));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarSwRenderCaseClauses(rem, mode, lvl, env, stbl, hasDef, acc);
    } else {
      const kpat = head(cl);
      const body = ((tail(cl) === null) ? [null] : tail(cl));
      const isElse = xarCaseDefaultP(kpat);
      const pad = xarSwIndent(lvl);
      const keys = (al_truthy(isElse) ? null : xarCaseKeys(kpat));
      if (((!al_truthy(isElse)) && (keys === null))) {
        return xarSwRenderCaseClauses(rem, mode, lvl, env, stbl, hasDef, acc);
      } else if ((al_truthy(isElse) && al_truthy(hasDef))) {
        return xarSwRenderCaseClauses(null, mode, lvl, env, stbl, hasDef, acc);
      } else {
        const lbl = (
          al_truthy(isElse)
            ? (pad + "default:\n")
            : (pad + "case " + xarSwCaseKeysList(keys, null) + ":\n")
        );
        const bstr = xarSwNonemptyCaseBody(xarSwRenderStmts(body, mode, al_wrap((lvl + 1n)), env, stbl, null), al_wrap((lvl + 1n)));
        return xarSwRenderCaseClauses((al_truthy(isElse) ? null : rem), mode, lvl, env, stbl, (al_truthy(hasDef) ? hasDef : isElse), cons(bstr, cons(lbl, acc)));
      }
    }
  }
}

/** Render `(case key ...)` as a native Swift `switch key { ... }` statement. */
// local
function xarSwRenderCaseStmt(key: unknown, clauses: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown): string {
  const pad = xarSwIndent(lvl);
  const kstr = xarIndentCont(xarSwRenderExpr(key, env, stbl), pad);
  return (pad + "switch " + kstr + " {\n" + xarSwRenderCaseClauses(clauses, mode, lvl, env, stbl, null, null) + pad + "}\n");
}

/** Check whether a single pattern is valid inside a Swift `switch` `case` (`allow-or` permits top-level `or` only). */
// local
function xarSwSwitchPatP(pat: unknown, env: unknown, stbl: unknown, allowOr: boolean): boolean {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat))) {
    return true;
  } else if (symbolp(pat)) {
    return true;
  } else if ((!pairp(pat))) {
    return null;
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("quote")))) {
    return true;
  } else if ((al_truthy(allowOr) &&
    symbolp(head(pat)) &&
    al_eq(head(pat), sym("or")) &&
    al_truthy(xarProperListP(tail(pat))))) {
    return xarAllP(
      tail(pat),
      ((p) => {
        return xarSwSwitchPatP(p, env, stbl, null);
      })
    );
  } else if ((symbolp(head(pat)) &&
    al_truthy(xarProperListP(tail(pat))) &&
    (!(xarSwPrescanLookup("__sw_adts", al_str(head(pat)), env, stbl) === null)))) {
    return xarAllP(
      tail(pat),
      ((p) => {
        return xarSwSwitchPatP(p, env, stbl, null);
      })
    );
  } else {
    return null;
  }
}

/** Check whether every clause in a `(match ...)` is compatible with native Swift `switch` syntax. */
// local
function xarSwSwitchClausesP(clauses: unknown, env: unknown, stbl: unknown): boolean {
  if ((clauses === null)) {
    return true;
  } else if ((!pairp(clauses))) {
    return null;
  } else {
    const cl = head(clauses);
    if ((!pairp(cl))) {
      return xarSwSwitchClausesP(tail(clauses), env, stbl);
    } else {
      const [pat, _hg, _g, _b] = xarSplitMatchClause(cl);
      if (al_truthy(xarSwSwitchPatP(pat, env, stbl, true))) {
        return xarSwSwitchClausesP(tail(clauses), env, stbl);
      } else {
        return null;
      }
    }
  }
}

/** Record unguarded ADT variants covered by one pattern (including `or` alternatives) using bare lowercase names. */
// local
function xarSwCollectPatAdt(pat: unknown, env: unknown, stbl: unknown, ownerKey: unknown, seen: unknown): unknown {
  if ((pairp(pat) && symbolp(head(pat)) && al_eq(head(pat), sym("or")))) {
    return xarSwCollectPatAdtList(tail(pat), env, stbl, ownerKey, seen);
  } else {
    const vraw = (symbolp(pat) ? al_str(pat) : ((pairp(pat) &&
      symbolp(head(pat)) &&
      al_truthy(xarProperListP(tail(pat))) &&
      al_truthy(xarAllP(
        tail(pat),
        ((a) => {
          return (
            symbolp(a) &&
            (
              al_bool((!(al_equal(al_str(a), "nil")))) &&
              (
                al_bool((!(al_equal(al_str(a), "t")))) &&
                al_bool((xarSwPrescanLookup("__sw_adts", al_str(a), env, stbl) === null))
              )
            )
          );
        })
      ))) ? al_str(head(pat)) : null));
    const vinfo = ((vraw === null) ? null : xarSwPrescanLookup("__sw_adts", vraw, env, stbl));
    if ((vinfo === null)) {
      return [ownerKey, seen];
    } else {
      const ok2 = ((ownerKey === null) ? al_at(vinfo, 4n) : ownerKey);
      if ((!(al_equal(ok2, al_at(vinfo, 4n))))) {
        return [ownerKey, seen];
      } else {
        const [_tm, mem] = xarResolveModSym(vraw, null, env, stbl);
        const bare = ((mem === null) ? vraw : mem);
        return [ok2, mapPut(seen, stringDowncase(bare), true)];
      }
    }
  }
}

/** Fold `xar-sw-collect-pat-adt` across the alternatives of an unguarded `(or ...)` pattern. */
// local
function xarSwCollectPatAdtList(pats: unknown, env: unknown, stbl: unknown, ownerKey: unknown, seen: unknown): unknown {
  if ((!pairp(pats))) {
    return [ownerKey, seen];
  } else {
    const [ok2, seen2] = xarSwCollectPatAdt(head(pats), env, stbl, ownerKey, seen);
    return xarSwCollectPatAdtList(tail(pats), env, stbl, ok2, seen2);
  }
}

/** Collect unguarded ADT variant names covered by a `(match ...)` clause list to detect exhaustiveness. */
// local
function xarSwCollectAdtCovered(clauses: unknown, env: unknown, stbl: unknown, ownerKey: unknown, seen: unknown): unknown {
  if ((!pairp(clauses))) {
    return [ownerKey, seen];
  } else {
    const cl = head(clauses);
    if ((!pairp(cl))) {
      return xarSwCollectAdtCovered(tail(clauses), env, stbl, ownerKey, seen);
    } else {
      const [pat, hasG, _g, _b] = xarSplitMatchClause(cl);
      if (al_truthy(hasG)) {
        return xarSwCollectAdtCovered(tail(clauses), env, stbl, ownerKey, seen);
      } else {
        const [ok2, seen2] = xarSwCollectPatAdt(pat, env, stbl, ownerKey, seen);
        return xarSwCollectAdtCovered(tail(clauses), env, stbl, ok2, seen2);
      }
    }
  }
}

/** Check whether all variants of the matched ADT are unconditionally covered (so no `default:` is needed). */
// local
function xarSwAdtExhaustiveP(clauses: unknown, env: unknown, stbl: unknown): boolean {
  const [okey, seen] = xarSwCollectAdtCovered(clauses, env, stbl, null, new Map());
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

/** Merge two Swift environments produced by sibling `(or ...)` pattern alternatives from a shared pre-`or` base. */
// local
function xarSwMergeOrEnv(env1: unknown, env2: unknown): unknown {
  return [
    xarMergeMap(xarEnvRmap(env1), xarEnvRmap(env2)),
    xarMergeMap(xarEnvUsed(env1), xarEnvUsed(env2)),
    xarEnvKw(env1),
    xarEnvCurmod(env1),
    xarEnvAliases(env1),
    xarEnvUnqual(env1)
  ];
}

/** Render each alternative of a Swift `switch` `(or ...)` pattern from the same pre-`or` `env` so shared binder names match. */
// local
function xarSwRenderSwitchOrPats(pats: unknown, baseEnv: unknown, envAcc: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    return [reverse(acc), ((envAcc === null) ? baseEnv : envAcc)];
  } else {
    const [ps, env2] = xarSwRenderSwitchPat(head(pats), baseEnv, stbl);
    const nextEnv = ((envAcc === null) ? env2 : xarSwMergeOrEnv(envAcc, env2));
    return xarSwRenderSwitchOrPats(tail(pats), baseEnv, nextEnv, stbl, cons(ps, acc));
  }
}

/** Render a list of Swift `switch` sub-patterns while accumulating newly bound pattern variables in `env`. */
// local
function xarSwRenderSwitchSubpats(pats: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    return [stringJoin(reverse(acc), ", "), env];
  } else {
    const [ps, env2] = xarSwRenderSwitchPat(head(pats), env, stbl);
    return xarSwRenderSwitchSubpats(tail(pats), env2, stbl, cons(ps, acc));
  }
}

/** Render a single pattern into Swift `switch` pattern syntax (`.bar(let x)`, literals, `_`, or `,`-joined `or`). */
// local
function xarSwRenderSwitchPat(pat: unknown, env: unknown, stbl: unknown): unknown {
  if ((pat === null)) {
    return ["nil", env];
  } else if (al_eq(pat, true)) {
    return ["true", env];
  } else if (numberp(pat)) {
    return [xarSwIntLit(pat), env];
  } else if (f64p(pat)) {
    return [xarSwF64Lit(pat), env];
  } else if (stringp(pat)) {
    return [xarSwEscapeStr(pat), env];
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    if (al_equal(nm, "_")) {
      return ["_", env];
    } else if (al_equal(nm, "nil")) {
      return ["nil", env];
    } else if (al_equal(nm, "t")) {
      return ["true", env];
    } else {
      const vinfo = xarSwPrescanLookup("__sw_adts", nm, env, stbl);
      if (((!(vinfo === null)) && al_truthy(al_at(vinfo, 3n)))) {
        return [("." + al_at(vinfo, 2n)), env];
      } else {
        const [vnm, env2] = xarSwEnvAlloc(pat, env);
        return [("let " + vnm), env2];
      }
    }
  } else if ((pairp(pat) && symbolp(head(pat)) && al_eq(head(pat), sym("quote")))) {
    return [xarSwRenderQuote(head(tail(pat))), env];
  } else if ((pairp(pat) && symbolp(head(pat)) && al_eq(head(pat), sym("or")))) {
    const [plist, env2] = xarSwRenderSwitchOrPats(tail(pat), env, null, stbl, null);
    return [stringJoin(plist, ", "), env2];
  } else if ((pairp(pat) && symbolp(head(pat)))) {
    const vinfo = xarSwPrescanLookup("__sw_adts", al_str(head(pat)), env, stbl);
    if ((!(vinfo === null))) {
      const cname = al_at(vinfo, 2n);
      if ((tail(pat) === null)) {
        return [("." + cname), env];
      } else {
        const [argsS, env2] = xarSwRenderSwitchSubpats(tail(pat), env, stbl, null);
        return [("." + cname + "(" + argsS + ")"), env2];
      }
    } else {
      return ["_", env];
    }
  } else {
    return ["_", env];
  }
}

/** Check whether a Swift switch pattern is an unconditional catch-all (`_` or bare variable `let x`). */
// local
function xarSwCatchallPatP(pstr: string, hasG: boolean): boolean {
  return (
    (!al_truthy(hasG))
      ? (al_equal(pstr, "_") ? true : ((al_len(pstr) > 4n) ? stringEqAt(pstr, 0n, "let ") : null))
      : null
  );
}

/** Format a Swift `case ...:` header, attaching `where <guard>` to each alternative of a guarded `(or ...)` pattern. */
// local
function xarSwFmtSwitchCaseHdr(pat: unknown, hasG: unknown, guard: unknown, pad: string, env: unknown, stbl: unknown): unknown {
  if ((al_truthy(hasG) && pairp(pat) && symbolp(head(pat)) && al_eq(head(pat), sym("or")))) {
    const [plist, env2] = xarSwRenderSwitchOrPats(tail(pat), env, null, stbl, null);
    const gstr = xarSwRenderCond(guard, env2, stbl);
    const items = xarMapList(
      plist,
      ((p) => {
        return (p + " where " + gstr);
      })
    );
    return [(pad + "case " + stringJoin(items, ", ") + ":\n"), stringJoin(plist, ", "), env2];
  } else {
    const [pstr, env2] = xarSwRenderSwitchPat(pat, env, stbl);
    const gstr = (al_truthy(hasG) ? (" where " + xarSwRenderCond(guard, env2, stbl)) : "");
    const hdr = (
      (al_equal(pstr, "_") && (!al_truthy(hasG)))
        ? (pad + "default:\n")
        : (pad + "case " + pstr + gstr + ":\n")
    );
    return [hdr, pstr, env2];
  }
}

/** Emit Swift `switch` arms for a switch-compatible `(match ...)` with native `where` guards and exhaustiveness fallback. */
// local
function xarSwRenderMatchSwitchClauses(clauses: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown, isAdt: boolean, isExh: boolean, hasDef: boolean, acc: unknown): string {
  if ((!pairp(clauses))) {
    const pad = xarSwIndent(lvl);
    const acc2 = (
      (al_truthy(hasDef) || al_truthy(isExh))
        ? acc
        : cons(
          (pad + "default:\n" + (
            al_equal(mode, "void")
              ? (xarSwIndent(al_wrap((lvl + 1n))) + "break\n")
              : xarSwEmitPass(mode, al_wrap((lvl + 1n)))
          )),
          acc
        )
    );
    return bytesConcat(reverse(acc2));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarSwRenderMatchSwitchClauses(rem, mode, lvl, env, stbl, isAdt, isExh, hasDef, acc);
    } else {
      const [pat, hasG, guard, rawBody] = xarSplitMatchClause(cl);
      const body = ((rawBody === null) ? [null] : rawBody);
      const pad = xarSwIndent(lvl);
      const isWild = (
        (!al_truthy(hasG))
          ? (al_eq(pat, sym("_")) ? true : (al_truthy(isAdt) ? al_eq(pat, true) : null))
          : null
      );
      if (al_truthy(isWild)) {
        const bstr = xarSwNonemptyCaseBody(xarSwRenderStmts(body, mode, al_wrap((lvl + 1n)), env, stbl, null), al_wrap((lvl + 1n)));
        return bytesConcat(reverse(cons(bstr, cons((pad + "default:\n"), acc))));
      } else {
        const [hdr, pstr, env2] = xarSwFmtSwitchCaseHdr(pat, hasG, guard, pad, env, stbl);
        const bstr = xarSwNonemptyCaseBody(xarSwRenderStmts(body, mode, al_wrap((lvl + 1n)), env2, stbl, null), al_wrap((lvl + 1n)));
        const nowDef = (al_truthy(hasDef) ? hasDef : xarSwCatchallPatP(pstr, hasG));
        return xarSwRenderMatchSwitchClauses((al_truthy(nowDef) ? null : rem), mode, lvl, env, stbl, isAdt, isExh, nowDef, cons(bstr, cons(hdr, acc)));
      }
    }
  }
}

/** Conjoin non-trivial Swift boolean predicates with ` && `, collapsing to `"true"` when empty. */
// local
function xarSwJoinConds(cs: unknown): string {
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

/** Build element predicates for a `(list ...)` or `(vec ...)` pattern in Swift fallback matching. */
// local
function xarSwPatIdxConds(pats: unknown, idx: bigint, scrut: string, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    return reverse(acc);
  } else {
    const c = xarSwPatCond(head(pats), (scrut + "[" + al_str(idx) + "]"), env, stbl);
    return xarSwPatIdxConds(tail(pats), al_wrap((idx + 1n)), scrut, env, stbl, (al_equal(c, "true") ? acc : cons(c, acc)));
  }
}

/** Build named field predicates for a struct pattern in Swift fallback matching. */
// local
function xarSwPatFieldConds(fields: unknown, pats: unknown, scrut: string, env: unknown, stbl: unknown, acc: unknown): unknown {
  if (((!pairp(fields)) || (!pairp(pats)))) {
    return reverse(acc);
  } else {
    const fnm = xarSwMemberIdent(al_str(head(fields)), xarEnvKw(env));
    const c = xarSwPatCond(head(pats), (scrut + "." + fnm), env, stbl);
    return xarSwPatFieldConds(tail(fields), tail(pats), scrut, env, stbl, (al_equal(c, "true") ? acc : cons(c, acc)));
  }
}

/** Build binder names `let _p0, let _p1` and sub-pattern predicates for an ADT fallback match in Swift. */
// local
function xarSwPatAdtCondArgs(pats: unknown, idx: bigint, env: unknown, stbl: unknown, accB: unknown, accC: unknown): unknown {
  if ((!pairp(pats))) {
    return [stringJoin(reverse(accB), ", "), xarSwJoinConds(reverse(accC))];
  } else {
    const vn = ("_p" + al_str(idx));
    const c = xarSwPatCond(head(pats), vn, env, stbl);
    return xarSwPatAdtCondArgs(tail(pats), al_wrap((idx + 1n)), env, stbl, cons(("let " + vn), accB), cons(c, accC));
  }
}

/** Compile a general non-switch match pattern (`cons`, `list`, `vec`, `or`, ADT, struct) to a Swift boolean check. */
// local
function xarSwPatCond(pat: unknown, scrut: string, env: unknown, stbl: unknown): string {
  const kw = xarEnvKw(env);
  if ((pat === null)) {
    return (scrut + " == nil");
  } else if (al_eq(pat, true)) {
    return (scrut + " == true");
  } else if ((numberp(pat) || f64p(pat) || stringp(pat))) {
    return (scrut + " == " + xarSwRenderExpr(pat, env, stbl));
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    const vinfo = xarSwPrescanLookup("__sw_adts", al_str(pat), env, stbl);
    if (al_equal(nm, "nil")) {
      return (scrut + " == nil");
    } else if (al_equal(nm, "t")) {
      return (scrut + " == true");
    } else if (((!(vinfo === null)) && al_truthy(al_at(vinfo, 3n)))) {
      return ("({ if case " + xarSwQualType(al_at(vinfo, 0n), al_at(vinfo, 1n), env, kw) + "." + al_at(vinfo, 2n) + " = " + scrut + " { return true }; return false }())");
    } else {
      return "true";
    }
  } else if ((!pairp(pat))) {
    return "true";
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("quote")))) {
    return (scrut + " == " + xarSwRenderQuote(head(tail(pat))));
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("or")))) {
    return ("(" + stringJoin(
      xarMapList(
        xarProperPrefix(tail(pat)),
        ((p) => {
          return xarSwPatCond(p, scrut, env, stbl);
        })
      ),
      " || "
    ) + ")");
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("cons")) && (xarProperListLen(tail(pat)) === 2n))) {
    return xarSwJoinConds([
      xarSwPatCond(head(tail(pat)), (scrut + ".0"), env, stbl),
      xarSwPatCond(head(tail(tail(pat))), (scrut + ".1"), env, stbl)
    ]);
  } else if ((symbolp(head(pat)) && (al_eq(head(pat), sym("list")) || al_eq(head(pat), sym("vec"))))) {
    return xarSwJoinConds(cons(
      (scrut + ".count == " + al_str(xarProperListLen(tail(pat)))),
      xarSwPatIdxConds(tail(pat), 0n, scrut, env, stbl, null)
    ));
  } else if (symbolp(head(pat))) {
    const vinfo = xarSwPrescanLookup("__sw_adts", al_str(head(pat)), env, stbl);
    if ((!(vinfo === null))) {
      const qcase = (xarSwQualType(al_at(vinfo, 0n), al_at(vinfo, 1n), env, kw) + "." + al_at(vinfo, 2n));
      if ((tail(pat) === null)) {
        return ("({ if case " + qcase + " = " + scrut + " { return true }; return false }())");
      } else {
        const [bstr, cstr] = xarSwPatAdtCondArgs(tail(pat), 0n, env, stbl, null, null);
        return ("({ if case " + qcase + "(" + bstr + ") = " + scrut + " { return " + cstr + " }; return false }())");
      }
    } else if (al_truthy(xarStblHasInP(al_str(head(pat)), env, stbl))) {
      return xarSwJoinConds(cons(
        (scrut + " is " + xarSwLookupPascal(al_str(head(pat)), env, stbl, kw)),
        xarSwPatFieldConds(xarStblGetFieldsIn(al_str(head(pat)), env, stbl), tail(pat), scrut, env, stbl, null)
      ));
    } else {
      return "true";
    }
  } else {
    return "true";
  }
}

/** Build Swift pattern-extraction IIFE for the `idx`-th payload element of an ADT case in fallback matching. */
// local
function xarSwAdtExtractExpr(qcase: string, arity: bigint, idx: bigint, access: string, cur: bigint, acc: unknown): string {
  if ((cur >= arity)) {
    return ("({ if case " + qcase + "(" + stringJoin(reverse(acc), ", ") + ") = " + access + " { return _e }; fatalError(\"match\") }())");
  } else {
    return xarSwAdtExtractExpr(qcase, arity, idx, access, al_wrap((cur + 1n)), cons(((cur === idx) ? "let _e" : "_"), acc));
  }
}

/** Collect positional payload bindings for an ADT pattern in Swift fallback matching. */
// local
function xarSwPatAdtBinds(qcase: string, arity: bigint, pats: unknown, idx: bigint, access: string, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    return acc;
  } else {
    const ax = xarSwAdtExtractExpr(qcase, arity, idx, access, 0n, null);
    return xarSwPatAdtBinds(qcase, arity, tail(pats), al_wrap((idx + 1n)), access, env, stbl, xarSwPatBinds(head(pats), ax, env, stbl, acc));
  }
}

/** Collect `(sym . access-expr)` bindings from a general non-switch pattern for Swift fallback matching. */
// local
function xarSwPatBinds(pat: unknown, access: string, env: unknown, stbl: unknown, acc: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat))) {
    return acc;
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    if ((al_equal(nm, "_") ||
      al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      (!(xarSwPrescanLookup("__sw_adts", nm, env, stbl) === null)))) {
      return acc;
    } else {
      return cons(cons(pat, access), acc);
    }
  } else if ((!pairp(pat))) {
    return acc;
  } else if ((symbolp(head(pat)) && (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("or"))))) {
    return acc;
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("cons")) && (xarProperListLen(tail(pat)) === 2n))) {
    return xarSwPatBinds(head(tail(tail(pat))), (access + ".1"), env, stbl, xarSwPatBinds(head(tail(pat)), (access + ".0"), env, stbl, acc));
  } else if ((symbolp(head(pat)) && (al_eq(head(pat), sym("list")) || al_eq(head(pat), sym("vec"))))) {
    return xarSwPatIdxBinds(tail(pat), 0n, access, env, stbl, acc);
  } else if (symbolp(head(pat))) {
    const vinfo = xarSwPrescanLookup("__sw_adts", al_str(head(pat)), env, stbl);
    if ((!(vinfo === null))) {
      const qcase = (xarSwQualType(al_at(vinfo, 0n), al_at(vinfo, 1n), env, xarEnvKw(env)) + "." + al_at(vinfo, 2n));
      return xarSwPatAdtBinds(qcase, xarProperListLen(tail(pat)), tail(pat), 0n, access, env, stbl, acc);
    } else if (al_truthy(xarStblHasInP(al_str(head(pat)), env, stbl))) {
      return xarSwPatFieldBinds(xarStblGetFieldsIn(al_str(head(pat)), env, stbl), tail(pat), access, env, stbl, acc);
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/** Collect indexed element bindings for `(list ...)` / `(vec ...)` fallback patterns in Swift. */
// local
function xarSwPatIdxBinds(pats: unknown, idx: bigint, access: string, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    return acc;
  } else {
    return xarSwPatIdxBinds(tail(pats), al_wrap((idx + 1n)), access, env, stbl, xarSwPatBinds(head(pats), (access + "[" + al_str(idx) + "]"), env, stbl, acc));
  }
}

/** Collect named struct field bindings for fallback struct patterns in Swift. */
// local
function xarSwPatFieldBinds(fields: unknown, pats: unknown, access: string, env: unknown, stbl: unknown, acc: unknown): unknown {
  if (((!pairp(fields)) || (!pairp(pats)))) {
    return acc;
  } else {
    const fnm = xarSwMemberIdent(al_str(head(fields)), xarEnvKw(env));
    return xarSwPatFieldBinds(tail(fields), tail(pats), access, env, stbl, xarSwPatBinds(head(pats), (access + "." + fnm), env, stbl, acc));
  }
}

/** Emit Swift `let` statements for collected fallback pattern bindings. */
// local
function xarSwEmitPatBinds(bnds: unknown, lvl: bigint, env: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [env, bytesConcat(reverse(acc))];
  } else {
    const [nm, env2] = xarSwEnvAllocWild(head(head(bnds)), env);
    const line = (xarSwIndent(lvl) + "let " + nm + " = " + tail(head(bnds)) + "\n");
    return xarSwEmitPatBinds(tail(bnds), lvl, env2, cons(line, acc));
  }
}

/** Map pattern variable symbols directly to their access expressions inside a Swift fallback `:when` guard. */
// local
function xarSwGuardEnv(bnds: unknown, env: unknown): unknown {
  if ((bnds === null)) {
    return env;
  } else {
    const sym_2 = head(head(bnds));
    const ax = tail(head(bnds));
    const rm = mapPut(xarEnvRmap(env), al_str(sym_2), ax);
    return xarSwGuardEnv(tail(bnds), [rm, xarEnvUsed(env), xarEnvKw(env), xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)]);
  }
}

/** Check whether any pattern in `pats` binds a variable in Swift fallback matching. */
// local
function xarSwPatsAnyBindP(pats: unknown, env: unknown, stbl: unknown): boolean {
  if ((!pairp(pats))) {
    return null;
  } else if (al_truthy(xarSwPatHasBindP(head(pats), env, stbl))) {
    return true;
  } else {
    return xarSwPatsAnyBindP(tail(pats), env, stbl);
  }
}

/** Return true when a Swift fallback pattern binds at least one variable (excluding wildcards, literals, and ADT constructors). */
// local
function xarSwPatHasBindP(pat: unknown, env: unknown, stbl: unknown): boolean {
  if (symbolp(pat)) {
    const nm = al_str(pat);
    return (
      al_bool((!(al_equal(nm, "_")))) &&
      (
        al_bool((!(al_equal(nm, "nil")))) &&
        (
          al_bool((!(al_equal(nm, "t")))) &&
          al_bool((xarSwPrescanLookup("__sw_adts", nm, env, stbl) === null))
        )
      )
    );
  } else if ((!pairp(pat))) {
    return null;
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("quote")))) {
    return null;
  } else {
    return xarSwPatsAnyBindP(tail(pat), env, stbl);
  }
}

/** Flatten expanded alternatives of a binding `(or ...)` pattern for Swift fallback matching. */
// local
function xarSwExpandOrAlts(alts: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(alts))) {
    return reverse(acc);
  } else {
    return xarSwExpandOrAlts(tail(alts), env, stbl, xarRevPrepend(xarSwExpandBindingOrPat(head(alts), env, stbl), acc));
  }
}

/** Prepend reversed elements of `xs` onto `acc` for tail-safe list concatenation. */
// local
function xarRevPrepend(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xarRevPrepend(tail(xs), cons(head(xs), acc));
  }
}

/** Form `(cons h tc)` combinations across `tail-combos` for one head pattern `h`. */
// local
function xarSwPatProdOne(h: unknown, tailCombos: unknown, acc: unknown): unknown {
  if ((tailCombos === null)) {
    return acc;
  } else {
    return xarSwPatProdOne(h, tail(tailCombos), cons(cons(h, head(tailCombos)), acc));
  }
}

/** Compute the Cartesian product of head pattern choices and tail argument combinations. */
// local
function xarSwPatProduct(heads: unknown, tailCombos: unknown, acc: unknown): unknown {
  if ((heads === null)) {
    return reverse(acc);
  } else {
    return xarSwPatProduct(tail(heads), tailCombos, xarSwPatProdOne(head(heads), tailCombos, acc));
  }
}

/** Expand each sub-pattern of a compound pattern into argument-list combinations. */
// local
function xarSwExpandPatArgs(args: unknown, env: unknown, stbl: unknown): unknown {
  if ((!pairp(args))) {
    return [null];
  } else {
    const hs = xarSwExpandBindingOrPat(head(args), env, stbl);
    const tcs = xarSwExpandPatArgs(tail(args), env, stbl);
    if ((pairp(hs) && (tail(hs) === null) && pairp(tcs) && (tail(tcs) === null))) {
      return [cons(head(hs), head(tcs))];
    } else {
      return xarSwPatProduct(hs, tcs, null);
    }
  }
}

/** Expand binding `(or ...)` patterns into per-alternative patterns while keeping non-binding `or` compact. */
// local
function xarSwExpandBindingOrPat(pat: unknown, env: unknown, stbl: unknown): unknown {
  if (((!pairp(pat)) || (!symbolp(head(pat))) || al_eq(head(pat), sym("quote")))) {
    return [pat];
  } else if (al_eq(head(pat), sym("or"))) {
    if (al_truthy(xarSwPatsAnyBindP(tail(pat), env, stbl))) {
      return xarSwExpandOrAlts(tail(pat), env, stbl, null);
    } else {
      return [pat];
    }
  } else if ((!(al_truthy(xarSwPatsAnyBindP(tail(pat), env, stbl))))) {
    return [pat];
  } else {
    const combos = xarSwExpandPatArgs(tail(pat), env, stbl);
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
function xarSwPrependExpanded(pats: unknown, tail_2: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return acc;
  } else {
    return xarSwPrependExpanded(tail(pats), tail_2, cons(cons(head(pats), tail_2), acc));
  }
}

/** Expand Swift fallback match clauses containing binding `(or ...)` patterns into per-alternative clauses. */
// local
function xarSwExpandMatchClauses(clauses: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(clauses))) {
    return reverse(acc);
  } else {
    const cl = head(clauses);
    if ((!pairp(cl))) {
      return xarSwExpandMatchClauses(tail(clauses), env, stbl, cons(cl, acc));
    } else {
      const pats = xarSwExpandBindingOrPat(head(cl), env, stbl);
      return xarSwExpandMatchClauses(tail(clauses), env, stbl, xarSwPrependExpanded(pats, tail(cl), acc));
    }
  }
}

/** Emit `if`/`else if`/`else` fallback clauses for non-switch `(match ...)` forms in Swift. */
// local
function xarSwRenderMatchIfClauses(scrut: string, clauses: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown, first: boolean, acc: unknown): string {
  if ((!pairp(clauses))) {
    const pad = xarSwIndent(lvl);
    if (al_equal(mode, "void")) {
      return bytesConcat(reverse((al_truthy(first) ? acc : cons((pad + "}\n"), acc))));
    } else {
      const tail_2 = (
        al_truthy(first)
          ? xarSwEmitPass(mode, lvl)
          : (pad + "} else {\n" + xarSwEmitPass(mode, al_wrap((lvl + 1n))) + pad + "}\n")
      );
      return bytesConcat(reverse(cons(tail_2, acc)));
    }
  } else {
    const [pat, hasG, guard, rawBody] = xarSplitMatchClause(head(clauses));
    const body = ((rawBody === null) ? [null] : rawBody);
    const pad = xarSwIndent(lvl);
    const isWild = al_eq(pat, sym("_"));
    const condBase = (al_truthy(isWild) ? "true" : xarSwPatCond(pat, scrut, env, stbl));
    const bnds = (al_truthy(isWild) ? null : reverse(xarSwPatBinds(pat, scrut, env, stbl, null)));
    const isElse = (al_bool((!al_truthy(hasG))) && al_equal(condBase, "true"));
    if ((al_truthy(first) && al_truthy(isElse))) {
      const [env2, bs] = xarSwEmitPatBinds(bnds, lvl, env, null);
      return bytesConcat(reverse(cons(xarSwRenderStmts(body, mode, lvl, env2, stbl, null), cons(bs, acc))));
    } else if (al_truthy(isElse)) {
      const [env2, bs] = xarSwEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, null);
      const bstr = xarSwRenderStmts(body, mode, al_wrap((lvl + 1n)), env2, stbl, null);
      return bytesConcat(reverse(cons((pad + "}\n"), cons(bstr, cons(bs, cons((pad + "} else {\n"), acc))))));
    } else {
      const genv = (al_truthy(hasG) ? xarSwGuardEnv(bnds, env) : env);
      const gstr = (al_truthy(hasG) ? xarSwRenderCond(guard, genv, stbl) : null);
      const cfull = ((!al_truthy(hasG)) ? condBase : (al_equal(condBase, "true") ? gstr : (condBase + " && " + gstr)));
      const hdr = (pad + (al_truthy(first) ? "if " : "} else if ") + cfull + " {\n");
      const [env2, bs] = xarSwEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, null);
      const bstr = xarSwRenderStmts(body, mode, al_wrap((lvl + 1n)), env2, stbl, null);
      return xarSwRenderMatchIfClauses(scrut, tail(clauses), mode, lvl, env, stbl, null, cons(bstr, cons(bs, cons(hdr, acc))));
    }
  }
}

/** Render `(match scrut ...)` in Swift as native `switch` when compatible or `if`/`else if` fallback otherwise. */
// local
function xarSwRenderMatchStmt(scrut: unknown, clauses: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown): string {
  const pad = xarSwIndent(lvl);
  const sstr = xarIndentCont(xarSwRenderExpr(scrut, env, stbl), pad);
  const isAdt = xarMatchAdtInP(clauses, env, stbl);
  if (al_truthy(xarSwSwitchClausesP(clauses, env, stbl))) {
    const isExh = (al_truthy(isAdt) ? xarSwAdtExhaustiveP(clauses, env, stbl) : null);
    return (pad + "switch " + sstr + " {\n" + xarSwRenderMatchSwitchClauses(clauses, mode, lvl, env, stbl, isAdt, isExh, null, null) + pad + "}\n");
  } else {
    const cls2 = xarSwExpandMatchClauses(clauses, env, stbl, null);
    const [mv, env2] = xarSwEnvAlloc(sym("__match"), env);
    return (pad + "let " + mv + " = " + sstr + "\n" + xarSwRenderMatchIfClauses(mv, cls2, mode, lvl, env2, stbl, true, null));
  }
}

/** Render `(recv-match ...)` in Swift via `alRecv()` / `alRecvTimeout(...)` followed by pattern matching. */
// local
function xarSwRenderRecvMatchStmt(clauses: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown): string {
  const [pcls, hasAfter, toE, abody] = xarSplitRecvClauses(clauses, null);
  const pad = xarSwIndent(lvl);
  if ((!al_truthy(hasAfter))) {
    const [mv, env2] = xarSwEnvAlloc(sym("__msg"), env);
    return (pad + "let " + mv + " = alRecv() // recv-match\n" + (
      (pcls === null)
        ? xarSwEmitPass(mode, lvl)
        : xarSwRenderMatchStmt(stringToSymbol(mv), pcls, mode, lvl, env2, stbl)
    ));
  } else {
    const [mv, env2] = xarSwEnvAlloc(sym("__msg"), env);
    const tstr = xarSwRenderExpr(toE, env, stbl);
    const astr = xarSwRenderStmts(abody, mode, al_wrap((lvl + 1n)), env2, stbl, null);
    const mstr = (
      (pcls === null)
        ? xarSwEmitPass(mode, al_wrap((lvl + 1n)))
        : xarSwRenderMatchStmt(stringToSymbol(mv), pcls, mode, al_wrap((lvl + 1n)), env2, stbl)
    );
    return (pad + "let " + mv + " = alRecvTimeout(" + tstr + ") // recv-match\n" + pad + "if " + mv + " == nil {\n" + astr + pad + "} else {\n" + mstr + pad + "}\n");
  }
}

/** Render a single tail or void Swift statement form. */
// local
function xarSwRenderOneStmt(cur: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown, acc: unknown): string {
  if ((!(pairp(cur) && symbolp(head(cur))))) {
    return bytesConcat(reverse(cons(xarSwEmitRetStr(xarSwRenderExpr(cur, env, stbl), mode, lvl), acc)));
  } else {
    const hn = al_str(head(cur));
    const args = tail(cur);
    if (al_equal(hn, "progn")) {
      if ((args === null)) {
        return bytesConcat(reverse(cons(xarSwEmitPass(mode, lvl), acc)));
      } else {
        return xarSwRenderStmts(args, mode, lvl, env, stbl, acc);
      }
    } else if (al_equal(hn, "with-arena")) {
      const pad = xarSwIndent(lvl);
      return bytesConcat(
        reverse(
          cons(
            (pad + "// with-arena\n" + xarSwRenderStmts(((args === null) ? [null] : args), mode, lvl, env, stbl, null)),
            acc
          )
        )
      );
    } else if (al_truthy(xarStrEq2(hn, "let", "par-let"))) {
      if ((!pairp(args))) {
        return bytesConcat(reverse(cons(xarSwEmitPass(mode, lvl), acc)));
      } else {
        const bnds = head(args);
        const body = ((tail(args) === null) ? [null] : tail(args));
        if ((!al_truthy(xarProperListP(bnds)))) {
          return xarSwRenderStmts(body, mode, lvl, env, stbl, acc);
        } else {
          const [pbnds, env2, stbl2] = xarSwLetPrepLoop(bnds, body, env, env, stbl, null);
          const cmt = (al_equal(hn, "par-let") ? (xarSwIndent(lvl) + "// par-let\n") : "");
          const bstr = (cmt + xarSwEmitLetBnds(pbnds, lvl, null));
          return xarSwRenderStmts(body, mode, lvl, env2, stbl2, cons(bstr, acc));
        }
      }
    } else if (al_equal(hn, "let*")) {
      if ((!pairp(args))) {
        return bytesConcat(reverse(cons(xarSwEmitPass(mode, lvl), acc)));
      } else {
        const bnds = head(args);
        const body = ((tail(args) === null) ? [null] : tail(args));
        if ((!al_truthy(xarProperListP(bnds)))) {
          return xarSwRenderStmts(body, mode, lvl, env, stbl, acc);
        } else {
          const [env2, stbl2, bstr] = xarSwLetstarEmitLoop(bnds, body, lvl, env, stbl, null);
          return xarSwRenderStmts(body, mode, lvl, env2, stbl2, cons(bstr, acc));
        }
      }
    } else if (al_truthy(xarStrEq2(hn, "mv-let", "bind"))) {
      if ((!(pairp(args) && pairp(tail(args))))) {
        return bytesConcat(reverse(cons(xarSwEmitPass(mode, lvl), acc)));
      } else {
        const body = ((tail(tail(args)) === null) ? [null] : tail(tail(args)));
        const [env2, bstr] = xarSwEmitMvlet(head(args), head(tail(args)), body, lvl, env, stbl);
        return xarSwRenderStmts(body, mode, lvl, env2, stbl, cons(bstr, acc));
      }
    } else if ((al_equal(hn, "if") && (xarProperListLen(args) >= 2n))) {
      const els = (pairp(tail(tail(args))) ? head(tail(tail(args))) : null);
      return bytesConcat(reverse(cons(xarSwRenderIfChain(head(args), head(tail(args)), els, mode, lvl, env, stbl, true, null), acc)));
    } else if (al_equal(hn, "cond")) {
      return bytesConcat(reverse(cons(xarSwRenderCondChain(args, mode, lvl, env, stbl, true, null), acc)));
    } else if (al_equal(hn, "->>")) {
      return xarSwRenderStmts([xarDesugarThread(args, env)], mode, lvl, env, stbl, acc);
    } else if (al_equal(hn, "case")) {
      if ((!pairp(args))) {
        return bytesConcat(reverse(cons(xarSwEmitPass(mode, lvl), acc)));
      } else {
        return bytesConcat(reverse(cons(xarSwRenderCaseStmt(head(args), tail(args), mode, lvl, env, stbl), acc)));
      }
    } else if (al_equal(hn, "match")) {
      if ((!pairp(args))) {
        return bytesConcat(reverse(cons(xarSwEmitPass(mode, lvl), acc)));
      } else {
        return bytesConcat(reverse(cons(xarSwRenderMatchStmt(head(args), tail(args), mode, lvl, env, stbl), acc)));
      }
    } else if (al_equal(hn, "recv-match")) {
      return bytesConcat(reverse(cons(xarSwRenderRecvMatchStmt(args, mode, lvl, env, stbl), acc)));
    } else if (al_equal(hn, "error")) {
      const vals = xarSwRenderExprList(args, env, stbl, null);
      return bytesConcat(reverse(cons((xarSwIndent(lvl) + "fatalError(" + al_list_head_or(vals, "\"error\"") + ")\n"), acc)));
    } else if (al_equal(hn, "setq")) {
      if ((!((xarProperListLen(args) === 2n) && symbolp(head(args))))) {
        return bytesConcat(reverse(cons(xarSwEmitPass(mode, lvl), acc)));
      } else {
        const pad = xarSwIndent(lvl);
        const vnm = xarSwEnvLookup(al_str(head(args)), env, stbl);
        const val = xarIndentCont(xarSwRenderExpr(head(tail(args)), env, stbl), pad);
        const tail_2 = (al_equal(mode, "void") ? "" : (pad + "return " + vnm + "\n"));
        return bytesConcat(reverse(cons((pad + vnm + " = " + val + "\n" + tail_2), acc)));
      }
    } else if (al_equal(hn, "while")) {
      if ((!pairp(args))) {
        return bytesConcat(reverse(cons(xarSwEmitPass(mode, lvl), acc)));
      } else {
        const pad = xarSwIndent(lvl);
        const cstr = xarIndentCont(xarSwRenderCond(head(args), env, stbl), pad);
        const bstr = xarSwRenderStmts(tail(args), "void", al_wrap((lvl + 1n)), env, stbl, null);
        const tail_2 = (al_equal(mode, "void") ? "" : xarSwEmitRetStr("nil", mode, lvl));
        return bytesConcat(reverse(cons((pad + "while " + cstr + " {\n" + bstr + pad + "}\n" + tail_2), acc)));
      }
    } else {
      return bytesConcat(reverse(cons(xarSwEmitRetStr(xarSwRenderExpr(cur, env, stbl), mode, lvl), acc)));
    }
  }
}

/** Render a sequence of Alien body forms into Swift statements in return or void mode. */
export function xarSwRenderStmts(stmts: unknown, mode: string, lvl: bigint, env: unknown, stbl: unknown, acc: unknown): string {
  if ((!pairp(stmts))) {
    return bytesConcat(reverse(cons(xarSwEmitPass(mode, lvl), acc)));
  } else {
    const cur = head(stmts);
    const rem = tail(stmts);
    if (pairp(rem)) {
      const s1 = xarSwRenderOneStmt(cur, "void", lvl, env, stbl, null);
      return xarSwRenderStmts(rem, mode, lvl, env, stbl, cons(s1, acc));
    } else {
      return xarSwRenderOneStmt(cur, mode, lvl, env, stbl, acc);
    }
  }
}

/** Bind function/closure parameters into Swift scope, collecting names, types, `&rest` flag, refinements, and `!unique`. */
// local
function xarSwBindParamsLoop(ps: unknown, isMacro: unknown, env: unknown, stbl: unknown, accN: unknown, accT: unknown, accP: unknown, accU: unknown): unknown {
  const kw = xarEnvKw(env);
  if ((ps === null)) {
    return [reverse(accN), reverse(accT), null, reverse(accP), reverse(accU), env];
  } else if ((pairp(ps) && symbolp(head(ps)) && al_equal(stringDowncase(al_str(head(ps))), "&rest"))) {
    if (pairp(tail(ps))) {
      const [sym_2, hasTy, ty, hasPred, pred] = xarSplitTypedParam(head(tail(ps)));
      const [nm, env2] = xarSwEnvAllocWild(sym_2, env);
      const tys = (al_truthy(hasTy) ? xarSwRenderType(xarRestElemTy(ty, env, stbl), kw, env, stbl) : "Any?");
      const np = (al_truthy(hasPred) ? cons(pred, accP) : accP);
      return [reverse(cons(nm, accN)), reverse(cons(tys, accT)), true, reverse(np), reverse(accU), env2];
    } else {
      return [reverse(accN), reverse(accT), null, reverse(accP), reverse(accU), env];
    }
  } else if (pairp(ps)) {
    const [sym_2, hasTy, ty, hasPred, pred] = xarSplitTypedParam(head(ps));
    const [nm, env2] = xarSwEnvAllocWild(sym_2, env);
    const tys = (al_truthy(hasTy) ? xarSwRenderType(xarT21BorErase(ty), kw, env, stbl) : "Any?");
    const np = (al_truthy(hasPred) ? cons(pred, accP) : accP);
    const nu = (
      (al_truthy(hasTy) && al_truthy(xarTyIsUniqueP(ty)))
        ? cons((nm + ": " + al_str(ty)), accU)
        : accU
    );
    return xarSwBindParamsLoop(tail(ps), isMacro, env2, stbl, cons(nm, accN), cons(tys, accT), np, nu);
  } else if (symbolp(ps)) {
    const [nm, env2] = xarSwEnvAllocWild(ps, env);
    return [reverse(cons(nm, accN)), reverse(cons("Any?", accT)), isMacro, reverse(accP), reverse(accU), env2];
  } else {
    return [reverse(accN), reverse(accT), null, reverse(accP), reverse(accU), env];
  }
}

/** Bind a parameter list in a fresh local used-set and merge bound names into the outer scope. */
export function xarSwBindParams(params: unknown, isMacro: unknown, env0: unknown, stbl: unknown): unknown {
  const topUsed = xarEnvUsed(env0);
  const paramEnv0 = xarEnvWithUsed(env0, new Map());
  const [pnames, ptypes, hasRest, preqs, uniqPs, env1Raw] = xarSwBindParamsLoop(params, isMacro, paramEnv0, stbl, null, null, null, null);
  const env1 = xarEnvWithUsed(env1Raw, xarMergeUsedLoop(mapKeys(xarEnvUsed(env1Raw)), topUsed));
  return [pnames, ptypes, hasRest, preqs, uniqPs, env1];
}

/** Format Swift function parameter declarations using unlabeled `_ name: Type` (or `_: Type` for wildcards and `Type...` for `&rest`). */
// local
function xarSwFmtFnParams(pnames: unknown, ptypes: unknown, hasRest: unknown, acc: unknown): string {
  if ((pnames === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const nm = head(pnames);
    const ty = head(ptypes);
    const isLast = al_bool((tail(pnames) === null));
    const pname = (al_equal(nm, "_") ? "_" : ("_ " + nm));
    const entry = ((al_truthy(hasRest) && al_truthy(isLast)) ? (pname + ": " + ty + "...") : (pname + ": " + ty));
    return xarSwFmtFnParams(tail(pnames), tail(ptypes), hasRest, cons(entry, acc));
  }
}

/** Emit Swift `precondition(...)` checks for `requires` or `ensures` contracts at indentation `lvl`. */
// local
function xarSwRenderPreconds(exprs: unknown, kind: string, lvl: bigint, env: unknown, stbl: unknown, acc: unknown): string {
  if ((exprs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const es = xarSwRenderCond(head(exprs), env, stbl);
    const line = (xarSwIndent(lvl) + "precondition(" + es + ", \"" + kind + " contract failed\")\n");
    return xarSwRenderPreconds(tail(exprs), kind, lvl, env, stbl, cons(line, acc));
  }
}

/** Emit Swift `// decreases: ...` contract notes at indentation `lvl`. */
// local
function xarSwRenderContractCmts(exprs: unknown, kind: string, lvl: bigint, env: unknown, stbl: unknown, acc: unknown): string {
  if ((exprs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const es = xarSanitizeComment(xarSwRenderExpr(head(exprs), env, stbl), null);
    const line = (xarSwIndent(lvl) + "// " + kind + ": " + es + "\n");
    return xarSwRenderContractCmts(tail(exprs), kind, lvl, env, stbl, cons(line, acc));
  }
}

/** Render a Swift function body, wrapping in a `let result = ...` check block when `ensures` contracts exist. */
// local
function xarSwRenderFnBody(body: unknown, retMode: string, retAnn: string, lvl: bigint, ens: unknown, env1: unknown, stbl: unknown): string {
  if ((ens === null)) {
    return xarSwRenderStmts(body, retMode, lvl, env1, stbl, null);
  } else {
    const [resNm, envEns] = xarSwEnvAlloc(sym("result"), env1);
    const pad = xarSwIndent(lvl);
    const resBind = (
      ((tail(body) === null) && (!al_truthy(xarGoCompoundFormP(head(body)))))
        ? (pad + "let " + resNm + " = " + xarSwRenderExpr(head(body), env1, stbl) + "\n")
        : (pad + "let " + resNm + ": " + retAnn + " = {\n" + xarSwRenderStmts(body, retMode, al_wrap((lvl + 1n)), env1, stbl, null) + pad + "}()\n")
    );
    return (resBind + xarSwRenderPreconds(ens, "ensures", lvl, envEns, stbl, null) + pad + "return " + resNm + "\n");
  }
}

/** Record `Bool`-typed Swift parameters in `stbl["__sw_lbools"]` so conditions test them directly without `!= nil`. */
// local
function xarSwRecordBoolParams(pnames: unknown, ptypes: unknown, stbl: unknown): unknown {
  if (((pnames === null) || (ptypes === null))) {
    return stbl;
  } else {
    const s1 = (al_equal(head(ptypes), "Bool") ? xarSwPutIn(stbl, "__sw_lbools", head(pnames), true) : stbl);
    return xarSwRecordBoolParams(tail(pnames), tail(ptypes), s1);
  }
}

/** Render a `def`/`def-`/`defun`/`defmacro` form as an idiomatic Swift `func` or `private func` (or `static func` in a module). */
// local
function xarSwRenderDefunEnv(form: unknown, kindTag: string, lvl: bigint, inMod: boolean, env0: unknown, stbl: unknown): string {
  const [_fnSym, fnRaw, tparams0] = xarSplitFnHdr(head(tail(form)));
  const [tparamsAll, evars] = xarPartitionTparams(tparams0);
  const lenvs = xarT12LenTparams(form, tparamsAll);
  const tparams = xarT12StripLenTps(tparamsAll, lenvs, null);
  const params = head(tail(tail(form)));
  const rest = tail(tail(tail(form)));
  const kw = xarEnvKw(env0);
  const pad = xarSwIndent(lvl);
  const fnName = xarSwSanitizeIdent(fnRaw, kw);
  const modCtx = xarEnvToModCtx(env0);
  const [tvars, tpset0] = xarDisambigTparams(tparams, kw, true);
  const tpsetOwn = xarT12TpsetWithLens(tpset0, lenvs);
  const tpset = xarT15SkMergeTpset(((stbl === null) ? null : (stbl.get("__cur_tpset") ?? null)), tpsetOwn);
  const evset = ((evars === null) ? null : xarTparamStrsToSet(evars, new Map()));
  const stblTp = xarStblWithEvset(xarStblWithTpset(stbl, tpset), evset);
  const vis = ((al_equal(kindTag, "local") && al_truthy(inMod)) ? "private static " : (al_equal(kindTag, "local") ? "private " : (al_truthy(inMod) ? "static " : "")));
  if ((!((params === null) || pairp(params) || symbolp(params)))) {
    return (pad + vis + "let " + fnName + " = " + xarSwRenderExpr(params, env0, stbl) + "\n\n");
  } else {
    const [tvarsAll, wparams, wstr, stblW] = xarT15SwPrepWhere(xarT15Where(head(tail(form))), tvars, params, tpset, env0, stblTp);
    const [hasRet, rawRet, hasCap, capSpec, reqs0, ens0, decs, body] = xarSplitDefunPartsEv(rest, evset);
    const [retTyExpr, hasRpred, rpred] = (al_truthy(hasRet) ? xarSplitRetRefinementTp(rawRet, stblW, tpset, modCtx) : [null, null, null]);
    const [pnames, ptypes, hasRest, paramReqs, uniqPs, env1] = xarSwBindParams(params, al_equal(kindTag, "macro"), env0, stblW);
    const tdecl = ((tvarsAll === null) ? "" : ("<" + stringJoin(tvarsAll, ", ") + ">"));
    const stblM = mapPut(mapPut(stblW, "__sw_lbools", new Map()), "__sw_muts", xarSkCollectMuts(body, new Map()));
    const stblFn = xarStblWithParamTys(xarSwRecordBoolParams(pnames, ptypes, stblM), params);
    const reqs = xarAppendFast(paramReqs, reqs0);
    const ens = (al_truthy(hasRpred) ? cons(rpred, ens0) : ens0);
    const retAnn = (al_truthy(hasRet) ? xarSwRenderTypeTp(retTyExpr, kw, env1, stblFn, tpset) : "Any?");
    const retMode = ((al_equal(retAnn, "Any?") || al_equal(retAnn, "Any")) ? "ret" : "ret-typed");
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
    const pstr = xarT15SkJoinParams(wparams, xarSwFmtFnParams(pnames, ptypes, hasRest, null));
    const blvl = al_wrap((lvl + 1n));
    return (mCmt + cCmt + uCmt + pad + vis + "func " + fnName + tdecl + "(" + pstr + ") -> " + retAnn + wstr + " {\n" + xarSwRenderContractCmts(decs, "decreases", blvl, env1, stblFn, null) + xarSwRenderPreconds(reqs, "requires", blvl, env1, stblFn, null) + xarSwRenderFnBody(body, retMode, retAnn, blvl, ens, env1, stblFn) + pad + "}\n\n");
  }
}

/** Format Swift `struct` field declarations (`let field: Type`) indented at `lvl`. */
// local
function xarSwStructFieldLines(fields: unknown, lvl: bigint, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: unknown): string {
  if ((!pairp(fields))) {
    return bytesConcat(reverse(acc));
  } else {
    const [fsym, hasTy, ty] = xarSplitTypedItem(head(fields));
    const fnm = xarSwMemberIdent(al_str(fsym), kw);
    const fty = (al_truthy(hasTy) ? xarSwRenderTypeTp(ty, kw, env, stbl, tpset) : "Any");
    return xarSwStructFieldLines(tail(fields), lvl, env, stbl, kw, tpset, cons((xarSwIndent(lvl) + "let " + fnm + ": " + fty + "\n"), acc));
  }
}

/** Render `(struct ...)` / `(defstruct ...)` as a clean Swift `struct` declaration. */
// local
function xarSwRenderStructEnv(form: unknown, lvl: bigint, env: unknown, stbl: unknown): string {
  const [_ssym, snameRaw, tparams] = xarSplitTypeHdr(head(tail(form)));
  const kw = xarEnvKw(env);
  const pad = xarSwIndent(lvl);
  const cname = xarSwLookupPascal(snameRaw, env, stbl, kw);
  const [tvars, tpset] = xarDisambigTparams(tparams, kw, true);
  const tdecl = ((tvars === null) ? "" : ("<" + stringJoin(tvars, ", ") + ">"));
  const stblTp = xarStblWithHdrParams(stbl, tpset, tparams);
  const fields = xarStructFieldsCtx(form, stblTp, ((tpset === null) ? new Map() : tpset), xarEnvToModCtx(env));
  if ((fields === null)) {
    return (pad + "struct " + cname + tdecl + " {}\n\n");
  } else {
    return (pad + "struct " + cname + tdecl + " {\n" + xarSwStructFieldLines(fields, al_wrap((lvl + 1n)), env, stblTp, kw, tpset, null) + pad + "}\n\n");
  }
}

/** Test whether a type expression mentions `tlow` directly or recursively (requiring Swift `indirect enum`). */
// local
function xarSwTyMentionsP(ty: unknown, tlow: string): boolean {
  if (symbolp(ty)) {
    const [_b, nm] = xarStripBang(stringDowncase(al_str(ty)));
    return al_equal(nm, tlow);
  } else if (pairp(ty)) {
    return al_or(xarSwTyMentionsP(head(ty), tlow), () => xarSwTyMentionsP(tail(ty), tlow));
  } else {
    return null;
  }
}

/** Test whether any variant of a `(data ...)` declaration recursively references `tlow`. */
// local
function xarSwDataRecursiveP(variants: unknown, tlow: string): boolean {
  if ((!pairp(variants))) {
    return null;
  } else {
    const v = head(variants);
    if ((pairp(v) && al_truthy(xarSwTyMentionsP(tail(v), tlow)))) {
      return true;
    } else {
      return xarSwDataRecursiveP(tail(variants), tlow);
    }
  }
}

/** Format the associated-value types of a Swift `enum` `case` declaration. */
// local
function xarSwEnumCaseTypes(fields: unknown, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: unknown): string {
  if ((!pairp(fields))) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const [_fs, hasTy, ty] = xarSplitTypedItem(head(fields));
    return xarSwEnumCaseTypes(tail(fields), env, stbl, kw, tpset, cons((al_truthy(hasTy) ? xarSwRenderTypeTp(ty, kw, env, stbl, tpset) : "Any"), acc));
  }
}

/** Render each variant of a `(data ...)` declaration as a Swift `case name(...)` line. */
// local
function xarSwRenderDataCases(variants: unknown, lvl: bigint, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: unknown): string {
  if ((!pairp(variants))) {
    return bytesConcat(reverse(acc));
  } else {
    const v = head(variants);
    const vraw = (pairp(v) ? al_str(head(v)) : al_str(v));
    const cname = xarSwMemberIdent(vraw, kw);
    const fields = (pairp(v) ? tail(v) : null);
    const pad = xarSwIndent(lvl);
    const line = (
      (fields === null)
        ? (pad + "case " + cname + "\n")
        : (pad + "case " + cname + "(" + xarSwEnumCaseTypes(fields, env, stbl, kw, tpset, null) + ")\n")
    );
    return xarSwRenderDataCases(tail(variants), lvl, env, stbl, kw, tpset, cons(line, acc));
  }
}

/** Render `(data ...)` as an idiomatic Swift `enum` (or `indirect enum` when self-recursive). */
// local
function xarSwRenderDataEnv(form: unknown, lvl: bigint, env: unknown, stbl: unknown): string {
  const [_tsym, tnameRaw, tparams] = xarSplitTypeHdr(head(tail(form)));
  const kw = xarEnvKw(env);
  const pad = xarSwIndent(lvl);
  const tname = xarSwLookupPascal(tnameRaw, env, stbl, kw);
  const vs = tail(tail(form));
  const isRec = xarSwDataRecursiveP(vs, stringDowncase(tnameRaw));
  const [tvars, tpset] = xarDisambigTparams(tparams, kw, true);
  const tdecl = ((tvars === null) ? "" : ("<" + stringJoin(tvars, ", ") + ">"));
  const stblTp = xarStblWithHdrParams(stbl, tpset, tparams);
  return (pad + (al_truthy(isRec) ? "indirect enum " : "enum ") + tname + tdecl + " {\n" + xarSwRenderDataCases(vs, al_wrap((lvl + 1n)), env, stblTp, kw, tpset, null) + pad + "}\n\n");
}

/** Render `(type Alias Target)` as a Swift `typealias`. */
// local
function xarSwRenderTypeAliasEnv(form: unknown, lvl: bigint, env: unknown, stbl: unknown): string {
  const [_tsym, tnameRaw, tparams] = xarSplitTypeHdr(head(tail(form)));
  const kw = xarEnvKw(env);
  const pad = xarSwIndent(lvl);
  const cname = xarSwLookupPascal(tnameRaw, env, stbl, kw);
  const [tvars, tpset] = xarDisambigTparams(tparams, kw, true);
  const tdecl = ((tvars === null) ? "" : ("<" + stringJoin(tvars, ", ") + ">"));
  const stblTp = xarStblWithHdrParams(stbl, tpset, tparams);
  const rhs = xarSwRenderTypeTp(head(tail(tail(form))), kw, env, stblTp, tpset);
  return (pad + "typealias " + cname + tdecl + " = " + rhs + "\n\n");
}

/** Render a trait method requirement line inside a Swift `protocol`. */
// local
function xarSwTraitMethods(ms: unknown, lvl: bigint, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: unknown): string {
  if ((ms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const [mraw, params, hasRet, ret] = xarTraitMethodParts(head(ms));
    const [pn, pt, _hr, _pr, _uq, _e2] = xarSwBindParams(params, null, env, stbl);
    const rty = (al_truthy(hasRet) ? xarSwRenderTypeTp(ret, kw, env, stbl, tpset) : "Any");
    return xarSwTraitMethods(tail(ms), lvl, env, stbl, kw, tpset, cons(
      (xarSwIndent(lvl) + "func " + xarSwSanitizeIdent(mraw, kw) + "(" + xarSwFmtFnParams(pn, pt, null, null) + ") -> " + rty + "\n"),
      acc
    ));
  }
}

/** Render a `(trait ...)` declaration as a Swift `protocol` (dispatching Wave-T15 traits to witness protocols). */
// local
function xarSwRenderTraitEnv(f: unknown, lvl: bigint, env: unknown, stbl: unknown): string {
  if (al_truthy(xarT18bTraitIsDynP(f))) {
    return xarT18bSwDynTrait(f, lvl, env, stbl);
  } else if (al_truthy(xarT15TraitP(f))) {
    return (xarT18bTraitEffComment(f, (xarSwIndent(lvl) + "// ")) + xarT15SwRenderTrait(f, lvl, env, stbl));
  } else {
    const [traw, tyvar] = xarTraitHdr(f);
    const kw = xarEnvKw(env);
    const pad = xarSwIndent(lvl);
    const tname = xarSwLookupPascal(traw, env, stbl, kw);
    const tpset = (al_equal(tyvar, "") ? null : mapPut(new Map(), tyvar, "Self"));
    const stblTp = xarStblWithTpset(stbl, tpset);
    return (xarT18bTraitEffComment(f, (pad + "// ")) + pad + "protocol " + tname + " {\n" + xarSwTraitMethods(xarTraitMethods(f), al_wrap((lvl + 1n)), env, stblTp, kw, tpset, null) + pad + "}\n\n");
  }
}

/** Render an `(impl ...)` block in Swift (dispatching Wave-T15 impls to concrete `enum` or generic `struct` witnesses). */
// local
function xarSwRenderImplEnv(f: unknown, lvl: bigint, inMod: boolean, env: unknown, stbl: unknown): string {
  if (al_truthy(xarT15ImplP(f, env, stbl))) {
    return xarT15SwRenderImpl(f, lvl, env, stbl);
  } else {
    const [traw, ty] = xarImplHdr(f);
    const pad = xarSwIndent(lvl);
    const hdr = (pad + "// impl (" + xarSanitizeComment((traw + " " + xarTyExprLabel(ty)), null) + ")\n");
    const ds = xarImplMembers(f);
    return (hdr + xarSwRenderImplBodies(ds, lvl, inMod, env, stbl, null));
  }
}

/** Render each method of an `(impl ...)` block as a Swift function. */
// local
function xarSwRenderImplBodies(ds: unknown, lvl: bigint, inMod: boolean, env: unknown, stbl: unknown, acc: unknown): string {
  if ((ds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarSwRenderImplBodies(tail(ds), lvl, inMod, env, stbl, cons(xarSwRenderDefunEnv(head(ds), "pub", lvl, inMod, env, stbl), acc));
  }
}

/** Render an external `(import ...)` form as a Swift comment while eliding inline module imports. */
// local
function xarSwRenderImport(args: unknown, lvl: bigint, stbl: unknown): string {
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
      return (xarSwIndent(lvl) + "// import " + xarSanitizeComment((mraw + ap + op), null) + "\n\n");
    }
  }
}

/** Render an inline `(module M ...)` block as a Swift `enum ModName { ... }` namespace. */
// local
function xarSwRenderModuleEnv(form: unknown, lvl: bigint, env: unknown, stbl: unknown, annotate: unknown, docmap: unknown, docPfx: unknown): string {
  const mname = al_str(head(tail(form)));
  const mlow = stringDowncase(mname);
  const kw = xarEnvKw(env);
  const pad = xarSwIndent(lvl);
  const ns = xarSwModNs(mlow, kw);
  const body = tail(tail(form));
  const menv0 = xarEnvWithMod(xarEnvWithUsed(xarSwEnvEmpty(stbl), xarEnvUsed(env)), mlow, new Map(), new Map());
  const menv = xarSwEnvSeedTopDefs(body, menv0, stbl);
  const bstr = xarSwRenderTopLoop(body, stbl, annotate, menv, docmap, docPfx, al_wrap((lvl + 1n)), true, 0n, null);
  return (pad + "enum " + ns + " {\n" + bstr + pad + "}\n\n");
}

/** Dispatch a top-level or module form to its Swift declaration renderer. */
// local
function xarSwRenderTopForm(f: unknown, lvl: bigint, inMod: boolean, env: unknown, stbl: unknown, annotate: unknown, docmap: unknown, docPfx: unknown, idx: unknown): string {
  if ((pairp(f) && symbolp(head(f)))) {
    const hn = al_str(head(f));
    const flen = xarProperListLen(f);
    const pad = xarSwIndent(lvl);
    if (((flen >= 3n) &&
      (((al_equal(hn, "defun") ||
            al_equal(hn, "defun-local") ||
            al_equal(hn, "def") ||
            al_equal(hn, "def-")) &&
          al_truthy(xarFnHdrP(head(tail(f))))) ||
        (al_equal(hn, "defmacro") && symbolp(head(tail(f))))))) {
      const ktag = (al_truthy(xarStrEq2(hn, "defun-local", "def-")) ? "local" : (al_equal(hn, "defmacro") ? "macro" : "pub"));
      return xarSwRenderDefunEnv(f, ktag, lvl, inMod, env, stbl);
    } else if ((al_truthy(xarStrEq2(hn, "defstruct", "struct")) &&
      (flen >= 2n) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      return xarSwRenderStructEnv(f, lvl, env, stbl);
    } else if ((al_equal(hn, "data") &&
      (flen >= 2n) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      return xarSwRenderDataEnv(f, lvl, env, stbl);
    } else if ((al_equal(hn, "type") &&
      (flen >= 3n) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      return xarSwRenderTypeAliasEnv(f, lvl, env, stbl);
    } else if (al_truthy(xarT21aNewtypeFormP(f))) {
      return xarT21aRenderSwDecl(f, lvl, env, stbl);
    } else if ((al_equal(hn, "defvar") && (flen >= 2n) && symbolp(head(tail(f))))) {
      const vnm = xarSwSanitizeIdent(al_str(head(tail(f))), xarEnvKw(env));
      const vval = ((flen >= 3n) ? xarSwRenderExpr(head(tail(tail(f))), env, stbl) : "nil");
      return (pad + (al_truthy(inMod) ? "static " : "") + "var " + vnm + " = " + vval + "\n\n");
    } else if (al_equal(hn, "export")) {
      return (pad + "// export: " + xarSanitizeComment(stringJoin(xarExportNames(tail(f), null), ", "), null) + "\n\n");
    } else if (al_equal(hn, "extern-c")) {
      return xarSwIndentBlock(xarRenderExternC(f, env, "swift"), pad);
    } else if (al_equal(hn, "export-c")) {
      return xarSwIndentBlock(xarRenderExportC(f, env, "swift"), pad);
    } else if (al_equal(hn, "import")) {
      return xarSwRenderImport(tail(f), lvl, stbl);
    } else if ((al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))) {
      const cpfx = (al_equal(docPfx, "t:") ? ("m:" + al_str(idx) + ":") : "");
      return xarSwRenderModuleEnv(f, lvl, env, stbl, annotate, docmap, cpfx);
    } else if (al_truthy(xarTraitFormP(f))) {
      return xarSwRenderTraitEnv(f, lvl, env, stbl);
    } else if (al_truthy(xarImplFormP(f))) {
      return xarSwRenderImplEnv(f, lvl, inMod, env, stbl);
    } else {
      return xarSwRenderBareTop(f, lvl, inMod, idx, env, stbl);
    }
  } else {
    return xarSwRenderBareTop(f, lvl, inMod, idx, env, stbl);
  }
}

/** Emit a bare top-level or module-level expression in Swift, wrapping inside `private static func` when inside a module enum. */
// local
function xarSwRenderBareTop(f: unknown, lvl: bigint, inMod: boolean, idx: bigint, env: unknown, stbl: unknown): string {
  if (al_truthy(inMod)) {
    const pad = xarSwIndent(lvl);
    return (pad + "private static func alInit" + al_str(idx) + "() {\n" + xarSwRenderStmts([f], "void", al_wrap((lvl + 1n)), env, stbl, null) + pad + "}\n\n");
  } else {
    return xarSwRenderStmts([f], "void", lvl, env, stbl, null);
  }
}

/** Indent each line of a docblock or annotation comment block by `pad` when rendering inside a Swift module enum. */
// local
function xarSwIndentBlock(s: string, pad: string): string {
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
function xarSwRenderTopLoop(forms: unknown, stbl: unknown, annotate: unknown, env: unknown, docmap: unknown, docPfx: unknown, lvl: bigint, inMod: boolean, idx: bigint, acc: unknown): string {
  if ((forms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const f = head(forms);
    const isImp = (pairp(f) && (symbolp(head(f)) && al_equal(al_str(head(f)), "import")));
    const env2 = (al_truthy(isImp) ? xarSwEnvApplyImport(env, f, stbl) : env);
    const code = xarSwRenderTopForm(f, lvl, inMod, env, stbl, annotate, docmap, docPfx, idx);
    if ((al_truthy(isImp) && (al_len(code) === 0n))) {
      return xarSwRenderTopLoop(tail(forms), stbl, annotate, env2, docmap, docPfx, lvl, inMod, al_wrap((idx + 1n)), acc);
    } else {
      const pad = xarSwIndent(lvl);
      const ann = (al_truthy(annotate) ? xarSwIndentBlock(xarAnnotateLine(f, "swift"), pad) : "");
      const doc = xarSwIndentBlock(xarRenderDocblockFor(f, docmap, docPfx, idx, "swift"), pad);
      return xarSwRenderTopLoop(tail(forms), stbl, annotate, env2, docmap, docPfx, lvl, inMod, al_wrap((idx + 1n)), cons(code, cons(doc, cons(ann, acc))));
    }
  }
}

/** Insert `key -> val` into nested prescan table `stbl[tbl]`. */
// local
function xarSwPutIn(stbl: unknown, tbl: string, key: string, val: unknown): unknown {
  const m0 = (stbl.get(tbl) ?? null);
  return mapPut(stbl, tbl, mapPut(((m0 === null) ? new Map() : m0), key, val));
}

/** Collect rendered Swift member field names from a struct field list. */
// local
function xarSwCollectFieldNames(fields: unknown, kw: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return reverse(acc);
  } else {
    const [fsym, _ht, _ty] = xarSplitTypedItem(head(fields));
    return xarSwCollectFieldNames(tail(fields), kw, cons(xarSwMemberIdent(al_str(fsym), kw), acc));
  }
}

/** Register Swift `<struct>-<field>` accessors and `<struct>-with-<field>` updaters in `stbl`. */
// local
function xarSwPrescanStructFields(modPfx: unknown, slow: string, sname: string, allFnms: unknown, fields: unknown, kw: unknown, stbl: unknown): unknown {
  if ((!pairp(fields))) {
    return stbl;
  } else {
    const [fsym, _ht, _ty] = xarSplitTypedItem(head(fields));
    const flow = stringDowncase(al_str(fsym));
    const fnm = xarSwMemberIdent(al_str(fsym), kw);
    const akey = ((modPfx === null) ? (slow + "-" + flow) : (modPfx + "/" + slow + "-" + flow));
    const ukey = ((modPfx === null) ? (slow + "-with-" + flow) : (modPfx + "/" + slow + "-with-" + flow));
    const s1 = xarSwPutIn(stbl, "__sw_accs", akey, fnm);
    const s2 = xarSwPutIn(s1, "__sw_upds", ukey, [modPfx, sname, allFnms, fnm]);
    return xarSwPrescanStructFields(modPfx, slow, sname, allFnms, tail(fields), kw, s2);
  }
}

/** Register Swift ADT variant constructors (`(vec mod owner case-name is-zero-field owner-key)`) in `stbl`. */
// local
function xarSwPrescanDataVariants(vs: unknown, modPfx: unknown, tname: string, okey: string, kw: unknown, stbl: unknown): unknown {
  if ((!pairp(vs))) {
    return stbl;
  } else {
    const v = head(vs);
    const vraw = (pairp(v) ? al_str(head(v)) : al_str(v));
    const vlow = stringDowncase(vraw);
    const vkey = ((modPfx === null) ? vlow : (modPfx + "/" + vlow));
    const cname = xarSwMemberIdent(vraw, kw);
    const isZero = (al_bool((!pairp(v))) || al_bool((tail(v) === null)));
    const s1 = xarSwPutIn(stbl, "__sw_adts", vkey, [modPfx, tname, cname, isZero, okey]);
    return xarSwPrescanDataVariants(tail(vs), modPfx, tname, okey, kw, s1);
  }
}

/** Prescan structs, ADTs, and `-> bool` functions across top-level and inline module forms. */
// local
function xarSwPrescanExtras(forms: unknown, modPfx: unknown, kw: unknown, stbl: unknown): unknown {
  if ((forms === null)) {
    return stbl;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarSwPrescanExtras(rem, modPfx, kw, stbl);
    } else {
      const hn = al_str(head(f));
      const flen = xarProperListLen(f);
      if ((al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))) {
        const s1 = xarSwPrescanExtras(tail(tail(f)), stringDowncase(al_str(head(tail(f)))), kw, stbl);
        return xarSwPrescanExtras(rem, modPfx, kw, s1);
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
        const fkey = ((modPfx === null) ? stringDowncase(fraw) : (modPfx + "/" + stringDowncase(fraw)));
        const s1 = (al_truthy(isB) ? xarSwPutIn(stbl, "__sw_bfns", fkey, true) : stbl);
        const s2 = (al_truthy(hasRet) ? mapPut(s1, ("__t15_ret_" + fkey), rawRet) : s1);
        return xarSwPrescanExtras(rem, modPfx, kw, s2);
      } else if ((al_truthy(xarStrEq2(hn, "struct", "defstruct")) &&
        (flen >= 2n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const [_ssym, sraw, _tps] = xarSplitTypeHdr(head(tail(f)));
        const slow = stringDowncase(sraw);
        const menv = xarEnvWithMod(xarSwEnvEmpty(stbl), modPfx, new Map(), new Map());
        const sname = xarSwLookupPascal(sraw, menv, stbl, kw);
        const fields = xarStructFieldsCtx(f, stbl, new Map(), xarEnvToModCtx(menv));
        const fnms = xarSwCollectFieldNames(fields, kw, null);
        const mkey = ((modPfx === null) ? ("make-" + slow) : (modPfx + "/make-" + slow));
        const pkey = ((modPfx === null) ? (slow + "-p") : (modPfx + "/" + slow + "-p"));
        const s1 = xarSwPutIn(stbl, "__sw_ctors", mkey, [modPfx, sname, fnms]);
        const __th_1 = sname;
        const __th_2 = [modPfx, __th_1];
        const __th_3 = xarSwPutIn(s1, "__sw_preds", pkey, __th_2);
        const __th_4 = xarSwPrescanStructFields(modPfx, slow, sname, fnms, fields, kw, __th_3);
        return xarSwPrescanExtras(rem, modPfx, kw, __th_4);
      } else if ((al_equal(hn, "data") &&
        (flen >= 3n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const [_tsym, traw, _tps] = xarSplitTypeHdr(head(tail(f)));
        const menv = xarEnvWithMod(xarSwEnvEmpty(stbl), modPfx, new Map(), new Map());
        const tname = xarSwLookupPascal(traw, menv, stbl, kw);
        const tlow = stringDowncase(traw);
        const okey = ((modPfx === null) ? tlow : (modPfx + "/" + tlow));
        const s1 = xarSwPrescanDataVariants(tail(tail(f)), modPfx, tname, okey, kw, stbl);
        return xarSwPrescanExtras(rem, modPfx, kw, s1);
      } else {
        return xarSwPrescanExtras(rem, modPfx, kw, stbl);
      }
    }
  }
}

/** Emit the Swift header banner comment with function/struct/effect counts. */
// local
function xarSwRenderBanner(stats: unknown): string {
  const df = al_at(stats, 0n);
  const st = al_at(stats, 1n);
  const ef = al_at(stats, 2n);
  const eff = xarFormatEffects(stats);
  const effLine = ((eff === null) ? "" : ("// effects: " + eff + "\n"));
  return ("// Generated by alien-render --lang swift\n" + "// [Alien pure view (swift) | " + al_str(df) + " fns, " + al_str(st) + " structs | " + al_str(ef) + " effectful]\n" + effLine + "\n");
}

/** Full Swift rendering pipeline combining prescan, injective mangling, native struct/ADT lowering, and UTF-8 hygiene. */
export function xarRenderSwiftProgramFull(forms0: unknown, annotate: unknown, cases: unknown, docs: unknown): unknown {
  const r = (() => {
    const [forms, info] = xarT11Prepare(forms0, "swift");
    const stats = xarPrescanWithCases(forms, cases);
    const kw = xarSwBuildMangle(forms, al_at(stats, 7n));
    const stbl0 = xarT11Stbl(xarFixPascalCollisions(mapPut(al_at(stats, 7n), "__kw_swift", kw)), info, "swift");
    const stbl = xarSwPrescanExtras(forms, null, kw, stbl0);
    const env0 = xarSwEnvSeedTopDefs(forms, xarSwEnvEmpty(stbl), stbl);
    const banner = xarSwRenderBanner(stats);
    const body = xarSwRenderTopLoop(forms, stbl, annotate, env0, docs, "t:", 0n, null, 0n, null);
    const out = xarGoFixUtf8((banner + xarT18SwiftPrelude(body) + xarT21SwiftPrelude(body) + body));
    return [out, al_at(stats, 0n), al_at(stats, 1n), al_at(stats, 2n), xarCountLines(out)];
  })();
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n), al_at(r, 4n)];
}

