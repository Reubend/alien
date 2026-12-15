// [Alien pure view (ts) | 296 fns, 0 structs | 0 effectful]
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

/**
 * Match `n1` of an `int` type guard: either `(= g1 (l.eq tn 6))` alone, OR recomputed `w2 = (l.val.bits r); t2 = (l.and w2 7); g1 = (l.eq t2 6)`
 * congruent to `w`, all local to `n1`; returns `(g1 . extra-sweep-names)` or nil.
 */
export function xaBeLeafRwIntGuardN1(ref: unknown, nb: unknown, nta: unknown, tn: unknown, w: unknown): unknown {
  const g1 = (al_truthy(nta) ? xaBeLeafRwVname(head(nta)) : null);
  const g1i = xaBeLeafRwDop(ref, g1, "l.eq");
  const is = xaBeLeafRbInsts(nb);
  if (((g1i === null) ||
    (!(al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(g1i, 1n), 6n)))) ||
    (!(xaBeLeafRwNuses(ref, g1) === 1n)))) {
    return null;
  } else if ((al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(g1i, 0n), tn)) && al_equal(is, [g1i]))) {
    return cons(g1, null);
  } else if (((xaListLen(is) === 3n) && al_equal(nth(2n, is), g1i))) {
    const i0 = nth(0n, is);
    const i1 = nth(1n, is);
    const w2 = xaBeLeafRwD0(i0);
    const t2 = xaBeLeafRwD0(i1);
    if ((al_equal(xaBeLeafRwOp(i0), "l.val.bits") &&
      al_truthy(xaBeLeafRwWordEqP(ref, w2, w)) &&
      al_equal(xaBeLeafRwOp(i1), "l.and") &&
      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i1, 0n), w2)) &&
      al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i1, 1n), 7n)) &&
      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(g1i, 0n), t2)) &&
      (xaBeLeafRwNuses(ref, w2) === 1n) &&
      (xaBeLeafRwNuses(ref, t2) === 1n))) {
      return cons(g1, [w2, t2]);
    } else {
      return null;
    }
  } else {
    return null;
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
  const m1 = (al_truthy(nta) ? xaBeLeafRwIntGuardN1(ref, nb, nta, tn, w) : null);
  const tr = (al_truthy(nta) ? nth(1n, nth(2n, nta)) : null);
  const trb = (al_truthy(tr) ? xaBeLeafRwBlk(ref, tr) : null);
  if ((al_truthy(m1) &&
    al_equal(nth(1n, nth(1n, nta)), ok) &&
    (nth(2n, nth(1n, ta)) === null) &&
    (nth(2n, nth(1n, nta)) === null) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, n1, hn, 2n)) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, tr, n1, 2n)) &&
    al_truthy(trb) &&
    al_truthy(xaBeLeafRwColdP(trb)) &&
    (xaBeLeafRbInsts(trb) === null) &&
    al_truthy(xaBeLeafRwTypeTrapP(xaBeLeafRbTerm(trb))))) {
    return [hn, n1, tr, tn, g0, head(m1)];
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
 * True when operand `o` is a valid `val-bool` word operand for `l.select`: `w`, `nil`=7, `t`=15, a `bool-word-canon`,
 * or (recursively up to depth 3) a single-use `i64` `l.select` of two valid `val-bool` word operands (tail-recursive
 * worklist; single-use guarantees the sibling producer can be rewritten in place to `{0, 1}` with zero external users).
 */
export function xaBeLeafRwBoolSelOpP(ref: unknown, pset: unknown, o: unknown, w: unknown): unknown {
  return xaBeLeafRwBoolSelOpWl(ref, pset, w, [cons(o, 3n)], new Map());
}

export function xaBeLeafRwBoolSelOpWl(ref: unknown, pset: unknown, w: unknown, wl: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else {
    const o = head(head(wl));
    const depth = tail(head(wl));
    const rest = tail(wl);
    if ((al_truthy(xaBeLeafRwVarP(o, w)) ||
      al_truthy(xaBeLeafRwImmP(o, 7n)) ||
      al_truthy(xaBeLeafRwImmP(o, 15n)) ||
      (!(xaBeLeafRwBoolWordCanon(ref, pset, o) === null)))) {
      return xaBeLeafRwBoolSelOpWl(ref, pset, w, rest, seen);
    } else if ((depth <= 0n)) {
      return null;
    } else {
      const sn = xaBeLeafRwVname(o);
      const si = (
        (al_truthy(sn) && (!seen.has(sn)) && (xaBeLeafRwNuses(ref, sn) === 1n))
          ? xaBeLeafRwDop(ref, sn, "l.select")
          : null
      );
      if ((al_truthy(si) &&
        al_equal(xaBeLeafRwDty(si), "i64") &&
        (!(al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(si, 0n), w)))))) {
        const d1 = al_wrap((depth - 1n));
        return xaBeLeafRwBoolSelOpWl(ref, pset, w, cons(cons(xaBeLeafRwArg(si, 1n), d1), cons(cons(xaBeLeafRwArg(si, 2n), d1), rest)), mapPut(seen, sn, true));
      } else {
        return null;
      }
    }
  }
}

/**
 * True when every site of `val-bool` word `w` is a truthiness/bool-eq comparison or a `l.select` of `val-bool` words
 * whose own uses recursively satisfy this predicate (bounded depth, tail-recursive worklist).
 */
export function xaBeLeafRwBoolWordOkP(ref: unknown, pset: unknown, ss: unknown, w: unknown): unknown {
  return xaBeLeafRwBoolWordOkWl(ref, pset, [[ss, w, 4n]]);
}

export function xaBeLeafRwBoolWordOkWl(ref: unknown, pset: unknown, wl: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else {
    const item = head(wl);
    const ss = nth(0n, item);
    const w = nth(1n, item);
    const depth = nth(2n, item);
    const rest = tail(wl);
    if ((ss === null)) {
      return xaBeLeafRwBoolWordOkWl(ref, pset, rest);
    } else if ((depth < 0n)) {
      return null;
    } else {
      const i = nth(2n, head(ss));
      const op = (al_eq(nth(1n, head(ss)), sym("inst")) ? xaBeLeafRwOp(i) : "");
      const as = (al_eq(nth(1n, head(ss)), sym("inst")) ? xaAirInstArgs(i) : null);
      const a0 = (pairp(as) ? head(as) : null);
      const a1 = ((pairp(as) && pairp(tail(as))) ? nth(1n, as) : null);
      const a2 = ((pairp(as) && pairp(tail(as)) && pairp(tail(tail(as)))) ? nth(2n, as) : null);
      const tail_2 = cons([tail(ss), w, depth], rest);
      if (((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
        ((al_truthy(xaBeLeafRwVarP(a0, w)) &&
            (al_truthy(xaBeLeafRwImmP(a1, 7n)) ||
              al_truthy(xaBeLeafRwImmP(a1, 15n)) ||
              (!(xaBeLeafRwBoolWordCanon(ref, pset, a1) === null)))) ||
          (al_truthy(xaBeLeafRwVarP(a1, w)) &&
            (al_truthy(xaBeLeafRwImmP(a0, 7n)) ||
              al_truthy(xaBeLeafRwImmP(a0, 15n)) ||
              (!(xaBeLeafRwBoolWordCanon(ref, pset, a0) === null))))))) {
        return xaBeLeafRwBoolWordOkWl(ref, pset, tail_2);
      } else if ((al_equal(op, "l.select") &&
        al_equal(xaBeLeafRwDty(i), "i64") &&
        (!(al_truthy(xaBeLeafRwVarP(a0, w)))) &&
        al_truthy(xaBeLeafRwBoolSelOpP(ref, pset, a1, w)) &&
        al_truthy(xaBeLeafRwBoolSelOpP(ref, pset, a2, w)))) {
        const d = xaBeLeafRwD0(i);
        return xaBeLeafRwBoolWordOkWl(ref, pset, cons([xaBeLeafRwSites(ref, d), d, al_wrap((depth - 1n))], tail_2));
      } else {
        return null;
      }
    }
  }
}

/**
 * Rewrite every truthiness, bool-eq, or `l.select` read of words ws (`(q . w)`) to canonical `{0, 1}` words and delete
 * the `l.val.bits` words (R7/R7b consumers).
 */
export function xaBeLeafRwBoolWordsRw(ref: unknown, pset: unknown, ws: unknown): unknown {
  if ((ws === null)) {
    return ref;
  } else {
    const q = head(head(ws));
    const w = tail(head(ws));
    const r1 = xaBeLeafRwBoolWordSites(ref, pset, xaBeLeafRwSites(ref, w), q, w, 4n);
    return xaBeLeafRwBoolWordsRw(xaBeLeafRwDelDef(r1, w, sym("r7")), pset, tail(ws));
  }
}

export function xaBeLeafRwBoolWordSites(ref: unknown, pset: unknown, ss: unknown, q: unknown, w: unknown, depth: unknown): unknown {
  return xaBeLeafRwBoolWordSitesWl(ref, pset, [[ss, q, w, depth]]);
}

export function xaBeLeafRwBoolWordSitesWl(ref: unknown, pset: unknown, wl: unknown): unknown {
  if ((wl === null)) {
    return ref;
  } else {
    const item = head(wl);
    const ss = nth(0n, item);
    const q = nth(1n, item);
    const w = nth(2n, item);
    const depth = nth(3n, item);
    const rest = tail(wl);
    if (((ss === null) || (depth < 0n))) {
      return xaBeLeafRwBoolWordSitesWl(ref, pset, rest);
    } else {
      const bn = nth(0n, head(ss));
      const i = nth(2n, head(ss));
      const op = xaBeLeafRwOp(i);
      const tail_2 = cons([tail(ss), q, w, depth], rest);
      if (al_equal(op, "l.select")) {
        const d = xaBeLeafRwD0(i);
        const ci = xaBeLeafRwDinst(ref, d);
        const a0 = xaBeLeafRwArg(ci, 0n);
        const a1 = xaBeLeafRwArg(ci, 1n);
        const a2 = xaBeLeafRwArg(ci, 2n);
        const r0 = xaBeLeafRwBoolSelSibRw(ref, pset, a1, q, w, 3n);
        const r0b = xaBeLeafRwBoolSelSibRw(r0, pset, a2, q, w, 3n);
        const na1 = xaBeLeafRwBoolOpRw(r0b, pset, a1, q, w);
        const na2 = xaBeLeafRwBoolOpRw(r0b, pset, a2, q, w);
        const ni = xaAirMkInst(
          xaAirInstDsts(ci),
          xaAirInstOp(ci),
          [a0, na1, na2],
          xaAirInstFacts(ci),
          xaAirInstSrc(ci),
          xaAirInstAttrs(ci)
        );
        const r1 = xaBeLeafRwReplInst(r0b, bn, ci, ni);
        return xaBeLeafRwBoolWordSitesWl(r1, pset, cons([xaBeLeafRwSites(r1, d), d, d, al_wrap((depth - 1n))], tail_2));
      } else {
        const d = xaBeLeafRwD0(i);
        const ci = xaBeLeafRwDinst(ref, d);
        if ((ci === null)) {
          return xaBeLeafRwBoolWordSitesWl(ref, pset, tail_2);
        } else {
          const a0 = xaBeLeafRwArg(ci, 0n);
          const a1 = xaBeLeafRwArg(ci, 1n);
          const na0 = xaBeLeafRwBoolOpRw(ref, pset, a0, q, w);
          const na1 = xaBeLeafRwBoolOpRw(ref, pset, a1, q, w);
          const ni = xaAirMkInst(
            xaAirInstDsts(ci),
            xaAirInstOp(ci),
            [na0, na1],
            xaAirInstFacts(ci),
            xaAirInstSrc(ci),
            xaAirInstAttrs(ci)
          );
          return xaBeLeafRwBoolWordSitesWl(xaBeLeafRwReplInst(ref, bn, ci, ni), pset, tail_2);
        }
      }
    }
  }
}

/** Rewrite any single-use sibling `i64` `l.select` tree feeding an R7b select from tagged `{7, 15}` to `{0, 1}` (tail-recursive worklist). */
export function xaBeLeafRwBoolSelSibRw(ref: unknown, pset: unknown, o: unknown, q: unknown, w: unknown, depth: unknown): unknown {
  return xaBeLeafRwBoolSelSibWl(ref, pset, q, w, [cons(o, depth)], new Map());
}

export function xaBeLeafRwBoolSelSibWl(ref: unknown, pset: unknown, q: unknown, w: unknown, wl: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return ref;
  } else {
    const o = head(head(wl));
    const depth = tail(head(wl));
    const rest = tail(wl);
    const sn = (
      ((depth > 0n) &&
        (!(al_truthy(xaBeLeafRwVarP(o, w)))) &&
        (xaBeLeafRwBoolWordCanon(ref, pset, o) === null))
        ? xaBeLeafRwVname(o)
        : null
    );
    const si = ((al_truthy(sn) && (!seen.has(sn))) ? xaBeLeafRwDop(ref, sn, "l.select") : null);
    if (((si === null) || (!(al_equal(xaBeLeafRwDty(si), "i64"))))) {
      return xaBeLeafRwBoolSelSibWl(ref, pset, q, w, rest, seen);
    } else {
      const sbn = head(xaBeLeafRwDef(ref, sn));
      const a0 = xaBeLeafRwArg(si, 0n);
      const a1 = xaBeLeafRwArg(si, 1n);
      const a2 = xaBeLeafRwArg(si, 2n);
      const na1 = xaBeLeafRwBoolOpRw(ref, pset, a1, q, w);
      const na2 = xaBeLeafRwBoolOpRw(ref, pset, a2, q, w);
      const ni = xaAirMkInst(
        xaAirInstDsts(si),
        xaAirInstOp(si),
        [a0, na1, na2],
        xaAirInstFacts(si),
        xaAirInstSrc(si),
        xaAirInstAttrs(si)
      );
      const r1 = xaBeLeafRwReplInst(ref, sbn, si, ni);
      const d1 = al_wrap((depth - 1n));
      return xaBeLeafRwBoolSelSibWl(r1, pset, q, w, cons(cons(a1, d1), cons(cons(a2, d1), rest)), mapPut(seen, sn, true));
    }
  }
}

export function xaBeLeafRwBoolOpRw(ref: unknown, pset: unknown, o: unknown, q: unknown, w: unknown): unknown {
  if (al_truthy(xaBeLeafRwVarP(o, w))) {
    return [sym("var"), q];
  } else if (al_truthy(xaBeLeafRwImmP(o, 7n))) {
    return [sym("imm-i"), 0n];
  } else if (al_truthy(xaBeLeafRwImmP(o, 15n))) {
    return [sym("imm-i"), 1n];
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

/**
 * Scan block `abn` after `p = (l.alloc sz hdr)` (`16 <= sz <= 64`, `sz mod 8 == 0`, `hdr != 4312`) for immutable
 * initialization stores `(l.store ty p off val_op)` strictly preceding a single tag `b = (l.tag p tbits)` (`tbits`
 * in `{1, 5}`), OR a completely dead allocation whose ONLY uses are initialization `l.store`s (after `l.tag` was DCE'd).
 * Returns `(b-or-nil tbits hdr fmap stores tag-inst-or-nil alloc-inst)` or nil.
 */
export function xaBeLeafRwR5sInfo(ref: unknown, abn: unknown, p: unknown): unknown {
  const ai = xaBeLeafRwDop(ref, p, "l.alloc");
  const a0 = (al_truthy(ai) ? xaBeLeafRwArg(ai, 0n) : null);
  const a1 = (al_truthy(ai) ? xaBeLeafRwArg(ai, 1n) : null);
  const sz = ((pairp(a0) && al_eq(head(a0), sym("imm-i"))) ? nth(1n, a0) : -1n);
  const hdr = ((pairp(a1) && al_eq(head(a1), sym("imm-i"))) ? nth(1n, a1) : null);
  if ((!(al_truthy(ai) &&
    al_truthy(hdr) &&
    ((hdr === 6152n) || ((hdr & 248n) === 104n)) &&
    (sz >= 16n) &&
    (sz <= 64n) &&
    ((sz & 7n) === 0n)))) {
    return null;
  } else {
    const is = xaBeLeafRbInsts(xaBeLeafRwBlk(ref, abn));
    const tail_2 = xaBeLeafRwR5sAfter(is, p);
    const sc = (al_truthy(tail_2) ? xaBeLeafRwR5sScan(tail_2, p, sz, new Map(), null) : null);
    const nu = xaBeLeafRwNuses(ref, p);
    if ((al_truthy(sc) && al_truthy(nth(0n, sc)) && (nu === al_wrap((xaListLen(nth(3n, sc)) + 1n))))) {
      return [nth(0n, sc), nth(1n, sc), hdr, nth(2n, sc), nth(3n, sc), nth(4n, sc), ai];
    } else if ((al_truthy(sc) && (nth(0n, sc) === null) && (nu === xaListLen(nth(3n, sc))))) {
      return [null, 0n, hdr, nth(2n, sc), nth(3n, sc), null, ai];
    } else {
      return null;
    }
  }
}

export function xaBeLeafRwR5sAfter(is: unknown, p: unknown): unknown {
  if ((is === null)) {
    return null;
  } else if (al_equal(xaBeLeafRwD0(head(is)), p)) {
    return tail(is);
  } else {
    return xaBeLeafRwR5sAfter(tail(is), p);
  }
}

export function xaBeLeafRwR5sScan(is: unknown, p: unknown, sz: unknown, fmap: unknown, sts: unknown): unknown {
  if ((is === null)) {
    return [null, 0n, fmap, reverse(sts), null];
  } else {
    const i = head(is);
    const op = xaBeLeafRwOp(i);
    if ((al_equal(op, "l.store") && al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 1n), p)))) {
      const ta = xaBeLeafRwArg(i, 0n);
      const ty = ((pairp(ta) && al_eq(head(ta), sym("imm-type"))) ? al_str(nth(1n, ta)) : "");
      const oa = xaBeLeafRwArg(i, 2n);
      const off = ((pairp(oa) && al_eq(head(oa), sym("imm-i"))) ? nth(1n, oa) : -1n);
      const vop = xaBeLeafRwArg(i, 3n);
      if ((al_truthy(member(ty, ["i64", "val", "f64"])) &&
        (off >= 8n) &&
        (off < sz) &&
        ((off & 7n) === 0n) &&
        (!fmap.has(off)))) {
        return xaBeLeafRwR5sScan(tail(is), p, sz, mapPut(fmap, off, cons(ty, vop)), cons(i, sts));
      } else {
        return null;
      }
    } else if ((al_equal(op, "l.tag") && al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), p)))) {
      const tb = xaBeLeafRwArg(i, 1n);
      const tbits = ((pairp(tb) && al_eq(head(tb), sym("imm-i"))) ? nth(1n, tb) : -1n);
      if (((tbits === 1n) || (tbits === 5n))) {
        return [xaBeLeafRwD0(i), tbits, fmap, reverse(sts), i];
      } else {
        return null;
      }
    } else {
      return xaBeLeafRwR5sScan(tail(is), p, sz, fmap, sts);
    }
  }
}

/**
 * True when every use of tagged value `b` is strictly a direct non-escaping read-only `l.load` or a tag-only
 * `l.val.bits` (whose uses are solely `(l.and w 7)` or `(l.eq|l.ne w imm)`): rejects all stores, calls, selects,
 * and terminator/block-param escapes that could alias and mutate a subtag-104 vector/struct.
 */
export function xaBeLeafRwR5sImmutP(ref: unknown, b: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else {
    const s = head(ss);
    const kind = nth(1n, s);
    const i = nth(2n, s);
    const op = (al_eq(kind, sym("inst")) ? xaBeLeafRwOp(i) : "");
    return (
      al_truthy(al_or(
        (al_equal(op, "l.load") ? xaBeLeafRwVarP(xaBeLeafRwArg(i, 1n), b) : null),
        () => (
          al_equal(op, "l.val.bits")
            ? (
              al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), b))
                ? xaBeLeafRwR5sWOkP(xaBeLeafRwD0(i), xaBeLeafRwSites(ref, xaBeLeafRwD0(i)))
                : null
            )
            : null
        )
      ))
        ? xaBeLeafRwR5sImmutP(ref, b, tail(ss))
        : null
    );
  }
}

export function xaBeLeafRwR5sWOkP(w: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else {
    const s = head(ss);
    const kind = nth(1n, s);
    const i = nth(2n, s);
    const op = (al_eq(kind, sym("inst")) ? xaBeLeafRwOp(i) : "");
    const as = (al_eq(kind, sym("inst")) ? xaAirInstArgs(i) : null);
    const a0 = (pairp(as) ? head(as) : null);
    const a1 = ((pairp(as) && pairp(tail(as))) ? nth(1n, as) : null);
    return (
      al_truthy(al_or(
        (
          al_equal(op, "l.and")
            ? al_or(
              (al_truthy(xaBeLeafRwVarP(a0, w)) ? xaBeLeafRwImmP(a1, 7n) : null),
              () => (al_truthy(xaBeLeafRwVarP(a1, w)) ? xaBeLeafRwImmP(a0, 7n) : null)
            )
            : null
        ),
        () => (
          (al_equal(op, "l.eq") || al_equal(op, "l.ne"))
            ? al_or(
              (al_truthy(xaBeLeafRwVarP(a0, w)) ? (pairp(a1) && al_eq(head(a1), sym("imm-i"))) : null),
              () => (al_truthy(xaBeLeafRwVarP(a1, w)) ? (pairp(a0) && al_eq(head(a0), sym("imm-i"))) : null)
            )
            : null
        )
      ))
        ? xaBeLeafRwR5sWOkP(w, tail(ss))
        : null
    );
  }
}

/** Symbol name of `(h.const (imm-sym S))` defining `v`, or nil. */
export function xaBeLeafRwSymConst(ref: unknown, o: unknown): unknown {
  const vn = xaBeLeafRwVname(o);
  const wi = (al_truthy(vn) ? xaBeLeafRwDop(ref, vn, "l.val.bits") : null);
  const sv = (al_truthy(wi) ? xaBeLeafRwVname(xaBeLeafRwArg(wi, 0n)) : vn);
  const ci = (al_truthy(sv) ? xaBeLeafRwDop(ref, sv, "h.const") : null);
  const a0 = (al_truthy(ci) ? xaBeLeafRwArg(ci, 0n) : null);
  if ((pairp(a0) && al_eq(head(a0), sym("imm-sym")))) {
    return al_str(nth(1n, a0));
  } else {
    return null;
  }
}

/** Fold `(l.eq|l.ne (l.val.bits (h.const (imm-sym S1))) (l.val.bits (h.const (imm-sym S2))))` on uses of forwarded `val` `d`. */
export function xaBeLeafRwR5sFoldSymeq(ref: unknown, v: unknown): unknown {
  return xaBeLeafRwR5sFsyW(ref, xaBeLeafRwSites(ref, v));
}

export function xaBeLeafRwR5sFsyW(ref: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return ref;
  } else {
    const s = head(ss);
    const i = nth(2n, s);
    if ((al_eq(nth(1n, s), sym("inst")) && al_equal(xaBeLeafRwOp(i), "l.val.bits"))) {
      return xaBeLeafRwR5sFsyW(xaBeLeafRwR5sFsyC(ref, xaBeLeafRwSites(ref, xaBeLeafRwD0(i))), tail(ss));
    } else {
      return xaBeLeafRwR5sFsyW(ref, tail(ss));
    }
  }
}

export function xaBeLeafRwR5sFsyC(ref: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return ref;
  } else {
    const s = head(ss);
    const i = nth(2n, s);
    const op = (al_eq(nth(1n, s), sym("inst")) ? xaBeLeafRwOp(i) : "");
    if ((al_equal(op, "l.eq") || al_equal(op, "l.ne"))) {
      const s0 = xaBeLeafRwSymConst(ref, xaBeLeafRwArg(i, 0n));
      const s1 = xaBeLeafRwSymConst(ref, xaBeLeafRwArg(i, 1n));
      if ((al_truthy(s0) && al_truthy(s1))) {
        const eqp = al_equal(s0, s1);
        const kv = (al_equal(op, "l.eq") ? (al_truthy(eqp) ? 1n : 0n) : (al_truthy(eqp) ? 0n : 1n));
        const ni = xaAirMkInst(
          xaAirInstDsts(i),
          "l.eq",
          [[sym("imm-i"), kv], [sym("imm-i"), 1n]],
          xaAirInstFacts(i),
          xaAirInstSrc(i),
          xaAirInstAttrs(i)
        );
        return xaBeLeafRwR5sFsyC(xaBeLeafRwReplInst(ref, nth(0n, s), i, ni), tail(ss));
      } else {
        return xaBeLeafRwR5sFsyC(ref, tail(ss));
      }
    } else {
      return xaBeLeafRwR5sFsyC(ref, tail(ss));
    }
  }
}

