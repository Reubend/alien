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

/** Drop laws referencing any lexically shadowed symbol before proof verification. */
export function xaoFilterUnshadowedLawsLoop(laws: unknown, shadow: unknown, acc: unknown): unknown {
  if ((laws === null)) {
    return reverse(acc);
  } else {
    const law = head(laws);
    if ((al_truthy(xaoPatUsesShadowP(xaoLawLhs(law), shadow)) ||
      al_truthy(xaoPatUsesShadowP(xaoLawRhs(law), shadow)))) {
      return xaoFilterUnshadowedLawsLoop(tail(laws), shadow, acc);
    } else {
      return xaoFilterUnshadowedLawsLoop(tail(laws), shadow, cons(law, acc));
    }
  }
}

/** Filter the law list to only unshadowed laws, short-circuiting when the shadow map is empty. */
export function xaoFilterUnshadowedLaws(laws: unknown, shadow: unknown): unknown {
  if (((shadow === null) || (al_len(shadow) === 0n))) {
    return laws;
  } else {
    return xaoFilterUnshadowedLawsLoop(laws, shadow, null);
  }
}

/** Iterative pre-scan checking whether an expression calls any unshadowed law-indexed or constant-foldable operator so irrelevant expressions bypass e-graph building. */
export function xaoExprHasRelevantOpLoop(stk: unknown, relOps: unknown, shadow: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const cur = head(stk);
    const rem = tail(stk);
    if (((!pairp(cur)) ||
      (!symbolp(head(cur))) ||
      (!al_truthy(xaoProperListP(cur))) ||
      al_truthy(xaoSpecialOpaqueHeadP(head(cur))) ||
      shadow.has(head(cur)))) {
      return xaoExprHasRelevantOpLoop(rem, relOps, shadow);
    } else if (relOps.has(head(cur))) {
      return true;
    } else {
      return xaoExprHasRelevantOpLoop(xaoRevAppend(tail(cur), rem), relOps, shadow);
    }
  }
}

/** Root-to-lambda operator paths in pre-order (quoted data skipped), one reversed head list per literal lambda. */
export function xaoLambdaPathsLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const it = head(stk);
    const e = head(it);
    const path = tail(it);
    const rem = tail(stk);
    if (((!pairp(e)) || al_truthy(xaoFlFormP(e)))) {
      return xaoLambdaPathsLoop(rem, acc);
    } else if ((al_eq(head(e), sym("quote")) || al_eq(head(e), sym("quasiquote")))) {
      return xaoLambdaPathsLoop(rem, acc);
    } else {
      const p2 = cons((symbolp(head(e)) ? head(e) : sym("xao-call")), path);
      return xaoLambdaPathsLoop(xaoPushPathItems(e, p2, rem), (al_eq(head(e), sym("lambda")) ? cons(path, acc) : acc));
    }
  }
}

/** Push every element of a (possibly dotted) list with the same parent path onto the lambda-path worklist. */
export function xaoPushPathItems(xs: unknown, path: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaoPushPathItems(tail(xs), path, cons(cons(head(xs), path), stk));
  } else if ((xs === null)) {
    return stk;
  } else {
    return cons(cons(xs, path), stk);
  }
}

/**
 * A rewrite must not move, duplicate, drop or create a literal `(lambda ...)`: the compiler checks literal lambdas
 * statically in call heads, typed bindings and fn-typed arguments (and xa-try exempts them), so that can change compilation.
 */
export function xaoLambdaMovedP(expr: unknown, cand: unknown): boolean {
  return al_bool((!(al_equal(xaoLambdaPathsLoop([cons(expr, null)], null), xaoLambdaPathsLoop([cons(cand, null)], null)))));
}

/**
 * Heads whose slot 0 the compiler reads as a constructor tag: a quoted '__pvec / '__struct_* symbol or an ADT tag
 * number there makes the call a pvec, struct or data value statically.
 */
export function xaoVecLikeHeadP(h: unknown): boolean {
  return (
    al_eq(h, sym("vec")) ||
    (al_eq(h, sym("__xa_raw_f64_struct")) || al_eq(h, sym("__xa_raw_i64_struct")))
  );
}

/** Literal that may act as a constructor tag (number, string, float or quoted form); variables and calls never do. */
export function xaoTagLitP(x: unknown): boolean {
  if (pairp(x)) {
    return (al_eq(head(x), sym("quote")) ? true : xaoFlFormP(x));
  } else {
    return al_bool((!symbolp(x)));
  }
}

/** Printed keys of the literal slot-0 tags of every vec-like call (quoted data skipped), one per call. */
export function xaoVecTagsLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (((!pairp(e)) || al_truthy(xaoFlFormP(e)))) {
      return xaoVecTagsLoop(rem, acc);
    } else if ((al_eq(head(e), sym("quote")) || al_eq(head(e), sym("quasiquote")))) {
      return xaoVecTagsLoop(rem, acc);
    } else {
      return xaoVecTagsLoop(xaoPushVecOrPair(e, rem), (
        (al_truthy(xaoVecLikeHeadP(head(e))) && pairp(tail(e)) && al_truthy(xaoTagLitP(head(tail(e)))))
          ? cons(formatSexp(head(tail(e))), acc)
          : acc
      ));
    }
  }
}

/** Count how many times each key occurs in a list of strings. */
export function xaoCountKeys(ks: unknown, m: ReadonlyMap<string, bigint>): unknown {
  if ((ks === null)) {
    return m;
  } else {
    return xaoCountKeys(tail(ks), mapPut(m, head(ks), al_wrap((al_map_get_or(m, head(ks), 0n) + 1n))));
  }
}

/**
 * True when a rewrite puts a literal into the tag slot of more vec-like calls than before (F1: a folded '__pvec,
 * '__struct_* or ADT number would retype a plain (vec ...) and can break compilation).
 */
export function xaoVecTagCreatedP(expr: unknown, cand: unknown): boolean {
  const kc = xaoVecTagsLoop([cand], null);
  return (
    (!(kc === null))
      ? (() => {
        const me = xaoCountKeys(xaoVecTagsLoop([expr], null), new Map());
        const mc = xaoCountKeys(kc, new Map());
        return xaoSomeKeyGrewP(mapKeys(mc), mc, me);
      })()
      : null
  );
}

/** True when some key has a larger count in `mc` than in `me`. */
export function xaoSomeKeyGrewP(ks: unknown, mc: unknown, me: unknown): boolean {
  if ((ks === null)) {
    return null;
  } else if (((mc.get(head(ks)) ?? null) > al_map_get_or(me, head(ks), 0n))) {
    return true;
  } else {
    return xaoSomeKeyGrewP(tail(ks), mc, me);
  }
}

/** Keep a vec-like call's original slot-0 argument when its separate optimization produced a new literal (F1). */
export function xaoKeepVecTag(hd: unknown, args: unknown, oargs: unknown): unknown {
  if ((al_truthy(xaoVecLikeHeadP(hd)) &&
    pairp(args) &&
    pairp(oargs) &&
    al_truthy(xaoTagLitP(head(oargs))) &&
    (!(al_equal(head(oargs), head(args)))))) {
    return cons(head(args), tail(oargs));
  } else {
    return oargs;
  }
}

/**
 * Return the cheapest possible root member directly: only a leaf or zero-argument shift can cost 10.
 * The smallest node ID still wins ties, exactly as in extraction. All other candidates need relaxation.
 */
// local
function xaoCost10Member(nids: XaoIntList, raw: XaoRawTable, red: XaoIntSet, best: bigint): bigint {
  if ((nids === null)) {
    return best;
  } else {
    const nid = head(nids);
    if ((((best >= 0n) && (nid >= best)) || red.has(nid))) {
      return xaoCost10Member(tail(nids), raw, red, best);
    } else {
      const enode = xaoNdEnode((raw.get(nid) ?? null));
      return xaoCost10Member(tail(nids), raw, red, (
        (al_eq(head(enode), sym("leaf")) ||
          ((head(tail(tail(enode))) === null) &&
            (al_eq(head(tail(enode)), sym("fxshl")) || al_eq(head(tail(enode)), sym("fxshr")))))
          ? nid
          : best
      ));
    }
  }
}

/** Resolve the known lower bound without a whole-graph table; otherwise use normal cycle-safe extraction. */
// local
function xaoExtractRoot(rootNid: bigint, eg: readonly unknown[], impureFns: unknown, shadow: XaoShadowSet): [bigint, readonly unknown[]] {
  const cid = xaoFind(rootNid, xaoEgUf(eg));
  const best = xaoCost10Member((xaoEgClasses(eg).get(cid) ?? null), xaoEgRaw(eg), xaoEgReduced(eg), -1n);
  if ((best >= 0n)) {
    return [best, eg];
  } else {
    return xaoExtractBest(cid, xaoComputeCosts(eg), eg, new Map(), impureFns, shadow);
  }
}

/**
 * Run proof-carrying e-graph saturation on a single expression (with opaque subforms already optimized)
 * Returns (values opt-expr steps verified-p changed-p)
 */
export function xaoEgraphOptimizeSingle(expr: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown): unknown {
  return xaoEgraphOptimizeSingleK(expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, null);
}

/** E-graph optimization under root class `k` and effect/alias context `tctx`. */
export function xaoEgraphOptimizeSingleKCtx(expr: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, k: unknown, tctx: unknown): unknown {
  if (((maxIters <= 0n) ||
    (nodeCap <= 0n) ||
    (!pairp(expr)) ||
    (!symbolp(head(expr))) ||
    (!al_truthy(xaoProperListP(expr))) ||
    al_truthy(xaoSpecialOpaqueHeadP(head(expr))) ||
    shadow.has(head(expr)))) {
    return [expr, null, true, null];
  } else {
    const lawIdx = xaoEnsureLawIndex(laws);
    const litRules = al_at(lawIdx, 2n);
    const relOps = al_at(lawIdx, 3n);
    if (((litRules === null) && (!(al_truthy(xaoExprHasRelevantOpLoop([expr], relOps, shadow)))))) {
      return [expr, null, true, null];
    } else {
      const ares = (() => {
        const [rootNid, eg1] = xaoAddExpr(expr, xaoEgEmpty(), impureFns, shadow);
        const [_iters, eg2] = xaoSatLoopCtx(
        eg1,
        rootNid,
        lawIdx,
        0n,
        maxIters,
        nodeCap,
        impureFns,
        shadow,
        intVars,
        ((k === null) ? null : cons(rootNid, k)),
        tctx
      );
        if ((xaoEgPedges(eg2) === null)) {
          return null;
        } else {
          const [bestNid, eg3] = xaoExtractRoot(rootNid, eg2, impureFns, shadow);
          const nd = (xaoEgRaw(eg3).get(bestNid) ?? null);
          if ((nd === null)) {
            return null;
          } else {
            const cand = xaoNdExpr(nd);
            if ((al_equal(cand, expr) ||
              al_truthy(xaoLambdaMovedP(expr, cand)) ||
              al_truthy(xaoVecTagCreatedP(expr, cand)))) {
              return null;
            } else {
              const steps = xaoExplain(rootNid, bestNid, eg3);
              const ok = (
                (steps === null)
                  ? al_equal(expr, cand)
                  : xaoVerifyChainLoopKCtx(expr, cand, steps, al_at(lawIdx, 4n), impureFns, shadow, intVars, k, tctx)
              );
              if (al_truthy(ok)) {
                return [cand, steps];
              } else {
                return 0n;
              }
            }
          }
        }
      })();
      if ((ares === null)) {
        return [expr, null, true, null];
      } else if (vecp(ares)) {
        return [al_at(ares, 0n), al_at(ares, 1n), true, true];
      } else {
        return [expr, null, null, null];
      }
    }
  }
}

/** E-graph optimization where k (nil or the declared return class) marks expr as a def body root for the root exception. */
export function xaoEgraphOptimizeSingleK(expr: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, k: unknown): unknown {
  return xaoEgraphOptimizeSingleKCtx(expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, k, null);
}

/**
 * Recursive bottom-up optimizer preserving quote, let/let* bindings, lambda params,
 * mv-let vars, case keys, setq target, etc., while tracking lexical shadowing, types & proof certs.
 * Extract non-nil per-binding proof certificates from a list of let/let* binding cert records.
 */
export function xaoBcertsPcerts(bcerts: unknown, acc: unknown): unknown {
  if ((bcerts === null)) {
    return reverse(acc);
  } else {
    const bc = head(bcerts);
    if (((!(bc === null)) && (!(al_at(bc, 3n) === null)))) {
      return xaoBcertsPcerts(tail(bcerts), cons(al_at(bc, 3n), acc));
    } else {
      return xaoBcertsPcerts(tail(bcerts), acc);
    }
  }
}

/** Remove any variables mutated by `setq` inside `expr` from the known-integer-variable map (preserving `'non-int` guards). */
export function xaoDropSetqIv(expr: unknown, hasSetq: unknown, iv: unknown): unknown {
  if (((hasSetq === null) || (al_len(iv) === 0n))) {
    return iv;
  } else {
    return xaoIntvarsDelMutSyms(xaoCollectSetqVars(expr, null), iv);
  }
}

/** Remove variables mutated by `setq` across a list of expressions from the known-integer-variable map (preserving `'non-int` guards). */
export function xaoDropSetqIvList(exprs: unknown, hasSetq: unknown, iv: unknown): unknown {
  if (((hasSetq === null) || (al_len(iv) === 0n))) {
    return iv;
  } else {
    return xaoIntvarsDelMutSyms(xaoCollectSetqVarsList(exprs, null), iv);
  }
}

/** Depth-bounded sequence optimizer invalidating type facts after any setq. */
export function xaoOptExprListD(exprs: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, depth: bigint, acc: unknown, certs: unknown, allOk: unknown, anyChg: unknown): unknown {
  if ((exprs === null)) {
    return [reverse(acc), allOk, anyChg, reverse(certs)];
  } else {
    const [oe, steps, ok, chg, pcert] = xaoOptimizeExprRecD(head(exprs), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth);
    const iv1 = xaoDropSetqIv(head(exprs), hasSetq, intVars);
    return xaoOptExprListD(tail(exprs), laws, maxIters, nodeCap, impureFns, shadow, iv1, hasSetq, epset, depth, cons(oe, acc), cons(pcert, certs), (al_truthy(allOk) ? ok : null), (al_truthy(anyChg) ? anyChg : chg));
  }
}

/** Optimize a sequence of expressions in order while invalidating type facts after any setq. */
export function xaoOptExprList(exprs: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, acc: unknown, certs: unknown, allOk: unknown, anyChg: unknown): unknown {
  return xaoOptExprListD(exprs, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, 0n, acc, certs, allOk, anyChg);
}

/** Optimize parallel let/par-let binding RHS expressions and collect per-binding proof certs. */
export function xaoOptBindings(binds: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, depth: bigint, acc: unknown, bcerts: unknown, allOk: unknown, anyChg: unknown): unknown {
  if ((binds === null)) {
    return [reverse(acc), allOk, anyChg, reverse(bcerts)];
  } else {
    const b = head(binds);
    if ((pairp(b) && al_truthy(xaoListLenEqFast(b, 2n)))) {
      const [ov, steps, ok, chg, pcert] = xaoOptimizeExprRecD(head(tail(b)), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth);
      const iv1 = xaoDropSetqIv(head(tail(b)), hasSetq, intVars);
      const bc = [xaoBindVarSym(b), head(tail(b)), ov, pcert, head(b)];
      return xaoOptBindings(tail(binds), laws, maxIters, nodeCap, impureFns, shadow, iv1, hasSetq, epset, depth, cons([head(b), ov], acc), cons(bc, bcerts), (al_truthy(allOk) ? ok : null), (al_truthy(anyChg) ? anyChg : chg));
    } else {
      return xaoOptBindings(tail(binds), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth, cons(b, acc), cons(null, bcerts), allOk, anyChg);
    }
  }
}

/** Optimize sequential let* binding RHSes while incrementally updating lexical shadow and type maps. */
export function xaoOptLetstarBindings(binds: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, muts: unknown, depth: bigint, acc: unknown, bcerts: unknown, allOk: unknown, anyChg: unknown): unknown {
  if ((binds === null)) {
    return [reverse(acc), shadow, intVars, [allOk, anyChg, reverse(bcerts)]];
  } else {
    const b = head(binds);
    if ((pairp(b) && al_truthy(xaoListLenEqFast(b, 2n)))) {
      const [ov, steps, ok, chg, pcert] = xaoOptimizeExprRecD(head(tail(b)), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth);
      const nb = [head(b), ov];
      const vs = xaoBindVarSym(nb);
      const sh1 = ((vs === null) ? shadow : mapPut(shadow, vs, true));
      const iv0 = xaoDropSetqIv(head(tail(b)), hasSetq, intVars);
      const iv1 = (
        (muts === null)
          ? xaoBindUpdateIntvarsCtx(nb, shadow, iv0, epset)
          : xaoIntvarsDelMutSyms(muts, xaoBindUpdateIntvarsCtx(nb, shadow, iv0, epset))
      );
      const bc = [vs, head(tail(b)), ov, pcert, head(b)];
      return xaoOptLetstarBindings(tail(binds), laws, maxIters, nodeCap, impureFns, sh1, iv1, hasSetq, epset, muts, depth, cons(nb, acc), cons(bc, bcerts), (al_truthy(allOk) ? ok : null), (al_truthy(anyChg) ? anyChg : chg));
    } else {
      return xaoOptLetstarBindings(tail(binds), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, muts, depth, cons(b, acc), cons(null, bcerts), allOk, anyChg);
    }
  }
}

