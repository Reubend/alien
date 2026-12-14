// [Alien pure view (ts) | 161 fns, 0 structs | 0 effectful]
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
 * Tag-0 & constant-i64 helpers
 * Checks whether an i64 operand is provably a multiple of 8 (low 3 tag bits == 0) for tag0/mask optimizations.
 */
export function xaAirOptLOpTag0P(opnd: unknown, tag0M: unknown): unknown {
  if ((!pairp(opnd))) {
    return null;
  } else {
    const tag = head(opnd);
    if (al_eq(tag, sym("imm-i"))) {
      return al_bool((al_mod(nth(1n, opnd), 8n) === 0n));
    } else if (al_eq(tag, sym("var"))) {
      return al_bool(tag0M.has(nth(1n, opnd)));
    } else {
      return null;
    }
  }
}

/** Tail-recursive helper searching for an unsigned 64-bit power-of-two exponent in 1..63, or -1. */
export function xaAirOptU64Pow2ExpLoop(n: unknown, p: unknown, k: unknown): unknown {
  if ((k > 63n)) {
    return -1n;
  } else if ((n === p)) {
    return k;
  } else if ((n < p)) {
    return -1n;
  } else {
    return xaAirOptU64Pow2ExpLoop(n, (p * 2n), al_wrap((k + 1n)));
  }
}

/** Returns the base-2 exponent for powers of two in 2..2^63, or -1; used by constant div/rem strength reduction. */
export function xaAirOptU64Pow2Exp(n: unknown): unknown {
  if (((!numberp(n)) || f64p(n) || (n < 2n))) {
    return -1n;
  } else {
    return xaAirOptU64Pow2ExpLoop(n, 2n, 1n);
  }
}

/** Computes (ceil(log2(d)) . 2^ceil(log2(d))) for Granlund-Montgomery unsigned division magic synthesis. */
export function xaAirOptCeilLog2Pair(d: unknown, p: unknown, k: unknown): unknown {
  if ((d < p)) {
    return cons(k, p);
  } else {
    return xaAirOptCeilLog2Pair(d, (p * 2n), al_wrap((k + 1n)));
  }
}

/** Reinterprets a signed 64-bit integer as its unsigned [0, 2^64-1] value for udiv/urem constant folding. */
export function xaAirOptU64Wrap(n: unknown): unknown {
  if ((n < 0n)) {
    return (n + 18446744073709551616n);
  } else {
    return n;
  }
}

/** Wraps an unsigned 64-bit value [0, 2^64-1] back into signed two's-complement 64-bit range. */
export function xaAirOptI64Wrap(n: unknown): unknown {
  if ((n >= 9223372036854775808n)) {
    return (n - 18446744073709551616n);
  } else {
    return n;
  }
}

/** Allocates a fresh suffixed SSA or block name that does not collide with existing keys in valtbl. */
export function xaAirOptFreshVar(pfx: unknown, id: unknown, valtbl: unknown): unknown {
  const cand = (pfx + numberToString(id));
  if (((!(valtbl === null)) && valtbl.has(cand))) {
    return xaAirOptFreshVar(pfx, al_wrap((id + 1n)), valtbl);
  } else {
    return cons(cand, al_wrap((id + 1n)));
  }
}

/** Classifies an AIR-L val operand as statically 'k-nil or 'k-non-nil to detect boolean l.select patterns. */
export function xaAirOptValKind(opnd: unknown, defM: unknown): unknown {
  if ((!pairp(opnd))) {
    return null;
  } else {
    const tag = head(opnd);
    if (al_eq(tag, sym("imm-nil"))) {
      return sym("k-nil");
    } else if ((al_eq(tag, sym("imm-t")) ||
      al_eq(tag, sym("imm-sym")) ||
      al_eq(tag, sym("imm-i")) ||
      al_eq(tag, sym("imm-f")) ||
      al_eq(tag, sym("imm-str")) ||
      al_eq(tag, sym("imm-data")))) {
      return sym("k-non-nil");
    } else if (al_eq(tag, sym("var"))) {
      const d = (defM.get(nth(1n, opnd)) ?? null);
      if ((d === null)) {
        return null;
      } else if (al_eq(head(d), sym("const-nil"))) {
        return sym("k-nil");
      } else if ((al_eq(head(d), sym("const-fix")) ||
        al_eq(head(d), sym("const-non-nil")) ||
        al_eq(head(d), sym("fix-word")))) {
        return sym("k-non-nil");
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Matches (l.eq v 7) or (l.ne v 7) (either argument order) representing a runtime nil-tag test. */
export function xaAirOptMatchEq7Var(opstr: unknown, args: unknown): unknown {
  if (((al_equal(opstr, "l.eq") || al_equal(opstr, "l.ne")) &&
    pairp(args) &&
    pairp(tail(args)) &&
    (tail(tail(args)) === null))) {
    const a0 = nth(0n, args);
    const a1 = nth(1n, args);
    if ((al_eq(xaAirVOpTag(a0), sym("var")) &&
      al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
      (xaAirVOpArg1(a1) === 7n))) {
      return xaAirVOpArg1(a0);
    } else if ((al_eq(xaAirVOpTag(a1), sym("var")) &&
      al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
      (xaAirVOpArg1(a0) === 7n))) {
      return xaAirVOpArg1(a1);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Resolves an AIR-L i64 operand to a known integer constant from 'imm-i or the propagated ci64-m map. */
export function xaAirOptLOpConstI64(opnd: unknown, ci64M: unknown): unknown {
  if ((!pairp(opnd))) {
    return null;
  } else {
    const tag = head(opnd);
    if (al_eq(tag, sym("imm-i"))) {
      return cons(true, nth(1n, opnd));
    } else if (al_eq(tag, sym("var"))) {
      return xaSbGet(nth(1n, opnd), ci64M);
    } else {
      return null;
    }
  }
}

/** Constant-folds AIR-L binary i64 arithmetic/bitwise/shift ops (61-bit fast path + full 64-bit bitwise/shift). */
export function xaAirOptLEvalBin(opstr: unknown, a: unknown, b: unknown): unknown {
  if ((!(al_truthy(xaAirLFixnumFits(a)) && al_truthy(xaAirLFixnumFits(b))))) {
    return xaAirOptLEvalBin64(opstr, a, b);
  } else if (al_equal(opstr, "l.add")) {
    const r = (a + b);
    return cons(true, (al_truthy(xaAirLFixnumFits(r)) ? r : xaAirOptKbWrap(r)));
  } else if (al_equal(opstr, "l.sub")) {
    const r = (a - b);
    return cons(true, (al_truthy(xaAirLFixnumFits(r)) ? r : xaAirOptKbWrap(r)));
  } else if (al_equal(opstr, "l.mul")) {
    const r = (a * b);
    return cons(true, (al_truthy(xaAirLFixnumFits(r)) ? r : xaAirOptKbWrap(r)));
  } else if (al_equal(opstr, "l.and")) {
    return cons(true, (a & b));
  } else if (al_equal(opstr, "l.or")) {
    return cons(true, (a | b));
  } else if (al_equal(opstr, "l.xor")) {
    return cons(true, (a ^ b));
  } else if (al_equal(opstr, "l.sar")) {
    return cons(true, (a >> ((b & 63n) & 63n)));
  } else if (al_equal(opstr, "l.shr")) {
    if ((a >= 0n)) {
      return cons(true, (a >> ((b & 63n) & 63n)));
    } else {
      return xaAirOptLEvalBin64(opstr, a, b);
    }
  } else if (al_equal(opstr, "l.shl")) {
    const s = (b & 63n);
    if ((s === 0n)) {
      return cons(true, a);
    } else if ((a === 0n)) {
      return cons(true, 0n);
    } else if ((s > 60n)) {
      return xaAirOptLEvalBin64(opstr, a, b);
    } else {
      const r = (a * xaAirOptPow2Val(s, 1n));
      if (al_truthy(xaAirLFixnumFits(r))) {
        return cons(true, r);
      } else {
        return xaAirOptLEvalBin64(opstr, a, b);
      }
    }
  } else {
    return null;
  }
}

/** Constant-folds signed and unsigned AIR-L integer comparisons (l.eq..l.uge) on two integer constants. */
export function xaAirOptLEvalCmp(opstr: unknown, a: unknown, b: unknown): unknown {
  if (al_equal(opstr, "l.eq")) {
    return cons(true, al_bool((a === b)));
  } else if (al_equal(opstr, "l.ne")) {
    return cons(true, al_bool((!(a === b))));
  } else if (al_equal(opstr, "l.lt")) {
    return cons(true, al_bool((a < b)));
  } else if (al_equal(opstr, "l.le")) {
    return cons(true, al_bool((a <= b)));
  } else if (al_equal(opstr, "l.gt")) {
    return cons(true, al_bool((a > b)));
  } else if (al_equal(opstr, "l.ge")) {
    return cons(true, al_bool((a >= b)));
  } else if (al_equal(opstr, "l.ult")) {
    return cons(true, xaAirOptU64Lt(a, b));
  } else if (al_equal(opstr, "l.ule")) {
    return cons(true, ((a === b) ? true : xaAirOptU64Lt(a, b)));
  } else if (al_equal(opstr, "l.ugt")) {
    return cons(true, xaAirOptU64Lt(b, a));
  } else if (al_equal(opstr, "l.uge")) {
    return cons(true, ((a === b) ? true : xaAirOptU64Lt(b, a)));
  } else {
    return null;
  }
}

/** Returns the static boolean truth value for reflexive integer comparisons (x op x). */
export function xaAirOptLSameCmpTruth(opstr: unknown): unknown {
  if ((al_equal(opstr, "l.eq") ||
    al_equal(opstr, "l.le") ||
    al_equal(opstr, "l.ge") ||
    al_equal(opstr, "l.ule") ||
    al_equal(opstr, "l.uge"))) {
    return cons(true, true);
  } else if ((al_equal(opstr, "l.ne") ||
    al_equal(opstr, "l.lt") ||
    al_equal(opstr, "l.gt") ||
    al_equal(opstr, "l.ult") ||
    al_equal(opstr, "l.ugt"))) {
    return cons(true, null);
  } else {
    return null;
  }
}

/** Materializes a folded AIR-L b1 constant as (l.eq 0 0) for true or (l.eq 0 1) for false. */
export function xaAirOptLB1FoldInst(dsts: unknown, src: unknown, attrs: unknown, truthP: unknown): unknown {
  const rhs = (
    al_truthy(truthP)
      ? [[sym("imm-i"), 0n], [sym("imm-i"), 0n]]
      : [[sym("imm-i"), 0n], [sym("imm-i"), 1n]]
  );
  return xaAirMkInst(dsts, "l.eq", rhs, null, src, attrs);
}

/** Recognizes values that have a fixnum fact or are made by l.fix.word, which masks off the tag bits. */
export function xaAirOptLValHasFixP(opnd: unknown, valtbl: unknown, blocks: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const vn = xaAirVOpArg1(opnd);
    const ent = xaAirVValEntry(vn, valtbl);
    if ((ent === null)) {
      return null;
    } else if (al_truthy(xaAirVHasFactP(nth(2n, ent), "fix"))) {
      return true;
    } else {
      const op0 = nth(5n, ent);
      const op = (stringp(op0) ? op0 : al_str(op0));
      return (
        al_equal(op, "l.fix.word")
          ? true
          : (
            (al_equal(op, "h.refine") || al_equal(op, "h.check"))
              ? xaAirVChainHasFactLoop(vn, "fix", valtbl, blocks, new Map(), 0n)
              : null
          )
      );
    }
  }
}

/** Predicate matching the AIR-L binary i64 arithmetic, bitwise, and shift opcodes handled by strength reduction. */
export function xaAirOptLBinOpP(opstr: unknown): unknown {
  if (((al_len(opstr) < 3n) || (!(al_at(opstr, 0n) === 108n)))) {
    return null;
  } else {
    const c2 = al_at(opstr, 2n);
    if ((c2 === 97n)) {
      return (al_equal(opstr, "l.add") || al_equal(opstr, "l.and"));
    } else if ((c2 === 109n)) {
      return al_equal(opstr, "l.mul");
    } else if ((c2 === 111n)) {
      return al_equal(opstr, "l.or");
    } else if ((c2 === 115n)) {
      return (
        al_equal(opstr, "l.sub") ||
        (al_equal(opstr, "l.shl") || (al_equal(opstr, "l.sar") || al_equal(opstr, "l.shr")))
      );
    } else if ((c2 === 120n)) {
      return al_equal(opstr, "l.xor");
    } else {
      return null;
    }
  }
}

/** Predicate matching the ten signed and unsigned AIR-L integer comparison opcodes. */
export function xaAirOptLCmpOpP(opstr: unknown): unknown {
  if (((al_len(opstr) < 3n) || (!(al_at(opstr, 0n) === 108n)))) {
    return null;
  } else {
    const c2 = al_at(opstr, 2n);
    if ((c2 === 101n)) {
      return al_equal(opstr, "l.eq");
    } else if ((c2 === 103n)) {
      return (al_equal(opstr, "l.gt") || al_equal(opstr, "l.ge"));
    } else if ((c2 === 108n)) {
      return (al_equal(opstr, "l.lt") || al_equal(opstr, "l.le"));
    } else if ((c2 === 110n)) {
      return al_equal(opstr, "l.ne");
    } else if ((c2 === 117n)) {
      return (
        al_equal(opstr, "l.ult") ||
        (al_equal(opstr, "l.ule") || (al_equal(opstr, "l.ugt") || al_equal(opstr, "l.uge")))
      );
    } else {
      return null;
    }
  }
}

/** Identify comparison results that the native backends already materialize as full-width 0 or 1. */
export function xaAirOptLCmpResultP(op: unknown, valtbl: unknown): unknown {
  return (
    al_eq(xaAirVOpTag(op), sym("var"))
      ? (() => {
        const defOp = al_str(nth(5n, xaAirVValEntry(xaAirVOpArg1(op), valtbl)));
        return al_or(xaAirOptLCmpOpP(defOp), () => al_equal(defOp, "l.fcmp"));
      })()
      : null
  );
}

/**
 * Bypass an SSA count mask at the shift use. AIR reduces every shift count modulo 64,
 * including shifts of narrow integers. Normal DCE handles an otherwise unused mask.
 */
export function xaAirOptLUnmaskShiftCount(op: unknown, valtbl: unknown, blocks: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(op), sym("var"))))) {
    return op;
  } else {
    const ent = xaAirVValEntry(xaAirVOpArg1(op), valtbl);
    if ((!(al_equal(al_str(nth(5n, ent)), "l.and")))) {
      return op;
    } else {
      const blk = xaAirVBlkAt(blocks, nth(3n, ent));
      const ins = xaAirVInstAt(xaAirBlkInsts(blk), nth(4n, ent));
      const args = xaAirInstArgs(ins);
      const a = nth(0n, args);
      const b = nth(1n, args);
      if (al_equal(a, [sym("imm-i"), 63n])) {
        return b;
      } else if (al_equal(b, [sym("imm-i"), 63n])) {
        return a;
      } else {
        return op;
      }
    }
  }
}

/** Remove a nearby block from the remaining layout, rebuilding only the short prefix scanned. */
export function xaAirOptRemoveNearbyBlock(ord: unknown, bid: unknown, budget: unknown, prefix: unknown): unknown {
  if (((ord === null) || (budget === 0n))) {
    return null;
  } else if ((head(ord) === bid)) {
    return cons(true, xaRevPrepend(prefix, tail(ord)));
  } else {
    return xaAirOptRemoveNearbyBlock(tail(ord), bid, al_wrap((budget - 1n)), cons(head(ord), prefix));
  }
}

/**
 * Recognize a hot single-block loop whose body can fall through to the condition.
 * Leave the exit immediately after the condition so the only loop branch is the backedge.
 */
export function xaAirOptLoopLayoutBody(head_2: unknown, ord: unknown, blks: unknown, bmap: unknown): unknown {
  const term = xaAirBlkTerm(head_2);
  const args = xaAirTermArgs(term);
  const take = nth(1n, args);
  if ((al_equal(al_str(xaAirTermOp(term)), "br") && (xaAirVOpArg2(take) === null))) {
    const bodyId = (bmap.get(xaAirVOpArg1(take)) ?? null);
    const exitId = (bmap.get(xaAirVOpArg1(nth(2n, args))) ?? null);
    const rest = (
      ((bodyId === null) || (bodyId === 0n))
        ? null
        : xaAirOptRemoveNearbyBlock(ord, bodyId, 8n, null)
    );
    if ((pairp(tail(rest)) && al_equal(head(tail(rest)), exitId))) {
      const body = xaAirVBlkAt(blks, bodyId);
      const attrs = xaAirBlkAttrs(body);
      const back = xaAirBlkTerm(body);
      if (((xaAirBlkParams(body) === null) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "cold")))) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "handler")))) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "loop-header")))) &&
        al_equal(al_str(xaAirTermOp(back)), "jump") &&
        al_equal(xaAirVOpArg1(head(xaAirTermArgs(back))), xaAirBlkName(head_2)))) {
        return cons(bodyId, tail(rest));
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

/**
 * Rotate native block layout while leaving every CFG edge and its copies in place.
 * Record new loop-body alignment in the returned map for the x86-64 emitter.
 */
export function xaAirOptLoopLayout(ord: unknown, blks: unknown, bmap: unknown, acc: unknown, alignM: unknown): unknown {
  if ((ord === null)) {
    return cons(reverse(acc), alignM);
  } else {
    const bid = head(ord);
    const blk = xaAirVBlkAt(blks, bid);
    const attrs = xaAirBlkAttrs(blk);
    const rot = (
      ((bid > 0n) &&
        pairp(attrs) &&
        al_truthy(xaAirVHasAttrP(attrs, "loop-header")) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "cold")))) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "handler")))))
        ? xaAirOptLoopLayoutBody(blk, tail(ord), blks, bmap)
        : null
    );
    if ((rot === null)) {
      return xaAirOptLoopLayout(tail(ord), blks, bmap, cons(bid, acc), alignM);
    } else {
      const m = ((alignM === null) ? new Map() : alignM);
      return xaAirOptLoopLayout(tail(rot), blks, bmap, cons(bid, cons(head(rot), acc)), mapPut(mapPut(m, bid, sym("head")), head(rot), sym("body")));
    }
  }
}

/** Checks whether a single fact ("fix" or fixnum-bounded range) proves an i64 value fits in signed 61 bits. */
export function xaAirOptLFactFit61P(f: unknown): unknown {
  if (al_equal(f, "fix")) {
    return true;
  } else if ((pairp(f) && al_equal(head(f), "range") && pairp(tail(f)) && pairp(tail(tail(f))))) {
    return (al_truthy(xaAirLFixnumFits(nth(1n, f))) ? xaAirLFixnumFits(nth(2n, f)) : null);
  } else {
    return null;
  }
}

/** Checks whether any fact in a list proves an i64 value fits in signed 61 bits. */
export function xaAirOptLFactsFit61P(flist: unknown): unknown {
  if ((flist === null)) {
    return null;
  } else if (al_truthy(xaAirOptLFactFit61P(head(flist)))) {
    return true;
  } else {
    return xaAirOptLFactsFit61P(tail(flist));
  }
}

/** Tests whether an i64 operand is provably signed 61-bit so (l.sar (l.shl x 3) 3) can safely fold to x. */
export function xaAirOptLOpFit61P(opnd: unknown, fit61M: unknown, valtbl: unknown): unknown {
  if ((!pairp(opnd))) {
    return null;
  } else {
    const tag = head(opnd);
    if (al_eq(tag, sym("imm-i"))) {
      return xaAirLFixnumFits(nth(1n, opnd));
    } else if (al_eq(tag, sym("var"))) {
      const vn = nth(1n, opnd);
      return (fit61M.has(vn) ? true : xaAirOptLFactsFit61P(xaAirVValFacts(vn, valtbl)));
    } else {
      return null;
    }
  }
}