/** Forward dominated `l.load` and tag-check sites of fresh immutable allocation `b` (returns `(ref . changed-p)`). */
export function xaBeLeafRwR5sFwdSites(ref: unknown, idom: unknown, abi: unknown, b: unknown, tbits: unknown, hdr: unknown, fmap: unknown, ss: unknown, chg: unknown): unknown {
  if ((ss === null)) {
    return cons(ref, chg);
  } else {
    const s = head(ss);
    const bn = nth(0n, s);
    const i = nth(2n, s);
    const op = (al_eq(nth(1n, s), sym("inst")) ? xaBeLeafRwOp(i) : "");
    const bi = xaBeLeafIvBidx((ref.get("an") ?? null), bn);
    const domP = (al_truthy(bi) ? xaBeLeafIvDomP(idom, abi, bi) : null);
    if ((al_truthy(domP) &&
      al_equal(op, "l.load") &&
      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 1n), b)))) {
      const ta = xaBeLeafRwArg(i, 0n);
      const ty = ((pairp(ta) && al_eq(head(ta), sym("imm-type"))) ? al_str(nth(1n, ta)) : "");
      const oa = xaBeLeafRwArg(i, 2n);
      const off = ((pairp(oa) && al_eq(head(oa), sym("imm-i"))) ? al_wrap((nth(1n, oa) + tbits)) : -1n);
      const dn = xaBeLeafRwD0(i);
      const rep = (((off === 0n) && al_equal(ty, "i64")) ? [sym("imm-i"), hdr] : ((fmap.has(off) && al_equal(head((fmap.get(off) ?? null)), ty)) ? tail((fmap.get(off) ?? null)) : null));
      if ((rep === null)) {
        return xaBeLeafRwR5sFwdSites(ref, idom, abi, b, tbits, hdr, fmap, tail(ss), chg);
      } else {
        const r1 = xaBeLeafRwDelDef(xaBeLeafRwSubst(ref, dn, rep), dn, sym("r5s"));
        const rv = xaBeLeafRwVname(rep);
        const r2 = ((al_truthy(rv) && al_equal(ty, "val")) ? xaBeLeafRwR5sFoldSymeq(r1, rv) : r1);
        return xaBeLeafRwR5sFwdSites(r2, idom, abi, b, tbits, hdr, fmap, tail(ss), true);
      }
    } else if ((al_truthy(domP) &&
      al_equal(op, "l.val.bits") &&
      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), b)))) {
      const res = xaBeLeafRwR5sFoldTag(ref, xaBeLeafRwD0(i), tbits);
      return xaBeLeafRwR5sFwdSites(head(res), idom, abi, b, tbits, hdr, fmap, tail(ss), (al_truthy(chg) ? chg : tail(res)));
    } else {
      return xaBeLeafRwR5sFwdSites(ref, idom, abi, b, tbits, hdr, fmap, tail(ss), chg);
    }
  }
}

export function xaBeLeafRwR5sFoldTag(ref: unknown, w: unknown, tbits: unknown): unknown {
  return xaBeLeafRwR5sFtA(ref, xaBeLeafRwSites(ref, w), tbits, null);
}

export function xaBeLeafRwR5sFtA(ref: unknown, ss: unknown, tbits: unknown, chg: unknown): unknown {
  if ((ss === null)) {
    return cons(ref, chg);
  } else {
    const s = head(ss);
    const i = nth(2n, s);
    const op = (al_eq(nth(1n, s), sym("inst")) ? xaBeLeafRwOp(i) : "");
    if ((al_equal(op, "l.and") && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 7n)))) {
      const r1 = xaBeLeafRwR5sFtEq(ref, xaBeLeafRwSites(ref, xaBeLeafRwD0(i)), tbits, chg);
      return xaBeLeafRwR5sFtA(head(r1), tail(ss), tbits, tail(r1));
    } else if (((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      pairp(xaBeLeafRwArg(i, 1n)) &&
      al_eq(head(xaBeLeafRwArg(i, 1n)), sym("imm-i")) &&
      (!(al_mod(nth(1n, xaBeLeafRwArg(i, 1n)), 8n) === tbits)))) {
      const kv = (al_equal(op, "l.eq") ? 0n : 1n);
      const ni = xaAirMkInst(
        xaAirInstDsts(i),
        "l.eq",
        [[sym("imm-i"), kv], [sym("imm-i"), 1n]],
        xaAirInstFacts(i),
        xaAirInstSrc(i),
        xaAirInstAttrs(i)
      );
      return xaBeLeafRwR5sFtA(xaBeLeafRwReplInst(ref, nth(0n, s), i, ni), tail(ss), tbits, true);
    } else {
      return xaBeLeafRwR5sFtA(ref, tail(ss), tbits, chg);
    }
  }
}

export function xaBeLeafRwR5sFtEq(ref: unknown, ss: unknown, tbits: unknown, chg: unknown): unknown {
  if ((ss === null)) {
    return cons(ref, chg);
  } else {
    const s = head(ss);
    const i = nth(2n, s);
    const op = (al_eq(nth(1n, s), sym("inst")) ? xaBeLeafRwOp(i) : "");
    if (((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      pairp(xaBeLeafRwArg(i, 1n)) &&
      al_eq(head(xaBeLeafRwArg(i, 1n)), sym("imm-i")))) {
      const k = nth(1n, xaBeLeafRwArg(i, 1n));
      const eqp = al_bool((k === tbits));
      const kv = (al_equal(op, "l.eq") ? (al_truthy(eqp) ? 1n : 0n) : (al_truthy(eqp) ? 0n : 1n));
      const ni = xaAirMkInst(
        xaAirInstDsts(i),
        "l.eq",
        [[sym("imm-i"), kv], [sym("imm-i"), 1n]],
        xaAirInstFacts(i),
        xaAirInstSrc(i),
        xaAirInstAttrs(i)
      );
      return xaBeLeafRwR5sFtEq(xaBeLeafRwReplInst(ref, nth(0n, s), i, ni), tail(ss), tbits, true);
    } else {
      return xaBeLeafRwR5sFtEq(ref, tail(ss), tbits, chg);
    }
  }
}

/**
 * (R5s) Scalar-replace a fresh immutable `l.alloc` `p` (cons pair tag 1 or struct/ADT tag 5): forwards all dominated
 * header/field `l.load`s and tag checks (plus interned symbol `l.eq`/`l.ne`), and deletes `b`, init `l.store`s, and `p`
 * once `b` has zero remaining uses.
 */
export function xaBeLeafRwR5s(ref: unknown, p: unknown): unknown {
  const d = xaBeLeafRwDef(ref, p);
  const abn = ((al_truthy(d) && (!(al_eq(tail(d), sym("param"))))) ? head(d) : null);
  const info = (al_truthy(abn) ? xaBeLeafRwR5sInfo(ref, abn, p) : null);
  if ((info === null)) {
    return sym("fail");
  } else {
    const b = nth(0n, info);
    const tbits = nth(1n, info);
    const hdr = nth(2n, info);
    const fmap = nth(3n, info);
    const sts = nth(4n, info);
    const ti = nth(5n, info);
    const ai = nth(6n, info);
    if ((b === null)) {
      return xaBeLeafRwDirty(xaBeLeafRwLog(xaBeLeafRwDelInsts(ref, abn, xaAppendFast(sts, [ai])), [sym("r5s"), p]));
    } else {
      const bss = xaBeLeafRwSites(ref, b);
      if ((!(al_truthy(xaBeLeafRwR5sImmutP(ref, b, bss))))) {
        return sym("fail");
      } else {
        const ra = xaBeLeafRwAn(ref);
        const ref1 = head(ra);
        const an = tail(ra);
        const abi = (al_eq(an, sym("fail")) ? null : xaBeLeafIvBidx(an, abn));
        if ((abi === null)) {
          return sym("fail");
        } else {
          const fw = xaBeLeafRwR5sFwdSites(ref1, (an.get("idom") ?? null), abi, b, tbits, hdr, fmap, bss, null);
          const r1 = head(fw);
          const chg = tail(fw);
          const deadP = al_bool((xaBeLeafRwNuses(r1, b) === 0n));
          const r2 = (al_truthy(deadP) ? xaBeLeafRwDelInsts(r1, abn, cons(ti, xaAppendFast(sts, [ai]))) : r1);
          if ((al_truthy(chg) || al_truthy(deadP))) {
            return xaBeLeafRwDirty(xaBeLeafRwLog(r2, [sym("r5s"), p]));
          } else {
            return sym("fail");
          }
        }
      }
    }
  }
}

/** Insert new block `blk` into `ref` immediately after `after` in block order. */
export function xaBeLeafRwAddBlk(ref: unknown, after: unknown, blk: unknown): unknown {
  const r1 = xaBeLeafRwPutBlk(ref, blk);
  return mapPut(r1, "order", xaBeLeafRwSplice((r1.get("order") ?? null), after, [after, xaBeLeafRbName(blk)]));
}

/** Static BigInt integer value of SSA name `n` (via `h.const (imm-data lbl)`), or nil. */
export function xaBeLeafRwR5u64aBig(ref: unknown, n: unknown): unknown {
  const hi = (al_truthy(n) ? xaBeLeafRwDop(ref, n, "h.const") : null);
  const a0 = (al_truthy(hi) ? xaBeLeafRwArg(hi, 0n) : null);
  const bigs = (ref.get("bigs") ?? null);
  if ((pairp(a0) && al_eq(head(a0), sym("imm-data")) && mapp(bigs) && bigs.has(al_str(nth(1n, a0))))) {
    return (bigs.get(al_str(nth(1n, a0))) ?? null);
  } else {
    return null;
  }
}

/** Signed 64-bit two's-complement word `(imm-i s64)` of integer `v` in `[-2^63, 2^64 - 1]`. */
export function xaBeLeafRwR5u64aImm(v: unknown): unknown {
  return [sym("imm-i"), head(xaBeLeafIvWord(v))];
}

/** True when `v` is an exact static `u64` constant in `[0, 2^64 - 1]`. */
export function xaBeLeafRwR5u64aUconst(ref: unknown, n: unknown): unknown {
  const b = xaBeLeafRwR5u64aBig(ref, n);
  if ((al_truthy(b) && (b >= 0n) && (b <= 18446744073709551615n))) {
    return b;
  } else {
    return null;
  }
}

/** True when `v` is an exact static signed `i64` constant in `[-2^63, 2^63 - 1]`. */
export function xaBeLeafRwR5u64aSconst(ref: unknown, n: unknown): unknown {
  const b = xaBeLeafRwR5u64aBig(ref, n);
  if ((al_truthy(b) && (b >= -9223372036854775808n) && (b <= 9223372036854775807n))) {
    return b;
  } else {
    return null;
  }
}

/** True when `n` is a proven fixnum (`Z`) at `bn`, returning `(lo_int . hi_int)` or nil. */
export function xaBeLeafRwR5u64aFxRng(an: unknown, bn: unknown, n: unknown): unknown {
  const av = xaBeLeafRwAv(an, bn, [sym("var"), n]);
  if (al_truthy(xaBeLeafIvZ(av))) {
    return cons(xaBeLeafIvFdiv(xaBeLeafIvLo(av), 8n), xaBeLeafIvFdiv(xaBeLeafIvHi(av), 8n));
  } else {
    return null;
  }
}

/** Extract tag-0 head `(fn cn c tt mv)` of a numeric-op diamond at `hn`, or nil. */
export function xaBeLeafRwR5u64aHead(ref: unknown, hn: unknown): unknown {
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
  const mv = (
    (al_truthy(ti) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 1n), 7n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(ti, 0n))
      : null
  );
  const fn = (al_truthy(ta) ? nth(1n, nth(1n, ta)) : null);
  const cn = (al_truthy(ta) ? nth(1n, nth(2n, ta)) : null);
  if ((al_truthy(mv) &&
    al_truthy(fn) &&
    al_truthy(cn) &&
    (!(al_equal(fn, cn))) &&
    (nth(2n, nth(1n, ta)) === null) &&
    (nth(2n, nth(2n, ta)) === null))) {
    return [fn, cn, c, tt, mv];
  } else {
    return null;
  }
}

/** Extract `(rsym a b jn)` from a cold arithmetic block `cb`, or nil. */
export function xaBeLeafRwR5u64aColdCall(ref: unknown, cb: unknown): unknown {
  const cis = (
    (al_truthy(cb) &&
      al_truthy(xaBeLeafRwColdP(cb)) &&
      al_equal(xaBeLeafRwTop(cb), "jump") &&
      al_truthy(xaBeLeafRwLocalDefsP(ref, cb)))
      ? xaBeLeafRbInsts(cb)
      : null
  );
  const call = ((pairp(cis) && (tail(cis) === null)) ? head(cis) : ((pairp(cis) &&
    pairp(tail(cis)) &&
    (tail(tail(cis)) === null) &&
    al_equal(xaBeLeafRwOp(head(cis)), "h.const")) ? nth(1n, cis) : null));
  const rsym = ((al_truthy(call) && (xaListLen(xaAirInstArgs(call)) === 3n)) ? xaBeLeafRwRtSym(call) : "");
  const jn = (al_truthy(call) ? xaBeLeafRwJumpTgt(xaBeLeafRbTerm(cb), xaBeLeafRwD0(call)) : null);
  const a = (al_truthy(jn) ? xaBeLeafRwVname(xaBeLeafRwArg(call, 1n)) : null);
  const b = (al_truthy(jn) ? xaBeLeafRwVname(xaBeLeafRwArg(call, 2n)) : null);
  if ((al_truthy(a) &&
    al_truthy(b) &&
    al_truthy(xaBeX64LeafInP(rsym, ["rt_div2", "rt_sub2", "rt_mul2", "rt_add2"])))) {
    return [rsym, a, b, jn];
  } else {
    return null;
  }
}

