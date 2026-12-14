// [Alien pure view (ts) | 205 fns, 0 structs | 0 effectful]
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
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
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

/**
 * Normalized relation (rel . t-on-true) of a header comparison `cop` read as `A rel B` with A its first operand, or
 * its second when `swapped` (`(l.lt B A)` is `not (A <= B)`); nil for any other opcode.
 */
export function xaAirOptLvURel(cop: unknown, swapped: unknown): unknown {
  if (al_equal(cop, "l.lt")) {
    if (al_truthy(swapped)) {
      return cons(sym("le"), null);
    } else {
      return cons(sym("lt"), true);
    }
  } else if (al_equal(cop, "l.le")) {
    if (al_truthy(swapped)) {
      return cons(sym("lt"), null);
    } else {
      return cons(sym("le"), true);
    }
  } else if (al_equal(cop, "l.gt")) {
    if (al_truthy(swapped)) {
      return cons(sym("lt"), true);
    } else {
      return cons(sym("le"), null);
    }
  } else if (al_equal(cop, "l.ge")) {
    if (al_truthy(swapped)) {
      return cons(sym("le"), true);
    } else {
      return cons(sym("lt"), null);
    }
  } else {
    return null;
  }
}

/** IV side of a guard operand. */
export function xaAirOptLvUXside(a: unknown, h: unknown, fx: unknown): unknown {
  const op = xaAirOptLoopDefOp(a, fx);
  const aa = (al_equal(op, "l.add") ? xaAirOptLoopDefArgs(a, fx) : null);
  const c0 = ((xaListLen(aa) === 2n) ? xaAirOptLoopImm(nth(1n, aa)) : null);
  const c1 = ((xaListLen(aa) === 2n) ? xaAirOptLoopImm(nth(0n, aa)) : null);
  const xc = (numberp(c0) ? cons(nth(0n, aa), c0) : (numberp(c1) ? cons(nth(1n, aa), c1) : cons(a, 0n)));
  const x = head(xc);
  const hps = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), h));
  const xop = xaAirOptLoopDefOp(x, fx);
  const pv = ((!al_truthy(xaAirOptLicmVarP(x))) ? null : (al_equal(xop, "l.val.bits") ? head(xaAirOptLoopDefArgs(x, fx)) : x));
  const k = (al_truthy(xaAirOptLicmVarP(pv)) ? xaAirOptLoopParamIdx(hps, nth(1n, pv), 0n) : -1n);
  const pty = ((k < 0n) ? null : nth(1n, nth(k, hps)));
  const tagged = (
    al_equal(pty, "val")
      ? (al_equal(xop, "l.val.bits") ? xaAirOptLicmTagP(nth(2n, nth(k, hps)), "fix") : null)
      : null
  );
  const c = tail(xc);
  if (((k >= 0n) &&
    (c >= 0n) &&
    (c < 1048576n) &&
    (al_truthy(tagged) || (al_equal(pty, "i64") && (!(al_equal(xop, "l.val.bits"))))) &&
    ((!al_truthy(tagged)) || ((c & 7n) === 0n)) &&
    (!(al_truthy(xaAirOptLoopAllLatchesInvP(
      ((al_vec_ref(fx, 6n)).get(h) ?? null),
      xaAirBlkName(al_vec_ref(al_vec_ref(fx, 0n), h)),
      nth(1n, pv),
      k,
      al_vec_ref(fx, 0n)
    )))))) {
    return [k, nth(1n, pv), tagged, c, x];
  } else {
    return null;
  }
}

/**
 * Guard of a two-latch header `h`: #(t-ref e-ref pidx pname tagged c rel l-opnd x-opnd) where the main arm T runs
 * while `X + c REL L` (REL 'lt or 'le) holds and E is the remainder arm, or nil.
 */
