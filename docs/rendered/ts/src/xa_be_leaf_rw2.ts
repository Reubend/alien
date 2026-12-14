// [Alien pure view (ts) | 133 fns, 0 structs | 0 effectful]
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
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** True when operand o is `(imm-i v)`. */
export function xaBeLeafRwImmP(o: unknown, v: unknown): unknown {
  return (
    pairp(o) &&
    (al_eq(head(o), sym("imm-i")) && (numberp(nth(1n, o)) && al_bool((nth(1n, o) === v))))
  );
}

/** Instruction defining nm when its opcode is op, else nil. */
export function xaBeLeafRwDop(ref: unknown, nm: unknown, op: unknown): unknown {
  const i = (al_truthy(nm) ? xaBeLeafRwDinst(ref, nm) : null);
  if ((al_truthy(i) && al_equal(xaBeLeafRwOp(i), op))) {
    return i;
  } else {
    return null;
  }
}

/** `(call.rt (sym s) args...)` symbol name of ins, or "". */
export function xaBeLeafRwRtSym(ins: unknown): unknown {
  const a = xaAirInstArgs(ins);
  if ((al_equal(xaBeLeafRwOp(ins), "call.rt") &&
    pairp(a) &&
    pairp(head(a)) &&
    al_eq(head(head(a)), sym("imm-sym")))) {
    return al_str(nth(1n, head(a)));
  } else {
    return "";
  }
}

/** Operand i of ins. */
export function xaBeLeafRwArg(ins: unknown, i: unknown): unknown {
  return nth(i, xaAirInstArgs(ins));
}

/** Use sites of nm restricted to instructions. */
export function xaBeLeafRwInstSites(ss: unknown): unknown {
  return xaBeLeafRwInstSitesAcc(ss, null);
}

export function xaBeLeafRwInstSitesAcc(ss: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return reverse(acc);
  } else if (al_eq(nth(1n, head(ss)), sym("inst"))) {
    return xaBeLeafRwInstSitesAcc(tail(ss), cons(head(ss), acc));
  } else {
    return xaBeLeafRwInstSitesAcc(tail(ss), acc);
  }
}

/** True when the only reads of nm are the instructions/terminators whose identity is in allowed (a list of records). */
export function xaBeLeafRwUsesWithinP(ref: unknown, nm: unknown, allowed: unknown): unknown {
  return xaBeLeafRwSitesInP(xaBeLeafRwSites(ref, nm), allowed);
}

export function xaBeLeafRwSitesInP(ss: unknown, allowed: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwMemq(nth(2n, head(ss)), allowed))) {
    return xaBeLeafRwSitesInP(tail(ss), allowed);
  } else {
    return null;
  }
}

export function xaBeLeafRwMemq(x: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_eq(x, head(xs))) {
    return true;
  } else {
    return xaBeLeafRwMemq(x, tail(xs));
  }
}

/** Block whose terminator is tm (by identity), or nil. */
export function xaBeLeafRwTermBlk(ref: unknown, tm: unknown): unknown {
  return xaBeLeafRwTermBlkNs(ref, (ref.get("order") ?? null), tm);
}

export function xaBeLeafRwTermBlkNs(ref: unknown, ns: unknown, tm: unknown): unknown {
  if ((ns === null)) {
    return null;
  } else if (al_eq(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, head(ns))), tm)) {
    return head(ns);
  } else {
    return xaBeLeafRwTermBlkNs(ref, tail(ns), tm);
  }
}

/**
 * True when block bn has no parameters and exactly one incoming reference, from block pb slot k (calls `refs-to`,
 * which avoids an `order` scan for 0 or 1 distinct predecessor block while still scanning that predecessor's
 * terminator and matching edges, and scans `order` on multi-pred joins).
 */
export function xaBeLeafRwSingleEntryP(ref: unknown, bn: unknown, pb: unknown, k: unknown): unknown {
  const b = xaBeLeafRwBlk(ref, bn);
  const rs = xaBeLeafRwRefsTo(ref, bn);
  return (
    al_truthy(b)
      ? (
        al_bool((xaBeLeafRbParams(b) === null)) &&
        (
          pairp(rs) &&
          (
            al_bool((tail(rs) === null)) &&
            (al_equal(nth(0n, head(rs)), pb) && al_bool((nth(1n, head(rs)) === k)))
          )
        )
      )
      : null
  );
}

/** Retype parameter pn to type ty in the function parameter list and in its defining block's parameter list. */
export function xaBeLeafRwRetypeParam(ref: unknown, pn: unknown, ty: unknown): unknown {
  const d = xaBeLeafRwDef(ref, pn);
  const b = (al_truthy(d) ? xaBeLeafRwBlk(ref, head(d)) : null);
  const r1 = (
    (al_truthy(b) && al_equal(head(d), head((ref.get("order") ?? null))))
      ? mapPut(ref, "params", xaBeLeafRwRetypePs((ref.get("params") ?? null), pn, ty))
      : ref
  );
  if ((b === null)) {
    return r1;
  } else {
    return xaBeLeafRwPutBlk(
      r1,
      xaBeLeafRbMk(
        head(d),
        xaBeLeafRwRetypePs(xaBeLeafRbParams(b), pn, ty),
        xaBeLeafRbInsts(b),
        xaBeLeafRbTerm(b),
        xaBeLeafRbAttrs(b)
      )
    );
  }
}

export function xaBeLeafRwRetypePs(ps: unknown, pn: unknown, ty: unknown): unknown {
  return xaBeLeafRwRetypePsAcc(ps, pn, ty, null);
}

export function xaBeLeafRwRetypePsAcc(ps: unknown, pn: unknown, ty: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if (al_equal(head(head(ps)), pn)) {
    return xaRevPrepend(acc, cons([pn, ty, null], tail(ps)));
  } else {
    return xaBeLeafRwRetypePsAcc(tail(ps), pn, ty, cons(head(ps), acc));
  }
}

/** Retype the (single) destination nm of its defining instruction to ty, optionally replacing its operands. */
export function xaBeLeafRwRetypeDst(ref: unknown, nm: unknown, ty: unknown, args: unknown): unknown {
  const d = xaBeLeafRwDef(ref, nm);
  const ins = tail(d);
  return xaBeLeafRwReplInst(
    ref,
    head(d),
    ins,
    xaAirMkInst(
      [[nm, ty]],
      xaAirInstOp(ins),
      ((args === null) ? xaAirInstArgs(ins) : args),
      null,
      xaAirInstSrc(ins),
      xaAirInstAttrs(ins)
    )
  );
}

/**
 * Pass-through closure: P grows by every non-entry block parameter receiving `(var q)` with q in P on EVERY incoming
 * reference (R10's enumeration). Returns the list.
 */
export function xaBeLeafRwPassClosure(ref: unknown, pset: unknown): unknown {
  const n = xaBeLeafRwPassStep(ref, tail((ref.get("order") ?? null)), pset);
  if ((xaListLen(n) === xaListLen(pset))) {
    return pset;
  } else {
    return xaBeLeafRwPassClosure(ref, n);
  }
}

export function xaBeLeafRwPassStep(ref: unknown, ns: unknown, pset: unknown): unknown {
  if ((ns === null)) {
    return pset;
  } else {
    const b = xaBeLeafRwBlk(ref, head(ns));
    const rs = xaBeLeafRwRefsTo(ref, head(ns));
    return xaBeLeafRwPassStep(ref, tail(ns), xaBeLeafRwPassPs(xaBeLeafRbParams(b), 0n, rs, pset));
  }
}

export function xaBeLeafRwPassPs(ps: unknown, j: unknown, rs: unknown, pset: unknown): unknown {
  if ((ps === null)) {
    return pset;
  } else if ((pairp(rs) &&
    (!(al_truthy(member(head(head(ps)), pset)))) &&
    al_truthy(xaBeLeafRwAllArgsInP(rs, j, pset)))) {
    return xaBeLeafRwPassPs(tail(ps), al_wrap((j + 1n)), rs, cons(head(head(ps)), pset));
  } else {
    return xaBeLeafRwPassPs(tail(ps), al_wrap((j + 1n)), rs, pset);
  }
}

export function xaBeLeafRwAllArgsInP(rs: unknown, j: unknown, pset: unknown): unknown {
  if ((rs === null)) {
    return true;
  } else if (al_truthy((() => {
    const a = nth(j, nth(2n, head(rs)));
    return (al_truthy(xaBeLeafRwVname(a)) ? member(xaBeLeafRwVname(a), pset) : null);
  })())) {
    return xaBeLeafRwAllArgsInP(tail(rs), j, pset);
  } else {
    return null;
  }
}

/** True when site s is a terminator that passes nm only as block-reference arguments into parameters in P. */
export function xaBeLeafRwEdgeSiteP(ref: unknown, s: unknown, nm: unknown, pset: unknown): unknown {
  return (
    al_eq(nth(1n, s), sym("term"))
      ? (
        al_truthy(xaBeLeafRwEdgeArgsOkP(ref, xaBeLeafIvTermRefs(nth(2n, s)), nm, pset))
          ? al_bool((xaBeLeafRwCountOps(xaAirTermArgs(nth(2n, s)), nm, 0n) === xaBeLeafRwCountRefArgs(xaBeLeafIvTermRefs(nth(2n, s)), nm, 0n)))
          : null
      )
      : null
  );
}

export function xaBeLeafRwCountRefArgs(rs: unknown, nm: unknown, n: unknown): unknown {
  if ((rs === null)) {
    return n;
  } else {
    return xaBeLeafRwCountRefArgs(tail(rs), nm, xaBeLeafRwCountOps(nth(2n, head(rs)), nm, n));
  }
}

export function xaBeLeafRwEdgeArgsOkP(ref: unknown, rs: unknown, nm: unknown, pset: unknown): unknown {
  if ((rs === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwEdgeArgsInP(nth(2n, head(rs)), xaBeLeafRbParams(xaBeLeafRwBlk(ref, nth(1n, head(rs)))), nm, pset))) {
    return xaBeLeafRwEdgeArgsOkP(ref, tail(rs), nm, pset);
  } else {
    return null;
  }
}

export function xaBeLeafRwEdgeArgsInP(as: unknown, ps: unknown, nm: unknown, pset: unknown): unknown {
  if (((as === null) || (ps === null))) {
    return true;
  } else if ((al_truthy(xaBeLeafRwVarP(head(as), nm)) && (!(al_truthy(member(head(head(ps)), pset)))))) {
    return null;
  } else {
    return xaBeLeafRwEdgeArgsInP(tail(as), tail(ps), nm, pset);
  }
}

