// [Alien pure view (ts) | 88 fns, 0 structs | 0 effectful]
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
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Apply one script step `(round rule a b)` to ref through its checked applier, returning the new ref or 'fail. A step
 * of a later round first discards the cached analysis, so every round re-proves on a fresh post-fixpoint.
 */
export function xaBeLeafUbStep(ref: unknown, step: unknown): unknown {
  const rnd = nth(0n, step);
  const rule = nth(1n, step);
  const a = nth(2n, step);
  const b = nth(3n, step);
  const ref0 = ((rnd > (ref.get("round") ?? null)) ? xaBeLeafRwDirty(mapPut(ref, "round", rnd)) : ref);
  if ((rnd < (ref.get("round") ?? null))) {
    return sym("fail");
  } else if (al_eq(rule, sym("r0"))) {
    return xaBeLeafRwR0(ref0, a);
  } else if (al_eq(rule, sym("r1"))) {
    return xaBeLeafRwR1(ref0, a);
  } else if (al_eq(rule, sym("r2"))) {
    return xaBeLeafRwR2(ref0, a);
  } else if (al_eq(rule, sym("r2z"))) {
    return xaBeLeafRwR2z(ref0, a);
  } else if (al_eq(rule, sym("r3"))) {
    return xaBeLeafRwR3(ref0, a);
  } else if (al_eq(rule, sym("r3w"))) {
    return xaBeLeafRwR3w(ref0, a);
  } else if (al_eq(rule, sym("r5"))) {
    return xaBeLeafRwR5(ref0, a);
  } else if (al_eq(rule, sym("r5u"))) {
    return xaBeLeafRwR5u(ref0, a);
  } else if (al_eq(rule, sym("r5f"))) {
    return xaBeLeafRwR5f(ref0);
  } else if (al_eq(rule, sym("r6"))) {
    return xaBeLeafRwR6(ref0, a);
  } else if (al_eq(rule, sym("r6final"))) {
    return xaBeLeafRwR6Final(ref0);
  } else if (al_eq(rule, sym("r7"))) {
    return xaBeLeafRwR7(ref0, a);
  } else if (al_eq(rule, sym("r7b"))) {
    return xaBeLeafRwR7b(ref0);
  } else if (al_eq(rule, sym("r8"))) {
    return xaBeLeafRwR8(ref0, a);
  } else if (al_eq(rule, sym("r9"))) {
    return xaBeLeafRwR9(ref0, a);
  } else if (al_eq(rule, sym("r10"))) {
    return xaBeLeafRwR10(ref0, a);
  } else if (al_eq(rule, sym("r10p"))) {
    return xaBeLeafRwR10p(ref0, a, b);
  } else if (al_eq(rule, sym("r11u"))) {
    return xaBeLeafRwR11U64(ref0, a);
  } else if (al_eq(rule, sym("r11b"))) {
    return xaBeLeafRwR11Bool(ref0, a);
  } else if (al_eq(rule, sym("r11bj"))) {
    return xaBeLeafRwR11BoolJoint(ref0);
  } else if (al_eq(rule, sym("r11f"))) {
    return xaBeLeafRwR11F64(ref0);
  } else {
    return sym("fail");
  }
}

/** Search state `(ref script-rev applied-p)`: try step; on success record it. */
export function xaBeLeafUbTry(s: unknown, step: unknown): unknown {
  const r = xaBeLeafUbStep(nth(0n, s), step);
  if (al_eq(r, sym("fail"))) {
    return s;
  } else {
    return [r, cons(step, nth(1n, s)), true];
  }
}

/** Try `(rnd rule x)` for every x of xs. */
export function xaBeLeafUbTryEach(s: unknown, rnd: unknown, rule: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return s;
  } else {
    return xaBeLeafUbTryEach(xaBeLeafUbTry(s, [rnd, rule, head(xs)]), rnd, rule, tail(xs));
  }
}

/** Blocks of ref carrying `cold` with at least two incoming references (Step 3b candidates). */
export function xaBeLeafUbSharedCold(ref: unknown, ns: unknown): unknown {
  return xaBeLeafUbSharedColdAcc(ref, ns, null);
}

export function xaBeLeafUbSharedColdAcc(ref: unknown, ns: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return reverse(acc);
  } else if ((al_truthy(xaBeLeafRwColdP(xaBeLeafRwBlk(ref, head(ns)))) &&
    (xaListLen(xaBeLeafRwRefsTo(ref, head(ns))) >= 2n))) {
    return xaBeLeafUbSharedColdAcc(ref, tail(ns), cons(head(ns), acc));
  } else {
    return xaBeLeafUbSharedColdAcc(ref, tail(ns), acc);
  }
}

/** Names of blocks of ref ending in `br` / `ret`, and of cold-or-trap blocks. */
export function xaBeLeafUbBlksByTop(ref: unknown, ns: unknown, top: unknown): unknown {
  return xaBeLeafUbBlksByTopAcc(ref, ns, top, null);
}

export function xaBeLeafUbBlksByTopAcc(ref: unknown, ns: unknown, top: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return reverse(acc);
  } else if (al_equal(xaBeLeafRwTop(xaBeLeafRwBlk(ref, head(ns))), top)) {
    return xaBeLeafUbBlksByTopAcc(ref, tail(ns), top, cons(head(ns), acc));
  } else {
    return xaBeLeafUbBlksByTopAcc(ref, tail(ns), top, acc);
  }
}

export function xaBeLeafUbBailCands(ref: unknown, ns: unknown): unknown {
  return xaBeLeafUbBailCandsAcc(ref, ns, null);
}

export function xaBeLeafUbBailCandsAcc(ref: unknown, ns: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return reverse(acc);
  } else if (al_truthy((() => {
    const b = xaBeLeafRwBlk(ref, head(ns));
    return (
      (!al_truthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b))))
        ? al_or(xaBeLeafRwColdP(b), () => al_equal(xaBeLeafRwTop(b), "trap"))
        : null
    );
  })())) {
    return xaBeLeafUbBailCandsAcc(ref, tail(ns), cons(head(ns), acc));
  } else {
    return xaBeLeafUbBailCandsAcc(ref, tail(ns), acc);
  }
}

/** Destinations of every `val` select (R7 candidates) and every division (R9 candidates). */
export function xaBeLeafUbInstsWhere(ref: unknown, ns: unknown, ops: unknown, ty: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafUbInstsWhere(ref, tail(ns), ops, ty, xaBeLeafUbIw(xaBeLeafRbInsts(xaBeLeafRwBlk(ref, head(ns))), ops, ty, acc));
  }
}

export function xaBeLeafUbIw(is: unknown, ops: unknown, ty: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return acc;
  } else if ((al_truthy(member(xaBeLeafRwOp(head(is)), ops)) &&
    ((ty === null) || al_equal(xaBeLeafRwDty(head(is)), ty)))) {
    return xaBeLeafUbIw(tail(is), ops, ty, cons(xaBeLeafRwD0(head(is)), acc));
  } else {
    return xaBeLeafUbIw(tail(is), ops, ty, acc);
  }
}

