// [Alien pure view (ts) | 146 fns, 0 structs | 0 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Chase the `h.refine`/`h.check` substitution map up to 64 hops to find the underlying SSA value name. */
export function xaAirH2lResolveVar(vn: unknown, subst: unknown, steps: unknown): unknown {
  if ((steps >= 64n)) {
    return vn;
  } else {
    const nv = xaSbGetVal(vn, subst);
    if ((nv === null)) {
      return vn;
    } else {
      return xaAirH2lResolveVar(nv, subst, al_wrap((steps + 1n)));
    }
  }
}

/** Rewrite SSA variable arguments inside a `blk-ref` operand through the substitution map. */
export function xaAirH2lSubstBlkref(opnd: unknown, subst: unknown): unknown {
  if ((pairp(opnd) && al_eq(head(opnd), sym("blk-ref")))) {
    const args = nth(2n, opnd);
    const next = xaAirH2lSubstOps(args, subst);
    if (al_eq(args, next)) {
      return opnd;
    } else {
      return [sym("blk-ref"), nth(1n, opnd), next];
    }
  } else {
    return opnd;
  }
}

/** Rewrite a single AIR operand, keeping the original record when an alias does not change it. */
export function xaAirH2lSubstOp(opnd: unknown, subst: unknown): unknown {
  if ((!pairp(opnd))) {
    return opnd;
  } else {
    const tag = head(opnd);
    if (al_eq(tag, sym("var"))) {
      const v = head(tail(opnd));
      const root = xaAirH2lResolveVar(v, subst, 0n);
      if (al_eq(v, root)) {
        return opnd;
      } else {
        return [sym("var"), root];
      }
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaAirH2lSubstBlkref(opnd, subst);
    } else if (al_eq(tag, sym("sw-arm"))) {
      const ref = nth(2n, opnd);
      const next = xaAirH2lSubstBlkref(ref, subst);
      if (al_eq(ref, next)) {
        return opnd;
      } else {
        return [sym("sw-arm"), nth(1n, opnd), next];
      }
    } else {
      return opnd;
    }
  }
}

/** Copy the checked prefix only after finding a changed operand. */
// local
function xaAirH2lSubstPrefix(ops: unknown, stop: unknown, acc: unknown): unknown {
  if (al_eq(ops, stop)) {
    return acc;
  } else {
    return xaAirH2lSubstPrefix(tail(ops), stop, cons(head(ops), acc));
  }
}

/** Rewrite the suffix once the first alias is found. */
// local
function xaAirH2lSubstTail(ops: unknown, subst: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    return xaAirH2lSubstTail(tail(ops), subst, cons(xaAirH2lSubstOp(head(ops), subst), acc));
  }
}

/** Find the first changed operand, returning the input list without allocation if nothing changes. */
// local
function xaAirH2lSubstScan(ops: unknown, orig: unknown, subst: unknown): unknown {
  if ((ops === null)) {
    return orig;
  } else {
    const next = xaAirH2lSubstOp(head(ops), subst);
    if (al_eq(next, head(ops))) {
      return xaAirH2lSubstScan(tail(ops), orig, subst);
    } else {
      return xaAirH2lSubstTail(tail(ops), subst, cons(next, xaAirH2lSubstPrefix(orig, ops, null)));
    }
  }
}

/** Reuse the original operand list unless the refine/check map actually rewrites it. */
export function xaAirH2lSubstOps(ops: unknown, subst: unknown): unknown {
  if (((ops === null) || (al_len(subst) === 0n))) {
    return ops;
  } else {
    return xaAirH2lSubstScan(ops, ops, subst);
  }
}

/** Direct runtime-mapped H ops (fallback for larger vec.new or ops without inline fast paths) */
export function xaAirH2lRtOpName(op: unknown, args: unknown): unknown {
  if (al_equal(op, "h.div")) {
    return "rt_div2";
  } else if (al_equal(op, "h.mod")) {
    return "rt_mod2";
  } else if (al_equal(op, "h.vec.len")) {
    return "rt_b_vec_len";
  } else if (al_equal(op, "h.vec.new")) {
    return "rt_b_vec";
  } else if (al_equal(op, "h.vec.ref")) {
    return "rt_b_vec_ref";
  } else if (al_equal(op, "h.vec.set")) {
    return "rt_b_vec_set";
  } else if (al_equal(op, "h.vec.set.reuse")) {
    return "rt_fbip_vec_set";
  } else if (al_equal(op, "h.str.len")) {
    return "rt_b_string_length";
  } else if (al_equal(op, "h.str.byte")) {
    return "rt_b_char_code_at";
  } else if (al_equal(op, "h.str.cat")) {
    if ((xaListLen(args) === 2n)) {
      return "rt_str_append2";
    } else {
      return "rt_b_string_append";
    }
  } else if (al_equal(op, "h.map.get")) {
    return "rt_b_map_get";
  } else if (al_equal(op, "h.map.put")) {
    return "rt_b_map_put";
  } else if (al_equal(op, "h.map.put.reuse")) {
    return "rt_fbip_map_put";
  } else if (al_equal(op, "h.rev.reuse")) {
    return "rt_fbip_reverse";
  } else if (al_equal(op, "h.f64.box")) {
    return "rt_f64_box";
  } else if (al_equal(op, "h.f64.unbox")) {
    return "rt_f64_unbox";
  } else if (al_equal(op, "h.fuel")) {
    return "rt_sandbox_tick";
  } else {
    return null;
  }
}

/**
 * Pair alloc / car / cdr
 * Lower `h.cons` into a 24-byte `l.alloc` (header 6152), car/cdr stores at offsets 8 and 16, and tag-1
 * pointer tagging.
 */
export function xaAirH2lEmitCons(aOp: unknown, bOp: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  const pr = xaAirH2lEmitFresh("ptr", "l.alloc", [[sym("imm-i"), 24n], [sym("imm-i"), 6152n]], st);
  const p = head(pr);
  const __th_1 = xaAirH2lEmit(
    null,
    "l.store",
    [[sym("imm-type"), "val"], [sym("var"), p], [sym("imm-i"), 8n], aOp],
    null,
    tail(pr)
  );
  const __th_2 = xaAirH2lEmit(
    null,
    "l.store",
    [[sym("imm-type"), "val"], [sym("var"), p], [sym("imm-i"), 16n], bOp],
    null,
    __th_1
  );
  return xaAirH2lEmitFacts(
    [[dst, "val"]],
    "l.tag",
    [[sym("var"), p], [sym("imm-i"), 1n]],
    facts,
    attrs,
    __th_2
  );
}

/**
 * Lower `h.car`/`h.cdr` into a direct `l.load` when known-pair, a tag-1 trap-pair check when proven
 * non-nil, otherwise check tag 1, return `nil` on `nil` (word 7), or trap `pair`.
 */
export function xaAirH2lEmitCarCdr(off: unknown, xOp: unknown, dst: unknown, knownPair: unknown, nonNilP: unknown, st: unknown): unknown {
  if (al_truthy(knownPair)) {
    return xaAirH2lEmitDst(
      dst,
      "val",
      "l.load",
      [[sym("imm-type"), "val"], xOp, [sym("imm-i"), off]],
      null,
      st
    );
  } else if (al_truthy(nonNilP)) {
    const src = xaAirH2lStSrc(st);
    const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], st);
    const tgr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
    const ipr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 1n]], tail(tgr));
    const brp = xaAirH2lFreshBlk(tail(ipr));
    const pblk = head(brp);
    const brt = xaAirH2lEnsureTypeTrapBlk("pair", src, tail(brp));
    const tblk = head(brt);
    const __th_1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ipr), pblk, null, tblk, null, src), tail(brt));
    const __th_2 = xaAirH2lFinishLocalTrapBlk("pair", tblk, src, __th_1);
    const __th_3 = xaAirH2lOpenBlk(pblk, null, null, __th_2);
    return xaAirH2lEmitDst(
      dst,
      "val",
      "l.load",
      [[sym("imm-type"), "val"], xOp, [sym("imm-i"), off]],
      null,
      __th_3
    );
  } else {
    const src = xaAirH2lStSrc(st);
    const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], st);
    const w = head(wr);
    const tgr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), w], [sym("imm-i"), 7n]], tail(wr));
    const ipr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 1n]], tail(tgr));
    const brp = xaAirH2lFreshBlk(tail(ipr));
    const pblk = head(brp);
    const brc = xaAirH2lFreshBlk(tail(brp));
    const cblk = head(brc);
    const brn = xaAirH2lFreshBlk(tail(brc));
    const nblk = head(brn);
    const brt = xaAirH2lEnsureTypeTrapBlk("pair", src, tail(brn));
    const tblk = head(brt);
    const brj = xaAirH2lFreshBlk(tail(brt));
    const jblk = head(brj);
    const st1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ipr), pblk, null, cblk, null, src), tail(brj));
    const st2 = xaAirH2lOpenBlk(pblk, null, null, st1);
    const lr = xaAirH2lEmitFresh("val", "l.load", [[sym("imm-type"), "val"], xOp, [sym("imm-i"), off]], st2);
    const st3 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(lr)], src), tail(lr));
    const st4 = xaAirH2lOpenBlk(cblk, null, ["cold"], st3);
    const inr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), w], [sym("imm-i"), 7n]], st4);
    const st5 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(inr), nblk, null, tblk, null, src), tail(inr));
    const st5b = xaAirH2lFinishLocalTrapBlk("pair", tblk, src, st5);
    const st6 = xaAirH2lOpenBlk(nblk, null, ["cold"], st5b);
    const rnr = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-nil")]], st6);
    const __th_1 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(rnr)], src), tail(rnr));
    return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, __th_1);
  }
}

/** For a proven pair-or-nil, branch on nil alone and retain the nil result without touching memory. */
export function xaAirH2lEmitListField(off: unknown, xOp: unknown, dst: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], st);
  const nr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
  const p = xaAirH2lFreshBlk(tail(nr));
  const n = xaAirH2lFreshBlk(tail(p));
  const j = xaAirH2lFreshBlk(tail(n));
  const ps = (() => {
    const __th_1 = tail(j);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(nr), head(n), null, head(p), null, src), __th_1);
    return xaAirH2lOpenBlk(head(p), null, null, __th_2);
  })();
  const lr = xaAirH2lEmitFresh("val", "l.load", [[sym("imm-type"), "val"], xOp, [sym("imm-i"), off]], ps);
  const ns = (() => {
    const __th_1 = tail(lr);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(j), [head(lr)], src), __th_1);
    return xaAirH2lOpenBlk(head(n), null, ["cold"], __th_2);
  })();
  const nv = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-nil")]], ns);
  const __th_1 = tail(nv);
  const __th_2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(j), [head(nv)], src), __th_1);
  return xaAirH2lOpenBlk(head(j), [[dst, "val", null]], null, __th_2);
}

/** Lower pair access without computing arithmetic metadata, selecting the weakest check needed by the operand facts. */
export function xaAirH2lLowerCarCdr(op: unknown, dsts: unknown, origArgs: unknown, args: unknown, attrs: unknown, valtbl: unknown, blocks: unknown, st: unknown): unknown {
  const x = head(args);
  const o = head(origArgs);
  const kmap = xaAirH2lStKmap(st);
  const k = xaAirVGetAttr(attrs, "k0");
  const nn = al_bool((!(xaAirVGetAttr(attrs, "non-nil") === null)));
  const dst = (pairp(dsts) ? head(head(dsts)) : null);
  const off = (al_equal(op, "h.car") ? 7n : 15n);
  const xk = xaAirH2lOpKnownKind(x, kmap, valtbl, blocks);
  const kp = (
    al_equal(tail(k), "pair")
      ? true
      : al_or(xaAirH2lOpIsKindP(o, kmap, "pair"), () => xaAirH2lOpIsKindP(x, kmap, "pair"))
  );
  const kl = (
    (!al_truthy(kp))
      ? (
        al_equal(tail(k), "list")
          ? true
          : al_or(xaAirH2lOpIsKindP(o, kmap, "list"), () => xaAirH2lOpIsKindP(x, kmap, "list"))
      )
      : null
  );
  if (((!al_truthy(kp)) && (!al_truthy(kl)) && (!(al_truthy(xaAirH2lKindMayBeP(xk, "pair")))))) {
    if (al_equal(xk, "nil")) {
      return xaAirH2lEmitDst(dst, "val", "h.const", [[sym("imm-nil")]], null, st);
    } else {
      return xaAirH2lEmitFacts(
        dsts,
        "call.rt",
        [[sym("imm-sym"), (al_equal(op, "h.car") ? "rt_b_car" : "rt_b_cdr")], x],
        null,
        attrs,
        st
      );
    }
  } else if ((al_truthy(kl) && (!al_truthy(nn)))) {
    return xaAirH2lEmitListField(off, x, dst, st);
  } else {
    return xaAirH2lEmitCarCdr(off, x, dst, (al_truthy(kp) ? kp : (al_truthy(kl) ? nn : null)), nn, st);
  }
}

/**
 * Lower `(at x i)` of unknown kind: a plain vector (tag 5, subtag 104) with a fixnum 0 <= i < len loads inline; any
 * other value or index takes a cold `rt_b_at` call, so results and errors are unchanged.
 */
export function xaAirH2lEmitAtFast(xOp: unknown, iOp: unknown, constK: unknown, knownFix: unknown, dst: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const brs = xaAirH2lFreshBlk(st);
  const sblk = head(brs);
  const brj = xaAirH2lFreshBlk(tail(brs));
  const jblk = head(brj);
  const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], tail(brj));
  const tgr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
  const i5r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 5n]], tail(tgr));
  const brh = xaAirH2lFreshBlk(tail(i5r));
  const st1 = (() => {
    const __th_1 = tail(brh);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(i5r), head(brh), null, sblk, null, src), __th_1);
    return xaAirH2lOpenBlk(head(brh), null, null, __th_2);
  })();
  const hdrr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], xOp, [sym("imm-i"), -5n]], st1);
  const subr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(hdrr)], [sym("imm-i"), 248n]], tail(hdrr));
  const isr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 104n]], tail(subr));
  const brl = xaAirH2lFreshBlk(tail(isr));
  const st2 = (() => {
    const __th_1 = tail(brl);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(isr), head(brl), null, sblk, null, src), __th_1);
    return xaAirH2lOpenBlk(head(brl), null, null, __th_2);
  })();
  const st3 = (
    ((!(constK === null)) || al_truthy(knownFix))
      ? st2
      : (() => {
        const wir = xaAirH2lEmitFresh("i64", "l.val.bits", [iOp], st2);
        const itr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wir)], [sym("imm-i"), 7n]], tail(wir));
        const ifr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(itr)], [sym("imm-i"), 0n]], tail(itr));
        const bri = xaAirH2lFreshBlk(tail(ifr));
        const __th_1 = tail(bri);
        const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ifr), head(bri), null, sblk, null, src), __th_1);
        return xaAirH2lOpenBlk(head(bri), null, null, __th_2);
      })()
  );
  const uir = (
    (!(constK === null))
      ? cons([sym("imm-i"), constK], st3)
      : (() => {
        const wir = xaAirH2lEmitFresh("i64", "l.val.bits", [iOp], st3);
        const sr = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(wir)], [sym("imm-i"), 3n]], tail(wir));
        return cons([sym("var"), head(sr)], tail(sr));
      })()
  );
  const uiOp = head(uir);
  const lr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], xOp, [sym("imm-i"), 3n]], tail(uir));
  const bndr = xaAirH2lEmitFresh("b1", "l.ult", [uiOp, [sym("var"), head(lr)]], tail(lr));
  const brf = xaAirH2lFreshBlk(tail(bndr));
  const st4 = (() => {
    const __th_1 = tail(brf);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(bndr), head(brf), null, sblk, null, src), __th_1);
    return xaAirH2lOpenBlk(head(brf), null, null, __th_2);
  })();
  const er = (
    (!(constK === null))
      ? xaAirH2lEmitFresh(
        "val",
        "l.load",
        [[sym("imm-type"), "val"], xOp, [sym("imm-i"), (11n + (8n * constK))]],
        st4
      )
      : xaAirH2lEmitFresh(
        "val",
        "l.loadx",
        [[sym("imm-type"), "val"], xOp, uiOp, [sym("imm-i"), 8n], [sym("imm-i"), 11n]],
        st4
      )
  );
  const st5 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(er)], src), tail(er));
  const st6 = xaAirH2lOpenBlk(sblk, null, ["cold"], st5);
  const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), "rt_b_at"], xOp, iOp], st6);
  const st7 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(svr)], src), tail(svr));
  return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st7);
}

/**
 * Emit the tag-5 and header-subtag `sub` checks on `x-op`, branching to `fail-blk` on a mismatch; returns the state
 * positioned in the block where both checks passed.
 */
export function xaAirH2lEmitSubtagGuard(xOp: unknown, sub: unknown, failBlk: unknown, src: unknown, st: unknown): unknown {
  const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], st);
  const tgr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
  const i5r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 5n]], tail(tgr));
  const brh = xaAirH2lFreshBlk(tail(i5r));
  const st1 = (() => {
    const __th_1 = tail(brh);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(i5r), head(brh), null, failBlk, null, src), __th_1);
    return xaAirH2lOpenBlk(head(brh), null, null, __th_2);
  })();
  const hdrr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], xOp, [sym("imm-i"), -5n]], st1);
  const subr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(hdrr)], [sym("imm-i"), 248n]], tail(hdrr));
  const isr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), sub]], tail(subr));
  const brl = xaAirH2lFreshBlk(tail(isr));
  const __th_1 = tail(brl);
  const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(isr), head(brl), null, failBlk, null, src), __th_1);
  return xaAirH2lOpenBlk(head(brl), null, null, __th_2);
}

/**
 * Emit the fixnum-tag check on `i-op`, branching to `fail-blk` otherwise; returns the state positioned in the block
 * where it passed.
 */
export function xaAirH2lEmitFixGuard(iOp: unknown, failBlk: unknown, src: unknown, st: unknown): unknown {
  const wir = xaAirH2lEmitFresh("i64", "l.val.bits", [iOp], st);
  const itr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wir)], [sym("imm-i"), 7n]], tail(wir));
  const ifr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(itr)], [sym("imm-i"), 0n]], tail(itr));
  const bri = xaAirH2lFreshBlk(tail(ifr));
  const __th_1 = tail(bri);
  const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ifr), head(bri), null, failBlk, null, src), __th_1);
  return xaAirH2lOpenBlk(head(bri), null, null, __th_2);
}

/** Continue in a fresh block after a successful runtime guard, or branch to the shared fallback. */
export function xaAirH2lGuard(cmp: unknown, args: unknown, fail: unknown, src: unknown, st: unknown): unknown {
  const test = xaAirH2lEmitFresh("b1", cmp, args, st);
  const next = xaAirH2lFreshBlk(tail(test));
  const __th_1 = tail(next);
  const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(test), head(next), null, fail, null, src), __th_1);
  return xaAirH2lOpenBlk(head(next), null, null, __th_2);
}

/**
 * Guard an inline FFI base pointer (and optional byte offset) as fixnums with `wp > 0` (and `wp + wo > 0`),
 * branching to `fail` on any edge case and returning `(cons ptr-var st)` in the open fast block.
 */
// local
function xaAirH2lEmitFfiPtrGuard(pOp: unknown, offOp: unknown, kp: unknown, koff: unknown, fail: unknown, src: unknown, st: unknown): unknown {
  const s0 = (al_truthy(kp) ? st : xaAirH2lEmitFixGuard(pOp, fail, src, st));
  const wpr = xaAirH2lEmitFresh("i64", "l.val.bits", [pOp], s0);
  const s1 = xaAirH2lGuard("l.gt", [[sym("var"), head(wpr)], [sym("imm-i"), 0n]], fail, src, tail(wpr));
  if ((offOp === null)) {
    const sr = xaAirH2lEmitFresh("i64", "l.shr", [[sym("var"), head(wpr)], [sym("imm-i"), 3n]], s1);
    return xaAirH2lEmitFreshAttrs("ptr", "l.i64.to.ptr", [[sym("var"), head(sr)]], [["cap", "ffi"]], tail(sr));
  } else {
    const s2 = (al_truthy(koff) ? s1 : xaAirH2lEmitFixGuard(offOp, fail, src, s1));
    const wor = xaAirH2lEmitFresh("i64", "l.val.bits", [offOp], s2);
    const sumr = xaAirH2lEmitFresh("i64", "l.add", [[sym("var"), head(wpr)], [sym("var"), head(wor)]], tail(wor));
    const s3 = xaAirH2lGuard("l.gt", [[sym("var"), head(sumr)], [sym("imm-i"), 0n]], fail, src, tail(sumr));
    const sr = xaAirH2lEmitFresh("i64", "l.shr", [[sym("var"), head(sumr)], [sym("imm-i"), 3n]], s3);
    return xaAirH2lEmitFreshAttrs("ptr", "l.i64.to.ptr", [[sym("var"), head(sr)]], [["cap", "ffi"]], tail(sr));
  }
}

/**
 * Guard inline FFI base pointer and byte offset as fixnums with `wp > 0` and `wp + wo > 0`, returning
 * `(list base-ptr off-i64 st)` in the open fast block so LICM hoists `base-ptr` and `l.loadx`/`l.storex` fold constants.
 */
// local
function xaAirH2lEmitFfiBaseOff(pOp: unknown, offOp: unknown, kp: unknown, koff: unknown, fail: unknown, src: unknown, st: unknown): unknown {
  const s0 = (al_truthy(kp) ? st : xaAirH2lEmitFixGuard(pOp, fail, src, st));
  const wpr = xaAirH2lEmitFresh("i64", "l.val.bits", [pOp], s0);
  const s1 = xaAirH2lGuard("l.gt", [[sym("var"), head(wpr)], [sym("imm-i"), 0n]], fail, src, tail(wpr));
  const s2 = (al_truthy(koff) ? s1 : xaAirH2lEmitFixGuard(offOp, fail, src, s1));
  const wor = xaAirH2lEmitFresh("i64", "l.val.bits", [offOp], s2);
  const sumr = xaAirH2lEmitFresh("i64", "l.add", [[sym("var"), head(wpr)], [sym("var"), head(wor)]], tail(wor));
  const s3 = xaAirH2lGuard("l.gt", [[sym("var"), head(sumr)], [sym("imm-i"), 0n]], fail, src, tail(sumr));
  const br = xaAirH2lEmitFresh("i64", "l.shr", [[sym("var"), head(wpr)], [sym("imm-i"), 3n]], s3);
  const pr = xaAirH2lEmitFreshAttrs("ptr", "l.i64.to.ptr", [[sym("var"), head(br)]], [["cap", "ffi"]], tail(br));
  const or1 = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(wor)], [sym("imm-i"), 3n]], tail(pr));
  return [head(pr), head(or1), tail(or1)];
}

/** True for an `ffi-read-f64` / `ffi-read-f32` call lowered inline to an unboxed `f64` join. */
export function xaAirH2lFfiF64ReadP(cname: unknown, args: unknown, valtbl: unknown): unknown {
  return (
    (al_equal(cname, "rt_ffi_read_f64") || al_equal(cname, "rt_ffi_read_f32")) &&
    (
      al_bool((xaListLen(args) === 3n)) &&
      (
        al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
        al_equal(xaAirVOpType(nth(2n, args), valtbl), "val")
      )
    )
  );
}

/** True for an `ffi-write-f64` / `ffi-write-f32` call lowered inline as an unboxed `f64` consumer. */
export function xaAirH2lFfiF64WriteP(cname: unknown, args: unknown, valtbl: unknown): unknown {
  return (
    (al_equal(cname, "rt_ffi_write_f64") || al_equal(cname, "rt_ffi_write_f32")) &&
    (
      al_bool((xaListLen(args) === 4n)) &&
      (
        al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
        (
          al_equal(xaAirVOpType(nth(2n, args), valtbl), "val") &&
          al_equal(xaAirVOpType(nth(3n, args), valtbl), "val")
        )
      )
    )
  );
}

/** True for an `ffi-f64-dot-ptr` call lowered through `rt_ffi_f64_dot_ptr_u` to an unboxed `f64`. */
export function xaAirH2lFfiF64DotP(cname: unknown, args: unknown, dst: unknown, valtbl: unknown): unknown {
  return (
    al_bool((!(dst === null))) &&
    (
      al_equal(cname, "rt_ffi_f64_dot_ptr") &&
      (
        al_bool((xaListLen(args) === 4n)) &&
        (
          al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
          (
            al_equal(xaAirVOpType(nth(2n, args), valtbl), "val") &&
            al_equal(xaAirVOpType(nth(3n, args), valtbl), "val")
          )
        )
      )
    )
  );
}

/**
 * Lower `(ffi-read-f64 p off)` / `(ffi-read-f32 p off)` inline with canonical sandbox/address guards into an
 * unboxed `f64` join (`cvtss2sd`/`fcvt` widens f32), eliding heap boxing for f64 consumers.
 */
// local
function xaAirH2lEmitFfiF64Read(f32P: unknown, args: unknown, origArgs: unknown, valtbl: unknown, blocks: unknown, kmap: unknown, dst: unknown, facts: unknown, attrs: unknown, st0: unknown): unknown {
  const src = xaAirH2lStSrc(st0);
  const slow = xaAirH2lFreshBlk(st0);
  const fail = head(slow);
  const join = xaAirH2lFreshBlk(tail(slow));
  const sbm = xaAirH2lEmitFresh(
    "i64",
    "l.tc.load",
    [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
    tail(join)
  );
  const sbc = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(sbm)], [sym("imm-i"), 2n]], tail(sbm));
  const sbo = xaAirH2lFreshBlk(tail(sbc));
  const s0 = (() => {
    const __th_1 = tail(sbo);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(sbc), fail, null, head(sbo), null, src), __th_1);
    return xaAirH2lOpenBlk(head(sbo), null, null, __th_2);
  })();
  const kp = xaAirH2lArgFixP(1n, null, origArgs, args, kmap, valtbl, blocks);
  const koff = xaAirH2lArgFixP(2n, null, origArgs, args, kmap, valtbl, blocks);
  const bo = xaAirH2lEmitFfiBaseOff(nth(1n, args), nth(2n, args), kp, koff, fail, src, s0);
  const mty = (al_truthy(f32P) ? "f32" : "f64");
  const lr = xaAirH2lEmitFresh(
    mty,
    "l.loadx",
    [
      [sym("imm-type"), mty],
      [sym("var"), nth(0n, bo)],
      [sym("var"), nth(1n, bo)],
      [sym("imm-i"), 1n],
      [sym("imm-i"), 0n]
    ],
    nth(2n, bo)
  );
  const fr = (
    al_truthy(f32P)
      ? xaAirH2lEmitFresh("f64", "l.cvt.f64.f32", [[sym("var"), head(lr)]], tail(lr))
      : lr
  );
  const s1 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(join), [head(fr)], src), tail(fr));
  const s2 = xaAirH2lOpenBlk(fail, null, ["cold"], s1);
  const cattrs = ((attrs === null) ? [["cap", "ffi"]] : attrs);
  const cv = xaAirH2lEmitFreshAttrs("val", "call.rt", args, cattrs, s2);
  const uv = xaAirH2lEmitFresh(
    "f64",
    "call.rt",
    [[sym("imm-sym"), "rt_f64_unbox"], [sym("var"), head(cv)]],
    tail(cv)
  );
  const s3 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(join), [head(uv)], src), tail(uv));
  const fvr = xaAirH2lFreshVal(s3);
  const s4 = xaAirH2lOpenBlk(head(join), [[head(fvr), "f64", null]], null, tail(fvr));
  return tail(xaAirH2lBoxF64To(head(fvr), dst, facts, null, s4));
}

/**
 * Lower `(ffi-write-f64 p off v)` / `(ffi-write-f32 p off v)` inline, reading unboxed `f64` directly from
 * `f64-unbox-map` (re-boxing only on the cold fallback for sandbox/OOB/BigInt/non-f64 values).
 */
// local
function xaAirH2lEmitFfiF64Write(f32P: unknown, args: unknown, origArgs: unknown, valtbl: unknown, blocks: unknown, kmap: unknown, dst: unknown, attrs: unknown, st0: unknown): unknown {
  const xOp = nth(3n, args);
  const uvX = xaAirH2lLookupUnboxedF64(xOp, st0);
  const src = xaAirH2lStSrc(st0);
  const slow = xaAirH2lFreshBlk(st0);
  const fail = head(slow);
  const join = xaAirH2lFreshBlk(tail(slow));
  const sbm = xaAirH2lEmitFresh(
    "i64",
    "l.tc.load",
    [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
    tail(join)
  );
  const sbc = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(sbm)], [sym("imm-i"), 2n]], tail(sbm));
  const sbo = xaAirH2lFreshBlk(tail(sbc));
  const s0 = (() => {
    const __th_1 = tail(sbo);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(sbc), fail, null, head(sbo), null, src), __th_1);
    return xaAirH2lOpenBlk(head(sbo), null, null, __th_2);
  })();
  const kp = xaAirH2lArgFixP(1n, null, origArgs, args, kmap, valtbl, blocks);
  const koff = xaAirH2lArgFixP(2n, null, origArgs, args, kmap, valtbl, blocks);
  const bo = xaAirH2lEmitFfiBaseOff(nth(1n, args), nth(2n, args), kp, koff, fail, src, s0);
  const kx = ((!(uvX === null)) ? true : xaAirH2lArgKindP(3n, null, origArgs, args, kmap, "f64"));
  const fr = xaAirH2lUnboxF64Chk(xOp, kx, fail, src, nth(2n, bo));
  const lane = (
    al_truthy(f32P)
      ? xaAirH2lEmitFresh("f32", "l.cvt.f32.f64", [[sym("var"), head(fr)]], tail(fr))
      : fr
  );
  const mty = (al_truthy(f32P) ? "f32" : "f64");
  const s1 = xaAirH2lEmitFacts(
    null,
    "l.storex",
    [
      [sym("imm-type"), mty],
      [sym("var"), nth(0n, bo)],
      [sym("var"), nth(1n, bo)],
      [sym("imm-i"), 1n],
      [sym("imm-i"), 0n],
      [sym("var"), head(lane)]
    ],
    null,
    null,
    tail(lane)
  );
  const nr = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-nil")]], s1);
  const s2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(join), [head(nr)], src), tail(nr));
  const s3 = xaAirH2lOpenBlk(fail, null, ["cold"], s2);
  const cattrs = ((attrs === null) ? [["cap", "ffi"]] : attrs);
  const ret = (
    (!(uvX === null))
      ? (() => {
        const bx = xaAirH2lBoxF64To(uvX, null, null, null, s3);
        return xaAirH2lEmitFreshAttrs(
          "val",
          "call.rt",
          [nth(0n, args), nth(1n, args), nth(2n, args), [sym("var"), head(bx)]],
          cattrs,
          tail(bx)
        );
      })()
      : xaAirH2lEmitFreshAttrs("val", "call.rt", args, cattrs, s3)
  );
  const s4 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(join), [head(ret)], src), tail(ret));
  return xaAirH2lOpenBlk(head(join), [[dst, "val", null]], null, s4);
}

/** Lower `(ffi-f64-dot-ptr a b n)` through its zero-alloc raw-f64 entry `rt_ffi_f64_dot_ptr_u`. */
// local
function xaAirH2lEmitFfiF64Dot(args: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  const cattrs = ((attrs === null) ? [["cap", "ffi"]] : attrs);
  const ur = xaAirH2lEmitFreshAttrs(
    "f64",
    "call.rt",
    cons([sym("imm-sym"), "rt_ffi_f64_dot_ptr_u"], tail(args)),
    cattrs,
    st
  );
  return tail(xaAirH2lBoxF64To(head(ur), dst, facts, null, tail(ur)));
}

/**
 * Inline constant-length (`0 <= klen <= 64`) `ffi-memcpy` / `ffi-copy-at` into `l.memcpy` with canonical
 * `(tc.load sandbox == 2)` and address guards, falling back to the cold runtime routine on edge cases.
 */