/**
 * Match the R4 diamond headed by block hn on carrier name q (`(l.eq (l.and W 7) 0)` true -> F, false -> C):
 * `(F C J tt c)` or nil. F is exactly `(= x (l.sar W' 3))` + `(jump J x)`, C a cold block holding exactly
 * `(= y (call.rt rt_w1d_val_to_low_u64 q))` + `(jump J y)`, both parameterless single-entry arms, and J has exactly
 * one parameter and exactly the two predecessors F and C.
 */
export function xaBeLeafRwR4Match(ref: unknown, hn: unknown, q: unknown): unknown {
  const h = xaBeLeafRwBlk(ref, hn);
  const ta = ((al_truthy(h) && al_equal(xaBeLeafRwTop(h), "br")) ? xaAirTermArgs(xaBeLeafRbTerm(h)) : null);
  const c = (al_truthy(ta) ? xaBeLeafRwVname(head(ta)) : null);
  const ci = xaBeLeafRwDop(ref, c, "l.eq");
  const tt = (
    (al_truthy(ci) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1n), 0n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(ci, 0n))
      : null
  );
  const ti = xaBeLeafRwDop(ref, tt, "l.and");
  const w = (
    (al_truthy(ti) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 1n), 7n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(ti, 0n))
      : null
  );
  const fn = (al_truthy(ta) ? nth(1n, nth(1n, ta)) : null);
  const cn = (al_truthy(ta) ? nth(1n, nth(2n, ta)) : null);
  const fb = (al_truthy(fn) ? xaBeLeafRwBlk(ref, fn) : null);
  const cb = (al_truthy(cn) ? xaBeLeafRwBlk(ref, cn) : null);
  if ((al_truthy(w) &&
    al_truthy(xaBeLeafRwWordOfP(ref, w, q)) &&
    al_truthy(fb) &&
    al_truthy(cb) &&
    (!(al_equal(fn, cn))) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, fn, hn, 1n)) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, cn, hn, 2n)) &&
    (nth(2n, nth(1n, ta)) === null) &&
    (nth(2n, nth(2n, ta)) === null))) {
    const fi = xaBeLeafRbInsts(fb);
    const ci2 = xaBeLeafRbInsts(cb);
    const ftm = xaBeLeafRbTerm(fb);
    const ctm = xaBeLeafRbTerm(cb);
    const x = (
      (pairp(fi) &&
        (tail(fi) === null) &&
        al_equal(xaBeLeafRwOp(head(fi)), "l.sar") &&
        al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(head(fi), 1n), 3n)) &&
        al_truthy(xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(head(fi), 0n)), q)))
        ? xaBeLeafRwD0(head(fi))
        : null
    );
    const y = (
      (pairp(ci2) &&
        (tail(ci2) === null) &&
        al_truthy(xaBeLeafRwColdP(cb)) &&
        al_equal(xaBeLeafRwRtSym(head(ci2)), "rt_w1d_val_to_low_u64") &&
        (xaListLen(xaAirInstArgs(head(ci2))) === 2n) &&
        al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(head(ci2), 1n), q)))
        ? xaBeLeafRwD0(head(ci2))
        : null
    );
    const jn = xaBeLeafRwJumpTgt(ftm, x);
    const jb = (al_truthy(jn) ? xaBeLeafRwBlk(ref, jn) : null);
    if ((al_truthy(x) &&
      al_truthy(y) &&
      al_truthy(jn) &&
      al_equal(jn, xaBeLeafRwJumpTgt(ctm, y)) &&
      al_truthy(jb) &&
      (xaListLen(xaBeLeafRbParams(jb)) === 1n) &&
      (xaListLen(xaBeLeafRwRefsTo(ref, jn)) === 2n))) {
      return [fn, cn, jn, tt, c];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Target of `(jump J (var v))` terminator tm passing exactly v, else nil. */
export function xaBeLeafRwJumpTgt(tm: unknown, v: unknown): unknown {
  const ta = xaAirTermArgs(tm);
  if ((al_truthy(v) &&
    al_equal(al_str(xaAirTermOp(tm)), "jump") &&
    pairp(ta) &&
    pairp(nth(2n, head(ta))) &&
    (tail(nth(2n, head(ta))) === null) &&
    al_truthy(xaBeLeafRwVarP(head(nth(2n, head(ta))), v)))) {
    return nth(1n, head(ta));
  } else {
    return null;
  }
}

/** True when i64 name w is `(l.val.bits q)` (the word of carrier q; vb-m congruent through h.refine) or q itself. */
export function xaBeLeafRwWordOfP(ref: unknown, w: unknown, q: unknown): unknown {
  if ((w === null)) {
    return null;
  } else if (al_equal(w, q)) {
    return true;
  } else {
    const i = xaBeLeafRwDop(ref, w, "l.val.bits");
    return (al_truthy(i) ? xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), q) : null);
  }
}

/**
 * Apply a matched diamond `(F C J tt c)` headed by hn: J's parameter becomes the raw word `word` (operand), the head
 * becomes `(jump J)`, and both arms are deleted (the dead tag test is left to the closure sweep).
 */
export function xaBeLeafRwR4Apply(ref: unknown, hn: unknown, m: unknown, word: unknown): unknown {
  const jn = nth(2n, m);
  const jb = xaBeLeafRwBlk(ref, jn);
  const pn = head(head(xaBeLeafRbParams(jb)));
  const r1 = xaBeLeafRwPutBlk(
    ref,
    xaBeLeafRbMk(jn, null, xaBeLeafRbInsts(jb), xaBeLeafRbTerm(jb), xaBeLeafRbAttrs(jb))
  );
  const r2 = xaBeLeafRwSetTerm(r1, hn, xaAirMkTerm("jump", [[sym("blk-ref"), jn, null]], null, null));
  const r3 = xaBeLeafRwRmBlks(r2, [nth(0n, m), nth(1n, m)]);
  return xaBeLeafRwLog(xaBeLeafRwSubst(r3, pn, word), [sym("r4"), hn, jn]);
}

/**
 * Match the exact `int` type guard on word w (`t = (l.and w 7)`, `(br (l.eq t 0) ok n1)`, `n1: (br (l.eq t 6) ok tr)`,
 * tr a cold block holding only `(trap (sym type))` reachable only from n1's false edge, n1 reachable only from the
 * head's false edge): `(head n1 tr t g0 g1)` or nil. The exemption's tag t may also feed R4 diamond heads.
 */
export function xaBeLeafRwIntGuard(ref: unknown, w: unknown): unknown {
  return xaBeLeafRwIntGuardNs(ref, (ref.get("order") ?? null), w);
}

export function xaBeLeafRwIntGuardNs(ref: unknown, ns: unknown, w: unknown): unknown {
  if ((ns === null)) {
    return null;
  } else {
    const m = xaBeLeafRwIntGuardAt(ref, head(ns), w);
    if (al_truthy(m)) {
      return m;
    } else {
      return xaBeLeafRwIntGuardNs(ref, tail(ns), w);
    }
  }
}

export function xaBeLeafRwIntGuardAt(ref: unknown, hn: unknown, w: unknown): unknown {
  const h = xaBeLeafRwBlk(ref, hn);
  const ta = (al_equal(xaBeLeafRwTop(h), "br") ? xaAirTermArgs(xaBeLeafRbTerm(h)) : null);
  const g0 = (al_truthy(ta) ? xaBeLeafRwVname(head(ta)) : null);
  const gi = xaBeLeafRwDop(ref, g0, "l.eq");
  const tn = (
    (al_truthy(gi) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(gi, 1n), 0n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(gi, 0n))
      : null
  );
  const ti = xaBeLeafRwDop(ref, tn, "l.and");
  const ok = (
    (al_truthy(ti) &&
      al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 1n), 7n)) &&
      al_truthy(xaBeLeafRwWordEqP(ref, xaBeLeafRwVname(xaBeLeafRwArg(ti, 0n)), w)))
      ? nth(1n, nth(1n, ta))
      : null
  );
  const n1 = (al_truthy(ok) ? nth(1n, nth(2n, ta)) : null);
  const nb = (al_truthy(n1) ? xaBeLeafRwBlk(ref, n1) : null);
  const nta = (
    (al_truthy(nb) && al_equal(xaBeLeafRwTop(nb), "br"))
      ? xaAirTermArgs(xaBeLeafRbTerm(nb))
      : null
  );
  const g1 = (al_truthy(nta) ? xaBeLeafRwVname(head(nta)) : null);
  const g1i = xaBeLeafRwDop(ref, g1, "l.eq");
  const tr = (al_truthy(nta) ? nth(1n, nth(2n, nta)) : null);
  const trb = (al_truthy(tr) ? xaBeLeafRwBlk(ref, tr) : null);
  if ((al_truthy(g1i) &&
    al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(g1i, 0n), tn)) &&
    al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(g1i, 1n), 6n)) &&
    al_equal(nth(1n, nth(1n, nta)), ok) &&
    (nth(2n, nth(1n, ta)) === null) &&
    (nth(2n, nth(1n, nta)) === null) &&
    al_equal(xaBeLeafRbInsts(nb), [xaBeLeafRwDinst(ref, g1)]) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, n1, hn, 2n)) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, tr, n1, 2n)) &&
    al_truthy(trb) &&
    al_truthy(xaBeLeafRwColdP(trb)) &&
    (xaBeLeafRbInsts(trb) === null) &&
    al_truthy(xaBeLeafRwTypeTrapP(xaBeLeafRbTerm(trb))) &&
    (xaBeLeafRwNuses(ref, g0) === 1n) &&
    (xaBeLeafRwNuses(ref, g1) === 1n))) {
    return [hn, n1, tr, tn, g0, g1];
  } else {
    return null;
  }
}

/** True when word names a and b are congruent (`l.val.bits` of the same val, or equal). */
export function xaBeLeafRwWordEqP(ref: unknown, a: unknown, b: unknown): unknown {
  if (((a === null) || (b === null))) {
    return null;
  } else if (al_equal(a, b)) {
    return true;
  } else {
    const ia = xaBeLeafRwDop(ref, a, "l.val.bits");
    const ib = xaBeLeafRwDop(ref, b, "l.val.bits");
    return (
      al_truthy(ia)
        ? (al_truthy(ib) ? al_equal(xaBeLeafRwArg(ia, 0n), xaBeLeafRwArg(ib, 0n)) : null)
        : null
    );
  }
}

/** True when tm is exactly `(trap (sym type))`. */
export function xaBeLeafRwTypeTrapP(tm: unknown): unknown {
  return (
    al_equal(al_str(xaAirTermOp(tm)), "trap") &&
    (
      pairp(xaAirTermArgs(tm)) &&
      (
        al_bool((tail(xaAirTermArgs(tm)) === null)) &&
        al_equal(xaAirVTrapKindNorm(head(xaAirTermArgs(tm))), "type")
      )
    )
  );
}