/** Unused parameters `(blk . j)` of non-entry blocks (R10 all-edge prune candidates), highest index first. */
export function xaBeLeafUbDeadParams(ref: unknown, ns: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return acc;
  } else {
    return xaBeLeafUbDeadParams(ref, tail(ns), xaBeLeafUbDp(ref, head(ns), xaBeLeafRbParams(xaBeLeafRwBlk(ref, head(ns))), 0n, acc));
  }
}

export function xaBeLeafUbDp(ref: unknown, bn: unknown, ps: unknown, j: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else if ((xaBeLeafRwNuses(ref, head(head(ps))) === 0n)) {
    return xaBeLeafUbDp(ref, bn, tail(ps), al_wrap((j + 1n)), cons(cons(bn, j), acc));
  } else {
    return xaBeLeafUbDp(ref, bn, tail(ps), al_wrap((j + 1n)), acc);
  }
}

export function xaBeLeafUbTryDps(s: unknown, rnd: unknown, dps: unknown): unknown {
  if ((dps === null)) {
    return s;
  } else {
    return xaBeLeafUbTryDps(xaBeLeafUbTry(s, [rnd, sym("r10p"), head(head(dps)), tail(head(dps))]), rnd, tail(dps));
  }
}

/** R10 to a fixpoint over every dead pure instruction. */
export function xaBeLeafUbDce(s: unknown, rnd: unknown, fuel: unknown): unknown {
  const s1 = xaBeLeafUbTryEach([nth(0n, s), nth(1n, s), null], rnd, sym("r10"), reverse(xaBeLeafRwAllDsts(nth(0n, s))));
  if (((!(al_truthy(nth(2n, s1)))) || (fuel <= 0n))) {
    return [nth(0n, s1), nth(1n, s1), al_or(nth(2n, s), () => nth(2n, s1))];
  } else {
    return xaBeLeafUbDce([nth(0n, s1), nth(1n, s1), true], rnd, al_wrap((fuel - 1n)));
  }
}

/**
 * Phase 0 (Steps 3b, 3a, R11 carriers): split shared cold blocks, try each parameter carrier, the joint `raw-bool`
 * and `raw-f64` batches, the I1 sandbox folds (both `br` and loop-versioning `l.zext`), and box-only R5f.
 */
export function xaBeLeafUbPhase0(s: unknown): unknown {
  const ref = nth(0n, s);
  const s1 = xaBeLeafUbTryEach(s, 0n, sym("r0"), xaBeLeafUbSharedCold(ref, (ref.get("order") ?? null)));
  const s2 = xaBeLeafUbCarriers(s1, ((nth(0n, s1)).get("params") ?? null));
  const s2b = (
    pairp(xaBeLeafRwPendingBool(nth(0n, s2), ((nth(0n, s2)).get("params") ?? null)))
      ? xaBeLeafUbTry(s2, [0n, sym("r11bj")])
      : s2
  );
  const s3 = (
    pairp(xaBeLeafRwPendingF64(nth(0n, s2b), ((nth(0n, s2b)).get("params") ?? null)))
      ? xaBeLeafUbTry(s2b, [0n, sym("r11f")])
      : s2b
  );
  const s4 = xaBeLeafUbTryEach(s3, 0n, sym("r2"), xaBeLeafUbBlksByTop(nth(0n, s3), ((nth(0n, s3)).get("order") ?? null), "br"));
  const s4z = xaBeLeafUbTryEach(s4, 0n, sym("r2z"), xaBeLeafUbInstsWhere(nth(0n, s4), ((nth(0n, s4)).get("order") ?? null), ["l.zext"], "i64", null));
  return xaBeLeafUbTry(s4z, [0n, sym("r5f")]);
}

export function xaBeLeafUbCarriers(s: unknown, ps: unknown): unknown {
  if ((ps === null)) {
    return s;
  } else {
    const pn = head(head(ps));
    const tg = (((nth(0n, s)).get("tags") ?? null).get(pn) ?? null);
    return xaBeLeafUbCarriers((al_equal(tg, "val-bool-pending") ? xaBeLeafUbTry(s, [0n, sym("r11b"), pn]) : ((al_equal(tg, "tagged-60-unsigned") || al_equal(tg, "tagged-61-signed")) ? xaBeLeafUbTry(s, [0n, sym("r11u"), pn]) : s)), tail(ps));
  }
}

/**
 * One Step 3e round r: fold proven-constant branches (prune), collapse wide reads and wide writes, return boxes and
 * fixnum-range u64/i64 boxes, booleans (single select and closed networks), fresh f64 boxes, delete dead code, then
 * rewrite every cold/trap block strictly inside PRE to `(trap "leaf_bail")`.
 */
export function xaBeLeafUbRound(s: unknown, r: unknown): unknown {
  const s0 = [nth(0n, s), nth(1n, s), null];
  const s1 = xaBeLeafUbTryEach(s0, r, sym("r1"), xaBeLeafUbBlksByTop(nth(0n, s0), ((nth(0n, s0)).get("order") ?? null), "br"));
  const s2 = xaBeLeafUbTryEach(s1, r, sym("r3"), ((nth(0n, s1)).get("order") ?? null));
  const s2w = xaBeLeafUbTryEach(s2, r, sym("r3w"), ((nth(0n, s2)).get("order") ?? null));
  const s3 = xaBeLeafUbTryEach(s2w, r, sym("r5"), xaBeLeafUbBlksByTop(nth(0n, s2w), ((nth(0n, s2w)).get("order") ?? null), "ret"));
  const s3u = xaBeLeafUbTryEach(s3, r, sym("r5u"), xaBeLeafUbInstsWhere(nth(0n, s3), ((nth(0n, s3)).get("order") ?? null), ["call.rt"], "val", null));
  const s4 = xaBeLeafUbTryEach(s3u, r, sym("r7"), xaBeLeafUbInstsWhere(nth(0n, s3u), ((nth(0n, s3u)).get("order") ?? null), ["l.select"], "val", null));
  const s4b = xaBeLeafUbTry(s4, [r, sym("r7b")]);
  const s5 = xaBeLeafUbTry(s4b, [r, sym("r5f")]);
  const s6 = xaBeLeafUbDce(s5, r, 64n);
  const s7 = xaBeLeafUbTryDps(s6, r, xaBeLeafUbDeadParams(nth(0n, s6), tail(((nth(0n, s6)).get("order") ?? null)), null));
  const s8 = xaBeLeafUbTryEach(s7, r, sym("r8"), xaBeLeafUbBailCands(nth(0n, s7), ((nth(0n, s7)).get("order") ?? null)));
  return s8;
}

/** Iterate Step 3e rounds until no block changes (the CFG only shrinks, so at most one round per edge plus slack). */
export function xaBeLeafUbRounds(s: unknown, r: unknown, cap: unknown): unknown {
  const s1 = xaBeLeafUbRound(s, r);
  if (((!(al_truthy(nth(2n, s1)))) || (r >= cap))) {
    return cons(s1, r);
  } else {
    return xaBeLeafUbRounds(s1, al_wrap((r + 1n)), cap);
  }
}

/**
 * Step 3d tail and Step 3e division work in the final round f: per-`ret` conversions, the uniform return type,
 * `u32` stripping / witnessed `nz`, and dead-code removal.
 */