// local
function xaAirH2lEmitFfiCopy(copyAtP: unknown, args: unknown, origArgs: unknown, klen: unknown, valtbl: unknown, blocks: unknown, kmap: unknown, dst: unknown, attrs: unknown, st0: unknown): unknown {
  const src = xaAirH2lStSrc(st0);
  const slow = xaAirH2lFreshBlk(st0);
  const fail = head(slow);
  const join = xaAirH2lFreshBlk(tail(slow));
  const sbm = xaAirH2lEmitFresh(
    "i64",
    "l.tc.load",
    [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
    tail(join)
  );
  const sbc = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(sbm)], [sym("imm-i"), 2n]], tail(sbm));
  const sbo = xaAirH2lFreshBlk(tail(sbc));
  const s0 = (() => {
    const __th_1 = tail(sbo);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(sbc), fail, null, head(sbo), null, src), __th_1);
    return xaAirH2lOpenBlk(head(sbo), null, null, __th_2);
  })();
  const kd = xaAirH2lArgFixP(1n, null, origArgs, args, kmap, valtbl, blocks);
  const kdo = (al_truthy(copyAtP) ? xaAirH2lArgFixP(2n, null, origArgs, args, kmap, valtbl, blocks) : null);
  const ks = xaAirH2lArgFixP((al_truthy(copyAtP) ? 3n : 2n), null, origArgs, args, kmap, valtbl, blocks);
  const kso = (al_truthy(copyAtP) ? xaAirH2lArgFixP(4n, null, origArgs, args, kmap, valtbl, blocks) : null);
  const dr = xaAirH2lEmitFfiPtrGuard(nth(1n, args), (al_truthy(copyAtP) ? nth(2n, args) : null), kd, kdo, fail, src, s0);
  const sr = xaAirH2lEmitFfiPtrGuard(nth((al_truthy(copyAtP) ? 3n : 2n), args), (al_truthy(copyAtP) ? nth(4n, args) : null), ks, kso, fail, src, tail(dr));
  const s1 = (
    (klen > 0n)
      ? xaAirH2lEmitFacts(
        null,
        "l.memcpy",
        [[sym("var"), head(dr)], [sym("var"), head(sr)], [sym("imm-i"), klen]],
        null,
        null,
        tail(sr)
      )
      : tail(sr)
  );
  const res = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-i"), klen]], s1);
  const s2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(join), [head(res)], src), tail(res));
  const s3 = xaAirH2lOpenBlk(fail, null, ["cold"], s2);
  const ret = xaAirH2lEmitFreshAttrs("val", "call.rt", args, ((attrs === null) ? [["cap", "ffi"]] : attrs), s3);
  const s4 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(join), [head(ret)], src), tail(ret));
  return xaAirH2lOpenBlk(head(join), [[dst, "val", null]], null, s4);
}

/**
 * Inline certified affine `strbuf-push-byte!` updates for writable builders with spare capacity (the nursery or
 * current arena, or old space outside arenas: `xa-air-h2l-word-owner-guard`, the test the runtime appends apply).
 * Frozen, full, sandboxed, and ill-typed calls branch to the cold `rt_fbip_strbuf_push_byte` slow path. The byte's
 * fixnum check (skipped when `kf` proves it) comes first and the builder's tag and subtag guards are skipped when
 * `ksb` proves it a builder, so the sandbox check heads the checks the writable-flag pass (xa-air-opt-pwf-fn) elides.
 */
// local
function xaAirH2lEmitStrbufPushByte(args: unknown, kf: unknown, ksb: unknown, dst: unknown, st: unknown): unknown {
  const sbOp = nth(1n, args);
  const bOp = nth(2n, args);
  const src = xaAirH2lStSrc(st);
  const slow = xaAirH2lFreshBlk(st);
  const fail = head(slow);
  const join = xaAirH2lFreshBlk(tail(slow));
  const sf = (al_truthy(kf) ? tail(join) : xaAirH2lEmitFixGuard(bOp, fail, src, tail(join)));
  const sbm = xaAirH2lEmitFresh("i64", "l.tc.load", [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]], sf);
  const s0 = xaAirH2lGuard("l.ne", [[sym("var"), head(sbm)], [sym("imm-i"), 2n]], fail, src, tail(sbm));
  const s2 = (al_truthy(ksb) ? s0 : xaAirH2lEmitSubtagGuard(sbOp, 208n, fail, src, s0));
  const s3 = xaAirH2lWordOwnerGuard(sbOp, fail, src, s2);
  const nr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], sbOp, [sym("imm-i"), 3n]], s3);
  const capr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], sbOp, [sym("imm-i"), 11n]], tail(nr));
  const s4 = xaAirH2lGuard("l.ult", [[sym("var"), head(nr)], [sym("var"), head(capr)]], fail, src, tail(capr));
  const bw = xaAirH2lEmitFresh("i64", "l.val.bits", [bOp], s4);
  const raw = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(bw)], [sym("imm-i"), 3n]], tail(bw));
  const b8 = xaAirH2lEmitFresh("i8", "l.trunc", [[sym("imm-type"), "i8"], [sym("var"), head(raw)]], tail(raw));
  const s5 = xaAirH2lEmitFacts(
    null,
    "l.storex",
    [
      [sym("imm-type"), "i8"],
      sbOp,
      [sym("var"), head(nr)],
      [sym("imm-i"), 1n],
      [sym("imm-i"), 19n],
      [sym("var"), head(b8)]
    ],
    null,
    null,
    tail(b8)
  );
  const n1 = xaAirH2lEmitFresh("i64", "l.add", [[sym("var"), head(nr)], [sym("imm-i"), 1n]], s5);
  const s6 = xaAirH2lEmitFacts(
    null,
    "l.store",
    [[sym("imm-type"), "i64"], sbOp, [sym("imm-i"), 3n], [sym("var"), head(n1)]],
    null,
    null,
    tail(n1)
  );
  const s7 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(join), [xaAirVOpArg1(sbOp)], src), s6);
  const s8 = xaAirH2lOpenBlk(fail, null, ["cold"], s7);
  const ret = xaAirH2lEmitFresh("val", "call.rt", args, s8);
  const s9 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(join), [head(ret)], src), tail(ret));
  return xaAirH2lOpenBlk(head(join), [[dst, "val", null]], null, s9);
}

/**
 * Lower a length read whose exact value a dominating fact proved (a `len == N` guard edge, or an
 * `h.vec.new` of `N` elements) as that fixnum constant: no header load at all. Alien vectors never change
 * length, so the fact holds for every later read of the same value.
 */
export function xaAirH2lEmitConstLen(nlen: unknown, dst: unknown, st: unknown): unknown {
  return xaAirH2lEmitDst(dst, "val", "h.const", [[sym("imm-i"), nlen]], null, st);
}

/**
 * Lower the length of a typed vector or map (`rt_b_len` on a known one, `rt_b_i64_vec_len`, `rt_b_f64_vec_len`) inline
 * as the element count at +3, the runtime's own formula. Unless `known`, the tag-5/subtag-`sub` check comes first and a
 * mismatch calls `rtn` (cold) for its result or error.
 */
export function xaAirH2lEmitTvecLen(xOp: unknown, sub: unknown, known: unknown, rtn: unknown, dst: unknown, st: unknown): unknown {
  if (al_truthy(known)) {
    const lr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], xOp, [sym("imm-i"), 3n]], st);
    const shr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(lr)], [sym("imm-i"), 3n]], tail(lr));
    return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(shr)]], [["tag0", true]], tail(shr));
  } else {
    const src = xaAirH2lStSrc(st);
    const brs = xaAirH2lFreshBlk(st);
    const sblk = head(brs);
    const brj = xaAirH2lFreshBlk(tail(brs));
    const jblk = head(brj);
    const st1 = xaAirH2lEmitSubtagGuard(xOp, sub, sblk, src, tail(brj));
    const lr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], xOp, [sym("imm-i"), 3n]], st1);
    const shr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(lr)], [sym("imm-i"), 3n]], tail(lr));
    const fwr = xaAirH2lEmitFreshAttrs("val", "l.fix.word", [[sym("var"), head(shr)]], [["tag0", true]], tail(shr));
    const st2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fwr)], src), tail(fwr));
    const st3 = xaAirH2lOpenBlk(sblk, null, ["cold"], st2);
    const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), rtn], xOp], st3);
    const st4 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(svr)], src), tail(svr));
    return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st4);
  }
}

/**
 * True when argument `j` of an instruction is known to have `kind`: its `kJ` attribute value `ak`, or the kind map
 * entry of the operand before or after substitution.
 */
export function xaAirH2lArgKindP(j: unknown, ak: unknown, origArgs: unknown, args: unknown, kmap: unknown, kind: unknown): unknown {
  return (
    al_equal(ak, kind)
      ? true
      : al_or(
        ((j < xaListLen(origArgs)) ? xaAirH2lOpIsKindP(nth(j, origArgs), kmap, kind) : null),
        () => ((j < xaListLen(args)) ? xaAirH2lOpIsKindP(nth(j, args), kmap, kind) : null)
      )
  );
}

/** Header subtag of a typed vector or map kind whose length `rt_b_len` reads at +3, else nil. */
export function xaAirH2lTlenSubtag(k: unknown): unknown {
  if (al_equal(k, "i64-vec")) {
    return 136n;
  } else if (al_equal(k, "f64-vec")) {
    return 56n;
  } else if (al_equal(k, "f32-vec")) {
    return 88n;
  } else if (al_equal(k, "i32-vec")) {
    return 184n;
  } else if (al_equal(k, "u8-vec")) {
    return 248n;
  } else if (al_equal(k, "map")) {
    return 168n;
  } else {
    return null;
  }
}

/** Proven typed vector or map kind (`xa-air-h2l-tlen-subtag`) of argument `j`, else nil. */
export function xaAirH2lArgTlenKind(j: unknown, ak: unknown, origArgs: unknown, args: unknown, kmap: unknown): unknown {
  const oa = ((j < xaListLen(origArgs)) ? nth(j, origArgs) : null);
  const a = ((j < xaListLen(args)) ? nth(j, args) : null);
  const ko = (
    ((!(oa === null)) && al_eq(xaAirVOpTag(oa), sym("var")))
      ? xaSbGetVal(xaAirVOpArg1(oa), kmap)
      : null
  );
  const ka = (
    ((!(a === null)) && al_eq(xaAirVOpTag(a), sym("var")))
      ? xaSbGetVal(xaAirVOpArg1(a), kmap)
      : null
  );
  if ((!(xaAirH2lTlenSubtag(ak) === null))) {
    return ak;
  } else if ((!(xaAirH2lTlenSubtag(ko) === null))) {
    return ko;
  } else if ((!(xaAirH2lTlenSubtag(ka) === null))) {
    return ka;
  } else {
    return null;
  }
}

/**
 * Lower `(nth k lst)` for a constant 0 <= k <= 3 inline: k pair-guarded cdr steps then a pair-guarded car, any
 * non-pair yielding nil, exactly rt_b_nth's walk for a non-negative fixnum index; no allocation or call.
 */
export function xaAirH2lEmitNth(k: unknown, lstOp: unknown, dst: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const brn = xaAirH2lFreshBlk(st);
  const nblk = head(brn);
  const brj = xaAirH2lFreshBlk(tail(brn));
  const jblk = head(brj);
  const r = xaAirH2lNthSteps(k, lstOp, nblk, src, tail(brj));
  const lr = xaAirH2lEmitFresh("val", "l.load", [[sym("imm-type"), "val"], head(r), [sym("imm-i"), 7n]], tail(r));
  const st1 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(lr)], src), tail(lr));
  const st2 = xaAirH2lOpenBlk(nblk, null, null, st1);
  const rnr = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-nil")]], st2);
  const __th_1 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(rnr)], src), tail(rnr));
  return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, __th_1);
}

/**
 * Emit the pair guard on `cur-op` (a non-pair jumps to `nblk`) and, while `k` > 0, a cdr step; returns the operand
 * known to be a pair, with the state positioned after its guard.
 */
export function xaAirH2lNthSteps(k: unknown, curOp: unknown, nblk: unknown, src: unknown, st: unknown): unknown {
  const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [curOp], st);
  const tgr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
  const ipr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 1n]], tail(tgr));
  const brp = xaAirH2lFreshBlk(tail(ipr));
  const st1 = (() => {
    const __th_1 = tail(brp);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ipr), head(brp), null, nblk, null, src), __th_1);
    return xaAirH2lOpenBlk(head(brp), null, null, __th_2);
  })();
  if ((k === 0n)) {
    return cons(curOp, st1);
  } else {
    const dr = xaAirH2lEmitFresh("val", "l.load", [[sym("imm-type"), "val"], curOp, [sym("imm-i"), 15n]], st1);
    return xaAirH2lNthSteps(al_wrap((k - 1n)), [sym("var"), head(dr)], nblk, src, tail(dr));
  }
}

/**
 * Inline vec.new / vec.len / vec.ref / str.len / str.byte
 * Emit sequential `l.store` instructions writing vector element operands at byte offsets `16 + 8*i`.
 */
export function xaAirH2lStoreVecElems(p: unknown, elems: unknown, idx: unknown, st: unknown): unknown {
  if ((elems === null)) {
    return st;
  } else {
    const st1 = xaAirH2lEmit(
      null,
      "l.store",
      [
        [sym("imm-type"), "val"],
        [sym("var"), p],
        [sym("imm-i"), al_wrap((16n + al_wrap((idx * 8n))))],
        head(elems)
      ],
      null,
      st
    );
    return xaAirH2lStoreVecElems(p, tail(elems), al_wrap((idx + 1n)), st1);
  }
}

/**
 * Lower small `h.vec.new` (<= 12 elems) inline via `l.alloc` (subtag 104), length store at offset 8,
 * element stores, and tag 5.
 */
export function xaAirH2lEmitVecNew(args: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  const n = xaListLen(args);
  const totb = al_wrap((16n + al_wrap((n * 8n))));
  const hdr = al_wrap((al_wrap((totb * 256n)) + 104n));
  const pr = xaAirH2lEmitFresh("ptr", "l.alloc", [[sym("imm-i"), totb], [sym("imm-i"), hdr]], st);
  const p = head(pr);
  const __th_1 = xaAirH2lEmit(
    null,
    "l.store",
    [[sym("imm-type"), "i64"], [sym("var"), p], [sym("imm-i"), 8n], [sym("imm-i"), n]],
    null,
    tail(pr)
  );
  const __th_2 = xaAirH2lStoreVecElems(p, args, 0n, __th_1);
  return xaAirH2lEmitFacts(
    [[dst, "val"]],
    "l.tag",
    [[sym("var"), p], [sym("imm-i"), 5n]],
    facts,
    attrs,
    __th_2
  );
}

/**
 * Lower `rt_b_numberp` inline as `(tag == 0 || tag == 6)` (fixnum or bigint, excluding f64) into a
 * boolean `val` via `l.select` so AIR-L jump-threading eliminates the select in branch positions.
 */
export function xaAirH2lEmitNumberp(xOp: unknown, dst: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], st);
  const tr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
  const tg = head(tr);
  const f0r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), tg], [sym("imm-i"), 0n]], tail(tr));
  const is0 = head(f0r);
  const br6 = xaAirH2lFreshBlk(tail(f0r));
  const b6 = head(br6);
  const brj = xaAirH2lFreshBlk(tail(br6));
  const jblk = head(brj);
  const st1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(is0, jblk, [is0], b6, null, src), tail(brj));
  const st2 = xaAirH2lOpenBlk(b6, null, null, st1);
  const f6r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), tg], [sym("imm-i"), 6n]], st2);
  const st3 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(f6r)], src), tail(f6r));
  const vr = xaAirH2lFreshVal(st3);
  const rv = head(vr);
  const st4 = xaAirH2lOpenBlk(jblk, [[rv, "b1", null]], null, tail(vr));
  const tvr = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-t")]], st4);
  const nvr = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-nil")]], tail(tvr));
  return xaAirH2lEmitDst(
    dst,
    "val",
    "l.select",
    [[sym("var"), rv], [sym("var"), head(tvr)], [sym("var"), head(nvr)]],
    null,
    tail(nvr)
  );
}

/**
 * Lower `h.vec.len` inline for known `h.vec.new` (direct load), known `vec` (subtag 104 vs raw-struct
 * 120/152 with zero runtime fallback), or general values falling back to `rt_b_vec_len`. A raw struct's length is its
 * header size minus 8 (a multiple of 8, so already the tagged fixnum), but only the backend's `and -8` of an untagged
 * `l.fix.word` shows that to the MIR verifier (no `tag0`): kept in a callee-saved GC root across a call, a
 * `tag0`-trusted size fails R1 there (a newtype over a vector reaches these paths).
 */
export function xaAirH2lEmitVecLen(vOp: unknown, dst: unknown, knownVecNew: unknown, knownVec: unknown, st: unknown): unknown {
  if (al_truthy(knownVecNew)) {
    const lr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], vOp, [sym("imm-i"), 3n]], st);
    const shr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(lr)], [sym("imm-i"), 3n]], tail(lr));
    return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(shr)]], [["tag0", true]], tail(shr));
  } else if (al_truthy(knownVec)) {
    const src = xaAirH2lStSrc(st);
    const hr = xaAirH2lVsHdr(vOp, st);
    const isr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(hr)], [sym("imm-i"), 104n]], tail(hr));
    const brf = xaAirH2lFreshBlk(tail(isr));
    const fblk = head(brf);
    const brrb = xaAirH2lFreshBlk(tail(brf));
    const rblk = head(brrb);
    const brj = xaAirH2lFreshBlk(tail(brrb));
    const jblk = head(brj);
    const st1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(isr), fblk, null, rblk, null, src), tail(brj));
    const st2 = xaAirH2lOpenBlk(fblk, null, null, st1);
    const lr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], vOp, [sym("imm-i"), 3n]], st2);
    const shr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(lr)], [sym("imm-i"), 3n]], tail(lr));
    const fwr = xaAirH2lEmitFreshAttrs("val", "l.fix.word", [[sym("var"), head(shr)]], [["tag0", true]], tail(shr));
    const st3 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fwr)], src), tail(fwr));
    const st4 = xaAirH2lOpenBlk(rblk, null, ["cold"], st3);
    const hdrr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], vOp, [sym("imm-i"), -5n]], st4);
    const szr = xaAirH2lEmitFresh("i64", "l.shr", [[sym("var"), head(hdrr)], [sym("imm-i"), 8n]], tail(hdrr));
    const sub8 = xaAirH2lEmitFresh("i64", "l.sub", [[sym("var"), head(szr)], [sym("imm-i"), 8n]], tail(szr));
    const fwr0 = xaAirH2lEmitFresh("val", "l.fix.word", [[sym("var"), head(sub8)]], tail(sub8));
    const st5 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fwr0)], src), tail(fwr0));
    return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st5);
  } else {
    const src = xaAirH2lStSrc(st);
    const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [vOp], st);
    const tgr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
    const i5r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 5n]], tail(tgr));
    const brh = xaAirH2lFreshBlk(tail(i5r));
    const hblk = head(brh);
    const brr = xaAirH2lFreshBlk(tail(brh));
    const rcblk = head(brr);
    const brr2 = xaAirH2lFreshBlk(tail(brr));
    const rc2blk = head(brr2);
    const brrb = xaAirH2lFreshBlk(tail(brr2));
    const rblk = head(brrb);
    const brf = xaAirH2lFreshBlk(tail(brrb));
    const fblk = head(brf);
    const brs = xaAirH2lFreshBlk(tail(brf));
    const sblk = head(brs);
    const brj = xaAirH2lFreshBlk(tail(brs));
    const jblk = head(brj);
    const st1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(i5r), hblk, null, sblk, null, src), tail(brj));
    const st2 = xaAirH2lOpenBlk(hblk, null, null, st1);
    const hdrr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], vOp, [sym("imm-i"), -5n]], st2);
    const subr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(hdrr)], [sym("imm-i"), 248n]], tail(hdrr));
    const isr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 104n]], tail(subr));
    const st2a = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(isr), fblk, null, rcblk, null, src), tail(isr));
    const st2b = xaAirH2lOpenBlk(rcblk, null, null, st2a);
    const i120r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 120n]], st2b);
    const st2b2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(i120r), rblk, null, rc2blk, null, src), tail(i120r));
    const st2b3 = xaAirH2lOpenBlk(rc2blk, null, null, st2b2);
    const i152r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 152n]], st2b3);
    const st2c = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(i152r), rblk, null, sblk, null, src), tail(i152r));
    const st2d = xaAirH2lOpenBlk(rblk, null, null, st2c);
    const szr = xaAirH2lEmitFresh("i64", "l.shr", [[sym("var"), head(hdrr)], [sym("imm-i"), 8n]], st2d);
    const sub8 = xaAirH2lEmitFresh("i64", "l.sub", [[sym("var"), head(szr)], [sym("imm-i"), 8n]], tail(szr));
    const fwr0 = xaAirH2lEmitFresh("val", "l.fix.word", [[sym("var"), head(sub8)]], tail(sub8));
    const st3 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fwr0)], src), tail(fwr0));
    const st4 = xaAirH2lOpenBlk(fblk, null, null, st3);
    const lr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], vOp, [sym("imm-i"), 3n]], st4);
    const shr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(lr)], [sym("imm-i"), 3n]], tail(lr));
    const fwr = xaAirH2lEmitFreshAttrs("val", "l.fix.word", [[sym("var"), head(shr)]], [["tag0", true]], tail(shr));
    const st5 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fwr)], src), tail(fwr));
    const st6 = xaAirH2lOpenBlk(sblk, null, ["cold"], st5);
    const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), "rt_b_vec_len"], vOp], st6);
    const st7 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(svr)], src), tail(svr));
    return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st7);
  }
}

/**
 * Re-box an unboxed `i64` index operand as a tagged fixnum `val` for slow-path runtime calls, clamping
 * overflowing indices out of bounds.
 */
export function xaAirH2lBoxI64Idx(idxOp: unknown, st: unknown): unknown {
  if (al_eq(xaAirVOpTag(idxOp), sym("imm-i"))) {
    const n = xaAirVOpArg1(idxOp);
    const sn = ((numberp(n) && (!f64p(n)) && al_truthy(xaAirLFixnumFits(n))) ? n : 1152921504606846975n);
    const cr = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-i"), sn]], st);
    return cons([sym("var"), head(cr)], tail(cr));
  } else {
    const shvr = xaAirH2lFreshVal(st);
    const ovvr = xaAirH2lFreshVal(tail(shvr));
    const st1 = xaAirH2lEmit(
      [[head(shvr), "i64"], [head(ovvr), "b1"]],
      "l.mul.ovf",
      [idxOp, [sym("imm-i"), 8n]],
      null,
      tail(ovvr)
    );
    const selr = xaAirH2lEmitFresh(
      "i64",
      "l.select",
      [[sym("var"), head(ovvr)], [sym("imm-i"), 9223372036854775800n], [sym("var"), head(shvr)]],
      st1
    );
    const fwr = xaAirH2lEmitFreshAttrs(
      "val",
      "l.fix.word",
      [[sym("var"), head(selr)]],
      [["tag0", true]],
      tail(selr)
    );
    return cons([sym("var"), head(fwr)], tail(fwr));
  }
}

/**
 * True when `idx-op` is a proven non-negative fixnum (constant `>= 0` or `(range lo hi)` fact with `lo >= 0`),
 * so any OOB `vec-ref` on plain subtag-104 `vec` is always a fatal `bounds` trap with zero `rt_b_vec_ref` call.
 */
// local
function xaAirH2lFactsNonnegP(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "range") &&
    pairp(tail(head(fs))) &&
    numberp(nth(1n, head(fs))) &&
    (!(f64p(nth(1n, head(fs))))) &&
    (nth(1n, head(fs)) >= 0n))) {
    return true;
  } else {
    return xaAirH2lFactsNonnegP(tail(fs));
  }
}

/**
 * If `v-op` is defined by `(h.const (data NAME))` referencing a static subtag-104 `vec` literal in `data-map`,
 * returns `(cons vlen all-fix-p)`, else nil.
 */
// local
function xaAirH2lConstVecInfo(vOp: unknown, valtbl: unknown, blocks: unknown, st: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(vOp), sym("var"))))) {
    return null;
  } else {
    const ve = xaAirVValEntry(xaAirVOpArg1(vOp), valtbl);
    if (((ve === null) || (!(al_equal(al_str(nth(5n, ve)), "h.const"))))) {
      return null;
    } else {
      const ins = xaAirVInstAt(xaAirBlkInsts(al_vec_ref(blocks, nth(3n, ve))), nth(4n, ve));
      const args = xaAirInstArgs(ins);
      if ((!(pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-data"))))) {
        return null;
      } else {
        const dn = al_str(xaAirVOpArg1(head(args)));
        const dm = xaAirH2lStDkmap(st);
        const vl = xaSbGetVal(("$vl:" + dn), dm);
        if ((vl === null)) {
          return null;
        } else {
          return cons(vl, al_bool((!(xaSbGetVal(("$vf:" + dn), dm) === null))));
        }
      }
    }
  }
}

/** True when `idx-op` is produced by `h.str.byte` (always a fixnum byte in `0..255`). */
// local
function xaAirH2lStrByteIdxP(idxOp: unknown, valtbl: unknown): unknown {
  return (
    al_eq(xaAirVOpTag(idxOp), sym("var"))
      ? (() => {
        const ve = xaAirVValEntry(xaAirVOpArg1(idxOp), valtbl);
        return (al_bool((!(ve === null))) && al_equal(al_str(nth(5n, ve)), "h.str.byte"));
      })()
      : null
  );
}

/** True when `idx-op` carries a proven non-negative range fact, is produced by `h.str.byte`, or is a non-negative const. */
// local
function xaAirH2lIdxNonnegP(idxOp: unknown, constK: unknown, valtbl: unknown): unknown {
  return (
    (!(constK === null))
      ? true
      : al_or(
        xaAirH2lStrByteIdxP(idxOp, valtbl),
        () => (
          al_eq(xaAirVOpTag(idxOp), sym("var"))
            ? xaAirH2lFactsNonnegP(xaAirVValFacts(xaAirVOpArg1(idxOp), valtbl))
            : null
        )
      )
  );
}

/**
 * Lower `h.vec.ref` into inline tag/subtag/bounds checks and `l.load`/`l.loadx` (emitting a single `l.load`/`l.loadx`
 * with zero extra blocks when known plain subtag-104 vec + proven in-bounds index, skipping tag-5 checks when
 * `known-vec`, trapping `bounds` directly for proven non-negative OOB, and omitting cold `rt_b_vec_ref` when unreachable).
 */
export function xaAirH2lEmitVecRef(vOp: unknown, idxOp: unknown, isI64Idx: unknown, knownFixIdx: unknown, nonnegIdx: unknown, knownVecNew: unknown, knownVec: unknown, constK: unknown, cviInb: unknown, cviFix: unknown, dst: unknown, st: unknown): unknown {
  const inb = (
    al_truthy(cviInb)
      ? cviInb
      : (((!(constK === null)) || (!al_truthy(isI64Idx))) ? xaAirH2lVsInbP(dst, st) : null)
  );
  const efacts = (al_truthy(cviFix) ? ["fix"] : null);
  if ((al_truthy(knownVecNew) && al_truthy(inb) && (!(constK === null)))) {
    return xaAirH2lEmitFacts(
      [[dst, "val"]],
      "l.load",
      [[sym("imm-type"), "val"], vOp, [sym("imm-i"), (11n + (8n * constK))]],
      efacts,
      null,
      st
    );
  } else if ((al_truthy(knownVecNew) && al_truthy(inb) && (al_truthy(isI64Idx) || al_truthy(knownFixIdx)))) {
    const uir = (
      al_truthy(isI64Idx)
        ? cons(idxOp, st)
        : (() => {
          const wir = xaAirH2lEmitFresh("i64", "l.val.bits", [idxOp], st);
          return cons([sym("var"), head(wir)], tail(wir));
        })()
    );
    return xaAirH2lEmitFacts(
      [[dst, "val"]],
      "l.loadx",
      [
        [sym("imm-type"), "val"],
        vOp,
        head(uir),
        [sym("imm-i"), (al_truthy(isI64Idx) ? 8n : 1n)],
        [sym("imm-i"), 11n]
      ],
      efacts,
      null,
      tail(uir)
    );
  } else {
    const src = xaAirH2lStSrc(st);
    const hasConstK = al_bool((!(constK === null)));
    const idxKnown = (al_truthy(isI64Idx) ? isI64Idx : (al_truthy(knownFixIdx) ? knownFixIdx : hasConstK));
    const nnTrap = (al_truthy(nonnegIdx) ? idxKnown : null);
    const noSblk = al_or(
      (al_truthy(knownVecNew) ? nnTrap : null),
      () => (al_truthy(knownVec) ? (al_truthy(hasConstK) ? al_bool((constK === 0n)) : null) : null)
    );
    const brf = xaAirH2lFreshBlk(st);
    const fblk = head(brf);
    const brs = (al_truthy(noSblk) ? cons(null, tail(brf)) : xaAirH2lFreshBlk(tail(brf)));
    const sblk = head(brs);
    const brj = xaAirH2lFreshBlk(tail(brs));
    const jblk = head(brj);
    const st1 = tail(brj);
    const st4 = (al_truthy(knownVecNew) ? (
      al_truthy(idxKnown)
        ? st1
        : (() => {
          const brl = xaAirH2lFreshBlk(st1);
          const lblk = head(brl);
          const wir = xaAirH2lEmitFresh("i64", "l.val.bits", [idxOp], tail(brl));
          const itr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wir)], [sym("imm-i"), 7n]], tail(wir));
          const ifr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(itr)], [sym("imm-i"), 0n]], tail(itr));
          const s0 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ifr), lblk, null, sblk, null, src), tail(ifr));
          return xaAirH2lOpenBlk(lblk, null, null, s0);
        })()
    ) : (al_truthy(knownVec) ? (() => {
      const brl = xaAirH2lFreshBlk(st1);
      const lblk = head(brl);
      const hr = xaAirH2lVsHdr(vOp, tail(brl));
      const isr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(hr)], [sym("imm-i"), 104n]], tail(hr));
      const s2 = ((al_truthy(hasConstK) && (constK === 0n)) ? (() => {
        const br0 = xaAirH2lFreshBlk(tail(isr));
        const r0blk = head(br0);
        const s2a = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(isr), lblk, null, r0blk, null, src), tail(br0));
        const s2d = xaAirH2lOpenBlk(r0blk, null, ["cold"], s2a);
        const er0 = xaAirH2lEmitFresh("val", "l.load", [[sym("imm-type"), "val"], vOp, [sym("imm-i"), 3n]], s2d);
        return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(er0)], src), tail(er0));
      })() : (al_truthy(idxKnown) ? xaAirH2lCloseBlk(xaAirH2lBrTerm(head(isr), lblk, null, sblk, null, src), tail(isr)) : (() => {
        const brix = xaAirH2lFreshBlk(tail(isr));
        const ixblk = head(brix);
        const s2a = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(isr), ixblk, null, sblk, null, src), tail(brix));
        const s2b = xaAirH2lOpenBlk(ixblk, null, null, s2a);
        const wir = xaAirH2lEmitFresh("i64", "l.val.bits", [idxOp], s2b);
        const itr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wir)], [sym("imm-i"), 7n]], tail(wir));
        const ifr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(itr)], [sym("imm-i"), 0n]], tail(itr));
        return xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ifr), lblk, null, sblk, null, src), tail(ifr));
      })()));
      return xaAirH2lOpenBlk(lblk, null, null, s2);
    })() : (() => {
      const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [vOp], st1);
      const tgr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
      const i5r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 5n]], tail(tgr));
      const brh = xaAirH2lFreshBlk(tail(i5r));
      const hblk = head(brh);
      const brl = xaAirH2lFreshBlk(tail(brh));
      const lblk = head(brl);
      const s0 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(i5r), hblk, null, sblk, null, src), tail(brl));
      const s1 = xaAirH2lOpenBlk(hblk, null, null, s0);
      const hdrr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], vOp, [sym("imm-i"), -5n]], s1);
      const subr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(hdrr)], [sym("imm-i"), 248n]], tail(hdrr));
      const isr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 104n]], tail(subr));
      const s2 = ((al_truthy(hasConstK) && (constK === 0n)) ? (() => {
        const brr = xaAirH2lFreshBlk(tail(isr));
        const rchkBlk = head(brr);
        const brr2 = xaAirH2lFreshBlk(tail(brr));
        const rchk2Blk = head(brr2);
        const br0 = xaAirH2lFreshBlk(tail(brr2));
        const r0blk = head(br0);
        const s2a = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(isr), lblk, null, rchkBlk, null, src), tail(br0));
        const s2b = xaAirH2lOpenBlk(rchkBlk, null, null, s2a);
        const i120r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 120n]], s2b);
        const s2b2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(i120r), r0blk, null, rchk2Blk, null, src), tail(i120r));
        const s2b3 = xaAirH2lOpenBlk(rchk2Blk, null, null, s2b2);
        const i152r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 152n]], s2b3);
        const s2c = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(i152r), r0blk, null, sblk, null, src), tail(i152r));
        const s2d = xaAirH2lOpenBlk(r0blk, null, null, s2c);
        const er0 = xaAirH2lEmitFresh("val", "l.load", [[sym("imm-type"), "val"], vOp, [sym("imm-i"), 3n]], s2d);
        return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(er0)], src), tail(er0));
      })() : (al_truthy(idxKnown) ? xaAirH2lCloseBlk(xaAirH2lBrTerm(head(isr), lblk, null, sblk, null, src), tail(isr)) : (() => {
        const brix = xaAirH2lFreshBlk(tail(isr));
        const ixblk = head(brix);
        const s2a = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(isr), ixblk, null, sblk, null, src), tail(brix));
        const s2b = xaAirH2lOpenBlk(ixblk, null, null, s2a);
        const wir = xaAirH2lEmitFresh("i64", "l.val.bits", [idxOp], s2b);
        const itr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wir)], [sym("imm-i"), 7n]], tail(wir));
        const ifr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(itr)], [sym("imm-i"), 0n]], tail(itr));
        return xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ifr), lblk, null, sblk, null, src), tail(ifr));
      })()));
      return xaAirH2lOpenBlk(lblk, null, null, s2);
    })()));
    const uir = (al_truthy(hasConstK) ? cons([sym("imm-i"), constK], st4) : (al_truthy(isI64Idx) ? cons(idxOp, st4) : (() => {
      const wir = xaAirH2lEmitFresh("i64", "l.val.bits", [idxOp], st4);
      return cons([sym("var"), head(wir)], tail(wir));
    })()));
    const uiOp = head(uir);
    const bitsP = al_bool((!(al_truthy(hasConstK) || al_truthy(isI64Idx))));
    const st6 = (
      al_truthy(inb)
        ? tail(uir)
        : (() => {
          const lr0 = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], vOp, [sym("imm-i"), 3n]], tail(uir));
          const lr = (
            al_truthy(bitsP)
              ? xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(lr0)], [sym("imm-i"), 3n]], tail(lr0))
              : lr0
          );
          const bndr = xaAirH2lEmitFresh("b1", "l.ult", [uiOp, [sym("var"), head(lr)]], tail(lr));
          const st5 = (
            al_truthy(nnTrap)
              ? (() => {
                const brt = xaAirH2lEnsureTypeTrapBlk("bounds", src, tail(bndr));
                const tblk = head(brt);
                const __th_1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(bndr), fblk, null, tblk, null, src), tail(brt));
                return xaAirH2lFinishLocalTrapBlk("bounds", tblk, src, __th_1);
              })()
              : xaAirH2lCloseBlk(xaAirH2lBrTerm(head(bndr), fblk, null, sblk, null, src), tail(bndr))
          );
          return xaAirH2lOpenBlk(fblk, null, null, st5);
        })()
    );
    const er = (
      al_truthy(hasConstK)
        ? xaAirH2lEmitFresh(
          "val",
          "l.load",
          [[sym("imm-type"), "val"], vOp, [sym("imm-i"), (11n + (8n * constK))]],
          st6
        )
        : xaAirH2lEmitFresh(
          "val",
          "l.loadx",
          [
            [sym("imm-type"), "val"],
            vOp,
            uiOp,
            [sym("imm-i"), (al_truthy(bitsP) ? 1n : 8n)],
            [sym("imm-i"), 11n]
          ],
          st6
        )
    );
    const st7 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(er)], src), tail(er));
    const st9 = (
      al_truthy(noSblk)
        ? st7
        : (() => {
          const st8 = xaAirH2lOpenBlk(sblk, null, ["cold"], st7);
          const boxr = (al_truthy(isI64Idx) ? xaAirH2lBoxI64Idx(idxOp, st8) : cons(idxOp, st8));
          const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), "rt_b_vec_ref"], vOp, head(boxr)], tail(boxr));
          return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(svr)], src), tail(svr));
        })()
    );
    return xaAirH2lOpenBlk(jblk, [[dst, "val", efacts]], null, st9);
  }
}