/** Delete, to a fixpoint, every pure instruction among names ns that became dead. */
export function xaBeLeafRwSweep(ref: unknown, ns: unknown): unknown {
  const r = xaBeLeafRwSweepPass(ref, ns, null);
  if (al_truthy(tail(r))) {
    return xaBeLeafRwSweep(head(r), ns);
  } else {
    return head(r);
  }
}

export function xaBeLeafRwSweepPass(ref: unknown, ns: unknown, chg: unknown): unknown {
  if ((ns === null)) {
    return cons(ref, chg);
  } else {
    const i = xaBeLeafRwDinst(ref, head(ns));
    if ((al_truthy(i) &&
      al_truthy(xaBeLeafRwPureP(i)) &&
      al_truthy(xaBeLeafRwAllDeadP(ref, xaBeX64LeafNames(xaAirInstDsts(i), null))))) {
      return xaBeLeafRwSweepPass(xaBeLeafRwDelDef(ref, head(ns), sym("r10")), tail(ns), true);
    } else {
      return xaBeLeafRwSweepPass(ref, tail(ns), chg);
    }
  }
}

/** Every SSA name defined by an instruction in ref. */
export function xaBeLeafRwAllDsts(ref: unknown): unknown {
  return xaBeLeafRwAllDstsNs(ref, (ref.get("order") ?? null), null);
}

export function xaBeLeafRwAllDstsNs(ref: unknown, ns: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return acc;
  } else {
    return xaBeLeafRwAllDstsNs(ref, tail(ns), xaBeLeafRwBlkDsts(xaBeLeafRbInsts(xaBeLeafRwBlk(ref, head(ns))), acc));
  }
}

/** True when every incoming reference to the entry block (a self-tail backedge) passes `(var pn)` at position j. */
export function xaBeLeafRwEntryPassP(ref: unknown, pn: unknown): unknown {
  const en = head((ref.get("order") ?? null));
  const j = xaBeLeafRwPidx(xaBeLeafRbParams(xaBeLeafRwBlk(ref, en)), pn, 0n);
  return (al_truthy(j) ? xaBeLeafRwAllArgsInP(xaBeLeafRwRefsTo(ref, en), j, [pn]) : null);
}

export function xaBeLeafRwPidx(ps: unknown, pn: unknown, i: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_equal(head(head(ps)), pn)) {
    return i;
  } else {
    return xaBeLeafRwPidx(tail(ps), pn, al_wrap((i + 1n)));
  }
}

/**
 * Classify the use closure of a `raw-u64-mod` carrier set P (Section 3.4 admission rule): each q in P is read only by
 * `l.val.bits` words, the cold `rt_w1d_val_to_low_u64` arm of an R4 diamond, and edge arguments into P; each word
 * only by its tag `l.and w 7` or an R4 fast-arm `l.sar w 3`; each tag only by `l.eq t 0` / `l.eq t 6`. Returns
 * `(words tags)` or 'fail.
 */
export function xaBeLeafRwU64Closure(ref: unknown, pset: unknown, qs: unknown, ws: unknown, ts: unknown): unknown {
  if ((qs === null)) {
    return [ws, ts];
  } else {
    const r = xaBeLeafRwU64Q(ref, pset, head(qs), xaBeLeafRwSites(ref, head(qs)), ws, ts);
    if (al_eq(r, sym("fail"))) {
      return sym("fail");
    } else {
      return xaBeLeafRwU64Closure(ref, pset, tail(qs), nth(0n, r), nth(1n, r));
    }
  }
}

export function xaBeLeafRwU64Q(ref: unknown, pset: unknown, q: unknown, ss: unknown, ws: unknown, ts: unknown): unknown {
  if ((ss === null)) {
    return [ws, ts];
  } else {
    const s = head(ss);
    const ins = nth(2n, s);
    const op = (al_eq(nth(1n, s), sym("inst")) ? xaBeLeafRwOp(ins) : "");
    if (al_truthy(xaBeLeafRwEdgeSiteP(ref, s, q, pset))) {
      return xaBeLeafRwU64Q(ref, pset, q, tail(ss), ws, ts);
    } else if ((al_equal(op, "call.rt") && al_equal(xaBeLeafRwRtSym(ins), "rt_w1d_val_to_low_u64"))) {
      return xaBeLeafRwU64Q(ref, pset, q, tail(ss), ws, ts);
    } else if (al_equal(op, "l.val.bits")) {
      const tr = xaBeLeafRwU64W(ref, xaBeLeafRwD0(ins), xaBeLeafRwSites(ref, xaBeLeafRwD0(ins)), ts);
      if (al_eq(tr, sym("fail"))) {
        return sym("fail");
      } else {
        return xaBeLeafRwU64Q(ref, pset, q, tail(ss), cons(cons(q, xaBeLeafRwD0(ins)), ws), tr);
      }
    } else {
      return sym("fail");
    }
  }
}

export function xaBeLeafRwU64W(ref: unknown, w: unknown, ss: unknown, ts: unknown): unknown {
  if ((ss === null)) {
    return ts;
  } else {
    const ins = nth(2n, head(ss));
    const op = (al_eq(nth(1n, head(ss)), sym("inst")) ? xaBeLeafRwOp(ins) : "");
    if ((al_equal(op, "l.and") &&
      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(ins, 0n), w)) &&
      al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ins, 1n), 7n)) &&
      al_truthy(xaBeLeafRwTagUsesOkP(ref, xaBeLeafRwD0(ins))))) {
      return xaBeLeafRwU64W(ref, w, tail(ss), cons(xaBeLeafRwD0(ins), ts));
    } else if ((al_equal(op, "l.sar") &&
      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(ins, 0n), w)) &&
      al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ins, 1n), 3n)))) {
      return xaBeLeafRwU64W(ref, w, tail(ss), ts);
    } else {
      return sym("fail");
    }
  }
}

export function xaBeLeafRwTagUsesOkP(ref: unknown, tn: unknown): unknown {
  return xaBeLeafRwTagSitesOkP(xaBeLeafRwSites(ref, tn), tn);
}

export function xaBeLeafRwTagSitesOkP(ss: unknown, tn: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if (al_truthy((() => {
    const i = nth(2n, head(ss));
    return (
      al_eq(nth(1n, head(ss)), sym("inst"))
        ? (
          al_equal(xaBeLeafRwOp(i), "l.eq")
            ? (
              al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), tn))
                ? al_or(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 0n), () => xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 6n))
                : null
            )
            : null
        )
        : null
    );
  })())) {
    return xaBeLeafRwTagSitesOkP(tail(ss), tn);
  } else {
    return null;
  }
}

/**
 * Heads of R4 diamonds on carrier q: blocks whose `br` condition is `(l.eq t 0)` over a tag of a word of q, except the
 * entry-guard head g0name.
 */
export function xaBeLeafRwDiamondHeads(ref: unknown, q: unknown, ns: unknown, g0name: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return reverse(acc);
  } else {
    const b = xaBeLeafRwBlk(ref, head(ns));
    const ta = (al_equal(xaBeLeafRwTop(b), "br") ? xaAirTermArgs(xaBeLeafRbTerm(b)) : null);
    const c = (al_truthy(ta) ? xaBeLeafRwVname(head(ta)) : null);
    const ci = xaBeLeafRwDop(ref, c, "l.eq");
    const ti = (
      (al_truthy(ci) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1n), 0n)))
        ? xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(ci, 0n)), "l.and")
        : null
    );
    const hit = (
      al_truthy(ti)
        ? (
          (!(al_equal(c, g0name)))
            ? xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(ti, 0n)), q)
            : null
        )
        : null
    );
    return xaBeLeafRwDiamondHeads(ref, q, tail(ns), g0name, (al_truthy(hit) ? cons(head(ns), acc) : acc));
  }
}

/**
 * Collapse every R4 diamond on each carrier of qs (each re-matched on the current ref); 'fail when a head does not
 * match exactly.
 */
export function xaBeLeafRwCollapseAll(ref: unknown, qs: unknown, g0name: unknown): unknown {
  if ((qs === null)) {
    return ref;
  } else {
    const r = xaBeLeafRwCollapseQ(ref, head(qs), xaBeLeafRwDiamondHeads(ref, head(qs), (ref.get("order") ?? null), g0name, null));
    if (al_eq(r, sym("fail"))) {
      return sym("fail");
    } else {
      return xaBeLeafRwCollapseAll(r, tail(qs), g0name);
    }
  }
}

export function xaBeLeafRwCollapseQ(ref: unknown, q: unknown, heads: unknown): unknown {
  if ((heads === null)) {
    return ref;
  } else {
    const m = xaBeLeafRwR4Match(ref, head(heads), q);
    if ((m === null)) {
      return sym("fail");
    } else {
      return xaBeLeafRwCollapseQ(xaBeLeafRwR4Apply(ref, head(heads), m, [sym("var"), q]), q, tail(heads));
    }
  }
}

/** True when no carrier of qs keeps an `l.val.bits`, `h.refine`, or `call.rt` read (empty old-val closure). */
export function xaBeLeafRwClosureEmptyP(ref: unknown, qs: unknown): unknown {
  if ((qs === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwNoValReadsP(xaBeLeafRwSites(ref, head(qs))))) {
    return xaBeLeafRwClosureEmptyP(ref, tail(qs));
  } else {
    return null;
  }
}

export function xaBeLeafRwNoValReadsP(ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if ((al_eq(nth(1n, head(ss)), sym("inst")) &&
    al_truthy(xaBeX64LeafInP(
      xaBeLeafRwOp(nth(2n, head(ss))),
      ["l.val.bits", "h.refine", "call.rt", "l.store", "l.storex", "l.load", "l.loadx"]
    )))) {
    return null;
  } else {
    return xaBeLeafRwNoValReadsP(tail(ss));
  }
}

/** Retype every name of qs (block or function parameters) to ty. */
export function xaBeLeafRwRetypeAll(ref: unknown, qs: unknown, ty: unknown): unknown {
  if ((qs === null)) {
    return ref;
  } else {
    return xaBeLeafRwRetypeAll(xaBeLeafRwRetypeParam(ref, head(qs), ty), tail(qs), ty);
  }
}

/**
 * (R11) `raw-u64-mod` carrier transaction for C `u64` / `i64` / `int` parameter pn: retype the parameter and every
 * pass-through parameter carrying it to `i64`, fold its exempt `int` entry guard to `jump ok`, collapse every R4
 * diamond, and require the old-val use closure to be empty afterwards; 'fail otherwise (the parameter then keeps its
 * tagged fallback tag).
 */
