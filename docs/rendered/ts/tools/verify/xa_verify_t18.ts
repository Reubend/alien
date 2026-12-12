// [Alien pure view (ts) | 60 fns, 0 structs | 0 effectful]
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * True when `ty` is a top-level refined-element container: (list P), (pvec P), (vec P [N]), (!vec P [N]),
 * (map K P), or (!map K P) where P is a bare refined alias and K mentions no refined alias.
 */
export function xanT18RefContainerAppP(ty: unknown, normAmap: unknown, tpSet: unknown): unknown {
  if ((!(pairp(ty) && al_truthy(xanProperListP(ty)) && symbolp(head(ty))))) {
    return null;
  } else {
    const bs = xanUnbangTypeStr(head(ty));
    const n = xanProperListLen(tail(ty));
    if (((al_equal(bs, "list") || al_equal(bs, "pvec")) && (n === 1n))) {
      return al_bool((!(xanT12TypeRefineIn(head(tail(ty)), normAmap, tpSet) === null)));
    } else if ((al_equal(bs, "vec") && ((n === 1n) || (n === 2n)))) {
      return (
        al_bool((!(xanT12TypeRefineIn(head(tail(ty)), normAmap, tpSet) === null))) &&
        (
          al_bool((n === 1n)) ||
          al_bool((!(al_truthy(xanT12MentionsRefineLoop([nth(2n, ty)], normAmap, tpSet)))))
        )
      );
    } else if ((al_equal(bs, "map") && (n === 2n))) {
      return (
        al_bool((!(al_truthy(xanT12MentionsRefineLoop([head(tail(ty))], normAmap, tpSet))))) &&
        al_bool((!(xanT12TypeRefineIn(nth(2n, ty), normAmap, tpSet) === null)))
      );
    } else {
      return null;
    }
  }
}

/** Expand a validated top-level refined-element container type, keeping its refined element as `(__xan_ref ...)`. */
export function xanT18ExpandContainerType(ty: unknown, normAmap: unknown, tpSet: unknown): unknown {
  const bs = xanUnbangTypeStr(head(ty));
  const n = xanProperListLen(tail(ty));
  if ((al_equal(bs, "map") && (n === 2n))) {
    return xanLetOk(
      (ek(xanExpandType(head(tail(ty)), normAmap, tpSet)))(ev(xanT12ExpandDataArg(nth(2n, ty), normAmap, tpSet))),
      cons(true, [head(ty), ek, ev])
    );
  } else if ((al_equal(bs, "vec") && (n === 2n))) {
    return xanLetOk(
      (ee(xanT12ExpandDataArg(head(tail(ty)), normAmap, tpSet)))(),
      cons(true, [head(ty), ee, nth(2n, ty)])
    );
  } else {
    return xanLetOk((ee(xanT12ExpandDataArg(head(tail(ty)), normAmap, tpSet)))(), cons(true, [head(ty), ee]));
  }
}

/** Convert a container element type to its semantic kind, preserving `(ref ...)` only on top-level containers. */
export function xanT18TypeKindContainerElem(elem: unknown, smap: unknown, dmap: unknown, tpBind: unknown, intarg: unknown): unknown {
  const ref = (al_truthy(intarg) ? null : xanT12FtyRef(elem));
  if ((ref === null)) {
    return xanTypeKindIn(elem, smap, dmap, tpBind, true);
  } else {
    const bk = xanTypeKindIn(head(tail(elem)), smap, dmap, tpBind, null);
    if (((bk === null) || al_truthy(xanKindHasAnyP(bk)))) {
      return null;
    } else {
      return xanT12RefKMake(bk, al_at(ref, 0n), al_at(ref, 1n));
    }
  }
}

