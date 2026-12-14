// [Alien pure view (ts) | 94 fns, 0 structs | 0 effectful]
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

/**
 * True for the length index of a length-indexed `(vec E N)`: an integer literal, a length variable symbol, or a
 * compound linear length expression headed by `+`, `-` or `*`.
 */
export function xaRefLenIdxP(x: unknown): unknown {
  return (
    (numberp(x) && (!f64p(x)))
      ? true
      : (
        (symbolp(x) && (!(x === null)))
          ? true
          : (
            pairp(x)
              ? (
                al_truthy(xaAsmProperListP(x))
                  ? (
                    symbolp(head(x))
                      ? ((!(head(x) === null)) ? xaStrIn(al_str(head(x)), "+", "-", "*") : null)
                      : null
                  )
                  : null
              )
              : null
          )
      )
  );
}

/**
 * Splits a container annotation whose element types may carry refinements into `(kind key-type elem-type)`:
 * `(list E)`, `(vec E)`, `(vec E N)`, `(&vec E)`, `(&vec E N)`, `(pvec E)` give a nil key type and `(map K V)` /
 * `(&map K V)` give both; a unique `(!vec E)` / `(!vec E N)` / `(!map K V)` reports kind `"uniq"`. Nil for every
 * other type, including a head the unit declares itself.
 */
export function xaRefCtrParts(rawt: unknown, tnames: unknown): unknown {
  if ((pairp(rawt) &&
    al_truthy(xaAsmProperListP(rawt)) &&
    symbolp(head(rawt)) &&
    (!(head(rawt) === null)))) {
    const h = xaRefLow(head(rawt));
    const n = xaListLen(rawt);
    if ((!(xaSbHasP(h, tnames) === null))) {
      return null;
    } else if ((al_equal(n, 2n) && al_truthy(xaStrIn(h, "list", "vec", "pvec")))) {
      return [h, null, nth(1n, rawt)];
    } else if ((al_equal(n, 2n) && al_truthy(xaStrIn(h, "vector", "&vec")))) {
      return ["vec", null, nth(1n, rawt)];
    } else if ((al_equal(n, 3n) &&
      al_truthy(xaStrIn(h, "vec", "vector", "&vec")) &&
      al_truthy(xaRefLenIdxP(nth(2n, rawt))))) {
      return ["vec", null, nth(1n, rawt)];
    } else if ((al_equal(n, 3n) && al_truthy(xaStrIn(h, "map", "&map")))) {
      return ["map", nth(1n, rawt), nth(2n, rawt)];
    } else if ((al_equal(n, 2n) && al_equal(h, "!vec"))) {
      return ["uniq", null, nth(1n, rawt)];
    } else if ((al_equal(n, 3n) && al_equal(h, "!vec") && al_truthy(xaRefLenIdxP(nth(2n, rawt))))) {
      return ["uniq", null, nth(1n, rawt)];
    } else if ((al_equal(n, 3n) && al_equal(h, "!map"))) {
      return ["uniq", nth(1n, rawt), nth(2n, rawt)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * True for an alias target the container-alias table follows: a non-borrow container form (whose head the unit does
 * not redeclare), a nullable `(? T)`, or another alias name (`(type MorePorts Ports)`).
 */
export function xaRefTaliasTargetP(tgt: unknown, tnames: unknown): unknown {
  return (
    (xaBorTypeP(tgt) === null)
      ? (
        (!(xaRefCtrParts(tgt, tnames) === null))
          ? true
          : (
            (symbolp(tgt) && (!(tgt === null)) && (!(al_eq(tgt, true))))
              ? true
              : (
                pairp(tgt)
                  ? (
                    al_truthy(xaAsmProperListP(tgt))
                      ? (al_equal(xaListLen(tgt), 2n) ? xaRecSymIsP(head(tgt), "?") : null)
                      : null
                  )
                  : null
              )
          )
      )
      : null
  );
}

/** Container-alias table entry of a 0-arity `(type Name T)` whose target `xa-ref-talias-target-p` accepts. */
export function xaRefCtrAliasEntry(f: unknown, tnames: unknown, acc: unknown): unknown {
  if ((pairp(f) &&
    symbolp(head(f)) &&
    al_equal(xaRefLow(head(f)), "type") &&
    al_truthy(xaAsmProperListP(f)) &&
    al_equal(xaListLen(f), 3n) &&
    symbolp(nth(1n, f)) &&
    (!(nth(1n, f) === null)) &&
    al_truthy(xaRefTaliasTargetP(nth(2n, f), tnames)))) {
    return xaAvlPut(xaRefLow(nth(1n, f)), nth(2n, f), acc);
  } else {
    return acc;
  }
}

/**
 * Collects the unit's container-valued aliases (`(type Ports (vec Port))`) so a parameter typed by the alias
 * name carries the element refinement of its target.
 */
export function xaRefCollectCtrAliases(forms: unknown, tnames: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    return xaRefCollectCtrAliases(tail(forms), tnames, xaRefCtrAliasEntry(head(forms), tnames, acc));
  }
}

/**
 * True when expanding the container alias named `nm` (a key of `ctab`) never re-enters an alias on its own expansion
 * path, so the element-predicate recursion through `xa-ref-type-pred` and `xa-ref-ctr-alias-pred` is finite. The walk
 * reads the types that recursion reads (`xa-ref-ctr-acyc-type`), never a predicate, which is code: a binder `p` of
 * `(type P (vec (i64 p (> p 0))))` names no alias.
 */
export function xaRefCtrAcyclicP(nm: unknown, ctab: unknown, ratab: unknown, tnames: unknown): unknown {
  return xaRefCtrAcycWalk([cons(0n, stringToSymbol(nm))], ctab, ratab, tnames, null, 0n);
}

/**
 * Depth-first worker of `xa-ref-ctr-acyclic-p` over `(tag . x)` items: tag 0 enters type `x`, tag 1 leaves alias `x`.
 * `st` maps each alias on the current path to 1 and each finished one to 2, so an alias two paths share (`X` of
 * `(type A (map X X))`) is walked once and is no cycle. The starting name used to be a string the walk never matched,
 * so nothing was ever pruned and `(type A (map str A))` overflowed the compiler's stack. Past its node budget the walk
 * fails closed instead of dropping the alias's element checks.
 */
export function xaRefCtrAcycWalk(stk: unknown, ctab: unknown, ratab: unknown, tnames: unknown, st: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else if ((n > 65536n)) {
    throw new Error("Type error: container type alias expansion too large to check for cycles");
  } else if (al_equal(head(head(stk)), 1n)) {
    return xaRefCtrAcycWalk(tail(stk), ctab, ratab, tnames, xaAvlPut(tail(head(stk)), 2n, st), (n + 1n));
  } else {
    return xaRefCtrAcycType(head(xaRefUnwrapOpt(tail(head(stk)), 0n)), tail(stk), ctab, ratab, tnames, st, (n + 1n));
  }
}

/**
 * One tag-0 item of `xa-ref-ctr-acyc-walk`, its `(? ...)` wrappers peeled: a container alias name, or a record alias
 * name (`xa-rec-refine-target`), is entered unless it is on the path (a cycle) or finished, and any other type pushes
 * the types inside it (`xa-ref-type-kids`).
 */
export function xaRefCtrAcycType(u: unknown, rem: unknown, ctab: unknown, ratab: unknown, tnames: unknown, st: unknown, n: unknown): unknown {
  const nm = ((symbolp(u) && (!(u === null))) ? xaRefLow(u) : "");
  const tgt = (al_equal(nm, "") ? null : ((!(xaSbGetVal(nm, ctab) === null)) ? xaSbGetVal(nm, ctab) : xaRecRefineTarget(u, ratab)));
  const s = ((tgt === null) ? null : xaSbGetVal(nm, st));
  if (al_equal(s, 1n)) {
    return null;
  } else if (al_equal(s, 2n)) {
    return xaRefCtrAcycWalk(rem, ctab, ratab, tnames, st, n);
  } else if ((!(tgt === null))) {
    return xaRefCtrAcycWalk(cons(cons(0n, tgt), cons(cons(1n, nm), rem)), ctab, ratab, tnames, xaAvlPut(nm, 1n, st), n);
  } else {
    return xaRefCtrAcycWalk(xaRefCtrAcycPush(xaRefTypeKids(u, tnames), rem), ctab, ratab, tnames, st, n);
  }
}

/** Pushes each type of `ts` onto the worklist of `xa-ref-ctr-acyc-walk` as a tag-0 item. */
export function xaRefCtrAcycPush(ts: unknown, stk: unknown): unknown {
  if ((ts === null)) {
    return stk;
  } else {
    return xaRefCtrAcycPush(tail(ts), cons(cons(0n, head(ts)), stk));
  }
}

/**
 * Keeps only the container aliases whose expansion is acyclic (`xa-ref-ctr-acyclic-p`); a cyclic one is left for the
 * type-alias expander to reject with its own diagnostic.
 */
export function xaRefCtrPrune(names: unknown, ctab: unknown, ratab: unknown, tnames: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaRefCtrPrune(tail(names), ctab, ratab, tnames, (
      al_truthy(xaRefCtrAcyclicP(head(names), ctab, ratab, tnames))
        ? xaAvlPut(head(names), xaSbGetVal(head(names), ctab), acc)
        : acc
    ));
  }
}

/**
 * The types directly inside a type the refinement checks read through, its `(? ...)` wrappers already peeled: the
 * field types of an inline record (`xa-ref-rec-leaves`) or the key and element types of a container
 * (`xa-ref-ctr-elems`); nil for any other type.
 */
export function xaRefTypeKids(u: unknown, tnames: unknown): unknown {
  if (al_truthy(xaRecTypeP(u))) {
    return xaRefRecLeaves([u], null);
  } else {
    return xaRefCtrElems(u, tnames);
  }
}

/**
 * The leaf types of a worklist of types read through `(? ...)` wrappers, inline record field types and container key
 * and element types (`xa-ref-type-kids`): the positions whose refinement specs a record or element check runs.
 */
export function xaRefSpecLeaves(stk: unknown, tnames: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const u = head(xaRefUnwrapOpt(head(stk), 0n));
    const ks = xaRefTypeKids(u, tnames);
    if ((ks === null)) {
      return xaRefSpecLeaves(tail(stk), tnames, cons(u, acc));
    } else {
      return xaRefSpecLeaves(xaAppendFast(ks, tail(stk)), tnames, acc);
    }
  }
}

/**
 * Element variable of the generated element-check `lambda`; each nesting level rebinds the same reserved name,
 * and the reserved `__xa_` namespace keeps user code from capturing it.
 */
export function xaRefElVar(): unknown {
  return sym("__xa_re");
}

/**
 * `(lambda ((__xa_re any)) pred)` checking one element against `etype`, or nil when the element type is
 * unrefined. The binder is typed `any` (the container's own guard already checks element kinds), so
 * `--strict-types` accepts the lambda and no alias inside a generated predicate needs expanding.
 */
export function xaRefElLam(etype: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown): unknown {
  if ((etype === null)) {
    return null;
  } else {
    const r = xaRefTypePred(etype, xaRefElVar(), rtab, tnames, tpset, ctx);
    if ((r === null)) {
      return null;
    } else {
      return [sym("lambda"), [[xaRefElVar(), sym("any")]], tail(r)];
    }
  }
}

/**
 * Rejects an element refinement inside a unique `!vec` / `!map`: the generated all-elements check would read a
 * linear value outside its single owner, so it fails closed rather than dropping the predicate.
 */
export function xaRefCtrUniqChk(lk: unknown, lv: unknown, ctx: unknown): unknown {
  if (((lk === null) && (lv === null))) {
    return true;
  } else {
    throw new Error(("Type error: refined element type in a unique container is not supported in " + (ctx + "; use (vec T) / (map K V)")));
  }
}

/**
 * All-elements predicate over `to` of a container split by `xa-ref-ctr-parts`: a call of the shadow-proof,
 * tail-recursive `__xa_ref_all_<kind>` loop the desugaring appends to the unit, or nil when no element (or map
 * key) type is refined.
 */
export function xaRefCtrPred(parts: unknown, to: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown): unknown {
  const kind = nth(0n, parts);
  const lk = xaRefElLam(nth(1n, parts), rtab, tnames, tpset, ctx);
  const lv = xaRefElLam(nth(2n, parts), rtab, tnames, tpset, ctx);
  if (al_equal(kind, "uniq")) {
    const _u = xaRefCtrUniqChk(lk, lv, ctx);
    return null;
  } else if (((lk === null) && (lv === null))) {
    return null;
  } else if (al_equal(kind, "list")) {
    return [sym("__xa_ref_all_list"), to, lv];
  } else if (al_equal(kind, "vec")) {
    return [sym("__xa_ref_all_vec"), to, lv, 0n, [sym("__xa_b_len"), to]];
  } else if (al_equal(kind, "pvec")) {
    return [sym("__xa_ref_all_pvec"), to, lv];
  } else {
    return [sym("__xa_ref_all_map"), to, [sym("__xa_b_map-keys"), to], lk, lv];
  }
}

/**
 * `(base . pred)` of a container annotation with a refined element type, the base keeping its spelling with inline
 * element refinements stripped (`xa-rec-strip-ref`); nil when nothing inside is refined.
 */
export function xaRefCtrTypePred(rawt: unknown, to: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown): unknown {
  const parts = xaRefCtrParts(rawt, tnames);
  if ((parts === null)) {
    return null;
  } else {
    const p = xaRefCtrPred(parts, to, rtab, tnames, tpset, ctx);
    if ((p === null)) {
      return null;
    } else {
      return cons(xaRecStripRef(rawt, tnames, tpset), p);
    }
  }
}

/**
 * `(Name . pred)` for an alias name of the container-alias table (`Ports` from `(type Ports (vec Port))`, a chained
 * `(type MorePorts Ports)`, a nullable `(type OptPorts (? (vec Port)))`), or nil. The table is pruned acyclic, so
 * the recursion through `xa-ref-type-pred` is finite.
 */
export function xaRefCtrAliasPred(rawt: unknown, to: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown): unknown {
  const tgt = xaSbGetVal(xaRefLow(rawt), xaSbGetVal(" ?ctralias", rtab));
  if ((tgt === null)) {
    return null;
  } else {
    const r = xaRefTypePred(tgt, to, rtab, tnames, tpset, ctx);
    if ((r === null)) {
      return null;
    } else {
      return cons(rawt, tail(r));
    }
  }
}

/**
 * Final non-alias target of a container-alias chain from `t0` (following alias names and peeling `(? ...)`),
 * bounded by 32 hops; `t0` itself when it is no alias.
 */
export function xaRefCtabFinal(t0: unknown, rtab: unknown, n: unknown): unknown {
  const t1 = head(xaRefUnwrapOpt(t0, 0n));
  if ((symbolp(t1) && (!(t1 === null)) && (n < 32n))) {
    const tgt = xaSbGetVal(xaRefLow(t1), xaSbGetVal(" ?ctralias", rtab));
    if ((tgt === null)) {
      return t1;
    } else {
      return xaRefCtabFinal(tgt, rtab, (n + 1n));
    }
  } else {
    return t1;
  }
}

/**
 * Strips inline element refinements out of a container annotation (`(vec (i64 p (> p 0)))` -> `(vec i64)`) at
 * any depth, through `xa-rec-strip-ref` so records nested in elements and containers nested in record fields agree.
 */
export function xaRefCtrStrip(rawt: unknown, tnames: unknown, tpset: unknown): unknown {
  return cons(head(rawt), xaRefCtrStripItems(tail(rawt), tnames, tpset, null));
}

/** Strips each type argument of a container annotation. */
export function xaRefCtrStripItems(xs: unknown, tnames: unknown, tpset: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else {
    return xaRefCtrStripItems(tail(xs), tnames, tpset, cons(xaRecStripRef(head(xs), tnames, tpset), acc));
  }
}

/**
 * True when a type nests a list of 3+ items inside a container element position (also under `(? ...)` and
 * record fields), the shallow signal that an inline element refinement may be present.
 */
export function xaRefCtrScanP(typ: unknown): unknown {
  return xaRefCtrScanLoop([cons(typ, null)], 0n);
}

/** Worklist worker of `xa-ref-ctr-scan-p`; each item is `(type . inside-element-p)`. */
export function xaRefCtrScanLoop(stk: unknown, n: unknown): unknown {
  if (((stk === null) || (n > 4096n))) {
    return null;
  } else {
    const x = head(head(stk));
    const inel = tail(head(stk));
    const rem = tail(stk);
    const parts = xaRefCtrParts(x, null);
    if ((!(parts === null))) {
      return xaRefCtrScanLoop(cons(cons(nth(2n, parts), true), cons(cons(nth(1n, parts), true), rem)), (n + 1n));
    } else if (((pairp(x) ? xaAsmProperListP(x) : null) === null)) {
      return xaRefCtrScanLoop(rem, (n + 1n));
    } else if ((al_equal(xaListLen(x), 2n) && al_truthy(xaRecSymIsP(head(x), "?")))) {
      return xaRefCtrScanLoop(cons(cons(nth(1n, x), inel), rem), (n + 1n));
    } else if (al_truthy(xaRecTypeP(x))) {
      return xaRefCtrScanLoop(xaRefCtrScanRec(tail(x), rem), (n + 1n));
    } else if ((al_truthy(inel) && al_truthy(xaRefSpecMaybeP(x)))) {
      return true;
    } else {
      return xaRefCtrScanLoop(rem, (n + 1n));
    }
  }
}

/** Pushes the field types of a record's items onto the container scan worklist (not as element positions). */
export function xaRefCtrScanRec(items: unknown, stk: unknown): unknown {
  if ((pairp(items) === null)) {
    return stk;
  } else if ((pairp(head(items)) &&
    al_truthy(xaAsmProperListP(head(items))) &&
    (xaListLen(head(items)) >= 2n))) {
    return xaRefCtrScanRec(tail(items), cons(cons(head(reverse(head(items))), null), stk));
  } else {
    return xaRefCtrScanRec(tail(items), stk);
  }
}

/**
 * Collects, as a lookup set, every generated `__xa_ref_all_<kind>` loop name the worklist `stk` of rewritten forms
 * mentions outside quoted data.
 */
export function xaRefCtrUsed(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if (pairp(head(stk))) {
    const x = head(stk);
    if ((symbolp(head(x)) && al_truthy(xaStrIn(xaRefLow(head(x)), "quote", "quasiquote")))) {
      return xaRefCtrUsed(tail(stk), acc);
    } else {
      return xaRefCtrUsed(cons(head(x), cons(tail(x), tail(stk))), acc);
    }
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    al_truthy(xaRefPrefixP(al_str(head(stk)), "__xa_ref_all_")))) {
    return xaRefCtrUsed(tail(stk), xaAvlPut(al_str(head(stk)), true, acc));
  } else {
    return xaRefCtrUsed(tail(stk), acc);
  }
}