export function xaBeLeafUbFinish(s: unknown, f: unknown): unknown {
  const s1 = xaBeLeafUbTryEach([nth(0n, s), nth(1n, s), null], f, sym("r6"), xaBeLeafUbBlksByTop(nth(0n, s), ((nth(0n, s)).get("order") ?? null), "ret"));
  const s2 = xaBeLeafUbTry(s1, [f, sym("r6final")]);
  const s3 = xaBeLeafUbTryEach(s2, f, sym("r9"), xaBeLeafUbInstsWhere(nth(0n, s2), ((nth(0n, s2)).get("order") ?? null), ["l.sdiv", "l.srem", "l.udiv", "l.urem"], null, null));
  const s4 = xaBeLeafUbDce(s3, f, 64n);
  return xaBeLeafUbTryDps(s4, f, xaBeLeafUbDeadParams(nth(0n, s4), tail(((nth(0n, s4)).get("order") ?? null)), null));
}

/**
 * Audited AIR-L allowlist of unified leaf clones (Section 3.3): pure scalar ops, scalar FP, `ffi`-capable foreign
 * memory ops, carry/overflow, and division (destination `i64`). Every other opcode fails closed.
 */
export function xaBeLeafUbOpOkP(op: unknown): unknown {
  return al_or(
    xaBeX64LeafAirOpOkP(op),
    () => xaBeX64LeafInP(
      op,
      [
        "l.fadd",
        "l.fsub",
        "l.fmul",
        "l.fdiv",
        "l.fsqrt",
        "l.fmin",
        "l.fmax",
        "l.fcmp",
        "l.cvt.f64.i64",
        "l.bitcast",
        "l.i64.to.ptr",
        "l.load",
        "l.loadx",
        "l.store",
        "l.storex",
        "l.memcpy",
        "l.cvt.f64.f32",
        "l.cvt.f32.f64",
        "l.umulh",
        "l.mulh",
        "l.add.c",
        "l.sub.c",
        "l.add.ovf",
        "l.sub.ovf",
        "l.mul.ovf",
        "l.sdiv",
        "l.srem",
        "l.udiv",
        "l.urem"
      ]
    )
  );
}

/** True when operand o names a `ptr-raw` value (produced by `l.i64.to.ptr`). */
export function xaBeLeafUbPtrP(ref: unknown, o: unknown): unknown {
  return al_bool((!(xaBeLeafRwDop(ref, xaBeLeafRwVname(o), "l.i64.to.ptr") === null)));
}

/**
 * Per-instruction obligation: allowlisted op; `h.const` only an in-range fixnum `val`; foreign memory on `ptr-raw`
 * bases with an admitted width; `l.memcpy` length `0 <= k <= 64`; `l.i64.to.ptr` carrying `("cap" "ffi")`; no residual
 * `"u32"` on a division; overflow/division destinations `i64`.
 */
export function xaBeLeafUbInstOkP(ref: unknown, i: unknown): unknown {
  const op = xaBeLeafRwOp(i);
  const a0 = xaBeLeafRwArg(i, 0n);
  const as = xaAirInstArgs(i);
  return (
    al_truthy(xaBeLeafUbOpOkP(op))
      ? (al_equal(op, "h.const") ? (
        al_equal(xaBeLeafRwDty(i), "val")
          ? (pairp(a0) ? (al_eq(head(a0), sym("imm-i")) ? xaBeLeafIvFixP(nth(1n, a0)) : null) : null)
          : null
      ) : ((al_equal(op, "l.load") ||
        al_equal(op, "l.loadx") ||
        al_equal(op, "l.store") ||
        al_equal(op, "l.storex")) ? (
        pairp(a0)
          ? (
            al_eq(head(a0), sym("imm-type"))
              ? (
                al_truthy(member(al_str(nth(1n, a0)), ["i8", "i16", "i32", "i64", "f32", "f64"]))
                  ? xaBeLeafUbPtrP(ref, xaBeLeafRwArg(i, 1n))
                  : null
              )
              : null
          )
          : null
      ) : (al_equal(op, "l.memcpy") ? (
        (xaListLen(as) === 3n)
          ? (
            al_truthy(xaBeLeafUbPtrP(ref, nth(0n, as)))
              ? (
                al_truthy(xaBeLeafUbPtrP(ref, nth(1n, as)))
                  ? (
                    pairp(nth(2n, as)) &&
                    (
                      al_eq(head(nth(2n, as)), sym("imm-i")) &&
                      (al_bool((nth(1n, nth(2n, as)) >= 0n)) && al_bool((nth(1n, nth(2n, as)) <= 64n)))
                    )
                  )
                  : null
              )
              : null
          )
          : null
      ) : (al_equal(op, "l.i64.to.ptr") ? (() => {
        const c = xaAirVGetAttr(xaAirInstAttrs(i), "cap");
        return (al_truthy(c) ? al_equal(al_str(tail(c)), "ffi") : null);
      })() : (al_truthy(xaBeX64LeafInP(op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) ? (
        al_equal(xaBeLeafRwDty(i), "i64") &&
        al_bool((xaAirVGetAttr(xaAirInstAttrs(i), "u32") === null))
      ) : true)))))
      : null
  );
}

/** Every instruction of every block satisfies its obligation. */
export function xaBeLeafUbInstsOkP(ref: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return true;
  } else if (al_truthy(xaBeLeafUbIsOkP(ref, xaBeLeafRbInsts(xaBeLeafRwBlk(ref, head(ns)))))) {
    return xaBeLeafUbInstsOkP(ref, tail(ns));
  } else {
    return null;
  }
}

export function xaBeLeafUbIsOkP(ref: unknown, is: unknown): unknown {
  if ((is === null)) {
    return true;
  } else if (al_truthy(xaBeLeafUbInstOkP(ref, head(is)))) {
    return xaBeLeafUbIsOkP(ref, tail(is));
  } else {
    return null;
  }
}

/**
 * Terminator obligation: `jump`, `br`, `switch`, `ret`, or `(trap "leaf_bail")` with zero extra operands at
 * `touched-effect == false` (Step 3f: no surviving `call.rt`/`tailcall`/other trap anywhere).
 */
export function xaBeLeafUbTermsOkP(ref: unknown, ns: unknown, tch: unknown): unknown {
  if ((ns === null)) {
    return true;
  } else if (al_truthy((() => {
    const b = xaBeLeafRwBlk(ref, head(ns));
    const op = xaBeLeafRwTop(b);
    return al_or(
      member(op, ["jump", "br", "switch", "ret"]),
      () => (al_truthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b))) ? al_bool((!tch.has(head(ns)))) : null)
    );
  })())) {
    return xaBeLeafUbTermsOkP(ref, tail(ns), tch);
  } else {
    return null;
  }
}

/**
 * Closed-sort obligation for every `val` value (instruction destinations and block/function parameters): it must be
 * `val-fx` (re-derived `Z` at its definition); any `val` with no sort (nil, BigInt, heap, boxes) declines.
 */
export function xaBeLeafUbValsFxP(ref: unknown, an: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return true;
  } else if (al_truthy(xaBeLeafUbBlkValsFxP(ref, an, head(ns)))) {
    return xaBeLeafUbValsFxP(ref, an, tail(ns));
  } else {
    return null;
  }
}