/** Return the `(ref base-k binder preds...)` element refinement of a non-utd refined-element container kind, or nil. */
export function xanT18RefContainerElemRef(k: unknown): unknown {
  if ((!pairp(k))) {
    return null;
  } else if ((al_eq(head(k), sym("list")) || al_eq(head(k), sym("vec")) || al_eq(head(k), sym("pvec")))) {
    if (al_truthy(xanT12RefKP(tail(k)))) {
      return tail(k);
    } else {
      return null;
    }
  } else if ((al_eq(head(k), sym("map")) && pairp(tail(k)))) {
    if (al_truthy(xanT12RefKP(tail(tail(k))))) {
      return tail(tail(k));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when `k` is a non-utd container kind carrying a refined element predicate. */
export function xanT18RefContainerKindP(k: unknown): unknown {
  return al_bool((!(xanT18RefContainerElemRef(k) === null)));
}

/** Sound widening from refined containers to their unrefined base containers, plus empty-pvec and empty-map literals. */
export function xanT18ContainerWidenCompatP(actual: unknown, expected: unknown): unknown {
  if ((al_eq(actual, sym("empty-pvec")) &&
    (al_eq(expected, sym("pvec")) || (pairp(expected) && al_eq(head(expected), sym("pvec")))))) {
    return true;
  } else if ((al_eq(actual, sym("empty-map")) &&
    (al_eq(expected, sym("map")) || (pairp(expected) && al_eq(head(expected), sym("map")))))) {
    return true;
  } else if ((!(pairp(actual) && pairp(expected) && al_eq(head(actual), head(expected))))) {
    return null;
  } else if ((al_eq(head(actual), sym("list")) ||
    al_eq(head(actual), sym("vec")) ||
    al_eq(head(actual), sym("pvec")))) {
    return (
      al_truthy(xanT12RefKP(tail(actual)))
        ? (
          (!al_truthy(xanT12RefKP(tail(expected))))
            ? xanKindCompatP(xanT12RefKBase(tail(actual)), tail(expected))
            : null
        )
        : null
    );
  } else if ((al_eq(head(actual), sym("map")) && pairp(tail(actual)) && pairp(tail(expected)))) {
    return (
      al_truthy(xanT12RefKP(tail(tail(actual))))
        ? (
          (!al_truthy(xanT12RefKP(tail(tail(expected)))))
            ? (
              al_truthy(xanKindCompatP(head(tail(actual)), head(tail(expected))))
                ? (
                  al_truthy(xanKindCompatP(head(tail(expected)), head(tail(actual))))
                    ? xanKindCompatP(xanT12RefKBase(tail(tail(actual))), tail(tail(expected)))
                    : null
                )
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

/** True when a validated value kind `vk` can satisfy refinement base kind `base-k` (including exint -> int with fix61). */
// local
function xanT18ElemBaseOkP(vk: unknown, baseK: unknown): unknown {
  return (
    (!al_truthy(xanUtdP(vk)))
      ? al_or(xanKindCompatP(vk, baseK), () => (al_eq(baseK, sym("int")) && al_eq(vk, sym("exint"))))
      : null
  );
}

/** Prove that validated term `(vid, vk)` satisfies element refinement `ref-k` (base kind, fix61 if i64, and predicates). */
export function xanT18ProveElemRef(refK: unknown, vid: unknown, vk: unknown, st: unknown, genv: unknown, desc: unknown): unknown {
  const baseK = xanT12RefKBase(refK);
  const ref = xanT12RefKRef(refK);
  if (al_truthy(xanUtdP(vk))) {
    return cons(
      null,
      ("Unvalidated value cannot satisfy element refinement in " + desc + ": got " + al_str(vk))
    );
  } else if ((!(al_truthy(xanT18ElemBaseOkP(vk, baseK))))) {
    return cons(
      null,
      ("Element type mismatch in " + desc + ": expected " + al_str(baseK) + ", got " + al_str(vk))
    );
  } else {
    return xanLetOk(
      (s1(
        (
          al_eq(baseK, sym("int"))
            ? xanVcProveRange(st, vid, xanFxMin(), xanFxMax(), (desc + " i64 fix61"))
            : cons(true, st)
        )
      ))(
        s2(
          xanVcProvePredsOnSt(
            al_at(ref, 1n),
            mapPut(new Map(), al_at(ref, 0n), cons(vid, baseK)),
            xanStEvOff(s1),
            genv,
            desc
          )
        )
      ),
      cons(true, xanStEvRestore(s2, s1))
    );
  }
}

/** Assume element refinement `ref-k` on term `vid` (fix61 range if i64, plus all predicates); returns `(cons t sts)`. */
export function xanT18AssumeElemRef(refK: unknown, vid: unknown, st: unknown, genv: unknown): unknown {
  const baseK = xanT12RefKBase(refK);
  const ref = xanT12RefKRef(refK);
  const s1 = (al_eq(baseK, sym("int")) ? xanStAssumeRange(st, vid, xanFxMin(), xanFxMax()) : st);
  return xanLetOk(
    (sts(
      xanVcAssumePreds(
        al_at(ref, 1n),
        mapPut(new Map(), al_at(ref, 0n), cons(vid, baseK)),
        [xanStEvOff(s1)],
        genv
      )
    ))(),
    cons(true, xanStEvRestoreList(sts, s1, null))
  );
}

/** Prove `exp-ref` on term `eid` across every state in `sts`, returning total `(vc-delta . cert-delta)`. */
// local
function xanT18ProveRefOnSts(expRef: unknown, eid: unknown, ek: unknown, sts: unknown, genv: unknown, desc: unknown, vcAcc: unknown, certAcc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, cons(vcAcc, certAcc));
  } else {
    const s = head(sts);
    return xanLetOk(
      (s1(xanT18ProveElemRef(expRef, eid, ek, s, genv, desc)))(),
      xanT18ProveRefOnSts(expRef, eid, ek, tail(sts), genv, desc, al_wrap((vcAcc + al_wrap((al_at(s1, 6n) - al_at(s, 6n))))), al_wrap((certAcc + al_wrap((al_at(s1, 7n) - al_at(s, 7n))))))
    );
  }
}

/** Universally prove `forall e. actual-ref(e) => exp-ref(e)` without polluting `st` with the quantified witness. */
export function xanT18ProveRefImplies(actualRef: unknown, expRef: unknown, st: unknown, genv: unknown, desc: unknown): unknown {
  if (al_equal(actualRef, expRef)) {
    return cons(true, st);
  } else {
    const ab = xanT12RefKBase(actualRef);
    const eb = xanT12RefKBase(expRef);
    if ((!(al_truthy(xanT18ElemBaseOkP(ab, eb))))) {
      return cons(
        null,
        ("Container element refinement base mismatch in " + desc + ": expected " + al_str(eb) + ", got " + al_str(ab))
      );
    } else {
      const ar = xanStAllocFresh(st, [sym("var"), "__xan_elem", xanT12TermKindView(ab)]);
      const eid = head(ar);
      return xanLetOk(
        (sts(xanT18AssumeElemRef(actualRef, eid, tail(ar), genv)))(dc(xanT18ProveRefOnSts(expRef, eid, ab, sts, genv, desc, 0n, 0n))),
        cons(true, xanStBumpVc(st, head(dc), tail(dc)))
      );
    }
  }
}

/** Infer the validated kind of an element term ID inside a known finite container, failing on any `utd-arg` tag. */
// local
function xanT18KnownElemKind(eid: unknown, fallbackK: unknown, st: unknown): unknown {
  if (al_truthy(xanT12EvUtdArgP(eid, st))) {
    return xanUtdKind(fallbackK);
  } else {
    const tk = xanTermKind(eid, al_at(st, 1n));
    if ((tk === null)) {
      return fallbackK;
    } else {
      return tk;
    }
  }
}

/** Prove `ref-k` on every term ID in a finite element list from a known container construction. */
// local
function xanT18ProveKnownElems(eids: unknown, fallbackK: unknown, refK: unknown, st: unknown, genv: unknown, desc: unknown): unknown {
  if ((eids === null)) {
    return cons(true, st);
  } else {
    const eid = head(eids);
    const ek = xanT18KnownElemKind(eid, fallbackK, st);
    return xanLetOk(
      (s1(xanT18ProveElemRef(refK, eid, ek, st, genv, desc)))(),
      xanT18ProveKnownElems(tail(eids), fallbackK, refK, s1, genv, desc)
    );
  }
}

/** Walk a finite container term DAG in `st` and prove `ref-k` on every element; fails closed on opaque terms. */
// local
function xanT18WalkKnownContainer(vid: unknown, ak: unknown, expK: unknown, refK: unknown, st: unknown, genv: unknown, desc: unknown, fuel: unknown): unknown {
  if (((fuel <= 0n) || (!((al_at(st, 1n)).has(vid))))) {
    return cons(
      null,
      ("Cannot discharge element refinement in " + desc + ": container has unrefined type " + al_str(ak))
    );
  } else {
    const d = ((al_at(st, 1n)).get(vid) ?? null);
    const tag = al_at(d, 0n);
    const op = (al_eq(tag, sym("app")) ? al_at(d, 1n) : null);
    const cargs = (al_eq(tag, sym("app")) ? al_at(d, 2n) : null);
    const baseK = xanT12RefKBase(refK);
    const nf = al_wrap((fuel - 1n));
    if ((!(al_eq(tag, sym("app"))))) {
      return cons(
        null,
        ("Cannot discharge element refinement in " + desc + ": unknown container of unrefined type " + al_str(ak))
      );
    } else if ((al_eq(head(expK), sym("list")) &&
      pairp(op) &&
      al_eq(head(op), sym("lit")) &&
      al_eq(tail(op), null))) {
      return cons(true, st);
    } else if ((al_eq(head(expK), sym("list")) && al_eq(op, sym("cons")) && (xanProperListLen(cargs) === 2n))) {
      const hid = nth(0n, cargs);
      const tid = nth(1n, cargs);
      const hk = xanT18KnownElemKind(hid, baseK, st);
      return xanLetOk(
        (s1(xanT18ProveElemRef(refK, hid, hk, st, genv, desc)))(),
        xanT18WalkKnownContainer(tid, ak, expK, refK, s1, genv, desc, nf)
      );
    } else if ((al_eq(head(expK), sym("list")) && al_eq(op, sym("cdr")) && (xanProperListLen(cargs) === 1n))) {
      return xanT18WalkKnownContainer(head(cargs), ak, expK, refK, st, genv, desc, nf);
    } else if ((al_eq(head(expK), sym("vec")) && (al_eq(op, sym("vec")) || al_eq(op, sym("tuple"))))) {
      return xanT18ProveKnownElems(cargs, baseK, refK, st, genv, desc);
    } else if ((al_eq(head(expK), sym("vec")) &&
      al_eq(op, sym("vec-make")) &&
      (xanProperListLen(cargs) === 2n))) {
      return xanT18ProveKnownElems([nth(1n, cargs)], baseK, refK, st, genv, desc);
    } else if ((al_eq(head(expK), sym("vec")) && al_eq(op, sym("vec-set")) && (xanProperListLen(cargs) === 3n))) {
      return xanLetOk(
        (s1(xanT18WalkKnownContainer(nth(0n, cargs), ak, expK, refK, st, genv, desc, nf)))(),
        xanT18ProveKnownElems([nth(2n, cargs)], baseK, refK, s1, genv, desc)
      );
    } else if ((al_eq(head(expK), sym("pvec")) && al_eq(op, sym("pvec-empty")))) {
      return cons(true, st);
    } else if ((al_eq(head(expK), sym("pvec")) &&
      al_eq(op, sym("pvec-push")) &&
      (xanProperListLen(cargs) === 2n))) {
      return xanLetOk(
        (s1(xanT18WalkKnownContainer(nth(0n, cargs), ak, expK, refK, st, genv, desc, nf)))(),
        xanT18ProveKnownElems([nth(1n, cargs)], baseK, refK, s1, genv, desc)
      );
    } else if ((al_eq(head(expK), sym("pvec")) &&
      al_eq(op, sym("pvec-set")) &&
      (xanProperListLen(cargs) === 3n))) {
      return xanLetOk(
        (s1(xanT18WalkKnownContainer(nth(0n, cargs), ak, expK, refK, st, genv, desc, nf)))(),
        xanT18ProveKnownElems([nth(2n, cargs)], baseK, refK, s1, genv, desc)
      );
    } else if ((al_eq(head(expK), sym("map")) && al_eq(op, sym("map-empty")))) {
      return cons(true, st);
    } else if ((al_eq(head(expK), sym("map")) && al_eq(op, sym("map-put")) && (xanProperListLen(cargs) === 3n))) {
      const kk = head(tail(expK));
      const akK = xanT18KnownElemKind(nth(1n, cargs), head(tail(expK)), st);
      if ((!(al_truthy(xanKindCompatP(akK, kk))))) {
        return cons(
          null,
          ("Map key type mismatch in " + desc + ": expected " + al_str(kk) + ", got " + al_str(akK))
        );
      } else {
        return xanLetOk(
          (s1(xanT18WalkKnownContainer(nth(0n, cargs), ak, expK, refK, st, genv, desc, nf)))(),
          xanT18ProveKnownElems([nth(2n, cargs)], baseK, refK, s1, genv, desc)
        );
      }
    } else if ((al_eq(head(expK), sym("map")) && al_eq(op, sym("map-del")) && (xanProperListLen(cargs) === 2n))) {
      return xanT18WalkKnownContainer(nth(0n, cargs), ak, expK, refK, st, genv, desc, nf);
    } else {
      return cons(
        null,
        ("Cannot discharge element refinement in " + desc + ": container has unrefined type " + al_str(ak))
      );
    }
  }
}

/** True when non-utd `ak` has the same outer container shape (and map key kind) as refined container `exp-k`. */
// local
function xanT18SameOuterContainerP(ak: unknown, expK: unknown): unknown {
  if (al_eq(head(expK), sym("list"))) {
    return xanListKindP(ak);
  } else if (al_eq(head(expK), sym("vec"))) {
    return al_or(xanVecKindP(ak), () => xanTupleKindP(ak));
  } else if (al_eq(head(expK), sym("pvec"))) {
    return (
      al_eq(ak, sym("pvec")) ||
      (al_eq(ak, sym("empty-pvec")) || (pairp(ak) && al_eq(head(ak), sym("pvec"))))
    );
  } else if (al_eq(head(expK), sym("map"))) {
    return (
      al_eq(ak, sym("empty-map"))
        ? true
        : (
          pairp(ak)
            ? (
              al_eq(head(ak), sym("map"))
                ? (
                  pairp(tail(ak))
                    ? (
                      al_truthy(xanKindCompatP(head(tail(ak)), head(tail(expK))))
                        ? xanKindCompatP(head(tail(expK)), head(tail(ak)))
                        : null
                    )
                    : null
                )
                : null
            )
            : null
        )
    );
  } else {
    return null;
  }
}

/** Discharge a refined-element container obligation at a call site or return; returns `(cons t (cons st1 kind))`. */
export function xanT18CheckContainerArg(aid: unknown, ak: unknown, pk: unknown, st: unknown, genv: unknown, desc: unknown): unknown {
  const expRef = xanT18RefContainerElemRef(pk);
  if ((expRef === null)) {
    return cons(true, cons(st, ak));
  } else if (al_truthy(xanUtdP(ak))) {
    return cons(null, ("Unvalidated container cannot satisfy refined container " + al_str(pk) + " in " + desc));
  } else if (al_equal(ak, pk)) {
    return cons(true, cons(st, pk));
  } else if ((al_eq(head(pk), sym("list")) && (al_eq(ak, sym("empty-list")) || al_eq(ak, sym("null"))))) {
    return cons(true, cons(st, pk));
  } else if ((al_eq(head(pk), sym("pvec")) && al_eq(ak, sym("empty-pvec")))) {
    return cons(true, cons(st, pk));
  } else if ((al_eq(head(pk), sym("map")) && al_eq(ak, sym("empty-map")))) {
    return cons(true, cons(st, pk));
  } else if ((!(al_truthy(xanT18SameOuterContainerP(ak, pk))))) {
    return cons(null, ("Type mismatch in " + desc + ": expected " + al_str(pk) + ", got " + al_str(ak)));
  } else if (al_truthy(xanT18RefContainerKindP(ak))) {
    return xanLetOk(
      (s1(xanT18ProveRefImplies(xanT18RefContainerElemRef(ak), expRef, st, genv, desc)))(),
      cons(true, cons(s1, pk))
    );
  } else {
    return xanLetOk(
      (s1(xanT18WalkKnownContainer(aid, ak, pk, expRef, st, genv, desc, 64n)))(),
      cons(true, cons(s1, pk))
    );
  }
}

/** Discharge refined-element container arguments across a call site, returning `(cons t (cons st1 upgraded-aks))`. */
export function xanT18CheckContainerArgs(aids: unknown, aks: unknown, pkinds: unknown, st: unknown, genv: unknown, fname: unknown, acc: unknown): unknown {
  if (((aids === null) || (aks === null) || (pkinds === null))) {
    return cons(true, cons(st, xanAppendFast(reverse(acc), aks)));
  } else {
    return xanLetOk(
      (r(xanT18CheckContainerArg(head(aids), head(aks), head(pkinds), st, genv, ("call to " + al_str(fname)))))(),
      xanT18CheckContainerArgs(tail(aids), tail(aks), tail(pkinds), head(r), genv, fname, cons(tail(r), acc))
    );
  }
}

/** Discharge a refined-element container return value before `xan-vc-check-ret-value`; returns `(cons t (cons st1 rk1))`. */
export function xanT18CheckContainerRet(rid: unknown, rk: unknown, retK: unknown, st: unknown, genv: unknown, nm: unknown): unknown {
  const effRet = xanUnwrapSingleVal(retK);
  const effRk = xanUnwrapSingleVal(rk);
  if ((!al_truthy(xanT18RefContainerKindP(effRet)))) {
    return cons(true, cons(st, rk));
  } else {
    return xanT18CheckContainerArg(rid, effRk, effRet, st, genv, ("return of " + nm));
  }
}

/** Record an `utd-arg` fact when an unvalidated element is stored into a container so DAG walking never launders it. */
// local
function xanT18MarkUtdElem(st: unknown, eid: unknown, ek: unknown): unknown {
  if (al_truthy(xanUtdP(ek))) {
    return xanStAddEvFact(st, sym("utd-arg"), [eid]);
  } else {
    return st;
  }
}

/** Helper building a cons term with exact `vlen(cons) = vlen(tl) + 1`. */
// local
function xanT18MkConsBr(hid: unknown, tid: unknown, lk: unknown, st: unknown): unknown {
  const ar = xanStApp(st, "cons", sym("cons"), [hid, tid], lk);
  const cid = head(ar);
  const l1 = xanStVlen(tail(ar), tid);
  const l2 = xanStVlen(tail(l1), cid);
  const s3 = xanStAddEqInt(
    tail(l2),
    xanLinSub(xanLinVar(head(l2)), xanLinAdd(xanLinVar(head(l1)), xanLinConst(1n)))
  );
  return [cid, lk, s3];
}

/** Evaluate `cons` branches when either `exp-k` or a tail has a refined list kind. */
export function xanT18EvalConsBrs(brs: unknown, expK: unknown, genv: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const hid = nth(0n, al_at(b, 0n));
    const tid = nth(1n, al_at(b, 0n));
    const hk = nth(0n, al_at(b, 1n));
    const tk = nth(1n, al_at(b, 1n));
    const st = al_at(b, 2n);
    const expRef = ((pairp(expK) && al_eq(head(expK), sym("list"))) ? xanT18RefContainerElemRef(expK) : null);
    const tlRef = ((pairp(tk) && al_eq(head(tk), sym("list"))) ? xanT18RefContainerElemRef(tk) : null);
    if ((!(expRef === null))) {
      return xanLetOk(
        (tr(xanT18CheckContainerArg(tid, tk, expK, st, genv, "cons tail")))(s2(xanT18ProveElemRef(expRef, hid, hk, head(tr), genv, "cons element"))),
        xanT18EvalConsBrs(tail(brs), expK, genv, cons(xanT18MkConsBr(hid, tid, expK, s2), acc))
      );
    } else if ((!(tlRef === null))) {
      const baseK = xanT12RefKBase(tlRef);
      const widenExp = (pairp(expK) && (al_eq(head(expK), sym("list")) && al_bool((expRef === null))));
      if (al_truthy(widenExp)) {
        if ((!(al_truthy(xanKindCompatP(xanStripUtd(hk), tail(expK)))))) {
          return cons(null, ("cons element type mismatch: expected " + al_str(tail(expK)) + ", got " + al_str(hk)));
        } else {
          const s0 = xanT18MarkUtdElem(st, hid, hk);
          return xanT18EvalConsBrs(tail(brs), expK, genv, cons(xanT18MkConsBr(hid, tid, expK, s0), acc));
        }
      } else {
        const pr = xanT18ProveElemRef(tlRef, hid, hk, st, genv, "cons element");
        if (al_truthy(head(pr))) {
          return xanT18EvalConsBrs(tail(brs), expK, genv, cons(xanT18MkConsBr(hid, tid, tk, tail(pr)), acc));
        } else if ((!(al_truthy(xanKindCompatP(xanStripUtd(hk), baseK))))) {
          return cons(null, ("cons element type mismatch: expected " + al_str(baseK) + ", got " + al_str(hk)));
        } else {
          const s0 = xanT18MarkUtdElem(st, hid, hk);
          return xanT18EvalConsBrs(tail(brs), expK, genv, cons(xanT18MkConsBr(hid, tid, cons(sym("list"), baseK), s0), acc));
        }
      }
    } else {
      return xanLetOk(
        (one(xanVcEvalConsBrs([b], expK, null)))(),
        (() => {
          const ob = head(one);
          return xanT18EvalConsBrs(tail(brs), expK, genv, cons([al_at(ob, 0n), al_at(ob, 1n), xanT18MarkUtdElem(al_at(ob, 2n), hid, hk)], acc));
        })()
      );
    }
  }
}

/** Prove `ref-k` on every element of a `(vec e1 ... eN)` call into expected refined `(vec . ref-k)`. */
// local
function xanT18ProveVecElems(aids: unknown, aks: unknown, refK: unknown, st: unknown, genv: unknown): unknown {
  if ((aids === null)) {
    return cons(true, st);
  } else {
    return xanLetOk(
      (s1(xanT18ProveElemRef(refK, head(aids), head(aks), st, genv, "vec element")))(),
      xanT18ProveVecElems(tail(aids), tail(aks), refK, s1, genv)
    );
  }
}

/** Build `(vec e1 ... eN)` branches when `target-k` is a refined `(vec . ref-k)`. */
// local
function xanT18EvalVecCtorRefBrs(brs: unknown, targetK: unknown, refK: unknown, genv: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const aids = al_at(b, 0n);
    const aks = al_at(b, 1n);
    const st = al_at(b, 2n);
    const n = xanProperListLen(aids);
    return xanLetOk(
      (s1(xanT18ProveVecElems(aids, aks, refK, st, genv)))(),
      (() => {
        const ar = xanStApp(s1, "vec", sym("vec"), aids, targetK);
        return xanT18EvalVecCtorRefBrs(tail(brs), targetK, refK, genv, cons([head(ar), targetK, xanStAssumeVlen(tail(ar), head(ar), n)], acc));
      })()
    );
  }
}

/** Evaluate `(vec e1 ... eN)` against expected refined `(vec . ref-k)`. */
export function xanT18EvalVecCtorRef(args: unknown, env: unknown, st: unknown, genv: unknown, targetK: unknown): unknown {
  const refK = tail(targetK);
  const baseK = xanT12RefKBase(refK);
  const alen = xanProperListLen(args);
  return xanLetOk(
    (ar(xanVcEvalArgsTyped(args, xanRepeatKind(alen, baseK, null), env, st, genv)))(),
    xanT18EvalVecCtorRefBrs(ar, targetK, refK, genv, null)
  );
}

/** Evaluate quoted elements of `#(e1 ...)` against expected refined `(vec . ref-k)`. */
// local
function xanT18EvalVecLitRefLoop(els: unknown, baseK: unknown, refK: unknown, st: unknown, genv: unknown, acc: unknown): unknown {
  if ((els === null)) {
    return cons(true, cons(reverse(acc), st));
  } else {
    return xanLetOk(
      (r(xanVcEvalVecLitDatum(head(els), baseK, st)))(s2(xanT18ProveElemRef(refK, head(r), baseK, tail(r), genv, "vector literal element"))),
      xanT18EvalVecLitRefLoop(tail(els), baseK, refK, s2, genv, cons(head(r), acc))
    );
  }
}

/** Evaluate `#(e1 ...)` literal when expected kind is refined `(vec . ref-k)`. */
export function xanT18EvalVecLitRef(st: unknown, els: unknown, targetK: unknown, genv: unknown): unknown {
  const refK = tail(targetK);
  const baseK = xanT12RefKBase(refK);
  const n = xanProperListLen(els);
  return xanLetOk(
    (er(xanT18EvalVecLitRefLoop(els, baseK, refK, st, genv, null)))(),
    (() => {
      const ar = xanStApp(tail(er), "vec", sym("vec"), head(er), targetK);
      return cons(true, [[head(ar), targetK, xanStAssumeVlen(tail(ar), head(ar), n)]]);
    })()
  );
}

/** Evaluate `(vec-make n init)` with cap `[0, 33554432]` and element refinement proof when expected. */
// local
function xanT18EvalVecMakeBrs(brs: unknown, expK: unknown, genv: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const nid = nth(0n, al_at(b, 0n));
    const vid = nth(1n, al_at(b, 0n));
    const nk = nth(0n, al_at(b, 1n));
    const vk = nth(1n, al_at(b, 1n));
    const st = al_at(b, 2n);
    const expRef = ((pairp(expK) && al_eq(head(expK), sym("vec"))) ? xanT18RefContainerElemRef(expK) : null);
    if ((!(al_eq(nk, sym("int"))))) {
      return cons(null, ("vec-make size must be i64, got " + al_str(nk)));
    } else {
      return xanLetOk(
        (s1(xanVcProveRange(st, nid, 0n, 33554432n, "vec-make length cap")))(),
        (
          (!(expRef === null))
            ? xanLetOk(
              (s2(xanT18ProveElemRef(expRef, vid, vk, s1, genv, "vec-make element")))(),
              (() => {
                const ar = xanStApp(s2, "vec-make", sym("vec-make"), [nid, vid], expK);
                const lr = xanStVlen(tail(ar), head(ar));
                const s3 = xanStAddEqInt(tail(lr), xanLinSub(xanLinVar(head(lr)), xanLinVar(nid)));
                return xanT18EvalVecMakeBrs(tail(brs), expK, genv, cons([head(ar), expK, s3], acc));
              })()
            )
            : (() => {
              const ek = ((pairp(expK) && al_eq(head(expK), sym("vec"))) ? tail(expK) : xanStripUtd(vk));
              const rk = cons(sym("vec"), ek);
              const s2 = xanT18MarkUtdElem(s1, vid, vk);
              const ar = xanStApp(s2, "vec-make", sym("vec-make"), [nid, vid], rk);
              const lr = xanStVlen(tail(ar), head(ar));
              const s3 = xanStAddEqInt(tail(lr), xanLinSub(xanLinVar(head(lr)), xanLinVar(nid)));
              return xanT18EvalVecMakeBrs(tail(brs), expK, genv, cons([head(ar), rk, s3], acc));
            })()
        )
      );
    }
  }
}

/** Evaluate `(vec-ref v i)` / `(at v i)` on refined `(vec . ref-k)`, yielding validated `base-k` with `ref-k` assumed. */
export function xanT18EvalVecRefBr(vId: unknown, iId: unknown, refK: unknown, st: unknown, genv: unknown): unknown {
  const baseK = xanT12RefKBase(refK);
  const lr = xanStVlen(st, vId);
  const lid = head(lr);
  const s1 = tail(lr);
  return xanLetOk(
    (r2(xanVcProveLe(s1, xanLinVarC(iId, -1n), "vec-ref index >= 0")))(r3(xanVcProveLe(r2, xanLinLt(iId, lid), "vec-ref index < len"))),
    (() => {
      const ar = xanStApp(r3, "vref:vec", cons(sym("vref"), sym("vec")), [vId, iId], baseK);
      return xanLetOk(
        (sts(xanT18AssumeElemRef(refK, head(ar), tail(ar), genv)))(),
        cons(true, xanVcStsToBrs(sts, head(ar), baseK, null))
      );
    })()
  );
}

/** Evaluate `(vec-ref v i)` / `(at v i)` over argument branches, supporting refined `(vec . ref-k)` and plain vec/tuple. */
// local
function xanT18EvalVecRefBrs(op: unknown, brs: unknown, genv: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const ids = al_at(b, 0n);
    const ks = al_at(b, 1n);
    const st = al_at(b, 2n);
    if ((!(xanProperListLen(ids) === 2n))) {
      return cons(null, (al_str(op) + " requires 2 args"));
    } else {
      const k0 = nth(0n, ks);
      const k1 = nth(1n, ks);
      const refK = ((pairp(k0) && al_eq(head(k0), sym("vec"))) ? xanT18RefContainerElemRef(k0) : null);
      if ((!(refK === null))) {
        if ((!(al_eq(k1, sym("int"))))) {
          return cons(null, (al_str(op) + " requires int index, got " + al_str(k1)));
        } else {
          return xanLetOk(
            (rbs(xanT18EvalVecRefBr(nth(0n, ids), nth(1n, ids), refK, st, genv)))(),
            xanT18EvalVecRefBrs(op, tail(brs), genv, xanRevAppend(rbs, acc))
          );
        }
      } else {
        return xanLetOk(
          (br(xanVcVecOpRefBr(sym("vec-ref"), ids, ks, st, 2n)))(),
          xanT18EvalVecRefBrs(op, tail(brs), genv, cons(br, acc))
        );
      }
    }
  }
}

/** Evaluate `(vec-set v i val)` / `(put v i val)` on a vector, proving index bounds and element refinement. */
// local
function xanT18EvalVecSetOne(vId: unknown, iId: unknown, xId: unknown, vk: unknown, ik: unknown, xk: unknown, st: unknown, genv: unknown, op: unknown): unknown {
  if ((!(pairp(vk) && al_eq(head(vk), sym("vec"))))) {
    return cons(null, (al_str(op) + " requires parameterized (vec T), got " + al_str(vk)));
  } else if ((!(al_eq(ik, sym("int"))))) {
    return cons(null, (al_str(op) + " requires i64 index, got " + al_str(ik)));
  } else {
    const ek = tail(vk);
    const refK = xanT18RefContainerElemRef(vk);
    const lr = xanStVlen(st, vId);
    const lid = head(lr);
    const s1 = tail(lr);
    return xanLetOk(
      (r1(xanVcProveLe(s1, xanLinVarC(iId, -1n), (al_str(op) + " index >= 0"))))(r2(xanVcProveLe(r1, xanLinLt(iId, lid), (al_str(op) + " index < len")))),
      ((!(refK === null)) ? xanLetOk(
        (r3(xanT18ProveElemRef(refK, xId, xk, r2, genv, (al_str(op) + " element"))))(),
        (() => {
          const ar = xanStApp(r3, "vec-set", sym("vec-set"), [vId, iId, xId], vk);
          const nid = head(ar);
          const nlr = xanStVlen(tail(ar), nid);
          const s4 = xanStAddEqInt(tail(nlr), xanLinSub(xanLinVar(head(nlr)), xanLinVar(lid)));
          const vr = xanStApp(s4, "vref:vec", cons(sym("vref"), sym("vec")), [nid, iId], xanT12RefKBase(refK));
          const s5 = xanStAddTeq(tail(vr), head(vr), xId);
          return cons(true, [nid, vk, s5]);
        })()
      ) : ((!(al_truthy(xanKindGuardCompatP(xk, ek, true)))) ? cons(null, (al_str(op) + " element type mismatch: expected " + al_str(ek) + ", got " + al_str(xk))) : xanLetOk(
        (r3(
          (
            (al_eq(xk, sym("int")) && (al_eq(ek, sym("int")) || al_truthy(xanKindOptOrUnionHasIntP(ek))))
              ? xanVcProveRange(r2, xId, xanFxMin(), xanFxMax(), (al_str(op) + " i64 fix61"))
              : cons(true, r2)
          )
        ))(),
        (() => {
          const r3b = xanT18MarkUtdElem(r3, xId, xk);
          const ar = xanStApp(r3b, "vec-set", sym("vec-set"), [vId, iId, xId], vk);
          const nid = head(ar);
          const nlr = xanStVlen(tail(ar), nid);
          const s4 = xanStAddEqInt(tail(nlr), xanLinSub(xanLinVar(head(nlr)), xanLinVar(lid)));
          return cons(true, [nid, vk, s4]);
        })()
      )))
    );
  }
}

/** Evaluate `vec-set` across all argument branches. */
// local
function xanT18EvalVecSetBrs(brs: unknown, genv: unknown, op: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const ids = al_at(b, 0n);
    const ks = al_at(b, 1n);
    const st = al_at(b, 2n);
    if ((!(xanProperListLen(ids) === 3n))) {
      return cons(null, (al_str(op) + " requires 3 args"));
    } else {
      return xanLetOk(
        (br(xanT18EvalVecSetOne(nth(0n, ids), nth(1n, ids), nth(2n, ids), nth(0n, ks), nth(1n, ks), nth(2n, ks), st, genv, op)))(),
        xanT18EvalVecSetBrs(tail(brs), genv, op, cons(br, acc))
      );
    }
  }
}

/** Evaluate `car`, `cdr`, or `nth` on refined-element lists (failing closed on unrefined lists or unproven bounds). */
// local
function xanT18EvalListOpBrs(op: unknown, brs: unknown, genv: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const ids = al_at(b, 0n);
    const ks = al_at(b, 1n);
    const st = al_at(b, 2n);
    if ((al_eq(op, sym("car")) || al_eq(op, sym("cdr")))) {
      const xsId = nth(0n, ids);
      const lk = nth(0n, ks);
      const refK = ((pairp(lk) && al_eq(head(lk), sym("list"))) ? xanT18RefContainerElemRef(lk) : null);
      if ((refK === null)) {
        return cons(null, ("Unsupported or unmodeled op in verified contract/body: (" + al_str(op) + " ...)"));
      } else {
        const lr = xanStVlen(st, xsId);
        const lid = head(lr);
        const s1 = tail(lr);
        return xanLetOk(
          (s2(
            xanVcProveLe(
              s1,
              xanLinAdd(xanLinVarC(lid, -1n), xanLinConst(1n)),
              (al_str(op) + " requires non-empty list")
            )
          ))(),
          (() => {
            const d = ((al_at(s2, 1n)).has(xsId) ? ((al_at(s2, 1n)).get(xsId) ?? null) : null);
            if (al_eq(op, sym("car"))) {
              const baseK = xanT12RefKBase(refK);
              const hr = (
                ((!(d === null)) && al_eq(al_at(d, 0n), sym("app")) && al_eq(al_at(d, 1n), sym("cons")))
                  ? cons(nth(0n, al_at(d, 2n)), s2)
                  : xanStApp(s2, "car", sym("car"), [xsId], baseK)
              );
              return xanLetOk(
                (sts(xanT18AssumeElemRef(refK, head(hr), tail(hr), genv)))(),
                xanT18EvalListOpBrs(op, tail(brs), genv, xanRevAppend(xanVcStsToBrs(sts, head(hr), baseK, null), acc))
              );
            } else {
              const tr = (
                ((!(d === null)) && al_eq(al_at(d, 0n), sym("app")) && al_eq(al_at(d, 1n), sym("cons")))
                  ? cons(nth(1n, al_at(d, 2n)), s2)
                  : xanStApp(s2, "cdr", sym("cdr"), [xsId], lk)
              );
              const tid = head(tr);
              const nlr = xanStVlen(tail(tr), tid);
              const s3 = xanStAddEqInt(
                tail(nlr),
                xanLinSub(xanLinVar(head(nlr)), xanLinAdd(xanLinVar(lid), xanLinConst(-1n)))
              );
              return xanT18EvalListOpBrs(op, tail(brs), genv, cons([tid, lk, s3], acc));
            }
          })()
        );
      }
    } else {
      const iId = nth(0n, ids);
      const xsId = nth(1n, ids);
      const ik = nth(0n, ks);
      const lk = nth(1n, ks);
      const refK = ((pairp(lk) && al_eq(head(lk), sym("list"))) ? xanT18RefContainerElemRef(lk) : null);
      if ((refK === null)) {
        return cons(null, "Unsupported or unmodeled op in verified contract/body: (nth ...)");
      } else if ((!(al_eq(ik, sym("int"))))) {
        return cons(null, ("nth requires i64 index, got " + al_str(ik)));
      } else {
        const baseK = xanT12RefKBase(refK);
        const lr = xanStVlen(st, xsId);
        const lid = head(lr);
        const s1 = tail(lr);
        return xanLetOk(
          (r1(xanVcProveLe(s1, xanLinVarC(iId, -1n), "nth index >= 0")))(r2(xanVcProveLe(r1, xanLinLt(iId, lid), "nth index < len"))),
          (() => {
            const ar = xanStApp(r2, "nth", sym("nth"), [iId, xsId], baseK);
            return xanLetOk(
              (sts(xanT18AssumeElemRef(refK, head(ar), tail(ar), genv)))(),
              xanT18EvalListOpBrs(op, tail(brs), genv, xanRevAppend(xanVcStsToBrs(sts, head(ar), baseK, null), acc))
            );
          })()
        );
      }
    }
  }
}