/**
 * Lower `h.str.len` into a direct offset-6 length load shifted to fixnum when known-string, or tag-2
 * check with cold `rt_b_string_length` fallback.
 */
export function xaAirH2lEmitStrLen(sOp: unknown, dst: unknown, knownStr: unknown, st: unknown): unknown {
  if (al_truthy(knownStr)) {
    const lr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], sOp, [sym("imm-i"), 6n]], st);
    const shr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(lr)], [sym("imm-i"), 3n]], tail(lr));
    return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(shr)]], [["tag0", true]], tail(shr));
  } else {
    const src = xaAirH2lStSrc(st);
    const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [sOp], st);
    const tgr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
    const i2r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 2n]], tail(tgr));
    const brf = xaAirH2lFreshBlk(tail(i2r));
    const fblk = head(brf);
    const brs = xaAirH2lFreshBlk(tail(brf));
    const sblk = head(brs);
    const brj = xaAirH2lFreshBlk(tail(brs));
    const jblk = head(brj);
    const st1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(i2r), fblk, null, sblk, null, src), tail(brj));
    const st2 = xaAirH2lOpenBlk(fblk, null, null, st1);
    const lr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], sOp, [sym("imm-i"), 6n]], st2);
    const shr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(lr)], [sym("imm-i"), 3n]], tail(lr));
    const fwr = xaAirH2lEmitFreshAttrs("val", "l.fix.word", [[sym("var"), head(shr)]], [["tag0", true]], tail(shr));
    const st3 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fwr)], src), tail(fwr));
    const st4 = xaAirH2lOpenBlk(sblk, null, ["cold"], st3);
    const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), "rt_b_string_length"], sOp], st4);
    const st5 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(svr)], src), tail(svr));
    return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st5);
  }
}

/** Inline a checked byte read, preserving char-code-at as the cold fallback. */
export function xaAirH2lEmitStrByte(sOp: unknown, idxOp: unknown, isI64Idx: unknown, knownStr: unknown, knownFixIdx: unknown, constK: unknown, dst: unknown, st: unknown): unknown {
  return xaAirH2lEmitStrWord(
    sOp,
    idxOp,
    isI64Idx,
    knownStr,
    knownFixIdx,
    constK,
    "i8",
    "rt_b_char_code_at",
    dst,
    st
  );
}

/**
 * Tagged bits of an `h.const` fixnum or nil operand, or nil: `equal` against such a value is word identity, since
 * rt_equal_bool treats equal words as equal for these kinds and differing words (any tag) as unequal.
 */
export function xaAirH2lEqvImmBits(opnd: unknown, valtbl: unknown, blocks: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const c = xaAirH2lConstFixnum(opnd, valtbl, blocks);
    if (pairp(c)) {
      return (tail(c) * 8n);
    } else {
      const ve = xaAirVValEntry(xaAirVOpArg1(opnd), valtbl);
      if (((ve === null) ||
        (!(al_equal(al_str(nth(5n, ve)), "h.const"))) ||
        (!(numberp(nth(3n, ve)))) ||
        (!(numberp(nth(4n, ve)))) ||
        (nth(3n, ve) < 0n) ||
        (nth(4n, ve) < 0n))) {
        return null;
      } else {
        const iargs = xaAirInstArgs(xaAirVInstAt(xaAirBlkInsts(xaAirVBlkAt(blocks, nth(3n, ve))), nth(4n, ve)));
        if ((pairp(iargs) && al_eq(xaAirVOpTag(head(iargs)), sym("imm-nil")))) {
          return 7n;
        } else {
          return null;
        }
      }
    }
  }
}

/**
 * The payload of a short ASCII string constant operand (a var defined by `h.const` of string data kept in the
 * data-kind map, see xa-air-h2l-build-data-kinds), or nil.
 */
export function xaAirH2lShortStrConst(opnd: unknown, valtbl: unknown, blocks: unknown, dkmap: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const ve = xaAirVValEntry(xaAirVOpArg1(opnd), valtbl);
    if (((ve === null) ||
      (!(al_equal(al_str(nth(5n, ve)), "h.const"))) ||
      (!(numberp(nth(3n, ve)))) ||
      (!(numberp(nth(4n, ve)))) ||
      (nth(3n, ve) < 0n) ||
      (nth(4n, ve) < 0n))) {
      return null;
    } else {
      const inst = xaAirVInstAt(xaAirBlkInsts(xaAirVBlkAt(blocks, nth(3n, ve))), nth(4n, ve));
      const iargs = xaAirInstArgs(inst);
      const s = (
        (pairp(iargs) && al_eq(xaAirVOpTag(head(iargs)), sym("imm-data")))
          ? xaSbGetVal(("$s:" + al_str(xaAirVOpArg1(head(iargs)))), dkmap)
          : null
      );
      if ((stringp(s) && al_truthy(xaAirH2lAsciiP(s, 0n, al_len(s))))) {
        return s;
      } else {
        return null;
      }
    }
  }
}

/** True when every byte of `s` from index `i` is 7-bit ASCII. */
export function xaAirH2lAsciiP(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if ((al_at(s, i) >= 128n)) {
    return null;
  } else {
    return xaAirH2lAsciiP(s, al_wrap((i + 1n)), n);
  }
}

/**
 * Little-endian word of the bytes of `s` from `off` (at most 8, fewer at the end; `mul` = 256^k); ASCII keeps it
 * below 2^63.
 */
export function xaAirH2lStrWord(s: unknown, off: unknown, k: unknown, n: unknown, mul: unknown, acc: unknown): unknown {
  if (((k >= 8n) || (al_wrap((off + k)) >= n))) {
    return acc;
  } else {
    return xaAirH2lStrWord(s, off, al_wrap((k + 1n)), n, (mul * 256n), (acc + (al_at(s, al_wrap((off + k))) * mul)));
  }
}

/**
 * Lower `(equal x "lit")` (short ASCII literal) inline as rt_equal_bool's string case: tag 2, equal length, equal data
 * words (last one masked); each failing check passes its false condition to the join. No allocation or call.
 */
export function xaAirH2lEmitEqualStr(xOp: unknown, s: unknown, dst: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const brj = xaAirH2lFreshBlk(st);
  const jblk = head(brj);
  const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], tail(brj));
  const tr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
  const cr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tr)], [sym("imm-i"), 2n]], tail(tr));
  const brl = xaAirH2lFreshBlk(tail(cr));
  const st1 = (() => {
    const __th_1 = tail(brl);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(cr), head(brl), null, jblk, [head(cr)], src), __th_1);
    return xaAirH2lOpenBlk(head(brl), null, null, __th_2);
  })();
  const lr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], xOp, [sym("imm-i"), 6n]], st1);
  const n = al_len(s);
  const er = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(lr)], [sym("imm-i"), n]], tail(lr));
  const st2 = xaAirH2lEqualStrWords(xOp, s, 0n, n, head(er), jblk, src, tail(er));
  return xaAirH2lOpenBlk(jblk, [[dst, "b1", null]], null, st2);
}

/** Emit the word compares of xa-air-h2l-emit-equal-str from byte `off`; `cv` is the previous check's condition. */
export function xaAirH2lEqualStrWords(xOp: unknown, s: unknown, off: unknown, n: unknown, cv: unknown, jblk: unknown, src: unknown, st: unknown): unknown {
  if ((off >= n)) {
    return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [cv], src), st);
  } else {
    const brw = xaAirH2lFreshBlk(st);
    const st1 = (() => {
      const __th_1 = tail(brw);
      const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(cv, head(brw), null, jblk, [cv], src), __th_1);
      return xaAirH2lOpenBlk(head(brw), null, null, __th_2);
    })();
    const rem = al_wrap((n - off));
    const wr = xaAirH2lEmitFresh(
      "i64",
      "l.load",
      [[sym("imm-type"), "i64"], xOp, [sym("imm-i"), al_wrap((14n + off))]],
      st1
    );
    const mr = (
      (rem >= 8n)
        ? wr
        : xaAirH2lEmitFresh(
          "i64",
          "l.and",
          [
            [sym("var"), head(wr)],
            [sym("imm-i"), al_wrap((al_wrap((1n << (al_wrap((8n * rem)) & 63n))) - 1n))]
          ],
          tail(wr)
        )
    );
    const er = xaAirH2lEmitFresh(
      "b1",
      "l.eq",
      [[sym("var"), head(mr)], [sym("imm-i"), xaAirH2lStrWord(s, off, 0n, n, 1n, 0n)]],
      tail(mr)
    );
    return xaAirH2lEqualStrWords(xOp, s, al_wrap((off + 8n)), n, head(er), jblk, src, tail(er));
  }
}

/**
 * Lower `bytes-skip-ws` inline for token boundaries (byte at idx > 32 -> idx; one space then > 32 -> idx + 1).
 * In sandbox mode 2 use the cold runtime call even at a token boundary; it accounts for fuel as well as scanning.
 */
export function xaAirH2lEmitSkipWs(sOp: unknown, iOp: unknown, knownStr: unknown, knownFix: unknown, dst: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const iNm = xaAirVOpArg1(iOp);
  const brs = xaAirH2lFreshBlk(st);
  const sblk = head(brs);
  const brj = xaAirH2lFreshBlk(tail(brs));
  const jblk = head(brj);
  const brf = xaAirH2lFreshBlk(tail(brj));
  const fblk = head(brf);
  const sbr = xaAirH2lEmitFresh(
    "i64",
    "l.tc.load",
    [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
    tail(brf)
  );
  const scr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(sbr)], [sym("imm-i"), 2n]], tail(sbr));
  const stf = (() => {
    const __th_1 = tail(scr);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(scr), sblk, null, fblk, null, src), __th_1);
    return xaAirH2lOpenBlk(fblk, null, null, __th_2);
  })();
  const st1 = (
    al_truthy(knownStr)
      ? stf
      : (() => {
        const brn = xaAirH2lFreshBlk(stf);
        const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [sOp], tail(brn));
        const tr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
        const cr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tr)], [sym("imm-i"), 2n]], tail(tr));
        const __th_1 = tail(cr);
        const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(cr), head(brn), null, sblk, null, src), __th_1);
        return xaAirH2lOpenBlk(head(brn), null, null, __th_2);
      })()
  );
  const wir = xaAirH2lEmitFresh("i64", "l.val.bits", [iOp], st1);
  const wiOp = [sym("var"), head(wir)];
  const st2 = (
    al_truthy(knownFix)
      ? tail(wir)
      : (() => {
        const brn = xaAirH2lFreshBlk(tail(wir));
        const tr = xaAirH2lEmitFresh("i64", "l.and", [wiOp, [sym("imm-i"), 7n]], tail(brn));
        const cr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tr)], [sym("imm-i"), 0n]], tail(tr));
        const __th_1 = tail(cr);
        const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(cr), head(brn), null, sblk, null, src), __th_1);
        return xaAirH2lOpenBlk(head(brn), null, null, __th_2);
      })()
  );
  const posr = xaAirH2lEmitFresh("i64", "l.sar", [wiOp, [sym("imm-i"), 3n]], st2);
  const posOp = [sym("var"), head(posr)];
  const lenr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], sOp, [sym("imm-i"), 6n]], tail(posr));
  const lenOp = [sym("var"), head(lenr)];
  const in0r = xaAirH2lEmitFresh("b1", "l.ult", [posOp, lenOp], tail(lenr));
  const br0 = xaAirH2lFreshBlk(tail(in0r));
  const b0blk = head(br0);
  const st3 = (() => {
    const __th_1 = tail(br0);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(in0r), b0blk, null, sblk, null, src), __th_1);
    return xaAirH2lOpenBlk(b0blk, null, null, __th_2);
  })();
  const c0r = xaAirH2lEmitFresh(
    "i8",
    "l.loadx",
    [[sym("imm-type"), "i8"], sOp, posOp, [sym("imm-i"), 1n], [sym("imm-i"), 14n]],
    st3
  );
  const z0r = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(c0r)]], tail(c0r));
  const z0Op = [sym("var"), head(z0r)];
  const g0r = xaAirH2lEmitFresh("b1", "l.gt", [z0Op, [sym("imm-i"), 32n]], tail(z0r));
  const brsp = xaAirH2lFreshBlk(tail(g0r));
  const spblk = head(brsp);
  const st4 = (() => {
    const __th_1 = tail(brsp);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(g0r), jblk, [iNm], spblk, null, src), __th_1);
    return xaAirH2lOpenBlk(spblk, null, null, __th_2);
  })();
  const e0r = xaAirH2lEmitFresh("b1", "l.eq", [z0Op, [sym("imm-i"), 32n]], st4);
  const brn1 = xaAirH2lFreshBlk(tail(e0r));
  const n1blk = head(brn1);
  const st5 = (() => {
    const __th_1 = tail(brn1);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(e0r), n1blk, null, sblk, null, src), __th_1);
    return xaAirH2lOpenBlk(n1blk, null, null, __th_2);
  })();
  const p1r = xaAirH2lEmitFresh("i64", "l.add", [posOp, [sym("imm-i"), 1n]], st5);
  const p1Op = [sym("var"), head(p1r)];
  const in1r = xaAirH2lEmitFresh("b1", "l.ult", [p1Op, lenOp], tail(p1r));
  const br1 = xaAirH2lFreshBlk(tail(in1r));
  const b1blk = head(br1);
  const st6 = (() => {
    const __th_1 = tail(br1);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(in1r), b1blk, null, sblk, null, src), __th_1);
    return xaAirH2lOpenBlk(b1blk, null, null, __th_2);
  })();
  const c1r = xaAirH2lEmitFresh(
    "i8",
    "l.loadx",
    [[sym("imm-type"), "i8"], sOp, p1Op, [sym("imm-i"), 1n], [sym("imm-i"), 14n]],
    st6
  );
  const z1r = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(c1r)]], tail(c1r));
  const g1r = xaAirH2lEmitFresh("b1", "l.gt", [[sym("var"), head(z1r)], [sym("imm-i"), 32n]], tail(z1r));
  const bra = xaAirH2lFreshBlk(tail(g1r));
  const ablk = head(bra);
  const st7 = (() => {
    const __th_1 = tail(bra);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(g1r), ablk, null, sblk, null, src), __th_1);
    return xaAirH2lOpenBlk(ablk, null, null, __th_2);
  })();
  const w8r = xaAirH2lEmitFresh("i64", "l.add", [wiOp, [sym("imm-i"), 8n]], st7);
  const fwr = xaAirH2lEmitFreshAttrs("val", "l.fix.word", [[sym("var"), head(w8r)]], [["tag0", true]], tail(w8r));
  const st8 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fwr)], src), tail(fwr));
  const st9 = xaAirH2lOpenBlk(sblk, null, ["cold"], st8);
  const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), "rt_b_bytes_skip_ws"], sOp, iOp], st9);
  const st10 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(svr)], src), tail(svr));
  return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st10);
}

/** Inline empty-root fast path for h.map.get when map kind is known and key is statically known non-symbol. */
export function xaAirH2lEmitMapGetRaw(mOp: unknown, kOp: unknown, dst: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const bre = xaAirH2lFreshBlk(st);
  const eblk = head(bre);
  const brs = xaAirH2lFreshBlk(tail(bre));
  const sblk = head(brs);
  const brj = xaAirH2lFreshBlk(tail(brs));
  const jblk = head(brj);
  const rootr = xaAirH2lEmitFresh("val", "l.load", [[sym("imm-type"), "val"], mOp, [sym("imm-i"), 11n]], tail(brj));
  const rwr = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), head(rootr)]], tail(rootr));
  const ier = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(rwr)], [sym("imm-i"), 7n]], tail(rwr));
  const st1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ier), eblk, null, sblk, null, src), tail(ier));
  const st2 = xaAirH2lOpenBlk(eblk, null, null, st1);
  const nilr = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-nil")]], st2);
  const st3 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(nilr)], src), tail(nilr));
  const st4 = xaAirH2lOpenBlk(sblk, null, null, st3);
  const rvr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), "rt_b_map_get_raw"], mOp, kOp], st4);
  const st5 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(rvr)], src), tail(rvr));
  return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st5);
}

/** Keyed splitmix64 hash of tagged immediate/fixnum key `k-op` matching `rt_w1d_mix_i64`: `(h-var . st)`. */
// local
function xaAirH2lEmitFixHash(kOp: unknown, st: unknown): unknown {
  const kwr = xaAirH2lEmitFresh("i64", "l.val.bits", [kOp], st);
  const sr = xaAirH2lEmitFresh("i64", "call.rt", [[sym("imm-sym"), "rt_w1d_hash_seed"]], tail(kwr));
  const xr = xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(kwr)], [sym("var"), head(sr)]], tail(sr));
  const x1 = xaAirH2lEmitFresh("i64", "l.shr", [[sym("var"), head(xr)], [sym("imm-i"), 30n]], tail(xr));
  const x2 = xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(xr)], [sym("var"), head(x1)]], tail(x1));
  const yr = xaAirH2lEmitFresh(
    "i64",
    "l.mul",
    [[sym("var"), head(x2)], [sym("imm-i"), -4658895280553007687n]],
    tail(x2)
  );
  const y1 = xaAirH2lEmitFresh("i64", "l.shr", [[sym("var"), head(yr)], [sym("imm-i"), 27n]], tail(yr));
  const y2 = xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(yr)], [sym("var"), head(y1)]], tail(y1));
  const zr = xaAirH2lEmitFresh(
    "i64",
    "l.mul",
    [[sym("var"), head(y2)], [sym("imm-i"), -7723592293110705685n]],
    tail(y2)
  );
  const z1 = xaAirH2lEmitFresh("i64", "l.shr", [[sym("var"), head(zr)], [sym("imm-i"), 31n]], tail(zr));
  return xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(zr)], [sym("var"), head(z1)]], tail(z1));
}

/** 128-bit wymix step `(a * b) ^ umulh(a, b)` matching `rt_w1d_map_get_str`: `(h-var . st)`. */
// local
function xaAirH2lEmitWymix(aOp: unknown, bOp: unknown, st: unknown): unknown {
  const lo = xaAirH2lEmitFresh("i64", "l.mul", [aOp, bOp], st);
  const hi = xaAirH2lEmitFresh("i64", "l.umulh", [aOp, bOp], tail(lo));
  return xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(lo)], [sym("var"), head(hi)]], tail(hi));
}

/**
 * Keyed wymix hash of string key `k-op` of length `slen` in `0..16` (matching `rt_w1d_map_get_str`), opening a join
 * block carrying `(h-var i64)` and returning `(h-var . st)`.
 */
// local
function xaAirH2lEmitStrHash16(kOp: unknown, slen: unknown, src: unknown, st: unknown): unknown {
  const br8 = xaAirH2lFreshBlk(st);
  const brlt8 = xaAirH2lFreshBlk(tail(br8));
  const br4 = xaAirH2lFreshBlk(tail(brlt8));
  const brlt4 = xaAirH2lFreshBlk(tail(br4));
  const br1 = xaAirH2lFreshBlk(tail(brlt4));
  const br0 = xaAirH2lFreshBlk(tail(br1));
  const brhj = xaAirH2lFreshBlk(tail(br0));
  const hvr = xaAirH2lFreshVal(tail(brhj));
  const hj = head(brhj);
  const sdr = xaAirH2lEmitFresh("i64", "call.rt", [[sym("imm-sym"), "rt_w1d_hash_seed"]], tail(hvr));
  const sd = [sym("var"), head(sdr)];
  const sx = xaAirH2lEmitFresh("i64", "l.xor", [sd, [sym("var"), slen]], tail(sdr));
  const snr = xaAirH2lEmitFresh(
    "i64",
    "l.mul",
    [[sym("var"), head(sx)], [sym("imm-i"), -1800455987208640293n]],
    tail(sx)
  );
  const sn = [sym("var"), head(snr)];
  const c8 = xaAirH2lEmitFresh("b1", "l.ge", [[sym("var"), slen], [sym("imm-i"), 8n]], tail(snr));
  const s0 = (() => {
    const __th_1 = tail(c8);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(c8), head(br8), null, head(brlt8), null, src), __th_1);
    return xaAirH2lOpenBlk(head(br8), null, null, __th_2);
  })();
  const l8a = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], kOp, [sym("imm-i"), 14n]], s0);
  const a8 = xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(l8a)], sd], tail(l8a));
  const l8b = xaAirH2lEmitFresh(
    "i64",
    "l.loadx",
    [[sym("imm-type"), "i64"], kOp, [sym("var"), slen], [sym("imm-i"), 1n], [sym("imm-i"), 6n]],
    tail(a8)
  );
  const b8 = xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(l8b)], sn], tail(l8b));
  const h8 = xaAirH2lEmitWymix([sym("var"), head(a8)], [sym("var"), head(b8)], tail(b8));
  const s1 = (() => {
    const __th_1 = tail(h8);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(hj, [head(h8)], src), __th_1);
    return xaAirH2lOpenBlk(head(brlt8), null, null, __th_2);
  })();
  const c4 = xaAirH2lEmitFresh("b1", "l.ge", [[sym("var"), slen], [sym("imm-i"), 4n]], s1);
  const s2 = (() => {
    const __th_1 = tail(c4);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(c4), head(br4), null, head(brlt4), null, src), __th_1);
    return xaAirH2lOpenBlk(head(br4), null, null, __th_2);
  })();
  const l4a = xaAirH2lEmitFresh("i32", "l.load", [[sym("imm-type"), "i32"], kOp, [sym("imm-i"), 14n]], s2);
  const z4a = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(l4a)]], tail(l4a));
  const a4 = xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(z4a)], sd], tail(z4a));
  const l4b = xaAirH2lEmitFresh(
    "i32",
    "l.loadx",
    [[sym("imm-type"), "i32"], kOp, [sym("var"), slen], [sym("imm-i"), 1n], [sym("imm-i"), 10n]],
    tail(a4)
  );
  const z4b = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(l4b)]], tail(l4b));
  const b4 = xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(z4b)], sn], tail(z4b));
  const h4 = xaAirH2lEmitWymix([sym("var"), head(a4)], [sym("var"), head(b4)], tail(b4));
  const s3 = (() => {
    const __th_1 = tail(h4);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(hj, [head(h4)], src), __th_1);
    return xaAirH2lOpenBlk(head(brlt4), null, null, __th_2);
  })();
  const c1 = xaAirH2lEmitFresh("b1", "l.gt", [[sym("var"), slen], [sym("imm-i"), 0n]], s3);
  const s4 = (() => {
    const __th_1 = tail(c1);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(c1), head(br1), null, head(br0), null, src), __th_1);
    return xaAirH2lOpenBlk(head(br1), null, null, __th_2);
  })();
  const b0r = xaAirH2lEmitFresh("i8", "l.load", [[sym("imm-type"), "i8"], kOp, [sym("imm-i"), 14n]], s4);
  const z0r = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(b0r)]], tail(b0r));
  const mdr = xaAirH2lEmitFresh("i64", "l.shr", [[sym("var"), slen], [sym("imm-i"), 1n]], tail(z0r));
  const bmr = xaAirH2lEmitFresh(
    "i8",
    "l.loadx",
    [[sym("imm-type"), "i8"], kOp, [sym("var"), head(mdr)], [sym("imm-i"), 1n], [sym("imm-i"), 14n]],
    tail(mdr)
  );
  const zmr = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(bmr)]], tail(bmr));
  const smr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(zmr)], [sym("imm-i"), 8n]], tail(zmr));
  const blr = xaAirH2lEmitFresh(
    "i8",
    "l.loadx",
    [[sym("imm-type"), "i8"], kOp, [sym("var"), slen], [sym("imm-i"), 1n], [sym("imm-i"), 13n]],
    tail(smr)
  );
  const zlr = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(blr)]], tail(blr));
  const slr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(zlr)], [sym("imm-i"), 16n]], tail(zlr));
  const w1r = xaAirH2lEmitFresh("i64", "l.or", [[sym("var"), head(smr)], [sym("var"), head(slr)]], tail(slr));
  const w2r = xaAirH2lEmitFresh("i64", "l.or", [[sym("var"), head(z0r)], [sym("var"), head(w1r)]], tail(w1r));
  const a1 = xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(w2r)], sd], tail(w2r));
  const h1 = xaAirH2lEmitWymix([sym("var"), head(a1)], sn, tail(a1));
  const s5 = (() => {
    const __th_1 = tail(h1);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(hj, [head(h1)], src), __th_1);
    return xaAirH2lOpenBlk(head(br0), null, null, __th_2);
  })();
  const h0 = xaAirH2lEmitWymix(sd, sn, s5);
  const s6 = (() => {
    const __th_1 = tail(h0);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(hj, [head(h0)], src), __th_1);
    return xaAirH2lOpenBlk(hj, [[head(hvr), "i64", null]], null, __th_2);
  })();
  return cons(head(hvr), s6);
}