/**
 * Generated all-elements loop of one container kind: tail recursive, element reads through the shadow-proof
 * `__xa_b_` builtins (a `pvec` through the private stdlib readers `xa-pvec-len` / `xa-pvec-ref`, which no user
 * definition may replace, read inside the top-level helper so no local binding can shadow them either), and a map
 * checks each key and value test that is present.
 */
export function xaRefCtrHelper(nm: unknown): unknown {
  if (al_equal(nm, "__xa_ref_all_list")) {
    return [
      sym("def-"),
      sym("__xa_ref_all_list"),
      [sym("xs"), sym("f")],
      [
        sym("if"),
        [sym("__xa_b_pairp"), sym("xs")],
        [
          sym("if"),
          [sym("__xa_b_funcall"), sym("f"), [sym("__xa_b_car"), sym("xs")]],
          [sym("__xa_ref_all_list"), [sym("__xa_b_cdr"), sym("xs")], sym("f")],
          null
        ],
        true
      ]
    ];
  } else if (al_equal(nm, "__xa_ref_all_vec")) {
    return [
      sym("def-"),
      sym("__xa_ref_all_vec"),
      [[sym("v"), stringToSymbol("&vec")], sym("f"), sym("i"), sym("n")],
      [
        sym("if"),
        [sym("__xa_b_fx<"), sym("i"), sym("n")],
        [
          sym("if"),
          [sym("__xa_b_funcall"), sym("f"), [sym("__xa_b_at"), sym("v"), sym("i")]],
          [sym("__xa_ref_all_vec"), sym("v"), sym("f"), [sym("__xa_b_fx+"), sym("i"), 1n], sym("n")],
          null
        ],
        true
      ]
    ];
  } else if (al_equal(nm, "__xa_ref_all_pvec")) {
    return [
      sym("def-"),
      sym("__xa_ref_all_pvec"),
      [sym("v"), sym("f")],
      [sym("__xa_ref_all_pvec_l"), sym("v"), sym("f"), 0n, [sym("xa-pvec-len"), sym("v")]]
    ];
  } else if (al_equal(nm, "__xa_ref_all_pvec_l")) {
    return [
      sym("def-"),
      sym("__xa_ref_all_pvec_l"),
      [sym("v"), sym("f"), sym("i"), sym("n")],
      [
        sym("if"),
        [sym("__xa_b_fx<"), sym("i"), sym("n")],
        [
          sym("if"),
          [sym("__xa_b_funcall"), sym("f"), [sym("xa-pvec-ref"), sym("v"), sym("i")]],
          [sym("__xa_ref_all_pvec_l"), sym("v"), sym("f"), [sym("__xa_b_fx+"), sym("i"), 1n], sym("n")],
          null
        ],
        true
      ]
    ];
  } else {
    return [
      sym("def-"),
      sym("__xa_ref_all_map"),
      [[sym("m"), stringToSymbol("&map")], sym("ks"), sym("kf"), sym("vf")],
      [
        sym("if"),
        [sym("__xa_b_pairp"), sym("ks")],
        [
          sym("if"),
          [
            sym("if"),
            [sym("__xa_b_null"), sym("kf")],
            true,
            [sym("__xa_b_funcall"), sym("kf"), [sym("__xa_b_car"), sym("ks")]]
          ],
          [
            sym("if"),
            [
              sym("if"),
              [sym("__xa_b_null"), sym("vf")],
              true,
              [
                sym("__xa_b_funcall"),
                sym("vf"),
                [sym("__xa_b_map-get"), sym("m"), [sym("__xa_b_car"), sym("ks")]]
              ]
            ],
            [sym("__xa_ref_all_map"), sym("m"), [sym("__xa_b_cdr"), sym("ks")], sym("kf"), sym("vf")],
            null
          ],
          null
        ],
        true
      ]
    ];
  }
}