export function xaBeLeafUbBlkValsFxP(ref: unknown, an: unknown, bn: unknown): unknown {
  const b = xaBeLeafRwBlk(ref, bn);
  return (
    al_truthy(xaBeLeafUbNamesFxP(an, bn, xaBeLeafUbValNames(xaBeLeafRbParams(b), null)))
      ? xaBeLeafUbNamesFxP(an, bn, xaBeLeafUbValDsts(xaBeLeafRbInsts(b), null))
      : null
  );
}

export function xaBeLeafUbValNames(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else if (al_equal(al_str(xaAirVParamType(head(ps))), "val")) {
    return xaBeLeafUbValNames(tail(ps), cons(head(head(ps)), acc));
  } else {
    return xaBeLeafUbValNames(tail(ps), acc);
  }
}

export function xaBeLeafUbValDsts(is: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return acc;
  } else {
    return xaBeLeafUbValDsts(tail(is), xaBeLeafUbValNames(xaAirInstDsts(head(is)), acc));
  }
}

export function xaBeLeafUbNamesFxP(an: unknown, bn: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return true;
  } else if (al_truthy(xaBeLeafIvZ(xaBeLeafRwAv(an, bn, [sym("var"), head(ns)])))) {
    return xaBeLeafUbNamesFxP(an, bn, tail(ns));
  } else {
    return null;
  }
}

/**
 * Representation tags are final and agree with the parameter carriers: `val` for `tagged-*`/`raw-i32`/`raw-u32`,
 * `i64` for `raw-u64-mod`/`raw-bool`, `f64` for `raw-f64`.
 */
export function xaBeLeafUbTagsOkP(ref: unknown, ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (al_truthy((() => {
    const tg = ((ref.get("tags") ?? null).get(head(head(ps))) ?? null);
    const ty = al_str(xaAirVParamType(head(ps)));
    if (al_truthy(member(tg, ["tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32"]))) {
      return al_equal(ty, "val");
    } else if (al_truthy(member(tg, ["raw-u64-mod", "raw-bool"]))) {
      return al_equal(ty, "i64");
    } else if (al_equal(tg, "raw-f64")) {
      return al_equal(ty, "f64");
    } else {
      return null;
    }
  })())) {
    return xaBeLeafUbTagsOkP(ref, tail(ps));
  } else {
    return null;
  }
}

/** True when ref contains a `(trap "leaf_bail")`. */
export function xaBeLeafUbHasBailP(ref: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return null;
  } else if (al_truthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, head(ns)))))) {
    return true;
  } else {
    return xaBeLeafUbHasBailP(ref, tail(ns));
  }
}

/** True when some instruction of ref is `l.i64.to.ptr`. */
export function xaBeLeafUbHasI2pP(ref: unknown): unknown {
  return pairp(xaBeLeafUbInstsWhere(ref, (ref.get("order") ?? null), ["l.i64.to.ptr"], null, null));
}

/**
 * Re-derived final obligations on ref (shared by the unboxer and the validator): the final post-fixpoint exists,
 * tags and carriers agree, every instruction and terminator is admitted (Step 3f), every `val` is `val-fx`, the
 * return type is the uniform type, and `(caps ffi)` covers every `l.i64.to.ptr`.
 */
