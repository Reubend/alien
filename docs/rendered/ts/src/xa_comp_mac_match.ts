// [Alien pure view (ts) | 162 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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

/** Wraps multiple forms in `progn`, returning `nil` or the single form directly when no wrapper is needed. */
export function xaMacMkProgn(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return cons(sym("progn"), xs);
  }
}

/** Right-folds a reversed list of test expressions into nested binary `(and ...)` forms. */
export function xaMacMkAndLoop(rxs: unknown, acc: unknown): unknown {
  if ((rxs === null)) {
    return acc;
  } else {
    return xaMacMkAndLoop(tail(rxs), [sym("and"), head(rxs), acc]);
  }
}

/** Conjoins pattern test expressions into nested `and` forms (`t` when empty). */
export function xaMacMkAnd(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((tail(xs) === null)) {
    return head(xs);
  } else {
    const rxs = reverse(xs);
    return xaMacMkAndLoop(tail(rxs), head(rxs));
  }
}

/** Checks whether any disjunct is constant `t` so `xa-mac-mk-or` can collapse the whole disjunction to `t`. */
export function xaMacHasTrueP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_eq(head(xs), true)) {
    return true;
  } else {
    return xaMacHasTrueP(tail(xs));
  }
}

/** Right-folds a reversed list of test expressions into nested binary `(or ...)` forms. */
export function xaMacMkOrLoop(rxs: unknown, acc: unknown): unknown {
  if ((rxs === null)) {
    return acc;
  } else {
    return xaMacMkOrLoop(tail(rxs), [sym("or"), head(rxs), acc]);
  }
}

/** Disjoins pattern test expressions into nested `or` forms, collapsing to `t` if any branch is trivially true. */
export function xaMacMkOr(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xaMacHasTrueP(xs))) {
    return true;
  } else if ((tail(xs) === null)) {
    return head(xs);
  } else {
    const rxs = reverse(xs);
    return xaMacMkOrLoop(tail(rxs), head(rxs));
  }
}

/** Right-folds reversed `(list ...)` pattern elements into nested `(cons ... nil)` patterns. */
export function xaMacDesugarListLoop(rpats: unknown, acc: unknown): unknown {
  if ((rpats === null)) {
    return acc;
  } else {
    return xaMacDesugarListLoop(tail(rpats), [sym("cons"), head(rpats), acc]);
  }
}

/** Lowers a `(list p1 ... pn)` match pattern into nested `cons` patterns. */
export function xaMacDesugarList(pats: unknown): unknown {
  return xaMacDesugarListLoop(reverse(pats), null);
}

/**
 * Tests whether a pattern atom is a binding variable (excluding wildcard `_` and literals `nil`, `t`); `else`
 * binds like any name, only a bare top-level `else` clause head is a catch-all (`xa-mac-norm-top-else`).
 */
export function xaMacPatIsVarP(pat: unknown): unknown {
  if ((symbolp(pat) === null)) {
    return null;
  } else {
    const nm = stringDowncase(al_str(pat));
    return (
      al_bool((!(al_equal(nm, "_")))) &&
      (al_bool((!(al_equal(nm, "nil")))) && al_bool((!(al_equal(nm, "t")))))
    );
  }
}

/** Explicit-stack walk testing whether a pattern contains any binding variables outside quoted literals. */
export function xaMacPatHasVarsLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const p = head(stk);
    const rem = tail(stk);
    if (al_truthy(xaMacPatIsVarP(p))) {
      return true;
    } else if ((pairp(p) === null)) {
      return xaMacPatHasVarsLoop(rem);
    } else {
      const hd = head(p);
      if ((symbolp(hd) &&
        (al_equal(stringDowncase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit")))) {
        return xaMacPatHasVarsLoop(rem);
      } else {
        return xaMacPatHasVarsLoop(xaRevPrepend(tail(p), rem));
      }
    }
  }
}

/** Predicate reporting whether a match pattern binds at least one variable. */
export function xaMacPatHasVarsP(pat: unknown): unknown {
  return xaMacPatHasVarsLoop([pat]);
}

/**
 * The user-form preflight reserves __xa_ binders before match expansion.
 * Generated tests and projections can therefore call __xa_b_ aliases directly.
 * Pairs each vector, struct, or ADT subpattern with its `__xa_b_vec-ref` projection expression.
 */
export function xaMacPtVecItems(args: unknown, vs: unknown, idx: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    return xaMacPtVecItems(tail(args), vs, (idx + 1n), cons(cons(head(args), [sym("__xa_b_vec-ref"), vs, idx]), acc));
  }
}

/** Pairs every alternative of an `or`-pattern with the same scrutinee symbol for test compilation. */
export function xaMacPtOrItems(args: unknown, vs: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    return xaMacPtOrItems(tail(args), vs, cons(cons(head(args), vs), acc));
  }
}

/**
 * Emits the tightest equality test (`__xa_b_null`, `__xa_b_eq` for symbols/fixnums, else `__xa_b_equal`)
 * for a quote pattern.
 */
export function xaMacPtQuote(pat: unknown, qv: unknown, vexpr: unknown): unknown {
  if ((qv === null)) {
    return [sym("__xa_b_null"), vexpr];
  } else if ((symbolp(qv) || (numberp(qv) && al_truthy(xaFixnumFits(qv))))) {
    return [sym("__xa_b_eq"), vexpr, pat];
  } else {
    return [sym("__xa_b_equal"), vexpr, pat];
  }
}

/** Explicit-stack continuation compiler lowering a `match` pattern to a boolean predicate over a scrutinee. */
export function xaMacPtEval(pat: unknown, vexpr: unknown, allowAdt: unknown, kstk: unknown, stbl: unknown, gid: unknown): unknown {
  if ((pat === null)) {
    return xaMacPtCont([sym("__xa_b_null"), vexpr], allowAdt, kstk, stbl, gid);
  } else if (al_eq(pat, true)) {
    return xaMacPtCont([sym("__xa_b_eq"), vexpr, [sym("quote"), true]], allowAdt, kstk, stbl, gid);
  } else if (numberp(pat)) {
    if (al_truthy(xaFixnumFits(pat))) {
      return xaMacPtCont([sym("__xa_b_eq"), vexpr, pat], allowAdt, kstk, stbl, gid);
    } else {
      return xaMacPtCont([sym("__xa_b_equal"), vexpr, pat], allowAdt, kstk, stbl, gid);
    }
  } else if (stringp(pat)) {
    return xaMacPtCont([sym("__xa_b_equal"), vexpr, pat], allowAdt, kstk, stbl, gid);
  } else if (symbolp(pat)) {
    const nm = stringDowncase(al_str(pat));
    if (al_equal(nm, "nil")) {
      return xaMacPtCont([sym("__xa_b_null"), vexpr], allowAdt, kstk, stbl, gid);
    } else if (al_equal(nm, "t")) {
      return xaMacPtCont([sym("__xa_b_eq"), vexpr, [sym("quote"), true]], allowAdt, kstk, stbl, gid);
    } else {
      const vhit = (al_truthy(allowAdt) ? xaAvlGet(("__data_var:" + nm), stbl) : null);
      if ((vhit === null)) {
        return xaMacPtCont(true, allowAdt, kstk, stbl, gid);
      } else {
        const vrec = tail(vhit);
        const nf = xaListLen(nth(3n, vrec));
        if ((!(al_equal(nf, 0n)))) {
          throw new Error(("Match error: variant " + (nm + (" expects " + (al_str(nf) + " fields, got 0")))));
        } else {
          const tagk = nth(2n, vrec);
          if (symbolp(vexpr)) {
            return xaMacPtCont([
              sym("and"),
              [sym("__xa_b_vecp"), vexpr],
              [
                sym("and"),
                [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vexpr], 1n],
                [sym("__xa_b_eq"), [sym("__xa_b_vec-ref"), vexpr, 0n], tagk]
              ]
            ], allowAdt, kstk, stbl, gid);
          } else {
            const gp = xaMacGensym(gid);
            const vs = head(gp);
            const gid1 = tail(gp);
            const hdr = [
              sym("and"),
              [sym("__xa_b_vecp"), vs],
              [
                sym("and"),
                [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vs], 1n],
                [sym("__xa_b_eq"), [sym("__xa_b_vec-ref"), vs, 0n], tagk]
              ]
            ];
            return xaMacPtCont(hdr, allowAdt, cons([2n, vs, vexpr], kstk), stbl, gid1);
          }
        }
      }
    }
  } else if ((pairp(pat) === null)) {
    return xaMacPtCont([sym("__xa_b_equal"), vexpr, pat], allowAdt, kstk, stbl, gid);
  } else {
    const hd = head(pat);
    const args = tail(pat);
    if ((symbolp(hd) === null)) {
      throw new Error("match: invalid pattern");
    } else {
      const hn = stringDowncase(al_str(hd));
      if (al_equal(hn, "quote")) {
        if ((pairp(args) && (tail(args) === null))) {
          return xaMacPtCont(xaMacPtQuote(pat, head(args), vexpr), allowAdt, kstk, stbl, gid);
        } else {
          throw new Error("Match error: quote pattern expects 1 argument");
        }
      } else if (al_equal(hn, "__xa_vec_lit")) {
        return xaMacPtCont([sym("__xa_b_equal"), vexpr, pat], allowAdt, kstk, stbl, gid);
      } else if (al_equal(hn, "list")) {
        return xaMacPtEval(xaMacDesugarList(args), vexpr, allowAdt, kstk, stbl, gid);
      } else {
        return xaMacPtCompound(hn, args, vexpr, allowAdt, kstk, stbl, gid);
      }
    }
  }
}

/** Hoists a non-symbol scrutinee into a fresh gensym before compiling compound pattern tests so it evaluates once. */
export function xaMacPtCompound(hn: unknown, args: unknown, vexpr: unknown, allowAdt: unknown, kstk: unknown, stbl: unknown, gid: unknown): unknown {
  if (symbolp(vexpr)) {
    return xaMacPtCompoundSym(hn, args, vexpr, allowAdt, kstk, stbl, gid);
  } else {
    const gp = xaMacGensym(gid);
    const vs = head(gp);
    const gid1 = tail(gp);
    return xaMacPtCompoundSym(hn, args, vs, allowAdt, cons([2n, vs, vexpr], kstk), stbl, gid1);
  }
}

/** Compiles structural predicates for `cons`, `vec`, `or`, struct, and ADT variant patterns with arity checking. */
export function xaMacPtCompoundSym(hn: unknown, args: unknown, vs: unknown, allowAdt: unknown, kstk: unknown, stbl: unknown, gid: unknown): unknown {
  if (al_equal(hn, "cons")) {
    if ((!(al_equal(xaListLen(args), 2n)))) {
      throw new Error("match: cons pattern expects 2 args");
    } else {
      const p1 = head(args);
      const p2 = nth(1n, args);
      const fr = [0n, [[sym("__xa_b_pairp"), vs]], [cons(p2, [sym("__xa_b_cdr"), vs])]];
      return xaMacPtEval(p1, [sym("__xa_b_car"), vs], allowAdt, cons(fr, kstk), stbl, gid);
    }
  } else if (al_equal(hn, "vec")) {
    const k = xaListLen(args);
    const hdr = [sym("and"), [sym("__xa_b_vecp"), vs], [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vs], k]];
    if ((args === null)) {
      return xaMacPtCont(hdr, allowAdt, kstk, stbl, gid);
    } else {
      const items = xaMacPtVecItems(args, vs, 0n, null);
      const fr = [0n, [hdr], tail(items)];
      return xaMacPtEval(head(head(items)), tail(head(items)), allowAdt, cons(fr, kstk), stbl, gid);
    }
  } else if (al_equal(hn, "or")) {
    if ((args === null)) {
      return xaMacPtCont(null, allowAdt, kstk, stbl, gid);
    } else {
      const items = xaMacPtOrItems(args, vs, null);
      const fr = [1n, null, tail(items)];
      return xaMacPtEval(head(head(items)), tail(head(items)), allowAdt, cons(fr, kstk), stbl, gid);
    }
  } else {
    const shit = xaAvlGet(stringDowncase(hn), stbl);
    if ((shit === null)) {
      const vhit = xaAvlGet(("__data_var:" + stringDowncase(hn)), stbl);
      if ((vhit === null)) {
        throw new Error(("match: unknown pattern head: " + hn));
      } else {
        const vrec = tail(vhit);
        const tagk = nth(2n, vrec);
        const nf = xaListLen(nth(3n, vrec));
        if ((!(al_equal(xaListLen(args), nf)))) {
          throw new Error(("Match error: variant " + (stringDowncase(hn) + (" expects " + (al_str(nf) + (" fields, got " + al_str(xaListLen(args))))))));
        } else {
          const hdr = [
            sym("and"),
            [sym("__xa_plain_vec_p"), vs],
            [
              sym("and"),
              [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vs], (nf + 1n)],
              [sym("__xa_b_eq"), [sym("__xa_b_vec-ref"), vs, 0n], tagk]
            ]
          ];
          if ((args === null)) {
            return xaMacPtCont(hdr, allowAdt, kstk, stbl, gid);
          } else {
            const items = xaMacPtVecItems(args, vs, 1n, null);
            const fr = [0n, [hdr], tail(items)];
            return xaMacPtEval(head(head(items)), tail(head(items)), allowAdt, cons(fr, kstk), stbl, gid);
          }
        }
      }
    } else {
      const tag = head(tail(shit));
      const nf = tail(tail(shit));
      const rhit = xaAvlGet(("__struct_raw:" + stringDowncase(hn)), stbl);
      const rk = ((rhit === null) ? null : tail(rhit));
      if ((!(al_equal(xaListLen(args), nf)))) {
        throw new Error(("match: wrong arity for struct " + hn));
      } else {
        const hdr = (al_eq(rk, sym("f64")) ? [sym("__xa_raw_f64_struct_p"), vs, nf, [sym("quote"), tag]] : (al_eq(rk, sym("i64")) ? [sym("__xa_raw_i64_struct_p"), vs, nf, [sym("quote"), tag]] : [
          sym("and"),
          [sym("__xa_plain_vec_p"), vs],
          [
            sym("and"),
            [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vs], (nf + 1n)],
            [sym("__xa_b_eq"), [sym("__xa_b_vec-ref"), vs, 0n], [sym("quote"), tag]]
          ]
        ]));
        if ((args === null)) {
          return xaMacPtCont(hdr, allowAdt, kstk, stbl, gid);
        } else {
          const items = xaMacPtVecItems(args, vs, 1n, null);
          const fr = [0n, [hdr], tail(items)];
          return xaMacPtEval(head(head(items)), tail(head(items)), allowAdt, cons(fr, kstk), stbl, gid);
        }
      }
    }
  }
}

/** Continuation handler for `xa-mac-pt-eval` combining tests with `and`, `or`, or hoisted scrutinee `let` bindings. */
export function xaMacPtCont(val: unknown, allowAdt: unknown, kstk: unknown, stbl: unknown, gid: unknown): unknown {
  if ((kstk === null)) {
    return cons(val, gid);
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const done = nth(1n, fr);
      const todo = nth(2n, fr);
      const ndone = (al_eq(val, true) ? done : cons(val, done));
      if ((todo === null)) {
        return xaMacPtCont(xaMacMkAnd(reverse(ndone)), allowAdt, rem, stbl, gid);
      } else {
        const nxt = head(todo);
        return xaMacPtEval(head(nxt), tail(nxt), allowAdt, cons([0n, ndone, tail(todo)], rem), stbl, gid);
      }
    } else if (al_equal(kind, 1n)) {
      const done = nth(1n, fr);
      const todo = nth(2n, fr);
      const ndone = cons(val, done);
      if ((todo === null)) {
        return xaMacPtCont(xaMacMkOr(reverse(ndone)), allowAdt, rem, stbl, gid);
      } else {
        const nxt = head(todo);
        return xaMacPtEval(head(nxt), tail(nxt), allowAdt, cons([1n, ndone, tail(todo)], rem), stbl, gid);
      }
    } else {
      const vs = nth(1n, fr);
      const vexpr = nth(2n, fr);
      const wrapped = (al_eq(val, true) ? true : [sym("let"), [[vs, vexpr]], val]);
      return xaMacPtCont(wrapped, allowAdt, rem, stbl, gid);
    }
  }
}

/**
 * Pushes variable-bearing vector/struct/variant subpatterns onto the binding worklist with `__xa_b_vec-ref`
 * projections.
 */
export function xaMacPbPushVec(pats: unknown, vs: unknown, idx: unknown, stk: unknown): unknown {
  if ((pats === null)) {
    return stk;
  } else {
    const p = head(pats);
    const nstk = (al_truthy(xaMacPatHasVarsP(p)) ? cons(cons(p, [sym("__xa_b_vec-ref"), vs, idx]), stk) : stk);
    return xaMacPbPushVec(tail(pats), vs, (idx - 1n), nstk);
  }
}

/**
 * Field read of slot `idx` (1-based) of a matched ADT variant `vname` held in `vs`. A field with a declared type
 * reads through a 4-slot `(__xa_uniq nil read nil (quote (accessor type)))` marker: `xa-gtyp-eval-uniq` types the
 * binder exactly like the accessor call `(<variant>-<field> vs)`, and the annotation strip drops it before codegen.
 */
export function xaMacAdtFldProj(vs: unknown, idx: unknown, vname: unknown, stbl: unknown): unknown {
  const proj = [sym("__xa_b_vec-ref"), vs, idx];
  const vrec = (
    ((vname === null) || (symbolp(vs) === null))
      ? null
      : xaSbGetVal(("__data_var:" + vname), stbl)
  );
  const fnm = ((vrec === null) ? null : xaNthSafe((idx - 1n), nth(3n, vrec)));
  const drec = ((fnm === null) ? null : xaSbGetVal(("__data_type:" + nth(0n, vrec)), stbl));
  const raws = ((drec === null) ? null : tail(assoc(vname, nth(5n, drec))));
  const rawt = (pairp(raws) ? xaNthSafe((idx - 1n), raws) : 0n);
  if (((fnm === null) || (rawt === null) || al_equal(rawt, 0n))) {
    return proj;
  } else {
    const acc = stringToSymbol((vname + ("-" + stringDowncase(al_str(fnm)))));
    const hint = ((nth(4n, drec) === null) ? null : xaMacMfldHint(rawt, nth(0n, vrec), nth(4n, drec), vs, stbl));
    return [
      sym("__xa_uniq"),
      null,
      proj,
      null,
      [sym("quote"), ((hint === null) ? [acc, nth(0n, vrec)] : [acc, nth(0n, vrec), hint])]
    ];
  }
}

/**
 * Instantiated raw field type of a generic ADT's field for the legacy mono pass, which cannot instantiate generic
 * accessors: the ADT parameters are replaced by the matched value's declared type arguments (` ?mvty:<v>`); nil when
 * any parameter stays unknown or the type mentions an effect token (only the generic checker models effects).
 */