/** True when the unit already defines `nm` at top level (a second desugaring run over its own output). */
export function xaRefDefinesP(forms: unknown, nm: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) &&
    pairp(tail(head(forms))) &&
    symbolp(nth(1n, head(forms))) &&
    al_equal(al_str(nth(1n, head(forms))), nm))) {
    return true;
  } else {
    return xaRefDefinesP(tail(forms), nm);
  }
}

/** Appends the generated loop of every container kind the rewritten unit references and does not define yet. */
export function xaRefCtrAddHelpers(forms: unknown): unknown {
  const used = xaRefCtrUsed(forms, null);
  if ((used === null)) {
    return forms;
  } else {
    return xaAppendFast(
      forms,
      xaRefCtrHelpersFor([
        "__xa_ref_all_list",
        "__xa_ref_all_vec",
        "__xa_ref_all_pvec",
        "__xa_ref_all_pvec_l",
        "__xa_ref_all_map"
      ], used, forms, null)
    );
  }
}

/** Helper definitions for the used, not yet defined loop names of `nms`. */
export function xaRefCtrHelpersFor(nms: unknown, used: unknown, forms: unknown, acc: unknown): unknown {
  if ((nms === null)) {
    return reverse(acc);
  } else if ((((!(xaSbHasP(head(nms), used) === null)) ||
      (al_equal(head(nms), "__xa_ref_all_pvec_l") &&
        (!(xaSbHasP("__xa_ref_all_pvec", used) === null)))) &&
    (xaRefDefinesP(forms, head(nms)) === null))) {
    return xaRefCtrHelpersFor(tail(nms), used, forms, cons(xaRefCtrHelper(head(nms)), acc));
  } else {
    return xaRefCtrHelpersFor(tail(nms), used, forms, acc);
  }
}

/** Value variable of a generated write check; reserved, so user code can neither bind nor capture it. */
export function xaRefWrVar(): unknown {
  return sym("__xa_rv");
}

/**
 * Container parts `(kind key-type elem-type)` a declared binder type denotes, peeling `(? ...)` and following
 * container-alias chains; nil when the type is no container.
 */
export function xaRefWrParts(rawt: unknown, rtab: unknown, tnames: unknown): unknown {
  return xaRefCtrParts(xaRefCtabFinal(rawt, rtab, 0n), tnames);
}

/**
 * Name a `let` / `let*` binding, `lambda` parameter or `bind` variable entry introduces (`x`, `(x T)`, `(x init)`,
 * `((x T) init)`), with its declared type when the entry carries one: `(name . type-or-nil)`, or nil.
 */
export function xaRefWrBnd(b: unknown, letP: unknown): unknown {
  if ((symbolp(b) && (!(b === null)))) {
    return cons(b, null);
  } else if ((pairp(b) === null)) {
    return null;
  } else if ((pairp(head(b)) && symbolp(head(head(b))) && pairp(tail(head(b))))) {
    return cons(head(head(b)), nth(1n, head(b)));
  } else if ((symbolp(head(b)) && al_truthy(letP))) {
    return cons(head(b), null);
  } else if ((symbolp(head(b)) && pairp(tail(b)))) {
    return cons(head(b), nth(1n, b));
  } else if (symbolp(head(b))) {
    return cons(head(b), null);
  } else {
    return null;
  }
}

/**
 * Extends the write-check scope with one binder: a typed binder records its declared type, an untyped one
 * shadows any outer tracked binder of the same name.
 */
export function xaRefWrEnvAdd(env: unknown, nb: unknown): unknown {
  if (((nb === null) || (head(nb) === null))) {
    return env;
  } else {
    return xaAvlPut(xaRefLow(head(nb)), ((tail(nb) === null) ? " ?sh" : tail(nb)), env);
  }
}

/** Receiver a write or alias names, seen through `(progn ... last)` wrappers: the symbol or the original form. */
export function xaRefWrRecv(c: unknown): unknown {
  if ((pairp(c) &&
    symbolp(head(c)) &&
    al_equal(xaRefLow(head(c)), "progn") &&
    pairp(tail(c)) &&
    al_truthy(xaAsmProperListP(c)))) {
    return xaRefWrRecv(head(reverse(c)));
  } else {
    return c;
  }
}

/**
 * One `let` binding `(nm init)` as a scope entry: an untyped binding whose initializer names a tracked binder of
 * `oenv` (directly or through `progn`) inherits that binder's declared type, so `(let ((ys xs)) ...)` keeps the
 * write check; every other entry goes through `xa-ref-wr-bnd`.
 */
export function xaRefWrLetBnd(b: unknown, oenv: unknown): unknown {
  const init = (
    (pairp(b) && symbolp(head(b)) && pairp(tail(b)) && (tail(tail(b)) === null))
      ? xaRefWrRecv(nth(1n, b))
      : null
  );
  const ty = ((symbolp(init) && (!(init === null))) ? xaSbGetVal(xaRefLow(init), oenv) : null);
  if (((ty === null) || al_equal(ty, " ?sh"))) {
    return xaRefWrBnd(b, true);
  } else {
    return cons(head(b), ty);
  }
}

/** Extends `env` with every binding of a parallel `let` list, initializers read in the outer scope `oenv`. */
export function xaRefWrEnvLets(env: unknown, bs: unknown, oenv: unknown): unknown {
  if ((pairp(bs) === null)) {
    return env;
  } else {
    return xaRefWrEnvLets(xaRefWrEnvAdd(env, xaRefWrLetBnd(head(bs), oenv)), tail(bs), oenv);
  }
}

/** Extends the scope with every entry of a binding or parameter list. */
export function xaRefWrEnvAdds(env: unknown, bs: unknown, letP: unknown): unknown {
  if ((pairp(bs) === null)) {
    return env;
  } else {
    return xaRefWrEnvAdds(xaRefWrEnvAdd(env, xaRefWrBnd(head(bs), letP)), tail(bs), letP);
  }
}

/**
 * Shadows every variable a pattern (a `match`/`recv-match`/`if-match`/`when-match` pattern or loop spec) binds,
 * handling `record` puns/sub-patterns and `(: pat T)` type patterns without shadowing default expressions or types.
 */
export function xaRefWrEnvShadow(stk: unknown, env: unknown): unknown {
  if ((stk === null)) {
    return env;
  } else if (pairp(head(stk))) {
    const p = head(stk);
    const hn = (symbolp(head(p)) ? xaRefLow(head(p)) : "");
    if (al_truthy(xaStrIn(hn, "quote", "__xa_vec_lit"))) {
      return xaRefWrEnvShadow(tail(stk), env);
    } else if (al_equal(hn, "record")) {
      return xaRefWrEnvShadow(xaRefFvPushRecItems(tail(p), tail(stk)), env);
    } else if ((al_equal(hn, ":") && al_truthy(xaAsmProperListP(p)) && al_equal(xaListLen(p), 3n))) {
      return xaRefWrEnvShadow(cons(nth(1n, p), tail(stk)), env);
    } else {
      return xaRefWrEnvShadow(cons(head(p), cons(tail(p), tail(stk))), env);
    }
  } else if ((symbolp(head(stk)) && (!(head(stk) === null)))) {
    return xaRefWrEnvShadow(tail(stk), xaAvlPut(xaRefLow(head(stk)), " ?sh", env));
  } else {
    return xaRefWrEnvShadow(tail(stk), env);
  }
}

/** Plan items walking every element of `xs` as an expression under `env` (an improper tail stays verbatim). */
export function xaRefWrItems(xs: unknown, env: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return xaRevPrepend(acc, [cons(sym("tail"), xs)]);
  } else {
    return xaRefWrItems(tail(xs), env, cons([sym("e"), head(xs), env], acc));
  }
}

/** Plan items of a parallel `let` binding list: each initializer under the outer scope. */
export function xaRefWrLetItems(bs: unknown, env: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return reverse(acc);
  } else if ((pairp(bs) === null)) {
    return xaRevPrepend(acc, [cons(sym("tail"), bs)]);
  } else if ((pairp(head(bs)) && al_truthy(xaAsmProperListP(head(bs))) && al_equal(xaListLen(head(bs)), 2n))) {
    return xaRefWrLetItems(tail(bs), env, cons([sym("s"), [cons(sym("r"), head(head(bs))), [sym("e"), nth(1n, head(bs)), env]]], acc));
  } else {
    return xaRefWrLetItems(tail(bs), env, cons(cons(sym("r"), head(bs)), acc));
  }
}

/**
 * Plan items of a sequential `let*` binding list: each initializer under the scope its predecessors extend;
 * returns `(items . body-env)`.
 */
export function xaRefWrLetstarItems(bs: unknown, env: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return cons(reverse(acc), env);
  } else if ((pairp(bs) === null)) {
    return cons(xaRevPrepend(acc, [cons(sym("tail"), bs)]), env);
  } else if ((pairp(head(bs)) && al_truthy(xaAsmProperListP(head(bs))) && al_equal(xaListLen(head(bs)), 2n))) {
    return xaRefWrLetstarItems(tail(bs), xaRefWrEnvAdd(env, xaRefWrLetBnd(head(bs), env)), cons([sym("s"), [cons(sym("r"), head(head(bs))), [sym("e"), nth(1n, head(bs)), env]]], acc));
  } else {
    return xaRefWrLetstarItems(tail(bs), xaRefWrEnvAdd(env, xaRefWrBnd(head(bs), true)), cons(cons(sym("r"), head(bs)), acc));
  }
}

/**
 * Plan items of `match` / `case` / `recv-match` clauses: a `match`/`recv-match` pattern walks record default
 * expressions under `env` and shadows its bound variables for the guard and body; `case` keys stay verbatim.
 */
export function xaRefWrClauseItems(cls: unknown, env: unknown, patP: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return reverse(acc);
  } else if ((pairp(cls) === null)) {
    return xaRevPrepend(acc, [cons(sym("tail"), cls)]);
  } else if ((pairp(head(cls)) && al_truthy(xaAsmProperListP(head(cls))))) {
    const cenv = (al_truthy(patP) ? xaRefWrEnvShadow([head(head(cls))], env) : env);
    const hitem = (al_truthy(patP) ? [sym("p"), head(head(cls)), env] : cons(sym("r"), head(head(cls))));
    return xaRefWrClauseItems(tail(cls), env, patP, cons([sym("s"), cons(hitem, xaRefWrItems(tail(head(cls)), cenv, null))], acc));
  } else {
    return xaRefWrClauseItems(tail(cls), env, patP, cons(cons(sym("r"), head(cls)), acc));
  }
}