export function xaBeLeafUbFinalOkP(ref: unknown): unknown {
  const ra = xaBeLeafRwAn(ref);
  const ref1 = head(ra);
  const an = tail(ra);
  const ns = (ref1.get("order") ?? null);
  return (
    (!(al_eq(an, sym("fail"))))
      ? (
        al_truthy(xaBeLeafUbTagsOkP(ref1, (ref1.get("params") ?? null)))
          ? (
            al_equal((ref1.get("rets") ?? null), [xaBeLeafRwUniformRet((ref1.get("cret") ?? null))])
              ? (
                al_truthy(xaBeLeafUbInstsOkP(ref1, ns))
                  ? (
                    al_truthy(xaBeLeafUbTermsOkP(ref1, ns, xaBeLeafRwTouched(ref1)))
                      ? (
                        al_truthy(xaBeLeafUbValsFxP(ref1, an, ns))
                          ? (
                            (!al_truthy(xaBeLeafUbHasI2pP(ref1)))
                              ? true
                              : xaAirCapAllowedP(
                                xaAirCapBit("ffi"),
                                (() => {
                                  const c = (ref1.get("caps") ?? null);
                                  if ((c === null)) {
                                    return 0n;
                                  } else {
                                    return c;
                                  }
                                })()
                              )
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
}

/** Used effect mask of AIR function f (body ops plus the loop `div` bit, as `xa-air-v-check-caps-and-effects`). */
export function xaBeLeafUbUsedEff(f: unknown): unknown {
  const blks = xaAirFnBlocks(f);
  const res = xaAirVCapsEffBlks(
    blks,
    0n,
    xaAirVNblks(blks),
    null,
    xaAirFnCaps(f),
    new Map(),
    xaAirFnName(f),
    0n,
    null
  );
  const cfg = xaBeLeafIvCfg(f);
  const rpo = (al_eq(cfg, sym("fail")) ? null : xaBeLeafIvRpo(cfg));
  const pos = xaBeLeafIvRpoPos(rpo, 0n, new Map());
  const loopP = ((!(al_eq(cfg, sym("fail")))) ? xaBeLeafUbRetreatP(cfg, rpo, pos) : null);
  return (head(res) | ((al_truthy(loopP) && (xaAirVHasAttrP(xaAirFnAttrs(f), "total") === null)) ? 64n : 0n));
}

export function xaBeLeafUbRetreatP(cfg: unknown, rpo: unknown, pos: unknown): unknown {
  if ((rpo === null)) {
    return null;
  } else if (al_truthy(xaBeLeafUbRetreatRs(xaBeLeafIvSuccs(cfg, head(rpo)), head(rpo), pos))) {
    return true;
  } else {
    return xaBeLeafUbRetreatP(cfg, tail(rpo), pos);
  }
}

export function xaBeLeafUbRetreatRs(rs: unknown, b: unknown, pos: unknown): unknown {
  if ((rs === null)) {
    return null;
  } else if (((pos.get(nth(1n, head(rs))) ?? null) <= (pos.get(b) ?? null))) {
    return true;
  } else {
    return xaBeLeafUbRetreatRs(tail(rs), b, pos);
  }
}

/**
 * Build the unprivileged clone function from ref: recomputed `used-eff`, caps verbatim, fn-pre attributes, and NO
 * `"no-tc"` / `"noguard"`.
 */
export function xaBeLeafUbMkUnpriv(ref: unknown): unknown {
  const f0 = xaBeLeafRwToFn(ref);
  const ue = xaBeLeafUbUsedEff(f0);
  return xaAirMkFn(
    xaAirFnName(f0),
    xaAirFnParams(f0),
    xaAirFnRets(f0),
    ue,
    xaAirFnCaps(f0),
    xaAirFnBlocks(f0),
    xaAirFnValtbl(f0),
    xaAirFnValord(f0),
    xaAirFnBlkidx(f0),
    xaAirFnAttrs(f0)
  );
}

/** Comparable form of an instruction: destinations, op, operands, attributes (facts and source spans excluded). */
export function xaBeLeafUbInstKey(i: unknown): unknown {
  return [xaAirInstDsts(i), al_str(xaAirInstOp(i)), xaAirInstArgs(i), xaAirInstAttrs(i)];
}

export function xaBeLeafUbTermKey(tm: unknown): unknown {
  return [al_str(xaAirTermOp(tm)), xaAirTermArgs(tm)];
}

export function xaBeLeafUbInstsKey(is: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaBeLeafUbInstsKey(is, al_wrap((i + 1n)), n, cons(xaBeLeafUbInstKey(xaAirVInstAt(is, i)), acc));
  }
}

export function xaBeLeafUbBlkKey(b: unknown): unknown {
  return [
    xaAirBlkName(b),
    xaAirBlkParams(b),
    xaBeLeafUbInstsKey(xaAirBlkInsts(b), 0n, xaAirVNinsts(xaAirBlkInsts(b)), null),
    xaBeLeafUbTermKey(xaAirBlkTerm(b)),
    xaAirBlkAttrs(b)
  ];
}

export function xaBeLeafUbBlksKey(bs: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaBeLeafUbBlksKey(bs, al_wrap((i + 1n)), n, cons(xaBeLeafUbBlkKey(xaAirVBlkAt(bs, i)), acc));
  }
}

/**
 * Exact equality of two AIR functions in name, parameters, return types, function attributes, `used-eff`, caps, and
 * every block (labels, block parameters, ordered instructions with operands and attributes, terminators).
 */
export function xaBeLeafUbFnEqualP(a: unknown, b: unknown): unknown {
  return (
    al_equal(al_str(xaAirFnName(a)), al_str(xaAirFnName(b)))
      ? (
        al_equal(xaAirFnParams(a), xaAirFnParams(b))
          ? (
            al_equal(xaAirFnRets(a), xaAirFnRets(b))
              ? (
                al_equal(xaAirFnAttrs(a), xaAirFnAttrs(b))
                  ? (
                    al_equal(xaAirFnEffects(a), xaAirFnEffects(b))
                      ? (
                        al_equal(xaAirFnCaps(a), xaAirFnCaps(b))
                          ? (() => {
                            const ba = xaAirFnBlocks(a);
                            const bb = xaAirFnBlocks(b);
                            return (
                              al_bool((xaAirVNblks(ba) === xaAirVNblks(bb))) &&
                              al_equal(xaBeLeafUbBlksKey(ba, 0n, xaAirVNblks(ba), null), xaBeLeafUbBlksKey(bb, 0n, xaAirVNblks(bb), null))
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
          : null
      )
      : null
  );
}

/** Effect trace of a block: in-order `(op . dst)` of its allocation, memory, TC, call, division, and FP instructions. */
export function xaBeLeafUbEffects(is: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = xaAirVInstAt(is, i);
    return xaBeLeafUbEffects(is, al_wrap((i + 1n)), n, (
      al_truthy(xaBeLeafRwEffectOpP(xaBeLeafRwOp(ins)))
        ? cons(cons(xaBeLeafRwOp(ins), xaBeLeafRwD0(ins)), acc)
        : acc
    ));
  }
}

/**
 * Origin of clone block name bn in fn-pre through the replay log: itself, or the shared cold block it was split from
 * (with the copy suffix); nil for a fresh R6 block.
 */
export function xaBeLeafUbOrigin(log: unknown, bn: unknown): unknown {
  if ((log === null)) {
    return cons(bn, "");
  } else if ((al_eq(nth(0n, head(log)), sym("r0")) &&
    pairp(nth(2n, head(log))) &&
    al_truthy(member(bn, nth(2n, head(log)))))) {
    return cons(nth(1n, head(log)), al_sub(bn, al_len(nth(1n, head(log))), al_len(bn)));
  } else if ((al_eq(nth(0n, head(log)), sym("r0")) &&
    al_equal(nth(1n, head(log)), bn) &&
    al_eq(nth(2n, head(log)), sym("bail")))) {
    return null;
  } else if ((al_eq(nth(0n, head(log)), sym("r6ok")) && al_equal(nth(1n, head(log)), bn))) {
    return null;
  } else {
    return xaBeLeafUbOrigin(tail(log), bn);
  }
}

/** Deleted `(op . dst)` effects of block bn recorded in the log (by any footprint), and whether R8 replaced its body. */
export function xaBeLeafUbDeleted(log: unknown, bn: unknown, acc: unknown): unknown {
  if ((log === null)) {
    return acc;
  } else if ((pairp(head(log)) && (xaListLen(head(log)) === 4n) && al_equal(nth(1n, head(log)), bn))) {
    return xaBeLeafUbDeleted(tail(log), bn, cons(cons(nth(3n, head(log)), nth(2n, head(log))), acc));
  } else {
    return xaBeLeafUbDeleted(tail(log), bn, acc);
  }
}

export function xaBeLeafUbR8P(log: unknown, bn: unknown): unknown {
  if ((log === null)) {
    return null;
  } else if ((al_eq(nth(0n, head(log)), sym("r8")) && al_equal(nth(1n, head(log)), bn))) {
    return true;
  } else {
    return xaBeLeafUbR8P(tail(log), bn);
  }
}

/**
 * Remove from effect list es every `(op . dst)` whose dst (suffixed) was deleted; a destination-less effect (a store)
 * consumes one logged `(op . nil)` deletion of the same block, in order (a multiset, never a wildcard).
 */
export function xaBeLeafUbMinusDels(es: unknown, dels: unknown, sfx: unknown): unknown {
  return xaBeLeafUbMinusDelsAcc(es, dels, sfx, null);
}

export function xaBeLeafUbMinusDelsAcc(es: unknown, dels: unknown, sfx: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return reverse(acc);
  } else if ((al_truthy(tail(head(es))) &&
    al_truthy(member(cons(head(head(es)), (tail(head(es)) + sfx)), dels)))) {
    return xaBeLeafUbMinusDelsAcc(tail(es), dels, sfx, acc);
  } else if (((tail(head(es)) === null) && al_truthy(member(cons(head(head(es)), null), dels)))) {
    return xaBeLeafUbMinusDelsAcc(tail(es), xaBeLeafRwListRm(dels, cons(head(head(es)), null)), sfx, acc);
  } else {
    return xaBeLeafUbMinusDelsAcc(tail(es), dels, sfx, cons(cons(head(head(es)), (al_truthy(tail(head(es))) ? (tail(head(es)) + sfx) : null)), acc));
  }
}

/**
 * Complete, ordered effect accounting (Section 3.4 (b)), checked independently of the appliers: for every surviving
 * clone block, the fn-pre effects of its origin block minus exactly the logged footprint deletions equal the clone
 * block's effects in the same order (an R8 bailout block keeps none); a deleted, duplicated, or reordered effect
 * rejects.
 */
export function xaBeLeafUbEffectsOkP(fnPre: unknown, lfn: unknown, log: unknown): unknown {
  const pb = xaBeLeafUbBlkIndex(xaAirFnBlocks(fnPre), 0n, new Map());
  const lb = xaAirFnBlocks(lfn);
  return xaBeLeafUbEffectsBlks(pb, lb, 0n, xaAirVNblks(lb), log);
}

export function xaBeLeafUbBlkIndex(bs: unknown, i: unknown, m: unknown): unknown {
  if ((i >= xaAirVNblks(bs))) {
    return m;
  } else {
    return xaBeLeafUbBlkIndex(bs, al_wrap((i + 1n)), mapPut(m, xaAirBlkName(xaAirVBlkAt(bs, i)), xaAirVBlkAt(bs, i)));
  }
}

export function xaBeLeafUbEffectsBlks(pb: unknown, lb: unknown, i: unknown, n: unknown, log: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const b = xaAirVBlkAt(lb, i);
    const bn = xaAirBlkName(b);
    const o = xaBeLeafUbOrigin(log, bn);
    const le = xaBeLeafUbEffects(xaAirBlkInsts(b), 0n, xaAirVNinsts(xaAirBlkInsts(b)), null);
    return (
      al_truthy(((o === null) ? al_bool((le === null)) : ((!pb.has(head(o))) ? null : (al_truthy(xaBeLeafUbR8P(log, bn)) ? ((le === null) ? xaBeLeafRwBailTermP(xaAirBlkTerm(b)) : null) : (() => {
        const p = (pb.get(head(o)) ?? null);
        const pe = xaBeLeafUbEffects(xaAirBlkInsts(p), 0n, xaAirVNinsts(xaAirBlkInsts(p)), null);
        return al_equal(xaBeLeafUbMinusDels(pe, xaBeLeafUbDeleted(log, bn, null), tail(o)), le);
      })()))))
        ? xaBeLeafUbEffectsBlks(pb, lb, al_wrap((i + 1n)), n, log)
        : null
    );
  }
}

/** True when the log records the removal of fn-pre block bn (pruned unreachable, or deleted by an R3/R4 footprint). */
export function xaBeLeafUbRemovedP(log: unknown, bn: unknown): unknown {
  if ((log === null)) {
    return null;
  } else if ((al_eq(nth(0n, head(log)), sym("prune")) && al_equal(nth(1n, head(log)), bn))) {
    return true;
  } else if ((al_eq(nth(0n, head(log)), sym("r0")) &&
    al_equal(nth(1n, head(log)), bn) &&
    pairp(nth(2n, head(log))))) {
    return true;
  } else {
    return xaBeLeafUbRemovedP(tail(log), bn);
  }
}

/**
 * Exit accounting (Section 3.4 (b)): every `ret` / `trap` exit block of fn-pre appears in the clone in the same block
 * (a `ret` stays a `ret`, or becomes the `br` of its R6 range check; a `trap` becomes an R8 `(trap "leaf_bail")`), or
 * the log proves its block removed; the clone never gains an exit the replay does not explain.
 */
export function xaBeLeafUbExitsOkP(fnPre: unknown, lfn: unknown, log: unknown): unknown {
  return xaBeLeafUbExitsBlks(xaAirFnBlocks(fnPre), 0n, xaBeLeafUbBlkIndex(xaAirFnBlocks(lfn), 0n, new Map()), log);
}

export function xaBeLeafUbExitsBlks(bs: unknown, i: unknown, lm: unknown, log: unknown): unknown {
  if ((i >= xaAirVNblks(bs))) {
    return true;
  } else {
    const b = xaAirVBlkAt(bs, i);
    const bn = xaAirBlkName(b);
    const op = al_str(xaAirTermOp(xaAirBlkTerm(b)));
    const c = (lm.has(bn) ? (lm.get(bn) ?? null) : null);
    const cop = (al_truthy(c) ? al_str(xaAirTermOp(xaAirBlkTerm(c))) : "");
    return (
      al_truthy(((!(al_equal(op, "ret") || al_equal(op, "trap"))) ? true : ((c === null) ? al_or(xaBeLeafUbRemovedP(log, bn), () => xaBeLeafUbR0SplitP(log, bn)) : (al_equal(op, "ret") ? (al_equal(cop, "ret") || al_equal(cop, "br")) : (
        al_truthy(xaBeLeafRwBailTermP(xaAirBlkTerm(c)))
          ? al_or(xaBeLeafUbR8P(log, bn), () => xaBeLeafRwBailTermP(xaAirBlkTerm(b)))
          : null
      )))))
        ? xaBeLeafUbExitsBlks(bs, al_wrap((i + 1n)), lm, log)
        : null
    );
  }
}

/** True when bn was split by R0 (its exits live on in the copies, each checked through its own origin). */
export function xaBeLeafUbR0SplitP(log: unknown, bn: unknown): unknown {
  if ((log === null)) {
    return null;
  } else if ((al_eq(nth(0n, head(log)), sym("r0")) &&
    al_equal(nth(1n, head(log)), bn) &&
    pairp(nth(2n, head(log))))) {
    return true;
  } else {
    return xaBeLeafUbR0SplitP(tail(log), bn);
  }
}

/** Replay script steps from ref, returning the final ref or 'fail at the first step that fails to re-prove. */
export function xaBeLeafUbReplay(ref: unknown, steps: unknown): unknown {
  if ((steps === null)) {
    return ref;
  } else {
    const r = xaBeLeafUbStep(ref, head(steps));
    if (al_eq(r, sym("fail"))) {
      return sym("fail");
    } else {
      return xaBeLeafUbReplay(r, tail(steps));
    }
  }
}

/**
 * The translation validator: both functions within the Section 6.3 size caps, then replay the untrusted ordered script
 * from `ref := fn-pre` through the checked appliers, re-derive every final obligation on `ref`, require
 * `ref == lfn-unpriv` EXACTLY (lfn-unpriv carrying neither `"no-tc"` nor `"noguard"`), the recomputed `used-eff` within
 * `fn-pre`'s effects (plus `trap | noreturn` with a bailout), and the independent ordered effect accounting. Returns t
 * or nil.
 */
export function xaBeLeafUbVerifyFn(fnPre: unknown, lfnUnpriv: unknown, cps: unknown, cret: unknown, script: unknown): unknown {
  return al_bool((!(xaBeLeafUbVerifyFnRef(fnPre, lfnUnpriv, cps, cret, script) === null)));
}

/**
 * The translation validator returning its final replay state `ref` (whose re-derived division witnesses the MIR
 * verifiers consume), or nil.
 */
export function xaBeLeafUbVerifyFnRef(fnPre: unknown, lfnUnpriv: unknown, cps: unknown, cret: unknown, script: unknown): unknown {
  const ref = (
    (al_truthy(xaBeLeafUbSizeOkP(fnPre)) && al_truthy(xaBeLeafUbSizeOkP(lfnUnpriv)))
      ? xaBeLeafUbReplay(xaBeLeafRwOfFn(fnPre, cps, cret), script)
      : sym("fail")
  );
  if (((!(al_eq(ref, sym("fail")))) &&
    (!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(lfnUnpriv), "no-tc")))) &&
    (!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(lfnUnpriv), "noguard")))) &&
    al_truthy(xaBeLeafUbFinalOkP(ref)) &&
    al_truthy((() => {
      const rf = xaBeLeafUbMkUnpriv(ref);
      const de = (() => {
        const e = xaAirFnEffects(fnPre);
        if ((e === null)) {
          return 0n;
        } else {
          return e;
        }
      })();
      const allow = (de | (al_truthy(xaBeLeafUbHasBailP(ref, (ref.get("order") ?? null))) ? 288n : 0n));
      const ue = xaAirFnEffects(rf);
      return (
        ((ue & allow) === ue)
          ? (
            al_truthy(xaBeLeafUbFnEqualP(rf, lfnUnpriv))
              ? (
                al_truthy(xaBeLeafUbEffectsOkP(fnPre, lfnUnpriv, (ref.get("log") ?? null)))
                  ? xaBeLeafUbExitsOkP(fnPre, lfnUnpriv, (ref.get("log") ?? null))
                  : null
              )
              : null
          )
          : null
      );
    })()))) {
    return ref;
  } else {
    return null;
  }
}

/**
 * Per-division witness table of clone f in AIR order (blocks, then instructions): one record `(name kind . val)` per AIR
 * division keyed by its SSA destination name (the identity the selector tags its MIR division with in a clone context),
 * with the validator's re-derived R9 witness `('w1 . u)` / `('w2 . sar-p)` from replay map nz, or `('none . nil)` for a
 * division without one (Section 3.4: the validator passes the MIR verifier, per division, the witness kind and the
 * expected copy-chain shape).
 */
export function xaBeLeafUbWits(f: unknown, nz: unknown): unknown {
  return xaBeLeafUbWitsB(xaAirFnBlocks(f), 0n, ((nz === null) ? new Map() : nz), null);
}

export function xaBeLeafUbWitsB(bs: unknown, i: unknown, nz: unknown, acc: unknown): unknown {
  if ((i >= xaAirVNblks(bs))) {
    return reverse(acc);
  } else {
    return xaBeLeafUbWitsB(bs, al_wrap((i + 1n)), nz, xaBeLeafUbWitsIs(xaAirBlkInsts(xaAirVBlkAt(bs, i)), 0n, nz, acc));
  }
}

export function xaBeLeafUbWitsIs(is: unknown, k: unknown, nz: unknown, acc: unknown): unknown {
  if ((k >= xaAirVNinsts(is))) {
    return acc;
  } else {
    const ins = xaAirVInstAt(is, k);
    const d = xaBeLeafRwD0(ins);
    return xaBeLeafUbWitsIs(is, al_wrap((k + 1n)), nz, (
      al_truthy(xaBeX64LeafInP(xaBeLeafRwOp(ins), ["l.sdiv", "l.srem", "l.udiv", "l.urem"]))
        ? cons(
          cons(
            d,
            (
              (al_truthy(d) && nz.has(d) && pairp((nz.get(d) ?? null)))
                ? (nz.get(d) ?? null)
                : cons(sym("none"), null)
            )
          ),
          acc
        )
        : acc
    ));
  }
}

/** Verify an AIR function unprivileged through `xa-air-v-verify-fn-opts2` with the given `allow-leaf-bail-p`. */
export function xaBeLeafUbVerifyAirP(f: unknown, allowLeafBailP: unknown): unknown {
  return head(xaAirVVerifyFnOpts2(f, null, mapPut(new Map(), xaAirFnName(f), f), new Map(), null, allowLeafBailP));
}

/**
 * Section 6.3 per-export clone caps (Sol R1 C4): at most 96 blocks and 640 AIR-L instructions (terminators excluded),
 * enforced on `fn-pre` at admission and on both `fn-pre` and `lfn-unpriv` by the replay validator.
 */
export function xaBeLeafUbMaxBlks(): unknown {
  return 96n;
}

export function xaBeLeafUbMaxInsts(): unknown {
  return 640n;
}

export function xaBeLeafUbNinsts(bs: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaBeLeafUbNinsts(bs, al_wrap((i + 1n)), n, al_wrap((acc + xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(bs, i))))));
  }
}