/** Identifies instructions that may mutate heap memory or trigger GC/calls, invalidating intra-block f64 forwarding. */
export function xaAirOptLSrKillsMemP(ins: unknown): unknown {
  const op = xaAirInstOp(ins);
  const opstr = al_str(op);
  const info = xaAirOpInfo(op);
  if ((info === null)) {
    return true;
  } else {
    const eff = xaAirOptInstEffWithInfo(ins, info);
    return al_or(
      xaAirVAnyCallOpP(opstr),
      () => (
        al_equal(opstr, "h.mv.call") ||
        (
          al_equal(opstr, "l.alloc.fill") ||
          (
            al_equal(opstr, "l.store") ||
            (
              al_equal(opstr, "l.storex") ||
              (
                al_equal(opstr, "l.store.wb") ||
                (
                  al_equal(opstr, "l.store.rel") ||
                  (
                    al_equal(opstr, "l.store.sc") ||
                    (
                      al_equal(opstr, "l.memcpy") ||
                      (
                        al_equal(opstr, "l.memset") ||
                        (
                          al_equal(opstr, "l.tc.store") ||
                          (
                            al_equal(opstr, "v.store") ||
                            (
                              al_equal(opstr, "l.cas") ||
                              (
                                al_equal(opstr, "l.xchg") ||
                                (
                                  al_equal(opstr, "l.xadd") ||
                                  (
                                    al_equal(opstr, "l.sys") ||
                                    (
                                      al_equal(opstr, "h.arena.enter") ||
                                      (
                                        al_equal(opstr, "h.arena.exit") ||
                                        (
                                          al_equal(opstr, "h.catch.enter") ||
                                          (
                                            al_equal(opstr, "h.catch.exit") ||
                                            (al_bool((!(al_equal(opstr, "l.alloc")))) && al_bool((!((eff & 130n) === 0n))))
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
  }
}

/** Matches (l.val.bits (l.tag p k)) via def-m and returns tag k so (l.and ... 7) folds to a constant. */
export function xaAirOptLMatchTagValbits(xOp: unknown, defM: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(xOp), sym("var"))))) {
    return null;
  } else {
    const dx = (defM.get(xaAirVOpArg1(xOp)) ?? null);
    if (((!(dx === null)) &&
      al_eq(head(dx), sym("val-bits")) &&
      al_eq(xaAirVOpTag(nth(1n, dx)), sym("var")))) {
      const dv = (defM.get(xaAirVOpArg1(nth(1n, dx))) ?? null);
      if (((!(dv === null)) && al_eq(head(dv), sym("tag")))) {
        return cons(true, nth(2n, dv));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Matches chained wrapping i64 l.add/l.sub with constants via def-m, returning (base-op combined-imm) when signed 32-bit. */
export function xaAirOptLMatchAddImm(opstr: unknown, a0: unknown, a1: unknown, ca: unknown, cb: unknown, defM: unknown): unknown {
  if (((al_equal(opstr, "l.add") || al_equal(opstr, "l.sub")) &&
    al_eq(xaAirVOpTag(a0), sym("var")) &&
    (!(cb === null)) &&
    numberp(tail(cb)) &&
    (!f64p(tail(cb))))) {
    const da = (defM.get(xaAirVOpArg1(a0)) ?? null);
    if (((!(da === null)) && al_eq(head(da), sym("add-imm")))) {
      const d1 = nth(2n, da);
      const k2 = tail(cb);
      const comb = (al_equal(opstr, "l.add") ? (d1 + k2) : (d1 - k2));
      if (((comb >= -2147483648n) && (comb <= 2147483647n))) {
        return [nth(1n, da), comb];
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if ((al_equal(opstr, "l.add") &&
    al_eq(xaAirVOpTag(a1), sym("var")) &&
    (!(ca === null)) &&
    numberp(tail(ca)) &&
    (!f64p(tail(ca))))) {
    const db = (defM.get(xaAirVOpArg1(a1)) ?? null);
    if (((!(db === null)) && al_eq(head(db), sym("add-imm")))) {
      const comb = (nth(2n, db) + tail(ca));
      if (((comb >= -2147483648n) && (comb <= 2147483647n))) {
        return [nth(1n, db), comb];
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

/** Matches an f64 l.load against a tracked f64 store to a fresh l.alloc (directly or via l.tag) for box forwarding. */
export function xaAirOptLMatchF64Load(args: unknown, valtbl: unknown, defM: unknown, fstoreM: unknown): unknown {
  const mops = xaAirVMemOperands(args);
  const mty = nth(0n, mops);
  const baseOp = nth(1n, mops);
  const offOp = nth(2n, mops);
  if ((((mty === null) || al_equal(al_str(mty), "f64")) &&
    al_eq(xaAirVOpTag(baseOp), sym("var")) &&
    al_eq(xaAirVOpTag(offOp), sym("imm-i")))) {
    const bname = xaAirVOpArg1(baseOp);
    const loff = xaAirVOpArg1(offOp);
    const dh = (fstoreM.get(bname) ?? null);
    if (((!(dh === null)) && (loff === head(dh)))) {
      return tail(dh);
    } else {
      const dv = (defM.get(bname) ?? null);
      if (((!(dv === null)) && al_eq(head(dv), sym("tag")) && al_eq(xaAirVOpTag(nth(1n, dv)), sym("var")))) {
        const th = (fstoreM.get(xaAirVOpArg1(nth(1n, dv))) ?? null);
        if (((!(th === null)) && ((loff + nth(2n, dv)) === head(th)))) {
          return tail(th);
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/** Tracks a single-entry f64 store to a freshly allocated l.alloc base at a constant offset for load forwarding. */
export function xaAirOptLUpdateFstore(args: unknown, valtbl: unknown, allocM: unknown): unknown {
  if ((allocM === null)) {
    return null;
  } else {
    const mops = xaAirVMemOperands(args);
    const mty = nth(0n, mops);
    const baseOp = nth(1n, mops);
    const offOp = nth(2n, mops);
    const valOp = nth(3n, mops);
    if ((((mty === null) || al_equal(al_str(mty), "f64")) &&
      (!(valOp === null)) &&
      al_equal(al_str(xaAirVOpType(valOp, valtbl)), "f64") &&
      al_eq(xaAirVOpTag(baseOp), sym("var")) &&
      al_eq(xaAirVOpTag(offOp), sym("imm-i")) &&
      allocM.has(xaAirVOpArg1(baseOp)))) {
      return mapPut(new Map(), xaAirVOpArg1(baseOp), cons(xaAirVOpArg1(offOp), valOp));
    } else {
      return null;
    }
  }
}

/** Records a type-safe copy/immediate replacement in subst and propagates tag0, ci64, def, and fit61 metadata. */
export function xaAirOptLCopyToOp(d0: unknown, repOp: unknown, d0ty: unknown, valtbl: unknown, tag0M: unknown, ci64M: unknown, defM: unknown, fit61M: unknown, subst: unknown): unknown {
  const isVar = al_eq(xaAirVOpTag(repOp), sym("var"));
  const sameTy = (al_truthy(isVar) ? al_equal(al_str(xaAirVOpType(repOp, valtbl)), d0ty) : null);
  const isI64Imm = (al_equal(d0ty, "i64") && al_eq(xaAirVOpTag(repOp), sym("imm-i")));
  const isF64Imm = (al_equal(d0ty, "f64") && al_eq(xaAirVOpTag(repOp), sym("imm-f")));
  const canSubst = (al_truthy(sameTy) ? sameTy : (al_truthy(isI64Imm) ? isI64Imm : isF64Imm));
  const nsubst = (al_truthy(canSubst) ? mapPut(subst, d0, repOp) : subst);
  const ntag0 = (
    (al_equal(d0ty, "i64") && al_truthy(xaAirOptLOpTag0P(repOp, tag0M)))
      ? mapPut(tag0M, d0, true)
      : tag0M
  );
  const rc = xaAirOptLOpConstI64(repOp, ci64M);
  const nci64 = ((al_equal(d0ty, "i64") && (!(rc === null))) ? mapPut(ci64M, d0, tail(rc)) : ci64M);
  const ndef = (
    al_truthy(isVar)
      ? (() => {
        const d = (defM.get(xaAirVOpArg1(repOp)) ?? null);
        if ((d === null)) {
          return defM;
        } else {
          return mapPut(defM, d0, d);
        }
      })()
      : defM
  );
  const nfit = (
    (al_equal(d0ty, "i64") && al_truthy(xaAirOptLOpFit61P(repOp, fit61M, valtbl)))
      ? mapPut(fit61M, d0, true)
      : fit61M
  );
  return [nsubst, ntag0, nci64, ndef, nfit];
}

/**
 * Strength-reduces unsigned l.udiv/l.urem by constant d>1 into shift/mask (pow2) or Granlund-Montgomery
 * l.umulh multiply-shift sequences (with a - q*d subtraction for remainder).
 */
export function xaAirOptLEmitUdivremSr(isRem: unknown, dsts: unknown, a0: unknown, d: unknown, facts: unknown, src: unknown, attrs: unknown, valtbl: unknown, tmpId: unknown, acc: unknown): unknown {
  const p2k = xaAirOptU64Pow2Exp(d);
  if ((p2k >= 1n)) {
    const nins = (
      al_truthy(isRem)
        ? xaAirMkInst(dsts, "l.and", [a0, [sym("imm-i"), (d - 1n)]], facts, src, attrs)
        : xaAirMkInst(dsts, "l.shr", [a0, [sym("imm-i"), p2k]], facts, src, attrs)
    );
    return cons(cons(nins, acc), tmpId);
  } else {
    const lp = xaAirOptCeilLog2Pair(d, 2n, 1n);
    const l = head(lp);
    const pL = tail(lp);
    const s = al_wrap((l - 1n));
    const pS = al_div(pL, 2n);
    const w64 = 18446744073709551616n;
    const p64s = (w64 * pS);
    const r2 = (d - al_mod(p64s, d));
    const nworst = ((w64 - 1n) - al_mod(w64, d));
    const use2op = al_bool(((nworst * r2) < p64s));
    const qr = (al_truthy(isRem) ? xaAirOptFreshVar("_sr_q_", tmpId, valtbl) : cons(null, tmpId));
    const qv = head(qr);
    const id1 = tail(qr);
    const qDsts = (al_truthy(isRem) ? [[qv, "i64"]] : dsts);
    const qFacts = (al_truthy(isRem) ? null : facts);
    const qAttrs = (al_truthy(isRem) ? null : attrs);
    const qres = (
      al_truthy(use2op)
        ? (() => {
          const m2 = (al_div(p64s, d) + 1n);
          const tr1 = xaAirOptFreshVar("_sr_t_", id1, valtbl);
          const t1 = head(tr1);
          const id2 = tail(tr1);
          const i1 = xaAirMkInst([[t1, "i64"]], "l.umulh", [a0, [sym("imm-i"), m2]], null, src, null);
          const i2 = xaAirMkInst(qDsts, "l.shr", [[sym("var"), t1], [sym("imm-i"), s]], qFacts, src, qAttrs);
          return cons(cons(i2, cons(i1, acc)), id2);
        })()
        : (() => {
          const m1 = (al_div((w64 * (pL - d)), d) + 1n);
          const tr1 = xaAirOptFreshVar("_sr_t_", id1, valtbl);
          const t1 = head(tr1);
          const tr2 = xaAirOptFreshVar("_sr_t_", tail(tr1), valtbl);
          const t2 = head(tr2);
          const tr3 = xaAirOptFreshVar("_sr_t_", tail(tr2), valtbl);
          const t3 = head(tr3);
          const tr4 = xaAirOptFreshVar("_sr_t_", tail(tr3), valtbl);
          const t4 = head(tr4);
          const id2 = tail(tr4);
          const i1 = xaAirMkInst([[t1, "i64"]], "l.umulh", [a0, [sym("imm-i"), m1]], null, src, null);
          const i2 = xaAirMkInst([[t2, "i64"]], "l.sub", [a0, [sym("var"), t1]], null, src, null);
          const i3 = xaAirMkInst([[t3, "i64"]], "l.shr", [[sym("var"), t2], [sym("imm-i"), 1n]], null, src, null);
          const i4 = xaAirMkInst([[t4, "i64"]], "l.add", [[sym("var"), t1], [sym("var"), t3]], null, src, null);
          const i5 = xaAirMkInst(qDsts, "l.shr", [[sym("var"), t4], [sym("imm-i"), s]], qFacts, src, qAttrs);
          return cons(cons(i5, cons(i4, cons(i3, cons(i2, cons(i1, acc))))), id2);
        })()
    );
    if ((!al_truthy(isRem))) {
      return qres;
    } else {
      const qdr = xaAirOptFreshVar("_sr_qd_", tail(qres), valtbl);
      const qd = head(qdr);
      const ir1 = xaAirMkInst([[qd, "i64"]], "l.mul", [[sym("var"), qv], [sym("imm-i"), d]], null, src, null);
      const ir2 = xaAirMkInst(dsts, "l.sub", [a0, [sym("var"), qd]], facts, src, attrs);
      return cons(cons(ir2, cons(ir1, head(qres))), tail(qdr));
    }
  }
}

/** Searches for the minimal shift and magic multiplier (s . m) for signed 64-bit division by constant d. */
export function xaAirOptSdivMagicLoop(d: unknown, anc: unknown, p: unknown, p2: unknown): unknown {
  const r = al_mod(p2, d);
  const e = (d - r);
  if (((p >= 127n) || ((e * anc) < p2))) {
    return cons(al_wrap((p - 64n)), al_div((p2 + e), d));
  } else {
    return xaAirOptSdivMagicLoop(d, anc, al_wrap((p + 1n)), (p2 * 2n));
  }
}

/** Computes Hacker's Delight signed 64-bit division magic parameters for a positive constant divisor. */
export function xaAirOptSdivMagic(d: unknown): unknown {
  const h = 9223372036854775808n;
  const anc = ((h - 1n) - al_mod(h, d));
  return xaAirOptSdivMagicLoop(d, anc, 64n, 18446744073709551616n);
}

/** Truncate-toward-zero signed integer division matching x86-64 idiv semantics for l.sdiv constant folding. */
export function xaAirOptTruncSdiv(a: unknown, d: unknown): unknown {
  if ((a >= 0n)) {
    return al_div(a, d);
  } else {
    return (0n - al_div((0n - a), d));
  }
}

/** Truncate-toward-zero signed remainder matching x86-64 idiv semantics for l.srem constant folding. */
export function xaAirOptTruncSrem(a: unknown, d: unknown): unknown {
  if ((a >= 0n)) {
    return al_mod(a, d);
  } else {
    return (0n - al_mod((0n - a), d));
  }
}

/**
 * Strength-reduces signed l.sdiv/l.srem by constant d>1 into sign-biased shifts (pow2) or l.mulh plus
 * sign-correction sequences (with a - q*d subtraction for remainder).
 */
export function xaAirOptLEmitSdivremSr(isRem: unknown, dsts: unknown, a0: unknown, d: unknown, facts: unknown, src: unknown, attrs: unknown, valtbl: unknown, tmpId: unknown, acc: unknown): unknown {
  const p2k = xaAirOptU64Pow2Exp(d);
  const qr = (al_truthy(isRem) ? xaAirOptFreshVar("_sr_sq_", tmpId, valtbl) : cons(null, tmpId));
  const qv = head(qr);
  const id1 = tail(qr);
  const qDsts = (al_truthy(isRem) ? [[qv, "i64"]] : dsts);
  const qFacts = (al_truthy(isRem) ? null : facts);
  const qAttrs = (al_truthy(isRem) ? null : attrs);
  if ((p2k >= 1n)) {
    const qres = (
      (p2k === 1n)
        ? (() => {
          const tr1 = xaAirOptFreshVar("_sr_st_", id1, valtbl);
          const t1 = head(tr1);
          const tr2 = xaAirOptFreshVar("_sr_st_", tail(tr1), valtbl);
          const t2 = head(tr2);
          const id2 = tail(tr2);
          const i1 = xaAirMkInst([[t1, "i64"]], "l.shr", [a0, [sym("imm-i"), 63n]], null, src, null);
          const i2 = xaAirMkInst([[t2, "i64"]], "l.add", [a0, [sym("var"), t1]], null, src, null);
          const i3 = xaAirMkInst(qDsts, "l.sar", [[sym("var"), t2], [sym("imm-i"), 1n]], qFacts, src, qAttrs);
          return cons(cons(i3, cons(i2, cons(i1, acc))), id2);
        })()
        : (() => {
          const tr1 = xaAirOptFreshVar("_sr_st_", id1, valtbl);
          const t1 = head(tr1);
          const tr2 = xaAirOptFreshVar("_sr_st_", tail(tr1), valtbl);
          const t2 = head(tr2);
          const tr3 = xaAirOptFreshVar("_sr_st_", tail(tr2), valtbl);
          const t3 = head(tr3);
          const id2 = tail(tr3);
          const i1 = xaAirMkInst([[t1, "i64"]], "l.sar", [a0, [sym("imm-i"), 63n]], null, src, null);
          const i2 = xaAirMkInst(
            [[t2, "i64"]],
            "l.shr",
            [[sym("var"), t1], [sym("imm-i"), al_wrap((64n - p2k))]],
            null,
            src,
            null
          );
          const i3 = xaAirMkInst([[t3, "i64"]], "l.add", [a0, [sym("var"), t2]], null, src, null);
          const i4 = xaAirMkInst(qDsts, "l.sar", [[sym("var"), t3], [sym("imm-i"), p2k]], qFacts, src, qAttrs);
          return cons(cons(i4, cons(i3, cons(i2, cons(i1, acc)))), id2);
        })()
    );
    if ((!al_truthy(isRem))) {
      return qres;
    } else {
      const qdr = xaAirOptFreshVar("_sr_sqd_", tail(qres), valtbl);
      const qd = head(qdr);
      const ir1 = xaAirMkInst([[qd, "i64"]], "l.shl", [[sym("var"), qv], [sym("imm-i"), p2k]], null, src, null);
      const ir2 = xaAirMkInst(dsts, "l.sub", [a0, [sym("var"), qd]], facts, src, attrs);
      return cons(cons(ir2, cons(ir1, head(qres))), tail(qdr));
    }
  } else {
    const mg = xaAirOptSdivMagic(d);
    const s = head(mg);
    const ms = xaAirOptI64Wrap(tail(mg));
    const tr0 = xaAirOptFreshVar("_sr_sm_", id1, valtbl);
    const t0 = head(tr0);
    const id2 = tail(tr0);
    const i0 = xaAirMkInst([[t0, "i64"]], "l.mulh", [a0, [sym("imm-i"), ms]], null, src, null);
    const acc0 = cons(i0, acc);
    const fixPair = (
      (ms < 0n)
        ? (() => {
          const tr1 = xaAirOptFreshVar("_sr_sm_", id2, valtbl);
          const t1 = head(tr1);
          const ia = xaAirMkInst([[t1, "i64"]], "l.add", [[sym("var"), t0], a0], null, src, null);
          return [t1, cons(ia, acc0), tail(tr1)];
        })()
        : [t0, acc0, id2]
    );
    const v1 = nth(0n, fixPair);
    const acc1 = nth(1n, fixPair);
    const id3 = nth(2n, fixPair);
    const shPair = (
      (s > 0n)
        ? (() => {
          const tr2 = xaAirOptFreshVar("_sr_sm_", id3, valtbl);
          const t2 = head(tr2);
          const ish = xaAirMkInst([[t2, "i64"]], "l.sar", [[sym("var"), v1], [sym("imm-i"), s]], null, src, null);
          return [t2, cons(ish, acc1), tail(tr2)];
        })()
        : [v1, acc1, id3]
    );
    const v2 = nth(0n, shPair);
    const acc2 = nth(1n, shPair);
    const id4 = nth(2n, shPair);
    const trs = xaAirOptFreshVar("_sr_ss_", id4, valtbl);
    const ts = head(trs);
    const id5 = tail(trs);
    const isgn = xaAirMkInst([[ts, "i64"]], "l.shr", [a0, [sym("imm-i"), 63n]], null, src, null);
    const iq = xaAirMkInst(qDsts, "l.add", [[sym("var"), v2], [sym("var"), ts]], qFacts, src, qAttrs);
    const qres = cons(cons(iq, cons(isgn, acc2)), id5);
    if ((!al_truthy(isRem))) {
      return qres;
    } else {
      const qdr = xaAirOptFreshVar("_sr_sqd_", tail(qres), valtbl);
      const qd = head(qdr);
      const ir1 = xaAirMkInst([[qd, "i64"]], "l.mul", [[sym("var"), qv], [sym("imm-i"), d]], null, src, null);
      const ir2 = xaAirMkInst(dsts, "l.sub", [a0, [sym("var"), qd]], facts, src, attrs);
      return cons(cons(ir2, cons(ir1, head(qres))), tail(qdr));
    }
  }
}

/** Finds the b1 underlying an i64 zero-extension tested against a bit constant. */
export function xaAirOptLMatchZextB1(op: unknown, a: unknown, b: unknown, ca: unknown, cb: unknown, defM: unknown): unknown {
  if ((al_equal(op, "l.eq") || al_equal(op, "l.ne"))) {
    const rhsConst = (al_bool((!(cb === null))) && al_eq(xaAirVOpTag(a), sym("var")));
    const lhsConst = (al_bool((!(ca === null))) && al_eq(xaAirVOpTag(b), sym("var")));
    const d = (al_truthy(rhsConst) ? (defM.get(xaAirVOpArg1(a)) ?? null) : (al_truthy(lhsConst) ? (defM.get(xaAirVOpArg1(b)) ?? null) : null));
    const k = (al_truthy(rhsConst) ? cb : ca);
    if ((pairp(d) &&
      al_eq(head(d), sym("zext-b1")) &&
      (!(k === null)) &&
      ((tail(k) === 0n) || (tail(k) === 1n)))) {
      return cons(nth(1n, d), al_eq(al_equal(op, "l.eq"), al_bool((tail(k) === 1n))));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Appends an instruction into the lazy-copied block accumulator, materializing the prefix only on first edit. */
export function xaAirOptLSrAcc(insts: unknown, i: unknown, ins: unknown, acc: unknown, chg: unknown, newChg: unknown): unknown {
  if (al_truthy(chg)) {
    return cons(ins, acc);
  } else if (al_truthy(newChg)) {
    return cons(ins, xaAirOptGvnPrefix(insts, 0n, i, null));
  } else {
    return null;
  }
}

/**
 * Intra-block AIR-L strength reduction and simplification: constant folding, algebraic identities, tag0/fit61
 * tracking, val.bits/fix.word and sar/shl round-trips, add/sub reassociation, f64 box forwarding, and div/rem lowering.
 */
export function xaAirOptLSrInsts(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext: unknown, tmpId: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [
      (al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts),
      tag0M,
      ci64M,
      cb1M,
      notB1M,
      defM,
      subst,
      nth(0n, ext),
      tmpId,
      chg,
      (al_bool((!(nth(1n, ext) === null))) && al_bool((nth(1n, ext)).has("__hcase__")))
    ];
  } else {
    const orig = al_vec_ref(insts, i);
    const ins = ((al_len(subst) === 0n) ? orig : xaAirOptSubstInst(orig, subst));
    const subChg = al_bool((!(al_eq(ins, orig))));
    const dsts = xaAirInstDsts(ins);
    const iop = xaAirInstOp(ins);
    const iargs = xaAirInstArgs(ins);
    const ifacts = xaAirInstFacts(ins);
    const isrc = xaAirInstSrc(ins);
    const iattrs = xaAirInstAttrs(ins);
    const d0 = (pairp(dsts) ? xaAirVDstName(head(dsts)) : null);
    const fit61M = nth(0n, ext);
    const allocM = nth(1n, ext);
    const fstoreM = nth(2n, ext);
    if ((!stringp(d0))) {
      return xaAirOptLSrVoidInst(
        insts,
        i,
        n,
        valtbl,
        blocks,
        tag0M,
        ci64M,
        cb1M,
        notB1M,
        defM,
        subst,
        ext,
        tmpId,
        acc,
        chg,
        iop,
        iargs,
        ifacts,
        isrc,
        iattrs,
        ins,
        subChg,
        fit61M,
        allocM,
        fstoreM
      );
    } else {
      const op = iop;
      const opstr = (stringp(op) ? op : al_str(op));
      const olen = al_len(opstr);
      const c0 = ((olen >= 3n) ? al_at(opstr, 0n) : 0n);
      const c2 = ((olen >= 3n) ? al_at(opstr, 2n) : 0n);
      const args0 = iargs;
      const count0 = (
        ((c0 === 108n) &&
          (c2 === 115n) &&
          (al_equal(opstr, "l.shl") || al_equal(opstr, "l.shr") || al_equal(opstr, "l.sar")))
          ? nth(1n, args0)
          : null
      );
      const count1 = ((count0 === null) ? null : xaAirOptLUnmaskShiftCount(count0, valtbl, blocks));
      const args = (al_eq(count0, count1) ? args0 : [head(args0), xaAirOptSubstOp(count1, subst)]);
      const facts = ifacts;
      const attrs = iattrs;
      const subChg_2 = (al_truthy(subChg) ? subChg : al_bool((!(al_eq(args, args0)))));
      const ins_2 = (al_eq(args, args0) ? ins : xaAirMkInst(dsts, op, args, facts, isrc, attrs));
      const fstore1 = (((!(fstoreM === null)) && al_truthy(xaAirOptLSrKillsMemP(ins_2))) ? null : fstoreM);
      const ext1 = (al_eq(fstore1, fstoreM) ? ext : [fit61M, allocM, fstore1]);
      const accKeep = xaAirOptLSrAcc(insts, i, ins_2, acc, chg, subChg_2);
      const nchgKeep = (al_truthy(chg) ? chg : subChg_2);
      if ((c0 === 104n)) {
        return xaAirOptLSrHigh(insts, i, n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, acc, chg, accKeep, nchgKeep, d0, dsts, op, opstr, c2, args, facts, isrc, attrs, ins_2, subChg_2, fit61M, allocM, fstore1);
      } else if ((!(c0 === 108n))) {
        return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, accKeep, nchgKeep);
      } else if (((c2 === 118n) && al_equal(opstr, "l.val.bits") && pairp(args))) {
        return xaAirOptLSrValBits(insts, i, n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, acc, chg, accKeep, nchgKeep, d0, dsts, args, facts, isrc, attrs, ins_2, fit61M, allocM, fstore1);
      } else if (((c2 === 102n) && al_equal(opstr, "l.fix.word") && pairp(args))) {
        return xaAirOptLSrFixWord(insts, i, n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, acc, chg, accKeep, nchgKeep, d0, dsts, op, args, facts, isrc, attrs, ins_2, subChg_2, fit61M);
      } else if (((c2 === 97n) && al_equal(opstr, "l.alloc"))) {
        return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, [fit61M, mapPut(((allocM === null) ? new Map() : allocM), d0, true), fstore1], tmpId, accKeep, nchgKeep);
      } else if (((c2 === 116n) &&
        al_equal(opstr, "l.tag") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")))) {
        const ndef = mapPut(defM, d0, [sym("tag"), nth(0n, args), xaAirVOpArg1(nth(1n, args))]);
        return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, ndef, subst, ext1, tmpId, accKeep, nchgKeep);
      } else if (((c2 === 108n) &&
        al_equal(opstr, "l.load") &&
        (!(fstore1 === null)) &&
        al_equal(al_str(xaAirVDstType(head(dsts))), "f64") &&
        pairp(args))) {
        return xaAirOptLSrF64Load(insts, i, n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, acc, chg, accKeep, nchgKeep, d0, args, ins_2, fit61M, fstore1);
      } else if (((c2 === 108n) &&
        al_equal(opstr, "l.load") &&
        al_truthy(xaAirVTypeIsP(xaAirVDstType(head(dsts)), "i64")) &&
        pairp(tail(tail(args))) &&
        al_truthy(xaAirOptLSrLenLoadFit61P(args, valtbl)))) {
        return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, [mapPut(fit61M, d0, true), allocM, fstore1], tmpId, accKeep, nchgKeep);
      } else if (((c2 === 108n) && al_equal(opstr, "l.loadx") && pairp(args))) {
        const lxf0 = xaAirOptLFoldLoadxInst(dsts, args, facts, isrc, attrs, ci64M);
        const lxf = ((lxf0 === null) ? xaWordLFoldLoadxAdd(dsts, args, facts, isrc, attrs, defM) : lxf0);
        return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, ((lxf === null) ? accKeep : xaAirOptLSrAcc(insts, i, lxf, acc, chg, true)), (al_truthy(nchgKeep) ? nchgKeep : al_bool((!(lxf === null)))));
      } else if (((c2 === 117n) &&
        al_equal(al_str(xaAirVDstType(head(dsts))), "i64") &&
        (al_equal(opstr, "l.udiv") || al_equal(opstr, "l.urem") || al_equal(opstr, "l.umulh")) &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_equal(al_str(xaAirVOpType(nth(0n, args), valtbl)), "i64"))) {
        return xaAirOptLSrUnsignedDivrem(insts, i, n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, acc, chg, accKeep, nchgKeep, d0, dsts, opstr, args, facts, isrc, attrs, fit61M, allocM, fstore1);
      } else if (((c2 === 115n) &&
        al_equal(al_str(xaAirVDstType(head(dsts))), "i64") &&
        (al_equal(opstr, "l.sdiv") || al_equal(opstr, "l.srem")) &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_equal(al_str(xaAirVOpType(nth(0n, args), valtbl)), "i64"))) {
        return xaAirOptLSrSignedDivrem(insts, i, n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, acc, chg, accKeep, nchgKeep, d0, dsts, opstr, args, facts, isrc, attrs, fit61M, allocM, fstore1);
      } else if ((al_equal(al_str(xaAirVDstType(head(dsts))), "i64") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_truthy(xaAirOptLBinOpP(opstr)))) {
        return xaAirOptLSrBinop(insts, i, n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, acc, chg, accKeep, nchgKeep, d0, dsts, opstr, args, facts, isrc, attrs, ins_2, fit61M, allocM, fstore1);
      } else if (((al_equal(opstr, "l.add.ovf") || al_equal(opstr, "l.sub.ovf") || al_equal(opstr, "l.mul.ovf")) &&
        pairp(args) &&
        pairp(tail(args)))) {
        return xaAirOptLSrOverflow(
          insts,
          i,
          n,
          valtbl,
          blocks,
          tag0M,
          ci64M,
          cb1M,
          notB1M,
          defM,
          subst,
          ext1,
          tmpId,
          acc,
          chg,
          accKeep,
          nchgKeep,
          opstr,
          args,
          d0,
          dsts,
          ins_2,
          fit61M,
          allocM,
          fstore1
        );
      } else if ((pairp(args) && pairp(tail(args)) && al_truthy(xaAirOptLCmpOpP(opstr)))) {
        return xaAirOptLSrCompare(insts, i, n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, acc, chg, accKeep, nchgKeep, d0, dsts, opstr, args, isrc, attrs, ins_2, fit61M);
      } else if (((c2 === 115n) &&
        al_equal(opstr, "l.select") &&
        pairp(args) &&
        pairp(tail(args)) &&
        pairp(tail(tail(args))))) {
        return xaAirOptLSrSelect(insts, i, n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, acc, chg, accKeep, nchgKeep, d0, dsts, args, ins_2, fit61M, allocM, fstore1);
      } else if (((c2 === 122n) &&
        al_equal(opstr, "l.zext") &&
        al_equal(al_str(xaAirVDstType(head(dsts))), "i64") &&
        pairp(args))) {
        return xaAirOptLSrZext(insts, i, n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, acc, chg, accKeep, nchgKeep, d0, dsts, args, facts, isrc, attrs, fit61M, allocM, fstore1);
      } else if (((c2 === 115n) &&
        al_equal(opstr, "l.sext") &&
        al_equal(al_str(xaAirVDstType(head(dsts))), "i64") &&
        pairp(args))) {
        return xaAirOptLSrSext(insts, i, n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, accKeep, nchgKeep, d0, args, fit61M, allocM, fstore1);
      } else if ((al_equal(al_str(xaAirVDstType(head(dsts))), "i64") &&
        pairp(args) &&
        (al_equal(opstr, "l.ctz") || al_equal(opstr, "l.not")))) {
        return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, mapPut(defM, d0, [(al_equal(opstr, "l.ctz") ? sym("ctz") : sym("not")), nth(0n, args)]), subst, ext1, tmpId, accKeep, nchgKeep);
      } else {
        return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, accKeep, nchgKeep);
      }
    }
  }
}

/** Records high-level constant definitions and marks blocks containing h.case. */
// local
function xaAirOptLSrHigh(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext1: unknown, tmpId: unknown, acc: unknown, chg: unknown, accKeep: unknown, nchgKeep: unknown, d0: unknown, dsts: unknown, op: unknown, opstr: unknown, c2: unknown, args: unknown, facts: unknown, isrc: unknown, attrs: unknown, ins: unknown, subChg: unknown, fit61M: unknown, allocM: unknown, fstore1: unknown): unknown {
  if (((c2 === 99n) && al_equal(opstr, "h.const") && pairp(args))) {
    const a0 = nth(0n, args);
    const atag = xaAirVOpTag(a0);
    if ((al_eq(atag, sym("imm-i")) && al_truthy(xaAirLFixnumFits(xaAirVOpArg1(a0))))) {
      const nval = xaAirVOpArg1(a0);
      const nfacts = xaAirOptFactsAdd(facts, "fix");
      const fchg = al_bool((!(al_equal(nfacts, facts))));
      const nins = (al_truthy(fchg) ? xaAirMkInst(dsts, op, args, nfacts, isrc, attrs) : ins);
      const ndef = mapPut(defM, d0, [sym("const-fix"), nval]);
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, ndef, subst, ext1, tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, (al_truthy(subChg) ? subChg : fchg)), (al_truthy(nchgKeep) ? nchgKeep : fchg));
    } else if (al_eq(atag, sym("imm-nil"))) {
      const ndef = mapPut(defM, d0, [sym("const-nil")]);
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, ndef, subst, ext1, tmpId, accKeep, nchgKeep);
    } else if ((al_eq(atag, sym("imm-t")) ||
      al_eq(atag, sym("imm-sym")) ||
      al_eq(atag, sym("imm-i")) ||
      al_eq(atag, sym("imm-f")) ||
      al_eq(atag, sym("imm-str")) ||
      al_eq(atag, sym("imm-data")))) {
      const ndef = mapPut(defM, d0, [sym("const-non-nil")]);
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, ndef, subst, ext1, tmpId, accKeep, nchgKeep);
    } else {
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, accKeep, nchgKeep);
    }
  } else if (((c2 === 99n) && al_equal(opstr, "h.case"))) {
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, [fit61M, mapPut(((allocM === null) ? new Map() : allocM), "__hcase__", true), fstore1], tmpId, accKeep, nchgKeep);
  } else {
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, accKeep, nchgKeep);
  }
}

/** Folds fixnum and nil bit patterns and records facts for remaining l.val.bits. */
// local
function xaAirOptLSrValBits(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext1: unknown, tmpId: unknown, acc: unknown, chg: unknown, accKeep: unknown, nchgKeep: unknown, d0: unknown, dsts: unknown, args: unknown, facts: unknown, isrc: unknown, attrs: unknown, ins: unknown, fit61M: unknown, allocM: unknown, fstore1: unknown): unknown {
  const a0 = nth(0n, args);
  const a0IsVar = al_eq(xaAirVOpTag(a0), sym("var"));
  const d = (al_truthy(a0IsVar) ? (defM.get(xaAirVOpArg1(a0)) ?? null) : null);
  if (((!(d === null)) && al_eq(head(d), sym("fix-word")))) {
    const wOp = nth(1n, d);
    const hasT0Attr = (pairp(tail(tail(d))) ? nth(2n, d) : null);
    if ((al_truthy(xaAirOptLOpTag0P(wOp, tag0M)) || al_truthy(hasT0Attr))) {
      const cr = xaAirOptLCopyToOp(d0, wOp, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst);
      const next = [nth(4n, cr), allocM, fstore1];
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, nth(1n, cr), nth(2n, cr), cb1M, notB1M, nth(3n, cr), nth(0n, cr), next, tmpId, xaAirOptLSrAcc(insts, i, ins, acc, chg, true), true);
    } else {
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, mapPut(tag0M, d0, true), ci64M, cb1M, notB1M, mapPut(defM, d0, [sym("val-bits"), a0]), subst, ext1, tmpId, accKeep, nchgKeep);
    }
  } else if (((!(d === null)) &&
    al_eq(head(d), sym("select-val")) &&
    (attrs === null) &&
    (!(xaAirOptLFixwordTag0(nth(2n, d), defM, tag0M) === null)) &&
    (!(xaAirOptLFixwordTag0(nth(3n, d), defM, tag0M) === null)))) {
    const cOp = nth(1n, d);
    const wa = xaAirOptLFixwordTag0(nth(2n, d), defM, tag0M);
    const wb = xaAirOptLFixwordTag0(nth(3n, d), defM, tag0M);
    const nins = xaAirMkInst(dsts, "l.select", [cOp, wa, wb], facts, isrc, null);
    const ndef = mapPut(defM, d0, [sym("select-i64"), cOp, wa, wb]);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, mapPut(tag0M, d0, true), ci64M, cb1M, notB1M, ndef, subst, ext1, tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
  } else if (((!(d === null)) &&
    al_eq(head(d), sym("select-val")) &&
    (attrs === null) &&
    al_truthy(xaAirOptLDiffBlkP(nth(2n, d), d0, valtbl)) &&
    al_truthy(xaAirOptLDiffBlkP(nth(3n, d), d0, valtbl)))) {
    const cOp = nth(1n, d);
    const sa = nth(2n, d);
    const sb = nth(3n, d);
    const tr1 = xaAirOptFreshVar("_sr_vb_", tmpId, valtbl);
    const t1 = head(tr1);
    const tr2 = xaAirOptFreshVar("_sr_vb_", tail(tr1), valtbl);
    const t2 = head(tr2);
    const i1 = xaAirMkInst([[t1, "i64"]], "l.val.bits", [sa], null, isrc, null);
    const i2 = xaAirMkInst([[t2, "i64"]], "l.val.bits", [sb], null, isrc, null);
    const i3 = xaAirMkInst(dsts, "l.select", [cOp, [sym("var"), t1], [sym("var"), t2]], facts, isrc, null);
    const acc0 = (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null));
    const nacc = cons(i3, cons(i2, cons(i1, acc0)));
    const isFix = al_or(
      xaAirOptLValHasFixP(a0, valtbl, blocks),
      () => (
        al_truthy(xaAirOptLValHasFixP(sa, valtbl, blocks))
          ? xaAirOptLValHasFixP(sb, valtbl, blocks)
          : null
      )
    );
    const ntag0 = (al_truthy(isFix) ? mapPut(tag0M, d0, true) : tag0M);
    const ndef = mapPut(mapPut(mapPut(defM, t1, [sym("val-bits"), sa]), t2, [sym("val-bits"), sb]), d0, [sym("select-i64"), cOp, [sym("var"), t1], [sym("var"), t2]]);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, ntag0, ci64M, cb1M, notB1M, ndef, subst, ext1, tail(tr2), nacc, true);
  } else if ((((!(d === null)) && al_eq(head(d), sym("const-fix"))) ||
    (!(xaAirOptLHconstFix(a0, valtbl, blocks) === null)))) {
    const kv = (
      ((!(d === null)) && al_eq(head(d), sym("const-fix")))
        ? nth(1n, d)
        : xaAirOptLHconstFix(a0, valtbl, blocks)
    );
    const w = (kv * 8n);
    const nins = xaAirMkInst(dsts, "l.add", [[sym("imm-i"), w], [sym("imm-i"), 0n]], facts, isrc, attrs);
    const nsubst = mapPut(subst, d0, [sym("imm-i"), w]);
    const nci64 = mapPut(ci64M, d0, w);
    const ntag0 = mapPut(tag0M, d0, true);
    const nfit = (al_truthy(xaAirLFixnumFits(w)) ? mapPut(fit61M, d0, true) : fit61M);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, ntag0, nci64, cb1M, notB1M, defM, nsubst, [nfit, allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
  } else if ((al_eq(xaAirVOpTag(a0), sym("imm-nil")) ||
    ((!(d === null)) && al_eq(head(d), sym("const-nil"))))) {
    const nins = xaAirMkInst(dsts, "l.add", [[sym("imm-i"), 7n], [sym("imm-i"), 0n]], facts, isrc, attrs);
    const nsubst = mapPut(subst, d0, [sym("imm-i"), 7n]);
    const nci64 = mapPut(ci64M, d0, 7n);
    const nfit = mapPut(fit61M, d0, true);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, nci64, cb1M, notB1M, defM, nsubst, [nfit, allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
  } else if (al_truthy(xaAirOptLValHasFixP(a0, valtbl, blocks))) {
    const rk = (al_truthy(a0IsVar) ? xaAirOptLRangeSingleton(xaAirVValFacts(xaAirVOpArg1(a0), valtbl)) : null);
    if ((!(rk === null))) {
      const w = (rk * 8n);
      const nins = xaAirMkInst(dsts, "l.add", [[sym("imm-i"), w], [sym("imm-i"), 0n]], facts, isrc, attrs);
      const nsubst = mapPut(subst, d0, [sym("imm-i"), w]);
      const nci64 = mapPut(ci64M, d0, w);
      const ntag0 = mapPut(tag0M, d0, true);
      const nfit = (al_truthy(xaAirLFixnumFits(w)) ? mapPut(fit61M, d0, true) : fit61M);
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, ntag0, nci64, cb1M, notB1M, defM, nsubst, [nfit, allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
    } else {
      const ntag0 = mapPut(tag0M, d0, true);
      const ndef = mapPut(defM, d0, [sym("val-bits"), a0]);
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, ntag0, ci64M, cb1M, notB1M, ndef, subst, ext1, tmpId, accKeep, nchgKeep);
    }
  } else {
    const ndef = mapPut(defM, d0, [sym("val-bits"), a0]);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, ndef, subst, ext1, tmpId, accKeep, nchgKeep);
  }
}

/** Cancels a proven fixnum bit round-trip or records the l.fix.word definition. */
// local
function xaAirOptLSrFixWord(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext1: unknown, tmpId: unknown, acc: unknown, chg: unknown, accKeep: unknown, nchgKeep: unknown, d0: unknown, dsts: unknown, op: unknown, args: unknown, facts: unknown, isrc: unknown, attrs: unknown, ins: unknown, subChg: unknown, fit61M: unknown): unknown {
  const a0 = nth(0n, args);
  const a0IsVar = al_eq(xaAirVOpTag(a0), sym("var"));
  const d = (al_truthy(a0IsVar) ? (defM.get(xaAirVOpArg1(a0)) ?? null) : null);
  if (((!(d === null)) &&
    al_eq(head(d), sym("val-bits")) &&
    al_truthy(xaAirOptLValHasFixP(nth(1n, d), valtbl, blocks)))) {
    const xOp = nth(1n, d);
    const cr = xaAirOptLCopyToOp(d0, xOp, "val", valtbl, tag0M, ci64M, defM, fit61M, subst);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, nth(1n, cr), nth(2n, cr), cb1M, notB1M, nth(3n, cr), nth(0n, cr), ext1, tmpId, xaAirOptLSrAcc(insts, i, ins, acc, chg, true), true);
  } else if (al_truthy(xaAirOptLOpTag0P(a0, tag0M))) {
    const hasT0 = xaAirOptTagsHasP(attrs, "tag0");
    const nattrs = (al_truthy(hasT0) ? attrs : xaAirOptAttrsSet(attrs, "tag0", true));
    const nins = (al_truthy(hasT0) ? ins : xaAirMkInst(dsts, op, args, facts, isrc, nattrs));
    const ndef = mapPut(defM, d0, [sym("fix-word"), a0, true]);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, ndef, subst, ext1, tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, (al_truthy(subChg) ? subChg : al_bool((!al_truthy(hasT0))))), (al_truthy(nchgKeep) ? nchgKeep : al_bool((!al_truthy(hasT0)))));
  } else {
    const ndef = mapPut(defM, d0, [sym("fix-word"), a0, xaAirOptKdAttrTrueP(attrs, "tag0")]);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, ndef, subst, ext1, tmpId, accKeep, nchgKeep);
  }
}

/** Forwards a tracked f64 box store to a matching load when available. */
// local
function xaAirOptLSrF64Load(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext1: unknown, tmpId: unknown, acc: unknown, chg: unknown, accKeep: unknown, nchgKeep: unknown, d0: unknown, args: unknown, ins: unknown, fit61M: unknown, fstore1: unknown): unknown {
  const fwd = xaAirOptLMatchF64Load(args, valtbl, defM, fstore1);
  if ((fwd === null)) {
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, accKeep, nchgKeep);
  } else {
    const cr = xaAirOptLCopyToOp(d0, fwd, "f64", valtbl, tag0M, ci64M, defM, fit61M, subst);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, nth(1n, cr), nth(2n, cr), cb1M, notB1M, nth(3n, cr), nth(0n, cr), ext1, tmpId, xaAirOptLSrAcc(insts, i, ins, acc, chg, true), true);
  }
}

/** Folds or lowers unsigned division and remainder by supported positive constants. */
// local
function xaAirOptLSrUnsignedDivrem(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext1: unknown, tmpId: unknown, acc: unknown, chg: unknown, accKeep: unknown, nchgKeep: unknown, d0: unknown, dsts: unknown, opstr: unknown, args: unknown, facts: unknown, isrc: unknown, attrs: unknown, fit61M: unknown, allocM: unknown, fstore1: unknown): unknown {
  const a0 = nth(0n, args);
  const a1 = nth(1n, args);
  const ca = xaAirOptLOpConstI64(a0, ci64M);
  const cb = xaAirOptLOpConstI64(a1, ci64M);
  const d = ((cb === null) ? null : tail(cb));
  const dOk = (
    al_bool((!(d === null))) &&
    (
      numberp(d) &&
      (al_bool((!f64p(d))) && (al_bool((d > 0n)) && al_bool((d < 18446744073709551616n))))
    )
  );
  const isRem = al_equal(opstr, "l.urem");
  if (al_equal(opstr, "l.umulh")) {
    return xaWordLSrUmulhStep(
      insts,
      i,
      n,
      valtbl,
      blocks,
      tag0M,
      ci64M,
      cb1M,
      notB1M,
      defM,
      subst,
      ext1,
      tmpId,
      acc,
      chg,
      accKeep,
      nchgKeep,
      d0,
      dsts,
      a0,
      a1,
      ca,
      cb,
      facts,
      isrc,
      attrs,
      fit61M,
      allocM,
      fstore1
    );
  } else if ((!al_truthy(dOk))) {
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, accKeep, nchgKeep);
  } else if (((!(ca === null)) &&
    numberp(tail(ca)) &&
    (!f64p(tail(ca))) &&
    (xaAirOptU64Wrap(tail(ca)) >= 0n) &&
    (xaAirOptU64Wrap(tail(ca)) < 18446744073709551616n))) {
    const ua = xaAirOptU64Wrap(tail(ca));
    const urv = (al_truthy(isRem) ? al_mod(ua, d) : al_div(ua, d));
    const rv = xaAirOptI64Wrap(urv);
    const nins = xaAirMkInst(dsts, "l.add", [[sym("imm-i"), rv], [sym("imm-i"), 0n]], facts, isrc, attrs);
    const nsubst = mapPut(subst, d0, [sym("imm-i"), rv]);
    const nci64 = mapPut(ci64M, d0, rv);
    const ntag0 = ((al_mod(rv, 8n) === 0n) ? mapPut(tag0M, d0, true) : tag0M);
    const nfit = (al_truthy(xaAirLFixnumFits(rv)) ? mapPut(fit61M, d0, true) : fit61M);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, ntag0, nci64, cb1M, notB1M, defM, nsubst, [nfit, allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
  } else if ((d === 1n)) {
    if (al_truthy(isRem)) {
      const nins = xaAirMkInst(dsts, "l.add", [[sym("imm-i"), 0n], [sym("imm-i"), 0n]], facts, isrc, attrs);
      const nsubst = mapPut(subst, d0, [sym("imm-i"), 0n]);
      const nci64 = mapPut(ci64M, d0, 0n);
      const ntag0 = mapPut(tag0M, d0, true);
      const nfit = mapPut(fit61M, d0, true);
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, ntag0, nci64, cb1M, notB1M, defM, nsubst, [nfit, allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
    } else {
      const nins = xaAirMkInst(dsts, "l.add", [a0, [sym("imm-i"), 0n]], facts, isrc, attrs);
      const cr = xaAirOptLCopyToOp(d0, a0, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst);
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, nth(1n, cr), nth(2n, cr), cb1M, notB1M, nth(3n, cr), nth(0n, cr), [nth(4n, cr), allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
    }
  } else {
    const acc0 = (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null));
    const sr = xaAirOptLEmitUdivremSr(isRem, dsts, a0, d, facts, isrc, attrs, valtbl, tmpId, acc0);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tail(sr), head(sr), true);
  }
}

/** Folds or lowers signed division and remainder by supported positive constants. */
// local
function xaAirOptLSrSignedDivrem(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext1: unknown, tmpId: unknown, acc: unknown, chg: unknown, accKeep: unknown, nchgKeep: unknown, d0: unknown, dsts: unknown, opstr: unknown, args: unknown, facts: unknown, isrc: unknown, attrs: unknown, fit61M: unknown, allocM: unknown, fstore1: unknown): unknown {
  const a0 = nth(0n, args);
  const a1 = nth(1n, args);
  const ca = xaAirOptLOpConstI64(a0, ci64M);
  const cb = xaAirOptLOpConstI64(a1, ci64M);
  const d = ((cb === null) ? null : xaAirOptI64Wrap(tail(cb)));
  const dOk = (
    al_bool((!(d === null))) &&
    (
      numberp(d) &&
      (al_bool((!f64p(d))) && (al_bool((d > 0n)) && al_bool((d < 9223372036854775808n))))
    )
  );
  const isRem = al_equal(opstr, "l.srem");
  if ((!al_truthy(dOk))) {
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, accKeep, nchgKeep);
  } else if (((!(ca === null)) && numberp(tail(ca)) && (!f64p(tail(ca))))) {
    const sa = xaAirOptI64Wrap(tail(ca));
    const rv = (al_truthy(isRem) ? xaAirOptTruncSrem(sa, d) : xaAirOptTruncSdiv(sa, d));
    const nins = xaAirMkInst(dsts, "l.add", [[sym("imm-i"), rv], [sym("imm-i"), 0n]], facts, isrc, attrs);
    const nsubst = mapPut(subst, d0, [sym("imm-i"), rv]);
    const nci64 = mapPut(ci64M, d0, rv);
    const ntag0 = ((al_mod(rv, 8n) === 0n) ? mapPut(tag0M, d0, true) : tag0M);
    const nfit = (al_truthy(xaAirLFixnumFits(rv)) ? mapPut(fit61M, d0, true) : fit61M);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, ntag0, nci64, cb1M, notB1M, defM, nsubst, [nfit, allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
  } else if ((d === 1n)) {
    if (al_truthy(isRem)) {
      const nins = xaAirMkInst(dsts, "l.add", [[sym("imm-i"), 0n], [sym("imm-i"), 0n]], facts, isrc, attrs);
      const nsubst = mapPut(subst, d0, [sym("imm-i"), 0n]);
      const nci64 = mapPut(ci64M, d0, 0n);
      const ntag0 = mapPut(tag0M, d0, true);
      const nfit = mapPut(fit61M, d0, true);
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, ntag0, nci64, cb1M, notB1M, defM, nsubst, [nfit, allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
    } else {
      const nins = xaAirMkInst(dsts, "l.add", [a0, [sym("imm-i"), 0n]], facts, isrc, attrs);
      const cr = xaAirOptLCopyToOp(d0, a0, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst);
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, nth(1n, cr), nth(2n, cr), cb1M, notB1M, nth(3n, cr), nth(0n, cr), [nth(4n, cr), allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
    }
  } else {
    const acc0 = (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null));
    const sr = xaAirOptLEmitSdivremSr(isRem, dsts, a0, d, facts, isrc, attrs, valtbl, tmpId, acc0);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tail(sr), head(sr), true);
  }
}

/** Tracks tag0, defining operations, and fit61 on binops left unchanged. */
// local
function xaAirOptLSrBinopFacts(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext1: unknown, tmpId: unknown, accKeep: unknown, nchgKeep: unknown, d0: unknown, opstr: unknown, fit61M: unknown, allocM: unknown, fstore1: unknown, a0: unknown, a1: unknown, ca: unknown, cb: unknown): unknown {
  const isT0 = (al_equal(opstr, "l.shl") ? al_or(
    (
      (!(cb === null))
        ? (al_truthy(xaAirLFixnumFits(tail(cb))) ? al_bool(((tail(cb) & 63n) >= 3n)) : null)
        : null
    ),
    () => xaAirOptLOpTag0P(a0, tag0M)
  ) : ((al_equal(opstr, "l.mul") || al_equal(opstr, "l.and")) ? al_or(
    xaAirOptLOpTag0P(a0, tag0M),
    () => al_or(
      xaAirOptLOpTag0P(a1, tag0M),
      () => (
        (al_bool((!(ca === null))) && al_bool((al_mod(tail(ca), 8n) === 0n))) ||
        (al_bool((!(cb === null))) && al_bool((al_mod(tail(cb), 8n) === 0n)))
      )
    )
  ) : ((al_equal(opstr, "l.add") ||
    al_equal(opstr, "l.sub") ||
    al_equal(opstr, "l.or") ||
    al_equal(opstr, "l.xor")) ? (al_truthy(xaAirOptLOpTag0P(a0, tag0M)) ? xaAirOptLOpTag0P(a1, tag0M) : null) : null)));
  const ntag0 = (al_truthy(isT0) ? mapPut(tag0M, d0, true) : tag0M);
  const ndef = ((al_equal(opstr, "l.shl") && (!(cb === null)) && al_truthy(xaAirLFixnumFits(tail(cb)))) ? (() => {
    const sh = (tail(cb) & 63n);
    if ((sh === 3n)) {
      return mapPut(mapPut(defM, d0, [sym("shl"), a0, sh]), "!s3!", true);
    } else {
      return mapPut(defM, d0, [sym("shl"), a0, sh]);
    }
  })() : ((al_equal(opstr, "l.and") && defM.has("!s3!")) ? (() => {
    const as3 = xaAirOptLMatchAndShl3(a0, a1, ca, cb, defM, valtbl);
    if ((as3 === null)) {
      return xaAirOptLSrRecordBitDef(defM, d0, opstr, a0, a1, ca, cb, valtbl);
    } else {
      return mapPut(defM, d0, as3);
    }
  })() : ((al_equal(opstr, "l.add") &&
    al_eq(xaAirVOpTag(a0), sym("var")) &&
    (!(cb === null)) &&
    numberp(tail(cb)) &&
    (!f64p(tail(cb))) &&
    al_equal(al_str(xaAirVOpType(a0, valtbl)), "i64")) ? mapPut(defM, d0, [sym("add-imm"), a0, tail(cb)]) : ((al_equal(opstr, "l.add") &&
    al_eq(xaAirVOpTag(a1), sym("var")) &&
    (!(ca === null)) &&
    numberp(tail(ca)) &&
    (!f64p(tail(ca))) &&
    al_equal(al_str(xaAirVOpType(a1, valtbl)), "i64")) ? mapPut(defM, d0, [sym("add-imm"), a1, tail(ca)]) : ((al_equal(opstr, "l.sub") &&
    al_eq(xaAirVOpTag(a0), sym("var")) &&
    (!(cb === null)) &&
    numberp(tail(cb)) &&
    (!f64p(tail(cb))) &&
    al_equal(al_str(xaAirVOpType(a0, valtbl)), "i64")) ? mapPut(defM, d0, [sym("add-imm"), a0, (0n - tail(cb))]) : xaAirOptLSrRecordBitDef(defM, d0, opstr, a0, a1, ca, cb, valtbl))))));
  const isF61 = (al_equal(opstr, "l.sar") ? al_or(
    (
      (!(cb === null))
        ? (al_truthy(xaAirLFixnumFits(tail(cb))) ? al_bool(((tail(cb) & 63n) >= 3n)) : null)
        : null
    ),
    () => xaAirOptLOpFit61P(a0, fit61M, valtbl)
  ) : (al_equal(opstr, "l.shr") ? (
    (!(cb === null))
      ? (al_truthy(xaAirLFixnumFits(tail(cb))) ? al_bool(((tail(cb) & 63n) >= 4n)) : null)
      : null
  ) : (al_equal(opstr, "l.and") ? (
    ((!(ca === null)) && (tail(ca) >= 0n) && (tail(ca) <= 1152921504606846975n))
      ? true
      : (
        ((!(cb === null)) && (tail(cb) >= 0n) && (tail(cb) <= 1152921504606846975n))
          ? true
          : (
            al_truthy(xaAirOptLOpFit61P(a0, fit61M, valtbl))
              ? xaAirOptLOpFit61P(a1, fit61M, valtbl)
              : null
          )
      )
  ) : ((al_equal(opstr, "l.or") || al_equal(opstr, "l.xor")) ? (
    al_truthy(xaAirOptLOpFit61P(a0, fit61M, valtbl))
      ? xaAirOptLOpFit61P(a1, fit61M, valtbl)
      : null
  ) : null))));
  const nfit = (al_truthy(isF61) ? mapPut(fit61M, d0, true) : fit61M);
  const next = (al_eq(nfit, fit61M) ? ext1 : [nfit, allocM, fstore1]);
  return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, ntag0, ci64M, cb1M, notB1M, ndef, subst, next, tmpId, accKeep, nchgKeep);
}

/** Applies tag and shift rewrites before falling back to binop fact tracking. */
// local
function xaAirOptLSrBinopBits(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext1: unknown, tmpId: unknown, acc: unknown, chg: unknown, accKeep: unknown, nchgKeep: unknown, d0: unknown, dsts: unknown, opstr: unknown, facts: unknown, isrc: unknown, attrs: unknown, ins: unknown, fit61M: unknown, allocM: unknown, fstore1: unknown, a0: unknown, a1: unknown, ca: unknown, cb: unknown): unknown {
  if ((al_equal(opstr, "l.and") &&
    (((!(cb === null)) && (tail(cb) === 7n) && (!(xaAirOptLMatchTagValbits(a0, defM) === null))) ||
      ((!(ca === null)) && (tail(ca) === 7n) && (!(xaAirOptLMatchTagValbits(a1, defM) === null)))))) {
    const tv = (
      ((!(cb === null)) && (tail(cb) === 7n))
        ? xaAirOptLMatchTagValbits(a0, defM)
        : xaAirOptLMatchTagValbits(a1, defM)
    );
    const rv = tail(tv);
    const nins = xaAirMkInst(dsts, "l.add", [[sym("imm-i"), rv], [sym("imm-i"), 0n]], facts, isrc, attrs);
    const nsubst = mapPut(subst, d0, [sym("imm-i"), rv]);
    const nci64 = mapPut(ci64M, d0, rv);
    const nfit = mapPut(fit61M, d0, true);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, nci64, cb1M, notB1M, defM, nsubst, [nfit, allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
  } else if ((al_equal(opstr, "l.and") &&
    (((!(cb === null)) &&
        (tail(cb) >= 0n) &&
        (tail(cb) <= 7n) &&
        al_truthy(xaAirOptLOpTag0P(a0, tag0M))) ||
      ((!(ca === null)) &&
        (tail(ca) >= 0n) &&
        (tail(ca) <= 7n) &&
        al_truthy(xaAirOptLOpTag0P(a1, tag0M)))))) {
    const nins = xaAirMkInst(dsts, "l.add", [[sym("imm-i"), 0n], [sym("imm-i"), 0n]], facts, isrc, attrs);
    const nsubst = mapPut(subst, d0, [sym("imm-i"), 0n]);
    const nci64 = mapPut(ci64M, d0, 0n);
    const ntag0 = mapPut(tag0M, d0, true);
    const nfit = mapPut(fit61M, d0, true);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, ntag0, nci64, cb1M, notB1M, defM, nsubst, [nfit, allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
  } else if ((al_equal(opstr, "l.sar") &&
    (!(cb === null)) &&
    (tail(cb) === 3n) &&
    al_eq(xaAirVOpTag(a0), sym("var")) &&
    al_truthy((() => {
      const da0 = (defM.get(xaAirVOpArg1(a0)) ?? null);
      return (
        (!(da0 === null))
          ? (
            al_eq(head(da0), sym("shl"))
              ? ((nth(2n, da0) === 3n) ? xaAirOptLOpFit61P(nth(1n, da0), fit61M, valtbl) : null)
              : null
          )
          : null
      );
    })()))) {
    const xOp = nth(1n, (defM.get(xaAirVOpArg1(a0)) ?? null));
    const cr = xaAirOptLCopyToOp(d0, xOp, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, nth(1n, cr), nth(2n, cr), cb1M, notB1M, nth(3n, cr), nth(0n, cr), [nth(4n, cr), allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, ins, acc, chg, true), true);
  } else if ((al_equal(opstr, "l.sar") &&
    (!(cb === null)) &&
    (tail(cb) === 3n) &&
    (!(xaAirOptLMatchSar3AddExt(a0, defM, valtbl, blocks) === null)))) {
    const mr = xaAirOptLMatchSar3AddExt(a0, defM, valtbl, blocks);
    const nins = xaAirMkInst(dsts, "l.add", [head(mr), [sym("imm-i"), tail(mr)]], facts, isrc, attrs);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, mapPut(defM, d0, [sym("add-imm"), head(mr), tail(mr)]), subst, [mapPut(fit61M, d0, true), allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
  } else if ((al_equal(opstr, "l.sar") &&
    (!(cb === null)) &&
    (tail(cb) >= 1n) &&
    (tail(cb) <= 63n) &&
    (attrs === null) &&
    al_eq(xaAirVOpTag(a0), sym("var")) &&
    al_truthy((() => {
      const da0 = (defM.get(xaAirVOpArg1(a0)) ?? null);
      return (
        pairp(da0)
          ? (
            al_eq(head(da0), sym("select-i64"))
              ? (
                al_truthy(xaAirOptLSarSelArmP(nth(2n, da0), d0, defM, valtbl))
                  ? xaAirOptLSarSelArmP(nth(3n, da0), d0, defM, valtbl)
                  : null
              )
              : null
          )
          : null
      );
    })()))) {
    const da0 = (defM.get(xaAirVOpArg1(a0)) ?? null);
    const k = tail(cb);
    const cOp = nth(1n, da0);
    const sa = nth(2n, da0);
    const sb = nth(3n, da0);
    const tr1 = xaAirOptFreshVar("_sr_ss_", tmpId, valtbl);
    const t1 = head(tr1);
    const tr2 = xaAirOptFreshVar("_sr_ss_", tail(tr1), valtbl);
    const t2 = head(tr2);
    const i1 = xaAirMkInst([[t1, "i64"]], "l.sar", [sa, [sym("imm-i"), k]], null, isrc, null);
    const i2 = xaAirMkInst([[t2, "i64"]], "l.sar", [sb, [sym("imm-i"), k]], null, isrc, null);
    const i3 = xaAirMkInst(dsts, "l.select", [cOp, [sym("var"), t1], [sym("var"), t2]], facts, isrc, null);
    const acc0 = (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null));
    const nacc = cons(i3, cons(i2, cons(i1, acc0)));
    const nfit = ((k >= 3n) ? mapPut(mapPut(mapPut(fit61M, t1, true), t2, true), d0, true) : fit61M);
    const ndef = mapPut(defM, d0, [sym("select-i64"), cOp, [sym("var"), t1], [sym("var"), t2]]);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, ndef, subst, [nfit, allocM, fstore1], tail(tr2), nacc, true);
  } else if ((!(xaAirOptR2MatchMulReassoc(opstr, a0, a1, ca, cb, defM, attrs) === null))) {
    return xaAirOptR2EmitMulReassoc(
      insts,
      i,
      n,
      valtbl,
      blocks,
      tag0M,
      ci64M,
      cb1M,
      notB1M,
      defM,
      subst,
      ext1,
      tmpId,
      acc,
      chg,
      d0,
      dsts,
      facts,
      isrc,
      attrs,
      ins,
      fit61M,
      allocM,
      fstore1,
      xaAirOptR2MatchMulReassoc(opstr, a0, a1, ca, cb, defM, attrs)
    );
  } else if ((al_equal(opstr, "l.mul") &&
    (((!(cb === null)) && (xaAirOptR2Pow2Exp64(tail(cb)) >= 1n)) ||
      ((!(ca === null)) && (xaAirOptR2Pow2Exp64(tail(ca)) >= 1n))))) {
    const rightP = (al_bool((!(cb === null))) && al_bool((xaAirOptR2Pow2Exp64(tail(cb)) >= 1n)));
    const xOp = (al_truthy(rightP) ? a0 : a1);
    const k = xaAirOptR2Pow2Exp64((al_truthy(rightP) ? tail(cb) : tail(ca)));
    const nins = xaAirMkInst(dsts, "l.shl", [xOp, [sym("imm-i"), k]], facts, isrc, attrs);
    const isT0 = ((k >= 3n) ? true : xaAirOptLOpTag0P(xOp, tag0M));
    const ntag0 = (al_truthy(isT0) ? mapPut(tag0M, d0, true) : tag0M);
    const ndef = (() => {
      const d1 = mapPut(defM, d0, [sym("shl"), xOp, k]);
      if ((k === 3n)) {
        return mapPut(d1, "!s3!", true);
      } else {
        return d1;
      }
    })();
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, ntag0, ci64M, cb1M, notB1M, ndef, subst, ext1, tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
  } else if ((!(xaAirOptLMatchMulK(opstr, a0, a1, ca, cb, defM, tag0M) === null))) {
    return xaAirOptLSrMulK(
      insts,
      i,
      n,
      valtbl,
      blocks,
      tag0M,
      ci64M,
      cb1M,
      notB1M,
      xaAirOptR2RecMulDef(defM, d0, opstr, a0, a1, ca, cb, valtbl),
      subst,
      ext1,
      tmpId,
      acc,
      chg,
      d0,
      dsts,
      facts,
      isrc,
      attrs,
      xaAirOptLMatchMulK(opstr, a0, a1, ca, cb, defM, tag0M)
    );
  } else if ((!(xaAirOptLMatchBitReassoc(opstr, a0, a1, ca, cb, defM, tag0M) === null))) {
    const br = xaAirOptLMatchBitReassoc(opstr, a0, a1, ca, cb, defM, tag0M);
    const bk = head(br);
    const bx = nth(1n, br);
    const bv = nth(2n, br);
    if (al_eq(bk, sym("const"))) {
      const nins = xaAirMkInst(dsts, "l.add", [[sym("imm-i"), bv], [sym("imm-i"), 0n]], facts, isrc, attrs);
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, ((al_mod(bv, 8n) === 0n) ? mapPut(tag0M, d0, true) : tag0M), mapPut(ci64M, d0, bv), cb1M, notB1M, defM, mapPut(subst, d0, [sym("imm-i"), bv]), [(al_truthy(xaAirLFixnumFits(bv)) ? mapPut(fit61M, d0, true) : fit61M), allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
    } else if (al_eq(bk, sym("copy"))) {
      const cr = xaAirOptLCopyToOp(d0, bx, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst);
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, nth(1n, cr), nth(2n, cr), cb1M, notB1M, nth(3n, cr), nth(0n, cr), [nth(4n, cr), allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, ins, acc, chg, true), true);
    } else {
      const nins = xaAirMkInst(dsts, opstr, [bx, [sym("imm-i"), bv]], facts, isrc, attrs);
      const ndef = xaAirOptLSrRecordBitDef(defM, d0, opstr, bx, [sym("imm-i"), bv], null, cons(true, bv), valtbl);
      const nt0 = (
        ((al_equal(opstr, "l.shl") && (bv >= 3n)) ||
          (al_equal(opstr, "l.and") && (al_mod(bv, 8n) === 0n)))
          ? mapPut(tag0M, d0, true)
          : tag0M
      );
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, nt0, ci64M, cb1M, notB1M, ndef, subst, ext1, tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
    }
  } else if ((!(xaAirOptLMatchCtzBit(opstr, a0, a1, defM, valtbl) === null))) {
    const cm = xaAirOptLMatchCtzBit(opstr, a0, a1, defM, valtbl);
    const wOp = tail(cm);
    const tr = xaAirOptFreshVar("_sr_bt_", tmpId, valtbl);
    const tv = head(tr);
    const i1 = xaAirMkInst(
      [[tv, "i64"]],
      (al_eq(head(cm), sym("set-low0")) ? "l.add" : "l.sub"),
      [wOp, [sym("imm-i"), 1n]],
      null,
      isrc,
      null
    );
    const i2 = xaAirMkInst(dsts, opstr, [wOp, [sym("var"), tv]], facts, isrc, attrs);
    const acc0 = (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null));
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tail(tr), cons(i2, cons(i1, acc0)), true);
  } else {
    return xaAirOptLSrBinopFacts(insts, i, n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, accKeep, nchgKeep, d0, opstr, fit61M, allocM, fstore1, a0, a1, ca, cb);
  }
}

/** Folds raw integer binops and applies algebraic identities and reassociation first. */
// local
function xaAirOptLSrBinop(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext1: unknown, tmpId: unknown, acc: unknown, chg: unknown, accKeep: unknown, nchgKeep: unknown, d0: unknown, dsts: unknown, opstr: unknown, args: unknown, facts: unknown, isrc: unknown, attrs: unknown, ins: unknown, fit61M: unknown, allocM: unknown, fstore1: unknown): unknown {
  const a0 = nth(0n, args);
  const a1 = nth(1n, args);
  const ca = (al_truthy(xaAirOptR2HoistedOpP(a0)) ? null : xaAirOptLOpConstI64X(a0, ci64M, valtbl, blocks));
  const cb = (al_truthy(xaAirOptR2HoistedOpP(a1)) ? null : xaAirOptLOpConstI64X(a1, ci64M, valtbl, blocks));
  const cfold = (
    ((!(ca === null)) && (!(cb === null)) && (!al_truthy(xaAirOptR2HoistedVarP(d0))))
      ? xaAirOptLEvalBin(opstr, tail(ca), tail(cb))
      : null
  );
  const addRe = (
    ((cfold === null) && (al_equal(opstr, "l.add") || al_equal(opstr, "l.sub")))
      ? xaAirOptLMatchAddImm(opstr, a0, a1, ca, cb, defM)
      : null
  );
  if ((!(cfold === null))) {
    const rv = tail(cfold);
    const nins = xaAirMkInst(dsts, "l.add", [[sym("imm-i"), rv], [sym("imm-i"), 0n]], facts, isrc, attrs);
    const nsubst = mapPut(subst, d0, [sym("imm-i"), rv]);
    const nci64 = mapPut(ci64M, d0, rv);
    const ntag0 = ((al_mod(rv, 8n) === 0n) ? mapPut(tag0M, d0, true) : tag0M);
    const nfit = (al_truthy(xaAirLFixnumFits(rv)) ? mapPut(fit61M, d0, true) : fit61M);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, ntag0, nci64, cb1M, notB1M, defM, nsubst, [nfit, allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
  } else if (((al_equal(opstr, "l.mul") &&
      (((!(ca === null)) && (tail(ca) === 0n)) || ((!(cb === null)) && (tail(cb) === 0n)))) ||
    (al_equal(opstr, "l.and") &&
      (((!(ca === null)) && (tail(ca) === 0n)) || ((!(cb === null)) && (tail(cb) === 0n)))) ||
    ((al_equal(opstr, "l.sub") || al_equal(opstr, "l.xor")) &&
      al_eq(xaAirVOpTag(a0), sym("var")) &&
      al_eq(xaAirVOpTag(a1), sym("var")) &&
      al_equal(xaAirVOpArg1(a0), xaAirVOpArg1(a1))))) {
    const nins = xaAirMkInst(dsts, "l.add", [[sym("imm-i"), 0n], [sym("imm-i"), 0n]], facts, isrc, attrs);
    const nsubst = mapPut(subst, d0, [sym("imm-i"), 0n]);
    const nci64 = mapPut(ci64M, d0, 0n);
    const ntag0 = mapPut(tag0M, d0, true);
    const nfit = mapPut(fit61M, d0, true);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, ntag0, nci64, cb1M, notB1M, defM, nsubst, [nfit, allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
  } else if ((((al_equal(opstr, "l.add") ||
        al_equal(opstr, "l.sub") ||
        al_equal(opstr, "l.or") ||
        al_equal(opstr, "l.xor")) &&
      (!(cb === null)) &&
      (tail(cb) === 0n)) ||
    ((al_equal(opstr, "l.shl") || al_equal(opstr, "l.sar") || al_equal(opstr, "l.shr")) &&
      (!(cb === null)) &&
      al_truthy(xaAirLFixnumFits(tail(cb))) &&
      ((tail(cb) & 63n) === 0n)) ||
    (al_equal(opstr, "l.mul") && (!(cb === null)) && (tail(cb) === 1n)) ||
    (al_equal(opstr, "l.and") && (!(cb === null)) && (tail(cb) === -1n)) ||
    ((al_equal(opstr, "l.and") || al_equal(opstr, "l.or")) &&
      al_eq(xaAirVOpTag(a0), sym("var")) &&
      al_eq(xaAirVOpTag(a1), sym("var")) &&
      al_equal(xaAirVOpArg1(a0), xaAirVOpArg1(a1))))) {
    const cr = xaAirOptLCopyToOp(d0, a0, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, nth(1n, cr), nth(2n, cr), cb1M, notB1M, nth(3n, cr), nth(0n, cr), [nth(4n, cr), allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, ins, acc, chg, true), true);
  } else if ((((al_equal(opstr, "l.add") || al_equal(opstr, "l.or") || al_equal(opstr, "l.xor")) &&
      (!(ca === null)) &&
      (tail(ca) === 0n)) ||
    (al_equal(opstr, "l.mul") && (!(ca === null)) && (tail(ca) === 1n)) ||
    (al_equal(opstr, "l.and") && (!(ca === null)) && (tail(ca) === -1n)))) {
    const cr = xaAirOptLCopyToOp(d0, a1, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, nth(1n, cr), nth(2n, cr), cb1M, notB1M, nth(3n, cr), nth(0n, cr), [nth(4n, cr), allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, ins, acc, chg, true), true);
  } else if ((!(addRe === null))) {
    const xOp = nth(0n, addRe);
    const comb = nth(1n, addRe);
    if ((comb === 0n)) {
      const cr = xaAirOptLCopyToOp(d0, xOp, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst);
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, nth(1n, cr), nth(2n, cr), cb1M, notB1M, nth(3n, cr), nth(0n, cr), [nth(4n, cr), allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, ins, acc, chg, true), true);
    } else {
      const useSub = (al_bool((comb < 0n)) && al_bool((comb >= -2147483647n)));
      const nins = (
        al_truthy(useSub)
          ? xaAirMkInst(dsts, "l.sub", [xOp, [sym("imm-i"), (0n - comb)]], facts, isrc, attrs)
          : xaAirMkInst(dsts, "l.add", [xOp, [sym("imm-i"), comb]], facts, isrc, attrs)
      );
      const isT0 = (al_truthy(xaAirOptLOpTag0P(xOp, tag0M)) ? al_bool((al_mod(comb, 8n) === 0n)) : null);
      const ntag0 = (al_truthy(isT0) ? mapPut(tag0M, d0, true) : tag0M);
      const ndef = mapPut(defM, d0, [sym("add-imm"), xOp, comb]);
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, ntag0, ci64M, cb1M, notB1M, ndef, subst, ext1, tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
    }
  } else {
    return xaAirOptLSrBinopBits(insts, i, n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, ext1, tmpId, acc, chg, accKeep, nchgKeep, d0, dsts, opstr, facts, isrc, attrs, ins, fit61M, allocM, fstore1, a0, a1, ca, cb);
  }
}

/** Folds integer comparisons and tracks direct or negated b1 equivalents. */
// local
function xaAirOptLSrCompare(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext1: unknown, tmpId: unknown, acc: unknown, chg: unknown, accKeep: unknown, nchgKeep: unknown, d0: unknown, dsts: unknown, opstr: unknown, args: unknown, isrc: unknown, attrs: unknown, ins: unknown, fit61M: unknown): unknown {
  const a0 = nth(0n, args);
  const a1 = nth(1n, args);
  const ca = xaAirOptLOpConstI64(a0, ci64M);
  const cb = xaAirOptLOpConstI64(a1, ci64M);
  const res = ((al_eq(xaAirVOpTag(a0), sym("var")) &&
    al_eq(xaAirVOpTag(a1), sym("var")) &&
    al_equal(xaAirVOpArg1(a0), xaAirVOpArg1(a1))) ? xaAirOptLSameCmpTruth(opstr) : (((!(ca === null)) &&
    (!(cb === null)) &&
    al_truthy(xaAirLFixnumFits(tail(ca))) &&
    al_truthy(xaAirLFixnumFits(tail(cb)))) ? xaAirOptLEvalCmp(opstr, tail(ca), tail(cb)) : null));
  if ((!(res === null))) {
    const truth = tail(res);
    const nins = xaAirOptLB1FoldInst(dsts, isrc, attrs, truth);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, mapPut(cb1M, d0, (al_truthy(truth) ? sym("true") : sym("false"))), notB1M, defM, subst, ext1, tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
  } else {
    const zb = xaAirOptLMatchZextB1(opstr, a0, a1, ca, cb, defM);
    const eq7v = ((zb === null) ? xaAirOptMatchEq7Var(opstr, args) : null);
    const vb = ((eq7v === null) ? null : (defM.get(eq7v) ?? null));
    const selOp = (
      ((!(vb === null)) &&
        al_eq(head(vb), sym("val-bits")) &&
        al_eq(xaAirVOpTag(nth(1n, vb)), sym("var")))
        ? (defM.get(xaAirVOpArg1(nth(1n, vb))) ?? null)
        : null
    );
    const shl3R = (
      ((zb === null) && (selOp === null) && (al_len(opstr) === 4n) && defM.has("!s3!"))
        ? xaAirOptLSrCmpShl3(opstr, a0, a1, ca, cb, attrs, defM, fit61M, valtbl, blocks)
        : null
    );
    const defM1 = (pairp(shl3R) ? head(shl3R) : defM);
    const shl3 = (pairp(shl3R) ? tail(shl3R) : null);
    const as3 = (
      ((zb === null) && (selOp === null) && (shl3 === null) && defM.has("!s3!"))
        ? xaAirOptLMatchCmpAndShl3(opstr, a0, a1, ca, cb, defM)
        : null
    );
    if ((pairp(zb) && al_truthy(tail(zb)))) {
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, mapPut(subst, d0, head(zb)), ext1, tmpId, xaAirOptLSrAcc(insts, i, ins, acc, chg, true), true);
    } else if (pairp(zb)) {
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, mapPut(notB1M, d0, head(zb)), defM, subst, ext1, tmpId, accKeep, nchgKeep);
    } else if (((!(selOp === null)) &&
      (al_eq(head(selOp), sym("const-nil")) ||
        al_eq(head(selOp), sym("const-non-nil")) ||
        al_eq(head(selOp), sym("const-fix"))))) {
      const isNilVal = al_eq(head(selOp), sym("const-nil"));
      const truth = al_eq(al_equal(opstr, "l.eq"), isNilVal);
      const nins = xaAirOptLB1FoldInst(dsts, isrc, attrs, truth);
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, mapPut(cb1M, d0, (al_truthy(truth) ? sym("true") : sym("false"))), notB1M, defM, subst, ext1, tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
    } else if (((!(selOp === null)) &&
      al_eq(head(selOp), sym("select-bool")) &&
      al_eq(xaAirVOpTag(nth(1n, selOp)), sym("var")))) {
      const flagOp = nth(1n, selOp);
      const tIsNil = nth(2n, selOp);
      const isEq = al_equal(opstr, "l.eq");
      if (al_eq(isEq, tIsNil)) {
        const cr = xaAirOptLCopyToOp(d0, flagOp, "b1", valtbl, tag0M, ci64M, defM, fit61M, subst);
        return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, nth(1n, cr), nth(2n, cr), cb1M, notB1M, nth(3n, cr), nth(0n, cr), ext1, tmpId, xaAirOptLSrAcc(insts, i, ins, acc, chg, true), true);
      } else {
        return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, mapPut(notB1M, d0, flagOp), defM, subst, ext1, tmpId, accKeep, nchgKeep);
      }
    } else if ((pairp(shl3) && al_eq(head(shl3), sym("const")))) {
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, mapPut(cb1M, d0, (al_truthy(tail(shl3)) ? sym("true") : sym("false"))), notB1M, defM1, subst, ext1, tmpId, xaAirOptLSrAcc(insts, i, xaAirOptLB1FoldInst(dsts, isrc, null, tail(shl3)), acc, chg, true), true);
    } else if ((pairp(shl3) && al_eq(head(shl3), sym("cmp")))) {
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM1, subst, ext1, tmpId, xaAirOptLSrAcc(insts, i, xaAirMkInst(dsts, nth(1n, shl3), [nth(2n, shl3), nth(3n, shl3)], null, isrc, null), acc, chg, true), true);
    } else if (pairp(as3)) {
      const tr = xaAirOptFreshVar("_sr_as_", tmpId, valtbl);
      const tv = head(tr);
      const i1 = xaAirMkInst([[tv, "i64"]], "l.and", [nth(0n, as3), [sym("imm-i"), nth(1n, as3)]], null, isrc, null);
      const i2 = xaAirMkInst(dsts, opstr, [[sym("var"), tv], [sym("imm-i"), 0n]], null, isrc, null);
      const acc1 = xaAirOptLSrAcc(insts, i, i1, acc, chg, true);
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM1, subst, ext1, tail(tr), cons(i2, acc1), true);
    } else {
      return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM1, subst, ext1, tmpId, accKeep, nchgKeep);
    }
  }
}

/** Eliminates constant selects or records boolean and fit61 facts about their arms. */
// local
function xaAirOptLSrSelect(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext1: unknown, tmpId: unknown, acc: unknown, chg: unknown, accKeep: unknown, nchgKeep: unknown, d0: unknown, dsts: unknown, args: unknown, ins: unknown, fit61M: unknown, allocM: unknown, fstore1: unknown): unknown {
  const cOp = nth(0n, args);
  const cv = (al_eq(xaAirVOpTag(cOp), sym("var")) ? (cb1M.get(xaAirVOpArg1(cOp)) ?? null) : null);
  if ((!(cv === null))) {
    const arm = (al_eq(cv, sym("true")) ? nth(1n, args) : nth(2n, args));
    const cr = xaAirOptLCopyToOp(d0, arm, al_str(xaAirVDstType(head(dsts))), valtbl, tag0M, ci64M, defM, fit61M, subst);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, nth(1n, cr), nth(2n, cr), cb1M, notB1M, nth(3n, cr), nth(0n, cr), [nth(4n, cr), allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, ins, acc, chg, true), true);
  } else {
    const dty = al_str(xaAirVDstType(head(dsts)));
    const tk = xaAirOptValKind(nth(1n, args), defM);
    const fk = xaAirOptValKind(nth(2n, args), defM);
    const ndef = (((!(tk === null)) && (!(fk === null)) && (!(al_eq(tk, fk)))) ? mapPut(defM, d0, [sym("select-bool"), cOp, al_eq(tk, sym("k-nil"))]) : (al_equal(dty, "i64") ? mapPut(defM, d0, [sym("select-i64"), cOp, nth(1n, args), nth(2n, args)]) : (al_equal(dty, "val") ? mapPut(defM, d0, [sym("select-val"), cOp, nth(1n, args), nth(2n, args)]) : defM)));
    const nfit = (
      (al_equal(dty, "i64") &&
        al_truthy(xaAirOptLOpFit61P(nth(1n, args), fit61M, valtbl)) &&
        al_truthy(xaAirOptLOpFit61P(nth(2n, args), fit61M, valtbl)))
        ? mapPut(fit61M, d0, true)
        : fit61M
    );
    const next = (al_eq(nfit, fit61M) ? ext1 : [nfit, allocM, fstore1]);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, ndef, subst, next, tmpId, accKeep, nchgKeep);
  }
}

/** Folds zero-extended b1 constants and tracks the width of narrow extensions. */
// local
function xaAirOptLSrZext(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext1: unknown, tmpId: unknown, acc: unknown, chg: unknown, accKeep: unknown, nchgKeep: unknown, d0: unknown, dsts: unknown, args: unknown, facts: unknown, isrc: unknown, attrs: unknown, fit61M: unknown, allocM: unknown, fstore1: unknown): unknown {
  const sOp = (al_eq(xaAirVOpTag(head(args)), sym("imm-type")) ? nth(1n, args) : head(args));
  const cv = (
    ((!(sOp === null)) && al_eq(xaAirVOpTag(sOp), sym("var")))
      ? (cb1M.get(xaAirVOpArg1(sOp)) ?? null)
      : null
  );
  if ((cv === null)) {
    const sty = ((sOp === null) ? null : al_str(xaAirVOpType(sOp, valtbl)));
    const isSmall = (al_equal(sty, "b1") || (al_equal(sty, "i8") || (al_equal(sty, "i16") || al_equal(sty, "i32"))));
    const nfit = (al_truthy(isSmall) ? mapPut(fit61M, d0, true) : fit61M);
    const ndef = (
      (al_equal(sty, "b1") && al_eq(xaAirVOpTag(sOp), sym("var")))
        ? mapPut(defM, d0, [sym("zext-b1"), sOp])
        : defM
    );
    const next = (al_eq(nfit, fit61M) ? ext1 : [nfit, allocM, fstore1]);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, ndef, subst, next, tmpId, accKeep, nchgKeep);
  } else {
    const rv = (al_eq(cv, sym("true")) ? 1n : 0n);
    const nins = xaAirMkInst(dsts, "l.add", [[sym("imm-i"), rv], [sym("imm-i"), 0n]], facts, isrc, attrs);
    const nsubst = mapPut(subst, d0, [sym("imm-i"), rv]);
    const nci64 = mapPut(ci64M, d0, rv);
    const nfit = mapPut(fit61M, d0, true);
    return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, nci64, cb1M, notB1M, defM, nsubst, [nfit, allocM, fstore1], tmpId, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true);
  }
}