/** Evaluate `pvec-len`, `pvec-ref`, `pvec-set`, `pvec-push` over argument branches. */
// local
function xanT18EvalPvecOpBrs(op: unknown, brs: unknown, expK: unknown, genv: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const ids = al_at(b, 0n);
    const ks = al_at(b, 1n);
    const st = al_at(b, 2n);
    if (al_eq(op, sym("pvec-len"))) {
      const pk = nth(0n, ks);
      if ((!(al_eq(pk, sym("pvec")) ||
        al_eq(pk, sym("empty-pvec")) ||
        (pairp(pk) && al_eq(head(pk), sym("pvec")))))) {
        return cons(null, ("pvec-len requires pvec, got " + al_str(pk)));
      } else {
        const lr = xanStVlen(st, nth(0n, ids));
        return xanT18EvalPvecOpBrs(op, tail(brs), expK, genv, cons([head(lr), sym("int"), tail(lr)], acc));
      }
    } else if (al_eq(op, sym("pvec-ref"))) {
      const pvId = nth(0n, ids);
      const iId = nth(1n, ids);
      const pk = nth(0n, ks);
      const ik = nth(1n, ks);
      const refK = ((pairp(pk) && al_eq(head(pk), sym("pvec"))) ? xanT18RefContainerElemRef(pk) : null);
      if ((!(pairp(pk) && al_eq(head(pk), sym("pvec")) && al_eq(ik, sym("int"))))) {
        return cons(null, ("pvec-ref requires (pvec T) and i64 index, got " + al_str(pk) + " and " + al_str(ik)));
      } else {
        const lr = xanStVlen(st, pvId);
        const lid = head(lr);
        const s1 = tail(lr);
        return xanLetOk(
          (r1(xanVcProveLe(s1, xanLinVarC(iId, -1n), "pvec-ref index >= 0")))(r2(xanVcProveLe(r1, xanLinLt(iId, lid), "pvec-ref index < len"))),
          (
            (!(refK === null))
              ? (() => {
                const baseK = xanT12RefKBase(refK);
                const ar = xanStApp(r2, "vref:pvec", cons(sym("vref"), sym("pvec")), [pvId, iId], baseK);
                return xanLetOk(
                  (sts(xanT18AssumeElemRef(refK, head(ar), tail(ar), genv)))(),
                  xanT18EvalPvecOpBrs(op, tail(brs), expK, genv, xanRevAppend(xanVcStsToBrs(sts, head(ar), baseK, null), acc))
                );
              })()
              : (() => {
                const ar = xanStApp(r2, "vref:pvec", cons(sym("vref"), sym("pvec")), [pvId, iId], tail(pk));
                return xanT18EvalPvecOpBrs(op, tail(brs), expK, genv, cons([head(ar), xanUtdKind(tail(pk)), tail(ar)], acc));
              })()
          )
        );
      }
    } else if (al_eq(op, sym("pvec-set"))) {
      const pvId = nth(0n, ids);
      const iId = nth(1n, ids);
      const xId = nth(2n, ids);
      const pk = nth(0n, ks);
      const ik = nth(1n, ks);
      const xk = nth(2n, ks);
      const refK = ((pairp(pk) && al_eq(head(pk), sym("pvec"))) ? xanT18RefContainerElemRef(pk) : null);
      if ((!(pairp(pk) && al_eq(head(pk), sym("pvec")) && al_eq(ik, sym("int"))))) {
        return cons(null, ("pvec-set requires (pvec T) and i64 index, got " + al_str(pk)));
      } else {
        const lr = xanStVlen(st, pvId);
        const lid = head(lr);
        const s1 = tail(lr);
        return xanLetOk(
          (r1(xanVcProveLe(s1, xanLinVarC(iId, -1n), "pvec-set index >= 0")))(r2(xanVcProveLe(r1, xanLinLt(iId, lid), "pvec-set index < len"))),
          ((!(refK === null)) ? xanLetOk(
            (r3(xanT18ProveElemRef(refK, xId, xk, r2, genv, "pvec-set element")))(),
            (() => {
              const ar = xanStApp(r3, "pvec-set", sym("pvec-set"), [pvId, iId, xId], pk);
              const nid = head(ar);
              const nlr = xanStVlen(tail(ar), nid);
              const s4 = xanStAddEqInt(tail(nlr), xanLinSub(xanLinVar(head(nlr)), xanLinVar(lid)));
              const vr = xanStApp(s4, "vref:pvec", cons(sym("vref"), sym("pvec")), [nid, iId], xanT12RefKBase(refK));
              const s5 = xanStAddTeq(tail(vr), head(vr), xId);
              return xanT18EvalPvecOpBrs(op, tail(brs), expK, genv, cons([nid, pk, s5], acc));
            })()
          ) : ((!(al_truthy(xanKindGuardCompatP(xk, tail(pk), true)))) ? cons(null, ("pvec-set element type mismatch: expected " + al_str(tail(pk)) + ", got " + al_str(xk))) : (() => {
            const r3 = xanT18MarkUtdElem(r2, xId, xk);
            const ar = xanStApp(r3, "pvec-set", sym("pvec-set"), [pvId, iId, xId], pk);
            const nid = head(ar);
            const nlr = xanStVlen(tail(ar), nid);
            const s4 = xanStAddEqInt(tail(nlr), xanLinSub(xanLinVar(head(nlr)), xanLinVar(lid)));
            return xanT18EvalPvecOpBrs(op, tail(brs), expK, genv, cons([nid, pk, s4], acc));
          })()))
        );
      }
    } else {
      return xanLetOk(
        (br(xanT18EvalPvecPushOne(nth(0n, ids), nth(1n, ids), nth(0n, ks), nth(1n, ks), st, expK, genv)))(),
        xanT18EvalPvecOpBrs(op, tail(brs), expK, genv, cons(br, acc))
      );
    }
  }
}