export function xaMacMfldHint(rawt: unknown, tname: unknown, tps: unknown, vs: unknown, stbl: unknown): unknown {
  const srt = xaSbGetVal((" ?mvty:" + al_str(vs)), stbl);
  const targs = (
    (pairp(srt) &&
      symbolp(head(srt)) &&
      (!(head(srt) === null)) &&
      al_equal(stringDowncase(al_str(head(srt))), tname))
      ? tail(srt)
      : null
  );
  const h = xaMacTySubstEval(rawt, tps, targs, null);
  if (al_truthy(xaMacTyOpaqueP([h], stbl))) {
    return null;
  } else {
    return h;
  }
}

/**
 * True when a raw type worklist holds an unknown (0) slot, an effect token, or a type parameter of the enclosing
 * definition (a trait specialization rewrites those only inside type annotations) outside a quoted symbol.
 */
export function xaMacTyOpaqueP(stk: unknown, stbl: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (al_equal(head(stk), 0n)) {
    return true;
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    (al_equal(al_at(al_str(head(stk)), 0n), 33n) ||
      al_truthy(xaMacFnTparamP(stringDowncase(al_str(head(stk))), stbl))))) {
    return true;
  } else if ((pairp(head(stk)) && al_equal(head(head(stk)), sym("quote")))) {
    return xaMacTyOpaqueP(tail(stk), stbl);
  } else if (pairp(head(stk))) {
    return xaMacTyOpaqueP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), stbl);
  } else {
    return xaMacTyOpaqueP(tail(stk), stbl);
  }
}

/**
 * Explicit-stack substitution of ADT type parameters `tps` by `targs` at every position of a raw type (an
 * unbound parameter becomes 0); quoted symbols are left alone.
 */
export function xaMacTySubstEval(rt: unknown, tps: unknown, targs: unknown, kstk: unknown): unknown {
  if ((symbolp(rt) && (!(rt === null)))) {
    return xaMacTySubstCont(xaMacMatTargFor(stringDowncase(al_str(rt)), rt, tps, targs), tps, targs, kstk);
  } else if ((pairp(rt) && al_equal(head(rt), sym("quote")))) {
    return xaMacTySubstCont(rt, tps, targs, kstk);
  } else if (pairp(rt)) {
    return xaMacTySubstEval(head(rt), tps, targs, cons([null, tail(rt)], kstk));
  } else {
    return xaMacTySubstCont(rt, tps, targs, kstk);
  }
}

/** Continuation step of `xa-mac-ty-subst-eval` rebuilding each list once its elements are substituted. */
export function xaMacTySubstCont(val: unknown, tps: unknown, targs: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const ndone = cons(val, nth(0n, fr));
    const todo = nth(1n, fr);
    if (pairp(todo)) {
      return xaMacTySubstEval(head(todo), tps, targs, cons([ndone, tail(todo)], tail(kstk)));
    } else {
      return xaMacTySubstCont(xaRevPrepend(ndone, todo), tps, targs, tail(kstk));
    }
  }
}

/**
 * Records the declared raw type of a bound match value `vs` as ` ?mvty:<vs>` (from a typed scrutinee parameter or
 * from a field-read marker's instantiated hint), so nested field reads can instantiate generic field types.
 */
export function xaMacMvtyNote(vs: unknown, ve: unknown, stbl: unknown): unknown {
  const spec = ((pairp(ve) && al_equal(head(ve), sym("__xa_uniq"))) ? xaGtypMfldSpec(tail(ve)) : null);
  if ((pairp(spec) && pairp(tail(tail(spec))))) {
    return xaAvlPut((" ?mvty:" + al_str(vs)), nth(2n, spec), stbl);
  } else {
    return stbl;
  }
}

/** Pushes variable-bearing ADT variant field subpatterns (last field first) paired with typed field reads. */
export function xaMacPbPushAdt(pats: unknown, vs: unknown, idx: unknown, vname: unknown, stbl: unknown, stk: unknown): unknown {
  if ((pats === null)) {
    return stk;
  } else {
    const p = head(pats);
    const nstk = (
      al_truthy(xaMacPatHasVarsP(p))
        ? cons(cons(p, xaMacAdtFldProj(vs, idx, vname, stbl)), stk)
        : stk
    );
    return xaMacPbPushAdt(tail(pats), vs, (idx - 1n), vname, stbl, nstk);
  }
}

/** Explicit-stack extractor producing `let*` variable bindings from a matched pattern without re-testing structure. */
export function xaMacPbLoop(stk: unknown, allowAdt: unknown, bnds: unknown, stbl: unknown, gid: unknown): unknown {
  if ((stk === null)) {
    return cons(reverse(bnds), gid);
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const p = head(top);
    const ve = tail(top);
    if (al_truthy((
      al_truthy(xaMacPatIsVarP(p))
        ? (
          al_bool((allowAdt === null)) ||
          al_bool((xaSbHasP(("__data_var:" + stringDowncase(al_str(p))), stbl) === null))
        )
        : null
    ))) {
      return xaMacPbLoop(rem, allowAdt, cons([p, ve], bnds), stbl, gid);
    } else if ((pairp(p) === null)) {
      return xaMacPbLoop(rem, allowAdt, bnds, stbl, gid);
    } else {
      const hd = head(p);
      const args = tail(p);
      if ((symbolp(hd) === null)) {
        return xaMacPbLoop(rem, allowAdt, bnds, stbl, gid);
      } else {
        const hn = stringDowncase(al_str(hd));
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit") || al_equal(hn, "or"))) {
          return xaMacPbLoop(rem, allowAdt, bnds, stbl, gid);
        } else if (al_equal(hn, "list")) {
          return xaMacPbLoop(cons(cons(xaMacDesugarList(args), ve), rem), allowAdt, bnds, stbl, gid);
        } else if ((xaMacPatHasVarsP(p) === null)) {
          return xaMacPbLoop(rem, allowAdt, bnds, stbl, gid);
        } else {
          return xaMacPbCompound(hn, args, ve, rem, allowAdt, bnds, stbl, gid);
        }
      }
    }
  }
}

/** Binds a non-symbol projection expression to a gensym before destructuring its subpatterns. */
export function xaMacPbCompound(hn: unknown, args: unknown, ve: unknown, rem: unknown, allowAdt: unknown, bnds: unknown, stbl: unknown, gid: unknown): unknown {
  if (symbolp(ve)) {
    return xaMacPbCompoundSym(hn, args, ve, rem, allowAdt, bnds, stbl, gid);
  } else {
    const gp = xaMacGensym(gid);
    const vs = head(gp);
    const gid1 = tail(gp);
    return xaMacPbCompoundSym(hn, args, vs, rem, allowAdt, cons([vs, ve], bnds), xaMacMvtyNote(vs, ve, stbl), gid1);
  }
}

/** Dispatches subpattern binding extraction for `cons`, `vec`, struct, and ADT variant patterns. */
export function xaMacPbCompoundSym(hn: unknown, args: unknown, vs: unknown, rem: unknown, allowAdt: unknown, bnds: unknown, stbl: unknown, gid: unknown): unknown {
  if (al_equal(hn, "cons")) {
    const p1 = head(args);
    const p2 = nth(1n, args);
    const s1 = (al_truthy(xaMacPatHasVarsP(p2)) ? cons(cons(p2, [sym("__xa_b_cdr"), vs]), rem) : rem);
    const s2 = (al_truthy(xaMacPatHasVarsP(p1)) ? cons(cons(p1, [sym("__xa_b_car"), vs]), s1) : s1);
    return xaMacPbLoop(s2, allowAdt, bnds, stbl, gid);
  } else if (al_equal(hn, "vec")) {
    const k = xaListLen(args);
    const s1 = xaMacPbPushVec(reverse(args), vs, (k - 1n), rem);
    return xaMacPbLoop(s1, allowAdt, bnds, stbl, gid);
  } else {
    const shit = xaAvlGet(stringDowncase(hn), stbl);
    if ((shit === null)) {
      const vhit = xaAvlGet(("__data_var:" + stringDowncase(hn)), stbl);
      if ((vhit === null)) {
        return xaMacPbLoop(rem, allowAdt, bnds, stbl, gid);
      } else {
        const nf = xaListLen(nth(3n, tail(vhit)));
        const s1 = xaMacPbPushAdt(reverse(args), vs, nf, stringDowncase(hn), stbl, rem);
        return xaMacPbLoop(s1, allowAdt, bnds, stbl, gid);
      }
    } else {
      const nf = tail(tail(shit));
      const s1 = xaMacPbPushVec(reverse(args), vs, nf, rem);
      return xaMacPbLoop(s1, allowAdt, bnds, stbl, gid);
    }
  }
}

/** Wraps a match arm body in a `let*` for all bindings of an `or`-free pattern (no-op when no variables are bound). */
export function xaMacBindSimple(pat: unknown, vsym: unknown, allowAdt: unknown, body: unknown, stbl: unknown, gid: unknown): unknown {
  if ((xaMacPatHasVarsP(pat) === null)) {
    return cons(body, gid);
  } else {
    const res = xaMacPbLoop([cons(pat, vsym)], allowAdt, null, stbl, gid);
    const bnds = head(res);
    const gid1 = tail(res);
    if ((bnds === null)) {
      return cons(body, gid1);
    } else {
      return cons([sym("let*"), bnds, body], gid1);
    }
  }
}

/**
 * Rewrites a bare top-level `else` clause head to the non-binding wildcard `_` (in every `match` and
 * `recv-match`); an `else` nested inside a pattern stays an ordinary binding variable.
 */
export function xaMacNormTopElse(pat: unknown): unknown {
  if ((symbolp(pat) && (!(pat === null)) && al_equal(stringDowncase(al_str(pat)), "else"))) {
    return sym("_");
  } else {
    return pat;
  }
}

/** Splits a `match` clause `(pat [:when guard] body...)` into `(pat has-guard guard body)` and validates its shape. */
export function xaMacSplitMatchClause(cl: unknown): unknown {
  if (((pairp(cl) === null) || (xaMacProperListP(cl) === null))) {
    throw new Error("Match error: invalid match clause");
  } else {
    const pat = xaMacNormTopElse(head(cl));
    const crest = tail(cl);
    if ((pairp(crest) && symbolp(head(crest)) && al_equal(stringDowncase(al_str(head(crest))), ":when"))) {
      if ((pairp(tail(crest)) === null)) {
        throw new Error("Match error: :when expects guard expression");
      } else if ((pairp(tail(tail(crest))) === null)) {
        throw new Error("Match error: missing body after :when guard");
      } else {
        return [pat, true, nth(1n, crest), tail(tail(crest))];
      }
    } else {
      return [pat, null, true, crest];
    }
  }
}

/** Checks whether every key in a list is present in an AVL set for `or`-pattern binder equality verification. */
export function xaMacAvlSubsetP(ks: unknown, b: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if ((xaSbHasP(head(ks), b) === null)) {
    return null;
  } else {
    return xaMacAvlSubsetP(tail(ks), b);
  }
}

/** Tests whether two AVL variable sets contain identical keys. */
export function xaMacAvlSetEqP(a: unknown, b: unknown): unknown {
  const la = ((a === null) ? 0n : al_len(a));
  const lb = ((b === null) ? 0n : al_len(b));
  if ((!(la === lb))) {
    return null;
  } else if ((la === 0n)) {
    return true;
  } else {
    return xaMacAvlSubsetP(mapKeys(a), b);
  }
}

/** Distinguishes a pattern binding variable from a nullary ADT variant constructor name. */
export function xaMacPatVarSymP(p: unknown, allowAdt: unknown, stbl: unknown): unknown {
  if (al_truthy(xaMacPatIsVarP(p))) {
    if (al_truthy(allowAdt)) {
      return al_bool((xaSbHasP(("__data_var:" + stringDowncase(al_str(p))), stbl) === null));
    } else {
      return true;
    }
  } else {
    return null;
  }
}

/** Collects the AVL set of variables bound by a pattern (sampling the first alternative of each `or`-pattern). */
export function xaMacPatFlatVarsLoop(stk: unknown, allowAdt: unknown, stbl: unknown, vset: unknown): unknown {
  if ((stk === null)) {
    return vset;
  } else {
    const p = head(stk);
    const rem = tail(stk);
    if (al_truthy(xaMacPatVarSymP(p, allowAdt, stbl))) {
      return xaMacPatFlatVarsLoop(rem, allowAdt, stbl, xaAvlPut(stringDowncase(al_str(p)), al_str(p), vset));
    } else if ((pairp(p) === null)) {
      return xaMacPatFlatVarsLoop(rem, allowAdt, stbl, vset);
    } else {
      const hd = head(p);
      if ((symbolp(hd) === null)) {
        return xaMacPatFlatVarsLoop(rem, allowAdt, stbl, vset);
      } else {
        const hn = stringDowncase(al_str(hd));
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaMacPatFlatVarsLoop(rem, allowAdt, stbl, vset);
        } else if (al_equal(hn, "or")) {
          if (pairp(tail(p))) {
            return xaMacPatFlatVarsLoop(cons(head(tail(p)), rem), allowAdt, stbl, vset);
          } else {
            return xaMacPatFlatVarsLoop(rem, allowAdt, stbl, vset);
          }
        } else {
          return xaMacPatFlatVarsLoop(xaRevPrepend(tail(p), rem), allowAdt, stbl, vset);
        }
      }
    }
  }
}

/** Prepends all values for the given key list from a map/tree onto the accumulator for `xa-mac-avl-vals-stk`. */
export function xaMacAvlValsCollect(ks: unknown, tr: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaMacAvlValsCollect(tail(ks), tr, cons((tr.get(head(ks)) ?? null), acc));
  }
}

/** Explicit-stack traversal returning all values stored in an AVL tree. */
export function xaMacAvlValsStk(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const tr = head(stk);
    const rem = tail(stk);
    if ((tr === null)) {
      return xaMacAvlValsStk(rem, acc);
    } else {
      return xaMacAvlValsStk(rem, xaMacAvlValsCollect(mapKeys(tr), tr, acc));
    }
  }
}

/** Explicit-stack scan collecting the alternative lists of every `or`-subpattern for binder consistency checks. */
export function xaMacCollectOrsLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const p = head(stk);
    const rem = tail(stk);
    if (((pairp(p) === null) || (symbolp(head(p)) === null))) {
      return xaMacCollectOrsLoop(rem, acc);
    } else {
      const hn = stringDowncase(al_str(head(p)));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaMacCollectOrsLoop(rem, acc);
      } else {
        const nacc = (al_equal(hn, "or") ? cons(tail(p), acc) : acc);
        return xaMacCollectOrsLoop(xaRevPrepend(tail(p), rem), nacc);
      }
    }
  }
}

/** Verifies every remaining alternative of an `or`-pattern binds the exact same variable set as the first. */
export function xaMacCheckOrAltsLoop(alts: unknown, ref: unknown, allowAdt: unknown, stbl: unknown): unknown {
  if ((alts === null)) {
    return true;
  } else {
    const vi = xaMacPatFlatVarsLoop([head(alts)], allowAdt, stbl, null);
    if (al_truthy(xaMacAvlSetEqP(ref, vi))) {
      return xaMacCheckOrAltsLoop(tail(alts), ref, allowAdt, stbl);
    } else {
      throw new Error("Match error: or-pattern alternatives must bind identical variables");
    }
  }
}

/** Validates one `or`-pattern is a non-empty proper list whose alternatives all bind identical variables. */
export function xaMacCheckOneOr(args: unknown, allowAdt: unknown, stbl: unknown): unknown {
  if (((xaMacProperListP(args) === null) || (args === null))) {
    throw new Error("Match error: invalid or-pattern");
  } else {
    const ref = xaMacPatFlatVarsLoop([head(args)], allowAdt, stbl, null);
    return xaMacCheckOrAltsLoop(tail(args), ref, allowAdt, stbl);
  }
}

/** Iteratively validates all `or`-subpatterns collected from a match arm. */
export function xaMacCheckOrListLoop(ors: unknown, allowAdt: unknown, stbl: unknown): unknown {
  if ((ors === null)) {
    return true;
  } else {
    const _ok = xaMacCheckOneOr(head(ors), allowAdt, stbl);
    return xaMacCheckOrListLoop(tail(ors), allowAdt, stbl);
  }
}

/** Enforces the invariant that all alternatives of every `or`-pattern in a clause bind the same variables. */
export function xaMacCheckOrVarsPat(pat: unknown, allowAdt: unknown, stbl: unknown): unknown {
  return xaMacCheckOrListLoop(xaMacCollectOrsLoop([pat], null), allowAdt, stbl);
}

/** Explicit-stack scan detecting whether any `or`-subpattern binds variables. */
export function xaMacPatHasOrVarsLoop(stk: unknown, allowAdt: unknown, stbl: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const p = head(stk);
    const rem = tail(stk);
    if (((pairp(p) === null) || (symbolp(head(p)) === null))) {
      return xaMacPatHasOrVarsLoop(rem, allowAdt, stbl);
    } else {
      const hn = stringDowncase(al_str(head(p)));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaMacPatHasOrVarsLoop(rem, allowAdt, stbl);
      } else if (al_equal(hn, "or")) {
        if ((!(xaMacPatFlatVarsLoop([p], allowAdt, stbl, null) === null))) {
          return true;
        } else {
          return xaMacPatHasOrVarsLoop(rem, allowAdt, stbl);
        }
      } else {
        return xaMacPatHasOrVarsLoop(xaRevPrepend(tail(p), rem), allowAdt, stbl);
      }
    }
  }
}

/** Predicate deciding whether a pattern needs `or`-pattern binding distribution. */
export function xaMacPatHasOrVarsP(pat: unknown, allowAdt: unknown, stbl: unknown): unknown {
  return xaMacPatHasOrVarsLoop([pat], allowAdt, stbl);
}

/** Substitutes each alternative of a located `or`-subpattern back into its surrounding zipper context. */
export function xaMacPatPlugOrAlts(alts: unknown, ctx: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return reverse(acc);
  } else {
    return xaMacPatPlugOrAlts(tail(alts), ctx, cons(xaMacPatPlugCtx(head(alts), ctx), acc));
  }
}

/** Rebuilds a pattern by zipping a replacement subpattern back through its enclosing list frames. */
export function xaMacPatPlugCtx(val: unknown, ctx: unknown): unknown {
  if ((ctx === null)) {
    return val;
  } else {
    const fr = head(ctx);
    const done = nth(0n, fr);
    const todo = nth(1n, fr);
    return xaMacPatPlugCtx(xaRevPrepend(done, cons(val, todo)), tail(ctx));
  }
}