/** Marks narrow sign extensions as fitting within a signed fixnum. */
// local
function xaAirOptLSrSext(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext1: unknown, tmpId: unknown, accKeep: unknown, nchgKeep: unknown, d0: unknown, args: unknown, fit61M: unknown, allocM: unknown, fstore1: unknown): unknown {
  const sOp = (al_eq(xaAirVOpTag(head(args)), sym("imm-type")) ? nth(1n, args) : head(args));
  const sty = ((sOp === null) ? null : al_str(xaAirVOpType(sOp, valtbl)));
  const isSmall = (al_equal(sty, "i8") || (al_equal(sty, "i16") || al_equal(sty, "i32")));
  const nfit = (al_truthy(isSmall) ? mapPut(fit61M, d0, true) : fit61M);
  const next = (al_eq(nfit, fit61M) ? ext1 : [nfit, allocM, fstore1]);
  return xaAirOptLSrInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, next, tmpId, accKeep, nchgKeep);
}

/** Inverts br targets when branching on a tracked negated b1, then folds constant branches into jumps. */
export function xaAirOptLSrTerm(term: unknown, notB1M: unknown, cb1M: unknown): unknown {
  const t1 = (
    ((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "br") && (al_len(notB1M) > 0n))
      ? (() => {
        const args = xaAirTermArgs(term);
        const cOp = nth(0n, args);
        if (al_eq(xaAirVOpTag(cOp), sym("var"))) {
          const origC = (notB1M.get(xaAirVOpArg1(cOp)) ?? null);
          if ((origC === null)) {
            return term;
          } else {
            return xaAirMkTerm("br", [origC, nth(2n, args), nth(1n, args)], xaAirTermSrc(term), xaAirTermAttrs(term));
          }
        } else {
          return term;
        }
      })()
      : term
  );
  return xaAirOptCfoldTerm(t1, cb1M);
}