/** True when `c2` is a cold copy of `csig = (rsym a b jn)` (produced by R0 cold splitting). */
export function xaBeLeafRwR5u64aSameColdP(ref: unknown, c2: unknown, csig: unknown): unknown {
  const s2 = xaBeLeafRwR5u64aColdCall(ref, xaBeLeafRwBlk(ref, c2));
  return (
    al_truthy(s2)
      ? (
        al_equal(nth(0n, s2), nth(0n, csig))
          ? (
            al_equal(nth(1n, s2), nth(1n, csig))
              ? (
                al_equal(nth(3n, s2), nth(3n, csig))
                  ? (
                    al_equal(nth(2n, s2), nth(2n, csig))
                      ? true
                      : (() => {
                        const k1 = xaBeLeafRwU64Const(ref, nth(2n, csig));
                        const k2 = xaBeLeafRwU64Const(ref, nth(2n, s2));
                        return (al_truthy(k1) ? (al_truthy(k2) ? al_bool((nth(1n, k1) === nth(1n, k2))) : null) : null);
                      })()
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** True when every instruction destination defined in blocks `bs` is used ONLY inside blocks in `inm`. */
export function xaBeLeafRwR5u64aDefsInP(ref: unknown, bs: unknown, inm: unknown): unknown {
  if ((bs === null)) {
    return true;
  } else {
    return (
      al_truthy(xaBeLeafRwR5u64aBdefsOkP(ref, xaBeLeafRbInsts(xaBeLeafRwBlk(ref, head(bs))), inm))
        ? xaBeLeafRwR5u64aDefsInP(ref, tail(bs), inm)
        : null
    );
  }
}

export function xaBeLeafRwR5u64aBdefsOkP(ref: unknown, is: unknown, inm: unknown): unknown {
  if ((is === null)) {
    return true;
  } else {
    return (
      al_truthy(xaBeLeafRwR5u64aDsInP(ref, xaAirInstDsts(head(is)), inm))
        ? xaBeLeafRwR5u64aBdefsOkP(ref, tail(is), inm)
        : null
    );
  }
}

export function xaBeLeafRwR5u64aDsInP(ref: unknown, ds: unknown, inm: unknown): unknown {
  if ((ds === null)) {
    return true;
  } else {
    return (
      al_truthy(xaBeLeafRwR5u64aSsInP(xaBeLeafRwSites(ref, xaAirVDstName(head(ds))), inm))
        ? xaBeLeafRwR5u64aDsInP(ref, tail(ds), inm)
        : null
    );
  }
}

export function xaBeLeafRwR5u64aSsInP(ss: unknown, inm: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if (inm.has(nth(0n, head(ss)))) {
    return xaBeLeafRwR5u64aSsInP(tail(ss), inm);
  } else {
    return null;
  }
}

/**
 * Collect all internal fast-arm and split-cold blocks of a binary arithmetic diamond starting at `fn`, verifying every
 * path exits ONLY to `cn` (or an R0 cold copy matching `csig`) or `jn` (1 arg), and all internal defs stay in diamond.
 */
export function xaBeLeafRwR5u64aFblks(ref: unknown, hn: unknown, fn: unknown, cn: unknown, jn: unknown, csig: unknown, wl: unknown, seen: unknown, colds: unknown, fuel: unknown): unknown {
  if ((wl === null)) {
    const fs = mapKeys(seen);
    const cs = mapKeys(colds);
    const inm = xaBeLeafRwSetAdd(seen, cs);
    if (al_truthy(xaBeLeafRwR5u64aDefsInP(ref, fs, inm))) {
      return cons(fs, cs);
    } else {
      return null;
    }
  } else if ((fuel <= 0n)) {
    return null;
  } else {
    const bn = head(wl);
    const b = xaBeLeafRwBlk(ref, bn);
    if (((b === null) || (!(al_truthy(xaBeLeafRwR5u64aPredsInP(xaBeLeafRwRefsTo(ref, bn), hn, seen)))))) {
      return null;
    } else {
      const top = xaBeLeafRwTop(b);
      const ta = xaAirTermArgs(xaBeLeafRbTerm(b));
      const nx = (al_equal(top, "jump") ? [head(ta)] : (al_equal(top, "br") ? [nth(1n, ta), nth(2n, ta)] : null));
      if ((nx === null)) {
        return null;
      } else {
        const w1 = xaBeLeafRwR5u64aStepNx(ref, nx, cn, jn, csig, seen, colds, tail(wl));
        if (al_eq(w1, sym("bad"))) {
          return null;
        } else {
          return xaBeLeafRwR5u64aFblks(ref, hn, fn, cn, jn, csig, nth(0n, w1), nth(1n, w1), nth(2n, w1), al_wrap((fuel - 1n)));
        }
      }
    }
  }
}

export function xaBeLeafRwR5u64aPredsInP(rs: unknown, hn: unknown, seen: unknown): unknown {
  if ((rs === null)) {
    return true;
  } else if ((al_equal(nth(0n, head(rs)), hn) || seen.has(nth(0n, head(rs))))) {
    return xaBeLeafRwR5u64aPredsInP(tail(rs), hn, seen);
  } else {
    return null;
  }
}

export function xaBeLeafRwR5u64aStepNx(ref: unknown, refs: unknown, cn: unknown, jn: unknown, csig: unknown, seen: unknown, colds: unknown, wl: unknown): unknown {
  if ((refs === null)) {
    return [wl, seen, colds];
  } else {
    const r = head(refs);
    const t0 = ((pairp(r) && al_eq(head(r), sym("blk-ref"))) ? nth(1n, r) : null);
    const as = (al_truthy(t0) ? nth(2n, r) : null);
    if ((t0 === null)) {
      return sym("bad");
    } else if ((al_equal(t0, cn) && (as === null))) {
      return xaBeLeafRwR5u64aStepNx(ref, tail(refs), cn, jn, csig, seen, colds, wl);
    } else if (((as === null) && al_truthy(xaBeLeafRwR5u64aSameColdP(ref, t0, csig)))) {
      return xaBeLeafRwR5u64aStepNx(ref, tail(refs), cn, jn, csig, seen, mapPut(colds, t0, true), wl);
    } else if ((al_equal(t0, jn) && pairp(as) && (tail(as) === null))) {
      return xaBeLeafRwR5u64aStepNx(ref, tail(refs), cn, jn, csig, seen, colds, wl);
    } else if (((as === null) && seen.has(t0))) {
      return xaBeLeafRwR5u64aStepNx(ref, tail(refs), cn, jn, csig, seen, colds, wl);
    } else if ((as === null)) {
      return xaBeLeafRwR5u64aStepNx(ref, tail(refs), cn, jn, csig, mapPut(seen, t0, true), colds, cons(t0, wl));
    } else {
      return sym("bad");
    }
  }
}

/**
 * Verify every cold block in `cblks` has predecessors strictly inside `{hn} U fblks U cblks`, and every external
 * predecessor of join `jn` (outside the diamond) passes a same-sort `'s`/`'u` value or matching static 64-bit BigInt.
 */
export function xaBeLeafRwR5u64aRsort(ref: unknown, rsym: unknown, b: unknown): unknown {
  if (al_equal(rsym, "rt_add2")) {
    return sym("s");
  } else if ((al_equal(rsym, "rt_sub2") && (xaBeLeafRwR5u64aBig(ref, b) === null))) {
    return sym("s");
  } else {
    return sym("u");
  }
}

export function xaBeLeafRwR5u64aClosedDiaP(ref: unknown, hn: unknown, cblks: unknown, jn: unknown, fblks: unknown, cm: unknown, st: unknown): unknown {
  const okm = xaBeLeafRwSetAdd(xaBeLeafRwSetAdd(mapPut(new Map(), hn, true), fblks), cblks);
  return (
    al_truthy(xaBeLeafRwR5u64aCpredsOkP(ref, cblks, okm))
      ? xaBeLeafRwR5u64aJpredsOkP(ref, xaBeLeafRwRefsTo(ref, jn), okm, cm, st)
      : null
  );
}

export function xaBeLeafRwR5u64aJpredsOkP(ref: unknown, rs: unknown, okm: unknown, cm: unknown, st: unknown): unknown {
  if ((rs === null)) {
    return true;
  } else {
    const r = head(rs);
    const p = nth(0n, r);
    const as = nth(2n, r);
    const vn = ((pairp(as) && (tail(as) === null)) ? xaBeLeafRwVname(head(as)) : null);
    return (
      al_truthy((
        okm.has(p)
          ? true
          : (
            al_truthy(vn)
              ? (
                (al_bool(cm.has(vn)) && al_eq((cm.get(vn) ?? null), st)) ||
                (
                  (al_eq(st, sym("s")) && al_bool((!(xaBeLeafRwR5u64aSconst(ref, vn) === null)))) ||
                  (al_eq(st, sym("u")) && al_bool((!(xaBeLeafRwR5u64aUconst(ref, vn) === null))))
                )
              )
              : null
          )
      ))
        ? xaBeLeafRwR5u64aJpredsOkP(ref, tail(rs), okm, cm, st)
        : null
    );
  }
}

export function xaBeLeafRwR5u64aCpredsOkP(ref: unknown, cs: unknown, okm: unknown): unknown {
  if ((cs === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwR5u64aSsInP(xaBeLeafRwRefsTo(ref, head(cs)), okm))) {
    return xaBeLeafRwR5u64aCpredsOkP(ref, tail(cs), okm);
  } else {
    return null;
  }
}

/** True when `hn` is a cold block still targeted by a `br` diamond (so diamond matching owns it, not straight-line). */
export function xaBeLeafRwR5u64aInBrDiaP(ref: unknown, hn: unknown, b: unknown): unknown {
  return (
    al_truthy(xaBeLeafRwColdP(b))
      ? xaBeLeafRwR5u64aAnyBrPredP(ref, xaBeLeafRwRefsTo(ref, hn))
      : null
  );
}

export function xaBeLeafRwR5u64aAnyBrPredP(ref: unknown, rs: unknown): unknown {
  if ((rs === null)) {
    return null;
  } else if (al_equal(xaBeLeafRwTop(xaBeLeafRwBlk(ref, nth(0n, head(rs)))), "br")) {
    return true;
  } else {
    return xaBeLeafRwR5u64aAnyBrPredP(ref, tail(rs));
  }
}

/**
 * Match a straight-line (post-R1bt) `call.rt` (`rt_div2`/`rt_sub2`/`rt_add2`) in block `hn`, returning
 * `(kind sort hn call-inst dst nil a b extra)` or nil.
 */
export function xaBeLeafRwR5u64aSline(ref: unknown, an: unknown, tch: unknown, cm: unknown, hn: unknown): unknown {
  const b = xaBeLeafRwBlk(ref, hn);
  const is = (
    (al_truthy(b) && (!(al_truthy(xaBeLeafRwR5u64aInBrDiaP(ref, hn, b)))))
      ? xaBeLeafRbInsts(b)
      : null
  );
  return xaBeLeafRwR5u64aSlIs(ref, an, tch, cm, hn, is);
}

export function xaBeLeafRwR5u64aSlIs(ref: unknown, an: unknown, tch: unknown, cm: unknown, hn: unknown, is: unknown): unknown {
  if ((is === null)) {
    return null;
  } else {
    const i = head(is);
    const rsym = ((xaListLen(xaAirInstArgs(i)) === 3n) ? xaBeLeafRwRtSym(i) : "");
    const dn = (al_truthy(xaBeX64LeafInP(rsym, ["rt_div2", "rt_sub2", "rt_add2"])) ? xaBeLeafRwD0(i) : null);
    if (((dn === null) || cm.has(dn))) {
      return xaBeLeafRwR5u64aSlIs(ref, an, tch, cm, hn, tail(is));
    } else {
      const a = xaBeLeafRwVname(xaBeLeafRwArg(i, 1n));
      const b = xaBeLeafRwVname(xaBeLeafRwArg(i, 2n));
      const au = (
        al_truthy(a)
          ? (
            (al_bool(cm.has(a)) && al_eq((cm.get(a) ?? null), sym("u"))) ||
            al_bool((!(xaBeLeafRwR5u64aUconst(ref, a) === null)))
          )
          : null
      );
      const bu = (al_truthy(b) ? (al_bool(cm.has(b)) && al_eq((cm.get(b) ?? null), sym("u"))) : null);
      const ar = (al_truthy(a) ? xaBeLeafRwR5u64aFxRng(an, hn, a) : null);
      const br = (al_truthy(b) ? xaBeLeafRwR5u64aFxRng(an, hn, b) : null);
      const ab = (al_truthy(a) ? xaBeLeafRwR5u64aBig(ref, a) : null);
      const bb = (al_truthy(b) ? xaBeLeafRwR5u64aBig(ref, b) : null);
      if ((al_equal(rsym, "rt_div2") && al_truthy(au) && (al_truthy(bu) || al_truthy(br)))) {
        return [
          sym("sl-udiv"),
          sym("u"),
          hn,
          i,
          dn,
          null,
          a,
          b,
          cons((al_truthy(bu) ? sym("u") : sym("fx")), true)
        ];
      } else if ((al_equal(rsym, "rt_sub2") &&
        al_truthy(ar) &&
        al_truthy(bb) &&
        ((head(ar) - bb) >= 0n) &&
        ((tail(ar) - bb) <= 18446744073709551615n))) {
        return [sym("sl-usub"), sym("u"), hn, i, dn, null, a, b, bb];
      } else if ((al_equal(rsym, "rt_add2") && al_truthy(ab) && (ab === -9223372036854775808n) && al_truthy(bu))) {
        return [sym("sl-sadd"), sym("s"), hn, i, dn, null, b, a, ab];
      } else if ((al_equal(rsym, "rt_add2") &&
        al_truthy(bb) &&
        (bb === -9223372036854775808n) &&
        cm.has(a) &&
        al_eq((cm.get(a) ?? null), sym("u")))) {
        return [sym("sl-sadd"), sym("s"), hn, i, dn, null, a, b, bb];
      } else {
        return xaBeLeafRwR5u64aSlIs(ref, an, tch, cm, hn, tail(is));
      }
    }
  }
}

/** True when operand `o` is the tagged word of SSA `val` `v` (`l.val.bits v` or `(imm-i 8*k)` for fixnum `h.const k`). */
export function xaBeLeafRwR5u64aWopP(ref: unknown, o: unknown, v: unknown): unknown {
  if ((!pairp(o))) {
    return null;
  } else if (al_eq(head(o), sym("var"))) {
    return xaBeLeafRwWordOfP(ref, nth(1n, o), v);
  } else if ((al_eq(head(o), sym("imm-i")) && numberp(nth(1n, o)))) {
    const hi = xaBeLeafRwDop(ref, v, "h.const");
    const a0 = (al_truthy(hi) ? xaBeLeafRwArg(hi, 0n) : null);
    return (
      pairp(a0)
        ? (
          al_eq(head(a0), sym("imm-i"))
            ? (
              numberp(nth(1n, a0))
                ? (al_truthy(xaBeLeafIvFixP(nth(1n, a0))) ? al_bool((nth(1n, o) === (8n * nth(1n, a0)))) : null)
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

/** True when operand `o` is the untagged `i64` fixnum value of `v` (`(l.sar (word v) 3)` or `(imm-i k)` for `h.const k`). */
export function xaBeLeafRwR5u64aRopP(ref: unknown, o: unknown, v: unknown): unknown {
  if ((!pairp(o))) {
    return null;
  } else if (al_eq(head(o), sym("var"))) {
    const si = xaBeLeafRwDop(ref, nth(1n, o), "l.sar");
    return (
      al_truthy(si)
        ? (
          al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(si, 1n), 3n))
            ? xaBeLeafRwR5u64aWopP(ref, xaBeLeafRwArg(si, 0n), v)
            : null
        )
        : null
    );
  } else if ((al_eq(head(o), sym("imm-i")) && numberp(nth(1n, o)))) {
    const hi = xaBeLeafRwDop(ref, v, "h.const");
    const a0 = (al_truthy(hi) ? xaBeLeafRwArg(hi, 0n) : null);
    return (
      pairp(a0)
        ? (
          al_eq(head(a0), sym("imm-i"))
            ? (
              numberp(nth(1n, a0))
                ? (al_truthy(xaBeLeafIvFixP(nth(1n, a0))) ? al_bool((nth(1n, o) === nth(1n, a0))) : null)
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

/** True when `v` is a static 61-bit fixnum `(h.const (imm-i k))`. */
export function xaBeLeafRwR5u64aFixconstP(ref: unknown, v: unknown): unknown {
  const hi = xaBeLeafRwDop(ref, v, "h.const");
  const a0 = (al_truthy(hi) ? xaBeLeafRwArg(hi, 0n) : null);
  return (
    pairp(a0)
      ? (
        al_eq(head(a0), sym("imm-i"))
          ? (numberp(nth(1n, a0)) ? xaBeLeafIvFixP(nth(1n, a0)) : null)
          : null
      )
      : null
  );
}

/** True when diamond head tag word `mv` proves both `a` and `b` are tag-0 fixnums on the true edge of `(l.eq (l.and mv 7) 0)`. */
export function xaBeLeafRwR5u64aMvOkP(ref: unknown, an: unknown, hn: unknown, mv: unknown, a: unknown, b: unknown): unknown {
  const oi = xaBeLeafRwDop(ref, mv, "l.or");
  if ((al_truthy(oi) && (xaListLen(xaAirInstArgs(oi)) === 2n))) {
    const o0 = xaBeLeafRwArg(oi, 0n);
    const o1 = xaBeLeafRwArg(oi, 1n);
    return al_or(
      (al_truthy(xaBeLeafRwR5u64aWopP(ref, o0, a)) ? xaBeLeafRwR5u64aWopP(ref, o1, b) : null),
      () => (al_truthy(xaBeLeafRwR5u64aWopP(ref, o0, b)) ? xaBeLeafRwR5u64aWopP(ref, o1, a) : null)
    );
  } else if ((al_truthy(xaBeLeafRwR5u64aWopP(ref, [sym("var"), mv], a)) &&
    ((!(xaBeLeafRwR5u64aFxRng(an, hn, b) === null)) || al_truthy(xaBeLeafRwR5u64aFixconstP(ref, b))))) {
    return true;
  } else if ((al_truthy(xaBeLeafRwR5u64aWopP(ref, [sym("var"), mv], b)) &&
    ((!(xaBeLeafRwR5u64aFxRng(an, hn, a) === null)) || al_truthy(xaBeLeafRwR5u64aFixconstP(ref, a))))) {
    return true;
  } else {
    return null;
  }
}

/** True when `q` is directly `(l.sdiv ra rb)` matching `(a, b)`. */
export function xaBeLeafRwR5u64aSdivInstP(ref: unknown, q: unknown, a: unknown, b: unknown): unknown {
  const qi = (al_truthy(q) ? xaBeLeafRwDop(ref, q, "l.sdiv") : null);
  return (
    al_truthy(qi)
      ? (
        al_truthy(xaBeLeafRwR5u64aRopP(ref, xaBeLeafRwArg(qi, 0n), a))
          ? xaBeLeafRwR5u64aRopP(ref, xaBeLeafRwArg(qi, 1n), b)
          : null
      )
      : null
  );
}

/** True when `q` is `(l.sdiv ra rb)` or its floored-division adjustment (`l.add q0 mask` or `l.select`) matching `(a, b)`. */
export function xaBeLeafRwR5u64aSdivOfP(ref: unknown, q: unknown, a: unknown, b: unknown): unknown {
  const qi = (al_truthy(q) ? xaBeLeafRwDinst(ref, q) : null);
  if ((qi === null)) {
    return null;
  } else if (al_equal(xaBeLeafRwOp(qi), "l.sdiv")) {
    return xaBeLeafRwR5u64aSdivInstP(ref, q, a, b);
  } else if (al_equal(xaBeLeafRwOp(qi), "l.add")) {
    return al_or(
      xaBeLeafRwR5u64aSdivInstP(ref, xaBeLeafRwVname(xaBeLeafRwArg(qi, 0n)), a, b),
      () => xaBeLeafRwR5u64aSdivInstP(ref, xaBeLeafRwVname(xaBeLeafRwArg(qi, 1n)), a, b)
    );
  } else if (al_equal(xaBeLeafRwOp(qi), "l.select")) {
    const q1 = xaBeLeafRwVname(xaBeLeafRwArg(qi, 1n));
    const q2 = xaBeLeafRwVname(xaBeLeafRwArg(qi, 2n));
    return al_or(xaBeLeafRwR5u64aSdivInstP(ref, q2, a, b), () => xaBeLeafRwR5u64aSdivInstP(ref, q1, a, b));
  } else {
    return null;
  }
}

/** True when fast-arm result `vout` passed to join `jn` computes the exact fixnum op matching `rsym` on `(a, b)`. */
export function xaBeLeafRwR5u64aFvalOkP(ref: unknown, vout: unknown, rsym: unknown, a: unknown, b: unknown): unknown {
  const vn = xaBeLeafRwVname(vout);
  const fi = xaBeLeafRwDop(ref, vn, "l.fix.word");
  const rw = (al_truthy(fi) ? xaBeLeafRwVname(xaBeLeafRwArg(fi, 0n)) : null);
  const ri = (al_truthy(rw) ? xaBeLeafRwDinst(ref, rw) : null);
  const rop = (al_truthy(ri) ? xaBeLeafRwOp(ri) : "");
  if ((ri === null)) {
    return null;
  } else if ((al_equal(rsym, "rt_add2") && (al_equal(rop, "l.add.ovf") || al_equal(rop, "l.add")))) {
    const o0 = xaBeLeafRwArg(ri, 0n);
    const o1 = xaBeLeafRwArg(ri, 1n);
    return al_or(
      (al_truthy(xaBeLeafRwR5u64aWopP(ref, o0, a)) ? xaBeLeafRwR5u64aWopP(ref, o1, b) : null),
      () => (al_truthy(xaBeLeafRwR5u64aWopP(ref, o0, b)) ? xaBeLeafRwR5u64aWopP(ref, o1, a) : null)
    );
  } else if ((al_equal(rsym, "rt_sub2") && (al_equal(rop, "l.sub.ovf") || al_equal(rop, "l.sub")))) {
    return (
      al_truthy(xaBeLeafRwR5u64aWopP(ref, xaBeLeafRwArg(ri, 0n), a))
        ? xaBeLeafRwR5u64aWopP(ref, xaBeLeafRwArg(ri, 1n), b)
        : null
    );
  } else if ((al_equal(rsym, "rt_mul2") && (al_equal(rop, "l.mul.ovf") || al_equal(rop, "l.mul")))) {
    const o0 = xaBeLeafRwArg(ri, 0n);
    const o1 = xaBeLeafRwArg(ri, 1n);
    return al_or(
      (al_truthy(xaBeLeafRwR5u64aRopP(ref, o0, a)) ? xaBeLeafRwR5u64aWopP(ref, o1, b) : null),
      () => al_or(
        (al_truthy(xaBeLeafRwR5u64aWopP(ref, o0, a)) ? xaBeLeafRwR5u64aRopP(ref, o1, b) : null),
        () => al_or(
          (al_truthy(xaBeLeafRwR5u64aRopP(ref, o0, b)) ? xaBeLeafRwR5u64aWopP(ref, o1, a) : null),
          () => (al_truthy(xaBeLeafRwR5u64aWopP(ref, o0, b)) ? xaBeLeafRwR5u64aRopP(ref, o1, a) : null)
        )
      )
    );
  } else if (al_equal(rsym, "rt_div2")) {
    if ((al_equal(rop, "l.shl") && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ri, 1n), 3n)))) {
      return xaBeLeafRwR5u64aSdivOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(ri, 0n)), a, b);
    } else if ((al_equal(rop, "l.and") && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ri, 1n), -8n)))) {
      const si = xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(ri, 0n)), "l.sar");
      const k = (
        (al_truthy(si) &&
          pairp(xaBeLeafRwArg(si, 1n)) &&
          al_eq(head(xaBeLeafRwArg(si, 1n)), sym("imm-i")))
          ? nth(1n, xaBeLeafRwArg(si, 1n))
          : -1n
      );
      const bc = xaBeLeafRwU64Const(ref, b);
      return (
        al_truthy(si)
          ? (
            al_truthy(bc)
              ? (
                (k >= 1n)
                  ? (
                    (k <= 60n)
                      ? (
                        (nth(1n, bc) === xaBeLeafIvPow2(k))
                          ? xaBeLeafRwR5u64aWopP(ref, xaBeLeafRwArg(si, 0n), a)
                          : null
                      )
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
  } else {
    return null;
  }
}

/**
 * True when every block in `fblks` contains only pure (or `l.sdiv`/`l.srem` for `rt_div2`) ops and every edge to `jn`
 * passes the matching fixnum computation on `(a, b)`.
 */
export function xaBeLeafRwR5u64aFblksOkP(ref: unknown, fblks: unknown, jn: unknown, rsym: unknown, a: unknown, b: unknown): unknown {
  if ((fblks === null)) {
    return true;
  } else {
    const blk = xaBeLeafRwBlk(ref, head(fblks));
    return (
      al_truthy(blk)
        ? (
          al_truthy(xaBeLeafRwR5u64aFisOkP(xaBeLeafRbInsts(blk), al_equal(rsym, "rt_div2")))
            ? (
              al_truthy(xaBeLeafRwR5u64aFrefsOkP(ref, xaBeLeafIvTermRefs(xaBeLeafRbTerm(blk)), jn, rsym, a, b))
                ? xaBeLeafRwR5u64aFblksOkP(ref, tail(fblks), jn, rsym, a, b)
                : null
            )
            : null
        )
        : null
    );
  }
}

export function xaBeLeafRwR5u64aFisOkP(is: unknown, divP: unknown): unknown {
  if ((is === null)) {
    return true;
  } else if ((al_truthy(xaBeLeafRwPureP(head(is))) ||
    (al_truthy(divP) &&
      (al_equal(xaBeLeafRwOp(head(is)), "l.sdiv") || al_equal(xaBeLeafRwOp(head(is)), "l.srem"))))) {
    return xaBeLeafRwR5u64aFisOkP(tail(is), divP);
  } else {
    return null;
  }
}

export function xaBeLeafRwR5u64aFrefsOkP(ref: unknown, rs: unknown, jn: unknown, rsym: unknown, a: unknown, b: unknown): unknown {
  if ((rs === null)) {
    return true;
  } else if (al_equal(nth(1n, head(rs)), jn)) {
    return (
      pairp(nth(2n, head(rs)))
        ? (
          (tail(nth(2n, head(rs))) === null)
            ? (
              al_truthy(xaBeLeafRwR5u64aFvalOkP(ref, head(nth(2n, head(rs))), rsym, a, b))
                ? xaBeLeafRwR5u64aFrefsOkP(ref, tail(rs), jn, rsym, a, b)
                : null
            )
            : null
        )
        : null
    );
  } else {
    return xaBeLeafRwR5u64aFrefsOkP(ref, tail(rs), jn, rsym, a, b);
  }
}

/** True when comparison fast arm `fb` contains only pure ops and its `br` condition `fc` matches `rsym` on `(a, b)`. */
export function xaBeLeafRwR5u64aCmpFbOkP(ref: unknown, fb: unknown, fc: unknown, rsym: unknown, a: unknown, b: unknown): unknown {
  const fci = xaBeLeafRwDinst(ref, xaBeLeafRwVname(fc));
  const fop = (al_truthy(fci) ? xaBeLeafRwOp(fci) : "");
  const exp = xaBeLeafRwR5u64aCmpOp(rsym, null);
  const flp = (al_equal(exp, "l.lt") ? "l.gt" : (al_equal(exp, "l.le") ? "l.ge" : (al_equal(exp, "l.gt") ? "l.lt" : (al_equal(exp, "l.ge") ? "l.le" : (al_equal(exp, "l.eq") ? "l.eq" : null)))));
  return (
    al_truthy(fci)
      ? (
        al_truthy(xaBeLeafRwR5u64aFisOkP(xaBeLeafRbInsts(fb), null))
          ? (
            (xaListLen(xaAirInstArgs(fci)) === 2n)
              ? (() => {
                const o0 = xaBeLeafRwArg(fci, 0n);
                const o1 = xaBeLeafRwArg(fci, 1n);
                return al_or(
                  (
                    al_equal(fop, exp)
                      ? al_or(
                        (al_truthy(xaBeLeafRwR5u64aWopP(ref, o0, a)) ? xaBeLeafRwR5u64aWopP(ref, o1, b) : null),
                        () => (al_truthy(xaBeLeafRwR5u64aRopP(ref, o0, a)) ? xaBeLeafRwR5u64aRopP(ref, o1, b) : null)
                      )
                      : null
                  ),
                  () => (
                    al_equal(fop, flp)
                      ? al_or(
                        (al_truthy(xaBeLeafRwR5u64aWopP(ref, o0, b)) ? xaBeLeafRwR5u64aWopP(ref, o1, a) : null),
                        () => (al_truthy(xaBeLeafRwR5u64aRopP(ref, o0, b)) ? xaBeLeafRwR5u64aRopP(ref, o1, a) : null)
                      )
                      : null
                  )
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Match one 64-bit arithmetic diamond (or post-R1bt straight-line call) at `hn` under `an`, `tch`, and `cm`.
 * Returns `(kind sort hn jn-or-inst jp dead-blks a b c-extra)` or nil.
 */
export function xaBeLeafRwR5u64aArith(ref: unknown, an: unknown, tch: unknown, cm: unknown, hn: unknown): unknown {
  const hd = xaBeLeafRwR5u64aHead(ref, hn);
  if ((hd === null)) {
    return xaBeLeafRwR5u64aSline(ref, an, tch, cm, hn);
  } else {
    const fn = nth(0n, hd);
    const cn = nth(1n, hd);
    const mv = nth(4n, hd);
    const cb = xaBeLeafRwBlk(ref, cn);
    const csig = xaBeLeafRwR5u64aColdCall(ref, cb);
    const rsym = (al_truthy(csig) ? nth(0n, csig) : "");
    const a = (al_truthy(csig) ? nth(1n, csig) : null);
    const b = (al_truthy(csig) ? nth(2n, csig) : null);
    const jn = (al_truthy(csig) ? nth(3n, csig) : null);
    const jb = (al_truthy(jn) ? xaBeLeafRwBlk(ref, jn) : null);
    const jps = (al_truthy(jb) ? xaBeLeafRbParams(jb) : null);
    const jp = (
      (pairp(jps) && (tail(jps) === null) && al_equal(al_str(xaAirVParamType(head(jps))), "val"))
        ? xaAirVParamName(head(jps))
        : null
    );
    const fres = (
      (al_truthy(jp) && al_truthy(xaBeLeafRwR5u64aMvOkP(ref, an, hn, mv, a, b)))
        ? xaBeLeafRwR5u64aFblks(ref, hn, fn, cn, jn, csig, [fn], mapPut(new Map(), fn, true), mapPut(new Map(), cn, true), 8n)
        : null
    );
    const fblks = (al_truthy(fres) ? head(fres) : null);
    const cblks = (al_truthy(fres) ? tail(fres) : null);
    if (((fres === null) ||
      (!(al_truthy(xaBeLeafRwR5u64aFblksOkP(ref, fblks, jn, rsym, a, b)))) ||
      (!(al_truthy(xaBeLeafRwR5u64aClosedDiaP(ref, hn, cblks, jn, fblks, cm, xaBeLeafRwR5u64aRsort(ref, rsym, b))))))) {
      if ((csig === null)) {
        return xaBeLeafRwR5u64aSline(ref, an, tch, cm, hn);
      } else {
        return null;
      }
    } else {
      const dead = xaAppendFast(cblks, fblks);
      const au = (
        (al_bool(cm.has(a)) && al_eq((cm.get(a) ?? null), sym("u"))) ||
        al_bool((!(xaBeLeafRwR5u64aUconst(ref, a) === null)))
      );
      const bu = (al_bool(cm.has(b)) && al_eq((cm.get(b) ?? null), sym("u")));
      const as = (al_bool(cm.has(a)) && al_eq((cm.get(a) ?? null), sym("s")));
      const ar = xaBeLeafRwR5u64aFxRng(an, hn, a);
      const br = xaBeLeafRwR5u64aFxRng(an, hn, b);
      const ab = xaBeLeafRwR5u64aBig(ref, a);
      const bb = xaBeLeafRwR5u64aBig(ref, b);
      const bc = xaBeLeafRwU64Const(ref, b);
      if ((al_equal(rsym, "rt_div2") && al_truthy(au) && (al_truthy(bu) || al_truthy(br)))) {
        return [sym("udiv"), sym("u"), hn, jn, jp, dead, a, b, cons((al_truthy(bu) ? sym("u") : sym("fx")), true)];
      } else if ((al_equal(rsym, "rt_sub2") &&
        al_truthy(ar) &&
        al_truthy(bb) &&
        ((head(ar) - bb) >= 0n) &&
        ((tail(ar) - bb) <= 18446744073709551615n))) {
        return [sym("usub"), sym("u"), hn, jn, jp, dead, a, b, bb];
      } else if ((al_equal(rsym, "rt_mul2") &&
        cm.has(a) &&
        al_eq((cm.get(a) ?? null), sym("u")) &&
        al_truthy(br))) {
        return [sym("umul"), sym("u"), hn, jn, jp, dead, a, b, ((head(br) >= 0n) ? sym("nn") : sym("chk"))];
      } else if ((al_equal(rsym, "rt_mul2") && al_truthy(bu) && al_truthy(ar))) {
        return [sym("umul"), sym("u"), hn, jn, jp, dead, b, a, ((head(ar) >= 0n) ? sym("nn") : sym("chk"))];
      } else if ((al_equal(rsym, "rt_add2") && al_truthy(ab) && (ab === -9223372036854775808n) && al_truthy(bu))) {
        return [sym("sadd"), sym("s"), hn, jn, jp, dead, b, a, ab];
      } else if ((al_equal(rsym, "rt_add2") &&
        al_truthy(bb) &&
        (bb === -9223372036854775808n) &&
        cm.has(a) &&
        al_eq((cm.get(a) ?? null), sym("u")))) {
        return [sym("sadd"), sym("s"), hn, jn, jp, dead, a, b, bb];
      } else if ((al_equal(rsym, "rt_sub2") && al_truthy(as) && al_truthy(bc) && (nth(1n, bc) === 1n))) {
        return [sym("ssub1"), sym("s"), hn, jn, jp, dead, a, b, 1n];
      } else {
        return null;
      }
    }
  }
}

/** Map runtime comparison symbol to unsigned or signed AIR-L comparison opcode (nil if unknown). */
export function xaBeLeafRwR5u64aCmpOp(rsym: unknown, unsP: unknown): unknown {
  if (al_equal(rsym, "rt_b_lt")) {
    if (al_truthy(unsP)) {
      return "l.ult";
    } else {
      return "l.lt";
    }
  } else if (al_equal(rsym, "rt_b_le")) {
    if (al_truthy(unsP)) {
      return "l.ule";
    } else {
      return "l.le";
    }
  } else if (al_equal(rsym, "rt_b_gt")) {
    if (al_truthy(unsP)) {
      return "l.ugt";
    } else {
      return "l.gt";
    }
  } else if (al_equal(rsym, "rt_b_ge")) {
    if (al_truthy(unsP)) {
      return "l.uge";
    } else {
      return "l.ge";
    }
  } else if (al_equal(rsym, "rt_b_num_eq")) {
    return "l.eq";
  } else {
    return null;
  }
}

/**
 * Match one 64-bit unsigned or signed comparison diamond headed by `hn` under `an` and `cm`.
 * Returns `(kind lop hn fn cn a b ak bk tref fref rebox-info)` or nil.
 */
export function xaBeLeafRwR5u64aCmp(ref: unknown, an: unknown, cm: unknown, hn: unknown): unknown {
  const hd = xaBeLeafRwR5u64aHead(ref, hn);
  if ((hd === null)) {
    return null;
  } else {
    const fn = nth(0n, hd);
    const cn = nth(1n, hd);
    const mv = nth(4n, hd);
    const fb = xaBeLeafRwBlk(ref, fn);
    const cb = xaBeLeafRwBlk(ref, cn);
    if ((!(al_truthy(fb) &&
      al_truthy(cb) &&
      (!al_truthy(xaBeLeafRwColdP(fb))) &&
      al_truthy(xaBeLeafRwColdP(cb)) &&
      al_truthy(xaBeLeafRwSingleEntryP(ref, fn, hn, 1n)) &&
      al_truthy(xaBeLeafRwSingleEntryP(ref, cn, hn, 2n)) &&
      al_truthy(xaBeLeafRwLocalDefsP(ref, fb)) &&
      al_truthy(xaBeLeafRwLocalDefsP(ref, cb)) &&
      al_equal(xaBeLeafRwTop(fb), "br") &&
      al_equal(xaBeLeafRwTop(cb), "br")))) {
      return null;
    } else {
      const fta = xaAirTermArgs(xaBeLeafRbTerm(fb));
      const cta = xaAirTermArgs(xaBeLeafRbTerm(cb));
      const cis = xaBeLeafRbInsts(cb);
      const nc = xaListLen(cis);
      const i0 = ((nc === 3n) ? nth(0n, cis) : (((nc === 4n) && al_equal(xaBeLeafRwOp(nth(0n, cis)), "h.const")) ? nth(1n, cis) : null));
      const i1 = ((nc === 3n) ? nth(1n, cis) : ((nc === 4n) ? nth(2n, cis) : null));
      const i2 = ((nc === 3n) ? nth(2n, cis) : ((nc === 4n) ? nth(3n, cis) : null));
      const rsym = ((al_truthy(i0) && (xaListLen(xaAirInstArgs(i0)) === 3n)) ? xaBeLeafRwRtSym(i0) : "");
      const okCold = (
        al_truthy(i0)
          ? (
            al_equal(nth(1n, fta), nth(1n, cta))
              ? (
                al_equal(nth(2n, fta), nth(2n, cta))
                  ? (
                    al_equal(xaBeLeafRwOp(i1), "l.val.bits")
                      ? (
                        al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i1, 0n), xaBeLeafRwD0(i0)))
                          ? (
                            al_equal(xaBeLeafRwOp(i2), "l.ne")
                              ? (
                                al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i2, 0n), xaBeLeafRwD0(i1)))
                                  ? (
                                    al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i2, 1n), 7n))
                                      ? xaBeLeafRwVarP(head(cta), xaBeLeafRwD0(i2))
                                      : null
                                  )
                                  : null
                              )
                              : null
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      const a = (al_truthy(okCold) ? xaBeLeafRwVname(xaBeLeafRwArg(i0, 1n)) : null);
      const b = (al_truthy(okCold) ? xaBeLeafRwVname(xaBeLeafRwArg(i0, 2n)) : null);
      if ((!(al_truthy(a) &&
        al_truthy(b) &&
        al_truthy(xaBeLeafRwR5u64aCmpOp(rsym, true)) &&
        al_truthy(xaBeLeafRwR5u64aMvOkP(ref, an, hn, mv, a, b)) &&
        al_truthy(xaBeLeafRwR5u64aCmpFbOkP(ref, fb, head(fta), rsym, a, b))))) {
        return null;
      } else {
        const au = (al_bool(cm.has(a)) && al_eq((cm.get(a) ?? null), sym("u")));
        const bu = (al_bool(cm.has(b)) && al_eq((cm.get(b) ?? null), sym("u")));
        const as = (al_bool(cm.has(a)) && al_eq((cm.get(a) ?? null), sym("s")));
        const bs = (al_bool(cm.has(b)) && al_eq((cm.get(b) ?? null), sym("s")));
        const ar = xaBeLeafRwR5u64aFxRng(an, hn, a);
        const br = xaBeLeafRwR5u64aFxRng(an, hn, b);
        if (((al_truthy(au) || al_truthy(bu)) &&
          (al_truthy(au) || (al_truthy(ar) && (head(ar) >= 0n))) &&
          (al_truthy(bu) || (al_truthy(br) && (head(br) >= 0n))))) {
          const lop = xaBeLeafRwR5u64aCmpOp(rsym, true);
          const rb = ((al_truthy(au) && (!al_truthy(bu)) && al_equal(rsym, "rt_b_ge")) ? cons(sym("f"), a) : ((al_truthy(au) && (!al_truthy(bu)) && al_equal(rsym, "rt_b_lt")) ? cons(true, a) : null));
          return [
            sym("ucmp"),
            lop,
            hn,
            fn,
            cn,
            a,
            b,
            (al_truthy(au) ? sym("raw") : sym("fx")),
            (al_truthy(bu) ? sym("raw") : sym("fx")),
            nth(1n, fta),
            nth(2n, fta),
            rb
          ];
        } else if (((al_truthy(as) || al_truthy(bs)) &&
          (al_truthy(as) || al_truthy(ar)) &&
          (al_truthy(bs) || al_truthy(br)))) {
          return [
            sym("scmp"),
            xaBeLeafRwR5u64aCmpOp(rsym, null),
            hn,
            fn,
            cn,
            a,
            b,
            (al_truthy(as) ? sym("raw") : sym("fx")),
            (al_truthy(bs) ? sym("raw") : sym("fx")),
            nth(1n, fta),
            nth(2n, fta),
            null
          ];
        } else {
          return null;
        }
      }
    }
  }
}

/** Grow candidate `(cm . arith-map)` to a fixpoint over arithmetic diamonds and same-sort non-entry `val` params. */
export function xaBeLeafRwR5u64aGrow(ref: unknown, an: unknown, tch: unknown, cm: unknown, am: unknown): unknown {
  const r1 = xaBeLeafRwR5u64aGrowAr(ref, an, tch, (ref.get("order") ?? null), cm, am);
  const cm1 = head(r1);
  const am1 = tail(r1);
  const cm2 = xaBeLeafRwR5u64aGrowPs(ref, tail((ref.get("order") ?? null)), cm1);
  if ((al_len(cm2) === al_len(cm))) {
    return cons(cm2, am1);
  } else {
    return xaBeLeafRwR5u64aGrow(ref, an, tch, cm2, am1);
  }
}

export function xaBeLeafRwR5u64aGrowAr(ref: unknown, an: unknown, tch: unknown, ns: unknown, cm: unknown, am: unknown): unknown {
  if ((ns === null)) {
    return cons(cm, am);
  } else {
    const m = xaBeLeafRwR5u64aArith(ref, an, tch, cm, head(ns));
    if ((al_truthy(m) && (!(cm.has(nth(4n, m)))))) {
      return xaBeLeafRwR5u64aGrowAr(ref, an, tch, tail(ns), mapPut(cm, nth(4n, m), nth(1n, m)), mapPut(am, nth(4n, m), m));
    } else {
      return xaBeLeafRwR5u64aGrowAr(ref, an, tch, tail(ns), cm, am);
    }
  }
}

export function xaBeLeafRwR5u64aGrowPs(ref: unknown, ns: unknown, cm: unknown): unknown {
  if ((ns === null)) {
    return cm;
  } else {
    const bn = head(ns);
    const b = xaBeLeafRwBlk(ref, bn);
    const ps = xaBeLeafRbParams(b);
    const rs = (pairp(ps) ? xaBeLeafRwRefsTo(ref, bn) : null);
    return xaBeLeafRwR5u64aGrowPs(ref, tail(ns), (pairp(rs) ? xaBeLeafRwR5u64aGp(ref, ps, 0n, rs, cm) : cm));
  }
}

export function xaBeLeafRwR5u64aGp(ref: unknown, ps: unknown, j: unknown, rs: unknown, cm: unknown): unknown {
  if ((ps === null)) {
    return cm;
  } else {
    const pn = xaAirVParamName(head(ps));
    const st = (
      (al_equal(al_str(xaAirVParamType(head(ps))), "val") && (!cm.has(pn)))
        ? xaBeLeafRwR5u64aPargsSort(ref, rs, j, cm, null, null)
        : null
    );
    return xaBeLeafRwR5u64aGp(ref, tail(ps), al_wrap((j + 1n)), rs, (al_truthy(st) ? mapPut(cm, pn, st) : cm));
  }
}

export function xaBeLeafRwR5u64aPargsSort(ref: unknown, rs: unknown, j: unknown, cm: unknown, cur: unknown, hasCm: unknown): unknown {
  if ((rs === null)) {
    if (al_truthy(hasCm)) {
      return cur;
    } else {
      return null;
    }
  } else {
    const a = nth(j, nth(2n, head(rs)));
    const vn = xaBeLeafRwVname(a);
    if ((al_truthy(vn) && cm.has(vn))) {
      const s = (cm.get(vn) ?? null);
      if (((cur === null) || al_eq(cur, s))) {
        return xaBeLeafRwR5u64aPargsSort(ref, tail(rs), j, cm, s, true);
      } else {
        return null;
      }
    } else if ((al_truthy(vn) &&
      ((cur === null) || al_eq(cur, sym("s"))) &&
      al_truthy(xaBeLeafRwR5u64aSconst(ref, vn)))) {
      return xaBeLeafRwR5u64aPargsSort(ref, tail(rs), j, cm, sym("s"), hasCm);
    } else if ((al_truthy(vn) &&
      ((cur === null) || al_eq(cur, sym("u"))) &&
      al_truthy(xaBeLeafRwR5u64aUconst(ref, vn)))) {
      return xaBeLeafRwR5u64aPargsSort(ref, tail(rs), j, cm, sym("u"), hasCm);
    } else {
      return null;
    }
  }
}

/** Collect all matched comparison diamonds under `cm`, returning a list of cmp descriptors. */
export function xaBeLeafRwR5u64aCmps(ref: unknown, an: unknown, cm: unknown, ns: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return reverse(acc);
  } else {
    const m = xaBeLeafRwR5u64aCmp(ref, an, cm, head(ns));
    return xaBeLeafRwR5u64aCmps(ref, an, cm, tail(ns), (al_truthy(m) ? cons(m, acc) : acc));
  }
}

/**
 * Build ownership maps `(del-own sl-own hd-own cmp-map)` for matched arith/cmp diamonds: `del-own` holds ONLY deleted
 * arm blocks (never head `hn`), `sl-own` holds matched straight-line `call.rt` dsts, `hd-own` holds matched diamond
 * heads (for tag-check sweeps only), and `cmp-map` maps deleted `fn`/`cn` blocks to their cmp descriptor.
 */
export function xaBeLeafRwR5u64aOwned(am: unknown, ks: unknown, cmps: unknown): unknown {
  const r1 = xaBeLeafRwR5u64aOwnAr(am, ks, new Map(), new Map(), new Map());
  return xaBeLeafRwR5u64aOwnCmp(cmps, nth(0n, r1), nth(1n, r1), nth(2n, r1), new Map());
}

export function xaBeLeafRwR5u64aOwnAr(am: unknown, ks: unknown, delm: unknown, slm: unknown, hdm: unknown): unknown {
  if ((ks === null)) {
    return [delm, slm, hdm];
  } else {
    const d = (am.get(head(ks)) ?? null);
    if ((d === null)) {
      return xaBeLeafRwR5u64aOwnAr(am, tail(ks), delm, slm, hdm);
    } else if ((al_eq(nth(0n, d), sym("sl-udiv")) ||
      al_eq(nth(0n, d), sym("sl-usub")) ||
      al_eq(nth(0n, d), sym("sl-sadd")))) {
      return xaBeLeafRwR5u64aOwnAr(am, tail(ks), delm, mapPut(slm, nth(4n, d), true), hdm);
    } else {
      return xaBeLeafRwR5u64aOwnAr(am, tail(ks), xaBeLeafRwSetAdd(delm, nth(5n, d)), slm, mapPut(hdm, nth(2n, d), true));
    }
  }
}

export function xaBeLeafRwR5u64aOwnCmp(cs: unknown, delm: unknown, slm: unknown, hdm: unknown, cmpm: unknown): unknown {
  if ((cs === null)) {
    return [delm, slm, hdm, cmpm];
  } else {
    const c = head(cs);
    return xaBeLeafRwR5u64aOwnCmp(tail(cs), mapPut(mapPut(delm, nth(3n, c), true), nth(4n, c), true), slm, mapPut(hdm, nth(2n, c), true), mapPut(mapPut(cmpm, nth(3n, c), c), nth(4n, c), c));
  }
}

/**
 * True when every occurrence of `v` in `bref = (blk-ref tgt args)` targets either a same-sort param in `cm` or (when
 * `rebox-ok` is true) a non-`cm` `val` param that `maybe-rebox` will rebox.
 */
export function xaBeLeafRwR5u64aBrefOkP(ref: unknown, cm: unknown, vs: unknown, v: unknown, bref: unknown, reboxOk: unknown): unknown {
  const tb = xaBeLeafRwBlk(ref, nth(1n, bref));
  return (
    al_truthy(tb)
      ? xaBeLeafRwR5u64aBargsOkP(cm, vs, v, nth(2n, bref), xaBeLeafRbParams(tb), reboxOk)
      : null
  );
}

export function xaBeLeafRwR5u64aBargsOkP(cm: unknown, vs: unknown, v: unknown, as: unknown, ps: unknown, reboxOk: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if ((ps === null)) {
    return null;
  } else if (al_truthy(xaBeLeafRwVarP(head(as), v))) {
    const pn = xaAirVParamName(head(ps));
    return (
      al_truthy((
        (cm.has(pn) && al_eq((cm.get(pn) ?? null), vs))
          ? true
          : (al_truthy(reboxOk) ? al_bool((!cm.has(pn))) : null)
      ))
        ? xaBeLeafRwR5u64aBargsOkP(cm, vs, v, tail(as), tail(ps), reboxOk)
        : null
    );
  } else {
    return xaBeLeafRwR5u64aBargsOkP(cm, vs, v, tail(as), tail(ps), reboxOk);
  }
}

/** True when terminator `tm` only passes `v` as `blk-ref` edge arguments targeting same-sort params in `cm`. */
export function xaBeLeafRwR5u64aTermOkP(ref: unknown, cm: unknown, vs: unknown, v: unknown, tm: unknown): unknown {
  const op = al_str(xaAirTermOp(tm));
  return ((!(al_equal(op, "ret"))) ? xaBeLeafRwR5u64aTopsOkP(ref, cm, vs, v, xaAirTermArgs(tm)) : null);
}

export function xaBeLeafRwR5u64aTopsOkP(ref: unknown, cm: unknown, vs: unknown, v: unknown, os: unknown): unknown {
  if ((os === null)) {
    return true;
  } else if ((!pairp(head(os)))) {
    return xaBeLeafRwR5u64aTopsOkP(ref, cm, vs, v, tail(os));
  } else if (al_truthy(xaBeLeafRwVarP(head(os), v))) {
    return null;
  } else if (al_eq(head(head(os)), sym("blk-ref"))) {
    return (
      al_truthy(xaBeLeafRwR5u64aBrefOkP(ref, cm, vs, v, head(os), null))
        ? xaBeLeafRwR5u64aTopsOkP(ref, cm, vs, v, tail(os))
        : null
    );
  } else if (al_eq(head(head(os)), sym("sw-arm"))) {
    return xaBeLeafRwR5u64aTopsOkP(ref, cm, vs, v, xaAppendFast(tail(tail(head(os))), tail(os)));
  } else {
    return xaBeLeafRwR5u64aTopsOkP(ref, cm, vs, v, tail(os));
  }
}

/** True when a `l.and w 7` tag extraction is strictly used by `(l.eq t 0)` in a matched diamond head `hd-own` or an int guard. */
export function xaBeLeafRwR5u64aTagOkP(ref: unknown, delm: unknown, hdm: unknown, tnm: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else {
    const s = head(ss);
    const bn = nth(0n, s);
    const kind = nth(1n, s);
    const i = nth(2n, s);
    const op = (al_eq(kind, sym("inst")) ? xaBeLeafRwOp(i) : "");
    return (
      al_truthy((
        delm.has(bn)
          ? true
          : (
            al_equal(op, "l.eq")
              ? (
                al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 0n))
                  ? xaBeLeafRwR5u64aEqBrOkP(delm, hdm, xaBeLeafRwSites(ref, xaBeLeafRwD0(i)))
                  : null
              )
              : null
          )
      ))
        ? xaBeLeafRwR5u64aTagOkP(ref, delm, hdm, tnm, tail(ss))
        : null
    );
  }
}

export function xaBeLeafRwR5u64aEqBrOkP(delm: unknown, hdm: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if ((delm.has(nth(0n, head(ss))) ||
    (al_eq(nth(1n, head(ss)), sym("term")) && hdm.has(nth(0n, head(ss)))))) {
    return xaBeLeafRwR5u64aEqBrOkP(delm, hdm, tail(ss));
  } else {
    return null;
  }
}

/**
 * True when every site of `v` in `cm` is strictly consumed by a deleted arith/cmp arm, a matched straight-line `call.rt`,
 * a same-sort param in `cm`, a bounded `maybe-rebox` cmp arm, or an owned tag test / exempt `int` guard on `v`.
 */
export function xaBeLeafRwR5u64aUsesOkP(ref: unknown, cm: unknown, own: unknown, v: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else {
    const s = head(ss);
    const bn = nth(0n, s);
    const kind = nth(1n, s);
    const i = nth(2n, s);
    const op = (al_eq(kind, sym("inst")) ? xaBeLeafRwOp(i) : "");
    const delm = nth(0n, own);
    const slm = nth(1n, own);
    const hdm = nth(2n, own);
    const cmpm = nth(3n, own);
    const vs = (cm.get(v) ?? null);
    return (
      al_truthy(((al_eq(kind, sym("term")) && cmpm.has(bn)) ? (() => {
        const c = (cmpm.get(bn) ?? null);
        const rb = nth(11n, c);
        return (
          al_truthy(xaBeLeafRwR5u64aBrefOkP(ref, cm, vs, v, nth(9n, c), (al_truthy(rb) ? (al_eq(head(rb), true) && al_equal(tail(rb), v)) : null)))
            ? xaBeLeafRwR5u64aBrefOkP(ref, cm, vs, v, nth(10n, c), (al_truthy(rb) ? (al_eq(head(rb), sym("f")) && al_equal(tail(rb), v)) : null))
            : null
        );
      })() : (delm.has(bn) ? true : ((al_eq(kind, sym("inst")) && slm.has(xaBeLeafRwD0(i))) ? true : ((al_eq(kind, sym("inst")) && al_equal(op, "l.val.bits")) ? xaBeLeafRwR5u64aWOkP(ref, delm, hdm, xaBeLeafRwD0(i), xaBeLeafRwSites(ref, xaBeLeafRwD0(i))) : (al_eq(kind, sym("term")) ? xaBeLeafRwR5u64aTermOkP(ref, cm, vs, v, i) : null))))))
        ? xaBeLeafRwR5u64aUsesOkP(ref, cm, own, v, tail(ss))
        : null
    );
  }
}

export function xaBeLeafRwR5u64aWOkP(ref: unknown, delm: unknown, hdm: unknown, w: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else {
    const s = head(ss);
    const bn = nth(0n, s);
    const kind = nth(1n, s);
    const i = nth(2n, s);
    const op = (al_eq(kind, sym("inst")) ? xaBeLeafRwOp(i) : "");
    return (
      al_truthy((
        delm.has(bn)
          ? true
          : al_or(
            (
              al_equal(op, "l.and")
                ? (
                  al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 7n))
                    ? (
                      (!(xaBeLeafRwIntGuard(ref, w) === null))
                        ? true
                        : xaBeLeafRwR5u64aTagOkP(ref, delm, hdm, xaBeLeafRwD0(i), xaBeLeafRwSites(ref, xaBeLeafRwD0(i)))
                    )
                    : null
                )
                : null
            ),
            () => (
              al_equal(op, "l.or")
                ? xaBeLeafRwR5u64aOrOkP(ref, delm, hdm, xaBeLeafRwSites(ref, xaBeLeafRwD0(i)))
                : null
            )
          )
      ))
        ? xaBeLeafRwR5u64aWOkP(ref, delm, hdm, w, tail(ss))
        : null
    );
  }
}

export function xaBeLeafRwR5u64aOrOkP(ref: unknown, delm: unknown, hdm: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else {
    const s = head(ss);
    const bn = nth(0n, s);
    const kind = nth(1n, s);
    const i = nth(2n, s);
    const op = (al_eq(kind, sym("inst")) ? xaBeLeafRwOp(i) : "");
    return (
      al_truthy((
        delm.has(bn)
          ? true
          : (
            al_equal(op, "l.and")
              ? (
                al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 7n))
                  ? xaBeLeafRwR5u64aTagOkP(ref, delm, hdm, xaBeLeafRwD0(i), xaBeLeafRwSites(ref, xaBeLeafRwD0(i)))
                  : null
              )
              : null
          )
      ))
        ? xaBeLeafRwR5u64aOrOkP(ref, delm, hdm, tail(ss))
        : null
    );
  }
}

/** Prune `cm` to the greatest closed subset whose producers and consumers are all admitted. */
export function xaBeLeafRwR5u64aPrune(ref: unknown, an: unknown, tch: unknown, cm: unknown, am: unknown): unknown {
  const cmps = xaBeLeafRwR5u64aCmps(ref, an, cm, (ref.get("order") ?? null), null);
  const own = xaBeLeafRwR5u64aOwned(am, mapKeys(cm), cmps);
  const cm1 = xaBeLeafRwR5u64aKeep(ref, an, tch, cm, am, own, mapKeys(cm), new Map());
  if ((al_len(cm1) === al_len(cm))) {
    return [cm1, am, cmps];
  } else {
    return xaBeLeafRwR5u64aPrune(ref, an, tch, cm1, am);
  }
}

export function xaBeLeafRwR5u64aKeep(ref: unknown, an: unknown, tch: unknown, cm: unknown, am: unknown, own: unknown, ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const v = head(ks);
    const prodOk = (
      am.has(v)
        ? al_bool((!(xaBeLeafRwR5u64aArith(ref, an, tch, mapDel(cm, v), nth(2n, (am.get(v) ?? null))) === null)))
        : (() => {
          const d = xaBeLeafRwDef(ref, v);
          const b = ((al_truthy(d) && al_eq(tail(d), sym("param"))) ? xaBeLeafRwBlk(ref, head(d)) : null);
          const j = (al_truthy(b) ? xaBeLeafRwPidx(xaBeLeafRbParams(b), v, 0n) : null);
          return (
            al_truthy(j)
              ? al_eq(xaBeLeafRwR5u64aPargsSort(ref, xaBeLeafRwRefsTo(ref, head(d)), j, cm, null, null), (cm.get(v) ?? null))
              : null
          );
        })()
    );
    return xaBeLeafRwR5u64aKeep(ref, an, tch, cm, am, own, tail(ks), (
      (al_truthy(prodOk) &&
        al_truthy(xaBeLeafRwR5u64aUsesOkP(ref, cm, own, v, xaBeLeafRwSites(ref, v))))
        ? mapPut(acc, v, (cm.get(v) ?? null))
        : acc
    ));
  }
}

/** Emit raw `i64` operand for `n` in `cm` (or static BigInt, or `fx` via `l.val.bits`+`l.sar 3`): returns `(ref op insts)`. */
export function xaBeLeafRwR5u64aRaw(ref: unknown, pfx: unknown, n: unknown, kind: unknown): unknown {
  if (al_eq(kind, sym("raw"))) {
    return [ref, [sym("var"), n], null];
  } else if (al_eq(kind, sym("uconst"))) {
    return [ref, xaBeLeafRwR5u64aImm(xaBeLeafRwR5u64aUconst(ref, n)), null];
  } else if (al_eq(kind, sym("sconst"))) {
    return [ref, xaBeLeafRwR5u64aImm(xaBeLeafRwR5u64aSconst(ref, n)), null];
  } else {
    const fr = xaBeLeafRwFreshes(ref, [(pfx + "_w"), (pfx + "_u")], null);
    const wn = nth(0n, head(fr));
    const un = nth(1n, head(fr));
    return [
      tail(fr),
      [sym("var"), un],
      [
        xaBeLeafRwMk(wn, "i64", "l.val.bits", [[sym("var"), n]]),
        xaBeLeafRwMk(un, "i64", "l.sar", [[sym("var"), wn], [sym("imm-i"), 3n]])
      ]
    ];
  }
}

/** Rewrite all matched comparison diamonds `cmps` (inserting bounded `< fx` fixnum rebox trampoline when needed). */
export function xaBeLeafRwR5u64aApplyCmps(ref: unknown, cm: unknown, cmps: unknown): unknown {
  if ((cmps === null)) {
    return ref;
  } else {
    const c = head(cmps);
    const lop = nth(1n, c);
    const hn = nth(2n, c);
    const fn = nth(3n, c);
    const cn = nth(4n, c);
    const a = nth(5n, c);
    const b = nth(6n, c);
    const ak = nth(7n, c);
    const bk = nth(8n, c);
    const tr0 = nth(9n, c);
    const fr0 = nth(10n, c);
    const rb = nth(11n, c);
    const hb = xaBeLeafRwBlk(ref, hn);
    if ((hb === null)) {
      return xaBeLeafRwR5u64aApplyCmps(ref, cm, tail(cmps));
    } else {
      const ra = xaBeLeafRwR5u64aRaw(ref, (hn + "_ca"), a, ak);
      const rb0 = xaBeLeafRwR5u64aRaw(nth(0n, ra), (hn + "_cb"), b, bk);
      const fr1 = xaBeLeafRwFresh(nth(0n, rb0), (hn + "_cc"));
      const cnm = head(fr1);
      const r0 = tail(fr1);
      const is = xaAppendFast(
        nth(2n, ra),
        xaAppendFast(nth(2n, rb0), [xaBeLeafRwMk(cnm, "b1", lop, [nth(1n, ra), nth(1n, rb0)])])
      );
      const trRb = xaBeLeafRwR5u64aMaybeRebox(r0, cm, hn, tr0, ((al_truthy(rb) && al_eq(head(rb), true)) ? tail(rb) : null));
      const frRb = xaBeLeafRwR5u64aMaybeRebox(head(trRb), cm, hn, fr0, ((al_truthy(rb) && al_eq(head(rb), sym("f"))) ? tail(rb) : null));
      const r1 = xaBeLeafRwPutBlk(
        head(frRb),
        xaBeLeafRbMk(
          hn,
          xaBeLeafRbParams(hb),
          xaAppendFast(xaBeLeafRbInsts(hb), is),
          xaAirMkTerm("br", [[sym("var"), cnm], tail(trRb), tail(frRb)], null, null),
          xaBeLeafRbAttrs(hb)
        )
      );
      const r2 = xaBeLeafRwRmBlks(r1, [fn, cn]);
      return xaBeLeafRwR5u64aApplyCmps(r2, cm, tail(cmps));
    }
  }
}

export function xaBeLeafRwR5u64aMaybeRebox(ref: unknown, cm: unknown, hn: unknown, bref: unknown, uv: unknown): unknown {
  const tb = (al_truthy(uv) ? xaBeLeafRwBlk(ref, nth(1n, bref)) : null);
  const ps = (al_truthy(tb) ? xaBeLeafRbParams(tb) : null);
  if (((uv === null) || (!(al_truthy(xaBeLeafRwR5u64aNeedsReboxP(cm, nth(2n, bref), ps, uv)))))) {
    return cons(ref, bref);
  } else {
    const fr = xaBeLeafRwFreshes(ref, [(hn + "_rbx"), (hn + "_rbs"), (hn + "_rbf")], null);
    const rbn = nth(0n, head(fr));
    const sh = nth(1n, head(fr));
    const fx_2 = nth(2n, head(fr));
    const nargs = xaBeLeafRwR5u64aSubstAs(cm, nth(2n, bref), ps, uv, [sym("var"), fx_2], null);
    const rblk = xaBeLeafRbMk(
      rbn,
      null,
      [
        xaBeLeafRwMk(sh, "i64", "l.shl", [[sym("var"), uv], [sym("imm-i"), 3n]]),
        xaBeLeafRwMk(fx_2, "val", "l.fix.word", [[sym("var"), sh]])
      ],
      xaAirMkTerm("jump", [[sym("blk-ref"), nth(1n, bref), nargs]], null, null),
      null
    );
    const r1 = xaBeLeafRwLog(xaBeLeafRwAddBlk(tail(fr), hn, rblk), [sym("r6ok"), rbn]);
    return cons(r1, [sym("blk-ref"), rbn, null]);
  }
}

export function xaBeLeafRwR5u64aNeedsReboxP(cm: unknown, as: unknown, ps: unknown, v: unknown): unknown {
  if (((as === null) || (ps === null))) {
    return null;
  } else if ((al_truthy(xaBeLeafRwVarP(head(as), v)) && (!cm.has(xaAirVParamName(head(ps)))))) {
    return true;
  } else {
    return xaBeLeafRwR5u64aNeedsReboxP(cm, tail(as), tail(ps), v);
  }
}

export function xaBeLeafRwR5u64aSubstAs(cm: unknown, as: unknown, ps: unknown, v: unknown, rep: unknown, acc: unknown): unknown {
  if (((as === null) || (ps === null))) {
    return xaRevPrepend(acc, as);
  } else {
    const hit = (al_truthy(xaBeLeafRwVarP(head(as), v)) ? al_bool((!cm.has(xaAirVParamName(head(ps))))) : null);
    return xaBeLeafRwR5u64aSubstAs(cm, tail(as), tail(ps), v, rep, cons((al_truthy(hit) ? rep : head(as)), acc));
  }
}

/** Rewrite all matched arithmetic diamonds in `am` whose destination `jp` survived in `cm`. */
export function xaBeLeafRwR5u64aApplyAr(ref: unknown, cm: unknown, am: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return ref;
  } else {
    const d = (am.get(head(ks)) ?? null);
    if ((d === null)) {
      return xaBeLeafRwR5u64aApplyAr(ref, cm, am, tail(ks));
    } else {
      return xaBeLeafRwR5u64aApplyAr(xaBeLeafRwR5u64aOneAr(ref, cm, d), cm, am, tail(ks));
    }
  }
}

export function xaBeLeafRwR5u64aOneAr(ref: unknown, cm: unknown, d: unknown): unknown {
  const kind = nth(0n, d);
  const hn = nth(2n, d);
  const jn = nth(3n, d);
  const jp = nth(4n, d);
  const dead = nth(5n, d);
  const a = nth(6n, d);
  const b = nth(7n, d);
  const ex = nth(8n, d);
  const hb = xaBeLeafRwBlk(ref, hn);
  if ((hb === null)) {
    return ref;
  } else if ((al_eq(kind, sym("sl-udiv")) || al_eq(kind, sym("sl-usub")) || al_eq(kind, sym("sl-sadd")))) {
    return xaBeLeafRwR5u64aOneSl(ref, cm, kind, hn, jn, jp, a, b, ex, hb);
  } else if (al_eq(kind, sym("udiv"))) {
    const bk = head(ex);
    const needG = tail(ex);
    const ra = xaBeLeafRwR5u64aRaw(ref, (hn + "_da"), a, (cm.has(a) ? sym("raw") : sym("uconst")));
    const rb = xaBeLeafRwR5u64aRaw(nth(0n, ra), (hn + "_db"), b, (al_eq(bk, sym("u")) ? sym("raw") : sym("fx")));
    if ((!al_truthy(needG))) {
      const fr = xaBeLeafRwFresh(nth(0n, rb), (hn + "_dv"));
      const dn = head(fr);
      const is = xaAppendFast(
        nth(2n, ra),
        xaAppendFast(nth(2n, rb), [xaBeLeafRwMk(dn, "i64", "l.udiv", [nth(1n, ra), nth(1n, rb)])])
      );
      const r1 = xaBeLeafRwPutBlk(
        tail(fr),
        xaBeLeafRbMk(
          hn,
          xaBeLeafRbParams(hb),
          xaAppendFast(xaBeLeafRbInsts(hb), is),
          xaAirMkTerm("jump", [[sym("blk-ref"), jn, [[sym("var"), dn]]]], null, null),
          xaBeLeafRbAttrs(hb)
        )
      );
      return xaBeLeafRwLog(xaBeLeafRwRmBlks(r1, dead), [sym("r5u64add"), hn, dn, "l.udiv", sym("add")]);
    } else {
      const fr = xaBeLeafRwFreshes(nth(0n, rb), [(hn + "_dc"), (hn + "_dv"), (hn + "_dok"), (hn + "_dbl")], null);
      const dc = nth(0n, head(fr));
      const dn = nth(1n, head(fr));
      const okn = nth(2n, head(fr));
      const bln = nth(3n, head(fr));
      const his = xaAppendFast(
        nth(2n, ra),
        xaAppendFast(
          nth(2n, rb),
          [xaBeLeafRwMk(dc, "b1", (al_eq(bk, sym("u")) ? "l.ne" : "l.gt"), [nth(1n, rb), [sym("imm-i"), 0n]])]
        )
      );
      const r1 = xaBeLeafRwPutBlk(
        tail(fr),
        xaBeLeafRbMk(
          hn,
          xaBeLeafRbParams(hb),
          xaAppendFast(xaBeLeafRbInsts(hb), his),
          xaAirMkTerm(
            "br",
            [[sym("var"), dc], [sym("blk-ref"), okn, null], [sym("blk-ref"), bln, null]],
            null,
            null
          ),
          xaBeLeafRbAttrs(hb)
        )
      );
      const okb = xaBeLeafRbMk(
        okn,
        null,
        [xaBeLeafRwMk(dn, "i64", "l.udiv", [nth(1n, ra), nth(1n, rb)])],
        xaAirMkTerm("jump", [[sym("blk-ref"), jn, [[sym("var"), dn]]]], null, null),
        null
      );
      const blb = xaBeLeafRbMk(bln, null, null, xaBeLeafRwBailTerm(), ["cold"]);
      const r2 = xaBeLeafRwLog(
        xaBeLeafRwAddBlk(xaBeLeafRwLog(xaBeLeafRwAddBlk(r1, hn, okb), [sym("r6ok"), okn]), okn, blb),
        [sym("r8"), bln]
      );
      return xaBeLeafRwLog(xaBeLeafRwRmBlks(r2, dead), [sym("r5u64add"), okn, dn, "l.udiv", sym("add")]);
    }
  } else if (al_eq(kind, sym("usub"))) {
    const ra = xaBeLeafRwR5u64aRaw(ref, (hn + "_sa"), a, sym("fx"));
    const fr = xaBeLeafRwFresh(nth(0n, ra), (hn + "_sb"));
    const dn = head(fr);
    const is = xaAppendFast(
      nth(2n, ra),
      [xaBeLeafRwMk(dn, "i64", "l.sub", [nth(1n, ra), xaBeLeafRwR5u64aImm(ex)])]
    );
    const r1 = xaBeLeafRwPutBlk(
      tail(fr),
      xaBeLeafRbMk(
        hn,
        xaBeLeafRbParams(hb),
        xaAppendFast(xaBeLeafRbInsts(hb), is),
        xaAirMkTerm("jump", [[sym("blk-ref"), jn, [[sym("var"), dn]]]], null, null),
        xaBeLeafRbAttrs(hb)
      )
    );
    return xaBeLeafRwRmBlks(r1, dead);
  } else if (al_eq(kind, sym("sadd"))) {
    const fr = xaBeLeafRwFresh(ref, (hn + "_ad"));
    const dn = head(fr);
    const is = [xaBeLeafRwMk(dn, "i64", "l.add", [xaBeLeafRwR5u64aImm(ex), [sym("var"), a]])];
    const r1 = xaBeLeafRwPutBlk(
      tail(fr),
      xaBeLeafRbMk(
        hn,
        xaBeLeafRbParams(hb),
        xaAppendFast(xaBeLeafRbInsts(hb), is),
        xaAirMkTerm("jump", [[sym("blk-ref"), jn, [[sym("var"), dn]]]], null, null),
        xaBeLeafRbAttrs(hb)
      )
    );
    return xaBeLeafRwRmBlks(r1, dead);
  } else if (al_eq(kind, sym("umul"))) {
    const rb = xaBeLeafRwR5u64aRaw(ref, (hn + "_mb"), b, sym("fx"));
    const fr = xaBeLeafRwFreshes(
      nth(0n, rb),
      [
        (hn + "_mh"),
        (hn + "_mc"),
        (hn + "_mg"),
        (hn + "_mp"),
        (hn + "_mok1"),
        (hn + "_mok"),
        (hn + "_mbl")
      ],
      null
    );
    const mh = nth(0n, head(fr));
    const mc = nth(1n, head(fr));
    const mg = nth(2n, head(fr));
    const mp = nth(3n, head(fr));
    const ok1 = nth(4n, head(fr));
    const okn = nth(5n, head(fr));
    const bln = nth(6n, head(fr));
    const blb = xaBeLeafRbMk(bln, null, null, xaBeLeafRwBailTerm(), ["cold"]);
    const okb = xaBeLeafRbMk(
      okn,
      null,
      [xaBeLeafRwMk(mp, "i64", "l.mul", [[sym("var"), a], nth(1n, rb)])],
      xaAirMkTerm("jump", [[sym("blk-ref"), jn, [[sym("var"), mp]]]], null, null),
      null
    );
    if (al_eq(ex, sym("chk"))) {
      const his = xaAppendFast(nth(2n, rb), [xaBeLeafRwMk(mg, "b1", "l.ge", [nth(1n, rb), [sym("imm-i"), 0n]])]);
      const r1 = xaBeLeafRwPutBlk(
        tail(fr),
        xaBeLeafRbMk(
          hn,
          xaBeLeafRbParams(hb),
          xaAppendFast(xaBeLeafRbInsts(hb), his),
          xaAirMkTerm(
            "br",
            [[sym("var"), mg], [sym("blk-ref"), ok1, null], [sym("blk-ref"), bln, null]],
            null,
            null
          ),
          xaBeLeafRbAttrs(hb)
        )
      );
      const o1b = xaBeLeafRbMk(
        ok1,
        null,
        [
          xaBeLeafRwMk(mh, "i64", "l.umulh", [[sym("var"), a], nth(1n, rb)]),
          xaBeLeafRwMk(mc, "b1", "l.eq", [[sym("var"), mh], [sym("imm-i"), 0n]])
        ],
        xaAirMkTerm(
          "br",
          [[sym("var"), mc], [sym("blk-ref"), okn, null], [sym("blk-ref"), bln, null]],
          null,
          null
        ),
        null
      );
      const r2 = xaBeLeafRwLog(
        xaBeLeafRwAddBlk(xaBeLeafRwLog(
          xaBeLeafRwAddBlk(xaBeLeafRwLog(xaBeLeafRwAddBlk(r1, hn, o1b), [sym("r6ok"), ok1]), ok1, okb),
          [sym("r6ok"), okn]
        ), okn, blb),
        [sym("r8"), bln]
      );
      return xaBeLeafRwRmBlks(r2, dead);
    } else {
      const his = xaAppendFast(
        nth(2n, rb),
        [
          xaBeLeafRwMk(mh, "i64", "l.umulh", [[sym("var"), a], nth(1n, rb)]),
          xaBeLeafRwMk(mc, "b1", "l.eq", [[sym("var"), mh], [sym("imm-i"), 0n]])
        ]
      );
      const r1 = xaBeLeafRwPutBlk(
        tail(fr),
        xaBeLeafRbMk(
          hn,
          xaBeLeafRbParams(hb),
          xaAppendFast(xaBeLeafRbInsts(hb), his),
          xaAirMkTerm(
            "br",
            [[sym("var"), mc], [sym("blk-ref"), okn, null], [sym("blk-ref"), bln, null]],
            null,
            null
          ),
          xaBeLeafRbAttrs(hb)
        )
      );
      const r2 = xaBeLeafRwLog(
        xaBeLeafRwAddBlk(xaBeLeafRwLog(xaBeLeafRwAddBlk(r1, hn, okb), [sym("r6ok"), okn]), okn, blb),
        [sym("r8"), bln]
      );
      return xaBeLeafRwRmBlks(r2, dead);
    }
  } else if (al_eq(kind, sym("ssub1"))) {
    const fr = xaBeLeafRwFreshes(ref, [(hn + "_sd"), (hn + "_so"), (hn + "_sok"), (hn + "_sbl")], null);
    const sd = nth(0n, head(fr));
    const so = nth(1n, head(fr));
    const okn = nth(2n, head(fr));
    const bln = nth(3n, head(fr));
    const oi = xaAirMkInst(
      [[sd, "i64"], [so, "b1"]],
      "l.sub.ovf",
      [[sym("var"), a], [sym("imm-i"), 1n]],
      null,
      null,
      null
    );
    const r1 = xaBeLeafRwPutBlk(
      tail(fr),
      xaBeLeafRbMk(
        hn,
        xaBeLeafRbParams(hb),
        xaAppendFast(xaBeLeafRbInsts(hb), [oi]),
        xaAirMkTerm(
          "br",
          [[sym("var"), so], [sym("blk-ref"), bln, null], [sym("blk-ref"), okn, null]],
          null,
          null
        ),
        xaBeLeafRbAttrs(hb)
      )
    );
    const okb = xaBeLeafRbMk(
      okn,
      null,
      null,
      xaAirMkTerm("jump", [[sym("blk-ref"), jn, [[sym("var"), sd]]]], null, null),
      null
    );
    const blb = xaBeLeafRbMk(bln, null, null, xaBeLeafRwBailTerm(), ["cold"]);
    const r2 = xaBeLeafRwLog(
      xaBeLeafRwAddBlk(xaBeLeafRwLog(xaBeLeafRwAddBlk(r1, hn, okb), [sym("r6ok"), okn]), okn, blb),
      [sym("r8"), bln]
    );
    return xaBeLeafRwRmBlks(r2, dead);
  } else {
    return ref;
  }
}

/**
 * Rewrite one straight-line (post-R1bt) `call.rt` (`sl-udiv`/`sl-usub`/`sl-sadd`) in its current defining block,
 * replacing `call-inst` in place (or splitting the block with an `R9g`-logged W2 nonzero bail guard for `sl-udiv`).
 */
export function xaBeLeafRwR5u64aOneSl(ref: unknown, cm: unknown, kind: unknown, _hn: unknown, callI: unknown, jp: unknown, a: unknown, b: unknown, ex: unknown, _hb: unknown): unknown {
  const df = xaBeLeafRwDef(ref, jp);
  const hn = ((al_truthy(df) && (!(al_eq(tail(df), sym("param"))))) ? head(df) : null);
  const hb = (al_truthy(hn) ? xaBeLeafRwBlk(ref, hn) : null);
  const sp = (al_truthy(hb) ? xaBeLeafRwR9gSplit(xaBeLeafRbInsts(hb), callI, null) : null);
  if ((sp === null)) {
    return ref;
  } else {
    const pre = head(sp);
    const post = tail(tail(sp));
    if (al_eq(kind, sym("sl-usub"))) {
      const r0 = xaBeLeafRwLog(ref, [sym("r5u64a"), hn, jp, "call.rt"]);
      const ra = xaBeLeafRwR5u64aRaw(r0, (hn + "_sa"), a, sym("fx"));
      const ni = xaBeLeafRwMk(jp, "i64", "l.sub", [nth(1n, ra), xaBeLeafRwR5u64aImm(ex)]);
      return xaBeLeafRwPutBlk(
        nth(0n, ra),
        xaBeLeafRbMk(
          hn,
          xaBeLeafRbParams(hb),
          xaAppendFast(pre, xaAppendFast(nth(2n, ra), cons(ni, post))),
          xaBeLeafRbTerm(hb),
          xaBeLeafRbAttrs(hb)
        )
      );
    } else if (al_eq(kind, sym("sl-sadd"))) {
      const r0 = xaBeLeafRwLog(ref, [sym("r5u64a"), hn, jp, "call.rt"]);
      const ni = xaBeLeafRwMk(jp, "i64", "l.add", [xaBeLeafRwR5u64aImm(ex), [sym("var"), a]]);
      return xaBeLeafRwPutBlk(
        r0,
        xaBeLeafRbMk(
          hn,
          xaBeLeafRbParams(hb),
          xaAppendFast(pre, cons(ni, post)),
          xaBeLeafRbTerm(hb),
          xaBeLeafRbAttrs(hb)
        )
      );
    } else if (al_eq(kind, sym("sl-udiv"))) {
      const bk = head(ex);
      const needG = tail(ex);
      const ra = xaBeLeafRwR5u64aRaw(ref, (hn + "_da"), a, (cm.has(a) ? sym("raw") : sym("uconst")));
      const rb = xaBeLeafRwR5u64aRaw(nth(0n, ra), (hn + "_db"), b, (al_eq(bk, sym("u")) ? sym("raw") : sym("fx")));
      const ni = xaBeLeafRwMk(jp, "i64", "l.udiv", [nth(1n, ra), nth(1n, rb)]);
      if ((!al_truthy(needG))) {
        return xaBeLeafRwLog(
          xaBeLeafRwLog(
            xaBeLeafRwPutBlk(
              nth(0n, rb),
              xaBeLeafRbMk(
                hn,
                xaBeLeafRbParams(hb),
                xaAppendFast(pre, xaAppendFast(nth(2n, ra), xaAppendFast(nth(2n, rb), cons(ni, post)))),
                xaBeLeafRbTerm(hb),
                xaBeLeafRbAttrs(hb)
              )
            ),
            [sym("r5u64a"), hn, jp, "call.rt"]
          ),
          [sym("r5u64add"), hn, jp, "l.udiv", sym("add")]
        );
      } else {
        const fr = xaBeLeafRwFreshes(nth(0n, rb), [(hn + "_dc"), (hn + "_dok"), (hn + "_dbl")], null);
        const dc = nth(0n, head(fr));
        const okn = nth(1n, head(fr));
        const bln = nth(2n, head(fr));
        const his = xaAppendFast(
          pre,
          xaAppendFast(
            nth(2n, ra),
            xaAppendFast(
              nth(2n, rb),
              [xaBeLeafRwMk(dc, "b1", (al_eq(bk, sym("u")) ? "l.ne" : "l.gt"), [nth(1n, rb), [sym("imm-i"), 0n]])]
            )
          )
        );
        const r1 = xaBeLeafRwPutBlk(
          tail(fr),
          xaBeLeafRbMk(
            hn,
            xaBeLeafRbParams(hb),
            his,
            xaAirMkTerm(
              "br",
              [[sym("var"), dc], [sym("blk-ref"), okn, null], [sym("blk-ref"), bln, null]],
              null,
              null
            ),
            xaBeLeafRbAttrs(hb)
          )
        );
        const okb = xaBeLeafRbMk(okn, null, cons(ni, post), xaBeLeafRbTerm(hb), null);
        const blb = xaBeLeafRbMk(bln, null, null, xaBeLeafRwBailTerm(), ["cold"]);
        const r2 = xaBeLeafRwLog(
          xaBeLeafRwAddBlk(xaBeLeafRwAddBlk(r1, hn, okb), okn, blb),
          [sym("r9g"), hn, okn, bln, jp]
        );
        return xaBeLeafRwLog(
          xaBeLeafRwLog(r2, [sym("r5u64a"), okn, jp, "call.rt"]),
          [sym("r5u64add"), okn, jp, "l.udiv", sym("add")]
        );
      }
    } else {
      return ref;
    }
  }
}

/** Rewrite static BigInt edge arguments targeting `cm` params to `(imm-i word64)` and retype all `cm` params to `i64`. */
export function xaBeLeafRwR5u64aEdges(ref: unknown, cm: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return ref;
  } else {
    const bn = head(ns);
    const tm = xaBeLeafRbTerm(xaBeLeafRwBlk(ref, bn));
    const ntm = xaAirMkTerm(
      xaAirTermOp(tm),
      xaBeLeafRwR5u64aEops(ref, cm, xaAirTermArgs(tm), null),
      xaAirTermSrc(tm),
      xaAirTermAttrs(tm)
    );
    return xaBeLeafRwR5u64aEdges(xaBeLeafRwSetTerm(ref, bn, ntm), cm, tail(ns));
  }
}

export function xaBeLeafRwR5u64aEops(ref: unknown, cm: unknown, os: unknown, acc: unknown): unknown {
  if ((os === null)) {
    return reverse(acc);
  } else if ((pairp(head(os)) && al_eq(head(head(os)), sym("blk-ref")))) {
    const b = xaBeLeafRwBlk(ref, nth(1n, head(os)));
    return xaBeLeafRwR5u64aEops(ref, cm, tail(os), cons(
      [
        sym("blk-ref"),
        nth(1n, head(os)),
        xaBeLeafRwR5u64aEargs(ref, cm, nth(2n, head(os)), xaBeLeafRbParams(b), null)
      ],
      acc
    ));
  } else {
    return xaBeLeafRwR5u64aEops(ref, cm, tail(os), cons(head(os), acc));
  }
}

export function xaBeLeafRwR5u64aEargs(ref: unknown, cm: unknown, as: unknown, ps: unknown, acc: unknown): unknown {
  if (((as === null) || (ps === null))) {
    return reverse(acc);
  } else {
    const a = head(as);
    const pn = xaAirVParamName(head(ps));
    const vn = (cm.has(pn) ? xaBeLeafRwVname(a) : null);
    const bv = ((al_truthy(vn) && (!cm.has(vn))) ? xaBeLeafRwR5u64aBig(ref, vn) : null);
    return xaBeLeafRwR5u64aEargs(ref, cm, tail(as), tail(ps), cons((al_truthy(bv) ? xaBeLeafRwR5u64aImm(bv) : a), acc));
  }
}

export function xaBeLeafRwR5u64aRetype(ref: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return ref;
  } else {
    const d = xaBeLeafRwDef(ref, head(ks));
    return xaBeLeafRwR5u64aRetype((
      (al_truthy(d) && al_eq(tail(d), sym("param")))
        ? xaBeLeafRwRetypeParam(ref, head(ks), "i64")
        : ref
    ), tail(ks));
  }
}

/** Fold exempt `int` guards on every `v` in `ks`. */
export function xaBeLeafRwR5u64aGuards(ref: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return ref;
  } else {
    const ws = xaBeLeafRwR5u64Words(xaBeLeafRwSites(ref, head(ks)), null);
    const gs = xaBeLeafRwR5u64Guards(ref, ws, null);
    return xaBeLeafRwR5u64aGuards(xaBeLeafRwFoldGuards(ref, gs), tail(ks));
  }
}

/** Sweep dead `l.val.bits` -> `l.or` -> `l.and` -> `l.eq` tag tests left behind by rewritten diamonds for `ks`. */
export function xaBeLeafRwR5u64aSweep(ref: unknown, ks: unknown): unknown {
  const ws = xaBeLeafRwR5u64aAllWords(ref, ks, null);
  const ors = xaBeLeafRwR5u64aOpUses(ref, ws, "l.or", null);
  const ands = xaBeLeafRwR5u64aOpUses(ref, xaAppendFast(ors, ws), "l.and", null);
  const eqs = xaBeLeafRwR5u64aOpUses(ref, ands, "l.eq", null);
  return xaBeLeafRwSweep(ref, xaAppendFast(eqs, xaAppendFast(ands, xaAppendFast(ors, ws))));
}

export function xaBeLeafRwR5u64aAllWords(ref: unknown, ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaBeLeafRwR5u64aAllWords(ref, tail(ks), xaBeLeafRwR5u64Words(xaBeLeafRwSites(ref, head(ks)), acc));
  }
}