/**
 * Plan items of `cond` clauses: every element of a clause (test and body) is walked as an expression, but the
 * clause list itself is never a call, so `(cond (vec-set xs 0 0) ...)` is not mistaken for a write.
 */
export function xaRefWrCondItems(cls: unknown, env: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return reverse(acc);
  } else if ((pairp(cls) === null)) {
    return xaRevPrepend(acc, [cons(sym("tail"), cls)]);
  } else if (pairp(head(cls))) {
    return xaRefWrCondItems(tail(cls), env, cons([sym("s"), xaRefWrItems(head(cls), env, null)], acc));
  } else {
    return xaRefWrCondItems(tail(cls), env, cons(cons(sym("r"), head(cls)), acc));
  }
}

/**
 * Plan items of a `lambda`: parameters and an optional `-> T` stay verbatim, the body is walked under the
 * parameters' scope (a typed refined-container parameter is tracked).
 */
export function xaRefWrLamItems(x: unknown, env: unknown): unknown {
  const benv = xaRefWrEnvAdds(env, nth(1n, x), null);
  const rest = tail(tail(x));
  const arrow = (
    pairp(rest) &&
    (symbolp(head(rest)) && (al_equal(xaRefLow(head(rest)), "->") && pairp(tail(rest))))
  );
  return cons(
    cons(sym("r"), head(x)),
    cons(
      cons(sym("r"), nth(1n, x)),
      (
        al_truthy(arrow)
          ? cons(
            cons(sym("r"), head(rest)),
            cons(cons(sym("r"), nth(1n, rest)), xaRefWrItems(tail(tail(rest)), benv, null))
          )
          : xaRefWrItems(rest, benv, null)
      )
    )
  );
}

/** Plan of the binding forms (`let`, `let*`, `par-let`, `lambda`, `bind`, `mv-let`) for the write-check walk. */
export function xaRefWrPlanBind(x: unknown, hs: unknown, env: unknown): unknown {
  if (al_equal(hs, "lambda")) {
    return xaRefWrLamItems(x, env);
  } else if (al_truthy(xaStrIn(hs, "let", "par-let"))) {
    return cons(
      cons(sym("r"), head(x)),
      cons(
        [sym("s"), xaRefWrLetItems(nth(1n, x), env, null)],
        xaRefWrItems(tail(tail(x)), xaRefWrEnvLets(env, nth(1n, x), env), null)
      )
    );
  } else if (al_equal(hs, "let*")) {
    const r = xaRefWrLetstarItems(nth(1n, x), env, null);
    return cons(cons(sym("r"), head(x)), cons([sym("s"), head(r)], xaRefWrItems(tail(tail(x)), tail(r), null)));
  } else {
    return cons(
      cons(sym("r"), head(x)),
      cons(
        cons(sym("r"), nth(1n, x)),
        cons(
          [sym("e"), nth(2n, x), env],
          xaRefWrItems(tail(tail(tail(x))), xaRefWrEnvAdds(env, nth(1n, x), null), null)
        )
      )
    );
  }
}

/**
 * Plan of `if-some` / `when-some` for the write-check walk: tracks typed refined-container bindings in the
 * then-branch while keeping the else-branch under the outer scope `env`.
 */
export function xaRefWrPlanSome(x: unknown, hs: unknown, env: unknown): unknown {
  const bs0 = nth(1n, x);
  const rest = tail(tail(x));
  const isIf = al_equal(hs, "if-some");
  const thenEs = (al_truthy(isIf) ? (pairp(rest) ? [head(rest)] : null) : rest);
  const elseEs = ((al_truthy(isIf) && pairp(rest)) ? tail(rest) : null);
  if ((pairp(bs0) &&
    symbolp(head(bs0)) &&
    al_truthy(xaAsmProperListP(bs0)) &&
    al_equal(xaListLen(bs0), 2n))) {
    const benv = xaRefWrEnvAdd(env, xaRefWrLetBnd(bs0, env));
    return cons(
      cons(sym("r"), head(x)),
      cons(
        [sym("s"), [cons(sym("r"), head(bs0)), [sym("e"), nth(1n, bs0), env]]],
        xaAppendFast(xaRefWrItems(thenEs, benv, null), xaRefWrItems(elseEs, env, null))
      )
    );
  } else if (pairp(bs0)) {
    const r = xaRefWrLetstarItems(bs0, env, null);
    return cons(
      cons(sym("r"), head(x)),
      cons(
        [sym("s"), head(r)],
        xaAppendFast(xaRefWrItems(thenEs, tail(r), null), xaRefWrItems(elseEs, env, null))
      )
    );
  } else {
    return xaRefWrItems(x, env, null);
  }
}

/**
 * Plan of `if-match` / `when-match` for the write-check walk: walks record pattern defaults and the scrutinee
 * under `env`, shadows pattern binders in the then-branch, and keeps any else-branch under `env`.
 */
export function xaRefWrPlanIfm(x: unknown, hs: unknown, env: unknown): unknown {
  const pat = nth(1n, x);
  const scrut = nth(2n, x);
  const rest = tail(tail(tail(x)));
  const isIf = al_equal(hs, "if-match");
  const penv = xaRefWrEnvShadow([pat], env);
  const thenEs = (al_truthy(isIf) ? (pairp(rest) ? [head(rest)] : null) : rest);
  const elseEs = ((al_truthy(isIf) && pairp(rest)) ? tail(rest) : null);
  return cons(
    cons(sym("r"), head(x)),
    cons(
      [sym("p"), pat, env],
      cons(
        [sym("e"), scrut, env],
        xaAppendFast(xaRefWrItems(thenEs, penv, null), xaRefWrItems(elseEs, env, null))
      )
    )
  );
}

/**
 * Plan items of one pair node: how each element is rebuilt (`r` verbatim, `e` walked under a scope, `p` pattern
 * walked for record defaults, `s` a nested list of items, `tail` an improper tail). Quoted data is never walked.
 */
export function xaRefWrPlan(x: unknown, env: unknown): unknown {
  const hs = (symbolp(head(x)) ? xaRefLow(head(x)) : "");
  if ((xaAsmProperListP(x) === null)) {
    return xaRefWrItems(x, env, null);
  } else if (al_truthy(xaStrIn(hs, "quote", "quasiquote"))) {
    return null;
  } else if ((al_truthy(xaStrIn(hs, "let", "let*", "par-let", "lambda")) &&
    pairp(tail(x)) &&
    pairp(tail(tail(x))))) {
    return xaRefWrPlanBind(x, hs, env);
  } else if ((al_truthy(xaStrIn(hs, "bind", "mv-let")) && (xaListLen(x) >= 3n))) {
    return xaRefWrPlanBind(x, hs, env);
  } else if ((al_truthy(xaStrIn(hs, "if-some", "when-some")) && (xaListLen(x) >= 3n))) {
    return xaRefWrPlanSome(x, hs, env);
  } else if ((al_truthy(xaStrIn(hs, "if-match", "when-match")) && (xaListLen(x) >= 4n))) {
    return xaRefWrPlanIfm(x, hs, env);
  } else if ((al_truthy(xaStrIn(hs, "match", "case")) && pairp(tail(x)))) {
    return cons(
      cons(sym("r"), head(x)),
      cons(
        [sym("e"), nth(1n, x), env],
        xaRefWrClauseItems(tail(tail(x)), env, al_equal(hs, "match"), null)
      )
    );
  } else if (al_equal(hs, "recv-match")) {
    return cons(cons(sym("r"), head(x)), xaRefWrClauseItems(tail(x), env, true, null));
  } else if (al_equal(hs, "cond")) {
    return cons(cons(sym("r"), head(x)), xaRefWrCondItems(tail(x), env, null));
  } else if ((al_truthy(xaStrIn(hs, "for", "dolist", "dotimes", "do")) && pairp(tail(x)))) {
    const benv = xaRefWrEnvShadow([nth(1n, x)], env);
    return cons(
      cons(sym("r"), head(x)),
      cons(cons(sym("r"), nth(1n, x)), xaRefWrItems(tail(tail(x)), benv, null))
    );
  } else {
    return xaRefWrItems(x, env, null);
  }
}

/**
 * Wraps a written element `expr` in the `__xa_contract_check` marker testing it against `etype` (lowered to an
 * active check under `--check-contracts`, to `expr` itself otherwise); unchanged when `etype` is unrefined.
 */
export function xaRefWrWrap(expr: unknown, etype: unknown, cx: unknown, hs: unknown, nm: unknown): unknown {
  const p = (
    (etype === null)
      ? null
      : xaRefTypePred(etype, xaRefWrVar(), nth(0n, cx), nth(1n, cx), nth(2n, cx), nth(3n, cx))
  );
  if ((p === null)) {
    return expr;
  } else {
    return [
      sym("__xa_contract_check"),
      expr,
      xaRefWrVar(),
      tail(p),
      ("Contract violation: " + (hs + (" element written into " + (al_str(nm) + " failed refinement check"))))
    ];
  }
}

/**
 * Rewrites one rebuilt write `(vec-set c i v)`, `(vec-push c v)`, `(vec-append c other)`, `(put c k v)`,
 * `(map-put m k v)`, `(pvec-set c i v)`, `(pvec-push c v)` or `(map-merge m other)`, also called through
 * `(funcall vec-set ...)`, whose container is a binder in scope with a refined-element container type, so the written
 * key and element are checked; every other node is returned unchanged.
 */
export function xaRefWrFix(node: unknown, env: unknown, cx: unknown): unknown {
  const hs = ((pairp(node) && symbolp(head(node))) ? xaRefLow(head(node)) : "");
  if ((al_equal(hs, "funcall") &&
    pairp(tail(node)) &&
    symbolp(nth(1n, node)) &&
    (!(nth(1n, node) === null)) &&
    (xaSbGetVal("funcall", env) === null))) {
    return cons(head(node), xaRefWrFixDirect(tail(node), env, cx));
  } else {
    return xaRefWrFixDirect(node, env, cx);
  }
}

/** Looks up the container parts `(kind key-type elem-type)` of receiver expression `c` in scope `env`, or nil. */
export function xaRefWrRecvParts(c: unknown, hs: unknown, env: unknown, cx: unknown): unknown {
  const rc = xaRefWrRecv(c);
  const ty = (
    (symbolp(rc) && (!(rc === null)) && (xaSbGetVal(hs, env) === null))
      ? xaSbGetVal(xaRefLow(rc), env)
      : null
  );
  if (((ty === null) || al_equal(ty, " ?sh"))) {
    return null;
  } else {
    return cons(rc, xaRefWrParts(ty, nth(0n, cx), nth(1n, cx)));
  }
}