/** Drives AIR-L strength reduction across blocks in RPO order while keeping alloc/fstore tracking block-local. */
export function xaAirOptLSrRpoLoop(rpo: unknown, blocks: unknown, valtbl: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, fit61M: unknown, subst: unknown, tmpId: unknown, blksM: unknown, cfgChg: unknown, hasHcase: unknown): unknown {
  if ((rpo === null)) {
    return [subst, blksM, cfgChg, hasHcase];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const bname = xaAirBlkName(blk);
    const bparams = xaAirBlkParams(blk);
    const insts = xaAirBlkInsts(blk);
    const origTerm = xaAirBlkTerm(blk);
    const battrs = xaAirBlkAttrs(blk);
    const ir = xaAirOptLSrInsts(insts, 0n, al_len(insts), valtbl, blocks, tag0M, ci64M, cb1M, notB1M, defM, subst, [fit61M, null, null], tmpId, null, null);
    const ir1 = tail(ir);
    const nt0 = head(ir1);
    const ir2 = tail(ir1);
    const nci = head(ir2);
    const ir3 = tail(ir2);
    const ncb1 = head(ir3);
    const ir4 = tail(ir3);
    const nnotb1 = head(ir4);
    const ir5 = tail(ir4);
    const ndef = head(ir5);
    const ir6 = tail(ir5);
    const nsubst = head(ir6);
    const ir7 = tail(ir6);
    const nfit = head(ir7);
    const ir8 = tail(ir7);
    const ntmp = head(ir8);
    const ir9 = tail(ir8);
    const ichg = head(ir9);
    const nhcase = (al_truthy(hasHcase) ? hasHcase : head(tail(ir9)));
    const term0 = ((al_len(nsubst) === 0n) ? origTerm : xaAirOptSubstTerm(origTerm, nsubst));
    const nterm = xaAirOptLSrTerm(term0, nnotb1, ncb1);
    const tchg = al_bool((!(al_eq(nterm, term0))));
    const bchg = (al_truthy(ichg) ? ichg : al_bool((!(al_eq(nterm, origTerm)))));
    const nblksM = (
      al_truthy(bchg)
        ? mapPut(blksM, b, xaAirMkBlk(b, bname, bparams, nth(0n, ir), nterm, battrs))
        : blksM
    );
    return xaAirOptLSrRpoLoop(tail(rpo), blocks, valtbl, nt0, nci, ncb1, nnotb1, ndef, nfit, nsubst, ntmp, nblksM, (al_truthy(cfgChg) ? cfgChg : tchg), nhcase);
  }
}

/**
 * Runs AIR-L strength reduction with a precomputed has-hnd flag so RPO avoids re-scanning handler attrs.
 * Returns (blocks changed rpo-pair has-hcase).
 */
export function xaAirOptLSrWithRpoOpt(blocks: unknown, valtbl: unknown, blkidx: unknown, hasHnd: unknown): unknown {
  const nb = al_len(blocks);
  if ((nb <= 0n)) {
    return [blocks, null, null, null];
  } else {
    const rpoPair = (
      (nb === 1n)
        ? cons([0n], mapPut(new Map(), 0n, 0n))
        : xaAirOptBlksRpoOpt(blocks, blkidx, hasHnd)
    );
    const rpo = head(rpoPair);
    const rr = xaAirOptLSrRpoLoop(rpo, blocks, valtbl, new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), 0n, new Map(), null, null);
    const subst = nth(0n, rr);
    const blksM = nth(1n, rr);
    const cfgChg = nth(2n, rr);
    const hasHcase = nth(3n, rr);
    if (((al_len(blksM) === 0n) && (al_len(subst) === 0n))) {
      return [blocks, null, rpoPair, hasHcase];
    } else {
      const blks0 = ((al_len(blksM) === 0n) ? blocks : xaAirOptHMergeBlks(blocks, 0n, nb, blksM, null));
      const allVis = al_bool((xaAirOptRnCount(tail(rpoPair)) === nb));
      const blks1 = (
        ((al_len(subst) === 0n) || al_truthy(allVis))
          ? blks0
          : xaAirOptApplySubstBlks(blks0, 0n, al_len(blks0), subst, null)
      );
      return [blks1, true, (al_truthy(cfgChg) ? null : rpoPair), hasHcase];
    }
  }
}

/** Runs AIR-L strength reduction over a block vector, merges edited blocks, and applies deferred substitutions. */
export function xaAirOptLSrWithRpo(blocks: unknown, valtbl: unknown, blkidx: unknown): unknown {
  const nb = al_len(blocks);
  return xaAirOptLSrWithRpoOpt(blocks, valtbl, blkidx, ((nb <= 1n) ? null : xaAirOptHasHandlerP(blocks, 0n, nb)));
}

/** Runs AIR-L strength reduction and algebraic simplification over raw block arrays, returning `(blocks . changed-p)`. */
export function xaAirOptLSrCore(blocks: unknown, valtbl: unknown, blkidx: unknown): unknown {
  const sr = xaAirOptLSrWithRpo(blocks, valtbl, blkidx);
  return cons(nth(0n, sr), nth(1n, sr));
}

/** Standalone AIR-L strength-reduction and algebraic-simplification pass on a function. */
export function xaAirOptLSr(fn: unknown): unknown {
  const sr = xaAirOptLSrCore(xaAirFnBlocks(fn), xaAirFnValtbl(fn), xaAirFnBlkidx(fn));
  if ((tail(sr) === null)) {
    return fn;
  } else {
    return xaAirOptRebuildFn(fn, head(sr));
  }
}

/** True when some entry block parameter of `ps` has type `"val"`. */
// local
function xaAirPwfPtwValParamP(ps: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_equal(al_str(xaAirVParamType(head(ps))), "val")) {
    return true;
  } else {
    return xaAirPwfPtwValParamP(tail(ps));
  }
}