export function xaBeLeafRwR5u64aOpUses(ref: unknown, vs: unknown, op: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return acc;
  } else {
    return xaBeLeafRwR5u64aOpUses(ref, tail(vs), op, xaBeLeafRwR5u64aOuSs(xaBeLeafRwSites(ref, head(vs)), op, acc));
  }
}

export function xaBeLeafRwR5u64aOuSs(ss: unknown, op: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else if ((al_eq(nth(1n, head(ss)), sym("inst")) && al_equal(xaBeLeafRwOp(nth(2n, head(ss))), op))) {
    const d = xaBeLeafRwD0(nth(2n, head(ss)));
    return xaBeLeafRwR5u64aOuSs(tail(ss), op, (al_truthy(member(d, acc)) ? acc : cons(d, acc)));
  } else {
    return xaBeLeafRwR5u64aOuSs(tail(ss), op, acc);
  }
}

/** True when every `(trap "leaf_bail")` block of `ref` satisfies `touched-effect[bn] == false`. */
export function xaBeLeafRwR5u64aBailsOkP(ref: unknown): unknown {
  const rt = xaBeLeafRwTouchedRes(xaBeLeafRwDirty(ref));
  const r1 = head(rt);
  const tch = tail(rt);
  return xaBeLeafRwR5u64aBoNs(r1, (r1.get("order") ?? null), tch);
}