/** Compare leaf key `ek` against string `k-op` of length `slen` (0..16), branching to `hit` or `miss`. */
// local
function xaAirH2lEmitStrEq16(ek: unknown, kOp: unknown, slen: unknown, hit: unknown, miss: unknown, src: unknown, st: unknown): unknown {
  const brt = xaAirH2lFreshBlk(st);
  const br8 = xaAirH2lFreshBlk(tail(brt));
  const brlt8 = xaAirH2lFreshBlk(tail(br8));
  const br4 = xaAirH2lFreshBlk(tail(brlt8));
  const brlt4 = xaAirH2lFreshBlk(tail(br4));
  const br1 = xaAirH2lFreshBlk(tail(brlt4));
  const ekwr = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), ek]], tail(br1));
  const kwr = xaAirH2lEmitFresh("i64", "l.val.bits", [kOp], tail(ekwr));
  const peq = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(ekwr)], [sym("var"), head(kwr)]], tail(kwr));
  const s0 = (() => {
    const __th_1 = tail(peq);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(peq), hit, null, head(brt), null, src), __th_1);
    return xaAirH2lOpenBlk(head(brt), null, null, __th_2);
  })();
  const etg = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(ekwr)], [sym("imm-i"), 7n]], s0);
  const s1 = xaAirH2lGuard("l.eq", [[sym("var"), head(etg)], [sym("imm-i"), 2n]], miss, src, tail(etg));
  const elr = xaAirH2lEmitFresh(
    "i64",
    "l.load",
    [[sym("imm-type"), "i64"], [sym("var"), ek], [sym("imm-i"), 6n]],
    s1
  );
  const s2 = xaAirH2lGuard("l.eq", [[sym("var"), head(elr)], [sym("var"), slen]], miss, src, tail(elr));
  const c8 = xaAirH2lEmitFresh("b1", "l.ge", [[sym("var"), slen], [sym("imm-i"), 8n]], s2);
  const s3 = (() => {
    const __th_1 = tail(c8);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(c8), head(br8), null, head(brlt8), null, src), __th_1);
    return xaAirH2lOpenBlk(head(br8), null, null, __th_2);
  })();
  const a0 = xaAirH2lEmitFresh(
    "i64",
    "l.load",
    [[sym("imm-type"), "i64"], [sym("var"), ek], [sym("imm-i"), 14n]],
    s3
  );
  const b0 = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], kOp, [sym("imm-i"), 14n]], tail(a0));
  const x0 = xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(a0)], [sym("var"), head(b0)]], tail(b0));
  const a1 = xaAirH2lEmitFresh(
    "i64",
    "l.loadx",
    [
      [sym("imm-type"), "i64"],
      [sym("var"), ek],
      [sym("var"), slen],
      [sym("imm-i"), 1n],
      [sym("imm-i"), 6n]
    ],
    tail(x0)
  );
  const b1 = xaAirH2lEmitFresh(
    "i64",
    "l.loadx",
    [[sym("imm-type"), "i64"], kOp, [sym("var"), slen], [sym("imm-i"), 1n], [sym("imm-i"), 6n]],
    tail(a1)
  );
  const x1 = xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(a1)], [sym("var"), head(b1)]], tail(b1));
  const d8 = xaAirH2lEmitFresh("i64", "l.or", [[sym("var"), head(x0)], [sym("var"), head(x1)]], tail(x1));
  const q8 = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(d8)], [sym("imm-i"), 0n]], tail(d8));
  const s4 = (() => {
    const __th_1 = tail(q8);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(q8), hit, null, miss, null, src), __th_1);
    return xaAirH2lOpenBlk(head(brlt8), null, null, __th_2);
  })();
  const c4 = xaAirH2lEmitFresh("b1", "l.ge", [[sym("var"), slen], [sym("imm-i"), 4n]], s4);
  const s5 = (() => {
    const __th_1 = tail(c4);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(c4), head(br4), null, head(brlt4), null, src), __th_1);
    return xaAirH2lOpenBlk(head(br4), null, null, __th_2);
  })();
  const p0 = xaAirH2lEmitFresh(
    "i32",
    "l.load",
    [[sym("imm-type"), "i32"], [sym("var"), ek], [sym("imm-i"), 14n]],
    s5
  );
  const p0z = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(p0)]], tail(p0));
  const q0 = xaAirH2lEmitFresh("i32", "l.load", [[sym("imm-type"), "i32"], kOp, [sym("imm-i"), 14n]], tail(p0z));
  const q0z = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(q0)]], tail(q0));
  const y0 = xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(p0z)], [sym("var"), head(q0z)]], tail(q0z));
  const p1 = xaAirH2lEmitFresh(
    "i32",
    "l.loadx",
    [
      [sym("imm-type"), "i32"],
      [sym("var"), ek],
      [sym("var"), slen],
      [sym("imm-i"), 1n],
      [sym("imm-i"), 10n]
    ],
    tail(y0)
  );
  const p1z = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(p1)]], tail(p1));
  const q1 = xaAirH2lEmitFresh(
    "i32",
    "l.loadx",
    [[sym("imm-type"), "i32"], kOp, [sym("var"), slen], [sym("imm-i"), 1n], [sym("imm-i"), 10n]],
    tail(p1z)
  );
  const q1z = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(q1)]], tail(q1));
  const y1 = xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(p1z)], [sym("var"), head(q1z)]], tail(q1z));
  const d4 = xaAirH2lEmitFresh("i64", "l.or", [[sym("var"), head(y0)], [sym("var"), head(y1)]], tail(y1));
  const eq4 = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(d4)], [sym("imm-i"), 0n]], tail(d4));
  const s6 = (() => {
    const __th_1 = tail(eq4);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(eq4), hit, null, miss, null, src), __th_1);
    return xaAirH2lOpenBlk(head(brlt4), null, null, __th_2);
  })();
  const c0 = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), slen], [sym("imm-i"), 0n]], s6);
  const s7 = (() => {
    const __th_1 = tail(c0);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(c0), hit, null, head(br1), null, src), __th_1);
    return xaAirH2lOpenBlk(head(br1), null, null, __th_2);
  })();
  const e0 = xaAirH2lEmitFresh(
    "i8",
    "l.load",
    [[sym("imm-type"), "i8"], [sym("var"), ek], [sym("imm-i"), 14n]],
    s7
  );
  const e0z = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(e0)]], tail(e0));
  const k0 = xaAirH2lEmitFresh("i8", "l.load", [[sym("imm-type"), "i8"], kOp, [sym("imm-i"), 14n]], tail(e0z));
  const k0z = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(k0)]], tail(k0));
  const u0 = xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(e0z)], [sym("var"), head(k0z)]], tail(k0z));
  const e1 = xaAirH2lEmitFresh(
    "i8",
    "l.loadx",
    [
      [sym("imm-type"), "i8"],
      [sym("var"), ek],
      [sym("var"), slen],
      [sym("imm-i"), 1n],
      [sym("imm-i"), 13n]
    ],
    tail(u0)
  );
  const e1z = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(e1)]], tail(e1));
  const k1 = xaAirH2lEmitFresh(
    "i8",
    "l.loadx",
    [[sym("imm-type"), "i8"], kOp, [sym("var"), slen], [sym("imm-i"), 1n], [sym("imm-i"), 13n]],
    tail(e1z)
  );
  const k1z = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(k1)]], tail(k1));
  const u1 = xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(e1z)], [sym("var"), head(k1z)]], tail(k1z));
  const mr = xaAirH2lEmitFresh("i64", "l.shr", [[sym("var"), slen], [sym("imm-i"), 1n]], tail(u1));
  const em = xaAirH2lEmitFresh(
    "i8",
    "l.loadx",
    [
      [sym("imm-type"), "i8"],
      [sym("var"), ek],
      [sym("var"), head(mr)],
      [sym("imm-i"), 1n],
      [sym("imm-i"), 14n]
    ],
    tail(mr)
  );
  const emz = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(em)]], tail(em));
  const km = xaAirH2lEmitFresh(
    "i8",
    "l.loadx",
    [[sym("imm-type"), "i8"], kOp, [sym("var"), head(mr)], [sym("imm-i"), 1n], [sym("imm-i"), 14n]],
    tail(emz)
  );
  const kmz = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(km)]], tail(km));
  const um = xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), head(emz)], [sym("var"), head(kmz)]], tail(kmz));
  const d1a = xaAirH2lEmitFresh("i64", "l.or", [[sym("var"), head(u0)], [sym("var"), head(u1)]], tail(um));
  const d1b = xaAirH2lEmitFresh("i64", "l.or", [[sym("var"), head(d1a)], [sym("var"), head(um)]], tail(d1a));
  const eq1 = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(d1b)], [sym("imm-i"), 0n]], tail(d1b));
  return xaAirH2lCloseBlk(xaAirH2lBrTerm(head(eq1), hit, null, miss, null, src), tail(eq1));
}

/**
 * Probe one HAMT root slot for hash `h-var` in `root`, with a direct full-node fast path (`bm == 0xffffffff`):
 * branches to `miss` on absent bit, `cold` on root collision, and `sub` (carrying `(subnode val)`) directly from
 * both full and sparse arms when bit 2 is set; returns `(leaf-entry-var . st)` in an open leaf block (tag-1 pair).
 */
// local
function xaAirH2lHamtProbeSlot(root: unknown, hVar: unknown, miss: unknown, sub: unknown, cold: unknown, src: unknown, st: unknown): unknown {
  const brfl = xaAirH2lFreshBlk(st);
  const brsp = xaAirH2lFreshBlk(tail(brfl));
  const brlf = xaAirH2lFreshBlk(tail(brsp));
  const evr = xaAirH2lFreshVal(tail(brlf));
  const flblk = head(brfl);
  const spblk = head(brsp);
  const lfblk = head(brlf);
  const ev = head(evr);
  const bmr = xaAirH2lEmitFresh(
    "i64",
    "l.load",
    [[sym("imm-type"), "i64"], [sym("var"), root], [sym("imm-i"), 3n]],
    tail(evr)
  );
  const idx5 = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), hVar], [sym("imm-i"), 31n]], tail(bmr));
  const fulp = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(bmr)], [sym("imm-i"), 4294967295n]], tail(idx5));
  const s0 = (() => {
    const __th_1 = tail(fulp);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(fulp), flblk, null, spblk, null, src), __th_1);
    return xaAirH2lOpenBlk(flblk, null, null, __th_2);
  })();
  const fent = xaAirH2lEmitFresh(
    "val",
    "l.loadx",
    [
      [sym("imm-type"), "val"],
      [sym("var"), root],
      [sym("var"), head(idx5)],
      [sym("imm-i"), 8n],
      [sym("imm-i"), 11n]
    ],
    s0
  );
  const few = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), head(fent)]], tail(fent));
  const fsub = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(few)], [sym("imm-i"), 4n]], tail(few));
  const fiss = xaAirH2lEmitFresh("b1", "l.ne", [[sym("var"), head(fsub)], [sym("imm-i"), 0n]], tail(fsub));
  const s1 = (() => {
    const __th_1 = tail(fiss);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(fiss), sub, [head(fent)], lfblk, [head(fent)], src), __th_1);
    return xaAirH2lOpenBlk(spblk, null, null, __th_2);
  })();
  const colr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(bmr)], [sym("imm-i"), 4294967296n]], s1);
  const s2 = xaAirH2lGuard("l.eq", [[sym("var"), head(colr)], [sym("imm-i"), 0n]], cold, src, tail(colr));
  const bitr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("imm-i"), 1n], [sym("var"), head(idx5)]], s2);
  const pres = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(bmr)], [sym("var"), head(bitr)]], tail(bitr));
  const s3 = xaAirH2lGuard("l.ne", [[sym("var"), head(pres)], [sym("imm-i"), 0n]], miss, src, tail(pres));
  const msk = xaAirH2lEmitFresh("i64", "l.sub", [[sym("var"), head(bitr)], [sym("imm-i"), 1n]], s3);
  const msd = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(bmr)], [sym("var"), head(msk)]], tail(msk));
  const slr = xaAirH2lEmitFresh("i64", "l.popcnt", [[sym("var"), head(msd)]], tail(msd));
  const sent = xaAirH2lEmitFresh(
    "val",
    "l.loadx",
    [
      [sym("imm-type"), "val"],
      [sym("var"), root],
      [sym("var"), head(slr)],
      [sym("imm-i"), 8n],
      [sym("imm-i"), 11n]
    ],
    tail(slr)
  );
  const sew = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), head(sent)]], tail(sent));
  const ssub = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(sew)], [sym("imm-i"), 4n]], tail(sew));
  const sislf = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(ssub)], [sym("imm-i"), 0n]], tail(ssub));
  const s4 = (() => {
    const __th_1 = tail(sislf);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(sislf), lfblk, [head(sent)], sub, [head(sent)], src), __th_1);
    return xaAirH2lOpenBlk(lfblk, [[ev, "val", null]], null, __th_2);
  })();
  return cons(ev, s4);
}

/** Close block `blk` with a runtime call `rtn args...` (cold when `cold-p`) rejoining `jblk` with its result. */
// local
function xaAirH2lCallJoin(blk: unknown, rtn: unknown, args: unknown, coldP: unknown, jblk: unknown, src: unknown, st: unknown): unknown {
  const cr = xaAirH2lEmitFresh(
    "val",
    "call.rt",
    cons([sym("imm-sym"), rtn], args),
    xaAirH2lOpenBlk(blk, null, (al_truthy(coldP) ? ["cold"] : null), st)
  );
  return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(cr)], src), tail(cr));
}

/**
 * Close a non-cold sub-node continuation block `blk` (taking one `val` sub-node parameter) calling `rtn` with
 * `(subnode k-op h-var)` and jumping to `jblk` with its result.
 */
// local
function xaAirH2lSubCallJoin(blk: unknown, rtn: unknown, kOp: unknown, hVar: unknown, jblk: unknown, src: unknown, st: unknown): unknown {
  const nvr = xaAirH2lFreshVal(st);
  const nv = head(nvr);
  const s0 = xaAirH2lOpenBlk(blk, [[nv, "val", null]], null, tail(nvr));
  const cr = xaAirH2lEmitFresh(
    "val",
    "call.rt",
    [[sym("imm-sym"), rtn], [sym("var"), nv], kOp, [sym("var"), hVar]],
    s0
  );
  return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(cr)], src), tail(cr));
}

/**
 * Inline 1-level HAMT root lookup for `h.map.get` with statically proven fixnum (`i64`) key, handing sub-nodes
 * directly to non-cold `rt_b_map_get_id_sub` with the already-computed hash.
 */
export function xaAirH2lEmitMapGetFix(mOp: unknown, kOp: unknown, dst: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const bre = xaAirH2lFreshBlk(st);
  const brsub = xaAirH2lFreshBlk(tail(bre));
  const brs = xaAirH2lFreshBlk(tail(brsub));
  const brj = xaAirH2lFreshBlk(tail(brs));
  const eblk = head(bre);
  const subblk = head(brsub);
  const sblk = head(brs);
  const jblk = head(brj);
  const rootr = xaAirH2lEmitFresh("val", "l.load", [[sym("imm-type"), "val"], mOp, [sym("imm-i"), 11n]], tail(brj));
  const rwr = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), head(rootr)]], tail(rootr));
  const s0 = xaAirH2lGuard("l.ne", [[sym("var"), head(rwr)], [sym("imm-i"), 7n]], eblk, src, tail(rwr));
  const hr = xaAirH2lEmitFixHash(kOp, s0);
  const pr = xaAirH2lHamtProbeSlot(head(rootr), head(hr), eblk, subblk, sblk, src, tail(hr));
  const ekr = xaAirH2lEmitFresh(
    "val",
    "l.load",
    [[sym("imm-type"), "val"], [sym("var"), head(pr)], [sym("imm-i"), 7n]],
    tail(pr)
  );
  const ekwr = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), head(ekr)]], tail(ekr));
  const kwr = xaAirH2lEmitFresh("i64", "l.val.bits", [kOp], tail(ekwr));
  const s1 = xaAirH2lGuard("l.eq", [[sym("var"), head(ekwr)], [sym("var"), head(kwr)]], eblk, src, tail(kwr));
  const vr = xaAirH2lEmitFresh(
    "val",
    "l.load",
    [[sym("imm-type"), "val"], [sym("var"), head(pr)], [sym("imm-i"), 15n]],
    s1
  );
  const s2 = (() => {
    const __th_1 = tail(vr);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(vr)], src), __th_1);
    const __th_3 = xaAirH2lConstJoin(eblk, [sym("imm-nil")], jblk, src, __th_2);
    const __th_4 = xaAirH2lSubCallJoin(subblk, "rt_b_map_get_id_sub", kOp, head(hr), jblk, src, __th_3);
    return xaAirH2lColdCallJoin(sblk, "rt_b_map_get_raw", [mOp, kOp], jblk, src, __th_4);
  })();
  return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, s2);
}

/**
 * Inline 1-level HAMT root lookup for `h.map.get` with statically proven string key (short strings `<= 16B`,
 * unsandboxed); sub-nodes continue non-cold via `rt_b_map_get_str_sub` reusing the computed hash, while `> 16B`,
 * sandbox mode 2 and root collisions delegate cold to `rt_b_map_get_raw`.
 */
export function xaAirH2lEmitMapGetStr(mOp: unknown, kOp: unknown, dst: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const bre = xaAirH2lFreshBlk(st);
  const brsub = xaAirH2lFreshBlk(tail(bre));
  const brs = xaAirH2lFreshBlk(tail(brsub));
  const brv = xaAirH2lFreshBlk(tail(brs));
  const brj = xaAirH2lFreshBlk(tail(brv));
  const eblk = head(bre);
  const subblk = head(brsub);
  const sblk = head(brs);
  const vblk = head(brv);
  const jblk = head(brj);
  const rootr = xaAirH2lEmitFresh("val", "l.load", [[sym("imm-type"), "val"], mOp, [sym("imm-i"), 11n]], tail(brj));
  const rwr = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), head(rootr)]], tail(rootr));
  const s0 = xaAirH2lGuard("l.ne", [[sym("var"), head(rwr)], [sym("imm-i"), 7n]], eblk, src, tail(rwr));
  const sbm = xaAirH2lEmitFresh("i64", "l.tc.load", [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]], s0);
  const s1 = xaAirH2lGuard("l.ne", [[sym("var"), head(sbm)], [sym("imm-i"), 2n]], sblk, src, tail(sbm));
  const slr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], kOp, [sym("imm-i"), 6n]], s1);
  const s2 = xaAirH2lGuard("l.ule", [[sym("var"), head(slr)], [sym("imm-i"), 16n]], sblk, src, tail(slr));
  const hr = xaAirH2lEmitStrHash16(kOp, head(slr), src, s2);
  const pr = xaAirH2lHamtProbeSlot(head(rootr), head(hr), eblk, subblk, sblk, src, tail(hr));
  const ekr = xaAirH2lEmitFresh(
    "val",
    "l.load",
    [[sym("imm-type"), "val"], [sym("var"), head(pr)], [sym("imm-i"), 7n]],
    tail(pr)
  );
  const s3 = xaAirH2lEmitStrEq16(head(ekr), kOp, head(slr), vblk, eblk, src, tail(ekr));
  const s4 = xaAirH2lOpenBlk(vblk, null, null, s3);
  const vr = xaAirH2lEmitFresh(
    "val",
    "l.load",
    [[sym("imm-type"), "val"], [sym("var"), head(pr)], [sym("imm-i"), 15n]],
    s4
  );
  const s5 = (() => {
    const __th_1 = tail(vr);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(vr)], src), __th_1);
    const __th_3 = xaAirH2lConstJoin(eblk, [sym("imm-nil")], jblk, src, __th_2);
    const __th_4 = xaAirH2lSubCallJoin(subblk, "rt_b_map_get_str_sub", kOp, head(hr), jblk, src, __th_3);
    return xaAirH2lColdCallJoin(sblk, "rt_b_map_get_raw", [mOp, kOp], jblk, src, __th_4);
  })();
  return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, s5);
}

/**
 * Inline 1-level HAMT root lookup for `h.map.get` when map kind is known: symbol-only when `known-sym`, else
 * dispatches both tag-3 symbol and tag-0 fixnum keys into the shared 1-level probe; sub-nodes continue non-cold
 * via `rt_b_map_get_id_sub` reusing the computed hash.
 */
export function xaAirH2lEmitMapGet(mOp: unknown, kOp: unknown, knownSym: unknown, dst: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const bre = xaAirH2lFreshBlk(st);
  const brh = xaAirH2lFreshBlk(tail(bre));
  const brsub = xaAirH2lFreshBlk(tail(brh));
  const brs = xaAirH2lFreshBlk(tail(brsub));
  const brj = xaAirH2lFreshBlk(tail(brs));
  const eblk = head(bre);
  const hblk = head(brh);
  const subblk = head(brsub);
  const sblk = head(brs);
  const jblk = head(brj);
  const hvr = (al_truthy(knownSym) ? cons(null, tail(brj)) : xaAirH2lFreshVal(tail(brj)));
  const rootr = xaAirH2lEmitFresh("val", "l.load", [[sym("imm-type"), "val"], mOp, [sym("imm-i"), 11n]], tail(hvr));
  const root = head(rootr);
  const rwr = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), root]], tail(rootr));
  const ier = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(rwr)], [sym("imm-i"), 7n]], tail(rwr));
  const st1 = (
    al_truthy(knownSym)
      ? xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ier), eblk, null, hblk, null, src), tail(ier))
      : (() => {
        const brc = xaAirH2lFreshBlk(tail(ier));
        const brsy = xaAirH2lFreshBlk(tail(brc));
        const brf = xaAirH2lFreshBlk(tail(brsy));
        const brf2 = xaAirH2lFreshBlk(tail(brf));
        const s0 = (() => {
          const __th_1 = tail(brf2);
          const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ier), eblk, null, head(brc), null, src), __th_1);
          return xaAirH2lOpenBlk(head(brc), null, null, __th_2);
        })();
        const kwr = xaAirH2lEmitFresh("i64", "l.val.bits", [kOp], s0);
        const ktg = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(kwr)], [sym("imm-i"), 7n]], tail(kwr));
        const isr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(ktg)], [sym("imm-i"), 3n]], tail(ktg));
        const s1 = (() => {
          const __th_1 = tail(isr);
          const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(isr), head(brsy), null, head(brf), null, src), __th_1);
          return xaAirH2lOpenBlk(head(brsy), null, null, __th_2);
        })();
        const sh = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], kOp, [sym("imm-i"), 13n]], s1);
        const s2 = (() => {
          const __th_1 = tail(sh);
          const __th_2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(hblk, [head(sh)], src), __th_1);
          return xaAirH2lOpenBlk(head(brf), null, null, __th_2);
        })();
        const ifr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(ktg)], [sym("imm-i"), 0n]], s2);
        const s3 = (() => {
          const __th_1 = tail(ifr);
          const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ifr), head(brf2), null, sblk, null, src), __th_1);
          return xaAirH2lOpenBlk(head(brf2), null, null, __th_2);
        })();
        const fh = xaAirH2lEmitFixHash(kOp, s3);
        return xaAirH2lCloseBlk(xaAirH2lJumpTerm(hblk, [head(fh)], src), tail(fh));
      })()
  );
  const st2 = xaAirH2lOpenBlk(hblk, (al_truthy(knownSym) ? null : [[head(hvr), "i64", null]]), null, st1);
  const hr = (
    al_truthy(knownSym)
      ? xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], kOp, [sym("imm-i"), 13n]], st2)
      : cons(head(hvr), st2)
  );
  const pr = xaAirH2lHamtProbeSlot(root, head(hr), eblk, subblk, sblk, src, tail(hr));
  const ekr = xaAirH2lEmitFresh(
    "val",
    "l.load",
    [[sym("imm-type"), "val"], [sym("var"), head(pr)], [sym("imm-i"), 7n]],
    tail(pr)
  );
  const ekwr = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), head(ekr)]], tail(ekr));
  const kwr2 = xaAirH2lEmitFresh("i64", "l.val.bits", [kOp], tail(ekwr));
  const st3 = xaAirH2lGuard("l.eq", [[sym("var"), head(ekwr)], [sym("var"), head(kwr2)]], eblk, src, tail(kwr2));
  const vr = xaAirH2lEmitFresh(
    "val",
    "l.load",
    [[sym("imm-type"), "val"], [sym("var"), head(pr)], [sym("imm-i"), 15n]],
    st3
  );
  const st4 = (() => {
    const __th_1 = tail(vr);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(vr)], src), __th_1);
    const __th_3 = xaAirH2lConstJoin(eblk, [sym("imm-nil")], jblk, src, __th_2);
    const __th_4 = xaAirH2lSubCallJoin(subblk, "rt_b_map_get_id_sub", kOp, head(hr), jblk, src, __th_3);
    return xaAirH2lCallJoin(sblk, (al_truthy(knownSym) ? "rt_b_map_get_sym_raw" : "rt_b_map_get_raw"), [mOp, kOp], knownSym, jblk, src, __th_4);
  })();
  return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st4);
}

/**
 * Probe one HAMT level inline for symbol key `k-op` in the non-empty root node `root` (the `h.map.get` fast path): a
 * collision node or a sub-node entry branches to `cold`, an absent bitmap bit or a different leaf key to `miss`. On a
 * hit the block stays open and the result is `(leaf-entry-var . st)`.
 */
// local
function xaAirH2lHamtProbe1(root: unknown, kOp: unknown, miss: unknown, cold: unknown, src: unknown, st: unknown): unknown {
  const hr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], kOp, [sym("imm-i"), 13n]], st);
  const bmr = xaAirH2lEmitFresh(
    "i64",
    "l.load",
    [[sym("imm-type"), "i64"], [sym("var"), root], [sym("imm-i"), 3n]],
    tail(hr)
  );
  const colr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(bmr)], [sym("imm-i"), 4294967296n]], tail(bmr));
  const s1 = xaAirH2lGuard("l.eq", [[sym("var"), head(colr)], [sym("imm-i"), 0n]], cold, src, tail(colr));
  const idx5r = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(hr)], [sym("imm-i"), 31n]], s1);
  const bitr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("imm-i"), 1n], [sym("var"), head(idx5r)]], tail(idx5r));
  const presr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(bmr)], [sym("var"), head(bitr)]], tail(bitr));
  const s2 = xaAirH2lGuard("l.ne", [[sym("var"), head(presr)], [sym("imm-i"), 0n]], miss, src, tail(presr));
  const maskr = xaAirH2lEmitFresh("i64", "l.sub", [[sym("var"), head(bitr)], [sym("imm-i"), 1n]], s2);
  const maskedr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(bmr)], [sym("var"), head(maskr)]], tail(maskr));
  const slotr = xaAirH2lEmitFresh("i64", "l.popcnt", [[sym("var"), head(maskedr)]], tail(maskedr));
  const entr = xaAirH2lEmitFresh(
    "val",
    "l.loadx",
    [
      [sym("imm-type"), "val"],
      [sym("var"), root],
      [sym("var"), head(slotr)],
      [sym("imm-i"), 8n],
      [sym("imm-i"), 11n]
    ],
    tail(slotr)
  );
  const ewr = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), head(entr)]], tail(entr));
  const etgr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(ewr)], [sym("imm-i"), 7n]], tail(ewr));
  const s3 = xaAirH2lGuard("l.eq", [[sym("var"), head(etgr)], [sym("imm-i"), 1n]], cold, src, tail(etgr));
  const ekr = xaAirH2lEmitFresh(
    "val",
    "l.load",
    [[sym("imm-type"), "val"], [sym("var"), head(entr)], [sym("imm-i"), 7n]],
    s3
  );
  const ekwr = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), head(ekr)]], tail(ekr));
  const kwr = xaAirH2lEmitFresh("i64", "l.val.bits", [kOp], tail(ekwr));
  const s4 = xaAirH2lGuard("l.eq", [[sym("var"), head(ekwr)], [sym("var"), head(kwr)]], miss, src, tail(kwr));
  return cons(head(entr), s4);
}

/**
 * Enter the inline map probe: unless proven, guard the map receiver (tag 5, subtag 168) and the symbol key (tag 3)
 * into `full`; an empty root goes to `miss`. Returns `(root-var . st)` with the probe block open.
 */
// local
function xaAirH2lHamtEnter(mOp: unknown, kOp: unknown, knownMap: unknown, knownSym: unknown, miss: unknown, full: unknown, src: unknown, st: unknown): unknown {
  const s1 = (al_truthy(knownMap) ? st : xaAirH2lEmitSubtagGuard(mOp, 168n, full, src, st));
  const s2 = (
    al_truthy(knownSym)
      ? s1
      : (() => {
        const kwr = xaAirH2lEmitFresh("i64", "l.val.bits", [kOp], s1);
        const ktr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(kwr)], [sym("imm-i"), 7n]], tail(kwr));
        return xaAirH2lGuard("l.eq", [[sym("var"), head(ktr)], [sym("imm-i"), 3n]], full, src, tail(ktr));
      })()
  );
  const rootr = xaAirH2lEmitFresh("val", "l.load", [[sym("imm-type"), "val"], mOp, [sym("imm-i"), 11n]], s2);
  const rwr = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), head(rootr)]], tail(rootr));
  const s3 = xaAirH2lGuard("l.ne", [[sym("var"), head(rwr)], [sym("imm-i"), 7n]], miss, src, tail(rwr));
  return cons(head(rootr), s3);
}

/** Close the open block with a cold runtime call `rtn args...` that rejoins `jblk` with its result. */
// local
function xaAirH2lColdCallJoin(blk: unknown, rtn: unknown, args: unknown, jblk: unknown, src: unknown, st: unknown): unknown {
  const cr = xaAirH2lEmitFresh(
    "val",
    "call.rt",
    cons([sym("imm-sym"), rtn], args),
    xaAirH2lOpenBlk(blk, null, ["cold"], st)
  );
  return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(cr)], src), tail(cr));
}

/** Open `blk`, emit `h.const` operand `cop` and jump to `jblk` with it. */
// local
function xaAirH2lConstJoin(blk: unknown, cop: unknown, jblk: unknown, src: unknown, st: unknown): unknown {
  const cr = xaAirH2lEmitFresh("val", "h.const", [cop], xaAirH2lOpenBlk(blk, null, null, st));
  return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(cr)], src), tail(cr));
}

/**
 * Lower `has`/`map-has` (`call.rt rt_b_map_has m k`) inline with the one-level HAMT probe of `h.map.get`: t on a leaf
 * hit, nil for an empty map, an absent bit or another leaf key. An unproven non-map receiver or non-symbol key re-runs
 * `rt_b_map_has` cold (its exact result or error); a collision node or deeper level takes `rt_b_map_has_sym_raw`.
 */
export function xaAirH2lEmitMapHas(mOp: unknown, kOp: unknown, knownMap: unknown, knownSym: unknown, dst: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const brn = xaAirH2lFreshBlk(st);
  const brc = xaAirH2lFreshBlk(tail(brn));
  const brf = (
    (al_truthy(knownMap) && al_truthy(knownSym))
      ? cons(null, tail(brc))
      : xaAirH2lFreshBlk(tail(brc))
  );
  const brj = xaAirH2lFreshBlk(tail(brf));
  const jblk = head(brj);
  const er = xaAirH2lHamtEnter(mOp, kOp, knownMap, knownSym, head(brn), head(brf), src, tail(brj));
  const pr = xaAirH2lHamtProbe1(head(er), kOp, head(brn), head(brc), src, tail(er));
  const tr = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-t")]], tail(pr));
  const st1 = (() => {
    const __th_1 = tail(tr);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(tr)], src), __th_1);
    const __th_3 = xaAirH2lConstJoin(head(brn), [sym("imm-nil")], jblk, src, __th_2);
    return xaAirH2lColdCallJoin(head(brc), "rt_b_map_has_sym_raw", [mOp, kOp], jblk, src, __th_3);
  })();
  const st2 = (
    (head(brf) === null)
      ? st1
      : xaAirH2lColdCallJoin(head(brf), "rt_b_map_has", [mOp, kOp], jblk, src, st1)
  );
  return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st2);
}

/**
 * Lower a call to the embedded stdlib `get-or`/`map-get-or` (marked `std-getor` by `xa-air-l-std-getor-p`) inline: the
 * default is already evaluated, a one-level leaf hit returns its stored value (a present nil stays nil) and an empty
 * map, absent bit or other leaf key returns the default. A collision node or deeper level takes the cold
 * `rt_b_map_get_sym_raw` and keeps a non-nil result; an unproven receiver or key, or a nil deep result (absent or
 * present-nil), re-runs the original call, so errors keep the callee's exact behavior.
 */
export function xaAirH2lEmitGetOr(callee: unknown, mOp: unknown, kOp: unknown, dOp: unknown, knownMap: unknown, knownSym: unknown, dst: unknown, attrs: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const brm = xaAirH2lFreshBlk(st);
  const brd = xaAirH2lFreshBlk(tail(brm));
  const brc = xaAirH2lFreshBlk(tail(brd));
  const brj = xaAirH2lFreshBlk(tail(brc));
  const jblk = head(brj);
  const er = xaAirH2lHamtEnter(mOp, kOp, knownMap, knownSym, head(brm), head(brc), src, tail(brj));
  const pr = xaAirH2lHamtProbe1(head(er), kOp, head(brm), head(brd), src, tail(er));
  const vr = xaAirH2lEmitFresh(
    "val",
    "l.load",
    [[sym("imm-type"), "val"], [sym("var"), head(pr)], [sym("imm-i"), 15n]],
    tail(pr)
  );
  const st1 = (() => {
    const __th_1 = tail(vr);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(vr)], src), __th_1);
    const __th_3 = xaAirH2lOpenBlk(head(brm), null, null, __th_2);
    const __th_4 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [xaAirVOpArg1(dOp)], src), __th_3);
    return xaAirH2lOpenBlk(head(brd), null, ["cold"], __th_4);
  })();
  const dr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), "rt_b_map_get_sym_raw"], mOp, kOp], st1);
  const dwr = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), head(dr)]], tail(dr));
  const dnr = xaAirH2lEmitFresh("b1", "l.ne", [[sym("var"), head(dwr)], [sym("imm-i"), 7n]], tail(dwr));
  const st2 = (() => {
    const __th_1 = tail(dnr);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(dnr), jblk, [head(dr)], head(brc), null, src), __th_1);
    return xaAirH2lOpenBlk(head(brc), null, ["cold"], __th_2);
  })();
  const cv = xaAirH2lFreshVal(st2);
  const __th_1 = xaAirH2lEmit(
    [[head(cv), "val"]],
    "call",
    [[sym("imm-sym"), callee], mOp, kOp, dOp],
    xaAirH2lDropAttr(attrs, "std-getor"),
    tail(cv)
  );
  const __th_2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(cv)], src), __th_1);
  return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, __th_2);
}