export function xaBeLeafUbSizeOkP(f: unknown): unknown {
  const bs = xaAirFnBlocks(f);
  const nb = xaAirVNblks(bs);
  return (
    al_bool((nb <= xaBeLeafUbMaxBlks())) &&
    al_bool((xaBeLeafUbNinsts(bs, 0n, nb, 0n) <= xaBeLeafUbMaxInsts()))
  );
}

/** True when every C parameter type and the C return type are in the unified leaf signature gate (Section 3.1). */
export function xaBeLeafUbSigP(cps: unknown, cret: unknown): unknown {
  return (
    al_truthy(xaBeX64LeafInP(cret, ["i64", "int", "u64", "i32", "u32", "bool", "void", "f64"]))
      ? xaBeLeafUbCpsOkP(cps)
      : null
  );
}

export function xaBeLeafUbCpsOkP(cps: unknown): unknown {
  if ((cps === null)) {
    return true;
  } else if (al_truthy(xaBeX64LeafInP(
    xaBeX64ParamFty(head(cps)),
    ["i64", "int", "u64", "c-ptr", "i32", "u32", "bool", "f64"]
  ))) {
    return xaBeLeafUbCpsOkP(tail(cps));
  } else {
    return null;
  }
}

/** Run the unboxer search on fn-pre: `(lfn-unpriv script ref)` or nil. */
export function xaBeLeafUbSearch(fnPre: unknown, cps: unknown, cret: unknown): unknown {
  const ref0 = xaBeLeafRwOfFn(fnPre, cps, cret);
  const s0 = xaBeLeafUbPhase0([ref0, null, null]);
  const rr = xaBeLeafUbRounds(s0, 1n, al_wrap((xaListLen(((nth(0n, s0)).get("order") ?? null)) + 8n)));
  const s1 = xaBeLeafUbFinish(head(rr), al_wrap((tail(rr) + 1n)));
  const ref = nth(0n, s1);
  if (al_truthy(xaBeLeafUbFinalOkP(ref))) {
    return [xaBeLeafUbMkUnpriv(ref), reverse(nth(1n, s1)), ref];
  } else {
    return null;
  }
}