export function xaBeLeafRwR5u64aBoNs(ref: unknown, ns: unknown, tch: unknown): unknown {
  if ((ns === null)) {
    return true;
  } else if ((al_truthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, head(ns))))) &&
    tch.has(head(ns)))) {
    return null;
  } else {
    return xaBeLeafRwR5u64aBoNs(ref, tail(ns), tch);
  }
}

/**
 * (R5u64a) Closed-network 64-bit unsigned (`u64`) and signed-bias (`i64`) arithmetic/comparison unboxing: lowers
 * `rt_div2`/`rt_sub2`/`rt_mul2`/`rt_add2`/`rt_b_*` diamonds over static 64-bit BigInt constants and fixnums directly
 * to native `l.udiv`/`l.sub`/`l.umulh`+`l.mul`/`l.add`/`l.sub.ovf`/`l.u*`/`l.*` with zero heap allocation.
 */
export function xaBeLeafRwR5u64a(ref: unknown): unknown {
  if ((al_len((ref.get("bigs") ?? null)) === 0n)) {
    return sym("fail");
  } else {
    const ra = xaBeLeafRwAn(ref);
    const ref1 = head(ra);
    const an = tail(ra);
    if (al_eq(an, sym("fail"))) {
      return sym("fail");
    } else {
      const rt = xaBeLeafRwTouchedRes(ref1);
      const ref2 = head(rt);
      const tch = tail(rt);
      const gr = xaBeLeafRwR5u64aGrow(ref2, an, tch, new Map(), new Map());
      const pr = ((al_len(head(gr)) === 0n) ? null : xaBeLeafRwR5u64aPrune(ref2, an, tch, head(gr), tail(gr)));
      const cm = (al_truthy(pr) ? nth(0n, pr) : new Map());
      const am = (al_truthy(pr) ? nth(1n, pr) : new Map());
      const cmps = (al_truthy(pr) ? nth(2n, pr) : null);
      if ((al_len(cm) === 0n)) {
        return sym("fail");
      } else {
        const ks = mapKeys(cm);
        const r1 = xaBeLeafRwR5u64aGuards(ref2, ks);
        const r2 = xaBeLeafRwR5u64aApplyCmps(r1, cm, cmps);
        const r3 = xaBeLeafRwR5u64aApplyAr(r2, cm, am, ks);
        const r4 = xaBeLeafRwR5u64aEdges(r3, cm, (r3.get("order") ?? null));
        const r5 = xaBeLeafRwR5u64aRetype(r4, ks);
        const r6 = xaBeLeafRwR5u64aSweep(r5, ks);
        if (((!(al_truthy(xaBeLeafRwClosureEmptyP(r6, ks)))) ||
          ((!al_truthy(xaBeLeafRwR5u64aBailsOkP(r6))) &&
            al_truthy(xaBeLeafUbHasMemOpP(r6, (r6.get("order") ?? null)))))) {
          return sym("fail");
        } else {
          return xaBeLeafRwDirty(xaBeLeafRwLog(r6, [sym("r5u64a"), ks]));
        }
      }
    }
  }
}