/** `attrs` without the entries keyed `k` (order kept). */
export function xaAirH2lDropAttr(attrs: unknown, k: unknown): unknown {
  return xaAirH2lDropAttrLoop(attrs, k, null);
}

/** Tail-recursive worker of `xa-air-h2l-drop-attr`, accumulating kept entries in reverse. */
export function xaAirH2lDropAttrLoop(attrs: unknown, k: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return reverse(acc);
  } else if ((pairp(head(attrs)) && al_equal(head(head(attrs)), k))) {
    return xaAirH2lDropAttrLoop(tail(attrs), k, acc);
  } else {
    return xaAirH2lDropAttrLoop(tail(attrs), k, cons(head(attrs), acc));
  }
}

/**
 * Callee name of a `call` the stdlib `get-or` fast path can lower (three variable `val` arguments, one `val` result,
 * the `std-getor` attribute AST lowering puts on calls to the unshadowed stdlib body, a receiver/key that may be a
 * map/symbol), else nil.
 */
export function xaAirH2lGetorCallee(args: unknown, dsts: unknown, attrs: unknown, valtbl: unknown, blocks: unknown, st: unknown): unknown {
  const cn = (
    (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
      ? al_str(xaAirVOpArg1(head(args)))
      : ""
  );
  if (((al_equal(cn, "get-or") || al_equal(cn, "map-get-or")) &&
    (xaListLen(args) === 4n) &&
    pairp(dsts) &&
    (tail(dsts) === null) &&
    ((xaAirVDstType(head(dsts)) === null) || al_equal(xaAirVDstType(head(dsts)), "val")) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(2n, args)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(3n, args)), sym("var")) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
    al_equal(xaAirVOpType(nth(2n, args), valtbl), "val") &&
    al_equal(xaAirVOpType(nth(3n, args), valtbl), "val") &&
    (!(xaAirVGetAttr(attrs, "std-getor") === null)) &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(1n, args), xaAirH2lStKmap(st), valtbl, blocks, "map")) &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(2n, args), xaAirH2lStKmap(st), valtbl, blocks, "symbol")))) {
    return cn;
  } else {
    return null;
  }
}

/** Resolve receiver/key facts for a stdlib `get-or` call and lower it with `xa-air-h2l-emit-get-or`. */
export function xaAirH2lLowerGetOr(cn: unknown, dsts: unknown, args: unknown, attrs: unknown, st: unknown): unknown {
  const kmap = xaAirH2lStKmap(st);
  const km = xaAirH2lOpIsKindP(nth(1n, args), kmap, "map");
  const ks = al_or(
    xaAirH2lOpIsKindP(nth(2n, args), kmap, "symbol"),
    () => xaAirH2lOpIsKindP(nth(2n, args), kmap, "sym")
  );
  return xaAirH2lEmitGetOr(cn, nth(1n, args), nth(2n, args), nth(3n, args), km, ks, nth(0n, head(dsts)), attrs, st);
}

/**
 * Inline f64 math, comparisons & box/unbox
 * Map binary f64 runtime builtin names (`rt_b_f64_{add,sub,mul,div}`) to their AIR-L floating-point opcodes.
 */
export function xaAirH2lF64BinLop(rtn: unknown): unknown {
  if (al_equal(rtn, "rt_b_f64_add")) {
    return "l.fadd";
  } else if (al_equal(rtn, "rt_b_f64_sub")) {
    return "l.fsub";
  } else if (al_equal(rtn, "rt_b_f64_mul")) {
    return "l.fmul";
  } else if (al_equal(rtn, "rt_b_f64_div")) {
    return "l.fdiv";
  } else {
    return null;
  }
}

/** Find a contractible product used exactly once, counting edge arguments and terminators too. */
export function xaAirH2lContractMul(a: unknown, uses: unknown, fn: unknown): unknown {
  if ((al_eq(xaAirVOpTag(a), sym("var")) && al_equal((uses.get(nth(1n, a)) ?? null), 1n))) {
    const site = xaAirOptLicmSite(nth(1n, a), xaAirFnValtbl(fn), xaAirFnBlocks(fn));
    const ins = nth(1n, site);
    if ((al_truthy(ins) && al_equal(al_str(xaAirInstOp(ins)), "l.fmul"))) {
      return xaAirInstArgs(ins);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Replace only add or subtract of a single-use product. FMSUB is c - a*b, never a*b - c. */
export function xaAirH2lContractInst(ins: unknown, uses: unknown, fn: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  if ((al_equal(op, "l.fadd") || al_equal(op, "l.fsub"))) {
    const as = xaAirInstArgs(ins);
    const a = head(as);
    const b = nth(1n, as);
    const left = (al_equal(op, "l.fadd") ? xaAirH2lContractMul(a, uses, fn) : null);
    const right = (al_truthy(left) ? null : xaAirH2lContractMul(b, uses, fn));
    const mp = (al_truthy(left) ? left : right);
    if (al_truthy(mp)) {
      return xaAirMkInst(
        xaAirInstDsts(ins),
        (al_equal(op, "l.fadd") ? "l.fma" : "l.fmsub"),
        [nth(0n, mp), nth(1n, mp), (al_truthy(left) ? b : a)],
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
    } else {
      return ins;
    }
  } else {
    return ins;
  }
}

/** Rewrite arithmetic sites in one block using the original SSA graph and use counts. */
export function xaAirH2lContractInsts(is: unknown, i: bigint, n: bigint, uses: unknown, fn: unknown, acc: unknown): unknown {
  if ((i === n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirH2lContractInsts(is, al_wrap((i + 1n)), n, uses, fn, cons(xaAirH2lContractInst(al_vec_ref(is, i), uses, fn), acc));
  }
}

/** Keep CFG and block parameters unchanged while contracting arithmetic sites. */
export function xaAirH2lContractBlks(bs: unknown, i: bigint, n: bigint, uses: unknown, fn: unknown, acc: unknown): unknown {
  if ((i === n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const b = al_vec_ref(bs, i);
    const is = xaAirBlkInsts(b);
    return xaAirH2lContractBlks(bs, al_wrap((i + 1n)), n, uses, fn, cons(
      xaAirMkBlk(
        i,
        xaAirBlkName(b),
        xaAirBlkParams(b),
        xaAirH2lContractInsts(is, 0n, al_len(is), uses, fn, null),
        xaAirBlkTerm(b),
        xaAirBlkAttrs(b)
      ),
      acc
    ));
  }
}

/** Contract before AIR-L optimization, so the scalar remainder and optimized vector lanes agree. */
export function xaAirH2lContractFn(fn: unknown): unknown {
  if (al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "fp-contract-fast"))) {
    const bs = xaAirFnBlocks(fn);
    const n = al_len(bs);
    const uses = xaAirOptCountUsesBlks(bs, 0n, n, new Map());
    return xaAirOptRebuildFnBi(fn, xaAirH2lContractBlks(bs, 0n, n, uses, fn, null), xaAirFnBlkidx(fn));
  } else {
    return fn;
  }
}

/** A typed FMA call can inline without changing runtime coercions or type errors. */
export function xaAirH2lFmaInlineP(cname: unknown, args: unknown, orig: unknown, kmap: unknown): unknown {
  return (
    (al_equal(cname, "rt_b_f64_fma") || al_equal(cname, "rt_b_f32_fma"))
      ? ((xaListLen(args) === 4n) ? xaAirH2lFmaKnownP(tail(args), tail(orig), kmap) : null)
      : null
  );
}

/** Check both the original and substituted names for the f64 proofs used by the raw FMA path. */
export function xaAirH2lFmaKnownP(args: unknown, orig: unknown, kmap: unknown): unknown {
  return (
    (args === null)
      ? true
      : (
        al_truthy(al_or(
          xaAirH2lOpIsKindP(head(orig), kmap, "f64"),
          () => xaAirH2lOpIsKindP(head(args), kmap, "f64")
        ))
          ? xaAirH2lFmaKnownP(tail(args), tail(orig), kmap)
          : null
      )
  );
}

/** Let each proven float input reach an inline FMA unboxed where its raw definition dominates. */
export function xaAirH2lMarkFmaArgs(args: unknown, orig: unknown, b: unknown, defBlk: unknown, kmap: unknown, pbox: unknown, mustBox: unknown): unknown {
  if ((args === null)) {
    return mustBox;
  } else {
    return xaAirH2lMarkFmaArgs(tail(args), tail(orig), b, defBlk, kmap, pbox, xaAirH2lMarkF64Arg(head(args), head(orig), b, null, null, null, defBlk, kmap, pbox, mustBox));
  }
}

/**
 * Map f64 comparison runtime builtin names (`rt_b_f64_{lt,gt,eq}`) to ordered `l.fcmp` predicates
 * (`olt`/`ogt`/`oeq`).
 */
export function xaAirH2lF64CmpPred(rtn: unknown): unknown {
  if (al_equal(rtn, "rt_b_f64_lt")) {
    return "olt";
  } else if (al_equal(rtn, "rt_b_f64_gt")) {
    return "ogt";
  } else if (al_equal(rtn, "rt_b_f64_eq")) {
    return "oeq";
  } else {
    return null;
  }
}

/**
 * Look up whether a boxed `val` operand has an already-live unboxed `f64` SSA register in the current
 * block's `f64-unbox-map`.
 */
export function xaAirH2lLookupUnboxedF64(xOp: unknown, st: unknown): unknown {
  if (al_eq(xaAirVOpTag(xOp), sym("var"))) {
    return xaSbGetVal(xaAirVOpArg1(xOp), xaAirH2lStF64map(st));
  } else {
    return null;
  }
}

/**
 * Obtain an unboxed `f64` SSA value by reusing `f64-unbox-map`, directly loading offset 3 if known-f64,
 * or checking tag 5 / subtag 216 before loading.
 */
export function xaAirH2lUnboxF64Chk(xOp: unknown, knownF64: unknown, failBlk: unknown, src: unknown, st: unknown): unknown {
  const uv = xaAirH2lLookupUnboxedF64(xOp, st);
  if ((!(uv === null))) {
    return cons(uv, st);
  } else if (al_truthy(knownF64)) {
    return xaAirH2lEmitFresh("f64", "l.load", [[sym("imm-type"), "f64"], xOp, [sym("imm-i"), 3n]], st);
  } else {
    const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], st);
    const tgr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
    const i5r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 5n]], tail(tgr));
    const brh = xaAirH2lFreshBlk(tail(i5r));
    const hblk = head(brh);
    const bro = xaAirH2lFreshBlk(tail(brh));
    const oblk = head(bro);
    const st1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(i5r), hblk, null, failBlk, null, src), tail(bro));
    const st2 = xaAirH2lOpenBlk(hblk, null, null, st1);
    const hdrr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], xOp, [sym("imm-i"), -5n]], st2);
    const subr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(hdrr)], [sym("imm-i"), 248n]], tail(hdrr));
    const isr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 216n]], tail(subr));
    const __th_1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(isr), oblk, null, failBlk, null, src), tail(isr));
    const __th_2 = xaAirH2lOpenBlk(oblk, null, null, __th_1);
    return xaAirH2lEmitFresh("f64", "l.load", [[sym("imm-type"), "f64"], xOp, [sym("imm-i"), 3n]], __th_2);
  }
}

/**
 * Box an `f64` SSA value into a 16-byte tag-5/header-4312 heap object, recording it in `f64-unbox-map`
 * and skipping allocation when in `elide-box-set`.
 */
export function xaAirH2lBoxF64To(fvar: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  if ((dst === null)) {
    const pr = xaAirH2lEmitFresh("ptr", "l.alloc", [[sym("imm-i"), 16n], [sym("imm-i"), 4312n]], st);
    const p = head(pr);
    const st1 = xaAirH2lEmit(
      null,
      "l.store",
      [[sym("imm-type"), "f64"], [sym("var"), p], [sym("imm-i"), 8n], [sym("var"), fvar]],
      null,
      tail(pr)
    );
    return xaAirH2lEmitFresh("val", "l.tag", [[sym("var"), p], [sym("imm-i"), 5n]], st1);
  } else {
    const stRec = xaAirH2lStSetF64map(st, xaSbPut(dst, fvar, xaAirH2lStF64map(st)));
    if (al_truthy(xaSbHasP(dst, xaAirH2lStElidebox(stRec)))) {
      return cons(dst, stRec);
    } else {
      const pr = xaAirH2lEmitFresh("ptr", "l.alloc", [[sym("imm-i"), 16n], [sym("imm-i"), 4312n]], stRec);
      const p = head(pr);
      const st1 = xaAirH2lEmit(
        null,
        "l.store",
        [[sym("imm-type"), "f64"], [sym("var"), p], [sym("imm-i"), 8n], [sym("var"), fvar]],
        null,
        tail(pr)
      );
      return cons(
        dst,
        xaAirH2lEmitFacts([[dst, "val"]], "l.tag", [[sym("var"), p], [sym("imm-i"), 5n]], facts, attrs, st1)
      );
    }
  }
}

/** Lower `(f64 x)` on a known fixnum via `l.cvt.f64.i64` followed by (potentially elided) f64 boxing. */
export function xaAirH2lEmitF64FromFix(xOp: unknown, aConst: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  const fr = (
    (!(aConst === null))
      ? xaAirH2lEmitFresh("f64", "l.cvt.f64.i64", [[sym("imm-i"), tail(aConst)]], st)
      : (() => {
        const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], st);
        const sr = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(wr)], [sym("imm-i"), 3n]], tail(wr));
        return xaAirH2lEmitFresh("f64", "l.cvt.f64.i64", [[sym("var"), head(sr)]], tail(sr));
      })()
  );
  return tail(xaAirH2lBoxF64To(head(fr), dst, facts, attrs, tail(fr)));
}

/**
 * Selects the `f64->int` (`rt_b_f64_to_int`) and `int` (`rt_b_int`) sites the H-to-L lowering may take inline (one
 * tagged operand and a destination). The box-elision scan applies the same test, so such a site reads its operand
 * from `f64-unbox-map` when the producer's box was elided (`int` inlines only a proven or unboxed f64 operand).
 */
export function xaAirH2lF2iP(cname: unknown, args: unknown, valtbl: unknown, dst: unknown): unknown {
  return (
    (al_equal(cname, "rt_b_f64_to_int") || al_equal(cname, "rt_b_int")) &&
    (
      al_bool((xaListLen(args) === 2n)) &&
      (al_bool((!(dst === null))) && al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))
    )
  );
}

/**
 * Lowers `(f64->int x)` (or `(int x)` on an f64) inline with no allocation: the unboxed f64 (an elided box's value,
 * a proven f64's payload or a checked box) truncated by `l.cvt.i64.f64` and tagged in place when it round-trips the
 * 3-bit tag shift (|x| < 2^60; NaN, infinities and |x| >= 2^63 truncate to INT64_MIN, which never does). Anything
 * else joins from a cold `rtn` call on the original operand or a re-box of an elided one, so a BigInt from 2^60 up,
 * the range error and a non-f64 operand stay exactly the runtime's.
 */
export function xaAirH2lEmitF64ToInt(rtn: unknown, xOp: unknown, kf: unknown, dst: unknown, st: unknown): unknown {
  const uv = xaAirH2lLookupUnboxedF64(xOp, st);
  const src = xaAirH2lStSrc(st);
  const brs = xaAirH2lFreshBlk(st);
  const sblk = head(brs);
  const brj = xaAirH2lFreshBlk(tail(brs));
  const jblk = head(brj);
  const fr = xaAirH2lUnboxF64Chk(xOp, kf, sblk, src, tail(brj));
  const ir = xaAirH2lEmitFresh("i64", "l.cvt.i64.f64", [[sym("var"), head(fr)]], tail(fr));
  const shr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(ir)], [sym("imm-i"), 3n]], tail(ir));
  const bkr = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(shr)], [sym("imm-i"), 3n]], tail(shr));
  const st1 = xaAirH2lWordGuard("l.eq", [[sym("var"), head(bkr)], [sym("var"), head(ir)]], sblk, src, tail(bkr));
  const wr = xaAirH2lEmitFreshAttrs("val", "l.fix.word", [[sym("var"), head(shr)]], [["tag0", true]], st1);
  const st2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(wr)], src), tail(wr));
  const st3 = xaAirH2lOpenBlk(sblk, null, ["cold"], st2);
  const ar = (
    (uv === null)
      ? cons(xOp, st3)
      : (() => {
        const bx = xaAirH2lBoxF64To(uv, null, null, null, st3);
        return cons([sym("var"), head(bx)], tail(bx));
      })()
  );
  const cr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), rtn], head(ar)], tail(ar));
  const st4 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(cr)], src), tail(cr));
  return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st4);
}

/**
 * Lower `(f64 x)` on a value proven non-string (`int`, `bigint`, `f64`, `number`, etc.) via inline fixnum
 * conversion + cold `rt_b_f64_i64` (preserving `eq` on existing `f64` boxes with zero string-parser pull-in),
 * delegating to unboxed lowering when `elidebox` hits.
 */
export function xaAirH2lEmitF64Num(numOp: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  if (((!(dst === null)) && al_truthy(xaSbHasP(dst, xaAirH2lStElidebox(st))))) {
    return xaAirH2lEmitF64DynUnboxedEx(numOp, dst, true, st);
  } else {
    const src = xaAirH2lStSrc(st);
    const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [numOp], st);
    const w = head(wr);
    const tgr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), w], [sym("imm-i"), 7n]], tail(wr));
    const ifr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 0n]], tail(tgr));
    const brf = xaAirH2lFreshBlk(tail(ifr));
    const fblk = head(brf);
    const brs = xaAirH2lFreshBlk(tail(brf));
    const sblk = head(brs);
    const brj = xaAirH2lFreshBlk(tail(brs));
    const jblk = head(brj);
    const rvr = ((dst === null) ? xaAirH2lFreshVal(tail(brj)) : cons(dst, tail(brj)));
    const r_dst = head(rvr);
    const st1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ifr), fblk, null, sblk, null, src), tail(rvr));
    const st2 = xaAirH2lOpenBlk(fblk, null, null, st1);
    const sr = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), w], [sym("imm-i"), 3n]], st2);
    const cvr = xaAirH2lEmitFresh("f64", "l.cvt.f64.i64", [[sym("var"), head(sr)]], tail(sr));
    const bxr = xaAirH2lBoxF64To(head(cvr), null, null, null, tail(cvr));
    const st3 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(bxr)], src), tail(bxr));
    const st4 = xaAirH2lOpenBlk(sblk, null, ["cold"], st3);
    const cr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), "rt_b_f64_i64"], numOp], st4);
    const st5 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(cr)], src), tail(cr));
    return xaAirH2lOpenBlk(jblk, [[r_dst, "val", null]], null, st5);
  }
}

/**
 * Lower an elided-box `(f64 x)` on a dynamic value directly into an unboxed `f64` join value (inline
 * fixnum convert or cold `rt_f64_from_i64_u` when `num-only-p`, else cold `rt_b_f64` + `rt_f64_unbox`).
 */
export function xaAirH2lEmitF64DynUnboxedEx(numOp: unknown, dst: unknown, numOnlyP: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [numOp], st);
  const w = head(wr);
  const tgr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), w], [sym("imm-i"), 7n]], tail(wr));
  const ifr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 0n]], tail(tgr));
  const brf = xaAirH2lFreshBlk(tail(ifr));
  const fblk = head(brf);
  const brs = xaAirH2lFreshBlk(tail(brf));
  const sblk = head(brs);
  const brj = xaAirH2lFreshBlk(tail(brs));
  const jblk = head(brj);
  const fvr = xaAirH2lFreshVal(tail(brj));
  const f_res = head(fvr);
  const st1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ifr), fblk, null, sblk, null, src), tail(fvr));
  const st2 = xaAirH2lOpenBlk(fblk, null, null, st1);
  const sr = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), w], [sym("imm-i"), 3n]], st2);
  const cvr = xaAirH2lEmitFresh("f64", "l.cvt.f64.i64", [[sym("var"), head(sr)]], tail(sr));
  const st3 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(cvr)], src), tail(cvr));
  const st4 = xaAirH2lOpenBlk(sblk, null, ["cold"], st3);
  const uvr = (
    al_truthy(numOnlyP)
      ? xaAirH2lEmitFresh("f64", "call.rt", [[sym("imm-sym"), "rt_f64_from_i64_u"], numOp], st4)
      : (() => {
        const bvr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), "rt_b_f64"], numOp], st4);
        return xaAirH2lEmitFresh(
          "f64",
          "call.rt",
          [[sym("imm-sym"), "rt_f64_unbox"], [sym("var"), head(bvr)]],
          tail(bvr)
        );
      })()
  );
  const st5 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(uvr)], src), tail(uvr));
  const st6 = xaAirH2lOpenBlk(jblk, [[f_res, "f64", null]], null, st5);
  return xaAirH2lStSetF64map(st6, xaSbPut(dst, f_res, xaAirH2lStF64map(st6)));
}

/** Legacy wrapper for `xa-air-h2l-emit-f64-dyn-unboxed-ex` using general `rt_b_f64`. */
export function xaAirH2lEmitF64DynUnboxed(numOp: unknown, dst: unknown, st: unknown): unknown {
  return xaAirH2lEmitF64DynUnboxedEx(numOp, dst, null, st);
}

/**
 * True when `call.rt` target `rtn` always produces an integer or f64 value (never a string), so `(f64 x)` can use
 * `rt_b_f64_i64` / `rt_f64_from_i64_u` without pulling `rt_f64_parse_str` into the binary.
 */