/** Explicit-zipper search finding the leftmost `or`-subpattern and returning its one-step distributed expansion. */
export function xaMacPatFindOr(cur: unknown, ctx: unknown, stk: unknown): unknown {
  if (pairp(cur)) {
    const hd = head(cur);
    if ((symbolp(hd) &&
      (al_equal(stringDowncase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit")))) {
      return xaMacPatFindOrCont(cur, ctx, stk);
    } else if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "or"))) {
      return xaMacPatPlugOrAlts(tail(cur), ctx, null);
    } else {
      return xaMacPatFindOr(head(cur), cons([null, tail(cur)], ctx), stk);
    }
  } else {
    return xaMacPatFindOrCont(cur, ctx, stk);
  }
}

/** Continuation step of `xa-mac-pat-find-or` moving across sibling pattern elements and ascending zipper frames. */
export function xaMacPatFindOrCont(val: unknown, ctx: unknown, stk: unknown): unknown {
  if ((ctx === null)) {
    return null;
  } else {
    const fr = head(ctx);
    const ndone = cons(val, nth(0n, fr));
    const todo = nth(1n, fr);
    if (pairp(todo)) {
      return xaMacPatFindOr(head(todo), cons([ndone, tail(todo)], tail(ctx)), stk);
    } else {
      return xaMacPatFindOrCont(reverse(ndone), tail(ctx), stk);
    }
  }
}

/** Distributes nested `or`-patterns into a flat disjunct list, rejecting expansions exceeding 128 branches. */
export function xaMacPatDistOrs(todo: unknown, done: unknown, cnt: unknown): unknown {
  if ((todo === null)) {
    return reverse(done);
  } else {
    const p = head(todo);
    const expanded = xaMacPatFindOr(p, null, null);
    if ((expanded === null)) {
      return xaMacPatDistOrs(tail(todo), cons(p, done), cnt);
    } else {
      const nc = (cnt + xaListLen(expanded));
      if ((nc > 128n)) {
        throw new Error("Match error: or-pattern expansion exceeds 128 branches");
      } else {
        return xaMacPatDistOrs(xaAppendFast(expanded, tail(todo)), done, nc);
      }
    }
  }
}

/** Converts a list of variable-name strings into symbols for multi-value `or`-pattern bindings. */
export function xaMacStrsToSyms(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaMacStrsToSyms(tail(xs), cons(stringToSymbol(head(xs)), acc));
  }
}

/** Constructs a list of `n` `nil` values used as failure defaults in `mv-let` `or`-pattern matching. */
export function xaMacMkNils(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaMacMkNils((n - 1n), cons(null, acc));
  }
}

/** Builds `let` bindings unpacking matched `or`-pattern variables from a boxed vector when > 7 variables are bound. */
export function xaMacVecPackBnds(vsyms: unknown, pkgsym: unknown, idx: unknown, acc: unknown): unknown {
  if ((vsyms === null)) {
    return reverse(acc);
  } else {
    return xaMacVecPackBnds(tail(vsyms), pkgsym, (idx + 1n), cons([head(vsyms), [sym("__xa_b_vec-ref"), pkgsym, idx]], acc));
  }
}

/** Generates an `if` cascade testing each `or` disjunct and returning bound variables on the first match. */
export function xaMacOrValsLoop(rdisjs: unknown, vsym: unknown, allowAdt: unknown, succVals: unknown, stbl: unknown, gid: unknown, acc: unknown): unknown {
  if ((rdisjs === null)) {
    return cons(acc, gid);
  } else {
    const dj = head(rdisjs);
    const tr = xaMacPtEval(dj, vsym, allowAdt, null, stbl, gid);
    const tst = head(tr);
    const gid1 = tail(tr);
    const br = xaMacBindSimple(dj, vsym, allowAdt, succVals, stbl, gid1);
    const bexpr = head(br);
    const gid2 = tail(br);
    const nacc = (al_eq(tst, true) ? bexpr : [sym("if"), tst, bexpr, acc]);
    return xaMacOrValsLoop(tail(rdisjs), vsym, allowAdt, succVals, stbl, gid2, nacc);
  }
}

/** Compiles a disjunction of variable-free ADT variant field tests into a single boolean predicate. */
export function xaMacAdtOrTests(disjs: unknown, vsym: unknown, stbl: unknown, gid: unknown, acc: unknown): unknown {
  if ((disjs === null)) {
    return cons(xaMacMkOr(reverse(acc)), gid);
  } else {
    const fr = xaMacAdtFieldsEval(head(disjs), vsym, 1n, stbl, gid, null);
    return xaMacAdtOrTests(tail(disjs), vsym, stbl, tail(fr), cons(head(fr), acc));
  }
}

/** Gives each selected pattern value a hidden slot so fallthrough retains the enclosing lexical scope. */
export function xaMacOrMvSlots(vars: unknown, gid: unknown, slots: unknown, bnds: unknown): unknown {
  if ((vars === null)) {
    return [reverse(slots), reverse(bnds), gid];
  } else {
    const gp = xaMacGensym(gid);
    return xaMacOrMvSlots(tail(vars), tail(gp), cons(head(gp), slots), cons([head(vars), head(gp)], bnds));
  }
}

/** Projects the immutable bindings for the guard and accepted body while keeping both continuations in tail position. */
export function xaMacOrSelectedArm(ok: unknown, bnds: unknown, hasg: unknown, guard: unknown, body: unknown, fallback: unknown): unknown {
  const test = (al_truthy(hasg) ? [sym("if"), ok, [sym("let"), bnds, guard], null] : ok);
  return [sym("if"), test, [sym("let"), bnds, body], fallback];
}

/** Compiles a variable-bearing `or`-pattern without duplicating the arm body (`mv-let` for <= 7 vars, packed vec above). */
export function xaMacOrBindOnce(disjs: unknown, vsym: unknown, allowAdt: unknown, vnames: unknown, hasg: unknown, guard: unknown, body: unknown, nextAcc: unknown, stbl: unknown, gid: unknown, isadt: unknown): unknown {
  const vsyms = xaMacStrsToSyms(vnames, null);
  if ((vsyms === null)) {
    const tr = (
      al_truthy(isadt)
        ? xaMacAdtOrTests(disjs, vsym, stbl, gid, null)
        : xaMacPtEval(((tail(disjs) === null) ? head(disjs) : cons(sym("or"), disjs)), vsym, allowAdt, null, stbl, gid)
    );
    const tst = head(tr);
    const gid1 = tail(tr);
    const ft = (al_truthy(hasg) ? (al_eq(tst, true) ? guard : [sym("and"), tst, guard]) : tst);
    return cons((al_eq(ft, true) ? body : [sym("if"), ft, body, nextAcc]), gid1);
  } else if ((xaListLen(vsyms) <= 7n)) {
    const gp = xaMacGensym(gid);
    const oksym = head(gp);
    const gid1 = tail(gp);
    const defvals = cons(sym("values"), xaMacMkNils((xaListLen(vsyms) + 1n), null));
    const succvals = cons(sym("values"), cons([sym("quote"), true], vsyms));
    const mr = (
      al_truthy(isadt)
        ? xaMacAdtSubOrVals(reverse(disjs), vsym, succvals, stbl, gid1, defvals)
        : xaMacOrValsLoop(reverse(disjs), vsym, allowAdt, succvals, stbl, gid1, defvals)
    );
    const slots = xaMacOrMvSlots(vsyms, tail(mr), null, null);
    const arm = xaMacOrSelectedArm(oksym, nth(1n, slots), hasg, guard, body, nextAcc);
    return cons([sym("mv-let"), cons(oksym, head(slots)), head(mr), arm], nth(2n, slots));
  } else {
    const gp = xaMacGensym(gid);
    const pkgsym = head(gp);
    const gid1 = tail(gp);
    const succpkg = cons(sym("__xa_b_vec"), cons([sym("quote"), true], vsyms));
    const mr = (
      al_truthy(isadt)
        ? xaMacAdtSubOrVals(reverse(disjs), vsym, succpkg, stbl, gid1, null)
        : xaMacOrValsLoop(reverse(disjs), vsym, allowAdt, succpkg, stbl, gid1, null)
    );
    const bnds = xaMacVecPackBnds(vsyms, pkgsym, 1n, null);
    return cons(
      [sym("let"), [[pkgsym, head(mr)]], xaMacOrSelectedArm(pkgsym, bnds, hasg, guard, body, nextAcc)],
      tail(mr)
    );
  }
}

/**
 * Top-level pattern binder for `bind` and match arms, routing variable-bearing `or`-patterns through
 * `xa-mac-or-bind-once`.
 */
export function xaMacPatBind(pat: unknown, vsym: unknown, allowAdt: unknown, body: unknown, stbl: unknown, gid: unknown): unknown {
  if ((xaMacPatHasVarsP(pat) === null)) {
    return cons(body, gid);
  } else if (al_truthy(xaMacPatHasOrVarsP(pat, allowAdt, stbl))) {
    const disjs = xaMacPatDistOrs([pat], null, 0n);
    const vnames = reverse(xaMacAvlValsStk([xaMacPatFlatVarsLoop([pat], allowAdt, stbl, null)], null));
    return xaMacOrBindOnce(disjs, vsym, allowAdt, vnames, null, true, body, null, stbl, gid, null);
  } else {
    return xaMacBindSimple(pat, vsym, allowAdt, body, stbl, gid);
  }
}

/** Compiles one `match` arm (plain, `:when`-guarded, or variable-bearing `or`-pattern) into an `if`/`let*` branch. */
export function xaMacMatchClauseOne(pat: unknown, hasg: unknown, guard: unknown, body: unknown, vsym: unknown, allowAdt: unknown, stbl: unknown, gid: unknown, nextAcc: unknown): unknown {
  if ((xaMacPatHasOrVarsP(pat, allowAdt, stbl) === null)) {
    const tr = xaMacPtEval(pat, vsym, allowAdt, null, stbl, gid);
    const tst = head(tr);
    const gid1 = tail(tr);
    if ((hasg === null)) {
      const br = xaMacPatBind(pat, vsym, allowAdt, body, stbl, gid1);
      const bexpr = head(br);
      const gid2 = tail(br);
      return cons((al_eq(tst, true) ? bexpr : [sym("if"), tst, bexpr, nextAcc]), gid2);
    } else {
      const res = xaMacPbLoop([cons(pat, vsym)], allowAdt, null, stbl, gid1);
      const bnds = head(res);
      const gid2 = tail(res);
      if ((bnds === null)) {
        const ft = (al_eq(tst, true) ? guard : [sym("and"), tst, guard]);
        return cons([sym("if"), ft, body, nextAcc], gid2);
      } else {
        const gc = [sym("let*"), bnds, [sym("if"), guard, true, null]];
        const ft = (al_eq(tst, true) ? gc : [sym("if"), tst, gc, null]);
        const tb = [sym("let*"), bnds, body];
        return cons([sym("if"), ft, tb, nextAcc], gid2);
      }
    }
  } else {
    const disjs = xaMacPatDistOrs([pat], null, 0n);
    const vnames = reverse(xaMacAvlValsStk([xaMacPatFlatVarsLoop([pat], allowAdt, stbl, null)], null));
    return xaMacOrBindOnce(disjs, vsym, allowAdt, vnames, hasg, guard, body, nextAcc, stbl, gid, null);
  }
}

/** Right-folds reversed split `match` clauses into an `if` chain while enforcing sandbox AST size caps per arm. */
export function xaMacMatchSclsLoop(rscls: unknown, vsym: unknown, allowAdt: unknown, stbl: unknown, gid: unknown, acc: unknown): unknown {
  if ((rscls === null)) {
    return cons(acc, gid);
  } else {
    const scl = head(rscls);
    const pat = nth(0n, scl);
    const hasg = nth(1n, scl);
    const guard = nth(2n, scl);
    const body = xaMacMkProgn(nth(3n, scl));
    const mr = xaMacMatchClauseOne(pat, hasg, guard, body, vsym, allowAdt, stbl, gid, acc);
    const _chk = xaMacSbxChk(head(mr), stbl);
    return xaMacMatchSclsLoop(tail(rscls), vsym, allowAdt, stbl, tail(mr), head(mr));
  }
}

/** Pre-parses all raw `match` clauses into `(pat has-guard guard body)` tuples. */
export function xaMacSplitAllClauses(clauses: unknown, acc: unknown): unknown {
  if ((clauses === null)) {
    return reverse(acc);
  } else {
    return xaMacSplitAllClauses(tail(clauses), cons(xaMacSplitMatchClause(head(clauses)), acc));
  }
}

/** Tail-recursive proper-list predicate used across `match` and ADT pattern validation. */
export function xaMacProperListP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    return xaMacProperListP(tail(xs));
  } else {
    return null;
  }
}

/** Explicit-stack scan finding whether a top-level pattern (including `or` branches) names an ADT variant. */
export function xaMacAdtDetectPat(stk: unknown, stbl: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const pat = head(stk);
    const rem = tail(stk);
    if ((pairp(pat) && symbolp(head(pat)))) {
      const hn = stringDowncase(al_str(head(pat)));
      if (al_equal(hn, "or")) {
        return xaMacAdtDetectPat(xaAppendFast((al_truthy(xaMacProperListP(tail(pat))) ? tail(pat) : null), rem), stbl);
      } else {
        const vhit = xaAvlGet(("__data_var:" + hn), stbl);
        if ((vhit === null)) {
          return xaMacAdtDetectPat(rem, stbl);
        } else {
          const vrec = tail(vhit);
          return [head(vrec), nth(5n, vrec)];
        }
      }
    } else if (symbolp(pat)) {
      const sn = stringDowncase(al_str(pat));
      if ((al_equal(sn, "_") || al_equal(sn, "else") || al_equal(sn, "t") || al_equal(sn, "nil"))) {
        return xaMacAdtDetectPat(rem, stbl);
      } else {
        const vhit = xaAvlGet(("__data_var:" + sn), stbl);
        if ((vhit === null)) {
          return xaMacAdtDetectPat(rem, stbl);
        } else {
          const vrec = tail(vhit);
          return [head(vrec), nth(5n, vrec)];
        }
      }
    } else {
      return xaMacAdtDetectPat(rem, stbl);
    }
  }
}

/** Detects whether a `match` targets an ADT so exhaustiveness checking and `case` jump-table lowering can run. */
export function xaMacAdtDetect(clauses: unknown, stbl: unknown): unknown {
  if ((clauses === null)) {
    return null;
  } else {
    const cl = head(clauses);
    const hit = (pairp(cl) ? xaMacAdtDetectPat([head(cl)], stbl) : null);
    if ((hit === null)) {
      return xaMacAdtDetect(tail(clauses), stbl);
    } else {
      return hit;
    }
  }
}

/** Explicit-stack scan checking whether an ADT variant appears at any depth inside a pattern. */
export function xaMacHasAnyAdtPat(stk: unknown, stbl: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const pat = head(stk);
    const rem = tail(stk);
    if ((pairp(pat) && symbolp(head(pat)))) {
      const hn = stringDowncase(al_str(head(pat)));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaMacHasAnyAdtPat(rem, stbl);
      } else if ((!(xaSbHasP(("__data_var:" + hn), stbl) === null))) {
        return true;
      } else {
        return xaMacHasAnyAdtPat(xaAppendFast((al_truthy(xaMacProperListP(tail(pat))) ? tail(pat) : null), rem), stbl);
      }
    } else if (symbolp(pat)) {
      const sn = stringDowncase(al_str(pat));
      if ((al_equal(sn, "_") || al_equal(sn, "else") || al_equal(sn, "t") || al_equal(sn, "nil"))) {
        return xaMacHasAnyAdtPat(rem, stbl);
      } else if ((!(xaSbHasP(("__data_var:" + sn), stbl) === null))) {
        return true;
      } else {
        return xaMacHasAnyAdtPat(rem, stbl);
      }
    } else {
      return xaMacHasAnyAdtPat(rem, stbl);
    }
  }
}

/** Reports whether any clause in a `match` mentions an ADT variant anywhere inside its pattern. */
export function xaMacHasAnyAdtP(clauses: unknown, stbl: unknown): unknown {
  if ((clauses === null)) {
    return null;
  } else {
    const cl = head(clauses);
    if ((pairp(cl) && al_truthy(xaMacHasAnyAdtPat([head(cl)], stbl)))) {
      return true;
    } else {
      return xaMacHasAnyAdtP(tail(clauses), stbl);
    }
  }
}

/** Reports whether any parsed `recv-match` clause mentions an ADT variant anywhere inside its pattern. */
export function xaMacHasAnyAdtRecv(pcls: unknown, stbl: unknown): unknown {
  if ((pcls === null)) {
    return null;
  } else {
    const cl = head(pcls);
    if ((pairp(cl) && pairp(head(cl)) && al_truthy(xaMacHasAnyAdtPat([head(head(cl))], stbl)))) {
      return true;
    } else {
      return xaMacHasAnyAdtRecv(tail(pcls), stbl);
    }
  }
}

/** Structural equality check detecting duplicate unguarded ADT variant patterns in earlier match arms. */
export function xaMacAdtPatInListP(p: unknown, ps: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_equal(p, head(ps))) {
    return true;
  } else {
    return xaMacAdtPatInListP(p, tail(ps));
  }
}

/**
 * Checks whether an ADT variant pattern's fields are all plain variables/wildcards (no literals or nested
 * constructors).
 */
export function xaMacAdtSimpleFieldsP(pats: unknown, stbl: unknown): unknown {
  if ((pats === null)) {
    return true;
  } else {
    const p = head(pats);
    if (symbolp(p)) {
      const nm = stringDowncase(al_str(p));
      if ((al_equal(nm, "nil") || al_equal(nm, "t"))) {
        return null;
      } else if ((!(xaSbHasP(("__data_var:" + nm), stbl) === null))) {
        return null;
      } else {
        return xaMacAdtSimpleFieldsP(tail(pats), stbl);
      }
    } else {
      return null;
    }
  }
}

/**
 * Normalizes top-level `t`/`else` catch-all patterns in an ADT `match` to `_` before validation and
 * exhaustiveness checks.
 */
export function xaMacAdtNormScls(scls: unknown, acc: unknown): unknown {
  if ((scls === null)) {
    return reverse(acc);
  } else {
    const scl = head(scls);
    const pat = nth(0n, scl);
    const npat = (
      (symbolp(pat) &&
        (al_equal(stringDowncase(al_str(pat)), "t") || al_equal(stringDowncase(al_str(pat)), "else")))
        ? sym("_")
        : pat
    );
    return xaMacAdtNormScls(tail(scls), cons([npat, nth(1n, scl), nth(2n, scl), nth(3n, scl)], acc));
  }
}