/**
 * Unified AIR-L leaf pipeline (Section 3.1 Steps 2-4) for export fn with C parameters cps and C return cret:
 * returns `(lfn lfn-unpriv script tags wits)` with `lfn = lfn-unpriv + ("no-tc" "noguard")` and the tags and per-division
 * witnesses re-derived by the validator's replay, or nil to decline cleanly.
 */
export function xaBeLeafUnify(fn: unknown, cps: unknown, cret: unknown): unknown {
  if (((!(al_truthy(xaBeLeafUbSigP(cps, cret)))) ||
    (!(xaListLen(xaAirFnParams(fn)) === xaListLen(cps))) ||
    (!al_truthy(xaBeLeafUbSizeOkP(fn))) ||
    (!(al_truthy(xaBeLeafUbVerifyAirP(fn, null)))))) {
    return null;
  } else {
    const sr = xaBeLeafUbSearch(fn, cps, cret);
    const vref = (
      (al_truthy(sr) && al_truthy(xaBeLeafUbVerifyAirP(nth(0n, sr), true)))
        ? xaBeLeafUbVerifyFnRef(fn, nth(0n, sr), cps, cret, nth(1n, sr))
        : null
    );
    if ((vref === null)) {
      return null;
    } else {
      const u = nth(0n, sr);
      const lfn = xaAirMkFn(
        xaAirFnName(u),
        xaAirFnParams(u),
        xaAirFnRets(u),
        xaAirFnEffects(u),
        xaAirFnCaps(u),
        xaAirFnBlocks(u),
        xaAirFnValtbl(u),
        xaAirFnValord(u),
        xaAirFnBlkidx(u),
        xaAppendFast(xaAirFnAttrs(u), ["no-tc", "noguard"])
      );
      if (al_truthy(xaBeLeafUbAttrsDeltaP(lfn, u))) {
        return [lfn, u, nth(1n, sr), (vref.get("tags") ?? null), xaBeLeafUbWits(u, (vref.get("nz") ?? null))];
      } else {
        return null;
      }
    }
  }
}