// local
function xaAirH2lRtNumRetP(rtn: unknown): unknown {
  return (
    al_equal(rtn, "rt_add2")
      ? true
      : (
        al_equal(rtn, "rt_sub2")
          ? true
          : (
            al_equal(rtn, "rt_mul2")
              ? true
              : (
                al_equal(rtn, "rt_div2")
                  ? true
                  : (
                    al_equal(rtn, "rt_mod2")
                      ? true
                      : (
                        al_equal(rtn, "rt_neg")
                          ? true
                          : (
                            al_equal(rtn, "rt_i64_to_val")
                              ? true
                              : (
                                al_equal(rtn, "rt_u64_to_val")
                                  ? true
                                  : (
                                    al_equal(rtn, "rt_w1d_i64_to_val")
                                      ? true
                                      : (
                                        al_equal(rtn, "rt_w1d_u64_to_val")
                                          ? true
                                          : (
                                            al_equal(rtn, "rt_b_i64_vec_ref")
                                              ? true
                                              : (
                                                al_equal(rtn, "rt_b_i32_vec_ref")
                                                  ? true
                                                  : (
                                                    al_equal(rtn, "rt_b_u8_vec_ref")
                                                      ? true
                                                      : (
                                                        al_equal(rtn, "rt_b_f64_vec_ref")
                                                          ? true
                                                          : (
                                                            al_equal(rtn, "rt_b_f32_vec_ref")
                                                              ? true
                                                              : (
                                                                al_equal(rtn, "rt_b_int")
                                                                  ? true
                                                                  : (
                                                                    al_equal(rtn, "rt_b_f64_to_int")
                                                                      ? true
                                                                      : (
                                                                        al_equal(rtn, "rt_b_f64")
                                                                          ? true
                                                                          : (
                                                                            al_equal(rtn, "rt_b_f64_i64")
                                                                              ? true
                                                                              : (
                                                                                al_equal(rtn, "rt_b_f64_add")
                                                                                  ? true
                                                                                  : (
                                                                                    al_equal(rtn, "rt_b_f64_sub")
                                                                                      ? true
                                                                                      : (
                                                                                        al_equal(rtn, "rt_b_f64_mul")
                                                                                          ? true
                                                                                          : (
                                                                                            al_equal(rtn, "rt_b_f64_div")
                                                                                              ? true
                                                                                              : (
                                                                                                al_equal(rtn, "rt_b_f64_sqrt")
                                                                                                  ? true
                                                                                                  : (
                                                                                                    al_equal(rtn, "rt_b_f64_floor")
                                                                                                      ? true
                                                                                                      : (
                                                                                                        al_equal(rtn, "rt_b_f64_ceil")
                                                                                                          ? true
                                                                                                          : (
                                                                                                            al_equal(rtn, "rt_b_f64_trunc")
                                                                                                              ? true
                                                                                                              : (
                                                                                                                al_equal(rtn, "rt_b_f64_vec_sum")
                                                                                                                  ? true
                                                                                                                  : (
                                                                                                                    al_equal(rtn, "rt_b_f64_vec_dot")
                                                                                                                      ? true
                                                                                                                      : (
                                                                                                                        al_equal(rtn, "rt_b_i64_vec_sum")
                                                                                                                          ? true
                                                                                                                          : (
                                                                                                                            al_equal(rtn, "rt_b_i32_vec_sum")
                                                                                                                              ? true
                                                                                                                              : (
                                                                                                                                al_equal(rtn, "rt_b_u8_vec_sum")
                                                                                                                                  ? true
                                                                                                                                  : (
                                                                                                                                    al_equal(rtn, "rt_b_bytes_byte")
                                                                                                                                      ? true
                                                                                                                                      : (
                                                                                                                                        al_equal(rtn, "rt_b_bytes_u16_at")
                                                                                                                                          ? true
                                                                                                                                          : (
                                                                                                                                            al_equal(rtn, "rt_b_bytes_u32_at")
                                                                                                                                              ? true
                                                                                                                                              : (
                                                                                                                                                al_equal(rtn, "rt_b_bytes_u56_at")
                                                                                                                                                  ? true
                                                                                                                                                  : (
                                                                                                                                                    al_equal(rtn, "rt_b_bytes_u64_at")
                                                                                                                                                      ? true
                                                                                                                                                      : (
                                                                                                                                                        al_equal(rtn, "rt_b_bytes_i64_at")
                                                                                                                                                          ? true
                                                                                                                                                          : (
                                                                                                                                                            al_equal(rtn, "rt_b_length")
                                                                                                                                                              ? true
                                                                                                                                                              : (
                                                                                                                                                                al_equal(rtn, "rt_b_len")
                                                                                                                                                                  ? true
                                                                                                                                                                  : (
                                                                                                                                                                    al_equal(rtn, "rt_b_string_length")
                                                                                                                                                                      ? true
                                                                                                                                                                      : (
                                                                                                                                                                        al_equal(rtn, "rt_b_vec_len")
                                                                                                                                                                          ? true
                                                                                                                                                                          : (
                                                                                                                                                                            al_equal(rtn, "rt_b_map_len")
                                                                                                                                                                              ? true
                                                                                                                                                                              : (
                                                                                                                                                                                al_equal(rtn, "rt_b_slice_len")
                                                                                                                                                                                  ? true
                                                                                                                                                                                  : (
                                                                                                                                                                                    al_equal(rtn, "rt_b_char_code")
                                                                                                                                                                                      ? true
                                                                                                                                                                                      : (
                                                                                                                                                                                        al_equal(rtn, "rt_b_char_code_at")
                                                                                                                                                                                          ? true
                                                                                                                                                                                          : (
                                                                                                                                                                                            al_equal(rtn, "rt_b_i64_popcnt")
                                                                                                                                                                                              ? true
                                                                                                                                                                                              : (
                                                                                                                                                                                                al_equal(rtn, "rt_b_i64_ctz")
                                                                                                                                                                                                  ? true
                                                                                                                                                                                                  : (
                                                                                                                                                                                                    al_equal(rtn, "rt_b_i64_clz")
                                                                                                                                                                                                      ? true
                                                                                                                                                                                                      : al_or(stringEqAt(rtn, 0n, "rt_b_fx"), () => stringEqAt(rtn, 0n, "rt_b_u64"))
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
          )
      )
  );
}

/** Check whether every incoming edge argument at parameter index `pos` of block `bname` is numeric (`xa-air-h2l-op-is-num-p`). */
// local
function xaAirH2lPhiEdgesNumP(ops: unknown, bname: unknown, pos: unknown, valtbl: unknown, blocks: unknown, kmap: unknown, fuel: unknown, seenAny: unknown): unknown {
  if ((ops === null)) {
    return seenAny;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("blk-ref")) && al_equal(xaAirVOpArg1(head(ops)), bname))) {
    const ea = xaAirVOpArg2(head(ops));
    if (((pos < xaListLen(ea)) && al_truthy(xaAirH2lOpIsNumP(nth(pos, ea), valtbl, blocks, kmap, fuel)))) {
      return xaAirH2lPhiEdgesNumP(tail(ops), bname, pos, valtbl, blocks, kmap, fuel, true);
    } else {
      return sym("fail");
    }
  } else if (al_eq(xaAirVOpTag(head(ops)), sym("sw-arm"))) {
    return xaAirH2lPhiEdgesNumP(cons(nth(2n, head(ops)), tail(ops)), bname, pos, valtbl, blocks, kmap, fuel, seenAny);
  } else {
    return xaAirH2lPhiEdgesNumP(tail(ops), bname, pos, valtbl, blocks, kmap, fuel, seenAny);
  }
}

/** Scan blocks `b..nb-1` checking that every incoming edge to block `bname` passes a numeric arg at `pos`. */
// local
function xaAirH2lPhiBlksNumP(blocks: unknown, b: unknown, nb: unknown, bname: unknown, pos: unknown, valtbl: unknown, kmap: unknown, fuel: unknown, seenAny: unknown): unknown {
  if ((b >= nb)) {
    return seenAny;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
    const r = (
      (tm === null)
        ? seenAny
        : xaAirH2lPhiEdgesNumP(xaAirTermArgs(tm), bname, pos, valtbl, blocks, kmap, fuel, seenAny)
    );
    if (al_eq(r, sym("fail"))) {
      return null;
    } else {
      return xaAirH2lPhiBlksNumP(blocks, al_wrap((b + 1n)), nb, bname, pos, valtbl, kmap, fuel, r);
    }
  }
}

/** Return 0-based index of parameter `vn` in `bparams`, or -1 if absent. */
// local
function xaAirH2lBparamPos(bparams: unknown, vn: unknown, i: unknown): unknown {
  if ((bparams === null)) {
    return -1n;
  } else if (al_equal(xaAirVParamName(head(bparams)), vn)) {
    return i;
  } else {
    return xaAirH2lBparamPos(tail(bparams), vn, al_wrap((i + 1n)));
  }
}

/** True when AIR-H operand `opnd` is statically guaranteed to be an integer or f64 (never a string). */
// local
function xaAirH2lOpIsNumP(opnd: unknown, valtbl: unknown, blocks: unknown, kmap: unknown, fuel: unknown): unknown {
  const tg = xaAirVOpTag(opnd);
  if ((al_eq(tg, sym("imm-i")) || al_eq(tg, sym("imm-f")))) {
    return true;
  } else if ((!(al_eq(tg, sym("var"))))) {
    return null;
  } else {
    const vn = xaAirVOpArg1(opnd);
    const km = ((kmap === null) ? null : (kmap.get(vn) ?? null));
    const ve = xaAirVValEntry(vn, valtbl);
    if ((al_equal(km, "fix") || al_equal(km, "f64") || al_equal(km, "bigint"))) {
      return true;
    } else if ((ve === null)) {
      return null;
    } else if (al_truthy((() => {
      const kk = xaAirH2lOpKnownKind(opnd, kmap, valtbl, blocks);
      return (
        al_equal(kk, "fix")
          ? true
          : (
            al_equal(kk, "f64")
              ? true
              : (al_equal(kk, "bigint") ? true : xaAirVHasFactP(nth(2n, ve), "fix"))
          )
      );
    })())) {
      return true;
    } else if ((numberp(nth(3n, ve)) &&
      (nth(3n, ve) >= 0n) &&
      numberp(nth(4n, ve)) &&
      (nth(4n, ve) >= 0n) &&
      (!(blocks === null)) &&
      (nth(3n, ve) < al_len(blocks)))) {
      const ins = al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, nth(3n, ve))), nth(4n, ve));
      const op = al_str(xaAirInstOp(ins));
      const ias = xaAirInstArgs(ins);
      if ((al_equal(op, "h.add") ||
        al_equal(op, "h.sub") ||
        al_equal(op, "h.mul") ||
        al_equal(op, "h.div") ||
        al_equal(op, "h.mod") ||
        al_equal(op, "h.f64.box") ||
        al_equal(op, "l.fix.word") ||
        al_truthy(stringEqAt(op, 0n, "h.fx.")))) {
        return true;
      } else if ((al_equal(op, "h.const") &&
        pairp(ias) &&
        (al_eq(xaAirVOpTag(head(ias)), sym("imm-i")) || al_eq(xaAirVOpTag(head(ias)), sym("imm-f"))))) {
        return true;
      } else if ((al_equal(op, "call.rt") && pairp(ias) && al_eq(xaAirVOpTag(head(ias)), sym("imm-sym")))) {
        return xaAirH2lRtNumRetP(al_str(xaAirVOpArg1(head(ias))));
      } else if ((al_equal(op, "l.select") && (fuel > 0n) && (xaListLen(ias) === 3n))) {
        return xaAirH2lSelectNumP(nth(1n, ias), nth(2n, ias), valtbl, blocks, kmap, al_wrap((fuel - 1n)));
      } else if (((al_equal(op, "h.refine") || al_equal(op, "h.check")) && (fuel > 0n) && pairp(ias))) {
        return xaAirH2lOpIsNumP((al_equal(op, "h.check") ? nth(1n, ias) : nth(0n, ias)), valtbl, blocks, kmap, al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    } else if (((fuel > 0n) &&
      numberp(nth(3n, ve)) &&
      (nth(3n, ve) > 0n) &&
      (nth(4n, ve) < 0n) &&
      (!(blocks === null)) &&
      (nth(3n, ve) < al_len(blocks)))) {
      const blk = al_vec_ref(blocks, nth(3n, ve));
      const pos = xaAirH2lBparamPos(xaAirBlkParams(blk), vn, 0n);
      return (
        (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))
          ? (
            (pos >= 0n)
              ? xaAirH2lPhiBlksNumP(blocks, 0n, al_len(blocks), xaAirBlkName(blk), pos, valtbl, kmap, al_wrap((fuel - 1n)), null)
              : null
          )
          : null
      );
    } else {
      return null;
    }
  }
}

/** Non-self-recursive helper checking both arms of `l.select` are numeric (keeps `xa-air-h2l-op-is-num-p` Stage-0 tail-only). */
// local
function xaAirH2lSelectNumP(a: unknown, b: unknown, valtbl: unknown, blocks: unknown, kmap: unknown, fuel: unknown): unknown {
  return (
    al_truthy(xaAirH2lOpIsNumP(a, valtbl, blocks, kmap, fuel))
      ? xaAirH2lOpIsNumP(b, valtbl, blocks, kmap, fuel)
      : null
  );
}

/**
 * Lower `rt_b_f64_{add,sub,mul,div}` into inline unbox + `l.fadd/fsub/fmul/fdiv` + box (eliding
 * guards/boxing when proven safe), with cold runtime fallback.
 */
export function xaAirH2lEmitF64Bin(lop: unknown, rtn: unknown, aOp: unknown, bOp: unknown, ka: unknown, kb: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  const ka1 = (al_truthy(ka) ? ka : al_bool((!(xaAirH2lLookupUnboxedF64(aOp, st) === null))));
  const kb1 = (al_truthy(kb) ? kb : al_bool((!(xaAirH2lLookupUnboxedF64(bOp, st) === null))));
  if ((al_truthy(ka1) && al_truthy(kb1))) {
    const src = xaAirH2lStSrc(st);
    const ar = xaAirH2lUnboxF64Chk(aOp, true, null, src, st);
    const br = xaAirH2lUnboxF64Chk(bOp, true, null, src, tail(ar));
    const vr = xaAirH2lEmitFresh("f64", lop, [[sym("var"), head(ar)], [sym("var"), head(br)]], tail(br));
    return tail(xaAirH2lBoxF64To(head(vr), dst, facts, attrs, tail(vr)));
  } else {
    const src = xaAirH2lStSrc(st);
    const brs = xaAirH2lFreshBlk(st);
    const sblk = head(brs);
    const brj = xaAirH2lFreshBlk(tail(brs));
    const jblk = head(brj);
    const ar = xaAirH2lUnboxF64Chk(aOp, ka1, sblk, src, tail(brj));
    const br = xaAirH2lUnboxF64Chk(bOp, kb1, sblk, src, tail(ar));
    const vr = xaAirH2lEmitFresh("f64", lop, [[sym("var"), head(ar)], [sym("var"), head(br)]], tail(br));
    const bxr = xaAirH2lBoxF64To(head(vr), null, null, null, tail(vr));
    const st1 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(bxr)], src), tail(bxr));
    const st2 = xaAirH2lOpenBlk(sblk, null, ["cold"], st1);
    const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), rtn], aOp, bOp], st2);
    const st3 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(svr)], src), tail(svr));
    return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st3);
  }
}

/** Map unary boxed f64 runtime builtin name to its AIR-L opcode, or nil. */
export function xaAirH2lF64UnLop(rtn: unknown): unknown {
  if (al_equal(rtn, "rt_b_f64_sqrt")) {
    return "l.fsqrt";
  } else if (al_equal(rtn, "rt_b_f64_floor")) {
    return "l.ffloor";
  } else if (al_equal(rtn, "rt_b_f64_ceil")) {
    return "l.fceil";
  } else if (al_equal(rtn, "rt_b_f64_trunc")) {
    return "l.ftrunc";
  } else {
    return null;
  }
}

/** Lower unary f64 builtins (`rt_b_f64_{sqrt,floor,ceil,trunc}`) into inline unbox + AIR-L op + box with fallback. */
export function xaAirH2lEmitF64Unop(lop: unknown, rtn: unknown, aOp: unknown, ka: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  const ka1 = (al_truthy(ka) ? ka : al_bool((!(xaAirH2lLookupUnboxedF64(aOp, st) === null))));
  if (al_truthy(ka1)) {
    const ar = xaAirH2lUnboxF64Chk(aOp, true, null, xaAirH2lStSrc(st), st);
    const vr = xaAirH2lEmitFresh("f64", lop, [[sym("var"), head(ar)]], tail(ar));
    return tail(xaAirH2lBoxF64To(head(vr), dst, facts, attrs, tail(vr)));
  } else {
    const src = xaAirH2lStSrc(st);
    const brs = xaAirH2lFreshBlk(st);
    const sblk = head(brs);
    const brj = xaAirH2lFreshBlk(tail(brs));
    const jblk = head(brj);
    const ar = xaAirH2lUnboxF64Chk(aOp, null, sblk, src, tail(brj));
    const vr = xaAirH2lEmitFresh("f64", lop, [[sym("var"), head(ar)]], tail(ar));
    const bxr = xaAirH2lBoxF64To(head(vr), null, null, null, tail(vr));
    const st1 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(bxr)], src), tail(bxr));
    const st2 = xaAirH2lOpenBlk(sblk, null, ["cold"], st1);
    const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), rtn], aOp], st2);
    const st3 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(svr)], src), tail(svr));
    return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st3);
  }
}

/**
 * Lower `rt_b_f64_{lt,gt,eq}` into inline unbox + `l.fcmp` + `l.select` of `t`/`nil`, with cold runtime
 * fallback on non-f64 inputs.
 */
export function xaAirH2lEmitF64Cmp(pred: unknown, rtn: unknown, aOp: unknown, bOp: unknown, ka: unknown, kb: unknown, dst: unknown, st: unknown): unknown {
  const ka1 = (al_truthy(ka) ? ka : al_bool((!(xaAirH2lLookupUnboxedF64(aOp, st) === null))));
  const kb1 = (al_truthy(kb) ? kb : al_bool((!(xaAirH2lLookupUnboxedF64(bOp, st) === null))));
  if ((al_truthy(ka1) && al_truthy(kb1))) {
    const src = xaAirH2lStSrc(st);
    const ar = xaAirH2lUnboxF64Chk(aOp, true, null, src, st);
    const br = xaAirH2lUnboxF64Chk(bOp, true, null, src, tail(ar));
    const cr = xaAirH2lEmitFresh(
      "b1",
      "l.fcmp",
      [[sym("imm-sym"), pred], [sym("var"), head(ar)], [sym("var"), head(br)]],
      tail(br)
    );
    const tvr = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-t")]], tail(cr));
    const nvr = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-nil")]], tail(tvr));
    return xaAirH2lEmitDst(
      dst,
      "val",
      "l.select",
      [[sym("var"), head(cr)], [sym("var"), head(tvr)], [sym("var"), head(nvr)]],
      null,
      tail(nvr)
    );
  } else {
    const src = xaAirH2lStSrc(st);
    const brs = xaAirH2lFreshBlk(st);
    const sblk = head(brs);
    const brj = xaAirH2lFreshBlk(tail(brs));
    const jblk = head(brj);
    const ar = xaAirH2lUnboxF64Chk(aOp, ka1, sblk, src, tail(brj));
    const br = xaAirH2lUnboxF64Chk(bOp, kb1, sblk, src, tail(ar));
    const cr = xaAirH2lEmitFresh(
      "b1",
      "l.fcmp",
      [[sym("imm-sym"), pred], [sym("var"), head(ar)], [sym("var"), head(br)]],
      tail(br)
    );
    const tvr = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-t")]], tail(cr));
    const nvr = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-nil")]], tail(tvr));
    const selr = xaAirH2lEmitFresh(
      "val",
      "l.select",
      [[sym("var"), head(cr)], [sym("var"), head(tvr)], [sym("var"), head(nvr)]],
      tail(nvr)
    );
    const st1 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(selr)], src), tail(selr));
    const st2 = xaAirH2lOpenBlk(sblk, null, ["cold"], st1);
    const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), rtn], aOp, bOp], st2);
    const st3 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(svr)], src), tail(svr));
    return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st3);
  }
}

/**
 * Lower `h.f64.unbox` by forwarding a cached unboxed `f64`, loading offset 3 for known f64, or guarding
 * with cold `rt_f64_unbox` fallback.
 */
export function xaAirH2lEmitF64Unbox(xOp: unknown, knownF64: unknown, dst: unknown, st: unknown): unknown {
  const uv = xaAirH2lLookupUnboxedF64(xOp, st);
  if (((!(uv === null)) && (!(dst === null)) && al_truthy(xaSbHasP(dst, xaAirH2lStLocalf(st))))) {
    return xaAirH2lStSetSubst(st, xaSbPut(dst, uv, xaAirH2lStSubst(st)));
  } else if ((!(uv === null))) {
    return xaAirH2lEmitDst(dst, "f64", "l.fsub", [[sym("var"), uv], [sym("imm-f"), "0.0"]], null, st);
  } else if (al_truthy(knownF64)) {
    return xaAirH2lEmitDst(dst, "f64", "l.load", [[sym("imm-type"), "f64"], xOp, [sym("imm-i"), 3n]], null, st);
  } else {
    const src = xaAirH2lStSrc(st);
    const brs = xaAirH2lFreshBlk(st);
    const sblk = head(brs);
    const brj = xaAirH2lFreshBlk(tail(brs));
    const jblk = head(brj);
    const fr = xaAirH2lUnboxF64Chk(xOp, null, sblk, src, tail(brj));
    const st1 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fr)], src), tail(fr));
    const st2 = xaAirH2lOpenBlk(sblk, null, ["cold"], st1);
    const svr = xaAirH2lEmitFresh("f64", "call.rt", [[sym("imm-sym"), "rt_f64_unbox"], xOp], st2);
    const st3 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(svr)], src), tail(svr));
    return xaAirH2lOpenBlk(jblk, [[dst, "f64", null]], null, st3);
  }
}

/**
 * Re-box an `i64` index operand back to `val` before lowering container ops (`h.vec.ref`/`set`,
 * `h.str.byte`) to runtime fallback calls.
 */
export function xaAirH2lBoxI64IdxOp(op: unknown, args: unknown, valtbl: unknown, st: unknown): unknown {
  if (((al_equal(op, "h.vec.ref") ||
      al_equal(op, "h.vec.set") ||
      al_equal(op, "h.vec.set.reuse") ||
      al_equal(op, "h.str.byte")) &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "i64"))) {
    const br = xaAirH2lBoxI64Idx(nth(1n, args), st);
    const vop = head(br);
    const nargs = (
      pairp(tail(tail(args)))
        ? cons(nth(0n, args), cons(vop, tail(tail(args))))
        : [nth(0n, args), vop]
    );
    return cons(nargs, tail(br));
  } else {
    return cons(args, st);
  }
}

/** Ensure FBIP in-place reuse ops (`*.reuse`) retain a `("reuse" t)` attribute when lowered to `call.rt`. */
export function xaAirH2lReuseAttrs(op: unknown, attrs: unknown): unknown {
  if (((al_equal(op, "h.vec.set.reuse") ||
      al_equal(op, "h.map.put.reuse") ||
      al_equal(op, "h.rev.reuse")) &&
    (xaAirVGetAttr(attrs, "reuse") === null) &&
    (!(al_truthy(xaAirVInListP("reuse", attrs)))))) {
    return cons(["reuse", true], attrs);
  } else {
    return attrs;
  }
}

/**
 * Extract a compile-time non-negative index within `[0, max-k]` from an `i64` immediate or constant
 * fixnum for direct-offset loads.
 */
export function xaAirH2lConstNonnegIdx(idxOp: unknown, isI64: unknown, bConst: unknown, maxK: unknown): unknown {
  if (al_truthy(isI64)) {
    if (al_eq(xaAirVOpTag(idxOp), sym("imm-i"))) {
      const k = xaAirVOpArg1(idxOp);
      if ((numberp(k) && (!f64p(k)) && (k >= 0n) && (k <= maxK))) {
        return k;
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if (((!(bConst === null)) && (tail(bConst) >= 0n) && (tail(bConst) <= maxK))) {
    return tail(bConst);
  } else {
    return null;
  }
}

/**
 * Lower `rt_b_f64_to_str` to `rt_f64_to_str_raw` when the input is an unboxed/known f64 or known fixnum,
 * avoiding intermediate boxing.
 */
export function xaAirH2lEmitF64ToStr(ins: unknown, args: unknown, origArgs: unknown, dsts: unknown, facts: unknown, attrs: unknown, kmap: unknown, kfix1: unknown, bConst: unknown, src: unknown, st: unknown): unknown {
  const a0 = nth(1n, args);
  const oa0 = ((pairp(origArgs) && pairp(tail(origArgs))) ? nth(1n, origArgs) : a0);
  const uv = xaAirH2lLookupUnboxedF64(a0, st);
  const kf = al_or(xaAirH2lOpIsKindP(oa0, kmap, "f64"), () => xaAirH2lOpIsKindP(a0, kmap, "f64"));
  if ((!(uv === null))) {
    return xaAirH2lEmitFacts(
      dsts,
      "call.rt",
      [[sym("imm-sym"), "rt_f64_to_str_raw"], [sym("var"), uv]],
      facts,
      attrs,
      st
    );
  } else if (al_truthy(kf)) {
    const fr = xaAirH2lEmitFresh("f64", "l.load", [[sym("imm-type"), "f64"], a0, [sym("imm-i"), 3n]], st);
    return xaAirH2lEmitFacts(
      dsts,
      "call.rt",
      [[sym("imm-sym"), "rt_f64_to_str_raw"], [sym("var"), head(fr)]],
      facts,
      attrs,
      tail(fr)
    );
  } else if (al_truthy(kfix1)) {
    const fr = (
      (!(bConst === null))
        ? xaAirH2lEmitFresh("f64", "l.cvt.f64.i64", [[sym("imm-i"), tail(bConst)]], st)
        : (() => {
          const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [a0], st);
          const sr = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(wr)], [sym("imm-i"), 3n]], tail(wr));
          return xaAirH2lEmitFresh("f64", "l.cvt.f64.i64", [[sym("var"), head(sr)]], tail(sr));
        })()
    );
    return xaAirH2lEmitFacts(
      dsts,
      "call.rt",
      [[sym("imm-sym"), "rt_f64_to_str_raw"], [sym("var"), head(fr)]],
      facts,
      attrs,
      tail(fr)
    );
  } else {
    return xaAirH2lEmitInst(xaAirMkInst(dsts, xaAirInstOp(ins), args, facts, src, attrs), st);
  }
}

/**
 * True when the H->L kind map proves variable `x-op` is an `f64` or a fixnum, the exact kinds a `h.check` of that kind
 * tests (its result is already substituted by its source): the same map licenses every consumer's unchecked fast path,
 * and an inlined `f64` helper's parameter guard on a typed-vector element read is the case AIR-H facts cannot see.
 */
export function xaAirH2lCheckKnownP(kind: unknown, xOp: unknown, kmap: unknown): unknown {
  return (
    al_eq(xaAirVOpTag(xOp), sym("var")) &&
    (
      (al_equal(kind, "f64") || al_equal(kind, "fix")) &&
      al_equal(xaSbGetVal(xaAirVOpArg1(xOp), kmap), kind)
    )
  );
}

/** Dispatch one AIR-H instruction via O(1) flat-vector field reads; forward unchanged instructions verbatim. */
export function xaAirH2lInst(ins: unknown, valtbl: unknown, blocks: unknown, st: unknown): unknown {
  const isv = vecp(ins);
  const dsts = (al_truthy(isv) ? al_vec_ref(ins, 1n) : xaAirInstDsts(ins));
  const op0 = (al_truthy(isv) ? al_vec_ref(ins, 2n) : xaAirInstOp(ins));
  const op = (stringp(op0) ? op0 : al_str(op0));
  const src = (al_truthy(isv) ? al_vec_ref(ins, 5n) : xaAirInstSrc(ins));
  const c0st = al_vec_ref(st, 5n);
  const st0 = (al_eq(al_vec_ref(c0st, 3n), src) ? st : xaAirH2lStSetSrc(st, src));
  const vs = xaAirH2lStVs(st0);
  const action = ((vs === null) ? null : xaAirH2lVsAction(dsts, vs));
  if (al_eq(action, sym("skip"))) {
    return st0;
  } else if ((!(action === null))) {
    return xaAirH2lEmitDst(
      head(head(dsts)),
      "b1",
      "l.eq",
      [[sym("imm-i"), 0n], [sym("imm-i"), (al_eq(action, true) ? 0n : 1n)]],
      null,
      st0
    );
  } else {
    const origArgs = (al_truthy(isv) ? al_vec_ref(ins, 3n) : xaAirInstArgs(ins));
    const subst = al_vec_ref(al_vec_ref(st0, 5n), 2n);
    const args = (
      ((origArgs === null) || (al_len(subst) === 0n))
        ? origArgs
        : xaAirH2lSubstScan(origArgs, origArgs, subst)
    );
    const c0 = ((al_len(op) > 0n) ? al_at(op, 0n) : 0n);
    if (((c0 === 104n) && al_equal(op, "h.const"))) {
      const st1 = xaAirH2lEmitInst(ins, st0);
      if ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-data")))) {
        return xaAirH2lF64ConstRaw(dsts, args, st1);
      } else {
        return st1;
      }
    } else if (((c0 === 99n) && al_equal(op, "call"))) {
      const a0 = (al_truthy(isv) ? al_vec_ref(ins, 6n) : xaAirInstAttrs(ins));
      const gc = xaAirH2lGetorCallee(args, dsts, a0, valtbl, blocks, st0);
      if ((!(gc === null))) {
        return xaAirH2lLowerGetOr(gc, dsts, args, a0, st0);
      } else {
        const a1 = (
          ((!(a0 === null)) && (!(xaAirVGetAttr(a0, "bmask") === null)))
            ? xaAirH2lDropAttr(a0, "bmask")
            : a0
        );
        return xaAirH2lEmitInst(
          (
            (al_eq(args, origArgs) && al_eq(a1, a0))
              ? ins
              : xaAirMkInst(dsts, op0, args, (al_truthy(isv) ? al_vec_ref(ins, 4n) : xaAirInstFacts(ins)), src, a1)
          ),
          st0
        );
      }
    } else if ((((c0 === 108n) && al_truthy(stringEqAt(op, 0n, "l."))) ||
      ((c0 === 99n) && al_equal(op, "call.clo")))) {
      return xaAirH2lEmitInst(
        (
          al_eq(args, origArgs)
            ? ins
            : xaAirMkInst(
              dsts,
              op0,
              args,
              (al_truthy(isv) ? al_vec_ref(ins, 4n) : xaAirInstFacts(ins)),
              src,
              (al_truthy(isv) ? al_vec_ref(ins, 6n) : xaAirInstAttrs(ins))
            )
        ),
        st0
      );
    } else {
      return xaAirH2lInstH(ins, op0, op, dsts, origArgs, args, (al_truthy(isv) ? al_vec_ref(ins, 4n) : xaAirInstFacts(ins)), src, (al_truthy(isv) ? al_vec_ref(ins, 6n) : xaAirInstAttrs(ins)), subst, valtbl, blocks, st0);
    }
  }
}

/**
 * After an `h.const` of an interned `f64` datum, materialize its raw IEEE-754 bits once with an `l.bitcast` of the
 * exact pattern (`-0.0` keeps its sign bit; a NaN keeps the load) and record them in `f64-unbox-map`: every inline f64
 * consumer the definition dominates uses that register instead of loading through the boxed constant, which DCE then
 * drops when nothing needs the box.
 */
export function xaAirH2lF64ConstRaw(dsts: unknown, args: unknown, st: unknown): unknown {
  const a = (pairp(args) ? head(args) : null);
  const fv = (
    (al_eq(xaAirVOpTag(a), sym("imm-data")) && pairp(dsts) && (tail(dsts) === null))
      ? xaSbGetVal(("$f:" + al_str(xaAirVOpArg1(a))), xaAirH2lStDkmap(st))
      : null
  );
  if (((!f64p(fv)) || (!(fv === fv)))) {
    return st;
  } else {
    const r = xaAirH2lEmitFresh(
      "f64",
      "l.bitcast",
      [[sym("imm-type"), "f64"], [sym("imm-i"), xaBeA64F64ToBits(fv)]],
      st
    );
    return xaAirH2lStSetF64map(tail(r), xaSbPut(head(head(dsts)), head(r), xaAirH2lStF64map(tail(r))));
  }
}

/** Lower simple H-ops before handing arithmetic and runtime specializations to the slow dispatch. */
// local
function xaAirH2lInstH(ins: unknown, op0: unknown, op: unknown, dsts: unknown, origArgs: unknown, args: unknown, facts: unknown, src: unknown, attrs: unknown, subst: unknown, valtbl: unknown, blocks: unknown, st0: unknown): unknown {
  if (al_equal(op, "h.refine")) {
    const a0 = nth(0n, args);
    if ((al_eq(xaAirVOpTag(a0), sym("var")) &&
      pairp(dsts) &&
      (xaSbGetVal(head(head(dsts)), subst) === null))) {
      return xaAirH2lEmitInst(
        (al_eq(args, origArgs) ? ins : xaAirMkInst(dsts, op0, args, facts, src, attrs)),
        st0
      );
    } else if (al_eq(xaAirVOpTag(a0), sym("var"))) {
      return st0;
    } else {
      const d0ty = (pairp(dsts) ? xaAirVDstType(head(dsts)) : null);
      const ty = ((d0ty === null) ? "val" : d0ty);
      if (al_equal(ty, "i64")) {
        return xaAirH2lEmitFacts(dsts, "l.add", [a0, [sym("imm-i"), 0n]], facts, attrs, st0);
      } else {
        return xaAirH2lEmitFacts(dsts, "h.const", [a0], facts, attrs, st0);
      }
    }
  } else if ((al_equal(op, "h.check") &&
    al_truthy(xaAirH2lCheckKnownP(xaAirVOpArg1(nth(0n, args)), nth(1n, args), xaAirH2lStKmap(st0))))) {
    return st0;
  } else if (al_equal(op, "h.check")) {
    const kind = xaAirVOpArg1(nth(0n, args));
    const xOp = nth(1n, args);
    const isVar = al_eq(xaAirVOpTag(xOp), sym("var"));
    const imr = (al_truthy(isVar) ? cons(null, st0) : xaAirH2lEmitFresh("val", "h.const", [xOp], st0));
    const chkOp = (al_truthy(isVar) ? xOp : [sym("var"), head(imr)]);
    const ir = xaAirH2lEmitIs(kind, chkOp, null, tail(imr));
    const cvar = head(ir);
    const bro = xaAirH2lFreshBlk(tail(ir));
    const oblk = head(bro);
    const i64P = al_equal(kind, "fix");
    const brt = (
      al_truthy(i64P)
        ? xaAirH2lFreshBlk(tail(bro))
        : xaAirH2lEnsureTypeTrapBlk("type", src, tail(bro))
    );
    const tblk = head(brt);
    const st1 = (
      al_truthy(i64P)
        ? (() => {
          const __th_1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(cvar, oblk, null, tblk, null, src), tail(brt));
          const __th_2 = xaAirH2lEmitTrapBlkVal(tblk, "i64", chkOp, src, __th_1);
          return xaAirH2lOpenBlk(oblk, null, null, __th_2);
        })()
        : (() => {
          const __th_1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(cvar, oblk, null, tblk, null, src), tail(brt));
          const __th_2 = xaAirH2lFinishLocalTrapBlk("type", tblk, src, __th_1);
          return xaAirH2lOpenBlk(oblk, null, null, __th_2);
        })()
    );
    if (al_truthy(isVar)) {
      return st1;
    } else {
      return xaAirH2lEmitFacts(dsts, "h.const", [xOp], facts, attrs, st1);
    }
  } else if (al_equal(op, "h.null?")) {
    const dst = (pairp(dsts) ? nth(0n, head(dsts)) : null);
    const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [nth(0n, args)], st0);
    return xaAirH2lEmitDst(dst, "b1", "l.eq", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], attrs, tail(wr));
  } else if ((al_equal(op, "h.eq") || al_equal(op, "h.ne"))) {
    const dst = (pairp(dsts) ? nth(0n, head(dsts)) : null);
    const lcmp = (al_equal(op, "h.eq") ? "l.eq" : "l.ne");
    const ar = xaAirH2lEmitFresh("i64", "l.val.bits", [nth(0n, args)], st0);
    const br = xaAirH2lEmitFresh("i64", "l.val.bits", [nth(1n, args)], tail(ar));
    return xaAirH2lEmitDst(dst, "b1", lcmp, [[sym("var"), head(ar)], [sym("var"), head(br)]], attrs, tail(br));
  } else if (al_equal(op, "h.is")) {
    const dst = (pairp(dsts) ? nth(0n, head(dsts)) : null);
    const kind = xaAirVOpArg1(nth(0n, args));
    const xOp = nth(1n, args);
    return tail(xaAirH2lEmitIs(kind, xOp, dst, st0));
  } else if (al_equal(op, "h.cons")) {
    return xaAirH2lEmitCons(nth(0n, args), nth(1n, args), (pairp(dsts) ? nth(0n, head(dsts)) : null), facts, attrs, st0);
  } else if (al_equal(op, "h.equal")) {
    const dst = (pairp(dsts) ? nth(0n, head(dsts)) : null);
    const hasA0 = pairp(args);
    const hasA1 = (al_truthy(hasA0) ? pairp(tail(args)) : null);
    const dkm = xaAirH2lStDkmap(st0);
    const kb1 = (al_truthy(hasA1) ? xaAirH2lEqvImmBits(nth(1n, args), valtbl, blocks) : null);
    const kb0 = (
      ((kb1 === null) && al_truthy(hasA0))
        ? xaAirH2lEqvImmBits(nth(0n, args), valtbl, blocks)
        : null
    );
    const s1 = (al_truthy(hasA1) ? xaAirH2lShortStrConst(nth(1n, args), valtbl, blocks, dkm) : null);
    const s0 = (
      ((s1 === null) && al_truthy(hasA0))
        ? xaAirH2lShortStrConst(nth(0n, args), valtbl, blocks, dkm)
        : null
    );
    if (((!(kb1 === null)) && al_truthy(hasA0) && al_eq(xaAirVOpTag(nth(0n, args)), sym("var")))) {
      const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [nth(0n, args)], st0);
      return xaAirH2lEmitDst(dst, "b1", "l.eq", [[sym("var"), head(wr)], [sym("imm-i"), kb1]], attrs, tail(wr));
    } else if (((!(kb0 === null)) && al_truthy(hasA1) && al_eq(xaAirVOpTag(nth(1n, args)), sym("var")))) {
      const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [nth(1n, args)], st0);
      return xaAirH2lEmitDst(dst, "b1", "l.eq", [[sym("var"), head(wr)], [sym("imm-i"), kb0]], attrs, tail(wr));
    } else if (((!(s1 === null)) &&
      al_truthy(hasA0) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      al_truthy(xaAirH2lOpMayBeKindP(nth(0n, args), xaAirH2lStKmap(st0), valtbl, blocks, "string")))) {
      return xaAirH2lEmitEqualStr(nth(0n, args), s1, dst, st0);
    } else if (((!(s0 === null)) &&
      al_truthy(hasA1) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
      al_truthy(xaAirH2lOpMayBeKindP(nth(1n, args), xaAirH2lStKmap(st0), valtbl, blocks, "string")))) {
      return xaAirH2lEmitEqualStr(nth(1n, args), s0, dst, st0);
    } else {
      const srr = xaAirH2lEmitFresh("val", "call.rt", cons([sym("imm-sym"), "rt_b_equal"], args), st0);
      const swr = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), head(srr)]], tail(srr));
      return xaAirH2lEmitDst(dst, "b1", "l.ne", [[sym("var"), head(swr)], [sym("imm-i"), 7n]], attrs, tail(swr));
    }
  } else if ((al_equal(op, "h.car") || al_equal(op, "h.cdr"))) {
    return xaAirH2lLowerCarCdr(op, dsts, origArgs, args, attrs, valtbl, blocks, st0);
  } else if ((al_equal(op, "h.vec.new") && (xaListLen(args) <= 12n))) {
    return xaAirH2lEmitVecNew(args, (pairp(dsts) ? nth(0n, head(dsts)) : null), facts, attrs, st0);
  } else {
    return xaAirH2lInstSlow(ins, op, dsts, origArgs, args, facts, src, attrs, valtbl, blocks, st0);
  }
}

/** Check the kind attribute and the operand's aliases before looking up its defining AIR instruction. */
export function xaAirH2lArgFixP(j: unknown, ak: unknown, origArgs: unknown, args: unknown, kmap: unknown, valtbl: unknown, blocks: unknown): unknown {
  return (
    al_equal(ak, "fix")
      ? true
      : al_or(
        xaAirH2lOpIsKindP(nth(j, origArgs), kmap, "fix"),
        () => (() => {
          const a = nth(j, args);
          return al_or(xaAirH2lOpIsKindP(a, kmap, "fix"), () => xaAirH2lOpKnownFixP(a, valtbl, blocks));
        })()
      )
  );
}

/** Choose the vector length fast path from known allocation, kind, or a published header. */
// local
function xaAirH2lLowerVecLenOp(origArgs: unknown, args: unknown, valtbl: unknown, st0: unknown, kmap: unknown, dst: unknown, hasA0: unknown, ak0: unknown): unknown {
  const kvn = al_or(xaAirH2lKnownVecNewP(nth(0n, args), valtbl), () => xaAirH2lVsPlainP(dst, st0));
  const kv = (
    al_truthy(kvn)
      ? kvn
      : (
        al_equal(ak0, "vec")
          ? true
          : al_or(
            (pairp(origArgs) ? xaAirH2lOpIsKindP(nth(0n, origArgs), kmap, "vec") : null),
            () => al_or(
              (al_truthy(hasA0) ? xaAirH2lOpIsKindP(nth(0n, args), kmap, "vec") : null),
              () => (al_truthy(hasA0) ? al_bool((!(xaAirH2lVsHdrGet(nth(0n, args), st0) === null))) : null)
            )
          )
      )
  );
  return xaAirH2lEmitVecLen(nth(0n, args), dst, kvn, kv, st0);
}