export function xaBeLeafRwR11U64(ref: unknown, pn: unknown): unknown {
  const tg = ((ref.get("tags") ?? null).get(pn) ?? null);
  const pset = (
    ((al_equal(tg, "tagged-60-unsigned") || al_equal(tg, "tagged-61-signed")) &&
      al_truthy(xaBeLeafRwEntryPassP(ref, pn)))
      ? xaBeLeafRwPassClosure(ref, [pn])
      : null
  );
  const cl = (al_truthy(pset) ? xaBeLeafRwU64Closure(ref, pset, pset, null, null) : sym("fail"));
  const g = (al_eq(cl, sym("fail")) ? null : xaBeLeafRwU64Guard(ref, pn, nth(0n, cl)));
  if ((al_eq(cl, sym("fail")) || al_eq(g, sym("fail")))) {
    return sym("fail");
  } else {
    const r1 = ((g === null) ? ref : xaBeLeafRwGuardFoldKeep(ref, g));
    const r2 = xaBeLeafRwCollapseAll(r1, pset, (al_truthy(g) ? nth(4n, g) : null));
    const r3 = (
      al_eq(r2, sym("fail"))
        ? sym("fail")
        : xaBeLeafRwSweep(r2, xaAppendFast(
          xaBeLeafRwTagEqs(ref, nth(1n, cl), null),
          xaAppendFast(nth(1n, cl), xaBeLeafRwCdrs(nth(0n, cl), null))
        ))
    );
    const r4 = (al_eq(r3, sym("fail")) ? sym("fail") : xaBeLeafRwRetypeAll(r3, pset, "i64"));
    if ((al_eq(r4, sym("fail")) || (!(al_truthy(xaBeLeafRwClosureEmptyP(r4, pset)))))) {
      return sym("fail");
    } else {
      return xaBeLeafRwDirty(
        xaBeLeafRwLog(
          mapPut(r4, "tags", mapPut((r4.get("tags") ?? null), pn, "raw-u64-mod")),
          [sym("r11"), pn, "raw-u64-mod"]
        )
      );
    }
  }
}

export function xaBeLeafRwCdrs(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaBeLeafRwCdrs(tail(xs), cons(tail(head(xs)), acc));
  }
}

/** Destinations of the `(l.eq t k)` tests of tags ts (the transaction's own head/guard compares). */
export function xaBeLeafRwTagEqs(ref: unknown, ts: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    return xaBeLeafRwTagEqs(ref, tail(ts), xaAppendFast(xaBeLeafRwSiteDsts(xaBeLeafRwSites(ref, head(ts))), acc));
  }
}

export function xaBeLeafRwSiteDsts(ss: unknown): unknown {
  return xaBeLeafRwSiteDstsAcc(ss, null);
}

export function xaBeLeafRwSiteDstsAcc(ss: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return reverse(acc);
  } else if (al_eq(nth(1n, head(ss)), sym("inst"))) {
    return xaBeLeafRwSiteDstsAcc(tail(ss), cons(xaBeLeafRwD0(nth(2n, head(ss))), acc));
  } else {
    return xaBeLeafRwSiteDstsAcc(tail(ss), acc);
  }
}

/**
 * The exempt `int` entry guard of parameter pn among its words (at most one; nil when absent; 'fail when a word's
 * tag test is a guard of any other shape, e.g. a narrow `(a i64)` tag-0-only guard).
 */
export function xaBeLeafRwU64Guard(ref: unknown, pn: unknown, ws: unknown): unknown {
  return xaBeLeafRwU64GuardWs(ref, pn, ws, null);
}

export function xaBeLeafRwU64GuardWs(ref: unknown, pn: unknown, ws: unknown, found: unknown): unknown {
  if ((ws === null)) {
    return found;
  } else {
    const g = (al_equal(head(head(ws)), pn) ? xaBeLeafRwIntGuard(ref, tail(head(ws))) : null);
    if ((al_truthy(g) && al_truthy(found) && (!(al_equal(nth(0n, g), nth(0n, found)))))) {
      return sym("fail");
    } else {
      return xaBeLeafRwU64GuardWs(ref, pn, tail(ws), (al_truthy(g) ? g : found));
    }
  }
}

/** Fold an exempt guard (idempotent if already folded) but keep its tag value when an R4 diamond head still reads it. */
export function xaBeLeafRwGuardFoldKeep(ref: unknown, g: unknown): unknown {
  const h = xaBeLeafRwBlk(ref, nth(0n, g));
  if (((h === null) || (!(al_equal(xaBeLeafRwTop(h), "br"))))) {
    return ref;
  } else {
    const ok = nth(1n, xaAirTermArgs(xaBeLeafRbTerm(h)));
    const r1 = xaBeLeafRwSetTerm(ref, nth(0n, g), xaAirMkTerm("jump", [ok], null, null));
    return xaBeLeafRwLog(
      xaBeLeafRwSweep(xaBeLeafRwPrune(r1), [nth(4n, g), nth(3n, g)]),
      [sym("guard"), nth(0n, g)]
    );
  }
}

/**
 * Classify the `raw-bool` closure of carrier set P: each q read only by truthiness words (`l.val.bits` whose only
 * reads are `(l.eq w 7)` / `(l.ne w 7)`), edge arguments into P, and `ret`. Returns the word names or 'fail.
 */
export function xaBeLeafRwBoolClosure(ref: unknown, pset: unknown, qs: unknown, acc: unknown): unknown {
  if ((qs === null)) {
    return acc;
  } else {
    const r = xaBeLeafRwBoolQ(ref, pset, head(qs), xaBeLeafRwSites(ref, head(qs)), acc);
    if (al_eq(r, sym("fail"))) {
      return sym("fail");
    } else {
      return xaBeLeafRwBoolClosure(ref, pset, tail(qs), r);
    }
  }
}

export function xaBeLeafRwBoolQ(ref: unknown, pset: unknown, q: unknown, ss: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else {
    const s = head(ss);
    const ins = nth(2n, s);
    if (al_truthy(xaBeLeafRwEdgeSiteP(ref, s, q, pset))) {
      return xaBeLeafRwBoolQ(ref, pset, q, tail(ss), acc);
    } else if ((al_eq(nth(1n, s), sym("term")) && al_equal(al_str(xaAirTermOp(ins)), "ret"))) {
      return xaBeLeafRwBoolQ(ref, pset, q, tail(ss), acc);
    } else if ((al_eq(nth(1n, s), sym("inst")) &&
      al_equal(xaBeLeafRwOp(ins), "l.val.bits") &&
      al_truthy(xaBeLeafRwTruthySitesP(xaBeLeafRwSites(ref, xaBeLeafRwD0(ins)), xaBeLeafRwD0(ins))))) {
      return xaBeLeafRwBoolQ(ref, pset, q, tail(ss), cons(cons(q, xaBeLeafRwD0(ins)), acc));
    } else {
      return sym("fail");
    }
  }
}

export function xaBeLeafRwTruthySitesP(ss: unknown, w: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if (al_truthy((() => {
    const i = nth(2n, head(ss));
    return (
      al_eq(nth(1n, head(ss)), sym("inst"))
        ? (
          (al_equal(xaBeLeafRwOp(i), "l.eq") || al_equal(xaBeLeafRwOp(i), "l.ne"))
            ? (
              al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), w))
                ? xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 7n)
                : null
            )
            : null
        )
        : null
    );
  })())) {
    return xaBeLeafRwTruthySitesP(tail(ss), w);
  } else {
    return null;
  }
}

/**
 * Rewrite every truthiness test `(l.eq|l.ne (l.val.bits v) 7)` of the words ws to `(l.eq|l.ne vb 0)` and delete the
 * words (R7 consumers).
 */
export function xaBeLeafRwTruthyRewrite(ref: unknown, ws: unknown): unknown {
  if ((ws === null)) {
    return ref;
  } else {
    const q = head(head(ws));
    const w = tail(head(ws));
    const r1 = xaBeLeafRwTruthySites(ref, xaBeLeafRwSites(ref, w), q);
    return xaBeLeafRwTruthyRewrite(xaBeLeafRwDelDef(r1, w, sym("r7")), tail(ws));
  }
}

export function xaBeLeafRwTruthySites(ref: unknown, ss: unknown, q: unknown): unknown {
  if ((ss === null)) {
    return ref;
  } else {
    const i = nth(2n, head(ss));
    const ni = xaAirMkInst(
      xaAirInstDsts(i),
      xaAirInstOp(i),
      [[sym("var"), q], [sym("imm-i"), 0n]],
      xaAirInstFacts(i),
      xaAirInstSrc(i),
      xaAirInstAttrs(i)
    );
    return xaBeLeafRwTruthySites(xaBeLeafRwReplInst(ref, nth(0n, head(ss)), i, ni), tail(ss), q);
  }
}

/**
 * (R11) `raw-bool` carrier transaction for C `bool` parameter pn: the closure is exactly the R7 consumers
 * (truthiness tests, pass-through parameters, `ret`), rewritten in the same transaction; the carrier becomes `i64`
 * (sort `val-bool`).
 */
export function xaBeLeafRwR11Bool(ref: unknown, pn: unknown): unknown {
  const tg = ((ref.get("tags") ?? null).get(pn) ?? null);
  const pset = (
    (al_equal(tg, "val-bool-pending") && al_truthy(xaBeLeafRwEntryPassP(ref, pn)))
      ? xaBeLeafRwPassClosure(ref, [pn])
      : null
  );
  const ws = (al_truthy(pset) ? xaBeLeafRwBoolClosure(ref, pset, pset, null) : sym("fail"));
  if (al_eq(ws, sym("fail"))) {
    return sym("fail");
  } else {
    const r1 = xaBeLeafRwRetypeAll(xaBeLeafRwTruthyRewrite(ref, ws), pset, "i64");
    if ((!(al_truthy(xaBeLeafRwClosureEmptyP(r1, pset))))) {
      return sym("fail");
    } else {
      return xaBeLeafRwDirty(
        xaBeLeafRwLog(
          mapPut(mapPut(r1, "tags", mapPut((r1.get("tags") ?? null), pn, "raw-bool")), "vb", xaBeLeafRwSetAdd((r1.get("vb") ?? null), pset)),
          [sym("r11"), pn, "raw-bool"]
        )
      );
    }
  }
}

/** Canonical operand for a `val-bool` word w = `(l.val.bits v)` when v is in pset or a `t`/`nil` constant, else nil. */
export function xaBeLeafRwBoolWordCanon(ref: unknown, pset: unknown, o: unknown): unknown {
  const wn = xaBeLeafRwVname(o);
  const wi = (al_truthy(wn) ? xaBeLeafRwDop(ref, wn, "l.val.bits") : null);
  const vn = (al_truthy(wi) ? xaBeLeafRwVname(xaBeLeafRwArg(wi, 0n)) : null);
  if ((vn === null)) {
    return null;
  } else if (al_truthy(member(vn, pset))) {
    return [sym("var"), vn];
  } else {
    return xaBeLeafRwBoolConst(ref, vn);
  }
}