export function xaAirOptLvUGuard(h: unknown, fx: unknown): unknown {
  const term = xaAirBlkTerm(al_vec_ref(al_vec_ref(fx, 0n), h));
  const args = ((term === null) ? null : xaAirTermArgs(term));
  const ok = (
    (!(term === null))
      ? (
        al_equal(xaAirOptLicmOpstr(xaAirTermOp(term)), "br")
          ? (
            (xaListLen(args) === 3n)
              ? (
                al_truthy(xaAirOptLicmVarP(nth(0n, args)))
                  ? (
                    al_truthy(xaAirOptLoopRefP(nth(1n, args)))
                      ? (
                        al_truthy(xaAirOptLoopRefP(nth(2n, args)))
                          ? al_equal(xaAirOptLoopDblk(nth(1n, nth(0n, args)), fx), h)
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
  const cop = (al_truthy(ok) ? xaAirOptLoopDefOp(nth(0n, args), fx) : null);
  const ca = (al_truthy(ok) ? xaAirOptLoopDefArgs(nth(0n, args), fx) : null);
  const s0 = ((xaListLen(ca) === 2n) ? xaAirOptLvUXside(nth(0n, ca), h, fx) : null);
  const s1 = (((s0 === null) && (xaListLen(ca) === 2n)) ? xaAirOptLvUXside(nth(1n, ca), h, fx) : null);
  const rl = ((!(s0 === null)) ? xaAirOptLvURel(cop, null) : ((!(s1 === null)) ? xaAirOptLvURel(cop, true) : null));
  const xs = ((s0 === null) ? s1 : s0);
  if ((rl === null)) {
    return null;
  } else {
    return [
      nth((al_truthy(tail(rl)) ? 1n : 2n), args),
      nth((al_truthy(tail(rl)) ? 2n : 1n), args),
      nth(0n, xs),
      nth(1n, xs),
      nth(2n, xs),
      nth(3n, xs),
      head(rl),
      ((s0 === null) ? nth(0n, ca) : nth(1n, ca)),
      nth(4n, xs)
    ];
  }
}

/** True when no block of `bids` other than `h` lies in the block-id map `other`. */
export function xaAirOptLvUDisjP(bids: unknown, h: bigint, other: unknown): unknown {
  if ((bids === null)) {
    return true;
  } else if (((!(head(bids) === h)) && other.has(head(bids)))) {
    return null;
  } else {
    return xaAirOptLvUDisjP(tail(bids), h, other);
  }
}

/** Virtual canonical loop #(h body bids latch pre hname la pa) of the main arm of two-latch header `h` with guard. */
export function xaAirOptLvURec(h: unknown, g: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const predsM = al_vec_ref(fx, 3n);
  const latches = ((al_vec_ref(fx, 6n)).get(h) ?? null);
  const ti = ((al_vec_ref(fx, 1n)).get(nth(1n, al_vec_ref(g, 0n))) ?? null);
  const ei = ((al_vec_ref(fx, 1n)).get(nth(1n, al_vec_ref(g, 1n))) ?? null);
  const two = (
    pairp(latches) &&
    (
      pairp(tail(latches)) &&
      (al_bool((tail(tail(latches)) === null)) && (numberp(ti) && numberp(ei)))
    )
  );
  const b1 = (
    al_truthy(two)
      ? xaAirOptLicmBodyWl([head(latches)], mapPut(new Map(), h, true), predsM, al_vec_ref(fx, 7n))
      : null
  );
  const b2 = (
    al_truthy(two)
      ? xaAirOptLicmBodyWl([nth(1n, latches)], mapPut(new Map(), h, true), predsM, al_vec_ref(fx, 7n))
      : null
  );
  const m1 = (
    al_truthy(two)
      ? (
        al_bool(b1.has(ti)) &&
        (al_bool((!b1.has(ei))) && (al_bool(b2.has(ei)) && al_bool((!b2.has(ti)))))
      )
      : null
  );
  const m2 = (
    al_truthy(two)
      ? (
        al_bool(b2.has(ti)) &&
        (al_bool((!b2.has(ei))) && (al_bool(b1.has(ei)) && al_bool((!b1.has(ti)))))
      )
      : null
  );
  const bm = (al_truthy(m1) ? b1 : (al_truthy(m2) ? b2 : null));
  const bo = (al_truthy(m1) ? b2 : b1);
  const bids = ((bm === null) ? null : xaAirOptLicmBodyOrder(al_vec_ref(fx, 4n), bm, null));
  const outs = (
    (bm === null)
      ? null
      : xaAirOptLicmOutsidePreds(xaAirOptLicmOutsidePreds((predsM.get(h) ?? null), bm, null), bo, null)
  );
  const pre = ((bm === null) ? null : ((h === 0n) ? ((outs === null) ? sym("entry") : null) : ((pairp(outs) && (tail(outs) === null)) ? head(outs) : null)));
  const lat = (al_truthy(m1) ? head(latches) : nth(1n, latches));
  const hname = xaAirBlkName(al_vec_ref(blocks, h));
  if (((pre === null) ||
    (xaListLen(bids) > 96n) ||
    (!(al_truthy(xaAirOptLvUDisjP(bids, h, bo)))) ||
    (!(al_equal((predsM.get(ti) ?? null), [h]))) ||
    al_truthy(xaAirOptLoopNestedP(bids, h, al_vec_ref(fx, 6n))))) {
    return null;
  } else if (al_eq(pre, sym("entry"))) {
    return sym("entry");
  } else {
    const la = xaAirOptLoopEdgeArgs(al_vec_ref(blocks, lat), hname);
    const pa = xaAirOptLoopEdgeArgs(al_vec_ref(blocks, pre), hname);
    if ((al_eq(la, sym("no")) || al_eq(pa, sym("no")))) {
      return null;
    } else {
      return [h, bm, bids, lat, pre, hname, la, pa];
    }
  }
}

/** IV record #(pidx pname pval x l step t-ref e-ref 'add nil nil nil k span) of a two-latch main arm, whose latch. */
export function xaAirOptLvUIv(lp: unknown, g: unknown, fx: unknown): unknown {
  const pidx = al_vec_ref(g, 2n);
  const pval = al_vec_ref(g, 4n);
  const d = xaAirOptLoopPlainStep(nth(pidx, al_vec_ref(lp, 6n)), al_vec_ref(g, 3n), pval, fx);
  const c = al_vec_ref(g, 5n);
  const kg = (al_eq(al_vec_ref(g, 6n), sym("lt")) ? al_wrap((c + (al_truthy(pval) ? 8n : 1n))) : c);
  const k = ((numberp(d) && (d > kg)) ? d : kg);
  if (numberp(d)) {
    return [
      pidx,
      al_vec_ref(g, 3n),
      pval,
      al_vec_ref(g, 8n),
      al_vec_ref(g, 7n),
      d,
      al_vec_ref(g, 0n),
      al_vec_ref(g, 1n),
      sym("add"),
      null,
      null,
      null,
      k,
      0n
    ];
  } else {
    return null;
  }
}

/** Operand `a` resolved through the hot-path block-parameter bindings `pb`. */
export function xaAirOptLvURes(a: unknown, pb: unknown, d: bigint): unknown {
  if ((al_truthy(xaAirOptLicmVarP(a)) && pb.has(nth(1n, a)) && (d < 64n))) {
    return xaAirOptLvURes((pb.get(nth(1n, a)) ?? null), pb, al_wrap((d + 1n)));
  } else {
    return a;
  }
}

/** True when `(l.load (type f64|f32) V (i off))` reads an immutable constant datum (`(h.const (data ...))`) at off >= 0. */
// local
function xaAirOptLvUConstldP(args: unknown, pb: unknown, fx: unknown): unknown {
  return (
    (xaListLen(args) === 3n)
      ? (
        pairp(nth(0n, args))
          ? (
            al_eq(head(nth(0n, args)), sym("imm-type"))
              ? (
                al_truthy((() => {
                  const ty = al_str(nth(1n, nth(0n, args)));
                  return (al_equal(ty, "f64") || al_equal(ty, "f32"));
                })())
                  ? (() => {
                    const v = xaAirOptLvURes(nth(1n, args), pb, 0n);
                    const off = xaAirOptLoopImm(nth(2n, args));
                    const dins = (al_truthy(xaAirOptLicmVarP(v)) ? xaAirOptLoopDef(nth(1n, v), fx) : null);
                    const da = (
                      ((!(dins === null)) && al_equal(xaAirOptLicmOpstr(xaAirInstOp(dins)), "h.const"))
                        ? xaAirInstArgs(dins)
                        : null
                    );
                    return (
                      numberp(off) &&
                      (
                        al_bool((off >= 0n)) &&
                        (
                          pairp(da) &&
                          (al_bool((tail(da) === null)) && (pairp(head(da)) && al_eq(head(head(da)), sym("imm-data"))))
                        )
                      )
                    );
                  })()
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** True when `(l.load (type T) V (i off))` reads an immutable packed-vector/string length word or constant float datum. */
export function xaAirOptLvULenldP(args: unknown, pb: unknown, fx: unknown): unknown {
  return al_or(
    xaAirOptLvUConstldP(args, pb, fx),
    () => (
      (xaListLen(args) === 3n)
        ? (
          pairp(nth(0n, args))
            ? (
              al_eq(head(nth(0n, args)), sym("imm-type"))
                ? (
                  al_equal(al_str(nth(1n, nth(0n, args))), "i64")
                    ? (() => {
                      const v = xaAirOptLvURes(nth(1n, args), pb, 0n);
                      const f = (al_truthy(xaAirOptLicmVarP(v)) ? xaAirOptLicmFactsOf(nth(1n, v), al_vec_ref(fx, 2n)) : null);
                      const off = xaAirOptLoopImm(nth(2n, args));
                      return al_or(
                        (al_equal(off, 3n) ? xaAirOptLicmPvecKindP(f) : null),
                        () => (al_equal(off, 6n) ? xaAirOptLoopKindP(f, "string") : null)
                      );
                    })()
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

/** Walk class of a main-arm instruction. */
export function xaAirOptLvUClass(ins: unknown, pb: unknown, fx: unknown): unknown {
  const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  if ((al_eq(xaAirOptLicmOpClass(op), sym("pure")) && (!(al_equal(op, "l.sym.addr"))))) {
    return sym("emit");
  } else if (al_truthy(xaAirOptLvCmpOpP(op))) {
    return sym("emit");
  } else if (al_equal(op, "l.load")) {
    if (al_truthy(xaAirOptLvULenldP(args, pb, fx))) {
      return sym("emit");
    } else {
      return null;
    }
  } else if (al_equal(op, "l.loadx")) {
    return sym("ld");
  } else if (al_equal(op, "l.storex")) {
    if (((xaListLen(args) === 6n) &&
      pairp(nth(0n, args)) &&
      al_eq(head(nth(0n, args)), sym("imm-type")) &&
      al_truthy(xaAirOptLicmStrInP(al_str(nth(1n, nth(0n, args))), ["f64", "i64", "i32", "i16", "i8", "f32"])))) {
      return sym("st");
    } else {
      return null;
    }
  } else if ((al_equal(op, "call.rt") && al_equal(xaAirVCalleeName(args), "rt_w1d_vec_writable"))) {
    return sym("wr");
  } else if (al_truthy(xaAirOptLicmSandboxTcP(op, args))) {
    return sym("sb");
  } else {
    return null;
  }
}

/** Walk state #(env pb items lds sts chks taken n la lar) with field `i` replaced by `v`. */
export function xaAirOptLvUWs(ws: unknown, i: bigint, v: unknown): unknown {
  return [
    ((i === 0n) ? v : al_vec_ref(ws, 0n)),
    ((i === 1n) ? v : al_vec_ref(ws, 1n)),
    ((i === 2n) ? v : al_vec_ref(ws, 2n)),
    ((i === 3n) ? v : al_vec_ref(ws, 3n)),
    ((i === 4n) ? v : al_vec_ref(ws, 4n)),
    ((i === 5n) ? v : al_vec_ref(ws, 5n)),
    ((i === 6n) ? v : al_vec_ref(ws, 6n)),
    ((i === 7n) ? v : al_vec_ref(ws, 7n)),
    ((i === 8n) ? v : al_vec_ref(ws, 8n)),
    ((i === 9n) ? v : al_vec_ref(ws, 9n))
  ];
}

/** Appends main-arm instruction `ins` of class `cls` to the walk state. */
export function xaAirOptLvUInst(ins: unknown, cls: unknown, ws: unknown, fx: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  if ((al_eq(cls, sym("wr")) || al_eq(cls, sym("sb")))) {
    if ((pairp(ds) && (tail(ds) === null))) {
      return xaAirOptLvUWs(ws, 0n, mapPut(al_vec_ref(ws, 0n), nth(0n, head(ds)), [sym("imm-i"), (al_eq(cls, sym("wr")) ? 1n : 0n)]));
    } else {
      return null;
    }
  } else {
    const r = xaAirOptLoopNameVals(ds, fx, al_vec_ref(ws, 0n), al_vec_ref(ws, 6n));
    const si = xaAirOptSubstInst(ins, al_vec_ref(ws, 0n));
    const ni = xaAirMkInst(
      xaAirOptLoopRenDs(xaAirInstDsts(si), head(r), null),
      xaAirInstOp(si),
      xaAirInstArgs(si),
      xaAirInstFacts(si),
      xaAirInstSrc(si),
      xaAirInstAttrs(si)
    );
    const pos = al_vec_ref(ws, 7n);
    return [
      head(r),
      al_vec_ref(ws, 1n),
      cons(cons(cls, ni), al_vec_ref(ws, 2n)),
      (
        (al_eq(cls, sym("ld")) && pairp(ds))
          ? mapPut(al_vec_ref(ws, 3n), nth(0n, head(ds)), cons(pos, ins))
          : al_vec_ref(ws, 3n)
      ),
      (al_eq(cls, sym("st")) ? cons(cons(pos, ins), al_vec_ref(ws, 4n)) : al_vec_ref(ws, 4n)),
      al_vec_ref(ws, 5n),
      tail(r),
      al_wrap((pos + 1n)),
      al_vec_ref(ws, 8n),
      al_vec_ref(ws, 9n)
    ];
  }
}

/** Appends the instructions. */
export function xaAirOptLvUInsts(insts: unknown, i: bigint, n: bigint, ws: unknown, fx: unknown): unknown {
  if ((i >= n)) {
    return ws;
  } else {
    const ins = al_vec_ref(insts, i);
    const cls = xaAirOptLvUClass(ins, al_vec_ref(ws, 1n), fx);
    const w1 = ((cls === null) ? null : xaAirOptLvUInst(ins, cls, ws, fx));
    if ((w1 === null)) {
      return null;
    } else {
      return xaAirOptLvUInsts(insts, al_wrap((i + 1n)), n, w1, fx);
    }
  }
}

/** Byte width of a supported SLP vector element type (`f64`/`i64` = 8, `f32`/`i32` = 4, `i8` = 1), else 0. */
// local
function xaAirOptLvEb(ety: unknown): unknown {
  if ((al_equal(ety, "f64") || al_equal(ety, "i64"))) {
    return 8n;
  } else if ((al_equal(ety, "f32") || al_equal(ety, "i32"))) {
    return 4n;
  } else if (al_equal(ety, "i8")) {
    return 1n;
  } else {
    return 0n;
  }
}

/** 128-bit lane count of a supported SLP vector element type (`f64`/`i64` = 2, `f32`/`i32` = 4, `i8` = 16), else 0. */
// local
function xaAirOptLvVf(ety: unknown): unknown {
  if ((al_equal(ety, "f64") || al_equal(ety, "i64"))) {
    return 2n;
  } else if ((al_equal(ety, "f32") || al_equal(ety, "i32"))) {
    return 4n;
  } else if (al_equal(ety, "i8")) {
    return 16n;
  } else {
    return 0n;
  }
}

/** Map of `pwfc-<name>` proven-writable flag header parameter names of header block `hblk`. */
// local
function xaAirOptLvUPwfMap(hps: unknown, attrs: unknown, m: unknown): unknown {
  if ((hps === null)) {
    return m;
  } else if (al_truthy(xaAirOptLicmTagP(attrs, ("pwfc-" + nth(0n, head(hps)))))) {
    return xaAirOptLvUPwfMap(tail(hps), attrs, mapPut(m, nth(0n, head(hps)), true));
  } else {
    return xaAirOptLvUPwfMap(tail(hps), attrs, m);
  }
}

/**
 * True when block `bid` is a pure check-only PWF slow-check chain (`sandbox != 2` / `rt_w1d_vec_writable`, cold fail)
 * joining directly into `fnm` within `steps` blocks (no loads or stores).
 */
// local
function xaAirOptLvUPwfOkP(bid: bigint, fnm: unknown, pb: unknown, fx: unknown, steps: bigint): unknown {
  if ((steps <= 0n)) {
    return null;
  } else {
    const blk = al_vec_ref(al_vec_ref(fx, 0n), bid);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const args = ((term === null) ? null : xaAirTermArgs(term));
    if ((!((xaAirBlkParams(blk) === null) &&
      (!(al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold")))) &&
      al_truthy(xaAirOptLvUPwfInstsP(insts, 0n, al_len(insts), pb, fx)) &&
      (!(term === null)) &&
      al_equal(xaAirOptLicmOpstr(xaAirTermOp(term)), "br") &&
      (xaListLen(args) === 3n) &&
      al_truthy(xaAirOptLicmVarP(nth(0n, args))) &&
      al_truthy(xaAirOptLoopRefP(nth(1n, args))) &&
      (nth(2n, nth(1n, args)) === null) &&
      al_truthy(xaAirOptLoopRefP(nth(2n, args)))))) {
      return null;
    } else {
      const fi = ((al_vec_ref(fx, 1n)).get(nth(1n, nth(2n, args))) ?? null);
      const ck = xaAirOptLvUChk(nth(0n, args), pb, fx);
      const tnm = nth(1n, nth(1n, args));
      if ((!(numberp(fi) &&
        al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(al_vec_ref(al_vec_ref(fx, 0n), fi)), "cold")) &&
        pairp(ck) &&
        (al_eq(head(ck), sym("s")) || al_eq(head(ck), sym("w")))))) {
        return null;
      } else if (al_equal(tnm, fnm)) {
        return true;
      } else {
        const ti = ((al_vec_ref(fx, 1n)).get(tnm) ?? null);
        return (numberp(ti) ? xaAirOptLvUPwfOkP(ti, fnm, pb, fx, al_wrap((steps - 1n))) : null);
      }
    }
  }
}

/** True when every instruction. */
// local
function xaAirOptLvUPwfInstsP(insts: unknown, i: bigint, n: bigint, pb: unknown, fx: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const cls = xaAirOptLvUClass(al_vec_ref(insts, i), pb, fx);
    if ((al_eq(cls, sym("emit")) || al_eq(cls, sym("wr")) || al_eq(cls, sym("sb")))) {
      return xaAirOptLvUPwfInstsP(insts, al_wrap((i + 1n)), n, pb, fx);
    } else {
      return null;
    }
  }
}

/** Check record of hot-path branch condition `c`. */
export function xaAirOptLvUChk(c: unknown, pb: unknown, fx: unknown): unknown {
  const cop = xaAirOptLoopDefOp(c, fx);
  const ca = xaAirOptLoopDefArgs(c, fx);
  const c0 = ((xaListLen(ca) === 2n) ? nth(0n, ca) : null);
  const w = (al_truthy(xaAirOptLicmVarP(c0)) ? xaAirOptLoopDef(nth(1n, c0), fx) : null);
  const wop = ((w === null) ? "" : xaAirOptLicmOpstr(xaAirInstOp(w)));
  const wa = ((w === null) ? null : xaAirInstArgs(w));
  if ((!(xaListLen(ca) === 2n))) {
    return null;
  } else if (al_equal(cop, "l.ult")) {
    return [sym("b"), nth(0n, ca), nth(1n, ca)];
  } else if ((al_equal(cop, "l.ge") && al_equal(nth(1n, ca), [sym("imm-i"), -2147483648n]))) {
    return [sym("r32-lo"), xaAirOptLvURes(nth(0n, ca), pb, 0n)];
  } else if ((al_equal(cop, "l.le") && al_equal(nth(1n, ca), [sym("imm-i"), 2147483647n]))) {
    return [sym("r32-hi"), xaAirOptLvURes(nth(0n, ca), pb, 0n)];
  } else if ((al_equal(cop, "l.ule") && al_equal(nth(1n, ca), [sym("imm-i"), 255n]))) {
    return [sym("r8"), xaAirOptLvURes(nth(0n, ca), pb, 0n)];
  } else if ((!(al_equal(cop, "l.ne")))) {
    return null;
  } else if ((al_equal(nth(1n, ca), [sym("imm-i"), 0n]) &&
    al_equal(wop, "call.rt") &&
    al_equal(xaAirVCalleeName(wa), "rt_w1d_vec_writable") &&
    (xaListLen(wa) === 2n) &&
    al_equal(xaAirOptLoopDefOp(nth(1n, wa), fx), "l.sub") &&
    al_equal(nth(1n, xaAirOptLoopDefArgs(nth(1n, wa), fx)), [sym("imm-i"), 5n]) &&
    al_equal(xaAirOptLoopDefOp(nth(0n, xaAirOptLoopDefArgs(nth(1n, wa), fx)), fx), "l.val.bits"))) {
    return [
      sym("w"),
      xaAirOptLvURes(head(xaAirOptLoopDefArgs(nth(0n, xaAirOptLoopDefArgs(nth(1n, wa), fx)), fx)), pb, 0n)
    ];
  } else if ((al_equal(nth(1n, ca), [sym("imm-i"), 2n]) &&
    (!(w === null)) &&
    al_truthy(xaAirOptLicmSandboxTcP(wop, wa)))) {
    return [sym("s")];
  } else {
    return null;
  }
}

/** Hot-path successor of main-arm block `blk`. */
export function xaAirOptLvUNext(blk: unknown, pb: unknown, pwfm: unknown, fx: unknown): unknown {
  const term = xaAirBlkTerm(blk);
  const op = ((term === null) ? "" : xaAirOptLicmOpstr(xaAirTermOp(term)));
  const args = ((term === null) ? null : xaAirTermArgs(term));
  if ((al_equal(op, "jump") && (xaListLen(args) === 1n) && al_truthy(xaAirOptLoopRefP(head(args))))) {
    return cons(head(args), null);
  } else if ((!(al_equal(op, "br") &&
    (xaListLen(args) === 3n) &&
    al_truthy(xaAirOptLicmVarP(nth(0n, args))) &&
    al_truthy(xaAirOptLoopRefP(nth(1n, args))) &&
    al_truthy(xaAirOptLoopRefP(nth(2n, args)))))) {
    return null;
  } else {
    const fi = ((al_vec_ref(fx, 1n)).get(nth(1n, nth(2n, args))) ?? null);
    const ck = xaAirOptLvUChk(nth(0n, args), pb, fx);
    if ((numberp(fi) &&
      (!(ck === null)) &&
      al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(al_vec_ref(al_vec_ref(fx, 0n), fi)), "cold")))) {
      return cons(nth(1n, args), ck);
    } else if (((al_len(pwfm) > 0n) &&
      (nth(2n, nth(1n, args)) === null) &&
      (nth(2n, nth(2n, args)) === null) &&
      al_equal(xaAirOptLoopDefOp(nth(0n, args), fx), "l.eq") &&
      al_truthy((() => {
        const ea = xaAirOptLoopDefArgs(nth(0n, args), fx);
        return (
          (xaListLen(ea) === 2n)
            ? (
              al_equal(nth(1n, ea), [sym("imm-i"), 0n])
                ? (() => {
                  const rv = xaAirOptLvURes(nth(0n, ea), pb, 0n);
                  return (al_truthy(xaAirOptLicmVarP(rv)) ? al_bool(pwfm.has(nth(1n, rv))) : null);
                })()
                : null
            )
            : null
        );
      })()))) {
      const ti = ((al_vec_ref(fx, 1n)).get(nth(1n, nth(1n, args))) ?? null);
      if ((numberp(ti) && al_truthy(xaAirOptLvUPwfOkP(ti, nth(1n, nth(2n, args)), pb, fx, 2n)))) {
        return cons(nth(1n, args), null);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Binds hot-path block parameters `ps` to edge arguments `as`, resolved through the bindings, in both the binding map
 * and the rename environment: returns the state or nil on an arity mismatch.
 */
export function xaAirOptLvUBind(ps: unknown, as: unknown, ws: unknown): unknown {
  if (((ps === null) && (as === null))) {
    return ws;
  } else if (((ps === null) || (as === null))) {
    return null;
  } else {
    const ra = xaAirOptLvURes(head(as), al_vec_ref(ws, 1n), 0n);
    const pn = nth(0n, head(ps));
    return xaAirOptLvUBind(tail(ps), tail(as), xaAirOptLvUWs(xaAirOptLvUWs(ws, 0n, mapPut(al_vec_ref(ws, 0n), pn, xaAirOptSubstOp(ra, al_vec_ref(ws, 0n)))), 1n, mapPut(al_vec_ref(ws, 1n), pn, ra)));
  }
}

/** Resolved (through the bindings) or renamed (through the environment) forms of the operands `as`. */
export function xaAirOptLvUArgs(as: unknown, ws: unknown, ren: unknown, acc: unknown): unknown {
  if ((as === null)) {
    return reverse(acc);
  } else {
    const ra = xaAirOptLvURes(head(as), al_vec_ref(ws, 1n), 0n);
    return xaAirOptLvUArgs(tail(as), ws, ren, cons((al_truthy(ren) ? xaAirOptSubstOp(ra, al_vec_ref(ws, 0n)) : ra), acc));
  }
}

/**
 * Walks the hot path of the main arm from block `b` up to the main latch's jump to the header (at most 160 blocks and
 * 400 instructions): returns the final state carrying the resolved and renamed latch arguments, or nil.
 */
export function xaAirOptLvUWalk(b: bigint, ws: unknown, lp: unknown, pwfm: unknown, fx: unknown, steps: bigint): unknown {
  if (((steps > 160n) ||
    (al_vec_ref(ws, 7n) > 400n) ||
    (!((al_vec_ref(lp, 1n)).has(b))) ||
    (b === al_vec_ref(lp, 0n)) ||
    al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(al_vec_ref(al_vec_ref(fx, 0n), b)), "cold")))) {
    return null;
  } else {
    const blk = al_vec_ref(al_vec_ref(fx, 0n), b);
    const w1 = xaAirOptLvUInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), ws, fx);
    const nx = ((w1 === null) ? null : xaAirOptLvUNext(blk, al_vec_ref(w1, 1n), pwfm, fx));
    const ref = ((nx === null) ? null : head(nx));
    const tid = ((ref === null) ? null : ((al_vec_ref(fx, 1n)).get(nth(1n, ref)) ?? null));
    if ((ref === null)) {
      return null;
    } else if (al_equal(nth(1n, ref), al_vec_ref(lp, 5n))) {
      if (((b === al_vec_ref(lp, 3n)) && (tail(nx) === null))) {
        return xaAirOptLvUWs(xaAirOptLvUWs(w1, 8n, xaAirOptLvUArgs(nth(2n, ref), w1, null, null)), 9n, xaAirOptLvUArgs(nth(2n, ref), w1, true, null));
      } else {
        return null;
      }
    } else if ((!numberp(tid))) {
      return null;
    } else {
      const w2 = xaAirOptLvUBind(xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), tid)), nth(2n, ref), ((tail(nx) === null) ? w1 : xaAirOptLvUWs(w1, 5n, cons(tail(nx), al_vec_ref(w1, 5n)))));
      if ((w2 === null)) {
        return null;
      } else {
        return xaAirOptLvUWalk(tid, w2, lp, pwfm, fx, al_wrap((steps + 1n)));
      }
    }
  }
}

/**
 * Runs the hot-path walk of the main arm (the header's instructions, then T onwards) with initial rename environment
 * `env0` and name map `taken`: returns the final walk state or nil.
 */
export function xaAirOptLvURun(lp: unknown, iv: unknown, fx: unknown, env0: unknown, taken: unknown): unknown {
  const hblk = al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n));
  const pwfm = xaAirOptLvUPwfMap(xaAirBlkParams(hblk), xaAirBlkAttrs(hblk), new Map());
  const w0 = [env0, new Map(), null, new Map(), null, null, taken, 0n, null, null];
  const w1 = xaAirOptLvUInsts(xaAirBlkInsts(hblk), 0n, al_len(xaAirBlkInsts(hblk)), w0, fx);
  const tref = al_vec_ref(iv, 6n);
  const ti = ((al_vec_ref(fx, 1n)).get(nth(1n, tref)) ?? null);
  const w2 = (
    ((w1 === null) || (!numberp(ti)))
      ? null
      : xaAirOptLvUBind(xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), ti)), nth(2n, tref), w1)
  );
  if ((w2 === null)) {
    return null;
  } else {
    return xaAirOptLvUWalk(ti, w2, lp, pwfm, fx, 0n);
  }
}

/** Count of `pwfc-` header parameters whose resolved latch argument is `(imm-i 1)` (excluding IV `pidx`). */
// local
function xaAirOptLvUPwfCnt(hps: unknown, la: unknown, k: bigint, pidx: bigint, pwfm: unknown, n: bigint): unknown {
  if (((hps === null) || (la === null))) {
    return n;
  } else if (((!(k === pidx)) && pwfm.has(nth(0n, head(hps))) && al_equal(head(la), [sym("imm-i"), 1n]))) {
    return xaAirOptLvUPwfCnt(tail(hps), tail(la), al_wrap((k + 1n)), pidx, pwfm, al_wrap((n + 1n)));
  } else {
    return xaAirOptLvUPwfCnt(tail(hps), tail(la), al_wrap((k + 1n)), pidx, pwfm, n);
  }
}

/** Header-parameter map of the names the resolved main latch arguments `la` pass back unchanged (the IV excluded). */
export function xaAirOptLvUHinv(hps: unknown, la: unknown, k: bigint, pidx: bigint, m: unknown): unknown {
  if (((hps === null) || (la === null))) {
    return m;
  } else if (((!(k === pidx)) && al_equal(head(la), [sym("var"), nth(0n, head(hps))]))) {
    return xaAirOptLvUHinv(tail(hps), tail(la), al_wrap((k + 1n)), pidx, mapPut(m, nth(0n, head(hps)), true));
  } else {
    return xaAirOptLvUHinv(tail(hps), tail(la), al_wrap((k + 1n)), pidx, m);
  }
}

/** Materializes main-arm operand `a` in the dispatch (context #(lp fx am pb ivname tagged hinv)) with the raw IV. */
export function xaAirOptLvEv(a: unknown, cx: unknown, xv: unknown, ms: unknown, flags: unknown, d: bigint): unknown {
  const r = xaAirOptLvURes(a, al_vec_ref(cx, 3n), 0n);
  const dkey = ((al_truthy(xaAirOptLicmVarP(r)) && (!(xv === null))) ? (nth(1n, r) + ("@" + al_str(xv))) : "");
  if ((!al_truthy(xaAirOptLicmVarP(r)))) {
    return [r, ms, flags, null];
  } else if ((d > 20n)) {
    return null;
  } else if ((al_vec_ref(ms, 2n)).has(nth(1n, r))) {
    return [((al_vec_ref(ms, 2n)).get(nth(1n, r)) ?? null), ms, flags, null];
  } else if ((al_vec_ref(ms, 2n)).has(dkey)) {
    return [((al_vec_ref(ms, 2n)).get(dkey) ?? null), ms, flags, true];
  } else {
    return xaAirOptLvEvVar(nth(1n, r), cx, xv, ms, flags, d);
  }
}

/**
 * Variable case of xa-air-opt-lv-ev: outside values stay, hot-invariant header parameters read the dispatch copies,
 * an untagged IV reads `xv`, and main-arm instructions go to xa-air-opt-lv-ev-ins.
 */
export function xaAirOptLvEvVar(vn: unknown, cx: unknown, xv: unknown, ms: unknown, flags: unknown, d: bigint): unknown {
  const lp = al_vec_ref(cx, 0n);
  const fx = al_vec_ref(cx, 1n);
  const site = xaAirOptLicmSite(vn, al_vec_ref(fx, 2n), al_vec_ref(fx, 0n));
  if ((site === null)) {
    return null;
  } else if ((!((al_vec_ref(lp, 1n)).has(nth(0n, site))))) {
    return [[sym("var"), vn], ms, flags, null];
  } else if ((!(nth(1n, site) === null))) {
    return xaAirOptLvEvIns(nth(1n, site), cx, xv, ms, flags, d);
  } else if ((!(nth(0n, site) === al_vec_ref(lp, 0n)))) {
    return null;
  } else if (al_equal(vn, al_vec_ref(cx, 4n))) {
    if ((al_truthy(al_vec_ref(cx, 5n)) || (xv === null))) {
      return null;
    } else {
      return [xv, ms, flags, true];
    }
  } else if ((al_vec_ref(cx, 6n)).has(vn)) {
    return [((al_vec_ref(cx, 2n)).get(vn) ?? null), ms, flags, null];
  } else {
    return null;
  }
}

/** Instruction case of xa-air-opt-lv-ev (one non-pointer, non-`b1` result). */
export function xaAirOptLvEvIns(ins: unknown, cx: unknown, xv: unknown, ms: unknown, flags: unknown, d: bigint): unknown {
  const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const ds = xaAirInstDsts(ins);
  const dty = ((pairp(ds) && (tail(ds) === null)) ? nth(1n, head(ds)) : null);
  if ((!(stringp(dty) && (!(al_equal(dty, "ptr"))) && (!(al_equal(dty, "b1")))))) {
    return null;
  } else if ((al_equal(op, "l.val.bits") &&
    al_truthy(al_vec_ref(cx, 5n)) &&
    al_equal(xaAirOptLvURes(head(args), al_vec_ref(cx, 3n), 0n), [sym("var"), al_vec_ref(cx, 4n)]))) {
    if ((xv === null)) {
      return null;
    } else {
      return [xv, ms, flags, true];
    }
  } else if (((al_eq(xaAirOptLicmOpClass(op), sym("pure")) && (!(al_equal(op, "l.sym.addr")))) ||
    (al_equal(op, "l.load") &&
      al_truthy(xaAirOptLvULenldP(args, al_vec_ref(cx, 3n), al_vec_ref(cx, 1n)))))) {
    const r = xaAirOptLvEvArgs(args, cx, xv, ms, flags, d, null, 0n, 0n, -1n);
    if ((r === null)) {
      return null;
    } else {
      return xaAirOptLvEvOp(op, nth(0n, head(ds)), dty, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r), nth(4n, r), ((xv === null) ? "" : (nth(0n, head(ds)) + ("@" + al_str(xv)))), al_vec_ref(cx, 1n));
    }
  } else {
    return null;
  }
}

/**
 * Materializes an operand list for xa-air-opt-lv-ev: (list ops ms flags ndep dpos), with ndep the number of
 * IV-dependent operands and dpos the index of the last one, or nil.
 */
export function xaAirOptLvEvArgs(args: unknown, cx: unknown, xv: unknown, ms: unknown, flags: unknown, d: bigint, acc: unknown, k: bigint, ndep: bigint, dpos: bigint): unknown {
  if ((args === null)) {
    return [reverse(acc), ms, flags, ndep, dpos];
  } else {
    const r = xaAirOptLvEv(head(args), cx, xv, ms, flags, al_wrap((d + 1n)));
    if ((r === null)) {
      return null;
    } else {
      return xaAirOptLvEvArgs(tail(args), cx, xv, nth(1n, r), nth(2n, r), d, cons(nth(0n, r), acc), al_wrap((k + 1n)), (al_truthy(nth(3n, r)) ? al_wrap((ndep + 1n)) : ndep), (al_truthy(nth(3n, r)) ? k : dpos));
    }
  }
}

/** Small constant factor (|c| in 1..64) of a `l.mul` with its other operand at `dpos`, or 2^s of `l.shl` by 0 <= s <= 6. */
export function xaAirOptLvEvFactor(op: unknown, ops: unknown, dpos: bigint): unknown {
  const c = xaAirOptLoopImm(nth(((dpos === 0n) ? 1n : 0n), ops));
  if ((!numberp(c))) {
    return null;
  } else if (al_equal(op, "l.shl")) {
    if (((dpos === 0n) && (c >= 0n) && (c <= 6n))) {
      return al_wrap((1n << (c & 63n)));
    } else {
      return null;
    }
  } else if (al_equal(op, "l.mul")) {
    if (((c >= -64n) && (c <= 64n) && (!(c === 0n)))) {
      return c;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Emits one evaluated instruction for xa-air-opt-lv-ev. */
export function xaAirOptLvEvOp(op: unknown, dn: unknown, dty: unknown, ops: unknown, ms: unknown, flags: unknown, ndep: bigint, dpos: bigint, dkey: unknown, fx: unknown): unknown {
  const fac = ((ndep === 1n) ? xaAirOptLvEvFactor(op, ops, dpos) : null);
  const e = ((ndep === 0n) ? (() => {
    const e0 = xaAirOptLoopEmit(ms, dn, dty, op, ops, fx);
    return [head(e0), null, tail(e0)];
  })() : ((!((ndep === 1n) && al_equal(dty, "i64"))) ? null : ((al_equal(op, "l.add") || al_equal(op, "l.sub")) ? xaAirOptLoopEmit2(ms, dn, "i64", "lv_of", "b1", (op + ".ovf"), ops, fx) : ((al_equal(op, "l.sar") && (dpos === 0n) && numberp(xaAirOptLoopImm(nth(1n, ops)))) ? (() => {
    const e0 = xaAirOptLoopEmit(ms, dn, "i64", op, ops, fx);
    return [head(e0), null, tail(e0)];
  })() : (numberp(fac) ? xaAirOptLoopEmit2(
    ms,
    dn,
    "i64",
    "lv_of",
    "b1",
    "l.mul.ovf",
    [nth(dpos, ops), [sym("imm-i"), fac]],
    fx
  ) : null)))));
  const m2 = ((e === null) ? null : nth(2n, e));
  if ((e === null)) {
    return null;
  } else {
    return [
      nth(0n, e),
      [
        al_vec_ref(m2, 0n),
        al_vec_ref(m2, 1n),
        mapPut(al_vec_ref(m2, 2n), ((ndep === 0n) ? dn : dkey), nth(0n, e))
      ],
      ((nth(1n, e) === null) ? flags : cons(nth(1n, e), flags)),
      al_bool((ndep > 0n))
    ];
  }
}

/**
 * One condition `no flag of fs is set` (their zero-extensions or-ed together and compared with 0) added to `conds`:
 * returns (conds . ms).
 */
export function xaAirOptLvUNoflags(fs: unknown, ms: unknown, fx: unknown, conds: unknown): unknown {
  if ((fs === null)) {
    return cons(conds, ms);
  } else {
    const o = xaAirOptLoopFold("l.or", fs, ms, fx);
    const e = xaAirOptLoopEmit(tail(o), "lv_nf", "b1", "l.eq", [head(o), [sym("imm-i"), 0n]], fx);
    return cons(cons(head(e), conds), tail(e));
  }
}

/**
 * Structural key of main-arm operand `a`: immediates as is, outside values and parameters by name, pure ops and
 * length words of the main arm as (op keys...), anything else by name.
 */
export function xaAirOptLvSk(a: unknown, cx: unknown, d: bigint): unknown {
  const r = xaAirOptLvURes(a, al_vec_ref(cx, 3n), 0n);
  const fx = al_vec_ref(cx, 1n);
  const site = (
    al_truthy(xaAirOptLicmVarP(r))
      ? xaAirOptLicmSite(nth(1n, r), al_vec_ref(fx, 2n), al_vec_ref(fx, 0n))
      : null
  );
  const ins = (
    ((site === null) || (!((al_vec_ref(al_vec_ref(cx, 0n), 1n)).has(nth(0n, site)))))
      ? null
      : nth(1n, site)
  );
  const op = ((ins === null) ? "" : xaAirOptLicmOpstr(xaAirInstOp(ins)));
  if ((!al_truthy(xaAirOptLicmVarP(r)))) {
    return r;
  } else if (((ins === null) ||
    (d > 8n) ||
    (!((al_eq(xaAirOptLicmOpClass(op), sym("pure")) && (!(al_equal(op, "l.sym.addr")))) ||
      (al_equal(op, "l.load") &&
        al_truthy(xaAirOptLvULenldP(xaAirInstArgs(ins), al_vec_ref(cx, 3n), fx))))))) {
    return [sym("n"), nth(1n, r)];
  } else {
    return cons(op, xaAirOptLvSks(xaAirInstArgs(ins), cx, al_wrap((d + 1n)), null));
  }
}

/** Structural keys of an operand list (xa-air-opt-lv-sk). */
export function xaAirOptLvSks(as: unknown, cx: unknown, d: bigint, acc: unknown): unknown {
  if ((as === null)) {
    return reverse(acc);
  } else {
    return xaAirOptLvSks(tail(as), cx, d, cons(xaAirOptLvSk(head(as), cx, d), acc));
  }
}

/** Constant `c` when |c| < 2^20, else nil. */
export function xaAirOptLvSmall(c: unknown): unknown {
  if ((numberp(c) && (c < 1048576n) && (c > -1048576n))) {
    return c;
  } else {
    return null;
  }
}

/** Group record (key base s c n) of bounds check ('b I N). */
export function xaAirOptLvUBkey(ck: unknown, cx: unknown): unknown {
  const r = xaAirOptLvURes(nth(1n, ck), al_vec_ref(cx, 3n), 0n);
  const fx = al_vec_ref(cx, 1n);
  const s = (
    al_equal(xaAirOptLoopDefOp(r, fx), "l.sar") &&
    al_equal(nth(1n, xaAirOptLoopDefArgs(r, fx)), [sym("imm-i"), 3n])
  );
  const in_ = xaAirOptLvURes((al_truthy(s) ? head(xaAirOptLoopDefArgs(r, fx)) : r), al_vec_ref(cx, 3n), 0n);
  const op = xaAirOptLoopDefOp(in_, fx);
  const ia = xaAirOptLoopDefArgs(in_, fx);
  const c1 = ((xaListLen(ia) === 2n) ? xaAirOptLvSmall(xaAirOptLoopImm(nth(1n, ia))) : null);
  const c0 = (
    (al_equal(op, "l.add") && (xaListLen(ia) === 2n))
      ? xaAirOptLvSmall(xaAirOptLoopImm(nth(0n, ia)))
      : null
  );
  const bc = ((al_equal(op, "l.add") && numberp(c1)) ? cons(nth(0n, ia), c1) : ((al_equal(op, "l.sub") && numberp(c1)) ? cons(nth(0n, ia), al_wrap((0n - c1))) : (numberp(c0) ? cons(nth(1n, ia), c0) : cons(in_, 0n))));
  return [
    al_str([xaAirOptLvSk(head(bc), cx, 0n), s, xaAirOptLvSk(nth(2n, ck), cx, 0n)]),
    head(bc),
    s,
    tail(bc),
    nth(2n, ck)
  ];
}

/**
 * Groups the bounds checks of `chks` by key: returns (groups . keys) with groups mapping a key to (base s n cmin
 * cmax) and keys in first-seen order.
 */
export function xaAirOptLvUBgroups(chks: unknown, cx: unknown, gm: unknown, keys: unknown): unknown {
  if ((chks === null)) {
    return cons(gm, keys);
  } else if ((!(al_eq(head(head(chks)), sym("b"))))) {
    return xaAirOptLvUBgroups(tail(chks), cx, gm, keys);
  } else {
    const b = xaAirOptLvUBkey(head(chks), cx);
    const k = nth(0n, b);
    const c = nth(3n, b);
    const old = (gm.get(k) ?? null);
    if ((old === null)) {
      return xaAirOptLvUBgroups(tail(chks), cx, mapPut(gm, k, [nth(1n, b), nth(2n, b), nth(4n, b), c, c]), cons(k, keys));
    } else {
      return xaAirOptLvUBgroups(tail(chks), cx, mapPut(gm, k, [
        nth(0n, old),
        nth(1n, old),
        nth(2n, old),
        ((c < nth(3n, old)) ? c : nth(3n, old)),
        ((c > nth(4n, old)) ? c : nth(4n, old))
      ]), keys);
    }
  }
}

/**
 * Index `base + c` (a plain wrapping add, as in the trace), untagged when `s`, at IV bits `xv`: returns (list opnd ms
 * flags dep) or nil. The base itself is evaluated with flag-checked arithmetic.
 */
export function xaAirOptLvUBidx(base: unknown, s: unknown, c: bigint, cx: unknown, xv: unknown, ms: unknown, flags: unknown): unknown {
  const fx = al_vec_ref(cx, 1n);
  const rb = xaAirOptLvEv(base, cx, xv, ms, flags, 0n);
  const ra = (((rb === null) || (c === 0n)) ? rb : (() => {
    const e = xaAirOptLoopEmit(nth(1n, rb), "lv_bc", "i64", "l.add", [nth(0n, rb), [sym("imm-i"), c]], fx);
    return [head(e), tail(e), nth(2n, rb), nth(3n, rb)];
  })());
  if (((ra === null) || (!al_truthy(s)))) {
    return ra;
  } else {
    const e = xaAirOptLoopEmit(nth(1n, ra), "lv_bs", "i64", "l.sar", [nth(0n, ra), [sym("imm-i"), 3n]], fx);
    return [head(e), tail(e), nth(2n, ra), nth(3n, ra)];
  }
}

/** Dispatch conditions of the bounds-check groups `keys` of `gm`, each with N invariant and below 2^58. */
export function xaAirOptLvUBconds(keys: unknown, gm: unknown, cx: unknown, x0: unknown, xl: unknown, ms: unknown, conds: unknown, flags: unknown): unknown {
  if ((keys === null)) {
    return [conds, ms, flags];
  } else {
    const g = (gm.get(head(keys)) ?? null);
    const fx = al_vec_ref(cx, 1n);
    const rn = xaAirOptLvEv(nth(2n, g), cx, null, ms, flags, 0n);
    const cb = (
      ((rn === null) || al_truthy(nth(3n, rn)))
        ? null
        : xaAirOptLoopEmit(
          nth(1n, rn),
          "lv_nb",
          "b1",
          "l.ult",
          [nth(0n, rn), [sym("imm-i"), 288230376151711744n]],
          fx
        )
    );
    const bn = xaAirOptLvCn(nth(0n, g), cx, 0n);
    const dv = (pairp(bn) ? xaAirOptLvDv(head(bn), cx, 8n, 0n) : null);
    const l0 = (
      (cb === null)
        ? null
        : xaAirOptLvUBidx(nth(0n, g), nth(1n, g), nth(3n, g), cx, x0, tail(cb), nth(2n, rn))
    );
    const h0 = (
      (l0 === null)
        ? null
        : xaAirOptLvUBidx(nth(0n, g), nth(1n, g), nth(4n, g), cx, x0, nth(1n, l0), nth(2n, l0))
    );
    const dep = ((!(h0 === null)) ? al_or(nth(3n, l0), () => nth(3n, h0)) : null);
    const l1 = (
      al_truthy(dep)
        ? xaAirOptLvUBidx(nth(0n, g), nth(1n, g), nth(3n, g), cx, xl, nth(1n, h0), nth(2n, h0))
        : h0
    );
    const h1 = (
      (al_truthy(dep) && (!(l1 === null)))
        ? xaAirOptLvUBidx(nth(0n, g), nth(1n, g), nth(4n, g), cx, xl, nth(1n, l1), nth(2n, l1))
        : l1
    );
    const is = ((h1 === null) ? null : ((!al_truthy(dep)) ? [nth(0n, l0), nth(0n, h0)] : ((numberp(dv) && (dv > 0n)) ? [nth(0n, l0), nth(0n, h1)] : ((numberp(dv) && (dv < 0n)) ? [nth(0n, l1), nth(0n, h0)] : [nth(0n, l0), nth(0n, h0), nth(0n, l1), nth(0n, h1)]))));
    if ((is === null)) {
      return null;
    } else {
      const cs = xaAirOptLvUUlts(is, nth(0n, rn), nth(1n, h1), fx, cons(head(cb), conds));
      return xaAirOptLvUBconds(tail(keys), gm, cx, x0, xl, tail(cs), head(cs), nth(2n, h1));
    }
  }
}

/** Conditions `(l.ult i n)` for every index operand of `is` (duplicates skipped): returns (conds . ms). */
export function xaAirOptLvUUlts(is: unknown, n: unknown, ms: unknown, fx: unknown, conds: unknown): unknown {
  if ((is === null)) {
    return cons(conds, ms);
  } else if (al_truthy(xaAirOptLvMemOpP(head(is), tail(is)))) {
    return xaAirOptLvUUlts(tail(is), n, ms, fx, conds);
  } else {
    const e = xaAirOptLoopEmit(ms, "lv_bk", "b1", "l.ult", [head(is), n], fx);
    return xaAirOptLvUUlts(tail(is), n, tail(e), fx, cons(head(e), conds));
  }
}

/**
 * One `rt_w1d_vec_writable` probe per stored vector of the 'w checks in `chks` (keyed in `seen`), emitted before any
 * raw pointer bits are taken; then one sandbox test when an 's check exists. Returns (conds . ms) or nil.
 */
export function xaAirOptLvUWchks(chks: unknown, cx: unknown, ms: unknown, conds: unknown, seen: unknown): unknown {
  if ((chks === null)) {
    if (seen.has("s")) {
      const fx = al_vec_ref(cx, 1n);
      const sb = xaAirOptLoopEmit(
        ms,
        "lv_sb",
        "i64",
        "l.tc.load",
        [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
        fx
      );
      const cs = xaAirOptLoopEmit(tail(sb), "lv_ns", "b1", "l.ne", [head(sb), [sym("imm-i"), 2n]], fx);
      return cons(cons(head(cs), conds), tail(cs));
    } else {
      return cons(conds, ms);
    }
  } else {
    const ck = head(chks);
    const fx = al_vec_ref(cx, 1n);
    const key = ("w:" + al_str(nth(1n, ck)));
    if (al_eq(head(ck), sym("s"))) {
      return xaAirOptLvUWchks(tail(chks), cx, ms, conds, mapPut(seen, "s", true));
    } else if (((!(al_eq(head(ck), sym("w")))) || seen.has(key))) {
      return xaAirOptLvUWchks(tail(chks), cx, ms, conds, seen);
    } else {
      const rd = xaAirOptLvEv(nth(1n, ck), cx, null, ms, null, 0n);
      const bits = (
        ((rd === null) || al_truthy(nth(3n, rd)))
          ? null
          : xaAirOptLoopEmit(nth(1n, rd), "lv_d0", "i64", "l.val.bits", [nth(0n, rd)], fx)
      );
      const dp = (
        (bits === null)
          ? null
          : xaAirOptLoopEmit(tail(bits), "lv_dp", "i64", "l.sub", [head(bits), [sym("imm-i"), 5n]], fx)
      );
      const wr = (
        (dp === null)
          ? null
          : xaAirOptLoopEmit(
            tail(dp),
            "lv_wr",
            "i64",
            "call.rt",
            [[sym("imm-sym"), "rt_w1d_vec_writable"], head(dp)],
            fx
          )
      );
      const cw = (
        (wr === null)
          ? null
          : xaAirOptLoopEmit(tail(wr), "lv_cw", "b1", "l.ne", [head(wr), [sym("imm-i"), 0n]], fx)
      );
      if ((cw === null)) {
        return null;
      } else {
        return xaAirOptLvUWchks(tail(chks), cx, tail(cw), cons(head(cw), conds), mapPut(seen, key, true));
      }
    }
  }
}

/** Tail-recursive worklist proof that every `(opnd tag-p depth)` item in `wl` stays inside signed `i32`. */
// local
function xaAirOptLvInRangeP(wl: unknown, isU8: unknown, cx: unknown, lds: unknown, acc: unknown): unknown {
  if ((wl === null)) {
    return cons(true, acc);
  } else {
    const it = head(wl);
    const r = xaAirOptLvURes(nth(0n, it), al_vec_ref(cx, 3n), 0n);
    const tagP = nth(1n, it);
    const d = nth(2n, it);
    const fx = al_vec_ref(cx, 1n);
    const ev = ((d < 10n) ? xaAirOptLvEv(r, cx, null, xaAirOptLoopMs(new Map()), null, 0n) : null);
    if ((d > 10n)) {
      return null;
    } else if ((pairp(ev) && (nth(3n, ev) === null))) {
      return xaAirOptLvInRangeP(tail(wl), isU8, cx, lds, cons(cons(r, tagP), acc));
    } else if ((!al_truthy(xaAirOptLicmVarP(r)))) {
      return null;
    } else {
      const op = xaAirOptLoopDefOp(r, fx);
      const args = xaAirOptLoopDefArgs(r, fx);
      const msk = (al_truthy(tagP) ? 2040n : 255n);
      if (((!al_truthy(tagP)) &&
        al_equal(op, "l.sar") &&
        (xaListLen(args) === 2n) &&
        al_equal(nth(1n, args), [sym("imm-i"), 3n]))) {
        return xaAirOptLvInRangeP(cons([nth(0n, args), true, al_wrap((d + 1n))], tail(wl)), isU8, cx, lds, acc);
      } else if ((al_truthy(tagP) &&
        al_equal(op, "l.shl") &&
        (xaListLen(args) === 2n) &&
        al_equal(nth(1n, args), [sym("imm-i"), 3n]))) {
        return xaAirOptLvInRangeP(cons([nth(0n, args), null, al_wrap((d + 1n))], tail(wl)), isU8, cx, lds, acc);
      } else if ((al_truthy(isU8) &&
        al_equal(op, "l.and") &&
        (xaListLen(args) === 2n) &&
        (al_equal(xaAirOptLoopImm(nth(1n, args)), msk) || al_equal(xaAirOptLoopImm(nth(0n, args)), msk)))) {
        return xaAirOptLvInRangeP(tail(wl), isU8, cx, lds, acc);
      } else if (((!al_truthy(tagP)) &&
        al_equal(op, (al_truthy(isU8) ? "l.zext" : "l.sext")) &&
        (xaListLen(args) === 2n) &&
        al_truthy(xaAirOptLicmVarP(nth(1n, args))) &&
        lds.has(nth(1n, nth(1n, args))) &&
        al_equal(al_str(nth(1n, nth(0n, xaAirInstArgs(tail((lds.get(nth(1n, nth(1n, args))) ?? null)))))), (al_truthy(isU8) ? "i8" : "i32")))) {
        return xaAirOptLvInRangeP(tail(wl), isU8, cx, lds, acc);
      } else if (((al_equal(op, "l.xor") || al_equal(op, "l.and") || al_equal(op, "l.or")) &&
        (xaListLen(args) === 2n))) {
        return xaAirOptLvInRangeP(cons(
          [nth(0n, args), tagP, al_wrap((d + 1n))],
          cons([nth(1n, args), tagP, al_wrap((d + 1n))], tail(wl))
        ), isU8, cx, lds, acc);
      } else {
        return null;
      }
    }
  }
}

/**
 * Emit D2 range checks for each `(op . tag-p)` scalar leaf of a proven `i32` (`is-u8 = nil`) or `u8` (`is-u8 = t`)
 * expression: returns `(conds . ms)` or nil.
 */
// local
function xaAirOptLvURscChks(scs: unknown, isU8: unknown, cx: unknown, ms: unknown, conds: unknown, seen: unknown): unknown {
  if ((scs === null)) {
    return cons(conds, ms);
  } else {
    const sc = head(scs);
    const key = ((al_truthy(isU8) ? "ru8:" : "ri32:") + al_str(sc));
    const fx = al_vec_ref(cx, 1n);
    if (seen.has(key)) {
      return xaAirOptLvURscChks(tail(scs), isU8, cx, ms, conds, seen);
    } else {
      const ri = xaAirOptLvEv(head(sc), cx, null, ms, null, 0n);
      if (((ri === null) || al_truthy(nth(3n, ri)))) {
        return null;
      } else {
        const tagP = tail(sc);
        const tl = (
          al_truthy(tagP)
            ? xaAirOptLoopEmit(nth(1n, ri), "lv_tl", "i64", "l.and", [nth(0n, ri), [sym("imm-i"), 7n]], fx)
            : null
        );
        const ct = (
          al_truthy(tagP)
            ? xaAirOptLoopEmit(tail(tl), "lv_tf", "b1", "l.eq", [head(tl), [sym("imm-i"), 0n]], fx)
            : null
        );
        const su = (
          al_truthy(tagP)
            ? xaAirOptLoopEmit(tail(ct), "lv_su", "i64", "l.sar", [nth(0n, ri), [sym("imm-i"), 3n]], fx)
            : cons(nth(0n, ri), nth(1n, ri))
        );
        const cs0 = (al_truthy(tagP) ? cons(head(ct), conds) : conds);
        if (al_truthy(isU8)) {
          const cu = xaAirOptLoopEmit(tail(su), "lv_r8", "b1", "l.ult", [head(su), [sym("imm-i"), 256n]], fx);
          return xaAirOptLvURscChks(tail(scs), isU8, cx, tail(cu), cons(head(cu), cs0), mapPut(seen, key, true));
        } else {
          const c1 = xaAirOptLoopEmit(tail(su), "lv_r1", "b1", "l.ge", [head(su), [sym("imm-i"), -2147483648n]], fx);
          const c2 = xaAirOptLoopEmit(tail(c1), "lv_r2", "b1", "l.le", [head(su), [sym("imm-i"), 2147483647n]], fx);
          return xaAirOptLvURscChks(tail(scs), isU8, cx, tail(c2), cons(head(c2), cons(head(c1), cs0)), mapPut(seen, key, true));
        }
      }
    }
  }
}

/**
 * Hoist or statically discharge every `'r32-lo`/`'r32-hi`/`'r8` value-range check in `chks` (SLP plans only): returns
 * `(conds . ms)` or nil.
 */
// local
function xaAirOptLvURchks(chks: unknown, cx: unknown, lds: unknown, slpP: unknown, ms: unknown, conds: unknown, seen: unknown): unknown {
  if ((chks === null)) {
    return cons(conds, ms);
  } else {
    const ck = head(chks);
    const k = head(ck);
    if ((!(al_eq(k, sym("r32-lo")) || al_eq(k, sym("r32-hi")) || al_eq(k, sym("r8"))))) {
      return xaAirOptLvURchks(tail(chks), cx, lds, slpP, ms, conds, seen);
    } else if ((!al_truthy(slpP))) {
      return null;
    } else {
      const isU8 = al_eq(k, sym("r8"));
      const pr = xaAirOptLvInRangeP([[nth(1n, ck), null, 0n]], isU8, cx, lds, null);
      if ((pr === null)) {
        return null;
      } else {
        const rc = xaAirOptLvURscChks(tail(pr), isU8, cx, ms, conds, seen);
        if ((rc === null)) {
          return null;
        } else {
          return xaAirOptLvURchks(tail(chks), cx, lds, slpP, tail(rc), head(rc), seen);
        }
      }
    }
  }
}

/** Hoists every recorded check of a trace into dispatch conditions. */
export function xaAirOptLvUHoist(chks: unknown, cx: unknown, x0: unknown, xl: unknown, ms: unknown, lds: unknown, slpP: unknown): unknown {
  const hw = xaAirOptLvUWchks(chks, cx, ms, null, new Map());
  const hr = ((hw === null) ? null : xaAirOptLvURchks(chks, cx, lds, slpP, tail(hw), head(hw), new Map()));
  const gk = ((hr === null) ? null : xaAirOptLvUBgroups(chks, cx, new Map(), null));
  const hb = (
    (hr === null)
      ? null
      : xaAirOptLvUBconds(reverse(tail(gk)), head(gk), cx, x0, xl, tail(hr), head(hr), null)
  );
  if ((hb === null)) {
    return null;
  } else {
    return xaAirOptLvUNoflags(nth(2n, hb), nth(1n, hb), al_vec_ref(cx, 1n), nth(0n, hb));
  }
}

/** Canonical index form (root . c) of main-arm integer operand `a`, its value being root + c. */
export function xaAirOptLvCn(a: unknown, cx: unknown, d: bigint): unknown {
  const r = xaAirOptLvURes(a, al_vec_ref(cx, 3n), 0n);
  if (numberp(xaAirOptLoopImm(r))) {
    return cons(null, xaAirOptLoopImm(r));
  } else if ((!al_truthy(xaAirOptLicmVarP(r)))) {
    return null;
  } else if ((d > 12n)) {
    return cons([sym("v"), nth(1n, r)], 0n);
  } else {
    return xaAirOptLvCnVar(nth(1n, r), cx, d);
  }
}

/** Variable case of xa-air-opt-lv-cn. */
export function xaAirOptLvCnVar(vn: unknown, cx: unknown, d: bigint): unknown {
  const fx = al_vec_ref(cx, 1n);
  const site = xaAirOptLicmSite(vn, al_vec_ref(fx, 2n), al_vec_ref(fx, 0n));
  const ins = ((site === null) ? null : nth(1n, site));
  const op = ((ins === null) ? "" : xaAirOptLicmOpstr(xaAirInstOp(ins)));
  const args = ((ins === null) ? null : xaAirInstArgs(ins));
  const two = al_bool((xaListLen(args) === 2n));
  if ((site === null)) {
    return null;
  } else if ((!((al_vec_ref(al_vec_ref(cx, 0n), 1n)).has(nth(0n, site))))) {
    return cons([sym("o"), vn], 0n);
  } else if ((ins === null)) {
    return cons([sym("hp"), vn], 0n);
  } else if ((al_truthy(two) && al_equal(op, "l.add"))) {
    return xaAirOptLvCnComb(xaAirOptLvCn(nth(0n, args), cx, al_wrap((d + 1n))), xaAirOptLvCn(nth(1n, args), cx, al_wrap((d + 1n))), 1n);
  } else if ((al_truthy(two) && al_equal(op, "l.sub"))) {
    return xaAirOptLvCnComb(xaAirOptLvCn(nth(0n, args), cx, al_wrap((d + 1n))), xaAirOptLvCn(nth(1n, args), cx, al_wrap((d + 1n))), -1n);
  } else if ((al_truthy(two) && al_equal(op, "l.sar") && al_equal(xaAirOptLoopImm(nth(1n, args)), 3n))) {
    return xaAirOptLvCnSar(xaAirOptLvCn(nth(0n, args), cx, al_wrap((d + 1n))), cx);
  } else if ((al_equal(op, "l.val.bits") && pairp(args))) {
    const x = xaAirOptLvCn(head(args), cx, al_wrap((d + 1n)));
    if ((pairp(x) && (!(head(x) === null)) && (tail(x) === 0n))) {
      return cons([sym("bits"), head(x)], 0n);
    } else {
      return cons([sym("v"), vn], 0n);
    }
  } else {
    return cons([sym("v"), vn], 0n);
  }
}

/** Sum (sgn 1) or difference (sgn -1) of two canonical index forms, or nil. */
export function xaAirOptLvCnComb(x: unknown, y: unknown, sgn: bigint): unknown {
  if (((x === null) || (y === null))) {
    return null;
  } else if ((head(y) === null)) {
    return cons(head(x), al_wrap((tail(x) + al_wrap((sgn * tail(y))))));
  } else if (((head(x) === null) && (sgn === 1n))) {
    return cons(head(y), al_wrap((tail(x) + tail(y))));
  } else {
    return cons(
      [((sgn === 1n) ? sym("add") : sym("sub")), head(x), head(y)],
      al_wrap((tail(x) + al_wrap((sgn * tail(y)))))
    );
  }
}

/**
 * Split of an untagging `(l.sar x 3)` of a canonical form: (('sar r) . c/8) when c is a multiple of 8, since floor((r
 * + 8k) / 8) = floor(r / 8) + k for the overflow-free indices the dispatch proves; else an opaque root.
 */
export function xaAirOptLvCnSar(x: unknown, cx: unknown): unknown {
  if ((x === null)) {
    return null;
  } else if (((tail(x) & 7n) === 0n)) {
    return cons(((head(x) === null) ? null : [sym("sar"), head(x)]), al_wrap(al_div(tail(x), 8n)));
  } else {
    return cons([sym("sar3"), head(x), tail(x)], 0n);
  }
}

/** True when every root of the worklist `wl` is a multiple of 8: raw bits of a `fix` value, or sums and differences. */
export function xaAirOptLvM8P(wl: unknown, cx: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else {
    const r = head(wl);
    if ((r === null)) {
      return xaAirOptLvM8P(tail(wl), cx);
    } else if ((al_eq(head(r), sym("add")) || al_eq(head(r), sym("sub")))) {
      return xaAirOptLvM8P(cons(nth(1n, r), cons(nth(2n, r), tail(wl))), cx);
    } else if ((al_eq(head(r), sym("bits")) &&
      pairp(nth(1n, r)) &&
      (al_eq(head(nth(1n, r)), sym("hp")) || al_eq(head(nth(1n, r)), sym("o"))) &&
      al_truthy(xaAirOptLicmTagP(
        xaAirOptLicmFactsOf(nth(1n, nth(1n, r)), al_vec_ref(al_vec_ref(cx, 1n), 2n)),
        "fix"
      )))) {
      return xaAirOptLvM8P(tail(wl), cx);
    } else {
      return null;
    }
  }
}

/** Byte position (root . c) of an `l.loadx`/`l.storex` address `base + idx * sc` relative to its base. */
export function xaAirOptLvBpos(idx: unknown, sc: bigint, cx: unknown): unknown {
  const x = xaAirOptLvCn(idx, cx, 0n);
  if ((x === null)) {
    return null;
  } else if ((sc === 1n)) {
    return x;
  } else if ((sc === 4n)) {
    if ((head(x) === null)) {
      return cons(null, al_wrap((4n * tail(x))));
    } else {
      return cons([sym("x4"), head(x)], al_wrap((4n * tail(x))));
    }
  } else if ((!(sc === 8n))) {
    return null;
  } else if ((head(x) === null)) {
    return cons(null, al_wrap((8n * tail(x))));
  } else if ((al_eq(head(head(x)), sym("sar")) && al_truthy(xaAirOptLvM8P([nth(1n, head(x))], cx)))) {
    return cons(nth(1n, head(x)), al_wrap((8n * tail(x))));
  } else {
    return cons([sym("x8"), head(x)], al_wrap((8n * tail(x))));
  }
}

/** Fields (ety vterm root cb sc off val idx) of a raw packed-vector `l.loadx`/`l.storex`. */
export function xaAirOptLvMem(ins: unknown, cx: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const st = al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.storex");
  const ok = al_bool((xaListLen(args) === (al_truthy(st) ? 6n : 5n)));
  const ety = (
    (al_truthy(ok) && pairp(nth(0n, args)) && al_eq(head(nth(0n, args)), sym("imm-type")))
      ? al_str(nth(1n, nth(0n, args)))
      : ""
  );
  const eb = xaAirOptLvEb(ety);
  const vt = ((al_truthy(ok) && (eb > 0n)) ? xaAirOptLvCn(nth(1n, args), cx, 0n) : null);
  const sc = ((al_truthy(ok) && (eb > 0n)) ? xaAirOptLoopImm(nth(3n, args)) : null);
  const off = ((al_truthy(ok) && (eb > 0n)) ? xaAirOptLoopImm(nth(4n, args)) : null);
  const scOk = (numberp(sc) && (al_bool((sc === eb)) || (al_bool((eb === 8n)) && al_bool((sc === 1n)))));
  const bp = (al_truthy(scOk) ? xaAirOptLvBpos(nth(2n, args), sc, cx) : null);
  if (((eb > 0n) &&
    pairp(vt) &&
    pairp(head(vt)) &&
    (tail(vt) === 0n) &&
    (al_eq(head(head(vt)), sym("o")) ||
      (al_eq(head(head(vt)), sym("hp")) && (al_vec_ref(cx, 6n)).has(nth(1n, head(vt))))) &&
    al_equal(xaAirOptLicmTypeOf(nth(1n, head(vt)), al_vec_ref(al_vec_ref(cx, 1n), 2n)), "val") &&
    pairp(bp) &&
    numberp(off))) {
    return [
      ety,
      head(vt),
      head(bp),
      al_wrap((tail(bp) + off)),
      sc,
      off,
      (al_truthy(st) ? nth(5n, args) : null),
      xaAirOptLvURes(nth(2n, args), al_vec_ref(cx, 3n), 0n)
    ];
  } else {
    return null;
  }
}

/**
 * Build an `'l` trace-load leaf `(list 'l vterm root cb sc off pos idx load-nm)` for load variable `lnm` of type
 * `ety`, or nil if `lnm` is not a matching trace load.
 */
// local
function xaAirOptLvVtLd(lnm: unknown, cx: unknown, ety: unknown, lds: unknown): unknown {
  if ((!lds.has(lnm))) {
    return null;
  } else {
    const m = xaAirOptLvMem(tail((lds.get(lnm) ?? null)), cx);
    if ((pairp(m) && al_equal(nth(0n, m), ety))) {
      return [
        sym("l"),
        nth(1n, m),
        nth(2n, m),
        nth(3n, m),
        nth(4n, m),
        nth(5n, m),
        head((lds.get(lnm) ?? null)),
        nth(7n, m),
        lnm
      ];
    } else {
      return null;
    }
  }
}

/** True when operand `r` is IV-free in `cx` (can be materialized in the dispatch block). */
// local
function xaAirOptLvVtInvP(r: unknown, cx: unknown): unknown {
  const e = xaAirOptLvEv(r, cx, null, xaAirOptLoopMs(new Map()), null, 0n);
  return (pairp(e) && al_bool((nth(3n, e) === null)));
}

/**
 * Match one leaf of a widened `f32` op (`l.cvt.f64.f32` of a trace `f32` load, or an IV-free `f64` scalar guarded to
 * exact `f32` round-trip in D2): returns `'l` or `('if32 r)` or nil.
 */
// local
function xaAirOptLvVtF32Leaf(a: unknown, cx: unknown, lds: unknown): unknown {
  const r = xaAirOptLvURes(a, al_vec_ref(cx, 3n), 0n);
  const fx = al_vec_ref(cx, 1n);
  if ((al_truthy(xaAirOptLicmVarP(r)) && al_equal(xaAirOptLoopDefOp(r, fx), "l.cvt.f64.f32"))) {
    const la = xaAirOptLvURes(head(xaAirOptLoopDefArgs(r, fx)), al_vec_ref(cx, 3n), 0n);
    if (al_truthy(xaAirOptLicmVarP(la))) {
      return xaAirOptLvVtLd(nth(1n, la), cx, "f32", lds);
    } else {
      return null;
    }
  } else if ((((!al_truthy(xaAirOptLicmVarP(r))) ||
      al_equal(xaAirOptLicmTypeOf(nth(1n, r), al_vec_ref(fx, 2n)), "f64")) &&
    al_truthy(xaAirOptLvVtInvP(r, cx)))) {
    return [sym("if32"), r];
  } else {
    return null;
  }
}

/** Match one operand of an explicit `f32` `l.fma` (raw trace `f32` load or IV-free `f32`): returns `'l`, `('i r)`, or nil. */
// local
function xaAirOptLvVtF32Raw(a: unknown, cx: unknown, lds: unknown): unknown {
  const r = xaAirOptLvURes(a, al_vec_ref(cx, 3n), 0n);
  const fx = al_vec_ref(cx, 1n);
  if ((al_truthy(xaAirOptLicmVarP(r)) && lds.has(nth(1n, r)))) {
    return xaAirOptLvVtLd(nth(1n, r), cx, "f32", lds);
  } else if ((al_truthy(xaAirOptLicmVarP(r)) &&
    al_equal(xaAirOptLicmTypeOf(nth(1n, r), al_vec_ref(fx, 2n)), "f32") &&
    al_truthy(xaAirOptLvVtInvP(r, cx)))) {
    return [sym("i"), r];
  } else {
    return null;
  }
}

/**
 * Value tree of a stored `f32` operand `a`: IV-free `f32` fill, direct/widened-narrowed `f32` copy, single widened
 * `f64` op (`+`/`-`/`*`/`min`/`max`, zero double-rounding on `f32` leaves), or explicit `f32` `l.fma`.
 */
// local
function xaAirOptLvVtF32(a: unknown, cx: unknown, lds: unknown): unknown {
  const r = xaAirOptLvURes(a, al_vec_ref(cx, 3n), 0n);
  const fx = al_vec_ref(cx, 1n);
  const ty = (al_truthy(xaAirOptLicmVarP(r)) ? xaAirOptLicmTypeOf(nth(1n, r), al_vec_ref(fx, 2n)) : null);
  if ((!(al_equal(ty, "f32")))) {
    return null;
  } else if (al_truthy(xaAirOptLvVtInvP(r, cx))) {
    return [sym("i"), r];
  } else if (lds.has(nth(1n, r))) {
    return xaAirOptLvVtLd(nth(1n, r), cx, "f32", lds);
  } else if ((al_equal(xaAirOptLoopDefOp(r, fx), "l.fma") && (xaListLen(xaAirOptLoopDefArgs(r, fx)) === 3n))) {
    const fa = xaAirOptLoopDefArgs(r, fx);
    const x = xaAirOptLvVtF32Raw(nth(0n, fa), cx, lds);
    const y = (al_truthy(x) ? xaAirOptLvVtF32Raw(nth(1n, fa), cx, lds) : null);
    const z = (al_truthy(y) ? xaAirOptLvVtF32Raw(nth(2n, fa), cx, lds) : null);
    if (al_truthy(z)) {
      return [sym("f"), "v.fma", x, y, z];
    } else {
      return null;
    }
  } else if (al_equal(xaAirOptLoopDefOp(r, fx), "l.cvt.f32.f64")) {
    const w = xaAirOptLvURes(head(xaAirOptLoopDefArgs(r, fx)), al_vec_ref(cx, 3n), 0n);
    const wop = (al_truthy(xaAirOptLicmVarP(w)) ? xaAirOptLoopDefOp(w, fx) : "");
    const wa = (al_truthy(xaAirOptLicmVarP(w)) ? xaAirOptLoopDefArgs(w, fx) : null);
    if (al_equal(wop, "l.cvt.f64.f32")) {
      const ld = xaAirOptLvURes(head(wa), al_vec_ref(cx, 3n), 0n);
      if ((al_truthy(xaAirOptLicmVarP(ld)) && lds.has(nth(1n, ld)))) {
        const ll = xaAirOptLvVtLd(nth(1n, ld), cx, "f32", lds);
        if (al_truthy(ll)) {
          return [sym("o"), "v.add", ll, [sym("if32-nz")]];
        } else {
          return null;
        }
      } else if ((al_truthy(xaAirOptLicmVarP(ld)) && al_equal(xaAirOptLoopDefOp(ld, fx), "l.fma"))) {
        return xaAirOptLvVtF32(ld, cx, lds);
      } else {
        return null;
      }
    } else if (((xaListLen(wa) === 2n) &&
      (al_equal(wop, "l.fadd") ||
        al_equal(wop, "l.fsub") ||
        al_equal(wop, "l.fmul") ||
        al_equal(wop, "l.fmin") ||
        al_equal(wop, "l.fmax")))) {
      const vop = xaAirOptLvMapVop(wop, "f32");
      const lx = xaAirOptLvVtF32Leaf(nth(0n, wa), cx, lds);
      const ly0 = xaAirOptLvVtF32Leaf(nth(1n, wa), cx, lds);
      const ly = (
        (pairp(ly0) && al_eq(head(ly0), sym("l")) && (al_equal(vop, "v.min") || al_equal(vop, "v.max")))
          ? [sym("o"), "v.add", ly0, [sym("if32-nz")]]
          : ly0
      );
      if ((al_truthy(vop) && al_truthy(lx) && al_truthy(ly))) {
        return [sym("o"), vop, lx, ly];
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Value tree inside a peeled `i32` (`is-u8 = nil`) or `i8` (`is-u8 = t`) expression of `i64` ops. */
// local
function xaAirOptLvVtSubint(a: unknown, isU8: unknown, tagP: unknown, wrapP: unknown, cx: unknown, lds: unknown, d: bigint): unknown {
  const r = xaAirOptLvURes(a, al_vec_ref(cx, 3n), 0n);
  const fx = al_vec_ref(cx, 1n);
  const ety = (al_truthy(isU8) ? "i8" : "i32");
  if ((d > 10n)) {
    return null;
  } else if (((numberp(xaAirOptLoopImm(r)) ||
      (al_truthy(xaAirOptLicmVarP(r)) &&
        al_equal(xaAirOptLicmTypeOf(nth(1n, r), al_vec_ref(fx, 2n)), "i64"))) &&
    al_truthy(xaAirOptLvVtInvP(r, cx)))) {
    return [((!al_truthy(isU8)) ? sym("ii32") : (al_truthy(wrapP) ? sym("ii8w") : sym("ii8"))), r, tagP];
  } else if ((!al_truthy(xaAirOptLicmVarP(r)))) {
    return null;
  } else {
    const op = xaAirOptLoopDefOp(r, fx);
    const args = xaAirOptLoopDefArgs(r, fx);
    if ((al_truthy(tagP) &&
      al_equal(op, "l.shl") &&
      (xaListLen(args) === 2n) &&
      al_equal(nth(1n, args), [sym("imm-i"), 3n]))) {
      return xaAirOptLvVtSubint(nth(0n, args), isU8, null, wrapP, cx, lds, al_wrap((d + 1n)));
    } else if (((!al_truthy(tagP)) &&
      al_equal(op, (al_truthy(isU8) ? "l.zext" : "l.sext")) &&
      (xaListLen(args) === 2n))) {
      const la = xaAirOptLvURes(nth(1n, args), al_vec_ref(cx, 3n), 0n);
      if (al_truthy(xaAirOptLicmVarP(la))) {
        return xaAirOptLvVtLd(nth(1n, la), cx, ety, lds);
      } else {
        return null;
      }
    } else if ((al_truthy(isU8) &&
      (!al_truthy(wrapP)) &&
      (d === 0n) &&
      al_equal(op, "l.and") &&
      (xaListLen(args) === 2n) &&
      al_truthy((() => {
        const msk = (al_truthy(tagP) ? 2040n : 255n);
        return (al_equal(xaAirOptLoopImm(nth(1n, args)), msk) || al_equal(xaAirOptLoopImm(nth(0n, args)), msk));
      })()))) {
      const msk = (al_truthy(tagP) ? 2040n : 255n);
      const in_ = (al_equal(xaAirOptLoopImm(nth(1n, args)), msk) ? nth(0n, args) : nth(1n, args));
      if (al_equal(xaAirOptLoopDefOp(in_, fx), "l.add")) {
        return xaAirOptLvVtSubint(in_, true, tagP, true, cx, lds, al_wrap((d + 1n)));
      } else {
        return null;
      }
    } else if (((xaListLen(args) === 2n) &&
      (al_equal(op, "l.xor") ||
        al_equal(op, "l.and") ||
        al_equal(op, "l.or") ||
        (al_truthy(isU8) && al_truthy(wrapP) && al_equal(op, "l.add"))))) {
      return xaAirOptLvVtSubintBin(op, args, ety, isU8, tagP, wrapP, cx, lds, d);
    } else {
      return null;
    }
  }
}

/** Mutual helper for binary ops inside `xa-air-opt-lv-vt-subint` (keeps `vt-subint` free of non-tail self-recursion). */
// local
function xaAirOptLvVtSubintBin(op: unknown, args: unknown, ety: unknown, isU8: unknown, tagP: unknown, wrapP: unknown, cx: unknown, lds: unknown, d: bigint): unknown {
  const vop = (al_equal(op, "l.add") ? "v.add" : xaAirOptLvMapVop(op, ety));
  const lx = xaAirOptLvVtSubint(nth(0n, args), isU8, tagP, wrapP, cx, lds, al_wrap((d + 1n)));
  const ly = xaAirOptLvVtSubint(nth(1n, args), isU8, tagP, wrapP, cx, lds, al_wrap((d + 1n)));
  if ((al_truthy(vop) && al_truthy(lx) && al_truthy(ly))) {
    return [sym("o"), vop, lx, ly];
  } else {
    return null;
  }
}

/** Value tree of a stored `i32` or `i8` operand `a`: direct trace load, or `(l.trunc ety x)` (peeling `(l.sar y 3)`). */
// local
function xaAirOptLvVtInt(a: unknown, cx: unknown, ety: unknown, lds: unknown): unknown {
  const r = xaAirOptLvURes(a, al_vec_ref(cx, 3n), 0n);
  const fx = al_vec_ref(cx, 1n);
  const isU8 = al_equal(ety, "i8");
  const ty = (al_truthy(xaAirOptLicmVarP(r)) ? xaAirOptLicmTypeOf(nth(1n, r), al_vec_ref(fx, 2n)) : null);
  if ((!(al_equal(ty, ety)))) {
    return null;
  } else if (lds.has(nth(1n, r))) {
    return xaAirOptLvVtLd(nth(1n, r), cx, ety, lds);
  } else if ((al_equal(xaAirOptLoopDefOp(r, fx), "l.trunc") &&
    (xaListLen(xaAirOptLoopDefArgs(r, fx)) === 2n))) {
    const ta = xaAirOptLvURes(nth(1n, xaAirOptLoopDefArgs(r, fx)), al_vec_ref(cx, 3n), 0n);
    const sarP = (
      al_truthy(xaAirOptLicmVarP(ta))
        ? (
          al_equal(xaAirOptLoopDefOp(ta, fx), "l.sar") &&
          al_equal(nth(1n, xaAirOptLoopDefArgs(ta, fx)), [sym("imm-i"), 3n])
        )
        : null
    );
    const v0 = (al_truthy(sarP) ? nth(0n, xaAirOptLoopDefArgs(ta, fx)) : ta);
    return xaAirOptLvVtSubint(v0, isU8, sarP, null, cx, lds, 0n);
  } else if (al_truthy(xaAirOptLvVtInvP(r, cx))) {
    return [sym("i"), r];
  } else {
    return null;
  }
}

/** Value tree of lane operand `a` for SLP matching over element type `ety`. */
export function xaAirOptLvVt(a: unknown, cx: unknown, ety: unknown, lds: unknown, d: bigint): unknown {
  if (al_equal(ety, "f32")) {
    if ((d === 0n)) {
      return xaAirOptLvVtF32(a, cx, lds);
    } else {
      return null;
    }
  } else if ((al_equal(ety, "i32") || al_equal(ety, "i8"))) {
    if ((d === 0n)) {
      return xaAirOptLvVtInt(a, cx, ety, lds);
    } else {
      return null;
    }
  } else {
    const r = xaAirOptLvURes(a, al_vec_ref(cx, 3n), 0n);
    const fx = al_vec_ref(cx, 1n);
    const ty = (al_truthy(xaAirOptLicmVarP(r)) ? xaAirOptLicmTypeOf(nth(1n, r), al_vec_ref(fx, 2n)) : (numberp(xaAirOptLoopImm(r)) ? "i64" : null));
    const inv = (al_equal(ty, ety) ? ((d < 18n) ? xaAirOptLvVtInvP(r, cx) : null) : null);
    if (((d > 18n) || (!(al_equal(ty, ety))))) {
      return null;
    } else if (al_truthy(inv)) {
      return [sym("i"), r];
    } else if (lds.has(nth(1n, r))) {
      return xaAirOptLvVtLd(nth(1n, r), cx, ety, lds);
    } else {
      return xaAirOptLvVtOp(r, cx, ety, lds, d);
    }
  }
}

/** Arithmetic node case of xa-air-opt-lv-vt. A negative product can only feed a store because it is emitted per lane. */
export function xaAirOptLvVtOp(r: unknown, cx: unknown, ety: unknown, lds: unknown, d: bigint): unknown {
  const ins = xaAirOptLoopDef(nth(1n, r), al_vec_ref(cx, 1n));
  const op = ((ins === null) ? "" : xaAirOptLicmOpstr(xaAirInstOp(ins)));
  const args = ((ins === null) ? null : xaAirInstArgs(ins));
  const vop = (
    (al_equal(ety, "f64") && al_equal(op, "l.fmsub") && (d === 0n))
      ? "l.fmsub"
      : xaAirOptLvMapVop(op, ety)
  );
  const un = al_equal(vop, "v.sqrt");
  const ternary = (al_equal(vop, "v.fma") || al_equal(vop, "l.fmsub"));
  const site = xaAirOptLicmSite(nth(1n, r), al_vec_ref(al_vec_ref(cx, 1n), 2n), al_vec_ref(al_vec_ref(cx, 1n), 0n));
  if (((vop === null) ||
    (!(xaListLen(args) === (al_truthy(un) ? 1n : (al_truthy(ternary) ? 3n : 2n)))) ||
    (site === null) ||
    (!((al_vec_ref(al_vec_ref(cx, 0n), 1n)).has(nth(0n, site)))))) {
    return null;
  } else {
    const x = xaAirOptLvVt(nth(0n, args), cx, ety, lds, al_wrap((d + 1n)));
    const y = (al_truthy(un) ? null : xaAirOptLvVt(nth(1n, args), cx, ety, lds, al_wrap((d + 1n))));
    const z = (al_truthy(ternary) ? xaAirOptLvVt(nth(2n, args), cx, ety, lds, al_wrap((d + 1n))) : null);
    if ((x === null)) {
      return null;
    } else if (al_truthy(un)) {
      return [sym("u"), vop, x];
    } else if ((y === null)) {
      return null;
    } else if (al_truthy(ternary)) {
      if ((z === null)) {
        return null;
      } else {
        return [sym("f"), vop, x, y, z];
      }
    } else {
      return [sym("o"), vop, x, y];
    }
  }
}

/** True when `node` is any SLP invariant leaf (`'i`, `'if32`, `'if32-nz`, `'ii32`, `'ii8`, or `'ii8w`). */
// local
function xaAirOptLvVtInvNodeP(node: unknown): unknown {
  return (
    pairp(node) &&
    (
      al_eq(head(node), sym("i")) ||
      (
        al_eq(head(node), sym("if32")) ||
        (
          al_eq(head(node), sym("if32-nz")) ||
          (
            al_eq(head(node), sym("ii32")) ||
            (al_eq(head(node), sym("ii8")) || al_eq(head(node), sym("ii8w")))
          )
        )
      )
    )
  );
}

/** Dispatch-table invariant payload for an invariant leaf node: operand itself for `'i`, whole node for typed scalars. */
// local
function xaAirOptLvVtInvKey(node: unknown): unknown {
  if (al_eq(head(node), sym("i"))) {
    return nth(1n, node);
  } else {
    return node;
  }
}

/**
 * True when value tree `y` of lane l equals tree `x` of lane 0 with every load's byte position advanced by `eb * l`
 * (worklist `wl` of tree pairs).
 */
export function xaAirOptLvVtEq(wl: unknown, l: bigint, eb: bigint): unknown {
  if ((wl === null)) {
    return true;
  } else {
    const x = head(head(wl));
    const y = tail(head(wl));
    if (((x === null) || (y === null) || (!(al_eq(head(x), head(y)))))) {
      return null;
    } else if (al_truthy(xaAirOptLvVtInvNodeP(x))) {
      if (al_equal(x, y)) {
        return xaAirOptLvVtEq(tail(wl), l, eb);
      } else {
        return null;
      }
    } else if (al_eq(head(x), sym("l"))) {
      if ((al_equal(nth(1n, x), nth(1n, y)) &&
        al_equal(nth(2n, x), nth(2n, y)) &&
        (al_wrap((nth(3n, x) + al_wrap((eb * l)))) === nth(3n, y)) &&
        al_equal(nth(4n, x), nth(4n, y)))) {
        return xaAirOptLvVtEq(tail(wl), l, eb);
      } else {
        return null;
      }
    } else if ((al_eq(head(x), sym("o")) || al_eq(head(x), sym("f")))) {
      if (al_equal(nth(1n, x), nth(1n, y))) {
        const rest = (al_eq(head(x), sym("f")) ? cons(cons(nth(4n, x), nth(4n, y)), tail(wl)) : tail(wl));
        return xaAirOptLvVtEq(cons(cons(nth(2n, x), nth(2n, y)), cons(cons(nth(3n, x), nth(3n, y)), rest)), l, eb);
      } else {
        return null;
      }
    } else if (al_eq(head(x), sym("u"))) {
      if (al_equal(nth(1n, x), nth(1n, y))) {
        return xaAirOptLvVtEq(cons(cons(nth(2n, x), nth(2n, y)), tail(wl)), l, eb);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Load leaves ('l ...) and invariant leaves of the value trees in worklist `wl` (a unary node's missing second child
 * is nil and skipped): returns (loads . invs).
 */
export function xaAirOptLvVtLeaves(wl: unknown, lds: unknown, invs: unknown): unknown {
  if ((wl === null)) {
    return cons(lds, invs);
  } else if ((head(wl) === null)) {
    return xaAirOptLvVtLeaves(tail(wl), lds, invs);
  } else if (al_eq(head(head(wl)), sym("l"))) {
    return xaAirOptLvVtLeaves(tail(wl), cons(head(wl), lds), invs);
  } else if (al_truthy(xaAirOptLvVtInvNodeP(head(wl)))) {
    return xaAirOptLvVtLeaves(tail(wl), lds, cons(xaAirOptLvVtInvKey(head(wl)), invs));
  } else if (al_eq(head(head(wl)), sym("f"))) {
    return xaAirOptLvVtLeaves(append(tail(tail(head(wl))), tail(wl)), lds, invs);
  } else {
    return xaAirOptLvVtLeaves(cons(nth(2n, head(wl)), cons(nth(3n, head(wl)), tail(wl))), lds, invs);
  }
}

/** Store entries `(pos inst ety vterm root cb sc off val idx)` of the trace store records `sts`. */
export function xaAirOptLvSlpEnts(sts: unknown, cx: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return reverse(acc);
  } else {
    const m = xaAirOptLvMem(tail(head(sts)), cx);
    if (((m === null) || (nth(6n, m) === null))) {
      return null;
    } else {
      return xaAirOptLvSlpEnts(tail(sts), cx, cons(cons(head(head(sts)), cons(tail(head(sts)), m)), acc));
    }
  }
}

/** Store entry of `es` with the least byte position (ties keep the earlier one). */
export function xaAirOptLvSlpMin(es: unknown, best: unknown): unknown {
  if ((es === null)) {
    return best;
  } else if ((nth(5n, head(es)) < nth(5n, best))) {
    return xaAirOptLvSlpMin(tail(es), head(es));
  } else {
    return xaAirOptLvSlpMin(tail(es), best);
  }
}

/**
 * Lane map ((cb - c0) / eb -> store entry) when every entry of `es` shares the element type, vector, root, scale and
 * displacement of `first` and the byte positions are distinct multiples of `eb` above c0 within g lanes; else nil.
 */
export function xaAirOptLvSlpLanes(es: unknown, first: unknown, c0: bigint, g: bigint, eb: bigint, m: unknown): unknown {
  if ((es === null)) {
    return m;
  } else {
    const e = head(es);
    const dc = al_wrap((nth(5n, e) - c0));
    const k = al_wrap(al_div(dc, eb));
    if (((!(al_wrap((k * eb)) === dc)) ||
      (k < 0n) ||
      (k >= g) ||
      m.has(k) ||
      (!(al_equal(nth(2n, e), nth(2n, first)))) ||
      (!(al_equal(nth(3n, e), nth(3n, first)))) ||
      (!(al_equal(nth(4n, e), nth(4n, first)))) ||
      (!(al_equal(nth(6n, e), nth(6n, first)))))) {
      return null;
    } else {
      return xaAirOptLvSlpLanes(tail(es), first, c0, g, eb, mapPut(m, k, e));
    }
  }
}

/** Value trees of lanes l..g-1, each checked against lane 0's tree `t0` advanced by its lane: returns all trees or nil. */
export function xaAirOptLvSlpTrees(lanes: unknown, l: bigint, g: bigint, eb: bigint, cx: unknown, ety: unknown, lds: unknown, t0: unknown, acc: unknown): unknown {
  if ((l >= g)) {
    return acc;
  } else {
    const tl = xaAirOptLvVt(nth(8n, (lanes.get(l) ?? null)), cx, ety, lds, 0n);
    if (((!(tl === null)) && al_truthy(xaAirOptLvVtEq([cons(t0, tl)], l, eb)))) {
      return xaAirOptLvSlpTrees(lanes, al_wrap((l + 1n)), g, eb, cx, ety, lds, t0, cons(tl, acc));
    } else {
      return null;
    }
  }
}

/** True when no store entry of `es` before trace position `pos` writes byte position `c`. */
export function xaAirOptLvSlpUnwrittenP(es: unknown, pos: bigint, c: bigint): unknown {
  if ((es === null)) {
    return true;
  } else if (((nth(0n, head(es)) < pos) && (nth(5n, head(es)) === c))) {
    return null;
  } else {
    return xaAirOptLvSlpUnwrittenP(tail(es), pos, c);
  }
}

/** Same-vector screen of load leaf `x` against the lane group `gr` (#(g lanes dterm droot trees es c0 early)). */
export function xaAirOptLvMsSameP(x: unknown, gr: unknown, mode: unknown, u: bigint, eb: bigint): unknown {
  const e = head(al_vec_ref(gr, 5n));
  const dc = al_wrap((al_vec_ref(gr, 6n) - nth(3n, x)));
  const k = al_wrap(al_div(dc, eb));
  return (
    al_equal(nth(2n, x), al_vec_ref(gr, 3n))
      ? (
        (al_wrap((k * eb)) === dc)
          ? (al_eq(mode, sym("u")) ? xaAirOptLvSlpUnwrittenP(al_vec_ref(gr, 5n), nth(6n, x), nth(3n, x)) : (al_eq(mode, sym("s2")) ? (
            al_truthy(xaAirOptLvSlpUnwrittenP(al_vec_ref(gr, 5n), nth(6n, x), nth(3n, x)))
              ? al_bool((!((k >= 1n) && (k < al_wrap((2n * u))))))
              : null
          ) : al_bool((!(((k >= 1n) && (k < u)) || ((k === 0n) && (nth(6n, x) > nth(0n, e))))))))
          : null
      )
      : null
  );
}

/** Vector pair list `ps` with the unordered pair (a . b) added unless present. */
export function xaAirOptLvPairPlus(a: unknown, b: unknown, ps: unknown): unknown {
  if ((al_truthy(xaAirOptLvMemOpP(cons(a, b), ps)) || al_truthy(xaAirOptLvMemOpP(cons(b, a), ps)))) {
    return ps;
  } else {
    return cons(cons(a, b), ps);
  }
}

/**
 * Same-vector runtime non-overlap guard record `('noov d-idx d-sc d-off l-idx l-sc l-off wbytes lbef)` for a single-latch
 * `'s` load `x` reading group `gr`'s vector at a distinct root advancing `eb` bytes/iter; nil when unsupported.
 */
// local
function xaAirOptLvMsNoov(x: unknown, gr: unknown, eb: bigint, vf: bigint): unknown {
  const e = head(al_vec_ref(gr, 5n));
  const wbytes = al_wrap((al_wrap((2n * vf)) * eb));
  if (((wbytes > 0n) && (!(nth(9n, e) === null)) && (!(nth(7n, x) === null)))) {
    return [
      sym("noov"),
      nth(9n, e),
      nth(6n, e),
      nth(7n, e),
      nth(7n, x),
      nth(4n, x),
      nth(5n, x),
      wbytes,
      al_bool((nth(6n, x) < nth(0n, e)))
    ];
  } else {
    return null;
  }
}

/**
 * Load leaf `x` against the lane groups `gs`: a group whose vector it reads must pass xa-air-opt-lv-ms-same-p (or emit
 * a `'noov` runtime offset guard on `'s`), every other group's vector is paired for a dispatch inequality test.
 */
export function xaAirOptLvMsX(x: unknown, gs: unknown, mode: unknown, u: bigint, eb: bigint, vf: bigint, ps: unknown): unknown {
  if ((gs === null)) {
    return ps;
  } else if (al_equal(nth(1n, x), al_vec_ref(head(gs), 2n))) {
    if (al_truthy(xaAirOptLvMsSameP(x, head(gs), mode, u, eb))) {
      return xaAirOptLvMsX(x, tail(gs), mode, u, eb, vf, ps);
    } else if (al_eq(mode, sym("s"))) {
      const nv = xaAirOptLvMsNoov(x, head(gs), eb, vf);
      if ((nv === null)) {
        return sym("no");
      } else {
        return xaAirOptLvMsX(x, tail(gs), mode, u, eb, vf, (al_truthy(xaAirOptLvMemOpP(nv, ps)) ? ps : cons(nv, ps)));
      }
    } else {
      return sym("no");
    }
  } else {
    return xaAirOptLvMsX(x, tail(gs), mode, u, eb, vf, xaAirOptLvPairPlus([sym("var"), nth(1n, al_vec_ref(head(gs), 2n))], [sym("var"), nth(1n, nth(1n, x))], ps));
  }
}

/** Alias and coverage screen of the load leaves `ls` against the lane groups `gs` (xa-air-opt-lv-ms-x). */
export function xaAirOptLvMsAlias(ls: unknown, gs: unknown, mode: unknown, cx: unknown, c: bigint, u: bigint, eb: bigint, vf: bigint, chk: unknown, poss: unknown, ps: unknown): unknown {
  if ((ls === null)) {
    return cons(poss, ps);
  } else {
    const x = head(ls);
    const ok = (al_eq(mode, sym("u")) ? al_bool(chk.has(xaAirOptLvSlpIdxKey(nth(7n, x), al_vec_ref(cx, 3n), al_vec_ref(cx, 1n)))) : (al_eq(mode, sym("s2")) ? al_equal(xaAirOptLvDv(nth(2n, x), cx, c, 0n), al_wrap((2n * eb))) : al_equal(xaAirOptLvDv(nth(2n, x), cx, c, 0n), eb)));
    const p2 = (al_truthy(ok) ? xaAirOptLvMsX(x, gs, mode, u, eb, vf, ps) : sym("no"));
    if (al_eq(p2, sym("no"))) {
      return null;
    } else {
      return xaAirOptLvMsAlias(tail(ls), gs, mode, cx, c, u, eb, vf, chk, mapPut(poss, nth(6n, x), true), p2);
    }
  }
}

/**
 * Inequality pairs `ps` extended with every pair of lane-group vectors (`rest` the groups after the first of `gs`):
 * 'no when two groups store the same vector, which a dispatch could not order.
 */
export function xaAirOptLvMsGpairs(gs: unknown, rest: unknown, ps: unknown): unknown {
  if ((gs === null)) {
    return ps;
  } else if ((rest === null)) {
    return xaAirOptLvMsGpairs(tail(gs), (pairp(tail(gs)) ? tail(tail(gs)) : null), ps);
  } else if (al_equal(al_vec_ref(head(gs), 2n), al_vec_ref(head(rest), 2n))) {
    return sym("no");
  } else {
    return xaAirOptLvMsGpairs(gs, tail(rest), xaAirOptLvPairPlus([sym("var"), nth(1n, al_vec_ref(head(gs), 2n))], [sym("var"), nth(1n, al_vec_ref(head(rest), 2n))], ps));
  }
}

/** Value trees of every lane group of `gs`, appended in group order. */
export function xaAirOptLvMsTrees(gs: unknown, acc: unknown): unknown {
  if ((gs === null)) {
    return acc;
  } else {
    return xaAirOptLvMsTrees(tail(gs), append(acc, al_vec_ref(head(gs), 4n)));
  }
}

/** True when a load leaf of `ls` reads vector `dterm`. */
export function xaAirOptLvMsLdP(ls: unknown, dterm: unknown): unknown {
  if ((ls === null)) {
    return null;
  } else if (al_equal(nth(1n, head(ls)), dterm)) {
    return true;
  } else {
    return xaAirOptLvMsLdP(tail(ls), dterm);
  }
}

/**
 * Lane groups `gs` with field 7 set: true when a single-latch group's vector no later group's value trees load, so
 * its stores may follow its own values at once (other vectors are proven distinct); two-latch groups store last.
 */
export function xaAirOptLvMsEarly(gs: unknown, mode: unknown, acc: unknown): unknown {
  if ((gs === null)) {
    return reverse(acc);
  } else {
    const gr = head(gs);
    const ok = (
      al_eq(mode, sym("s")) &&
      al_bool((!(al_truthy(xaAirOptLvMsLdP(head(xaAirOptLvVtLeaves(xaAirOptLvMsTrees(tail(gs), null), null, null)), al_vec_ref(gr, 2n))))))
    );
    return xaAirOptLvMsEarly(tail(gs), mode, cons(
      [
        al_vec_ref(gr, 0n),
        al_vec_ref(gr, 1n),
        al_vec_ref(gr, 2n),
        al_vec_ref(gr, 3n),
        al_vec_ref(gr, 4n),
        al_vec_ref(gr, 5n),
        al_vec_ref(gr, 6n),
        ok
      ],
      acc
    ));
  }
}

/** Invariant first operands (deduplicated) of the `v.add`/`v.mul` nodes of the value trees in worklist `wl`. */
export function xaAirOptLvNnScan(wl: unknown, acc: unknown): unknown {
  if ((wl === null)) {
    return acc;
  } else if ((head(wl) === null)) {
    return xaAirOptLvNnScan(tail(wl), acc);
  } else if (al_eq(head(head(wl)), sym("o"))) {
    const x = head(wl);
    const a = nth(2n, x);
    const hit = (
      (al_equal(nth(1n, x), "v.add") || al_equal(nth(1n, x), "v.mul")) &&
      (al_eq(head(a), sym("i")) && al_bool((!(al_truthy(xaAirOptLvMemOpP(nth(1n, a), acc))))))
    );
    return xaAirOptLvNnScan(cons(nth(2n, x), cons(nth(3n, x), tail(wl))), (al_truthy(hit) ? cons(nth(1n, a), acc) : acc));
  } else if (al_eq(head(head(wl)), sym("u"))) {
    return xaAirOptLvNnScan(cons(nth(2n, head(wl)), tail(wl)), acc);
  } else {
    return xaAirOptLvNnScan(tail(wl), acc);
  }
}

/** Plan #(ety u groups pairs invs mode nn) of the lane groups `gs` (nil on failure) whose load leaves pass the alias. */
export function xaAirOptLvMsPlan(gs: unknown, ety: unknown, u: bigint, mode: unknown, cx: unknown, c: bigint, chk: unknown, lds: unknown): unknown {
  const eb = xaAirOptLvEb(ety);
  const vf = xaAirOptLvVf(ety);
  const ts = (((gs === null) || (eb <= 0n)) ? null : xaAirOptLvMsTrees(gs, null));
  const lv = ((ts === null) ? null : xaAirOptLvVtLeaves(ts, null, null));
  const gp = ((ts === null) ? sym("no") : xaAirOptLvMsGpairs(gs, tail(gs), null));
  const al = (
    al_eq(gp, sym("no"))
      ? null
      : xaAirOptLvMsAlias(head(lv), gs, mode, cx, c, u, eb, vf, chk, new Map(), gp)
  );
  if (((al === null) || (!(al_len(head(al)) === al_len(lds))))) {
    return null;
  } else {
    return [
      ety,
      u,
      xaAirOptLvMsEarly(gs, mode, null),
      tail(al),
      tail(lv),
      mode,
      ((al_equal(ety, "f64") || al_equal(ety, "f32")) ? xaAirOptLvNnScan(ts, null) : null)
    ];
  }
}

/** Canonical bounds-check key for `op`: normalizes `(l.val.bits v)` of a non-pointer `v` to `"vb:<v>"`. */
export function xaAirOptLvSlpIdxKey(op: unknown, pb: unknown, fx: unknown): unknown {
  const da = (al_equal(xaAirOptLoopDefOp(op, fx), "l.val.bits") ? xaAirOptLoopDefArgs(op, fx) : null);
  const v = ((pairp(da) && (tail(da) === null)) ? xaAirOptLvURes(head(da), pb, 0n) : null);
  if ((al_truthy(xaAirOptLicmVarP(v)) && al_truthy(xaAirOptBwNonptrP(nth(1n, v), fx)))) {
    return ("vb:" + nth(1n, v));
  } else {
    return al_str(op);
  }
}

/** Map of the resolved index operands (canonicalized keys) of the bounds checks among `chks`. */
export function xaAirOptLvSlpChk(chks: unknown, pb: unknown, fx: unknown, m: unknown): unknown {
  if ((chks === null)) {
    return m;
  } else if (al_eq(head(head(chks)), sym("b"))) {
    return xaAirOptLvSlpChk(tail(chks), pb, fx, mapPut(m, xaAirOptLvSlpIdxKey(xaAirOptLvURes(nth(1n, head(chks)), pb, 0n), pb, fx), true));
  } else {
    return xaAirOptLvSlpChk(tail(chks), pb, fx, m);
  }
}

/** True when the index of every store entry of `es` is a checked index of `chk`. */
export function xaAirOptLvSlpStChkP(es: unknown, chk: unknown, pb: unknown, fx: unknown): unknown {
  if ((es === null)) {
    return true;
  } else if (chk.has(xaAirOptLvSlpIdxKey(nth(9n, head(es)), pb, fx))) {
    return xaAirOptLvSlpStChkP(tail(es), chk, pb, fx);
  } else {
    return null;
  }
}

/** True when operand `a` is in the list `xs`. */
export function xaAirOptLvMemOpP(a: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(a, head(xs))) {
    return true;
  } else {
    return xaAirOptLvMemOpP(a, tail(xs));
  }
}

/**
 * Store entries `es` (in trace order) partitioned by element type, vector, root, scale and displacement into
 * lane-group candidates, in first-seen order (`keys` reversed), entries in trace order.
 */
export function xaAirOptLvSlpPart(es: unknown, keys: unknown, m: unknown): unknown {
  if ((es === null)) {
    return xaAirOptLvSlpPartOut(keys, m, null);
  } else {
    const e = head(es);
    const k = al_str([nth(2n, e), nth(3n, e), nth(4n, e), nth(6n, e)]);
    return xaAirOptLvSlpPart(tail(es), (m.has(k) ? keys : cons(k, keys)), mapPut(m, k, cons(e, (m.get(k) ?? null))));
  }
}

/** Partitions of `m` for the reversed key list `rk`, returned in first-seen order with entries in trace order. */
export function xaAirOptLvSlpPartOut(rk: unknown, m: unknown, acc: unknown): unknown {
  if ((rk === null)) {
    return acc;
  } else {
    return xaAirOptLvSlpPartOut(tail(rk), m, cons(reverse((m.get(head(rk)) ?? null)), acc));
  }
}

/** Lane groups #(g lanes dterm droot trees es c0 early) of the store partitions `ps` of a two-latch trace. */
export function xaAirOptLvSlpGbuild(ps: unknown, cx: unknown, ety: unknown, lds: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const eb = xaAirOptLvEb(ety);
    const vf = xaAirOptLvVf(ety);
    const es = head(ps);
    const g = xaListLen(es);
    const first = xaAirOptLvSlpMin(tail(es), head(es));
    const lanes = (
      ((eb > 0n) &&
        (g >= vf) &&
        (g <= al_wrap((8n * vf))) &&
        (al_mod(g, vf) === 0n) &&
        al_equal(nth(2n, first), ety))
        ? xaAirOptLvSlpLanes(es, first, nth(5n, first), g, eb, new Map())
        : null
    );
    const t0 = ((lanes === null) ? null : xaAirOptLvVt(nth(8n, (lanes.get(0n) ?? null)), cx, ety, lds, 0n));
    const ts = ((t0 === null) ? null : xaAirOptLvSlpTrees(lanes, 1n, g, eb, cx, ety, lds, t0, [t0]));
    if ((ts === null)) {
      return null;
    } else {
      return xaAirOptLvSlpGbuild(tail(ps), cx, ety, lds, cons([g, lanes, nth(3n, first), nth(4n, first), ts, es, nth(5n, first), null], acc));
    }
  }
}

/** SLP plan (xa-air-opt-lv-ms-plan) of a two-latch trace with walk state `ws`. */
export function xaAirOptLvSlpPlan(ws: unknown, cx: unknown): unknown {
  const es = xaAirOptLvSlpEnts(reverse(al_vec_ref(ws, 4n)), cx, null);
  const chk = xaAirOptLvSlpChk(al_vec_ref(ws, 5n), al_vec_ref(ws, 1n), al_vec_ref(cx, 1n), new Map());
  const ety = (pairp(es) ? nth(2n, head(es)) : "");
  const ps = (
    (pairp(es) && al_truthy(xaAirOptLvSlpStChkP(es, chk, al_vec_ref(ws, 1n), al_vec_ref(cx, 1n))))
      ? xaAirOptLvSlpPart(es, null, new Map())
      : null
  );
  const gs = (
    (pairp(ps) && (xaListLen(ps) <= 4n))
      ? xaAirOptLvSlpGbuild(ps, cx, ety, al_vec_ref(ws, 3n), null)
      : null
  );
  return xaAirOptLvMsPlan(gs, ety, 0n, sym("u"), cx, 0n, chk, al_vec_ref(ws, 3n));
}

/** Byte offset `idx * sc + off` of renamed element index `idx` (`sc` 1, 4, or 8): returns (opnd . ms). */
export function xaAirOptLvSvBoff(idx: unknown, sc: bigint, off: bigint, env: unknown, pb: unknown, ms: unknown, fx: unknown): unknown {
  const ri = xaAirOptSubstOp(xaAirOptLvURes(idx, pb, 0n), env);
  const sh = ((sc === 8n) ? xaAirOptLoopEmit(ms, "lv_sh", "i64", "l.shl", [ri, [sym("imm-i"), 3n]], fx) : ((sc === 4n) ? xaAirOptLoopEmit(ms, "lv_s4", "i64", "l.shl", [ri, [sym("imm-i"), 2n]], fx) : cons(ri, ms)));
  return xaAirOptLoopEmit(tail(sh), "lv_bo", "i64", "l.add", [head(sh), [sym("imm-i"), off]], fx);
}

/** Rematerializable `f64` constant descriptor `('bc imm-i)` or `('dl imm-data off)` for in-body broadcast, else nil. */
// local
function xaAirOptLvKcInfo(op: unknown, fx: unknown): unknown {
  const ins = (al_truthy(xaAirOptLicmVarP(op)) ? xaAirOptLoopDef(nth(1n, op), fx) : null);
  const iop = ((ins === null) ? "" : xaAirOptLicmOpstr(xaAirInstOp(ins)));
  const ia = ((ins === null) ? null : xaAirInstArgs(ins));
  if ((al_equal(iop, "l.bitcast") &&
    (xaListLen(ia) === 2n) &&
    pairp(nth(1n, ia)) &&
    al_eq(head(nth(1n, ia)), sym("imm-i")))) {
    return [sym("bc"), nth(1n, ia)];
  } else if ((al_equal(iop, "l.load") &&
    (xaListLen(ia) === 3n) &&
    al_truthy(xaAirOptLicmVarP(nth(1n, ia))) &&
    numberp(xaAirOptLoopImm(nth(2n, ia))))) {
    const di = xaAirOptLoopDef(nth(1n, nth(1n, ia)), fx);
    const da = (
      ((!(di === null)) && al_equal(xaAirOptLicmOpstr(xaAirInstOp(di)), "h.const"))
        ? xaAirInstArgs(di)
        : null
    );
    if ((pairp(da) && (tail(da) === null) && pairp(head(da)) && al_eq(head(head(da)), sym("imm-data")))) {
      return [sym("dl"), head(da), nth(2n, ia)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Emit in-body scalar constant + `v.broadcast` for descriptor `kc` (`('bc imm)` or `('dl data off)`): returns `(op . ms)`. */
// local
function xaAirOptLvSvKc(kc: unknown, vty: unknown, ms: unknown, fx: unknown): unknown {
  const sc = (
    al_eq(head(kc), sym("bc"))
      ? xaAirOptLoopEmit(ms, "lv_kf", "f64", "l.bitcast", [[sym("imm-type"), "f64"], nth(1n, kc)], fx)
      : (() => {
        const dc = xaAirOptLoopEmit(ms, "lv_kd", "val", "h.const", [nth(1n, kc)], fx);
        return xaAirOptLoopEmit(
          tail(dc),
          "lv_kl",
          "f64",
          "l.load",
          [[sym("imm-type"), "f64"], head(dc), nth(2n, kc)],
          fx
        );
      })()
  );
  return xaAirOptLoopEmit(tail(sc), "lv_kv", vty, "v.broadcast", [[sym("imm-type"), vty], head(sc)], fx);
}

/** Vector value of lane operand `a` for the sub-group that starts at its lane. */
export function xaAirOptLvSv(a: unknown, cx: unknown, env: unknown, bm: unknown, lds: unknown, vty: unknown, ms: unknown, d: bigint): unknown {
  const r = xaAirOptLvURes(a, al_vec_ref(cx, 3n), 0n);
  const fx = al_vec_ref(cx, 1n);
  const key = al_str(r);
  if ((d > 20n)) {
    return null;
  } else if (bm.has(key)) {
    return cons((bm.get(key) ?? null), ms);
  } else if (bm.has(("kc:" + key))) {
    return xaAirOptLvSvKc((bm.get(("kc:" + key)) ?? null), vty, ms, fx);
  } else if ((!al_truthy(xaAirOptLicmVarP(r)))) {
    return null;
  } else if ((al_vec_ref(ms, 2n)).has(nth(1n, r))) {
    return cons(((al_vec_ref(ms, 2n)).get(nth(1n, r)) ?? null), ms);
  } else {
    const e = (
      lds.has(nth(1n, r))
        ? (() => {
          const args = xaAirInstArgs(tail((lds.get(nth(1n, r)) ?? null)));
          const bo = xaAirOptLvSvBoff(nth(2n, args), xaAirOptLoopImm(nth(3n, args)), xaAirOptLoopImm(nth(4n, args)), env, al_vec_ref(cx, 3n), ms, fx);
          const vb = xaAirOptSubstOp(xaAirOptLvURes(nth(1n, args), al_vec_ref(cx, 3n), 0n), env);
          return xaAirOptLoopEmit(tail(bo), "lv_vl", vty, "v.load", [[sym("imm-type"), vty], vb, head(bo)], fx);
        })()
        : xaAirOptLvSvOp(r, cx, env, bm, lds, vty, ms, d)
    );
    if ((e === null)) {
      return null;
    } else {
      return cons(
        head(e),
        [
          al_vec_ref(tail(e), 0n),
          al_vec_ref(tail(e), 1n),
          mapPut(al_vec_ref(tail(e), 2n), nth(1n, r), head(e))
        ]
      );
    }
  }
}

/** Unary-, binary-, and ternary-op case of xa-air-opt-lv-sv (evaluates `v.fma` arg 2 first so Horner chains need <= 4 YMMs). */
export function xaAirOptLvSvOp(r: unknown, cx: unknown, env: unknown, bm: unknown, lds: unknown, vty: unknown, ms: unknown, d: bigint): unknown {
  const ins = xaAirOptLoopDef(nth(1n, r), al_vec_ref(cx, 1n));
  const args = ((ins === null) ? null : xaAirInstArgs(ins));
  const vop = ((ins === null) ? null : xaAirOptLvMapVop(xaAirOptLicmOpstr(xaAirInstOp(ins)), nth(1n, vty)));
  const un = al_equal(vop, "v.sqrt");
  const ternary = al_equal(vop, "v.fma");
  const ok = (
    al_bool((!(vop === null))) &&
    al_bool((xaListLen(args) === (al_truthy(un) ? 1n : (al_truthy(ternary) ? 3n : 2n))))
  );
  if ((!al_truthy(ok))) {
    return null;
  } else if (al_truthy(ternary)) {
    const z = xaAirOptLvSv(nth(2n, args), cx, env, bm, lds, vty, ms, al_wrap((d + 1n)));
    const x = (
      al_truthy(z)
        ? xaAirOptLvSv(nth(0n, args), cx, env, bm, lds, vty, tail(z), al_wrap((d + 1n)))
        : null
    );
    const y = (
      al_truthy(x)
        ? xaAirOptLvSv(nth(1n, args), cx, env, bm, lds, vty, tail(x), al_wrap((d + 1n)))
        : null
    );
    if ((y === null)) {
      return null;
    } else {
      return xaAirOptLoopEmit(tail(y), "lv_vo", vty, vop, [head(x), head(y), head(z)], al_vec_ref(cx, 1n));
    }
  } else {
    const cm = ((!al_truthy(un)) ? xaAirOptLvSvCommP(nth(0n, args), vop, cx, bm, vty) : null);
    const rb = (
      ((!al_truthy(un)) && (!al_truthy(cm)))
        ? xaAirOptLvSvRebc(nth(0n, args), cx, env, bm, vty, ms)
        : null
    );
    const x = (al_truthy(cm) ? xaAirOptLvSv(nth(1n, args), cx, env, bm, lds, vty, ms, al_wrap((d + 1n))) : ((!(rb === null)) ? rb : xaAirOptLvSv(nth(0n, args), cx, env, bm, lds, vty, ms, al_wrap((d + 1n)))));
    const y = (((x === null) || al_truthy(un)) ? x : (al_truthy(cm) ? xaAirOptLvSv(nth(0n, args), cx, env, bm, lds, vty, tail(x), al_wrap((d + 1n))) : xaAirOptLvSv(nth(1n, args), cx, env, bm, lds, vty, tail(x), al_wrap((d + 1n)))));
    if ((y === null)) {
      return null;
    } else {
      return xaAirOptLoopEmit(
        tail(y),
        "lv_vo",
        vty,
        vop,
        (al_truthy(un) ? [head(x)] : [head(x), head(y)]),
        al_vec_ref(cx, 1n)
      );
    }
  }
}

/** Pack the three vector inputs of a store-root FMSUB for ordered, fused lane stores. */
export function xaAirOptLvSvFmsub(args: unknown, cx: unknown, env: unknown, bm: unknown, lds: unknown, vty: unknown, ms: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return cons(cons(sym("fmsub"), reverse(acc)), ms);
  } else {
    const r = xaAirOptLvSv(head(args), cx, env, bm, lds, vty, ms, 1n);
    if ((r === null)) {
      return null;
    } else {
      return xaAirOptLvSvFmsub(tail(args), cx, env, bm, lds, vty, tail(r), cons(head(r), acc));
    }
  }
}

/** True when the body may compute `a vop b` as `b vop a` with the hoisted broadcast of the invariant. */
export function xaAirOptLvSvCommP(a: unknown, vop: unknown, cx: unknown, bm: unknown, vty: unknown): unknown {
  const key = al_str(xaAirOptLvURes(a, al_vec_ref(cx, 3n), 0n));
  return (
    bm.has("cm")
      ? (
        bm.has(key)
          ? (
            (al_equal(nth(1n, vty), "f64") || al_equal(nth(1n, vty), "f32"))
              ? ((al_equal(vop, "v.add") || al_equal(vop, "v.mul")) && al_bool(bm.has(("nn:" + key))))
              : (
                al_equal(vop, "v.add") ||
                (al_equal(vop, "v.and") || (al_equal(vop, "v.or") || al_equal(vop, "v.xor")))
              )
          )
          : null
      )
      : null
  );
}

/**
 * Emit vector value directly from a parsed `f32`/`i32`/`i8` value tree `node`, memoizing trace loads by load name in
 * `ms[2]` so multi-store bodies share loads across stores. Returns `(opnd . ms)` or nil.
 */
// local
function xaAirOptLvSvTree(node: unknown, cx: unknown, env: unknown, bm: unknown, lds: unknown, vty: unknown, ms: unknown, d: bigint): unknown {
  const fx = al_vec_ref(cx, 1n);
  if (((node === null) || (d > 12n))) {
    return null;
  } else if (al_truthy(xaAirOptLvVtInvNodeP(node))) {
    const key = al_str(xaAirOptLvVtInvKey(node));
    if (bm.has(key)) {
      return cons((bm.get(key) ?? null), ms);
    } else {
      return null;
    }
  } else if (al_eq(head(node), sym("l"))) {
    const lnm = nth(8n, node);
    if ((al_vec_ref(ms, 2n)).has(lnm)) {
      return cons(((al_vec_ref(ms, 2n)).get(lnm) ?? null), ms);
    } else if ((!lds.has(lnm))) {
      return null;
    } else {
      const args = xaAirInstArgs(tail((lds.get(lnm) ?? null)));
      const bo = xaAirOptLvSvBoff(nth(2n, args), xaAirOptLoopImm(nth(3n, args)), xaAirOptLoopImm(nth(4n, args)), env, al_vec_ref(cx, 3n), ms, fx);
      const vb = xaAirOptSubstOp(xaAirOptLvURes(nth(1n, args), al_vec_ref(cx, 3n), 0n), env);
      const e = xaAirOptLoopEmit(tail(bo), "lv_vl", vty, "v.load", [[sym("imm-type"), vty], vb, head(bo)], fx);
      return cons(
        head(e),
        [al_vec_ref(tail(e), 0n), al_vec_ref(tail(e), 1n), mapPut(al_vec_ref(tail(e), 2n), lnm, head(e))]
      );
    }
  } else if ((al_eq(head(node), sym("f")) || al_eq(head(node), sym("o")))) {
    return xaAirOptLvSvTreeOp(node, cx, env, bm, lds, vty, ms, d);
  } else {
    return null;
  }
}

/** Mutual helper for `'f` and `'o` nodes of `xa-air-opt-lv-sv-tree` (keeps `sv-tree` free of non-tail self-recursion). */
// local
function xaAirOptLvSvTreeOp(node: unknown, cx: unknown, env: unknown, bm: unknown, lds: unknown, vty: unknown, ms: unknown, d: bigint): unknown {
  const fx = al_vec_ref(cx, 1n);
  if (al_eq(head(node), sym("f"))) {
    const rx = xaAirOptLvSvTree(nth(2n, node), cx, env, bm, lds, vty, ms, al_wrap((d + 1n)));
    const ry = (
      al_truthy(rx)
        ? xaAirOptLvSvTree(nth(3n, node), cx, env, bm, lds, vty, tail(rx), al_wrap((d + 1n)))
        : null
    );
    const rz = (
      al_truthy(ry)
        ? xaAirOptLvSvTree(nth(4n, node), cx, env, bm, lds, vty, tail(ry), al_wrap((d + 1n)))
        : null
    );
    if (al_truthy(rz)) {
      return xaAirOptLoopEmit(tail(rz), "lv_vo", vty, nth(1n, node), [head(rx), head(ry), head(rz)], fx);
    } else {
      return null;
    }
  } else {
    const vop = nth(1n, node);
    const nx = nth(2n, node);
    const ny = nth(3n, node);
    const xkey = (al_truthy(xaAirOptLvVtInvNodeP(nx)) ? al_str(xaAirOptLvVtInvKey(nx)) : "");
    const cm = (
      al_truthy(xaAirOptLvVtInvNodeP(nx))
        ? (
          bm.has("cm")
            ? (
              bm.has(xkey)
                ? (
                  al_equal(nth(1n, vty), "f32")
                    ? ((al_equal(vop, "v.add") || al_equal(vop, "v.mul")) && al_bool(bm.has(("nn:" + xkey))))
                    : (
                      al_equal(vop, "v.add") ||
                      (al_equal(vop, "v.and") || (al_equal(vop, "v.or") || al_equal(vop, "v.xor")))
                    )
                )
                : null
            )
            : null
        )
        : null
    );
    const r0 = xaAirOptLvSvTree((al_truthy(cm) ? ny : nx), cx, env, bm, lds, vty, ms, al_wrap((d + 1n)));
    const r1 = (
      al_truthy(r0)
        ? xaAirOptLvSvTree((al_truthy(cm) ? nx : ny), cx, env, bm, lds, vty, tail(r0), al_wrap((d + 1n)))
        : null
    );
    if (al_truthy(r1)) {
      return xaAirOptLoopEmit(tail(r1), "lv_vo", vty, vop, [head(r0), head(r1)], fx);
    } else {
      return null;
    }
  }
}

/** In-body `v.broadcast` of an invariant first operand `a` that is a header parameter or an outside value. */
export function xaAirOptLvSvRebc(a: unknown, cx: unknown, env: unknown, bm: unknown, vty: unknown, ms: unknown): unknown {
  const fx = al_vec_ref(cx, 1n);
  const r = xaAirOptLvURes(a, al_vec_ref(cx, 3n), 0n);
  const nm = (al_truthy(xaAirOptLicmVarP(r)) ? nth(1n, r) : "");
  const site = (
    al_truthy(xaAirOptLicmVarP(r))
      ? xaAirOptLicmSite(nm, al_vec_ref(fx, 2n), al_vec_ref(fx, 0n))
      : null
  );
  const invOk = (
    pairp(site) &&
    (
      al_bool(bm.has(al_str(r))) &&
      (
        al_bool((!((al_vec_ref(al_vec_ref(cx, 0n), 1n)).has(nth(0n, site))))) ||
        al_bool((al_vec_ref(cx, 6n)).has(nm))
      )
    )
  );
  if (al_truthy(invOk)) {
    return xaAirOptLoopEmit(
      ms,
      "lv_vr",
      vty,
      "v.broadcast",
      [[sym("imm-type"), vty], xaAirOptSubstOp(r, env)],
      fx
    );
  } else {
    return null;
  }
}

/** Trace items kept by an SLP body from the item list `items` in trace order. */
export function xaAirOptLvSlpKeep(items: unknown, dropped: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    const it = head(items);
    const ins = tail(it);
    const ds = xaAirInstDsts(ins);
    const iop = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const fconst = (
      pairp(ds) &&
      (
        (al_equal(nth(1n, head(ds)), "f64") || al_equal(nth(1n, head(ds)), "f32")) &&
        (al_equal(iop, "l.bitcast") || al_equal(iop, "l.load"))
      )
    );
    const ok = (
      al_eq(head(it), sym("emit")) &&
      (
        al_bool((!al_truthy(fconst))) &&
        al_bool((!(al_truthy(xaAirOptLvUsesAnyP(xaAirInstArgs(ins), dropped)))))
      )
    );
    if (al_truthy(ok)) {
      return xaAirOptLvSlpKeep(tail(items), dropped, cons(ins, acc));
    } else {
      return xaAirOptLvSlpKeep(tail(items), xaAirOptLvPutDs(ds, dropped), acc);
    }
  }
}

/** True when an operand list names a variable of the map `m`. */
export function xaAirOptLvUsesAnyP(args: unknown, m: unknown): unknown {
  if ((args === null)) {
    return null;
  } else if ((al_truthy(xaAirOptLicmVarP(head(args))) && m.has(nth(1n, head(args))))) {
    return true;
  } else {
    return xaAirOptLvUsesAnyP(tail(args), m);
  }
}

/** The map `m` with every destination name of `ds` added. */
export function xaAirOptLvPutDs(ds: unknown, m: unknown): unknown {
  if ((ds === null)) {
    return m;
  } else {
    return xaAirOptLvPutDs(tail(ds), mapPut(m, nth(0n, head(ds)), true));
  }
}

/**
 * Materialize and guard one invariant payload of `invs` (`'if32`, `'if32-nz`, `'ii32`, `'ii8`, `'ii8w`, or plain
 * operand): returns `(list scalar-op conds ms nn-p)` or nil.
 */
// local
function xaAirOptLvSlpInvOne(inv: unknown, cx: unknown, ms: unknown, conds: unknown): unknown {
  const fx = al_vec_ref(cx, 1n);
  const tag = (pairp(inv) ? head(inv) : null);
  if (al_eq(tag, sym("if32-nz"))) {
    const f0 = xaAirOptLoopEmit(
      ms,
      "lv_nz",
      "f64",
      "l.bitcast",
      [[sym("imm-type"), "f64"], [sym("imm-i"), -9223372036854775808n]],
      fx
    );
    const s32 = xaAirOptLoopEmit(tail(f0), "lv_nf", "f32", "l.cvt.f32.f64", [head(f0)], fx);
    return [head(s32), conds, tail(s32), true];
  } else if (al_eq(tag, sym("if32"))) {
    const ri = xaAirOptLvEv(nth(1n, inv), cx, null, ms, null, 0n);
    if (((ri === null) || al_truthy(nth(3n, ri)))) {
      return null;
    } else {
      const s32 = xaAirOptLoopEmit(nth(1n, ri), "lv_sf", "f32", "l.cvt.f32.f64", [nth(0n, ri)], fx);
      const sb = xaAirOptLoopEmit(tail(s32), "lv_sb", "f64", "l.cvt.f64.f32", [head(s32)], fx);
      const ceq = xaAirOptLoopEmit(
        tail(sb),
        "lv_se",
        "b1",
        "l.fcmp",
        [[sym("imm-sym"), "oeq"], head(sb), nth(0n, ri)],
        fx
      );
      return [head(s32), cons(head(ceq), conds), tail(ceq), true];
    }
  } else if ((al_eq(tag, sym("ii32")) || al_eq(tag, sym("ii8")) || al_eq(tag, sym("ii8w")))) {
    const ri = xaAirOptLvEv(nth(1n, inv), cx, null, ms, null, 0n);
    if (((ri === null) || al_truthy(nth(3n, ri)))) {
      return null;
    } else {
      const tp = nth(2n, inv);
      const tl = (
        al_truthy(tp)
          ? xaAirOptLoopEmit(nth(1n, ri), "lv_tl", "i64", "l.and", [nth(0n, ri), [sym("imm-i"), 7n]], fx)
          : null
      );
      const ct = (
        al_truthy(tp)
          ? xaAirOptLoopEmit(tail(tl), "lv_tf", "b1", "l.eq", [head(tl), [sym("imm-i"), 0n]], fx)
          : null
      );
      const su = (
        al_truthy(tp)
          ? xaAirOptLoopEmit(tail(ct), "lv_su", "i64", "l.sar", [nth(0n, ri), [sym("imm-i"), 3n]], fx)
          : cons(nth(0n, ri), nth(1n, ri))
      );
      const cs0 = (al_truthy(tp) ? cons(head(ct), conds) : conds);
      if (al_eq(tag, sym("ii8w"))) {
        return [head(su), cs0, tail(su), null];
      } else if (al_eq(tag, sym("ii8"))) {
        const cu = xaAirOptLoopEmit(tail(su), "lv_s8", "b1", "l.ult", [head(su), [sym("imm-i"), 256n]], fx);
        return [head(su), cons(head(cu), cs0), tail(cu), null];
      } else {
        const c1 = xaAirOptLoopEmit(tail(su), "lv_s1", "b1", "l.ge", [head(su), [sym("imm-i"), -2147483648n]], fx);
        const c2 = xaAirOptLoopEmit(tail(c1), "lv_s2", "b1", "l.le", [head(su), [sym("imm-i"), 2147483647n]], fx);
        return [head(su), cons(head(c2), cons(head(c1), cs0)), tail(c2), null];
      }
    }
  } else {
    const ri = xaAirOptLvEv(inv, cx, null, ms, null, 0n);
    if (((ri === null) || al_truthy(nth(3n, ri)))) {
      return null;
    } else {
      return [nth(0n, ri), conds, nth(1n, ri), null];
    }
  }
}

/** Materialize and guard all invariant leaves `invs` once in D2: returns `(list conds ms scmap bm)` or nil. */
// local
function xaAirOptLvSlpInvPrep(invs: unknown, cx: unknown, ms: unknown, conds: unknown, scmap: unknown, bm: unknown): unknown {
  if ((invs === null)) {
    return [conds, ms, scmap, bm];
  } else if (scmap.has(al_str(head(invs)))) {
    return xaAirOptLvSlpInvPrep(tail(invs), cx, ms, conds, scmap, bm);
  } else {
    const r = xaAirOptLvSlpInvOne(head(invs), cx, ms, conds);
    if ((r === null)) {
      return null;
    } else {
      const k = al_str(head(invs));
      const bm1 = (al_truthy(nth(3n, r)) ? mapPut(bm, ("nn:" + k), true) : bm);
      return xaAirOptLvSlpInvPrep(tail(invs), cx, nth(2n, r), nth(1n, r), mapPut(scmap, k, nth(0n, r)), bm1);
    }
  }
}

/**
 * Broadcast each pre-materialized invariant of `invs` (looked up in `scmap`) at vector type `vty`: returns `(ms . bm)`.
 * Under `ibc` (high-degree `f64` polynomials with > 6 invariants when `cm` is off), rematerializable constants go in-body.
 */
// local
function xaAirOptLvSlpBcast(invs: unknown, scmap: unknown, vty: unknown, ms: unknown, bm: unknown, fx: unknown): unknown {
  if ((invs === null)) {
    return cons(ms, bm);
  } else if ((bm.has(al_str(head(invs))) || bm.has(("kc:" + al_str(head(invs)))))) {
    return xaAirOptLvSlpBcast(tail(invs), scmap, vty, ms, bm, fx);
  } else {
    const k = al_str(head(invs));
    const kc = ((bm.has("ibc") && al_equal(nth(1n, vty), "f64")) ? xaAirOptLvKcInfo(head(invs), fx) : null);
    if ((!(kc === null))) {
      return xaAirOptLvSlpBcast(tail(invs), scmap, vty, ms, mapPut(bm, ("kc:" + k), kc), fx);
    } else {
      const vb = xaAirOptLoopEmit(
        ms,
        "lv_vs",
        vty,
        "v.broadcast",
        [[sym("imm-type"), vty], (scmap.get(k) ?? null)],
        fx
      );
      return xaAirOptLvSlpBcast(tail(invs), scmap, vty, tail(vb), mapPut(mapPut(bm, k, head(vb)), ("bc:" + nth(1n, head(vb))), true), fx);
    }
  }
}

/** Evaluate one byte offset `idx * sc + off` at entry IV `x0`: returns `(list opnd ms flags)` or nil. */
// local
function xaAirOptLvNoovOff(idx: unknown, sc: bigint, off: bigint, cx: unknown, x0: unknown, ms: unknown, flags: unknown): unknown {
  const ri = xaAirOptLvEv(idx, cx, x0, ms, flags, 0n);
  if ((ri === null)) {
    return null;
  } else {
    const fx = al_vec_ref(cx, 1n);
    const sh = ((sc === 8n) ? xaAirOptLoopEmit(nth(1n, ri), "lv_ns", "i64", "l.shl", [nth(0n, ri), [sym("imm-i"), 3n]], fx) : ((sc === 4n) ? xaAirOptLoopEmit(nth(1n, ri), "lv_ns", "i64", "l.shl", [nth(0n, ri), [sym("imm-i"), 2n]], fx) : cons(nth(0n, ri), nth(1n, ri))));
    const ad = xaAirOptLoopEmit(tail(sh), "lv_no", "i64", "l.add", [head(sh), [sym("imm-i"), off]], fx);
    return [head(ad), tail(ad), nth(2n, ri)];
  }
}

/** Emit one same-vector non-overlap guard `('noov d-idx d-sc d-off l-idx l-sc l-off wbytes lbef)` at `x0`: `(conds . ms)` or nil. */
// local
function xaAirOptLvNoovChk(rec: unknown, cx: unknown, x0: unknown, ms: unknown, conds: unknown): unknown {
  const fx = al_vec_ref(cx, 1n);
  const rd = xaAirOptLvNoovOff(nth(1n, rec), nth(2n, rec), nth(3n, rec), cx, x0, ms, null);
  const rl = (
    (rd === null)
      ? null
      : xaAirOptLvNoovOff(nth(4n, rec), nth(5n, rec), nth(6n, rec), cx, x0, nth(1n, rd), nth(2n, rd))
  );
  if ((rl === null)) {
    return null;
  } else {
    const nf = xaAirOptLvUNoflags(nth(2n, rl), nth(1n, rl), fx, conds);
    const df = xaAirOptLoopEmit(tail(nf), "lv_nd", "i64", "l.sub", [nth(0n, rd), nth(0n, rl)], fx);
    const wb = nth(7n, rec);
    const ok = (
      al_truthy(nth(8n, rec))
        ? (() => {
          const dm = xaAirOptLoopEmit(tail(df), "lv_nm", "i64", "l.sub", [head(df), [sym("imm-i"), 1n]], fx);
          return xaAirOptLoopEmit(
            tail(dm),
            "lv_nk",
            "b1",
            "l.uge",
            [head(dm), [sym("imm-i"), al_wrap((wb - 1n))]],
            fx
          );
        })()
        : xaAirOptLoopEmit(tail(df), "lv_nk", "b1", "l.uge", [head(df), [sym("imm-i"), wb]], fx)
    );
    return cons(cons(head(ok), head(nf)), tail(ok));
  }
}

/**
 * SLP dispatch extras after the hoisted checks: vector disjointness / `'noov` offset guards for `pairs`, guarded
 * materialization + optional `v.broadcast` (`vty` non-nil) per invariant leaf of `invs`, and NaN tests for `nn`.
 */
export function xaAirOptLvSlpPre(pairs: unknown, invs: unknown, nn: unknown, cx: unknown, vty: unknown, x0: unknown, ms: unknown, conds: unknown, bm: unknown): unknown {
  const fx = al_vec_ref(cx, 1n);
  if ((pairp(pairs) && pairp(head(pairs)) && al_eq(head(head(pairs)), sym("noov")))) {
    const nv = xaAirOptLvNoovChk(head(pairs), cx, x0, ms, conds);
    if ((nv === null)) {
      return null;
    } else {
      return xaAirOptLvSlpPre(tail(pairs), invs, nn, cx, vty, x0, tail(nv), head(nv), bm);
    }
  } else if (pairp(pairs)) {
    const rd = xaAirOptLvEv(head(head(pairs)), cx, null, ms, null, 0n);
    const rs = (
      ((rd === null) || al_truthy(nth(3n, rd)))
        ? null
        : xaAirOptLvEv(tail(head(pairs)), cx, null, nth(1n, rd), null, 0n)
    );
    const db = (
      ((rs === null) || al_truthy(nth(3n, rs)))
        ? null
        : xaAirOptLoopEmit(nth(1n, rs), "lv_db", "i64", "l.val.bits", [nth(0n, rd)], fx)
    );
    const sb = (
      (db === null)
        ? null
        : xaAirOptLoopEmit(tail(db), "lv_sb", "i64", "l.val.bits", [nth(0n, rs)], fx)
    );
    const ne = (
      (sb === null)
        ? null
        : xaAirOptLoopEmit(tail(sb), "lv_dj", "b1", "l.ne", [head(db), head(sb)], fx)
    );
    if ((ne === null)) {
      return null;
    } else {
      return xaAirOptLvSlpPre(tail(pairs), invs, nn, cx, vty, x0, tail(ne), cons(head(ne), conds), bm);
    }
  } else {
    const ip = xaAirOptLvSlpInvPrep(invs, cx, ms, conds, new Map(), bm);
    if ((ip === null)) {
      return null;
    } else {
      const bc = (
        (vty === null)
          ? cons(nth(1n, ip), nth(3n, ip))
          : xaAirOptLvSlpBcast(invs, nth(2n, ip), vty, nth(1n, ip), nth(3n, ip), fx)
      );
      const sn = xaAirOptLvSlpNn(nn, invs, cx, head(bc), nth(0n, ip), tail(bc));
      return [nth(0n, sn), nth(1n, sn), nth(2n, sn), nth(2n, ip)];
    }
  }
}

/** Sub-group vector values (sub-group index k from 0, w = the lane count of `vty`) of every lane group of the plan. */
export function xaAirOptLvSlpGroups(plan: unknown, k: bigint, cx: unknown, env: unknown, bm: unknown, lds: unknown, vty: unknown, ms: unknown, acc: unknown): unknown {
  const r = xaAirOptLvSlpGk(al_vec_ref(plan, 2n), k, cx, env, bm, lds, vty, [al_vec_ref(ms, 0n), al_vec_ref(ms, 1n), new Map()], acc, null);
  if ((r === null)) {
    return null;
  } else if (al_truthy(nth(2n, r))) {
    return xaAirOptLvSlpGroups(plan, al_wrap((k + 1n)), cx, env, bm, lds, vty, nth(0n, r), nth(1n, r));
  } else {
    return xaAirOptLvSlpStores(reverse(nth(1n, r)), cx, env, vty, nth(0n, r));
  }
}

/**
 * Sub-group k of each lane group of `gs`: its vector value (xa-air-opt-lv-sv for 8-byte lanes, xa-air-opt-lv-sv-tree
 * for sub-64-bit lanes), stored at once for an early group or queued in `acc`. Returns (list ms acc any) or nil.
 */
export function xaAirOptLvSlpGk(gs: unknown, k: bigint, cx: unknown, env: unknown, bm: unknown, lds: unknown, vty: unknown, ms: unknown, acc: unknown, any: unknown): unknown {
  const w = nth(2n, vty);
  const ety = nth(1n, vty);
  if ((gs === null)) {
    return [ms, acc, any];
  } else if ((al_wrap((k * w)) >= al_vec_ref(head(gs), 0n))) {
    return xaAirOptLvSlpGk(tail(gs), k, cx, env, bm, lds, vty, ms, acc, any);
  } else {
    const e = ((al_vec_ref(head(gs), 1n)).get(al_wrap((k * w))) ?? null);
    const a = xaAirOptLvURes(nth(8n, e), al_vec_ref(cx, 3n), 0n);
    const fx = al_vec_ref(cx, 1n);
    const v = ((al_equal(ety, "f32") || al_equal(ety, "i32") || al_equal(ety, "i8")) ? xaAirOptLvSvTree(xaAirOptLvVt(a, cx, ety, lds, 0n), cx, env, bm, lds, vty, ms, 0n) : (al_equal(xaAirOptLoopDefOp(a, fx), "l.fmsub") ? xaAirOptLvSvFmsub(xaAirOptLoopDefArgs(a, fx), cx, env, bm, lds, vty, ms, null) : xaAirOptLvSv(a, cx, env, bm, lds, vty, ms, 0n)));
    if ((v === null)) {
      return null;
    } else if (al_truthy(al_vec_ref(head(gs), 7n))) {
      return xaAirOptLvSlpGk(tail(gs), k, cx, env, bm, lds, vty, xaAirOptLvSlpStores([cons(e, head(v))], cx, env, vty, tail(v)), acc, true);
    } else {
      return xaAirOptLvSlpGk(tail(gs), k, cx, env, bm, lds, vty, tail(v), cons(cons(e, head(v)), acc), true);
    }
  }
}

/** Emits the `v.store` of each (store-entry . vector) pair at its first lane's byte offset: returns ms. */
export function xaAirOptLvSlpStores(evs: unknown, cx: unknown, env: unknown, vty: unknown, ms: unknown): unknown {
  if ((evs === null)) {
    return ms;
  } else {
    const e = head(head(evs));
    const args = xaAirInstArgs(nth(1n, e));
    const bo = xaAirOptLvSvBoff(nth(2n, args), nth(6n, e), nth(7n, e), env, al_vec_ref(cx, 3n), ms, al_vec_ref(cx, 1n));
    const db = xaAirOptSubstOp(xaAirOptLvURes(nth(1n, args), al_vec_ref(cx, 3n), 0n), env);
    const v = tail(head(evs));
    const m1 = tail(bo);
    const m2 = (
      al_eq(head(v), sym("fmsub"))
        ? xaAirOptLvFmsubStores(tail(v), db, head(bo), vty, 0n, m1, al_vec_ref(cx, 1n))
        : (() => {
          const si = xaAirMkInst(null, "v.store", [[sym("imm-type"), vty], db, head(bo), v], null, null, null);
          return [cons(si, al_vec_ref(m1, 0n)), al_vec_ref(m1, 1n), al_vec_ref(m1, 2n)];
        })()
    );
    return xaAirOptLvSlpStores(tail(evs), cx, env, vty, m2);
  }
}

/**
 * Constant addend (y . c) of a trace instruction `(l.add y (i c))`, `(l.add (i c) y)` or `(l.sub y (i c))` with an
 * `i64` result and |c| < 2^20, or nil.
 */
export function xaAirOptLvUAddk(ins: unknown): unknown {
  const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const ds = xaAirInstDsts(ins);
  const c1 = ((xaListLen(args) === 2n) ? xaAirOptLoopImm(nth(1n, args)) : null);
  const c0 = ((xaListLen(args) === 2n) ? xaAirOptLoopImm(nth(0n, args)) : null);
  const r = ((!(pairp(ds) && (tail(ds) === null) && al_equal(nth(1n, head(ds)), "i64"))) ? null : ((al_equal(op, "l.add") && numberp(c1) && al_truthy(xaAirOptLicmVarP(nth(0n, args)))) ? cons(nth(0n, args), c1) : ((al_equal(op, "l.add") && numberp(c0) && al_truthy(xaAirOptLicmVarP(nth(1n, args)))) ? cons(nth(1n, args), c0) : ((al_equal(op, "l.sub") && numberp(c1) && al_truthy(xaAirOptLicmVarP(nth(0n, args)))) ? cons(nth(0n, args), al_wrap((0n - c1))) : null))));
  if ((pairp(r) && (tail(r) < 1048576n) && (tail(r) > -1048576n))) {
    return r;
  } else {
    return null;
  }
}

/** Index operand `idx` and displacement `off` of an access with scale `sc` after folding the constant addends. */
export function xaAirOptLvUFoldIdx(idx: unknown, sc: bigint, off: bigint, adds: unknown, d: bigint): unknown {
  const a = ((al_truthy(xaAirOptLicmVarP(idx)) && (d < 4n)) ? (adds.get(nth(1n, idx)) ?? null) : null);
  if ((pairp(a) &&
    (al_wrap((off + al_wrap((sc * tail(a))))) < 1073741824n) &&
    (al_wrap((off + al_wrap((sc * tail(a))))) > -1073741824n))) {
    return xaAirOptLvUFoldIdx(head(a), sc, al_wrap((off + al_wrap((sc * tail(a))))), adds, al_wrap((d + 1n)));
  } else {
    return cons(idx, off);
  }
}

/**
 * Instructions of the reversed trace item list `items` in trace order, every `l.loadx`/`l.storex` index's constant
 * addends folded into its displacement (xa-air-opt-lv-u-fold-idx).
 */
export function xaAirOptLvUItems(items: unknown, acc: unknown): unknown {
  return xaAirOptLvUFold(reverse(items), new Map(), null);
}

/** Forward fold loop of xa-air-opt-lv-u-items over trace items `its` in order: returns the instruction list. */
export function xaAirOptLvUFold(its: unknown, adds: unknown, acc: unknown): unknown {
  if ((its === null)) {
    return reverse(acc);
  } else {
    const ins = tail(head(its));
    const args = xaAirInstArgs(ins);
    const ak = xaAirOptLvUAddk(ins);
    const sc = ((xaListLen(args) >= 5n) ? xaAirOptLoopImm(nth(3n, args)) : null);
    const off = ((xaListLen(args) >= 5n) ? xaAirOptLoopImm(nth(4n, args)) : null);
    const mem = (
      (al_eq(head(head(its)), sym("ld")) || al_eq(head(head(its)), sym("st"))) &&
      (numberp(sc) && numberp(off))
    );
    const fo = (al_truthy(mem) ? xaAirOptLvUFoldIdx(nth(2n, args), sc, off, adds, 0n) : null);
    const ni = (
      (al_truthy(mem) && (!(al_equal(tail(fo), off))))
        ? xaAirMkInst(
          xaAirInstDsts(ins),
          xaAirInstOp(ins),
          xaAirOptLvSetNth(
            xaAirOptLvSetNth(args, 2n, head(fo), 0n, null),
            4n,
            [sym("imm-i"), tail(fo)],
            0n,
            null
          ),
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        )
        : ins
    );
    return xaAirOptLvUFold(tail(its), ((ak === null) ? adds : mapPut(adds, nth(0n, head(xaAirInstDsts(ins))), ak)), cons(ni, acc));
  }
}

/** Vector-loop body block. */
export function xaAirOptLvUBody(vbNm: unknown, vh: unknown, wc: unknown, plan: unknown, cx: unknown, bm: unknown, iv: unknown, w: bigint): unknown {
  const fx = al_vec_ref(cx, 1n);
  const ms = (
    (plan === null)
      ? null
      : xaAirOptLvSlpGroups(plan, 0n, cx, al_vec_ref(wc, 0n), bm, al_vec_ref(wc, 3n), [sym("vec"), al_vec_ref(plan, 0n), w], [xaAirOptLvSlpKeep(reverse(al_vec_ref(wc, 2n)), new Map(), null), al_vec_ref(wc, 6n), new Map()], null)
  );
  const sv = (
    al_bool((!(ms === null))) &&
    (al_eq(al_vec_ref(plan, 5n), sym("s")) || al_eq(al_vec_ref(plan, 5n), sym("s2")))
  );
  const in_ = (al_truthy(sv) ? xaAirOptLvStepIv(nth(4n, vh), iv, al_vec_ref(plan, 1n), ms, fx) : null);
  const ms2 = (al_truthy(sv) ? tail(in_) : ms);
  const args = (
    al_truthy(sv)
      ? xaAirOptLvSetNth(nth(2n, vh), al_vec_ref(iv, 0n), head(in_), 0n, null)
      : al_vec_ref(wc, 9n)
  );
  const term = xaAirOptLoopJump([sym("blk-ref"), nth(1n, vh), args]);
  if ((plan === null)) {
    return cons(
      xaAirMkBlk(-1n, vbNm, null, xaAirListToVec(xaAirOptLvUItems(al_vec_ref(wc, 2n), null)), term, null),
      al_vec_ref(wc, 6n)
    );
  } else if ((ms2 === null)) {
    return null;
  } else {
    return cons(
      xaAirMkBlk(
        -1n,
        vbNm,
        null,
        xaAirListToVec(xaAirOptLvUSink(reverse(al_vec_ref(ms2, 0n)), args)),
        term,
        null
      ),
      al_vec_ref(ms2, 1n)
    );
  }
}

/** SLP body instructions `insts` (in order) with every pure integer instruction whose results only the latch jump. */
export function xaAirOptLvUSink(insts: unknown, jargs: unknown): unknown {
  const lat = xaAirOptLvUSinkScan(reverse(insts), xaAirOptLvUSinkNames(jargs, new Map()), new Map(), new Map());
  if ((al_len(lat) === 0n)) {
    return insts;
  } else {
    return append(xaAirOptLvUSinkPick(insts, lat, null, null), xaAirOptLvUSinkPick(insts, lat, true, null));
  }
}

/** The map `m` with the variable names among operands `as` added. */
export function xaAirOptLvUSinkNames(as: unknown, m: unknown): unknown {
  if ((as === null)) {
    return m;
  } else if (al_truthy(xaAirOptLicmVarP(head(as)))) {
    return xaAirOptLvUSinkNames(tail(as), mapPut(m, nth(1n, head(as)), true));
  } else {
    return xaAirOptLvUSinkNames(tail(as), m);
  }
}

/**
 * Backward scan of xa-air-opt-lv-u-sink over the reversed instructions `rv`: `luse` holds the names the latch jump or
 * a latch-only instruction reads, `nuse` the names any other instruction reads.
 */
export function xaAirOptLvUSinkScan(rv: unknown, luse: unknown, nuse: unknown, lat: unknown): unknown {
  if ((rv === null)) {
    return lat;
  } else {
    const ins = head(rv);
    const ds = xaAirInstDsts(ins);
    const nm = (pairp(ds) ? nth(0n, head(ds)) : null);
    const ok = (
      stringp(nm)
        ? (
          (tail(ds) === null)
            ? (
              luse.has(nm)
                ? ((!nuse.has(nm)) ? xaAirOptLvUSinkOpP(xaAirOptLicmOpstr(xaAirInstOp(ins))) : null)
                : null
            )
            : null
        )
        : null
    );
    if (al_truthy(ok)) {
      return xaAirOptLvUSinkScan(tail(rv), xaAirOptLvUSinkNames(xaAirInstArgs(ins), luse), nuse, mapPut(lat, nm, true));
    } else {
      return xaAirOptLvUSinkScan(tail(rv), luse, xaAirOptLvUSinkNames(xaAirInstArgs(ins), nuse), lat);
    }
  }
}

/** True for the pure, trap-free integer ops an SLP body may move toward its latch. */
export function xaAirOptLvUSinkOpP(op: unknown): unknown {
  return (
    al_equal(op, "l.add") ||
    (
      al_equal(op, "l.sub") ||
      (
        al_equal(op, "l.shl") ||
        (
          al_equal(op, "l.sar") ||
          (
            al_equal(op, "l.and") ||
            (
              al_equal(op, "l.or") ||
              (al_equal(op, "l.xor") || (al_equal(op, "l.fix.word") || al_equal(op, "l.val.bits")))
            )
          )
        )
      )
    )
  );
}

/** Instructions of `insts` in order whose first destination is (`moved` true) or is not (`moved` nil) in `lat`. */
export function xaAirOptLvUSinkPick(insts: unknown, lat: unknown, moved: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return reverse(acc);
  } else {
    const ds = xaAirInstDsts(head(insts));
    const inP = (pairp(ds) && al_bool(lat.has(nth(0n, head(ds)))));
    return xaAirOptLvUSinkPick(tail(insts), lat, moved, (al_eq((al_truthy(inP) ? true : null), moved) ? cons(head(insts), acc) : acc));
  }
}

/** First dispatch stage of a trace or SLP rewrite. */
export function xaAirOptLvUD1(iv: unknown, dk: unknown, cx: unknown, fx: unknown, m: bigint): unknown {
  const b0 = xaAirOptLoopB0(iv, dk, xaAirOptLoopMs(al_vec_ref(dk, 3n)), fx);
  const rl = xaAirOptLvEv(al_vec_ref(iv, 4n), cx, null, tail(b0), null, 0n);
  const xl = (
    ((rl === null) || al_truthy(nth(3n, rl)))
      ? null
      : xaAirOptLoopEmit2(
        nth(1n, rl),
        "lv_xl",
        "i64",
        "lv_xo",
        "b1",
        "l.sub.ovf",
        [nth(0n, rl), [sym("imm-i"), al_vec_ref(iv, 12n)]],
        fx
      )
  );
  const xm = (
    (xl === null)
      ? null
      : xaAirOptLoopEmit2(
        nth(2n, xl),
        "lv_xm",
        "i64",
        "lv_xo",
        "b1",
        "l.sub.ovf",
        [nth(0n, xl), [sym("imm-i"), al_wrap((al_wrap((m - 1n)) * al_vec_ref(iv, 12n)))]],
        fx
      )
  );
  if ((xm === null)) {
    return null;
  } else {
    const nf = xaAirOptLvUNoflags([nth(1n, xl), nth(1n, xm)], nth(2n, xm), fx, null);
    const c1 = xaAirOptLoopEmit(tail(nf), "lv_x1", "b1", "l.le", [head(b0), nth(0n, xm)], fx);
    const a1 = xaAirOptLoopAll([head(head(nf)), head(c1)], tail(c1), fx);
    return [head(b0), nth(0n, xl), head(a1), tail(a1), nth(0n, xm)];
  }
}

/** Adds (name . entry-operand) for the vector operand of trace access `ins` to `acc` (deduplicated) when it resolves. */
export function xaAirOptLvURoute(ins: unknown, cx: unknown, hps: unknown, dps: unknown, acc: unknown): unknown {
  const fx = al_vec_ref(cx, 1n);
  const v = xaAirOptLvURes(nth(1n, xaAirInstArgs(ins)), al_vec_ref(cx, 3n), 0n);
  const nm = (al_truthy(xaAirOptLicmVarP(v)) ? nth(1n, v) : "");
  const site = (
    al_truthy(xaAirOptLicmVarP(v))
      ? xaAirOptLicmSite(nm, al_vec_ref(fx, 2n), al_vec_ref(fx, 0n))
      : null
  );
  const j = xaAirOptLoopParamIdx(hps, nm, 0n);
  const op = (((site === null) ||
    acc.has(nm) ||
    (!(al_equal(xaAirOptLicmTypeOf(nm, al_vec_ref(fx, 2n)), "val")))) ? null : ((!((al_vec_ref(al_vec_ref(cx, 0n), 1n)).has(nth(0n, site)))) ? v : (((j >= 0n) && (al_vec_ref(cx, 6n)).has(nm)) ? nth(j, dps) : null)));
  if ((op === null)) {
    return acc;
  } else {
    return mapPut(acc, nm, op);
  }
}

/**
 * Map name -> entry operand of the outside or hot-invariant `val` vectors the trace's loads (keys `ks` of `lds`) and
 * stores (`sts`) address (for xa-air-opt-lv-u-rsel).
 */
export function xaAirOptLvURoutes(ks: unknown, lds: unknown, sts: unknown, cx: unknown, hps: unknown, dps: unknown, acc: unknown): unknown {
  if (pairp(ks)) {
    return xaAirOptLvURoutes(tail(ks), lds, sts, cx, hps, dps, xaAirOptLvURoute(tail((lds.get(head(ks)) ?? null)), cx, hps, dps, acc));
  } else if (pairp(sts)) {
    return xaAirOptLvURoutes(null, lds, tail(sts), cx, hps, dps, xaAirOptLvURoute(tail(head(sts)), cx, hps, dps, acc));
  } else {
    return acc;
  }
}

/** Rebinds every routed vector (names `ns` of map `rm`) in the dispatch block as `(l.select c v v)`. */
export function xaAirOptLvURsel(ns: unknown, rm: unknown, c: unknown, hps: unknown, ms: unknown, fx: unknown, env: unknown, args: unknown): unknown {
  if ((ns === null)) {
    return [env, args, ms];
  } else {
    const e = xaAirOptLoopEmit(
      ms,
      "lv_rb",
      "val",
      "l.select",
      [c, (rm.get(head(ns)) ?? null), (rm.get(head(ns)) ?? null)],
      fx
    );
    const j = xaAirOptLoopParamIdx(hps, head(ns), 0n);
    return xaAirOptLvURsel(tail(ns), rm, c, hps, tail(e), fx, ((j >= 0n) ? env : mapPut(env, head(ns), head(e))), ((j >= 0n) ? xaAirOptLvSetNth(args, j, head(e), 0n, null) : args));
  }
}

/** Environment `env` extended with the entries `ks` of map `m`. */
export function xaAirOptLvUEnvPlus(ks: unknown, m: unknown, env: unknown): unknown {
  if ((ks === null)) {
    return env;
  } else {
    return xaAirOptLvUEnvPlus(tail(ks), m, mapPut(env, head(ks), (m.get(head(ks)) ?? null)));
  }
}

/**
 * Shared dispatch prefix of a trace or SLP rewrite: stage D1 (xa-air-opt-lv-u-d1, at least `m` vector iterations) and
 * the trace checks hoisted into D2 over IV bits [X0, XL + span]. Returns (list d1 hb), hb = (conds . ms), or nil.
 */
export function xaAirOptLvUPfx(fx: unknown, iv: unknown, dk: unknown, cx: unknown, wa: unknown, slpP: unknown, m: bigint): unknown {
  const d1 = xaAirOptLvUD1(iv, dk, cx, fx, m);
  const ms1 = ((d1 === null) ? null : nth(3n, d1));
  const xs = ((d1 === null) ? null : ((al_vec_ref(iv, 13n) === 0n) ? cons(nth(1n, d1), [null, al_vec_ref(ms1, 1n), al_vec_ref(ms1, 2n)]) : xaAirOptLoopEmit(
    [null, al_vec_ref(ms1, 1n), al_vec_ref(ms1, 2n)],
    "lv_xs",
    "i64",
    "l.add",
    [nth(1n, d1), [sym("imm-i"), al_vec_ref(iv, 13n)]],
    fx
  )));
  const hb = (
    (xs === null)
      ? null
      : xaAirOptLvUHoist(al_vec_ref(wa, 5n), cx, nth(0n, d1), head(xs), tail(xs), al_vec_ref(wa, 3n), slpP)
  );
  if ((hb === null)) {
    return null;
  } else {
    return [d1, hb];
  }
}

/** D2 tail shared by the single- and dual-width builds over the D2 conditions `conds` and state `ms`. */
export function xaAirOptLvUD2(fx: unknown, lp: unknown, dk: unknown, cx: unknown, wa: unknown, conds: unknown, ms: unknown, c1: unknown): unknown {
  const a2 = ((conds === null) ? null : xaAirOptLoopAll(conds, ms, fx));
  const ms2a = ((a2 === null) ? ms : tail(a2));
  const hps = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
  const dps = xaAirOptLoopParamVars(al_vec_ref(dk, 1n), null);
  const rm = xaAirOptLvURoutes(mapKeys(al_vec_ref(wa, 3n)), al_vec_ref(wa, 3n), al_vec_ref(wa, 4n), cx, hps, dps, new Map());
  return [
    a2,
    xaAirOptLvURsel(mapKeys(rm), rm, ((a2 === null) ? c1 : head(a2)), hps, ms2a, fx, new Map(), dps),
    dps
  ];
}

/** Builds and assembles a trace or SLP rewrite. */
export function xaAirOptLvUBuild(fn: unknown, fx: unknown, lp: unknown, iv: unknown, dk: unknown, cx: unknown, plan: unknown, wa: unknown, cm: unknown): unknown {
  const w128 = ((plan === null) ? 2n : xaAirOptLvVf(al_vec_ref(plan, 0n)));
  const pf = xaAirOptLvUPfx(fx, iv, dk, cx, wa, al_bool((!(plan === null))), ((plan === null) ? 3n : ((w128 >= 16n) ? 1n : 2n)));
  const d1 = head(pf);
  const hb = nth(1n, pf);
  const vty = ((plan === null) ? null : [sym("vec"), al_vec_ref(plan, 0n), w128]);
  const sp = ((pf === null) ? null : ((plan === null) ? [head(hb), tail(hb), new Map()] : xaAirOptLvSlpPre(al_vec_ref(plan, 3n), al_vec_ref(plan, 4n), (al_truthy(cm) ? al_vec_ref(plan, 6n) : null), cx, vty, nth(0n, d1), tail(hb), head(hb), (al_truthy(cm) ? mapPut(new Map(), "cm", true) : ((al_equal(al_vec_ref(plan, 0n), "f64") && (xaListLen(al_vec_ref(plan, 4n)) > 6n)) ? mapPut(new Map(), "ibc", true) : new Map())))));
  if ((sp === null)) {
    return null;
  } else {
    const tk0 = al_vec_ref(nth(1n, sp), 1n);
    const d2Nm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_lve", 0n, al_vec_ref(fx, 1n), tk0);
    const vbNm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_vb", 0n, al_vec_ref(fx, 1n), mapPut(tk0, d2Nm, true));
    const d2 = xaAirOptLvUD2(fx, lp, dk, cx, wa, nth(0n, sp), nth(1n, sp), nth(2n, d1));
    const a2 = nth(0n, d2);
    const rsel = nth(1n, d2);
    const dps = nth(2n, d2);
    const ms2 = nth(2n, rsel);
    const hps = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
    const vh = xaAirOptLvMkVhdr(
      lp,
      iv,
      fx,
      nth(1n, d1),
      null,
      vbNm,
      null,
      mapPut(mapPut(al_vec_ref(ms2, 1n), d2Nm, true), vbNm, true)
    );
    const env0 = xaAirOptLvUEnvPlus(mapKeys(nth(0n, rsel)), nth(0n, rsel), xaAirOptLoopAmFrom(hps, nth(2n, vh), new Map()));
    const wc = xaAirOptLvURun(lp, iv, fx, env0, nth(5n, vh));
    const vbr = ((wc === null) ? null : xaAirOptLvUBody(vbNm, vh, wc, plan, cx, nth(2n, sp), iv, w128));
    const vb0 = ((vbr === null) ? null : head(vbr));
    const vb = (
      ((vb0 === null) ||
        (plan === null) ||
        al_truthy(xaAirOptLvPressOkP(vb0, vh, nth(2n, sp), fx, cm, pairp(tail(al_vec_ref(plan, 2n))))))
        ? vb0
        : null
    );
    if ((vb === null)) {
      return null;
    } else {
      const href = [sym("blk-ref"), al_vec_ref(lp, 5n), dps];
      const vref = [sym("blk-ref"), nth(1n, vh), nth(1n, rsel)];
      const wf = ((!(a2 === null)) ? xaAirOptLvUHasWP(al_vec_ref(wa, 5n)) : null);
      const b1 = xaAirOptLoopDispBlk(
        dk,
        nth(3n, d1),
        xaAirMkTerm("br", [nth(2n, d1), [sym("blk-ref"), d2Nm, null], href], null, null)
      );
      const b2 = xaAirMkBlk(
        -1n,
        d2Nm,
        null,
        xaAirListToVec(reverse(al_vec_ref(ms2, 0n))),
        ((a2 === null) ? xaAirOptLoopJump(vref) : xaAirMkTerm("br", [head(a2), vref, href], null, null)),
        (al_truthy(wf) ? ["lv-wdisp"] : null)
      );
      const vhb = (al_truthy(wf) ? xaAirOptLvMarkWfh(nth(0n, vh)) : nth(0n, vh));
      return cons(
        xaAirOptLoopAssemble(fn, fx, lp, new Map(), [b1, b2, vhb, vb], al_vec_ref(dk, 0n)),
        nth(1n, vh)
      );
    }
  }
}

/**
 * NaN tests of a dual-width SLP dispatch: an ordered self-comparison per plain scalar of `nn` that is an invariant
 * leaf of `invs`, marked "nn:" in `bm` for xa-air-opt-lv-sv-comm-p (skipping keys already marked).
 */
export function xaAirOptLvSlpNn(nn: unknown, invs: unknown, cx: unknown, ms: unknown, conds: unknown, bm: unknown): unknown {
  if ((nn === null)) {
    return [conds, ms, bm];
  } else {
    const key = al_str(head(nn));
    const ri = (
      ((!(bm.has(("nn:" + key)))) && al_truthy(xaAirOptLvMemOpP(head(nn), invs)))
        ? xaAirOptLvEv(head(nn), cx, null, ms, null, 0n)
        : null
    );
    const ce = (
      ((ri === null) || al_truthy(nth(3n, ri)))
        ? null
        : xaAirOptLoopEmit(
          nth(1n, ri),
          "lv_nn",
          "b1",
          "l.fcmp",
          [[sym("imm-sym"), "oeq"], nth(0n, ri), nth(0n, ri)],
          al_vec_ref(cx, 1n)
        )
    );
    if ((ce === null)) {
      return xaAirOptLvSlpNn(tail(nn), invs, cx, ms, conds, bm);
    } else {
      return xaAirOptLvSlpNn(tail(nn), invs, cx, tail(ce), cons(head(ce), conds), mapPut(bm, ("nn:" + key), true));
    }
  }
}

/** One arm of a dual-width SLP rewrite at `w` lanes per vector. */
export function xaAirOptLvUArm(fx: unknown, lp: unknown, iv: unknown, cx: unknown, plan: unknown, w: bigint, lim: unknown, preNm: unknown, vbNm: unknown, vzNm: unknown, bm0: unknown, scmap: unknown, rsel: unknown, memo: unknown, taken: unknown): unknown {
  const hps = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
  const vh = xaAirOptLvMkVhdr(lp, iv, fx, lim, null, vbNm, null, taken);
  const bc = xaAirOptLvSlpBcast(al_vec_ref(plan, 4n), scmap, [sym("vec"), al_vec_ref(plan, 0n), w], [null, nth(5n, vh), memo], bm0, fx);
  const bm = tail(bc);
  const env0 = xaAirOptLvUEnvPlus(mapKeys(nth(0n, rsel)), nth(0n, rsel), xaAirOptLoopAmFrom(hps, nth(2n, vh), new Map()));
  const wc = xaAirOptLvURun(lp, iv, fx, env0, al_vec_ref(head(bc), 1n));
  const vbr = ((wc === null) ? null : xaAirOptLvUBody(vbNm, vh, wc, plan, cx, bm, iv, w));
  const wideP = al_bool((w > xaAirOptLvVf(al_vec_ref(plan, 0n))));
  if (((vbr === null) ||
    (!(al_truthy(xaAirOptLvPressOkP(head(vbr), vh, bm, fx, (al_truthy(wideP) ? wideP : al_bool(bm.has("cm"))), pairp(tail(al_vec_ref(plan, 2n))))))))) {
    return null;
  } else {
    return [
      ((vzNm === null) ? nth(0n, vh) : xaAirOptLvAvx2Hexit(nth(0n, vh), vzNm)),
      xaAirMkBlk(
        -1n,
        preNm,
        null,
        xaAirListToVec(reverse(al_vec_ref(head(bc), 0n))),
        xaAirOptLoopJump([sym("blk-ref"), nth(1n, vh), nth(1n, rsel)]),
        null
      ),
      head(vbr),
      nth(1n, vh),
      tail(vbr),
      nth(2n, vh)
    ];
  }
}

/** Fresh block names #(d2 sel p4 p2 vb4 vb2 vz taken) of a dual-width rewrite of loop `lp`, `taken` extended with all. */
export function xaAirOptLvUDualNames(lp: unknown, fx: unknown, taken: unknown): unknown {
  const h = al_vec_ref(lp, 5n);
  const bi = al_vec_ref(fx, 1n);
  const n0 = xaAirOptLoopFreshBlk(h, "_lve", 0n, bi, taken);
  const t0 = mapPut(taken, n0, true);
  const n1 = xaAirOptLoopFreshBlk(h, "_lvx", 0n, bi, t0);
  const t1 = mapPut(t0, n1, true);
  const n2 = xaAirOptLoopFreshBlk(h, "_vp", 0n, bi, t1);
  const t2 = mapPut(t1, n2, true);
  const n3 = xaAirOptLoopFreshBlk(h, "_vp", 0n, bi, t2);
  const t3 = mapPut(t2, n3, true);
  const n4 = xaAirOptLoopFreshBlk(h, "_vb", 0n, bi, t3);
  const t4 = mapPut(t3, n4, true);
  const n5 = xaAirOptLoopFreshBlk(h, "_vb", 0n, bi, t4);
  const t5 = mapPut(t4, n5, true);
  const n6 = xaAirOptLoopFreshBlk(h, "_vz", 0n, bi, t5);
  return [n0, n1, n2, n3, n4, n5, n6, mapPut(t5, n6, true)];
}

/** Dual-width SLP rewrite of `plan` (128-bit, `w128` lanes) and `plan4` (256-bit, `2 * w128` lanes). */
export function xaAirOptLvUDual(fn: unknown, fx: unknown, lp: unknown, iv: unknown, dk: unknown, cx: unknown, plan: unknown, plan4: unknown, wa: unknown, cm: unknown): unknown {
  const w128 = xaAirOptLvVf(al_vec_ref(plan, 0n));
  const pf = xaAirOptLvUPfx(fx, iv, dk, cx, wa, true, 2n);
  const d1 = head(pf);
  const hb = nth(1n, pf);
  const sp = (
    (pf === null)
      ? null
      : xaAirOptLvSlpPre(al_vec_ref(plan, 3n), al_vec_ref(plan, 4n), (al_truthy(cm) ? al_vec_ref(plan, 6n) : null), cx, null, nth(0n, d1), tail(hb), head(hb), (al_truthy(cm) ? mapPut(new Map(), "cm", true) : ((al_equal(al_vec_ref(plan, 0n), "f64") && (xaListLen(al_vec_ref(plan, 4n)) > 6n)) ? mapPut(new Map(), "ibc", true) : new Map())))
  );
  if ((sp === null)) {
    return null;
  } else {
    const d2 = xaAirOptLvUD2(fx, lp, dk, cx, wa, nth(0n, sp), nth(1n, sp), nth(2n, d1));
    const rsel = nth(1n, d2);
    const ms2 = nth(2n, rsel);
    const nm = xaAirOptLvUDualNames(lp, fx, al_vec_ref(ms2, 1n));
    const arm2 = xaAirOptLvUArm(fx, lp, iv, cx, plan, w128, nth(1n, d1), al_vec_ref(nm, 3n), al_vec_ref(nm, 5n), null, nth(2n, sp), nth(3n, sp), rsel, al_vec_ref(ms2, 2n), al_vec_ref(nm, 7n));
    const lim4 = (
      (al_eq(al_vec_ref(plan, 5n), sym("s")) || al_eq(al_vec_ref(plan4, 5n), sym("s2")))
        ? nth(4n, d1)
        : nth(1n, d1)
    );
    const arm4 = (
      (arm2 === null)
        ? null
        : xaAirOptLvUArm(fx, lp, iv, cx, plan4, al_wrap((2n * w128)), lim4, al_vec_ref(nm, 2n), al_vec_ref(nm, 4n), al_vec_ref(nm, 6n), nth(2n, sp), nth(3n, sp), rsel, al_vec_ref(ms2, 2n), nth(4n, arm2))
    );
    if ((arm4 === null)) {
      return null;
    } else {
      return xaAirOptLvUDualAsm(fn, fx, lp, dk, wa, d1, d2, nm, arm2, arm4);
    }
  }
}

/** Blocks of a dual-width rewrite. */
export function xaAirOptLvUDualAsm(fn: unknown, fx: unknown, lp: unknown, dk: unknown, wa: unknown, d1: unknown, d2: unknown, nm: unknown, arm2: unknown, arm4: unknown): unknown {
  const a2 = nth(0n, d2);
  const ms2 = nth(2n, nth(1n, d2));
  const href = [sym("blk-ref"), al_vec_ref(lp, 5n), nth(2n, d2)];
  const sref = [sym("blk-ref"), al_vec_ref(nm, 1n), null];
  const wf = ((!(a2 === null)) ? xaAirOptLvUHasWP(al_vec_ref(wa, 5n)) : null);
  const sel = xaAirOptLvAvx2Sel(al_vec_ref(nm, 1n), al_vec_ref(nm, 2n), al_vec_ref(nm, 3n), nth(4n, arm4), fx);
  const b1 = xaAirOptLoopDispBlk(
    dk,
    nth(3n, d1),
    xaAirMkTerm("br", [nth(2n, d1), [sym("blk-ref"), al_vec_ref(nm, 0n), null], href], null, null)
  );
  const b2 = xaAirMkBlk(
    -1n,
    al_vec_ref(nm, 0n),
    null,
    xaAirListToVec(reverse(al_vec_ref(ms2, 0n))),
    ((a2 === null) ? xaAirOptLoopJump(sref) : xaAirMkTerm("br", [head(a2), sref, href], null, null)),
    (al_truthy(wf) ? ["lv-wdisp"] : null)
  );
  const vz = xaAirOptLvAvx2Vz(al_vec_ref(nm, 6n), al_vec_ref(lp, 5n), nth(5n, arm4));
  const h4 = (al_truthy(wf) ? xaAirOptLvMarkWfh(nth(0n, arm4)) : nth(0n, arm4));
  const h2 = (al_truthy(wf) ? xaAirOptLvMarkWfh(nth(0n, arm2)) : nth(0n, arm2));
  return cons(
    xaAirOptLvAvx2Eff(
      xaAirOptLoopAssemble(
        fn,
        fx,
        lp,
        new Map(),
        [b1, b2, head(sel), nth(1n, arm4), h4, nth(2n, arm4), vz, nth(1n, arm2), h2, nth(2n, arm2)],
        al_vec_ref(dk, 0n)
      )
    ),
    [nth(3n, arm2), nth(3n, arm4)]
  );
}

/** Vector header block `b` with the `lv-wfh` mark added (the fast header ACR revocation must find unreachable). */
export function xaAirOptLvMarkWfh(b: unknown): unknown {
  return xaAirMkBlk(
    xaAirBlkId(b),
    xaAirBlkName(b),
    xaAirBlkParams(b),
    xaAirBlkInsts(b),
    xaAirBlkTerm(b),
    cons("lv-wfh", xaAirBlkAttrs(b))
  );
}

/**
 * True when the check records `chks` hold a writability probe ('w): the dispatch then proves ownership once for the
 * whole vector loop, so ACR revocation (xa-air-opt-loop-unforce-fn) must be able to route it to the checked loop.
 */
export function xaAirOptLvUHasWP(chks: unknown): unknown {
  if ((chks === null)) {
    return null;
  } else if (al_eq(head(head(chks)), sym("w"))) {
    return true;
  } else {
    return xaAirOptLvUHasWP(tail(chks));
  }
}

/** SLP rewrite of `plan`. */
export function xaAirOptLvUSlp(fn: unknown, fx: unknown, lp: unknown, iv: unknown, dk: unknown, cx: unknown, plan: unknown, wa: unknown, plan4: unknown): unknown {
  const d0 = ((plan4 === null) ? null : xaAirOptLvUDual(fn, fx, lp, iv, dk, cx, plan, plan4, wa, true));
  const d = (
    ((!(d0 === null)) || (plan4 === null))
      ? d0
      : xaAirOptLvUDual(fn, fx, lp, iv, dk, cx, plan, plan4, wa, null)
  );
  if ((!(d === null))) {
    return d;
  } else {
    const r = xaAirOptLvUBuild(fn, fx, lp, iv, dk, cx, plan, wa, true);
    if ((r === null)) {
      return xaAirOptLvUBuild(fn, fx, lp, iv, dk, cx, plan, wa, null);
    } else {
      return r;
    }
  }
}

/**
 * The plan of a two-latch trace when it also runs 256-bit vectors (every lane group a multiple of 2*vf lanes and
 * every value-tree op supported at 256-bit width by xa-air-opt-lv-w4-ety-p), else nil.
 */
export function xaAirOptLvW4Plan(plan: unknown): unknown {
  if (((!(plan === null)) &&
    al_truthy(xaAirOptLvW4EtyP(al_vec_ref(plan, 0n), al_vec_ref(plan, 2n))) &&
    al_truthy(xaAirOptLvW4GsP(al_vec_ref(plan, 2n), al_wrap((2n * xaAirOptLvVf(al_vec_ref(plan, 0n)))))))) {
    return plan;
  } else {
    return null;
  }
}

/**
 * True when lane groups `gs` of element type `ety` have a register-resident 256-bit form for every value-tree op: any
 * `f64` tree, `i64` add/xor/or, `f32` add/mul/fma, or `i32`/`i8` xor/or (copies and fills always qualify).
 */
export function xaAirOptLvW4EtyP(ety: unknown, gs: unknown): unknown {
  if (al_equal(ety, "f64")) {
    return true;
  } else if (al_equal(ety, "i64")) {
    return xaAirOptLvW4OpsP(xaAirOptLvMsTrees(gs, null), ["v.add", "v.xor", "v.or"]);
  } else if (al_equal(ety, "f32")) {
    return xaAirOptLvW4OpsP(xaAirOptLvMsTrees(gs, null), ["v.add", "v.mul", "v.fma"]);
  } else if ((al_equal(ety, "i32") || al_equal(ety, "i8"))) {
    return xaAirOptLvW4OpsP(xaAirOptLvMsTrees(gs, null), ["v.xor", "v.or"]);
  } else {
    return null;
  }
}

/** True when every op node of the value trees in worklist `wl` is in `allow` (no unary node). */
export function xaAirOptLvW4OpsP(wl: unknown, allow: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else if ((head(wl) === null)) {
    return xaAirOptLvW4OpsP(tail(wl), allow);
  } else if (al_eq(head(head(wl)), sym("o"))) {
    return (
      al_truthy(xaAirOptLicmStrInP(nth(1n, head(wl)), allow))
        ? xaAirOptLvW4OpsP(cons(nth(2n, head(wl)), cons(nth(3n, head(wl)), tail(wl))), allow)
        : null
    );
  } else if (al_eq(head(head(wl)), sym("f"))) {
    return (
      al_truthy(xaAirOptLicmStrInP(nth(1n, head(wl)), allow))
        ? xaAirOptLvW4OpsP(append(tail(tail(head(wl))), tail(wl)), allow)
        : null
    );
  } else if (al_eq(head(head(wl)), sym("u"))) {
    return null;
  } else {
    return xaAirOptLvW4OpsP(tail(wl), allow);
  }
}

/** True when every lane group of `gs` holds a multiple of `w256` lanes. */
export function xaAirOptLvW4GsP(gs: unknown, w256: bigint): unknown {
  if ((gs === null)) {
    return true;
  } else if (((w256 > 0n) && (al_mod(al_vec_ref(head(gs), 0n), w256) === 0n))) {
    return xaAirOptLvW4GsP(tail(gs), w256);
  } else {
    return null;
  }
}

/** True when the vector body `vb` under the vector header `vh` fits the register budget (xa-air-opt-lv-press). */
export function xaAirOptLvPressOkP(vb: unknown, vh: unknown, bm: unknown, fx: unknown, strict: unknown, multi: unknown): unknown {
  const p = xaAirOptLvPress(vb, vh, bm, fx);
  return (
    (al_bool((!(al_truthy(strict) || al_truthy(multi)))) || al_bool((head(p) <= 14n))) &&
    (al_bool((!al_truthy(multi))) || al_bool((tail(p) <= 11n)))
  );
}

/** Peak register demand (xmm . gpr) of the vector body `vb` under the vector header `vh`, after the repeated pure. */
export function xaAirOptLvPress(vb: unknown, vh: unknown, bm: unknown, fx: unknown): unknown {
  const hi = xaAirBlkInsts(nth(0n, vh));
  const hg = xaAirOptLvPressGvn(hi, 0n, al_len(hi), new Map(), new Map(), null);
  const bi = xaAirBlkInsts(vb);
  const g = xaAirOptLvPressGvn(bi, 0n, al_len(bi), nth(1n, hg), nth(2n, hg), null);
  const insts = xaAirListToVec(reverse(nth(0n, g)));
  const n = al_len(insts);
  const bt = xaAirOptLvPressDefs(insts, 0n, n, new Map());
  const pt = xaAirOptLvPressDs(xaAirBlkParams(nth(0n, vh)), new Map());
  const ta = xaAirTermArgs(xaAirBlkTerm(vb));
  const ja = (
    al_truthy(xaAirOptLoopRefP(head(ta)))
      ? xaAirOptSubstOps(nth(2n, head(ta)), nth(1n, g), null)
      : null
  );
  const s0 = xaAirOptLvPressUse(ja, bt, pt, bm, fx, [new Map(), new Map(), new Map(), new Map(), 0n, 0n]);
  const s = xaAirOptLvPressScan(insts, n, bt, pt, bm, fx, s0);
  return cons(
    al_wrap((al_vec_ref(s, 4n) + al_len(al_vec_ref(s, 2n)))),
    al_wrap((al_wrap((al_vec_ref(s, 5n) + al_len(al_vec_ref(s, 3n)))) + 1n))
  );
}

/** Instructions of insts[i..n) (renamed through `cn`) without the repeats of a pure single-result computation (same. */
export function xaAirOptLvPressGvn(insts: unknown, i: bigint, n: bigint, cn: unknown, seen: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [acc, cn, seen];
  } else {
    const si = xaAirOptSubstInst(al_vec_ref(insts, i), cn);
    const ds = xaAirInstDsts(si);
    const op = xaAirOptLicmOpstr(xaAirInstOp(si));
    const key = (
      (pairp(ds) && (tail(ds) === null) && al_eq(xaAirOptLicmOpClass(op), sym("pure")))
        ? al_str([op, xaAirInstArgs(si), xaAirInstAttrs(si)])
        : null
    );
    const old = ((key === null) ? null : (seen.get(key) ?? null));
    if ((!(old === null))) {
      return xaAirOptLvPressGvn(insts, al_wrap((i + 1n)), n, mapPut(cn, nth(0n, head(ds)), old), seen, acc);
    } else if ((key === null)) {
      return xaAirOptLvPressGvn(insts, al_wrap((i + 1n)), n, cn, seen, cons(si, acc));
    } else {
      return xaAirOptLvPressGvn(insts, al_wrap((i + 1n)), n, cn, mapPut(seen, key, [sym("var"), nth(0n, head(ds))]), cons(si, acc));
    }
  }
}

/** Backward pressure scan over insts[0..i) from state #(lx lg ox og px. */
export function xaAirOptLvPressScan(insts: unknown, i: bigint, bt: unknown, pt: unknown, bm: unknown, fx: unknown, s: unknown): unknown {
  if ((i <= 0n)) {
    return s;
  } else {
    const ins = al_vec_ref(insts, al_wrap((i - 1n)));
    const ds = xaAirOptLvPressDnames(xaAirInstDsts(ins), null);
    if ((pairp(ds) && (!(al_truthy(xaAirOptLvPressLiveP(ds, s)))))) {
      return xaAirOptLvPressScan(insts, al_wrap((i - 1n)), bt, pt, bm, fx, s);
    } else {
      const s1 = xaAirOptLvPressUse(ds, bt, pt, bm, fx, s);
      const nx = al_len(al_vec_ref(s1, 0n));
      const ng = al_len(al_vec_ref(s1, 1n));
      const s2 = xaAirOptLvPressKill(ds, [
        al_vec_ref(s1, 0n),
        al_vec_ref(s1, 1n),
        al_vec_ref(s1, 2n),
        al_vec_ref(s1, 3n),
        ((nx > al_vec_ref(s1, 4n)) ? nx : al_vec_ref(s1, 4n)),
        ((ng > al_vec_ref(s1, 5n)) ? ng : al_vec_ref(s1, 5n))
      ]);
      return xaAirOptLvPressScan(insts, al_wrap((i - 1n)), bt, pt, bm, fx, xaAirOptLvPressUse(xaAirInstArgs(ins), bt, pt, bm, fx, s2));
    }
  }
}

/** True when a destination operand of `ds` is live in the body sets of scan state `s`. */
export function xaAirOptLvPressLiveP(ds: unknown, s: unknown): unknown {
  if ((ds === null)) {
    return null;
  } else if (((al_vec_ref(s, 0n)).has(nth(1n, head(ds))) || (al_vec_ref(s, 1n)).has(nth(1n, head(ds))))) {
    return true;
  } else {
    return xaAirOptLvPressLiveP(tail(ds), s);
  }
}

/**
 * Scan state `s` after the operands `as` are read: body values (typed in `bt`) join the live sets lx (XMM) / lg
 * (GPR), values from outside the body the whole-loop sets ox / og (classes from xa-air-opt-lv-press-of).
 */
export function xaAirOptLvPressUse(as: unknown, bt: unknown, pt: unknown, bm: unknown, fx: unknown, s: unknown): unknown {
  if ((as === null)) {
    return s;
  } else if ((!al_truthy(xaAirOptLicmVarP(head(as))))) {
    return xaAirOptLvPressUse(tail(as), bt, pt, bm, fx, s);
  } else {
    const nm = nth(1n, head(as));
    const c = xaAirOptLvPressOf(nm, bt, pt, bm, fx);
    const j = (al_eq(c, sym("x")) ? (bt.has(nm) ? 0n : 2n) : (bt.has(nm) ? 1n : 3n));
    return xaAirOptLvPressUse(tail(as), bt, pt, bm, fx, xaAirOptLvPsSet(s, j, mapPut(al_vec_ref(s, j), nm, true)));
  }
}

/** Scan state `s` with the destination operands `ds` removed from the live body sets. */
export function xaAirOptLvPressKill(ds: unknown, s: unknown): unknown {
  if ((ds === null)) {
    return s;
  } else {
    const nm = nth(1n, head(ds));
    return xaAirOptLvPressKill(tail(ds), [
      ((al_vec_ref(s, 0n)).has(nm) ? mapDel(al_vec_ref(s, 0n), nm) : al_vec_ref(s, 0n)),
      ((al_vec_ref(s, 1n)).has(nm) ? mapDel(al_vec_ref(s, 1n), nm) : al_vec_ref(s, 1n)),
      al_vec_ref(s, 2n),
      al_vec_ref(s, 3n),
      al_vec_ref(s, 4n),
      al_vec_ref(s, 5n)
    ]);
  }
}

/** Pressure scan state `s` with field j (0..5) replaced by `v`. */
export function xaAirOptLvPsSet(s: unknown, j: bigint, v: unknown): unknown {
  return [
    ((j === 0n) ? v : al_vec_ref(s, 0n)),
    ((j === 1n) ? v : al_vec_ref(s, 1n)),
    ((j === 2n) ? v : al_vec_ref(s, 2n)),
    ((j === 3n) ? v : al_vec_ref(s, 3n)),
    ((j === 4n) ? v : al_vec_ref(s, 4n)),
    ((j === 5n) ? v : al_vec_ref(s, 5n))
  ];
}

/** Operands `(var name)` of the destination list `ds`. */
export function xaAirOptLvPressDnames(ds: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return reverse(acc);
  } else {
    return xaAirOptLvPressDnames(tail(ds), cons([sym("var"), nth(0n, head(ds))], acc));
  }
}

/** Type map (name -> type) of the destinations. */
export function xaAirOptLvPressDefs(insts: unknown, i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaAirOptLvPressDefs(insts, al_wrap((i + 1n)), n, xaAirOptLvPressDs(xaAirInstDsts(al_vec_ref(insts, i)), m));
  }
}

/** Type map `m` extended with the (name type ...) entries of a destination or parameter list. */
export function xaAirOptLvPressDs(ds: unknown, m: unknown): unknown {
  if ((ds === null)) {
    return m;
  } else {
    return xaAirOptLvPressDs(tail(ds), mapPut(m, nth(0n, head(ds)), nth(1n, head(ds))));
  }
}

/**
 * Register class ('x XMM or 'g GPR) of a value the vector body reads: its body type (`bt`), else its vector-header
 * parameter type (`pt`), a hoisted broadcast (marked "bc:" in `bm`), else its function-wide type.
 */
export function xaAirOptLvPressOf(nm: unknown, bt: unknown, pt: unknown, bm: unknown, fx: unknown): unknown {
  return xaAirOptLvPressCls((bt.has(nm) ? (bt.get(nm) ?? null) : (pt.has(nm) ? (pt.get(nm) ?? null) : (bm.has(("bc:" + nm)) ? [sym("vec")] : xaAirOptLicmTypeOf(nm, al_vec_ref(fx, 2n))))));
}

/** Register class of a value type: 'x for vector and floating-point types, else 'g (`b1` results live in GPRs too). */
export function xaAirOptLvPressCls(ty: unknown): unknown {
  if (pairp(ty)) {
    return sym("x");
  } else if ((al_equal(ty, "f64") || al_equal(ty, "f32"))) {
    return sym("x");
  } else {
    return sym("g");
  }
}

/** Per-iteration change of byte-position root `r` (a canonical form) when the IV's raw bits advance by `c`. */
export function xaAirOptLvDv(r: unknown, cx: unknown, c: bigint, d: bigint): unknown {
  if ((r === null)) {
    return 0n;
  } else if ((d > 12n)) {
    return null;
  } else if ((al_eq(head(r), sym("bits")) && al_equal(nth(1n, r), [sym("hp"), al_vec_ref(cx, 4n)]))) {
    if (al_truthy(al_vec_ref(cx, 5n))) {
      return c;
    } else {
      return null;
    }
  } else if ((al_eq(head(r), sym("hp")) && al_equal(nth(1n, r), al_vec_ref(cx, 4n)))) {
    if (al_truthy(al_vec_ref(cx, 5n))) {
      return null;
    } else {
      return c;
    }
  } else if ((al_eq(head(r), sym("add")) || al_eq(head(r), sym("sub")))) {
    return xaAirOptLvDv2(r, cx, c, d);
  } else if ((al_eq(head(r), sym("sar")) || al_eq(head(r), sym("x8")) || al_eq(head(r), sym("x4")))) {
    return xaAirOptLvDv1(r, cx, c, d);
  } else if ((al_eq(head(r), sym("o")) || al_eq(head(r), sym("hp")))) {
    return 0n;
  } else if ((al_eq(head(r), sym("bits")) &&
    pairp(nth(1n, r)) &&
    (al_eq(head(nth(1n, r)), sym("o")) || al_eq(head(nth(1n, r)), sym("hp"))))) {
    return 0n;
  } else if ((al_eq(head(r), sym("v")) &&
    al_truthy((() => {
      const e = xaAirOptLvEv([sym("var"), nth(1n, r)], cx, null, xaAirOptLoopMs(new Map()), null, 0n);
      return (pairp(e) && al_bool((nth(3n, e) === null)));
    })()))) {
    return 0n;
  } else {
    return null;
  }
}

/**
 * Change of an untagging ('sar r) (exact when the inner change is a multiple of 8) or a scaling ('x8 / 'x4 r) for
 * xa-air-opt-lv-dv.
 */
export function xaAirOptLvDv1(r: unknown, cx: unknown, c: bigint, d: bigint): unknown {
  const x = xaAirOptLvDv(nth(1n, r), cx, c, al_wrap((d + 1n)));
  if ((!numberp(x))) {
    return null;
  } else if (al_eq(head(r), sym("x8"))) {
    return al_wrap((8n * x));
  } else if (al_eq(head(r), sym("x4"))) {
    return al_wrap((4n * x));
  } else if (((x & 7n) === 0n)) {
    return al_wrap(al_div(x, 8n));
  } else {
    return null;
  }
}

/** Change of a sum or difference root for xa-air-opt-lv-dv. */
export function xaAirOptLvDv2(r: unknown, cx: unknown, c: bigint, d: bigint): unknown {
  const x = xaAirOptLvDv(nth(1n, r), cx, c, al_wrap((d + 1n)));
  const y = xaAirOptLvDv(nth(2n, r), cx, c, al_wrap((d + 1n)));
  if ((numberp(x) && numberp(y))) {
    if (al_eq(head(r), sym("add"))) {
      return al_wrap((x + y));
    } else {
      return al_wrap((x - y));
    }
  } else {
    return null;
  }
}

/**
 * One-lane groups #(u lanes dterm droot trees es c0 early) of the single-latch store entries `es`: each stores
 * element type `ety` at a root advancing `eb` bytes per iteration (IV raw step `c`) and has a value tree.
 */
export function xaAirOptLvSGbuild(es: unknown, cx: unknown, c: bigint, u: bigint, eb: bigint, ety: unknown, lds: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return reverse(acc);
  } else {
    const e = head(es);
    const t0 = (
      (al_equal(nth(2n, e), ety) && al_equal(xaAirOptLvDv(nth(4n, e), cx, c, 0n), eb))
        ? xaAirOptLvVt(nth(8n, e), cx, ety, lds, 0n)
        : null
    );
    if ((t0 === null)) {
      return null;
    } else {
      return xaAirOptLvSGbuild(tail(es), cx, c, u, eb, ety, lds, cons([u, mapPut(new Map(), 0n, e), nth(3n, e), nth(4n, e), [t0], [e], nth(5n, e), null], acc));
    }
  }
}

/** SLP plan (xa-air-opt-lv-ms-plan) of a single-latch trace whose lanes are `u` consecutive iterations. */
export function xaAirOptLvSPlan(ws: unknown, cx: unknown, c: bigint, u: bigint): unknown {
  const es = xaAirOptLvSlpEnts(reverse(al_vec_ref(ws, 4n)), cx, null);
  const ety = (pairp(es) ? nth(2n, head(es)) : "");
  const eb = xaAirOptLvEb(ety);
  const gs = (
    (pairp(es) && (eb > 0n) && (xaListLen(es) <= 4n))
      ? xaAirOptLvSGbuild(es, cx, c, u, eb, ety, al_vec_ref(ws, 3n), null)
      : null
  );
  return xaAirOptLvMsPlan(gs, ety, u, sym("s"), cx, c, new Map(), al_vec_ref(ws, 3n));
}

/** Element type of the first store in walk state `wa`, or "". */
// local
function xaAirOptLvSEty(wa: unknown): unknown {
  const sts = al_vec_ref(wa, 4n);
  const s0 = (pairp(sts) ? tail(head(sts)) : null);
  const a0 = ((s0 === null) ? null : head(xaAirInstArgs(s0)));
  if ((pairp(a0) && al_eq(head(a0), sym("imm-type")))) {
    return al_str(nth(1n, a0));
  } else {
    return "";
  }
}

/** Validate/resize 2-lane groups `gs` for `u` iterations (1 -> 2 lanes, 2 -> 4 lanes) advancing `2*eb` bytes per iter. */
// local
function xaAirOptLvS2Gs(gs: unknown, cx: unknown, c: bigint, u: bigint, eb: bigint, acc: unknown): unknown {
  if ((gs === null)) {
    return reverse(acc);
  } else {
    const gr = head(gs);
    if (((al_vec_ref(gr, 0n) === 2n) &&
      al_equal(xaAirOptLvDv(al_vec_ref(gr, 3n), cx, c, 0n), al_wrap((2n * eb))))) {
      return xaAirOptLvS2Gs(tail(gs), cx, c, u, eb, cons(
        [
          al_wrap((2n * u)),
          al_vec_ref(gr, 1n),
          al_vec_ref(gr, 2n),
          al_vec_ref(gr, 3n),
          al_vec_ref(gr, 4n),
          al_vec_ref(gr, 5n),
          al_vec_ref(gr, 6n),
          null
        ],
        acc
      ));
    } else {
      return null;
    }
  }
}

/** 2x-unrolled single-latch SLP plan (`mode = 's2`, `u = 1` for 128-bit or `u = 2` for 256-bit) over 2-lane groups. */
// local
function xaAirOptLvS2Plan(ws: unknown, cx: unknown, c: bigint, u: bigint): unknown {
  const es = xaAirOptLvSlpEnts(reverse(al_vec_ref(ws, 4n)), cx, null);
  const ety = (pairp(es) ? nth(2n, head(es)) : "");
  const eb = xaAirOptLvEb(ety);
  const ps = ((pairp(es) && (xaAirOptLvVf(ety) === 2n)) ? xaAirOptLvSlpPart(es, null, new Map()) : null);
  const gs0 = (
    (pairp(ps) && (xaListLen(ps) <= 4n))
      ? xaAirOptLvSlpGbuild(ps, cx, ety, al_vec_ref(ws, 3n), null)
      : null
  );
  const gs = ((gs0 === null) ? null : xaAirOptLvS2Gs(gs0, cx, c, u, eb, null));
  return xaAirOptLvMsPlan(gs, ety, u, sym("s2"), cx, c, new Map(), al_vec_ref(ws, 3n));
}

/** 256-bit `s2` plan doubling a 2-lane two-latch `plan` across 2 iterations when `iv.k == iv.step` and ops fit 256-bit. */
// local
function xaAirOptLvW4S2Plan(plan: unknown, ws: unknown, cx: unknown, iv: unknown): unknown {
  const ety = ((plan === null) ? "" : al_vec_ref(plan, 0n));
  const eb = xaAirOptLvEb(ety);
  const c = al_vec_ref(iv, 5n);
  if (((!(plan === null)) &&
    (xaAirOptLvVf(ety) === 2n) &&
    (al_vec_ref(iv, 12n) === c) &&
    al_truthy(xaAirOptLvW4EtyP(ety, al_vec_ref(plan, 2n))))) {
    const gs = xaAirOptLvS2Gs(al_vec_ref(plan, 2n), cx, c, 2n, eb, null);
    if ((gs === null)) {
      return null;
    } else {
      return xaAirOptLvMsPlan(gs, ety, 2n, sym("s2"), cx, c, new Map(), al_vec_ref(ws, 3n));
    }
  } else {
    return null;
  }
}

/** True when every dispatch pair or `'noov` guard of `ps` is in `qs` (so a 256-bit arm never drops a guard). */
// local
function xaAirOptLvSubP(ps: unknown, qs: unknown): unknown {
  return (
    (ps === null)
      ? true
      : (al_truthy(xaAirOptLvMemOpP(head(ps), qs)) ? xaAirOptLvSubP(tail(ps), qs) : null)
  );
}

/** Attempts the iteration-lane SLP rewrite of a canonical single-latch loop (`lp`, `iv`, `step = 1` or 2x-unrolled `step = 2`). */
export function xaAirOptLvSTry(fn: unknown, fx: unknown, lp: unknown, iv: unknown): unknown {
  const c = al_vec_ref(iv, 5n);
  const unit = (al_truthy(al_vec_ref(iv, 2n)) ? 8n : 1n);
  const s2P = al_bool((c === al_wrap((2n * unit))));
  const wa = (
    al_eq(al_vec_ref(iv, 8n), sym("add"))
      ? xaAirOptLvURun(lp, iv, fx, new Map(), new Map())
      : null
  );
  const vf = ((wa === null) ? 0n : xaAirOptLvVf(xaAirOptLvSEty(wa)));
  if (((vf <= 0n) || (al_truthy(s2P) && (!(vf === 2n))))) {
    return null;
  } else {
    const lp2 = [
      al_vec_ref(lp, 0n),
      al_vec_ref(lp, 1n),
      al_vec_ref(lp, 2n),
      al_vec_ref(lp, 3n),
      al_vec_ref(lp, 4n),
      al_vec_ref(lp, 5n),
      al_vec_ref(wa, 8n),
      al_vec_ref(lp, 7n)
    ];
    const iv2 = [
      al_vec_ref(iv, 0n),
      al_vec_ref(iv, 1n),
      al_vec_ref(iv, 2n),
      al_vec_ref(iv, 3n),
      al_vec_ref(iv, 4n),
      c,
      al_vec_ref(iv, 6n),
      al_vec_ref(iv, 7n),
      sym("add"),
      null,
      null,
      null,
      (al_truthy(s2P) ? c : al_wrap((vf * c))),
      (al_truthy(s2P) ? 0n : al_wrap((al_wrap((vf - 1n)) * c)))
    ];
    const hblk = al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n));
    const hps = xaAirBlkParams(hblk);
    const pwfm = xaAirOptLvUPwfMap(hps, xaAirBlkAttrs(hblk), new Map());
    const hinv = xaAirOptLvUHinv(hps, al_vec_ref(lp2, 6n), 0n, al_vec_ref(iv, 0n), new Map());
    const npwf = xaAirOptLvUPwfCnt(hps, al_vec_ref(lp2, 6n), 0n, al_vec_ref(iv, 0n), pwfm, 0n);
    const dk = xaAirOptLoopDisp(lp2, fx, new Map());
    const cx = [lp2, fx, al_vec_ref(dk, 2n), al_vec_ref(wa, 1n), al_vec_ref(iv, 1n), al_vec_ref(iv, 2n), hinv];
    const invOk = al_bool((al_wrap((al_len(hinv) + npwf)) === al_wrap((xaListLen(hps) - 1n))));
    const plan = ((!al_truthy(invOk)) ? null : (al_truthy(s2P) ? xaAirOptLvS2Plan(wa, cx, c, 1n) : xaAirOptLvSPlan(wa, cx, c, vf)));
    const p4 = (
      ((!(plan === null)) && al_truthy(xaAirOptLvW4EtyP(al_vec_ref(plan, 0n), al_vec_ref(plan, 2n))))
        ? (
          al_truthy(s2P)
            ? xaAirOptLvS2Plan(wa, cx, c, 2n)
            : xaAirOptLvSPlan(wa, cx, c, al_wrap((2n * vf)))
        )
        : null
    );
    const plan4 = (
      ((!(p4 === null)) && al_truthy(xaAirOptLvSubP(al_vec_ref(p4, 3n), al_vec_ref(plan, 3n))))
        ? p4
        : null
    );
    if ((plan === null)) {
      return null;
    } else {
      return xaAirOptLvUSlp(fn, fx, lp2, iv2, dk, cx, plan, wa, plan4);
    }
  }
}

/** True when a header parameter other than the IV (index `pidx`) is a loop-carried `f64` (not in `hinv`). */
export function xaAirOptLvUFaccP(hps: unknown, hinv: unknown, pidx: bigint, k: bigint): unknown {
  if ((hps === null)) {
    return null;
  } else if (((!(k === pidx)) && al_equal(nth(1n, head(hps)), "f64") && (!(hinv.has(nth(0n, head(hps))))))) {
    return true;
  } else {
    return xaAirOptLvUFaccP(tail(hps), hinv, pidx, al_wrap((k + 1n)));
  }
}

/** Attempts the hot-path trace / SLP rewrite of the two-latch loop headed by `h`. */
export function xaAirOptLvUTry(fn: unknown, fx: unknown, h: bigint): unknown {
  const g = (al_truthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "acr-preempt")) ? null : xaAirOptLvUGuard(h, fx));
  const lp0 = ((g === null) ? null : xaAirOptLvURec(h, g, fx));
  const iv = (((lp0 === null) || al_eq(lp0, sym("entry"))) ? null : xaAirOptLvUIv(lp0, g, fx));
  const wa = ((iv === null) ? null : xaAirOptLvURun(lp0, iv, fx, new Map(), new Map()));
  if (al_eq(lp0, sym("entry"))) {
    return sym("entry");
  } else if ((wa === null)) {
    return null;
  } else {
    const lp = [
      al_vec_ref(lp0, 0n),
      al_vec_ref(lp0, 1n),
      al_vec_ref(lp0, 2n),
      al_vec_ref(lp0, 3n),
      al_vec_ref(lp0, 4n),
      al_vec_ref(lp0, 5n),
      al_vec_ref(wa, 8n),
      al_vec_ref(lp0, 7n)
    ];
    const hps = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), h));
    const hinv = xaAirOptLvUHinv(hps, al_vec_ref(lp, 6n), 0n, al_vec_ref(iv, 0n), new Map());
    const dk = xaAirOptLoopDisp(lp, fx, new Map());
    const cx = [lp, fx, al_vec_ref(dk, 2n), al_vec_ref(wa, 1n), al_vec_ref(iv, 1n), al_vec_ref(iv, 2n), hinv];
    const plan = ((al_len(hinv) === al_wrap((xaListLen(hps) - 1n))) ? xaAirOptLvSlpPlan(wa, cx) : null);
    const p4a = xaAirOptLvW4Plan(plan);
    const p4b = ((!(p4a === null)) ? p4a : xaAirOptLvW4S2Plan(plan, wa, cx, iv));
    const p4 = (
      ((!(p4b === null)) && al_truthy(xaAirOptLvSubP(al_vec_ref(p4b, 3n), al_vec_ref(plan, 3n))))
        ? p4b
        : null
    );
    const r = ((plan === null) ? null : xaAirOptLvUSlp(fn, fx, lp, iv, dk, cx, plan, wa, p4));
    if ((!(r === null))) {
      return r;
    } else if (((!(plan === null)) && (tail(al_vec_ref(plan, 2n)) === null))) {
      return null;
    } else if (((al_vec_ref(wa, 5n) === null) ||
      al_truthy(xaAirOptLvUFaccP(hps, hinv, al_vec_ref(iv, 0n), 0n)))) {
      return null;
    } else {
      return xaAirOptLvUBuild(fn, fx, lp, iv, dk, cx, null, wa, null);
    }
  }
}

/** True when `insts[i..n)` contains a `call.rt` to an `rt_ffi_*` routine. */
// local
function xaAirOptLoopFfiHasRtP(insts: unknown, i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    if ((al_equal(op, "call.rt") &&
      al_truthy((() => {
        const cn = xaAirVCalleeName(xaAirInstArgs(ins));
        return (stringp(cn) ? stringEqAt(cn, 0n, "rt_ffi_") : null);
      })()))) {
      return true;
    } else {
      return xaAirOptLoopFfiHasRtP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** True when block id `bid` is a cold block containing a `call.rt rt_ffi_*`. */
export function xaAirOptLoopFfiColdP(bid: unknown, blocks: unknown): unknown {
  if ((!numberp(bid))) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, bid);
    const insts = xaAirBlkInsts(blk);
    return (
      al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold"))
        ? xaAirOptLoopFfiHasRtP(insts, 0n, al_len(insts))
        : null
    );
  }
}

/**
 * Returns `(op . need-fix-p)` when `a` is an invariant `i64` (already materializable, `need-fix-p = nil`) or
 * `(l.val.bits pv)` for an invariant `val` var `pv` (`need-fix-p = t`), else nil.
 */
// local
function xaAirOptLoopFfiInvWp(a: unknown, lp: unknown, fx: unknown): unknown {
  if (al_truthy(xaAirOptLoopInvI64P(a, lp, fx))) {
    return cons(a, null);
  } else if ((al_equal(xaAirOptLoopDefOp(a, fx), "l.val.bits") &&
    al_truthy((() => {
      const va = head(xaAirOptLoopDefArgs(a, fx));
      return (
        al_truthy(xaAirOptLicmVarP(va))
          ? (
            al_equal(xaAirOptLicmTypeOf(nth(1n, va), al_vec_ref(fx, 2n)), "val")
              ? xaAirOptLoopInvP(va, lp, fx)
              : null
          )
          : null
      );
    })()))) {
    return cons(head(xaAirOptLoopDefArgs(a, fx)), true);
  } else {
    return null;
  }
}

/** True when operand `a` is `(l.tc.load (type i64) (sym sandbox))`. */
// local
function xaAirOptLoopFfiSbOpP(a: unknown, fx: unknown): unknown {
  const ins = (al_truthy(xaAirOptLicmVarP(a)) ? xaAirOptLoopDef(nth(1n, a), fx) : null);
  return (
    (!(ins === null))
      ? xaAirOptLicmSandboxTcP(xaAirOptLicmOpstr(xaAirInstOp(ins)), xaAirInstArgs(ins))
      : null
  );
}

/** Match `(l.add a0 a1)` as `(wp-spec . wo-spec)` with one invariant base and one linear offset (`sar = nil`, <= 1 term). */
// local
function xaAirOptLoopFfiSumParts(a0: unknown, a1: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const w0 = xaAirOptLoopFfiInvWp(a0, lp, fx);
  const s1 = ((w0 === null) ? null : xaAirOptLoopIdx(a1, lp, iv, fx));
  if (((!(s1 === null)) && (!(al_truthy(nth(2n, s1)))) && (xaListLen(nth(2n, nth(0n, s1))) <= 1n))) {
    return cons(w0, s1);
  } else {
    const w1 = xaAirOptLoopFfiInvWp(a1, lp, fx);
    const s0 = ((w1 === null) ? null : xaAirOptLoopIdx(a0, lp, iv, fx));
    if (((!(s0 === null)) && (!(al_truthy(nth(2n, s0)))) && (xaListLen(nth(2n, nth(0n, s0))) <= 1n))) {
      return cons(w1, s0);
    } else {
      return null;
    }
  }
}

/**
 * Inspect non-cold body block `b` for an FFI guard branching to a cold `rt_ffi_*` block: returns `(kind bid pass-arm
 * wp-spec extra)` or nil.
 */
export function xaAirOptLoopFfiCheck(b: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const blkidx = al_vec_ref(fx, 1n);
  const term = xaAirBlkTerm(al_vec_ref(blocks, b));
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  const c = (
    ((!(term === null)) &&
      al_equal(xaAirOptLicmOpstr(xaAirTermOp(term)), "br") &&
      (xaListLen(targs) === 3n) &&
      al_truthy(xaAirOptLicmVarP(nth(0n, targs))))
      ? nth(0n, targs)
      : null
  );
  const cop = ((c === null) ? "" : xaAirOptLoopDefOp(c, fx));
  const ca = ((c === null) ? null : xaAirOptLoopDefArgs(c, fx));
  const tbid = ((c === null) ? null : (blkidx.get(nth(1n, nth(1n, targs))) ?? null));
  const fbid = ((c === null) ? null : (blkidx.get(nth(1n, nth(2n, targs))) ?? null));
  if (((c === null) || (!(xaListLen(ca) === 2n)))) {
    return null;
  } else if ((al_equal(cop, "l.eq") &&
    al_equal(xaAirOptLoopImm(nth(1n, ca)), 2n) &&
    al_truthy(xaAirOptLoopFfiSbOpP(nth(0n, ca), fx)) &&
    al_truthy(xaAirOptLoopFfiColdP(tbid, blocks)))) {
    return [sym("sb"), b, 2n, null, null];
  } else if ((al_equal(cop, "l.ne") &&
    al_equal(xaAirOptLoopImm(nth(1n, ca)), 2n) &&
    al_truthy(xaAirOptLoopFfiSbOpP(nth(0n, ca), fx)) &&
    al_truthy(xaAirOptLoopFfiColdP(fbid, blocks)))) {
    return [sym("sb"), b, 1n, null, null];
  } else if ((!(al_truthy(xaAirOptLoopFfiColdP(fbid, blocks))))) {
    return null;
  } else if ((al_equal(cop, "l.eq") &&
    al_equal(xaAirOptLoopImm(nth(1n, ca)), 0n) &&
    al_equal(xaAirOptLoopDefOp(nth(0n, ca), fx), "l.and") &&
    al_truthy((() => {
      const aa = xaAirOptLoopDefArgs(nth(0n, ca), fx);
      return (al_bool((xaListLen(aa) === 2n)) && al_equal(xaAirOptLoopImm(nth(1n, aa)), 7n));
    })()))) {
    const ws = xaAirOptLoopFfiInvWp(nth(0n, xaAirOptLoopDefArgs(nth(0n, ca), fx)), lp, fx);
    if ((ws === null)) {
      return null;
    } else {
      return [sym("fix"), b, 1n, ws, null];
    }
  } else if (((al_equal(cop, "l.gt") || al_equal(cop, "l.ge")) && al_equal(xaAirOptLoopImm(nth(1n, ca)), 0n))) {
    const lhs = nth(0n, ca);
    const geP = al_equal(cop, "l.ge");
    const ws = xaAirOptLoopFfiInvWp(lhs, lp, fx);
    if ((!(ws === null))) {
      return [sym("pos"), b, 1n, ws, geP];
    } else if ((al_equal(xaAirOptLoopDefOp(lhs, fx), "l.add") &&
      (xaListLen(xaAirOptLoopDefArgs(lhs, fx)) === 2n))) {
      const la = xaAirOptLoopDefArgs(lhs, fx);
      const sp = xaAirOptLoopFfiSumParts(nth(0n, la), nth(1n, la), lp, iv, fx);
      if ((sp === null)) {
        return null;
      } else {
        return [sym("sum"), b, 1n, head(sp), [tail(sp), geP]];
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Collect FFI guards across non-cold body blocks dominated by the loop guard's continuing arm (up to 64). */
export function xaAirOptLoopFfiChecks(bids: unknown, lp: unknown, iv: unknown, fx: unknown, acc: unknown): unknown {
  if (((bids === null) || (xaListLen(acc) >= 64n))) {
    return reverse(acc);
  } else if (((head(bids) === al_vec_ref(lp, 0n)) ||
    al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(al_vec_ref(al_vec_ref(fx, 0n), head(bids))), "cold")) ||
    (!(al_truthy(xaAirVDomP(
      ((al_vec_ref(fx, 1n)).get(nth(1n, al_vec_ref(iv, 6n))) ?? null),
      head(bids),
      al_vec_ref(fx, 5n)
    )))))) {
    return xaAirOptLoopFfiChecks(tail(bids), lp, iv, fx, acc);
  } else {
    const ck = xaAirOptLoopFfiCheck(head(bids), lp, iv, fx);
    return xaAirOptLoopFfiChecks(tail(bids), lp, iv, fx, ((ck === null) ? acc : cons(ck, acc)));
  }
}

/** Record each FFI guard's forced pass arm in forcing map `m`. */
export function xaAirOptLoopFfiFmap(fcks: unknown, m: unknown): unknown {
  if ((fcks === null)) {
    return m;
  } else {
    return xaAirOptLoopFfiFmap(tail(fcks), mapPut(m, nth(1n, head(fcks)), nth(2n, head(fcks))));
  }
}

/** Force each FFI guard block in cloned blocks `cblks` to jump along its pass arm. */
export function xaAirOptLoopFfiForce(fcks: unknown, cblks: unknown, blocks: unknown, bmap: unknown): unknown {
  if ((fcks === null)) {
    return cblks;
  } else {
    const fc = head(fcks);
    return xaAirOptLoopFfiForce(tail(fcks), xaAirOptLoopForce(cblks, [nth(1n, fc)], blocks, bmap, nth(2n, fc)), blocks, bmap);
  }
}

/** Materialize FFI base `ws = (op . need-fix-p)` into dispatch state `st`, adding `mwp & 7 == 0` when `need-fix-p`. */
// local
function xaAirOptLoopFfiMatWp(ws: unknown, lp: unknown, fx: unknown, am: unknown, st: unknown): unknown {
  const r = xaAirOptLoopMat(head(ws), lp, fx, am, al_vec_ref(st, 2n), 0n);
  if ((r === null)) {
    return null;
  } else {
    const st1 = [al_vec_ref(st, 0n), al_vec_ref(st, 1n), tail(r)];
    if ((!al_truthy(tail(ws)))) {
      return cons(head(r), st1);
    } else {
      const vb = xaAirOptLoopSemit(st1, "lv_fw", "i64", "l.val.bits", [head(r)], fx);
      const tg = xaAirOptLoopSemit(tail(vb), "lv_ft", "i64", "l.and", [head(vb), [sym("imm-i"), 7n]], fx);
      const st2 = xaAirOptLoopGood("l.eq", head(tg), [sym("imm-i"), 0n], tail(tg), fx);
      return cons(head(vb), st2);
    }
  }
}

/** Emit dispatch check for one FFI guard `fc` into `(st . seen)`, or nil if an operand cannot materialize. */
// local
function xaAirOptLoopFfiCond1(fc: unknown, lp: unknown, iv: unknown, fx: unknown, am: unknown, ep: unknown, st: unknown, seen: unknown): unknown {
  const k = nth(0n, fc);
  if (al_eq(k, sym("sb"))) {
    if (seen.has("sb")) {
      return cons(st, seen);
    } else {
      const sb = xaAirOptLoopSemit(
        st,
        "lv_sb",
        "i64",
        "l.tc.load",
        [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
        fx
      );
      const st1 = xaAirOptLoopGood("l.ne", head(sb), [sym("imm-i"), 2n], tail(sb), fx);
      return cons(st1, mapPut(seen, "sb", true));
    }
  } else if (al_eq(k, sym("fix"))) {
    const mw = xaAirOptLoopFfiMatWp(nth(3n, fc), lp, fx, am, st);
    if ((mw === null)) {
      return null;
    } else {
      const key = ("fx:" + al_str(head(mw)));
      if (seen.has(key)) {
        return cons(tail(mw), seen);
      } else {
        const tg = xaAirOptLoopSemit(tail(mw), "lv_ft", "i64", "l.and", [head(mw), [sym("imm-i"), 7n]], fx);
        const st1 = xaAirOptLoopGood("l.eq", head(tg), [sym("imm-i"), 0n], tail(tg), fx);
        return cons(st1, mapPut(seen, key, true));
      }
    }
  } else if (al_eq(k, sym("pos"))) {
    const mw = xaAirOptLoopFfiMatWp(nth(3n, fc), lp, fx, am, st);
    if ((mw === null)) {
      return null;
    } else {
      const op = (al_truthy(nth(4n, fc)) ? "l.ge" : "l.gt");
      const key = (op + (":" + al_str(head(mw))));
      if (seen.has(key)) {
        return cons(tail(mw), seen);
      } else {
        return cons(xaAirOptLoopGood(op, head(mw), [sym("imm-i"), 0n], tail(mw), fx), mapPut(seen, key, true));
      }
    }
  } else {
    const mw = xaAirOptLoopFfiMatWp(nth(3n, fc), lp, fx, am, st);
    const sp = nth(0n, nth(4n, fc));
    const geP = nth(1n, nth(4n, fc));
    const l = nth(0n, sp);
    const rs = (
      ((mw === null) || (nth(1n, l) === null))
        ? ((mw === null) ? null : cons(null, al_vec_ref(tail(mw), 2n)))
        : xaAirOptLoopMat(nth(1n, l), lp, fx, am, al_vec_ref(tail(mw), 2n), 0n)
    );
    const rt = ((rs === null) ? null : xaAirOptLoopMatTs(nth(2n, l), lp, fx, am, tail(rs), null));
    if ((rt === null)) {
      return null;
    } else {
      const st0 = [al_vec_ref(tail(mw), 0n), al_vec_ref(tail(mw), 1n), tail(rt)];
      const sv = head(rs);
      const s = nth(0n, l);
      const bx = al_eq(nth(1n, sp), sym("x"));
      const st1 = ((sv === null) ? st0 : xaAirOptLoopGood("l.ge", sv, [sym("imm-i"), 0n], st0, fx));
      const w0 = (
        (sv === null)
          ? cons(al_vec_ref(ep, (al_truthy(bx) ? 0n : 2n)), st1)
          : xaAirOptLoopOvf("l.mul.ovf", al_vec_ref(ep, (al_truthy(bx) ? 0n : 2n)), sv, st1, fx)
      );
      const w1 = (
        (sv === null)
          ? cons(al_vec_ref(ep, (al_truthy(bx) ? 1n : 3n)), tail(w0))
          : xaAirOptLoopOvf("l.mul.ovf", al_vec_ref(ep, (al_truthy(bx) ? 1n : 3n)), sv, tail(w0), fx)
      );
      const tt = xaAirOptLoopTsum(head(rt), null, tail(w1), fx);
      const lo = xaAirOptLoopGend(head(((s < 0n) ? w1 : w0)), s, head(tt), nth(3n, l), null, tail(tt), fx);
      const hi = xaAirOptLoopGend(head(((s < 0n) ? w0 : w1)), s, head(tt), nth(3n, l), null, tail(lo), fx);
      const sl = xaAirOptLoopOvf("l.add.ovf", head(mw), head(lo), tail(hi), fx);
      const sh = xaAirOptLoopOvf("l.add.ovf", head(mw), head(hi), tail(sl), fx);
      const op = (al_truthy(geP) ? "l.ge" : "l.gt");
      const st2 = xaAirOptLoopGood(
        op,
        head(sh),
        [sym("imm-i"), 0n],
        xaAirOptLoopGood(op, head(sl), [sym("imm-i"), 0n], tail(sh), fx),
        fx
      );
      return cons(st2, seen);
    }
  }
}

/** Emit dispatch checks for all FFI guards `fcks` into `st`, returning updated state or nil. */
export function xaAirOptLoopFfiConds(fcks: unknown, lp: unknown, iv: unknown, fx: unknown, am: unknown, ep: unknown, st: unknown, seen: unknown): unknown {
  if (((fcks === null) || (st === null))) {
    return st;
  } else {
    const r = xaAirOptLoopFfiCond1(head(fcks), lp, iv, fx, am, ep, st, seen);
    if ((r === null)) {
      return null;
    } else {
      return xaAirOptLoopFfiConds(tail(fcks), lp, iv, fx, am, ep, head(r), tail(r));
    }
  }
}

/**
 * True when `args` forwards `ps` unchanged (`((var p0) ... (var pk))`) and (when `uses` is non-nil) every param has
 * at most one operand use.
 */
export function xaAirOptLvIdFwdP(ps: unknown, args: unknown, uses: unknown): unknown {
  if (((ps === null) && (args === null))) {
    return true;
  } else if (((ps === null) || (args === null))) {
    return null;
  } else if (al_truthy((() => {
    const pn = xaAirVParamName(head(ps));
    return (
      al_equal(head(args), [sym("var"), pn])
        ? (
          (uses === null)
            ? true
            : (() => {
              const c = (uses.get(pn) ?? null);
              return (numberp(c) && al_bool((c <= 1n)));
            })()
        )
        : null
    );
  })())) {
    return xaAirOptLvIdFwdP(tail(ps), tail(args), uses);
  } else {
    return null;
  }
}

/** True when any non-entry block has parameters, 0 insts, no attrs, and a `jump` forwarding its params unchanged. */
export function xaAirOptLvAnyTrampP(blocks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const ps = xaAirBlkParams(blk);
    const term = xaAirBlkTerm(blk);
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    if ((pairp(ps) &&
      (xaAirVNinsts(xaAirBlkInsts(blk)) === 0n) &&
      (xaAirBlkAttrs(blk) === null) &&
      (!(term === null)) &&
      al_equal(al_str(xaAirTermOp(term)), "jump") &&
      pairp(targs) &&
      (tail(targs) === null) &&
      al_eq(xaAirVOpTag(head(targs)), sym("blk-ref")) &&
      al_truthy(xaAirOptLvIdFwdP(ps, xaAirVOpArg2(head(targs)), null)))) {
      return true;
    } else {
      return xaAirOptLvAnyTrampP(blocks, al_wrap((b + 1n)), nb);
    }
  }
}

/** Map of back-edge identity jump trampolines `B -> T`. */
export function xaAirOptLvIdTramps(blocks: unknown, b: unknown, nb: unknown, idom: unknown, irr: unknown, uses: unknown, blkidx: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blocks, b);
    const ps = xaAirBlkParams(blk);
    const term = xaAirBlkTerm(blk);
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    const bref = (
      (pairp(ps) &&
        (!irr.has(b)) &&
        (xaAirVNinsts(xaAirBlkInsts(blk)) === 0n) &&
        (xaAirBlkAttrs(blk) === null) &&
        (!(term === null)) &&
        al_equal(al_str(xaAirTermOp(term)), "jump") &&
        pairp(targs) &&
        (tail(targs) === null) &&
        al_eq(xaAirVOpTag(head(targs)), sym("blk-ref")))
        ? head(targs)
        : null
    );
    const tn = ((bref === null) ? null : xaAirVOpArg1(bref));
    const ti = ((tn === null) ? null : (blkidx.get(tn) ?? null));
    return xaAirOptLvIdTramps(blocks, al_wrap((b + 1n)), nb, idom, irr, uses, blkidx, (
      (numberp(ti) &&
        (!(ti === b)) &&
        al_truthy(xaAirVDomP(ti, b, idom)) &&
        al_truthy(xaAirOptLvIdFwdP(ps, xaAirVOpArg2(bref), uses)))
        ? mapPut(m, xaAirBlkName(blk), tn)
        : m
    ));
  }
}

/** Follows trampoline chains in `tm` from `nm` up to `left` steps; returns nil if a cycle or step cap is hit. */
export function xaAirOptLvTrampTgt(nm: unknown, tm: unknown, seen: unknown, left: bigint): unknown {
  const nx = (tm.get(nm) ?? null);
  if ((nx === null)) {
    return nm;
  } else if (((left <= 0n) || seen.has(nx))) {
    return null;
  } else {
    return xaAirOptLvTrampTgt(nx, tm, mapPut(seen, nm, true), al_wrap((left - 1n)));
  }
}

/** Resolves every key `ks` of `tm` to its final target, dropping any cycle or self-mapping entry. */
export function xaAirOptLvTrampRes(ks: unknown, tm: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const t1 = xaAirOptLvTrampTgt(head(ks), tm, mapPut(new Map(), head(ks), true), 16n);
    return xaAirOptLvTrampRes(tail(ks), tm, (((t1 === null) || al_equal(t1, head(ks))) ? acc : mapPut(acc, head(ks), t1)));
  }
}

/** Retargets terminators of `blocks[b..nb-1]` through trampoline map `tm`. */
export function xaAirOptLvTrampRw(blocks: unknown, b: unknown, nb: unknown, tm: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirOptLvTrampRw(blocks, al_wrap((b + 1n)), nb, tm, cons(xaAirOptLoopRetarget(al_vec_ref(blocks, b), tm, null, null), acc));
  }
}

/** Collapses back-edge parameterized identity jump trampolines (merged-latch forwarders left by loop BCE). */
export function xaAirOptLvIdTrampFn(fn: unknown): unknown {
  const b0 = xaAirFnBlocks(fn);
  const n0 = (vecp(b0) ? al_len(b0) : 0n);
  if (((n0 < 3n) ||
    (n0 > 600n) ||
    (!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    (!(al_truthy(xaAirOptLvAnyTrampP(b0, 1n, n0)))))) {
    return fn;
  } else {
    const pr0 = xaAirOptPruneUnreachableCore(b0, xaAirFnBlkidx(fn));
    const f0 = (al_truthy(nth(2n, pr0)) ? xaAirOptRebuildFn(fn, head(pr0)) : fn);
    const blks = xaAirFnBlocks(f0);
    const nb = al_len(blks);
    const bi = xaAirFnBlkidx(f0);
    const cfg = xaAirPwfCfg(blks, 0n, nb, bi, new Map(), new Map());
    const idom = nth(2n, xaAirOptBlksPri(blks, bi));
    const tm0 = xaAirOptLvIdTramps(blks, 1n, nb, idom, tail(cfg), xaAirPwfUses(blks, 0n, nb, new Map()), bi, new Map());
    const tm = ((al_len(tm0) === 0n) ? tm0 : xaAirOptLvTrampRes(mapKeys(tm0), tm0, new Map()));
    if ((al_len(tm) === 0n)) {
      return fn;
    } else {
      const f1 = xaAirOptRebuildFn(f0, xaAirOptLvTrampRw(blks, 0n, nb, tm, null));
      const pr1 = xaAirOptPruneUnreachableCore(xaAirFnBlocks(f1), xaAirFnBlkidx(f1));
      const f2 = (al_truthy(nth(2n, pr1)) ? xaAirOptRebuildFn(f1, head(pr1)) : f1);
      if (al_truthy(xaAirOptLoopFnOkP(f2))) {
        return f2;
      } else {
        return fn;
      }
    }
  }
}

/** Emit a `(vec f64 2)` tree `nd` inside the loop body, memoizing loads in `ms[2]`: `(op . ms)`. */
// local
function xaAirOptLvFrEmitTree(nd: unknown, off: unknown, lmap: unknown, smap: unknown, vty: unknown, ms: unknown, fx: unknown): unknown {
  const tg = head(nd);
  if (al_eq(tg, sym("sc"))) {
    return cons((smap.get(al_str(nth(1n, nd))) ?? null), ms);
  } else if (al_eq(tg, sym("ld"))) {
    const k = al_str(cons(nth(1n, nd), nth(2n, nd)));
    if ((al_vec_ref(ms, 2n)).has(k)) {
      return cons(((al_vec_ref(ms, 2n)).get(k) ?? null), ms);
    } else {
      const ent = (lmap.get(k) ?? null);
      const bo = (
        (tail(ent) === null)
          ? cons(off, ms)
          : xaAirOptLoopEmit(ms, "lv_lo", "i64", "l.add", [off, tail(ent)], fx)
      );
      const ld = xaAirOptLoopEmit(
        tail(bo),
        "lv_vl",
        vty,
        "v.load",
        [[sym("imm-type"), vty], head(ent), head(bo)],
        fx
      );
      return cons(
        head(ld),
        [al_vec_ref(tail(ld), 0n), al_vec_ref(tail(ld), 1n), mapPut(al_vec_ref(tail(ld), 2n), k, head(ld))]
      );
    }
  } else {
    return xaAirOptLvFrEmitOp(nd, off, lmap, smap, vty, ms, fx);
  }
}

/** Arithmetic node emitter for `xa-air-opt-lv-fr-emit-tree` (mutual helper, zero non-tail self-recursion). */
// local
function xaAirOptLvFrEmitOp(nd: unknown, off: unknown, lmap: unknown, smap: unknown, vty: unknown, ms: unknown, fx: unknown): unknown {
  const tg = head(nd);
  if (al_eq(tg, sym("un"))) {
    const rx = xaAirOptLvFrEmitTree(nth(2n, nd), off, lmap, smap, vty, ms, fx);
    return xaAirOptLoopEmit(tail(rx), "lv_vo", vty, nth(1n, nd), [head(rx)], fx);
  } else if (al_eq(tg, sym("bin"))) {
    const rx = xaAirOptLvFrEmitTree(nth(2n, nd), off, lmap, smap, vty, ms, fx);
    const ry = xaAirOptLvFrEmitTree(nth(3n, nd), off, lmap, smap, vty, tail(rx), fx);
    return xaAirOptLoopEmit(tail(ry), "lv_vo", vty, nth(1n, nd), [head(rx), head(ry)], fx);
  } else {
    const rx = xaAirOptLvFrEmitTree(nth(1n, nd), off, lmap, smap, vty, ms, fx);
    const ry = xaAirOptLvFrEmitTree(nth(2n, nd), off, lmap, smap, vty, tail(rx), fx);
    const rz = xaAirOptLvFrEmitTree(nth(3n, nd), off, lmap, smap, vty, tail(ry), fx);
    return xaAirOptLoopEmit(tail(rz), "lv_vf", vty, "v.fma", [head(rx), head(ry), head(rz)], fx);
  }
}

/** Preheader init & bit-equality guards for Mode A pairs `prs`: `(list conds vinits ms)`. */
// local
function xaAirOptLvFrAInits(prs: unknown, dps: unknown, vty: unknown, conds: unknown, vinits: unknown, ms: unknown, fx: unknown): unknown {
  if ((prs === null)) {
    return [conds, reverse(vinits), ms];
  } else {
    const a0 = nth(nth(0n, head(prs)), dps);
    const a1 = nth(nth(1n, head(prs)), dps);
    const b0 = xaAirOptLoopEmit(ms, "lv_b0", "i64", "l.bitcast", [[sym("imm-type"), "i64"], a0], fx);
    const b1 = xaAirOptLoopEmit(tail(b0), "lv_b1", "i64", "l.bitcast", [[sym("imm-type"), "i64"], a1], fx);
    const eq = xaAirOptLoopEmit(tail(b1), "lv_eq", "b1", "l.eq", [head(b0), head(b1)], fx);
    const vi = xaAirOptLoopEmit(tail(eq), "lv_vi", vty, "v.broadcast", [[sym("imm-type"), vty], a0], fx);
    return xaAirOptLvFrAInits(tail(prs), dps, vty, cons(head(eq), conds), cons(head(vi), vinits), tail(vi), fx);
  }
}

/** Emit Mode A body updates for pairs `prs` over vector acc vars `evars`: `(rev-new-vas . ms)`. */
// local
function xaAirOptLvFrASteps(prs: unknown, evars: unknown, off: unknown, lmap: unknown, smap: unknown, vty: unknown, ms: unknown, fx: unknown, acc: unknown): unknown {
  if ((prs === null)) {
    return cons(reverse(acc), ms);
  } else {
    const u = nth(2n, head(prs));
    const va = head(evars);
    const r = (
      al_eq(head(u), sym("ufma"))
        ? (() => {
          const rx = xaAirOptLvFrEmitTree(nth(1n, u), off, lmap, smap, vty, ms, fx);
          const ry = xaAirOptLvFrEmitTree(nth(2n, u), off, lmap, smap, vty, tail(rx), fx);
          return xaAirOptLoopEmit(tail(ry), "lv_va", vty, "v.fma", [head(rx), head(ry), va], fx);
        })()
        : (() => {
          const rt = xaAirOptLvFrEmitTree(nth(3n, u), off, lmap, smap, vty, ms, fx);
          const as = (al_truthy(nth(2n, u)) ? [va, head(rt)] : [head(rt), va]);
          return xaAirOptLoopEmit(tail(rt), "lv_va", vty, nth(1n, u), as, fx);
        })()
    );
    return xaAirOptLvFrASteps(tail(prs), tail(evars), off, lmap, smap, vty, tail(r), fx, cons(head(r), acc));
  }
}

/** Emit Mode B body updates (exact lane 0 then lane 1 fold) for `bspecs`: `(hvars' . ms)`. */
// local
function xaAirOptLvFrBSteps(bspecs: unknown, hvars: unknown, off: unknown, lmap: unknown, smap: unknown, vty: unknown, ms: unknown, fx: unknown): unknown {
  if ((bspecs === null)) {
    return cons(hvars, ms);
  } else {
    const sp = head(bspecs);
    const k = nth(0n, sp);
    const sop = nth(1n, sp);
    const af = nth(2n, sp);
    const ak = nth(k, hvars);
    const rt = xaAirOptLvFrEmitTree(nth(3n, sp), off, lmap, smap, vty, ms, fx);
    const e0 = xaAirOptLoopEmit(
      tail(rt),
      "lv_e0",
      "f64",
      "v.extract",
      [[sym("imm-type"), "f64"], head(rt), [sym("imm-i"), 0n]],
      fx
    );
    const e1 = xaAirOptLoopEmit(
      tail(e0),
      "lv_e1",
      "f64",
      "v.extract",
      [[sym("imm-type"), "f64"], head(rt), [sym("imm-i"), 1n]],
      fx
    );
    const a1 = xaAirOptLoopEmit(
      tail(e1),
      "lv_a1",
      "f64",
      sop,
      (al_truthy(af) ? [ak, head(e0)] : [head(e0), ak]),
      fx
    );
    const a2 = xaAirOptLoopEmit(
      tail(a1),
      "lv_a2",
      "f64",
      sop,
      (al_truthy(af) ? [head(a1), head(e1)] : [head(e1), head(a1)]),
      fx
    );
    return xaAirOptLvFrBSteps(tail(bspecs), xaAirOptLvSetNth(hvars, k, head(a2), 0n, null), off, lmap, smap, vty, tail(a2), fx);
  }
}

/** Set every cache index in `cidxs` of `hvs` to `nl`. */
// local
function xaAirOptLvFrZeroCaches(cidxs: unknown, hvs: unknown, nl: unknown): unknown {
  if ((cidxs === null)) {
    return hvs;
  } else {
    return xaAirOptLvFrZeroCaches(tail(cidxs), xaAirOptLvSetNth(hvs, head(cidxs), nl, 0n, null), nl);
  }
}

/** Extract lanes 0 and 1 of each Mode A exit vector acc `evars` into `hvs`: `(hvs' . ms)`. */
// local
function xaAirOptLvFrAEx(prs: unknown, evars: unknown, hvs: unknown, ms: unknown, fx: unknown): unknown {
  if ((prs === null)) {
    return cons(hvs, ms);
  } else {
    const p = head(prs);
    const e0 = xaAirOptLoopEmit(
      ms,
      "lv_x0",
      "f64",
      "v.extract",
      [[sym("imm-type"), "f64"], head(evars), [sym("imm-i"), 0n]],
      fx
    );
    const e1 = xaAirOptLoopEmit(
      tail(e0),
      "lv_x1",
      "f64",
      "v.extract",
      [[sym("imm-type"), "f64"], head(evars), [sym("imm-i"), 1n]],
      fx
    );
    const h1 = xaAirOptLvSetNth(
      xaAirOptLvSetNth(hvs, nth(0n, p), head(e0), 0n, null),
      nth(1n, p),
      head(e1),
      0n,
      null
    );
    return xaAirOptLvFrAEx(tail(prs), tail(evars), h1, tail(e1), fx);
  }
}

/** Allocate fresh `(name (vec f64 2))` header params for Mode A pairs: `(eps . taken)`. */
// local
function xaAirOptLvFrEps(prs: unknown, vty: unknown, fx: unknown, taken: unknown, acc: unknown): unknown {
  if ((prs === null)) {
    return cons(reverse(acc), taken);
  } else {
    const nm = xaAirOptLicmFresh("lv_va", "_", 0n, al_vec_ref(fx, 2n), taken);
    return xaAirOptLvFrEps(tail(prs), vty, fx, mapPut(taken, nm, true), cons([nm, vty], acc));
  }
}

/** Emit Mode A or Mode B `(vec f64 2)` reduction loop with D1 trip-count fast filter and optional 2x body unroll (4 elems/iter). */
// local
function xaAirOptLvFrEmit(fn: unknown, fx: unknown, lp: unknown, iv: unknown, mode: unknown, specs: unknown, cidxs: unknown, lds: unknown, scs: unknown, nacc: bigint): unknown {
  const vty = [sym("vec"), "f64", 2n];
  const unit = (al_truthy(al_vec_ref(iv, 2n)) ? 8n : 1n);
  const dk = xaAirOptLoopDisp(lp, fx, new Map());
  const u2 = (al_bool((xaListLen(lds) <= 4n)) && al_bool((nacc <= 2n)));
  const ve = (al_truthy(u2) ? 4n : 2n);
  const minE = (al_eq(mode, sym("b")) ? 32n : 16n);
  const am = al_vec_ref(dk, 2n);
  const b0 = xaAirOptLoopB0(iv, dk, xaAirOptLoopMs(al_vec_ref(dk, 3n)), fx);
  const ml = xaAirOptLoopMat(al_vec_ref(iv, 4n), lp, fx, am, tail(b0), 0n);
  const vl = (
    (ml === null)
      ? null
      : xaAirOptLoopEmit2(
        tail(ml),
        "lv_vl",
        "i64",
        "lv_vo",
        "b1",
        "l.sub.ovf",
        [head(ml), [sym("imm-i"), al_wrap((ve * unit))]],
        fx
      )
  );
  const ml2 = (
    (vl === null)
      ? null
      : xaAirOptLoopEmit2(
        nth(2n, vl),
        "lv_ml",
        "i64",
        "lv_mo",
        "b1",
        "l.sub.ovf",
        [head(ml), [sym("imm-i"), al_wrap((minE * unit))]],
        fx
      )
  );
  const nf1 = (
    (ml2 === null)
      ? null
      : xaAirOptLvUNoflags([nth(1n, vl), nth(1n, ml2)], nth(2n, ml2), fx, null)
  );
  const c1 = (
    (nf1 === null)
      ? null
      : xaAirOptLoopEmit(tail(nf1), "lv_ge", "b1", "l.le", [head(b0), nth(0n, ml2)], fx)
  );
  const a1 = ((c1 === null) ? null : xaAirOptLoopAll(cons(head(c1), head(nf1)), tail(c1), fx));
  const hl = (
    (a1 === null)
      ? null
      : xaAirOptLoopEmit(
        xaAirOptLoopMs(al_vec_ref(tail(a1), 1n)),
        "lv_hl",
        "i64",
        "l.add",
        [nth(0n, vl), [sym("imm-i"), al_wrap((al_wrap((ve - 1n)) * unit))]],
        fx
      )
  );
  const cl = (
    (hl === null)
      ? null
      : xaAirOptLvFrChkLds(lds, head(b0), head(hl), iv, lp, fx, am, null, new Map(), tail(hl))
  );
  const sb = ((cl === null) ? null : xaAirOptLvFrBcast(scs, vty, lp, fx, am, new Map(), nth(2n, cl)));
  if ((sb === null)) {
    return null;
  } else {
    const dps = xaAirOptLoopParamVars(al_vec_ref(dk, 1n), null);
    const ai = (
      al_eq(mode, sym("a"))
        ? xaAirOptLvFrAInits(specs, dps, vty, nth(0n, cl), null, tail(sb), fx)
        : [nth(0n, cl), null, tail(sb)]
    );
    const all = xaAirOptLoopAll(nth(0n, ai), nth(2n, ai), fx);
    const tk0 = al_vec_ref(tail(all), 1n);
    const needEx = (al_eq(mode, sym("a")) || pairp(cidxs));
    const d2Nm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_lve", 0n, al_vec_ref(fx, 1n), tk0);
    const vbNm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_vb", 0n, al_vec_ref(fx, 1n), mapPut(tk0, d2Nm, true));
    const veNm = (
      al_truthy(needEx)
        ? xaAirOptLoopFreshBlk(
          al_vec_ref(lp, 5n),
          "_ve",
          0n,
          al_vec_ref(fx, 1n),
          mapPut(mapPut(tk0, d2Nm, true), vbNm, true)
        )
        : null
    );
    const tk1 = (
      al_truthy(needEx)
        ? mapPut(mapPut(mapPut(tk0, d2Nm, true), vbNm, true), veNm, true)
        : mapPut(mapPut(tk0, d2Nm, true), vbNm, true)
    );
    const epr = (al_eq(mode, sym("a")) ? xaAirOptLvFrEps(specs, vty, fx, tk1, null) : cons(null, tk1));
    const vh = xaAirOptLvMkVhdr(lp, iv, fx, nth(0n, vl), head(epr), vbNm, veNm, tail(epr));
    const off = xaAirOptLvByteOff(nth(4n, vh), iv, 8n, 11n, xaAirOptLoopMs(nth(5n, vh)), fx);
    const st1 = (
      al_eq(mode, sym("a"))
        ? xaAirOptLvFrASteps(specs, nth(3n, vh), head(off), nth(1n, cl), head(sb), vty, tail(off), fx, null)
        : xaAirOptLvFrBSteps(specs, nth(2n, vh), head(off), nth(1n, cl), head(sb), vty, tail(off), fx)
    );
    const st = (
      (!al_truthy(u2))
        ? st1
        : (() => {
          const m1 = [al_vec_ref(tail(st1), 0n), al_vec_ref(tail(st1), 1n), new Map()];
          const o2 = xaAirOptLoopEmit(m1, "lv_o2", "i64", "l.add", [head(off), [sym("imm-i"), 16n]], fx);
          if (al_eq(mode, sym("a"))) {
            return xaAirOptLvFrASteps(specs, head(st1), head(o2), nth(1n, cl), head(sb), vty, tail(o2), fx, null);
          } else {
            return xaAirOptLvFrBSteps(specs, head(st1), head(o2), nth(1n, cl), head(sb), vty, tail(o2), fx);
          }
        })()
    );
    const in_ = xaAirOptLvStepIv(
      nth(4n, vh),
      iv,
      (al_eq(mode, sym("a")) ? (al_truthy(u2) ? 2n : 1n) : (al_truthy(u2) ? 4n : 2n)),
      tail(st),
      fx
    );
    const jargs = (
      al_eq(mode, sym("a"))
        ? append(xaAirOptLvSetNth(nth(2n, vh), al_vec_ref(iv, 0n), head(in_), 0n, null), head(st))
        : xaAirOptLvSetNth(head(st), al_vec_ref(iv, 0n), head(in_), 0n, null)
    );
    const vbody = xaAirMkBlk(
      -1n,
      vbNm,
      null,
      xaAirListToVec(reverse(al_vec_ref(tail(in_), 0n))),
      xaAirOptLoopJump([sym("blk-ref"), nth(1n, vh), jargs]),
      null
    );
    const vexit = (
      (!al_truthy(needEx))
        ? null
        : xaAirOptLvFrMkExit(veNm, lp, mode, specs, cidxs, vty, fx, al_vec_ref(tail(in_), 1n))
    );
    const href = [sym("blk-ref"), al_vec_ref(lp, 5n), dps];
    const dblk = xaAirOptLoopDispBlk(
      dk,
      tail(a1),
      xaAirMkTerm("br", [head(a1), [sym("blk-ref"), d2Nm, null], href], null, null)
    );
    const d2blk = xaAirMkBlk(
      -1n,
      d2Nm,
      null,
      xaAirListToVec(reverse(al_vec_ref(tail(all), 0n))),
      xaAirMkTerm(
        "br",
        [head(all), [sym("blk-ref"), nth(1n, vh), append(dps, nth(1n, ai))], href],
        null,
        null
      ),
      null
    );
    const nblks = (
      al_truthy(needEx)
        ? [dblk, d2blk, nth(0n, vh), vbody, vexit]
        : [dblk, d2blk, nth(0n, vh), vbody]
    );
    return cons(xaAirOptLoopAssemble(fn, fx, lp, new Map(), nblks, al_vec_ref(dk, 0n)), nth(1n, vh));
  }
}

/** Build exit block `ve-nm` for Mode A (extract paired lanes) and/or lazy-rebox caches (reset `cidxs` to `nil`). */
// local
function xaAirOptLvFrMkExit(veNm: unknown, lp: unknown, mode: unknown, specs: unknown, cidxs: unknown, vty: unknown, fx: unknown, taken: unknown): unknown {
  const hps = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
  const rn = xaAirOptLoopNameVals(hps, fx, new Map(), taken);
  const eps0 = xaAirOptLoopRenParams(hps, head(rn), null);
  const hvs0 = xaAirOptLoopParamVars(eps0, null);
  const epr = (al_eq(mode, sym("a")) ? xaAirOptLvFrEps(specs, vty, fx, tail(rn), null) : cons(null, tail(rn)));
  const ms0 = xaAirOptLoopMs(tail(epr));
  const ex1 = (
    al_eq(mode, sym("a"))
      ? xaAirOptLvFrAEx(specs, xaAirOptLoopParamVars(head(epr), null), hvs0, ms0, fx)
      : cons(hvs0, ms0)
  );
  const nl = (
    pairp(cidxs)
      ? xaAirOptLoopEmit(tail(ex1), "lv_nl", "val", "h.const", [[sym("imm-nil")]], fx)
      : cons(null, tail(ex1))
  );
  const hvs2 = (pairp(cidxs) ? xaAirOptLvFrZeroCaches(cidxs, head(ex1), head(nl)) : head(ex1));
  return xaAirMkBlk(
    -1n,
    veNm,
    append(eps0, head(epr)),
    xaAirListToVec(reverse(al_vec_ref(tail(nl), 0n))),
    xaAirOptLoopJump([sym("blk-ref"), al_vec_ref(lp, 5n), hvs2]),
    null
  );
}

/** Collect all expression trees from Mode A pairs or Mode B specs for `xa-air-opt-lv-fr-scan`. */
// local
function xaAirOptLvFrTrees(mode: unknown, specs: unknown, acc: unknown): unknown {
  if ((specs === null)) {
    return acc;
  } else if (al_eq(mode, sym("a"))) {
    const u = nth(2n, head(specs));
    return xaAirOptLvFrTrees(mode, tail(specs), (al_eq(head(u), sym("ufma")) ? cons(nth(1n, u), cons(nth(2n, u), acc)) : cons(nth(3n, u), acc)));
  } else {
    return xaAirOptLvFrTrees(mode, tail(specs), cons(nth(3n, head(specs)), acc));
  }
}

/** Count loads in `lds` carrying non-empty invariant offset addends (`invs`). */
// local
function xaAirOptLvFrNoffs(lds: unknown, n: bigint): unknown {
  if ((lds === null)) {
    return n;
  } else {
    return xaAirOptLvFrNoffs(tail(lds), (pairp(tail(head(lds))) ? al_wrap((n + 1n)) : n));
  }
}

/** Try bit-exact `(vec f64 2)` reduction vectorization (Mode A: 2x-unrolled paired accs; Mode B: `2..4` acc term SIMD). */
export function xaAirOptLvTryF64Red(fn: unknown, fx: unknown, lp: unknown, iv: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const bids = al_vec_ref(lp, 2n);
  const unit = (al_truthy(al_vec_ref(iv, 2n)) ? 8n : 1n);
  const mode = ((al_vec_ref(iv, 5n) === al_wrap((2n * unit))) ? sym("a") : ((al_vec_ref(iv, 5n) === unit) ? sym("b") : null));
  const tbid = ((al_vec_ref(fx, 1n)).get(nth(1n, al_vec_ref(iv, 6n))) ?? null);
  const tblk = (
    ((!(mode === null)) && (xaListLen(bids) === 2n) && numberp(tbid))
      ? al_vec_ref(blocks, tbid)
      : null
  );
  const mc = (
    ((!(tblk === null)) && al_truthy(xaAirOptLvPureBlkP(tblk)))
      ? xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0n, al_len(xaAirBlkInsts(tblk)), 0n, 0n)
      : null
  );
  if ((!(pairp(mc) && (head(mc) >= 1n) && (tail(mc) === 0n)))) {
    return null;
  } else {
    const hps = xaAirBlkParams(al_vec_ref(blocks, al_vec_ref(lp, 0n)));
    const cmap = xaAirOptLvMvCacheMap(lp, iv, fx);
    const pr = xaAirOptLvFrParams(hps, 0n, iv, lp, cmap, fx, null, null);
    const accs = ((pr === null) ? null : head(pr));
    const nacc = xaListLen(accs);
    if (((pr === null) || (nacc < 2n) || (nacc > 4n))) {
      return null;
    } else if (al_eq(mode, sym("a"))) {
      const sp = (
        ((nacc === 2n) || (nacc === 4n))
          ? xaAirOptLvFrSplitA(accs, hps, lp, iv, fx, null, null)
          : null
      );
      const prs = (
        (pairp(sp) && (xaListLen(head(sp)) === xaListLen(tail(sp))))
          ? xaAirOptLvFrPairA(head(sp), tail(sp), new Map(), null)
          : null
      );
      const sc = (
        pairp(prs)
          ? xaAirOptLvFrScan(xaAirOptLvFrTrees(sym("a"), prs, null), null, null, null, 0n)
          : null
      );
      if ((pairp(sc) &&
        (xaListLen(nth(0n, sc)) >= 1n) &&
        (xaListLen(nth(0n, sc)) <= 5n) &&
        (xaListLen(nth(1n, sc)) <= 6n))) {
        return xaAirOptLvFrEmit(fn, fx, lp, iv, sym("a"), prs, tail(pr), nth(0n, sc), nth(1n, sc), nacc);
      } else {
        return null;
      }
    } else {
      const bs = xaAirOptLvFrMatchB(accs, hps, lp, iv, fx, null);
      const sc = (
        pairp(bs)
          ? xaAirOptLvFrScan(xaAirOptLvFrTrees(sym("b"), bs, null), null, null, null, 0n)
          : null
      );
      const nlds = (pairp(sc) ? xaListLen(nth(0n, sc)) : 0n);
      const noffs = (pairp(sc) ? xaAirOptLvFrNoffs(nth(0n, sc), 0n) : 0n);
      if ((pairp(sc) &&
        (al_wrap((nlds + nth(3n, sc))) > al_wrap((noffs + nacc))) &&
        (nlds >= 1n) &&
        (nlds <= 5n) &&
        (xaListLen(nth(1n, sc)) <= 4n))) {
        return xaAirOptLvFrEmit(fn, fx, lp, iv, sym("b"), bs, tail(pr), nth(0n, sc), nth(1n, sc), nacc);
      } else {
        return null;
      }
    }
  }
}

/** True when a cache `l.select` with condition `cond-op` and new/nil on true arm iff `arm-t` matches `ula` of `unm`. */
export function xaAirOptLvCacheSelMatchP(condOp: unknown, armT: unknown, fvOrNil: unknown, unm: unknown, ula: unknown, fx: unknown): unknown {
  const uop = xaAirOptLoopDefOp(ula, fx);
  const uas = xaAirOptLoopDefArgs(ula, fx);
  const uv = [sym("var"), unm];
  if ((al_equal(uop, "l.select") && (xaListLen(uas) === 3n) && al_equal(nth(0n, uas), condOp))) {
    if (al_truthy(armT)) {
      return (al_equal(nth(2n, uas), uv) && (al_bool((fvOrNil === null)) || al_equal(nth(1n, uas), fvOrNil)));
    } else {
      return (al_equal(nth(1n, uas), uv) && (al_bool((fvOrNil === null)) || al_equal(nth(2n, uas), fvOrNil)));
    }
  } else if (((al_equal(uop, "l.fmin") || al_equal(uop, "l.fmax")) &&
    (xaListLen(uas) === 2n) &&
    al_equal(nth(1n, uas), uv) &&
    ((fvOrNil === null) || al_equal(nth(0n, uas), fvOrNil)) &&
    al_equal(xaAirOptLoopDefOp(condOp, fx), "l.fcmp"))) {
    const fa = xaAirOptLoopDefArgs(condOp, fx);
    const cc = (
      ((xaListLen(fa) === 3n) && pairp(nth(0n, fa)) && al_eq(head(nth(0n, fa)), sym("imm-sym")))
        ? al_str(nth(1n, nth(0n, fa)))
        : null
    );
    const vop = (al_equal(uop, "l.fmin") ? "v.min" : "v.max");
    return (
      (al_equal(cc, "olt") || al_equal(cc, "ogt")) &&
      al_equal(xaAirOptLvMmDir(cc, nth(1n, fa), nth(2n, fa), nth(0n, uas), uv, armT), cons(vop, null))
    );
  } else {
    return null;
  }
}

/** True when `la` resets cache `cnm` (3 total uses) to `nil` on the exact min/max update condition of `uidx`. */
export function xaAirOptLvFmmCacheLaOkP(la: unknown, cnm: unknown, uidx: bigint, lp: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const hps = xaAirBlkParams(al_vec_ref(blocks, al_vec_ref(lp, 0n)));
  const as = (al_equal(xaAirOptLoopDefOp(la, fx), "l.select") ? xaAirOptLoopDefArgs(la, fx) : null);
  const cv = [sym("var"), cnm];
  const nlT = (
    al_bool((xaListLen(as) === 3n)) &&
    (
      al_equal(nth(2n, as), cv) &&
      (
        al_equal(xaAirOptLoopDefOp(nth(1n, as), fx), "h.const") &&
        al_equal(xaAirOptLoopDefArgs(nth(1n, as), fx), [[sym("imm-nil")]])
      )
    )
  );
  const nlF = (
    al_bool((xaListLen(as) === 3n)) &&
    (
      al_equal(nth(1n, as), cv) &&
      (
        al_equal(xaAirOptLoopDefOp(nth(2n, as), fx), "h.const") &&
        al_equal(xaAirOptLoopDefArgs(nth(2n, as), fx), [[sym("imm-nil")]])
      )
    )
  );
  return (
    al_truthy((al_truthy(nlT) ? nlT : nlF))
      ? (
        (xaAirOptLvVarUses(blocks, 0n, al_len(blocks), cv, 0n) === 3n)
          ? xaAirOptLvCacheSelMatchP(nth(0n, as), nlT, null, nth(0n, nth(uidx, hps)), nth(uidx, al_vec_ref(lp, 6n)), fx)
          : null
      )
      : null
  );
}

/** True when every `(cidx . uidx)` pair in `cidxs` targets a matched accumulator `uidx` in `items`. */
export function xaAirOptLvFmmCidxsOkP(cidxs: unknown, items: unknown): unknown {
  return (
    (cidxs === null)
      ? true
      : (
        al_truthy(xaAirOptLvFmmHasUidxP(tail(head(cidxs)), items))
          ? xaAirOptLvFmmCidxsOkP(tail(cidxs), items)
          : null
      )
  );
}

/** True when accumulator index `uidx` appears in Family 5 `items`. */
// local
function xaAirOptLvFmmHasUidxP(uidx: bigint, items: unknown): unknown {
  return (
    pairp(items)
      ? ((nth(2n, head(items)) === uidx) ? true : xaAirOptLvFmmHasUidxP(uidx, tail(items)))
      : null
  );
}