/**
 * Use closure of a `raw-ptr56` carrier set P: each q in P is read only by single-operand `(l.val.bits q)` words and by
 * edge arguments into P. Returns the word sites `(bn . ins)` or 'fail.
 */
export function xaBeLeafRwPtrClosure(ref: unknown, pset: unknown, qs: unknown, acc: unknown): unknown {
  if ((qs === null)) {
    return acc;
  } else {
    const r = xaBeLeafRwPtrQ(ref, pset, head(qs), xaBeLeafRwSites(ref, head(qs)), acc);
    if (al_eq(r, sym("fail"))) {
      return sym("fail");
    } else {
      return xaBeLeafRwPtrClosure(ref, pset, tail(qs), r);
    }
  }
}

export function xaBeLeafRwPtrQ(ref: unknown, pset: unknown, q: unknown, ss: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else {
    const s = head(ss);
    const ins = nth(2n, s);
    if (al_truthy(xaBeLeafRwEdgeSiteP(ref, s, q, pset))) {
      return xaBeLeafRwPtrQ(ref, pset, q, tail(ss), acc);
    } else if ((al_eq(nth(1n, s), sym("inst")) &&
      al_equal(xaBeLeafRwOp(ins), "l.val.bits") &&
      (xaListLen(xaAirInstArgs(ins)) === 1n) &&
      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(ins, 0n), q)) &&
      al_equal(xaBeLeafRwDty(ins), "i64"))) {
      return xaBeLeafRwPtrQ(ref, pset, q, tail(ss), cons(cons(nth(0n, s), ins), acc));
    } else {
      return sym("fail");
    }
  }
}

/** Rewrite every word `(= (w i64) (l.val.bits q))` of ws to the bit-identical `(= (w i64) (l.shl q (i 3)))`. */
export function xaBeLeafRwPtrWords(ref: unknown, ws: unknown): unknown {
  if ((ws === null)) {
    return ref;
  } else {
    const bn = head(head(ws));
    const ins = tail(head(ws));
    const ni = xaAirMkInst(
      xaAirInstDsts(ins),
      "l.shl",
      [xaBeLeafRwArg(ins, 0n), [sym("imm-i"), 3n]],
      null,
      xaAirInstSrc(ins),
      null
    );
    return xaBeLeafRwPtrWords(xaBeLeafRwReplInst(ref, bn, ins, ni), tail(ws));
  }
}

/** True when every name of qs is a block or function parameter of type `val`. */
export function xaBeLeafRwValParamsP(ref: unknown, qs: unknown): unknown {
  if ((qs === null)) {
    return true;
  } else if (al_truthy((() => {
    const d = xaBeLeafRwDef(ref, head(qs));
    const b = ((pairp(d) && al_eq(tail(d), sym("param"))) ? xaBeLeafRwBlk(ref, head(d)) : null);
    const p = (al_truthy(b) ? xaBeLeafRwFindParam(xaBeLeafRbParams(b), head(qs)) : null);
    return (al_truthy(p) ? al_equal(al_str(xaAirVParamType(p)), "val") : null);
  })())) {
    return xaBeLeafRwValParamsP(ref, tail(qs));
  } else {
    return null;
  }
}

/**
 * Profitability filter of R11p, part 1: some word of ws is untagged for an address, i.e. read by `(l.shr w (i 3))`
 * or `(l.sar w (i 3))`.
 */
export function xaBeLeafRwPtrDerefP(ref: unknown, ws: unknown): unknown {
  if ((ws === null)) {
    return null;
  } else if (al_truthy(xaBeLeafRwUntag3P(xaBeLeafRwSites(ref, xaBeLeafRwD0(tail(head(ws))))))) {
    return true;
  } else {
    return xaBeLeafRwPtrDerefP(ref, tail(ws));
  }
}

export function xaBeLeafRwUntag3P(ss: unknown): unknown {
  if ((ss === null)) {
    return null;
  } else if (al_truthy((() => {
    const i = nth(2n, head(ss));
    return (
      al_eq(nth(1n, head(ss)), sym("inst"))
        ? (
          (al_equal(xaBeLeafRwOp(i), "l.shr") || al_equal(xaBeLeafRwOp(i), "l.sar"))
            ? xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 3n)
            : null
        )
        : null
    );
  })())) {
    return true;
  } else {
    return xaBeLeafRwUntag3P(tail(ss));
  }
}

/**
 * Profitability filter of R11p, part 2: every read of every word of ws is a right shift by 3 or a compare with an
 * immediate, which R12 cancels or descales (an unused pointer has no words and qualifies). A pointer used only in
 * tagged arithmetic fails both parts and keeps its tagged carrier and its exact code.
 */
export function xaBeLeafRwPtrFreeP(ref: unknown, ws: unknown): unknown {
  if ((ws === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwPtrFreeSs(xaBeLeafRwSites(ref, xaBeLeafRwD0(tail(head(ws))))))) {
    return xaBeLeafRwPtrFreeP(ref, tail(ws));
  } else {
    return null;
  }
}

export function xaBeLeafRwPtrFreeSs(ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if (al_truthy((() => {
    const i = nth(2n, head(ss));
    return (
      al_eq(nth(1n, head(ss)), sym("inst"))
        ? al_or(
          (
            (al_equal(xaBeLeafRwOp(i), "l.shr") || al_equal(xaBeLeafRwOp(i), "l.sar"))
              ? xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 3n)
              : null
          ),
          () => (
            al_truthy(xaBeLeafIvCmpOpP(xaBeLeafRwOp(i)))
              ? al_or(xaBeLeafRwImmS(xaBeLeafRwArg(i, 0n)), () => xaBeLeafRwImmS(xaBeLeafRwArg(i, 1n)))
              : null
          )
        )
        : null
    );
  })())) {
    return xaBeLeafRwPtrFreeSs(tail(ss));
  } else {
    return null;
  }
}

/**
 * (R11p) `raw-ptr56` carrier transaction for a C `c-ptr` parameter pn (tag `tagged-56-ptr`): the `c-sym` entry keeps
 * its `x >> 56 == 0` check but passes x raw instead of `x << 3`. Every read of the tagged word `(l.val.bits q)` (q the
 * parameter or a pass-through parameter carrying it) becomes `(l.shl q (i 3))`, the same 64-bit value, and the
 * carriers are retyped to `i64`. Any other read of the old `val` (call, store, `ret`, refinement), or failing both
 * profitability filters, fails the transaction.
 */
export function xaBeLeafRwR11Ptr(ref: unknown, pn: unknown): unknown {
  const tg = ((ref.get("tags") ?? null).get(pn) ?? null);
  const pset = (
    (al_equal(tg, "tagged-56-ptr") && al_truthy(xaBeLeafRwEntryPassP(ref, pn)))
      ? xaBeLeafRwPassClosure(ref, [pn])
      : null
  );
  const ws = (
    (al_truthy(pset) && al_truthy(xaBeLeafRwValParamsP(ref, pset)))
      ? xaBeLeafRwPtrClosure(ref, pset, pset, null)
      : sym("fail")
  );
  if ((al_eq(ws, sym("fail")) ||
    (!(al_truthy(xaBeLeafRwPtrDerefP(ref, ws)) || al_truthy(xaBeLeafRwPtrFreeP(ref, ws)))))) {
    return sym("fail");
  } else {
    const r1 = xaBeLeafRwRetypeAll(xaBeLeafRwPtrWords(ref, ws), pset, "i64");
    if ((!(al_truthy(xaBeLeafRwClosureEmptyP(r1, pset))))) {
      return sym("fail");
    } else {
      return xaBeLeafRwDirty(
        xaBeLeafRwLog(
          mapPut(r1, "tags", mapPut((r1.get("tags") ?? null), pn, "raw-ptr56")),
          [sym("r11"), pn, "raw-ptr56"]
        )
      );
    }
  }
}

/**
 * `(x . a)` when w is defined by `(op x (i a))` with exactly two operands, an `i64` destination, an `i64` variable x,
 * and `1 <= a <= amax`, else nil (a narrow shift wraps at its own width, so it never matches).
 */
export function xaBeLeafRwShiftSrc(ref: unknown, w: unknown, op: unknown, amax: unknown): unknown {
  const i = xaBeLeafRwDop(ref, w, op);
  const k = (al_truthy(i) ? xaBeLeafRwArg(i, 1n) : null);
  const x = (al_truthy(i) ? xaBeLeafRwVname(xaBeLeafRwArg(i, 0n)) : null);
  if ((al_truthy(x) &&
    (xaListLen(xaAirInstArgs(i)) === 2n) &&
    al_equal(xaBeLeafRwDty(i), "i64") &&
    al_equal(xaBeLeafRwTy(ref, x), "i64") &&
    pairp(k) &&
    al_eq(head(k), sym("imm-i")) &&
    numberp(nth(1n, k)) &&
    (nth(1n, k) >= 1n) &&
    (nth(1n, k) <= amax))) {
    return cons(x, nth(1n, k));
  } else {
    return null;
  }
}

/** `(x . a)` for an `i64` word `(l.shl x (i a))`, `1 <= a <= 62`, else nil. */
export function xaBeLeafRwShlSrc(ref: unknown, w: unknown): unknown {
  return xaBeLeafRwShiftSrc(ref, w, "l.shl", 62n);
}

/** `(x . a)` for an `i64` word `(l.sar x (i a))`, `1 <= a <= 3`, else nil. */
export function xaBeLeafRwSarSrc(ref: unknown, w: unknown): unknown {
  return xaBeLeafRwShiftSrc(ref, w, "l.sar", 3n);
}

/** Signed 64-bit machine word of operand o when it is an `(imm-i k)` (k reduced mod 2^64 first, Sol R4-1), else nil. */
export function xaBeLeafRwImmS(o: unknown): unknown {
  if ((pairp(o) && al_eq(head(o), sym("imm-i")) && numberp(nth(1n, o)))) {
    return head(xaBeLeafIvWord(nth(1n, o)));
  } else {
    return null;
  }
}

/** Shift amount of operand o when it is `(imm-i b)` with `1 <= b <= 63`, else nil. */
export function xaBeLeafRwShamt(o: unknown): unknown {
  if ((pairp(o) &&
    al_eq(head(o), sym("imm-i")) &&
    numberp(nth(1n, o)) &&
    (nth(1n, o) >= 1n) &&
    (nth(1n, o) <= 63n))) {
    return nth(1n, o);
  } else {
    return null;
  }
}

/** True when the signed view of x at block bn lies in [lo, hi]. */
export function xaBeLeafRwSrcInP(an: unknown, bn: unknown, x: unknown, lo: unknown, hi: unknown): unknown {
  const v = xaBeLeafRwAv(an, bn, [sym("var"), x]);
  return (
    al_bool((!(al_eq(v, sym("bot"))))) &&
    (al_bool((xaBeLeafIvLo(v) >= lo)) && al_bool((xaBeLeafIvHi(v) <= hi)))
  );
}

/**
 * Descaled compare operand of o for R12 at shift a: `(src . (var x))` for a word `(l.shl x (i a))` with x in
 * `[lo, 2^(63-a) - 1]` at bn; for an immediate, its signed 64-bit word s (and `s >= 0` for an unsigned compare, lo = 0,
 * where the unsigned word then equals s) divided by 2^a under rounding rd: 'exact (s must be a multiple), 'floor or
 * 'ceil, giving `(imm . (imm-i k'))`; else nil.
 */
export function xaBeLeafRwR12Opnd(ref: unknown, an: unknown, bn: unknown, o: unknown, a: unknown, lo: unknown, rd: unknown): unknown {
  const xs = xaBeLeafRwShlSrc(ref, xaBeLeafRwVname(o));
  const m = xaBeLeafIvPow2(a);
  const sw = xaBeLeafRwImmS(o);
  if ((al_truthy(xs) &&
    (tail(xs) === a) &&
    al_truthy(xaBeLeafRwSrcInP(an, bn, head(xs), lo, (xaBeLeafIvPow2(al_wrap((63n - a))) - 1n))))) {
    return cons(sym("src"), [sym("var"), head(xs)]);
  } else if (((sw === null) || ((lo >= 0n) && (sw < 0n)))) {
    return null;
  } else if (al_eq(rd, sym("floor"))) {
    return cons(sym("imm"), [sym("imm-i"), xaBeLeafIvFdiv(sw, m)]);
  } else if (al_eq(rd, sym("ceil"))) {
    return cons(sym("imm"), [sym("imm-i"), (0n - xaBeLeafIvFdiv((0n - sw), m))]);
  } else if ((al_mod(sw, m) === 0n)) {
    return cons(sym("imm"), [sym("imm-i"), al_div(sw, m)]);
  } else {
    return null;
  }
}

/**
 * Rounding of an immediate compared against a shift word x * 2^a under compare op, with the immediate on the right
 * (`x*2^a op k`) when right-p, else on the left (`k op x*2^a`): `x*2^a < k` iff `x < ceil(k/2^a)`, `x*2^a <= k` iff
 * `x <= floor(k/2^a)`, and symmetrically; equality needs an exact multiple.
 */
export function xaBeLeafRwR12Round(op: unknown, rightP: unknown): unknown {
  if ((al_equal(op, "l.eq") || al_equal(op, "l.ne"))) {
    return sym("exact");
  } else if (al_truthy(xaBeX64LeafInP(op, ["l.lt", "l.ult", "l.ge", "l.uge"]))) {
    if (al_truthy(rightP)) {
      return sym("ceil");
    } else {
      return sym("floor");
    }
  } else {
    if (al_truthy(rightP)) {
      return sym("floor");
    } else {
      return sym("ceil");
    }
  }
}

/** True when every variable operand of os has AIR type `i64`. */
export function xaBeLeafRwI64OpndsP(ref: unknown, os: unknown): unknown {
  if ((os === null)) {
    return true;
  } else if ((al_truthy(xaBeLeafRwVname(head(os))) &&
    (!(al_equal(xaBeLeafRwTy(ref, xaBeLeafRwVname(head(os))), "i64"))))) {
    return null;
  } else {
    return xaBeLeafRwI64OpndsP(ref, tail(os));
  }
}

/** Shift a of the first shift-word operand of a compare, or nil. */
export function xaBeLeafRwR12CmpA(ref: unknown, os: unknown): unknown {
  if ((os === null)) {
    return null;
  } else if (al_truthy(xaBeLeafRwShlSrc(ref, xaBeLeafRwVname(head(os))))) {
    return tail(xaBeLeafRwShlSrc(ref, xaBeLeafRwVname(head(os))));
  } else {
    return xaBeLeafRwR12CmpA(ref, tail(os));
  }
}

/**
 * R12's in-place rewrites (shift cancellation and compare descale) keep the cached interval analysis: each preserves
 * the value of every surviving SSA name (and the truth of every rewritten compare) and creates no name, so the
 * analysis of the earlier program stays a sound over-approximation of the new one. The base R12 distribution creates a
 * name and dirties the analysis; the R12g distribution keeps it (the rewritten name keeps its value, and its fresh names
 * read as top) until the explicit `R12w` refresh steps that open each R12g pass and close the R12g fixpoint.
 * `xa-be-leaf-rw-fresh` never hands out a name the cached analysis still knows (a name deleted since the last analysis
 * keeps its old interval there). Search and replay both reuse the analysis computed at the last dirtying step, so they
 * decide identically.
 */
export function xaBeLeafRwKeepAn(ref: unknown): unknown {
  return ref;
}

/** Replace nm's defining instruction ins (in bn) by `(= (nm i64) (op (var x) (i k)))`, or by x itself when k is 0. */
export function xaBeLeafRwR12Set(ref: unknown, bn: unknown, ins: unknown, nm: unknown, op: unknown, x: unknown, k: unknown): unknown {
  return xaBeLeafRwKeepAn((
    (k === 0n)
      ? xaBeLeafRwDelDef(xaBeLeafRwSubst(ref, nm, [sym("var"), x]), nm, sym("r12"))
      : xaBeLeafRwLog(
        xaBeLeafRwReplInst(
          ref,
          bn,
          ins,
          xaAirMkInst(
            xaAirInstDsts(ins),
            op,
            [[sym("var"), x], [sym("imm-i"), k]],
            null,
            xaAirInstSrc(ins),
            null
          )
        ),
        [sym("r12"), bn, nm]
      )
  ));
}

/**
 * Shift-distribution operand of o at shift a for R12: `(var x)` for a single-use word `(l.shl x (i a))`, `(i k/2^a)`
 * for an immediate multiple of 2^a, else nil.
 */
export function xaBeLeafRwR12Dopnd(ref: unknown, o: unknown, a: unknown): unknown {
  const xs = xaBeLeafRwShlSrc(ref, xaBeLeafRwVname(o));
  if ((al_truthy(xs) && (tail(xs) === a) && (xaBeLeafRwNuses(ref, xaBeLeafRwVname(o)) === 1n))) {
    return [sym("var"), head(xs)];
  } else if ((al_truthy(xaBeLeafRwImmS(o)) && (al_mod(xaBeLeafRwImmS(o), xaBeLeafIvPow2(a)) === 0n))) {
    return [sym("imm-i"), al_div(xaBeLeafRwImmS(o), xaBeLeafIvPow2(a))];
  } else {
    return null;
  }
}

/**
 * True when every read of nm is an instruction `(l.sar nm (i a))` or `(l.shr nm (i a))`, or (g) an `i64` `l.add`,
 * `l.sub`, `l.and`, `l.or` or `l.xor` (a distribution candidate itself, so a scaled chain unwinds bottom-up).
 */
export function xaBeLeafRwSarAUsesP(ss: unknown, nm: unknown, a: unknown, g: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if (al_truthy((() => {
    const i = nth(2n, head(ss));
    return (
      al_eq(nth(1n, head(ss)), sym("inst"))
        ? al_or(
          (
            (al_equal(xaBeLeafRwOp(i), "l.sar") || al_equal(xaBeLeafRwOp(i), "l.shr"))
              ? (
                al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), nm))
                  ? xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), a)
                  : null
              )
              : null
          ),
          () => (
            al_truthy(g)
              ? (
                al_truthy(xaBeX64LeafInP(xaBeLeafRwOp(i), ["l.add", "l.sub", "l.and", "l.or", "l.xor"]))
                  ? al_equal(xaBeLeafRwDty(i), "i64")
                  : null
              )
              : null
          )
        )
        : null
    );
  })())) {
    return xaBeLeafRwSarAUsesP(tail(ss), nm, a, g);
  } else {
    return null;
  }
}

/**
 * Folded right shift of y by a for the R12 mask arm: `(l.sar x (i k+a))` when y is `(l.sar x (i k))`, `(l.shr x (i k+a))`
 * when y is `(l.shr x (i k))` with `k >= 1` (both exact: shifts by k then a compose, a sar past 63 is a sar by 63),
 * as `(op x k')`, else nil. The shifts are matched by `xa-be-leaf-rw-shift-src` (two operands, `i64` only).
 */
export function xaBeLeafRwR12Yfold(ref: unknown, o: unknown, a: unknown): unknown {
  const y = xaBeLeafRwVname(o);
  const si = (al_truthy(y) ? xaBeLeafRwShiftSrc(ref, y, "l.sar", 63n) : null);
  const hi = ((al_truthy(y) && (si === null)) ? xaBeLeafRwShiftSrc(ref, y, "l.shr", 63n) : null);
  if (al_truthy(si)) {
    return ["l.sar", head(si), xaBeLeafIvMin(63n, al_wrap((tail(si) + a)))];
  } else if ((al_truthy(hi) && (al_wrap((tail(hi) + a)) <= 63n))) {
    return ["l.shr", head(hi), al_wrap((tail(hi) + a))];
  } else {
    return null;
  }
}

/**
 * Mask immediate m = s / 2^a of operand o for the R12 mask arm: its signed word s is a multiple of 2^a with
 * `0 <= s / 2^a < 2^(64-a)` (no bit at or above 64 - a, so the sign bits a right shift brings in are masked off), else nil.
 */
export function xaBeLeafRwR12Mask(o: unknown, a: unknown): unknown {
  const sw = xaBeLeafRwImmS(o);
  if ((al_truthy(sw) &&
    (sw >= 0n) &&
    (al_mod(sw, xaBeLeafIvPow2(a)) === 0n) &&
    (al_div(sw, xaBeLeafIvPow2(a)) < xaBeLeafIvPow2(al_wrap((64n - a)))))) {
    return al_div(sw, xaBeLeafIvPow2(a));
  } else {
    return null;
  }
}

/**
 * (R12, distribution) `(op w0 w1)`, op one of `l.add`/`l.sub`/`l.and`/`l.or`/`l.xor`, over single-use shift words
 * `(l.shl x (i a))` and immediate multiples of 2^a, becomes `t = (op x0 x1)` then `(l.shl t (i a))`: every op commutes
 * with a left shift modulo 2^64. Mask arm: `(l.and y (i m * 2^a))` with y a right shift folded as above and
 * `0 <= m < 2^(64-a)` becomes `t = (l.and (y >> a) m)`, `(l.shl t (i a))` (a defaults to 3 when no shift word is
 * present). Applied only when every read of the result is a right shift by a or another distribution candidate.
 */