/**
 * True when every read of `l.val.bits` word w is a truthiness test `(l.eq|l.ne w 7)` (either order) OR a boolean
 * equality `(l.eq|l.ne w w2)` where w2 is also `(l.val.bits v2)` of a `val-bool` in pset or `h.const t`/`nil`.
 */
export function xaBeLeafRwBoolWordOkP(ref: unknown, pset: unknown, ss: unknown, w: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if (al_truthy((() => {
    const i = nth(2n, head(ss));
    const op = (al_eq(nth(1n, head(ss)), sym("inst")) ? xaBeLeafRwOp(i) : "");
    const a0 = (pairp(xaAirInstArgs(i)) ? xaBeLeafRwArg(i, 0n) : null);
    const a1 = ((pairp(xaAirInstArgs(i)) && pairp(tail(xaAirInstArgs(i)))) ? xaBeLeafRwArg(i, 1n) : null);
    return (
      (al_equal(op, "l.eq") || al_equal(op, "l.ne"))
        ? al_or(
          (
            al_truthy(xaBeLeafRwVarP(a0, w))
              ? al_or(
                xaBeLeafRwImmP(a1, 7n),
                () => al_bool((!(xaBeLeafRwBoolWordCanon(ref, pset, a1) === null)))
              )
              : null
          ),
          () => (
            al_truthy(xaBeLeafRwVarP(a1, w))
              ? al_or(
                xaBeLeafRwImmP(a0, 7n),
                () => al_bool((!(xaBeLeafRwBoolWordCanon(ref, pset, a0) === null)))
              )
              : null
          )
        )
        : null
    );
  })())) {
    return xaBeLeafRwBoolWordOkP(ref, pset, tail(ss), w);
  } else {
    return null;
  }
}

/**
 * Rewrite every truthiness or bool-eq read of words ws (`(q . w)`) to canonical `{0, 1}` comparisons and delete the
 * words (R7 consumers).
 */
export function xaBeLeafRwBoolWordsRw(ref: unknown, pset: unknown, ws: unknown): unknown {
  if ((ws === null)) {
    return ref;
  } else {
    const q = head(head(ws));
    const w = tail(head(ws));
    const r1 = xaBeLeafRwBoolWordSites(ref, pset, xaBeLeafRwSites(ref, w), q, w);
    return xaBeLeafRwBoolWordsRw(xaBeLeafRwDelDef(r1, w, sym("r7")), pset, tail(ws));
  }
}

export function xaBeLeafRwBoolWordSites(ref: unknown, pset: unknown, ss: unknown, q: unknown, w: unknown): unknown {
  if ((ss === null)) {
    return ref;
  } else {
    const i = nth(2n, head(ss));
    const a0 = xaBeLeafRwArg(i, 0n);
    const a1 = xaBeLeafRwArg(i, 1n);
    const na0 = xaBeLeafRwBoolOpRw(ref, pset, a0, q, w);
    const na1 = xaBeLeafRwBoolOpRw(ref, pset, a1, q, w);
    const ni = xaAirMkInst(
      xaAirInstDsts(i),
      xaAirInstOp(i),
      [na0, na1],
      xaAirInstFacts(i),
      xaAirInstSrc(i),
      xaAirInstAttrs(i)
    );
    return xaBeLeafRwBoolWordSites(xaBeLeafRwReplInst(ref, nth(0n, head(ss)), i, ni), pset, tail(ss), q, w);
  }
}

export function xaBeLeafRwBoolOpRw(ref: unknown, pset: unknown, o: unknown, q: unknown, w: unknown): unknown {
  if (al_truthy(xaBeLeafRwVarP(o, w))) {
    return [sym("var"), q];
  } else if (al_truthy(xaBeLeafRwImmP(o, 7n))) {
    return [sym("imm-i"), 0n];
  } else if (al_truthy((() => {
    const c = xaBeLeafRwBoolWordCanon(ref, pset, o);
    return (al_truthy(c) ? al_eq(head(c), sym("imm-i")) : null);
  })())) {
    return xaBeLeafRwBoolWordCanon(ref, pset, o);
  } else {
    return o;
  }
}

/** Classify the extended `raw-bool` closure of carrier set P (admitting truthiness and bool-eq among P / t / nil). */
export function xaBeLeafRwBoolClosureExt(ref: unknown, pset: unknown, qs: unknown, acc: unknown): unknown {
  if ((qs === null)) {
    return acc;
  } else {
    const r = xaBeLeafRwBoolQExt(ref, pset, head(qs), xaBeLeafRwSites(ref, head(qs)), acc);
    if (al_eq(r, sym("fail"))) {
      return sym("fail");
    } else {
      return xaBeLeafRwBoolClosureExt(ref, pset, tail(qs), r);
    }
  }
}

export function xaBeLeafRwBoolQExt(ref: unknown, pset: unknown, q: unknown, ss: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else {
    const s = head(ss);
    const ins = nth(2n, s);
    if (al_truthy(xaBeLeafRwEdgeSiteP(ref, s, q, pset))) {
      return xaBeLeafRwBoolQExt(ref, pset, q, tail(ss), acc);
    } else if ((al_eq(nth(1n, s), sym("term")) && al_equal(al_str(xaAirTermOp(ins)), "ret"))) {
      return xaBeLeafRwBoolQExt(ref, pset, q, tail(ss), acc);
    } else if ((al_eq(nth(1n, s), sym("inst")) &&
      al_equal(xaBeLeafRwOp(ins), "l.val.bits") &&
      al_truthy(xaBeLeafRwBoolWordOkP(ref, pset, xaBeLeafRwSites(ref, xaBeLeafRwD0(ins)), xaBeLeafRwD0(ins))))) {
      return xaBeLeafRwBoolQExt(ref, pset, q, tail(ss), cons(cons(q, xaBeLeafRwD0(ins)), acc));
    } else {
      return sym("fail");
    }
  }
}

/** Pending `bool` parameters of ref. */
export function xaBeLeafRwPendingBool(ref: unknown, ps: unknown): unknown {
  return xaBeLeafRwPendingBoolAcc(ref, ps, null);
}

export function xaBeLeafRwPendingBoolAcc(ref: unknown, ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if (al_equal(((ref.get("tags") ?? null).get(head(head(ps))) ?? null), "val-bool-pending")) {
    return xaBeLeafRwPendingBoolAcc(ref, tail(ps), cons(head(head(ps)), acc));
  } else {
    return xaBeLeafRwPendingBoolAcc(ref, tail(ps), acc);
  }
}

export function xaBeLeafRwAllEntryPassP(ref: unknown, ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwEntryPassP(ref, head(ps)))) {
    return xaBeLeafRwAllEntryPassP(ref, tail(ps));
  } else {
    return null;
  }
}

/**
 * (R11, joint `raw-bool` batch) over all pending `bool` parameters (needed when two bool parameters are compared with
 * `(eq a b)`): rewrites truthiness and bool-eq comparisons atomically and retypes all carriers to `i64`.
 */
export function xaBeLeafRwR11BoolJoint(ref: unknown): unknown {
  const bpend = xaBeLeafRwPendingBool(ref, (ref.get("params") ?? null));
  const pset = (
    (pairp(bpend) && al_truthy(xaBeLeafRwAllEntryPassP(ref, bpend)))
      ? xaBeLeafRwPassClosure(ref, bpend)
      : null
  );
  const ws = (al_truthy(pset) ? xaBeLeafRwBoolClosureExt(ref, pset, pset, null) : sym("fail"));
  if (al_eq(ws, sym("fail"))) {
    return sym("fail");
  } else {
    const r1 = xaBeLeafRwRetypeAll(xaBeLeafRwBoolWordsRw(ref, pset, ws), pset, "i64");
    if ((!(al_truthy(xaBeLeafRwClosureEmptyP(r1, pset))))) {
      return sym("fail");
    } else {
      return xaBeLeafRwDirty(
        xaBeLeafRwLog(
          mapPut(mapPut(r1, "tags", xaBeLeafRwTagAll((r1.get("tags") ?? null), bpend, "raw-bool")), "vb", xaBeLeafRwSetAdd((r1.get("vb") ?? null), pset)),
          [sym("r11"), bpend, "raw-bool"]
        )
      );
    }
  }
}

export function xaBeLeafRwSetAdd(m: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    if ((m === null)) {
      return new Map();
    } else {
      return m;
    }
  } else {
    return xaBeLeafRwSetAdd(mapPut(((m === null) ? new Map() : m), head(xs), true), tail(xs));
  }
}

/** f64-typed operand check: an `f64` SSA value of ref. */
export function xaBeLeafRwF64VarP(ref: unknown, o: unknown): unknown {
  const n = xaBeLeafRwVname(o);
  return (
    al_truthy(n)
      ? (() => {
        const d = xaBeLeafRwDef(ref, n);
        if ((d === null)) {
          return null;
        } else if (al_eq(tail(d), sym("param"))) {
          return al_equal(al_str(xaAirVParamType(xaBeLeafRwFindParam(xaBeLeafRbParams(xaBeLeafRwBlk(ref, head(d))), n))), "f64");
        } else {
          return al_equal(xaBeLeafRwDty(tail(d)), "f64");
        }
      })()
      : null
  );
}

export function xaBeLeafRwFindParam(ps: unknown, n: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_equal(head(head(ps)), n)) {
    return head(ps);
  } else {
    return xaBeLeafRwFindParam(tail(ps), n);
  }
}

/**
 * Fresh non-escaping `f64` boxes of ref: `(b payload footprint-insts blk)` for the inline triple
 * `p = l.alloc 16 4312; l.store f64 p 8 r; b = l.tag p 5` (one block, this order, p read only by the store and tag) or
 * `b = call.rt rt_f64_box r`.
 */
export function xaBeLeafRwBoxes(ref: unknown): unknown {
  return xaBeLeafRwBoxesNs(ref, (ref.get("order") ?? null), null);
}

export function xaBeLeafRwBoxesNs(ref: unknown, ns: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafRwBoxesNs(ref, tail(ns), xaBeLeafRwBoxesIs(ref, head(ns), xaBeLeafRbInsts(xaBeLeafRwBlk(ref, head(ns))), acc));
  }
}

export function xaBeLeafRwBoxesIs(ref: unknown, bn: unknown, is: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return acc;
  } else {
    const i = head(is);
    const op = xaBeLeafRwOp(i);
    if ((al_equal(xaBeLeafRwRtSym(i), "rt_f64_box") &&
      (xaListLen(xaAirInstArgs(i)) === 2n) &&
      al_truthy(xaBeLeafRwF64VarP(ref, xaBeLeafRwArg(i, 1n))))) {
      return xaBeLeafRwBoxesIs(ref, bn, tail(is), cons([xaBeLeafRwD0(i), xaBeLeafRwArg(i, 1n), [i], bn], acc));
    } else if ((al_equal(op, "l.alloc") &&
      al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 0n), 16n)) &&
      al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 4312n)))) {
      const m = xaBeLeafRwBoxTail(ref, xaBeLeafRwD0(i), tail(is), null);
      return xaBeLeafRwBoxesIs(ref, bn, tail(is), (al_truthy(m) ? cons([nth(0n, m), nth(1n, m), cons(i, nth(2n, m)), bn], acc) : acc));
    } else {
      return xaBeLeafRwBoxesIs(ref, bn, tail(is), acc);
    }
  }
}