/** Generates `let` bindings projecting each non-wildcard field of a simple ADT variant pattern via typed field reads. */
export function xaMacAdtBuildBnds(pats: unknown, vsym: unknown, idx: unknown, vname: unknown, stbl: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return reverse(acc);
  } else {
    const p = head(pats);
    const nacc = (al_equal(al_str(p), "_") ? acc : cons([p, xaMacAdtFldProj(vsym, idx, vname, stbl)], acc));
    return xaMacAdtBuildBnds(tail(pats), vsym, (idx + 1n), vname, stbl, nacc);
  }
}

/** Tests whether a Maranget pattern-matrix cell is a wildcard/binding variable rather than a literal or nullary variant. */
export function xaMacMatIsWildP(p: unknown, stbl: unknown): unknown {
  if (symbolp(p)) {
    const sn = stringDowncase(al_str(p));
    if (al_equal(sn, "_")) {
      return true;
    } else if ((al_equal(sn, "nil") || al_equal(sn, "t"))) {
      return null;
    } else {
      return al_bool((xaSbHasP(("__data_var:" + sn), stbl) === null));
    }
  } else {
    return null;
  }
}

/** Checks whether every cell in a pattern-matrix row is a wildcard, making that row unconditionally matching. */
export function xaMacMatRowWildP(row: unknown, stbl: unknown): unknown {
  if ((row === null)) {
    return true;
  } else if (al_truthy(xaMacMatIsWildP(head(row), stbl))) {
    return xaMacMatRowWildP(tail(row), stbl);
  } else {
    return null;
  }
}

/** Reports whether a pattern matrix contains an all-wildcard row that satisfies exhaustiveness. */
export function xaMacMatAnyWildRowP(rows: unknown, stbl: unknown): unknown {
  if ((rows === null)) {
    return null;
  } else if (al_truthy(xaMacMatRowWildP(head(rows), stbl))) {
    return true;
  } else {
    return xaMacMatAnyWildRowP(tail(rows), stbl);
  }
}

/** Builds `n` `_` wildcards used when specializing a wildcard cell for an `n`-ary ADT constructor. */
export function xaMacMatMkWilds(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaMacMatMkWilds((n - 1n), cons(sym("_"), acc));
  }
}

/** Replaces column `c` in a pattern-matrix row with a subpattern list during specialization or `or` expansion. */
export function xaMacMatReplaceCol(row: unknown, c: unknown, sub: unknown, acc: unknown): unknown {
  if ((row === null)) {
    return reverse(acc);
  } else if (al_equal(c, 0n)) {
    return xaMacMatReplaceCol(tail(row), (c - 1n), sub, xaRevPrepend(sub, acc));
  } else {
    return xaMacMatReplaceCol(tail(row), (c - 1n), sub, cons(head(row), acc));
  }
}

/** Flattens nested `(or ...)` patterns in a matrix cell into a flat list of alternatives. */
export function xaMacMatFlatOrs(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return reverse(acc);
  } else {
    const p = head(stk);
    const rem = tail(stk);
    if ((pairp(p) && symbolp(head(p)) && al_equal(stringDowncase(al_str(head(p))), "or"))) {
      return xaMacMatFlatOrs(xaAppendFast(tail(p), rem), acc);
    } else {
      return xaMacMatFlatOrs(rem, cons(p, acc));
    }
  }
}

/** Duplicates a pattern-matrix row once per flattened `or`-alternative at column `c`. */
export function xaMacMatExpandColAlts(row: unknown, c: unknown, alts: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return acc;
  } else {
    return xaMacMatExpandColAlts(row, c, tail(alts), cons(xaMacMatReplaceCol(row, c, [head(alts)], null), acc));
  }
}

/** Expands all `or`-patterns in column `c` across a pattern matrix prior to constructor specialization. */
export function xaMacMatExpandColRows(rows: unknown, c: unknown, acc: unknown): unknown {
  if ((rows === null)) {
    return reverse(acc);
  } else {
    const row = head(rows);
    const pc = nth(c, row);
    if ((pairp(pc) && symbolp(head(pc)) && al_equal(stringDowncase(al_str(head(pc))), "or"))) {
      const alts = xaMacMatFlatOrs(tail(pc), null);
      return xaMacMatExpandColRows(tail(rows), c, xaMacMatExpandColAlts(row, c, reverse(alts), acc));
    } else {
      return xaMacMatExpandColRows(tail(rows), c, cons(row, acc));
    }
  }
}

/** Checks whether column `c` of a pattern matrix contains at least one non-wildcard constructor. */
export function xaMacMatColHasNonwildP(rows: unknown, c: unknown, stbl: unknown): unknown {
  if ((rows === null)) {
    return null;
  } else if (al_truthy(xaMacMatIsWildP(nth(c, head(rows)), stbl))) {
    return xaMacMatColHasNonwildP(tail(rows), c, stbl);
  } else {
    return true;
  }
}

/** Picks the leftmost column with a non-wildcard pattern for Maranget matrix splitting (or `-1` if all wild). */
export function xaMacMatFindCol(rows: unknown, c: unknown, ncols: unknown, stbl: unknown): unknown {
  if ((c >= ncols)) {
    return -1n;
  } else if (al_truthy(xaMacMatColHasNonwildP(rows, c, stbl))) {
    return c;
  } else {
    return xaMacMatFindCol(rows, (c + 1n), ncols, stbl);
  }
}

/**
 * Tests whether a name is an explicit type parameter of the enclosing function (`(def (name tp ...) ...)`), recorded
 * under "__fn_tparams" in the definition-scoped macro table.
 */
export function xaMacFnTparamP(s: unknown, stbl: unknown): unknown {
  const h = ((stbl === null) ? null : xaAvlGet("__fn_tparams", stbl));
  if ((h === null)) {
    return null;
  } else {
    return al_bool((!(xaSbHasP(s, tail(h)) === null)));
  }
}

/**
 * Resolves an instantiated raw (or normalized "struct:") column type to `(data-record . type-args)` for a declared
 * ADT; type variables, builtins, structs and unknown instantiations (0) yield nil, an open domain.
 */
export function xaMacMatResolve(rt: unknown, stbl: unknown): unknown {
  if ((rt === null)) {
    return null;
  } else if (symbolp(rt)) {
    const s = stringDowncase(al_str(rt));
    if ((al_truthy(xaAllTparamsTypeP(s, stbl, null)) || al_truthy(xaMacFnTparamP(s, stbl)))) {
      return null;
    } else {
      const d = xaSbGetVal(("__data_type:" + s), stbl);
      if ((d === null)) {
        return null;
      } else {
        return cons(d, null);
      }
    }
  } else if ((pairp(rt) && symbolp(head(rt)) && (!(head(rt) === null)) && al_truthy(xaProperListP(rt)))) {
    const d = xaSbGetVal(("__data_type:" + stringDowncase(al_str(head(rt)))), stbl);
    if ((d === null)) {
      return null;
    } else {
      return cons(d, tail(rt));
    }
  } else if (al_truthy(xaTypIsStructP(rt))) {
    const d = xaSbGetVal(("__data_type:" + al_sub(rt, 7n, al_len(rt))), stbl);
    if ((d === null)) {
      return null;
    } else {
      return cons(d, null);
    }
  } else {
    return null;
  }
}

/**
 * Returns the type argument bound to the ADT type parameter `s` (0 when the instantiation is unknown), or
 * `rt` unchanged when `s` is not one of the ADT's parameters.
 */
export function xaMacMatTargFor(s: unknown, rt: unknown, tps: unknown, targs: unknown): unknown {
  if ((tps === null)) {
    return rt;
  } else if (al_equal(s, head(tps))) {
    if (pairp(targs)) {
      return head(targs);
    } else {
      return 0n;
    }
  } else {
    return xaMacMatTargFor(s, rt, tail(tps), (pairp(targs) ? tail(targs) : null));
  }
}

/**
 * Explicit-stack substitution of an ADT's type parameters inside a raw field type, so nested generic fields
 * carry the scrutinee's instantiation (an unknown parameter becomes 0, an open domain).
 */
export function xaMacMatSubstEval(rt: unknown, tps: unknown, targs: unknown, kstk: unknown): unknown {
  if ((symbolp(rt) && (!(rt === null)))) {
    return xaMacMatSubstCont(xaMacMatTargFor(stringDowncase(al_str(rt)), rt, tps, targs), tps, targs, kstk);
  } else if ((pairp(rt) && pairp(tail(rt)) && al_truthy(xaProperListP(rt)))) {
    return xaMacMatSubstEval(head(tail(rt)), tps, targs, cons([head(rt), null, tail(tail(rt))], kstk));
  } else {
    return xaMacMatSubstCont(rt, tps, targs, kstk);
  }
}

/** Continuation step of `xa-mac-mat-subst-eval` rebuilding substituted `(Head arg...)` type applications. */
export function xaMacMatSubstCont(val: unknown, tps: unknown, targs: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const ndone = cons(val, nth(1n, fr));
    const todo = nth(2n, fr);
    if ((todo === null)) {
      return xaMacMatSubstCont(cons(nth(0n, fr), reverse(ndone)), tps, targs, tail(kstk));
    } else {
      return xaMacMatSubstEval(head(todo), tps, targs, cons([nth(0n, fr), ndone, tail(todo)], tail(kstk)));
    }
  }
}

/**
 * Instantiates a variant's field domains for the exhaustiveness matrix from its raw field types under the
 * column's type arguments, falling back to the normalized field type when no raw type was recorded.
 */
export function xaMacMatFieldDomains(types: unknown, raw: unknown, tps: unknown, targs: unknown, acc: unknown): unknown {
  if ((types === null)) {
    return reverse(acc);
  } else {
    return xaMacMatFieldDomains(tail(types), (pairp(raw) ? tail(raw) : null), tps, targs, cons((pairp(raw) ? xaMacMatSubstEval(head(raw), tps, targs, null) : head(types)), acc));
  }
}

/** Specializes a pattern matrix on column `c` for one ADT variant, keeping matching rows and expanding wildcards. */
export function xaMacMatSpecRows(rows: unknown, c: unknown, vname: unknown, varity: unknown, stbl: unknown, acc: unknown): unknown {
  if ((rows === null)) {
    return reverse(acc);
  } else {
    const row = head(rows);
    const pc = nth(c, row);
    if (al_truthy(xaMacMatIsWildP(pc, stbl))) {
      const nr = xaMacMatReplaceCol(row, c, xaMacMatMkWilds(varity, null), null);
      return xaMacMatSpecRows(tail(rows), c, vname, varity, stbl, cons(nr, acc));
    } else if ((al_truthy(vname) &&
      pairp(pc) &&
      symbolp(head(pc)) &&
      al_equal(stringDowncase(al_str(head(pc))), vname) &&
      al_equal(xaListLen(tail(pc)), varity))) {
      const nr = xaMacMatReplaceCol(row, c, tail(pc), null);
      return xaMacMatSpecRows(tail(rows), c, vname, varity, stbl, cons(nr, acc));
    } else if ((al_truthy(vname) &&
      symbolp(pc) &&
      al_equal(stringDowncase(al_str(pc)), vname) &&
      al_equal(varity, 0n))) {
      const nr = xaMacMatReplaceCol(row, c, null, null);
      return xaMacMatSpecRows(tail(rows), c, vname, varity, stbl, cons(nr, acc));
    } else {
      return xaMacMatSpecRows(tail(rows), c, vname, varity, stbl, acc);
    }
  }
}

/** Pushes each constructor's specialized rows with the corresponding field types. */
export function xaMacMatPushVmeta(vmeta: unknown, drec: unknown, targs: unknown, rows: unknown, types: unknown, c: unknown, stbl: unknown, work: unknown): unknown {
  if ((vmeta === null)) {
    return work;
  } else {
    const vent = head(vmeta);
    const raw = tail(assoc(head(vent), nth(5n, drec)));
    const fields = xaMacMatFieldDomains(nth(3n, vent), raw, nth(4n, drec), targs, null);
    const srows = xaMacMatSpecRows(rows, c, head(vent), xaListLen(fields), stbl, null);
    const stypes = xaMacMatReplaceCol(types, c, fields, null);
    return xaMacMatPushVmeta(tail(vmeta), drec, targs, rows, types, c, stbl, cons(cons(srows, stypes), work));
  }
}

/** Proves nested ADT coverage over declared field domains using a pattern-matrix worklist. */
export function xaMacMatExhaustLoop(work: unknown, stbl: unknown): unknown {
  if ((work === null)) {
    return true;
  } else {
    const rows = head(head(work));
    const types = tail(head(work));
    const rem = tail(work);
    if ((rows === null)) {
      return null;
    } else if (al_truthy(xaMacMatAnyWildRowP(rows, stbl))) {
      return xaMacMatExhaustLoop(rem, stbl);
    } else {
      const c = xaMacMatFindCol(rows, 0n, xaListLen(types), stbl);
      const erows = xaMacMatExpandColRows(rows, c, null);
      const dr = xaMacMatResolve(nth(c, types), stbl);
      if (al_truthy(dr)) {
        return xaMacMatExhaustLoop(xaMacMatPushVmeta(nth(2n, head(dr)), head(dr), tail(dr), erows, types, c, stbl, rem), stbl);
      } else {
        const defaults = xaMacMatSpecRows(erows, c, null, 0n, stbl, null);
        const stypes = xaMacMatReplaceCol(types, c, null, null);
        return xaMacMatExhaustLoop(cons(cons(defaults, stypes), rem), stbl);
      }
    }
  }
}

/** Gathers unguarded field-pattern rows for one ADT variant to prove exhaustiveness of nested subpatterns. */
export function xaMacAdtUngVrows(scls: unknown, vn: unknown, acc: unknown): unknown {
  if ((scls === null)) {
    return reverse(acc);
  } else {
    const scl = head(scls);
    if (al_truthy(nth(1n, scl))) {
      return xaMacAdtUngVrows(tail(scls), vn, acc);
    } else {
      const subs = xaMacAdtCollectSubs([scl], vn, null);
      return xaMacAdtUngVrows(tail(scls), vn, xaMacAdtUngSubsRows(subs, acc));
    }
  }
}

/** Extracts field-pattern lists from collected unguarded variant sub-clauses into pattern-matrix rows. */
export function xaMacAdtUngSubsRows(subs: unknown, acc: unknown): unknown {
  if ((subs === null)) {
    return acc;
  } else {
    return xaMacAdtUngSubsRows(tail(subs), cons(nth(0n, head(subs)), acc));
  }
}

/**
 * Declared raw type of a scrutinee naming a typed, never-rebound parameter of the enclosing definition (see
 * `xa-mac-def-scope-stbl`), or nil.
 */
export function xaMacScrutRawt(scrut: unknown, stbl: unknown): unknown {
  const pm = ((symbolp(scrut) && (!(scrut === null))) ? xaSbGetVal(" ?mtparams", stbl) : null);
  if ((pm === null)) {
    return null;
  } else {
    return xaSbGetVal(stringDowncase(al_str(scrut)), pm);
  }
}

/**
 * Finds the declared type arguments of a scrutinee naming a typed, never-rebound parameter of the enclosing
 * definition (see `xa-mac-def-scope-stbl`) whose type is the matched ADT; nil leaves type parameters open.
 */
export function xaMacScrutTargs(scrut: unknown, tname: unknown, stbl: unknown): unknown {
  const pm = ((symbolp(scrut) && (!(scrut === null))) ? xaSbGetVal(" ?mtparams", stbl) : null);
  if ((pm === null)) {
    return null;
  } else {
    const rt = xaSbGetVal(stringDowncase(al_str(scrut)), pm);
    if ((pairp(rt) &&
      symbolp(head(rt)) &&
      (!(head(rt) === null)) &&
      al_equal(stringDowncase(al_str(head(rt))), tname))) {
      return tail(rt);
    } else {
      return null;
    }
  }
}

/**
 * Enforces ADT match exhaustiveness across all declared variants via direct hits or Maranget matrix solving.
 * `targs` are the scrutinee's declared type arguments (nil when unknown, leaving type-parameter fields open).
 */
export function xaMacAdtCheckExhaust(vmeta: unknown, seen: unknown, tname: unknown, scls: unknown, targs: unknown, stbl: unknown): unknown {
  if ((vmeta === null)) {
    return true;
  } else {
    const vn = head(head(vmeta));
    if ((!(xaSbHasP(vn, seen) === null))) {
      return xaMacAdtCheckExhaust(tail(vmeta), seen, tname, scls, targs, stbl);
    } else {
      const rows = xaMacAdtUngVrows(scls, vn, null);
      const drec = xaSbGetVal(("__data_type:" + tname), stbl);
      const raw = tail(assoc(vn, nth(5n, drec)));
      const types = xaMacMatFieldDomains(nth(3n, head(vmeta)), raw, nth(4n, drec), targs, null);
      if (((!(rows === null)) && al_truthy(xaMacMatExhaustLoop([cons(rows, types)], stbl)))) {
        return xaMacAdtCheckExhaust(tail(vmeta), seen, tname, scls, targs, stbl);
      } else {
        throw new Error(("Non-exhaustive match on " + (tname + (": missing variant " + vn))));
      }
    }
  }
}