/**
 * Symbols the compiler reads as a cond catch-all test (t, else, otherwise when not bound): a rewritten test must
 * never become one, since an unbound `else` is an error as an expression but a catch-all as a test.
 */
export function xaoCondMarkerP(x: unknown): boolean {
  return (
    symbolp(x)
      ? (() => {
        const s = stringDowncase(al_str(x));
        return (al_equal(s, "t") || (al_equal(s, "else") || al_equal(s, "otherwise")));
      })()
      : null
  );
}

/** The match/recv-match guard marker (`:when`, compared case-insensitively like the compiler). */
export function xaoWhenKwP(x: unknown): boolean {
  return (symbolp(x) && al_equal(stringDowncase(al_str(x)), ":when"));
}

/**
 * Guardless clause body after optimization: a first form rewritten into the `:when` marker would be re-read as a
 * guard, so the original first form (never `:when` in a valid guardless clause) is put back.
 */
export function xaoGuardlessBodyFix(body: unknown, obody: unknown): unknown {
  if ((pairp(obody) && al_truthy(xaoWhenKwP(head(obody))) && (!al_truthy(xaoWhenKwP(head(body)))))) {
    return cons(head(body), tail(obody));
  } else {
    return obody;
  }
}

/** Optimize cond clause tests and bodies while preserving else/t markers and tracking setq mutations. */
export function xaoOptCondClauses(clauses: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, depth: bigint, acc: unknown, certs: unknown, allOk: unknown, anyChg: unknown): unknown {
  if ((clauses === null)) {
    return [reverse(acc), allOk, anyChg, [sym("opaque"), certs]];
  } else {
    const cl = head(clauses);
    if ((pairp(cl) && al_truthy(xaoProperListP(cl)))) {
      const iv1 = xaoDropSetqIvList(cl, hasSetq, intVars);
      if ((pairp(tail(cl)) && (al_eq(head(cl), sym("else")) || al_eq(head(cl), true)))) {
        const [obody, ok, chg, bcerts] = xaoOptExprListD(tail(cl), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth, null, null, true, null);
        return xaoOptCondClauses(tail(clauses), laws, maxIters, nodeCap, impureFns, shadow, iv1, hasSetq, epset, depth, cons(cons(head(cl), obody), acc), xaoAppendFast(bcerts, certs), (al_truthy(allOk) ? ok : null), (al_truthy(anyChg) ? anyChg : chg));
      } else {
        const [ocl0, ok, chg0, ccerts] = xaoOptExprListD(cl, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth, null, null, true, null);
        const ocl = (
          ((!(al_equal(head(ocl0), head(cl)))) && al_truthy(xaoCondMarkerP(head(ocl0))))
            ? cons(head(cl), tail(ocl0))
            : ocl0
        );
        const chg = (al_truthy(chg0) ? (al_eq(ocl, ocl0) || al_bool((!(al_equal(ocl, cl))))) : null);
        const ccerts1 = (al_eq(ocl, ocl0) ? ccerts : cons(null, tail(ccerts)));
        return xaoOptCondClauses(tail(clauses), laws, maxIters, nodeCap, impureFns, shadow, iv1, hasSetq, epset, depth, cons(ocl, acc), xaoAppendFast(ccerts1, certs), (al_truthy(allOk) ? ok : null), (al_truthy(anyChg) ? anyChg : chg));
      }
    } else {
      return xaoOptCondClauses(tail(clauses), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth, cons(cl, acc), certs, allOk, anyChg);
    }
  }
}

/** Optimize case branch bodies while keeping literal dispatch keys untouched. */
export function xaoOptCaseClauses(clauses: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, depth: bigint, acc: unknown, certs: unknown, allOk: unknown, anyChg: unknown): unknown {
  if ((clauses === null)) {
    return [reverse(acc), allOk, anyChg, [sym("opaque"), certs]];
  } else {
    const cl = head(clauses);
    if ((pairp(cl) && al_truthy(xaoProperListP(cl)) && pairp(tail(cl)))) {
      const [obody, ok, chg, bcerts] = xaoOptExprListD(tail(cl), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth, null, null, true, null);
      return xaoOptCaseClauses(tail(clauses), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth, cons(cons(head(cl), obody), acc), xaoAppendFast(bcerts, certs), (al_truthy(allOk) ? ok : null), (al_truthy(anyChg) ? anyChg : chg));
    } else {
      return xaoOptCaseClauses(tail(clauses), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth, cons(cl, acc), certs, allOk, anyChg);
    }
  }
}

/**
 * Optimize a pattern clause without leaking pattern bindings or guard mutations into adjacent clauses; `scrut` and
 * `scrut-k` supply the scrutinee expression and kind used to taint pattern binders against declared ADT/struct fields.
 */
// local
function xaoOptPatternClause(cl: unknown, scrut: unknown, laws: unknown, maxIters: bigint, nodeCap: bigint, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: boolean, epset: unknown, scrutK: unknown, depth: bigint): unknown {
  const [pat, hasG, guard, body, wkw] = xaoSplitMatchClause(cl);
  const [opat, ok0, chgP, pcerts] = xaoT18OptPatD(pat, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth);
  const ivD = xaoDropSetqIvList(xaoT18CollectPatDflts(pat, null), hasSetq, intVars);
  const pvars = xaoCollectMatchPatVars(pat, null);
  const csh = xaoShadowAddSyms(pvars, shadow);
  const civ = xaoMatchClauseIv(pat, scrut, scrutK, shadow, ivD, epset);
  if (al_truthy(hasG)) {
    const [og, _gs, ok1, chg1, gpc] = xaoOptimizeExprRecD(guard, laws, maxIters, nodeCap, impureFns, csh, civ, hasSetq, epset, depth);
    const civ1 = xaoDropSetqIv(guard, hasSetq, civ);
    const [obody, ok2, chg2, bcerts] = xaoOptExprListD(body, laws, maxIters, nodeCap, impureFns, csh, civ1, hasSetq, epset, depth, null, null, true, null);
    return [cons(opat, cons(wkw, cons(og, obody))), (al_truthy(ok0) ? (al_truthy(ok1) ? ok2 : null) : null), (al_truthy(chgP) ? chgP : (al_truthy(chg1) ? chg1 : chg2)), xaoAppendFast(pcerts, cons(gpc, bcerts))];
  } else {
    const [obody0, ok, chg0, bcerts] = xaoOptExprListD(body, laws, maxIters, nodeCap, impureFns, csh, civ, hasSetq, epset, depth, null, null, true, null);
    const obody = xaoGuardlessBodyFix(body, obody0);
    const chgB = (al_truthy(chg0) ? (al_eq(obody, obody0) || al_bool((!(al_equal(obody, body))))) : null);
    const bcerts1 = (al_eq(obody, obody0) ? bcerts : cons(null, tail(bcerts)));
    return [cons(opat, obody), (al_truthy(ok0) ? ok : null), (al_truthy(chgP) ? chgP : chgB), xaoAppendFast(pcerts, bcerts1)];
  }
}

/** Optimize a receive timeout before its body so assignments in the timeout invalidate body type facts. */
// local
function xaoOptTimeoutClause(cl: unknown, laws: unknown, maxIters: bigint, nodeCap: bigint, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: boolean, epset: unknown, depth: bigint): unknown {
  const a0 = head(cl);
  if (pairp(tail(a0))) {
    const [oto, _ts, ok1, chg1, tpc] = xaoOptimizeExprRecD(head(tail(a0)), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth);
    const iv1 = xaoDropSetqIv(head(tail(a0)), hasSetq, intVars);
    const [obody, ok2, chg2, bcerts] = xaoOptExprListD(tail(cl), laws, maxIters, nodeCap, impureFns, shadow, iv1, hasSetq, epset, depth, null, null, true, null);
    return [cons(cons(head(a0), cons(oto, tail(tail(a0)))), obody), (al_truthy(ok1) ? ok2 : null), (al_truthy(chg1) ? chg1 : chg2), cons(tpc, bcerts)];
  } else {
    const [obody, ok, chg, bcerts] = xaoOptExprListD(tail(cl), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth, null, null, true, null);
    return [cons(a0, obody), ok, chg, bcerts];
  }
}

/** Traverse match and receive clauses in source order, keeping opaque certificate order and malformed clauses intact. */
// local
function xaoOptPatternClauses(clauses: unknown, scrut: unknown, laws: unknown, maxIters: bigint, nodeCap: bigint, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: boolean, epset: unknown, recv: boolean, scrutK: unknown, depth: bigint, acc: unknown, certs: unknown, allOk: boolean, anyChg: boolean): unknown {
  if ((clauses === null)) {
    return [reverse(acc), allOk, anyChg, [sym("opaque"), certs]];
  } else {
    const cl = head(clauses);
    const [out, ok, chg, localCerts] = ((!(pairp(cl) && al_truthy(xaoProperListP(cl)))) ? [cl, true, null, null] : ((al_truthy(recv) &&
  pairp(head(cl)) &&
  symbolp(head(head(cl))) &&
  al_equal(stringDowncase(al_str(head(head(cl)))), ":after")) ? xaoOptTimeoutClause(cl, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth) : (pairp(tail(cl)) ? xaoOptPatternClause(cl, scrut, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, scrutK, depth) : [cl, true, null, null])));
    return xaoOptPatternClauses(tail(clauses), scrut, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, recv, scrutK, depth, cons(out, acc), xaoAppendFast(localCerts, certs), (al_truthy(allOk) ? ok : null), (al_truthy(anyChg) ? anyChg : chg));
  }
}

/** Match patterns inherit the caller's scrutinee expression and classification. */
export function xaoOptMatchClauses(clauses: unknown, scrut: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, scrutK: unknown, depth: bigint, acc: unknown, certs: unknown, allOk: unknown, anyChg: unknown): unknown {
  return xaoOptPatternClauses(clauses, scrut, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, null, scrutK, depth, acc, certs, allOk, anyChg);
}

/** Actor messages may be any value including BigInts, and only receive allows an `:after` timeout clause. */
export function xaoOptRecvClauses(clauses: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, depth: bigint, acc: unknown, certs: unknown, allOk: unknown, anyChg: unknown): unknown {
  return xaoOptPatternClauses(clauses, null, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, true, sym("num"), depth, acc, certs, allOk, anyChg);
}

/**
 * Single-pass classification of a regular call's subexpressions:
 *   0 = no special/shadowed descendant AND no relevant law/const-fold op (skip completely!)
 *   1 = no special/shadowed descendant, HAS relevant op (run e-graph directly)
 *   2 = HAS special/shadowed descendant (optimize children bottom-up first)
 */
export function xaoClassifyExprLoop(stk: unknown, relOps: unknown, shadow: unknown, hasRel: unknown): unknown {
  if ((stk === null)) {
    if (al_truthy(hasRel)) {
      return 1n;
    } else {
      return 0n;
    }
  } else {
    const cur = head(stk);
    const rem = tail(stk);
    if ((!pairp(cur))) {
      return xaoClassifyExprLoop(rem, relOps, shadow, hasRel);
    } else {
      const hd = head(cur);
      if ((!symbolp(hd))) {
        return 2n;
      } else if (al_eq(hd, sym("quote"))) {
        return xaoClassifyExprLoop(rem, relOps, shadow, hasRel);
      } else if ((al_truthy(xaoSpecialOpaqueHeadP(hd)) || shadow.has(hd))) {
        return 2n;
      } else if (al_truthy(xaoProperListP(tail(cur)))) {
        return xaoClassifyExprLoop(xaoRevAppend(tail(cur), rem), relOps, shadow, (al_truthy(hasRel) ? hasRel : al_bool(relOps.has(hd))));
      } else {
        return 2n;
      }
    }
  }
}

/** Depth-bounded bottom-up AST optimizer without root return-class exception. */
export function xaoOptimizeExprRecD(expr: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, depth: bigint): unknown {
  return xaoOptimizeExprRecKD(expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, null, depth);
}

/** Bottom-up AST optimizer preserving special forms, lexical shadowing, setq invalidation, effect scope, and proof certs. */
export function xaoOptimizeExprRec(expr: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown): unknown {
  return xaoOptimizeExprRecKD(expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, null, 0n);
}

/**
 * xao-optimize-expr-rec where root-k (nil or a declared return class) applies the root exception to expr itself only;
 * every nested call goes through xao-optimize-expr-rec-d, so no subexpression can narrow.
 */
export function xaoOptimizeExprRecK(expr: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, rootK: unknown): unknown {
  return xaoOptimizeExprRecKD(expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, rootK, 0n);
}

/** Depth-bounded implementation of xao-optimize-expr-rec-k (leaves expressions past depth 256 verbatim without stack overflow). */
export function xaoOptimizeExprRecKD(expr: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, rootK: unknown, depth: bigint): unknown {
  if (((depth >= 256n) || (!pairp(expr)) || (!al_truthy(xaoProperListP(expr))))) {
    return [expr, null, true, null, null];
  } else {
    const hd = head(expr);
    const nd = al_wrap((depth + 1n));
    if ((!symbolp(hd))) {
      const iv1 = xaoDropSetqIv(hd, hasSetq, intVars);
      const [oargs, ok2, chg2, acerts] = xaoOptExprListD(tail(expr), laws, maxIters, nodeCap, impureFns, shadow, iv1, hasSetq, epset, nd, null, null, true, null);
      return [(al_truthy(chg2) ? cons(hd, oargs) : expr), null, ok2, chg2, (al_truthy(chg2) ? [sym("opaque"), cons(null, acerts)] : null)];
    } else if ((al_eq(hd, sym("quote")) ||
      al_eq(hd, sym("quasiquote")) ||
      al_eq(hd, sym("unquote")) ||
      al_eq(hd, sym("unquote-splicing")))) {
      return [expr, null, true, null, null];
    } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) && (xaoProperListLen(expr) >= 3n))) {
      return xaoOptRecLet(hd, expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd);
    } else if (al_eq(hd, sym("pack-dyn"))) {
      return xaoT18bOptPackD(expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd);
    } else if (al_eq(hd, sym("par-let"))) {
      return [expr, null, true, null, null];
    } else if ((al_eq(hd, sym("future")) && al_truthy(xaoListLenEqFast(expr, 2n)))) {
      const [obody, _fsteps, ok, chg, fpc] = xaoOptimizeExprRecD(head(tail(expr)), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd);
      return [(al_truthy(chg) ? [sym("future"), obody] : expr), null, ok, chg, (al_truthy(chg) ? [sym("opaque"), [fpc]] : null)];
    } else if (al_eq(hd, sym("future"))) {
      return [expr, null, true, null, null];
    } else if (al_eq(hd, sym("->>"))) {
      return [expr, null, true, null, null];
    } else if ((al_eq(hd, sym("let*")) && (xaoProperListLen(expr) >= 3n))) {
      return xaoOptRecLetstar(expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd);
    } else if (al_eq(hd, sym("lambda"))) {
      return xaoOptRecLambda(expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd);
    } else if ((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind")))) {
      if ((!((xaoProperListLen(expr) >= 4n) &&
        al_truthy(xaoProperListP(head(tail(expr)))) &&
        al_truthy(xaoValidTypedBindersWithP(head(tail(expr)), epset))))) {
        return [expr, null, true, null, null];
      } else {
        const [orhs, rsteps, ok1, chg1, rpc] = xaoOptimizeExprRecD(nth(2n, expr), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd);
        const bsh = xaoShadowAddParams(head(tail(expr)), shadow);
        const iv0 = xaoDropSetqIv(nth(2n, expr), hasSetq, intVars);
        const biv = xaoBindUpdateMvIntvars(head(tail(expr)), nth(2n, expr), shadow, intVars, iv0, epset);
        const [obody, ok2, chg2, bcerts] = xaoOptExprListD(tail(tail(tail(expr))), laws, maxIters, nodeCap, impureFns, bsh, biv, hasSetq, epset, nd, null, null, true, null);
        const anyc = (al_truthy(chg1) ? chg1 : chg2);
        return [(al_truthy(anyc) ? cons(hd, cons(head(tail(expr)), cons(orhs, obody))) : expr), null, (al_truthy(ok1) ? ok2 : null), anyc, (al_truthy(anyc) ? [sym("opaque"), cons(rpc, bcerts)] : null)];
      }
    } else if (al_eq(hd, sym("cond"))) {
      const [ocl, ok, chg, cpc] = xaoOptCondClauses(tail(expr), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd, null, null, true, null);
      return [(al_truthy(chg) ? cons(sym("cond"), ocl) : expr), null, ok, chg, (al_truthy(chg) ? cpc : null)];
    } else if ((al_eq(hd, sym("case")) && (xaoProperListLen(expr) >= 2n))) {
      const [oscrut, ssteps, ok1, chg1, spc] = xaoOptimizeExprRecD(head(tail(expr)), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd);
      const civ = xaoDropSetqIv(head(tail(expr)), hasSetq, intVars);
      const [ocl, ok2, chg2, cpc] = xaoOptCaseClauses(tail(tail(expr)), laws, maxIters, nodeCap, impureFns, shadow, civ, hasSetq, epset, nd, null, null, true, null);
      const anyc = (al_truthy(chg1) ? chg1 : chg2);
      return [(al_truthy(anyc) ? cons(sym("case"), cons(oscrut, ocl)) : expr), null, (al_truthy(ok1) ? ok2 : null), anyc, (al_truthy(anyc) ? [sym("opaque"), [spc, cpc]] : null)];
    } else if ((al_eq(hd, sym("match")) && (xaoProperListLen(expr) >= 2n))) {
      const [oscrut, ssteps, ok1, chg1, spc] = xaoOptimizeExprRecD(head(tail(expr)), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd);
      const scrutK = xaoScrutineePvarKindCtx(
        head(tail(expr)),
        xaoExprMayBeNonIntCtxP(head(tail(expr)), shadow, intVars, epset),
        shadow,
        intVars,
        epset
      );
      const iv0 = xaoDropSetqIv(head(tail(expr)), hasSetq, intVars);
      const [ocl, ok2, chg2, cpc] = xaoOptMatchClauses(tail(tail(expr)), head(tail(expr)), laws, maxIters, nodeCap, impureFns, shadow, iv0, hasSetq, epset, scrutK, nd, null, null, true, null);
      const anyc = (al_truthy(chg1) ? chg1 : chg2);
      return [(al_truthy(anyc) ? cons(sym("match"), cons(oscrut, ocl)) : expr), null, (al_truthy(ok1) ? ok2 : null), anyc, (al_truthy(anyc) ? [sym("opaque"), [spc, cpc]] : null)];
    } else if ((al_eq(hd, sym("recv-match")) && (xaoProperListLen(expr) >= 1n))) {
      const [ocl, ok, chg, cpc] = xaoOptRecvClauses(tail(expr), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd, null, null, true, null);
      return [(al_truthy(chg) ? cons(sym("recv-match"), ocl) : expr), null, ok, chg, (al_truthy(chg) ? cpc : null)];
    } else if ((al_eq(hd, sym("if-some")) || al_eq(hd, sym("when-some")))) {
      return xaoT18OptSome(hd, expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd);
    } else if ((al_eq(hd, sym("if-match")) || al_eq(hd, sym("when-match")))) {
      return xaoT18OptIfmatch(hd, expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd);
    } else if ((al_eq(hd, sym("module")) || al_eq(hd, sym("import")))) {
      return [expr, null, true, null, null];
    } else if (al_eq(hd, sym("while"))) {
      const ivW = xaoDropSetqIvList(tail(expr), hasSetq, intVars);
      const [oargs, ok, chg, certs] = xaoOptExprListD(tail(expr), laws, maxIters, nodeCap, impureFns, shadow, ivW, hasSetq, epset, nd, null, null, true, null);
      return [(al_truthy(chg) ? cons(sym("while"), oargs) : expr), null, ok, chg, (al_truthy(chg) ? [sym("opaque"), certs] : null)];
    } else if ((al_eq(hd, sym("progn")) ||
      al_eq(hd, sym("with-arena")) ||
      al_eq(hd, sym("catch-return")) ||
      al_eq(hd, sym("return-val")))) {
      const [oargs, ok, chg, certs] = xaoOptExprListD(tail(expr), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd, null, null, true, null);
      return [(al_truthy(chg) ? cons(hd, oargs) : expr), null, ok, chg, (al_truthy(chg) ? [sym("opaque"), certs] : null)];
    } else if ((al_eq(hd, sym("setq")) && al_truthy(xaoListLenEqFast(expr, 3n)))) {
      const [ov, vsteps, ok, chg, vpc] = xaoOptimizeExprRecD(nth(2n, expr), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd);
      return [(al_truthy(chg) ? [sym("setq"), head(tail(expr)), ov] : expr), null, ok, chg, (al_truthy(chg) ? [sym("opaque"), [vpc]] : null)];
    } else if (al_eq(hd, sym("defvar"))) {
      return [expr, null, true, null, null];
    } else if (shadow.has(hd)) {
      const [oargs0, ok, chg0, certs0] = xaoOptExprListD(tail(expr), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd, null, null, true, null);
      const oargs = xaoKeepVecTag(hd, tail(expr), oargs0);
      const chg = (al_truthy(chg0) ? al_bool((!(al_equal(oargs, tail(expr))))) : null);
      const certs = (al_eq(oargs, oargs0) ? certs0 : cons(null, tail(certs0)));
      return [(al_truthy(chg) ? cons(hd, oargs) : expr), null, ok, chg, (al_truthy(chg) ? [sym("opaque"), certs] : null)];
    } else {
      return xaoOptRecApp(hd, expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, rootK, nd);
    }
  }
}