export function xaBeLeafRwBoxTail(ref: unknown, p: unknown, is: unknown, st: unknown): unknown {
  if ((is === null)) {
    return null;
  } else if (((st === null) &&
    al_equal(xaBeLeafRwOp(head(is)), "l.store") &&
    (xaListLen(xaAirInstArgs(head(is))) === 4n) &&
    al_truthy(xaBeLeafOpTyP(xaBeLeafRwArg(head(is), 0n), "f64")) &&
    al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(head(is), 1n), p)) &&
    al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(head(is), 2n), 8n)) &&
    al_truthy(xaBeLeafRwF64VarP(ref, xaBeLeafRwArg(head(is), 3n))))) {
    return xaBeLeafRwBoxTail(ref, p, tail(is), head(is));
  } else if ((al_truthy(st) &&
    al_equal(xaBeLeafRwOp(head(is)), "l.tag") &&
    al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(head(is), 0n), p)) &&
    al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(head(is), 1n), 5n)) &&
    (xaBeLeafRwNuses(ref, p) === 2n))) {
    return [xaBeLeafRwD0(head(is)), xaBeLeafRwArg(st, 3n), [st, head(is)]];
  } else {
    return xaBeLeafRwBoxTail(ref, p, tail(is), st);
  }
}

/**
 * Admitted map name -> payload operand: raw-f64 parameters (payload themselves) and boxes (their `f64` payload),
 * then promoted `f64` selects and block parameters to a fixpoint.
 */
export function xaBeLeafRwF64Admit(ref: unknown, fpend: unknown, boxes: unknown): unknown {
  return xaBeLeafRwF64Promote(ref, xaBeLeafRwF64AdmitBoxes(boxes, xaBeLeafRwF64AdmitPs(fpend, new Map())));
}

export function xaBeLeafRwF64AdmitPs(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    return xaBeLeafRwF64AdmitPs(tail(ps), mapPut(m, head(ps), [sym("var"), head(ps)]));
  }
}

export function xaBeLeafRwF64AdmitBoxes(bs: unknown, m: unknown): unknown {
  if ((bs === null)) {
    return m;
  } else {
    return xaBeLeafRwF64AdmitBoxes(tail(bs), mapPut(m, nth(0n, head(bs)), nth(1n, head(bs))));
  }
}

export function xaBeLeafRwF64Promote(ref: unknown, adm: unknown): unknown {
  const adm1 = xaBeLeafRwF64PromoteNs(ref, (ref.get("order") ?? null), adm);
  if ((al_len(adm1) === al_len(adm))) {
    return adm;
  } else {
    return xaBeLeafRwF64Promote(ref, adm1);
  }
}

export function xaBeLeafRwF64PromoteNs(ref: unknown, ns: unknown, adm: unknown): unknown {
  if ((ns === null)) {
    return adm;
  } else {
    const b = xaBeLeafRwBlk(ref, head(ns));
    const adm1 = xaBeLeafRwF64PromoteIs(xaBeLeafRbInsts(b), adm);
    const a2 = (
      al_equal(head(ns), head((ref.get("order") ?? null)))
        ? adm1
        : xaBeLeafRwF64PromotePs(xaBeLeafRbParams(b), 0n, xaBeLeafRwRefsTo(ref, head(ns)), adm1)
    );
    return xaBeLeafRwF64PromoteNs(ref, tail(ns), a2);
  }
}

export function xaBeLeafRwF64PromoteIs(is: unknown, adm: unknown): unknown {
  if ((is === null)) {
    return adm;
  } else if ((al_equal(xaBeLeafRwOp(head(is)), "l.select") &&
    al_equal(xaBeLeafRwDty(head(is)), "val") &&
    (!adm.has(xaBeLeafRwD0(head(is)))) &&
    al_truthy(xaBeLeafRwVname(xaBeLeafRwArg(head(is), 1n))) &&
    adm.has(xaBeLeafRwVname(xaBeLeafRwArg(head(is), 1n))) &&
    al_truthy(xaBeLeafRwVname(xaBeLeafRwArg(head(is), 2n))) &&
    adm.has(xaBeLeafRwVname(xaBeLeafRwArg(head(is), 2n))))) {
    return xaBeLeafRwF64PromoteIs(tail(is), mapPut(adm, xaBeLeafRwD0(head(is)), [sym("var"), xaBeLeafRwD0(head(is))]));
  } else {
    return xaBeLeafRwF64PromoteIs(tail(is), adm);
  }
}

export function xaBeLeafRwF64PromotePs(ps: unknown, j: unknown, rs: unknown, adm: unknown): unknown {
  if ((ps === null)) {
    return adm;
  } else if ((pairp(rs) &&
    al_equal(al_str(xaAirVParamType(head(ps))), "val") &&
    (!adm.has(head(head(ps)))) &&
    al_truthy(xaBeLeafRwAllArgsInP(rs, j, mapKeys(adm))))) {
    return xaBeLeafRwF64PromotePs(tail(ps), al_wrap((j + 1n)), rs, mapPut(adm, head(head(ps)), [sym("var"), head(head(ps))]));
  } else {
    return xaBeLeafRwF64PromotePs(tail(ps), al_wrap((j + 1n)), rs, adm);
  }
}

/**
 * Provenance-true check b1s of admitted values: `(l.eq (l.and (l.val.bits a) 7) 5)` (tag 5) and
 * `(l.eq (l.and (l.load i64 a|alias -5) 248) 216)` (header 4312 subtag), proved by provenance, never by an interval.
 */
export function xaBeLeafRwF64Trues(ref: unknown, adm: unknown, ns: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return acc;
  } else {
    return xaBeLeafRwF64Trues(ref, adm, tail(ns), xaBeLeafRwF64TruesIs(ref, adm, xaBeLeafRbInsts(xaBeLeafRwBlk(ref, head(ns))), acc));
  }
}

export function xaBeLeafRwF64TruesIs(ref: unknown, adm: unknown, is: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return acc;
  } else {
    return xaBeLeafRwF64TruesIs(ref, adm, tail(is), (al_truthy(xaBeLeafRwF64TrueP(ref, adm, head(is))) ? cons(xaBeLeafRwD0(head(is)), acc) : acc));
  }
}

export function xaBeLeafRwF64TrueP(ref: unknown, adm: unknown, i: unknown): unknown {
  return (
    al_equal(xaBeLeafRwOp(i), "l.eq")
      ? (() => {
        const t1 = xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(i, 0n)), "l.and");
        return (
          al_truthy(t1)
            ? ((al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 5n)) &&
              al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(t1, 1n), 7n))) ? (() => {
              const w = xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(t1, 0n)), "l.val.bits");
              return (al_truthy(w) ? xaBeLeafRwF64BaseP(ref, adm, xaBeLeafRwArg(w, 0n)) : null);
            })() : ((al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 216n)) &&
              al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(t1, 1n), 248n))) ? (() => {
              const h = xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(t1, 0n)), "l.load");
              return (al_truthy(h) ? xaBeLeafRwHdrLoadP(ref, adm, h) : null);
            })() : null))
            : null
        );
      })()
      : null
  );
}

/** Admitted base: an admitted value or an `h.refine` alias `(h.refine a (fact (tag 5)))` of one. */
export function xaBeLeafRwF64BaseP(ref: unknown, adm: unknown, o: unknown): unknown {
  const n = xaBeLeafRwVname(o);
  if ((n === null)) {
    return null;
  } else if (adm.has(n)) {
    return true;
  } else {
    const r = xaBeLeafRwDop(ref, n, "h.refine");
    return (al_truthy(r) ? al_bool(adm.has(xaBeLeafRwVname(xaBeLeafRwArg(r, 0n)))) : null);
  }
}

export function xaBeLeafRwHdrLoadP(ref: unknown, adm: unknown, h: unknown): unknown {
  return (
    al_truthy(xaBeLeafOpTyP(xaBeLeafRwArg(h, 0n), "i64"))
      ? (
        al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(h, 2n), -5n))
          ? (
            (xaListLen(xaAirInstArgs(h)) === 3n)
              ? xaBeLeafRwF64BaseP(ref, adm, xaBeLeafRwArg(h, 1n))
              : null
          )
          : null
      )
      : null
  );
}