/** Validates ADT `or`-pattern branches for variant membership, field arity, duplicates, and wildcard mixing. */
export function xaMacAdtOrCheck2(stk: unknown, tname: unknown, stbl: unknown, hasg: unknown, preseen: unknown, seen: unknown, seenpats: unknown, owild: unknown, ohasvar: unknown): unknown {
  if ((stk === null)) {
    return [seen, seenpats, owild, ohasvar];
  } else {
    const p = head(stk);
    const rem = tail(stk);
    if (((p === null) || (symbolp(p) && al_equal(stringDowncase(al_str(p)), "nil")))) {
      throw new Error("Match error: invalid nil pattern in data match");
    } else if ((pairp(p) && symbolp(head(p)))) {
      const hn = stringDowncase(al_str(head(p)));
      const fargs = tail(p);
      if ((xaMacProperListP(fargs) === null)) {
        throw new Error("Match error: invalid pattern list in data match");
      } else if (al_equal(hn, "or")) {
        if ((fargs === null)) {
          throw new Error("Match error: empty or-pattern in data match");
        } else {
          return xaMacAdtOrCheck2(xaAppendFast(fargs, rem), tname, stbl, hasg, preseen, seen, seenpats, owild, ohasvar);
        }
      } else {
        const vhit = xaAvlGet(("__data_var:" + hn), stbl);
        if ((vhit === null)) {
          throw new Error(("Match error: unknown variant " + hn));
        } else {
          const vrec = tail(vhit);
          const vtname = head(vrec);
          if ((!(al_equal(vtname, tname)))) {
            throw new Error(("Match error: variant " + (hn + (" does not belong to data type " + tname))));
          } else {
            const exp = xaListLen(nth(3n, vrec));
            const got = xaListLen(fargs);
            if ((!(al_equal(got, exp)))) {
              throw new Error(("Match error: variant " + (hn + (" expects " + (al_str(exp) + (" fields, got " + al_str(got)))))));
            } else if ((!(xaSbHasP(hn, preseen) === null))) {
              throw new Error(("Match error: duplicate pattern for variant " + hn));
            } else if (((hasg === null) && al_truthy(xaMacAdtPatInListP(p, seenpats)))) {
              throw new Error(("Match error: duplicate pattern for variant " + hn));
            } else {
              const nseen = (
                ((hasg === null) && al_truthy(xaMacAdtSimpleFieldsP(fargs, stbl)))
                  ? xaAvlPut(hn, true, seen)
                  : seen
              );
              const nspats = (al_truthy(hasg) ? seenpats : cons(p, seenpats));
              return xaMacAdtOrCheck2(rem, tname, stbl, hasg, preseen, nseen, nspats, owild, true);
            }
          }
        }
      }
    } else if (symbolp(p)) {
      const sn = stringDowncase(al_str(p));
      if (al_equal(sn, "t")) {
        return xaMacAdtOrCheck2(rem, tname, stbl, hasg, preseen, seen, seenpats, owild, ohasvar);
      } else {
        const vhit = xaAvlGet(("__data_var:" + sn), stbl);
        if ((vhit === null)) {
          return xaMacAdtOrCheck2(rem, tname, stbl, hasg, preseen, seen, seenpats, true, ohasvar);
        } else {
          const vrec = tail(vhit);
          const vtname = head(vrec);
          if ((!(al_equal(vtname, tname)))) {
            throw new Error(("Match error: variant " + (sn + (" does not belong to data type " + tname))));
          } else {
            const exp = xaListLen(nth(3n, vrec));
            if ((!(al_equal(exp, 0n)))) {
              throw new Error(("Match error: variant " + (sn + (" expects " + (al_str(exp) + " fields, got 0")))));
            } else if ((!(xaSbHasP(sn, preseen) === null))) {
              throw new Error(("Match error: duplicate pattern for variant " + sn));
            } else if (((hasg === null) && al_truthy(xaMacAdtPatInListP(p, seenpats)))) {
              throw new Error(("Match error: duplicate pattern for variant " + sn));
            } else {
              const nseen = (al_truthy(hasg) ? seen : xaAvlPut(sn, true, seen));
              const nspats = (al_truthy(hasg) ? seenpats : cons(p, seenpats));
              return xaMacAdtOrCheck2(rem, tname, stbl, hasg, preseen, nseen, nspats, owild, true);
            }
          }
        }
      }
    } else {
      throw new Error("Match error: invalid pattern in data match");
    }
  }
}

/**
 * Validates ADT `match` clauses (forbidding `nil`, foreign variants, duplicates, unreachable arms) and
 * jump-table eligibility.
 */
export function xaMacAdtValidateScls(scls: unknown, tname: unknown, stbl: unknown, seen: unknown, seenpats: unknown, haswild: unknown, sawgwild: unknown, canjtbl: unknown): unknown {
  if ((scls === null)) {
    return [seen, haswild, canjtbl];
  } else if (al_truthy(haswild)) {
    throw new Error("Match error: unreachable arm after wildcard");
  } else {
    const scl = head(scls);
    const pat = nth(0n, scl);
    const hasg = nth(1n, scl);
    if (((pat === null) || (symbolp(pat) && al_equal(stringDowncase(al_str(pat)), "nil")))) {
      throw new Error("Match error: invalid nil pattern in data match");
    } else if ((pairp(pat) && symbolp(head(pat)))) {
      const hn = stringDowncase(al_str(head(pat)));
      const fargs = tail(pat);
      if ((xaMacProperListP(fargs) === null)) {
        throw new Error("Match error: invalid pattern list in data match");
      } else if (al_equal(hn, "or")) {
        if ((fargs === null)) {
          throw new Error("Match error: empty or-pattern in data match");
        } else {
          const ores = xaMacAdtOrCheck2(fargs, tname, stbl, hasg, seen, seen, seenpats, null, null);
          const nseen = nth(0n, ores);
          const nseenpats = nth(1n, ores);
          const owild = nth(2n, ores);
          const ohasvar = nth(3n, ores);
          const nj = ((al_truthy(sawgwild) || (al_truthy(owild) && al_truthy(ohasvar))) ? null : canjtbl);
          const nsgw = (al_truthy(sawgwild) ? sawgwild : (al_truthy(hasg) ? owild : null));
          const nhw = (((hasg === null) && al_truthy(owild)) ? true : haswild);
          return xaMacAdtValidateScls(tail(scls), tname, stbl, nseen, nseenpats, nhw, nsgw, nj);
        }
      } else {
        const vhit = xaAvlGet(("__data_var:" + hn), stbl);
        if ((vhit === null)) {
          throw new Error(("Match error: unknown variant " + hn));
        } else {
          const vrec = tail(vhit);
          const vtname = head(vrec);
          if ((!(al_equal(vtname, tname)))) {
            throw new Error(("Match error: variant " + (hn + (" does not belong to data type " + tname))));
          } else {
            const exp = xaListLen(nth(3n, vrec));
            const got = xaListLen(fargs);
            if ((!(al_equal(got, exp)))) {
              throw new Error(("Match error: variant " + (hn + (" expects " + (al_str(exp) + (" fields, got " + al_str(got)))))));
            } else if ((!(xaSbHasP(hn, seen) === null))) {
              throw new Error(("Match error: duplicate pattern for variant " + hn));
            } else if (((hasg === null) && al_truthy(xaMacAdtPatInListP(pat, seenpats)))) {
              throw new Error(("Match error: duplicate pattern for variant " + hn));
            } else {
              const nj = (al_truthy(sawgwild) ? null : canjtbl);
              const nseen = (
                ((hasg === null) && al_truthy(xaMacAdtSimpleFieldsP(fargs, stbl)))
                  ? xaAvlPut(hn, true, seen)
                  : seen
              );
              const nspats = (al_truthy(hasg) ? seenpats : cons(pat, seenpats));
              return xaMacAdtValidateScls(tail(scls), tname, stbl, nseen, nspats, haswild, sawgwild, nj);
            }
          }
        }
      }
    } else if (symbolp(pat)) {
      const sn = stringDowncase(al_str(pat));
      if ((al_equal(sn, "_") || al_equal(sn, "else") || al_equal(sn, "t"))) {
        if (al_truthy(hasg)) {
          return xaMacAdtValidateScls(tail(scls), tname, stbl, seen, seenpats, haswild, true, canjtbl);
        } else {
          return xaMacAdtValidateScls(tail(scls), tname, stbl, seen, seenpats, true, sawgwild, canjtbl);
        }
      } else {
        const vhit = xaAvlGet(("__data_var:" + sn), stbl);
        if ((vhit === null)) {
          if (al_truthy(hasg)) {
            return xaMacAdtValidateScls(tail(scls), tname, stbl, seen, seenpats, haswild, true, canjtbl);
          } else {
            return xaMacAdtValidateScls(tail(scls), tname, stbl, seen, seenpats, true, sawgwild, canjtbl);
          }
        } else {
          const vrec = tail(vhit);
          const vtname = head(vrec);
          if ((!(al_equal(vtname, tname)))) {
            throw new Error(("Match error: variant " + (sn + (" does not belong to data type " + tname))));
          } else {
            const exp = xaListLen(nth(3n, vrec));
            if ((!(al_equal(exp, 0n)))) {
              throw new Error(("Match error: variant " + (sn + (" expects " + (al_str(exp) + " fields, got 0")))));
            } else if ((!(xaSbHasP(sn, seen) === null))) {
              throw new Error(("Match error: duplicate pattern for variant " + sn));
            } else if (((hasg === null) && al_truthy(xaMacAdtPatInListP(pat, seenpats)))) {
              throw new Error(("Match error: duplicate pattern for variant " + sn));
            } else {
              const nj = (al_truthy(sawgwild) ? null : canjtbl);
              const nseen = (al_truthy(hasg) ? seen : xaAvlPut(sn, true, seen));
              const nspats = (al_truthy(hasg) ? seenpats : cons(pat, seenpats));
              return xaMacAdtValidateScls(tail(scls), tname, stbl, nseen, nspats, haswild, sawgwild, nj);
            }
          }
        }
      }
    } else {
      throw new Error("Match error: invalid pattern in data match");
    }
  }
}

/** Checks whether a top-level ADT pattern (or any `or` branch inside it) acts as a wildcard catch-all. */
export function xaMacAdtPatHasWildLoop(stk: unknown, stbl: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const p = head(stk);
    const rem = tail(stk);
    if (symbolp(p)) {
      const sn = stringDowncase(al_str(p));
      if ((al_equal(sn, "_") ||
        al_equal(sn, "else") ||
        al_equal(sn, "t") ||
        (xaSbHasP(("__data_var:" + sn), stbl) === null))) {
        return true;
      } else {
        return xaMacAdtPatHasWildLoop(rem, stbl);
      }
    } else if ((pairp(p) && symbolp(head(p)) && al_equal(stringDowncase(al_str(head(p))), "or"))) {
      return xaMacAdtPatHasWildLoop(xaAppendFast(tail(p), rem), stbl);
    } else {
      return xaMacAdtPatHasWildLoop(rem, stbl);
    }
  }
}

/** Splits ADT `match` clauses at the first wildcard into leading variant arms (for `case`) and trailing fallbacks. */
export function xaMacAdtSplitWilds(scls: unknown, stbl: unknown, vacc: unknown): unknown {
  if ((scls === null)) {
    return cons(reverse(vacc), null);
  } else {
    const scl = head(scls);
    if (al_truthy(xaMacAdtPatHasWildLoop([nth(0n, scl)], stbl))) {
      return cons(reverse(vacc), scls);
    } else {
      return xaMacAdtSplitWilds(tail(scls), stbl, cons(scl, vacc));
    }
  }
}

/** Flattens an `or`-pattern in an ADT arm and extracts field sub-clauses belonging to one variant. */
export function xaMacAdtCollectSubOr(alts: unknown, vname: unknown, hasg: unknown, guard: unknown, body: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return acc;
  } else {
    const p = head(alts);
    if ((pairp(p) && symbolp(head(p)) && al_equal(stringDowncase(al_str(head(p))), "or"))) {
      return xaMacAdtCollectSubOr(xaAppendFast(tail(p), tail(alts)), vname, hasg, guard, body, acc);
    } else if ((pairp(p) && symbolp(head(p)) && al_equal(stringDowncase(al_str(head(p))), vname))) {
      return xaMacAdtCollectSubOr(tail(alts), vname, hasg, guard, body, cons([tail(p), hasg, guard, body], acc));
    } else if ((symbolp(p) && al_equal(stringDowncase(al_str(p)), vname))) {
      return xaMacAdtCollectSubOr(tail(alts), vname, hasg, guard, body, cons([null, hasg, guard, body], acc));
    } else {
      return xaMacAdtCollectSubOr(tail(alts), vname, hasg, guard, body, acc);
    }
  }
}

/** Collects all variant-prefix sub-clauses matching a specific ADT variant name. */
export function xaMacAdtCollectSubs(vcls: unknown, vname: unknown, acc: unknown): unknown {
  if ((vcls === null)) {
    return reverse(acc);
  } else {
    const scl = head(vcls);
    const pat = nth(0n, scl);
    const hasg = nth(1n, scl);
    const guard = nth(2n, scl);
    const body = nth(3n, scl);
    if ((pairp(pat) && symbolp(head(pat)))) {
      const hn = stringDowncase(al_str(head(pat)));
      if (al_equal(hn, "or")) {
        return xaMacAdtCollectSubs(tail(vcls), vname, xaMacAdtCollectSubOr(tail(pat), vname, hasg, guard, body, acc));
      } else if (al_equal(hn, vname)) {
        return xaMacAdtCollectSubs(tail(vcls), vname, cons([tail(pat), hasg, guard, body], acc));
      } else {
        return xaMacAdtCollectSubs(tail(vcls), vname, acc);
      }
    } else if ((symbolp(pat) && al_equal(stringDowncase(al_str(pat)), vname))) {
      return xaMacAdtCollectSubs(tail(vcls), vname, cons([null, hasg, guard, body], acc));
    } else {
      return xaMacAdtCollectSubs(tail(vcls), vname, acc);
    }
  }
}

/** Compiles conjunctive field-pattern predicates for an ADT variant arm over `__xa_b_vec-ref` slots starting at 1. */
export function xaMacAdtFieldsEval(fargs: unknown, vsym: unknown, idx: unknown, stbl: unknown, gid: unknown, tests: unknown): unknown {
  if ((fargs === null)) {
    return cons(xaMacMkAnd(reverse(tests)), gid);
  } else {
    const tr = xaMacPtEval(head(fargs), [sym("__xa_b_vec-ref"), vsym, idx], true, null, stbl, gid);
    const ntests = (al_eq(head(tr), true) ? tests : cons(head(tr), tests));
    return xaMacAdtFieldsEval(tail(fargs), vsym, (idx + 1n), stbl, tail(tr), ntests);
  }
}

/** Pushes variable-bearing ADT field subpatterns onto the binding worklist paired with typed field reads. */
export function xaMacAdtFieldsPush(fargs: unknown, vsym: unknown, idx: unknown, vname: unknown, stbl: unknown, stk: unknown): unknown {
  if ((fargs === null)) {
    return stk;
  } else {
    const fa = head(fargs);
    const nstk = (
      al_truthy(xaMacPatHasVarsP(fa))
        ? cons(cons(fa, xaMacAdtFldProj(vsym, idx, vname, stbl)), stk)
        : stk
    );
    return xaMacAdtFieldsPush(tail(fargs), vsym, (idx + 1n), vname, stbl, nstk);
  }
}

/**
 * Extracts `let*` variable bindings for all fields of the matched ADT variant that `xa-mac-adt-build-arms`
 * records under `" ?mvar"`.
 */
export function xaMacAdtFieldsBnds(fargs: unknown, vsym: unknown, stbl: unknown, gid: unknown): unknown {
  const stk = reverse(xaMacAdtFieldsPush(fargs, vsym, 1n, xaSbGetVal(" ?mvar", stbl), stbl, null));
  if ((stk === null)) {
    return cons(null, gid);
  } else {
    return xaMacPbLoop(stk, true, null, stbl, gid);
  }
}

/** Checks whether any field pattern of an ADT variant arm contains a variable-bearing `or`-pattern. */
export function xaMacAdtFieldsHasOrVarsP(fargs: unknown, stbl: unknown): unknown {
  if ((fargs === null)) {
    return null;
  } else if (al_truthy(xaMacPatHasOrVarsP(head(fargs), true, stbl))) {
    return true;
  } else {
    return xaMacAdtFieldsHasOrVarsP(tail(fargs), stbl);
  }
}

/** Compiles one `or`-free ADT variant sub-clause (with optional `:when` guard) into a conditional branch. */
export function xaMacAdtSubOneFlat(fargs: unknown, hasg: unknown, guard: unknown, body: unknown, vsym: unknown, stbl: unknown, gid: unknown, nextAcc: unknown): unknown {
  const fr = xaMacAdtFieldsEval(fargs, vsym, 1n, stbl, gid, null);
  const tst = head(fr);
  const gid1 = tail(fr);
  const br = xaMacAdtFieldsBnds(fargs, vsym, stbl, gid1);
  const bnds = head(br);
  const gid2 = tail(br);
  if ((hasg === null)) {
    const bexpr = ((bnds === null) ? body : [sym("let*"), bnds, body]);
    return cons((al_eq(tst, true) ? bexpr : [sym("if"), tst, bexpr, nextAcc]), gid2);
  } else if ((bnds === null)) {
    const ft = (al_eq(tst, true) ? guard : [sym("and"), tst, guard]);
    return cons([sym("if"), ft, body, nextAcc], gid2);
  } else {
    const gc = [sym("let*"), bnds, [sym("if"), guard, true, null]];
    const ft = (al_eq(tst, true) ? gc : [sym("if"), tst, gc, null]);
    const tb = [sym("let*"), bnds, body];
    return cons([sym("if"), ft, tb, nextAcc], gid2);
  }
}

/** Builds an `if` cascade over distributed ADT field-pattern disjuncts returning matched bindings on first hit. */
export function xaMacAdtSubOrVals(rfpats: unknown, vsym: unknown, succVals: unknown, stbl: unknown, gid: unknown, acc: unknown): unknown {
  if ((rfpats === null)) {
    return cons(acc, gid);
  } else {
    const fa = head(rfpats);
    const fr = xaMacAdtFieldsEval(fa, vsym, 1n, stbl, gid, null);
    const tst = head(fr);
    const gid1 = tail(fr);
    const br = xaMacAdtFieldsBnds(fa, vsym, stbl, gid1);
    const bnds = head(br);
    const gid2 = tail(br);
    const bexpr = ((bnds === null) ? succVals : [sym("let*"), bnds, succVals]);
    const nacc = (al_eq(tst, true) ? bexpr : [sym("if"), tst, bexpr, acc]);
    return xaMacAdtSubOrVals(tail(rfpats), vsym, succVals, stbl, gid2, nacc);
  }
}

/** Strips the temporary `__xa_flds` wrapper symbol from distributed ADT field-list disjuncts. */
export function xaMacAdtSubDisjArgs(fdisjs: unknown, acc: unknown): unknown {
  if ((fdisjs === null)) {
    return reverse(acc);
  } else {
    return xaMacAdtSubDisjArgs(tail(fdisjs), cons(tail(head(fdisjs)), acc));
  }
}

/** Lowers one ADT variant sub-clause, routing variable-bearing field `or`-patterns through `xa-mac-or-bind-once`. */
export function xaMacAdtSubOne(fargs: unknown, hasg: unknown, guard: unknown, body: unknown, vsym: unknown, stbl: unknown, gid: unknown, nextAcc: unknown): unknown {
  if ((xaMacAdtFieldsHasOrVarsP(fargs, stbl) === null)) {
    return xaMacAdtSubOneFlat(fargs, hasg, guard, body, vsym, stbl, gid, nextAcc);
  } else {
    const fpat = cons(sym("__xa_flds"), fargs);
    const fdisjs = xaMacAdtSubDisjArgs(xaMacPatDistOrs([fpat], null, 0n), null);
    const vnames = reverse(xaMacAvlValsStk([xaMacPatFlatVarsLoop(fargs, true, stbl, null)], null));
    return xaMacOrBindOnce(fdisjs, vsym, true, vnames, hasg, guard, body, nextAcc, stbl, gid, true);
  }
}

/** Bounded AST node counter. Walk each cdr spine directly and queue only nested pair heads. */
export function xaMacCountNodesSpine(e: unknown, stk: unknown, cnt: unknown, maxcnt: unknown): unknown {
  if ((cnt > maxcnt)) {
    return cnt;
  } else if ((!pairp(e))) {
    return xaMacCountNodesLim(stk, (cnt + 1n), maxcnt);
  } else if (pairp(head(e))) {
    return xaMacCountNodesSpine(tail(e), cons(head(e), stk), (cnt + 1n), maxcnt);
  } else {
    return xaMacCountNodesSpine(tail(e), stk, (cnt + 2n), maxcnt);
  }
}