/**
 * Rewrites a 2-container merge/append `(vec-append a b)` or `(map-merge a b)` checking whichever operand joins a
 * refined binder of matching container kind `want` (`"vec"` or `"map"`).
 */
export function xaRefWrMergeFix(node: unknown, hs: unknown, want: unknown, env: unknown, cx: unknown): unknown {
  const a = nth(1n, node);
  const b = nth(2n, node);
  const pa = xaRefWrRecvParts(a, hs, env, cx);
  const pb = xaRefWrRecvParts(b, hs, env, cx);
  const aOk = (
    al_bool((!(pa === null))) &&
    (al_bool((!(tail(pa) === null))) && al_equal(nth(0n, tail(pa)), want))
  );
  const bOk = (
    al_bool((!(pb === null))) &&
    (al_bool((!(tail(pb) === null))) && al_equal(nth(0n, tail(pb)), want))
  );
  if ((al_truthy(aOk) && al_truthy(bOk))) {
    return [
      head(node),
      xaRefWrWrapAll(a, tail(pb), cx, hs, head(pb)),
      xaRefWrWrapAll(b, tail(pa), cx, hs, head(pa))
    ];
  } else if (al_truthy(aOk)) {
    return [head(node), a, xaRefWrWrapAll(b, tail(pa), cx, hs, head(pa))];
  } else if (al_truthy(bOk)) {
    return [head(node), xaRefWrWrapAll(a, tail(pb), cx, hs, head(pb)), b];
  } else {
    return node;
  }
}

/**
 * `xa-ref-wr-fix` of a direct call node (also the callee-and-arguments tail of `(funcall vec-set ...)`): the
 * container is a refined binder in scope, named directly or through `progn` (and an untyped `let` alias of one,
 * see `xa-ref-wr-let-bnd`). `(map-merge a b)` and `(vec-append a b)` check entries joined into a refined binder.
 */
export function xaRefWrFixDirect(node: unknown, env: unknown, cx: unknown): unknown {
  const hs = ((pairp(node) && symbolp(head(node))) ? xaRefLow(head(node)) : "");
  const n = (
    al_truthy(xaStrIn(
      hs,
      "vec-set",
      "vec-push",
      "vec-append",
      "put",
      "map-put",
      "pvec-set",
      "pvec-push",
      "map-merge"
    ))
      ? xaListLen(node)
      : 0n
  );
  if ((al_equal(n, 3n) && al_equal(hs, "vec-append"))) {
    return xaRefWrMergeFix(node, hs, "vec", env, cx);
  } else if ((al_equal(n, 3n) && al_equal(hs, "map-merge"))) {
    return xaRefWrMergeFix(node, hs, "map", env, cx);
  } else if ((n <= 2n)) {
    return node;
  } else {
    const c = nth(1n, node);
    const rp = xaRefWrRecvParts(c, hs, env, cx);
    const rc = ((rp === null) ? null : head(rp));
    const parts = ((rp === null) ? null : tail(rp));
    const kind = ((parts === null) ? "" : nth(0n, parts));
    if ((al_equal(n, 4n) && al_equal(kind, "vec") && al_truthy(xaStrIn(hs, "vec-set", "put")))) {
      return [head(node), c, nth(2n, node), xaRefWrWrap(nth(3n, node), nth(2n, parts), cx, hs, rc)];
    } else if ((al_equal(n, 3n) && al_equal(kind, "vec") && al_equal(hs, "vec-push"))) {
      return [head(node), c, xaRefWrWrap(nth(2n, node), nth(2n, parts), cx, hs, rc)];
    } else if ((al_equal(n, 4n) && al_equal(kind, "map") && al_truthy(xaStrIn(hs, "put", "map-put")))) {
      return [
        head(node),
        c,
        xaRefWrWrap(nth(2n, node), nth(1n, parts), cx, hs, rc),
        xaRefWrWrap(nth(3n, node), nth(2n, parts), cx, hs, rc)
      ];
    } else if ((al_equal(n, 4n) && al_equal(kind, "pvec") && al_equal(hs, "pvec-set"))) {
      return [head(node), c, nth(2n, node), xaRefWrWrap(nth(3n, node), nth(2n, parts), cx, hs, rc)];
    } else if ((al_equal(n, 3n) && al_equal(kind, "pvec") && al_equal(hs, "pvec-push"))) {
      return [head(node), c, xaRefWrWrap(nth(2n, node), nth(2n, parts), cx, hs, rc)];
    } else {
      return node;
    }
  }
}

/** Wraps a whole merged-in map `expr` in a `__xa_contract_check` of the refined map's all-entries predicate. */
export function xaRefWrWrapAll(expr: unknown, parts: unknown, cx: unknown, hs: unknown, nm: unknown): unknown {
  const p = xaRefCtrPred(parts, xaRefWrVar(), nth(0n, cx), nth(1n, cx), nth(2n, cx), nth(3n, cx));
  if ((p === null)) {
    return expr;
  } else {
    return [
      sym("__xa_contract_check"),
      expr,
      xaRefWrVar(),
      p,
      ("Contract violation: " + (hs + (" entries merged into " + (al_str(nm) + " failed refinement check"))))
    ];
  }
}

/**
 * Starts walking expression `x` under scope `env`: a leaf or quoted datum is a finished value, a pair pushes a
 * node frame `(n items acc env tail)` holding its rebuild plan.
 */
export function xaRefWrEval(x: unknown, env: unknown, cx: unknown, kstk: unknown): unknown {
  if ((pairp(x) === null)) {
    return xaRefWrCont(x, cx, kstk);
  } else if ((symbolp(head(x)) && al_truthy(xaStrIn(xaRefLow(head(x)), "quote", "quasiquote")))) {
    return xaRefWrCont(x, cx, kstk);
  } else {
    return xaRefWrStep(cx, cons([sym("n"), xaRefWrPlan(x, env), null, env, null], kstk));
  }
}

/** Plan items walking sub-patterns of a compound pattern for nested record default expressions. */
export function xaRefWrPatItems(xs: unknown, env: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return xaRevPrepend(acc, [cons(sym("tail"), xs)]);
  } else {
    return xaRefWrPatItems(tail(xs), env, cons([sym("p"), head(xs), env], acc));
  }
}

/**
 * Plan items walking `(record ...)` field items: default expressions (`n = 4`) are walked as code under `env`,
 * nested sub-patterns (`n = 2` / `n = 3`) are walked as patterns, and keys/puns/`&open` stay verbatim.
 */
export function xaRefWrPatRecItems(its: unknown, env: unknown, acc: unknown): unknown {
  if ((its === null)) {
    return reverse(acc);
  } else if ((pairp(its) === null)) {
    return xaRevPrepend(acc, [cons(sym("tail"), its)]);
  } else if (((pairp(head(its)) === null) || (xaAsmProperListP(head(its)) === null))) {
    return xaRefWrPatRecItems(tail(its), env, cons(cons(sym("r"), head(its)), acc));
  } else {
    const it = head(its);
    const n = xaListLen(it);
    const item = (al_equal(n, 4n) ? [
      sym("s"),
      [
        cons(sym("r"), nth(0n, it)),
        cons(sym("r"), nth(1n, it)),
        cons(sym("r"), nth(2n, it)),
        [sym("e"), nth(3n, it), env]
      ]
    ] : (al_equal(n, 3n) ? [sym("s"), [cons(sym("r"), nth(0n, it)), cons(sym("r"), nth(1n, it)), [sym("p"), nth(2n, it), env]]] : (al_equal(n, 2n) ? [sym("s"), [cons(sym("r"), nth(0n, it)), [sym("p"), nth(1n, it), env]]] : cons(sym("r"), it))));
    return xaRefWrPatRecItems(tail(its), env, cons(item, acc));
  }
}

/** Walks a pattern `p` for record default expressions under `env`, skipping patterns with no record/type slots. */
export function xaRefWrPat(p: unknown, env: unknown, cx: unknown, kstk: unknown): unknown {
  if (((pairp(p) === null) || (xaMpatPslotsP(p) === null))) {
    return xaRefWrCont(p, cx, kstk);
  } else {
    const hn = xaMpatHn(p);
    if (al_equal(hn, "record")) {
      return xaRefWrStep(cx, cons(
        [sym("s"), cons(cons(sym("r"), head(p)), xaRefWrPatRecItems(tail(p), env, null)), null, null, null],
        kstk
      ));
    } else if ((al_equal(hn, ":") && al_truthy(xaAsmProperListP(p)) && al_equal(xaListLen(p), 3n))) {
      return xaRefWrStep(cx, cons(
        [
          sym("s"),
          [cons(sym("r"), head(p)), [sym("p"), nth(1n, p), env], cons(sym("r"), nth(2n, p))],
          null,
          null,
          null
        ],
        kstk
      ));
    } else {
      return xaRefWrStep(cx, cons(
        [sym("s"), cons(cons(sym("r"), head(p)), xaRefWrPatItems(tail(p), env, null)), null, null, null],
        kstk
      ));
    }
  }
}

/**
 * Advances the top frame by one plan item; a finished node frame is rebuilt and passed through
 * `xa-ref-wr-fix`, a finished nested list frame is rebuilt as is.
 */
export function xaRefWrStep(cx: unknown, kstk: unknown): unknown {
  const fr = head(kstk);
  const items = nth(1n, fr);
  const acc = nth(2n, fr);
  const rem = tail(kstk);
  if ((items === null)) {
    const v = xaRevPrepend(acc, nth(4n, fr));
    return xaRefWrCont((al_eq(head(fr), sym("n")) ? xaRefWrFix(v, nth(3n, fr), cx) : v), cx, rem);
  } else {
    const it = head(items);
    const nfr = [head(fr), tail(items), acc, nth(3n, fr), nth(4n, fr)];
    if (al_eq(head(it), sym("r"))) {
      return xaRefWrStep(cx, cons([head(fr), tail(items), cons(tail(it), acc), nth(3n, fr), nth(4n, fr)], rem));
    } else if (al_eq(head(it), sym("tail"))) {
      return xaRefWrStep(cx, cons([head(fr), tail(items), acc, nth(3n, fr), tail(it)], rem));
    } else if (al_eq(head(it), sym("s"))) {
      return xaRefWrStep(cx, cons([sym("s"), nth(1n, it), null, null, null], cons(nfr, rem)));
    } else if (al_eq(head(it), sym("p"))) {
      return xaRefWrPat(nth(1n, it), nth(2n, it), cx, cons(nfr, rem));
    } else {
      return xaRefWrEval(nth(1n, it), nth(2n, it), cx, cons(nfr, rem));
    }
  }
}

/** Hands a finished value to the frame below it (or returns it when the stack is empty). */
export function xaRefWrCont(v: unknown, cx: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return v;
  } else {
    const fr = head(kstk);
    return xaRefWrStep(cx, cons([head(fr), nth(1n, fr), cons(v, nth(2n, fr)), nth(3n, fr), nth(4n, fr)], tail(kstk)));
  }
}