export function xaBeLeafRwPayLoadP(ref: unknown, adm: unknown, h: unknown): unknown {
  return (
    al_equal(xaBeLeafRwOp(h), "l.load")
      ? (
        al_truthy(xaBeLeafOpTyP(xaBeLeafRwArg(h, 0n), "f64"))
          ? (
            al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(h, 2n), 3n))
              ? (
                (xaListLen(xaAirInstArgs(h)) === 3n)
                  ? xaBeLeafRwF64BaseP(ref, adm, xaBeLeafRwArg(h, 1n))
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Fold every `br` whose condition is in the provenance-true set T to its true edge, propagate constant-`b1` block
 * parameters (every remaining incoming argument true), and prune the false-edge blocks, to a fixpoint.
 */
export function xaBeLeafRwFoldTrues(ref: unknown, trues: unknown, fuel: unknown): unknown {
  const r1 = xaBeLeafRwPrune(xaBeLeafRwFoldTruesNs(ref, (ref.get("order") ?? null), trues));
  const trues1 = xaBeLeafRwTrueParams(r1, tail((r1.get("order") ?? null)), trues);
  if (((fuel <= 0n) || (xaListLen(trues1) === xaListLen(trues)))) {
    return r1;
  } else {
    return xaBeLeafRwFoldTrues(r1, trues1, al_wrap((fuel - 1n)));
  }
}

export function xaBeLeafRwFoldTruesNs(ref: unknown, ns: unknown, trues: unknown): unknown {
  if ((ns === null)) {
    return ref;
  } else {
    const b = xaBeLeafRwBlk(ref, head(ns));
    const ta = (al_equal(xaBeLeafRwTop(b), "br") ? xaAirTermArgs(xaBeLeafRbTerm(b)) : null);
    const c = (al_truthy(ta) ? xaBeLeafRwVname(head(ta)) : null);
    return xaBeLeafRwFoldTruesNs((
      (al_truthy(c) && al_truthy(member(c, trues)))
        ? xaBeLeafRwLog(
          xaBeLeafRwSetTerm(ref, head(ns), xaAirMkTerm("jump", [nth(1n, ta)], null, null)),
          [sym("r11f"), head(ns)]
        )
        : ref
    ), tail(ns), trues);
  }
}

export function xaBeLeafRwTrueParams(ref: unknown, ns: unknown, trues: unknown): unknown {
  if ((ns === null)) {
    return trues;
  } else {
    const b = xaBeLeafRwBlk(ref, head(ns));
    const rs = xaBeLeafRwRefsTo(ref, head(ns));
    return xaBeLeafRwTrueParams(ref, tail(ns), xaBeLeafRwTruePs(xaBeLeafRbParams(b), 0n, rs, trues));
  }
}

export function xaBeLeafRwTruePs(ps: unknown, j: unknown, rs: unknown, trues: unknown): unknown {
  if ((ps === null)) {
    return trues;
  } else if ((pairp(rs) &&
    al_equal(al_str(xaAirVParamType(head(ps))), "b1") &&
    (!(al_truthy(member(head(head(ps)), trues)))) &&
    al_truthy(xaBeLeafRwAllArgsInP(rs, j, trues)))) {
    return xaBeLeafRwTruePs(tail(ps), al_wrap((j + 1n)), rs, cons(head(head(ps)), trues));
  } else {
    return xaBeLeafRwTruePs(tail(ps), al_wrap((j + 1n)), rs, trues);
  }
}

/**
 * Classify every remaining read of admitted value a (after the provenance folds): `ret` of a C `-> f64` export, a
 * value operand of an admitted select, an edge argument into an admitted parameter, or an unbox read (tag check word,
 * `h.refine` alias, header load, payload load). Returns the list of unbox-read instructions or 'fail.
 */
export function xaBeLeafRwF64Sites(ref: unknown, adm: unknown, trues: unknown, a: unknown, ss: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else {
    const s = head(ss);
    const i = nth(2n, s);
    const op = (al_eq(nth(1n, s), sym("inst")) ? xaBeLeafRwOp(i) : "");
    if (al_truthy(xaBeLeafRwEdgeSiteP(ref, s, a, mapKeys(adm)))) {
      return xaBeLeafRwF64Sites(ref, adm, trues, a, tail(ss), acc);
    } else if ((al_eq(nth(1n, s), sym("term")) &&
      al_equal(al_str(xaAirTermOp(i)), "ret") &&
      al_equal((ref.get("cret") ?? null), "f64"))) {
      return xaBeLeafRwF64Sites(ref, adm, trues, a, tail(ss), acc);
    } else if ((al_equal(op, "l.select") &&
      adm.has(xaBeLeafRwD0(i)) &&
      (!(al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), a)))))) {
      return xaBeLeafRwF64Sites(ref, adm, trues, a, tail(ss), acc);
    } else if ((al_equal(op, "l.val.bits") && al_truthy(xaBeLeafRwTagwordOkP(ref, trues, xaBeLeafRwD0(i))))) {
      return xaBeLeafRwF64Sites(ref, adm, trues, a, tail(ss), cons(i, acc));
    } else if ((al_equal(op, "h.refine") && al_truthy(xaBeLeafRwRefineOkP(ref, adm, trues, xaBeLeafRwD0(i))))) {
      return xaBeLeafRwF64Sites(ref, adm, trues, a, tail(ss), cons(i, acc));
    } else if ((al_equal(op, "l.load") &&
      al_truthy(xaBeLeafRwHdrLoadP(ref, adm, i)) &&
      al_truthy(xaBeLeafRwHdrUsesOkP(ref, trues, xaBeLeafRwD0(i))))) {
      return xaBeLeafRwF64Sites(ref, adm, trues, a, tail(ss), cons(i, acc));
    } else if ((al_equal(op, "l.load") && al_truthy(xaBeLeafRwPayLoadP(ref, adm, i)))) {
      return xaBeLeafRwF64Sites(ref, adm, trues, a, tail(ss), cons(i, acc));
    } else {
      return sym("fail");
    }
  }
}

/** A tag-check word: read only by `(l.and w 7)` tags read only by provenance-true `(l.eq t 5)` checks. */
export function xaBeLeafRwTagwordOkP(ref: unknown, trues: unknown, w: unknown): unknown {
  return xaBeLeafRwChainOkP(ref, trues, xaBeLeafRwSites(ref, w), w, 7n);
}

/** A header word: read only by `(l.and h 248)` read only by provenance-true `(l.eq m 216)` checks. */
export function xaBeLeafRwHdrUsesOkP(ref: unknown, trues: unknown, h: unknown): unknown {
  return xaBeLeafRwChainOkP(ref, trues, xaBeLeafRwSites(ref, h), h, 248n);
}

export function xaBeLeafRwChainOkP(ref: unknown, trues: unknown, ss: unknown, w: unknown, mask: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if (al_truthy((() => {
    const i = nth(2n, head(ss));
    return (
      al_eq(nth(1n, head(ss)), sym("inst"))
        ? (
          al_equal(xaBeLeafRwOp(i), "l.and")
            ? (
              al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), w))
                ? (
                  al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), mask))
                    ? xaBeLeafRwTrueUsesOkP(ref, trues, xaBeLeafRwSites(ref, xaBeLeafRwD0(i)))
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  })())) {
    return xaBeLeafRwChainOkP(ref, trues, tail(ss), w, mask);
  } else {
    return null;
  }
}

export function xaBeLeafRwTrueUsesOkP(ref: unknown, trues: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if ((al_eq(nth(1n, head(ss)), sym("inst")) &&
    al_truthy(member(xaBeLeafRwD0(nth(2n, head(ss))), trues)) &&
    al_truthy(xaBeLeafRwTrueEdgeUsesOkP(ref, trues, xaBeLeafRwD0(nth(2n, head(ss))))))) {
    return xaBeLeafRwTrueUsesOkP(ref, trues, tail(ss));
  } else {
    return null;
  }
}

export function xaBeLeafRwTrueEdgeUsesOkP(ref: unknown, trues: unknown, c: unknown): unknown {
  return xaBeLeafRwTrueEdgeSitesP(ref, trues, xaBeLeafRwSites(ref, c), c);
}

export function xaBeLeafRwTrueEdgeSitesP(ref: unknown, trues: unknown, ss: unknown, c: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwEdgeSiteP(ref, head(ss), c, trues))) {
    return xaBeLeafRwTrueEdgeSitesP(ref, trues, tail(ss), c);
  } else {
    return null;
  }
}

/** An `h.refine` alias read only by header and payload loads. */
export function xaBeLeafRwRefineOkP(ref: unknown, adm: unknown, trues: unknown, r: unknown): unknown {
  return xaBeLeafRwRefineSitesP(ref, adm, trues, xaBeLeafRwSites(ref, r));
}

export function xaBeLeafRwRefineSitesP(ref: unknown, adm: unknown, trues: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if (al_truthy((() => {
    const i = nth(2n, head(ss));
    return (
      al_eq(nth(1n, head(ss)), sym("inst"))
        ? al_or(
          (
            al_truthy(xaBeLeafRwHdrLoadP(ref, adm, i))
              ? (al_equal(xaBeLeafRwOp(i), "l.load") ? xaBeLeafRwHdrUsesOkP(ref, trues, xaBeLeafRwD0(i)) : null)
              : null
          ),
          () => xaBeLeafRwPayLoadP(ref, adm, i)
        )
        : null
    );
  })())) {
    return xaBeLeafRwRefineSitesP(ref, adm, trues, tail(ss));
  } else {
    return null;
  }
}

/** Classify the reads of every admitted name; returns all unbox-read instructions or 'fail. */
export function xaBeLeafRwF64Classify(ref: unknown, adm: unknown, trues: unknown, ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const r = xaBeLeafRwF64Sites(ref, adm, trues, head(ks), xaBeLeafRwSites(ref, head(ks)), acc);
    if (al_eq(r, sym("fail"))) {
      return sym("fail");
    } else {
      return xaBeLeafRwF64Classify(ref, adm, trues, tail(ks), r);
    }
  }
}

/** Payload operand of the admitted base of a payload/header load (through an `h.refine` alias). */
export function xaBeLeafRwF64Payload(ref: unknown, adm: unknown, o: unknown): unknown {
  const n = xaBeLeafRwVname(o);
  if (adm.has(n)) {
    return (adm.get(n) ?? null);
  } else {
    return (adm.get(xaBeLeafRwVname(xaBeLeafRwArg(xaBeLeafRwDop(ref, n, "h.refine"), 0n))) ?? null);
  }
}

/**
 * Apply the transaction footprint: payload loads replaced by their payload, constant-`b1` parameters pruned on every
 * incoming reference, the dead check chains, aliases and header loads deleted, boxes deleted and replaced by their
 * payload, and admitted selects / parameters retyped to `f64`.
 */
export function xaBeLeafRwF64Apply(ref: unknown, adm: unknown, trues: unknown, boxes: unknown, rule: unknown): unknown {
  const r1 = xaBeLeafRwF64Payloads(ref, adm, (ref.get("order") ?? null));
  const r2 = xaBeLeafRwPruneTrueParams(r1, trues, tail((r1.get("order") ?? null)));
  const r3 = xaBeLeafRwF64DelChains(r2, adm);
  const r4 = xaBeLeafRwF64DelBoxes(r3, boxes);
  const r5 = xaBeLeafRwF64Retype(r4, mapKeys(adm));
  return r5;
}

export function xaBeLeafRwF64Payloads(ref: unknown, adm: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return ref;
  } else {
    return xaBeLeafRwF64Payloads(xaBeLeafRwF64PayloadsIs(ref, adm, xaBeLeafRbInsts(xaBeLeafRwBlk(ref, head(ns)))), adm, tail(ns));
  }
}

export function xaBeLeafRwF64PayloadsIs(ref: unknown, adm: unknown, is: unknown): unknown {
  if ((is === null)) {
    return ref;
  } else if (al_truthy(xaBeLeafRwPayLoadP(ref, adm, head(is)))) {
    const f = xaBeLeafRwD0(head(is));
    const pl = xaBeLeafRwF64Payload(ref, adm, xaBeLeafRwArg(head(is), 1n));
    return xaBeLeafRwF64PayloadsIs(xaBeLeafRwDelDef(xaBeLeafRwSubst(ref, f, pl), f, sym("r11f")), adm, tail(is));
  } else {
    return xaBeLeafRwF64PayloadsIs(ref, adm, tail(is));
  }
}

export function xaBeLeafRwPruneTrueParams(ref: unknown, trues: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return ref;
  } else {
    return xaBeLeafRwPruneTrueParams(xaBeLeafRwPruneTps(ref, head(ns), trues, 0n), trues, tail(ns));
  }
}