/** Bounded explicit-stack AST node counter used to short-circuit sandbox size checks. */
export function xaMacCountNodesLim(stk: unknown, cnt: unknown, maxcnt: unknown): unknown {
  if ((stk === null)) {
    return cnt;
  } else if ((cnt > maxcnt)) {
    return cnt;
  } else {
    return xaMacCountNodesSpine(head(stk), tail(stk), cnt, maxcnt);
  }
}

/** Enforces the sandbox expansion size limit (`__sbx_nodelim`) to block exponential macro-expansion bombs. */
export function xaMacSbxChk(expr: unknown, stbl: unknown): unknown {
  const hit = xaAvlGet("__sbx_nodelim", stbl);
  if ((hit === null)) {
    return true;
  } else {
    const lim = tail(hit);
    if ((xaMacCountNodesLim([expr], 0n, lim) > lim)) {
      throw new Error("Sandbox error: expanded expression too large");
    } else {
      return true;
    }
  }
}

/** Right-folds multiple sub-clauses for the same ADT variant into a fallback chain ending at `elsebody`. */
export function xaMacAdtSubchainLoop(rsubs: unknown, vsym: unknown, stbl: unknown, gid: unknown, acc: unknown): unknown {
  if ((rsubs === null)) {
    return cons(acc, gid);
  } else {
    const sc = head(rsubs);
    const fargs = nth(0n, sc);
    const hasg = nth(1n, sc);
    const guard = nth(2n, sc);
    const body = xaMacMkProgn(nth(3n, sc));
    const sr = xaMacAdtSubOne(fargs, hasg, guard, body, vsym, stbl, gid, acc);
    const _chk = xaMacSbxChk(head(sr), stbl);
    return xaMacAdtSubchainLoop(tail(rsubs), vsym, stbl, tail(sr), head(sr));
  }
}

/** Emits `case` jump-table arms per ADT variant with runtime arity-corruption guards and fast direct `let` bindings. */
export function xaMacAdtBuildArms(vmeta: unknown, vcls: unknown, vsym: unknown, stbl: unknown, elsebody: unknown, gid: unknown, arms: unknown): unknown {
  if ((vmeta === null)) {
    return cons(reverse(arms), gid);
  } else {
    const vent = head(vmeta);
    const vname = nth(0n, vent);
    const tagk = nth(1n, vent);
    const exp = xaListLen(nth(2n, vent));
    const subs = xaMacAdtCollectSubs(vcls, vname, null);
    if ((subs === null)) {
      return xaMacAdtBuildArms(tail(vmeta), vcls, vsym, stbl, elsebody, gid, arms);
    } else {
      const s0 = head(subs);
      if (((tail(subs) === null) &&
        (nth(1n, s0) === null) &&
        al_truthy(xaMacAdtSimpleFieldsP(nth(0n, s0), stbl)))) {
        const bnds = xaMacAdtBuildBnds(nth(0n, s0), vsym, 1n, vname, stbl, null);
        const bexpr = xaMacMkProgn(nth(3n, s0));
        const armbody0 = ((bnds === null) ? bexpr : [sym("let"), bnds, bexpr]);
        const armbody = [
          sym("if"),
          [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vsym], (exp + 1n)],
          armbody0,
          [sym("__xa_b_error"), "Match error: corrupted ADT arity"]
        ];
        const arm = [[tagk], armbody];
        return xaMacAdtBuildArms(tail(vmeta), vcls, vsym, stbl, elsebody, gid, cons(arm, arms));
      } else {
        const cr = xaMacAdtSubchainLoop(reverse(subs), vsym, xaAvlPut(" ?mvar", vname, stbl), gid, elsebody);
        const armbody = [
          sym("if"),
          [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vsym], (exp + 1n)],
          head(cr),
          [sym("__xa_b_error"), "Match error: corrupted ADT arity"]
        ];
        const arm = [[tagk], armbody];
        return xaMacAdtBuildArms(tail(vmeta), vcls, vsym, stbl, elsebody, tail(cr), cons(arm, arms));
      }
    }
  }
}

/** Pushes `or`-pattern alternatives onto the duplicate-variable checker worklist, capping expansion at 64 branches. */
export function xaMacPatDupPushOr(args: unknown, rem: unknown, seen: unknown, alts: unknown, brcnt: unknown): unknown {
  if ((args === null)) {
    return cons(alts, brcnt);
  } else {
    const nb = (brcnt + 1n);
    if ((nb > 64n)) {
      throw new Error("Match error: pattern or-expansion limit exceeded");
    } else {
      return xaMacPatDupPushOr(tail(args), rem, seen, cons(cons(cons(head(args), rem), seen), alts), nb);
    }
  }
}

/** Explicit-stack checker verifying no match pattern binds the same variable twice along any `or` path. */
export function xaMacPatDupLoop(stk: unknown, seen: unknown, alts: unknown, allowAdt: unknown, stbl: unknown, brcnt: unknown, orsteps: unknown, steps: unknown): unknown {
  if ((steps > 65536n)) {
    throw new Error("Match pattern complexity limit exceeded");
  } else {
    const nsteps = (steps + 1n);
    if ((stk === null)) {
      if ((alts === null)) {
        return true;
      } else {
        const nx = head(alts);
        return xaMacPatDupLoop(head(nx), tail(nx), tail(alts), allowAdt, stbl, brcnt, orsteps, nsteps);
      }
    } else {
      const p = head(stk);
      const rem = tail(stk);
      if (al_truthy((
        al_truthy(xaMacPatIsVarP(p))
          ? (
            al_truthy(allowAdt)
              ? al_bool((xaSbHasP(("__data_var:" + stringDowncase(al_str(p))), stbl) === null))
              : true
          )
          : null
      ))) {
        const nm = al_str(p);
        const low = stringDowncase(nm);
        if ((!(xaSbHasP(low, seen) === null))) {
          throw new Error(("Match error: duplicate pattern variable " + nm));
        } else {
          return xaMacPatDupLoop(rem, xaAvlPut(low, true, seen), alts, allowAdt, stbl, brcnt, orsteps, nsteps);
        }
      } else if ((pairp(p) === null)) {
        return xaMacPatDupLoop(rem, seen, alts, allowAdt, stbl, brcnt, orsteps, nsteps);
      } else {
        const hd = head(p);
        if ((symbolp(hd) === null)) {
          return xaMacPatDupLoop(rem, seen, alts, allowAdt, stbl, brcnt, orsteps, nsteps);
        } else {
          const hn = stringDowncase(al_str(hd));
          if ((xaProperListP(tail(p)) === null)) {
            throw new Error((al_equal(hn, "or") ? "match: invalid or pattern" : "match: invalid pattern list"));
          } else if (al_equal(hn, "quote")) {
            if ((pairp(tail(p)) && (tail(tail(p)) === null))) {
              return xaMacPatDupLoop(rem, seen, alts, allowAdt, stbl, brcnt, orsteps, nsteps);
            } else {
              throw new Error("Match error: quote pattern expects 1 argument");
            }
          } else if (al_equal(hn, "__xa_vec_lit")) {
            return xaMacPatDupLoop(rem, seen, alts, allowAdt, stbl, brcnt, orsteps, nsteps);
          } else if (al_equal(hn, "or")) {
            const nos = (orsteps + 1n);
            if ((nos > 512n)) {
              throw new Error("Match error: pattern or-expansion limit exceeded");
            } else if ((tail(p) === null)) {
              return xaMacPatDupLoop(rem, seen, alts, allowAdt, stbl, brcnt, nos, nsteps);
            } else {
              const pr = xaMacPatDupPushOr(tail(tail(p)), rem, seen, alts, brcnt);
              return xaMacPatDupLoop(cons(head(tail(p)), rem), seen, head(pr), allowAdt, stbl, tail(pr), nos, nsteps);
            }
          } else {
            return xaMacPatDupLoop(xaRevPrepend(tail(p), rem), seen, alts, allowAdt, stbl, brcnt, orsteps, nsteps);
          }
        }
      }
    }
  }
}

/** Enforces duplicate-variable and `or`-variable-consistency invariants across every clause of a `match`. */
export function xaMacCheckClauseDups(scls: unknown, allowAdt: unknown, stbl: unknown): unknown {
  if ((scls === null)) {
    return true;
  } else {
    const cl = head(scls);
    const _ok = (pairp(cl) ? xaMacPatDupLoop([head(cl)], null, null, allowAdt, stbl, 1n, 0n, 0n) : true);
    const _orok = (pairp(cl) ? xaMacCheckOrVarsPat(head(cl), allowAdt, stbl) : true);
    return xaMacCheckClauseDups(tail(scls), allowAdt, stbl);
  }
}

/** Tests whether an ADT `or`-pattern spans more than one variant, disabling single-variant `case` grouping. */
export function xaMacAdtOrMultiP(alts: unknown, seen: unknown): unknown {
  if ((alts === null)) {
    return null;
  } else {
    const p = head(alts);
    if ((pairp(p) && symbolp(head(p)))) {
      const hn = stringDowncase(al_str(head(p)));
      if (al_equal(hn, "or")) {
        return xaMacAdtOrMultiP(xaAppendFast(tail(p), tail(alts)), seen);
      } else if ((seen === null)) {
        return xaMacAdtOrMultiP(tail(alts), hn);
      } else if (al_equal(hn, seen)) {
        return xaMacAdtOrMultiP(tail(alts), seen);
      } else {
        return true;
      }
    } else if (symbolp(p)) {
      const sn = stringDowncase(al_str(p));
      if ((seen === null)) {
        return xaMacAdtOrMultiP(tail(alts), sn);
      } else if (al_equal(sn, seen)) {
        return xaMacAdtOrMultiP(tail(alts), seen);
      } else {
        return true;
      }
    } else {
      return true;
    }
  }
}

/** Forces sequential lowering when grouping an OR arm by tag could change its guard or alternative order. */
export function xaMacAdtNeedsSequentialOrP(vcls: unknown, stbl: unknown): unknown {
  if ((vcls === null)) {
    return null;
  } else {
    const pat = nth(0n, head(vcls));
    if ((pairp(pat) && symbolp(head(pat)) && al_equal(stringDowncase(al_str(head(pat))), "or"))) {
      if ((al_truthy(nth(1n, head(vcls))) || al_truthy(xaMacAdtOrMultiP(tail(pat), null)))) {
        return true;
      } else {
        return xaMacAdtNeedsSequentialOrP(tail(vcls), stbl);
      }
    } else {
      return xaMacAdtNeedsSequentialOrP(tail(vcls), stbl);
    }
  }
}