/** True when a definition's parameters declare a container type, the cheap gate for the write-check walk. */
export function xaRefWrAnyCtrP(ps: unknown, rtab: unknown, tnames: unknown): unknown {
  if ((pairp(ps) === null)) {
    return null;
  } else if ((pairp(head(ps)) &&
    pairp(tail(head(ps))) &&
    (!(xaRefWrParts(nth(1n, head(ps)), rtab, tnames) === null)))) {
    return true;
  } else {
    return xaRefWrAnyCtrP(tail(ps), rtab, tnames);
  }
}

/**
 * True when a body mentions a lambda or typed binder that may declare a container (a cheap textual gate: any
 * `lambda`, `let`, `let*`, `par-let`, `bind`, `mv-let`, `if-some` or `when-some` head outside quoted data).
 */
export function xaRefWrBindersP(stk: unknown, n: unknown): unknown {
  if (((stk === null) || (n > 200000n))) {
    return al_bool((n > 200000n));
  } else if (pairp(head(stk))) {
    const x = head(stk);
    if ((symbolp(head(x)) && al_truthy(xaStrIn(xaRefLow(head(x)), "quote", "quasiquote")))) {
      return xaRefWrBindersP(tail(stk), (n + 1n));
    } else if ((symbolp(head(x)) &&
      al_truthy(xaStrIn(
        xaRefLow(head(x)),
        "lambda",
        "let",
        "let*",
        "par-let",
        "bind",
        "mv-let",
        "if-some",
        "when-some"
      )))) {
      return true;
    } else {
      return xaRefWrBindersP(cons(head(x), cons(tail(x), tail(stk))), (n + 1n));
    }
  } else {
    return xaRefWrBindersP(tail(stk), (n + 1n));
  }
}

/** Write-check walk of one definition body (a list of forms) under the scope of its raw parameter list `ps`. */
export function xaRefWrBody(body: unknown, ps: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown): unknown {
  if (((xaRefWrAnyCtrP(ps, rtab, tnames) === null) && (xaRefWrBindersP([body], 0n) === null))) {
    return body;
  } else {
    return xaRefWrEval(body, xaRefWrEnvAdds(null, ps, null), [rtab, tnames, tpset, ctx], null);
  }
}

/** Node budget of one serialized refinement mark, so a hostile interface record cannot make validation loop. */
export function xaRefMarkLim(): unknown {
  return 4096n;
}

/** True when the worklist `stk` holds no symbol in the reserved `__xa_` namespace and fits the node budget. */
export function xaRefMarkCleanP(stk: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else if ((n > xaRefMarkLim())) {
    return null;
  } else if (pairp(head(stk))) {
    return xaRefMarkCleanP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), (n + 1n));
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    al_truthy(xaRefPrefixP(xaRefLow(head(stk)), "__xa_")))) {
    return null;
  } else {
    return xaRefMarkCleanP(tail(stk), (n + 1n));
  }
}

/** Fails closed on a malformed refinement mark of foreign alias `nm`. */
export function xaRefMarkErr(nm: unknown): unknown {
  throw new Error(("Type error: malformed refinement predicate in __xa_type_meta record for " + nm));
}

/**
 * Validates one serialized chain level `(binder pred ...)` of foreign alias `nm` exactly as a local refined alias
 * is validated (binder shape, predicate grammar, free variables, and the frontend's internal-op scan).
 */
export function xaRefChkLevel(lv: unknown, nm: unknown): unknown {
  if (((
    pairp(lv)
      ? (
        al_truthy(xaAsmProperListP(lv))
          ? (
            (xaListLen(lv) >= 2n)
              ? (al_truthy(xaRefBinderSymP(head(lv))) ? xaRefPredsShapeP(tail(lv)) : null)
              : null
          )
          : null
      )
      : null
  ) === null)) {
    return xaRefMarkErr(nm);
  } else {
    const _fv = xaRefFvChkPreds(tail(lv), head(lv), ("type " + nm), null);
    const _fe = xaFeScanFormsOpts(tail(lv), null);
    return true;
  }
}

/** Validates every chain level of a `(refine lv ...)` mark. */
export function xaRefChkLevels(lvs: unknown, nm: unknown): unknown {
  if ((lvs === null)) {
    return true;
  } else if ((pairp(lvs) === null)) {
    return xaRefMarkErr(nm);
  } else {
    const _l = xaRefChkLevel(head(lvs), nm);
    return xaRefChkLevels(tail(lvs), nm);
  }
}

/**
 * Validates slot 5 of a foreign `__xa_type_meta`: `(refine lv ...)` (a refined alias with its base-first chain
 * levels) or `(ctr T)` (a container alias whose raw target carries element refinements); returns the mark.
 */
export function xaRefChkMark(nm: unknown, mark: unknown): unknown {
  if (((
    pairp(mark)
      ? (
        al_truthy(xaAsmProperListP(mark))
          ? (pairp(tail(mark)) ? xaRefMarkCleanP([mark], 0n) : null)
          : null
      )
      : null
  ) === null)) {
    return xaRefMarkErr(nm);
  } else if ((symbolp(head(mark)) && al_equal(xaRefLow(head(mark)), "refine"))) {
    const _c = xaRefChkLevels(tail(mark), nm);
    return mark;
  } else if ((symbolp(head(mark)) &&
    al_equal(xaRefLow(head(mark)), "ctr") &&
    (tail(tail(mark)) === null) &&
    al_truthy(xaRefMarkTopTypeP(nth(1n, mark))))) {
    const _t = xaRefChkTypeMark([nth(1n, mark)], nm, 0n);
    return mark;
  } else {
    return xaRefMarkErr(nm);
  }
}

/** True for the top of a `(ctr T)` mark: a non-borrow container, a nullable `(? container)` or `(? Name)`, or a record form. */
export function xaRefMarkTopTypeP(x: unknown): unknown {
  const uw = xaRefUnwrapOpt(x, 0n);
  const t0 = head(uw);
  return (
    (xaBorTypeP(t0) === null)
      ? al_or(
        xaRecTypeP(t0),
        () => (
          (
            al_bool((tail(uw) > 0n)) &&
            (symbolp(t0) && (al_bool((!(t0 === null))) && al_bool((!(al_eq(t0, true))))))
          ) ||
          (
            al_bool((!(xaRefCtrParts(t0, null) === null))) &&
            al_bool((!(al_equal(head(xaRefCtrParts(t0, null)), "uniq"))))
          )
        )
      )
      : null
  );
}

/**
 * Validates every type node of a `(ctr T)` mark: names, length indices, containers (never unique or borrow), `(? T)`,
 * record forms and inline refinement specs, each spec's predicates checked like a `(refine ...)` level.
 */
export function xaRefChkTypeMark(stk: unknown, nm: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((n > xaRefMarkLim())) {
      return xaRefMarkErr(nm);
    } else if (al_truthy(xaBorTypeP(x))) {
      return xaRefMarkErr(nm);
    } else if ((symbolp(x) || al_truthy(xaRefLenIdxP(x)))) {
      return xaRefChkTypeMark(rem, nm, (n + 1n));
    } else if (((pairp(x) ? xaAsmProperListP(x) : null) === null)) {
      return xaRefMarkErr(nm);
    } else if ((!(xaRefCtrParts(x, null) === null))) {
      if (al_equal(head(xaRefCtrParts(x, null)), "uniq")) {
        return xaRefMarkErr(nm);
      } else {
        return xaRefChkTypeMark(xaAppendFast(tail(x), rem), nm, (n + 1n));
      }
    } else if ((al_equal(xaListLen(x), 2n) && al_truthy(xaRecSymIsP(head(x), "?")))) {
      return xaRefChkTypeMark(cons(nth(1n, x), rem), nm, (n + 1n));
    } else if (al_truthy(xaRecTypeP(x))) {
      return xaRefChkTypeMark(xaRecRefScanItems(tail(x), rem), nm, (n + 1n));
    } else if (al_equal(xaRefSpecKind(x, null, null), 2n)) {
      const _l = xaRefChkLevel(cons(nth(1n, x), tail(tail(x))), nm);
      return xaRefChkTypeMark(cons(head(x), rem), nm, (n + 1n));
    } else {
      return xaRefMarkErr(nm);
    }
  }
}

/**
 * Shallow shape of a slot-5 refinement mark, the interface-reader check (`xa-ta-valid-meta-p`); the full
 * validation runs when a unit's refinement pass seeds itself from the record (`xa-ref-chk-mark`).
 */