/** Cheap AIR-H header screen matching `xa-air-ptw-analyze-fn` and `xa-air-ptw-forbid-attr-p` invariants. */
// local
function xaAirPwfPtwEligP(fn: unknown): unknown {
  const nm = xaAirFnName(fn);
  const nl = al_len(nm);
  const at = xaAirFnAttrs(fn);
  const bs = xaAirFnBlocks(fn);
  return (
    vecp(bs)
      ? (
        (al_len(bs) >= 1n)
          ? (
            al_truthy(xaAirVHasAttrP(at, "loop-opt"))
              ? (
                (!(al_truthy(xaAirVHasAttrP(at, "entry"))))
                  ? (
                    (!(al_truthy(xaAirVHasAttrP(at, "acr-preempt"))))
                      ? (
                        (!(al_truthy(xaAirVHasAttrP(at, "wproof-calls"))))
                          ? (
                            (!(al_truthy(xaAirVHasAttrP(at, "ffi-export"))))
                              ? (
                                (!al_truthy(xaAirPtwForbidAttrP(fn)))
                                  ? (
                                    (!((nl >= 5n) && al_truthy(stringEqAt(nm, al_wrap((nl - 5n)), "__pwf"))))
                                      ? xaAirPwfPtwValParamP(xaAirBlkParams(al_vec_ref(bs, 0n)))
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
      )
      : null
  );
}

/** Scan AIR-H instructions `i..n-1` for packed-vector FBIP writes and direct call or closure-capture targets. */
// local
function xaAirPwfPtwScanInsts(insts: unknown, i: unknown, n: unknown, fb: unknown, cs: unknown): unknown {
  if ((i >= n)) {
    return cons(fb, cs);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirPwfOp(ins);
    const args = xaAirInstArgs(ins);
    if (al_equal(op, "call.rt")) {
      const k = xaAirPwfRtKind(xaAirVCalleeName(args));
      return xaAirPwfPtwScanInsts(insts, al_wrap((i + 1n)), n, (al_truthy(fb) ? fb : (al_bool((!(k === null))) && al_bool((!(al_eq(k, sym("strbuf"))))))), cs);
    } else if ((al_truthy(xaAirVCallOpP(op)) || al_equal(op, "h.clo.new"))) {
      const cn = xaAirVCalleeName(args);
      return xaAirPwfPtwScanInsts(insts, al_wrap((i + 1n)), n, fb, (stringp(cn) ? cons(cn, cs) : cs));
    } else {
      return xaAirPwfPtwScanInsts(insts, al_wrap((i + 1n)), n, fb, cs);
    }
  }
}

/** Scan AIR-H blocks `b..nb-1` for packed-vector FBIP writes and direct/tailcall/closure targets. */
// local
function xaAirPwfPtwScanBlks(blks: unknown, b: unknown, nb: unknown, fb: unknown, cs: unknown): unknown {
  if ((b >= nb)) {
    return cons(fb, cs);
  } else {
    const blk = al_vec_ref(blks, b);
    const ins = xaAirBlkInsts(blk);
    const ir = xaAirPwfPtwScanInsts(ins, 0n, xaAirVNinsts(ins), fb, cs);
    const term = xaAirBlkTerm(blk);
    const cn = (
      ((!(term === null)) && al_truthy(xaAirVCallOpP(al_str(xaAirTermOp(term)))))
        ? xaAirVCalleeName(xaAirTermArgs(term))
        : null
    );
    return xaAirPwfPtwScanBlks(blks, al_wrap((b + 1n)), nb, head(ir), (stringp(cn) ? cons(cn, tail(ir)) : tail(ir)));
  }
}

/** Record `caller` in the reverse-call adjacency map `rev` for each callee in `cs`. */
// local
function xaAirPwfPtwAddRev(cs: unknown, caller: unknown, rev: unknown): unknown {
  if ((cs === null)) {
    return rev;
  } else {
    const c = head(cs);
    const old = (rev.get(c) ?? null);
    return xaAirPwfPtwAddRev(tail(cs), caller, mapPut(rev, c, cons(caller, ((old === null) ? null : old))));
  }
}

/** Single-pass AIR-H module scan: builds `(all-names rev-calls fbip-seeds)` in O(insts). */
// local
function xaAirPwfPtwScanAll(fns: unknown, allM: unknown, rev: unknown, seeds: unknown): unknown {
  if ((fns === null)) {
    return [allM, rev, seeds];
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const am = mapPut(allM, nm, true);
    if ((!al_truthy(xaAirPwfPtwEligP(fn)))) {
      return xaAirPwfPtwScanAll(tail(fns), am, rev, seeds);
    } else {
      const bs = xaAirFnBlocks(fn);
      const sr = xaAirPwfPtwScanBlks(bs, 0n, al_len(bs), null, null);
      return xaAirPwfPtwScanAll(tail(fns), am, xaAirPwfPtwAddRev(tail(sr), nm, rev), (al_truthy(head(sr)) ? cons(nm, seeds) : seeds));
    }
  }
}

/** Reverse-call BFS from packed-vector FBIP seeds, excluding names whose `<name>__pwf` collides with `all-m` or `flm0`. */
// local
function xaAirPwfPtwBfs(wl: unknown, rev: unknown, allM: unknown, flm0: unknown, sel: unknown): unknown {
  if ((wl === null)) {
    return sel;
  } else {
    const x = head(wl);
    const tw = (x + "__pwf");
    if ((sel.has(x) || allM.has(tw) || (!(xaSbGet(tw, flm0) === null)))) {
      return xaAirPwfPtwBfs(tail(wl), rev, allM, flm0, sel);
    } else {
      return xaAirPwfPtwBfs(xaRevPrepend((rev.get(x) ?? null), tail(wl)), rev, allM, flm0, mapPut(sel, x, true));
    }
  }
}

/** Partition `fns` into `(ptw-fns . rest-fns)` by membership in `sel`, preserving module order. */
// local
function xaAirPwfPtwPart(fns: unknown, sel: unknown, pacc: unknown, racc: unknown): unknown {
  if ((fns === null)) {
    return cons(reverse(pacc), reverse(racc));
  } else {
    const fn = head(fns);
    if (sel.has(xaAirFnName(fn))) {
      return xaAirPwfPtwPart(tail(fns), sel, cons(fn, pacc), racc);
    } else {
      return xaAirPwfPtwPart(tail(fns), sel, pacc, cons(fn, racc));
    }
  }
}

/** True when unique-param list `pu` names a packed-vector base type (or external `!any`). */
// local
function xaAirPwfPuPvecP(pu: unknown): unknown {
  if ((!pairp(pu))) {
    return null;
  } else {
    const x = head(pu);
    if ((stringp(x) &&
      (al_equal(x, "i64-vec") ||
        al_equal(x, "f64-vec") ||
        al_equal(x, "i32-vec") ||
        al_equal(x, "f32-vec") ||
        al_equal(x, "u8-vec") ||
        al_equal(x, "!any")))) {
      return true;
    } else {
      return xaAirPwfPuPvecP(tail(pu));
    }
  }
}

/** True when any function in `ks` declares a packed-vector `!`-parameter in `utbl`. */
// local
function xaAirPwfUtblKsP(ks: unknown, utbl: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else {
    const ent = xaSbGetVal(head(ks), utbl);
    if ((pairp(ent) && al_truthy(xaAirPwfPuPvecP(head(ent))))) {
      return true;
    } else {
      return xaAirPwfUtblKsP(tail(ks), utbl);
    }
  }
}

/** True when `utbl` declares at least one packed-vector `!`-parameter (fast-skips `!strbuf`/`!vec`/`!map`-only modules). */
export function xaAirPwfUtblPvecP(utbl: unknown): unknown {
  if ((!al_truthy(xaUqUtblNonemptyP(utbl)))) {
    return null;
  } else {
    return xaAirPwfUtblKsP((al_truthy(xaSbHasP(" ?saw_fnmeta", utbl)) ? xaSbGetVal(" ?uq_pfns", utbl) : mapKeys(utbl)), utbl);
  }
}

/** Map of newly emitted twin names in `fns` (names absent from `all-m`), plus `nm -> fn` lookup from `pre`. */
// local
function xaAirPwfPtwFnMap(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    return xaAirPwfPtwFnMap(tail(fns), mapPut(acc, xaAirFnName(head(fns)), head(fns)));
  }
}

/** Mark twin `nm` and every callee in `cs` that is also in `twm` as chained twins in `acc`. */
// local
function xaAirPwfPtwMarkCs(cs: unknown, nm: unknown, twm: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else {
    const c = head(cs);
    return xaAirPwfPtwMarkCs(tail(cs), nm, twm, (twm.has(c) ? mapPut(mapPut(acc, nm, true), c, true) : acc));
  }
}

/** Keep only twins participating in a multi-callee/recursive twin call edge (drops standalone single-fn self-loops). */
// local
function xaAirPwfPtwChained(fns: unknown, twm: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    if ((!twm.has(nm))) {
      return xaAirPwfPtwChained(tail(fns), twm, acc);
    } else {
      const bs = xaAirFnBlocks(fn);
      const sr = xaAirPwfPtwScanBlks(bs, 0n, al_len(bs), null, null);
      return xaAirPwfPtwChained(tail(fns), twm, xaAirPwfPtwMarkCs(tail(sr), nm, twm, acc));
    }
  }
}

/**
 * Keep wrapped originals for twins in `keep` (restoring unwrapped `prem` fns for dropped standalone twins) and tag
 * kept twins with `("ipa-owner" orig)` for exact backtraces and `-g` symbols. Returns `(marked-fns . new-twins)`.
 */
// local
function xaAirPwfPtwFilterMark(fns: unknown, allM: unknown, keep: unknown, prem: unknown, macc: unknown, tacc: unknown): unknown {
  if ((fns === null)) {
    return cons(reverse(macc), reverse(tacc));
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    if (allM.has(nm)) {
      return xaAirPwfPtwFilterMark(tail(fns), allM, keep, prem, cons((keep.has((nm + "__pwf")) ? fn : (prem.get(nm) ?? null)), macc), tacc);
    } else if ((!keep.has(nm))) {
      return xaAirPwfPtwFilterMark(tail(fns), allM, keep, prem, macc, tacc);
    } else {
      const at = xaAirFnAttrs(fn);
      const nl = al_len(nm);
      const fn1 = (
        ((xaAirVGetAttr(at, "ipa-owner") === null) &&
          (nl > 5n) &&
          al_truthy(stringEqAt(nm, al_wrap((nl - 5n)), "__pwf")))
          ? xaAirMkFn(
            nm,
            xaAirFnParams(fn),
            xaAirFnRets(fn),
            xaAirFnEffects(fn),
            xaAirFnCaps(fn),
            xaAirFnBlocks(fn),
            xaAirFnValtbl(fn),
            xaAirFnValord(fn),
            xaAirFnBlkidx(fn),
            cons(["ipa-owner", al_sub(nm, 0n, al_wrap((nl - 5n)))], at)
          )
          : fn
      );
      return xaAirPwfPtwFilterMark(tail(fns), allM, keep, prem, cons(fn1, macc), cons(fn1, tacc));
    }
  }
}

/** Set of newly emitted twin names in `fns` (names absent from `all-m`). */
// local
function xaAirPwfPtwTwinSet(fns: unknown, allM: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const nm = xaAirFnName(head(fns));
    return xaAirPwfPtwTwinSet(tail(fns), allM, (allM.has(nm) ? acc : mapPut(acc, nm, true)));
  }
}

/** Wrap pre-lowered AIR-L functions `lfns` with `'ptw-l` tags so fused M4b workers run only `xa-air-opt-l-fn-post`. */
export function xaAirPwfPtwTag(lfns: unknown, acc: unknown): unknown {
  if ((lfns === null)) {
    return reverse(acc);
  } else {
    return xaAirPwfPtwTag(tail(lfns), cons(cons(sym("ptw-l"), head(lfns)), acc));
  }
}

/** True for the `__xa_vec_lit` / `__xa_map_lit` heads that make a quoted pair a vector or map literal. */
export function xaQsMarkerP(hd: unknown): unknown {
  return (
    symbolp(hd)
      ? (
        (!(hd === null))
          ? (() => {
            const s = al_str(hd);
            return (al_equal(s, "__xa_vec_lit") || al_equal(s, "__xa_map_lit"));
          })()
          : null
      )
      : null
  );
}

/**
 * Route a module with pending W-proof proposals or `-O2` packed-vector `!` signatures through AIR-H lowering and
 * `xa-air-m4b-finish-hmod-par` so `xa-air-wproof-certify-fns-opt`, closed-world `mod-local` IPA, and `xa-air-pwf-ptw-par-prep` all run.
 */
export function xaAirM4bWproofRoute(cmod: unknown, topFn: unknown, prof: unknown, chk: unknown): unknown {
  const sr = xaAirLScanCmod(cmod, topFn, null);
  const sigs = (al_truthy(xaAirErrP(sr)) ? (() => { throw new Error(tail(sr)); })() : nth(0n, tail(sr)));
  const hd = xaAirM4bLowerDefsPar(nth(1n, tail(sr)), sigs, topFn, xaAirLCmodPureCloP(cmod, true));
  const hf0 = (
    (al_truthy(xaCmodO2P(cmod)) &&
      (!(al_truthy(xaAirM4bNoInlineP(cmod, prof)))) &&
      (!al_truthy(xaAirWproofModuleProposalsP(cmod))))
      ? xaAirOptHKnownCloLocal(head(hd))
      : head(hd)
  );
  const hf = xaAirLTagModLocals(hf0, cmod, topFn, null);
  return xaAirM4bFinishHmodPar(cmod, topFn, prof, hf, tail(hd), chk);
}

/** Record all `var` names appearing in operand list `ops` into `used-m`. */
// local
function xaAirDbpMarkOps(ops: unknown, usedM: unknown): unknown {
  if ((ops === null)) {
    return usedM;
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if (al_eq(tg, sym("var"))) {
      return xaAirDbpMarkOps(tail(ops), mapPut(usedM, xaAirVOpArg1(op), true));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirDbpMarkOps(xaAppendFast(nth(2n, op), tail(ops)), usedM);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirDbpMarkOps(cons(nth(2n, op), tail(ops)), usedM);
    } else {
      return xaAirDbpMarkOps(tail(ops), usedM);
    }
  }
}

/** Collect any block target referenced inside an instruction operand (e.g. `h.catch.enter`) into `inst-tgt-m`. */
// local
function xaAirDbpInstTgtsOps(ops: unknown, m: unknown): unknown {
  if ((ops === null)) {
    return m;
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if (al_eq(tg, sym("blk-ref"))) {
      return xaAirDbpInstTgtsOps(xaAppendFast(nth(2n, op), tail(ops)), mapPut(m, al_str(xaAirVOpArg1(op)), true));
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirDbpInstTgtsOps(cons(nth(2n, op), tail(ops)), m);
    } else {
      return xaAirDbpInstTgtsOps(tail(ops), m);
    }
  }
}

/** Scan all instructions of `blks` collecting instruction-referenced block names into `m`. */
// local
function xaAirDbpInstTgtsBlks(blks: unknown, b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blks, b));
    const m1 = xaAirDbpInstTgtsIs(insts, 0n, al_len(insts), m);
    return xaAirDbpInstTgtsBlks(blks, al_wrap((b + 1n)), nb, m1);
  }
}

/** Scan instructions `i..n-1` for instruction-level `blk-ref` targets. */
// local
function xaAirDbpInstTgtsIs(insts: unknown, i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaAirDbpInstTgtsIs(insts, al_wrap((i + 1n)), n, xaAirDbpInstTgtsOps(xaAirInstArgs(al_vec_ref(insts, i)), m));
  }
}

/** Mark every string/symbol name referenced inside relational `facts` (e.g. `len-of`, `len-lin`) as used. */
// local
function xaAirDbpMarkFacts(stk: unknown, usedM: unknown): unknown {
  if ((stk === null)) {
    return usedM;
  } else {
    const x = head(stk);
    const r = tail(stk);
    if (stringp(x)) {
      return xaAirDbpMarkFacts(r, mapPut(usedM, x, true));
    } else if ((symbolp(x) && (!(x === null)))) {
      return xaAirDbpMarkFacts(r, mapPut(usedM, al_str(x), true));
    } else if (pairp(x)) {
      return xaAirDbpMarkFacts(cons(head(x), cons(tail(x), r)), usedM);
    } else {
      return xaAirDbpMarkFacts(r, usedM);
    }
  }
}

/** Mark all var names in `insts` args and relational facts. */
// local
function xaAirDbpMarkInsts(insts: unknown, i: bigint, n: bigint, usedM: unknown): unknown {
  if ((i >= n)) {
    return usedM;
  } else {
    const ins = al_vec_ref(insts, i);
    const __th_1 = usedM;
    const __th_2 = xaAirDbpMarkOps(xaAirInstArgs(ins), __th_1);
    const __th_3 = xaAirDbpMarkFacts(xaAirInstFacts(ins), __th_2);
    return xaAirDbpMarkInsts(insts, al_wrap((i + 1n)), n, __th_3);
  }
}

/** Mark param facts of `ps` into `used-m`. */
// local
function xaAirDbpMarkPfacts(ps: unknown, usedM: unknown): unknown {
  if ((ps === null)) {
    return usedM;
  } else {
    return xaAirDbpMarkPfacts(tail(ps), xaAirDbpMarkFacts(xaAirVParamFacts(head(ps)), usedM));
  }
}

/** Record non-self-identity uses of `blk-ref` args: passing `(var pn)` to param `pn` of `tbi` is self-only. */
// local
function xaAirDbpMarkBref(targs: unknown, bps: unknown, usedM: unknown): unknown {
  if ((targs === null)) {
    return usedM;
  } else {
    const a = head(targs);
    const pn = (pairp(bps) ? xaAirVParamName(head(bps)) : null);
    const selfId = (
      al_bool((!(pn === null))) &&
      (al_eq(xaAirVOpTag(a), sym("var")) && al_equal(xaAirVOpArg1(a), pn))
    );
    return xaAirDbpMarkBref(tail(targs), (pairp(bps) ? tail(bps) : null), (al_truthy(selfId) ? usedM : xaAirDbpMarkOps([a], usedM)));
  }
}

/** Record non-self-identity var uses across terminator operands `ops`. */
// local
function xaAirDbpMarkTerm(ops: unknown, blkidx: unknown, blks: unknown, usedM: unknown): unknown {
  if ((ops === null)) {
    return usedM;
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if (al_eq(tg, sym("blk-ref"))) {
      const tbi = (blkidx.get(al_str(xaAirVOpArg1(op))) ?? null);
      const bps = ((tbi === null) ? null : xaAirBlkParams(al_vec_ref(blks, tbi)));
      return xaAirDbpMarkTerm(tail(ops), blkidx, blks, xaAirDbpMarkBref(nth(2n, op), bps, usedM));
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirDbpMarkTerm(cons(nth(2n, op), tail(ops)), blkidx, blks, usedM);
    } else {
      return xaAirDbpMarkTerm(tail(ops), blkidx, blks, xaAirDbpMarkOps([op], usedM));
    }
  }
}

/** Collect all variables with at least one real (non-self-identity) use across `blks` (including relational facts). */
// local
function xaAirDbpUsedBlks(blks: unknown, b: bigint, nb: bigint, blkidx: unknown, usedM: unknown): unknown {
  if ((b >= nb)) {
    return usedM;
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const u0 = xaAirDbpMarkPfacts(xaAirBlkParams(blk), usedM);
    const u1 = xaAirDbpMarkInsts(insts, 0n, al_len(insts), u0);
    const tm = xaAirBlkTerm(blk);
    const u2 = ((tm === null) ? u1 : xaAirDbpMarkTerm(xaAirTermArgs(tm), blkidx, blks, u1));
    return xaAirDbpUsedBlks(blks, al_wrap((b + 1n)), nb, blkidx, u2);
  }
}

/** Build map `bname -> keep-bool-list` for non-entry, non-handler, non-inst-targeted blocks with >= 1 dead self-only param. */
// local
function xaAirDbpPlan(blks: unknown, b: bigint, nb: bigint, usedM: unknown, instTgts: unknown, dropM: unknown): unknown {
  if ((b >= nb)) {
    return dropM;
  } else {
    const blk = al_vec_ref(blks, b);
    const bn = al_str(xaAirBlkName(blk));
    const bps = xaAirBlkParams(blk);
    if (((bps === null) || al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) || instTgts.has(bn))) {
      return xaAirDbpPlan(blks, al_wrap((b + 1n)), nb, usedM, instTgts, dropM);
    } else {
      const kr = xaAirDbpKeepList(bps, usedM, null, null);
      return xaAirDbpPlan(blks, al_wrap((b + 1n)), nb, usedM, instTgts, (al_truthy(tail(kr)) ? mapPut(dropM, bn, head(kr)) : dropM));
    }
  }
}

/** Build parallel keep-flags list for `ps` against `used-m`. */
// local
function xaAirDbpKeepList(ps: unknown, usedM: unknown, acc: unknown, anyDrop: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(acc), anyDrop);
  } else {
    const k = al_bool((!((usedM.get(xaAirVParamName(head(ps))) ?? null) === null)));
    return xaAirDbpKeepList(tail(ps), usedM, cons(k, acc), (al_truthy(anyDrop) ? anyDrop : al_bool((!al_truthy(k)))));
  }
}

/** Filter list `xs` by parallel boolean list `ks`. */
// local
function xaAirDbpFilter(xs: unknown, ks: unknown, acc: unknown): unknown {
  if (((xs === null) || (ks === null))) {
    return reverse(acc);
  } else {
    return xaAirDbpFilter(tail(xs), tail(ks), (al_truthy(head(ks)) ? cons(head(xs), acc) : acc));
  }
}

/** Rewrite one `blk-ref` operand according to `drop-m`, returning `(op1 . chg)`. */
// local
function xaAirDbpRwBref(op: unknown, dropM: unknown): unknown {
  const tbn = al_str(xaAirVOpArg1(op));
  const ks = (dropM.get(tbn) ?? null);
  if ((ks === null)) {
    return cons(op, null);
  } else {
    return cons([sym("blk-ref"), xaAirVOpArg1(op), xaAirDbpFilter(nth(2n, op), ks, null)], true);
  }
}

/** Rewrite `blk-ref`/`sw-arm` edge arg lists according to `drop-m`. */
// local
function xaAirDbpRwOps(ops: unknown, dropM: unknown, acc: unknown, chg: unknown): unknown {
  if ((ops === null)) {
    return cons(reverse(acc), chg);
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if (al_eq(tg, sym("blk-ref"))) {
      const rr = xaAirDbpRwBref(op, dropM);
      return xaAirDbpRwOps(tail(ops), dropM, cons(head(rr), acc), (al_truthy(chg) ? chg : tail(rr)));
    } else if (al_eq(tg, sym("sw-arm"))) {
      const rr = (
        al_eq(xaAirVOpTag(nth(2n, op)), sym("blk-ref"))
          ? xaAirDbpRwBref(nth(2n, op), dropM)
          : cons(nth(2n, op), null)
      );
      return xaAirDbpRwOps(tail(ops), dropM, cons((al_truthy(tail(rr)) ? [sym("sw-arm"), nth(1n, op), head(rr)] : op), acc), (al_truthy(chg) ? chg : tail(rr)));
    } else {
      return xaAirDbpRwOps(tail(ops), dropM, cons(op, acc), chg);
    }
  }
}

/** Drop unused self-only block parameters (like loop-invariant `c_lh0` copied by LICM) to free live registers. */
export function xaAirOptDropDeadBpFn(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  if ((nb <= 1n)) {
    return fn;
  } else {
    const blkidx = xaAirFnBlkidx(fn);
    const instTgts = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
    const usedM = xaAirDbpUsedBlks(blks, 0n, nb, blkidx, xaAirDbpMarkPfacts(xaAirFnParams(fn), new Map()));
    const dropM = xaAirDbpPlan(blks, 1n, nb, usedM, instTgts, new Map());
    if ((al_len(dropM) === 0n)) {
      return fn;
    } else {
      const nblks = xaAirDbpRwBlks(blks, 0n, nb, dropM, null);
      return xaAirOptRebuildFn(fn, nblks);
    }
  }
}

/** Rebuild all blocks applying `drop-m` to block params and terminator edges. */
// local
function xaAirDbpRwBlks(blks: unknown, b: bigint, nb: bigint, dropM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blks, b);
    const bn = al_str(xaAirBlkName(blk));
    const ks = (dropM.get(bn) ?? null);
    const nbp = ((ks === null) ? xaAirBlkParams(blk) : xaAirDbpFilter(xaAirBlkParams(blk), ks, null));
    const tm = xaAirBlkTerm(blk);
    const tr = ((tm === null) ? cons(null, null) : xaAirDbpRwOps(xaAirTermArgs(tm), dropM, null, null));
    const ntm = (
      al_truthy(tail(tr))
        ? xaAirMkTerm(xaAirTermOp(tm), head(tr), xaAirTermSrc(tm), xaAirTermAttrs(tm))
        : tm
    );
    return xaAirDbpRwBlks(blks, al_wrap((b + 1n)), nb, dropM, cons(
      (
        ((!(ks === null)) || al_truthy(tail(tr)))
          ? xaAirMkBlk(b, xaAirBlkName(blk), nbp, xaAirBlkInsts(blk), ntm, xaAirBlkAttrs(blk))
          : blk
      ),
      acc
    ));
  }
}

/** Collect incoming edges to target block `hname`: returns list of `(from-bid . arg-at-pos)`. */
export function xaAirUivInEdges(blks: unknown, b: bigint, nb: bigint, hname: unknown, pos: bigint, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    return xaAirUivInEdges(blks, al_wrap((b + 1n)), nb, hname, pos, xaAirUivInOps(targs, b, hname, pos, acc));
  }
}

/** Collect incoming edges to target block `hname` from terminator operands `ops`. */
// local
function xaAirUivInOps(ops: unknown, b: bigint, hname: unknown, pos: bigint, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(op)), hname))) {
      return xaAirUivInOps(tail(ops), b, hname, pos, cons(cons(b, nth(pos, nth(2n, op))), acc));
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirUivInOps(cons(nth(2n, op), tail(ops)), b, hname, pos, acc);
    } else {
      return xaAirUivInOps(tail(ops), b, hname, pos, acc);
    }
  }
}

/**
 * True when `vn` is defined inside `blks` with a single `l.val.bits` instruction of a `val (fix)` value,
 * or is a constant immediate multiple of 8 (proven fit61).
 */
// local
function xaAirUivFixBitsP(opnd: unknown, valtbl: unknown, blks: unknown): unknown {
  const tg = xaAirVOpTag(opnd);
  if (al_eq(tg, sym("imm-i"))) {
    const k = xaAirVOpArg1(opnd);
    return (
      numberp(k) &&
      (
        al_bool((!f64p(k))) &&
        (
          al_bool((al_mod(k, 8n) === 0n)) &&
          (al_bool((k >= -4611686018427387904n)) && al_bool((k <= 4611686018427387903n)))
        )
      )
    );
  } else if (al_eq(tg, sym("var"))) {
    const vn = xaAirVOpArg1(opnd);
    const site = xaAirOptLicmSite(vn, valtbl, blks);
    return (
      (!(site === null))
        ? (
          (!(nth(1n, site) === null))
            ? (() => {
              const ins = nth(1n, site);
              const args = xaAirInstArgs(ins);
              return (
                al_equal(al_str(xaAirInstOp(ins)), "l.val.bits")
                  ? (
                    pairp(args)
                      ? (
                        al_eq(xaAirVOpTag(head(args)), sym("var"))
                          ? xaAirVHasFactP(xaAirVValFacts(xaAirVOpArg1(head(args)), valtbl), "fix")
                          : null
                      )
                      : null
                  )
                  : null
              );
            })()
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/**
 * Scan all uses of `iv` and `iv-bits` across `blks` to verify strict unbox eligibility;
 * returns `(list (add-var . step-op) sub8-list cmps sars)` or nil.
 */
// local
function xaAirUivCheckUses(blks: unknown, nb: bigint, iv: unknown, ivBits: unknown, backVar: unknown, valtbl: unknown): unknown {
  return xaAirUivChkBlks(blks, 0n, nb, iv, ivBits, backVar, valtbl, null, null, null, null);
}

/** Walk blocks `b..nb-1` checking all instruction and terminator uses of `iv` and `iv-bits`. */
// local
function xaAirUivChkBlks(blks: unknown, b: bigint, nb: bigint, iv: unknown, ivBits: unknown, backVar: unknown, valtbl: unknown, stepOp: unknown, sub8M: unknown, cmps: unknown, sars: unknown): unknown {
  if ((b >= nb)) {
    if (((!(stepOp === null)) && (pairp(sub8M) || pairp(sars)))) {
      return [stepOp, sub8M, cmps, sars];
    } else {
      return null;
    }
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const ir = xaAirUivChkInsts(insts, 0n, al_len(insts), iv, ivBits, backVar, valtbl, blks, stepOp, sub8M, cmps, sars);
    if ((ir === null)) {
      return null;
    } else {
      const tm = xaAirBlkTerm(blk);
      const targs = ((tm === null) ? null : xaAirTermArgs(tm));
      if (al_truthy(xaAirUivOpsMentionP(targs, iv, ivBits))) {
        return null;
      } else {
        return xaAirUivChkBlks(blks, al_wrap((b + 1n)), nb, iv, ivBits, backVar, valtbl, nth(0n, ir), nth(1n, ir), nth(2n, ir), nth(3n, ir));
      }
    }
  }
}

/** True when operand list `ops` references variable `v1` or `v2` (recursing into `blk-ref`/`sw-arm`). */
// local
function xaAirUivOpsMentionP(ops: unknown, v1: unknown, v2: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("var")) &&
    (al_equal(xaAirVOpArg1(head(ops)), v1) || al_equal(xaAirVOpArg1(head(ops)), v2)))) {
    return true;
  } else if (al_eq(xaAirVOpTag(head(ops)), sym("blk-ref"))) {
    return xaAirUivOpsMentionP(xaAppendFast(nth(2n, head(ops)), tail(ops)), v1, v2);
  } else if (al_eq(xaAirVOpTag(head(ops)), sym("sw-arm"))) {
    return xaAirUivOpsMentionP(cons(nth(2n, head(ops)), tail(ops)), v1, v2);
  } else {
    return xaAirUivOpsMentionP(tail(ops), v1, v2);
  }
}

/** Classify every instruction use of `iv` and `iv-bits` in `insts[i..n)`, failing closed on any unknown use. */
// local
function xaAirUivChkInsts(insts: unknown, i: bigint, n: bigint, iv: unknown, ivBits: unknown, backVar: unknown, valtbl: unknown, blks: unknown, stepOp: unknown, sub8M: unknown, cmps: unknown, sars: unknown): unknown {
  if ((i >= n)) {
    return [stepOp, sub8M, cmps, sars];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const one = (pairp(dsts) && al_bool((tail(dsts) === null)));
    const d0 = (al_truthy(one) ? xaAirVDstName(head(dsts)) : null);
    const hasIv = xaAirUivOpsMentionP(args, iv, "__none__");
    const hasB = xaAirUivOpsMentionP(args, ivBits, "__none__");
    if (((!al_truthy(hasIv)) && (!al_truthy(hasB)))) {
      return xaAirUivChkInsts(insts, al_wrap((i + 1n)), n, iv, ivBits, backVar, valtbl, blks, stepOp, sub8M, cmps, sars);
    } else if ((al_truthy(hasIv) &&
      (!al_truthy(hasB)) &&
      al_truthy(one) &&
      al_equal(d0, ivBits) &&
      al_equal(op, "l.val.bits"))) {
      return xaAirUivChkInsts(insts, al_wrap((i + 1n)), n, iv, ivBits, backVar, valtbl, blks, stepOp, sub8M, cmps, sars);
    } else if (al_truthy(hasIv)) {
      return null;
    } else if ((al_truthy(one) &&
      (al_equal(op, "l.gt") || al_equal(op, "l.ge") || al_equal(op, "l.lt") || al_equal(op, "l.le")) &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, args)), ivBits) &&
      al_truthy(xaAirUivFixBitsP(nth(1n, args), valtbl, blks)))) {
      return xaAirUivChkInsts(insts, al_wrap((i + 1n)), n, iv, ivBits, backVar, valtbl, blks, stepOp, sub8M, cons(cons(d0, nth(1n, args)), cmps), sars);
    } else if ((al_truthy(one) &&
      ((al_equal(op, "l.sub") &&
          pairp(args) &&
          pairp(tail(args)) &&
          al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(0n, args)), ivBits) &&
          al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
          (xaAirVOpArg1(nth(1n, args)) === 8n)) ||
        (al_equal(op, "l.add") &&
          pairp(args) &&
          pairp(tail(args)) &&
          al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(0n, args)), ivBits) &&
          al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(1n, args)), ivBits))))) {
      return xaAirUivChkInsts(insts, al_wrap((i + 1n)), n, iv, ivBits, backVar, valtbl, blks, stepOp, cons(cons(d0, (al_equal(op, "l.add") ? sym("dbl") : sym("sub1"))), sub8M), cmps, sars);
    } else if ((al_truthy(one) &&
      al_equal(op, "l.sar") &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, args)), ivBits) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
      (xaAirVOpArg1(nth(1n, args)) === 3n))) {
      return xaAirUivChkInsts(insts, al_wrap((i + 1n)), n, iv, ivBits, backVar, valtbl, blks, stepOp, sub8M, cmps, cons(d0, sars));
    } else if ((al_truthy(one) &&
      (al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      (stepOp === null) &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, args)), ivBits) &&
      al_truthy(xaAirUivFixBitsP(nth(1n, args), valtbl, blks)) &&
      al_truthy((() => {
        const bsite = xaAirOptLicmSite(backVar, valtbl, blks);
        return (
          al_bool((!(bsite === null))) &&
          (
            al_bool((!(nth(1n, bsite) === null))) &&
            (
              al_equal(al_str(xaAirInstOp(nth(1n, bsite))), "l.fix.word") &&
              (
                pairp(xaAirInstArgs(nth(1n, bsite))) &&
                (
                  al_eq(xaAirVOpTag(head(xaAirInstArgs(nth(1n, bsite)))), sym("var")) &&
                  al_equal(xaAirVOpArg1(head(xaAirInstArgs(nth(1n, bsite)))), d0)
                )
              )
            )
          )
        );
      })()))) {
      return xaAirUivChkInsts(insts, al_wrap((i + 1n)), n, iv, ivBits, backVar, valtbl, blks, cons(d0, nth(1n, args)), sub8M, cmps, sars);
    } else {
      return null;
    }
  }
}