/** Evaluate one branch of `(pvec-push pv val)`, promoting `'empty-pvec` and proving element refinements. */
// local
function xanT18EvalPvecPushOne(pvId: unknown, xId: unknown, pk0: unknown, xk: unknown, st: unknown, expK: unknown, genv: unknown): unknown {
  const pk = ((al_eq(pk0, sym("empty-pvec")) && pairp(expK) && al_eq(head(expK), sym("pvec"))) ? expK : (al_eq(pk0, sym("empty-pvec")) ? cons(sym("pvec"), xanT12SymView(xanStripUtd(xk))) : pk0));
  const refK = ((pairp(pk) && al_eq(head(pk), sym("pvec"))) ? xanT18RefContainerElemRef(pk) : null);
  if ((!(pairp(pk) && al_eq(head(pk), sym("pvec"))))) {
    return cons(null, ("pvec-push requires pvec, got " + al_str(pk0)));
  } else {
    const lr = xanStVlen(st, pvId);
    const lid = head(lr);
    const s1 = tail(lr);
    if ((!(refK === null))) {
      return xanLetOk(
        (s2(xanT18ProveElemRef(refK, xId, xk, s1, genv, "pvec-push element")))(),
        (() => {
          const ar = xanStApp(s2, "pvec-push", sym("pvec-push"), [pvId, xId], pk);
          const nid = head(ar);
          const nlr = xanStVlen(tail(ar), nid);
          const s3 = xanStAddEqInt(
            tail(nlr),
            xanLinSub(xanLinVar(head(nlr)), xanLinAdd(xanLinVar(lid), xanLinConst(1n)))
          );
          const vr = xanStApp(s3, "vref:pvec", cons(sym("vref"), sym("pvec")), [nid, lid], xanT12RefKBase(refK));
          const s4 = xanStAddTeq(tail(vr), head(vr), xId);
          return cons(true, [nid, pk, s4]);
        })()
      );
    } else if ((!(al_truthy(xanKindGuardCompatP(xk, tail(pk), true))))) {
      return cons(
        null,
        ("pvec-push element type mismatch: expected " + al_str(tail(pk)) + ", got " + al_str(xk))
      );
    } else {
      const s2 = xanT18MarkUtdElem(s1, xId, xk);
      const ar = xanStApp(s2, "pvec-push", sym("pvec-push"), [pvId, xId], pk);
      const nid = head(ar);
      const nlr = xanStVlen(tail(ar), nid);
      const s3 = xanStAddEqInt(
        tail(nlr),
        xanLinSub(xanLinVar(head(nlr)), xanLinAdd(xanLinVar(lid), xanLinConst(1n)))
      );
      return cons(true, [nid, pk, s3]);
    }
  }
}