/**
 * xao-optimize-expr-rec-k-d arm for let/par-let: optimizes the bindings and then the body under the parallel
 * binding envs, returning (values expr steps ok changed cert) with a let cert when the shape allows it.
 */
export function xaoOptRecLet(hd: unknown, expr: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, depth: bigint): unknown {
  if ((!(al_truthy(xaoProperListP(head(tail(expr)))) &&
    al_truthy(xaoValidLetBindsWithP(head(tail(expr)), null, epset))))) {
    return [expr, null, true, null, null];
  } else {
    const muts = (
      al_truthy(hasSetq)
        ? xaoCollectSetqVarsList(tail(tail(expr)), xaoBindsRhsSetqSyms(head(tail(expr)), null))
        : null
    );
    const iv0 = ((muts === null) ? intVars : xaoIntvarsDelMutSyms(muts, intVars));
    const [obinds, ok1, chg1, bcerts] = xaoOptBindings(head(tail(expr)), laws, maxIters, nodeCap, impureFns, shadow, iv0, hasSetq, epset, depth, null, null, true, null);
    const [bsh, biv0] = xaoLetUpdateEnvsCtx(obinds, shadow, iv0, shadow, iv0, epset);
    const biv = ((muts === null) ? biv0 : xaoIntvarsDelMutSyms(muts, biv0));
    const [obody, ok2, chg2, bodyCerts] = xaoOptExprListD(tail(tail(expr)), laws, maxIters, nodeCap, impureFns, bsh, biv, hasSetq, epset, depth, null, null, true, null);
    const anyc = (al_truthy(chg1) ? chg1 : chg2);
    const pc = ((!al_truthy(anyc)) ? null : ((al_eq(hd, sym("let")) &&
      al_truthy(xaoListLenEqFast(obody, 1n)) &&
      al_truthy(xaoValidLetBindsWithP(head(tail(expr)), null, epset))) ? [sym("let"), bcerts, head(bodyCerts)] : [sym("opaque"), xaoAppendFast(xaoBcertsPcerts(bcerts, null), bodyCerts)]));
    return [(al_truthy(anyc) ? cons(hd, cons(obinds, obody)) : expr), null, (al_truthy(ok1) ? ok2 : null), anyc, pc];
  }
}

/**
 * xao-optimize-expr-rec-k-d arm for let*: optimizes the bindings sequentially and the body under the final
 * envs, returning (values expr steps ok changed cert) with a let* cert when the shape allows it.
 */
export function xaoOptRecLetstar(expr: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, depth: bigint): unknown {
  if ((!(al_truthy(xaoProperListP(head(tail(expr)))) &&
    al_truthy(xaoValidLetBindsWithP(head(tail(expr)), null, epset))))) {
    return [expr, null, true, null, null];
  } else {
    const muts = (
      al_truthy(hasSetq)
        ? xaoCollectSetqVarsList(tail(tail(expr)), xaoBindsRhsSetqSyms(head(tail(expr)), null))
        : null
    );
    const iv0 = ((muts === null) ? intVars : xaoIntvarsDelMutSyms(muts, intVars));
    const [obinds, bsh, biv, binfo] = xaoOptLetstarBindings(head(tail(expr)), laws, maxIters, nodeCap, impureFns, shadow, iv0, hasSetq, epset, muts, depth, null, null, true, null);
    const ok1 = al_at(binfo, 0n);
    const chg1 = al_at(binfo, 1n);
    const bcerts = al_at(binfo, 2n);
    const [obody, ok2, chg2, bodyCerts] = xaoOptExprListD(tail(tail(expr)), laws, maxIters, nodeCap, impureFns, bsh, biv, hasSetq, epset, depth, null, null, true, null);
    const anyc = (al_truthy(chg1) ? chg1 : chg2);
    const pc = ((!al_truthy(anyc)) ? null : ((al_truthy(xaoListLenEqFast(obody, 1n)) &&
      al_truthy(xaoValidLetBindsWithP(head(tail(expr)), null, epset))) ? [sym("let*"), bcerts, head(bodyCerts)] : [sym("opaque"), xaoAppendFast(xaoBcertsPcerts(bcerts, null), bodyCerts)]));
    return [(al_truthy(anyc) ? cons(sym("let*"), cons(obinds, obody)) : expr), null, (al_truthy(ok1) ? ok2 : null), anyc, pc];
  }
}

/**
 * xao-optimize-expr-rec-k-d arm for lambda: optimizes the body under the param-shadowed envs and never lets a
 * rewritten first body form be re-read as a -> return annotation.
 */
export function xaoOptRecLambda(expr: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, depth: bigint): unknown {
  const [lok, params, rpre, body] = xaoSplitLambdaPartsWith(expr, epset);
  if ((lok === null)) {
    return [expr, null, true, null, null];
  } else {
    const psh = xaoShadowAddParams(params, shadow);
    const piv0 = xaoIntvarsUpdateBinderParamsAl(params, intVars, xaoTctxCallerAliases(epset));
    const piv = xaoDropSetqIvList(body, hasSetq, piv0);
    const [obody0, ok, chg0, certs0] = xaoOptExprListD(body, laws, maxIters, nodeCap, impureFns, psh, piv, hasSetq, epset, depth, null, null, true, null);
    const hijack = (
      al_truthy(chg0)
        ? (
          al_bool((rpre === null)) &&
          (
            pairp(obody0) &&
            (
              symbolp(head(obody0)) &&
              (
                al_equal(stringDowncase(al_str(head(obody0))), "->") &&
                al_bool((!(symbolp(head(body)) && al_equal(stringDowncase(al_str(head(body))), "->"))))
              )
            )
          )
        )
        : null
    );
    const obody = (al_truthy(hijack) ? cons(head(body), tail(obody0)) : obody0);
    const chg = (
      al_truthy(chg0)
        ? (al_bool((!al_truthy(hijack))) || al_bool((!(al_equal(obody, body)))))
        : null
    );
    const certs = (al_truthy(hijack) ? (al_truthy(chg) ? cons(null, tail(certs0)) : null) : certs0);
    return [(al_truthy(chg) ? cons(sym("lambda"), cons(params, xaoAppendFast(rpre, obody))) : expr), null, ok, chg, (al_truthy(chg) ? [sym("opaque"), certs] : null)];
  }
}

/** True when list `xs` has strictly more than `lim` elements without computing its full length. */
// local
function xaoListLenGtP(xs: unknown, lim: bigint): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if ((lim <= 0n)) {
    return true;
  } else {
    return xaoListLenGtP(tail(xs), al_wrap((lim - 1n)));
  }
}

/** True when any directed rule in `drs` has a root pattern matching `arity` arguments. */
// local
function xaoDrListArityP(drs: readonly (readonly unknown[])[], arity: bigint): boolean {
  if ((drs === null)) {
    return null;
  } else if (al_truthy((() => {
    const pat = al_at(head(drs), 2n);
    return (pairp(pat) ? (al_eq(head(pat), sym("papp")) ? xaoListLenEq(nth(2n, pat), arity) : null) : null);
  })())) {
    return true;
  } else {
    return xaoDrListArityP(tail(drs), arity);
  }
}

/** True when a call `(hd a1 ... aN)` can match any directed rule or root constant-fold pass at its own head. */
// local
function xaoRootCanMatchP(hd: unknown, arity: bigint, lawIdx: unknown, rootK: unknown): boolean {
  return al_or(
    (
      (arity === 2n)
        ? al_or(
          xaoConstFoldOpP(hd),
          () => (
            al_eq(rootK, sym("i64")) &&
            (al_eq(hd, sym("+")) || (al_eq(hd, sym("-")) || al_eq(hd, sym("*"))))
          )
        )
        : null
    ),
    () => xaoDrListArityP(al_map_get_or(al_at(lawIdx, 1n), hd, null), arity)
  );
}

/**
 * xao-optimize-expr-rec-k-d arm for a regular call: classifies special descendants and relevant law ops, then
 * optimizes args and runs the e-graph on the rebuilt call (root-k applies to this root only).
 */
export function xaoOptRecApp(hd: unknown, expr: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, rootK: unknown, depth: bigint): unknown {
  const lawIdx = xaoEnsureLawIndex(laws);
  const litRules = al_at(lawIdx, 2n);
  const relOps = al_at(lawIdx, 3n);
  const cls = xaoClassifyExprLoop(tail(expr), relOps, shadow, al_bool(relOps.has(hd)));
  const wideSplit = (
    (cls === 1n)
      ? (
        (litRules === null)
          ? (
            al_truthy(xaoListLenGtP(tail(expr), 8n))
              ? al_bool((!(al_truthy(xaoRootCanMatchP(hd, xaoProperListLen(tail(expr)), lawIdx, rootK)))))
              : null
          )
          : null
      )
      : null
  );
  if (((cls === 0n) && (litRules === null))) {
    return [expr, null, true, null, null];
  } else if (((cls === 2n) || al_truthy(wideSplit))) {
    const [oargs0, ok1, chg10, argCerts0] = xaoOptExprListD(tail(expr), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth, null, null, true, null);
    const oargs = xaoKeepVecTag(hd, tail(expr), oargs0);
    const chg1 = (al_truthy(chg10) ? al_bool((!(al_equal(oargs, tail(expr))))) : null);
    const argCerts = (al_eq(oargs, oargs0) ? argCerts0 : cons(null, tail(argCerts0)));
    const rebuilt = (al_truthy(chg1) ? cons(hd, oargs) : expr);
    const ivOuter = xaoDropSetqIvList(oargs, hasSetq, intVars);
    if (al_truthy(wideSplit)) {
      return [rebuilt, null, ok1, chg1, (al_truthy(chg1) ? [sym("app"), hd, tail(expr), oargs, argCerts, null] : null)];
    } else {
      const [opt2, steps2, ok2, chg2] = xaoEgraphOptimizeSingleKCtx(rebuilt, lawIdx, maxIters, nodeCap, impureFns, shadow, ivOuter, rootK, epset);
      const anyc = (al_truthy(chg1) ? chg1 : chg2);
      return [opt2, steps2, (al_truthy(ok1) ? ok2 : null), anyc, (al_truthy(anyc) ? [sym("app"), hd, tail(expr), oargs, argCerts, steps2] : null)];
    }
  } else {
    const [opt1, steps1, ok1, chg1] = xaoEgraphOptimizeSingleKCtx(expr, lawIdx, maxIters, nodeCap, impureFns, shadow, intVars, rootK, epset);
    return [opt1, steps1, ok1, chg1, (al_truthy(chg1) ? [sym("steps"), steps1] : null)];
  }
}

/** Public single-expression entry returning (values opt-expr steps verified-p) */
export function xaoOptimizeExpr(expr: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown): unknown {
  const lawIdx = xaoEnsureLawIndex(laws);
  const hasSetq = al_bool((!(xaoCollectSetqVars(expr, null) === null)));
  const [opt, steps, ok, chg, _pc] = xaoOptimizeExprRec(expr, lawIdx, maxIters, nodeCap, null, new Map(), new Map(), hasSetq, null);
  return [opt, steps, ok];
}

/** Insert both a symbol and its lowercased form into a linear top-level shadow map. */
export function xaoPutSymBoth(acc: XaoUniqShadowSet, s: unknown): XaoUniqShadowSet {
  if ((!symbolp(s))) {
    return acc;
  } else {
    const st = al_str(s);
    const low = stringDowncase(st);
    return mapPut(mapPut(acc, s, true), stringToSymbol(low), true);
  }
}

/**
 * Insert a struct/ADT type name as a type-only shadow entry: it shadows the builtin op but names no runtime value,
 * so an existing value binding `t` (a def, defvar or variant of the same name) is never downgraded to `'type`.
 */
export function xaoPutSymType(acc: XaoUniqShadowSet, s: unknown): XaoUniqShadowSet {
  if ((!symbolp(s))) {
    return acc;
  } else {
    const low = stringToSymbol(stringDowncase(al_str(s)));
    const sv = al_map_get_or(acc, s, null);
    const m1: XaoUniqShadowSet = (al_eq(sv, true) ? acc : mapPut(acc, s, sym("type")));
    const lv = al_map_get_or(m1, low, null);
    if (al_eq(lv, true)) {
      return m1;
    } else {
      return mapPut(m1, low, sym("type"));
    }
  }
}

/** Add auto-generated struct accessor (S-field) and updater (S-with-field) names to the top-level shadow map. */
export function xaoShadowStructFields(sn: string, fields: readonly unknown[], acc: XaoUniqShadowSet): XaoUniqShadowSet {
  if ((fields === null)) {
    return acc;
  } else {
    const fld = head(fields);
    const fsym = (pairp(fld) ? head(fld) : fld);
    if ((!symbolp(fsym))) {
      return xaoShadowStructFields(sn, tail(fields), acc);
    } else {
      const fstr = al_str(fsym);
      const m1: XaoUniqShadowSet = xaoPutSymBoth(acc, stringToSymbol((sn + "-" + fstr)));
      const m2: XaoUniqShadowSet = xaoPutSymBoth(m1, stringToSymbol((sn + "-with-" + fstr)));
      return xaoShadowStructFields(sn, tail(fields), m2);
    }
  }
}