export function xaBeLeafRwPruneTps(ref: unknown, bn: unknown, trues: unknown, j: unknown): unknown {
  const ps = xaBeLeafRbParams(xaBeLeafRwBlk(ref, bn));
  if ((j >= xaListLen(ps))) {
    return ref;
  } else if ((al_truthy(member(head(nth(j, ps)), trues)) && (xaBeLeafRwNuses(ref, head(nth(j, ps))) === 0n))) {
    const r = xaBeLeafRwR10p(ref, bn, j);
    if (al_eq(r, sym("fail"))) {
      return ref;
    } else {
      return xaBeLeafRwPruneTps(r, bn, trues, j);
    }
  } else {
    return xaBeLeafRwPruneTps(ref, bn, trues, al_wrap((j + 1n)));
  }
}

/** Delete the provenance check chains, header loads and aliases now unread (checks, tags, words, loads, refines). */
export function xaBeLeafRwF64DelChains(ref: unknown, adm: unknown): unknown {
  const r = xaBeLeafRwF64DelPass(ref, adm, xaBeLeafRwAllDsts(ref), null);
  if (al_truthy(tail(r))) {
    return xaBeLeafRwF64DelChains(head(r), adm);
  } else {
    return head(r);
  }
}

export function xaBeLeafRwF64DelPass(ref: unknown, adm: unknown, ns: unknown, chg: unknown): unknown {
  if ((ns === null)) {
    return cons(ref, chg);
  } else {
    const i = xaBeLeafRwDinst(ref, head(ns));
    if ((al_truthy(i) &&
      (xaBeLeafRwNuses(ref, head(ns)) === 0n) &&
      al_truthy(xaBeLeafRwF64ChainInstP(ref, adm, i)))) {
      return xaBeLeafRwF64DelPass(xaBeLeafRwDelDef(ref, head(ns), sym("r11f")), adm, tail(ns), true);
    } else {
      return xaBeLeafRwF64DelPass(ref, adm, tail(ns), chg);
    }
  }
}

export function xaBeLeafRwF64ChainInstP(ref: unknown, adm: unknown, i: unknown): unknown {
  const op = xaBeLeafRwOp(i);
  return al_or(
    (al_equal(op, "l.load") ? xaBeLeafRwHdrLoadP(ref, adm, i) : null),
    () => (
      (al_equal(op, "h.refine") && adm.has(xaBeLeafRwVname(xaBeLeafRwArg(i, 0n))))
        ? true
        : (
          (al_equal(op, "l.val.bits") && adm.has(xaBeLeafRwVname(xaBeLeafRwArg(i, 0n))))
            ? true
            : (
              (al_equal(op, "l.and") || al_equal(op, "l.eq"))
                ? (
                  al_truthy(xaBeLeafRwPureP(i))
                    ? (() => {
                      const s = xaBeLeafRwDinst(ref, xaBeLeafRwVname(xaBeLeafRwArg(i, 0n)));
                      return (al_truthy(s) ? xaBeLeafRwF64ChainInstP(ref, adm, s) : null);
                    })()
                    : null
                )
                : null
            )
        )
    )
  );
}

export function xaBeLeafRwF64DelBoxes(ref: unknown, bs: unknown): unknown {
  if ((bs === null)) {
    return ref;
  } else {
    const b = xaBeLeafRwBoxNamed(xaBeLeafRwBoxes(ref), nth(0n, head(bs)));
    const r1 = (al_truthy(b) ? xaBeLeafRwSubst(ref, nth(0n, b), nth(1n, b)) : ref);
    const r2 = (
      al_truthy(b)
        ? xaBeLeafRwDelInsts(r1, nth(3n, b), xaBeLeafRwBoxInsts(r1, nth(3n, b), nth(2n, b)))
        : r1
    );
    return xaBeLeafRwF64DelBoxes(xaBeLeafRwLog(r2, [sym("r5f"), nth(0n, head(bs))]), tail(bs));
  }
}

/** Box record named bn among bs, or nil. */
export function xaBeLeafRwBoxNamed(bs: unknown, bn: unknown): unknown {
  if ((bs === null)) {
    return null;
  } else if (al_equal(nth(0n, head(bs)), bn)) {
    return head(bs);
  } else {
    return xaBeLeafRwBoxNamed(tail(bs), bn);
  }
}

/** Current records (by destination name, or by identity for the 0-destination store) of footprint is in block bn. */
export function xaBeLeafRwBoxInsts(ref: unknown, bn: unknown, is: unknown): unknown {
  return is;
}

export function xaBeLeafRwDelInsts(ref: unknown, bn: unknown, is: unknown): unknown {
  if ((is === null)) {
    return ref;
  } else {
    const b = xaBeLeafRwBlk(ref, bn);
    return xaBeLeafRwDelInsts(xaBeLeafRwLog(
      xaBeLeafRwPutBlk(
        ref,
        xaBeLeafRbMk(
          bn,
          xaBeLeafRbParams(b),
          xaBeLeafRwRmInst(xaBeLeafRbInsts(b), head(is), null),
          xaBeLeafRbTerm(b),
          xaBeLeafRbAttrs(b)
        )
      ),
      [sym("r5f"), bn, xaBeLeafRwD0(head(is)), xaBeLeafRwOp(head(is))]
    ), bn, tail(is));
  }
}

export function xaBeLeafRwF64Retype(ref: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return ref;
  } else {
    const d = xaBeLeafRwDef(ref, head(ks));
    return xaBeLeafRwF64Retype(((d === null) ? ref : (al_eq(tail(d), sym("param")) ? xaBeLeafRwRetypeParam(ref, head(ks), "f64") : (al_equal(xaBeLeafRwOp(tail(d)), "l.select") ? xaBeLeafRwRetypeDst(ref, head(ks), "f64", null) : ref))), tail(ks));
  }
}

/**
 * Joint `raw-f64` R11 batch over the pending `f64` parameters FP (or, with FP empty, a pure R5f transaction) together
 * with every fresh box and every value they promote: fold the provenance-true checks, remove the false-edge blocks
 * under (a), require the whole use closure to be admitted, then apply; all-or-nothing. The admission is recomputed on
 * the folded function and must contain every value admitted before the fold; it may grow when a join parameter loses
 * its only non-box incoming values with the removed false-edge copies (the untyped `(f64+ a b)` shape, whose shared
 * `rt_b_f64_add` cold arm R0 split per edge feeds the result join).
 */
export function xaBeLeafRwF64Tx(ref: unknown, fpend: unknown, rule: unknown): unknown {
  const boxes = xaBeLeafRwBoxes(ref);
  const adm = xaBeLeafRwF64Admit(ref, fpend, boxes);
  const trues = xaBeLeafRwF64Trues(ref, adm, (ref.get("order") ?? null), null);
  if (((fpend === null) && (boxes === null))) {
    return sym("fail");
  } else {
    const r1 = xaBeLeafRwFoldTrues(ref, trues, 16n);
    const adm1 = xaBeLeafRwF64Admit(r1, fpend, xaBeLeafRwBoxes(r1));
    const trues1 = xaBeLeafRwTrueParams(r1, tail((r1.get("order") ?? null)), trues);
    const cl = xaBeLeafRwF64Classify(r1, adm1, trues1, mapKeys(adm1), null);
    if ((al_eq(cl, sym("fail")) ||
      (al_len(adm1) < al_len(adm)) ||
      (!(al_truthy(xaBeLeafRwAdmSubP(adm, adm1, mapKeys(adm))))))) {
      return sym("fail");
    } else {
      const r2 = xaBeLeafRwF64Apply(r1, adm1, trues1, xaBeLeafRwBoxes(r1), rule);
      if (((!(al_truthy(xaBeLeafRwClosureEmptyP(r2, xaBeLeafRwF64Live(r2, mapKeys(adm1)))))) ||
        (!(al_truthy(xaBeLeafRwBoxesGoneP(r2, boxes)))))) {
        return sym("fail");
      } else {
        return xaBeLeafRwDirty(
          xaBeLeafRwLog(
            mapPut(r2, "tags", xaBeLeafRwTagAll((r2.get("tags") ?? null), fpend, "raw-f64")),
            [rule, fpend]
          )
        );
      }
    }
  }
}

/** True when every key of ks (admitted in adm) is admitted in adm1. */
export function xaBeLeafRwAdmSubP(adm: unknown, adm1: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (adm1.has(head(ks))) {
    return xaBeLeafRwAdmSubP(adm, adm1, tail(ks));
  } else {
    return null;
  }
}

export function xaBeLeafRwF64Live(ref: unknown, ks: unknown): unknown {
  return xaBeLeafRwF64LiveAcc(ref, ks, null);
}

export function xaBeLeafRwF64LiveAcc(ref: unknown, ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else if (al_truthy(xaBeLeafRwDef(ref, head(ks)))) {
    return xaBeLeafRwF64LiveAcc(ref, tail(ks), cons(head(ks), acc));
  } else {
    return xaBeLeafRwF64LiveAcc(ref, tail(ks), acc);
  }
}

export function xaBeLeafRwBoxesGoneP(ref: unknown, bs: unknown): unknown {
  if ((bs === null)) {
    return true;
  } else if ((xaBeLeafRwNuses(ref, nth(0n, head(bs))) > 0n)) {
    return null;
  } else {
    return xaBeLeafRwBoxesGoneP(ref, tail(bs));
  }
}

export function xaBeLeafRwTagAll(m: unknown, ps: unknown, tg: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    return xaBeLeafRwTagAll(mapPut(m, head(ps), tg), tail(ps), tg);
  }
}

/** (R11, joint `raw-f64` batch) over every pending `f64` parameter. */
export function xaBeLeafRwR11F64(ref: unknown): unknown {
  const fpend = xaBeLeafRwPendingF64(ref, (ref.get("params") ?? null));
  if ((fpend === null)) {
    return sym("fail");
  } else {
    return xaBeLeafRwF64Tx(ref, fpend, sym("r11"));
  }
}

export function xaBeLeafRwPendingF64(ref: unknown, ps: unknown): unknown {
  return xaBeLeafRwPendingF64Acc(ref, ps, null);
}

export function xaBeLeafRwPendingF64Acc(ref: unknown, ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if (al_equal(((ref.get("tags") ?? null).get(head(head(ps))) ?? null), "f64-pending")) {
    return xaBeLeafRwPendingF64Acc(ref, tail(ps), cons(head(head(ps)), acc));
  } else {
    return xaBeLeafRwPendingF64Acc(ref, tail(ps), acc);
  }
}

/** (R5f) Box-only transaction (no pending `f64` parameter). */
export function xaBeLeafRwR5f(ref: unknown): unknown {
  if (pairp(xaBeLeafRwPendingF64(ref, (ref.get("params") ?? null)))) {
    return sym("fail");
  } else {
    return xaBeLeafRwF64Tx(ref, null, sym("r5f"));
  }
}