/** Check map key compatibility and fix61 bounds when the declared map key type is `i64`. */
// local
function xanT18CheckMapKey(kId: unknown, kk0: unknown, wantKk: unknown, st: unknown, op: unknown): unknown {
  if ((!(al_truthy(xanKindCompatP(kk0, wantKk))))) {
    return cons(null, (al_str(op) + " key type mismatch: expected " + al_str(wantKk) + ", got " + al_str(kk0)));
  } else if (al_eq(wantKk, sym("int"))) {
    return xanVcProveRange(st, kId, xanFxMin(), xanFxMax(), (al_str(op) + " key fix61"));
  } else {
    return cons(true, st);
  }
}

/** Evaluate `(has m k)` / `(map-has m k)` over map branches. */
// local
function xanT18EvalMapHasBrs(op: unknown, brs: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const mId = nth(0n, al_at(b, 0n));
    const kId = nth(1n, al_at(b, 0n));
    const mk = nth(0n, al_at(b, 1n));
    const kk = nth(1n, al_at(b, 1n));
    const st = al_at(b, 2n);
    if (al_eq(mk, sym("empty-map"))) {
      return xanT18EvalMapHasBrs(op, tail(brs), cons([xanStFalseId(), sym("bool"), st], acc));
    } else if ((!(pairp(mk) && al_eq(head(mk), sym("map")) && pairp(tail(mk))))) {
      return cons(null, (al_str(op) + " requires parameterized (map K V), got " + al_str(mk)));
    } else {
      return xanLetOk(
        (s1(xanT18CheckMapKey(kId, kk, head(tail(mk)), st, op)))(),
        (() => {
          const ar = xanStApp(s1, "map-has", sym("map-has"), [mId, kId], sym("bool"));
          return xanT18EvalMapHasBrs(op, tail(brs), cons([head(ar), sym("bool"), tail(ar)], acc));
        })()
      );
    }
  }
}