/**
 * A one-field struct body `(S (a b))` is ambiguous when `b` is a bare symbol that names no recognized field type
 * and no type parameter: it reads either as one typed field `a : b` or as two untyped fields `a` and `b`. Returns
 * the second reading's extra field specs, whose generated names may not exist at runtime, or nil when the parse is
 * unambiguous.
 */
// local
function xaoStructAmbiguousExtra(r2: unknown, tpset: XaoStrSet): unknown {
  if ((pairp(r2) && (tail(r2) === null) && pairp(head(r2)) && (!pairp(head(head(r2)))))) {
    const f0 = head(r2);
    if ((al_truthy(xaoListLenEq(f0, 2n)) &&
      al_truthy(xaoNonNilSymP(head(tail(f0)))) &&
      (!al_truthy(xaoKnownFieldTypeP(head(tail(f0))))) &&
      (!tpset.has(stringDowncase(al_str(head(tail(f0)))))))) {
      return tail(f0);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Register the accessor and updater names of an AMBIGUOUS struct field reading as shadow-only (`'type`) entries:
 * they still block a same-named builtin rewrite, but they never assert that the name is a defined total value, so
 * a reference to one is not treated as non-trapping and cannot be dropped by an `if-same` style rewrite.
 */
// local
function xaoShadowStructFieldsUncertain(sn: string, fields: readonly unknown[], acc: XaoUniqShadowSet): XaoUniqShadowSet {
  if ((fields === null)) {
    return acc;
  } else {
    const fld = head(fields);
    const fsym = (pairp(fld) ? head(fld) : fld);
    if ((!symbolp(fsym))) {
      return xaoShadowStructFieldsUncertain(sn, tail(fields), acc);
    } else {
      const fstr = al_str(fsym);
      const m1: XaoUniqShadowSet = xaoPutSymType(acc, stringToSymbol((sn + "-" + fstr)));
      const m2: XaoUniqShadowSet = xaoPutSymType(m1, stringToSymbol((sn + "-with-" + fstr)));
      return xaoShadowStructFieldsUncertain(sn, tail(fields), m2);
    }
  }
}

/** Add auto-generated ADT variant field accessor (V-field) names to the top-level shadow map. */
export function xaoShadowDataVarFields(vn: string, fields: readonly unknown[], acc: XaoUniqShadowSet): XaoUniqShadowSet {
  if ((fields === null)) {
    return acc;
  } else {
    const fld = head(fields);
    const fsym = (pairp(fld) ? head(fld) : fld);
    if ((!symbolp(fsym))) {
      return xaoShadowDataVarFields(vn, tail(fields), acc);
    } else {
      return xaoShadowDataVarFields(vn, tail(fields), xaoPutSymBoth(acc, stringToSymbol((vn + "-" + al_str(fsym)))));
    }
  }
}

/** Add ADT variant constructors, predicates (V-p), and field accessors to the top-level shadow map. */
export function xaoShadowDataVariants(vs: readonly unknown[], acc: XaoUniqShadowSet): XaoUniqShadowSet {
  if ((vs === null)) {
    return acc;
  } else {
    const v = head(vs);
    if (symbolp(v)) {
      const vstr = al_str(v);
      const m1: XaoUniqShadowSet = xaoPutSymBoth(acc, v);
      const m2: XaoUniqShadowSet = xaoPutSymBoth(m1, stringToSymbol((vstr + "-p")));
      return xaoShadowDataVariants(tail(vs), m2);
    } else if ((pairp(v) && symbolp(head(v)))) {
      const vstr = al_str(head(v));
      const m1: XaoUniqShadowSet = xaoPutSymBoth(acc, head(v));
      const m2: XaoUniqShadowSet = xaoPutSymBoth(m1, stringToSymbol((vstr + "-p")));
      const m3: XaoUniqShadowSet = (al_truthy(xaoProperListP(tail(v))) ? xaoShadowDataVarFields(vstr, tail(v), m2) : m2);
      return xaoShadowDataVariants(tail(vs), m3);
    } else {
      return xaoShadowDataVariants(tail(vs), acc);
    }
  }
}

/** Recognize built-in field type annotations to disambiguate single-field vs parenthesized struct definitions. */
export function xaoKnownFieldTypeP(x: unknown): boolean {
  return al_or(
    xaoIntTypeP(x),
    () => al_or(
      xaoListTypeP(x),
      () => al_or(
        xaoSymBangP(x),
        () => al_or(
          (
            symbolp(x)
              ? (() => {
                const s = stringDowncase(al_str(x));
                return (
                  al_equal(s, "f64") ||
                  (
                    al_equal(s, "float") ||
                    (
                      al_equal(s, "bool") ||
                      (
                        al_equal(s, "boolean") ||
                        (
                          al_equal(s, "num") ||
                          (
                            al_equal(s, "number") ||
                            (
                              al_equal(s, "str") ||
                              (
                                al_equal(s, "string") ||
                                (
                                  al_equal(s, "sym") ||
                                  (
                                    al_equal(s, "symbol") ||
                                    (
                                      al_equal(s, "any") ||
                                      (
                                        al_equal(s, "val") ||
                                        (
                                          al_equal(s, "map") ||
                                          (
                                            al_equal(s, "vec") ||
                                            (
                                              al_equal(s, "vector") ||
                                              (
                                                al_equal(s, "pvec") ||
                                                (
                                                  al_equal(s, "i64-vec") ||
                                                  (
                                                    al_equal(s, "f64-vec") ||
                                                    (
                                                      al_equal(s, "f32-vec") ||
                                                      (
                                                        al_equal(s, "i32-vec") ||
                                                        (
                                                          al_equal(s, "u8-vec") ||
                                                          (
                                                            al_equal(s, "pid") ||
                                                            (
                                                              al_equal(s, "slice") ||
                                                              (
                                                                al_equal(s, "pair") ||
                                                                (al_equal(s, "future") || (al_equal(s, "fn") || al_equal(s, "function")))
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
                      )
                    )
                  )
                );
              })()
              : null
          ),
          () => (
            pairp(x)
              ? (
                (!al_truthy(xaoFlFormP(x)))
                  ? (al_truthy(xaoProperListP(x)) ? (symbolp(head(x)) && al_bool((!(head(x) === null)))) : null)
                  : null
              )
              : null
          )
        )
      )
    )
  );
}

/**
 * Collect generic struct and function type parameter names into a lowercase set for field-list disambiguation and
 * typing; a constrained `(tyvar TraitName)` binder registers its tyvar, so it types exactly like a plain type param.
 */
export function xaoTparamsSet(tps: readonly unknown[], acc: XaoUniqStrSet): XaoUniqStrSet {
  if ((tps === null)) {
    return acc;
  } else if (symbolp(head(tps))) {
    return xaoTparamsSet(tail(tps), mapPut(acc, stringDowncase(al_str(head(tps))), true));
  } else if ((pairp(head(tps)) && al_truthy(xaoNonNilSymP(head(head(tps)))))) {
    return xaoTparamsSet(tail(tps), mapPut(acc, stringDowncase(al_str(head(head(tps)))), true));
  } else {
    return xaoTparamsSet(tail(tps), acc);
  }
}

/** Collect function effect parameter names (!e) into a lowercase string set for cap and fn-effect validation. */
export function xaoEparamsSet(eps: readonly unknown[], acc: XaoUniqStrSet): XaoUniqStrSet {
  return xaoTparamsSet(eps, acc);
}

/** Extract the field specification list from either flat or parenthesized struct/defstruct syntax. */
export function xaoExtractStructFieldsWith(r2: unknown, tpset: XaoStrSet): unknown {
  if ((r2 === null)) {
    return null;
  } else if (((tail(r2) === null) && pairp(head(r2)))) {
    const f0 = head(r2);
    if (pairp(head(f0))) {
      return f0;
    } else if ((al_truthy(xaoListLenEq(f0, 2n)) &&
      (al_truthy(xaoKnownFieldTypeP(head(tail(f0)))) ||
        (symbolp(head(tail(f0))) && tpset.has(stringDowncase(al_str(head(tail(f0))))))))) {
      return r2;
    } else {
      return f0;
    }
  } else {
    return r2;
  }
}

/** Extract struct field specifications with an empty generic type-parameter set. */
export function xaoExtractStructFields(r2: unknown): unknown {
  return xaoExtractStructFieldsWith(r2, new Map());
}

/**
 * Recognize the Traits v2 `:super` header option keyword, whose following element lists supertraits rather than a
 * method spec, so neither contributes a dispatchable method name.
 */
export function xaoTraitSuperKwP(x: unknown): boolean {
  return (al_truthy(xaoNonNilSymP(x)) ? al_equal(stringDowncase(al_str(x)), ":super") : null);
}

/**
 * Fail-closed taint kind a declared type in a result position (a return type or a field type) forces on every call
 * site that reads it: `'ret-exact-int` for `int`/`integer` and `'ret-num` for `num`/`number`, else nil. A refined
 * type such as `(int (> result 0))` is classified by its base.
 */
export function xaoDeclResultTaintKind(ty: unknown): unknown {
  const base = ((pairp(ty) && al_truthy(xaoProperListP(ty)) && pairp(tail(ty))) ? head(ty) : ty);
  if (al_truthy(xaoExactIntTypeP(base))) {
    return sym("ret-exact-int");
  } else if (al_truthy(xaoNumTypeP(base))) {
    return sym("ret-num");
  } else {
    return null;
  }
}

/**
 * Alias-aware result taint: a declared `(type ...)` alias of `int` or `num`, plain, refined or generic, taints the
 * result exactly like the builtin spelling, so a call or field read through an alias can never reach a fixnum-only
 * or trusted custom rewrite as an untyped value.
 */
export function xaoDeclResultTaintKindAl(ty: unknown, aliases: unknown): unknown {
  const k = xaoDeclResultTaintKind(ty);
  if ((!(k === null))) {
    return k;
  } else {
    const rk = xaoDeclaredTypeKindAl(ty, aliases);
    if (al_eq(rk, sym("exact-int"))) {
      return sym("ret-exact-int");
    } else if (al_eq(rk, sym("num"))) {
      return sym("ret-num");
    } else {
      return null;
    }
  }
}

/**
 * Record a taint kind under both the exact and the lowercased spelling of a name, matching how shadow entries are
 * keyed, so a call site spelled either way is covered.
 */
// local
function xaoTaintsPutSym(acc: XaoSymAnyMap, s: unknown, k: unknown): XaoSymAnyMap {
  if (((!symbolp(s)) || (k === null))) {
    return acc;
  } else {
    return mapPut(mapPut(acc, s, k), stringToSymbol(stringDowncase(al_str(s))), k);
  }
}

/** Declared return type of a def form's tail, or nil: `->` is always the first prefix element (xao-prefix-ret-type). */
// local
function xaoDefunDeclRetType(f: unknown): unknown {
  const rest = tail(tail(tail(f)));
  if ((pairp(rest) &&
    symbolp(head(rest)) &&
    (!(head(rest) === null)) &&
    al_equal(stringDowncase(al_str(head(rest))), "->") &&
    pairp(tail(rest)))) {
    return head(tail(rest));
  } else {
    return null;
  }
}

/** Lowercased names of a type header's type parameters. */
// local
function xaoHdrTparamNames(hdr: unknown): readonly string[] {
  return xaoTparamNamesLoop(xaoTypeHdrTparams(hdr), null);
}

/** Lowercases each type parameter name, reading a constrained `(tyvar Trait)` binder as its tyvar. */
// local
function xaoTparamNamesLoop(tps: readonly unknown[], acc: readonly string[]): readonly string[] {
  if ((!pairp(tps))) {
    return acc;
  } else {
    const tp = (pairp(head(tps)) ? head(head(tps)) : head(tps));
    return xaoTparamNamesLoop(tail(tps), (symbolp(tp) ? cons(stringDowncase(al_str(tp)), acc) : acc));
  }
}

/**
 * Result taint of one field read: an exact `int` for a raw all-`i64` struct slot, a fail-closed `num` for a field
 * typed by a declaration type parameter (its instantiation is unknown at the call site), else the declared type's.
 */
// local
function xaoFieldReadTaint(fty: unknown, tps: readonly string[], raw: boolean, aliases: unknown): unknown {
  if (al_truthy(raw)) {
    return sym("ret-exact-int");
  } else if ((symbolp(fty) && (!(fty === null)) && (!(member(stringDowncase(al_str(fty)), tps) === null)))) {
    return sym("ret-num");
  } else {
    return xaoDeclResultTaintKindAl(fty, aliases);
  }
}

/**
 * Record the `int`/`num` taint of every generated field accessor `<prefix>-<field>` of a struct or ADT variant.
 * The `<prefix>-with-<field>` updater returns the aggregate, not the field, so it is never tainted.
 */
// local
function xaoTaintsFields(pfx: string, fields: readonly unknown[], acc: XaoSymAnyMap, aliases: unknown, tps: readonly string[], raw: boolean): XaoSymAnyMap {
  if ((fields === null)) {
    return acc;
  } else {
    const fld = head(fields);
    if ((!(pairp(fld) && symbolp(head(fld)) && pairp(tail(fld))))) {
      return xaoTaintsFields(pfx, tail(fields), acc, aliases, tps, raw);
    } else {
      return xaoTaintsFields(pfx, tail(fields), xaoTaintsPutSym(acc, stringToSymbol((pfx + "-" + al_str(head(fld)))), xaoFieldReadTaint(head(tail(fld)), tps, raw, aliases)), aliases, tps, raw);
    }
  }
}

/** Record the field taints of every variant of an ADT declaration. */
// local
function xaoTaintsDataVariants(vs: readonly unknown[], acc: XaoSymAnyMap, aliases: unknown, tps: readonly string[]): XaoSymAnyMap {
  if ((vs === null)) {
    return acc;
  } else {
    const v = head(vs);
    if ((pairp(v) && symbolp(head(v)) && al_truthy(xaoProperListP(tail(v))))) {
      return xaoTaintsDataVariants(tail(vs), xaoTaintsFields(al_str(head(v)), tail(v), acc, aliases, tps, null), aliases, tps);
    } else {
      return xaoTaintsDataVariants(tail(vs), acc, aliases, tps);
    }
  }
}

/** True for a struct the compiler stores with raw 64-bit `i64` slots (monomorphic, 1..6 fields, all `i64`). */
// local
function xaoRawI64StructFieldsP(tps: readonly string[], fields: readonly unknown[], aliases: unknown): boolean {
  return (
    (tps === null)
      ? (
        al_truthy(xaoProperListP(fields))
          ? (
            al_truthy(xaoListAllPairsP(fields))
              ? xaoRawI64FtysP(xaoFieldTypesLoop(fields, null), aliases)
              : null
          )
          : null
      )
      : null
  );
}

/** True when every element is a `(name type)` field spec. */
// local
function xaoListAllPairsP(xs: readonly unknown[]): boolean {
  if ((xs === null)) {
    return true;
  } else if ((pairp(head(xs)) && pairp(tail(head(xs))))) {
    return xaoListAllPairsP(tail(xs));
  } else {
    return null;
  }
}

/** Declared types of a `(name type)` field-spec list, in order. */
// local
function xaoFieldTypesLoop(fs: readonly unknown[], acc: readonly unknown[]): readonly unknown[] {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    return xaoFieldTypesLoop(tail(fs), cons(head(tail(head(fs))), acc));
  }
}

/**
 * Record the return taint of one trait member: a Traits v2 `(def m ... -> R ...)` default or declaration, or a
 * bodyless Wave-T9C spec `(m (params) -> R ...)`.
 */
// local
function xaoTaintsTraitMember(m: unknown, acc: XaoSymAnyMap, aliases: unknown): XaoSymAnyMap {
  if ((!(pairp(m) && al_truthy(xaoProperListP(m)) && pairp(tail(m))))) {
    return acc;
  } else if (al_truthy(xaoDefunHeadP(head(m)))) {
    if ((xaoProperListLen(m) >= 4n)) {
      return xaoTaintsPutSym(acc, xaoFnHdrName(head(tail(m))), xaoDeclResultTaintKindAl(xaoDefunDeclRetType(m), aliases));
    } else {
      return acc;
    }
  } else if (al_truthy(xaoNonNilSymP(head(m)))) {
    const rest = tail(tail(m));
    if ((pairp(rest) &&
      symbolp(head(rest)) &&
      (!(head(rest) === null)) &&
      al_equal(stringDowncase(al_str(head(rest))), "->") &&
      pairp(tail(rest)))) {
      return xaoTaintsPutSym(acc, head(m), xaoDeclResultTaintKindAl(head(tail(rest)), aliases));
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/** Record the return taints of every member of a trait or impl block. */
// local
function xaoTaintsMembers(ms: readonly unknown[], acc: XaoSymAnyMap, aliases: unknown): XaoSymAnyMap {
  if ((ms === null)) {
    return acc;
  } else {
    return xaoTaintsMembers(tail(ms), xaoTaintsTraitMember(head(ms), acc, aliases), aliases);
  }
}

/** Add the module-qualified `m/name` spelling of every name a module body declares as tainted. */
// local
function xaoTaintsPrefixAll(ks: readonly unknown[], sub: XaoSymAnyMap, mpfx: string, acc: XaoSymAnyMap): XaoSymAnyMap {
  if ((ks === null)) {
    return acc;
  } else {
    const s = head(ks);
    return xaoTaintsPrefixAll(tail(ks), sub, mpfx, xaoTaintsPutSym(acc, stringToSymbol((mpfx + "/" + stringDowncase(al_str(s)))), (sub.get(s) ?? null)));
  }
}

/**
 * Index every declared `int`/`num` result position a call site can read: def, impl and trait method return types
 * and struct/ADT field accessors, module-qualified names included. The optimizer keeps no type for a call result,
 * so without this index an `int` field or an `int`-returning callee would reach a fixnum-only or trusted custom
 * rewrite as an untyped value; with it, every such operand fails closed exactly like an `int` parameter.
 */
export function xaoCollectTaintDeclsAl(forms: readonly unknown[], acc: XaoSymAnyMap, aliases: unknown): XaoSymAnyMap {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((!(pairp(f) && symbolp(head(f)) && pairp(tail(f)) && al_truthy(xaoProperListP(f))))) {
      return xaoCollectTaintDeclsAl(tail(forms), acc, aliases);
    } else {
      const hd = head(f);
      if ((al_truthy(xaoDefunHeadP(hd)) &&
        (xaoProperListLen(f) >= 4n) &&
        al_truthy(xaoFnHdrValidP(head(tail(f)))))) {
        return xaoCollectTaintDeclsAl(tail(forms), xaoTaintsPutSym(acc, xaoFnHdrName(head(tail(f))), xaoDeclResultTaintKindAl(xaoDefunDeclRetType(f), aliases)), aliases);
      } else if ((al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct")))) {
        const snSym = xaoTypeHdrName(head(tail(f)));
        if ((snSym === null)) {
          return xaoCollectTaintDeclsAl(tail(forms), acc, aliases);
        } else {
          const tpset = xaoTparamsSet(xaoTypeHdrTparams(head(tail(f))), new Map());
          const tps = xaoHdrTparamNames(head(tail(f)));
          const fields = xaoExtractStructFieldsWith(tail(tail(f)), tpset);
          const raw = xaoRawI64StructFieldsP(tps, fields, aliases);
          const acc1 = (
            (xaoStructAmbiguousExtra(tail(tail(f)), tpset) === null)
              ? acc
              : xaoTaintsFields(al_str(snSym), tail(tail(f)), acc, aliases, tps, raw)
          );
          return xaoCollectTaintDeclsAl(tail(forms), xaoTaintsFields(al_str(snSym), fields, acc1, aliases, tps, raw), aliases);
        }
      } else if (al_eq(hd, sym("newtype"))) {
        return xaoCollectTaintDeclsAl(tail(forms), xaoT21aTaintNewtype(f, acc, aliases), aliases);
      } else if (al_eq(hd, sym("data"))) {
        if (al_truthy(xaoProperListP(tail(tail(f))))) {
          return xaoCollectTaintDeclsAl(tail(forms), xaoTaintsDataVariants(tail(tail(f)), acc, aliases, xaoHdrTparamNames(head(tail(f)))), aliases);
        } else {
          return xaoCollectTaintDeclsAl(tail(forms), acc, aliases);
        }
      } else if ((al_eq(hd, sym("module")) && symbolp(head(tail(f))))) {
        const mpfx = stringDowncase(al_str(head(tail(f))));
        const mal = xaoTaintModuleAliases(tail(tail(f)), aliases);
        const sub = xaoCollectTaintDeclsAl(tail(tail(f)), new Map(), mal);
        return xaoCollectTaintDeclsAl(tail(forms), xaoTaintsPrefixAll(mapKeys(sub), sub, mpfx, acc), aliases);
      } else if (al_truthy(xaoOptTraitFormP(f))) {
        return xaoCollectTaintDeclsAl(tail(forms), xaoTaintsMembers(tail(tail(f)), acc, aliases), aliases);
      } else if (al_truthy(xaoOptImplFormP(f))) {
        return xaoCollectTaintDeclsAl(tail(forms), xaoTaintsMembers(tail(tail(f)), acc, aliases), aliases);
      } else if (al_truthy(xaoOptParamImplFormP(f))) {
        return xaoCollectTaintDeclsAl(tail(forms), xaoTaintsMembers(tail(tail(tail(f))), acc, aliases), aliases);
      } else {
        return xaoCollectTaintDeclsAl(tail(forms), acc, aliases);
      }
    }
  }
}

/**
 * A module body's own `(type ...)` declarations are in scope for its taints, so collect them over the enclosing
 * scope; a malformed declaration set falls back to the enclosing aliases rather than dropping the scope.
 */
// local
function xaoTaintModuleAliases(body: readonly unknown[], aliases: unknown): unknown {
  const r = xaoCollectTypeAliasesLoop(body, ((aliases === null) ? new Map() : aliases));
  if (al_truthy(head(r))) {
    return tail(r);
  } else {
    return aliases;
  }
}

/** Index declared `int`/`num` result positions with no alias scope. */
export function xaoCollectTaintDecls(forms: readonly unknown[], acc: XaoSymAnyMap): XaoSymAnyMap {
  return xaoCollectTaintDeclsAl(forms, acc, null);
}

/**
 * Index the declared `int`/`num` result positions of a module body under both their plain and module-qualified
 * spellings, so a call inside the module and a qualified call outside it fail closed alike.
 */
export function xaoCollectModuleTaintsAl(body: readonly unknown[], mpfx: string, acc: XaoSymAnyMap, aliases: unknown): XaoSymAnyMap {
  const sub = xaoCollectTaintDeclsAl(body, new Map(), aliases);
  return xaoTaintsPrefixAll(mapKeys(sub), sub, mpfx, xaoTaintsMerge(mapKeys(sub), sub, acc));
}

/** Index a module body's declared result positions with no alias scope. */
export function xaoCollectModuleTaints(body: readonly unknown[], mpfx: string, acc: XaoSymAnyMap): XaoSymAnyMap {
  return xaoCollectModuleTaintsAl(body, mpfx, acc, null);
}

/** Merge one taint map into another, keeping every entry of both. */
export function xaoTaintsMerge(ks: readonly unknown[], src: XaoSymAnyMap, dst: XaoSymAnyMap): XaoSymAnyMap {
  if ((ks === null)) {
    return dst;
  } else {
    return xaoTaintsMerge(tail(ks), src, mapPut(dst, head(ks), (src.get(head(ks)) ?? null)));
  }
}

/**
 * A trait method name is callable wherever the trait is in scope and dispatches to an impl, so it shadows any
 * same-named builtin for the whole file; bodyless member specs contribute their head symbol, Traits v2 `(def m ...)`
 * default methods contribute the declared method name, and a `:super` option with its supertrait list contributes none.
 */
export function xaoShadowTraitMembers(ms: readonly unknown[], acc: XaoUniqShadowSet): XaoUniqShadowSet {
  if ((ms === null)) {
    return acc;
  } else {
    const m = head(ms);
    if (al_truthy(xaoTraitSuperKwP(m))) {
      return xaoShadowTraitMembers((pairp(tail(ms)) ? tail(tail(ms)) : null), acc);
    } else if ((pairp(m) && al_truthy(xaoDefunHeadP(head(m))) && pairp(tail(m)))) {
      const mn = xaoFnHdrName(head(tail(m)));
      return xaoShadowTraitMembers(tail(ms), (al_truthy(xaoNonNilSymP(mn)) ? xaoPutSymBoth(acc, mn) : acc));
    } else if ((pairp(m) && al_truthy(xaoNonNilSymP(head(m))))) {
      return xaoShadowTraitMembers(tail(ms), xaoPutSymBoth(acc, head(m)));
    } else {
      return xaoShadowTraitMembers(tail(ms), acc);
    }
  }
}

/** Collect all top-level definitions (defuns, defvars, structs, ADTs, traits, and module-qualified names) that shadow builtins. */
export function xaoCollectTopShadow(forms: readonly unknown[], acc: XaoUniqShadowSet): XaoUniqShadowSet {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((!(pairp(f) && symbolp(head(f)) && pairp(tail(f))))) {
      return xaoCollectTopShadow(tail(forms), acc);
    } else {
      const hd = head(f);
      if ((al_truthy(xaoDefunHeadP(hd)) && al_truthy(xaoFnHdrValidP(head(tail(f)))))) {
        return xaoCollectTopShadow(tail(forms), xaoPutSymBoth(acc, xaoFnHdrName(head(tail(f)))));
      } else if ((al_truthy(xaoDefunHeadP(hd)) &&
        pairp(head(tail(f))) &&
        al_truthy(xaoNonNilSymP(head(head(tail(f))))))) {
        return xaoCollectTopShadow(tail(forms), xaoPutSymBoth(acc, head(head(tail(f)))));
      } else if ((al_truthy(xaoDefunHeadP(hd)) && al_truthy(xaoNonNilSymP(head(tail(f)))))) {
        return xaoCollectTopShadow(tail(forms), xaoPutSymBoth(acc, head(tail(f))));
      } else if ((al_eq(hd, sym("defvar")) && symbolp(head(tail(f))))) {
        return xaoCollectTopShadow(tail(forms), xaoPutSymBoth(acc, head(tail(f))));
      } else if ((al_eq(hd, sym("defstruct")) || al_eq(hd, sym("struct")))) {
        const snSym = xaoTypeHdrName(head(tail(f)));
        if ((snSym === null)) {
          return xaoCollectTopShadow(tail(forms), acc);
        } else {
          const sn = al_str(snSym);
          const tpset = xaoTparamsSet(xaoTypeHdrTparams(head(tail(f))), new Map());
          const fields = xaoExtractStructFieldsWith(tail(tail(f)), tpset);
          const extra = xaoStructAmbiguousExtra(tail(tail(f)), tpset);
          const m1: XaoUniqShadowSet = xaoPutSymType(acc, snSym);
          const m2: XaoUniqShadowSet = xaoPutSymBoth(m1, stringToSymbol(("make-" + sn)));
          const m3: XaoUniqShadowSet = xaoPutSymBoth(m2, stringToSymbol((sn + "-p")));
          const m4: XaoUniqShadowSet = (
            (extra === null)
              ? xaoShadowStructFields(sn, fields, m3)
              : xaoShadowStructFieldsUncertain(sn, extra, xaoShadowStructFields(sn, [head(fields)], m3))
          );
          return xaoCollectTopShadow(tail(forms), m4);
        }
      } else if (al_eq(hd, sym("newtype"))) {
        return xaoCollectTopShadow(tail(forms), xaoT21aShadowNewtype(f, acc));
      } else if (al_eq(hd, sym("data"))) {
        const tnSym = xaoTypeHdrName(head(tail(f)));
        if ((tnSym === null)) {
          return xaoCollectTopShadow(tail(forms), acc);
        } else {
          const tn = al_str(tnSym);
          const m1: XaoUniqShadowSet = xaoPutSymType(acc, tnSym);
          const m2: XaoUniqShadowSet = xaoPutSymBoth(m1, stringToSymbol((tn + "-p")));
          const m3: XaoUniqShadowSet = (al_truthy(xaoProperListP(tail(tail(f)))) ? xaoShadowDataVariants(tail(tail(f)), m2) : m2);
          return xaoCollectTopShadow(tail(forms), m3);
        }
      } else if ((al_eq(hd, sym("module")) && symbolp(head(tail(f))))) {
        const mpfx = stringDowncase(al_str(head(tail(f))));
        const sub = xaoCollectTopShadow(tail(tail(f)), new Map());
        const acc1: XaoUniqShadowSet = xaoShadowPrefixAll(mapKeys(sub), sub, mpfx, acc);
        return xaoCollectTopShadow(tail(forms), acc1);
      } else if (al_truthy(xaoOptTraitFormP(f))) {
        return xaoCollectTopShadow(tail(forms), xaoShadowTraitMembers(tail(tail(f)), xaoPutSymType(xaoT18bShadowTrait(f, acc), head(head(tail(f))))));
      } else if (al_truthy(xaoOptImplFormP(f))) {
        return xaoCollectTopShadow(tail(forms), xaoCollectTopShadow(tail(tail(f)), acc));
      } else if (al_truthy(xaoOptParamImplFormP(f))) {
        return xaoCollectTopShadow(tail(forms), xaoCollectTopShadow(tail(tail(tail(f))), acc));
      } else {
        return xaoCollectTopShadow(tail(forms), acc);
      }
    }
  }
}

/**
 * Add module-qualified (mod/sym) shadow-only entries for every symbol defined inside a module.
 * Marked `'type` (non-`t`) so unexported/unimported qualified names block builtin rewrites without becoming droppable total values.
 */
export function xaoShadowPrefixAll(ks: readonly unknown[], sub: unknown, mpfx: string, acc: XaoUniqShadowSet): XaoUniqShadowSet {
  if ((ks === null)) {
    return acc;
  } else {
    const s = head(ks);
    const q = stringToSymbol((mpfx + "/" + stringDowncase(al_str(s))));
    return xaoShadowPrefixAll(tail(ks), sub, mpfx, mapPut(acc, q, sym("type")));
  }
}

/** Insert shadow-only (`'type`) entries from `ks` into `dst` without downgrading existing proven value bindings (`t`). */
export function xaoShadowMergeOpOnlyLoop(ks: readonly unknown[], dst: XaoShadowSet): XaoShadowSet {
  if ((ks === null)) {
    return dst;
  } else {
    const k = head(ks);
    return xaoShadowMergeOpOnlyLoop(tail(ks), (al_eq(al_map_get_or(dst, k, null), true) ? dst : mapPut(dst, k, sym("type"))));
  }
}

/** Merge operator-shadowing entries from `extra` into `base` without claiming imported/external symbols are droppable values. */
export function xaoShadowMergeOpOnly(base: XaoShadowSet, extra: XaoShadowSet): XaoShadowSet {
  return xaoShadowMergeOpOnlyLoop(mapKeys(extra), base);
}

/** Insert entries from `src` into `dst`, setting `t` for value bindings and `'type` for shadow-only entries without downgrading existing `t` bindings. */
export function xaoShadowMergePreserveLoop(ks: readonly unknown[], src: XaoShadowSet, dst: XaoShadowSet): XaoShadowSet {
  if ((ks === null)) {
    return dst;
  } else {
    const k = head(ks);
    const v = (src.get(k) ?? null);
    const ndst = (al_eq(v, true) ? mapPut(dst, k, true) : (al_eq(al_map_get_or(dst, k, null), true) ? dst : mapPut(dst, k, sym("type"))));
    return xaoShadowMergePreserveLoop(tail(ks), src, ndst);
  }
}

/** Merge shadow entries from `extra` into `base`, preserving existing `t` value bindings while keeping shadow-only `'type` entries non-`t`. */
export function xaoShadowMergePreserveVal(base: XaoShadowSet, extra: XaoShadowSet): XaoShadowSet {
  return xaoShadowMergePreserveLoop(mapKeys(extra), extra, base);
}

/** Copy all entries from one map into another over an explicit key list. */
export function xaoShadowMergeLoop<K, V>(ks: readonly K[], src: ReadonlyMap<K, V>, dst: ReadonlyMap<K, V>): ReadonlyMap<K, V> {
  if ((ks === null)) {
    return dst;
  } else {
    return xaoShadowMergeLoop(tail(ks), src, mapPut(dst, head(ks), (src.get(head(ks)) ?? null)));
  }
}

/** Merge two maps without mutating either input (entries in `b` override `a`). */
export function xaoShadowMerge<K, V>(a: ReadonlyMap<K, V>, b: ReadonlyMap<K, V>): ReadonlyMap<K, V> {
  return xaoShadowMergeLoop(mapKeys(b), b, a);
}

/** Check whether a rewritten defun can emit a complete Lean 4 soundness theorem with step-replay verification under `piv`/`law-map`/`tctx`. */
// local
function xaoDefunCertifiablePCtx(params: unknown, allowBig: unknown, origBody: unknown, optBody: unknown, bodyCerts: unknown, chg: unknown, ok: unknown, psh: unknown, piv: unknown, lawMap: unknown, bmap: unknown, tctx: unknown): unknown {
  if (((chg === null) ||
    (ok === null) ||
    (!(al_truthy(xaoListLenEq(origBody, 1n)))) ||
    (!(al_truthy(xaoListLenEq(optBody, 1n)))) ||
    (!(al_truthy(xaoListLenEq(bodyCerts, 1n)))))) {
    return null;
  } else {
    const [pok, _binders, vmap, _pmap] = xaoBuildParamCertEnvs(params, allowBig, new Map(), null, new Map(), new Map());
    if ((pok === null)) {
      return null;
    } else {
      const eOrig = head(origBody);
      const eOpt = head(optBody);
      const pc = head(bodyCerts);
      return (
        (!(al_equal(eOrig, eOpt)))
          ? xaoCertPcertOkPCtx(eOrig, eOpt, pc, vmap, psh, piv, lawMap, bmap, tctx)
          : null
      );
    }
  }
}

/** Check whether a rewritten defun can emit a complete Lean 4 soundness theorem */
export function xaoDefunCertifiableP(params: unknown, allowBig: unknown, origBody: unknown, optBody: unknown, bodyCerts: unknown, chg: unknown, ok: unknown, psh: unknown, bmap: unknown): unknown {
  return xaoDefunCertifiablePCtx(params, allowBig, origBody, optBody, bodyCerts, chg, ok, psh, null, null, bmap, null);
}

/** Gather explicitly exported symbol names from (export ...) forms inside a module body. */
export function xaoCollectModBodyExps(body: readonly unknown[], exps: XaoShadowSet, hasExp: boolean): [boolean, XaoShadowSet] {
  if ((body === null)) {
    return cons(hasExp, exps);
  } else {
    const f = head(body);
    if ((pairp(f) && al_eq(head(f), sym("export")) && al_truthy(xaoProperListP(f)))) {
      return xaoCollectModBodyExps(tail(body), xaoAppendSymsToMap(tail(f), exps), true);
    } else {
      return xaoCollectModBodyExps(tail(body), exps, hasExp);
    }
  }
}

/** Shared-map variant inserting both a symbol and its lowercased spelling into a shadow/export map. */
export function xaoPutSymBothShared(acc: XaoShadowSet, s: unknown): XaoShadowSet {
  if ((!symbolp(s))) {
    return acc;
  } else {
    const st = al_str(s);
    const low = stringDowncase(st);
    return mapPut(mapPut(acc, s, true), stringToSymbol(low), true);
  }
}

/** Insert a list of symbol names (both exact and lowercased) into a shared shadow/export map. */
export function xaoAppendSymsToMap(xs: readonly unknown[], acc: XaoShadowSet): XaoShadowSet {
  if ((xs === null)) {
    return acc;
  } else if (symbolp(head(xs))) {
    return xaoAppendSymsToMap(tail(xs), xaoPutSymBothShared(acc, head(xs)));
  } else {
    return xaoAppendSymsToMap(tail(xs), acc);
  }
}

/**
 * Re-kind one explicit export/import name against the defining module's own shadow map, returning `t` only for
 * genuine defined value bindings and `'type` (shadow-only) for types or missing names.
 */
export function xaoExportKind(s: unknown, own: unknown): unknown {
  if ((al_eq(al_map_get_or(own, s, null), true) ||
    al_eq(al_map_get_or(own, stringToSymbol(stringDowncase(al_str(s))), null), true))) {
    return true;
  } else {
    return sym("type");
  }
}

/** Carry each key of an explicit (export ...) map over at the kind the module body actually defines it with. */
export function xaoRekindExportsLoop(ks: readonly unknown[], own: unknown, acc: XaoUniqShadowSet): XaoUniqShadowSet {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xaoRekindExportsLoop(tail(ks), own, mapPut(acc, k, xaoExportKind(k, own)));
  }
}

/**
 * Project an explicit module export map onto the module body's definition kinds: an exported struct/ADT type name
 * names no runtime value, so importers must not treat it as a bound value.
 */
export function xaoRekindExports(exps: unknown, own: unknown): XaoShadowSet {
  return xaoRekindExportsLoop(mapKeys(exps), own, new Map());
}

/**
 * Insert an (import ... :only (...)) name list into a shadow map, marking a symbol as a bound value (`t`) only
 * when the module explicitly exports it as a value; otherwise adding a shadow-only `'type` entry.
 */
export function xaoAppendOnlySyms(xs: readonly unknown[], emap: unknown, acc: XaoShadowSet): XaoShadowSet {
  if ((xs === null)) {
    return acc;
  } else if (symbolp(head(xs))) {
    const s = head(xs);
    const low = stringToSymbol(stringDowncase(al_str(s)));
    const isVal = (al_bool((!(emap === null))) && al_eq(xaoExportKind(s, emap), true));
    const a1 = (al_truthy(isVal) ? mapPut(acc, s, true) : (al_eq(al_map_get_or(acc, s, null), true) ? acc : mapPut(acc, s, sym("type"))));
    const a2 = (al_truthy(isVal) ? mapPut(a1, low, true) : (al_eq(al_map_get_or(a1, low, null), true) ? a1 : mapPut(a1, low, sym("type"))));
    return xaoAppendOnlySyms(tail(xs), emap, a2);
  } else {
    return xaoAppendOnlySyms(tail(xs), emap, acc);
  }
}

/** Collect per-module exported symbol sets while keeping exportless modules shadow-only (`'type`). */
export function xaoCollectModExportsWithImps(forms: readonly unknown[], acc: XaoModExports): XaoModExports {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      al_eq(head(f), sym("module")) &&
      (xaoProperListLen(f) >= 2n) &&
      symbolp(head(tail(f))))) {
      const mname = stringDowncase(al_str(head(tail(f))));
      const er = xaoCollectModBodyExps(tail(tail(f)), new Map(), null);
      const emap = (
        al_truthy(er[0])
          ? xaoRekindExports(er[1], xaoCollectTopShadow(tail(tail(f)), new Map()))
          : xaoShadowMergeOpOnly(new Map(), xaoApplyImportsInBody(tail(tail(f)), acc, xaoCollectTopShadow(tail(tail(f)), new Map())))
      );
      return xaoCollectModExportsWithImps(tail(forms), mapPut(acc, mname, emap));
    } else {
      return xaoCollectModExportsWithImps(tail(forms), acc);
    }
  }
}

/** Return true if `forms` contains a top-level `(module <mname> ...)` matching `mname` case-insensitively. */
export function xaoHasTopModuleP(forms: readonly unknown[], mname: string): boolean {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) &&
    al_eq(head(head(forms)), sym("module")) &&
    (xaoProperListLen(head(forms)) >= 2n) &&
    symbolp(head(tail(head(forms)))) &&
    al_equal(stringDowncase(al_str(head(tail(head(forms))))), mname))) {
    return true;
  } else {
    return xaoHasTopModuleP(tail(forms), mname);
  }
}

/** Merge exported symbol tables from an externally imported module file (wrapped or bare) into `mod-exps`. */
export function xaoCollectExtModExports(extForms: readonly unknown[], mname: string, modExps: XaoModExports): XaoModExports {
  const me0 = xaoCollectModExports(extForms, modExps);
  const me1 = xaoCollectModExportsWithImps(extForms, me0);
  if (al_truthy(xaoHasTopModuleP(extForms, mname))) {
    return me1;
  } else {
    const er = xaoCollectModBodyExps(extForms, new Map(), null);
    const emap = (
      al_truthy(er[0])
        ? xaoRekindExports(er[1], xaoCollectTopShadow(extForms, new Map()))
        : xaoShadowMergeOpOnly(new Map(), xaoApplyImportsInBody(extForms, me1, xaoCollectTopShadow(extForms, new Map())))
    );
    return mapPut(me1, mname, emap);
  }
}

/** Map each in-file module name to its exported symbol table (keeping exportless modules shadow-only `'type`). */
export function xaoCollectModExports(forms: readonly unknown[], acc: XaoModExports): XaoModExports {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      al_eq(head(f), sym("module")) &&
      (xaoProperListLen(f) >= 2n) &&
      symbolp(head(tail(f))))) {
      const mname = stringDowncase(al_str(head(tail(f))));
      const er = xaoCollectModBodyExps(tail(tail(f)), new Map(), null);
      const own = xaoCollectTopShadow(tail(tail(f)), new Map());
      const emap = (al_truthy(er[0]) ? xaoRekindExports(er[1], own) : xaoShadowMergeOpOnly(new Map(), own));
      return xaoCollectModExports(tail(forms), mapPut(acc, mname, emap));
    } else {
      return xaoCollectModExports(tail(forms), acc);
    }
  }
}

/** Check whether a byte is a valid leading character of a module or alias segment (ASCII letter or underscore). */
export function xaoModSegStartP(c: bigint): boolean {
  return (
    (al_bool((c >= 65n)) && al_bool((c <= 90n))) ||
    ((al_bool((c >= 97n)) && al_bool((c <= 122n))) || al_bool((c === 95n)))
  );
}

/** Check whether a byte is valid inside a module or alias segment (alphanumeric, underscore, or hyphen). */
export function xaoModSegCharP(c: bigint): boolean {
  return al_or(
    xaoModSegStartP(c),
    () => ((al_bool((c >= 48n)) && al_bool((c <= 57n))) || al_bool((c === 45n)))
  );
}

/** Tail-recursively validate remaining bytes of a single module alias segment. */
export function xaoValidModSegLoop(s: string, i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaoModSegCharP(al_at(s, i)))) {
    return xaoValidModSegLoop(s, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** Validate a single module alias segment (1..64 bytes, leading letter/underscore, rest alphanumeric/_/-). */
export function xaoValidModSegP(s: string): boolean {
  const n = al_len(s);
  return (
    (n >= 1n)
      ? (
        (n <= 64n)
          ? (al_truthy(xaoModSegStartP(al_at(s, 0n))) ? xaoValidModSegLoop(s, 1n, n) : null)
          : null
      )
      : null
  );
}

/** Tail-recursively validate 1..8 dot-separated module segments with safe identifier characters. */
export function xaoValidModNameLoop(s: string, i: bigint, n: bigint, segLen: bigint, segCnt: bigint): boolean {
  if ((i >= n)) {
    return (al_bool((segLen > 0n)) && al_bool((segCnt <= 8n)));
  } else {
    const c = al_at(s, i);
    if ((c === 46n)) {
      if (((segLen === 0n) || (segCnt >= 8n))) {
        return null;
      } else {
        return xaoValidModNameLoop(s, al_wrap((i + 1n)), n, 0n, al_wrap((segCnt + 1n)));
      }
    } else if ((segLen === 0n)) {
      if (al_truthy(xaoModSegStartP(c))) {
        return xaoValidModNameLoop(s, al_wrap((i + 1n)), n, 1n, segCnt);
      } else {
        return null;
      }
    } else if (al_truthy(xaoModSegCharP(c))) {
      return xaoValidModNameLoop(s, al_wrap((i + 1n)), n, al_wrap((segLen + 1n)), segCnt);
    } else {
      return null;
    }
  }
}

/** Enforce Alien module name syntax (1..64 bytes, 1..8 dotted identifier segments), blocking path traversal. */
export function xaoValidModNameP(s: string): boolean {
  const n = al_len(s);
  return ((n >= 1n) ? ((n <= 64n) ? xaoValidModNameLoop(s, 0n, n, 0n, 1n) : null) : null);
}

/** Tail-recursively split a validated dotted module name on '.' into relative path segments. */
export function xaoSplitModSegsLoop(s: string, i: bigint, n: bigint, start: bigint, acc: XaoStrList): XaoStrList {
  if ((i >= n)) {
    return reverse(cons(al_sub(s, start, n), acc));
  } else if ((al_at(s, i) === 46n)) {
    return xaoSplitModSegsLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(al_sub(s, start, i), acc));
  } else {
    return xaoSplitModSegsLoop(s, al_wrap((i + 1n)), n, start, acc);
  }
}

/** Map a validated dotted module name like "sub.evil" to its relative file path "sub/evil.aln". */
export function xaoModNameToRelpath(name: string): string {
  return (xaoJoin(xaoSplitModSegsLoop(name, 0n, al_len(name), 0n, null), "/") + ".aln");
}

/** Return true if every element of an :only symbol list is a symbol without a '/' separator. */
export function xaoAllSymsNoSlashP(xs: readonly unknown[]): boolean {
  if ((xs === null)) {
    return true;
  } else if ((symbolp(head(xs)) && (!al_truthy(xaoStrHasSlash(al_str(head(xs))))))) {
    return xaoAllSymsNoSlashP(tail(xs));
  } else {
    return null;
  }
}

/** Strictly parse Alien (import mod [:as alias] [:only (...)]) options, returning #(ok-p alias has-only only-list). */
export function xaoParseImportOptsStrict(opts: readonly unknown[], alias: unknown, hasOnly: boolean, onlyList: readonly unknown[]): readonly unknown[] {
  if ((opts === null)) {
    return [true, alias, hasOnly, onlyList];
  } else {
    const k = head(opts);
    if ((!symbolp(k))) {
      return [null, null, null, null];
    } else {
      const ks = stringDowncase(al_str(k));
      if (al_equal(ks, ":as")) {
        if (((!(alias === null)) || (!pairp(tail(opts))) || (!symbolp(head(tail(opts)))))) {
          return [null, null, null, null];
        } else {
          const al = stringDowncase(al_str(head(tail(opts))));
          if (al_truthy(xaoValidModSegP(al))) {
            return xaoParseImportOptsStrict(tail(tail(opts)), al, hasOnly, onlyList);
          } else {
            return [null, null, null, null];
          }
        }
      } else if (al_equal(ks, ":only")) {
        if ((al_truthy(hasOnly) ||
          (!pairp(tail(opts))) ||
          (!al_truthy(xaoProperListP(head(tail(opts))))) ||
          (!al_truthy(xaoAllSymsNoSlashP(head(tail(opts))))))) {
          return [null, null, null, null];
        } else {
          return xaoParseImportOptsStrict(tail(tail(opts)), alias, true, head(tail(opts)));
        }
      } else {
        return [null, null, null, null];
      }
    }
  }
}

/** Extend the lexical shadow map with any unqualified names brought into scope by an (import ...) form. */
export function xaoApplyImportShadow(impForm: unknown, modExps: XaoModExports, shadow: XaoShadowSet): XaoShadowSet {
  if ((!(pairp(impForm) &&
    al_eq(head(impForm), sym("import")) &&
    pairp(tail(impForm)) &&
    symbolp(head(tail(impForm)))))) {
    return shadow;
  } else {
    const mname = stringDowncase(al_str(head(tail(impForm))));
    const opts = (
      al_truthy(xaoProperListP(tail(tail(impForm))))
        ? xaoParseImportOptsStrict(tail(tail(impForm)), null, null, null)
        : [null, null, null, null]
    );
    const optsOk = al_at(opts, 0n);
    const alias = al_at(opts, 1n);
    const hasOnly = al_at(opts, 2n);
    const onlyList = al_at(opts, 3n);
    if ((optsOk === null)) {
      return shadow;
    } else if ((!(alias === null))) {
      return shadow;
    } else if (al_truthy(hasOnly)) {
      return xaoAppendOnlySyms(onlyList, (modExps.get(mname) ?? null), shadow);
    } else {
      const emap = (modExps.get(mname) ?? null);
      if ((emap === null)) {
        return shadow;
      } else {
        return xaoShadowMergePreserveVal(shadow, emap);
      }
    }
  }
}

/** Apply all (import ...) forms inside a module body to build its effective shadow map. */
export function xaoApplyImportsInBody(body: readonly unknown[], modExps: XaoModExports, shadow: XaoShadowSet): XaoShadowSet {
  if ((body === null)) {
    return shadow;
  } else {
    const f = head(body);
    if ((pairp(f) && al_eq(head(f), sym("import")))) {
      return xaoApplyImportsInBody(tail(body), modExps, xaoApplyImportShadow(f, modExps, shadow));
    } else {
      return xaoApplyImportsInBody(tail(body), modExps, shadow);
    }
  }
}

/**
 * True when some used step names a law that is not a built-in (user-supplied, unchecked).
 * Verified counts carry custom-law defuns as 1000000 each; decoded in xao-optimize-program-cert-ex.
 */
export function xaoAnyCustomNameP(names: XaoStrList, bmap: XaoSymSet): boolean {
  if ((names === null)) {
    return null;
  } else if ((!bmap.has(stringToSymbol(head(names))))) {
    return true;
  } else {
    return xaoAnyCustomNameP(tail(names), bmap);
  }
}

/** Return true if any proof certificate in a function's body used a non-built-in custom law. */
export function xaoCertsUseCustomP(certs: readonly unknown[], bmap: XaoSymSet): boolean {
  const [lnames, _snames] = xaoPcertListCollectRules(certs, null, null);
  return xaoAnyCustomNameP(lnames, bmap);
}

/**
 * Filter a shadow map to ONLY symbols that Lean cert validation/proof emission can ever consult
 * (the 34 ops in xao-cert-op-info plus list/let/let* /t/__xa_nil_sym and any builtin/law ops).
 * Avoids copying O(N_defuns) top-shadow entries inside every cert record across pmap-vec workers!
 */
export function xaoCertShadowKeys(): readonly unknown[] {
  return [
    sym("+"),
    sym("-"),
    sym("*"),
    sym("fx+"),
    sym("fx-"),
    sym("fx*"),
    sym("fxand"),
    sym("fxor"),
    sym("fxxor"),
    sym("fxshl"),
    sym("fxshr"),
    sym("fx<"),
    sym("fx>"),
    sym("fx<="),
    sym("fx>="),
    sym("fx="),
    sym("<"),
    sym(">"),
    sym("<="),
    sym(">="),
    sym("="),
    sym("equal"),
    sym("not"),
    sym("null"),
    sym("pairp"),
    sym("numberp"),
    sym("car"),
    sym("cdr"),
    sym("reverse"),
    sym("cons"),
    sym("append"),
    sym("and"),
    sym("or"),
    sym("if"),
    sym("list"),
    sym("let"),
    sym("let*"),
    true,
    sym("__xa_nil_sym"),
    sym("/"),
    sym("mod"),
    sym("eq"),
    sym("stringp"),
    sym("symbolp"),
    sym("vecp"),
    sym("mapp"),
    sym("pidp"),
    sym("f64p"),
    sym("f32-vecp"),
    sym("f64-vecp"),
    sym("i32-vecp"),
    sym("u8-vecp"),
    sym("len"),
    sym("length"),
    sym("string-length"),
    sym("vec-len"),
    sym("map-len"),
    sym("char-code"),
    sym("vec"),
    sym("quote"),
    sym("lambda"),
    sym("progn")
  ];
}

/**
 * Retain only keys from `ks` that appear in shadow map `sh` when building a minimal certificate shadow map,
 * carrying each key's kind (`t` value binding vs `'type`) across unchanged.
 */
export function xaoNarrowCertShadowLoop(ks: readonly unknown[], sh: XaoShadowSet, acc: XaoUniqShadowSet): XaoUniqShadowSet {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    if (sh.has(k)) {
      return xaoNarrowCertShadowLoop(tail(ks), sh, mapPut(acc, k, al_map_get_or(sh, k, true)));
    } else {
      return xaoNarrowCertShadowLoop(tail(ks), sh, acc);
    }
  }
}

/** Project a scope's shadow map onto the fixed set of certificate-relevant operator names so Lean proof certificates stay compact. */
export function xaoNarrowCertShadow(sh: unknown): XaoShadowSet {
  if (((sh === null) || (al_len(sh) === 0n))) {
    return new Map();
  } else {
    return xaoNarrowCertShadowLoop(xaoCertShadowKeys(), sh, new Map());
  }
}

/** Check whether an already-split return base type names a user-defined struct, ADT, or type parameter. */
// local
function xaoUserStructBaseWithP(base: unknown, _tpset: unknown): boolean {
  if (((base === null) || al_truthy(xaoFlFormP(base)))) {
    return null;
  } else if (al_truthy(xaoSymBangP(base))) {
    return null;
  } else if (symbolp(base)) {
    return al_bool((!al_truthy(xaoBuiltinTypeNameP(stringDowncase(al_str(base))))));
  } else if ((pairp(base) && symbolp(head(base)))) {
    const hs = stringDowncase(al_str(head(base)));
    return (al_equal(hs, "struct") || al_bool((!al_truthy(xaoBuiltinTypeCtorP(hs)))));
  } else {
    return null;
  }
}

/** Check whether an already-split return base type names a user-defined struct, ADT, or type parameter. */
export function xaoUserStructBaseP(base: unknown): boolean {
  return xaoUserStructBaseWithP(base, null);
}

/** Pure per-defun optimizer with `(type ...)` alias map `aliases`, returning (values opt-form dcnt rcnt vcnt crecs-list). */
export function xaoOptOneDefunFormA(f: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, topShadow: unknown, requireLeanCert: unknown, bmap: unknown, aliases: unknown): unknown {
  const kw = nth(0n, f);
  const fhdr = nth(1n, f);
  const fname = xaoFnHdrName(fhdr);
  const tpset = xaoTparamsSet(xaoFnHdrTparams(fhdr), new Map());
  const epset = xaoEparamsSet(xaoFnHdrEparams(fhdr), new Map());
  const tctx = xaoMakeTctxFullCtors(epset, xaoEnvAl(aliases), tpset, xaoEnvCtors(aliases));
  const params = nth(2n, f);
  const rest = tail(tail(tail(f)));
  const [pok, _fps, _rp] = xaoParseParamsWith(params, true, true, tpset, tctx);
  if ((pok === null)) {
    return [f, 1n, 0n, 0n, null];
  } else {
    const [prefix, body] = xaoSplitDefPartsWith(rest, epset);
    const rawret = xaoPrefixRetType(prefix);
    const rbase = ((rawret === null) ? null : head(xaoSplitRetRefinementWithCtx(rawret, tpset, tctx, topShadow)));
    const rok = (
      al_truthy((
        (rawret === null)
          ? true
          : (
            (!(al_truthy(xaoInlineRefineTypeP(rawret, tpset, tctx))))
              ? xaoTypeExprPWithEff(rbase, tpset, tctx, true)
              : null
          )
      ))
        ? al_bool((!(al_truthy(xaoDefLengthClashP(params, rawret, tpset, xaoEnvAl(aliases))))))
        : null
    );
    if ((rok === null)) {
      return [f, 1n, 0n, 0n, null];
    } else {
      const allowBig = xaoUserStructBaseWithP(rbase, tpset);
      const [psh, piv0] = xaoSplitParamInfoAl(
  params,
  topShadow,
  xaoEnvTaints(aliases),
  allowBig,
  xaoAliasesWithoutTpset(xaoEnvAl(aliases), tpset)
);
      const setqVars = xaoCollectSetqVarsList(body, null);
      const hasSetq = al_bool((!(setqVars === null)));
      const piv = (al_truthy(hasSetq) ? xaoIntvarsDelMutSyms(setqVars, piv0) : piv0);
      const lg = (
        ((!al_truthy(hasSetq)) && al_truthy(xaoT15LitgetOnP(requireLeanCert, bmap)))
          ? xaoT15LitgetBody(body, psh, piv, impureFns)
          : cons(body, 0n)
      );
      const lgChg = ((tail(lg) > 0n) ? xaoLitgetVerifyList(body, head(lg), psh, piv, impureFns) : null);
      const body1 = (al_truthy(lgChg) ? head(lg) : body);
      const [obody00, ok, chg00, bodyCerts0] = (() => {
  const rootK = xaoDefRootClass(fhdr, prefix, body1);
  if ((rootK === null)) {
    return xaoOptExprList(body1, laws, maxIters, nodeCap, impureFns, psh, piv, hasSetq, tctx, null, null, true, null);
  } else {
    return xaoOptRootBody(head(body1), laws, maxIters, nodeCap, impureFns, psh, piv, hasSetq, tctx, rootK);
  }
})();
      const chg0 = (al_truthy(chg00) ? chg00 : lgChg);
      const obody0 = (al_truthy(chg00) ? obody00 : body1);
      const obody = (al_truthy(chg0) ? xaoDefBodyKeepHeader(prefix, body, obody0) : obody0);
      const chg = (al_truthy(chg0) ? (al_eq(obody, obody0) || al_bool((!(al_equal(obody, body))))) : null);
      const bodyCerts = (al_eq(obody, obody0) ? bodyCerts0 : (al_eq(obody, body) ? null : cons(null, tail(bodyCerts0))));
      const certPsh = ((al_truthy(requireLeanCert) && al_truthy(chg)) ? xaoNarrowCertShadow(psh) : null);
      const lawMap = ((al_truthy(requireLeanCert) && al_truthy(chg)) ? al_at(xaoEnsureLawIndex(laws), 4n) : null);
      const revertP = (
        al_truthy(requireLeanCert)
          ? (
            al_truthy(chg)
              ? al_bool((!(al_truthy(xaoDefunCertifiablePCtx(params, allowBig, body, obody, bodyCerts, chg, ok, certPsh, piv, lawMap, bmap, tctx)))))
              : null
          )
          : null
      );
      const useObody = (al_truthy(revertP) ? body : obody);
      const useCerts = (al_truthy(revertP) ? null : bodyCerts);
      const useChg = (al_truthy(revertP) ? null : chg);
      const useOk = (al_truthy(revertP) ? true : ok);
      const nf = (
        (al_truthy(revertP) || (chg === null))
          ? f
          : cons(kw, cons(fhdr, cons(params, xaoAppendFast(prefix, useObody))))
      );
      const nrcnt = (al_truthy(useChg) ? 1n : 0n);
      const customP = (al_truthy(useChg) ? (al_truthy(useOk) ? xaoCertsUseCustomP(bodyCerts, bmap) : null) : null);
      const nvcnt = ((!(al_truthy(useChg) && al_truthy(useOk))) ? 0n : (al_truthy(customP) ? 1000000n : 1n));
      const crecs = (
        (al_truthy(requireLeanCert) && al_truthy(useChg) && al_truthy(useOk))
          ? [[fname, params, allowBig, body, useObody, useCerts, useChg, useOk, certPsh, piv, tctx]]
          : null
      );
      return [nf, 1n, nrcnt, nvcnt, crecs];
    }
  }
}

/** Pure per-defun optimizer without pre-collected aliases. */
export function xaoOptOneDefunForm(f: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, topShadow: unknown, requireLeanCert: unknown, bmap: unknown): unknown {
  return xaoOptOneDefunFormA(f, laws, maxIters, nodeCap, impureFns, topShadow, requireLeanCert, bmap, null);
}

/**
 * Optimize the `def` members of an `(impl (Trait Type) ...)` block with the per-defun optimizer, keeping every
 * non-def member verbatim, and accumulate defun/rewrite/verified counts and Lean certificate records in source order.
 */
export function xaoOptImplMembersLoop(ms: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, topShadow: unknown, requireLeanCert: unknown, bmap: unknown, aliases: unknown, acc: unknown, crecs: unknown, dcnt: unknown, rcnt: unknown, vcnt: unknown): unknown {
  if ((ms === null)) {
    return [reverse(acc), [dcnt, rcnt, vcnt], reverse(crecs)];
  } else {
    const m = head(ms);
    if (al_truthy(xaoOptDefunFormP(m))) {
      const [nm, dd, dr, dv, mcrecs] = xaoOptOneDefunFormA(m, laws, maxIters, nodeCap, impureFns, topShadow, requireLeanCert, bmap, aliases);
      return xaoOptImplMembersLoop(tail(ms), laws, maxIters, nodeCap, impureFns, topShadow, requireLeanCert, bmap, aliases, cons(nm, acc), ((mcrecs === null) ? crecs : xaoRevAppend(mcrecs, crecs)), al_wrap((dcnt + dd)), al_wrap((rcnt + dr)), al_wrap((vcnt + dv)));
    } else {
      return xaoOptImplMembersLoop(tail(ms), laws, maxIters, nodeCap, impureFns, topShadow, requireLeanCert, bmap, aliases, cons(m, acc), crecs, dcnt, rcnt, vcnt);
    }
  }
}

/** Pure per-form optimizer with alias map `aliases`, returning (values opt-form dcnt rcnt vcnt crecs-list). */
export function xaoOptOneTopFormA(f: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, topShadow: unknown, modExps: unknown, requireLeanCert: unknown, bmap: unknown, allowPar: unknown, aliases: unknown): unknown {
  if (al_truthy(xaoOptModuleFormP(f))) {
    const mar = xaoCollectAndValidateAliasesWith(tail(tail(f)), xaoEnvAl(aliases), xaoEnvMt(aliases));
    if ((al_at(mar, 0n) === null)) {
      return [f, xaoCountDefuns(tail(tail(f)), 0n), 0n, 0n, null];
    } else {
      const modShadow = xaoShadowMerge(topShadow, xaoCollectTopShadow(tail(tail(f)), new Map()));
      const [mobody, mcnts, mcrecs] = xaoOptProgramLoopExA(tail(tail(f)), laws, maxIters, nodeCap, impureFns, modShadow, modExps, requireLeanCert, bmap, allowPar, xaoPackTdecls(
  al_at(mar, 1n),
  al_at(mar, 2n),
  xaoCollectModuleTaintsAl(tail(tail(f)), stringDowncase(al_str(head(tail(f)))), xaoEnvTaints(aliases), al_at(mar, 1n))
));
      return [cons(sym("module"), cons(head(tail(f)), mobody)), al_at(mcnts, 0n), al_at(mcnts, 1n), al_at(mcnts, 2n), mcrecs];
    }
  } else if (al_truthy(xaoT18bPreserveImplP(f, topShadow))) {
    return [f, xaoCountDefuns(xaoImplMemberForms(f), 0n), 0n, 0n, null];
  } else if (al_truthy(xaoOptImplFormP(f))) {
    const implShadow = xaoShadowMerge(topShadow, xaoCollectTopShadow(tail(tail(f)), new Map()));
    const [ibody, icnts, icrecs] = xaoOptImplMembersLoop(tail(tail(f)), laws, maxIters, nodeCap, impureFns, implShadow, requireLeanCert, bmap, aliases, null, null, 0n, 0n, 0n);
    return [cons(sym("impl"), cons(head(tail(f)), ibody)), al_at(icnts, 0n), al_at(icnts, 1n), al_at(icnts, 2n), icrecs];
  } else if (al_truthy(xaoOptParamImplFormP(f))) {
    const pms = tail(tail(tail(f)));
    const pimplShadow = xaoShadowMerge(topShadow, xaoCollectTopShadow(pms, new Map()));
    const [pbody, pcnts, pcrecs] = xaoOptImplMembersLoop(pms, laws, maxIters, nodeCap, impureFns, pimplShadow, requireLeanCert, bmap, aliases, null, null, 0n, 0n, 0n);
    return [cons(sym("impl"), cons(head(tail(f)), cons(nth(2n, f), pbody))), al_at(pcnts, 0n), al_at(pcnts, 1n), al_at(pcnts, 2n), pcrecs];
  } else if (al_truthy(xaoOptDefunFormP(f))) {
    return xaoOptOneDefunFormA(f, laws, maxIters, nodeCap, impureFns, topShadow, requireLeanCert, bmap, aliases);
  } else {
    return [f, 0n, 0n, 0n, null];
  }
}

/** Pure per-form optimizer returning (values opt-form dcnt rcnt vcnt crecs-list) */
export function xaoOptOneTopForm(f: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, topShadow: unknown, modExps: unknown, requireLeanCert: unknown, bmap: unknown, allowPar: unknown): unknown {
  return xaoOptOneTopFormA(f, laws, maxIters, nodeCap, impureFns, topShadow, modExps, requireLeanCert, bmap, allowPar, null);
}

/** Packed single-form task wrapper returning (vec opt-form dcnt rcnt vcnt crecs-list) */
export function xaoOptOneFormTask(f: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, topShadow: unknown, requireLeanCert: unknown, bmap: unknown): unknown {
  const [nf, dd, dr, dv, fcrecs] = xaoOptOneTopFormA(f, laws, maxIters, nodeCap, impureFns, topShadow, new Map(), requireLeanCert, bmap, null, null);
  return [nf, dd, dr, dv, fcrecs];
}

/** Sequential program loop with alias map `aliases`, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs). */
export function xaoOptProgramSeqLoopMA(forms: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, topShadow: unknown, modExps: unknown, requireLeanCert: unknown, bmap: unknown, allowPar: unknown, aliases: unknown, acc: unknown, crecs: unknown, dcnt: unknown, rcnt: unknown, vcnt: unknown): unknown {
  if ((forms === null)) {
    return [reverse(acc), [dcnt, rcnt, vcnt], reverse(crecs)];
  } else {
    const f = head(forms);
    if ((pairp(f) && al_eq(head(f), sym("import")))) {
      const nshadow = xaoApplyImportShadow(f, modExps, topShadow);
      return xaoOptProgramSeqLoopMA(tail(forms), laws, maxIters, nodeCap, impureFns, nshadow, modExps, requireLeanCert, bmap, allowPar, aliases, cons(f, acc), crecs, dcnt, rcnt, vcnt);
    } else {
      const [nf, dd, dr, dv, fcrecs] = xaoOptOneTopFormA(f, laws, maxIters, nodeCap, impureFns, topShadow, modExps, requireLeanCert, bmap, allowPar, aliases);
      return xaoOptProgramSeqLoopMA(tail(forms), laws, maxIters, nodeCap, impureFns, topShadow, modExps, requireLeanCert, bmap, allowPar, aliases, cons(nf, acc), ((fcrecs === null) ? crecs : xaoRevAppend(fcrecs, crecs)), al_wrap((dcnt + dd)), al_wrap((rcnt + dr)), al_wrap((vcnt + dv)));
    }
  }
}

/** Sequential program loop returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs) */
export function xaoOptProgramSeqLoopM(forms: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, topShadow: unknown, modExps: unknown, requireLeanCert: unknown, bmap: unknown, allowPar: unknown, acc: unknown, crecs: unknown, dcnt: unknown, rcnt: unknown, vcnt: unknown): unknown {
  return xaoOptProgramSeqLoopMA(forms, laws, maxIters, nodeCap, impureFns, topShadow, modExps, requireLeanCert, bmap, allowPar, null, acc, crecs, dcnt, rcnt, vcnt);
}

/** Sequential whole-program optimization driver collecting in-file module exports and type declarations first. */
export function xaoOptProgramSeqLoop(forms: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, topShadow: unknown, requireLeanCert: unknown, bmap: unknown, allowPar: unknown, acc: unknown, crecs: unknown, dcnt: unknown, rcnt: unknown, vcnt: unknown): unknown {
  const ar = xaoCollectAndValidateAliasesWith(forms, new Map(), new Map());
  if ((al_at(ar, 0n) === null)) {
    return [forms, [xaoCountDefuns(forms, 0n), 0n, 0n], null];
  } else {
    return xaoOptProgramSeqLoopMA(forms, xaoEnsureLawIndex(laws), maxIters, nodeCap, impureFns, topShadow, xaoCollectModExports(forms, new Map()), requireLeanCert, bmap, allowPar, xaoPackTdecls(al_at(ar, 1n), al_at(ar, 2n), xaoCollectTaintDeclsAl(forms, new Map(), al_at(ar, 1n))), acc, crecs, dcnt, rcnt, vcnt);
  }
}

/** Pre-tag each top-level form with its effective shadow map across sequential (import ...) forms */
export function xaoPairFormsWithShadow(forms: unknown, shadow: unknown, modExps: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((pairp(f) && al_eq(head(f), sym("import")))) {
      const nshadow = xaoApplyImportShadow(f, modExps, shadow);
      return xaoPairFormsWithShadow(tail(forms), nshadow, modExps, cons(cons(shadow, f), acc));
    } else {
      return xaoPairFormsWithShadow(tail(forms), shadow, modExps, cons(cons(shadow, f), acc));
    }
  }
}

/** Optimize a chunk of shadow-tagged top-level forms sequentially under `aliases` and accumulate counts and proof records. */
export function xaoOptPformsSeqLoopA(pforms: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, modExps: unknown, requireLeanCert: unknown, bmap: unknown, aliases: unknown, acc: unknown, crecs: unknown, dcnt: unknown, rcnt: unknown, vcnt: unknown): unknown {
  if ((pforms === null)) {
    return [reverse(acc), [dcnt, rcnt, vcnt], reverse(crecs)];
  } else {
    const pf = head(pforms);
    const fshadow = head(pf);
    const f = tail(pf);
    const [nf, dd, dr, dv, fcrecs] = xaoOptOneTopFormA(f, laws, maxIters, nodeCap, impureFns, fshadow, modExps, requireLeanCert, bmap, null, aliases);
    return xaoOptPformsSeqLoopA(tail(pforms), laws, maxIters, nodeCap, impureFns, modExps, requireLeanCert, bmap, aliases, cons(nf, acc), ((fcrecs === null) ? crecs : xaoRevAppend(fcrecs, crecs)), al_wrap((dcnt + dd)), al_wrap((rcnt + dr)), al_wrap((vcnt + dv)));
  }
}

/** Worker entrypoint optimizing one AST-weighted chunk of top-level forms under `aliases` for pmap-vec parallel execution. */
export function xaoOptProgramChunkA(pforms: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, modExps: unknown, requireLeanCert: unknown, bmap: unknown, aliases: unknown): unknown {
  const [oforms, cnts, crecs] = xaoOptPformsSeqLoopA(pforms, laws, maxIters, nodeCap, impureFns, modExps, requireLeanCert, bmap, aliases, null, null, 0n, 0n, 0n);
  return [oforms, cnts, crecs];
}

/** Worker entrypoint optimizing one AST-weighted chunk of top-level forms without pre-collected aliases. */
export function xaoOptProgramChunk(pforms: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, modExps: unknown, requireLeanCert: unknown, bmap: unknown): unknown {
  return xaoOptProgramChunkA(pforms, laws, maxIters, nodeCap, impureFns, modExps, requireLeanCert, bmap, null);
}

/**
 * AST-weighted 4-chunk deterministic splitter for balanced 4-core pmap-vec dispatch
 * Estimate optimization work weight for a top-level form using its AST size (defuns, modules and impls weighted, others 1).
 */
export function xaoFormOptWeight(f: unknown): bigint {
  if ((pairp(f) &&
    (al_truthy(xaoDefunHeadP(head(f))) ||
      al_eq(head(f), sym("module")) ||
      al_eq(head(f), sym("impl"))))) {
    return al_wrap((xaoAstSize(f) + 1n));
  } else {
    return 1n;
  }
}

/** Annotate each item with its integer optimization weight using a checked weight function and sum the total weight. */
export function xaoWeighItemsLoop<A>(items: readonly A[], weightFn: ((a0: A) => bigint), tot: bigint, acc: readonly [bigint, A][]): [bigint, readonly [bigint, A][]] {
  if ((items === null)) {
    return [tot, reverse(acc)];
  } else {
    const it = head(items);
    const w = weightFn(it);
    return xaoWeighItemsLoop(tail(items), weightFn, al_wrap((tot + w)), cons(cons(w, it), acc));
  }
}

/** Strip weight prefixes from a list of weighted items. */
export function xaoUnwrapWformsLoop<A, B>(wforms: readonly [A, B][], acc: readonly B[]): readonly B[] {
  if ((wforms === null)) {
    return reverse(acc);
  } else {
    return xaoUnwrapWformsLoop(tail(wforms), cons(head(wforms)[1], acc));
  }
}

/** Greedily slice a prefix of weighted items closest to a target weight budget. */
export function xaoTakeWeightChunk<A>(wforms: readonly [bigint, A][], target: bigint, curW: bigint, acc: readonly A[]): [readonly A[], readonly [bigint, A][], bigint] {
  if ((wforms === null)) {
    return [reverse(acc), null, curW];
  } else {
    const item = head(wforms);
    const w = item[0];
    const f = item[1];
    const nw = al_wrap((curW + w));
    if (((!(acc === null)) && (nw > target) && (al_wrap((nw - target)) > al_wrap((target - curW))))) {
      return [reverse(acc), wforms, curW];
    } else {
      return xaoTakeWeightChunk(tail(wforms), target, nw, cons(f, acc));
    }
  }
}

/** Partition items into 4 weight-balanced deterministic chunks using a checked weight function. */
export function xaoSplit4ChunksBy<A>(items: readonly A[], weightFn: ((a0: A) => bigint)): readonly (readonly A[])[] {
  const [tot, wforms0] = xaoWeighItemsLoop(items, weightFn, 0n, null);
  const t0 = al_div(tot, 4n);
  const [ch0, rem1, w0] = xaoTakeWeightChunk(wforms0, t0, 0n, null);
  const remw1 = al_wrap((tot - w0));
  const t1 = al_div(remw1, 3n);
  const [ch1, rem2, w1] = xaoTakeWeightChunk(rem1, t1, 0n, null);
  const remw2 = al_wrap((remw1 - w1));
  const t2 = al_div(remw2, 2n);
  const [ch2, rem3, _w2] = xaoTakeWeightChunk(rem2, t2, 0n, null);
  const ch3 = xaoUnwrapWformsLoop(rem3, null);
  return [ch0, ch1, ch2, ch3];
}

/** Partition shadow-tagged top-level forms into 4 AST-balanced deterministic chunks for 4-core pmap-vec optimization. */
/** @ensures al_truthy([pair(xaoShadowSet, any)]) */
export function xaoSplit4Chunks(pforms: readonly [XaoShadowSet, unknown][]): readonly unknown[] {
  return xaoSplit4ChunksBy(pforms, ((pf) => {
    return xaoFormOptWeight(tail(pf));
  }));
}

/** Run a checked worker function across a vector of work chunks in parallel via pmap-vec. */
export function xaoPmapChunks<A, B>(worker: ((a0: A) => B), chunks: readonly A[]): readonly B[] {
  return pmapVec(worker, chunks);
}

/** Reassemble optimized forms, rewrite/verification counts, and Lean cert records from 4 parallel chunks in exact order. */
export function xaoMergeChunkResults(res: readonly (readonly unknown[])[]): [readonly unknown[], readonly unknown[], readonly (readonly unknown[])[]] {
  const r0 = al_at(res, 0n);
  const r1 = al_at(res, 1n);
  const r2 = al_at(res, 2n);
  const r3 = al_at(res, 3n);
  const c0 = al_at(r0, 1n);
  const c1 = al_at(r1, 1n);
  const c2 = al_at(r2, 1n);
  const c3 = al_at(r3, 1n);
  const dcnt = al_wrap((al_wrap((al_at(c0, 0n) + al_at(c1, 0n))) + al_wrap((al_at(c2, 0n) + al_at(c3, 0n)))));
  const rcnt = al_wrap((al_wrap((al_at(c0, 1n) + al_at(c1, 1n))) + al_wrap((al_at(c2, 1n) + al_at(c3, 1n)))));
  const vcnt = al_wrap((al_wrap((al_at(c0, 2n) + al_at(c1, 2n))) + al_wrap((al_at(c2, 2n) + al_at(c3, 2n)))));
  const oforms = xaoAppendFast(
    al_at(r0, 0n),
    xaoAppendFast(al_at(r1, 0n), xaoAppendFast(al_at(r2, 0n), al_at(r3, 0n)))
  );
  const crecs = xaoAppendFast(
    al_at(r0, 2n),
    xaoAppendFast(al_at(r1, 2n), xaoAppendFast(al_at(r2, 2n), al_at(r3, 2n)))
  );
  return [oforms, [dcnt, rcnt, vcnt], crecs];
}

/** Detect whether a program contains any top-level `import` form so parallel chunking knows whether per-form import shadowing must be precomputed. */
export function xaoHasTopImportP(forms: readonly unknown[]): boolean {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) && al_eq(head(head(forms)), sym("import")))) {
    return true;
  } else {
    return xaoHasTopImportP(tail(forms));
  }
}

/** Optimize one chunk of top-level forms sharing a uniform `top-shadow` map and `aliases`. */
export function xaoOptFormsChunkUniformA(forms: readonly unknown[], laws: unknown, maxIters: bigint, nodeCap: bigint, impureFns: unknown, topShadow: XaoShadowSet, modExps: XaoModExports, requireLeanCert: boolean, bmap: XaoSymSet, aliases: unknown): readonly unknown[] {
  const [oforms, cnts, crecs] = xaoOptProgramSeqLoopMA(forms, laws, maxIters, nodeCap, impureFns, topShadow, modExps, requireLeanCert, bmap, null, aliases, null, null, 0n, 0n, 0n);
  return [oforms, cnts, crecs];
}

/** Optimize one chunk of top-level forms sharing a uniform `top-shadow` map without pre-collected aliases. */
export function xaoOptFormsChunkUniform(forms: readonly unknown[], laws: unknown, maxIters: bigint, nodeCap: bigint, impureFns: unknown, topShadow: XaoShadowSet, modExps: XaoModExports, requireLeanCert: boolean, bmap: XaoSymSet): readonly unknown[] {
  return xaoOptFormsChunkUniformA(forms, laws, maxIters, nodeCap, impureFns, topShadow, modExps, requireLeanCert, bmap, null);
}

/** Partition plain top-level forms into 4 weight-balanced chunks for parallel optimization via `pmap-vec`. */
export function xaoSplit4ChunksPlain(forms: readonly unknown[]): readonly (readonly unknown[])[] {
  return xaoSplit4ChunksBy(forms, xaoFormOptWeight);
}

/** Whole-program optimizer with alias map `aliases`, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs). */
export function xaoOptProgramLoopExA(forms: readonly unknown[], laws: unknown, maxIters: bigint, nodeCap: bigint, impureFns: unknown, topShadow: XaoShadowSet, modExps: XaoModExports, requireLeanCert: boolean, bmap: XaoSymSet, allowPar: boolean, aliases: unknown): unknown {
  if (((allowPar === null) || (xaoProperListLen(forms) < 8n))) {
    return xaoOptProgramSeqLoopMA(forms, laws, maxIters, nodeCap, impureFns, topShadow, modExps, requireLeanCert, bmap, allowPar, aliases, null, null, 0n, 0n, 0n);
  } else if (al_truthy(xaoHasTopImportP(forms))) {
    const __th_1 = null;
    const __th_2 = xaoPairFormsWithShadow(forms, topShadow, modExps, __th_1);
    const __th_3 = xaoSplit4Chunks(__th_2);
    const __th_4 = xaoPmapChunks(((ch) => {
      return xaoOptProgramChunkA(ch, laws, maxIters, nodeCap, impureFns, modExps, requireLeanCert, bmap, aliases);
    }), __th_3);
    return xaoMergeChunkResults(__th_4);
  } else {
    const __th_1 = forms;
    const __th_2 = xaoSplit4ChunksPlain(__th_1);
    const __th_3 = xaoPmapChunks(((ch) => {
      return xaoOptFormsChunkUniformA(ch, laws, maxIters, nodeCap, impureFns, topShadow, modExps, requireLeanCert, bmap, aliases);
    }), __th_2);
    return xaoMergeChunkResults(__th_3);
  }
}

/** Whole-program optimizer without pre-collected aliases, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs). */
export function xaoOptProgramLoopEx(forms: readonly unknown[], laws: unknown, maxIters: bigint, nodeCap: bigint, impureFns: unknown, topShadow: XaoShadowSet, modExps: XaoModExports, requireLeanCert: boolean, bmap: XaoSymSet, allowPar: boolean): unknown {
  return xaoOptProgramLoopExA(forms, laws, maxIters, nodeCap, impureFns, topShadow, modExps, requireLeanCert, bmap, allowPar, null);
}

/** Top-level program optimization loop with module-export and type-declaration resolution and parallel dispatch enabled. */
export function xaoOptProgramLoop(forms: readonly unknown[], laws: unknown, maxIters: bigint, nodeCap: bigint, impureFns: unknown, topShadow: XaoShadowSet, requireLeanCert: boolean, bmap: XaoSymSet): unknown {
  const ar = xaoCollectAndValidateAliasesWith(forms, new Map(), new Map());
  if ((al_at(ar, 0n) === null)) {
    return [forms, [xaoCountDefuns(forms, 0n), 0n, 0n], null];
  } else {
    return xaoOptProgramLoopExA(forms, laws, maxIters, nodeCap, impureFns, topShadow, xaoCollectModExports(forms, new Map()), requireLeanCert, bmap, true, xaoPackTdecls(al_at(ar, 1n), al_at(ar, 2n), xaoCollectTaintDeclsAl(forms, new Map(), al_at(ar, 1n))));
  }
}

/**
 * Optimize a whole program under an initial `top-shadow`, `mod-exps`, and pre-resolved external `mod-tdecls` table.
 * Wave-T15: `litget` enables the literal-get law (callers pass nil under `--equiv-orig`; it never runs under
 * `require-lean-cert` either way).
 */
// local
function xaoOptimizeProgramCertWithShadowExT(forms: readonly unknown[], laws: unknown, maxIters: bigint, nodeCap: bigint, requireLeanCert: boolean, topShadow: XaoShadowSet, modExps: XaoModExports, modTdecls: unknown): unknown {
  return xaoOptimizeProgramCertWithShadowExTl(forms, laws, maxIters, nodeCap, requireLeanCert, topShadow, modExps, modTdecls, al_bool((!al_truthy(requireLeanCert))));
}

/** Optimize a whole program under an initial `top-shadow`, `mod-exps`, external `mod-tdecls` and the literal-get switch. */
export function xaoOptimizeProgramCertWithShadowExTl(forms: readonly unknown[], laws: unknown, maxIters: bigint, nodeCap: bigint, requireLeanCert: boolean, topShadow: XaoShadowSet, modExps: XaoModExports, modTdecls: unknown, litget: boolean): unknown {
  const origNodes = xaoProgAstSize(forms);
  const ar = xaoCollectAndValidateAliasesWith(forms, new Map(), ((modTdecls === null) ? new Map() : modTdecls));
  if ((al_at(ar, 0n) === null)) {
    return [forms, [xaoCountDefuns(forms, 0n), 0n, 0n, origNodes, origNodes, 0n], null];
  } else {
    const aliases = xaoPackTdecls(al_at(ar, 1n), al_at(ar, 2n), xaoCollectTaintDeclsAl(forms, new Map(), al_at(ar, 1n)));
    const impureFns = xaoFindImpureDefunsWith(forms, aliases);
    const lawIdx = xaoEnsureLawIndex(laws);
    const bmap0 = xaoBuiltinLawNamesMap();
    const bmap = (
      (al_truthy(litget) && (!al_truthy(requireLeanCert)))
        ? mapPut(bmap0, xaoT15LitgetFlag(), true)
        : bmap0
    );
    const [oforms, cnts, crecs] = xaoOptProgramLoopExA(forms, lawIdx, maxIters, nodeCap, impureFns, topShadow, modExps, requireLeanCert, bmap, true, aliases);
    const rcnt = al_at(cnts, 1n);
    const optNodes = ((rcnt === 0n) ? origNodes : xaoProgAstSize(oforms));
    return [oforms, [
      al_at(cnts, 0n),
      rcnt,
      al_mod(al_at(cnts, 2n), 1000000n),
      origNodes,
      optNodes,
      al_div(al_at(cnts, 2n), 1000000n)
    ], crecs];
  }
}

/** Optimize a whole program under an initial `top-shadow` map and return rewritten forms, node/rewrite statistics, and Lean certificate records. */
export function xaoOptimizeProgramCertWithShadowEx(forms: readonly unknown[], laws: unknown, maxIters: bigint, nodeCap: bigint, requireLeanCert: boolean, topShadow: XaoShadowSet, modExps: XaoModExports): unknown {
  return xaoOptimizeProgramCertWithShadowExT(forms, laws, maxIters, nodeCap, requireLeanCert, topShadow, modExps, new Map());
}

/** Optimize a whole program under a given `top-shadow` map while computing in-file module exports on demand. */
export function xaoOptimizeProgramCertWithShadow(forms: readonly unknown[], laws: unknown, maxIters: bigint, nodeCap: bigint, requireLeanCert: boolean, topShadow: XaoShadowSet): unknown {
  return xaoOptimizeProgramCertWithShadowEx(forms, laws, maxIters, nodeCap, requireLeanCert, topShadow, xaoCollectModExports(forms, new Map()));
}

/** Run whole-program optimization with impurity/shadow analysis, decoding verified vs unverified-custom rewrite counts. */
export function xaoOptimizeProgramCertEx(forms: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, requireLeanCert: unknown): unknown {
  return xaoOptimizeProgramCertWithShadow(forms, laws, maxIters, nodeCap, requireLeanCert, xaoCollectTopShadow(forms, new Map()));
}

/** Optimize a program while enforcing Lean 4 certificateability (reverting uncertifiable rewrites). */
export function xaoOptimizeProgramCert(forms: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown): unknown {
  return xaoOptimizeProgramCertEx(forms, laws, maxIters, nodeCap, true);
}

/** Optimize a program without requiring Lean 4 certificate emission, returning forms and summary counts. */
export function xaoOptimizeProgram(forms: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown): unknown {
  const [oforms, sv, _crecs] = xaoOptimizeProgramCertEx(forms, laws, maxIters, nodeCap, null);
  return [oforms, al_at(sv, 0n), al_at(sv, 1n), al_at(sv, 2n), al_at(sv, 3n), al_at(sv, 4n)];
}