/** `lfn` differs from `lfn-unpriv` in exactly the two function attributes `"no-tc"` and `"noguard"` and nothing else. */
export function xaBeLeafUbAttrsDeltaP(lfn: unknown, u: unknown): unknown {
  return (
    al_equal(xaAirFnAttrs(lfn), xaAppendFast(xaAirFnAttrs(u), ["no-tc", "noguard"])) &&
    (
      al_bool((!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(u), "no-tc"))))) &&
      (
        al_bool((!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(u), "noguard"))))) &&
        (
          al_equal(xaAirFnParams(lfn), xaAirFnParams(u)) &&
          (
            al_equal(xaAirFnRets(lfn), xaAirFnRets(u)) &&
            (
              al_eq(xaAirFnBlocks(lfn), xaAirFnBlocks(u)) &&
              (al_equal(xaAirFnEffects(lfn), xaAirFnEffects(u)) && al_equal(xaAirFnCaps(lfn), xaAirFnCaps(u)))
            )
          )
        )
      )
    )
  );
}

/** True when AIR function f contains a `(trap "leaf_bail")` terminator. */
export function xaBeLeafFnHasBailP(f: unknown): unknown {
  return xaBeLeafFnBailBlks(xaAirFnBlocks(f), 0n);
}

export function xaBeLeafFnBailBlks(bs: unknown, i: unknown): unknown {
  if ((i >= xaAirVNblks(bs))) {
    return null;
  } else if (al_truthy(xaBeLeafRwBailTermP(xaAirBlkTerm(xaAirVBlkAt(bs, i))))) {
    return true;
  } else {
    return xaBeLeafFnBailBlks(bs, al_wrap((i + 1n)));
  }
}

/** Representation tags of the C parameters in order, from the unified result's tag map. */
export function xaBeLeafUbTagList(fps: unknown, m: unknown): unknown {
  return xaBeLeafUbTagListAcc(fps, m, null);
}

export function xaBeLeafUbTagListAcc(fps: unknown, m: unknown, acc: unknown): unknown {
  if ((fps === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafUbTagListAcc(tail(fps), m, cons((m.get(xaAirVParamName(head(fps))) ?? null), acc));
  }
}

/** Backend entry: the unified clone `(lfn . tags)` (tags in C parameter order) of export fn, or nil. */
export function xaBeLeafUnboxAirTags(fn: unknown, params: unknown, retTy: unknown): unknown {
  const r = xaBeLeafUnify(fn, params, retTy);
  if ((r === null)) {
    return null;
  } else {
    return cons(nth(0n, r), xaBeLeafUbTagList(xaAirFnParams(fn), nth(3n, r)));
  }
}

/**
 * Unified AIR-L leaf pipeline with optional Wave 4A-2 helper splicing (Section 3.1 Step 2): when fn contains direct
 * module-local calls/tailcalls, splices the acyclic helper DAG from fn-map into `fn-pre` first, then runs Step 3-4.
 */
export function xaBeLeafUnifyMod(fn: unknown, fnMap: unknown, cps: unknown, cret: unknown): unknown {
  const fnPre = xaBeLeafSpliceHelpers(fn, fnMap);
  if ((fnPre === null)) {
    return null;
  } else {
    return xaBeLeafUnify(fnPre, cps, cret);
  }
}

/** Backend entry of the unified clone drivers with optional helper splicing: `(lfn tags wits)` or nil. */
export function xaBeLeafUnboxAirWitsMod(fn: unknown, fnMap: unknown, params: unknown, retTy: unknown): unknown {
  const r = xaBeLeafUnifyMod(fn, fnMap, params, retTy);
  if ((r === null)) {
    return null;
  } else {
    return [nth(0n, r), xaBeLeafUbTagList(xaAirFnParams(fn), nth(3n, r)), nth(4n, r)];
  }
}

/**
 * Backend entry of the unified clone drivers: `(lfn tags wits)` (tags in C parameter order, wits the validator's
 * per-division witnesses in AIR order for the MIR division check), or nil.
 */
export function xaBeLeafUnboxAirWits(fn: unknown, params: unknown, retTy: unknown): unknown {
  return xaBeLeafUnboxAirWitsMod(fn, null, params, retTy);
}

/** Backend entry: the verified unified clone `lfn` of export fn (with exactly `("no-tc" "noguard")`), or nil. */
export function xaBeLeafUnboxAir(fn: unknown, params: unknown, retTy: unknown): unknown {
  const r = xaBeLeafUnboxAirTags(fn, params, retTy);
  if ((r === null)) {
    return null;
  } else {
    return head(r);
  }
}

/** True when tags only use the representations the shared legacy (freestanding) leaf entries pack identically. */
export function xaBeLeafLegacyTagsP(tags: unknown): unknown {
  if ((tags === null)) {
    return true;
  } else if (al_truthy(member(head(tags), ["tagged-61-signed", "tagged-60-unsigned", "raw-i32", "raw-u32", "raw-f64"]))) {
    return xaBeLeafLegacyTagsP(tail(tags));
  } else {
    return null;
  }
}

/**
 * Entry-packing view of C parameters under representation tags: `raw-u64-mod` -> "leaf-raw64" (no check, raw
 * register), `raw-bool` -> "leaf-rawbool" (`zext(low8 != 0)`), `tagged-56-ptr` -> "leaf-ptr56" (`x >> 56 == 0`, `shl 3`);
 * every other parameter keeps its C type.
 */
export function xaBeLeafEntryParams(params: unknown, tags: unknown): unknown {
  return xaBeLeafEntryParamsAcc(params, tags, null);
}

export function xaBeLeafEntryParamsAcc(params: unknown, tags: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else {
    const tg = (pairp(tags) ? head(tags) : null);
    const nm = (pairp(head(params)) ? head(head(params)) : "p");
    return xaBeLeafEntryParamsAcc(tail(params), (pairp(tags) ? tail(tags) : null), cons(
      (al_equal(tg, "raw-u64-mod") ? cons(nm, "leaf-raw64") : (al_equal(tg, "raw-bool") ? cons(nm, "leaf-rawbool") : (al_equal(tg, "tagged-56-ptr") ? cons(nm, "leaf-ptr56") : head(params)))),
      acc
    ));
  }
}

/** True when entry-packed parameter type fty holds a tagged fixnum after packing. */
export function xaBeLeafTaggedFtyP(fty: unknown): unknown {
  return al_or(xaBeX64LeafIntFtyP(fty), () => al_equal(fty, "leaf-ptr56"));
}

/** MIR return-conversion selector of a unified clone: none (`"raw"`) for the uniform `i64`, `"f64"` for `f64`. */
export function xaBeLeafCloneRetTy(lfn: unknown): unknown {
  if (al_equal(xaAirFnRets(lfn), ["f64"])) {
    return "f64";
  } else {
    return "raw";
  }
}