/** Evaluate `(get m k)` / `(map-get m k)` on refined `(map K P)`: present yields validated P, absent yields nil. */
// local
function xanT18EvalMapGetBrs(op: unknown, brs: unknown, genv: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const mId = nth(0n, al_at(b, 0n));
    const kId = nth(1n, al_at(b, 0n));
    const mk = nth(0n, al_at(b, 1n));
    const kk = nth(1n, al_at(b, 1n));
    const st = al_at(b, 2n);
    const refK = ((pairp(mk) && al_eq(head(mk), sym("map"))) ? xanT18RefContainerElemRef(mk) : null);
    if (al_eq(mk, sym("empty-map"))) {
      return xanT18EvalMapGetBrs(op, tail(brs), genv, cons([xanStFalseId(), sym("null"), st], acc));
    } else if ((refK === null)) {
      return cons(null, ("Unsupported or unmodeled op in verified contract/body: (" + al_str(op) + " ...)"));
    } else {
      return xanLetOk(
        (s1(xanT18CheckMapKey(kId, kk, head(tail(mk)), st, op)))(),
        (() => {
          const hr = xanStApp(s1, "map-has", sym("map-has"), [mId, kId], sym("bool"));
          const hid = head(hr);
          const s2 = tail(hr);
          const stP = xanStAddTne(xanStAddTeq(s2, hid, xanStTrueId()), hid, xanStFalseId());
          const stA = xanStAddTeq(s2, hid, xanStFalseId());
          return xanLetOk(
            (ps(xanVcPruneStates([stP], null)))(
              as(xanVcPruneStates([stA], null)),
              pbrs(xanT18MapPresentBrs(ps, mId, kId, refK, genv, null))
            ),
            (() => {
              const abrs = xanVcStsToBrs(as, xanStFalseId(), sym("null"), null);
              return xanT18EvalMapGetBrs(op, tail(brs), genv, xanRevAppend(xanAppendFast(pbrs, abrs), acc));
            })()
          );
        })()
      );
    }
  }
}

/** On surviving present states of a refined map lookup, intern `map-get(m, k)` and assume `ref-k`. */
// local
function xanT18MapPresentBrs(sts: unknown, mId: unknown, kId: unknown, refK: unknown, genv: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, reverse(acc));
  } else {
    const baseK = xanT12RefKBase(refK);
    const vr = xanStApp(head(sts), "map-get", sym("map-get"), [mId, kId], baseK);
    return xanLetOk(
      (asts(xanT18AssumeElemRef(refK, head(vr), tail(vr), genv)))(),
      xanT18MapPresentBrs(tail(sts), mId, kId, refK, genv, xanRevAppend(xanVcStsToBrs(asts, head(vr), baseK, null), acc))
    );
  }
}

/** Evaluate `(put m k v)` / `(map-put m k v)` on a map or vector (`put` dispatches to `vec-set` on vectors). */
// local
function xanT18EvalPutBrs(op: unknown, brs: unknown, expK: unknown, genv: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const mId = nth(0n, al_at(b, 0n));
    const kId = nth(1n, al_at(b, 0n));
    const vId = nth(2n, al_at(b, 0n));
    const mk0 = nth(0n, al_at(b, 1n));
    const kk = nth(1n, al_at(b, 1n));
    const vk = nth(2n, al_at(b, 1n));
    const st = al_at(b, 2n);
    if ((al_eq(op, sym("put")) && pairp(mk0) && al_eq(head(mk0), sym("vec")))) {
      return xanLetOk(
        (br(xanT18EvalVecSetOne(mId, kId, vId, mk0, kk, vk, st, genv, op)))(),
        xanT18EvalPutBrs(op, tail(brs), expK, genv, cons(br, acc))
      );
    } else {
      const mk = ((al_eq(mk0, sym("empty-map")) && pairp(expK) && al_eq(head(expK), sym("map"))) ? expK : (al_eq(mk0, sym("empty-map")) ? cons(sym("map"), cons(xanT12SymView(xanStripUtd(kk)), xanT12SymView(xanStripUtd(vk)))) : mk0));
      const refK = ((pairp(mk) && al_eq(head(mk), sym("map"))) ? xanT18RefContainerElemRef(mk) : null);
      if ((!(pairp(mk) && al_eq(head(mk), sym("map")) && pairp(tail(mk))))) {
        return cons(null, (al_str(op) + " requires parameterized (map K V) or (vec T), got " + al_str(mk0)));
      } else {
        return xanLetOk(
          (s1(xanT18CheckMapKey(kId, kk, head(tail(mk)), st, op)))(),
          ((!(refK === null)) ? xanLetOk(
            (s2(xanT18ProveElemRef(refK, vId, vk, s1, genv, (al_str(op) + " map value"))))(),
            (() => {
              const ar = xanStApp(s2, "map-put", sym("map-put"), [mId, kId, vId], mk);
              const nid = head(ar);
              const hr = xanStApp(tail(ar), "map-has", sym("map-has"), [nid, kId], sym("bool"));
              const s3 = xanStAddTne(xanStAddTeq(tail(hr), head(hr), xanStTrueId()), head(hr), xanStFalseId());
              const vr = xanStApp(s3, "map-get", sym("map-get"), [nid, kId], xanT12RefKBase(refK));
              const s4 = xanStAddTeq(tail(vr), head(vr), vId);
              return xanT18EvalPutBrs(op, tail(brs), expK, genv, cons([nid, mk, s4], acc));
            })()
          ) : ((!(al_truthy(xanKindGuardCompatP(vk, tail(tail(mk)), true)))) ? cons(
            null,
            (al_str(op) + " map value type mismatch: expected " + al_str(tail(tail(mk))) + ", got " + al_str(vk))
          ) : (() => {
            const s2 = xanT18MarkUtdElem(s1, vId, vk);
            const ar = xanStApp(s2, "map-put", sym("map-put"), [mId, kId, vId], mk);
            return xanT18EvalPutBrs(op, tail(brs), expK, genv, cons([head(ar), mk, tail(ar)], acc));
          })()))
        );
      }
    }
  }
}

/** Evaluate `(del m k)` / `(map-del m k)` on a refined map, preserving the universal element invariant. */
// local
function xanT18EvalDelBrs(op: unknown, brs: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const mId = nth(0n, al_at(b, 0n));
    const kId = nth(1n, al_at(b, 0n));
    const mk = nth(0n, al_at(b, 1n));
    const kk = nth(1n, al_at(b, 1n));
    const st = al_at(b, 2n);
    if ((!(pairp(mk) &&
      al_eq(head(mk), sym("map")) &&
      pairp(tail(mk)) &&
      al_truthy(xanT18RefContainerKindP(mk))))) {
      return cons(null, ("Unsupported or unmodeled op in verified contract/body: (" + al_str(op) + " ...)"));
    } else {
      return xanLetOk(
        (s1(xanT18CheckMapKey(kId, kk, head(tail(mk)), st, op)))(),
        (() => {
          const ar = xanStApp(s1, "map-del", sym("map-del"), [mId, kId], mk);
          const nid = head(ar);
          const hr = xanStApp(tail(ar), "map-has", sym("map-has"), [nid, kId], sym("bool"));
          const s2 = xanStAddTeq(tail(hr), head(hr), xanStFalseId());
          return xanT18EvalDelBrs(op, tail(brs), cons([nid, mk, s2], acc));
        })()
      );
    }
  }
}

/** Desugar `(map k1 v1 ... kN vN)` into nested `(map-put ... (make-map) k1 v1)` so duplicate keys never contradict. */
// local
function xanT18DesugarMapLit(args: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else {
    return xanT18DesugarMapLit(tail(tail(args)), [sym("map-put"), acc, head(args), head(tail(args))]);
  }
}

/** Exact 2-branch evaluator for `get-or`/`map-get-or`/`vec-get-or`/`pvec-get-or`/`list-head-or` on refined containers. */
export function xanT18EvalGetOrRef(op: unknown, brs: unknown, genv: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const ids = al_at(b, 0n);
    const ks = al_at(b, 1n);
    const st = al_at(b, 2n);
    if ((al_eq(op, sym("map-get-or")) || al_eq(op, sym("get-or")))) {
      return xanLetOk(
        (rbs(xanT18GetOrMapOne(op, ids, ks, st, genv)))(),
        xanT18EvalGetOrRef(op, tail(brs), genv, xanRevAppend(rbs, acc))
      );
    } else if ((al_eq(op, sym("vec-get-or")) || al_eq(op, sym("pvec-get-or")))) {
      return xanLetOk(
        (rbs(xanT18GetOrVecOne(op, ids, ks, st, genv)))(),
        xanT18EvalGetOrRef(op, tail(brs), genv, xanRevAppend(rbs, acc))
      );
    } else {
      return xanLetOk(
        (rbs(xanT18GetOrListOne(ids, ks, st, genv)))(),
        xanT18EvalGetOrRef(op, tail(brs), genv, xanRevAppend(rbs, acc))
      );
    }
  }
}

/** Exact hit/miss branch split for `(get-or m k d)` on refined `(map K P)`. */
// local
function xanT18GetOrMapOne(op: unknown, ids: unknown, ks: unknown, st: unknown, genv: unknown): unknown {
  if ((!(xanProperListLen(ids) === 3n))) {
    return cons(null, (al_str(op) + " requires 3 args"));
  } else {
    const mId = nth(0n, ids);
    const kId = nth(1n, ids);
    const dId = nth(2n, ids);
    const mk = nth(0n, ks);
    const kk = nth(1n, ks);
    const dk = nth(2n, ks);
    const refK = xanT18RefContainerElemRef(mk);
    if ((refK === null)) {
      return xanVcEvalSafeStdlib(op, [[ids, ks, st]], null);
    } else if ((!(al_truthy(xanKindCompatP(xanStripUtd(dk), xanT12RefKBase(refK)))))) {
      return cons(null, (al_str(op) + " default type mismatch"));
    } else {
      return xanLetOk(
        (s1(xanT18CheckMapKey(kId, kk, head(tail(mk)), st, op)))(),
        (() => {
          const hr = xanStApp(s1, "map-has", sym("map-has"), [mId, kId], sym("bool"));
          const hid = head(hr);
          const s2 = tail(hr);
          const stP = xanStAddTne(xanStAddTeq(s2, hid, xanStTrueId()), hid, xanStFalseId());
          const stA = xanStAddTeq(s2, hid, xanStFalseId());
          return xanLetOk(
            (ps(xanVcPruneStates([stP], null)))(
              as(xanVcPruneStates([stA], null)),
              pbrs(xanT18MapPresentBrs(ps, mId, kId, refK, genv, null))
            ),
            cons(true, xanAppendFast(pbrs, xanVcStsToBrs(as, dId, dk, null)))
          );
        })()
      );
    }
  }
}