export function xaRefMarkShapeP(mark: unknown): unknown {
  return (
    pairp(mark)
      ? (
        al_truthy(xaAsmProperListP(mark))
          ? (
            symbolp(head(mark))
              ? (pairp(tail(mark)) ? xaStrIn(xaRefLow(head(mark)), "refine", "ctr") : null)
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Raw foreign alias tables `(alias-table . container-table)` read from the sibling interface metas `ifm`: every
 * `__xa_type_meta` maps to `(own-levels . target)` (own levels from a validated `(refine ...)` mark, else nil), and a
 * validated `(ctr T)` mark maps the alias to its raw container target.
 */
export function xaRefForeignRaw(ifm: unknown, at: unknown, ct: unknown): unknown {
  if ((pairp(ifm) === null)) {
    return cons(at, ct);
  } else {
    const m = head(ifm);
    if ((pairp(m) &&
      symbolp(head(m)) &&
      al_equal(xaRefLow(head(m)), "__xa_type_meta") &&
      al_truthy(xaAsmProperListP(m)) &&
      (xaListLen(m) >= 5n) &&
      stringp(nth(1n, m)))) {
      const nm = stringDowncase(nth(1n, m));
      const mark = ((al_equal(xaListLen(m), 6n) && pairp(nth(5n, m))) ? xaRefChkMark(nm, nth(5n, m)) : null);
      const refp = (al_bool((!(mark === null))) && al_equal(xaRefLow(head(mark)), "refine"));
      const at1 = xaAvlPut(nm, cons((al_truthy(refp) ? tail(mark) : null), nth(4n, m)), at);
      const ctgt = (al_truthy(refp) ? null : ((!(mark === null)) ? nth(1n, mark) : xaRefPlainCtrTarget(nth(4n, m))));
      return xaRefForeignRaw(tail(ifm), at1, ((ctgt === null) ? ct : xaAvlPut(nm, ctgt, ct)));
    } else {
      return xaRefForeignRaw(tail(ifm), at, ct);
    }
  }
}

/**
 * Container-alias table target an UNMARKED foreign alias contributes: its target when it is an alias name, a
 * nullable, container or record form carrying no inline refinement spec (an interface written before a sibling's
 * refined element alias was known keeps that name, so the importer still resolves it); else nil.
 */
export function xaRefPlainCtrTarget(tgt: unknown): unknown {
  if ((symbolp(tgt) && (!(tgt === null)) && (!(al_eq(tgt, true))))) {
    return tgt;
  } else if (((xaRefMarkTopTypeP(tgt) === null) ||
    al_truthy(xaRefCtrScanP(tgt)) ||
    al_truthy(xaRecRefScanP(tgt)))) {
    return null;
  } else if ((xaRefMarkCleanP([tgt], 0n) === null)) {
    return null;
  } else {
    return tgt;
  }
}

/**
 * Base-first refinement levels of foreign alias `nm`: its own serialized levels after those of the foreign alias
 * its target names, followed through plain and refined foreign aliases alike (an interface written before its
 * siblings were known keeps a chained base unexpanded); a cycle stops the walk for the alias validator to reject.
 */
export function xaRefForeignResolve(nm: unknown, at: unknown, seen: unknown, acc: unknown): unknown {
  const e = xaSbGetVal(nm, at);
  if (((e === null) || (!(xaSbHasP(nm, seen) === null)))) {
    return acc;
  } else {
    const acc1 = xaAppendFast(head(e), acc);
    const tg = tail(e);
    if ((symbolp(tg) && (!(tg === null)))) {
      return xaRefForeignResolve(xaRefLow(tg), at, xaAvlPut(nm, true, seen), acc1);
    } else {
      return acc1;
    }
  }
}

/** Resolved foreign levels table over every name of the raw alias table, keeping the refined ones. */
export function xaRefForeignLevels(names: unknown, at: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const lvs = xaRefForeignResolve(head(names), at, null, null);
    return xaRefForeignLevels(tail(names), at, ((lvs === null) ? acc : xaAvlPut(head(names), lvs, acc)));
  }
}

/**
 * Foreign refinement tables `(levels-table . container-table)` seeded from the sibling interface metas `ifm`,
 * validating every serialized mark; nil tables when no sibling publishes a refinement.
 */
export function xaRefForeignTabs(ifm: unknown, lt: unknown, ct: unknown): unknown {
  const raw = xaRefForeignRaw(ifm, null, ct);
  const at = head(raw);
  return cons(((at === null) ? lt : xaRefForeignLevels(xaAvlKeysStk([at], null), at, lt)), tail(raw));
}

/**
 * Type names (with arities) the sibling metas `ifm` declare, so the pass reads a foreign `Score` as a whole-program
 * compile would: unseen, `(struct Wrap (x Score))` was spliced as two bare fields ("make-wrap expects 2 arguments").
 */
export function xaRefForeignTnames(ifm: unknown, acc: unknown): unknown {
  if ((pairp(ifm) === null)) {
    return acc;
  } else {
    const m = head(ifm);
    const hd = (
      (pairp(m) && symbolp(head(m)) && pairp(tail(m)) && stringp(nth(1n, m)))
        ? xaRefLow(head(m))
        : ""
    );
    const ar = (al_truthy(xaStrIn(hd, "__xa_type_meta", "__xa_newtype_meta")) ? xaNthSafe(2n, m) : (al_truthy(xaStrIn(hd, "__xa_struct_meta", "__xa_data_meta")) ? (numberp(xaNthSafe(4n, m)) ? nth(4n, m) : 0n) : null));
    return xaRefForeignTnames(tail(ifm), (numberp(ar) ? xaAvlPut(stringDowncase(nth(1n, m)), ar, acc) : acc));
  }
}

/** Copies every foreign alias's levels into the resolved table unless the unit resolved that name itself. */
export function xaRefAddForeign(names: unknown, lt: unknown, rtab: unknown): unknown {
  if ((names === null)) {
    return rtab;
  } else {
    return xaRefAddForeign(tail(names), lt, (
      (xaSbHasP(head(names), rtab) === null)
        ? xaAvlPut(head(names), xaSbGetVal(head(names), lt), rtab)
        : rtab
    ));
  }
}

/** Foreign container-alias table entries (every non-record target of the foreign table `ct`). */
export function xaRefForeignCtrAliases(ct: unknown, tnames: unknown): unknown {
  return xaRefForeignSplit(xaAvlKeysStk([ct], null), ct, null, tnames, null);
}

/** Record alias table seeded with the record-form targets of the foreign table `ct`. */
export function xaRefForeignRecAliases(ct: unknown, ratab: unknown): unknown {
  return xaRefForeignSplit(xaAvlKeysStk([ct], null), ct, true, null, ratab);
}

/**
 * Worker of the two foreign splits: copies the record-form targets when `rec-p`, every other accepted target
 * otherwise, keeping an entry the unit already declares.
 */
export function xaRefForeignSplit(names: unknown, ct: unknown, recP: unknown, tnames: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const tg = xaSbGetVal(head(names), ct);
    const isrec = xaRecTypeP(tg);
    const take = (
      (xaSbHasP(head(names), acc) === null)
        ? (al_truthy(recP) ? isrec : ((isrec === null) ? xaRefTaliasTargetP(tg, tnames) : null))
        : null
    );
    return xaRefForeignSplit(tail(names), ct, recP, tnames, (al_truthy(take) ? xaAvlPut(head(names), tg, acc) : acc));
  }
}

/**
 * Builds `(rtab tnames rtabl tnr raw)` for a unit seeded with the foreign tables `ft`: local refined aliases (a local
 * alias whose chain reaches a foreign refined alias inherits its levels) and foreign refined aliases, their predicates'
 * `lambda`s and typed binders lowered (`xa-ref-lower-lams`), record aliases, and local plus foreign container aliases.
 * The alias audits run first: a refined alias's predicate may name no refined, record or container alias
 * (`xa-ref-chk-no-self`; `(let (((v Evens) ...)) t)` there was never lowered, so a `let` or `lambda` binder typed with
 * such an alias dropped the container check), a record alias's field specs no record alias and no container alias that
 * reaches one (`xa-ref-chk-rec-self`), a container alias's element specs neither (`xa-ref-chk-ctr-self`), and record
 * alias declarations and exported aliases take the hygiene, type-parameter and private-helper checks. Those bans layer
 * the lowering: refined aliases first, then container alias targets over them (`xa-ref-lower-ctab`), then record alias
 * field specs over both (`xa-ref-lower-ratab`), so `rtabl`, `rtab` with the lowered container and record tables, holds
 * every nested refined `let`, `bind` and `lambda` already lowered for the lambda pass, which never walks the checks it
 * synthesizes. `tnr` is the type names carrying the raw record and container alias tables for the use-site hygiene walk
 * (`xa-ref-hy-push-recal`), and `raw` the table with every predicate as written, which the unit's interface marks
 * publish (`xa-ref-export-marks`). `ftn` seeds the type names with the sibling units' (`xa-ref-foreign-tnames`).
 */
export function xaRefBuildTabs(forms: unknown, ft: unknown, ftn: unknown): unknown {
  const tnames = xaRefCollectVars(forms, xaRefCollectTnames(forms, ftn));
  const col = xaRefCollectRefs(forms, tnames, null, null, null);
  const lt = head(ft);
  const tab = ((lt === null) ? nth(0n, col) : xaAvlPut(" ?foreign", lt, nth(0n, col)));
  const rtab00 = xaRefResolveAll(nth(2n, col), tab, nth(1n, col), null);
  const rtab0 = ((lt === null) ? rtab00 : xaRefAddForeign(xaAvlKeysStk([lt], null), lt, rtab00));
  const ratab = xaRefForeignRecAliases(tail(ft), xaRecCollectAliases(forms, null));
  const ctab0 = xaRefCollectCtrAliases(forms, tnames, xaRefForeignCtrAliases(tail(ft), tnames));
  const cks = xaAvlKeysStk([ctab0], null);
  const ctab = ((ctab0 === null) ? null : xaRefCtrPrune(cks, ctab0, ratab, tnames, null));
  const rset = xaRefRecAliasSet(forms, xaAvlKeysStk([ratab], null));
  const _self = xaRefChkNoSelf(
    nth(2n, col),
    rtab0,
    xaStrListToAvl(cks, xaStrListToAvl(xaAvlKeysStk([rset], null), rtab0))
  );
  const _rself = xaRefChkRecSelf(forms, xaRefCtrRecSet(cks, ctab0, rset, ratab, tnames), tnames);
  const _cself = xaRefChkCtrSelf(forms, ctab0, xaStrListToAvl(cks, rset), tnames);
  const rtab1 = xaRefLowerLams(xaAppendFast(nth(2n, col), xaAvlKeysStk([lt], null)), rtab0, tnames, rtab0);
  const ctabl = ((ctab === null) ? null : xaRefLowerCtab(xaAvlKeysStk([ctab], null), ctab, rtab1, tnames, null));
  const rtab2 = ((ratab === null) ? rtab1 : xaAvlPut(" ?recalias", ratab, rtab1));
  const rtab = ((ctab === null) ? rtab2 : xaAvlPut(" ?ctralias", ctab, rtab2));
  const raw2 = ((ratab === null) ? rtab0 : xaAvlPut(" ?recalias", ratab, rtab0));
  const raw = ((ctab === null) ? raw2 : xaAvlPut(" ?ctralias", ctab, raw2));
  const tnr0 = ((ratab === null) ? tnames : xaAvlPut(" ?recalias", ratab, tnames));
  const tnr = ((ctab === null) ? tnr0 : xaAvlPut(" ?ctralias", ctab, tnr0));
  const _rcyc = xaRefChkRecCycles(forms, ratab, ctab0, tnames);
  const _tfv = xaRefFvChkTypeForms(forms, tnames);
  const _dec = xaRefChkRecDecls(forms, rtab, tnames);
  const _exp = xaRefChkExported(forms, nth(2n, col), rtab, tnames);
  const rtabc = ((ctabl === null) ? rtab1 : xaAvlPut(" ?ctralias", ctabl, rtab1));
  const rtabl0 = ((ctabl === null) ? rtab : xaAvlPut(" ?ctralias", ctabl, rtab));
  const rtabl = (
    (ratab === null)
      ? rtabl0
      : xaAvlPut(
        " ?recalias",
        xaRefLowerRatab(xaAvlKeysStk([ratab], null), ratab, rtabc, tnames, null),
        rtabl0
      )
  );
  return [rtab, tnames, rtabl, tnr, raw];
}

/**
 * The container alias table with every target's inline element specs lowered by the lambda pass under `rtab1`, the
 * lowered refined aliases (`xa-ref-lower-rec`), as `xa-ref-lower-ratab` lowers a record alias's field specs: a `let` or
 * `lambda` binder typed `(type Vs (vec (i64 p (let (((z Even) p)) t))))` got an element check whose `z` binder was never
 * lowered, so `Even` was silently dropped. Those specs name no container or record alias (`xa-ref-chk-ctr-self`).
 */
export function xaRefLowerCtab(ks: unknown, ctab: unknown, rtab1: unknown, tnames: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaRefLowerCtab(tail(ks), ctab, rtab1, tnames, xaAvlPut(head(ks), xaRefLowerRec(xaSbGetVal(head(ks), ctab), rtab1, tnames, null), acc));
  }
}

/**
 * `rset` with every container alias of `ks` (keys of `ctab`) added whose expansion reaches a record alias
 * (`xa-ref-ctr-reaches-p`): its use expands that record's field contracts, so a record alias's field spec may not name it
 * (`xa-ref-chk-rec-self`) any more than the record alias itself, or `(type Rs (vec Rec))` let `Rec` re-enter itself.
 */
export function xaRefCtrRecSet(ks: unknown, ctab: unknown, rset: unknown, ratab: unknown, tnames: unknown): unknown {
  if ((ks === null)) {
    return rset;
  } else if (al_truthy(xaRefCtrReachesP([xaSbGetVal(head(ks), ctab)], ctab, ratab, tnames, null, 0n))) {
    return xaRefCtrRecSet(tail(ks), ctab, xaAvlPut(head(ks), true, rset), ratab, tnames);
  } else {
    return xaRefCtrRecSet(tail(ks), ctab, rset, ratab, tnames);
  }
}

/**
 * True when a type on the worklist names a record (a record alias name or application, `xa-rec-refine-target`),
 * directly or through `(? ...)`, container key and element types, inline record field types and container alias names,
 * each alias followed once (at most 4096 steps).
 */
export function xaRefCtrReachesP(stk: unknown, ctab: unknown, ratab: unknown, tnames: unknown, seen: unknown, n: unknown): unknown {
  if (((stk === null) || (n > 4096n))) {
    return null;
  } else {
    const u = head(xaRefUnwrapOpt(head(stk), 0n));
    const nm = ((symbolp(u) && (!(u === null))) ? xaRefLow(u) : "");
    const ct = ((al_equal(nm, "") || (!(xaSbHasP(nm, seen) === null))) ? null : xaSbGetVal(nm, ctab));
    if (((xaRecTypeP(u) === null) && (!(xaRecRefineTarget(u, ratab) === null)))) {
      return true;
    } else if ((!(ct === null))) {
      return xaRefCtrReachesP(cons(ct, tail(stk)), ctab, ratab, tnames, xaAvlPut(nm, true, seen), (n + 1n));
    } else {
      return xaRefCtrReachesP(xaAppendFast(xaRefTypeKids(u, tnames), tail(stk)), ctab, ratab, tnames, seen, (n + 1n));
    }
  }
}

/**
 * Rejects a container alias whose inline element specs (through `(? ...)`, nested containers and inline records) name a
 * container or record alias (`ban`), itself included: the element specs are lowered once, over the refined aliases only
 * (`xa-ref-lower-ctab`), so a nested alias check there would go unlowered or re-enter the alias, as `(type Vs (vec (i64
 * p (let (((w Vs) (vec p))) t))))` does. A refined alias stays nameable, as in a record alias's field spec.
 */
export function xaRefChkCtrSelf(forms: unknown, ctab: unknown, ban: unknown, tn: unknown): unknown {
  if (((forms === null) || (ctab === null))) {
    return true;
  } else if ((pairp(head(forms)) &&
    symbolp(head(head(forms))) &&
    al_equal(xaRefLow2(head(head(forms))), "type") &&
    al_truthy(xaAsmProperListP(head(forms))) &&
    al_equal(xaListLen(head(forms)), 3n) &&
    symbolp(nth(1n, head(forms))) &&
    pairp(nth(2n, head(forms))) &&
    (!(xaSbHasP(xaRefLow2(nth(1n, head(forms))), ctab) === null)))) {
    const hit = xaRefRecSelfHit(xaRefSpecLeaves([nth(2n, head(forms))], tn, null), ban, tn, null);
    if ((hit === null)) {
      return xaRefChkCtrSelf(tail(forms), ctab, ban, tn);
    } else {
      throw new Error(("Type error: refinement predicate of " + (xaRefLow(nth(1n, head(forms))) + (" may not name the refined type alias " + hit))));
    }
  } else {
    return xaRefChkCtrSelf(tail(forms), ctab, ban, tn);
  }
}

/**
 * Runs the free-variable check over the inline refinement specs nested inside every compound `(type Name T)` target
 * (container elements, `(? ...)`, record fields): an alias is expanded at every use site, so such a predicate may
 * name only its own binder and functions, exactly like a top-level refined alias.
 */
export function xaRefFvChkTypeForms(forms: unknown, tnames: unknown): unknown {
  if ((forms === null)) {
    return true;
  } else if ((pairp(head(forms)) &&
    symbolp(head(head(forms))) &&
    al_equal(xaRefLow(head(head(forms))), "type") &&
    al_truthy(xaAsmProperListP(head(forms))) &&
    al_equal(xaListLen(head(forms)), 3n) &&
    pairp(nth(2n, head(forms))) &&
    (!(al_equal(xaRefSpecKind(nth(2n, head(forms)), tnames, null), 2n))))) {
    const _c = xaRefFvChkType([nth(2n, head(forms))], tnames, ("type " + al_str(nth(1n, head(forms)))), 0n);
    return xaRefFvChkTypeForms(tail(forms), tnames);
  } else {
    return xaRefFvChkTypeForms(tail(forms), tnames);
  }
}

/** Worklist worker of `xa-ref-fv-chk-type-forms` over one target's type nodes, bounded by a node budget. */
export function xaRefFvChkType(stk: unknown, tnames: unknown, ctx: unknown, n: unknown): unknown {
  if (((stk === null) || (n > 4096n))) {
    return true;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (((pairp(x) ? xaAsmProperListP(x) : null) === null)) {
      return xaRefFvChkType(rem, tnames, ctx, (n + 1n));
    } else if ((!(xaRefCtrParts(x, tnames) === null))) {
      return xaRefFvChkType(xaAppendFast(tail(x), rem), tnames, ctx, (n + 1n));
    } else if ((al_equal(xaListLen(x), 2n) && al_truthy(xaRecSymIsP(head(x), "?")))) {
      return xaRefFvChkType(cons(nth(1n, x), rem), tnames, ctx, (n + 1n));
    } else if (al_truthy(xaRecTypeP(x))) {
      return xaRefFvChkType(xaRecRefScanItems(tail(x), rem), tnames, ctx, (n + 1n));
    } else if (al_equal(xaRefSpecKind(x, tnames, null), 2n)) {
      const _f = xaRefFvChkPreds(tail(tail(x)), nth(1n, x), ctx, tnames);
      return xaRefFvChkType(rem, tnames, ctx, (n + 1n));
    } else {
      return xaRefFvChkType(rem, tnames, ctx, (n + 1n));
    }
  }
}

/**
 * Slot-5 mark the unit publishes for its own alias `nm`: `(refine lv ...)` when it resolves to refinement levels
 * (refined, chained, or a plain alias of a refined one), `(ctr T)` with `T` the raw container (or `(? container)`)
 * a container-alias chain ends at, or the raw record form of a record alias, when it carries a refinement; else nil.
 */
export function xaRefOwnMark(nm: unknown, rtab: unknown, tnames: unknown): unknown {
  const lvs = xaSbGetVal(nm, rtab);
  const ctgt = xaSbGetVal(nm, xaSbGetVal(" ?ctralias", rtab));
  const cfin = ((ctgt === null) ? null : xaRefCtrFinalForm(ctgt, rtab));
  const rtgt = xaRecRefineTarget(stringToSymbol(nm), xaSbGetVal(" ?recalias", rtab));
  if ((!(lvs === null))) {
    return cons(sym("refine"), lvs);
  } else if (((!(cfin === null)) &&
    (!(al_equal(head(xaRefCtrParts(head(xaRefUnwrapOpt(cfin, 0n)), tnames)), "uniq"))) &&
    (!(xaRefTypePred(cfin, sym("__xa_re"), rtab, tnames, null, ("type " + nm)) === null)))) {
    return [sym("ctr"), cfin];
  } else if (((!(rtgt === null)) &&
    (!(xaRecRefinePred(
      rtgt,
      sym("__xa_re"),
      rtab,
      tnames,
      null,
      ("type " + nm),
      xaSbGetVal(" ?recalias", rtab)
    ) === null)))) {
    return [sym("ctr"), rtgt];
  } else {
    return null;
  }
}

/**
 * Raw form a container-alias chain ends at, keeping one `(? ...)` wrapper when any link is nullable: the container
 * form, `(? container)` or `(? Name)` (a nullable refined alias) a `(ctr T)` mark publishes, or nil otherwise.
 */
export function xaRefCtrFinalForm(tgt: unknown, rtab: unknown): unknown {
  const fin = xaRefCtabFinal(tgt, rtab, 0n);
  const opt = xaRefCtabOptP(tgt, rtab, 0n);
  if ((al_truthy(opt) && symbolp(fin) && (!(fin === null)))) {
    return [sym("?"), fin];
  } else if ((xaRefCtrParts(fin, null) === null)) {
    return null;
  } else if (al_truthy(opt)) {
    return [sym("?"), fin];
  } else {
    return fin;
  }
}

/** True when some link of a container-alias chain from `t0` is a nullable `(? ...)`. */
export function xaRefCtabOptP(t0: unknown, rtab: unknown, n: unknown): unknown {
  if ((n > 32n)) {
    return null;
  } else if ((tail(xaRefUnwrapOpt(t0, 0n)) > 0n)) {
    return true;
  } else if ((symbolp(t0) && (!(t0 === null)))) {
    const tgt = xaSbGetVal(xaRefLow(t0), xaSbGetVal(" ?ctralias", rtab));
    if ((tgt === null)) {
      return null;
    } else {
      return xaRefCtabOptP(tgt, rtab, (n + 1n));
    }
  } else {
    return null;
  }
}

/**
 * Marks of the unit's own `(type Name ...)` aliases as a table name -> mark, read from the RAW forms (the
 * desugaring rewrites refined aliases into plain ones) under the foreign tables of `ifm`.
 */
export function xaRefExportMarks(forms0: unknown, ifm: unknown): unknown {
  const ft = xaRefForeignTabs(ifm, null, null);
  if (((head(ft) === null) &&
    (tail(ft) === null) &&
    (xaRefNeedsTopP(forms0) === null) &&
    (xaRefCollectCtrAliases(forms0, null, null) === null))) {
    return null;
  } else {
    const bt = xaRefBuildTabs(forms0, ft, xaRefForeignTnames(ifm, null));
    return xaRefExportLoop(forms0, nth(4n, bt), nth(1n, bt), null);
  }
}

/** Worker of `xa-ref-export-marks`. */
export function xaRefExportLoop(forms: unknown, rtab: unknown, tnames: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(xaRefLow(head(f)), "type") &&
      al_truthy(xaAsmProperListP(f)) &&
      al_equal(xaListLen(f), 3n))) {
      const nm = stringDowncase(nth(0n, xaParseTypeHdr(nth(1n, f), "Type error")));
      const mk = xaRefOwnMark(nm, rtab, tnames);
      return xaRefExportLoop(tail(forms), rtab, tnames, ((mk === null) ? acc : xaAvlPut(nm, mk, acc)));
    } else {
      return xaRefExportLoop(tail(forms), rtab, tnames, acc);
    }
  }
}