export function xaBeLeafRwR12Dist(ref: unknown, bn: unknown, ins: unknown, nm: unknown, op: unknown, g: unknown): unknown {
  const as = xaAirInstArgs(ins);
  const a0 = xaBeLeafRwR12CmpA(ref, as);
  const a = (al_truthy(a0) ? a0 : ((al_equal(op, "l.and") &&
    (al_truthy(xaBeLeafRwR12Mask(nth(0n, as), 3n)) || al_truthy(xaBeLeafRwR12Mask(nth(1n, as), 3n)))) ? 3n : null));
  const p = (al_truthy(a) ? xaBeLeafRwR12Dopnd(ref, nth(0n, as), a) : null);
  const q = (al_truthy(a) ? xaBeLeafRwR12Dopnd(ref, nth(1n, as), a) : null);
  const fy = (((a === null) || (!al_truthy(g)) || (!(al_equal(op, "l.and")))) ? null : (((p === null) &&
    pairp(q) &&
    al_eq(head(q), sym("imm-i")) &&
    al_truthy(xaBeLeafRwR12Mask(nth(1n, as), a))) ? cons(0n, xaBeLeafRwR12Yfold(ref, nth(0n, as), a)) : (((q === null) &&
    pairp(p) &&
    al_eq(head(p), sym("imm-i")) &&
    al_truthy(xaBeLeafRwR12Mask(nth(0n, as), a))) ? cons(1n, xaBeLeafRwR12Yfold(ref, nth(1n, as), a)) : null)));
  const ss = xaBeLeafRwSites(ref, nm);
  if (((a === null) || (!pairp(ss)) || (!(al_truthy(xaBeLeafRwSarAUsesP(ss, nm, a, g)))))) {
    return sym("fail");
  } else if ((al_truthy(p) && al_truthy(q) && (al_eq(head(p), sym("var")) || al_eq(head(q), sym("var"))))) {
    return xaBeLeafRwR12DistEmit(ref, bn, ins, nm, op, a, p, q, null, g);
  } else if ((al_truthy(fy) && al_truthy(tail(fy)))) {
    return xaBeLeafRwR12DistMask(ref, bn, ins, nm, a, head(fy), tail(fy), ((head(fy) === 0n) ? q : p));
  } else {
    return sym("fail");
  }
}

/**
 * Emit `[pre...] t = (op p q)`, `nm = (l.shl t (i a))` in place of ins. R12 dirties the analysis; R12g keeps it (nm keeps
 * its value, and the fresh names, never known to the cached analysis, read as top until the explicit R12w refresh
 * that starts the next R12g pass).
 */
export function xaBeLeafRwR12DistEmit(ref: unknown, bn: unknown, ins: unknown, nm: unknown, op: unknown, a: unknown, p: unknown, q: unknown, pre: unknown, g: unknown): unknown {
  const fr = xaBeLeafRwFresh(ref, (nm + "_r12t"));
  const tn = head(fr);
  const r1 = xaBeLeafRwLog(
    xaBeLeafRwReplInstMany(
      tail(fr),
      bn,
      ins,
      xaAppendFast(
        pre,
        [
          xaBeLeafRwMk(tn, "i64", op, [p, q]),
          xaAirMkInst(
            xaAirInstDsts(ins),
            "l.shl",
            [[sym("var"), tn], [sym("imm-i"), a]],
            null,
            xaAirInstSrc(ins),
            null
          )
        ]
      )
    ),
    [sym("r12"), bn, nm]
  );
  if (al_truthy(g)) {
    return xaBeLeafRwKeepAn(r1);
  } else {
    return xaBeLeafRwDirty(r1);
  }
}

/** Mask arm: `y' = (op x k)` (the folded right shift), then `t = (l.and y' m)` in the original operand order. */
export function xaBeLeafRwR12DistMask(ref: unknown, bn: unknown, ins: unknown, nm: unknown, a: unknown, side: unknown, fold: unknown, m: unknown): unknown {
  const fr = xaBeLeafRwFresh(ref, (nm + "_r12y"));
  const yn = head(fr);
  const yi = xaBeLeafRwMk(yn, "i64", nth(0n, fold), [[sym("var"), nth(1n, fold)], [sym("imm-i"), nth(2n, fold)]]);
  if ((side === 0n)) {
    return xaBeLeafRwR12DistEmit(tail(fr), bn, ins, nm, "l.and", a, [sym("var"), yn], m, [yi], true);
  } else {
    return xaBeLeafRwR12DistEmit(tail(fr), bn, ins, nm, "l.and", a, m, [sym("var"), yn], [yi], true);
  }
}

/**
 * (R12) Exact shift-pair cancellation on `i64` words (Tier-1 untagging). With `w = (l.shl x (i a))`:
 * `(l.sar w (i b))` for x in `[-2^(63-a), 2^(63-a) - 1]`, or `(l.shr w (i b))` for x in `[0, 2^(63-a) - 1]`, never
 * drops a bit of x, so it equals `x` (a = b), `(l.shl x (i a-b))` (a > b), or `(op x (i b-a))` (a < b). With
 * `w = (l.sar x (i a))`, `a <= 3`, and x proven `Z` (low 3 bits zero), `(l.shl w (i b))` equals `x`, `(l.shl x (i b-a))`,
 * or `(l.sar x (i a-b))`. A compare of `(l.shl x (i a))` words (one shared a, all `i64`) and immediates equals the
 * compare of the sources and the immediates' signed 64-bit words divided by 2^a (exactly for `l.eq`/`l.ne`, else
 * rounded toward the side that keeps the order: `x*2^a < k` iff `x < ceil(k/2^a)`) when every source lies in
 * `[-2^(63-a), 2^(63-a) - 1]` (unsigned compares: `[0, 2^(63-a) - 1]` and immediate words `>= 0`), because
 * `x -> x * 2^a` is then exact and strictly monotonic in both views.
 */
export function xaBeLeafRwR12(ref: unknown, nm: unknown): unknown {
  return xaBeLeafRwR12Opt(ref, nm, null);
}

/**
 * R12 (g nil) or R12g (g t: the distribution also covers `l.and`/`l.or`/`l.xor`, the mask arm, and results read by
 * further distribution candidates).
 */
export function xaBeLeafRwR12Opt(ref: unknown, nm: unknown, g: unknown): unknown {
  const ra = xaBeLeafRwAn(ref);
  const ref1 = head(ra);
  const an = tail(ra);
  const d = (al_eq(an, sym("fail")) ? null : xaBeLeafRwDef(ref1, nm));
  const ins = ((pairp(d) && (!(al_eq(tail(d), sym("param"))))) ? tail(d) : null);
  const bn = (al_truthy(ins) ? head(d) : null);
  const op = (al_truthy(ins) ? xaBeLeafRwOp(ins) : "");
  const two = (
    al_truthy(ins)
      ? (
        al_bool((xaListLen(xaAirInstArgs(ins)) === 2n)) &&
        al_equal(xaBeLeafRwDty(ins), (al_truthy(xaBeLeafIvCmpOpP(op)) ? "b1" : "i64"))
      )
      : null
  );
  const b = (al_truthy(two) ? xaBeLeafRwShamt(xaBeLeafRwArg(ins, 1n)) : null);
  const w = (al_truthy(two) ? xaBeLeafRwVname(xaBeLeafRwArg(ins, 0n)) : null);
  if ((al_truthy(b) &&
    al_truthy(w) &&
    (al_equal(op, "l.sar") || al_equal(op, "l.shr")) &&
    al_truthy(xaBeLeafRwShlSrc(ref1, w)))) {
    const xs = xaBeLeafRwShlSrc(ref1, w);
    const x = head(xs);
    const a = tail(xs);
    const hi = (xaBeLeafIvPow2(al_wrap((63n - a))) - 1n);
    if ((!(al_truthy(xaBeLeafRwSrcInP(an, bn, x, (al_equal(op, "l.sar") ? (0n - xaBeLeafIvPow2(al_wrap((63n - a)))) : 0n), hi))))) {
      return sym("fail");
    } else if ((a >= b)) {
      return xaBeLeafRwR12Set(ref1, bn, ins, nm, "l.shl", x, al_wrap((a - b)));
    } else {
      return xaBeLeafRwR12Set(ref1, bn, ins, nm, op, x, al_wrap((b - a)));
    }
  } else if ((al_truthy(b) && al_truthy(w) && al_equal(op, "l.shl") && al_truthy(xaBeLeafRwSarSrc(ref1, w)))) {
    const xs = xaBeLeafRwSarSrc(ref1, w);
    const x = head(xs);
    const a = tail(xs);
    const v = xaBeLeafRwAv(an, bn, [sym("var"), x]);
    if ((al_eq(v, sym("bot")) || (!al_truthy(xaBeLeafIvZ(v))))) {
      return sym("fail");
    } else if ((b >= a)) {
      return xaBeLeafRwR12Set(ref1, bn, ins, nm, "l.shl", x, al_wrap((b - a)));
    } else {
      return xaBeLeafRwR12Set(ref1, bn, ins, nm, "l.sar", x, al_wrap((a - b)));
    }
  } else if ((al_truthy(two) &&
    (al_equal(op, "l.add") ||
      al_equal(op, "l.sub") ||
      (al_truthy(g) && al_truthy(xaBeX64LeafInP(op, ["l.and", "l.or", "l.xor"])))))) {
    return xaBeLeafRwR12Dist(ref1, bn, ins, nm, op, g);
  } else if ((al_truthy(two) &&
    al_truthy(xaBeLeafIvCmpOpP(op)) &&
    al_truthy(xaBeLeafRwR12CmpA(ref1, xaAirInstArgs(ins))) &&
    al_truthy(xaBeLeafRwI64OpndsP(ref1, xaAirInstArgs(ins))))) {
    const a = xaBeLeafRwR12CmpA(ref1, xaAirInstArgs(ins));
    const lo = (
      al_truthy(xaBeX64LeafInP(op, ["l.ult", "l.ule", "l.ugt", "l.uge"]))
        ? 0n
        : (0n - xaBeLeafIvPow2(al_wrap((63n - a))))
    );
    const p = xaBeLeafRwR12Opnd(ref1, an, bn, xaBeLeafRwArg(ins, 0n), a, lo, xaBeLeafRwR12Round(op, null));
    const q = xaBeLeafRwR12Opnd(ref1, an, bn, xaBeLeafRwArg(ins, 1n), a, lo, xaBeLeafRwR12Round(op, true));
    if ((al_truthy(p) && al_truthy(q) && (al_eq(head(p), sym("src")) || al_eq(head(q), sym("src"))))) {
      return xaBeLeafRwKeepAn(xaBeLeafRwLog(
        xaBeLeafRwReplInst(
          ref1,
          bn,
          ins,
          xaAirMkInst(
            xaAirInstDsts(ins),
            xaAirInstOp(ins),
            [tail(p), tail(q)],
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            xaAirInstAttrs(ins)
          )
        ),
        [sym("r12"), bn, nm]
      ));
    } else {
      return sym("fail");
    }
  } else {
    return sym("fail");
  }
}

/** True when operand o is an `(imm-i k)` whose signed 64-bit word is a multiple of 8. */
export function xaBeLeafRwImm8P(o: unknown): unknown {
  return (al_truthy(xaBeLeafRwImmS(o)) ? al_bool((al_mod(xaBeLeafRwImmS(o), 8n) === 0n)) : null);
}

/** `(y . c)` when ins is `(l.add y (i c))`, `(l.add (i c) y)`, or `(l.sub y (i -c))` on `i64` with c a multiple of 8. */
export function xaBeLeafRwIv8Step(ins: unknown): unknown {
  const op = xaBeLeafRwOp(ins);
  const as = xaAirInstArgs(ins);
  const a0 = (pairp(as) ? head(as) : null);
  const a1 = ((pairp(as) && pairp(tail(as))) ? nth(1n, as) : null);
  if (((!(al_equal(xaBeLeafRwDty(ins), "i64"))) || (!(xaListLen(as) === 2n)))) {
    return null;
  } else if ((al_equal(op, "l.add") && al_truthy(xaBeLeafRwVname(a0)) && al_truthy(xaBeLeafRwImm8P(a1)))) {
    return cons(xaBeLeafRwVname(a0), xaBeLeafRwImmS(a1));
  } else if ((al_equal(op, "l.add") && al_truthy(xaBeLeafRwVname(a1)) && al_truthy(xaBeLeafRwImm8P(a0)))) {
    return cons(xaBeLeafRwVname(a1), xaBeLeafRwImmS(a0));
  } else if ((al_equal(op, "l.sub") && al_truthy(xaBeLeafRwVname(a0)) && al_truthy(xaBeLeafRwImm8P(a1)))) {
    return cons(xaBeLeafRwVname(a0), (0n - xaBeLeafRwImmS(a1)));
  } else {
    return null;
  }
}

/**
 * Closure state `(seen adds params consumers)` of R13 from the worklist: member block parameters `(bn . j)` (non-entry,
 * `i64`) whose every incoming argument is a member, an immediate multiple of 8, or a word `(l.shl x (i 3))` with x in
 * `[-2^60, 2^60 - 1]`; member steps `(bn . ins)` (`l.add`/`l.sub` by a multiple of 8 of a member, proven free of signed
 * overflow); and consumers `(l.sar m (i 3))`. Every other read of a member fails ('fail).
 */
export function xaBeLeafRwIv8Close(ref: unknown, an: unknown, work: unknown, st: unknown, fuel: unknown): unknown {
  if ((work === null)) {
    return st;
  } else if ((fuel <= 0n)) {
    return sym("fail");
  } else if ((nth(0n, st)).has(head(work))) {
    return xaBeLeafRwIv8Close(ref, an, tail(work), st, fuel);
  } else {
    const n = head(work);
    const st1 = [mapPut(nth(0n, st), n, true), nth(1n, st), nth(2n, st), nth(3n, st)];
    const r = xaBeLeafRwIv8Def(ref, an, n, st1);
    if (al_eq(r, sym("fail"))) {
      return sym("fail");
    } else {
      const u = xaBeLeafRwIv8Uses(ref, n, xaBeLeafRwSites(ref, n), head(r), tail(r));
      if (al_eq(u, sym("fail"))) {
        return sym("fail");
      } else {
        return xaBeLeafRwIv8Close(ref, an, xaAppendFast(head(u), tail(work)), tail(u), al_wrap((fuel - 1n)));
      }
    }
  }
}

/** Definition obligations of member n: `(new-work . st)` or 'fail. */
export function xaBeLeafRwIv8Def(ref: unknown, an: unknown, n: unknown, st: unknown): unknown {
  const d = xaBeLeafRwDef(ref, n);
  if ((d === null)) {
    return sym("fail");
  } else if (al_eq(tail(d), sym("param"))) {
    const bn = head(d);
    const b = xaBeLeafRwBlk(ref, bn);
    const ps = xaBeLeafRbParams(b);
    const j = xaBeLeafRwPidx(ps, n, 0n);
    const p = (al_truthy(j) ? nth(j, ps) : null);
    if (((j === null) ||
      al_equal(bn, head((ref.get("order") ?? null))) ||
      (!(al_equal(al_str(xaAirVParamType(p)), "i64"))))) {
      return sym("fail");
    } else {
      const w = xaBeLeafRwIv8Ins(ref, an, xaBeLeafRwRefsTo(ref, bn), j, null);
      if (al_eq(w, sym("fail"))) {
        return sym("fail");
      } else {
        return cons(w, [nth(0n, st), nth(1n, st), cons(cons(bn, j), nth(2n, st)), nth(3n, st)]);
      }
    }
  } else {
    const bn = head(d);
    const ins = tail(d);
    const yc = xaBeLeafRwIv8Step(ins);
    const v = (al_truthy(yc) ? xaBeLeafRwAv(an, bn, [sym("var"), head(yc)]) : sym("bot"));
    if ((al_eq(v, sym("bot")) ||
      ((xaBeLeafIvLo(v) + tail(yc)) < xaBeLeafIvSmin()) ||
      ((xaBeLeafIvHi(v) + tail(yc)) > xaBeLeafIvSmax()))) {
      return sym("fail");
    } else {
      return cons([head(yc)], [nth(0n, st), cons(cons(bn, ins), nth(1n, st)), nth(2n, st), nth(3n, st)]);
    }
  }
}

/** Incoming arguments at position j over the references rs `(pbn slot args)`: member names to visit, or 'fail. */
export function xaBeLeafRwIv8Ins(ref: unknown, an: unknown, rs: unknown, j: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    const a = nth(j, nth(2n, head(rs)));
    const y = xaBeLeafRwVname(a);
    const xs = (al_truthy(y) ? xaBeLeafRwShlSrc(ref, y) : null);
    if (al_truthy(xaBeLeafRwImm8P(a))) {
      return xaBeLeafRwIv8Ins(ref, an, tail(rs), j, acc);
    } else if ((al_truthy(xs) &&
      (tail(xs) === 3n) &&
      al_truthy(xaBeLeafRwSrcInP(an, nth(0n, head(rs)), head(xs), (0n - xaBeLeafIvPow2(60n)), (xaBeLeafIvPow2(60n) - 1n))))) {
      return xaBeLeafRwIv8Ins(ref, an, tail(rs), j, acc);
    } else if ((al_truthy(y) && (!al_truthy(xs)))) {
      return xaBeLeafRwIv8Ins(ref, an, tail(rs), j, cons(y, acc));
    } else {
      return sym("fail");
    }
  }
}

/** Read obligations of member n over its sites ss: `(new-work . st)` or 'fail. */
export function xaBeLeafRwIv8Uses(ref: unknown, n: unknown, ss: unknown, work: unknown, st: unknown): unknown {
  if ((ss === null)) {
    return cons(work, st);
  } else {
    const s = head(ss);
    const ins = nth(2n, s);
    const op = (al_eq(nth(1n, s), sym("inst")) ? xaBeLeafRwOp(ins) : "");
    if ((al_equal(op, "l.sar") &&
      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(ins, 0n), n)) &&
      al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ins, 1n), 3n)) &&
      (xaListLen(xaAirInstArgs(ins)) === 2n) &&
      al_equal(xaBeLeafRwDty(ins), "i64"))) {
      return xaBeLeafRwIv8Uses(ref, n, tail(ss), work, [nth(0n, st), nth(1n, st), nth(2n, st), cons(xaBeLeafRwD0(ins), nth(3n, st))]);
    } else if ((al_equal(op, "l.add") &&
      al_truthy(xaBeLeafRwIv8Step(ins)) &&
      al_equal(head(xaBeLeafRwIv8Step(ins)), n) &&
      (xaBeLeafRwCountOps(xaAirInstArgs(ins), n, 0n) === 1n))) {
      return xaBeLeafRwIv8Uses(ref, n, tail(ss), cons(xaBeLeafRwD0(ins), work), st);
    } else if ((al_equal(op, "l.sub") &&
      al_truthy(xaBeLeafRwIv8Step(ins)) &&
      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(ins, 0n), n)))) {
      return xaBeLeafRwIv8Uses(ref, n, tail(ss), cons(xaBeLeafRwD0(ins), work), st);
    } else if ((al_eq(nth(1n, s), sym("term")) &&
      (xaBeLeafRwCountOps(xaAirTermArgs(ins), n, 0n) === xaBeLeafRwCountRefArgs(xaBeLeafIvTermRefs(ins), n, 0n)))) {
      return xaBeLeafRwIv8Uses(ref, n, tail(ss), xaBeLeafRwIv8Targets(ref, xaBeLeafIvTermRefs(ins), n, work), st);
    } else {
      return sym("fail");
    }
  }
}

/** Parameter names receiving n through the block references rs. */
export function xaBeLeafRwIv8Targets(ref: unknown, rs: unknown, n: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    return xaBeLeafRwIv8Targets(ref, tail(rs), n, xaBeLeafRwIv8TgtPs(nth(2n, head(rs)), xaBeLeafRbParams(xaBeLeafRwBlk(ref, nth(1n, head(rs)))), n, acc));
  }
}

export function xaBeLeafRwIv8TgtPs(as: unknown, ps: unknown, n: unknown, acc: unknown): unknown {
  if (((as === null) || (ps === null))) {
    return acc;
  } else if (al_truthy(xaBeLeafRwVarP(head(as), n))) {
    return xaBeLeafRwIv8TgtPs(tail(as), tail(ps), n, cons(head(head(ps)), acc));
  } else {
    return xaBeLeafRwIv8TgtPs(tail(as), tail(ps), n, acc);
  }
}

/** Descaled incoming argument: `(i k/8)` for `(i k)`, x for a word `(l.shl x (i 3))`, else unchanged. */
export function xaBeLeafRwIv8Arg(ref: unknown, a: unknown): unknown {
  const xs = (al_truthy(xaBeLeafRwVname(a)) ? xaBeLeafRwShlSrc(ref, xaBeLeafRwVname(a)) : null);
  if (al_truthy(xaBeLeafRwImm8P(a))) {
    return [sym("imm-i"), al_div(xaBeLeafRwImmS(a), 8n)];
  } else if ((al_truthy(xs) && (tail(xs) === 3n))) {
    return [sym("var"), head(xs)];
  } else {
    return a;
  }
}

export function xaBeLeafRwIv8Nth(ref: unknown, xs: unknown, j: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((j === 0n)) {
    return xaRevPrepend(acc, cons(xaBeLeafRwIv8Arg(ref, head(xs)), tail(xs)));
  } else {
    return xaBeLeafRwIv8Nth(ref, tail(xs), al_wrap((j - 1n)), cons(head(xs), acc));
  }
}

export function xaBeLeafRwIv8Ops(ref: unknown, os: unknown, bn: unknown, j: unknown, acc: unknown): unknown {
  if ((os === null)) {
    return reverse(acc);
  } else if ((pairp(head(os)) && al_eq(head(head(os)), sym("blk-ref")) && al_equal(nth(1n, head(os)), bn))) {
    return xaBeLeafRwIv8Ops(ref, tail(os), bn, j, cons([sym("blk-ref"), bn, xaBeLeafRwIv8Nth(ref, nth(2n, head(os)), j, null)], acc));
  } else if ((pairp(head(os)) &&
    al_eq(head(head(os)), sym("sw-arm")) &&
    pairp(nth(2n, head(os))) &&
    al_equal(nth(1n, nth(2n, head(os))), bn))) {
    return xaBeLeafRwIv8Ops(ref, tail(os), bn, j, cons(
      [
        sym("sw-arm"),
        nth(1n, head(os)),
        [sym("blk-ref"), bn, xaBeLeafRwIv8Nth(ref, nth(2n, nth(2n, head(os))), j, null)]
      ],
      acc
    ));
  } else {
    return xaBeLeafRwIv8Ops(ref, tail(os), bn, j, cons(head(os), acc));
  }
}

/** Descale argument j of every reference to member parameter block bn (over its predecessors pns). */
export function xaBeLeafRwIv8Edges(ref: unknown, pns: unknown, bn: unknown, j: unknown): unknown {
  if ((pns === null)) {
    return ref;
  } else {
    const tm = xaBeLeafRbTerm(xaBeLeafRwBlk(ref, head(pns)));
    return xaBeLeafRwIv8Edges(xaBeLeafRwSetTerm(
      ref,
      head(pns),
      xaAirMkTerm(
        xaAirTermOp(tm),
        xaBeLeafRwIv8Ops(ref, xaAirTermArgs(tm), bn, j, null),
        xaAirTermSrc(tm),
        xaAirTermAttrs(tm)
      )
    ), tail(pns), bn, j);
  }
}

export function xaBeLeafRwIv8Params(ref: unknown, ps: unknown): unknown {
  if ((ps === null)) {
    return ref;
  } else {
    const bn = head(head(ps));
    const pr = (ref.get("preds") ?? null);
    const pns = (pr.has(bn) ? mapKeys((pr.get(bn) ?? null)) : null);
    return xaBeLeafRwIv8Params(xaBeLeafRwIv8Edges(ref, pns, bn, tail(head(ps))), tail(ps));
  }
}

export function xaBeLeafRwIv8Adds(ref: unknown, as: unknown): unknown {
  if ((as === null)) {
    return ref;
  } else {
    const bn = head(head(as));
    const ins = tail(head(as));
    const nas = xaBeLeafRwIv8OpsImm(xaAirInstArgs(ins), null);
    return xaBeLeafRwIv8Adds(xaBeLeafRwReplInst(
      ref,
      bn,
      ins,
      xaAirMkInst(xaAirInstDsts(ins), xaAirInstOp(ins), nas, null, xaAirInstSrc(ins), null)
    ), tail(as));
  }
}

export function xaBeLeafRwIv8OpsImm(os: unknown, acc: unknown): unknown {
  if ((os === null)) {
    return reverse(acc);
  } else if (al_truthy(xaBeLeafRwImm8P(head(os)))) {
    return xaBeLeafRwIv8OpsImm(tail(os), cons([sym("imm-i"), al_div(xaBeLeafRwImmS(head(os)), 8n)], acc));
  } else {
    return xaBeLeafRwIv8OpsImm(tail(os), cons(head(os), acc));
  }
}

export function xaBeLeafRwIv8Cons(ref: unknown, cs: unknown): unknown {
  if ((cs === null)) {
    return ref;
  } else {
    const ins = xaBeLeafRwDinst(ref, head(cs));
    const m = xaBeLeafRwArg(ins, 0n);
    return xaBeLeafRwIv8Cons(xaBeLeafRwDelDef(xaBeLeafRwSubst(ref, head(cs), m), head(cs), sym("r13")), tail(cs));
  }
}

/**
 * (R13) Descale a scaled `i64` induction network seeded at block parameter q: every member m is a multiple of 8 whose
 * only non-member reads are `(l.sar m (i 3))`. Each member is replaced by `sar(m, 3)` in place: parameters keep their
 * names, entering immediates k become k/8, entering `(l.shl x (i 3))` words become x, steps `m +/- c` become `m +/- c/8`
 * (exact because the old step is proven free of signed overflow), and every `(l.sar m (i 3))` read takes m directly.
 */
export function xaBeLeafRwR13(ref: unknown, q: unknown): unknown {
  const ra = xaBeLeafRwAn(ref);
  const ref1 = head(ra);
  const an = tail(ra);
  const st = (
    al_eq(an, sym("fail"))
      ? sym("fail")
      : xaBeLeafRwIv8Close(ref1, an, [q], [new Map(), null, null, null], 64n)
  );
  if ((al_eq(st, sym("fail")) || (nth(3n, st) === null) || (nth(2n, st) === null))) {
    return sym("fail");
  } else {
    const r1 = xaBeLeafRwIv8Params(ref1, nth(2n, st));
    const r2 = xaBeLeafRwIv8Adds(r1, nth(1n, st));
    const r3 = xaBeLeafRwIv8Cons(r2, nth(3n, st));
    return xaBeLeafRwDirty(xaBeLeafRwLog(r3, [sym("r13"), q]));
  }
}