/** Resolve the vector and index facts, including normalized negative constant indices. */
// local
function xaAirH2lLowerVecRefOp(origArgs: unknown, args: unknown, valtbl: unknown, blocks: unknown, st0: unknown, kmap: unknown, dst: unknown, hasA0: unknown, ak0: unknown, ak1: unknown): unknown {
  const isI64 = al_equal(xaAirVOpType(nth(1n, args), valtbl), "i64");
  const bConst = (al_truthy(isI64) ? null : xaAirH2lConstFixnum(nth(1n, args), valtbl, blocks));
  const kfix1 = ((!(bConst === null)) ? true : xaAirH2lArgFixP(1n, ak1, origArgs, args, kmap, valtbl, blocks));
  const cvi = xaAirH2lConstVecInfo(nth(0n, args), valtbl, blocks, st0);
  const kvn = (
    (!(cvi === null))
      ? true
      : al_or(xaAirH2lKnownVecNewP(nth(0n, args), valtbl), () => xaAirH2lVsPlainP(dst, st0))
  );
  const kv = (
    al_truthy(kvn)
      ? kvn
      : (
        al_equal(ak0, "vec")
          ? true
          : al_or(
            (pairp(origArgs) ? xaAirH2lOpIsKindP(nth(0n, origArgs), kmap, "vec") : null),
            () => al_or(
              (al_truthy(hasA0) ? xaAirH2lOpIsKindP(nth(0n, args), kmap, "vec") : null),
              () => (al_truthy(hasA0) ? al_bool((!(xaAirH2lVsHdrGet(nth(0n, args), st0) === null))) : null)
            )
          )
      )
  );
  const ck0 = xaAirH2lConstNonnegIdx(nth(1n, args), isI64, bConst, 268435454n);
  const ck = ((ck0 === null) ? xaAirH2lVsNegk(dst, st0) : ck0);
  const nn = xaAirH2lIdxNonnegP(nth(1n, args), ck, valtbl);
  const cviInb = (
    (!(cvi === null))
      ? (
        ((!(ck === null)) && (ck < head(cvi)))
          ? true
          : (al_truthy(xaAirH2lStrByteIdxP(nth(1n, args), valtbl)) ? al_bool((head(cvi) >= 256n)) : null)
      )
      : null
  );
  const cviFix = ((!(cvi === null)) ? tail(cvi) : null);
  return xaAirH2lEmitVecRef(nth(0n, args), nth(1n, args), isI64, kfix1, nn, kvn, kv, ck, cviInb, cviFix, dst, st0);
}

/** Use a known string kind to omit the redundant length guard. */
// local
function xaAirH2lLowerStrLenOp(origArgs: unknown, args: unknown, st0: unknown, kmap: unknown, dst: unknown, hasA0: unknown, ak0: unknown): unknown {
  const ks = (
    al_equal(ak0, "string")
      ? true
      : al_or(
        (pairp(origArgs) ? xaAirH2lOpIsKindP(nth(0n, origArgs), kmap, "string") : null),
        () => (al_truthy(hasA0) ? xaAirH2lOpIsKindP(nth(0n, args), kmap, "string") : null)
      )
  );
  return xaAirH2lEmitStrLen(nth(0n, args), dst, ks, st0);
}

/** Resolve string and byte-index facts before emitting the guarded byte load. */
// local
function xaAirH2lLowerStrByteOp(origArgs: unknown, args: unknown, valtbl: unknown, blocks: unknown, st0: unknown, kmap: unknown, dst: unknown, hasA0: unknown, ak0: unknown, ak1: unknown): unknown {
  const ks = (
    al_equal(ak0, "string")
      ? true
      : al_or(
        (pairp(origArgs) ? xaAirH2lOpIsKindP(nth(0n, origArgs), kmap, "string") : null),
        () => (al_truthy(hasA0) ? xaAirH2lOpIsKindP(nth(0n, args), kmap, "string") : null)
      )
  );
  const isI64 = al_equal(xaAirVOpType(nth(1n, args), valtbl), "i64");
  const bConst = (al_truthy(isI64) ? null : xaAirH2lConstFixnum(nth(1n, args), valtbl, blocks));
  const kfix1 = ((!(bConst === null)) ? true : xaAirH2lArgFixP(1n, ak1, origArgs, args, kmap, valtbl, blocks));
  const ck = xaAirH2lConstNonnegIdx(nth(1n, args), isI64, bConst, 2147483600n);
  return xaAirH2lEmitStrByte(nth(0n, args), nth(1n, args), isI64, ks, kfix1, ck, dst, st0);
}

/**
 * Dispatch `h.map.get` to its specialized 1-level inline HAMT fast path (`-O2` non-compact: symbol, fixnum,
 * short-string, or dynamic; `-O1`/`--wasm-compact`: symbol-only inline, delegating other keys to `rt_b_map_get_raw`).
 */
// local
function xaAirH2lLowerMapGetOp(origArgs: unknown, args: unknown, valtbl: unknown, blocks: unknown, st0: unknown, kmap: unknown, dst: unknown, hasA1: unknown, ak1: unknown): unknown {
  const a1 = (al_truthy(hasA1) ? nth(1n, args) : null);
  const oa1 = ((pairp(origArgs) && pairp(tail(origArgs))) ? nth(1n, origArgs) : null);
  const o2P = xaAirH2lStO2P(st0);
  const ksym = (
    al_equal(ak1, "symbol")
      ? true
      : (
        al_equal(ak1, "sym")
          ? true
          : al_or(
            (
              (!(oa1 === null))
                ? al_or(xaAirH2lOpIsKindP(oa1, kmap, "symbol"), () => xaAirH2lOpIsKindP(oa1, kmap, "sym"))
                : null
            ),
            () => (
              al_truthy(hasA1)
                ? al_or(xaAirH2lOpIsKindP(a1, kmap, "symbol"), () => xaAirH2lOpIsKindP(a1, kmap, "sym"))
                : null
            )
          )
      )
  );
  const kfix = (
    al_truthy(o2P)
      ? (
        (!al_truthy(ksym))
          ? (
            al_truthy(hasA1)
              ? (
                al_equal(ak1, "fix")
                  ? true
                  : (
                    (!(xaAirH2lConstFixnum(a1, valtbl, blocks) === null))
                      ? true
                      : xaAirH2lArgFixP(1n, ak1, origArgs, args, kmap, valtbl, blocks)
                  )
              )
              : null
          )
          : null
      )
      : null
  );
  const kstr = (
    al_truthy(o2P)
      ? (
        (!al_truthy(ksym))
          ? (
            (!al_truthy(kfix))
              ? (
                al_truthy(hasA1)
                  ? (
                    al_equal(ak1, "string")
                      ? true
                      : (
                        al_equal(ak1, "str")
                          ? true
                          : al_or(
                            (
                              (!(oa1 === null))
                                ? al_or(xaAirH2lOpIsKindP(oa1, kmap, "string"), () => xaAirH2lOpIsKindP(oa1, kmap, "str"))
                                : null
                            ),
                            () => al_or(xaAirH2lOpIsKindP(a1, kmap, "string"), () => xaAirH2lOpIsKindP(a1, kmap, "str"))
                          )
                      )
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  const mayId = (
    al_truthy(o2P)
      ? (
        (!al_truthy(hasA1))
          ? true
          : al_or(
            xaAirH2lOpMayBeKindP(a1, kmap, valtbl, blocks, "symbol"),
            () => xaAirH2lOpMayBeKindP(a1, kmap, valtbl, blocks, "fix")
          )
      )
      : null
  );
  if (al_truthy(ksym)) {
    return xaAirH2lEmitMapGet(nth(0n, args), a1, true, dst, st0);
  } else if (al_truthy(kfix)) {
    return xaAirH2lEmitMapGetFix(nth(0n, args), a1, dst, st0);
  } else if (al_truthy(kstr)) {
    return xaAirH2lEmitMapGetStr(nth(0n, args), a1, dst, st0);
  } else if (al_truthy(mayId)) {
    return xaAirH2lEmitMapGet(nth(0n, args), a1, null, dst, st0);
  } else {
    return xaAirH2lEmitMapGetRaw(nth(0n, args), a1, dst, st0);
  }
}

/** Resolve the map receiver and symbol key facts of a runtime `has` call and lower it inline. */
// local
function xaAirH2lLowerMapHasOp(origArgs: unknown, args: unknown, st0: unknown, kmap: unknown, dst: unknown, ak1: unknown, ak2: unknown): unknown {
  const oa = ((pairp(origArgs) && (xaListLen(origArgs) === 3n)) ? origArgs : args);
  const km = (
    al_equal(ak1, "map")
      ? true
      : al_or(
        xaAirH2lOpIsKindP(nth(1n, oa), kmap, "map"),
        () => xaAirH2lOpIsKindP(nth(1n, args), kmap, "map")
      )
  );
  const ks = (
    al_equal(ak2, "symbol")
      ? true
      : (
        al_equal(ak2, "sym")
          ? true
          : al_or(
            xaAirH2lOpIsKindP(nth(2n, oa), kmap, "symbol"),
            () => al_or(
              xaAirH2lOpIsKindP(nth(2n, oa), kmap, "sym"),
              () => al_or(
                xaAirH2lOpIsKindP(nth(2n, args), kmap, "symbol"),
                () => xaAirH2lOpIsKindP(nth(2n, args), kmap, "sym")
              )
            )
          )
      )
  );
  return xaAirH2lEmitMapHas(nth(1n, args), nth(2n, args), km, ks, dst, st0);
}

/** Reuse the raw f64 SSA value when it is a variable, otherwise call the boxer. */
// local
function xaAirH2lLowerF64BoxOp(dsts: unknown, args: unknown, facts: unknown, attrs: unknown, st0: unknown, dst: unknown): unknown {
  const fv = (al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) ? xaAirVOpArg1(nth(0n, args)) : null);
  if ((fv === null)) {
    return xaAirH2lEmitFacts(dsts, "call.rt", cons([sym("imm-sym"), "rt_f64_box"], args), facts, attrs, st0);
  } else {
    return tail(xaAirH2lBoxF64To(fv, dst, facts, attrs, st0));
  }
}

/** Pass the proven f64 kind to the unbox emitter when a redundant check can be skipped. */
// local
function xaAirH2lLowerF64UnboxOp(origArgs: unknown, args: unknown, st0: unknown, kmap: unknown, dst: unknown, hasA0: unknown, ak0: unknown): unknown {
  const kf = (
    al_equal(ak0, "f64")
      ? true
      : al_or(
        (pairp(origArgs) ? xaAirH2lOpIsKindP(nth(0n, origArgs), kmap, "f64") : null),
        () => (al_truthy(hasA0) ? xaAirH2lOpIsKindP(nth(0n, args), kmap, "f64") : null)
      )
  );
  return xaAirH2lEmitF64Unbox(nth(0n, args), kf, dst, st0);
}

/** Resolve an exact typed vector kind and lower its runtime length call. */
// local
function xaAirH2lLowerRtTvecLen(origArgs: unknown, args: unknown, st0: unknown, kmap: unknown, dst: unknown, ak1: unknown, cname: unknown): unknown {
  const kd = xaAirH2lTvecLenKind(cname);
  return xaAirH2lEmitTvecLen(nth(1n, args), xaAirH2lTlenSubtag(kd), xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, kd), cname, dst, st0);
}

/** Use kind, index, and bounds facts to lower a runtime typed vector read. */
// local
function xaAirH2lLowerRtTvecRef(origArgs: unknown, args: unknown, facts: unknown, attrs: unknown, valtbl: unknown, blocks: unknown, st0: unknown, kmap: unknown, dst: unknown, ak1: unknown, ak2: unknown, cname: unknown, tvk: unknown, tvk0: unknown): unknown {
  const a1 = nth(2n, args);
  const c2 = xaAirH2lConstFixnum(a1, valtbl, blocks);
  const kf2 = (
    al_equal(ak2, "fix")
      ? true
      : (
        (!(c2 === null))
          ? true
          : al_or(xaAirH2lOpIsKindP(a1, kmap, "fix"), () => xaAirH2lOpKnownFixP(a1, valtbl, blocks))
      )
  );
  const ck1 = xaAirH2lConstNonnegIdx(a1, null, c2, 268435454n);
  const ck = ((ck1 === null) ? xaAirH2lVsNegk(dst, st0) : ck1);
  const known = (
    al_equal(cname, "rt_b_at")
      ? al_bool((!(tvk0 === null)))
      : xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, xaAirH2lTvecKindStr(tvk))
  );
  const vinb = xaAirH2lVsInbP(dst, st0);
  const inb = ((!(ck === null)) ? vinb : (al_truthy(vinb) ? sym("var") : null));
  return xaAirH2lEmitTvecRef(tvk, cname, nth(1n, args), a1, known, ck, kf2, inb, dst, facts, attrs, st0);
}

/** Dispatch polymorphic len using known string, vector, or typed-vector facts. */
// local
function xaAirH2lLowerRtLen(ins: unknown, dsts: unknown, origArgs: unknown, args: unknown, facts: unknown, src: unknown, attrs: unknown, valtbl: unknown, st0: unknown, kmap: unknown, dst: unknown, ak1: unknown, cname: unknown): unknown {
  const a0 = nth(1n, args);
  const oa0 = ((pairp(origArgs) && pairp(tail(origArgs))) ? nth(1n, origArgs) : a0);
  const ks = (
    al_equal(ak1, "string")
      ? true
      : al_or(
        xaAirH2lOpIsKindP(oa0, kmap, "string"),
        () => al_or(
          xaAirH2lOpIsKindP(oa0, kmap, "str"),
          () => al_or(xaAirH2lOpIsKindP(a0, kmap, "string"), () => xaAirH2lOpIsKindP(a0, kmap, "str"))
        )
      )
  );
  const kvn = al_or(xaAirH2lKnownVecNewP(a0, valtbl), () => xaAirH2lVsPlainP(dst, st0));
  const kv = (
    al_truthy(kvn)
      ? kvn
      : (
        al_equal(ak1, "vec")
          ? true
          : al_or(
            xaAirH2lOpIsKindP(oa0, kmap, "vec"),
            () => al_or(
              xaAirH2lOpIsKindP(a0, kmap, "vec"),
              () => al_bool((!(xaAirH2lVsHdrGet(a0, st0) === null)))
            )
          )
      )
  );
  const tl = xaAirH2lArgTlenKind(1n, ak1, origArgs, args, kmap);
  if (al_truthy(ks)) {
    return xaAirH2lEmitStrLen(a0, dst, true, st0);
  } else if (al_truthy(kv)) {
    return xaAirH2lEmitVecLen(a0, dst, kvn, true, st0);
  } else if (((!(tl === null)) && (!(dst === null)))) {
    return xaAirH2lEmitTvecLen(a0, xaAirH2lTlenSubtag(tl), true, cname, dst, st0);
  } else {
    return xaAirH2lEmitInst(xaAirMkInst(dsts, xaAirInstOp(ins), args, facts, src, attrs), st0);
  }
}

/** Dispatch polymorphic at to the best known string or vector path, or keep the call. */
// local
function xaAirH2lLowerRtAt(ins: unknown, dsts: unknown, origArgs: unknown, args: unknown, facts: unknown, src: unknown, attrs: unknown, valtbl: unknown, blocks: unknown, st0: unknown, kmap: unknown, dst: unknown, ak1: unknown, ak2: unknown): unknown {
  const a0 = nth(1n, args);
  const a1 = nth(2n, args);
  const oa0 = ((pairp(origArgs) && pairp(tail(origArgs))) ? nth(1n, origArgs) : a0);
  const ks = (
    al_equal(ak1, "string")
      ? true
      : al_or(
        xaAirH2lOpIsKindP(oa0, kmap, "string"),
        () => al_or(
          xaAirH2lOpIsKindP(oa0, kmap, "str"),
          () => al_or(xaAirH2lOpIsKindP(a0, kmap, "string"), () => xaAirH2lOpIsKindP(a0, kmap, "str"))
        )
      )
  );
  const kvn = al_or(xaAirH2lKnownVecNewP(a0, valtbl), () => xaAirH2lVsPlainP(dst, st0));
  const kv = (
    al_truthy(kvn)
      ? kvn
      : (
        al_equal(ak1, "vec")
          ? true
          : al_or(
            xaAirH2lOpIsKindP(oa0, kmap, "vec"),
            () => al_or(
              xaAirH2lOpIsKindP(a0, kmap, "vec"),
              () => al_bool((!(xaAirH2lVsHdrGet(a0, st0) === null)))
            )
          )
      )
  );
  const c2 = xaAirH2lConstFixnum(a1, valtbl, blocks);
  const kf2 = (
    al_equal(ak2, "fix")
      ? true
      : (
        (!(c2 === null))
          ? true
          : al_or(xaAirH2lOpIsKindP(a1, kmap, "fix"), () => xaAirH2lOpKnownFixP(a1, valtbl, blocks))
      )
  );
  const ck = xaAirH2lConstNonnegIdx(a1, null, c2, 268435454n);
  if (al_truthy(ks)) {
    return xaAirH2lEmitStrByte(a0, a1, null, true, kf2, ck, dst, st0);
  } else if (al_truthy(kv)) {
    const cvi = xaAirH2lConstVecInfo(a0, valtbl, blocks, st0);
    const kvn1 = (al_truthy(kvn) ? kvn : al_bool((!(cvi === null))));
    const cviInb = (
      (!(cvi === null))
        ? (
          ((!(ck === null)) && (ck < head(cvi)))
            ? true
            : (al_truthy(xaAirH2lStrByteIdxP(a1, valtbl)) ? al_bool((head(cvi) >= 256n)) : null)
        )
        : null
    );
    const cviFix = ((!(cvi === null)) ? tail(cvi) : null);
    return xaAirH2lEmitVecRef(a0, a1, null, kf2, xaAirH2lIdxNonnegP(a1, ck, valtbl), kvn1, true, ck, cviInb, cviFix, dst, st0);
  } else if ((al_eq(xaAirVOpTag(a0), sym("var")) &&
    al_eq(xaAirVOpTag(a1), sym("var")) &&
    (!(dst === null)) &&
    al_truthy(xaAirH2lOpMayBeKindP(a0, kmap, valtbl, blocks, "vec")))) {
    return xaAirH2lEmitAtFast(a0, a1, ck, kf2, dst, st0);
  } else {
    return xaAirH2lEmitInst(xaAirMkInst(dsts, xaAirInstOp(ins), args, facts, src, attrs), st0);
  }
}

/**
 * Skip integer validation for the buffer mutation when the byte is a known fixnum, and the builder guards when a
 * dominating fact proves the builder.
 */
// local
function xaAirH2lLowerRtPushByte(origArgs: unknown, args: unknown, valtbl: unknown, blocks: unknown, st0: unknown, kmap: unknown, dst: unknown, ak1: unknown, ak2: unknown): unknown {
  const bOp = nth(2n, args);
  const kf = (
    al_equal(ak2, "fix")
      ? true
      : al_or(xaAirH2lOpIsKindP(bOp, kmap, "fix"), () => xaAirH2lOpKnownFixP(bOp, valtbl, blocks))
  );
  return xaAirH2lEmitStrbufPushByte(args, kf, xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "strbuf"), dst, st0);
}

/** Resolve string and fixnum kind facts before entering the inline whitespace scan. */
// local
function xaAirH2lLowerRtSkipWs(origArgs: unknown, args: unknown, valtbl: unknown, blocks: unknown, st0: unknown, kmap: unknown, dst: unknown, ak1: unknown, ak2: unknown): unknown {
  const a0 = nth(1n, args);
  const a1 = nth(2n, args);
  const oa0 = ((pairp(origArgs) && pairp(tail(origArgs))) ? nth(1n, origArgs) : a0);
  const oa1 = (
    (pairp(origArgs) && pairp(tail(origArgs)) && pairp(tail(tail(origArgs))))
      ? nth(2n, origArgs)
      : a1
  );
  const ks = (
    al_equal(ak1, "string")
      ? true
      : al_or(
        xaAirH2lOpIsKindP(oa0, kmap, "string"),
        () => al_or(
          xaAirH2lOpIsKindP(oa0, kmap, "str"),
          () => al_or(xaAirH2lOpIsKindP(a0, kmap, "string"), () => xaAirH2lOpIsKindP(a0, kmap, "str"))
        )
      )
  );
  const kf = (
    al_equal(ak2, "fix")
      ? true
      : al_or(
        xaAirH2lOpIsKindP(oa1, kmap, "fix"),
        () => al_or(xaAirH2lOpIsKindP(a1, kmap, "fix"), () => xaAirH2lOpKnownFixP(a1, valtbl, blocks))
      )
  );
  return xaAirH2lEmitSkipWs(a0, a1, ks, kf, dst, st0);
}

/** Unbox an explicit FP operation's operand, retaining the checked runtime conversion for unknown numeric values. */
// local
function xaAirH2lFpxArg(op: unknown, single: unknown, orig: unknown, kmap: unknown, st: unknown): unknown {
  const known = al_or(
    xaAirH2lOpIsKindP(op, kmap, "f64"),
    () => al_or(
      xaAirH2lOpIsKindP(orig, kmap, "f64"),
      () => al_bool((!(xaAirH2lLookupUnboxedF64(op, st) === null)))
    )
  );
  const raw = (
    al_truthy(known)
      ? xaAirH2lUnboxF64Chk(op, true, null, xaAirH2lStSrc(st), st)
      : xaAirH2lEmitFresh("f64", "call.rt", [[sym("imm-sym"), "rt_f64_unbox"], op], st)
  );
  if (al_truthy(single)) {
    return xaAirH2lEmitFresh("f32", "l.cvt.f32.f64", [[sym("var"), head(raw)]], tail(raw));
  } else {
    return raw;
  }
}

/** Emit one explicitly fused operation; binary32 rounds operands first and widens only the result for boxing. */
// local
function xaAirH2lFpxFma(single: unknown, args: unknown, orig: unknown, kmap: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  const a = xaAirH2lFpxArg(nth(1n, args), single, nth(1n, orig), kmap, st);
  const b = xaAirH2lFpxArg(nth(2n, args), single, nth(2n, orig), kmap, tail(a));
  const c = xaAirH2lFpxArg(nth(3n, args), single, nth(3n, orig), kmap, tail(b));
  const f = xaAirH2lEmitFresh(
    (al_truthy(single) ? "f32" : "f64"),
    "l.fma",
    [[sym("var"), head(a)], [sym("var"), head(b)], [sym("var"), head(c)]],
    tail(c)
  );
  const r = (
    al_truthy(single)
      ? xaAirH2lEmitFresh("f64", "l.cvt.f64.f32", [[sym("var"), head(f)]], tail(f))
      : f
  );
  return tail(xaAirH2lBoxF64To(head(r), dst, facts, attrs, tail(r)));
}

/** Convert a checked integer's low 16 bits and box the widened result without intervening arithmetic. */
// local
function xaAirH2lFpxWiden(op: unknown, known: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  const w = (
    al_truthy(known)
      ? xaAirH2lEmitFresh("i64", "l.val.bits", [op], st)
      : xaAirH2lEmitFresh("i64", "call.rt", [[sym("imm-sym"), "rt_val_to_i64"], op], st)
  );
  const i = (
    al_truthy(known)
      ? xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(w)], [sym("imm-i"), 3n]], tail(w))
      : w
  );
  const f = xaAirH2lEmitFresh("f32", "l.f16.widen", [[sym("var"), head(i)]], tail(i));
  const r = xaAirH2lEmitFresh("f64", "l.cvt.f64.f32", [[sym("var"), head(f)]], tail(f));
  return tail(xaAirH2lBoxF64To(head(r), dst, facts, attrs, tail(r)));
}

/** The narrowed unsigned 16-bit pattern always fits in a fixnum, so no integer allocation is needed. */
// local
function xaAirH2lFpxNarrow(op: unknown, orig: unknown, kmap: unknown, dst: unknown, st: unknown): unknown {
  const f = xaAirH2lFpxArg(op, true, orig, kmap, st);
  const h = xaAirH2lEmitFresh("i64", "l.f16.narrow", [[sym("var"), head(f)]], tail(f));
  const w = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(h)], [sym("imm-i"), 3n]], tail(h));
  return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(w)]], [["tag0", true]], tail(w));
}

/**
 * Specialize numeric runtime calls when operand facts justify a fast path.
 * Otherwise preserve the original call with its rewritten operands.
 */
// local
function xaAirH2lLowerRtNumber(ins: unknown, dsts: unknown, origArgs: unknown, args: unknown, facts: unknown, src: unknown, attrs: unknown, valtbl: unknown, blocks: unknown, st0: unknown, kmap: unknown, dst: unknown, ak1: unknown, cname: unknown, blop: unknown, cpred: unknown): unknown {
  if ((al_truthy(dst) &&
    (al_equal(cname, "rt_b_f64_fma") || al_equal(cname, "rt_b_f32_fma")) &&
    (xaListLen(args) === 4n))) {
    return xaAirH2lFpxFma(al_equal(cname, "rt_b_f32_fma"), args, origArgs, kmap, dst, facts, attrs, st0);
  } else if ((al_truthy(dst) && al_equal(cname, "rt_b_f16_bits_to_f32") && (xaListLen(args) === 2n))) {
    return xaAirH2lFpxWiden(nth(1n, args), xaAirH2lArgFixP(1n, ak1, origArgs, args, kmap, valtbl, blocks), dst, facts, attrs, st0);
  } else if ((al_truthy(dst) && al_equal(cname, "rt_b_f32_to_f16_bits") && (xaListLen(args) === 2n))) {
    return xaAirH2lFpxNarrow(nth(1n, args), nth(1n, origArgs), kmap, dst, st0);
  } else if ((al_truthy(xaAirH2lF2iP(cname, args, valtbl, dst)) &&
    (al_equal(cname, "rt_b_f64_to_int") ||
      (!(xaAirH2lLookupUnboxedF64(nth(1n, args), st0) === null)) ||
      al_truthy(xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "f64"))))) {
    return xaAirH2lEmitF64ToInt(cname, nth(1n, args), xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "f64"), dst, st0);
  } else if (((al_equal(cname, "rt_b_f64") || al_equal(cname, "rt_b_f64_i64")) &&
    (xaListLen(args) === 2n) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))) {
    const bConst = xaAirH2lConstFixnum(nth(1n, args), valtbl, blocks);
    const kfix1 = ((!(bConst === null)) ? true : xaAirH2lArgFixP(1n, ak1, origArgs, args, kmap, valtbl, blocks));
    const uvf = xaAirH2lLookupUnboxedF64(nth(1n, args), st0);
    const kf64 = ((!(uvf === null)) ? true : xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "f64"));
    const nonStr = (
      al_bool((!(al_truthy(xaAirH2lOpMayBeKindP(nth(1n, origArgs), kmap, valtbl, blocks, "string"))))) ||
      al_bool((!(al_truthy(xaAirH2lOpMayBeKindP(nth(1n, args), kmap, valtbl, blocks, "string")))))
    );
    const numP = (
      al_equal(cname, "rt_b_f64_i64")
        ? true
        : (
          al_truthy(nonStr)
            ? nonStr
            : al_or(
              xaAirH2lOpIsNumP(nth(1n, origArgs), valtbl, blocks, kmap, 3n),
              () => xaAirH2lOpIsNumP(nth(1n, args), valtbl, blocks, kmap, 3n)
            )
        )
    );
    if (al_truthy(kfix1)) {
      return xaAirH2lEmitF64FromFix(nth(1n, args), bConst, dst, facts, attrs, st0);
    } else if (al_truthy(kf64)) {
      const a1 = nth(1n, args);
      const elideD = ((!(dst === null)) ? xaSbHasP(dst, xaAirH2lStElidebox(st0)) : null);
      const isVar = al_eq(xaAirVOpTag(a1), sym("var"));
      const elideS = (al_truthy(isVar) ? xaSbHasP(xaAirVOpArg1(a1), xaAirH2lStElidebox(st0)) : null);
      if ((dst === null)) {
        return st0;
      } else if ((al_truthy(isVar) && (!al_truthy(elideD)) && (!al_truthy(elideS)))) {
        const brj = xaAirH2lFreshBlk(st0);
        const jblk = head(brj);
        const st1 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [xaAirVOpArg1(a1)], src), tail(brj));
        const st2 = xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st1);
        if ((uvf === null)) {
          return st2;
        } else {
          return xaAirH2lStSetF64map(st2, xaSbPut(dst, uvf, xaAirH2lStF64map(st2)));
        }
      } else {
        const fr = xaAirH2lUnboxF64Chk(a1, true, null, src, st0);
        return tail(xaAirH2lBoxF64To(head(fr), dst, facts, attrs, tail(fr)));
      }
    } else if (((!(dst === null)) && al_truthy(xaSbHasP(dst, xaAirH2lStElidebox(st0))))) {
      return xaAirH2lEmitF64DynUnboxedEx(nth(1n, args), dst, numP, st0);
    } else if (al_truthy(numP)) {
      return xaAirH2lEmitF64Num(nth(1n, args), dst, facts, attrs, st0);
    } else {
      return xaAirH2lEmitInst(xaAirMkInst(dsts, xaAirInstOp(ins), args, facts, src, attrs), st0);
    }
  } else if ((al_equal(cname, "rt_b_f64_to_str") &&
    (xaListLen(args) === 2n) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))) {
    const bConst = xaAirH2lConstFixnum(nth(1n, args), valtbl, blocks);
    const kfix1 = ((!(bConst === null)) ? true : xaAirH2lArgFixP(1n, ak1, origArgs, args, kmap, valtbl, blocks));
    return xaAirH2lEmitF64ToStr(ins, args, origArgs, dsts, facts, attrs, kmap, kfix1, bConst, src, st0);
  } else if (((!(blop === null)) &&
    (xaListLen(args) === 3n) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
    al_equal(xaAirVOpType(nth(2n, args), valtbl), "val") &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(1n, args), kmap, valtbl, blocks, "f64")) &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(2n, args), kmap, valtbl, blocks, "f64")))) {
    const ka = al_or(
      xaAirH2lOpIsKindP(nth(1n, origArgs), kmap, "f64"),
      () => xaAirH2lOpIsKindP(nth(1n, args), kmap, "f64")
    );
    const kb = al_or(
      xaAirH2lOpIsKindP(nth(2n, origArgs), kmap, "f64"),
      () => xaAirH2lOpIsKindP(nth(2n, args), kmap, "f64")
    );
    return xaAirH2lEmitF64Bin(blop, cname, nth(1n, args), nth(2n, args), ka, kb, dst, facts, attrs, st0);
  } else if (((!(xaAirH2lF64UnLop(cname) === null)) &&
    (xaListLen(args) === 2n) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(1n, args), kmap, valtbl, blocks, "f64")))) {
    const ka = al_or(
      xaAirH2lOpIsKindP(nth(1n, origArgs), kmap, "f64"),
      () => xaAirH2lOpIsKindP(nth(1n, args), kmap, "f64")
    );
    return xaAirH2lEmitF64Unop(xaAirH2lF64UnLop(cname), cname, nth(1n, args), ka, dst, facts, attrs, st0);
  } else if (((!(cpred === null)) &&
    (xaListLen(args) === 3n) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
    al_equal(xaAirVOpType(nth(2n, args), valtbl), "val") &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(1n, args), kmap, valtbl, blocks, "f64")) &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(2n, args), kmap, valtbl, blocks, "f64")))) {
    const ka = al_or(
      xaAirH2lOpIsKindP(nth(1n, origArgs), kmap, "f64"),
      () => xaAirH2lOpIsKindP(nth(1n, args), kmap, "f64")
    );
    const kb = al_or(
      xaAirH2lOpIsKindP(nth(2n, origArgs), kmap, "f64"),
      () => xaAirH2lOpIsKindP(nth(2n, args), kmap, "f64")
    );
    return xaAirH2lEmitF64Cmp(cpred, cname, nth(1n, args), nth(2n, args), ka, kb, dst, st0);
  } else {
    return xaAirH2lEmitInst(xaAirMkInst(dsts, xaAirInstOp(ins), args, facts, src, attrs), st0);
  }
}