/** Lookup `vn` in `sub8-m` alist `((name . kind) ...)`, returning `'sub1`/`'dbl` or nil. */
// local
function xaAirUivSub8Kind(vn: unknown, sub8M: unknown): unknown {
  if ((sub8M === null)) {
    return null;
  } else if (al_equal(head(head(sub8M)), vn)) {
    return tail(head(sub8M));
  } else {
    return xaAirUivSub8Kind(vn, tail(sub8M));
  }
}

// local
function xaAirUivSub8Names(sub8M: unknown, acc: unknown): unknown {
  if ((sub8M === null)) {
    return acc;
  } else {
    return xaAirUivSub8Names(tail(sub8M), cons(head(head(sub8M)), acc));
  }
}

/** Verify that every use of each `sub8` temp in `sub8-m` is strictly `(l.sar sub8 3)` (no other uses). */
// local
function xaAirUivCheckSub8s(blks: unknown, b: bigint, nb: bigint, sub8M: unknown, sarM: unknown): unknown {
  if ((b >= nb)) {
    return sarM;
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirUivChkSub8Insts(insts, 0n, al_len(insts), sub8M, sarM);
    if ((r === null)) {
      return null;
    } else {
      const tm = xaAirBlkTerm(blk);
      const targs = ((tm === null) ? null : xaAirTermArgs(tm));
      if (al_truthy(xaAirUivAnyInOpsP(targs, xaAirUivSub8Names(sub8M, null)))) {
        return null;
      } else {
        return xaAirUivCheckSub8s(blks, al_wrap((b + 1n)), nb, sub8M, r);
      }
    }
  }
}

/** True when any variable name in list `vs` appears in operand list `ops`. */
// local
function xaAirUivAnyInOpsP(ops: unknown, vs: unknown): unknown {
  if ((vs === null)) {
    return null;
  } else if (al_truthy(xaAirUivOpsMentionP(ops, head(vs), "__none__"))) {
    return true;
  } else {
    return xaAirUivAnyInOpsP(ops, tail(vs));
  }
}

/** Verify every use of `sub8-m` variables in `insts[i..n)` is `(l.sar sub8 3)` and record dsts in `sar-m`. */
// local
function xaAirUivChkSub8Insts(insts: unknown, i: bigint, n: bigint, sub8M: unknown, sarM: unknown): unknown {
  if ((i >= n)) {
    return sarM;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const snames = xaAirUivSub8Names(sub8M, null);
    if ((!(al_truthy(xaAirUivAnyInOpsP(args, snames))))) {
      return xaAirUivChkSub8Insts(insts, al_wrap((i + 1n)), n, sub8M, sarM);
    } else if ((pairp(dsts) &&
      (tail(dsts) === null) &&
      al_equal(op, "l.sar") &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      (!(xaAirUivSub8Kind(xaAirVOpArg1(nth(0n, args)), sub8M) === null)) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
      (xaAirVOpArg1(nth(1n, args)) === 3n))) {
      return xaAirUivChkSub8Insts(insts, al_wrap((i + 1n)), n, sub8M, mapPut(sarM, xaAirVDstName(head(dsts)), xaAirUivSub8Kind(xaAirVOpArg1(nth(0n, args)), sub8M)));
    } else {
      return null;
    }
  }
}

/** Count total mentions of `vn` across operand list `ops` (recursing into `blk-ref`/`sw-arm`). */
// local
function xaAirUivCountOps(ops: unknown, vn: unknown, acc: bigint): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if ((al_eq(tg, sym("var")) && al_equal(xaAirVOpArg1(op), vn))) {
      return xaAirUivCountOps(tail(ops), vn, al_wrap((acc + 1n)));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirUivCountOps(xaAppendFast(nth(2n, op), tail(ops)), vn, acc);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirUivCountOps(cons(nth(2n, op), tail(ops)), vn, acc);
    } else {
      return xaAirUivCountOps(tail(ops), vn, acc);
    }
  }
}

/** Verify `vn` has zero instruction uses (except optionally `allow-dst`) and exact required terminator count `want-tc`. */
// local
function xaAirUivSingleUseP(blks: unknown, b: bigint, nb: bigint, vn: unknown, allowDst: unknown, wantTc: bigint, tc: bigint): unknown {
  if ((b >= nb)) {
    return al_bool((tc === wantTc));
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    if ((!(al_truthy(xaAirUivSuInsts(insts, 0n, al_len(insts), vn, allowDst))))) {
      return null;
    } else {
      const tm = xaAirBlkTerm(blk);
      const addC = ((tm === null) ? 0n : xaAirUivCountOps(xaAirTermArgs(tm), vn, 0n));
      if ((al_wrap((tc + addC)) > wantTc)) {
        return null;
      } else {
        return xaAirUivSingleUseP(blks, al_wrap((b + 1n)), nb, vn, allowDst, wantTc, al_wrap((tc + addC)));
      }
    }
  }
}

/** Verify no instruction in `insts[i..n)` uses `vn` except optionally the single instruction defining `allow-dst`. */
// local
function xaAirUivSuInsts(insts: unknown, i: bigint, n: bigint, vn: unknown, allowDst: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const d0 = ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVDstName(head(dsts)) : null);
    if ((al_truthy(xaAirUivOpsMentionP(xaAirInstArgs(ins), vn, "__none__")) &&
      ((allowDst === null) || (!(al_equal(d0, allowDst)))))) {
      return null;
    } else {
      return xaAirUivSuInsts(insts, al_wrap((i + 1n)), n, vn, allowDst);
    }
  }
}

/** Extract proven `(lo . hi)` untagged integer range for a `step-src` (`imm`, `pre-val`, `pre-bits`), or nil. */
// local
function xaAirUivSrcRng(src: unknown, valtbl: unknown): unknown {
  if (al_eq(head(src), sym("imm"))) {
    return cons(tail(src), tail(src));
  } else if ((al_eq(head(src), sym("pre-val")) && al_eq(xaAirVOpTag(tail(src)), sym("var")))) {
    return xaAirOptKbParamRng(xaAirVValFacts(xaAirVOpArg1(tail(src)), valtbl));
  } else {
    return null;
  }
}

/** True when alist `sub8-m` contains any `'dbl` `(l.add iv-bits iv-bits)` entry. */
// local
function xaAirUivHasDblP(sub8M: unknown): unknown {
  if ((sub8M === null)) {
    return null;
  } else if (al_eq(tail(head(sub8M)), sym("dbl"))) {
    return true;
  } else {
    return xaAirUivHasDblP(tail(sub8M));
  }
}

/** Prove zero 61-bit wraparound for `iv - 1`, `iv + step`, `iv - step`, and (when `has-dbl`) 64-bit `2 * (iv * 8)` (`|iv| <= 2^59 - 1`). */
// local
function xaAirUivNowrapP(ivFs: unknown, stepSrc: unknown, valtbl: unknown, hasDbl: unknown): unknown {
  const ir = xaAirOptKbParamRng(ivFs);
  const sr = xaAirUivSrcRng(stepSrc, valtbl);
  return (
    pairp(ir) &&
    (
      pairp(sr) &&
      (
        al_bool(((head(ir) - 1n) >= -576460752303423488n)) &&
        (
          al_bool(((head(ir) + head(sr)) >= -576460752303423488n)) &&
          (
            al_bool(((tail(ir) + tail(sr)) <= 576460752303423487n)) &&
            (
              al_bool(((head(ir) - tail(sr)) >= -576460752303423488n)) &&
              (
                al_bool(((tail(ir) - head(sr)) <= 576460752303423487n)) &&
                (
                  al_bool((!al_truthy(hasDbl))) ||
                  (al_bool((head(ir) >= -576460752303423487n)) && al_bool((tail(ir) <= 576460752303423487n)))
                )
              )
            )
          )
        )
      )
    )
  );
}

/**
 * True when `opnd` is loop-invariant wrt loop header `hbid` (defined in `pre-bid` or an immediate, or `l.val.bits` of a
 * loop-invariant block param passed unchanged on the back-edge!).
 */
// local
function xaAirUivInvSrc(opnd: unknown, preBid: unknown, hbid: unknown, blks: unknown, valtbl: unknown): unknown {
  const tg = xaAirVOpTag(opnd);
  if (al_eq(tg, sym("imm-i"))) {
    return cons(sym("imm"), al_div(xaAirVOpArg1(opnd), 8n));
  } else if (al_eq(tg, sym("var"))) {
    const vn = xaAirVOpArg1(opnd);
    const site = xaAirOptLicmSite(vn, valtbl, blks);
    if (((site === null) || (nth(1n, site) === null))) {
      return null;
    } else {
      const ins = nth(1n, site);
      const srcOp = head(xaAirInstArgs(ins));
      const sbid = nth(0n, site);
      if ((!(al_eq(xaAirVOpTag(srcOp), sym("var"))))) {
        return null;
      } else if ((sbid === preBid)) {
        return cons(sym("pre-bits"), vn);
      } else {
        const svn = xaAirVOpArg1(srcOp);
        const hblk = al_vec_ref(blks, hbid);
        const hps = xaAirBlkParams(hblk);
        const idx = xaAirUivBpIdx(hps, svn, 0n);
        if ((idx < 0n)) {
          return null;
        } else {
          const eds = xaAirUivInEdges(blks, 0n, al_len(blks), al_str(xaAirBlkName(hblk)), idx, null);
          if (((xaListLen(eds) === 2n) &&
            (head(nth(0n, eds)) === preBid) &&
            al_eq(xaAirVOpTag(tail(nth(1n, eds))), sym("var")) &&
            al_equal(xaAirVOpArg1(tail(nth(1n, eds))), svn))) {
            return cons(sym("pre-val"), tail(nth(0n, eds)));
          } else {
            return null;
          }
        }
      }
    }
  } else {
    return null;
  }
}

/** Return 0-based index of parameter `nm` in `ps`, or -1 if absent. */
// local
function xaAirUivBpIdx(ps: unknown, nm: unknown, i: bigint): unknown {
  if ((ps === null)) {
    return -1n;
  } else if (al_equal(xaAirVParamName(head(ps)), nm)) {
    return i;
  } else {
    return xaAirUivBpIdx(tail(ps), nm, al_wrap((i + 1n)));
  }
}

/** Emit preheader untagging `(val -> bits -> sar 3)` for a loop-invariant `inv-src`, returning `(opnd . insts-rev)`. */
// local
function xaAirUivEmitPre(src: unknown, pfx: unknown, preRev: unknown): unknown {
  if (al_eq(head(src), sym("imm"))) {
    return cons([sym("imm-i"), tail(src)], preRev);
  } else if (al_eq(head(src), sym("pre-bits"))) {
    const un = (pfx + "_u");
    const i1 = xaAirMkInst([[un, "i64"]], "l.sar", [[sym("var"), tail(src)], [sym("imm-i"), 3n]], null, null, null);
    return cons([sym("var"), un], cons(i1, preRev));
  } else {
    const bn = (pfx + "_b");
    const un = (pfx + "_u");
    const i1 = xaAirMkInst([[bn, "i64"]], "l.val.bits", [tail(src)], null, null, null);
    const i2 = xaAirMkInst([[un, "i64"]], "l.sar", [[sym("var"), bn], [sym("imm-i"), 3n]], null, null, null);
    return cons([sym("var"), un], cons(i2, cons(i1, preRev)));
  }
}

/** Rewrite instructions of one block for unboxed IV `iv_u`. */
// local
function xaAirUivRwInsts(insts: unknown, i: bigint, n: bigint, ivBits: unknown, ivU: unknown, addVar: unknown, stepU: unknown, backVar: unknown, sub8M: unknown, sarM: unknown, cmpM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const one = (pairp(dsts) && al_bool((tail(dsts) === null)));
    const d0 = (al_truthy(one) ? xaAirVDstName(head(dsts)) : null);
    if ((al_truthy(one) &&
      (al_equal(d0, ivBits) || al_equal(d0, backVar) || (!(xaAirUivSub8Kind(d0, sub8M) === null))))) {
      return xaAirUivRwInsts(insts, al_wrap((i + 1n)), n, ivBits, ivU, addVar, stepU, backVar, sub8M, sarM, cmpM, acc);
    } else if ((al_truthy(one) && al_equal(d0, addVar))) {
      const nins = xaAirMkInst(dsts, xaAirInstOp(ins), [[sym("var"), ivU], stepU], null, xaAirInstSrc(ins), null);
      return xaAirUivRwInsts(insts, al_wrap((i + 1n)), n, ivBits, ivU, addVar, stepU, backVar, sub8M, sarM, cmpM, cons(nins, acc));
    } else if ((al_truthy(one) && (!((sarM.get(d0) ?? null) === null)))) {
      const sk = (sarM.get(d0) ?? null);
      const nins = (al_eq(sk, sym("id")) ? xaAirMkInst(dsts, "l.or", [[sym("var"), ivU], [sym("imm-i"), 0n]], null, xaAirInstSrc(ins), null) : (al_eq(sk, sym("dbl")) ? xaAirMkInst(dsts, "l.add", [[sym("var"), ivU], [sym("var"), ivU]], null, xaAirInstSrc(ins), null) : xaAirMkInst(dsts, "l.sub", [[sym("var"), ivU], [sym("imm-i"), 1n]], null, xaAirInstSrc(ins), null)));
      return xaAirUivRwInsts(insts, al_wrap((i + 1n)), n, ivBits, ivU, addVar, stepU, backVar, sub8M, sarM, cmpM, cons(nins, acc));
    } else if ((al_truthy(one) && (!((cmpM.get(d0) ?? null) === null)))) {
      const nins = xaAirMkInst(
        dsts,
        xaAirInstOp(ins),
        [[sym("var"), ivU], (cmpM.get(d0) ?? null)],
        null,
        xaAirInstSrc(ins),
        null
      );
      return xaAirUivRwInsts(insts, al_wrap((i + 1n)), n, ivBits, ivU, addVar, stepU, backVar, sub8M, sarM, cmpM, cons(nins, acc));
    } else {
      return xaAirUivRwInsts(insts, al_wrap((i + 1n)), n, ivBits, ivU, addVar, stepU, backVar, sub8M, sarM, cmpM, cons(ins, acc));
    }
  }
}

/** Replace element at 0-based index `pos` in list `xs` with `v`. */
export function xaAirUivSetNth(xs: unknown, pos: bigint, v: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pos === 0n)) {
    return xaAirUivSetNth(tail(xs), -1n, v, cons(v, acc));
  } else {
    return xaAirUivSetNth(tail(xs), al_wrap((pos - 1n)), v, cons(head(xs), acc));
  }
}

/** Rewrite terminator `tm` replacing arg `pos` on edges targeting `hname` with `new-op`. */
// local
function xaAirUivRwTerm(tm: unknown, hname: unknown, pos: bigint, newOp: unknown): unknown {
  if ((tm === null)) {
    return tm;
  } else {
    return xaAirMkTerm(
      xaAirTermOp(tm),
      xaAirUivRwTops(xaAirTermArgs(tm), hname, pos, newOp, null),
      xaAirTermSrc(tm),
      xaAirTermAttrs(tm)
    );
  }
}

/** Replace arg `pos` in one `blk-ref` targeting `hname` with `new-op`. */
// local
function xaAirUivRwOneBref(op: unknown, hname: unknown, pos: bigint, newOp: unknown): unknown {
  if ((al_eq(xaAirVOpTag(op), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(op)), hname))) {
    return [sym("blk-ref"), xaAirVOpArg1(op), xaAirUivSetNth(nth(2n, op), pos, newOp, null)];
  } else {
    return op;
  }
}

/** Rewrite terminator operand list `ops` updating edges targeting `hname`. */
// local
function xaAirUivRwTops(ops: unknown, hname: unknown, pos: bigint, newOp: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if (al_eq(tg, sym("blk-ref"))) {
      return xaAirUivRwTops(tail(ops), hname, pos, newOp, cons(xaAirUivRwOneBref(op, hname, pos, newOp), acc));
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirUivRwTops(tail(ops), hname, pos, newOp, cons([sym("sw-arm"), nth(1n, op), xaAirUivRwOneBref(nth(2n, op), hname, pos, newOp)], acc));
    } else {
      return xaAirUivRwTops(tail(ops), hname, pos, newOp, cons(op, acc));
    }
  }
}

/** Collect all variable names referenced inside relational facts across `fn` (params + insts). */
export function xaAirUivFactRefs(fn: unknown, blks: unknown, b: bigint, nb: bigint, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const __th_1 = acc;
    const __th_2 = xaAirDbpMarkPfacts(xaAirBlkParams(blk), __th_1);
    const __th_3 = xaAirUivFactRefsIs(insts, 0n, al_len(insts), __th_2);
    return xaAirUivFactRefs(fn, blks, al_wrap((b + 1n)), nb, __th_3);
  }
}

/** Mark all strings/symbols inside instruction facts of `insts[i..n)` into `acc`. */
// local
function xaAirUivFactRefsIs(insts: unknown, i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirUivFactRefsIs(insts, al_wrap((i + 1n)), n, xaAirDbpMarkFacts(xaAirInstFacts(al_vec_ref(insts, i)), acc));
  }
}

/** True when none of the variable names in `vs` appear in fact-reference map `fm`. */
// local
function xaAirUivNoFactRefsP(vs: unknown, fm: unknown): unknown {
  if ((vs === null)) {
    return true;
  } else if (fm.has(head(vs))) {
    return null;
  } else {
    return xaAirUivNoFactRefsP(tail(vs), fm);
  }
}

/** Insert bare `(l.sar iv-bits 3)` dsts into `sar-m` mapped to `'id`. */
// local
function xaAirUivAddIdSars(sars: unknown, m: unknown): unknown {
  if ((sars === null)) {
    return m;
  } else {
    return xaAirUivAddIdSars(tail(sars), mapPut(m, head(sars), sym("id")));
  }
}

/** Attempt to unbox one tagged-fixnum IV parameter of a single-preheader loop header `hbid` in `fn`. */
// local
function xaAirUivTryParam(fn: unknown, blks: unknown, hbid: unknown, preBid: unknown, pos: bigint, valtbl: unknown): unknown {
  const hblk = al_vec_ref(blks, hbid);
  const hname = al_str(xaAirBlkName(hblk));
  const p = nth(pos, xaAirBlkParams(hblk));
  const iv = xaAirVParamName(p);
  const ivFs = xaAirVParamFacts(p);
  const eds = xaAirUivInEdges(blks, 0n, al_len(blks), hname, pos, null);
  if ((!(al_equal(al_str(xaAirVParamType(p)), "val") &&
    al_truthy(xaAirVHasFactP(ivFs, "fix")) &&
    (!(valtbl.has(("uiv_" + iv)))) &&
    (xaListLen(eds) === 2n) &&
    (head(nth(0n, eds)) === preBid) &&
    al_eq(xaAirVOpTag(tail(nth(1n, eds))), sym("var"))))) {
    return null;
  } else {
    const initOp = tail(nth(0n, eds));
    const backBid = head(nth(1n, eds));
    const backVar = xaAirVOpArg1(tail(nth(1n, eds)));
    const hinsts = xaAirBlkInsts(hblk);
    const ivBits = xaAirUivFindVbits(hinsts, 0n, al_len(hinsts), iv);
    if (((ivBits === null) ||
      (!(al_truthy(xaAirUivSingleUseP(blks, 0n, al_len(blks), backVar, null, 1n, 0n)))))) {
      return null;
    } else {
      const ur = xaAirUivCheckUses(blks, al_len(blks), iv, ivBits, backVar, valtbl);
      if ((ur === null)) {
        return null;
      } else {
        const addVar = head(nth(0n, ur));
        const stepOp = tail(nth(0n, ur));
        const sub8M = nth(1n, ur);
        const cmps = nth(2n, ur);
        const sars = nth(3n, ur);
        const sarM0 = xaAirUivCheckSub8s(blks, 0n, al_len(blks), sub8M, new Map());
        const sarM = ((sarM0 === null) ? null : xaAirUivAddIdSars(sars, sarM0));
        const stepSrc = xaAirUivInvSrc(stepOp, preBid, hbid, blks, valtbl);
        const limR = xaAirUivBuildCmps(cmps, preBid, hbid, blks, valtbl, null);
        const frefs = xaAirUivFactRefs(fn, blks, 0n, al_len(blks), xaAirDbpMarkPfacts(xaAirFnParams(fn), new Map()));
        if (((sarM === null) ||
          (stepSrc === null) ||
          (limR === null) ||
          (!(al_truthy(xaAirUivNowrapP(ivFs, stepSrc, valtbl, xaAirUivHasDblP(sub8M))))) ||
          (!(al_truthy(xaAirUivNoFactRefsP(cons(iv, cons(ivBits, cons(addVar, cons(backVar, xaAirUivSub8Names(sub8M, null))))), frefs)))) ||
          (!(al_truthy(xaAirUivFreshNamesP(iv, tail(limR), valtbl)))) ||
          (!(al_truthy(xaAirUivSingleUseP(blks, 0n, al_len(blks), addVar, backVar, 0n, 0n)))))) {
          return null;
        } else {
          return xaAirUivApply(fn, blks, hbid, preBid, backBid, pos, iv, ivBits, initOp, addVar, stepSrc, backVar, sub8M, sarM, limR);
        }
      }
    }
  }
}

/** Verify none of the synthesized `uiv*` temp names already exist in `valtbl`. */
// local
function xaAirUivFreshNamesP(iv: unknown, lims: unknown, valtbl: unknown): unknown {
  return (
    (!(valtbl.has(("uivi_" + (iv + "_b")))))
      ? (
        (!(valtbl.has(("uivi_" + (iv + "_u")))))
          ? (
            (!(valtbl.has(("uivs_" + (iv + "_b")))))
              ? ((!(valtbl.has(("uivs_" + (iv + "_u"))))) ? xaAirUivFreshLimsP(iv, lims, 0n, valtbl) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Verify synthesized limit temp names `uivl_<iv>_<k>_{b,u}` are absent from `valtbl`. */
// local
function xaAirUivFreshLimsP(iv: unknown, lims: unknown, k: bigint, valtbl: unknown): unknown {
  if ((lims === null)) {
    return true;
  } else {
    const pfx = ("uivl_" + (iv + ("_" + al_str(k))));
    if ((valtbl.has((pfx + "_b")) || valtbl.has((pfx + "_u")))) {
      return null;
    } else {
      return xaAirUivFreshLimsP(iv, tail(lims), al_wrap((k + 1n)), valtbl);
    }
  }
}

/** Find the single `l.val.bits(iv)` instruction defining `iv-bits` in `insts`. */
export function xaAirUivFindVbits(insts: unknown, i: bigint, n: bigint, iv: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    if ((al_equal(al_str(xaAirInstOp(ins)), "l.val.bits") &&
      pairp(dsts) &&
      (tail(dsts) === null) &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("var")) &&
      al_equal(xaAirVOpArg1(head(args)), iv))) {
      return xaAirVDstName(head(dsts));
    } else {
      return xaAirUivFindVbits(insts, al_wrap((i + 1n)), n, iv);
    }
  }
}

/** Collect loop-invariant `inv-src` descriptors for every comparison limit in `cmps`. */
// local
function xaAirUivBuildCmps(cmps: unknown, preBid: unknown, hbid: unknown, blks: unknown, valtbl: unknown, acc: unknown): unknown {
  if ((cmps === null)) {
    return cons(true, reverse(acc));
  } else {
    const src = xaAirUivInvSrc(tail(head(cmps)), preBid, hbid, blks, valtbl);
    if ((src === null)) {
      return null;
    } else {
      return xaAirUivBuildCmps(tail(cmps), preBid, hbid, blks, valtbl, cons(cons(head(head(cmps)), src), acc));
    }
  }
}

/** Apply the verified tagged-IV unboxing transformation and run `xa-air-opt-l-fn-pre` to fold offsets. */
// local
function xaAirUivApply(fn: unknown, blks: unknown, hbid: unknown, preBid: unknown, backBid: unknown, pos: unknown, iv: unknown, ivBits: unknown, initOp: unknown, addVar: unknown, stepSrc: unknown, backVar: unknown, sub8M: unknown, sarM: unknown, limR: unknown): unknown {
  const hblk = al_vec_ref(blks, hbid);
  const hname = al_str(xaAirBlkName(hblk));
  const pblk = al_vec_ref(blks, preBid);
  const pinsts = xaAirBlkInsts(pblk);
  const ivU = ("uiv_" + iv);
  const r0 = xaAirUivEmitPre(cons(sym("pre-val"), initOp), ("uivi_" + iv), xaAirOptGvnPrefix(pinsts, 0n, al_len(pinsts), null));
  const initU = head(r0);
  const r1 = xaAirUivEmitPre(stepSrc, ("uivs_" + iv), tail(r0));
  const stepU = head(r1);
  const r2 = xaAirUivEmitLims(tail(limR), iv, 0n, tail(r1), new Map());
  const preInsts = xaAirListToVec(reverse(head(r2)));
  const cmpM = tail(r2);
  const nb = al_len(blks);
  const nblks = xaAirUivRwBlks(blks, 0n, nb, hbid, preBid, backBid, hname, pos, preInsts, initU, ivU, ivBits, addVar, stepU, backVar, sub8M, sarM, cmpM, null);
  return xaAirOptLFnPre(xaAirOptRebuildFn(fn, nblks));
}

/** Emit preheader untagging for each comparison limit with separated `uivl_<iv>_<k>` names. */
// local
function xaAirUivEmitLims(lims: unknown, iv: unknown, k: bigint, preRev: unknown, cmpM: unknown): unknown {
  if ((lims === null)) {
    return cons(preRev, cmpM);
  } else {
    const r = xaAirUivEmitPre(tail(head(lims)), ("uivl_" + (iv + ("_" + al_str(k)))), preRev);
    return xaAirUivEmitLims(tail(lims), iv, al_wrap((k + 1n)), tail(r), mapPut(cmpM, head(head(lims)), head(r)));
  }
}

/** Rebuild all blocks replacing `iv` with `iv-u` and updating preheader/latch edges. */
// local
function xaAirUivRwBlks(blks: unknown, b: bigint, nb: bigint, hbid: unknown, preBid: unknown, backBid: unknown, hname: unknown, pos: unknown, preInsts: unknown, initU: unknown, ivU: unknown, ivBits: unknown, addVar: unknown, stepU: unknown, backVar: unknown, sub8M: unknown, sarM: unknown, cmpM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blks, b);
    const nbp = (
      (b === hbid)
        ? xaAirUivSetNth(xaAirBlkParams(blk), pos, [ivU, "i64", null], null)
        : xaAirBlkParams(blk)
    );
    const nins = (
      (b === preBid)
        ? preInsts
        : xaAirUivRwInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), ivBits, ivU, addVar, stepU, backVar, sub8M, sarM, cmpM, null)
    );
    const tm = xaAirBlkTerm(blk);
    const ntm = ((b === preBid) ? xaAirUivRwTerm(tm, hname, pos, initU) : ((b === backBid) ? xaAirUivRwTerm(tm, hname, pos, [sym("var"), addVar]) : tm));
    return xaAirUivRwBlks(blks, al_wrap((b + 1n)), nb, hbid, preBid, backBid, hname, pos, preInsts, initU, ivU, ivBits, addVar, stepU, backVar, sub8M, sarM, cmpM, cons(xaAirMkBlk(b, xaAirBlkName(blk), nbp, nins, ntm, xaAirBlkAttrs(blk)), acc));
  }
}

/** Scan `fn` for eligible non-handler, non-inst-targeted `loop-header` blocks with single preheader (`b - 1`). */
export function xaAirOptUnboxTagIvFn(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  if ((nb < 3n)) {
    return fn;
  } else {
    return xaAirUivScanBlks(fn, blks, 1n, nb, xaAirFnValtbl(fn), xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map()));
  }
}

/** Walk blocks `b..nb-1` looking for one unboxable tagged-fixnum IV. */
// local
function xaAirUivScanBlks(fn: unknown, blks: unknown, b: bigint, nb: bigint, valtbl: unknown, instTgts: unknown): unknown {
  if ((b >= nb)) {
    return fn;
  } else {
    const blk = al_vec_ref(blks, b);
    const bn = al_str(xaAirBlkName(blk));
    const pblk = al_vec_ref(blks, al_wrap((b - 1n)));
    const ptm = xaAirBlkTerm(pblk);
    const preOk = (
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "loop-header"))
        ? (
          al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))) &&
          (
            al_bool((!instTgts.has(bn))) &&
            (
              al_bool((!(ptm === null))) &&
              (
                al_equal(al_str(xaAirTermOp(ptm)), "jump") &&
                (pairp(xaAirTermArgs(ptm)) && al_equal(al_str(xaAirVOpArg1(head(xaAirTermArgs(ptm)))), bn))
              )
            )
          )
        )
        : null
    );
    const hit = (
      al_truthy(preOk)
        ? xaAirUivScanPs(fn, blks, b, al_wrap((b - 1n)), 0n, xaListLen(xaAirBlkParams(blk)), valtbl)
        : null
    );
    if ((hit === null)) {
      return xaAirUivScanBlks(fn, blks, al_wrap((b + 1n)), nb, valtbl, instTgts);
    } else {
      return hit;
    }
  }
}