/**
 * Exact in-bounds, wrapped-negative, and out-of-bounds branch split for `vec-get-or` / `pvec-get-or` on refined
 * `(vec P)` / `(pvec P)`, matching runtime negative-index wrap (`idx = if i < 0 then i + len else i`).
 */
// local
function xanT18GetOrVecOne(op: unknown, ids: unknown, ks: unknown, st: unknown, genv: unknown): unknown {
  if ((!(xanProperListLen(ids) === 3n))) {
    return cons(null, (al_str(op) + " requires 3 args"));
  } else {
    const vId = nth(0n, ids);
    const iId = nth(1n, ids);
    const dId = nth(2n, ids);
    const vk = nth(0n, ks);
    const ik = nth(1n, ks);
    const dk = nth(2n, ks);
    const tag = (al_eq(op, sym("vec-get-or")) ? sym("vec") : sym("pvec"));
    const refK = ((pairp(vk) && al_eq(head(vk), tag)) ? xanT18RefContainerElemRef(vk) : null);
    if ((refK === null)) {
      return xanVcEvalSafeStdlib(op, [[ids, ks, st]], null);
    } else if ((!(al_eq(ik, sym("int"))))) {
      return cons(null, (al_str(op) + " requires i64 index"));
    } else if ((!(al_truthy(xanKindCompatP(xanStripUtd(dk), xanT12RefKBase(refK)))))) {
      return cons(null, (al_str(op) + " default type mismatch"));
    } else {
      const lr = xanStVlen(st, vId);
      const lid = head(lr);
      const s1 = tail(lr);
      const stIn = xanStAddLe(xanStAddLe(s1, xanLinVarC(iId, -1n)), xanLinLt(iId, lid));
      const stWr = xanStAddLe(
        xanStAddLe(s1, xanLinAdd(xanLinVar(iId), xanLinConst(1n))),
        xanLinAdd(xanLinVarC(iId, -1n), xanLinVarC(lid, -1n))
      );
      const stLo = xanStAddLe(s1, xanLinAdd(xanLinAdd(xanLinVar(iId), xanLinVar(lid)), xanLinConst(1n)));
      const stHi = xanStAddLe(s1, xanLinDiff(lid, iId));
      return xanLetOk(
        (ins(xanVcPruneStates([stIn], null)))(
          wrs(xanVcPruneStates([stWr], null)),
          outs(xanVcPruneStates([stLo, stHi], null)),
          ibrs(xanT18VrefInboundsBrs(ins, vId, iId, tag, refK, genv, null)),
          wbrs(xanT18VrefWrappedBrs(wrs, vId, iId, lid, tag, refK, genv, null))
        ),
        cons(true, xanAppendFast(ibrs, xanAppendFast(wbrs, xanVcStsToBrs(outs, dId, dk, null))))
      );
    }
  }
}

/** On surviving wrapped-negative states (`-len <= i < 0`), compute `w = i + len`, intern `vref(v, w)`, and assume `ref-k`. */
// local
function xanT18VrefWrappedBrs(sts: unknown, vId: unknown, iId: unknown, lid: unknown, tag: unknown, refK: unknown, genv: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, reverse(acc));
  } else {
    const baseK = xanT12RefKBase(refK);
    const arw = xanStAllocFresh(head(sts), [sym("var"), "__xan_widx", sym("int")]);
    const wid = head(arw);
    const s1 = xanStAddEqInt(tail(arw), xanLinSub(xanLinVar(wid), xanLinAdd(xanLinVar(iId), xanLinVar(lid))));
    const wc = xanVcKnownConst(wid, al_at(s1, 3n));
    const ir = ((wc === null) ? cons(wid, s1) : xanStIntConst(s1, wc));
    const vr = xanStApp(tail(ir), ("vref:" + al_str(tag)), cons(sym("vref"), tag), [vId, head(ir)], baseK);
    return xanLetOk(
      (asts(xanT18AssumeElemRef(refK, head(vr), tail(vr), genv)))(),
      xanT18VrefWrappedBrs(tail(sts), vId, iId, lid, tag, refK, genv, xanRevAppend(xanVcStsToBrs(asts, head(vr), baseK, null), acc))
    );
  }
}

/** On surviving in-bounds states of refined `vec-get-or` / `pvec-get-or`, intern `vref` and assume `ref-k`. */
// local
function xanT18VrefInboundsBrs(sts: unknown, vId: unknown, iId: unknown, tag: unknown, refK: unknown, genv: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, reverse(acc));
  } else {
    const baseK = xanT12RefKBase(refK);
    const vr = xanStApp(head(sts), ("vref:" + al_str(tag)), cons(sym("vref"), tag), [vId, iId], baseK);
    return xanLetOk(
      (asts(xanT18AssumeElemRef(refK, head(vr), tail(vr), genv)))(),
      xanT18VrefInboundsBrs(tail(sts), vId, iId, tag, refK, genv, xanRevAppend(xanVcStsToBrs(asts, head(vr), baseK, null), acc))
    );
  }
}

/** Exact non-empty/empty branch split for `(list-head-or xs d)` on refined `(list P)`. */
// local
function xanT18GetOrListOne(ids: unknown, ks: unknown, st: unknown, genv: unknown): unknown {
  if ((!(xanProperListLen(ids) === 2n))) {
    return cons(null, "list-head-or requires 2 args");
  } else {
    const xsId = nth(0n, ids);
    const dId = nth(1n, ids);
    const lk = nth(0n, ks);
    const dk = nth(1n, ks);
    const refK = ((pairp(lk) && al_eq(head(lk), sym("list"))) ? xanT18RefContainerElemRef(lk) : null);
    if ((refK === null)) {
      return xanVcEvalSafeStdlib(sym("list-head-or"), [[ids, ks, st]], null);
    } else if ((!(al_truthy(xanKindCompatP(xanStripUtd(dk), xanT12RefKBase(refK)))))) {
      return cons(null, "list-head-or default type mismatch");
    } else {
      const lr = xanStVlen(st, xsId);
      const lid = head(lr);
      const s1 = tail(lr);
      const stNe = xanStAddLe(s1, xanLinAdd(xanLinVarC(lid, -1n), xanLinConst(1n)));
      const stEm = xanStAddEqInt(s1, xanLinVar(lid));
      return xanLetOk(
        (nes(xanVcPruneStates([stNe], null)))(
          ems(xanVcPruneStates([stEm], null)),
          nbrs(xanT18CarNonemptyBrs(nes, xsId, refK, genv, null))
        ),
        cons(true, xanAppendFast(nbrs, xanVcStsToBrs(ems, dId, dk, null)))
      );
    }
  }
}

/** On surviving non-empty states of refined `list-head-or`, intern `car` and assume `ref-k`. */
// local
function xanT18CarNonemptyBrs(sts: unknown, xsId: unknown, refK: unknown, genv: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, reverse(acc));
  } else {
    const baseK = xanT12RefKBase(refK);
    const cr = xanStApp(head(sts), "car", sym("car"), [xsId], baseK);
    return xanLetOk(
      (asts(xanT18AssumeElemRef(refK, head(cr), tail(cr), genv)))(),
      xanT18CarNonemptyBrs(tail(sts), xsId, refK, genv, xanRevAppend(xanVcStsToBrs(asts, head(cr), baseK, null), acc))
    );
  }
}

/** Unified dispatch for Wave-T18 container operations invoked from `xan-vc-eval-app-b`. */
export function xanT18EvalOp(hd: unknown, args: unknown, alen: unknown, env: unknown, st: unknown, genv: unknown, expK: unknown): unknown {
  if ((al_eq(hd, sym("vec-ref")) || al_eq(hd, sym("at")))) {
    return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalVecRefBrs(hd, ar, genv, null));
  } else if (al_eq(hd, sym("vec-make"))) {
    if ((!(alen === 2n))) {
      return cons(null, "vec-make requires 2 args");
    } else {
      const refK = ((pairp(expK) && al_eq(head(expK), sym("vec"))) ? xanT18RefContainerElemRef(expK) : null);
      const ek = ((refK === null) ? null : xanT12RefKBase(refK));
      return xanLetOk(
        (ar(xanVcEvalArgsTyped(args, [sym("int"), ek], env, st, genv)))(),
        xanT18EvalVecMakeBrs(ar, expK, genv, null)
      );
    }
  } else if (al_eq(hd, sym("vec-set"))) {
    return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalVecSetBrs(ar, genv, hd, null));
  } else if ((al_eq(hd, sym("car")) || al_eq(hd, sym("cdr")))) {
    if ((!(alen === 1n))) {
      return cons(null, (al_str(hd) + " requires 1 arg"));
    } else {
      return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalListOpBrs(hd, ar, genv, null));
    }
  } else if (al_eq(hd, sym("nth"))) {
    if ((!(alen === 2n))) {
      return cons(null, "nth requires 2 args");
    } else {
      return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalListOpBrs(hd, ar, genv, null));
    }
  } else if (al_eq(hd, sym("pvec-empty"))) {
    if ((!(alen === 0n))) {
      return cons(null, "pvec-empty takes 0 args");
    } else {
      const pk = ((pairp(expK) && al_eq(head(expK), sym("pvec"))) ? expK : sym("empty-pvec"));
      const ar = xanStApp(st, "pvec-empty", sym("pvec-empty"), null, pk);
      return cons(true, [[head(ar), pk, xanStAssumeVlen(tail(ar), head(ar), 0n)]]);
    }
  } else if ((al_eq(hd, sym("pvec-len")) ||
    al_eq(hd, sym("pvec-ref")) ||
    al_eq(hd, sym("pvec-set")) ||
    al_eq(hd, sym("pvec-push")))) {
    return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalPvecOpBrs(hd, ar, expK, genv, null));
  } else if (al_eq(hd, sym("make-map"))) {
    if ((!(alen === 0n))) {
      return cons(null, "make-map takes 0 args");
    } else {
      const mk = ((pairp(expK) && al_eq(head(expK), sym("map"))) ? expK : sym("empty-map"));
      const ar = xanStApp(st, "map-empty", sym("map-empty"), null, mk);
      return cons(true, [[head(ar), mk, tail(ar)]]);
    }
  } else if (al_eq(hd, sym("map"))) {
    if ((!(al_mod(alen, 2n) === 0n))) {
      return cons(null, "map requires an even number of key/value arguments");
    } else {
      return xanVcEval(xanT18DesugarMapLit(args, [sym("make-map")]), env, st, genv, expK);
    }
  } else if ((al_eq(hd, sym("has")) || al_eq(hd, sym("map-has")))) {
    if ((!(alen === 2n))) {
      return cons(null, (al_str(hd) + " requires 2 args"));
    } else {
      return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalMapHasBrs(hd, ar, null));
    }
  } else if ((al_eq(hd, sym("get")) || al_eq(hd, sym("map-get")))) {
    if ((!(alen === 2n))) {
      return cons(null, (al_str(hd) + " requires 2 args"));
    } else {
      return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalMapGetBrs(hd, ar, genv, null));
    }
  } else if ((al_eq(hd, sym("put")) || al_eq(hd, sym("map-put")))) {
    if ((!(alen === 3n))) {
      return cons(null, (al_str(hd) + " requires 3 args"));
    } else {
      return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalPutBrs(hd, ar, expK, genv, null));
    }
  } else if ((al_eq(hd, sym("del")) || al_eq(hd, sym("map-del")))) {
    if ((!(alen === 2n))) {
      return cons(null, (al_str(hd) + " requires 2 args"));
    } else {
      return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalDelBrs(hd, ar, null));
    }
  } else {
    return cons(null, ("Unsupported or unmodeled op in verified contract/body: (" + al_str(hd) + " ...)"));
  }
}