/**
 * Closure state `(seen members words)` of R14 from the worklist: member parameters are non-entry `val` block
 * parameters connected through block edges (a member's incoming member arguments and the parameters its edges reach);
 * every read of a member is a single-operand `(l.val.bits m)` word (collected as `(bn . ins)`) or an edge argument into
 * a member; every incoming argument is a variable of type `val`. Anything else fails ('fail).
 */
export function xaBeLeafRwR14Close(ref: unknown, work: unknown, st: unknown, fuel: unknown): unknown {
  if ((work === null)) {
    return st;
  } else if ((fuel <= 0n)) {
    return sym("fail");
  } else if ((nth(0n, st)).has(head(work))) {
    return xaBeLeafRwR14Close(ref, tail(work), st, fuel);
  } else {
    const n = head(work);
    const d = xaBeLeafRwDef(ref, n);
    const bn = ((pairp(d) && al_eq(tail(d), sym("param"))) ? head(d) : null);
    const j = (al_truthy(bn) ? xaBeLeafRwPidx(xaBeLeafRbParams(xaBeLeafRwBlk(ref, bn)), n, 0n) : null);
    if (((j === null) ||
      al_equal(bn, head((ref.get("order") ?? null))) ||
      (!(al_equal(xaBeLeafRwTy(ref, n), "val"))))) {
      return sym("fail");
    } else {
      const ins = xaBeLeafRwR14Ins(ref, xaBeLeafRwRefsTo(ref, bn), j, null);
      const us = (
        al_eq(ins, sym("fail"))
          ? sym("fail")
          : xaBeLeafRwR14Uses(ref, n, xaBeLeafRwSites(ref, n), null, nth(2n, st))
      );
      if (al_eq(us, sym("fail"))) {
        return sym("fail");
      } else {
        return xaBeLeafRwR14Close(ref, xaAppendFast(ins, xaAppendFast(head(us), tail(work))), [mapPut(nth(0n, st), n, cons(bn, j)), cons(n, nth(1n, st)), tail(us)], al_wrap((fuel - 1n)));
      }
    }
  }
}

/**
 * Incoming arguments at position j: the `val` parameters of non-entry blocks among them (to visit), or 'fail when an
 * argument is not a `val` variable.
 */
export function xaBeLeafRwR14Ins(ref: unknown, rs: unknown, j: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    const a = nth(j, nth(2n, head(rs)));
    const y = xaBeLeafRwVname(a);
    const d = (al_truthy(y) ? xaBeLeafRwDef(ref, y) : null);
    if (((y === null) || (!(al_equal(xaBeLeafRwTy(ref, y), "val"))))) {
      return sym("fail");
    } else if ((pairp(d) &&
      al_eq(tail(d), sym("param")) &&
      (!(al_equal(head(d), head((ref.get("order") ?? null))))))) {
      return xaBeLeafRwR14Ins(ref, tail(rs), j, cons(y, acc));
    } else {
      return xaBeLeafRwR14Ins(ref, tail(rs), j, acc);
    }
  }
}

/** Reads of member n over its sites ss: `(params-to-visit . words)` or 'fail. */
export function xaBeLeafRwR14Uses(ref: unknown, n: unknown, ss: unknown, work: unknown, ws: unknown): unknown {
  if ((ss === null)) {
    return cons(work, ws);
  } else {
    const s = head(ss);
    const ins = nth(2n, s);
    if ((al_eq(nth(1n, s), sym("inst")) &&
      al_equal(xaBeLeafRwOp(ins), "l.val.bits") &&
      (xaListLen(xaAirInstArgs(ins)) === 1n) &&
      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(ins, 0n), n)) &&
      al_equal(xaBeLeafRwDty(ins), "i64") &&
      (!(al_truthy(xaBeLeafRwR14CmpReadP(xaBeLeafRwSites(ref, xaBeLeafRwD0(ins)))))))) {
      return xaBeLeafRwR14Uses(ref, n, tail(ss), work, cons(cons(nth(0n, s), ins), ws));
    } else if ((al_eq(nth(1n, s), sym("term")) &&
      (!(al_equal(al_str(xaAirTermOp(ins)), "switch"))) &&
      (xaBeLeafRwCountOps(xaAirTermArgs(ins), n, 0n) === xaBeLeafRwCountRefArgs(xaBeLeafIvTermRefs(ins), n, 0n)))) {
      return xaBeLeafRwR14Uses(ref, n, tail(ss), xaBeLeafRwIv8Targets(ref, xaBeLeafIvTermRefs(ins), n, work), ws);
    } else {
      return sym("fail");
    }
  }
}

/**
 * True when some read in ss is a compare: a carrier whose word is compared is a loop counter or bound, which the
 * interval analysis models as a counted-loop closed form over the tagged word, so R14 leaves it tagged.
 */
export function xaBeLeafRwR14CmpReadP(ss: unknown): unknown {
  if ((ss === null)) {
    return null;
  } else if ((al_eq(nth(1n, head(ss)), sym("inst")) &&
    al_truthy(xaBeLeafIvCmpOpP(xaBeLeafRwOp(nth(2n, head(ss))))))) {
    return true;
  } else {
    return xaBeLeafRwR14CmpReadP(tail(ss));
  }
}

/**
 * Replace argument j of the block reference into bn at slot (the `xa-be-leaf-iv-term-refs` numbering: 0 jump, 1/2 br,
 * 3.. switch targets over arms and default) of block pbn's terminator by operand o; 'fail unless exactly one reference
 * sits at that slot, targets bn and has an argument j.
 */
export function xaBeLeafRwR14SetArg(ref: unknown, pbn: unknown, bn: unknown, slot: unknown, j: unknown, o: unknown): unknown {
  const tm = xaBeLeafRbTerm(xaBeLeafRwBlk(ref, pbn));
  const op = al_str(xaAirTermOp(tm));
  const ta = xaAirTermArgs(tm);
  const r = (al_equal(op, "jump") ? xaBeLeafRwR14Args(ta, 0n, bn, slot, j, o, null, 0n) : (((al_equal(op, "br") || al_equal(op, "switch")) && pairp(ta)) ? (() => {
    const rr = xaBeLeafRwR14Args(tail(ta), (al_equal(op, "br") ? 1n : 3n), bn, slot, j, o, null, 0n);
    return cons(cons(head(ta), head(rr)), tail(rr));
  })() : cons(null, 0n)));
  if ((!(tail(r) === 1n))) {
    return sym("fail");
  } else {
    return xaBeLeafRwSetTerm(
      ref,
      pbn,
      xaAirMkTerm(xaAirTermOp(tm), head(r), xaAirTermSrc(tm), xaAirTermAttrs(tm))
    );
  }
}

/**
 * Walk terminator operands as from slot k like `xa-be-leaf-iv-brefs` (a bare `blk-ref` or a `sw-arm` around one takes a
 * slot): `(operands . hits)` with the reference at slot rewritten when it targets bn and has an argument j.
 */
export function xaBeLeafRwR14Args(as: unknown, k: unknown, bn: unknown, slot: unknown, j: unknown, o: unknown, acc: unknown, hit: unknown): unknown {
  if ((as === null)) {
    return cons(reverse(acc), hit);
  } else if ((pairp(head(as)) && al_eq(head(head(as)), sym("blk-ref")))) {
    const ok = (
      al_bool((k === slot)) &&
      (al_equal(nth(1n, head(as)), bn) && al_bool((j < xaListLen(nth(2n, head(as))))))
    );
    return xaBeLeafRwR14Args(tail(as), al_wrap((k + 1n)), bn, slot, j, o, cons(
      (
        al_truthy(ok)
          ? [sym("blk-ref"), bn, xaBeLeafRwR14Nth(nth(2n, head(as)), j, o, null)]
          : head(as)
      ),
      acc
    ), (al_truthy(ok) ? al_wrap((hit + 1n)) : hit));
  } else if ((pairp(head(as)) &&
    al_eq(head(head(as)), sym("sw-arm")) &&
    pairp(tail(tail(head(as)))) &&
    pairp(nth(2n, head(as))) &&
    al_eq(head(nth(2n, head(as))), sym("blk-ref")))) {
    const br = nth(2n, head(as));
    const ok = (al_bool((k === slot)) && (al_equal(nth(1n, br), bn) && al_bool((j < xaListLen(nth(2n, br))))));
    return xaBeLeafRwR14Args(tail(as), al_wrap((k + 1n)), bn, slot, j, o, cons(
      (
        al_truthy(ok)
          ? [sym("sw-arm"), nth(1n, head(as)), [sym("blk-ref"), bn, xaBeLeafRwR14Nth(nth(2n, br), j, o, null)]]
          : head(as)
      ),
      acc
    ), (al_truthy(ok) ? al_wrap((hit + 1n)) : hit));
  } else {
    return xaBeLeafRwR14Args(tail(as), k, bn, slot, j, o, cons(head(as), acc), hit);
  }
}

export function xaBeLeafRwR14Nth(xs: unknown, j: unknown, o: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((j === 0n)) {
    return xaRevPrepend(acc, cons(o, tail(xs)));
  } else {
    return xaBeLeafRwR14Nth(tail(xs), al_wrap((j - 1n)), o, cons(head(xs), acc));
  }
}

/** Append instructions is to the end of block bn (before its terminator). */
export function xaBeLeafRwAppendInsts(ref: unknown, bn: unknown, is: unknown): unknown {
  const b = xaBeLeafRwBlk(ref, bn);
  return xaBeLeafRwPutBlk(
    ref,
    xaBeLeafRbMk(
      bn,
      xaBeLeafRbParams(b),
      xaAppendFast(xaBeLeafRbInsts(b), is),
      xaBeLeafRbTerm(b),
      xaBeLeafRbAttrs(b)
    )
  );
}

/**
 * Raw entering value of a non-member `val` argument y, computed at the end of predecessor pbn: the immediate n when y
 * is the fixnum constant `(h.const (i n))`, `(l.sar w (i 3))` when y is `(l.fix.word w)` (whose bits are w with the
 * low 3 bits cleared), else `(l.sar (l.val.bits y) (i 3))`. A `(attr tag0 t)` fix.word emits a plain move (its bits are
 * w itself), so it is unwrapped only when the analysis an (of the ref before R14) proves `Z(w)`; otherwise the third
 * form keeps y live, and the final obligations re-check it (`xa-be-leaf-ub-vals-fx-p`). Returns `(ref . operand)`.
 */
export function xaBeLeafRwR14Raw(ref: unknown, an: unknown, pbn: unknown, y: unknown): unknown {
  const fi = xaBeLeafRwDop(ref, y, "l.fix.word");
  const w0 = xaBeLeafRwR14Fixw(ref, y);
  const w = (
    (al_truthy(w0) &&
      ((!(al_truthy(xaBeX64AttrFlagP(xaAirInstAttrs(fi), "tag0")))) ||
        al_truthy(xaBeLeafRwR14ZP(ref, an, y, w0))))
      ? w0
      : null
  );
  const fr = xaBeLeafRwFreshes(ref, [(y + "_r14w"), (y + "_r14r")], null);
  const wn = nth(0n, head(fr));
  const tn = nth(1n, head(fr));
  if (al_truthy(xaBeLeafRwR14Const(ref, y))) {
    return cons(ref, [sym("imm-i"), xaBeLeafRwR14Const(ref, y)]);
  } else if (al_truthy(w)) {
    return cons(
      xaBeLeafRwAppendInsts(tail(fr), pbn, [xaBeLeafRwMk(tn, "i64", "l.sar", [[sym("var"), w], [sym("imm-i"), 3n]])]),
      [sym("var"), tn]
    );
  } else {
    return cons(
      xaBeLeafRwAppendInsts(tail(fr), pbn, [
        xaBeLeafRwMk(wn, "i64", "l.val.bits", [[sym("var"), y]]),
        xaBeLeafRwMk(tn, "i64", "l.sar", [[sym("var"), wn], [sym("imm-i"), 3n]])
      ]),
      [sym("var"), tn]
    );
  }
}

/**
 * The `i64` variable w when y is defined by `(l.fix.word w)` with exactly one operand, else nil (the one matcher of
 * `xa-be-leaf-rw-r14-raw` and `xa-be-leaf-rw-r14-need-rs`).
 */
export function xaBeLeafRwR14Fixw(ref: unknown, y: unknown): unknown {
  const fi = (al_truthy(y) ? xaBeLeafRwDop(ref, y, "l.fix.word") : null);
  const w = (
    (al_truthy(fi) && (xaListLen(xaAirInstArgs(fi)) === 1n))
      ? xaBeLeafRwVname(xaBeLeafRwArg(fi, 0n))
      : null
  );
  if ((al_truthy(w) && al_equal(xaBeLeafRwTy(ref, w), "i64"))) {
    return w;
  } else {
    return null;
  }
}

/**
 * True when `Z(w)` (low 3 bits zero) holds: structurally for `(l.and x (i m))` with m a multiple of 8 or `(l.shl x (i k))`
 * with `3 <= k <= 63`, else when the analysis an proves it at the block defining y (false when an is nil or 'fail).
 */
export function xaBeLeafRwR14ZP(ref: unknown, an: unknown, y: unknown, w: unknown): unknown {
  const d = xaBeLeafRwDef(ref, y);
  return al_or(
    xaBeLeafRwR14ZsP(ref, w),
    () => (
      al_truthy(an)
        ? (
          (!(al_eq(an, sym("fail"))))
            ? (
              pairp(d)
                ? (
                  (!(al_eq(xaBeLeafRwAv(an, head(d), [sym("var"), w]), sym("bot"))))
                    ? xaBeLeafIvZ(xaBeLeafRwAv(an, head(d), [sym("var"), w]))
                    : null
                )
                : null
            )
            : null
        )
        : null
    )
  );
}

/**
 * Structural `Z(w)`: w is an `i64` `(l.and x (i m))` (either operand order) with m's word a multiple of 8, or
 * `(l.shl x (i k))` with `3 <= k <= 63`.
 */
export function xaBeLeafRwR14ZsP(ref: unknown, w: unknown): unknown {
  const ai = xaBeLeafRwDop(ref, w, "l.and");
  const si = xaBeLeafRwShiftSrc(ref, w, "l.shl", 63n);
  return al_or(
    (al_truthy(si) ? al_bool((tail(si) >= 3n)) : null),
    () => (
      al_truthy(ai)
        ? (
          (xaListLen(xaAirInstArgs(ai)) === 2n)
            ? (
              al_equal(xaBeLeafRwDty(ai), "i64")
                ? al_or(xaBeLeafRwR14M8P(xaBeLeafRwArg(ai, 0n)), () => xaBeLeafRwR14M8P(xaBeLeafRwArg(ai, 1n)))
                : null
            )
            : null
        )
        : null
    )
  );
}

export function xaBeLeafRwR14M8P(o: unknown): unknown {
  const v = xaBeLeafRwImmS(o);
  return (al_truthy(v) ? al_bool((al_mod(v, 8n) === 0n)) : null);
}

/**
 * True when some non-member argument entering a member is a `tag0` fix.word whose `Z` is not structural (the
 * analysis is then needed by `xa-be-leaf-rw-r14-raw`).
 */
export function xaBeLeafRwR14NeedAnP(ref: unknown, mem: unknown, ms: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if (al_truthy(xaBeLeafRwR14NeedRs(ref, mem, xaBeLeafRwRefsTo(ref, head((mem.get(head(ms)) ?? null))), tail((mem.get(head(ms)) ?? null))))) {
    return true;
  } else {
    return xaBeLeafRwR14NeedAnP(ref, mem, tail(ms));
  }
}

export function xaBeLeafRwR14NeedRs(ref: unknown, mem: unknown, rs: unknown, j: unknown): unknown {
  if ((rs === null)) {
    return null;
  } else {
    const y = xaBeLeafRwVname(nth(j, nth(2n, head(rs))));
    const w = ((al_truthy(y) && (!mem.has(y))) ? xaBeLeafRwR14Fixw(ref, y) : null);
    return al_or(
      (
        al_truthy(w)
          ? (
            al_truthy(xaBeX64AttrFlagP(xaAirInstAttrs(xaBeLeafRwDop(ref, y, "l.fix.word")), "tag0"))
              ? al_bool((!(al_truthy(xaBeLeafRwR14ZsP(ref, w)))))
              : null
          )
          : null
      ),
      () => xaBeLeafRwR14NeedRs(ref, mem, tail(rs), j)
    );
  }
}

/** The fixnum n of y when y is `(h.const (i n))` with n in the signed 61-bit range (its word is `n << 3`), else nil. */
export function xaBeLeafRwR14Const(ref: unknown, y: unknown): unknown {
  const i = xaBeLeafRwDop(ref, y, "h.const");
  const a = (al_truthy(i) ? xaBeLeafRwArg(i, 0n) : null);
  if ((pairp(a) && al_eq(head(a), sym("imm-i")) && al_truthy(xaBeLeafIvFixP(nth(1n, a))))) {
    return nth(1n, a);
  } else {
    return null;
  }
}

/**
 * Rewrite every non-member argument of every reference into member parameter (bn . j) to its raw entering value,
 * deleting an argument definition (such as its `l.fix.word`) that is pure and left unread.
 */
export function xaBeLeafRwR14Edges(ref: unknown, an: unknown, mem: unknown, ms: unknown): unknown {
  if ((ms === null)) {
    return ref;
  } else {
    const bj = (mem.get(head(ms)) ?? null);
    const r1 = xaBeLeafRwR14Refs(ref, an, mem, head(bj), xaBeLeafRwRefsTo(ref, head(bj)), tail(bj));
    if (al_eq(r1, sym("fail"))) {
      return sym("fail");
    } else {
      return xaBeLeafRwR14Edges(r1, an, mem, tail(ms));
    }
  }
}

/** Rewrite the references rs `(pbn slot args)` into member parameter (bn . j); 'fail when one cannot be matched. */
export function xaBeLeafRwR14Refs(ref: unknown, an: unknown, mem: unknown, bn: unknown, rs: unknown, j: unknown): unknown {
  if ((rs === null)) {
    return ref;
  } else {
    const r = head(rs);
    const y = xaBeLeafRwVname(nth(j, nth(2n, r)));
    if (mem.has(y)) {
      return xaBeLeafRwR14Refs(ref, an, mem, bn, tail(rs), j);
    } else {
      const rr = xaBeLeafRwR14Raw(ref, an, nth(0n, r), y);
      const r1 = xaBeLeafRwR14SetArg(head(rr), nth(0n, r), bn, nth(1n, r), j, tail(rr));
      const yi = (al_eq(r1, sym("fail")) ? null : xaBeLeafRwDinst(r1, y));
      if (al_eq(r1, sym("fail"))) {
        return sym("fail");
      } else {
        return xaBeLeafRwR14Refs((
          (al_truthy(yi) && (xaBeLeafRwNuses(r1, y) === 0n) && al_truthy(xaBeLeafRwPureP(yi)))
            ? xaBeLeafRwDelDef(r1, y, sym("r14"))
            : r1
        ), an, mem, bn, tail(rs), j);
      }
    }
  }
}

/**
 * (R14) Raw loop-carried fixnum carriers: a closed network of non-entry `val` block parameters (seeded at q) whose
 * only reads are `(l.val.bits m)` words and edges into the network becomes `i64` parameters holding `w >> 3` (w the
 * fixnum word). Every word becomes `(l.shl m (i 3))`; every entering non-member argument becomes `(l.sar w (i 3))` of
 * its fix.word operand or of its `l.val.bits`. Exact: a fixnum word has its low 3 bits zero (every `val` left in the
 * clone is re-checked `Z` by the final obligations), so `shl (sar w 3) 3` is the word itself.
 */
export function xaBeLeafRwR14(ref: unknown, q: unknown): unknown {
  const st = xaBeLeafRwR14Close(ref, [q], [new Map(), null, null], 64n);
  if ((al_eq(st, sym("fail")) ||
    (nth(1n, st) === null) ||
    (!(al_truthy(xaBeLeafRwR14ClosedP(ref, nth(1n, st), nth(1n, st))))) ||
    (!(al_truthy(xaBeLeafRwR14LoopP(ref, nth(0n, st), nth(1n, st))))) ||
    (!(al_truthy(xaBeLeafRwR14MaskedP(ref, nth(0n, st), nth(1n, st))))))) {
    return sym("fail");
  } else {
    const ra = (al_truthy(xaBeLeafRwR14NeedAnP(ref, nth(0n, st), nth(1n, st))) ? xaBeLeafRwAn(ref) : null);
    const ref1 = (al_truthy(ra) ? head(ra) : ref);
    const an = (al_truthy(ra) ? tail(ra) : null);
    const r1 = xaBeLeafRwR14Edges(ref1, an, nth(0n, st), nth(1n, st));
    const r2 = (al_eq(r1, sym("fail")) ? sym("fail") : xaBeLeafRwPtrWords(r1, nth(2n, st)));
    const r3 = (al_eq(r2, sym("fail")) ? sym("fail") : xaBeLeafRwRetypeAll(r2, nth(1n, st), "i64"));
    if ((al_eq(r3, sym("fail")) || (!(al_truthy(xaBeLeafRwClosureEmptyP(r3, nth(1n, st))))))) {
      return sym("fail");
    } else {
      return xaBeLeafRwDirty(xaBeLeafRwLog(r3, [sym("r14"), q]));
    }
  }
}

/**
 * True when some member of ms is a parameter of a block on a CFG cycle (a loop-carried value; straight-line joins keep
 * their tagged carriers, where the raw form only adds rescaling).
 */
export function xaBeLeafRwR14LoopP(ref: unknown, mem: unknown, ms: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if (al_truthy(xaBeLeafUbCyclicP(ref, head((mem.get(head(ms)) ?? null))))) {
    return true;
  } else {
    return xaBeLeafRwR14LoopP(ref, mem, tail(ms));
  }
}

/**
 * Profitability filter of R14: every non-member value entering a member from a predecessor on a CFG cycle is
 * `(l.fix.word (l.and x (i m)))` with `m >= 0` (a masked value) or `(l.fix.word (l.shl x (i 3)))` (a re-tagged raw value),
 * whose raw forms need no wrap normalization (an unmasked loop-carried sum keeps a `shl 3` / `sar 3` pair per iteration
 * in raw form, so it stays tagged).
 */
export function xaBeLeafRwR14MaskedP(ref: unknown, mem: unknown, ms: unknown): unknown {
  if ((ms === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwR14MaskedRs(ref, mem, xaBeLeafRwRefsTo(ref, head((mem.get(head(ms)) ?? null))), tail((mem.get(head(ms)) ?? null))))) {
    return xaBeLeafRwR14MaskedP(ref, mem, tail(ms));
  } else {
    return null;
  }
}

export function xaBeLeafRwR14MaskedRs(ref: unknown, mem: unknown, rs: unknown, j: unknown): unknown {
  if ((rs === null)) {
    return true;
  } else {
    const y = xaBeLeafRwVname(nth(j, nth(2n, head(rs))));
    const fi = (al_truthy(y) ? xaBeLeafRwDop(ref, y, "l.fix.word") : null);
    const wn = (al_truthy(fi) ? xaBeLeafRwVname(xaBeLeafRwArg(fi, 0n)) : null);
    const ai = (al_truthy(wn) ? xaBeLeafRwDop(ref, wn, "l.and") : null);
    const ok = (
      mem.has(y)
        ? true
        : (
          (!(al_truthy(xaBeLeafUbCyclicP(ref, nth(0n, head(rs))))))
            ? true
            : al_or(
              (
                al_truthy(ai)
                  ? al_or(
                    xaBeLeafRwR12Mask(xaBeLeafRwArg(ai, 1n), 0n),
                    () => xaBeLeafRwR12Mask(xaBeLeafRwArg(ai, 0n), 0n)
                  )
                  : null
              ),
              () => (
                al_truthy(wn)
                  ? (
                    al_truthy(xaBeLeafRwShlSrc(ref, wn))
                      ? al_bool((tail(xaBeLeafRwShlSrc(ref, wn)) === 3n))
                      : null
                  )
                  : null
              )
            )
        )
    );
    return (al_truthy(ok) ? xaBeLeafRwR14MaskedRs(ref, mem, tail(rs), j) : null);
  }
}

/** True when every edge read of each member of ms passes it only into members of pset. */
export function xaBeLeafRwR14ClosedP(ref: unknown, ms: unknown, pset: unknown): unknown {
  if ((ms === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwR14EdgesInP(ref, head(ms), xaBeLeafRwSites(ref, head(ms)), pset))) {
    return xaBeLeafRwR14ClosedP(ref, tail(ms), pset);
  } else {
    return null;
  }
}

export function xaBeLeafRwR14EdgesInP(ref: unknown, n: unknown, ss: unknown, pset: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if (al_eq(nth(1n, head(ss)), sym("inst"))) {
    return xaBeLeafRwR14EdgesInP(ref, n, tail(ss), pset);
  } else if (al_truthy(xaBeLeafRwEdgeSiteP(ref, head(ss), n, pset))) {
    return xaBeLeafRwR14EdgesInP(ref, n, tail(ss), pset);
  } else {
    return null;
  }
}