/** Try unboxing each parameter `p..np-1` of header `hbid`. */
// local
function xaAirUivScanPs(fn: unknown, blks: unknown, hbid: unknown, preBid: unknown, p: bigint, np: bigint, valtbl: unknown): unknown {
  if ((p >= np)) {
    return null;
  } else {
    const r = xaAirUivTryParam(fn, blks, hbid, preBid, p, valtbl);
    if ((r === null)) {
      return xaAirUivScanPs(fn, blks, hbid, preBid, al_wrap((p + 1n)), np, valtbl);
    } else {
      return r;
    }
  }
}

/** Detect strictly length-preserving functions `fn`: every `ret` returns a vector provably sharing entry param 0's length. */
// local
function xaAirIpaLrLpresInsts(insts: unknown, i: bigint, n: bigint, fname: unknown, st: unknown): unknown {
  if ((i >= n)) {
    return st;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const one = (pairp(dsts) && al_bool((tail(dsts) === null)));
    const d0 = (al_truthy(one) ? xaAirVDstName(head(dsts)) : null);
    const keep = ((!al_truthy(one)) ? null : (((al_equal(op, "l.copy") || al_equal(op, "h.refine")) &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("var"))) ? al_bool(st.has(xaAirVOpArg1(head(args)))) : ((al_equal(op, "call.rt") &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
      al_truthy(xaAirIpaLrSetRtP(al_str(xaAirVOpArg1(head(args))))) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("var"))) ? al_bool(st.has(xaAirVOpArg1(nth(1n, args)))) : (((al_equal(op, "call") || al_equal(op, "call.u")) &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
      al_equal(al_str(xaAirVOpArg1(head(args))), fname) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("var"))) ? al_bool(st.has(xaAirVOpArg1(nth(1n, args)))) : null))));
    const st1 = (al_truthy(keep) ? mapPut(st, d0, true) : ((d0 === null) ? st : (st.has(d0) ? mapDel(st, d0) : st)));
    return xaAirIpaLrLpresInsts(insts, al_wrap((i + 1n)), n, fname, st1);
  }
}

// local
function xaAirIpaLrLpresEdge(ref: unknown, blks: unknown, blkidx: unknown, st: unknown, bmap: unknown): unknown {
  if ((!(pairp(ref) && al_eq(head(ref), sym("blk-ref"))))) {
    return bmap;
  } else {
    const ti = (blkidx.get(nth(1n, ref)) ?? null);
    const eargs = nth(2n, ref);
    if ((ti === null)) {
      return bmap;
    } else {
      return xaAirIpaLrLpresMergeBps(ti, xaAirBlkParams(al_vec_ref(blks, ti)), eargs, st, 0n, bmap);
    }
  }
}

// local
function xaAirIpaLrLpresMergeBps(ti: unknown, bps: unknown, eargs: unknown, st: unknown, j: bigint, bmap: unknown): unknown {
  if ((bps === null)) {
    return bmap;
  } else {
    const k = (al_str(ti) + ":" + al_str(j));
    const ok = (
      pairp(eargs) &&
      (al_eq(xaAirVOpTag(head(eargs)), sym("var")) && al_bool(st.has(xaAirVOpArg1(head(eargs)))))
    );
    const cur = (bmap.get(k) ?? null);
    const nv = (al_eq(cur, sym("bad")) ? sym("bad") : (al_truthy(ok) ? sym("ok") : sym("bad")));
    return xaAirIpaLrLpresMergeBps(ti, tail(bps), (pairp(eargs) ? tail(eargs) : null), st, al_wrap((j + 1n)), mapPut(bmap, k, nv));
  }
}

// local
function xaAirIpaLrLpresLoadBps(ti: unknown, bps: unknown, j: bigint, bmap: unknown, st: unknown): unknown {
  if ((bps === null)) {
    return st;
  } else {
    const pn = xaAirVParamName(head(bps));
    const v = (bmap.get((al_str(ti) + ":" + al_str(j))) ?? null);
    const st1 = (al_eq(v, sym("ok")) ? mapPut(st, pn, true) : (st.has(pn) ? mapDel(st, pn) : st));
    return xaAirIpaLrLpresLoadBps(ti, tail(bps), al_wrap((j + 1n)), bmap, st1);
  }
}

// local
function xaAirIpaLrLpresPass(rpo: unknown, idom: unknown, blks: unknown, blkidx: unknown, fname: unknown, p0nm: unknown, bmap: unknown, exM: unknown, okP: unknown, retSeen: unknown): unknown {
  if (((rpo === null) || (!al_truthy(okP)))) {
    return [okP, bmap, retSeen];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blks, b);
    if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))) {
      return [null, bmap, null];
    } else {
      const domSt = (
        (b === 0n)
          ? (al_eq((bmap.get("0:0") ?? null), sym("bad")) ? new Map() : mapPut(new Map(), p0nm, true))
          : (() => {
            const d = (idom.get(b) ?? null);
            if ((d === null)) {
              return new Map();
            } else {
              const s = (exM.get(d) ?? null);
              if ((s === null)) {
                return new Map();
              } else {
                return s;
              }
            }
          })()
      );
      const st0 = ((b === 0n) ? domSt : xaAirIpaLrLpresLoadBps(b, xaAirBlkParams(blk), 0n, bmap, domSt));
      const insts = xaAirBlkInsts(blk);
      const st1 = xaAirIpaLrLpresInsts(insts, 0n, al_len(insts), fname, st0);
      const ex1 = mapPut(exM, b, st1);
      const term = xaAirBlkTerm(blk);
      const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
      const targs = ((term === null) ? null : xaAirTermArgs(term));
      if ((al_equal(top, "jump") && pairp(targs))) {
        return xaAirIpaLrLpresPass(tail(rpo), idom, blks, blkidx, fname, p0nm, xaAirIpaLrLpresEdge(head(targs), blks, blkidx, st1, bmap), ex1, true, retSeen);
      } else if ((al_equal(top, "br") && (xaListLen(targs) >= 3n))) {
        const bm1 = xaAirIpaLrLpresEdge(nth(1n, targs), blks, blkidx, st1, bmap);
        const bm2 = xaAirIpaLrLpresEdge(nth(2n, targs), blks, blkidx, st1, bm1);
        return xaAirIpaLrLpresPass(tail(rpo), idom, blks, blkidx, fname, p0nm, bm2, ex1, true, retSeen);
      } else if (al_equal(top, "ret")) {
        const rok = (
          pairp(targs) &&
          (
            al_bool((tail(targs) === null)) &&
            (al_eq(xaAirVOpTag(head(targs)), sym("var")) && al_bool(st1.has(xaAirVOpArg1(head(targs)))))
          )
        );
        return xaAirIpaLrLpresPass(tail(rpo), idom, blks, blkidx, fname, p0nm, bmap, ex1, rok, true);
      } else if (((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
        pairp(targs) &&
        pairp(tail(targs)) &&
        al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")) &&
        al_equal(al_str(xaAirVOpArg1(head(targs))), fname) &&
        al_eq(xaAirVOpTag(nth(1n, targs)), sym("var")) &&
        st1.has(xaAirVOpArg1(nth(1n, targs))))) {
        return xaAirIpaLrLpresPass(tail(rpo), idom, blks, blkidx, fname, p0nm, bmap, ex1, true, retSeen);
      } else if ((al_equal(top, "trap") || al_equal(top, "unreachable"))) {
        return xaAirIpaLrLpresPass(tail(rpo), idom, blks, blkidx, fname, p0nm, bmap, ex1, true, retSeen);
      } else {
        return [null, bmap, null];
      }
    }
  }
}

// local
function xaAirIpaLrLpresFp(rpo: unknown, idom: unknown, blks: unknown, blkidx: unknown, fname: unknown, p0nm: unknown, bmap: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return null;
  } else {
    const r = xaAirIpaLrLpresPass(rpo, idom, blks, blkidx, fname, p0nm, bmap, new Map(), true, null);
    if ((!(al_truthy(nth(0n, r))))) {
      return null;
    } else if (al_equal(nth(1n, r), bmap)) {
      return nth(2n, r);
    } else {
      return xaAirIpaLrLpresFp(rpo, idom, blks, blkidx, fname, p0nm, nth(1n, r), al_wrap((rem - 1n)));
    }
  }
}

export function xaAirIpaLrLpres(fns: unknown, pris: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const nm = al_str(xaAirFnName(fn));
    const blks = xaAirFnBlocks(fn);
    const pi = (pris.get(nm) ?? null);
    const b0 = ((al_len(blks) > 0n) ? al_vec_ref(blks, 0n) : null);
    const ps = ((b0 === null) ? null : xaAirBlkParams(b0));
    const p0 = (pairp(ps) ? head(ps) : null);
    const ok = (
      (!(pi === null))
        ? (
          (al_len(nth(3n, pi)) === 0n)
            ? (
              (!(p0 === null))
                ? (
                  al_truthy(xaAirDpVecKindP(xaAirVParamFacts(p0)))
                    ? xaAirIpaLrLpresFp(nth(0n, pi), nth(1n, pi), blks, xaAirFnBlkidx(fn), nm, xaAirVParamName(p0), new Map(), 8n)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    return xaAirIpaLrLpres(tail(fns), pris, (al_truthy(ok) ? mapPut(acc, nm, 0n) : acc));
  }
}

/** Stamp converged `(len-is K)` and `(range lo hi)` onto direct `call`/`call.u` dsts returning known-length/range values. */
export function xaAirIpaLrStampInsts(insts: unknown, i: bigint, n: bigint, rlen: unknown, rrng: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), chg);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const fs0 = xaAirInstFacts(ins);
    const isDc = (
      pairp(dsts) &&
      (
        al_bool((tail(dsts) === null)) &&
        (
          (al_equal(op, "call") || al_equal(op, "call.u")) &&
          (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
        )
      )
    );
    const tgt = (al_truthy(isDc) ? al_str(xaAirVOpArg1(head(args))) : null);
    const lv = (
      (al_truthy(isDc) && al_truthy(xaAirDpVecKindP(fs0)) && (xaAirDpLenIsFact(fs0) === null))
        ? (rlen.get(tgt) ?? null)
        : null
    );
    const addL = (pairp(lv) && al_eq(head(lv), sym("len")));
    const fs1 = (al_truthy(addL) ? cons(["len-is", tail(lv)], fs0) : fs0);
    const rv = ((al_truthy(isDc) && al_truthy(xaAirVHasFactP(fs1, "fix"))) ? (rrng.get(tgt) ?? null) : null);
    const rr = (
      pairp(rv)
        ? (() => {
          const rlo = ((head(rv) === null) ? -1152921504606846976n : head(rv));
          const rhi = ((tail(rv) === null) ? 1152921504606846975n : tail(rv));
          if (((rlo <= rhi) && ((rlo > -1152921504606846976n) || (rhi < 1152921504606846975n)))) {
            return xaAirIpaLrAddRng(fs1, rlo, rhi);
          } else {
            return cons(fs1, null);
          }
        })()
        : cons(fs1, null)
    );
    const ichg = (al_truthy(addL) ? addL : tail(rr));
    const nins = (
      al_truthy(ichg)
        ? xaAirMkInst(dsts, xaAirInstOp(ins), args, head(rr), xaAirInstSrc(ins), xaAirInstAttrs(ins))
        : ins
    );
    const nacc = (al_truthy(chg) ? cons(nins, acc) : (al_truthy(ichg) ? cons(nins, xaAirOptGvnPrefix(insts, 0n, i, null)) : null));
    return xaAirIpaLrStampInsts(insts, al_wrap((i + 1n)), n, rlen, rrng, nacc, (al_truthy(chg) ? chg : ichg));
  }
}

/** Pointwise intersection `m-old ∩ m-new` for sound Cousot narrowing `X_{k+1} = X_k ∩ F(X_k)`. */
export function xaAirIpaLrNarrowInter(ks: unknown, mOld: unknown, mNew: unknown, out: unknown): unknown {
  if ((ks === null)) {
    return out;
  } else {
    const k = head(ks);
    const ov = (mOld.get(k) ?? null);
    const nv = (mNew.get(k) ?? null);
    if (((ov === null) || al_eq(ov, sym("bot")))) {
      return xaAirIpaLrNarrowInter(tail(ks), mOld, mNew, out);
    } else if (((nv === null) || al_eq(nv, sym("bot")))) {
      return xaAirIpaLrNarrowInter(tail(ks), mOld, mNew, mapPut(out, k, ov));
    } else if (al_eq(nv, sym("top"))) {
      return xaAirIpaLrNarrowInter(tail(ks), mOld, mNew, mapPut(out, k, ov));
    } else if (al_eq(ov, sym("top"))) {
      return xaAirIpaLrNarrowInter(tail(ks), mOld, mNew, mapPut(out, k, nv));
    } else if ((pairp(ov) && pairp(nv))) {
      const lo = ((head(ov) === null) ? head(nv) : ((head(nv) === null) ? head(ov) : ((head(nv) > head(ov)) ? head(nv) : head(ov))));
      const hi = ((tail(ov) === null) ? tail(nv) : ((tail(nv) === null) ? tail(ov) : ((tail(nv) < tail(ov)) ? tail(nv) : tail(ov))));
      if (al_truthy(xaAirIpaLrRngOkP(lo, hi))) {
        return xaAirIpaLrNarrowInter(tail(ks), mOld, mNew, mapPut(out, k, cons(lo, hi)));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Box-forwarding fixtures, part 1: unboxes of a raw parameter's box in two blocks (forwarded, box deleted), a
 * value-only re-box of a proven `f64` join parameter (replaced), the same re-box returned, consed or `eq`-compared
 * (kept), and a re-box of a parameter not proven `f64` (kept with its unbox). Each re-boxed value is a parameter of a
 * block the entry jumps to, so only the identity and proof rules can keep its box.
 */
export function xaAirSroaStBxSrcA(): unknown {
  const hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  const rb = "      (= (u f64) (h.f64.unbox v))\n      (= (b val) (h.f64.box u) (facts (kind f64)))\n";
  const e1 = ("    (block entry ((v0 val ((kind f64))))\n      (jump k v0))\n    (block k ((v val ((kind f64))))\n" + rb);
  const e2 = "      (jump k v0))\n    (block k ((v val";
  return ("  (func bx_fwd ((x f64) (c b1)) -> (f64)\n" + hd + "    (block entry ((x f64) (c b1))\n" + "      (= (b val) (h.f64.box x) (facts (kind f64)))\n      (br c l r))\n" + "    (block l ()\n      (= (u f64) (h.f64.unbox b))\n      (ret u))\n" + "    (block r ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2)))\n" + "  (func bx_rebox ((v0 val ((kind f64))) (w val ((kind f64)))) -> (val)\n" + hd + "    (block entry ((v0 val ((kind f64))) (w val ((kind f64))))\n" + e2 + " ((kind f64))))\n" + rb + "      (= (r val) (call.rt (sym rt_b_f64_add) b w))\n      (ret r)))\n" + "  (func bx_ret ((v0 val ((kind f64)))) -> (val)\n" + hd + e1 + "      (ret b)))\n" + "  (func bx_cons ((v0 val ((kind f64)))) -> (val)\n" + hd + e1 + "      (= (p val) (h.cons b v))\n      (ret p)))\n" + "  (func bx_eq ((v0 val ((kind f64)))) -> (val)\n" + hd + e1 + "      (= (e b1) (h.eq b v))\n      (br e y n))\n" + "    (block y ()\n      (= (t1 val) (h.const t))\n      (ret t1))\n" + "    (block n ()\n      (= (n1 val) (h.const nil))\n      (ret n1)))\n" + "  (func bx_unproven ((v0 val) (w val ((kind f64)))) -> (val)\n" + hd + "    (block entry ((v0 val) (w val ((kind f64))))\n" + e2 + "))\n" + rb + "      (= (r val) (call.rt (sym rt_b_f64_add) b w))\n      (ret r)))\n");
}

/**
 * Box-forwarding fixtures, part 2: re-boxes merged at a join whose parameter only feeds an `f64` multiply (replaced)
 * or is returned (kept), an unbox through an `h.check` alias (forwarded), a two-level box chain (forwarded to the raw
 * value), an unbox of a re-box re-targeted to the boxed source in its own block, the re-box of a checked field read
 * (not raw-available: kept, its unbox not re-targeted), and the same chain without `loop-opt` (untouched).
 */
export function xaAirSroaStBxSrcB(): unknown {
  const hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  const arms = ("    (block entry ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1))\n      (jump k v0 w0))\n" + "    (block k ((v val ((kind f64))) (w val ((kind f64))))\n      (br c l r))\n" + "    (block l ()\n      (= (u1 f64) (h.f64.unbox v))\n      (= (b1 val) (h.f64.box u1))\n      (jump j b1))\n" + "    (block r ()\n      (= (u2 f64) (h.f64.unbox w))\n      (= (b2 val) (h.f64.box u2))\n      (jump j b2))\n");
  const chain = ("    (block entry ((x f64))\n      (= (b1 val) (h.f64.box x))\n      (= (u1 f64) (h.f64.unbox b1))\n" + "      (= (b2 val) (h.f64.box u1))\n      (jump j))\n" + "    (block j ()\n      (= (u2 f64) (h.f64.unbox b2))\n      (ret u2)))\n");
  return ("  (func bx_join ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1)) -> (f64)\n" + hd + arms + "    (block j ((p val))\n      (= (s val) (call.rt (sym rt_b_f64_mul) p p))\n      (= (o f64) (h.f64.unbox s))\n" + "      (ret o)))\n" + "  (func bx_join_ret ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1)) -> (val)\n" + hd + arms + "    (block j ((p val))\n      (ret p)))\n" + "  (func bx_alias ((x f64)) -> (f64)\n" + hd + "    (block entry ((x f64))\n" + "      (= (b val) (h.f64.box x) (facts (kind f64)))\n      (= (c val) (h.check (kind f64) b))\n" + "      (= (u f64) (h.f64.unbox c))\n      (ret u)))\n" + "  (func bx_chain ((x f64)) -> (f64)\n" + hd + chain + "  (func bx_retarget ((v0 val) (c b1)) -> (f64)\n" + hd + "    (block entry ((v0 val) (c b1))\n      (jump k v0))\n" + "    (block k ((v val))\n      (= (u f64) (h.f64.unbox v))\n      (= (b val) (h.f64.box u))\n      (br c l r))\n" + "    (block l ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2))\n    (block r ()\n      (ret u)))\n" + "  (func bx_loaded ((p val) (w val ((kind f64))) (c b1)) -> (f64)\n" + hd + "    (block entry ((p val) (w val ((kind f64))) (c b1))\n" + "      (= (f val) (l.load (type val) p (i 19)))\n      (= (g val) (h.check (kind f64) f))\n" + "      (= (u f64) (h.f64.unbox g))\n      (= (b val) (h.f64.box u) (facts (kind f64)))\n      (br c l r))\n" + "    (block l ()\n      (= (s val) (call.rt (sym rt_b_f64_add) b w))\n      (= (o f64) (h.f64.unbox s))\n      (ret o))\n" + "    (block r ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2)))\n" + "  (func bx_noattr ((x f64)) -> (f64)\n    (attrs (effects read write alloc move hp trap div))\n" + chain);
}

/** Text of the chained value-only re-boxes `u_i = unbox b_(i-1)`, `b_i = box u_i` for `i` from `i` to `n`. */
export function xaAirSroaStBxChain(i: unknown, n: unknown, acc: unknown): unknown {
  if ((i > n)) {
    return acc;
  } else {
    return xaAirSroaStBxChain(al_wrap((i + 1n)), n, (acc + "      (= (u" + al_str(i) + " f64) (h.f64.unbox b" + al_str(al_wrap((i - 1n))) + "))\n      (= (b" + al_str(i) + " val) (h.f64.box u" + al_str(i) + ") (facts (kind f64)))\n"));
  }
}

/**
 * Box-forwarding fixtures, part 3: a chain of 65 value-only re-boxes (every use resolves to the chain's root, not to a
 * deleted link), and `unique` re-boxes merged into a `unique` join parameter (kept: the parameter's edges must stay
 * unique).
 */
export function xaAirSroaStBxSrcC(): unknown {
  const hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  return ("  (func bx_deep ((v0 val ((kind f64))) (w val ((kind f64)))) -> (val)\n" + hd + "    (block entry ((v0 val ((kind f64))) (w val ((kind f64))))\n      (jump k v0))\n    (block k ((b0 val ((kind f64))))\n" + xaAirSroaStBxChain(1n, 65n, "") + "      (= (r val) (call.rt (sym rt_b_f64_add) b65 w))\n      (ret r)))\n" + "  (func bx_unique ((v0 val ((kind f64))) (c b1)) -> (val)\n" + hd + "    (block entry ((v0 val ((kind f64))) (c b1))\n      (jump k v0))\n    (block k ((v val ((kind f64))))\n      (br c l r))\n" + "    (block l ()\n      (= (u1 f64) (h.f64.unbox v))\n      (= (b1 val) (h.f64.box u1) (facts (kind f64) unique))\n      (jump j b1))\n" + "    (block r ()\n      (= (u2 f64) (h.f64.unbox v))\n      (= (b2 val) (h.f64.box u2) (facts (kind f64) unique))\n      (jump j b2))\n" + "    (block j ((p val ((kind f64) unique)))\n      (= (s val) (call.rt (sym rt_b_f64_add) p p))\n      (ret s)))\n");
}

/** Instruction `op` of function `fname` reads variable `vn` in some operand. */
export function xaAirSroaStReadsP(m: unknown, fname: unknown, op: unknown, vn: unknown): unknown {
  const fn = xaAirOptLicmStFindFn(m, fname);
  return (
    (!(fn === null))
      ? xaAirSroaStReadsBlks(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)), op, vn)
      : null
  );
}

/** Block walk of `xa-air-sroa-st-reads-p`. */
export function xaAirSroaStReadsBlks(blocks: unknown, b: unknown, nb: unknown, op: unknown, vn: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy(xaAirSroaStReadsInsts(xaAirBlkInsts(al_vec_ref(blocks, b)), 0n, op, vn))) {
    return true;
  } else {
    return xaAirSroaStReadsBlks(blocks, al_wrap((b + 1n)), nb, op, vn);
  }
}

/** Instruction walk of `xa-air-sroa-st-reads-p`. */
export function xaAirSroaStReadsInsts(insts: unknown, i: unknown, op: unknown, vn: unknown): unknown {
  if ((i >= al_len(insts))) {
    return null;
  } else if ((al_equal(al_str(xaAirInstOp(al_vec_ref(insts, i))), op) &&
    al_truthy(xaAirVInListP([sym("var"), vn], xaAirInstArgs(al_vec_ref(insts, i)))))) {
    return true;
  } else {
    return xaAirSroaStReadsInsts(insts, al_wrap((i + 1n)), op, vn);
  }
}

/**
 * Box-forwarding fixtures, part 4: unreachable block and unreachable cycle with non-f64 facts (excluded from
 * xa-air-opt-edge-fed-params), reachable contradicting h.refine and block-param facts (kept for l.load offset window),
 * and a reachable all-f64 loop feeding rt_b_f64_vec_set (forwarded).
 */
// local
function xaAirSroaStBxSrcD(): unknown {
  const hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  return ("  (func bx_dead_efp ((v0 val ((kind f64)))) -> (f64)\n" + hd + "    (block entry ((v0 val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox v0))\n      (ret u0))\n" + "    (block dead ((p val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld)))\n" + "  (func bx_dead_cyc_efp ((v0 val ((kind f64)))) -> (f64)\n" + hd + "    (block entry ((v0 val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox v0))\n      (ret u0))\n" + "    (block dead1 ((p1 val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p1))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (jump dead2 p1))\n" + "    (block dead2 ((p2 val ((kind pair) (tag 0))))\n      (jump dead1 p2)))\n" + "  (func bx_refine_win ((v0 val ((kind f64))) (c b1)) -> (f64)\n" + hd + "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" + "    (block k ((p val))\n      (= (p1 val) (h.refine p (fact (kind pair))))\n" + "      (= (pr val) (h.refine p1 (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n" + "    (block exit ((z val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox z))\n      (ret u0)))\n" + "  (func bx_param_win ((v0 val ((kind f64))) (c b1)) -> (f64)\n" + hd + "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" + "    (block k ((p val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n" + "    (block exit ((z val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox z))\n      (ret u0)))\n" + "  (func bx_efp_fset ((v0 val ((kind f64))) (fv val) (ix val) (c b1)) -> (val)\n" + hd + "    (block entry ((v0 val ((kind f64))) (fv val) (ix val) (c b1))\n      (jump lp v0 fv))\n" + "    (block lp ((p val) (cur val))\n      (= (u1 f64) (h.f64.unbox p))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n" + "      (= (nv val) (call.rt (sym rt_b_f64_vec_set) cur ix b1))\n      (br c (lp p nv) (done nv)))\n" + "    (block done ((r val))\n      (ret r)))\n");
}

/**
 * Box-forwarding fixtures, part 5: payload loads through `h.refine` alias chains of forwarded boxes (F1 alias kind over
 * tag-0 parent, F2 pair parent under tag-5 alias, F3 fact-free box under tag-2 alias, F4 transitive two-box chain where
 * only the outer box can forward), plus a load-free `h.refine` alias feeding `rt_b_f64_vec_set` (forwarded).
 */
// local
function xaAirSroaStBxSrcE(): unknown {
  const hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  const ex = "    (block exit ((z val ((kind f64))))\n      (= (u9 f64) (h.f64.unbox z))\n      (ret u9)))\n";
  return ("  (func bx_f1_alias_kind ((v0 val ((kind f64))) (c b1)) -> (f64)\n" + hd + "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" + "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n" + "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (kind f64))))\n" + "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n" + ex + "  (func bx_f2_pair_tag5 ((v0 val ((kind f64))) (c b1)) -> (f64)\n" + hd + "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" + "    (block k ((p val))\n      (= (pk val) (h.refine p (fact (kind pair))))\n      (= (u1 f64) (h.f64.unbox pk))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n" + "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (tag 5))))\n" + "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n" + ex + "  (func bx_f3_nofacts_tag2 ((v0 val ((kind f64))) (c b1)) -> (f64)\n" + hd + "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" + "    (block k ((p val ((kind f64))))\n      (= (u1 f64) (h.f64.unbox p))\n" + "      (= (b1 val) (h.f64.box u1))\n      (jump m))\n" + "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (tag 2))))\n" + "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n" + ex + "  (func bx_f4_trans ((v0 val ((kind f64))) (c b1)) -> (f64)\n" + hd + "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" + "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u0 f64) (h.f64.unbox pr))\n" + "      (= (b0 val) (h.f64.box u0) (facts (kind f64)))\n      (jump m))\n" + "    (block m ()\n      (= (w val) (h.refine b0 (fact (kind f64))))\n      (= (u1 f64) (h.f64.unbox w))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n" + ex + "  (func bx_f6_lane_alias ((v0 val ((kind f64))) (fv val) (ix val) (c b1)) -> (val)\n" + hd + "    (block entry ((v0 val ((kind f64))) (fv val) (ix val) (c b1))\n      (br c (k v0) (exit fv)))\n" + "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n" + "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (kind f64))))\n" + "      (= (nv val) (call.rt (sym rt_b_f64_vec_set) fv ix b2))\n      (ret nv))\n" + "    (block exit ((z val))\n      (ret z)))\n");
}

/** Runs the box-forwarding self-test over the five fixture parts. Returns the failing check names. */
export function xaAirSroaBxSelftest(): unknown {
  const pr = xaAirParseStr(("(air-module st_bx\n" + xaAirSroaStBxSrcA() + xaAirSroaStBxSrcB() + xaAirSroaStBxSrcC() + xaAirSroaStBxSrcD() + xaAirSroaStBxSrcE() + ")\n"));
  if (al_truthy(xaAirErrP(pr))) {
    return [("bx-parse: " + al_str(tail(pr)))];
  } else {
    const m0 = tail(pr);
    const m = xaAirMkMod(
      xaAirModName(m0),
      xaAirModData(m0),
      xaAirSroaStMap(xaAirModFuncs(m0), null),
      xaAirModAttrs(m0)
    );
    const v0 = xaAirVerifyMod(m0);
    const v1 = xaAirVerifyMod(m);
    return xaAirOptLicmStFails(
      [
        xaAirOptLicmStCheck(al_bool((!(head(v0) === null))), "bx-fixture-verify"),
        xaAirOptLicmStCheck(al_bool((!(head(v1) === null))), "bx-out-verify"),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirSroaStN(m, "bx_fwd", "h.f64.box") === 0n)) &&
            al_bool((xaAirSroaStN(m, "bx_fwd", "h.f64.unbox") === 0n))
          ),
          "bx-unbox-forwarded"
        ),
        xaAirOptLicmStCheck(
          (
            (xaAirSroaStN(m, "bx_rebox", "h.f64.box") === 0n)
              ? (
                (xaAirSroaStN(m, "bx_rebox", "h.f64.unbox") === 0n)
                  ? xaAirSroaStReadsP(m, "bx_rebox", "call.rt", "v")
                  : null
              )
              : null
          ),
          "bx-rebox-replaced"
        ),
        xaAirOptLicmStCheck(al_bool((xaAirSroaStN(m, "bx_ret", "h.f64.box") === 1n)), "bx-returned-kept"),
        xaAirOptLicmStCheck(al_bool((xaAirSroaStN(m, "bx_cons", "h.f64.box") === 1n)), "bx-consed-kept"),
        xaAirOptLicmStCheck(
          (
            (xaAirSroaStN(m, "bx_eq", "h.f64.box") === 1n)
              ? xaAirSroaStReadsP(m, "bx_eq", "h.eq", "b")
              : null
          ),
          "bx-identity-kept"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirSroaStN(m, "bx_unproven", "h.f64.box") === 1n)) &&
            al_bool((xaAirSroaStN(m, "bx_unproven", "h.f64.unbox") === 1n))
          ),
          "bx-unproven-kept"
        ),
        xaAirOptLicmStCheck(al_bool((xaAirSroaStN(m, "bx_join", "h.f64.box") === 0n)), "bx-join-replaced"),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "bx_join_ret", "h.f64.box") === 2n)),
          "bx-join-escape-kept"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "bx_alias", "h.f64.unbox") === 0n)),
          "bx-alias-forwarded"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirSroaStN(m, "bx_chain", "h.f64.box") === 0n)) &&
            al_bool((xaAirSroaStN(m, "bx_chain", "h.f64.unbox") === 0n))
          ),
          "bx-chain-forwarded"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirSroaStN(m, "bx_retarget", "h.f64.box") === 0n)) &&
            (
              al_bool((xaAirSroaStN(m, "bx_retarget", "h.f64.unbox") === 2n)) &&
              al_bool((!(al_truthy(xaAirSroaStReadsP(m, "bx_retarget", "h.f64.unbox", "b")))))
            )
          ),
          "bx-unbox-retargeted"
        ),
        xaAirOptLicmStCheck(
          (
            (xaAirSroaStN(m, "bx_loaded", "h.f64.box") === 1n)
              ? (
                al_truthy(xaAirSroaStReadsP(m, "bx_loaded", "h.f64.unbox", "b"))
                  ? xaAirSroaStReadsP(m, "bx_loaded", "call.rt", "b")
                  : null
              )
              : null
          ),
          "bx-loaded-rebox-kept"
        ),
        xaAirOptLicmStCheck(
          (
            (xaAirSroaStN(m, "bx_deep", "h.f64.box") === 0n)
              ? xaAirSroaStReadsP(m, "bx_deep", "call.rt", "b0")
              : null
          ),
          "bx-deep-chain-resolved"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "bx_unique", "h.f64.box") === 2n)),
          "bx-unique-param-kept"
        ),
        xaAirOptLicmStCheck(
          al_eq(xaAirOptLicmStFindFn(m, "bx_noattr"), xaAirOptLicmStFindFn(m0, "bx_noattr")),
          "bx-no-attr-untouched"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "bx_dead_efp", "h.f64.box") === 1n)),
          "bx-dead-efp-kept"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "bx_dead_cyc_efp", "h.f64.box") === 1n)),
          "bx-dead-cyc-efp-kept"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "bx_refine_win", "h.f64.box") === 1n)),
          "bx-refine-win-kept"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "bx_param_win", "h.f64.box") === 1n)),
          "bx-param-win-kept"
        ),
        xaAirOptLicmStCheck(
          (
            (xaAirSroaStN(m, "bx_efp_fset", "h.f64.box") === 0n)
              ? xaAirSroaStReadsP(m, "bx_efp_fset", "call.rt", "p")
              : null
          ),
          "bx-efp-fset-forwarded"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "bx_f1_alias_kind", "h.f64.box") === 1n)),
          "bx-f1-alias-kind-kept"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "bx_f2_pair_tag5", "h.f64.box") === 1n)),
          "bx-f2-pair-tag5-kept"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "bx_f3_nofacts_tag2", "h.f64.box") === 1n)),
          "bx-f3-nofacts-tag2-kept"
        ),
        xaAirOptLicmStCheck(
          (
            (xaAirSroaStN(m, "bx_f4_trans", "h.f64.box") === 1n)
              ? xaAirSroaStReadsP(m, "bx_f4_trans", "l.load", "w")
              : null
          ),
          "bx-f4-trans-inner-kept"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "bx_f6_lane_alias", "h.f64.box") === 0n)),
          "bx-f6-lane-alias-forwarded"
        )
      ],
      null
    );
  }
}