/** Follow a chain of plain type aliases to see whether a symbol resolves to a refinement shape `(Base b pred...)`. */
export function xanT18RecFollowRefine(ty: unknown, aliases: unknown, depth: bigint): unknown {
  if ((depth > 32n)) {
    return null;
  } else if ((!(symbolp(ty) && (!(ty === null)) && aliases.has(stringDowncase(al_str(ty)))))) {
    return null;
  } else {
    const body = (aliases.get(stringDowncase(al_str(ty))) ?? null);
    if ((pairp(body) &&
      al_truthy(xanProperListP(body)) &&
      (xanProperListLen(body) >= 3n) &&
      symbolp(head(body)) &&
      al_truthy(xanNameSymP(head(tail(body)))) &&
      (!al_truthy(xanT15KwP(head(tail(body))))) &&
      pairp(nth(2n, body)))) {
      return [head(body), head(tail(body)), tail(tail(body))];
    } else if ((symbolp(body) && (!(body === null)))) {
      return xanT18RecFollowRefine(body, aliases, al_wrap((depth + 1n)));
    } else {
      return null;
    }
  }
}

/** Append an opaque `__xan_rest` field to open-record structs so extra keys are preserved and empty `&open` is valid. */
export function xanT18RecOpenStructFields(ri: unknown, fs: unknown): unknown {
  if (al_truthy(al_at(ri, 1n))) {
    return fs;
  } else {
    return xanAppendFast(fs, [[sym("__xan_rest"), sym("int")]]);
  }
}

/** Append a trailing `0` argument for `__xan_rest` when constructing an open-record struct from a map literal. */
export function xanT18RecOpenLitArgs(ri: unknown, args: unknown): unknown {
  if (al_truthy(al_at(ri, 1n))) {
    return args;
  } else {
    return xanAppendFast(args, [0n]);
  }
}

/** Field types that can never hold nil (copied predicate to keep xa_verify_t18 self-contained). */
// local
function xanT18RecNonnilP(ty: unknown): boolean {
  return (
    symbolp(ty) &&
    (
      al_bool((!(ty === null))) &&
      al_bool((!(member(
        stringDowncase(al_str(ty)),
        ["i64", "fixnum", "int", "integer", "num", "number", "f64", "str", "string", "sym", "symbol"]
      ) === null)))
    )
  );
}

/**
 * Emit contract clauses for refined record fields, narrowing non-nil optional keys via `(null __xan_v)` and linking
 * their presence flag on `requires` so both `get-or` and `has` discharge optional refined fields soundly.
 */
export function xanT18RecRefClauses(head_2: unknown, ri: unknown, subj: unknown, acc: unknown): unknown {
  return xanT18RecRefFields(al_at(ri, 2n), head_2, ri, subj, acc);
}

/** Per-field loop of `xan-t18-rec-ref-clauses`. */
// local
function xanT18RecRefFields(fs: unknown, head_2: unknown, ri: unknown, subj: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return acc;
  } else {
    const f = head(fs);
    const kacc = xanT15RecOp(al_at(ri, 0n), ("k" + al_str(al_at(f, 3n))));
    const hacc = xanT15RecOp(al_at(ri, 0n), ("h" + al_str(al_at(f, 3n))));
    const nonnilOpt = ((!(al_truthy(al_at(f, 1n)))) ? xanT18RecNonnilP(al_at(f, 2n)) : null);
    const acc2 = xanT18RecRefPreds(al_at(f, 5n), head_2, kacc, hacc, al_at(f, 1n), nonnilOpt, subj, acc);
    return xanT18RecRefFields(tail(fs), head_2, ri, subj, acc2);
  }
}

/** Emit one contract clause per refinement predicate of a record field. */
// local
function xanT18RecRefPreds(ps: unknown, head_2: unknown, kacc: unknown, hacc: unknown, req: boolean, nonnilOpt: boolean, subj: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const g = (al_truthy(req) ? xanT15SubstSym(head(ps), sym("__xan_fld"), [kacc, subj]) : (al_truthy(nonnilOpt) ? [
      sym("let"),
      [[sym("__xan_v"), [kacc, subj]]],
      [
        sym("or"),
        [sym("null"), sym("__xan_v")],
        xanT15SubstSym(head(ps), sym("__xan_fld"), sym("__xan_v"))
      ]
    ] : [sym("or"), [sym("not"), [hacc, subj]], xanT15SubstSym(head(ps), sym("__xan_fld"), [kacc, subj])]));
    return xanT18RecRefPreds(tail(ps), head_2, kacc, hacc, req, nonnilOpt, subj, cons([head_2, g], acc));
  }
}

/** Look up a field record by key name in a field list. */
// local
function xanT18RecFindField(fs: unknown, k: string): unknown {
  if ((fs === null)) {
    return null;
  } else if (al_equal(al_at(head(fs), 0n), k)) {
    return head(fs);
  } else {
    return xanT18RecFindField(tail(fs), k);
  }
}

/** Build projected constructor arguments from source record `__xan_src` into open destination `dst-ri`, or error string. */
// local
function xanT18RecProjArgs(dfs: unknown, srcRi: unknown, acc: unknown): unknown {
  if ((dfs === null)) {
    const restArg = (
      al_truthy(al_at(srcRi, 1n))
        ? 0n
        : [xanT15RecOp(al_at(srcRi, 0n), "__xan_rest"), sym("__xan_src")]
    );
    return xanAppendFast(reverse(acc), [restArg]);
  } else {
    const df = head(dfs);
    const k = al_at(df, 0n);
    const sf = xanT18RecFindField(al_at(srcRi, 2n), k);
    if ((sf === null)) {
      if (al_truthy(al_at(df, 1n))) {
        return ("Type error: record is missing required key " + k);
      } else if ((!(al_truthy(al_at(srcRi, 1n))))) {
        return ("Type error: open record may hold key " + k + " at another type");
      } else {
        return xanT18RecProjArgs(tail(dfs), srcRi, cons(null, cons(null, acc)));
      }
    } else if ((al_truthy(al_at(df, 1n)) && (!(al_truthy(al_at(sf, 1n)))))) {
      return ("Type error: optional record key " + k + " cannot satisfy required key " + k);
    } else if ((!(al_equal(al_at(sf, 2n), al_at(df, 2n))))) {
      return ("Type error: record key " + k + " expects " + formatSexp(al_at(df, 2n)) + ", got " + formatSexp(al_at(sf, 2n)));
    } else {
      const sk = [xanT15RecOp(al_at(srcRi, 0n), ("k" + al_str(al_at(sf, 3n)))), sym("__xan_src")];
      const sh = (
        al_truthy(al_at(sf, 1n))
          ? true
          : [xanT15RecOp(al_at(srcRi, 0n), ("h" + al_str(al_at(sf, 3n)))), sym("__xan_src")]
      );
      return xanT18RecProjArgs(tail(dfs), srcRi, (al_truthy(al_at(df, 1n)) ? cons(sk, acc) : cons(sh, cons(sk, acc))));
    }
  }
}

/**
 * Link a direct `smake` field read `gid` to its constructor argument `farg`, and when an optional field `(? T)`
 * holds a non-nil `T` value, link its `union-narrow` term to `farg` and mark `gid != nil`.
 */
export function xanT18LinkOptSmake(st: unknown, gid: unknown, farg: unknown, fk: unknown): unknown {
  const s1 = xanStAddTeq(st, gid, farg);
  if ((al_truthy(xanOptKindP(fk)) && al_equal(xanTermKind(farg, al_at(s1, 1n)), tail(fk)))) {
    const inner = tail(fk);
    const un = xanStApp(s1, ("union-narrow:" + al_str(inner)), cons(sym("union-narrow"), inner), [gid], inner);
    const s2 = xanStAddTeq(tail(un), head(un), farg);
    if (al_truthy(xanNonnullValidatedKindP(inner))) {
      const nlr = xanStLit(s2, null, fk);
      return xanStAddTne(tail(nlr), gid, head(nlr));
    } else {
      return s2;
    }
  } else {
    return s1;
  }
}

/**
 * Sound width-subtyping projection of a closed or wider open record into an open record shape `dst-k`.
 * Returns `(vec t projected-expr dst-k)` on success, `(vec nil msg nil)` on type error, or `nil` when `dst-k` is closed.
 */
export function xanT18RecCoerceOpen(expr: unknown, srcK: string, dstK: string, rc: unknown): unknown {
  const srcRi = al_map_get_or(al_at(rc, 1n), srcK, null);
  const dstRi = al_map_get_or(al_at(rc, 1n), dstK, null);
  if (((srcRi === null) || (dstRi === null) || al_truthy(al_at(dstRi, 1n)))) {
    return null;
  } else {
    const pargs = xanT18RecProjArgs(al_at(dstRi, 2n), srcRi, null);
    if (stringp(pargs)) {
      return [null, pargs, null];
    } else {
      return [
        true,
        [
          sym("let"),
          [[sym("__xan_src"), expr]],
          cons(stringToSymbol(("make-" + stringDowncase(dstK))), pargs)
        ],
        dstK
      ];
    }
  }
}