/** Counts unquoted occurrences of a placeholder symbol to check whether `case` arms fall back to the `else` expression. */
export function xaMacCountSymLoop(stk: unknown, target: unknown, cnt: unknown): unknown {
  if ((stk === null)) {
    return cnt;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (al_eq(e, target)) {
      return xaMacCountSymLoop(rem, target, (cnt + 1n));
    } else if (pairp(e)) {
      const hd = head(e);
      if ((symbolp(hd) &&
        (al_equal(stringDowncase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit")))) {
        return xaMacCountSymLoop(rem, target, cnt);
      } else {
        return xaMacCountSymLoop(cons(head(e), cons(tail(e), rem)), target, cnt);
      }
    } else {
      return xaMacCountSymLoop(rem, target, cnt);
    }
  }
}

/** Explicit-stack rewriter substituting the `else` placeholder symbol inside generated ADT `case` arms. */
export function xaMacSubstSymEval(expr: unknown, target: unknown, rep: unknown, kstk: unknown): unknown {
  if (al_eq(expr, target)) {
    return xaMacSubstSymCont(rep, target, rep, kstk);
  } else if (pairp(expr)) {
    const hd = head(expr);
    if ((symbolp(hd) &&
      (al_equal(stringDowncase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit")))) {
      return xaMacSubstSymCont(expr, target, rep, kstk);
    } else {
      return xaMacSubstSymEval(hd, target, rep, cons([0n, tail(expr)], kstk));
    }
  } else {
    return xaMacSubstSymCont(expr, target, rep, kstk);
  }
}

/** Continuation step of `xa-mac-subst-sym-eval` rebuilding cons cells bottom-up. */
export function xaMacSubstSymCont(val: unknown, target: unknown, rep: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    if (al_equal(head(fr), 0n)) {
      return xaMacSubstSymEval(nth(1n, fr), target, rep, cons([1n, val], rem));
    } else {
      return xaMacSubstSymCont(cons(nth(1n, fr), val), target, rep, rem);
    }
  }
}

/**
 * Main `match` macro expander: typed matches and arms with record or type patterns go to `xa-mpat-expand-match`;
 * every other match expands exactly as before through `xa-mac-expand-match-base`.
 */
export function xaMacExpandMatch(scrut: unknown, clauses: unknown, stbl: unknown, gid: unknown): unknown {
  const scls = xaMacSplitAllClauses(clauses, null);
  const kind = xaMpatMatchKind(scls, stbl);
  if ((kind === null)) {
    return xaMacExpandMatchBase(scrut, xaMpatDesynClauses(clauses, null), stbl, gid);
  } else {
    return xaMpatExpandMatch(scrut, scls, stbl, gid, kind);
  }
}

/**
 * Untyped `match` expander: validates patterns, checks ADT exhaustiveness, and emits a tag `case` table
 * or `if` chain.
 */
export function xaMacExpandMatchBase(scrut: unknown, clauses: unknown, stbl0: unknown, gid0: unknown): unknown {
  const scls0 = xaMacSplitAllClauses(clauses, null);
  const adt = xaMacAdtDetect(clauses, stbl0);
  const allowAdt = ((!(adt === null)) ? true : xaMacHasAnyAdtP(clauses, stbl0));
  const _dup = xaMacCheckClauseDups(scls0, allowAdt, stbl0);
  const gp = xaMacGensym(gid0);
  const vsym = head(gp);
  const gid1 = tail(gp);
  const srt = xaMacScrutRawt(scrut, stbl0);
  const stbl = ((srt === null) ? stbl0 : xaAvlPut((" ?mvty:" + al_str(vsym)), srt, stbl0));
  const res = (
    (adt === null)
      ? (() => {
        const cr = xaMacMatchSclsLoop(reverse(scls0), vsym, allowAdt, stbl, gid1, null);
        return cons([sym("let"), [[vsym, scrut]], head(cr)], tail(cr));
      })()
      : (() => {
        const tname = head(adt);
        const vmeta = nth(1n, adt);
        const scls = xaMacAdtNormScls(scls0, null);
        const vres = xaMacAdtValidateScls(scls, tname, stbl, null, null, null, null, true);
        const seen = nth(0n, vres);
        const haswild = nth(1n, vres);
        const canjtbl = nth(2n, vres);
        const targs = xaMacScrutTargs(scrut, tname, stbl);
        const _ok = ((haswild === null) ? xaMacAdtCheckExhaust(vmeta, seen, tname, scls, targs, stbl) : true);
        const sp = (al_truthy(canjtbl) ? xaMacAdtSplitWilds(scls, stbl, null) : null);
        if (((canjtbl === null) || al_truthy(xaMacAdtNeedsSequentialOrP(head(sp), stbl)))) {
          const cr = xaMacMatchSclsLoop(reverse(scls), vsym, true, stbl, gid1, (al_truthy(haswild) ? null : [sym("__xa_b_error"), "Match failure"]));
          return cons([sym("let"), [[vsym, scrut]], head(cr)], tail(cr));
        } else {
          const vcls = head(sp);
          const wcls = tail(sp);
          const egp = xaMacGensym(gid1);
          const esym = head(egp);
          const ar = xaMacAdtBuildArms(vmeta, vcls, vsym, stbl, esym, tail(egp), null);
          const scnt = xaMacCountSymLoop([head(ar)], esym, 0n);
          if (((scnt > 0n) && (!(wcls === null)))) {
            const cr = xaMacMatchSclsLoop(reverse(scls), vsym, true, stbl, tail(egp), (al_truthy(haswild) ? null : [sym("__xa_b_error"), "Match failure"]));
            return cons([sym("let"), [[vsym, scrut]], head(cr)], tail(cr));
          } else {
            const er = (
              (wcls === null)
                ? cons([sym("__xa_b_error"), "Match failure"], tail(ar))
                : xaMacMatchSclsLoop(reverse(wcls), vsym, true, stbl, tail(ar), (al_truthy(haswild) ? null : [sym("__xa_b_error"), "Match failure"]))
            );
            const elsebody = head(er);
            const arms2 = (al_equal(scnt, 0n) ? head(ar) : xaMacSubstSymEval(head(ar), esym, elsebody, null));
            const tagexpr = [
              sym("if"),
              [sym("and"), [sym("__xa_b_vecp"), vsym], [sym("__xa_b_fx>="), [sym("__xa_b_vec-len"), vsym], 1n]],
              [sym("__xa_b_vec-ref"), vsym, 0n],
              -1n
            ];
            const caseexpr = cons(sym("case"), cons(tagexpr, xaAppendFast(arms2, [[sym("else"), elsebody]])));
            return cons([sym("let"), [[vsym, scrut]], caseexpr], tail(er));
          }
        }
      })()
  );
  const _chk = xaMacSbxChk(head(res), stbl);
  return res;
}

/** Explicit-stack continuation helper recursively macro-expanding every element of a list. */
export function xaMacRwList(xs: unknown, kstk: unknown, stbl: unknown, gid: unknown): unknown {
  if ((xs === null)) {
    return xaMacRwCont(null, kstk, stbl, gid);
  } else {
    return xaMacRwEval(head(xs), cons([0n, null, tail(xs)], kstk), stbl, gid);
  }
}

/**
 * Explicit-stack continuation helper macro-expanding `case` clause bodies while leaving key datums intact.
 * Delegates to `xa-mac-rw-clauses-mode` with `pat-p` nil so literal `case` datum keys never shadow `map`.
 */
export function xaMacRwClauses(cls: unknown, kstk: unknown, stbl: unknown, gid: unknown): unknown {
  if ((cls === null)) {
    return xaMacRwCont(null, kstk, stbl, gid);
  } else {
    return xaMacRwClausesMode(cls, null, kstk, stbl, gid);
  }
}

/**
 * Validates a typed `let`/`let*` binder `((x T) init)` and returns `(unique-base . raw-type)` so macro
 * expansion preserves the declared type for `xa-gtyp-*` checking.
 * Strips a leading `!` from a unique container type symbol or parameterized form (for `(? !T)` binders).
 */
// local
function xaStripUniqType(typ: unknown): unknown {
  if (symbolp(typ)) {
    return stringToSymbol(al_sub(al_str(typ), 1n, al_len(al_str(typ))));
  } else if ((pairp(typ) && symbolp(head(typ)))) {
    return cons(stringToSymbol(al_sub(al_str(head(typ)), 1n, al_len(al_str(head(typ))))), tail(typ));
  } else {
    return typ;
  }
}

/**
 * Validates a typed `let`/`let*` binder `((x T) init)` and returns `(cons utyp stripped-type)` (`utyp` is the
 * base container name for `!T` and `(? !T)`, else nil).
 */
export function xaMacRwBndTypeIn(b: unknown, stbl: unknown): unknown {
  if ((pairp(b) && pairp(head(b)))) {
    const lhs = head(b);
    if (((symbolp(head(lhs)) === null) || (pairp(tail(lhs)) === null) || (!(tail(tail(lhs)) === null)))) {
      throw new Error("Invalid typed binding in let/let*");
    } else {
      const rawt = nth(1n, lhs);
      const _vchk = xaChkNotValuesType(rawt);
      const fntp = (
        (stbl === null)
          ? null
          : (() => {
            const h = xaAvlGet("__fn_tparams", stbl);
            if ((h === null)) {
              return null;
            } else {
              return tail(h);
            }
          })()
      );
      const optU = (
        pairp(rawt)
          ? (
            symbolp(head(rawt))
              ? (
                al_equal(al_str(head(rawt)), "?")
                  ? (
                    pairp(tail(rawt))
                      ? ((tail(tail(rawt)) === null) ? xaTypeIsUniqueP(nth(1n, rawt)) : null)
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      const chkT = (al_truthy(optU) ? [sym("?"), xaStripUniqType(nth(1n, rawt))] : rawt);
      const _chk = xaNormTypeValIn(chkT, stbl, null, fntp, true);
      const _bchk = xaBorChkNotHere(rawt);
      const utyp = (al_truthy(optU) ? xaTypeUniqueBase(nth(1n, rawt)) : (al_truthy(xaTypeIsUniqueP(rawt)) ? xaTypeUniqueBase(rawt) : null));
      return cons(utyp, chkT);
    }
  } else {
    return null;
  }
}

/** Validates a typed `let`/`let*` binder `((x T) init)` and returns the base container name when `T` is `!T`. */
export function xaMacRwBndUniqueIn(b: unknown, stbl: unknown): unknown {
  const ti = xaMacRwBndTypeIn(b, stbl);
  if ((ti === null)) {
    return null;
  } else {
    return head(ti);
  }
}

/**
 * Explicit-stack macro rewriter for `let`/`let*` that strips/checks binder types and tags `!T` bindings
 * with `__xa_uniq`.
 */
export function xaMacRwLet(hd: unknown, args: unknown, kstk: unknown, stbl: unknown, gid: unknown): unknown {
  const bnds = head(args);
  const body = tail(args);
  if ((bnds === null)) {
    return xaMacRwList(body, cons([1n, [hd, null]], kstk), stbl, gid);
  } else {
    const b0 = head(bnds);
    return xaMacRwEval(
      nth(1n, b0),
      cons([2n, hd, null, tail(bnds), body, xaMacBndVar(b0), xaMacRwBndTypeIn(b0, stbl)], kstk),
      stbl,
      gid
    );
  }
}

/** Explicit-stack macro rewriter expanding all test and body expressions of a `cond` form. */
export function xaMacRwCond(hd: unknown, args: unknown, kstk: unknown, stbl: unknown, gid: unknown): unknown {
  if ((args === null)) {
    return xaMacRwCont([hd], kstk, stbl, gid);
  } else {
    const k1 = cons([1n, [hd]], kstk);
    return xaMacRwList(head(args), cons([3n, null, tail(args)], k1), stbl, gid);
  }
}

/** Parses `recv-match` clauses (patterns, `:when` guards, and final `((:after ms) ...)` timeout) with syntax checks. */
export function xaMacParseRecvRaw(clauses: unknown, seenAfter: unknown, pcls: unknown, afterSpec: unknown): unknown {
  if ((clauses === null)) {
    if (((pcls === null) && (seenAfter === null))) {
      throw new Error("recv-match: expected at least one clause");
    } else {
      return [reverse(pcls), seenAfter, afterSpec];
    }
  } else if ((pairp(clauses) === null)) {
    throw new Error("Malformed recv-match: improper argument list");
  } else {
    const cl = head(clauses);
    if (((pairp(cl) === null) || (xaProperListP(cl) === null))) {
      throw new Error("recv-match: invalid clause");
    } else if (al_truthy(seenAfter)) {
      throw new Error("recv-match: :after clause must be last");
    } else {
      const c0 = head(cl);
      if ((symbolp(c0) && al_equal(stringDowncase(al_str(c0)), ":after"))) {
        throw new Error("recv-match: :after clause must be ((:after timeout-ms) body...)");
      } else if ((pairp(c0) && symbolp(head(c0)) && al_equal(stringDowncase(al_str(head(c0))), ":after"))) {
        if (((pairp(tail(c0)) === null) || (!(tail(tail(c0)) === null)))) {
          throw new Error("recv-match: :after expects 1 timeout expression");
        } else {
          return xaMacParseRecvRaw(tail(clauses), true, pcls, cons(nth(1n, c0), tail(cl)));
        }
      } else {
        const crest = tail(cl);
        if ((pairp(crest) && symbolp(head(crest)) && al_equal(stringDowncase(al_str(head(crest))), ":when"))) {
          if ((pairp(tail(crest)) === null)) {
            throw new Error("recv-match: :when expects guard expression");
          } else {
            const item = [xaMacNormTopElse(c0), true, nth(1n, crest), tail(tail(crest))];
            return xaMacParseRecvRaw(tail(clauses), null, cons(item, pcls), afterSpec);
          }
        } else {
          const item = [xaMacNormTopElse(c0), null, true, crest];
          return xaMacParseRecvRaw(tail(clauses), null, cons(item, pcls), afterSpec);
        }
      }
    }
  }
}

/** Encodes parsed `recv-match` clauses as pseudo-clauses so `xa-mac-rw-clauses` expands guards and bodies uniformly. */
export function xaMacRecvToClausesLoop(pcls: unknown, acc: unknown): unknown {
  if ((pcls === null)) {
    return reverse(acc);
  } else {
    const cl = head(pcls);
    const enc = cons([head(cl), nth(1n, cl)], cons(nth(2n, cl), nth(3n, cl)));
    return xaMacRecvToClausesLoop(tail(pcls), cons(enc, acc));
  }
}

/** Appends any `:after` timeout arm under `__xa_after_tag` onto the encoded `recv-match` clause list. */
export function xaMacRecvToClauses(parsed: unknown): unknown {
  const base = xaMacRecvToClausesLoop(head(parsed), null);
  if (al_truthy(nth(1n, parsed))) {
    return xaAppendFast(base, [cons([sym("__xa_after_tag")], nth(2n, parsed))]);
  } else {
    return base;
  }
}

/** Scans `recv-match` pattern heads for ADT variants to enable ADT pattern matching on mailbox messages. */
export function xaMacAdtDetectRecv(pcls: unknown, stbl: unknown): unknown {
  if ((pcls === null)) {
    return null;
  } else {
    const cl = head(pcls);
    const hit = xaMacAdtDetectPat([head(head(cl))], stbl);
    if ((hit === null)) {
      return xaMacAdtDetectRecv(tail(pcls), stbl);
    } else {
      return hit;
    }
  }
}

/** Separates expanded `recv-match` pattern clauses from the optional `__xa_after_tag` timeout arm. */
export function xaMacRecvSplitAfter(rws: unknown, pacc: unknown): unknown {
  if ((rws === null)) {
    return [reverse(pacc), null, null];
  } else {
    const cl = head(rws);
    if (al_equal(head(head(cl)), sym("__xa_after_tag"))) {
      return [reverse(pacc), true, tail(cl)];
    } else {
      return xaMacRecvSplitAfter(tail(rws), cons(cl, pacc));
    }
  }
}

/** Emits the AST loop restoring skipped message envelopes to the actor stash in original arrival order. */
export function xaMacRecvStashExpr(qsym: unknown, sksym: unknown): unknown {
  return [
    sym("progn"),
    [
      sym("__xa_while"),
      [sym("__xa_b_pairp"), sksym],
      [
        sym("progn"),
        [sym("__xa_setq"), qsym, [sym("__xa_b_cons"), [sym("__xa_b_car"), sksym], qsym]],
        [sym("__xa_setq"), sksym, [sym("__xa_b_cdr"), sksym]]
      ]
    ],
    [sym("__xa_recv_stash_put"), qsym]
  ];
}

/**
 * Wraps a `recv-match` `:when` guard: installs the skipped, peeked and remaining stash envelopes in `TLS[65480]` FIFO
 * order (enveloping an MPSC message once), then reconciles the post-guard stash purely by envelope identity. The
 * installed view is cached in the view symbol (rsyms 10) and reused while it stays exact (skipping a message keeps
 * its content), so a scan of N messages whose guards all run builds the view once instead of N times.
 */
export function xaMacRecvGuardWrap(rguard: unknown, rsyms: unknown, gid: unknown): unknown {
  const mgsym = nth(0n, rsyms);
  const qsym = nth(1n, rsyms);
  const sksym = nth(2n, rsyms);
  const stlsym = nth(5n, rsyms);
  const q0oksym = nth(7n, rsyms);
  const mesym = nth(9n, rsyms);
  const vwsym = nth(10n, rsyms);
  const g0 = xaMacGensym(gid);
  const accsym = head(g0);
  const g1 = xaMacGensym(tail(g0));
  const tmpsym = head(g1);
  const g2 = xaMacGensym(tail(g1));
  const savedsym = head(g2);
  const g3 = xaMacGensym(tail(g2));
  const gvsym = head(g3);
  const g4 = xaMacGensym(tail(g3));
  const postsym = head(g4);
  const g5 = xaMacGensym(tail(g4));
  const sfsym = head(g5);
  const g6 = xaMacGensym(tail(g5));
  const cursym = head(g6);
  const g7 = xaMacGensym(tail(g6));
  const nsksym = head(g7);
  const buildSaved = [
    sym("let"),
    [[accsym, [sym("__xa_b_cons"), mesym, qsym]], [tmpsym, sksym]],
    [
      sym("__xa_while"),
      [sym("__xa_b_pairp"), tmpsym],
      [
        sym("progn"),
        [sym("__xa_setq"), accsym, [sym("__xa_b_cons"), [sym("__xa_b_car"), tmpsym], accsym]],
        [sym("__xa_setq"), tmpsym, [sym("__xa_b_cdr"), tmpsym]]
      ]
    ],
    accsym
  ];
  const reconcile = [
    sym("let"),
    [[sfsym, savedsym], [cursym, postsym], [nsksym, null]],
    [sym("__xa_setq"), q0oksym, null],
    [sym("__xa_setq"), vwsym, null],
    [
      sym("__xa_while"),
      [
        sym("and"),
        [sym("__xa_b_pairp"), cursym],
        [sym("__xa_b_not"), [sym("__xa_b_eq"), [sym("__xa_b_car"), sfsym], mesym]]
      ],
      [
        sym("if"),
        [sym("__xa_b_eq"), [sym("__xa_b_car"), cursym], [sym("__xa_b_car"), sfsym]],
        [
          sym("progn"),
          [sym("__xa_setq"), nsksym, [sym("__xa_b_cons"), [sym("__xa_b_car"), cursym], nsksym]],
          [sym("__xa_setq"), cursym, [sym("__xa_b_cdr"), cursym]],
          [sym("__xa_setq"), sfsym, [sym("__xa_b_cdr"), sfsym]]
        ],
        [sym("__xa_setq"), sfsym, [sym("__xa_b_cdr"), sfsym]]
      ]
    ],
    [sym("__xa_setq"), sksym, nsksym],
    [
      sym("if"),
      [sym("and"), [sym("__xa_b_pairp"), cursym], [sym("__xa_b_eq"), [sym("__xa_b_car"), cursym], mesym]],
      [sym("__xa_setq"), qsym, [sym("__xa_b_cdr"), cursym]],
      [sym("progn"), [sym("__xa_setq"), stlsym, true], [sym("__xa_setq"), qsym, cursym]]
    ]
  ];
  const wrapped = [
    sym("progn"),
    [sym("if"), mesym, null, [sym("__xa_setq"), mesym, [sym("__xa_b_cons"), mgsym, null]]],
    [
      sym("let"),
      [[savedsym, [sym("progn"), [sym("if"), vwsym, null, [sym("__xa_setq"), vwsym, buildSaved]], vwsym]]],
      [sym("__xa_recv_stash_put"), savedsym],
      [
        sym("let"),
        [[gvsym, rguard]],
        [
          sym("let"),
          [[postsym, [sym("__xa_recv_stash_take")]]],
          [sym("if"), [sym("__xa_b_eq"), postsym, savedsym], null, reconcile]
        ],
        gvsym
      ]
    ]
  ];
  return cons(wrapped, tail(g7));
}

/** Checks whether any parsed `recv-match` pattern clause carries a `:when` guard. */
export function xaMacRecvHasGuardP(pcls: unknown): unknown {
  if ((pcls === null)) {
    return null;
  } else if (al_truthy(nth(1n, head(head(pcls))))) {
    return true;
  } else {
    return xaMacRecvHasGuardP(tail(pcls));
  }
}

/** Returns list of pattern variable symbols for a `recv-match` pattern. */
export function xaMacRecvPvars(pat: unknown, allowAdt: unknown, stbl: unknown): unknown {
  return xaMacStrsToSyms(reverse(xaMacAvlValsStk([xaMacPatFlatVarsLoop([pat], allowAdt, stbl, null)], null)), null);
}

/** Generates gensym capture temporaries for each pattern variable. */
export function xaMacRecvGenCaps(pvars: unknown, gid: unknown, acc: unknown): unknown {
  if ((pvars === null)) {
    return cons(reverse(acc), gid);
  } else {
    const g = xaMacGensym(gid);
    return xaMacRecvGenCaps(tail(pvars), tail(g), cons(head(g), acc));
  }
}

/** Builds `__xa_setq` capture chain copying pattern variables into their capture temps. */
export function xaMacRecvCapSetqs(pvars: unknown, caps: unknown, acc: unknown): unknown {
  if ((pvars === null)) {
    return reverse(acc);
  } else {
    return xaMacRecvCapSetqs(tail(pvars), tail(caps), cons([sym("__xa_setq"), head(caps), head(pvars)], acc));
  }
}

/** Accumulates `(cap nil)` let-bindings for capture temporaries. */
export function xaMacRecvAccCapbnds(caps: unknown, acc: unknown): unknown {
  if ((caps === null)) {
    return acc;
  } else {
    return xaMacRecvAccCapbnds(tail(caps), cons([head(caps), null], acc));
  }
}

/** Zips pattern variable symbols and capture temps into `((v1 cap1) ...)` let-bindings. */
export function xaMacRecvZipBnds(pvars: unknown, caps: unknown, acc: unknown): unknown {
  if ((pvars === null)) {
    return reverse(acc);
  } else {
    return xaMacRecvZipBnds(tail(pvars), tail(caps), cons([head(pvars), head(caps)], acc));
  }
}

/** Wraps a clause body in a `let` rebinding pattern variables from their capture temporaries. */
export function xaMacRecvRebindBody(pvars: unknown, caps: unknown, bexpr: unknown): unknown {
  if ((pvars === null)) {
    return bexpr;
  } else {
    return [sym("let"), xaMacRecvZipBnds(pvars, caps, null), bexpr];
  }
}

/** Tail-recursively folds reversed dispatch entries into an `if`-chain dispatching on `armsym`. */
export function xaMacRecvBuildDispatchLoop(rdinfo: unknown, armsym: unknown, acc: unknown): unknown {
  if ((rdinfo === null)) {
    return acc;
  } else {
    const entry = head(rdinfo);
    const aidx = head(entry);
    const pvars = nth(1n, entry);
    const caps = nth(2n, entry);
    const bexpr = nth(3n, entry);
    const rbody = xaMacRecvRebindBody(pvars, caps, bexpr);
    return xaMacRecvBuildDispatchLoop(tail(rdinfo), armsym, [sym("if"), [sym("__xa_b_eq"), armsym, aidx], rbody, acc]);
  }
}

/**
 * Builds an `if`-chain dispatching on `armsym` to evaluate each clause body in tail position.
 * When `has-fb` is nil, the last arm becomes the unconditional else branch (no dead-nil residual).
 */
export function xaMacRecvBuildDispatch(dinfo: unknown, armsym: unknown, hasFb: unknown, fallback: unknown): unknown {
  if ((dinfo === null)) {
    return fallback;
  } else {
    const rd = reverse(dinfo);
    if (al_truthy(hasFb)) {
      return xaMacRecvBuildDispatchLoop(rd, armsym, fallback);
    } else {
      const lastE = head(rd);
      const lastBody = xaMacRecvRebindBody(nth(1n, lastE), nth(2n, lastE), nth(3n, lastE));
      return xaMacRecvBuildDispatchLoop(tail(rd), armsym, lastBody);
    }
  }
}

/**
 * Compiles `recv-match` arms with TCO: pattern tests capture variables and set an arm index inside the loop,
 * then clause bodies execute in tail position after the loop via dispatch on the arm index.
 */
export function xaMacRecvClausesLoop(rcls: unknown, rsyms: unknown, anyG: unknown, allowAdt: unknown, stbl: unknown, gid: unknown, acc: unknown, aidx: unknown, dacc: unknown, capbnds: unknown): unknown {
  if ((rcls === null)) {
    const mexpr = ((acc === null) ? null : ((tail(acc) === null) ? head(acc) : cons(sym("or"), acc)));
    return [mexpr, gid, reverse(dacc), reverse(capbnds)];
  } else {
    const mgsym = nth(0n, rsyms);
    const qsym = nth(1n, rsyms);
    const sksym = nth(2n, rsyms);
    const rssym = nth(3n, rsyms);
    const dnsym = nth(4n, rsyms);
    const stlsym = nth(5n, rsyms);
    const q0sym = nth(6n, rsyms);
    const q0oksym = nth(7n, rsyms);
    const fromqsym = nth(8n, rsyms);
    const cl = head(rcls);
    const hdr = head(cl);
    const pat = head(hdr);
    const hasg = nth(1n, hdr);
    const rguard0 = head(tail(cl));
    const rbody = tail(tail(cl));
    const _dup = xaMacPatDupLoop([pat], null, null, allowAdt, stbl, 1n, 0n, 0n);
    const _orok = xaMacCheckOrVarsPat(pat, allowAdt, stbl);
    const bexpr0 = xaMacMkProgn(rbody);
    const pvars = xaMacRecvPvars(pat, allowAdt, stbl);
    const gc = xaMacRecvGenCaps(pvars, gid, null);
    const caps = head(gc);
    const gid1 = tail(gc);
    const capSetqs = xaMacRecvCapSetqs(pvars, caps, null);
    const act = cons(
      sym("progn"),
      cons(
        [
          sym("if"),
          [sym("and"), [sym("__xa_b_not"), fromqsym], q0oksym],
          [sym("__xa_recv_stash_put"), q0sym],
          xaMacRecvStashExpr(qsym, sksym)
        ],
        xaAppendFast(capSetqs, [[sym("__xa_setq"), rssym, aidx], [sym("__xa_setq"), dnsym, true], true])
      )
    );
    const gw = (al_truthy(hasg) ? xaMacRecvGuardWrap(rguard0, rsyms, gid1) : cons(rguard0, gid1));
    const mr = xaMacMatchClauseOne(pat, hasg, head(gw), act, mgsym, allowAdt, stbl, tail(gw), null);
    const clExpr = (al_truthy(anyG) ? [sym("if"), stlsym, null, head(mr)] : head(mr));
    const dentry = [aidx, pvars, caps, bexpr0];
    const newCapbnds = xaMacRecvAccCapbnds(caps, capbnds);
    return xaMacRecvClausesLoop(tail(rcls), rsyms, anyG, allowAdt, stbl, tail(mr), cons(clExpr, acc), (aidx + 1n), cons(dentry, dacc), newCapbnds);
  }
}

/**
 * Emits the guarded `recv-match` mailbox drain run after each blocking pull: it invalidates the cached guard view and
 * moves up to 64 + (messages drained so far) further already-queued messages into the scan queue as envelopes, so the
 * view is rebuilt once per batch rather than once per message. Draining stops at an empty mailbox (never blocks).
 */
export function xaMacRecvDrainExprs(qsym: unknown, q0oksym: unknown, vwsym: unknown, dtsym: unknown, dasym: unknown, dcsym: unknown, dmsym: unknown, dgsym: unknown): unknown {
  return [
    [sym("__xa_setq"), vwsym, null],
    [
      sym("let"),
      [[dasym, null], [dcsym, 0n], [dmsym, true]],
      [
        sym("__xa_while"),
        dmsym,
        [
          sym("if"),
          [sym("__xa_b_fx<"), dcsym, [sym("__xa_b_fx+"), dtsym, 64n]],
          [
            sym("let"),
            [[dgsym, [sym("__xa_recv_mbox_raw"), 0n]]],
            [
              sym("if"),
              [sym("__xa_b_null"), dgsym],
              [sym("__xa_setq"), dmsym, null],
              [
                sym("progn"),
                [
                  sym("__xa_setq"),
                  dasym,
                  [sym("__xa_b_cons"), [sym("__xa_b_cons"), [sym("__xa_b_cdr"), dgsym], null], dasym]
                ],
                [sym("__xa_setq"), dcsym, [sym("__xa_b_fx+"), dcsym, 1n]]
              ]
            ]
          ],
          [sym("__xa_setq"), dmsym, null]
        ]
      ],
      [
        sym("if"),
        [sym("__xa_b_null"), dasym],
        null,
        [
          sym("progn"),
          [sym("__xa_setq"), qsym, [sym("__xa_b_reverse"), dasym]],
          [sym("__xa_setq"), q0oksym, null],
          [sym("__xa_setq"), dtsym, [sym("__xa_b_fx+"), dtsym, dcsym]]
        ]
      ]
    ]
  ];
}

/**
 * Lowers `recv-match` into an actor mailbox-scanning `__xa_while` loop with TCO: clause bodies execute in tail
 * position after the loop via arm-index dispatch, enabling self-recursive actor loops without stack overflow.
 */
export function xaMacExpandRecvMatch(rws: unknown, stbl: unknown, gid: unknown): unknown {
  const sp = xaMacRecvSplitAfter(rws, null);
  const pcls = head(sp);
  const hasafter = nth(1n, sp);
  const aspec = nth(2n, sp);
  const anyG = xaMacRecvHasGuardP(pcls);
  const allowAdt = ((!(xaMacAdtDetectRecv(pcls, stbl) === null)) ? true : xaMacHasAnyAdtRecv(pcls, stbl));
  const g0 = xaMacGensym(gid);
  const dlsym = head(g0);
  const g1 = xaMacGensym(tail(g0));
  const q0sym = head(g1);
  const g2 = xaMacGensym(tail(g1));
  const qsym = head(g2);
  const g3 = xaMacGensym(tail(g2));
  const q0oksym = head(g3);
  const g4 = xaMacGensym(tail(g3));
  const fromqsym = head(g4);
  const g5 = xaMacGensym(tail(g4));
  const sksym = head(g5);
  const g6 = xaMacGensym(tail(g5));
  const rssym = head(g6);
  const g7 = xaMacGensym(tail(g6));
  const dnsym = head(g7);
  const g8 = xaMacGensym(tail(g7));
  const hvsym = head(g8);
  const g9 = xaMacGensym(tail(g8));
  const mgsym = head(g9);
  const g10 = xaMacGensym(tail(g9));
  const gotsym = head(g10);
  const g11 = xaMacGensym(tail(g10));
  const stlsym = head(g11);
  const g12 = xaMacGensym(tail(g11));
  const mesym = head(g12);
  const g13 = (al_truthy(anyG) ? xaMacGensym(tail(g12)) : g12);
  const vwsym = (al_truthy(anyG) ? head(g13) : null);
  const rsyms = [mgsym, qsym, sksym, rssym, dnsym, stlsym, q0sym, q0oksym, fromqsym, mesym, vwsym];
  const cr = xaMacRecvClausesLoop(reverse(pcls), rsyms, anyG, allowAdt, stbl, tail(g13), null, 1n, null, null);
  const matchExpr = head(cr);
  const gd0 = (al_truthy(anyG) ? xaMacGensym(nth(1n, cr)) : null);
  const dtsym = (al_truthy(anyG) ? head(gd0) : null);
  const gd1 = (al_truthy(anyG) ? xaMacGensym(tail(gd0)) : null);
  const dasym = (al_truthy(anyG) ? head(gd1) : null);
  const gd2 = (al_truthy(anyG) ? xaMacGensym(tail(gd1)) : null);
  const dcsym = (al_truthy(anyG) ? head(gd2) : null);
  const gd3 = (al_truthy(anyG) ? xaMacGensym(tail(gd2)) : null);
  const dmsym = (al_truthy(anyG) ? head(gd3) : null);
  const gd4 = (al_truthy(anyG) ? xaMacGensym(tail(gd3)) : null);
  const dgsym = (al_truthy(anyG) ? head(gd4) : null);
  const gidF = (al_truthy(anyG) ? tail(gd4) : nth(1n, cr));
  const dispatchInfo = nth(2n, cr);
  const captureBnds = nth(3n, cr);
  const ams = (al_truthy(hasafter) ? head(aspec) : null);
  const abody = (al_truthy(hasafter) ? xaMacMkProgn(tail(aspec)) : null);
  const afterFallback = (al_truthy(hasafter) ? abody : null);
  const dispatch = xaMacRecvBuildDispatch(dispatchInfo, rssym, hasafter, afterFallback);
  const toAct = [
    sym("progn"),
    [
      sym("__xa_recv_stash_put"),
      [
        sym("if"),
        q0oksym,
        q0sym,
        [sym("if"), [sym("__xa_b_null"), sksym], null, [sym("__xa_b_reverse"), sksym]]
      ]
    ],
    [sym("__xa_setq"), rssym, 0n],
    [sym("__xa_setq"), hvsym, null],
    [sym("__xa_setq"), dnsym, true]
  ];
  const popOrWait = [
    sym("if"),
    [sym("__xa_b_pairp"), qsym],
    [
      sym("progn"),
      [sym("__xa_setq"), mesym, [sym("__xa_b_car"), qsym]],
      [sym("__xa_setq"), mgsym, [sym("__xa_b_car"), mesym]],
      [sym("__xa_setq"), qsym, [sym("__xa_b_cdr"), qsym]],
      [sym("__xa_setq"), fromqsym, true],
      [sym("__xa_setq"), stlsym, null],
      [sym("__xa_setq"), hvsym, true]
    ],
    [
      sym("let"),
      [[gotsym, [sym("__xa_recv_mbox_raw"), dlsym]]],
      [
        sym("if"),
        [sym("__xa_b_null"), gotsym],
        toAct,
        xaAppendFast(
          [
            sym("progn"),
            [sym("__xa_setq"), mgsym, [sym("__xa_b_cdr"), gotsym]],
            [sym("__xa_setq"), mesym, null],
            [sym("__xa_setq"), fromqsym, null],
            [sym("__xa_setq"), stlsym, null],
            [sym("__xa_setq"), hvsym, true]
          ],
          (
            al_truthy(anyG)
              ? xaMacRecvDrainExprs(qsym, q0oksym, vwsym, dtsym, dasym, dcsym, dmsym, dgsym)
              : null
          )
        )
      ]
    ]
  ];
  const skipAct = [
    sym("progn"),
    [sym("if"), fromqsym, null, [sym("__xa_setq"), q0oksym, null]],
    [
      sym("__xa_setq"),
      sksym,
      [sym("__xa_b_cons"), [sym("if"), mesym, mesym, [sym("__xa_b_cons"), mgsym, null]], sksym]
    ]
  ];
  const disp = (
    (matchExpr === null)
      ? skipAct
      : [sym("if"), matchExpr, null, (al_truthy(anyG) ? [sym("if"), stlsym, null, skipAct] : skipAct)]
  );
  const wloop = [
    sym("__xa_while"),
    [sym("__xa_b_not"), dnsym],
    [sym("progn"), popOrWait, [sym("if"), hvsym, disp, null]]
  ];
  const form = [
    sym("let"),
    [[dlsym, [sym("__xa_recv_deadline"), ams]], [q0sym, [sym("__xa_recv_stash_take")]]],
    [
      sym("let"),
      xaAppendFast(
        [
          [qsym, q0sym],
          [q0oksym, true],
          [fromqsym, null],
          [sksym, null],
          [dnsym, null],
          [rssym, null],
          [hvsym, null],
          [mgsym, null],
          [mesym, null],
          [stlsym, null]
        ],
        xaAppendFast((al_truthy(anyG) ? [[vwsym, q0sym], [dtsym, 0n]] : null), captureBnds)
      ),
      wloop,
      dispatch
    ]
  ];
  const _chk = xaMacSbxChk(form, stbl);
  return cons(form, gidF);
}

/** Validates `par-let` binding list shapes and any typed/`!T` binder annotations before thunk generation. */
export function xaMacParValidateBnds(bnds: unknown, stbl: unknown): unknown {
  if ((bnds === null)) {
    return true;
  } else {
    const b = head(bnds);
    if (((pairp(b) === null) ||
      (xaProperListP(b) === null) ||
      (pairp(tail(b)) === null) ||
      (!(tail(tail(b)) === null)))) {
      throw new Error("par-let: expected bindings and body");
    } else {
      const lhs = head(b);
      if (symbolp(lhs)) {
        return xaMacParValidateBnds(tail(bnds), stbl);
      } else if (pairp(lhs)) {
        const _chk = xaMacRwBndUniqueIn(b, stbl);
        return xaMacParValidateBnds(tail(bnds), stbl);
      } else {
        throw new Error("par-let: expected bindings and body");
      }
    }
  }
}

/** Wraps each `par-let` initializer in a zero-arg lambda thunk (preserving `__xa_uniq` wrappers) for `__xa_par_run`. */
export function xaMacParBuildThunks(lhss: unknown, vals: unknown, stbl: unknown, acc: unknown): unknown {
  if ((lhss === null)) {
    return reverse(acc);
  } else {
    const lhs = head(lhss);
    const val0 = head(vals);
    const tinfo = xaMacRwBndTypeIn([lhs, null], stbl);
    const tbody = ((tinfo === null) ? val0 : [sym("__xa_uniq"), head(tinfo), val0, [sym("quote"), tail(tinfo)]]);
    return xaMacParBuildThunks(tail(lhss), tail(vals), stbl, cons([sym("lambda"), null, tbody], acc));
  }
}

/** Builds `let` bindings extracting each `par-let` result via `__xa_par_ref` and re-applying `__xa_uniq` tags. */
export function xaMacParBuildExtracts(lhss: unknown, gsym: unknown, idx: unknown, stbl: unknown, acc: unknown): unknown {
  if ((lhss === null)) {
    return reverse(acc);
  } else {
    const lhs = head(lhss);
    const rawrhs = [sym("__xa_par_ref"), gsym, idx];
    const tinfo = xaMacRwBndTypeIn([lhs, null], stbl);
    const bvar = xaMacBndVar([lhs, null]);
    const vrhs = (
      (tinfo === null)
        ? rawrhs
        : [sym("__xa_uniq"), head(tinfo), rawrhs, [sym("quote"), tail(tinfo)]]
    );
    return xaMacParBuildExtracts(tail(lhss), gsym, (idx + 1n), stbl, cons([bvar, vrhs], acc));
  }
}

/** Explicit-stack macro rewriter lowering `par-let` into parallel thunk execution via `__xa_par_run`. */
export function xaMacRwParLet(args: unknown, kstk: unknown, stbl: unknown, gid: unknown): unknown {
  if (((pairp(args) === null) ||
    (xaProperListP(args) === null) ||
    (pairp(tail(args)) === null) ||
    (xaProperListP(head(args)) === null))) {
    throw new Error("par-let: expected bindings and body");
  } else {
    const bnds = head(args);
    const body = tail(args);
    const _ok = xaMacParValidateBnds(bnds, stbl);
    if ((bnds === null)) {
      return xaMacRwList(body, cons([12n, null, null], kstk), stbl, gid);
    } else {
      const b0 = head(bnds);
      return xaMacRwEval(nth(1n, b0), cons([11n, null, tail(bnds), [head(b0)], body], kstk), stbl, gid);
    }
  }
}

/** Explicit-stack macro rewriter validating 1-arg `(future e)` and lowering it to `(__xa_future (lambda () e))`. */
export function xaMacRwFuture(args: unknown, kstk: unknown, stbl: unknown, gid: unknown): unknown {
  if (((pairp(args) === null) || (xaProperListP(args) === null) || (!(tail(args) === null)))) {
    throw new Error("future expects 1 argument");
  } else {
    return xaMacRwEval(head(args), cons([10n], kstk), stbl, gid);
  }
}

/** Rejects special forms and macro/definition heads as `->>` pipeline steps (preserving One Reader parity). */
export function xaMacThreadBadHeadP(hn: unknown): unknown {
  return xaStrIn(
    hn,
    "quote",
    "__xa_vec_lit",
    "if",
    "cond",
    "case",
    "match",
    "recv-match",
    "let",
    "let*",
    "par-let",
    "mv-let",
    "bind",
    "lambda",
    "progn",
    "and",
    "or",
    "def",
    "defun",
    "def-",
    "defun-local",
    "struct",
    "defstruct",
    "data",
    "module",
    "import",
    "export",
    "setq",
    "defvar",
    "while",
    "with-arena",
    "catch-return",
    "return-val",
    "values",
    "future",
    "map",
    "->>",
    "quasiquote",
    "unquote",
    "unquote-splicing",
    "defmacro",
    "if-some",
    "when-some",
    "if-match",
    "when-match",
    "pack-dyn",
    "newtype"
  );
}

/** Validates every `->>` pipeline step is a callable symbol or proper list with a non-special-form head. */
export function xaChkShapeThreadSteps(steps: unknown): unknown {
  if ((steps === null)) {
    return true;
  } else {
    const st = head(steps);
    if (symbolp(st)) {
      if (((st === null) || al_truthy(xaMacThreadBadHeadP(stringDowncase(al_str(st)))))) {
        throw new Error(("Invalid ->> step: " + formatSexp(st)));
      } else {
        return xaChkShapeThreadSteps(tail(steps));
      }
    } else if ((pairp(st) && (xaChkPlen(st, 0n) > 0n))) {
      const shd = head(st);
      if ((pairp(shd) || (symbolp(shd) && (xaMacThreadBadHeadP(stringDowncase(al_str(shd))) === null)))) {
        return xaChkShapeThreadSteps(tail(steps));
      } else {
        throw new Error(("Invalid ->> step: " + formatSexp(st)));
      }
    } else {
      throw new Error(("Invalid ->> step: " + formatSexp(st)));
    }
  }
}

/** Appends the threaded temp after the shape pass has validated every pipeline step. */
export function xaMacThreadApply(step: unknown, tsym: unknown): unknown {
  if (symbolp(step)) {
    return [step, tsym];
  } else {
    return xaAppendFast(step, [tsym]);
  }
}

/** Builds the `let*` chain threading a single hygienic `__th_` variable left-to-right through `->>` steps. */
export function xaMacThreadBuild(steps: unknown, tsym: unknown, acc: unknown): unknown {
  if ((tail(steps) === null)) {
    return [sym("let*"), reverse(acc), xaMacThreadApply(head(steps), tsym)];
  } else {
    return xaMacThreadBuild(tail(steps), tsym, cons([tsym, xaMacThreadApply(head(steps), tsym)], acc));
  }
}

/** Expands `->>` thread-last pipelines with sandbox size checks and recursively expands the result. */
export function xaMacRwThread(args: unknown, kstk: unknown, stbl: unknown, gid: unknown): unknown {
  if (((pairp(args) === null) || (xaProperListP(args) === null))) {
    throw new Error("Syntax error: ->> requires at least 1 argument");
  } else {
    const _chk = xaChkShapeThreadSteps(tail(args));
    if ((tail(args) === null)) {
      return xaMacRwEval(head(args), kstk, stbl, gid);
    } else {
      const gs = xaMacGensymPfx("__th_", gid);
      const tsym = head(gs);
      const gid1 = tail(gs);
      const form = xaMacThreadBuild(tail(args), tsym, [[tsym, head(args)]]);
      const _sbx = xaMacSbxChk(form, stbl);
      return xaMacRwEval(form, kstk, stbl, gid1);
    }
  }
}

/**
 * Continuation helper for `case` (`pat-p` nil) and `match`/`recv-match` (`pat-p` t) clauses; when a pattern
 * binds `map`, shadows `map` for that clause's guard and body while restoring the outer `stbl` before the next clause.
 */
export function xaMacRwClausesMode(cls: unknown, patP: unknown, kstk: unknown, stbl: unknown, gid: unknown): unknown {
  if ((cls === null)) {
    return xaMacRwCont(null, kstk, stbl, gid);
  } else {
    const cl0 = head(cls);
    const k1 = cons([4n, null, tail(cls), head(cl0), patP], kstk);
    const sc = xaMacWithMapShad((al_truthy(patP) ? xaMacPatBindsMapP(head(cl0)) : null), stbl, k1);
    return xaMacRwList(tail(cl0), tail(sc), head(sc), gid);
  }
}