/** Fixtures for l.i64.to.ptr CSE, GVN l.le threading, loop-IV Tarski interval prover, and 4x scan-loop unrolling. */
// local
function xaAirOptStScanIvSrc(): unknown {
  return ("(air-module st_scan_iv (attrs privileged)\n" + "  (func si_i2p_cse ((b i64)) -> (i64) (attrs (effects read write) noguard no-tc)\n" + "    (block entry ((b i64)) (= (p1 ptr) (l.i64.to.ptr b)) (l.store (type i64) p1 (i 0) (i 7))\n" + "      (= (p2 ptr) (l.i64.to.ptr b)) (= (v i64) (l.load (type i64) p2 (i 8))) (ret v)))\n" + "  (func si_i2p_sp ((b i64) (x val)) -> (i64) (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((b i64) (x val)) (= (p1 ptr) (l.i64.to.ptr b)) (= (v1 i64) (l.load (type i64) p1 (i 0)))\n" + "      (= (r val) (call.rt (sym rt_b_cons) x x)) (= (p2 ptr) (l.i64.to.ptr b))\n" + "      (= (v2 i64) (l.load (type i64) p2 (i 8))) (= (s i64) (l.add v1 v2)) (ret s)))\n" + "  (func si_iv_bce ((b i64) (n i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n" + "    (block entry ((b i64) (n i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 4168)))\n" + "      (br bad er ok))\n" + "    (block er () (ret (i -1)))\n" + "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (lp (i 0) (i 0))))\n" + "    (block lp ((i i64) (acc i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp rd))\n" + "    (block trp () (attrs cold) (trap (sym bounds)))\n" + "    (block rd () (= (w i64) (l.load (type i64) p i)) (= (a2 i64) (l.add acc w))\n" + "      (= (i2 i64) (l.add i (i 8))) (= (go b1) (l.le i2 (i 4088))) (br go (lp i2 a2) (dn a2)))\n" + "    (block dn ((res i64)) (ret res)))\n" + "  (func si_iv_neg_keep ((b i64) (n i64) (i0 i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n" + "    (block entry ((b i64) (n i64) (i0 i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 4168)))\n" + "      (br bad er ok))\n" + "    (block er () (ret (i -1)))\n" + "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (lp i0 (i 0))))\n" + "    (block lp ((i i64) (acc i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp rd))\n" + "    (block trp () (attrs cold) (trap (sym bounds)))\n" + "    (block rd () (= (w i64) (l.load (type i64) p i)) (= (a2 i64) (l.add acc w))\n" + "      (= (i2 i64) (l.add i (i 8))) (= (go b1) (l.le i2 (i 4088))) (br go (lp i2 a2) (dn a2)))\n" + "    (block dn ((res i64)) (ret res)))\n" + "  (func si_ctz_nn ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" + "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (lp (i 0))))\n" + "    (block lp ((off i64)) (attrs loop-header) (= (w i64) (l.load (type i64) p off))\n" + "      (= (ne b1) (l.ne w (i -1))) (br ne hit nxt))\n" + "    (block hit () (= (sh i64) (l.shl off (i 3))) (= (nw i64) (l.xor w (i -1)))\n" + "      (= (tz i64) (l.ctz nw)) (= (r i64) (l.add sh tz)) (jump (chk r)))\n" + "    (block nxt () (= (o2 i64) (l.add off (i 8))) (= (go b1) (l.le o2 (i 1016))) (br go (lp o2) miss))\n" + "    (block miss () (ret (i -3)))\n" + "    (block chk ((v i64)) (= (neg b1) (l.lt v (i 0))) (br neg miss (ok v)))\n" + "    (block ok ((v2 i64)) (ret v2)))\n" + "  (func si_gvn_le_jt ((x i64) (y i64)) -> (i64) (attrs (effects) noguard no-tc)\n" + "    (block entry ((x i64) (y i64)) (= (c0 b1) (l.le x (i 4064))) (br c0 b1 jn))\n" + "    (block b1 () (= (c1 b1) (l.eq y (i 0))) (br c1 ret0 jn))\n" + "    (block ret0 () (ret (i 0)))\n" + "    (block jn () (= (c2 b1) (l.le x (i 4064))) (br c2 t2 f2))\n" + "    (block t2 () (ret (i 1)))\n" + "    (block f2 () (ret (i 2))))\n" + "  (func si_scan_u4 ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" + "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n" + "    (block hdr ((g i64)) (attrs loop-header) (= (c b1) (l.le g (i 4064))) (br c body (dn (i -1))))\n" + "    (block body () (= (w0 i64) (l.load (type i64) p g)) (= (g1 i64) (l.add g (i 8)))\n" + "      (= (w1 i64) (l.load (type i64) p g1)) (= (o0 i64) (l.or w0 w1))\n" + "      (= (z b1) (l.eq o0 (i 0))) (br z lat hit))\n" + "    (block lat () (= (g2 i64) (l.add g (i 32))) (jump (hdr g2)))\n" + "    (block hit () (= (r1 i64) (l.add g (i 1))) (jump (dn r1)))\n" + "    (block dn ((r i64)) (ret r)))\n" + "  (func si_scan_vol_keep ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" + "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n" + "    (block hdr ((g i64)) (attrs loop-header) (= (c b1) (l.le g (i 4064))) (br c body (dn (i -1))))\n" + "    (block body () (= (w0 i64) (l.load (type i64) p g) (attr volatile t))\n" + "      (= (z b1) (l.eq w0 (i 0))) (br z lat hit))\n" + "    (block lat () (= (g2 i64) (l.add g (i 32))) (jump (hdr g2)))\n" + "    (block hit () (= (r1 i64) (l.add g (i 1))) (jump (dn r1)))\n" + "    (block dn ((r i64)) (ret r)))\n" + "  (func si_irred_keep ((b i64) (n i64) (f i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n" + "    (block entry ((b i64) (n i64) (f i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 100)))\n" + "      (br bad er ok))\n" + "    (block er () (ret (i -1)))\n" + "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (hdr (i 0))))\n" + "    (block hdr ((i i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp disp))\n" + "    (block trp () (attrs cold) (trap (sym bounds)))\n" + "    (block disp () (= (cf b1) (l.eq f (i 0))) (br cf (ba i) (bb (i 200))))\n" + "    (block ba ((x i64)) (= (lt10 b1) (l.lt x (i 10))) (br lt10 (bb (i 500)) (hdr x)))\n" + "    (block bb ((y i64)) (= (gt300 b1) (l.gt y (i 300))) (br gt300 (ba y) (dn y)))\n" + "    (block dn ((r i64)) (ret r)))\n" + "  (func si_same_tgt_keep ((c i64)) -> (i64) (attrs (effects) noguard no-tc)\n" + "    (block entry ((c i64)) (= (b b1) (l.eq c (i 0))) (br b (jn (i 0)) (jn (i 100))))\n" + "    (block jn ((x i64)) (= (lt b1) (l.lt x (i 10))) (br lt t1 f1))\n" + "    (block t1 () (ret (i 1)))\n" + "    (block f1 () (ret (i 2))))\n" + "  (func si_gvn_attr_keep ((x i64)) -> (i64) (attrs (effects) noguard no-tc)\n" + "    (block entry ((x i64)) (= (c1 b1) (l.le x (i 10)) (attr ct secret))\n" + "      (= (c2 b1) (l.le x (i 10)) (attr ct secret)) (br c1 b1 b2))\n" + "    (block b1 () (br c2 t1 f1))\n" + "    (block b2 () (ret (i 0)))\n" + "    (block t1 () (ret (i 1)))\n" + "    (block f1 () (ret (i 2)))))\n");
}

/** Unit checks for signed 64-bit interval arithmetic overflow guards at +-2^62 and INT64_MIN/MAX. */
// local
function xaAirOptStSrngBinopChecks(): unknown {
  const p62 = 4611686018427387904n;
  const n62 = -4611686018427387904n;
  const imax = 9223372036854775807n;
  const imin = -9223372036854775808n;
  return [
    xaAirOptLicmStCheck(
      al_equal(xaAirOptLDpSrngBinop(null, cons(0n, p62), cons(0n, (p62 - 1n))), cons(0n, imax)),
      "srng-add-2p62-ok"
    ),
    xaAirOptLicmStCheck(
      al_bool((xaAirOptLDpSrngBinop(null, cons(0n, p62), cons(0n, p62)) === null)),
      "srng-add-2p62-ovf"
    ),
    xaAirOptLicmStCheck(
      al_equal(xaAirOptLDpSrngBinop(null, cons(n62, 0n), cons(n62, 0n)), cons(imin, 0n)),
      "srng-add-n2p62-ok"
    ),
    xaAirOptLicmStCheck(
      al_bool((xaAirOptLDpSrngBinop(null, cons(imin, 0n), cons(-1n, 0n)) === null)),
      "srng-add-imin-ovf"
    ),
    xaAirOptLicmStCheck(
      al_equal(xaAirOptLDpSrngBinop(true, cons(-1n, -1n), cons(imin, imin)), cons(imax, imax)),
      "srng-sub-imin-ok"
    ),
    xaAirOptLicmStCheck(
      al_bool((xaAirOptLDpSrngBinop(true, cons(0n, 0n), cons(imin, imin)) === null)),
      "srng-sub-imin-ovf"
    ),
    xaAirOptLicmStCheck(
      al_bool((xaAirOptLDpSrngBinop(true, cons(-2n, 0n), cons(0n, imax)) === null)),
      "srng-sub-imax-ovf"
    ),
    xaAirOptLicmStCheck(
      al_bool((xaAirOptLDpSrngBinop(null, cons(10n, 5n), cons(0n, 1n)) === null)),
      "srng-inv-lo-hi-reject"
    )
  ];
}

/** Regression checks for l.i64.to.ptr CSE, GVN l.le threading, loop-IV BCE/ctz proofs, and 4x scan unrolling. */
export function xaAirOptStScanIvSelftest(): unknown {
  const pr = xaAirParseStr(xaAirOptStScanIvSrc());
  if (al_truthy(xaAirErrP(pr))) {
    return [("scan-iv-parse: " + al_str(tail(pr)))];
  } else {
    const m0 = tail(pr);
    const v0 = xaAirVerifyModOpts(m0, true);
    const lo = xaAirOptLMod(m0);
    const m = (al_truthy(xaAirErrP(lo)) ? null : tail(lo));
    const v1 = ((m === null) ? [null, null] : xaAirVerifyModOpts(m, true));
    const fCse = ((m === null) ? null : xaAirOptStFindFn(m, "si_i2p_cse"));
    const fSp = ((m === null) ? null : xaAirOptStFindFn(m, "si_i2p_sp"));
    const fBce = ((m === null) ? null : xaAirOptStFindFn(m, "si_iv_bce"));
    const fNeg = ((m === null) ? null : xaAirOptStFindFn(m, "si_iv_neg_keep"));
    const fCtz = ((m === null) ? null : xaAirOptStFindFn(m, "si_ctz_nn"));
    const fGjt = ((m === null) ? null : xaAirOptStFindFn(m, "si_gvn_le_jt"));
    const fU4 = ((m === null) ? null : xaAirOptStFindFn(m, "si_scan_u4"));
    const fVol = ((m === null) ? null : xaAirOptStFindFn(m, "si_scan_vol_keep"));
    const fIrr = ((m === null) ? null : xaAirOptStFindFn(m, "si_irred_keep"));
    const fSame = ((m === null) ? null : xaAirOptStFindFn(m, "si_same_tgt_keep"));
    const fAttr = ((m === null) ? null : xaAirOptStFindFn(m, "si_gvn_attr_keep"));
    return xaAirOptLicmStFails(
      append(
        [
          xaAirOptLicmStCheck(al_bool((!(head(v0) === null))), "scan-iv-in-verify"),
          xaAirOptLicmStCheck(al_bool((!(head(v1) === null))), "scan-iv-out-verify"),
          xaAirOptLicmStCheck(
            (al_truthy(fCse) ? al_bool((xaAirOptStCountOp(fCse, "l.i64.to.ptr") === 1n)) : null),
            "scan-iv-i2p-cse"
          ),
          xaAirOptLicmStCheck(
            (al_truthy(fSp) ? al_bool((xaAirOptStCountOp(fSp, "l.i64.to.ptr") === 2n)) : null),
            "scan-iv-i2p-sp-kept"
          ),
          xaAirOptLicmStCheck(
            (al_truthy(fBce) ? al_bool((xaAirOptStCountOp(fBce, "l.ugt") === 0n)) : null),
            "scan-iv-bce-folded"
          ),
          xaAirOptLicmStCheck(
            (al_truthy(fNeg) ? al_bool((xaAirOptStCountOp(fNeg, "l.ugt") === 1n)) : null),
            "scan-iv-neg-kept"
          ),
          xaAirOptLicmStCheck(
            (al_truthy(fCtz) ? al_bool((xaAirOptStCountOp(fCtz, "l.lt") === 0n)) : null),
            "scan-iv-ctz-nn-folded"
          ),
          xaAirOptLicmStCheck(
            (al_truthy(fGjt) ? al_bool((xaAirOptStCountOp(fGjt, "l.le") === 1n)) : null),
            "scan-iv-gvn-le-jt"
          ),
          xaAirOptLicmStCheck(
            (al_truthy(fU4) ? al_bool((xaAirOptStCountOp(fU4, "l.load") === 10n)) : null),
            "scan-iv-unroll4"
          ),
          xaAirOptLicmStCheck(
            (al_truthy(fVol) ? al_bool((xaAirOptStCountOp(fVol, "l.load") === 1n)) : null),
            "scan-iv-vol-kept"
          ),
          xaAirOptLicmStCheck(
            (al_truthy(fIrr) ? al_bool((xaAirOptStCountOp(fIrr, "l.ugt") === 1n)) : null),
            "scan-iv-irred-kept"
          ),
          xaAirOptLicmStCheck(
            (al_truthy(fSame) ? al_bool((xaAirOptStCountOp(fSame, "l.lt") === 1n)) : null),
            "scan-iv-same-tgt-kept"
          ),
          xaAirOptLicmStCheck(
            (al_truthy(fAttr) ? al_bool((xaAirOptStCountOp(fAttr, "l.le") === 2n)) : null),
            "scan-iv-gvn-attr-kept"
          ),
          xaAirOptLicmStCheck(
            al_equal(xaBeX64DropDeadBlks(
              [
                [0n, "fn"],
                [5n, "e", 10n],
                [4n, 0n, 1n],
                [21n],
                [4n, 0n, 99n],
                [21n],
                [0n, 10n],
                [4n, 0n, 2n],
                [21n]
              ],
              null
            ), [[0n, "fn"], [5n, "e", 10n], [4n, 0n, 1n], [21n], [0n, 10n], [4n, 0n, 2n], [21n]]),
            "x64-ddb-unlabeled-bs"
          ),
          xaAirOptLicmStCheck(
            al_equal(xaBeX64DropDeadBlks(
              [
                [0n, "fn"],
                [5n, "e", 100000n],
                [0n, 1n],
                [4n, 0n, 1n],
                [21n],
                [4n, 0n, 99n],
                [21n],
                [0n, 100000n],
                [4n, 0n, 2n],
                [21n]
              ],
              null
            ), [[0n, "fn"], [5n, "e", 100000n], [0n, 1n], [4n, 0n, 1n], [21n], [0n, 100000n], [4n, 0n, 2n], [21n]]),
            "x64-ddb-unlabeled-map"
          ),
          xaAirOptLicmStCheck(
            al_equal(xaBeX64DropDeadBlks(
              [[0n, "fn"], [4n, 0n, 1n], [21n], [0n, 70000n], [4n, 0n, 7n], [21n]],
              mapPut(new Map(), 70000n, true)
            ), [[0n, "fn"], [4n, 0n, 1n], [21n], [0n, 70000n], [4n, 0n, 7n], [21n]]),
            "x64-ddb-ref0-kept"
          ),
          xaAirOptLicmStCheck(
            (() => {
              const p = xaAirParseStr(("(air-module o2fold " + "(func l ((a val) (b val)) -> (val) (attrs (effects trap) loop-opt) " + "(block e ((a val) (b val)) (= (a1 val) (h.check (kind fix) a)) (= (b1 val) (h.check (kind fix) b)) (jump b0 a1 b1)) " + "(block b0 ((p0 val) (p1 val)) (= (r val) (h.fx.add p0 p1)) (ret r))) " + "(func m ((x val) (y val)) -> (val) (attrs (effects trap) loop-opt) " + "(block e ((x val) (y val)) (= (x1 val) (h.check (kind fix) x)) (= (y1 val) (h.check (kind fix) y)) (jump b0 x1 y1)) " + "(block b0 ((q0 val) (q1 val)) (= (r val) (call (sym l) q0 q1)) (ret r))) " + "(func c ((z val)) -> (val) (attrs (effects trap) loop-opt) " + "(block e ((z val)) (= (k val) (h.const (i 7))) (jump b1)) " + "(block b1 () (= (k2 val) (h.refine k (fact fix))) (= (z2 val) (h.refine z (fact fix))) (= (r val) (call (sym m) k2 z2)) (ret r))))"));
              const hm = ((head(p) === null) ? null : tail(p));
              const fs = ((hm === null) ? null : xaAirOptHInlineLocalFns(xaAirModFuncs(hm), new Map()));
              const fc = ((fs === null) ? null : xaAirOptStFindFnLoop(fs, "c"));
              const vr = ((fs === null) ? null : xaAirVerifyMod(xaAirMkMod("o2fold", null, fs, null)));
              return (
                (!(fc === null))
                  ? (
                    (!(vr === null))
                      ? (
                        al_truthy(head(vr))
                          ? (
                            al_bool((xaAirOptStCountCallee(fc, "m") === 0n)) &&
                            al_bool((xaAirOptStCountCallee(fc, "l") === 0n))
                          )
                          : null
                      )
                      : null
                  )
                  : null
              );
            })(),
            "o2-interpass-fold-3hop-verified"
          ),
          xaAirOptStHcheckBpCheck()
        ],
        xaAirOptStSrngBinopChecks()
      ),
      append(
        xaAirOptSuSelftest(),
        append(xaAirOptKdSelftest(), append(xaAirOptKdRemSelftest(), xaAirOptR496Selftest()))
      )
    );
  }
}

/** Verify `-O2` AIR-H inter-pass folding preserves `(kind u8-vec)` loop-header block params fed by `h.check` or `h.refine`. */
// local
function xaAirOptStHcheckBpCheck(): unknown {
  return xaAirOptLicmStCheck(
    (() => {
      const p = xaAirParseStr(("(air-module o2hchk " + "(func h ((x val)) -> (val) (attrs (effects trap) loop-opt) " + "(block e ((x val)) (= (k1 val) (h.const (i 1))) (= (r val) (h.fx.add x k1)) (ret r))) " + "(func lp ((w val) (a val) (i val)) -> (val) (attrs (effects read alloc move hp trap div noreturn) loop-opt) " + "(block e ((w val) (a val) (i val)) (= (w1 val) (h.check (kind u8-vec) w)) " + "(= (i1 val) (h.check (kind fix) i)) (= (ok b1) (h.is (kind u8-vec) a)) (br ok e2 bad)) " + "(block bad () (trap (sym type))) " + "(block e2 () (= (a1 val) (h.refine a (fact (kind u8-vec)))) (jump body_0 w1 a1 i1)) " + "(block body_0 ((bp_w val ((kind u8-vec))) (bp_a val ((kind u8-vec))) (bp_i val (fix))) (attrs loop-header) " + "(= (k8 val) (h.const (i 8))) (= (c b1) (h.fx.ge bp_i k8)) (br c done step)) " + "(block done () (= (pr val) (h.cons bp_w bp_a)) (ret pr)) " + "(block step () (= (ni val) (call (sym h) bp_i)) (jump body_0 bp_w bp_a ni))))"));
      const hm = ((head(p) === null) ? null : tail(p));
      const fs = ((hm === null) ? null : xaAirOptHInlineLocalFns(xaAirModFuncs(hm), new Map()));
      const fl = ((fs === null) ? null : xaAirOptStFindFnLoop(fs, "lp"));
      const bid = ((fl === null) ? null : (xaAirFnBlkidx(fl).get("body_0") ?? null));
      const b0 = (numberp(bid) ? al_vec_ref(xaAirFnBlocks(fl), bid) : null);
      const vr = ((fs === null) ? null : xaAirVerifyMod(xaAirMkMod("o2hchk", null, fs, null)));
      return (
        (!(b0 === null))
          ? (
            (!(vr === null))
              ? (
                al_truthy(head(vr))
                  ? (
                    al_bool((xaAirOptStCountCallee(fl, "h") === 0n)) &&
                    al_bool((xaListLen(xaAirBlkParams(b0)) === 3n))
                  )
                  : null
              )
              : null
          )
          : null
      );
    })(),
    "o2-hcheck-hrefine-kind-bp-kept"
  );
}

/**
 * W13-C `wproof` revalidation regressions on in-memory AIR-L (clauses cannot be parsed): the certified site stays on
 * its twin, and every weakening (another compared value, opposite polarity, another constant or peer, operand
 * substitution, a kill or a hoist above the guard, a W3 clause outside a twin or with a wrong fact, a clause-less or
 * address-taken worker) is demoted to the checked same-rep partner and rejected by the strict backstop; the AIR-L
 * peer drop removes stale `len-of` facts. Returns the failing labels (nil when all pass).
 */
export function xaAirWproofSelftest(): unknown {
  const site = "      (tailcall (sym __air_u_f) a b d))";
  const w1 = [[0n, "w12", cons(1n, [cons(1n, 1n)])]];
  const w2 = [[0n, "w12", cons(2n, [cons(1n, 1n)])]];
  const tw = [cons(0n, cons(1n, [cons(1n, 1n)]))];
  const fOk = xaAirWproofStFn(xaAirWproofStSrc("s", "ok bad", "", site));
  const f3 = xaAirWproofStFn(xaAirWproofStSrc("r1", "ok bad", "", site));
  const w3 = [[0n, "w3", cons(1n, [cons(1n, 1n)])]];
  const cs = [
    cons("pos", xaAirWproofStCaseP(fOk, w1, null, true, null)),
    cons(
      "other-value",
      xaAirWproofStCaseP(xaAirWproofStFn(xaAirWproofStSrc("r1", "ok bad", "", site)), w1, null, null, "f")
    ),
    cons(
      "polarity",
      xaAirWproofStCaseP(xaAirWproofStFn(xaAirWproofStSrc("s", "bad ok", "", site)), w1, null, null, "f")
    ),
    cons("constant", xaAirWproofStCaseP(fOk, w2, null, null, "f")),
    cons(
      "substitution",
      xaAirWproofStCaseP(
        xaAirWproofStFn(xaAirWproofStSrc("s", "ok bad", "", "      (tailcall (sym __air_u_f) b a d))")),
        w1,
        null,
        null,
        "f"
      )
    ),
    cons(
      "kill",
      xaAirWproofStCaseP(
        xaAirWproofStFn(xaAirWproofStSrc("s", "ok bad", "      (= (k val) (call (sym g) a))\n", site)),
        w1,
        null,
        null,
        "f"
      )
    ),
    cons(
      "no-clause",
      xaAirWproofStCaseP(xaAirWproofStStrip(xaAirWproofStAttach(fOk, w1)), null, true, null, "f")
    ),
    cons(
      "user-name",
      (() => {
        const l = xaAirWproofLCheck(fOk);
        return (
          al_equal(xaAirWproofStCallee(l, "ok"), "__air_u_f") &&
          al_bool((xaAirWproofVerifyMod([fOk], null) === null))
        );
      })()
    ),
    cons("w3-twin", xaAirWproofStCaseP(xaAirWproofStTwin(f3, tw), w3, null, true, null)),
    cons("w3-checked", xaAirWproofStCaseP(f3, w3, null, null, "f")),
    cons("w3-constant", xaAirWproofStCaseP(xaAirWproofStTwin(f3, tw), w2, null, null, "f")),
    cons(
      "w3-peer",
      xaAirWproofStCaseP(xaAirWproofStTwin(f3, [cons(0n, cons(1n, [cons(2n, 1n)]))]), w3, null, null, "f")
    ),
    cons(
      "partners",
      (
        al_equal(xaAirWproofPartner("__air_u_f"), "f") &&
        al_equal(xaAirWproofPartner("__air_lamu_f_f64"), "__air_lam_f_f64")
      )
    ),
    cons(
      "u2",
      pairp(
        xaAirWproofVerifyMod(
          [
            xaAirWproofStFn(
              xaAirWproofStSrc(
                "s",
                "ok bad",
                "      (= (k val) (l.sym.addr (sym __air_u_f)))\n",
                "      (ret k))"
              )
            ),
            xaAirWproofStCalleeTwin()
          ],
          null
        )
      )
    ),
    cons(
      "cert-parse",
      al_bool((head(xaAirParseStr(
        xaAirWproofStSrc(
          "s",
          "ok bad",
          "      (= (k val) (h.const (i 0)) (facts (cert (len-lin 1))))\n",
          "      (ret k))"
        )
      )) === null))
    ),
    cons("bounds", xaAirWproofStBoundsP()),
    cons("peer-drop", xaAirWproofStPeerDropP()),
    cons("ipa-partner", xaAirWproofIpaStP())
  ];
  return xaAirWproofStFails(cs, null);
}

/** Labels of the failing `(label . ok)` cases of `cs`. */
export function xaAirWproofStFails(cs: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return reverse(acc);
  } else if (al_truthy(tail(head(cs)))) {
    return xaAirWproofStFails(tail(cs), acc);
  } else {
    return xaAirWproofStFails(tail(cs), cons(head(head(cs)), acc));
  }
}