/**
 * True for an `f64-vec-sum` / `f64-vec-dot` runtime call with a destination and val operands: it lowers through the
 * raw-f64 entry (`xa-air-h2l-emit-f64v-red`), and the box-elision scan treats its result as an f64 box candidate.
 */
export function xaAirH2lF64vRedP(cname: unknown, args: unknown, dst: unknown, valtbl: unknown): unknown {
  return (
    (!(dst === null))
      ? (
        (al_equal(cname, "rt_b_f64_vec_sum") &&
          (xaListLen(args) === 2n) &&
          al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))
          ? true
          : (
            (al_equal(cname, "rt_b_f64_vec_dot") &&
              (xaListLen(args) === 3n) &&
              al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
              al_equal(xaAirVOpType(nth(2n, args), valtbl), "val"))
              ? true
              : (
                (al_equal(cname, "rt_ext_bytes_f32_dot_at") || al_equal(cname, "rt_ext_bytes_f32_l2_at"))
                  ? ((xaListLen(args) === 5n) ? xaAirH2lAllValOpsP(tail(args), valtbl) : null)
                  : null
              )
          )
      )
      : null
  );
}

/**
 * Lower `f64-vec-sum` / `f64-vec-dot` through its raw-f64 runtime entry (`rt_b_f64_vec_sum_u` / `_dot_u`, the same
 * checks and charges): the result joins `f64-unbox-map`, and its box is built only when a boxed use remains.
 */
export function xaAirH2lEmitF64vRed(cname: unknown, args: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  const ur = xaAirH2lEmitFresh("f64", "call.rt", cons([sym("imm-sym"), (cname + "_u")], tail(args)), st);
  return tail(xaAirH2lBoxF64To(head(ur), dst, facts, attrs, tail(ur)));
}

/**
 * `(kind . entry)` for an `f64-vec-axpy` (allocating or in-place) or `f64-vec-scale` runtime call with a destination
 * and val operands: kind 'f64-sc1 (the scalar is operand 1, axpy) or 'f64-sc2 (operand 2, scale) and the raw-scalar
 * runtime entry `xa-air-h2l-emit-f64v-sc` lowers it through, else nil. The box-elision scans treat the scalar
 * operand as an unboxed f64 consumer and the vector operands as boxed uses.
 */
export function xaAirH2lF64vScSite(cname: unknown, args: unknown, dst: unknown, valtbl: unknown): unknown {
  const n = xaListLen(args);
  if (((dst === null) ||
    (n < 3n) ||
    (n > 4n) ||
    (!(al_truthy(xaAirH2lAllValOpsP(tail(args), valtbl)))))) {
    return null;
  } else if (((n === 4n) && al_equal(cname, "rt_b_f64_vec_axpy"))) {
    return cons(sym("f64-sc1"), "rt_b_f64_vec_axpy_u");
  } else if (((n === 4n) && al_equal(cname, "rt_fbip_f64_vec_axpy"))) {
    return cons(sym("f64-sc1"), "rt_fbip_f64_vec_axpy_u");
  } else if (((n === 3n) && al_equal(cname, "rt_b_f64_vec_scale"))) {
    return cons(sym("f64-sc2"), "rt_b_f64_vec_scale_u");
  } else {
    return null;
  }
}

/** True when every operand in `ops` has type `val`. */
export function xaAirH2lAllValOpsP(ops: unknown, valtbl: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else if ((!(al_equal(xaAirVOpType(head(ops), valtbl), "val")))) {
    return null;
  } else {
    return xaAirH2lAllValOpsP(tail(ops), valtbl);
  }
}

/** Operand index of the f64 scalar of an `xa-air-h2l-f64v-sc-site` kind. */
export function xaAirH2lF64vScIdx(kind: unknown): unknown {
  if (al_eq(kind, sym("f64-sc1"))) {
    return 1n;
  } else {
    return 2n;
  }
}

/** The vector operands (all but the callee symbol and the scalar) of an `xa-air-h2l-f64v-sc-site` call. */
export function xaAirH2lF64vScRest(kind: unknown, args: unknown): unknown {
  if (al_eq(kind, sym("f64-sc1"))) {
    return [nth(2n, args), nth(3n, args)];
  } else {
    return [nth(1n, args)];
  }
}

/**
 * Lower an `xa-air-h2l-f64v-sc-site` call through its raw-scalar entry when the scalar is unboxed in `f64-unbox-map`
 * (its box may be elided) or proven `f64` (its payload is read directly), so neither the caller nor the runtime boxes
 * or re-checks it; any other scalar keeps the boxed call, whose scalar check raises "expected an f64 value".
 */
export function xaAirH2lEmitF64vSc(site: unknown, ins: unknown, dsts: unknown, origArgs: unknown, args: unknown, facts: unknown, src: unknown, attrs: unknown, kmap: unknown, st: unknown): unknown {
  const si = xaAirH2lF64vScIdx(head(site));
  const scOp = nth(si, args);
  const uv = xaAirH2lLookupUnboxedF64(scOp, st);
  if (((uv === null) && (!(al_truthy(xaAirH2lArgKindP(si, null, origArgs, args, kmap, "f64")))))) {
    return xaAirH2lEmitInst(xaAirMkInst(dsts, xaAirInstOp(ins), args, facts, src, attrs), st);
  } else {
    const fr = (
      (uv === null)
        ? xaAirH2lEmitFresh("f64", "l.load", [[sym("imm-type"), "f64"], scOp, [sym("imm-i"), 3n]], st)
        : cons(uv, st)
    );
    const rv = [sym("var"), head(fr)];
    const uargs = (
      (si === 1n)
        ? [[sym("imm-sym"), tail(site)], rv, nth(2n, args), nth(3n, args)]
        : [[sym("imm-sym"), tail(site)], nth(1n, args), rv]
    );
    return xaAirH2lEmitInst(xaAirMkInst(dsts, "call.rt", uargs, facts, src, attrs), tail(fr));
  }
}

/** Specialize runtime container and byte operations before trying the numeric paths. */
// local
function xaAirH2lLowerRtAccess(ins: unknown, dsts: unknown, origArgs: unknown, args: unknown, facts: unknown, src: unknown, attrs: unknown, valtbl: unknown, blocks: unknown, st0: unknown, kmap: unknown, dst: unknown, ak1: unknown, ak2: unknown, cname: unknown, tvk: unknown, tvk0: unknown, blop: unknown, cpred: unknown): unknown {
  if (al_truthy(xaAirH2lF64vRedP(cname, args, dst, valtbl))) {
    return xaAirH2lEmitF64vRed(cname, args, dst, facts, attrs, st0);
  } else if ((!(xaAirH2lF64vScSite(cname, args, dst, valtbl) === null))) {
    return xaAirH2lEmitF64vSc(xaAirH2lF64vScSite(cname, args, dst, valtbl), ins, dsts, origArgs, args, facts, src, attrs, kmap, st0);
  } else if ((al_equal(cname, "rt_b_map_has") &&
    (xaListLen(args) === 3n) &&
    (!(dst === null)) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(2n, args)), sym("var")) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
    al_equal(xaAirVOpType(nth(2n, args), valtbl), "val") &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(1n, args), kmap, valtbl, blocks, "map")) &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(2n, args), kmap, valtbl, blocks, "symbol")))) {
    return xaAirH2lLowerMapHasOp(origArgs, args, st0, kmap, dst, ak1, ak2);
  } else if ((al_equal(cname, "rt_b_numberp") &&
    (xaListLen(args) === 2n) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))) {
    if (al_truthy(xaAirH2lArgFixP(1n, ak1, origArgs, args, kmap, valtbl, blocks))) {
      return xaAirH2lEmitDst(dst, "val", "h.const", [[sym("imm-t")]], null, st0);
    } else {
      return xaAirH2lEmitNumberp(nth(1n, args), dst, st0);
    }
  } else if (((!(dst === null)) &&
    (!(xaAirH2lVsLenKnown(dst, st0) === null)) &&
    (al_truthy(xaAirH2lVsTlenRtP(cname)) || al_equal(cname, "rt_b_len")) &&
    (xaListLen(args) === 2n))) {
    return xaAirH2lEmitConstLen(xaAirH2lVsLenKnown(dst, st0), dst, st0);
  } else if (((!(xaAirH2lTvecLenKind(cname) === null)) &&
    (xaListLen(args) === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
    (!(dst === null)) &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(1n, args), kmap, valtbl, blocks, xaAirH2lTvecLenKind(cname))))) {
    return xaAirH2lLowerRtTvecLen(origArgs, args, st0, kmap, dst, ak1, cname);
  } else if (((!(tvk === null)) &&
    (((!(dst === null)) && al_truthy(xaSbHasP(dst, xaAirH2lStElidebox(st0)))) ||
      al_truthy(xaAirH2lOpMayBeKindP(nth(1n, args), kmap, valtbl, blocks, xaAirH2lTvecKindStr(tvk)))))) {
    return xaAirH2lLowerRtTvecRef(origArgs, args, facts, attrs, valtbl, blocks, st0, kmap, dst, ak1, ak2, cname, tvk, tvk0);
  } else if ((al_equal(cname, "rt_b_len") &&
    (xaListLen(args) === 2n) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))) {
    return xaAirH2lLowerRtLen(ins, dsts, origArgs, args, facts, src, attrs, valtbl, st0, kmap, dst, ak1, cname);
  } else if ((al_equal(cname, "rt_b_nth") &&
    (xaListLen(args) === 3n) &&
    al_eq(xaAirVOpTag(nth(2n, args)), sym("var")) &&
    al_equal(xaAirVOpType(nth(2n, args), valtbl), "val") &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(2n, args), kmap, valtbl, blocks, "pair")) &&
    al_truthy((() => {
      const c = xaAirH2lConstFixnum(nth(1n, args), valtbl, blocks);
      return (pairp(c) && (al_bool((tail(c) >= 0n)) && al_bool((tail(c) <= 3n))));
    })()))) {
    return xaAirH2lEmitNth(tail(xaAirH2lConstFixnum(nth(1n, args), valtbl, blocks)), nth(2n, args), dst, st0);
  } else if ((al_equal(cname, "rt_b_at") &&
    (xaListLen(args) === 3n) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
    al_equal(xaAirVOpType(nth(2n, args), valtbl), "val"))) {
    return xaAirH2lLowerRtAt(ins, dsts, origArgs, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, ak1, ak2);
  } else if (((!(dst === null)) &&
    (!(xaAirH2lPackedSetKind(cname) === null)) &&
    (xaListLen(args) === 4n) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
    al_equal(xaAirVOpType(nth(2n, args), valtbl), "val") &&
    al_equal(xaAirVOpType(nth(3n, args), valtbl), "val"))) {
    const ek = xaAirH2lPackedSetKind(cname);
    const kv = xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, xaAirH2lTvecKindStr(ek));
    const ki = xaAirH2lArgFixP(2n, ak2, origArgs, args, kmap, valtbl, blocks);
    const kx = (
      al_truthy(xaAirH2lTvecFloatP(ek))
        ? xaAirH2lArgKindP(3n, null, origArgs, args, kmap, "f64")
        : xaAirH2lArgFixP(3n, null, origArgs, args, kmap, valtbl, blocks)
    );
    return xaAirH2lEmitPackedSet(ek, args, kv, ki, kx, dst, st0);
  } else if (((!(dst === null)) &&
    (xaWordU8setWidth(cname) > 0n) &&
    (xaListLen(args) === 4n) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
    al_equal(xaAirVOpType(nth(2n, args), valtbl), "val") &&
    al_equal(xaAirVOpType(nth(3n, args), valtbl), "val"))) {
    const w = xaWordU8setWidth(cname);
    const kv = xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "u8-vec");
    const ck = xaAirH2lConstNonnegIdx(nth(2n, args), null, xaAirH2lConstFixnum(nth(2n, args), valtbl, blocks), 268435450n);
    const ki = ((!(ck === null)) ? true : xaAirH2lArgFixP(2n, ak2, origArgs, args, kmap, valtbl, blocks));
    const kx = xaAirH2lArgFixP(3n, null, origArgs, args, kmap, valtbl, blocks);
    return xaAirH2lWordEmitU8set(w, args, kv, ki, kx, ck, dst, st0);
  } else if ((al_equal(cname, "rt_fbip_strbuf_push_byte") &&
    (!(dst === null)) &&
    (xaListLen(args) === 3n) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
    al_equal(xaAirVOpType(nth(2n, args), valtbl), "val"))) {
    return xaAirH2lLowerRtPushByte(origArgs, args, valtbl, blocks, st0, kmap, dst, ak1, ak2);
  } else if (al_truthy(xaAirH2lWordF2bP(cname, args, valtbl, dst))) {
    return xaAirH2lWordEmitF2b(nth(1n, args), xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "f64"), dst, st0);
  } else if (al_truthy(xaAirH2lWordBitopP(cname, args, valtbl, dst))) {
    return xaAirH2lWordEmitBitop(
      cname,
      nth(1n, args),
      xaAirH2lArgFixP(1n, ak1, origArgs, args, kmap, valtbl, blocks),
      dst,
      st0
    );
  } else if (al_truthy(xaAirH2lWordB2fP(cname, args, valtbl))) {
    return xaAirH2lWordEmitB2f(
      nth(1n, args),
      xaAirH2lArgFixP(1n, ak1, origArgs, args, kmap, valtbl, blocks),
      dst,
      facts,
      attrs,
      st0
    );
  } else if (al_truthy(xaAirH2lWordF64P(cname, args, valtbl))) {
    return xaAirH2lWordEmitF64(cname, args, origArgs, ak1, ak2, kmap, valtbl, blocks, dst, facts, attrs, st0);
  } else if (al_truthy(xaAirH2lWordP(cname, args, origArgs, ak1, kmap, valtbl, dst))) {
    return xaAirH2lWordEmit(cname, args, origArgs, ak1, ak2, kmap, valtbl, blocks, dst, st0);
  } else if (al_truthy(xaWordU64CallP(cname, args, dst, valtbl))) {
    return xaWordU64Emit(cname, args, origArgs, kmap, valtbl, blocks, dst, st0);
  } else if ((al_equal(cname, "rt_b_bytes_skip_ws") &&
    (xaListLen(args) === 3n) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(2n, args)), sym("var")) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
    al_equal(xaAirVOpType(nth(2n, args), valtbl), "val") &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(1n, args), kmap, valtbl, blocks, "string")))) {
    return xaAirH2lLowerRtSkipWs(origArgs, args, valtbl, blocks, st0, kmap, dst, ak1, ak2);
  } else {
    return xaAirH2lLowerRtNumber(ins, dsts, origArgs, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, ak1, cname, blop, cpred);
  }
}

/** Resolve the eligible runtime callee and carry its kind and unboxed-f64 hints into specialization. */
// local
function xaAirH2lLowerRtCall(ins: unknown, dsts: unknown, origArgs: unknown, args: unknown, facts: unknown, src: unknown, attrs: unknown, valtbl: unknown, blocks: unknown, st0: unknown, kmap: unknown, dst: unknown, ak1: unknown, ak2: unknown): unknown {
  const cname = al_str(xaAirVOpArg1(nth(0n, args)));
  const f64Name = stringEqAt(cname, 0n, "rt_b_f64_");
  const blop = (al_truthy(f64Name) ? xaAirH2lF64BinLop(cname) : null);
  const cpred = (al_truthy(f64Name) ? xaAirH2lF64CmpPred(cname) : null);
  const tvk0 = xaAirH2lTvecRefKind(cname, args, origArgs, dsts, attrs, kmap, valtbl);
  const tvk = (
    ((tvk0 === null) &&
      (!(dst === null)) &&
      (xaListLen(args) === 3n) &&
      (al_equal(cname, "rt_b_at") || al_equal(cname, "rt_b_f64_vec_ref")) &&
      al_truthy(xaSbHasP(dst, xaAirH2lStElidebox(st0))))
      ? sym("f64")
      : tvk0
  );
  return xaAirH2lLowerRtAccess(ins, dsts, origArgs, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, ak1, ak2, cname, tvk, tvk0, blop, cpred);
}

/** Specialize arithmetic and comparisons, or emit the runtime or unchanged instruction fallback. */
// local
function xaAirH2lLowerArithOrRt(ins: unknown, op: unknown, dsts: unknown, origArgs: unknown, args: unknown, facts: unknown, src: unknown, attrs: unknown, valtbl: unknown, blocks: unknown, st0: unknown, kmap: unknown, dst: unknown, hasA0: unknown, hasA1: unknown, ak0: unknown, ak1: unknown): unknown {
  const fxP = stringEqAt(op, 0n, "h.fx.");
  const gai = (al_truthy(fxP) ? null : xaAirH2lGenArithInfoAttrs(op, attrs));
  const gci = (al_truthy(fxP) ? null : xaAirH2lGenCmpInfo(op));
  if (((al_truthy(fxP) &&
      ((!(xaAirH2lFxBinLOp(op) === null)) ||
        (!(xaAirH2lFxCmpLOp(op) === null)) ||
        al_equal(op, "h.fx.mul") ||
        al_equal(op, "h.fx.shl") ||
        al_equal(op, "h.fx.shr") ||
        al_equal(op, "h.fx.div") ||
        al_equal(op, "h.fx.mod"))) ||
    (!(gai === null)) ||
    (!(gci === null)) ||
    al_equal(op, "h.div") ||
    al_equal(op, "h.mod"))) {
    const aConst = (al_truthy(hasA0) ? xaAirH2lConstFixnum(nth(0n, args), valtbl, blocks) : null);
    const bConst = (al_truthy(hasA1) ? xaAirH2lConstFixnum(nth(1n, args), valtbl, blocks) : null);
    const kfix0 = ((!(aConst === null)) ? true : xaAirH2lArgFixP(0n, ak0, origArgs, args, kmap, valtbl, blocks));
    const kfix1 = ((!(bConst === null)) ? true : xaAirH2lArgFixP(1n, ak1, origArgs, args, kmap, valtbl, blocks));
    const dvp = (
      (al_equal(op, "h.fx.eq") && (!(dst === null)))
        ? xaAirH2lFxEq0Mod(origArgs, args, aConst, bConst, valtbl, blocks, xaAirH2lStSubst(st0))
        : null
    );
    if ((!(dvp === null))) {
      return xaAirH2lEmitFxDivisible(head(dvp), tail(dvp), dst, st0);
    } else if ((!(gai === null))) {
      return xaAirH2lEmitGenArith(gai, nth(0n, args), nth(1n, args), dst, kfix0, kfix1, aConst, bConst, st0);
    } else if ((!(gci === null))) {
      return xaAirH2lEmitGenCmp(gci, nth(0n, args), nth(1n, args), dst, kfix0, kfix1, aConst, bConst, st0);
    } else if ((al_equal(op, "h.div") || al_equal(op, "h.mod"))) {
      return xaAirH2lEmitGenDivmod(
        al_equal(op, "h.div"),
        nth(0n, args),
        nth(1n, args),
        dst,
        kfix0,
        kfix1,
        aConst,
        bConst,
        st0
      );
    } else {
      return xaAirH2lEmitFx(op, nth(0n, args), nth(1n, args), dst, attrs, kfix0, kfix1, aConst, bConst, st0);
    }
  } else {
    const rtn = xaAirH2lRtOpName(op, args);
    if ((rtn === null)) {
      return xaAirH2lEmitInst(
        (al_eq(args, origArgs) ? ins : xaAirMkInst(dsts, xaAirInstOp(ins), args, facts, src, attrs)),
        st0
      );
    } else {
      const br = xaAirH2lBoxI64IdxOp(op, args, valtbl, st0);
      const rargs = head(br);
      const st1 = tail(br);
      const rattrs = xaAirH2lReuseAttrs(op, attrs);
      return xaAirH2lEmitFacts(dsts, "call.rt", cons([sym("imm-sym"), rtn], rargs), facts, rattrs, st1);
    }
  }
}

/** Legalize container reads and f64 boxing, then dispatch runtime calls and arithmetic. */
export function xaAirH2lInstSlow(ins: unknown, op: unknown, dsts: unknown, origArgs: unknown, args: unknown, facts: unknown, src: unknown, attrs: unknown, valtbl: unknown, blocks: unknown, st0: unknown): unknown {
  const kmap = xaAirH2lStKmap(st0);
  const dst = (pairp(dsts) ? nth(0n, head(dsts)) : null);
  const d0ty = (pairp(dsts) ? xaAirVDstType(head(dsts)) : null);
  const hasA0 = pairp(args);
  const hasA1 = (al_truthy(hasA0) ? pairp(tail(args)) : null);
  const ak0 = ((attrs === null) ? null : tail(xaAirVGetAttr(attrs, "k0")));
  const ak1 = ((attrs === null) ? null : tail(xaAirVGetAttr(attrs, "k1")));
  const ak2 = ((attrs === null) ? null : tail(xaAirVGetAttr(attrs, "k2")));
  if ((al_equal(op, "h.vec.len") && (!(xaAirH2lVsLenKnown(dst, st0) === null)))) {
    return xaAirH2lEmitConstLen(xaAirH2lVsLenKnown(dst, st0), dst, st0);
  } else if ((al_equal(op, "h.vec.len") &&
    al_truthy(hasA0) &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(0n, args), kmap, valtbl, blocks, "vec")))) {
    return xaAirH2lLowerVecLenOp(origArgs, args, valtbl, st0, kmap, dst, hasA0, ak0);
  } else if ((al_equal(op, "h.vec.ref") &&
    al_truthy(hasA0) &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(0n, args), kmap, valtbl, blocks, "vec")))) {
    return xaAirH2lLowerVecRefOp(origArgs, args, valtbl, blocks, st0, kmap, dst, hasA0, ak0, ak1);
  } else if ((al_equal(op, "h.str.len") &&
    al_truthy(hasA0) &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(0n, args), kmap, valtbl, blocks, "string")))) {
    return xaAirH2lLowerStrLenOp(origArgs, args, st0, kmap, dst, hasA0, ak0);
  } else if ((al_equal(op, "h.str.byte") &&
    al_truthy(hasA0) &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(0n, args), kmap, valtbl, blocks, "string")))) {
    return xaAirH2lLowerStrByteOp(origArgs, args, valtbl, blocks, st0, kmap, dst, hasA0, ak0, ak1);
  } else if ((al_equal(op, "h.map.get") &&
    (al_equal(ak0, "map") ||
      (pairp(origArgs) && al_truthy(xaAirH2lOpIsKindP(nth(0n, origArgs), kmap, "map"))) ||
      (al_truthy(hasA0) && al_truthy(xaAirH2lOpIsKindP(nth(0n, args), kmap, "map")))))) {
    return xaAirH2lLowerMapGetOp(origArgs, args, valtbl, blocks, st0, kmap, dst, hasA1, ak1);
  } else if ((al_equal(op, "h.f64.box") &&
    (xaListLen(args) === 1n) &&
    al_equal(xaAirVOpType(nth(0n, args), valtbl), "f64") &&
    ((d0ty === null) || al_equal(d0ty, "val")))) {
    return xaAirH2lLowerF64BoxOp(dsts, args, facts, attrs, st0, dst);
  } else if ((al_equal(op, "h.f64.unbox") &&
    (xaListLen(args) === 1n) &&
    al_equal(xaAirVOpType(nth(0n, args), valtbl), "val") &&
    al_equal(d0ty, "f64") &&
    al_truthy(xaAirH2lOpMayBeKindP(nth(0n, args), kmap, valtbl, blocks, "f64")))) {
    return xaAirH2lLowerF64UnboxOp(origArgs, args, st0, kmap, dst, hasA0, ak0);
  } else if ((al_equal(op, "call.rt") &&
    pairp(dsts) &&
    (tail(dsts) === null) &&
    ((d0ty === null) || al_equal(d0ty, "val")) &&
    pairp(args) &&
    al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-sym")) &&
    al_truthy((() => {
      const cn = al_str(xaAirVOpArg1(nth(0n, args)));
      const ca = xaAirVGetAttr(attrs, "cap");
      return (
        ((ca === null) || al_equal(al_str(tail(ca)), "ffi"))
          ? al_or(
            xaAirH2lFfiF64ReadP(cn, args, valtbl),
            () => al_or(xaAirH2lFfiF64WriteP(cn, args, valtbl), () => xaAirH2lFfiF64DotP(cn, args, dst, valtbl))
          )
          : null
      );
    })()))) {
    const cn = al_str(xaAirVOpArg1(nth(0n, args)));
    if (al_truthy(xaAirH2lFfiF64ReadP(cn, args, valtbl))) {
      return xaAirH2lEmitFfiF64Read(al_equal(cn, "rt_ffi_read_f32"), args, origArgs, valtbl, blocks, kmap, dst, facts, attrs, st0);
    } else if (al_truthy(xaAirH2lFfiF64WriteP(cn, args, valtbl))) {
      return xaAirH2lEmitFfiF64Write(al_equal(cn, "rt_ffi_write_f32"), args, origArgs, valtbl, blocks, kmap, dst, attrs, st0);
    } else {
      return xaAirH2lEmitFfiF64Dot(args, dst, facts, attrs, st0);
    }
  } else if ((al_equal(op, "call.rt") &&
    pairp(dsts) &&
    (tail(dsts) === null) &&
    ((d0ty === null) || al_equal(d0ty, "val")) &&
    pairp(args) &&
    al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-sym")) &&
    al_truthy((() => {
      const cn = al_str(xaAirVOpArg1(nth(0n, args)));
      return al_or(
        (
          al_equal(cn, "rt_ffi_memcpy")
            ? (
              (xaListLen(args) === 4n)
                ? (() => {
                  const kc = xaAirH2lConstFixnum(nth(3n, args), valtbl, blocks);
                  return (al_bool((!(kc === null))) && (al_bool((tail(kc) >= 0n)) && al_bool((tail(kc) <= 64n))));
                })()
                : null
            )
            : null
        ),
        () => (
          al_equal(cn, "rt_ffi_copy_at")
            ? (
              (xaListLen(args) === 6n)
                ? (() => {
                  const kc = xaAirH2lConstFixnum(nth(5n, args), valtbl, blocks);
                  return (al_bool((!(kc === null))) && (al_bool((tail(kc) >= 0n)) && al_bool((tail(kc) <= 64n))));
                })()
                : null
            )
            : null
        )
      );
    })()))) {
    const catP = al_equal(al_str(xaAirVOpArg1(nth(0n, args))), "rt_ffi_copy_at");
    return xaAirH2lEmitFfiCopy(catP, args, origArgs, tail(xaAirH2lConstFixnum(nth((al_truthy(catP) ? 5n : 3n), args), valtbl, blocks)), valtbl, blocks, kmap, dst, attrs, st0);
  } else if ((al_equal(op, "call.rt") &&
    ((dsts === null) || ((tail(dsts) === null) && ((d0ty === null) || al_equal(d0ty, "val")))) &&
    pairp(args) &&
    (xaListLen(args) === 2n) &&
    al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-sym")) &&
    al_truthy((() => {
      const cn = al_str(xaAirVOpArg1(nth(0n, args)));
      return (al_equal(cn, "rt_b_print") || al_equal(cn, "rt_b_print_err"));
    })()) &&
    al_truthy(xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "string")))) {
    const cn = (
      al_equal(al_str(xaAirVOpArg1(nth(0n, args))), "rt_b_print")
        ? "rt_b_print_str"
        : "rt_b_print_err_str"
    );
    return xaAirH2lEmitInst(
      xaAirMkInst(dsts, "call.rt", [[sym("imm-sym"), cn], nth(1n, args)], facts, src, attrs),
      st0
    );
  } else if ((al_equal(op, "call.rt") &&
    pairp(dsts) &&
    (tail(dsts) === null) &&
    ((d0ty === null) || al_equal(d0ty, "val")) &&
    (xaAirVGetAttr(attrs, "cap") === null) &&
    pairp(args) &&
    al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-sym")))) {
    return xaAirH2lLowerRtCall(ins, dsts, origArgs, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, ak1, ak2);
  } else {
    return xaAirH2lLowerArithOrRt(ins, op, dsts, origArgs, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, hasA0, hasA1, ak0, ak1);
  }
}

/** Skip a read replaced by a dominating one, fold a decided length comparison ('t / 'f), or lower normally (nil). */
// local
function xaAirH2lVsAction(dsts: unknown, vs: unknown): unknown {
  if (((!(vs === null)) && pairp(dsts) && (tail(dsts) === null))) {
    const dst = head(head(dsts));
    if (al_truthy(xaSbHasP(dst, al_vec_ref(vs, 0n)))) {
      return sym("skip");
    } else {
      return xaSbGetVal(dst, al_vec_ref(vs, 5n));
    }
  } else {
    return null;
  }
}

/** True when operand list `args` references SSA variable `vn`. */
// local
function xaAirH2lArgsHasVarP(args: unknown, vn: unknown): unknown {
  if ((args === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(args)), sym("var")) && al_equal(xaAirVOpArg1(head(args)), vn))) {
    return true;
  } else {
    return xaAirH2lArgsHasVarP(tail(args), vn);
  }
}

/** True when `insts[j..lim)` reaches an `h.fx.*` instruction consuming `dst` after only pure non-trapping `h.const`/`copy` ops. */
// local
function xaAirH2lFxNextP(insts: unknown, j: unknown, lim: unknown, dst: unknown): unknown {
  if ((j >= lim)) {
    return null;
  } else {
    const ni = al_vec_ref(insts, j);
    const nop = al_str(xaAirInstOp(ni));
    if ((al_equal(nop, "h.const") || al_equal(nop, "h.copy") || al_equal(nop, "l.copy"))) {
      return xaAirH2lFxNextP(insts, al_wrap((j + 1n)), lim, dst);
    } else if ((al_truthy(stringEqAt(nop, 0n, "h.fx.")) &&
      ((!(xaAirH2lFxBinLOp(nop) === null)) ||
        (!(xaAirH2lFxCmpLOp(nop) === null)) ||
        al_equal(nop, "h.fx.mul") ||
        al_equal(nop, "h.fx.shl") ||
        al_equal(nop, "h.fx.shr") ||
        al_equal(nop, "h.fx.div") ||
        al_equal(nop, "h.fx.mod")) &&
      al_truthy(xaAirH2lArgsHasVarP(xaAirInstArgs(ni), dst)))) {
      return true;
    } else {
      return null;
    }
  }
}

/**
 * Tag an `rt_b_i64_vec_ref` call with transient `fxuse` when its result is immediately consumed by `h.fx.*`
 * (after only pure constants/copies) and the receiver may be an `i64-vec`, so out-of-range lanes trap `int` directly.
 */
export function xaAirH2lMaybeFxuseInst(ins: unknown, insts: unknown, i: unknown, n: unknown, valtbl: unknown, blocks: unknown, st: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const dsts = xaAirInstDsts(ins);
  const args = xaAirInstArgs(ins);
  if ((al_equal(op, "call.rt") &&
    pairp(dsts) &&
    (tail(dsts) === null) &&
    (!(nth(0n, head(dsts)) === null)) &&
    (xaListLen(args) === 3n) &&
    al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-sym")) &&
    al_equal(al_str(xaAirVOpArg1(nth(0n, args))), "rt_b_i64_vec_ref") &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
    al_equal(xaAirVOpType(nth(2n, args), valtbl), "val") &&
    al_truthy(xaAirH2lOpMayBeKindP(
      xaAirH2lSubstOp(nth(1n, args), xaAirH2lStSubst(st)),
      xaAirH2lStKmap(st),
      valtbl,
      blocks,
      "i64-vec"
    )) &&
    al_truthy(xaAirH2lFxNextP(insts, al_wrap((i + 1n)), ((al_wrap((i + 6n)) < n) ? al_wrap((i + 6n)) : n), nth(0n, head(dsts)))))) {
    return xaAirMkInst(
      dsts,
      xaAirInstOp(ins),
      args,
      xaAirInstFacts(ins),
      xaAirInstSrc(ins),
      cons(["fxuse", true], xaAirInstAttrs(ins))
    );
  } else {
    return ins;
  }
}

