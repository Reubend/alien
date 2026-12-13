// [Alien pure view (ts) | 195 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * True when indexed memory op scale `isc` and index `idx` access unit-strided lane `u` of stride `sc`: either
 * untagged IV `u` with scale `sc`, or (for 8-byte lanes on a tagged IV) raw tagged bits `X` with scale 1.
 */
export function xaAirOptLvIdxOkP(idx: unknown, isc: unknown, sc: bigint, iv: unknown, fx: unknown): unknown {
  return al_or(
    (al_equal(isc, sc) ? xaAirOptLoopUP(idx, al_vec_ref(iv, 1n), al_vec_ref(iv, 2n), fx) : null),
    () => (
      (sc === 8n)
        ? (
          al_truthy(al_vec_ref(iv, 2n))
            ? (al_equal(isc, 1n) ? xaAirOptLoopXP(idx, al_vec_ref(iv, 1n), true, fx) : null)
            : null
        )
        : null
    )
  );
}

/**
 * True when `op` is a `l.loadx` reading a contiguous unit-indexed element of type `ety`, scale `sc`, offset `off`
 * from an invariant vector/string with kind `kind`, using the loop's IV. Returns the base operand or nil.
 */
export function xaAirOptLvLoadxBase(ins: unknown, ety: unknown, sc: bigint, off: bigint, kind: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  if ((al_equal(op, "l.loadx") &&
    (xaListLen(args) === 5n) &&
    pairp(nth(0n, args)) &&
    al_eq(head(nth(0n, args)), sym("imm-type")) &&
    al_equal(al_str(nth(1n, nth(0n, args))), ety) &&
    al_equal(xaAirOptLoopImm(nth(4n, args)), off) &&
    al_truthy(xaAirOptLvIdxOkP(nth(2n, args), xaAirOptLoopImm(nth(3n, args)), sc, iv, fx)) &&
    al_truthy(xaAirOptLicmVarP(nth(1n, args))) &&
    al_truthy(xaAirOptLoopKindP(xaAirOptLicmFactsOf(nth(1n, nth(1n, args)), al_vec_ref(fx, 2n)), kind)) &&
    al_truthy(xaAirOptLoopInvP(nth(1n, args), lp, fx)))) {
    return nth(1n, args);
  } else {
    return null;
  }
}

/** True when operand `a` is `(l.loadx ...)` matching `xa-air-opt-lv-loadx-base`; returns base operand or nil. */
export function xaAirOptLvLoadxOp(a: unknown, ety: unknown, sc: bigint, off: bigint, kind: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const ins = (al_truthy(xaAirOptLicmVarP(a)) ? xaAirOptLoopDef(nth(1n, a), fx) : null);
  if ((ins === null)) {
    return null;
  } else {
    return xaAirOptLvLoadxBase(ins, ety, sc, off, kind, lp, iv, fx);
  }
}

/**
 * True when `a` is an `i64` zero-extension of a contiguous `i8` load from `kind` at offset `off`: returns (base .
 * nil) for untagged `(l.zext i64 b)` or (base . t) for tagged `(l.shl (l.zext i64 b) 3)`, else nil.
 */
export function xaAirOptLvByteOp(a: unknown, kind: unknown, off: bigint, lp: unknown, iv: unknown, fx: unknown): unknown {
  const op = xaAirOptLoopDefOp(a, fx);
  const args = xaAirOptLoopDefArgs(a, fx);
  if ((al_equal(op, "l.zext") && (xaListLen(args) === 2n))) {
    const b = xaAirOptLvLoadxOp(nth(1n, args), "i8", 1n, off, kind, lp, iv, fx);
    if ((b === null)) {
      return null;
    } else {
      return cons(b, null);
    }
  } else if ((al_equal(op, "l.shl") &&
    (xaListLen(args) === 2n) &&
    al_equal(xaAirOptLoopImm(nth(1n, args)), 3n))) {
    const z = nth(0n, args);
    const za = (al_equal(xaAirOptLoopDefOp(z, fx), "l.zext") ? xaAirOptLoopDefArgs(z, fx) : null);
    const b = (
      (pairp(za) && (xaListLen(za) === 2n))
        ? xaAirOptLvLoadxOp(nth(1n, za), "i8", 1n, off, kind, lp, iv, fx)
        : null
    );
    if ((b === null)) {
      return null;
    } else {
      return cons(b, true);
    }
  } else {
    return null;
  }
}

/**
 * Checks that every header parameter of `lp` other than `pidx` and the allowed varying indices `ok-idxs` is loop
 * invariant (passed back unchanged by the latch).
 */
export function xaAirOptLvOtherInvP(hps: unknown, k: bigint, pidx: unknown, okIdxs: unknown, lp: unknown, fx: unknown): unknown {
  if ((hps === null)) {
    return true;
  } else if (((k === pidx) ||
    al_truthy(xaAirOptLvMemI64P(k, okIdxs)) ||
    al_equal(nth(k, al_vec_ref(lp, 6n)), [sym("var"), nth(0n, head(hps))]))) {
    return xaAirOptLvOtherInvP(tail(hps), al_wrap((k + 1n)), pidx, okIdxs, lp, fx);
  } else {
    return null;
  }
}

/** True when integer `x` appears in list `xs`. */
export function xaAirOptLvMemI64P(x: bigint, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((x === head(xs))) {
    return true;
  } else {
    return xaAirOptLvMemI64P(x, tail(xs));
  }
}

/** Replaces element at index `idx` of list `xs` with `val`. */
export function xaAirOptLvSetNth(xs: unknown, idx: bigint, val: unknown, k: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirOptLvSetNth(tail(xs), idx, val, al_wrap((k + 1n)), cons(((k === idx) ? val : head(xs)), acc));
  }
}

/** True when `op` is a pure integer/unsigned/float comparison producing `b1`. */
export function xaAirOptLvCmpOpP(op: unknown): unknown {
  return (
    al_equal(op, "l.eq") ||
    (
      al_equal(op, "l.ne") ||
      (
        al_equal(op, "l.lt") ||
        (
          al_equal(op, "l.le") ||
          (
            al_equal(op, "l.gt") ||
            (
              al_equal(op, "l.ge") ||
              (
                al_equal(op, "l.ult") ||
                (
                  al_equal(op, "l.ule") ||
                  (al_equal(op, "l.ugt") || (al_equal(op, "l.uge") || al_equal(op, "l.fcmp")))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** True when a block contains no calls, allocs, stores, or region/sync ops (pure reads/ALU/comparisons only). */
export function xaAirOptLvPureBlkP(blk: unknown): unknown {
  return xaAirOptLvPureInstsP(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)));
}

/** Tail-recursive instruction scan for xa-air-opt-lv-pure-blk-p. */
export function xaAirOptLvPureInstsP(insts: unknown, i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const op = xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(insts, i)));
    if ((al_eq(xaAirOptLicmOpClass(op), sym("pure")) ||
      al_truthy(xaAirOptLvCmpOpP(op)) ||
      al_equal(op, "l.load") ||
      al_equal(op, "l.loadx") ||
      al_equal(op, "l.mul.ovf"))) {
      return xaAirOptLvPureInstsP(insts, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** True when every non-cold block in `bids` is pure (no calls, allocs, stores, or region/sync ops). */
export function xaAirOptLvNoncoldPureP(bids: unknown, blocks: unknown): unknown {
  if ((bids === null)) {
    return true;
  } else {
    const blk = al_vec_ref(blocks, head(bids));
    if ((al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold")) || al_truthy(xaAirOptLvPureBlkP(blk)))) {
      return xaAirOptLvNoncoldPureP(tail(bids), blocks);
    } else {
      return null;
    }
  }
}

/** Counts `l.loadx` and `l.storex` instructions in `blk`: returns `(nloads . nstores)`. */
export function xaAirOptLvMemCounts(insts: unknown, i: bigint, n: bigint, nl: bigint, ns: bigint): unknown {
  if ((i >= n)) {
    return cons(nl, ns);
  } else {
    const op = xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(insts, i)));
    return xaAirOptLvMemCounts(insts, al_wrap((i + 1n)), n, (al_equal(op, "l.loadx") ? al_wrap((nl + 1n)) : nl), (al_equal(op, "l.storex") ? al_wrap((ns + 1n)) : ns));
  }
}

/**
 * Builds the common vector loop header block `vhdr`: params copied from `H` (plus `extra-ps`), tests `X <= lim_v`,
 * branches to `vbody` or `exit-ref`. Returns `(vhdr-blk vhdr-name h-vars extra-vars xv taken)`.
 */
export function xaAirOptLvMkVhdr(lp: unknown, iv: unknown, fx: unknown, limV: unknown, extraPs: unknown, vbodyName: unknown, exitRefFn: unknown, taken: unknown): unknown {
  const hps = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
  const vn = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_vec", 0n, al_vec_ref(fx, 1n), taken);
  const r = xaAirOptLoopNameVals(hps, fx, new Map(), mapPut(taken, vn, true));
  const vps = xaAirOptLoopRenParams(hps, head(r), null);
  const hvars = xaAirOptLoopParamVars(vps, null);
  const evars = xaAirOptLoopParamVars(extraPs, null);
  const ms0 = xaAirOptLoopMs(tail(r));
  const ivop = nth(al_vec_ref(iv, 0n), hvars);
  const xv = (
    al_truthy(al_vec_ref(iv, 2n))
      ? xaAirOptLoopEmit(ms0, "lv_vx", "i64", "l.val.bits", [ivop], fx)
      : cons(ivop, ms0)
  );
  const cv = xaAirOptLoopEmit(tail(xv), "lv_vc", "b1", "l.le", [head(xv), limV], fx);
  const eref = (
    stringp(exitRefFn)
      ? [sym("blk-ref"), exitRefFn, append(hvars, evars)]
      : [sym("blk-ref"), al_vec_ref(lp, 5n), hvars]
  );
  const term = xaAirMkTerm("br", [head(cv), [sym("blk-ref"), vbodyName, null], eref], null, null);
  const blk = xaAirMkBlk(
    -1n,
    vn,
    append(vps, extraPs),
    xaAirListToVec(reverse(al_vec_ref(tail(cv), 0n))),
    term,
    ["loop-header"]
  );
  return [blk, vn, hvars, evars, head(xv), al_vec_ref(tail(cv), 1n)];
}

/**
 * Emits the common vector preheader range checks (`b0 >= 0`, `lim_v = L - W*step`, `lim_v < L`, `b0 <= lim_v`, `L +
 * step > L`, and `u_hi = untag(L - 1)`): returns `#(conds lim_v ml uhi ms)` or nil.
 */
export function xaAirOptLvPreRange(lp: unknown, iv: unknown, fx: unknown, dk: unknown, w: bigint): unknown {
  const am = al_vec_ref(dk, 2n);
  const pval = al_vec_ref(iv, 2n);
  const step = al_vec_ref(iv, 5n);
  const wstep = al_wrap((w * step));
  const b0 = xaAirOptLoopB0(iv, dk, xaAirOptLoopMs(al_vec_ref(dk, 3n)), fx);
  const ml = xaAirOptLoopMat(al_vec_ref(iv, 4n), lp, fx, am, tail(b0), 0n);
  if ((ml === null)) {
    return null;
  } else {
    const c1 = xaAirOptLoopEmit(tail(ml), "lv_nn", "b1", "l.ge", [head(b0), [sym("imm-i"), 0n]], fx);
    const limv = xaAirOptLoopEmit(tail(c1), "lv_vl", "i64", "l.sub", [head(ml), [sym("imm-i"), wstep]], fx);
    const c2 = xaAirOptLoopEmit(tail(limv), "lv_vw", "b1", "l.lt", [head(limv), head(ml)], fx);
    const c3 = xaAirOptLoopEmit(tail(c2), "lv_vt", "b1", "l.le", [head(b0), head(limv)], fx);
    const lc = xaAirOptLoopEmit(tail(c3), "lv_lc", "i64", "l.add", [head(ml), [sym("imm-i"), step]], fx);
    const c4 = xaAirOptLoopEmit(tail(lc), "lv_nw", "b1", "l.gt", [head(lc), head(ml)], fx);
    const lm1 = xaAirOptLoopEmit(tail(c4), "lv_m1", "i64", "l.sub", [head(ml), [sym("imm-i"), 1n]], fx);
    const uhi = (
      al_truthy(pval)
        ? xaAirOptLoopEmit(tail(lm1), "lv_uh", "i64", "l.sar", [head(lm1), [sym("imm-i"), 3n]], fx)
        : lm1
    );
    return [[head(c1), head(c2), head(c3), head(c4)], head(limv), head(ml), head(uhi), tail(uhi)];
  }
}

/**
 * Emits a bounds check `uhi < len(v)` for vector/string `v` (length offset `loff`: 3 for pvec, 6 for string): returns
 * `(cond . state)`.
 */
export function xaAirOptLvChkLen(v: unknown, loff: bigint, uhi: unknown, ms: unknown, fx: unknown): unknown {
  const ln = xaAirOptLoopEmit(
    ms,
    "lv_ln",
    "i64",
    "l.load",
    [[sym("imm-type"), "i64"], v, [sym("imm-i"), loff]],
    fx
  );
  return xaAirOptLoopEmit(tail(ln), "lv_bl", "b1", "l.lt", [uhi, head(ln)], fx);
}

/** Emits the vector IV advance `i_v + w*step` (re-tagged if `pval`): returns `(iv-next . state)`. */
export function xaAirOptLvStepIv(xv: unknown, iv: unknown, w: bigint, ms: unknown, fx: unknown): unknown {
  const xn = xaAirOptLoopEmit(
    ms,
    "lv_vn",
    "i64",
    "l.add",
    [xv, [sym("imm-i"), al_wrap((w * al_vec_ref(iv, 5n)))]],
    fx
  );
  if (al_truthy(al_vec_ref(iv, 2n))) {
    return xaAirOptLoopEmit(tail(xn), "lv_vf", "val", "l.fix.word", [head(xn)], fx);
  } else {
    return xn;
  }
}

/** Emits the byte offset `base_off + idx*sc` for vector load/store (`sc` in 1, 4, 8): returns `(off . state)`. */
export function xaAirOptLvByteOff(xv: unknown, iv: unknown, sc: bigint, boff: bigint, ms: unknown, fx: unknown): unknown {
  if ((sc === 8n)) {
    if (al_truthy(al_vec_ref(iv, 2n))) {
      return xaAirOptLoopEmit(ms, "lv_of", "i64", "l.add", [xv, [sym("imm-i"), boff]], fx);
    } else {
      const sh = xaAirOptLoopEmit(ms, "lv_sh", "i64", "l.shl", [xv, [sym("imm-i"), 3n]], fx);
      return xaAirOptLoopEmit(tail(sh), "lv_of", "i64", "l.add", [head(sh), [sym("imm-i"), boff]], fx);
    }
  } else if ((sc === 4n)) {
    const s = (
      al_truthy(al_vec_ref(iv, 2n))
        ? xaAirOptLoopEmit(ms, "lv_s4", "i64", "l.sar", [xv, [sym("imm-i"), 1n]], fx)
        : xaAirOptLoopEmit(ms, "lv_s4", "i64", "l.shl", [xv, [sym("imm-i"), 2n]], fx)
    );
    return xaAirOptLoopEmit(tail(s), "lv_of", "i64", "l.add", [head(s), [sym("imm-i"), boff]], fx);
  } else {
    const u = (
      al_truthy(al_vec_ref(iv, 2n))
        ? xaAirOptLoopEmit(ms, "lv_vu", "i64", "l.sar", [xv, [sym("imm-i"), 3n]], fx)
        : cons(xv, ms)
    );
    return xaAirOptLoopEmit(tail(u), "lv_of", "i64", "l.add", [head(u), [sym("imm-i"), boff]], fx);
  }
}

/** Resolves a single-predecessor non-header block parameter `(var vn)` inside `lp` to its unique incoming argument. */
export function xaAirOptLvFollow1pred(op: unknown, lp: unknown, fx: unknown): unknown {
  if ((!al_truthy(xaAirOptLicmVarP(op)))) {
    return op;
  } else {
    const vn = nth(1n, op);
    const blocks = al_vec_ref(fx, 0n);
    const hit = xaAirOptLvFindBparam(al_vec_ref(lp, 2n), al_vec_ref(lp, 0n), blocks, vn);
    if ((hit === null)) {
      return op;
    } else {
      const arg = xaAirOptLvUniqEdgeArg(al_vec_ref(lp, 2n), blocks, head(hit), tail(hit), null);
      if (((arg === null) || al_eq(arg, sym("many")))) {
        return op;
      } else {
        return arg;
      }
    }
  }
}

/** Finds non-header block `(bname . pidx)` defining block param `vn`, or nil. */
export function xaAirOptLvFindBparam(bids: unknown, h: unknown, blocks: unknown, vn: unknown): unknown {
  if ((bids === null)) {
    return null;
  } else if ((head(bids) === h)) {
    return xaAirOptLvFindBparam(tail(bids), h, blocks, vn);
  } else {
    const blk = al_vec_ref(blocks, head(bids));
    const idx = xaAirOptLoopParamIdx(xaAirBlkParams(blk), vn, 0n);
    if ((idx >= 0n)) {
      return cons(xaAirBlkName(blk), idx);
    } else {
      return xaAirOptLvFindBparam(tail(bids), h, blocks, vn);
    }
  }
}

/** Scans block refs in `bids` targeting `bname` and returns the unique `pidx`-th arg, nil if none, or 'many. */
export function xaAirOptLvUniqEdgeArg(bids: unknown, blocks: unknown, bname: unknown, pidx: bigint, found: unknown): unknown {
  if ((bids === null)) {
    return found;
  } else {
    const r = xaAirOptLvUniqRefsArg(xaAirOptLoopBlkRefs(al_vec_ref(blocks, head(bids))), bname, pidx, found);
    if (al_eq(r, sym("many"))) {
      return sym("many");
    } else {
      return xaAirOptLvUniqEdgeArg(tail(bids), blocks, bname, pidx, r);
    }
  }
}

/** Scans block refs list for edges targeting `bname` and extracts `pidx`-th arg. */
export function xaAirOptLvUniqRefsArg(refs: unknown, bname: unknown, pidx: bigint, found: unknown): unknown {
  if ((refs === null)) {
    return found;
  } else {
    const rf = head(refs);
    if (al_equal(nth(1n, rf), bname)) {
      if ((!(found === null))) {
        return sym("many");
      } else {
        return xaAirOptLvUniqRefsArg(tail(refs), bname, pidx, nth(pidx, nth(2n, rf)));
      }
    } else {
      return xaAirOptLvUniqRefsArg(tail(refs), bname, pidx, found);
    }
  }
}

/**
 * Matches an `i32-vec` load: untagged `(l.sext i64 (l.loadx i32 ...))` when `tag-p = nil`, or tagged `(l.shl ... 3)`
 * when `tag-p = t`. Returns the base vector operand or nil.
 */
export function xaAirOptLvI32Load(a: unknown, tagP: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const s = (
    al_truthy(tagP)
      ? (
        (al_equal(xaAirOptLoopDefOp(a, fx), "l.shl") &&
          al_equal(nth(1n, xaAirOptLoopDefArgs(a, fx)), [sym("imm-i"), 3n]))
          ? nth(0n, xaAirOptLoopDefArgs(a, fx))
          : null
      )
      : a
  );
  if (((!(s === null)) &&
    al_equal(xaAirOptLoopDefOp(s, fx), "l.sext") &&
    (xaListLen(xaAirOptLoopDefArgs(s, fx)) === 2n))) {
    return xaAirOptLvLoadxOp(nth(1n, xaAirOptLoopDefArgs(s, fx)), "i32", 4n, 11n, "i32-vec", lp, iv, fx);
  } else {
    return null;
  }
}

/** Matches an `f32-vec` load: `(l.cvt.f64.f32 (l.loadx f32 ...))` or direct `(l.loadx f32 ...)`. Returns base or nil. */
export function xaAirOptLvF32Load(a: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const op = xaAirOptLoopDefOp(a, fx);
  const args = xaAirOptLoopDefArgs(a, fx);
  if ((al_equal(op, "l.cvt.f64.f32") && (xaListLen(args) === 1n))) {
    return xaAirOptLvLoadxOp(head(args), "f32", 4n, 11n, "f32-vec", lp, iv, fx);
  } else {
    return xaAirOptLvLoadxOp(a, "f32", 4n, 11n, "f32-vec", lp, iv, fx);
  }
}

/** Extracts lane `k` of a `(vec i32 4)` and sign-extends it to `i64`: returns `(i64-op . state)`. */
export function xaAirOptLvExtI32(vop: unknown, k: bigint, ms: unknown, fx: unknown): unknown {
  const e = xaAirOptLoopEmit(
    ms,
    "lv_e32",
    "i32",
    "v.extract",
    [[sym("imm-type"), "i32"], vop, [sym("imm-i"), k]],
    fx
  );
  return xaAirOptLoopEmit(tail(e), "lv_sx", "i64", "l.sext", [[sym("imm-type"), "i64"], head(e)], fx);
}

/** Reduces all 4 lanes of a `(vec i32 4)` with `l.or` (or `l.add` when `rop = "l.add"`): returns `(i64-op . state)`. */
export function xaAirOptLvRed4I32(vop: unknown, rop: unknown, ms: unknown, fx: unknown): unknown {
  const e0 = xaAirOptLvExtI32(vop, 0n, ms, fx);
  const e1 = xaAirOptLvExtI32(vop, 1n, tail(e0), fx);
  const e2 = xaAirOptLvExtI32(vop, 2n, tail(e1), fx);
  const e3 = xaAirOptLvExtI32(vop, 3n, tail(e2), fx);
  const r0 = xaAirOptLoopEmit(tail(e3), "lv_r0", "i64", rop, [head(e0), head(e1)], fx);
  const r1 = xaAirOptLoopEmit(tail(r0), "lv_r1", "i64", rop, [head(e2), head(e3)], fx);
  return xaAirOptLoopEmit(tail(r1), "lv_r2", "i64", rop, [head(r0), head(r1)], fx);
}

/**
 * Select block `sel-nm` of a dual-width rewrite: `(l.cpu.has (sym avx2-fma))` picks the 256-bit arm `t-nm` or the
 * 128-bit arm `f-nm`; marked `lv-avx2` for xa-air-opt-lv-avx2-strip-fn. Returns (blk . taken).
 */
export function xaAirOptLvAvx2Sel(selNm: unknown, tNm: unknown, fNm: unknown, taken: unknown, fx: unknown): unknown {
  const e = xaAirOptLoopEmit(
    xaAirOptLoopMs(taken),
    "lv_hx",
    "b1",
    "l.cpu.has",
    [[sym("imm-sym"), "avx2-fma"]],
    fx
  );
  return cons(
    xaAirMkBlk(
      -1n,
      selNm,
      null,
      xaAirListToVec(reverse(al_vec_ref(tail(e), 0n))),
      xaAirMkTerm("br", [head(e), [sym("blk-ref"), tNm, null], [sym("blk-ref"), fNm, null]], null, null),
      ["lv-avx2"]
    ),
    al_vec_ref(tail(e), 1n)
  );
}

/**
 * Exit block `vz-nm` of a 256-bit arm: `v.zeroupper` (no YMM value is live past the loop), then the original loop
 * header `href-nm` with the vector header's own parameters `hvars` (in scope: the header is the only predecessor), so
 * any edge copies run after the upper halves are clean.
 */
export function xaAirOptLvAvx2Vz(vzNm: unknown, hrefNm: unknown, hvars: unknown): unknown {
  return xaAirMkBlk(
    -1n,
    vzNm,
    null,
    [xaAirMkInst(null, "v.zeroupper", null, null, null, null)],
    xaAirOptLoopJump([sym("blk-ref"), hrefNm, hvars]),
    null
  );
}

/** Vector header block `b` (a `br c body exit`) with its exit edge redirected to the argument-free block `vz-nm`. */
export function xaAirOptLvAvx2Hexit(b: unknown, vzNm: unknown): unknown {
  const ta = xaAirTermArgs(xaAirBlkTerm(b));
  return xaAirMkBlk(
    xaAirBlkId(b),
    xaAirBlkName(b),
    xaAirBlkParams(b),
    xaAirBlkInsts(b),
    xaAirMkTerm("br", [nth(0n, ta), nth(1n, ta), [sym("blk-ref"), vzNm, null]], null, null),
    xaAirBlkAttrs(b)
  );
}

/**
 * Function `fn` (just given a dual-width rewrite) with the `sync` effect bit (128) of its `v.zeroupper` exit added to
 * its declared effects, which must cover every effect its instructions use.
 */
export function xaAirOptLvAvx2Eff(fn: unknown): unknown {
  const e = xaAirFnEffects(fn);
  return xaAirMkFn(
    xaAirFnName(fn),
    xaAirFnParams(fn),
    xaAirFnRets(fn),
    ((numberp(e) ? e : 0n) | 128n),
    xaAirFnCaps(fn),
    xaAirFnBlocks(fn),
    xaAirFnValtbl(fn),
    xaAirFnValord(fn),
    xaAirFnBlkidx(fn),
    xaAirFnAttrs(fn)
  );
}

/** True when AIR-L function `fn` holds a dual-width `lv-avx2` select. */
export function xaAirOptLvAvx2P(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  return (vecp(blocks) ? xaAirOptLoopAttrAnyP(blocks, 0n, al_len(blocks), "lv-avx2") : null);
}

/**
 * The blocks `b..nb-1` with every `lv-avx2` select `br c A F` replaced by an unmarked `jump F` (its 128-bit arm)
 * keeping its instructions, as a list.
 */
export function xaAirOptLvAvx2Unsel(blocks: unknown, b: bigint, nb: bigint, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    return xaAirOptLvAvx2Unsel(blocks, al_wrap((b + 1n)), nb, cons(
      (
        (al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "lv-avx2")) &&
          (!(term === null)) &&
          al_equal(xaAirOptLicmOpstr(xaAirTermOp(term)), "br") &&
          (xaListLen(targs) === 3n))
          ? xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            xaAirBlkInsts(blk),
            xaAirOptLoopJump(nth(2n, targs)),
            null
          )
          : blk
      ),
      acc
    ));
  }
}

/**
 * Function `fn` with every dual-width select statically sent to its 128-bit arm: the 256-bit loops become unreachable
 * and are removed, and so is the dead CPU test. Run by every backend without 256-bit vectors (AArch64, wasm32) before
 * lowering, and by x86-64 when a 256-bit value would not stay in a register. A 256-bit arm still reachable afterwards
 * is a compiler error (fail closed).
 */
export function xaAirOptLvAvx2StripFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLvAvx2P(fn)))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const rw = xaAirOptLvAvx2Names(blocks, 0n, nb, new Map());
    const f1 = xaAirOptLCfgDce(xaAirOptRebuildFn(fn, xaAirListToVec(xaAirOptLvAvx2Unsel(blocks, 0n, nb, null))));
    const b1 = xaAirFnBlocks(f1);
    const n1 = al_len(b1);
    if (al_truthy(xaAirOptLoopAttrAnyP(b1, 0n, n1, "lv-avx2"))) {
      throw new Error(("loop-opt: AVX2 select not removable in " + al_str(xaAirFnName(fn))));
    } else {
      return xaAirOptRebuildFn(
        f1,
        xaAirListToVec(xaAirOptLoopDceBlks(b1, 0n, n1, rw, xaAirPwfUses(b1, 0n, n1, new Map()), null))
      );
    }
  }
}

/** Names of the `lv-avx2` blocks of `b..nb-1` as a set. */
export function xaAirOptLvAvx2Names(blocks: unknown, b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else if (al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "lv-avx2"))) {
    return xaAirOptLvAvx2Names(blocks, al_wrap((b + 1n)), nb, mapPut(m, xaAirBlkName(al_vec_ref(blocks, b)), true));
  } else {
    return xaAirOptLvAvx2Names(blocks, al_wrap((b + 1n)), nb, m);
  }
}

/**
 * Matches an accumulator increment block `iblk`: computes `acc + step` (8 for tagged `val`, 1 for `i64`) and jumps to
 * `jname` with that single result. Returns `acc-val-p` (t or nil) or 'no.
 */
export function xaAirOptLvBeqIncP(iblk: unknown, jname: unknown, accNm: unknown, accVal: unknown, fx: unknown): unknown {
  const term = xaAirBlkTerm(iblk);
  const args = ((term === null) ? null : xaAirTermArgs(term));
  if ((!(al_truthy(xaAirOptLvPureBlkP(iblk)) &&
    (!(term === null)) &&
    al_equal(xaAirOptLicmOpstr(xaAirTermOp(term)), "jump") &&
    (xaListLen(args) === 1n) &&
    al_equal(nth(1n, head(args)), jname) &&
    (xaListLen(nth(2n, head(args))) === 1n)))) {
    return null;
  } else {
    const v = head(nth(2n, head(args)));
    const st = xaAirOptLoopPlainStep(v, accNm, accVal, fx);
    return al_equal(st, (al_truthy(accVal) ? 8n : 1n));
  }
}

/** Recognizes a 16-wide byte-equal-count loop: returns `#(src tgt tagged-cmp off loff acc-idx acc-val)` or nil. */
export function xaAirOptLvMatchBeq(lp: unknown, iv: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const blkidx = al_vec_ref(fx, 1n);
  const bids = al_vec_ref(lp, 2n);
  const tbid = (blkidx.get(nth(1n, al_vec_ref(iv, 6n))) ?? null);
  const tblk = (numberp(tbid) ? al_vec_ref(blocks, tbid) : null);
  const tterm = ((tblk === null) ? null : xaAirBlkTerm(tblk));
  const targs = ((tterm === null) ? null : xaAirTermArgs(tterm));
  if (((xaListLen(bids) === 2n) && numberp(tbid) && (tbid === al_vec_ref(lp, 3n)))) {
    return xaAirOptLvMatchBeqSel(lp, iv, fx, tblk, tterm);
  } else if ((!((xaListLen(bids) === 4n) &&
    (!(tblk === null)) &&
    al_truthy(xaAirOptLvPureBlkP(tblk)) &&
    al_equal(xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0n, al_len(xaAirBlkInsts(tblk)), 0n, 0n), cons(1n, 0n)) &&
    (!(tterm === null)) &&
    al_equal(xaAirOptLicmOpstr(xaAirTermOp(tterm)), "br") &&
    (xaListLen(targs) === 3n) &&
    al_equal(xaAirOptLoopDefOp(nth(0n, targs), fx), "l.eq")))) {
    return null;
  } else {
    const eqa = xaAirOptLoopDefArgs(nth(0n, targs), fx);
    const b0 = xaAirOptLvByteOp(nth(0n, eqa), "u8-vec", 11n, lp, iv, fx);
    const b1 = ((b0 === null) ? xaAirOptLvByteOp(nth(0n, eqa), "string", 14n, lp, iv, fx) : null);
    const b2 = (
      ((b0 === null) && (b1 === null))
        ? xaAirOptLvByteOp(nth(1n, eqa), "u8-vec", 11n, lp, iv, fx)
        : null
    );
    const b3 = (
      ((b0 === null) && (b1 === null) && (b2 === null))
        ? xaAirOptLvByteOp(nth(1n, eqa), "string", 14n, lp, iv, fx)
        : null
    );
    const bt = ((!(b0 === null)) ? b0 : ((!(b1 === null)) ? b1 : ((!(b2 === null)) ? b2 : b3)));
    const strP = (al_bool((!(b1 === null))) || al_bool((!(b3 === null))));
    const tgt = (((!(b0 === null)) || (!(b1 === null))) ? nth(1n, eqa) : nth(0n, eqa));
    const inm = nth(1n, nth(1n, targs));
    const jnm = nth(1n, nth(2n, targs));
    const jargs = nth(2n, nth(2n, targs));
    const ibid = (blkidx.get(inm) ?? null);
    const jbid = (blkidx.get(jnm) ?? null);
    const jblk = (numberp(jbid) ? al_vec_ref(blocks, jbid) : null);
    const jps = ((jblk === null) ? null : xaAirBlkParams(jblk));
    const hps = xaAirBlkParams(al_vec_ref(blocks, al_vec_ref(lp, 0n)));
    if ((!((!(bt === null)) &&
      al_truthy(xaAirOptLoopInvI64P(tgt, lp, fx)) &&
      numberp(ibid) &&
      numberp(jbid) &&
      (jbid === al_vec_ref(lp, 3n)) &&
      (xaListLen(jps) === 1n) &&
      (al_len(xaAirBlkInsts(jblk)) === 0n) &&
      (xaListLen(jargs) === 1n) &&
      al_truthy(xaAirOptLicmVarP(head(jargs)))))) {
      return null;
    } else {
      const anm = nth(1n, head(jargs));
      const aidx = xaAirOptLoopParamIdx(hps, anm, 0n);
      const aty = ((aidx >= 0n) ? nth(1n, nth(aidx, hps)) : null);
      const aval = al_equal(aty, "val");
      if (((aidx >= 0n) &&
        (!(aidx === al_vec_ref(iv, 0n))) &&
        (al_equal(aty, "i64") || (al_truthy(aval) && al_truthy(xaAirOptLoopFixParamP(anm, lp, fx)))) &&
        al_equal(nth(aidx, al_vec_ref(lp, 6n)), [sym("var"), nth(0n, head(jps))]) &&
        al_truthy(xaAirOptLvOtherInvP(hps, 0n, al_vec_ref(iv, 0n), [aidx], lp, fx)) &&
        al_truthy(xaAirOptLvBeqIncP(al_vec_ref(blocks, ibid), jnm, anm, aval, fx)))) {
        return [head(bt), tgt, tail(bt), (al_truthy(strP) ? 14n : 11n), (al_truthy(strP) ? 6n : 3n), aidx, aval];
      } else {
        return null;
      }
    }
  }
}

/** Emits the 16-wide `v16i8` byte-equal-count loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil. */
export function xaAirOptLvEmitBeq(fn: unknown, fx: unknown, lp: unknown, iv: unknown, spec: unknown): unknown {
  const dk = xaAirOptLoopDisp(lp, fx, new Map());
  const am = al_vec_ref(dk, 2n);
  const pr = xaAirOptLvPreRange(lp, iv, fx, dk, 16n);
  const msrc = (
    (pr === null)
      ? null
      : xaAirOptLoopMat(al_vec_ref(spec, 0n), lp, fx, am, al_vec_ref(pr, 4n), 0n)
  );
  const mtgt = ((msrc === null) ? null : xaAirOptLoopMat(al_vec_ref(spec, 1n), lp, fx, am, tail(msrc), 0n));
  if ((mtgt === null)) {
    return null;
  } else {
    const tlow = (
      al_truthy(al_vec_ref(spec, 2n))
        ? xaAirOptLoopEmit(tail(mtgt), "lv_tl", "i64", "l.and", [head(mtgt), [sym("imm-i"), 7n]], fx)
        : cons(null, tail(mtgt))
    );
    const ctag = (
      al_truthy(al_vec_ref(spec, 2n))
        ? xaAirOptLoopEmit(tail(tlow), "lv_tf", "b1", "l.eq", [head(tlow), [sym("imm-i"), 0n]], fx)
        : cons(null, tail(tlow))
    );
    const tgu = (
      al_truthy(al_vec_ref(spec, 2n))
        ? xaAirOptLoopEmit(tail(ctag), "lv_tu", "i64", "l.sar", [head(mtgt), [sym("imm-i"), 3n]], fx)
        : mtgt
    );
    const ct = xaAirOptLoopEmit(tail(tgu), "lv_tb", "b1", "l.ult", [head(tgu), [sym("imm-i"), 256n]], fx);
    const cl = xaAirOptLvChkLen(head(msrc), al_vec_ref(spec, 4n), al_vec_ref(pr, 3n), tail(ct), fx);
    const vt = xaAirOptLoopEmit(
      tail(cl),
      "lv_vt",
      [sym("vec"), "i8", 16n],
      "v.broadcast",
      [[sym("imm-type"), [sym("vec"), "i8", 16n]], head(tgu)],
      fx
    );
    const cs0 = cons(head(ct), cons(head(cl), al_vec_ref(pr, 0n)));
    const cs = (al_truthy(al_vec_ref(spec, 2n)) ? cons(head(ctag), cs0) : cs0);
    const all = xaAirOptLoopAll(cs, tail(vt), fx);
    const vbNm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_vb", 0n, al_vec_ref(fx, 1n), al_vec_ref(tail(all), 1n));
    const vh = xaAirOptLvMkVhdr(lp, iv, fx, al_vec_ref(pr, 1n), null, vbNm, null, mapPut(al_vec_ref(tail(all), 1n), vbNm, true));
    const vbody = xaAirOptLvBeqBody(vbNm, nth(1n, vh), nth(2n, vh), nth(4n, vh), head(msrc), head(vt), iv, spec, fx, nth(5n, vh));
    const dps = xaAirOptLoopParamVars(al_vec_ref(dk, 1n), null);
    const dterm = xaAirMkTerm(
      "br",
      [head(all), [sym("blk-ref"), nth(1n, vh), dps], [sym("blk-ref"), al_vec_ref(lp, 5n), dps]],
      null,
      null
    );
    const dblk = xaAirOptLoopDispBlk(dk, tail(all), dterm);
    return cons(
      xaAirOptLoopAssemble(fn, fx, lp, new Map(), [dblk, nth(0n, vh), vbody], al_vec_ref(dk, 0n)),
      nth(1n, vh)
    );
  }
}

/** Builds the 16-wide `v16i8` loop body block for byte-equal-count. */
export function xaAirOptLvBeqBody(vbNm: unknown, vhNm: unknown, hvars: unknown, xv: unknown, msrc: unknown, vt: unknown, iv: unknown, spec: unknown, fx: unknown, taken: unknown): unknown {
  const ms0 = xaAirOptLoopMs(taken);
  const u = (
    al_truthy(al_vec_ref(iv, 2n))
      ? xaAirOptLoopEmit(ms0, "lv_vu", "i64", "l.sar", [xv, [sym("imm-i"), 3n]], fx)
      : cons(xv, ms0)
  );
  const off = xaAirOptLoopEmit(
    tail(u),
    "lv_vo",
    "i64",
    "l.add",
    [head(u), [sym("imm-i"), al_vec_ref(spec, 3n)]],
    fx
  );
  const ld = xaAirOptLoopEmit(
    tail(off),
    "lv_vl",
    [sym("vec"), "i8", 16n],
    "v.load",
    [[sym("imm-type"), [sym("vec"), "i8", 16n]], msrc, head(off)],
    fx
  );
  const eq = xaAirOptLoopEmit(tail(ld), "lv_ve", [sym("vec"), "i8", 16n], "v.cmpeq", [head(ld), vt], fx);
  const mk = xaAirOptLoopEmit(
    tail(eq),
    "lv_vm",
    "i64",
    "v.movemask",
    [[sym("imm-type"), [sym("vec"), "i8", 16n]], head(eq)],
    fx
  );
  const pc = xaAirOptLoopEmit(tail(mk), "lv_vp", "i64", "l.popcnt", [head(mk)], fx);
  const aidx = al_vec_ref(spec, 5n);
  const av = nth(aidx, hvars);
  const an = (
    al_truthy(al_vec_ref(spec, 6n))
      ? (() => {
        const p8 = xaAirOptLoopEmit(tail(pc), "lv_p8", "i64", "l.shl", [head(pc), [sym("imm-i"), 3n]], fx);
        const ab = xaAirOptLoopEmit(tail(p8), "lv_ab", "i64", "l.val.bits", [av], fx);
        const as = xaAirOptLoopEmit(tail(ab), "lv_as", "i64", "l.add", [head(ab), head(p8)], fx);
        return xaAirOptLoopEmit(tail(as), "lv_af", "val", "l.fix.word", [head(as)], fx);
      })()
      : xaAirOptLoopEmit(tail(pc), "lv_as", "i64", "l.add", [av, head(pc)], fx)
  );
  const in_ = xaAirOptLvStepIv(xv, iv, 16n, tail(an), fx);
  const args1 = xaAirOptLvSetNth(hvars, al_vec_ref(iv, 0n), head(in_), 0n, null);
  const args2 = xaAirOptLvSetNth(args1, aidx, head(an), 0n, null);
  return xaAirMkBlk(
    -1n,
    vbNm,
    null,
    xaAirListToVec(reverse(al_vec_ref(tail(in_), 0n))),
    xaAirOptLoopJump([sym("blk-ref"), vhNm, args2]),
    null
  );
}

/** Maps scalar `i64` reduction op to its SIMD vector op, or nil. */
export function xaAirOptLvRedVop(op: unknown): unknown {
  if (al_equal(op, "l.add")) {
    return "v.add";
  } else if (al_equal(op, "l.xor")) {
    return "v.xor";
  } else if (al_equal(op, "l.and")) {
    return "v.and";
  } else if (al_equal(op, "l.or")) {
    return "v.or";
  } else {
    return null;
  }
}

/**
 * Matches `acc OP elem` (or `elem OP acc`) for a direct reduction where `elem` is either `ld` (`i64`) or `(l.shl ld
 * 3)` (tagged `val`): returns `(rop src acc-idx acc-val)` or nil.
 */
export function xaAirOptLvMatchRedDirect(lp: unknown, iv: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const bids = al_vec_ref(lp, 2n);
  const tbid = ((al_vec_ref(fx, 1n)).get(nth(1n, al_vec_ref(iv, 6n))) ?? null);
  const tblk = (numberp(tbid) ? al_vec_ref(blocks, tbid) : null);
  const hps = xaAirBlkParams(al_vec_ref(blocks, al_vec_ref(lp, 0n)));
  if ((!((xaListLen(bids) === 2n) &&
    numberp(tbid) &&
    (tbid === al_vec_ref(lp, 3n)) &&
    al_truthy(xaAirOptLvPureBlkP(tblk)) &&
    al_equal(xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0n, al_len(xaAirBlkInsts(tblk)), 0n, 0n), cons(1n, 0n))))) {
    return null;
  } else {
    return xaAirOptLvFindRedParam(hps, 0n, lp, iv, fx, null);
  }
}

/** Finds the unique non-IV varying header parameter that reduces an `i64-vec` load via `add`/`xor`/`and`/`or`. */
export function xaAirOptLvFindRedParam(hps: unknown, k: bigint, lp: unknown, iv: unknown, fx: unknown, chk61Src: unknown): unknown {
  if ((hps === null)) {
    return null;
  } else {
    const p = head(hps);
    const pn = nth(0n, p);
    const pty = nth(1n, p);
    const la = nth(k, al_vec_ref(lp, 6n));
    if (((k === al_vec_ref(iv, 0n)) || al_equal(la, [sym("var"), pn]))) {
      return xaAirOptLvFindRedParam(tail(hps), al_wrap((k + 1n)), lp, iv, fx, chk61Src);
    } else {
      const aval = al_equal(pty, "val");
      const w = ((al_truthy(aval) && al_equal(xaAirOptLoopDefOp(la, fx), "l.fix.word")) ? head(xaAirOptLoopDefArgs(la, fx)) : (al_equal(pty, "i64") ? la : null));
      const rop = ((w === null) ? null : xaAirOptLoopDefOp(w, fx));
      const wa = ((rop === null) ? null : xaAirOptLoopDefArgs(w, fx));
      const hps0 = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
      if ((!((!(xaAirOptLvRedVop(rop) === null)) &&
        (xaListLen(wa) === 2n) &&
        ((!al_truthy(aval)) || al_truthy(xaAirOptLoopFixParamP(pn, lp, fx))) &&
        al_truthy(xaAirOptLvOtherInvP(hps0, 0n, al_vec_ref(iv, 0n), [k], lp, fx))))) {
        return null;
      } else {
        const a0 = nth(0n, wa);
        const a1 = nth(1n, wa);
        const o0 = xaAirOptLoopXP(a0, pn, aval, fx);
        const o1 = xaAirOptLoopXP(a1, pn, aval, fx);
        const eop = (al_truthy(o0) ? a1 : (al_truthy(o1) ? a0 : null));
        if ((eop === null)) {
          return null;
        } else if ((!(chk61Src === null))) {
          if ((al_truthy(aval) && al_equal(eop, nth(1n, chk61Src)))) {
            return [nth(0n, chk61Src), rop, k, aval, true];
          } else {
            return null;
          }
        } else {
          const el = (
            al_truthy(aval)
              ? (
                (al_equal(xaAirOptLoopDefOp(eop, fx), "l.shl") &&
                  al_equal(nth(1n, xaAirOptLoopDefArgs(eop, fx)), [sym("imm-i"), 3n]))
                  ? nth(0n, xaAirOptLoopDefArgs(eop, fx))
                  : null
              )
              : eop
          );
          const src = ((el === null) ? null : xaAirOptLvLoadxOp(el, "i64", 8n, 11n, "i64-vec", lp, iv, fx));
          if ((src === null)) {
            return null;
          } else {
            return [src, rop, k, aval, null];
          }
        }
      }
    }
  }
}

/** True when `cond-op` is `(l.eq (l.and rvar 7) 0)` (fixnum low-tag check). */
export function xaAirOptLvFixTagCondP(condOp: unknown, rvar: unknown, fx: unknown): unknown {
  if ((!(al_equal(xaAirOptLoopDefOp(condOp, fx), "l.eq")))) {
    return null;
  } else {
    const ea = xaAirOptLoopDefArgs(condOp, fx);
    const m = (al_equal(nth(1n, ea), [sym("imm-i"), 0n]) ? nth(0n, ea) : (al_equal(nth(0n, ea), [sym("imm-i"), 0n]) ? nth(1n, ea) : null));
    const ma = (
      ((!(m === null)) && al_equal(xaAirOptLoopDefOp(m, fx), "l.and"))
        ? xaAirOptLoopDefArgs(m, fx)
        : null
    );
    return (
      al_bool((!(ma === null))) &&
      (
        (al_equal(nth(0n, ma), rvar) && al_equal(nth(1n, ma), [sym("imm-i"), 7n])) ||
        (al_equal(nth(1n, ma), rvar) && al_equal(nth(0n, ma), [sym("imm-i"), 7n]))
      )
    );
  }
}

/**
 * Parses the 61-bit fixnum range branch `targs` of an `i64-vec-ref` load block: either the `l.mul.ovf ld 8` form
 * (`(br ov cold ok)`) or the `l.eq (l.sar (l.shl ld 3) 3) ld` form (`(br ok ok cold)`). Returns `(src sh-op okb slb)`
 * or nil.
 */
export function xaAirOptLvChk61Branch(targs: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const blkidx = al_vec_ref(fx, 1n);
  const c = nth(0n, targs);
  const cop = xaAirOptLoopDefOp(c, fx);
  if (al_equal(cop, "l.mul.ovf")) {
    const cins = xaAirOptLoopDef(nth(1n, c), fx);
    const ca = ((cins === null) ? null : xaAirInstArgs(cins));
    const ds = ((cins === null) ? null : xaAirInstDsts(cins));
    const ldOp = (
      ((xaListLen(ca) === 2n) &&
        (xaListLen(ds) === 2n) &&
        al_equal(nth(0n, nth(1n, ds)), nth(1n, c)) &&
        al_equal(xaAirOptLoopImm(nth(1n, ca)), 8n))
        ? nth(0n, ca)
        : null
    );
    const src = ((ldOp === null) ? null : xaAirOptLvLoadxOp(ldOp, "i64", 8n, 11n, "i64-vec", lp, iv, fx));
    if ((src === null)) {
      return null;
    } else {
      return [
        src,
        [sym("var"), nth(0n, nth(0n, ds))],
        (blkidx.get(nth(1n, nth(2n, targs))) ?? null),
        (blkidx.get(nth(1n, nth(1n, targs))) ?? null)
      ];
    }
  } else if (al_equal(cop, "l.eq")) {
    const eqa = xaAirOptLoopDefArgs(c, fx);
    const sarOp = nth(0n, eqa);
    const ldOp = nth(1n, eqa);
    const shOp = (
      (al_equal(xaAirOptLoopDefOp(sarOp, fx), "l.sar") &&
        al_equal(nth(1n, xaAirOptLoopDefArgs(sarOp, fx)), [sym("imm-i"), 3n]))
        ? nth(0n, xaAirOptLoopDefArgs(sarOp, fx))
        : null
    );
    const src = (
      ((!(shOp === null)) &&
        al_equal(xaAirOptLoopDefOp(shOp, fx), "l.shl") &&
        al_equal(nth(1n, xaAirOptLoopDefArgs(shOp, fx)), [sym("imm-i"), 3n]) &&
        al_equal(nth(0n, xaAirOptLoopDefArgs(shOp, fx)), ldOp))
        ? xaAirOptLvLoadxOp(ldOp, "i64", 8n, 11n, "i64-vec", lp, iv, fx)
        : null
    );
    if ((src === null)) {
      return null;
    } else {
      return [
        src,
        shOp,
        (blkidx.get(nth(1n, nth(1n, targs))) ?? null),
        (blkidx.get(nth(1n, nth(2n, targs))) ?? null)
      ];
    }
  } else {
    return null;
  }
}

/**
 * Recognizes a user-level `i64-vec-ref` reduction with the 61-bit fixnum check (either the 6-block returning-call
 * form `lb_3`/`lb_0`/`lb_1`/`lb_4`/`lb_5` or the 3-block direct-trap form): returns `#(src rop acc-idx t t)` or nil.
 */
export function xaAirOptLvMatchRedChk61(lp: unknown, iv: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const blkidx = al_vec_ref(fx, 1n);
  const nb = xaListLen(al_vec_ref(lp, 2n));
  const tbid = (blkidx.get(nth(1n, al_vec_ref(iv, 6n))) ?? null);
  const tblk = (numberp(tbid) ? al_vec_ref(blocks, tbid) : null);
  const tterm = ((tblk === null) ? null : xaAirBlkTerm(tblk));
  const targs = ((tterm === null) ? null : xaAirTermArgs(tterm));
  const br61 = (
    (((nb === 6n) || (nb === 3n)) &&
      (!(tblk === null)) &&
      al_truthy(xaAirOptLvNoncoldPureP(al_vec_ref(lp, 2n), blocks)) &&
      al_equal(xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0n, al_len(xaAirBlkInsts(tblk)), 0n, 0n), cons(1n, 0n)) &&
      (!(tterm === null)) &&
      al_equal(xaAirOptLicmOpstr(xaAirTermOp(tterm)), "br"))
      ? xaAirOptLvChk61Branch(targs, lp, iv, fx)
      : null
  );
  if ((br61 === null)) {
    return null;
  } else {
    const src = nth(0n, br61);
    const shOp = nth(1n, br61);
    const okb = nth(2n, br61);
    const slb = nth(3n, br61);
    const lbid = al_vec_ref(lp, 3n);
    const lblk = al_vec_ref(blocks, lbid);
    if ((!((!(src === null)) &&
      numberp(okb) &&
      numberp(slb) &&
      al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(al_vec_ref(blocks, slb)), "cold"))))) {
      return null;
    } else if (((nb === 3n) && (okb === lbid) && al_truthy(xaAirOptLvTrapBlkP(slb, blocks)))) {
      return xaAirOptLvFindRedParam(xaAirBlkParams(al_vec_ref(blocks, al_vec_ref(lp, 0n))), 0n, lp, iv, fx, [src, shOp]);
    } else if ((!(nb === 6n))) {
      return null;
    } else {
      const okt = xaAirBlkTerm(al_vec_ref(blocks, okb));
      const okRef = (
        ((!(okt === null)) &&
          al_equal(xaAirOptLicmOpstr(xaAirTermOp(okt)), "jump") &&
          (xaListLen(xaAirTermArgs(okt)) === 1n))
          ? head(xaAirTermArgs(okt))
          : null
      );
      const okArg = (((!(okRef === null)) && (xaListLen(nth(2n, okRef)) === 1n)) ? head(nth(2n, okRef)) : null);
      const okBoxP = (
        al_bool((!(okArg === null))) &&
        (
          al_equal(xaAirOptLoopDefOp(okArg, fx), "l.fix.word") &&
          al_equal(xaAirOptLoopDefArgs(okArg, fx), [shOp])
        )
      );
      const jbid = (al_truthy(okBoxP) ? (blkidx.get(nth(1n, okRef)) ?? null) : null);
      const jblk = (numberp(jbid) ? al_vec_ref(blocks, jbid) : null);
      const jps = ((jblk === null) ? null : xaAirBlkParams(jblk));
      const jterm = ((jblk === null) ? null : xaAirBlkTerm(jblk));
      const jargs = ((jterm === null) ? null : xaAirTermArgs(jterm));
      if ((!((!(jblk === null)) &&
        (xaListLen(jps) === 1n) &&
        (!(jterm === null)) &&
        al_equal(xaAirOptLicmOpstr(xaAirTermOp(jterm)), "br") &&
        al_equal(nth(1n, nth(1n, jargs)), xaAirBlkName(lblk)) &&
        al_truthy(xaAirOptLvTrapBlkP((blkidx.get(nth(1n, nth(2n, jargs))) ?? null), blocks))))) {
        return null;
      } else {
        const rvar = xaAirOptLvFindValBits(xaAirBlkInsts(jblk), 0n, al_len(xaAirBlkInsts(jblk)), nth(0n, head(jps)));
        if (((rvar === null) || (!(al_truthy(xaAirOptLvFixTagCondP(nth(0n, jargs), rvar, fx)))))) {
          return null;
        } else {
          return xaAirOptLvFindRedParam(xaAirBlkParams(al_vec_ref(blocks, al_vec_ref(lp, 0n))), 0n, lp, iv, fx, [src, rvar]);
        }
      }
    }
  }
}

/** True when block id `bid` is a cold trap block (single `trap` terminator, no instructions). */
export function xaAirOptLvTrapBlkP(bid: unknown, blocks: unknown): unknown {
  if ((!numberp(bid))) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, bid);
    const term = xaAirBlkTerm(blk);
    return (
      al_bool((al_len(xaAirBlkInsts(blk)) === 0n)) &&
      (al_bool((!(term === null))) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(term)), "trap"))
    );
  }
}

/** Finds `(l.val.bits vn)`. */
export function xaAirOptLvFindValBits(insts: unknown, i: bigint, n: bigint, vn: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    if ((al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.val.bits") &&
      al_equal(head(xaAirInstArgs(ins)), [sym("var"), vn]))) {
      return [sym("var"), nth(0n, head(xaAirInstDsts(ins)))];
    } else {
      return xaAirOptLvFindValBits(insts, al_wrap((i + 1n)), n, vn);
    }
  }
}

/** Emits the 2-wide `v2i64` integer reduction loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil. */
export function xaAirOptLvEmitI64Red(fn: unknown, fx: unknown, lp: unknown, iv: unknown, spec: unknown): unknown {
  const dk = xaAirOptLoopDisp(lp, fx, new Map());
  const am = al_vec_ref(dk, 2n);
  const pr = xaAirOptLvPreRange(lp, iv, fx, dk, 2n);
  const msrc = (
    (pr === null)
      ? null
      : xaAirOptLoopMat(al_vec_ref(spec, 0n), lp, fx, am, al_vec_ref(pr, 4n), 0n)
  );
  if ((msrc === null)) {
    return null;
  } else {
    const cl = xaAirOptLvChkLen(head(msrc), 3n, al_vec_ref(pr, 3n), tail(msrc), fx);
    const rop = al_vec_ref(spec, 1n);
    const chk61 = al_vec_ref(spec, 4n);
    const idv = (al_equal(rop, "l.and") ? -1n : 0n);
    const vid = xaAirOptLoopEmit(
      tail(cl),
      "lv_vi",
      [sym("vec"), "i64", 2n],
      "v.broadcast",
      [[sym("imm-type"), [sym("vec"), "i64", 2n]], [sym("imm-i"), idv]],
      fx
    );
    const vb = (
      al_truthy(chk61)
        ? xaAirOptLoopEmit(
          tail(vid),
          "lv_vb",
          [sym("vec"), "i64", 2n],
          "v.broadcast",
          [[sym("imm-type"), [sym("vec"), "i64", 2n]], [sym("imm-i"), 1152921504606846976n]],
          fx
        )
        : cons(null, tail(vid))
    );
    const vz = (
      al_truthy(chk61)
        ? xaAirOptLoopEmit(
          tail(vb),
          "lv_vz",
          [sym("vec"), "i64", 2n],
          "v.broadcast",
          [[sym("imm-type"), [sym("vec"), "i64", 2n]], [sym("imm-i"), 0n]],
          fx
        )
        : cons(null, tail(vb))
    );
    const all = xaAirOptLoopAll(cons(head(cl), al_vec_ref(pr, 0n)), tail(vz), fx);
    const tk0 = al_vec_ref(tail(all), 1n);
    const vbNm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_vb", 0n, al_vec_ref(fx, 1n), tk0);
    const veNm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_ve", 0n, al_vec_ref(fx, 1n), mapPut(tk0, vbNm, true));
    const vaNm = xaAirOptLicmFresh("lv_va", "_", 0n, al_vec_ref(fx, 2n), mapPut(mapPut(tk0, vbNm, true), veNm, true));
    const voNm = (
      al_truthy(chk61)
        ? xaAirOptLicmFresh(
          "lv_vo",
          "_",
          0n,
          al_vec_ref(fx, 2n),
          mapPut(mapPut(mapPut(tk0, vbNm, true), veNm, true), vaNm, true)
        )
        : null
    );
    const eps = (
      al_truthy(chk61)
        ? [[vaNm, [sym("vec"), "i64", 2n]], [voNm, [sym("vec"), "i64", 2n]]]
        : [[vaNm, [sym("vec"), "i64", 2n]]]
    );
    const tk1 = (
      al_truthy(chk61)
        ? mapPut(mapPut(mapPut(mapPut(tk0, vbNm, true), veNm, true), vaNm, true), voNm, true)
        : mapPut(mapPut(mapPut(tk0, vbNm, true), veNm, true), vaNm, true)
    );
    const vh = xaAirOptLvMkVhdr(lp, iv, fx, al_vec_ref(pr, 1n), eps, vbNm, veNm, tk1);
    const vbody = xaAirOptLvI64RedBody(vbNm, nth(1n, vh), nth(2n, vh), nth(3n, vh), nth(4n, vh), head(msrc), head(vb), iv, spec, fx, nth(5n, vh));
    const dps = xaAirOptLoopParamVars(al_vec_ref(dk, 1n), null);
    const vexit = xaAirOptLvI64RedExit(veNm, lp, nth(2n, vh), nth(3n, vh), dps, iv, spec, fx, tail(vbody));
    const initE = (al_truthy(chk61) ? [head(vid), head(vz)] : [head(vid)]);
    const dterm = xaAirMkTerm(
      "br",
      [
        head(all),
        [sym("blk-ref"), nth(1n, vh), append(dps, initE)],
        [sym("blk-ref"), al_vec_ref(lp, 5n), dps]
      ],
      null,
      null
    );
    const dblk = xaAirOptLoopDispBlk(dk, tail(all), dterm);
    return cons(
      xaAirOptLoopAssemble(
        fn,
        fx,
        lp,
        new Map(),
        [dblk, nth(0n, vh), head(vbody), vexit],
        al_vec_ref(dk, 0n)
      ),
      nth(1n, vh)
    );
  }
}

/** Builds the 2-wide `v2i64` loop body block for `i64-vec` reduction: returns `(blk . taken)`. */
export function xaAirOptLvI64RedBody(vbNm: unknown, vhNm: unknown, hvars: unknown, evars: unknown, xv: unknown, msrc: unknown, vbias: unknown, iv: unknown, spec: unknown, fx: unknown, taken: unknown): unknown {
  const ms0 = xaAirOptLoopMs(taken);
  const boff = (
    al_truthy(al_vec_ref(iv, 2n))
      ? xaAirOptLoopEmit(ms0, "lv_of", "i64", "l.add", [xv, [sym("imm-i"), 11n]], fx)
      : (() => {
        const sh = xaAirOptLoopEmit(ms0, "lv_sh", "i64", "l.shl", [xv, [sym("imm-i"), 3n]], fx);
        return xaAirOptLoopEmit(tail(sh), "lv_of", "i64", "l.add", [head(sh), [sym("imm-i"), 11n]], fx);
      })()
  );
  const ld = xaAirOptLoopEmit(
    tail(boff),
    "lv_ld",
    [sym("vec"), "i64", 2n],
    "v.load",
    [[sym("imm-type"), [sym("vec"), "i64", 2n]], msrc, head(boff)],
    fx
  );
  const vop = xaAirOptLvRedVop(al_vec_ref(spec, 1n));
  const va2 = xaAirOptLoopEmit(tail(ld), "lv_va", [sym("vec"), "i64", 2n], vop, [nth(0n, evars), head(ld)], fx);
  const vo2 = (
    al_truthy(al_vec_ref(spec, 4n))
      ? (() => {
        const bt = xaAirOptLoopEmit(tail(va2), "lv_bt", [sym("vec"), "i64", 2n], "v.add", [head(ld), vbias], fx);
        return xaAirOptLoopEmit(tail(bt), "lv_vo", [sym("vec"), "i64", 2n], "v.or", [nth(1n, evars), head(bt)], fx);
      })()
      : cons(null, tail(va2))
  );
  const in_ = xaAirOptLvStepIv(xv, iv, 2n, tail(vo2), fx);
  const args1 = xaAirOptLvSetNth(hvars, al_vec_ref(iv, 0n), head(in_), 0n, null);
  const eargs = (al_truthy(al_vec_ref(spec, 4n)) ? [head(va2), head(vo2)] : [head(va2)]);
  const blk = xaAirMkBlk(
    -1n,
    vbNm,
    null,
    xaAirListToVec(reverse(al_vec_ref(tail(in_), 0n))),
    xaAirOptLoopJump([sym("blk-ref"), vhNm, append(args1, eargs)]),
    null
  );
  return cons(blk, al_vec_ref(tail(in_), 1n));
}

/** Builds the `v2i64` horizontal reduction + optional 61-bit trap-check exit block jumping to scalar `H`. */
export function xaAirOptLvI64RedExit(veNm: unknown, lp: unknown, hvars: unknown, evars: unknown, dps: unknown, iv: unknown, spec: unknown, fx: unknown, taken: unknown): unknown {
  const hps = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
  const r = xaAirOptLoopNameVals(hps, fx, new Map(), taken);
  const eps0 = xaAirOptLoopRenParams(hps, head(r), null);
  const hvs = xaAirOptLoopParamVars(eps0, null);
  const vaN = xaAirOptLicmFresh("lv_ea", "_", 0n, al_vec_ref(fx, 2n), tail(r));
  const tk1 = mapPut(tail(r), vaN, true);
  const voN = (
    al_truthy(al_vec_ref(spec, 4n))
      ? xaAirOptLicmFresh("lv_eo", "_", 0n, al_vec_ref(fx, 2n), tk1)
      : null
  );
  const tk2 = (al_truthy(al_vec_ref(spec, 4n)) ? mapPut(tk1, voN, true) : tk1);
  const epx = (
    al_truthy(al_vec_ref(spec, 4n))
      ? [[vaN, [sym("vec"), "i64", 2n]], [voN, [sym("vec"), "i64", 2n]]]
      : [[vaN, [sym("vec"), "i64", 2n]]]
  );
  const ms0 = xaAirOptLoopMs(tk2);
  const rop = al_vec_ref(spec, 1n);
  const e0 = xaAirOptLoopEmit(
    ms0,
    "lv_e0",
    "i64",
    "v.extract",
    [[sym("imm-type"), "i64"], [sym("var"), vaN], [sym("imm-i"), 0n]],
    fx
  );
  const e1 = xaAirOptLoopEmit(
    tail(e0),
    "lv_e1",
    "i64",
    "v.extract",
    [[sym("imm-type"), "i64"], [sym("var"), vaN], [sym("imm-i"), 1n]],
    fx
  );
  const rd = xaAirOptLoopEmit(tail(e1), "lv_rd", "i64", rop, [head(e0), head(e1)], fx);
  const aidx = al_vec_ref(spec, 2n);
  const av = nth(aidx, hvs);
  const comb = (
    al_truthy(al_vec_ref(spec, 3n))
      ? (() => {
        const r8 = xaAirOptLoopEmit(tail(rd), "lv_r8", "i64", "l.shl", [head(rd), [sym("imm-i"), 3n]], fx);
        const ab = xaAirOptLoopEmit(tail(r8), "lv_ab", "i64", "l.val.bits", [av], fx);
        const ac = xaAirOptLoopEmit(tail(ab), "lv_ac", "i64", rop, [head(ab), head(r8)], fx);
        return xaAirOptLoopEmit(tail(ac), "lv_af", "val", "l.fix.word", [head(ac)], fx);
      })()
      : xaAirOptLoopEmit(tail(rd), "lv_ac", "i64", rop, [av, head(rd)], fx)
  );
  const remArgs = xaAirOptLvSetNth(hvs, aidx, head(comb), 0n, null);
  if ((!(al_truthy(al_vec_ref(spec, 4n))))) {
    return xaAirMkBlk(
      -1n,
      veNm,
      append(eps0, epx),
      xaAirListToVec(reverse(al_vec_ref(tail(comb), 0n))),
      xaAirOptLoopJump([sym("blk-ref"), al_vec_ref(lp, 5n), remArgs]),
      null
    );
  } else {
    const o0 = xaAirOptLoopEmit(
      tail(comb),
      "lv_o0",
      "i64",
      "v.extract",
      [[sym("imm-type"), "i64"], [sym("var"), voN], [sym("imm-i"), 0n]],
      fx
    );
    const o1 = xaAirOptLoopEmit(
      tail(o0),
      "lv_o1",
      "i64",
      "v.extract",
      [[sym("imm-type"), "i64"], [sym("var"), voN], [sym("imm-i"), 1n]],
      fx
    );
    const oo = xaAirOptLoopEmit(tail(o1), "lv_oo", "i64", "l.or", [head(o0), head(o1)], fx);
    const om = xaAirOptLoopEmit(
      tail(oo),
      "lv_om",
      "i64",
      "l.and",
      [head(oo), [sym("imm-i"), -2305843009213693952n]],
      fx
    );
    const ok = xaAirOptLoopEmit(tail(om), "lv_ok", "b1", "l.eq", [head(om), [sym("imm-i"), 0n]], fx);
    return xaAirMkBlk(
      -1n,
      veNm,
      append(eps0, epx),
      xaAirListToVec(reverse(al_vec_ref(tail(ok), 0n))),
      xaAirMkTerm(
        "br",
        [head(ok), [sym("blk-ref"), al_vec_ref(lp, 5n), remArgs], [sym("blk-ref"), al_vec_ref(lp, 5n), dps]],
        null,
        null
      ),
      null
    );
  }
}

/**
 * Maps scalar elementwise op to SIMD op for element type `ety`, or nil. `f64` lanes also map `l.fdiv` / `l.fsqrt` to
 * `v.div` / `v.sqrt` (`divpd`/`sqrtpd`, `fdiv`/`fsqrt` .2d, `f64x2.div`/`.sqrt`), each lane exactly the scalar op.
 */
export function xaAirOptLvMapVop(op: unknown, ety: unknown): unknown {
  if ((al_equal(ety, "f64") && al_equal(op, "l.fdiv"))) {
    return "v.div";
  } else if ((al_equal(ety, "f64") && al_equal(op, "l.fsqrt"))) {
    return "v.sqrt";
  } else if ((al_equal(ety, "f64") || al_equal(ety, "f32"))) {
    if (al_equal(op, "l.fadd")) {
      return "v.add";
    } else if (al_equal(op, "l.fsub")) {
      return "v.sub";
    } else if (al_equal(op, "l.fmul")) {
      return "v.mul";
    } else if (al_equal(op, "l.fmin")) {
      return "v.min";
    } else if (al_equal(op, "l.fmax")) {
      return "v.max";
    } else if (al_equal(op, "l.fma")) {
      return "v.fma";
    } else {
      return null;
    }
  } else if (al_equal(ety, "i64")) {
    if (al_equal(op, "l.add")) {
      return "v.add";
    } else if (al_equal(op, "l.sub")) {
      return "v.sub";
    } else if (al_equal(op, "l.xor")) {
      return "v.xor";
    } else if (al_equal(op, "l.and")) {
      return "v.and";
    } else if (al_equal(op, "l.or")) {
      return "v.or";
    } else {
      return null;
    }
  } else if (al_equal(ety, "i32")) {
    if (al_equal(op, "l.add")) {
      return "v.add";
    } else if (al_equal(op, "l.sub")) {
      return "v.sub";
    } else if (al_equal(op, "l.mul")) {
      return "v.mul";
    } else if (al_equal(op, "l.xor")) {
      return "v.xor";
    } else if (al_equal(op, "l.and")) {
      return "v.and";
    } else if (al_equal(op, "l.or")) {
      return "v.or";
    } else {
      return null;
    }
  } else if (al_equal(ety, "i8")) {
    if (al_equal(op, "l.xor")) {
      return "v.xor";
    } else if (al_equal(op, "l.and")) {
      return "v.and";
    } else if (al_equal(op, "l.or")) {
      return "v.or";
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Matches one leaf of an elementwise map expression: `('vec base-op)` for a contiguous load or `('sc inv-op tag-p)`
 * for a loop-invariant scalar, else nil.
 */
export function xaAirOptLvMapLeaf(a: unknown, ety: unknown, kind: unknown, sc: bigint, tagP: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  if (al_equal(ety, "i8")) {
    const bo = xaAirOptLvByteOp(a, kind, 11n, lp, iv, fx);
    if (((!(bo === null)) && al_equal(tail(bo), tagP))) {
      return [sym("vec"), head(bo)];
    } else if (al_truthy(xaAirOptLoopInvI64P(a, lp, fx))) {
      return [sym("sc"), a, tagP];
    } else {
      return null;
    }
  } else if (al_equal(ety, "f32")) {
    const b = xaAirOptLvF32Load(a, lp, iv, fx);
    if ((!(b === null))) {
      return [sym("vec"), b];
    } else if ((((!al_truthy(xaAirOptLicmVarP(a))) ||
        al_equal(xaAirOptLicmTypeOf(nth(1n, a), al_vec_ref(fx, 2n)), "f64")) &&
      al_truthy(xaAirOptLoopInvP(a, lp, fx)))) {
      return [sym("sc"), a, null];
    } else {
      return null;
    }
  } else if (al_equal(ety, "i32")) {
    const b = xaAirOptLvI32Load(a, tagP, lp, iv, fx);
    if ((!(b === null))) {
      return [sym("vec"), b];
    } else if (al_truthy(xaAirOptLoopInvI64P(a, lp, fx))) {
      return [sym("sc"), a, tagP];
    } else {
      return null;
    }
  } else {
    const b = xaAirOptLvLoadxOp(a, ety, sc, 11n, kind, lp, iv, fx);
    if ((!(b === null))) {
      return [sym("vec"), b];
    } else if ((((!al_truthy(xaAirOptLicmVarP(a))) ||
        al_equal(xaAirOptLicmTypeOf(nth(1n, a), al_vec_ref(fx, 2n)), ety)) &&
      al_truthy(xaAirOptLoopInvP(a, lp, fx)))) {
      return [sym("sc"), a, null];
    } else {
      return null;
    }
  }
}

/** Sole argument of an exact typed conversion `a`, or nil; this checks the SSA destination type as well as the opcode. */
export function xaAirOptLvCvtArg(a: unknown, op: unknown, ty: unknown, fx: unknown): unknown {
  const args = (
    (al_truthy(xaAirOptLicmVarP(a)) &&
      al_equal(xaAirOptLicmTypeOf(nth(1n, a), al_vec_ref(fx, 2n)), ty) &&
      al_equal(xaAirOptLoopDefOp(a, fx), op))
      ? xaAirOptLoopDefArgs(a, fx)
      : null
  );
  if ((pairp(args) && (xaListLen(args) === 1n))) {
    return head(args);
  } else {
    return null;
  }
}

/**
 * Peel only the H2L store chain `f32(f64(f32 FMA/FMSUB))`, returning the fused value or nil. The widening is exact
 * and the narrowing returns that f32 lane, with NaNs already quiet by the FMA. No instruction is changed or deleted.
 */
export function xaAirOptLvF32FusedRoot(a: unknown, lp: unknown, fx: unknown): unknown {
  const w0 = xaAirOptLvCvtArg(a, "l.cvt.f32.f64", "f32", fx);
  const w = (al_truthy(w0) ? xaAirOptLvFollow1pred(w0, lp, fx) : null);
  const f0 = (al_truthy(w) ? xaAirOptLvCvtArg(w, "l.cvt.f64.f32", "f64", fx) : null);
  const f = (al_truthy(f0) ? xaAirOptLvFollow1pred(f0, lp, fx) : null);
  if ((al_truthy(f) &&
    al_truthy(xaAirOptLicmVarP(f)) &&
    al_equal(xaAirOptLicmTypeOf(nth(1n, f), al_vec_ref(fx, 2n)), "f32") &&
    (al_equal(xaAirOptLoopDefOp(f, fx), "l.fma") || al_equal(xaAirOptLoopDefOp(f, fx), "l.fmsub")))) {
    return f;
  } else {
    return null;
  }
}

/** Matches a masked wrapping byte add `((a + b) & 255)` (or tagged `& 2040`) for `u8-vec` maps: returns `('bin "v.add" l0 l1)` or nil. */
// local
function xaAirOptLvMatchU8Add(op: unknown, args: unknown, tagP: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const mask = (al_truthy(tagP) ? 2040n : 255n);
  const m1 = (
    al_equal(op, "l.and") &&
    (al_bool((xaListLen(args) === 2n)) && al_equal(xaAirOptLoopImm(nth(1n, args)), mask))
  );
  const m0 = (
    al_bool((!al_truthy(m1))) &&
    (
      al_equal(op, "l.and") &&
      (al_bool((xaListLen(args) === 2n)) && al_equal(xaAirOptLoopImm(nth(0n, args)), mask))
    )
  );
  const in_ = (al_truthy(m1) ? nth(0n, args) : (al_truthy(m0) ? nth(1n, args) : null));
  const ia = (
    ((!(in_ === null)) && al_equal(xaAirOptLoopDefOp(in_, fx), "l.add"))
      ? xaAirOptLoopDefArgs(in_, fx)
      : null
  );
  if ((!(xaListLen(ia) === 2n))) {
    return null;
  } else {
    const l0 = xaAirOptLvMapLeaf(nth(0n, ia), "i8", "u8-vec", 1n, tagP, lp, iv, fx);
    const l1 = xaAirOptLvMapLeaf(nth(1n, ia), "i8", "u8-vec", 1n, tagP, lp, iv, fx);
    if (((!(l0 === null)) &&
      (!(l1 === null)) &&
      (al_eq(head(l0), sym("vec")) || al_eq(head(l1), sym("vec"))))) {
      return [sym("bin"), "v.add", l0, l1];
    } else {
      return null;
    }
  }
}

/**
 * Matches an elementwise map expression tree: a binary op, unfused axpy, or an already fused ternary op. A fused op
 * comes from an explicit builtin or fast H2L contraction, never from an unfused vector expression.
 */
export function xaAirOptLvMapExpr(val: unknown, ety: unknown, kind: unknown, sc: bigint, lp: unknown, iv: unknown, fx: unknown): unknown {
  const v1 = xaAirOptLvFollow1pred(val, lp, fx);
  const cvP = (al_equal(ety, "f32") && al_equal(xaAirOptLoopDefOp(v1, fx), "l.cvt.f32.f64"));
  const v2 = (al_truthy(cvP) ? xaAirOptLvFollow1pred(head(xaAirOptLoopDefArgs(v1, fx)), lp, fx) : v1);
  const trP = (
    (al_equal(ety, "i8") || al_equal(ety, "i32")) &&
    al_equal(xaAirOptLoopDefOp(v2, fx), "l.trunc")
  );
  const ta = (al_truthy(trP) ? nth(1n, xaAirOptLoopDefArgs(v2, fx)) : v2);
  const tagP = (
    al_truthy(trP)
      ? (
        al_equal(xaAirOptLoopDefOp(ta, fx), "l.sar") &&
        al_equal(nth(1n, xaAirOptLoopDefArgs(ta, fx)), [sym("imm-i"), 3n])
      )
      : null
  );
  const fw = (al_truthy(cvP) ? xaAirOptLvF32FusedRoot(v1, lp, fx) : null);
  const v0 = (al_truthy(fw) ? fw : (al_truthy(tagP) ? nth(0n, xaAirOptLoopDefArgs(ta, fx)) : ta));
  const op = xaAirOptLoopDefOp(v0, fx);
  const vop = xaAirOptLvMapVop(op, ety);
  const args = xaAirOptLoopDefArgs(v0, fx);
  if (((al_equal(op, "l.fma") || al_equal(op, "l.fmsub")) &&
    (xaListLen(args) === 3n) &&
    (al_equal(ety, "f64") || (al_equal(ety, "f32") && ((!al_truthy(cvP)) || al_truthy(fw)))) &&
    al_truthy(xaAirOptLicmVarP(v0)) &&
    al_equal(xaAirOptLicmTypeOf(nth(1n, v0), al_vec_ref(fx, 2n)), ety))) {
    return xaAirOptLvMapFused(op, args, ety, kind, sc, lp, iv, fx);
  } else if ((al_equal(ety, "i8") &&
    al_truthy(trP) &&
    al_equal(op, "l.and") &&
    (!(xaAirOptLvMatchU8Add(op, args, tagP, lp, iv, fx) === null)))) {
    return xaAirOptLvMatchU8Add(op, args, tagP, lp, iv, fx);
  } else if (((vop === null) || (!(xaListLen(args) === 2n)))) {
    return null;
  } else if ((al_equal(ety, "i32") && al_equal(op, "l.mul") && al_truthy(tagP))) {
    return xaAirOptLvMatchI32Mul(nth(0n, args), nth(1n, args), lp, iv, fx);
  } else {
    const l0 = xaAirOptLvMapLeaf(nth(0n, args), ety, kind, sc, tagP, lp, iv, fx);
    const l1 = xaAirOptLvMapLeaf(nth(1n, args), ety, kind, sc, tagP, lp, iv, fx);
    if (((!(l0 === null)) &&
      (!(l1 === null)) &&
      (al_eq(head(l0), sym("vec")) || al_eq(head(l1), sym("vec"))))) {
      return [sym("bin"), vop, l0, l1];
    } else if ((al_equal(ety, "f64") &&
      al_equal(op, "l.fadd") &&
      (!(l1 === null)) &&
      al_eq(head(l1), sym("vec")))) {
      return xaAirOptLvMatchAxpy(nth(0n, args), nth(1n, l1), ety, kind, sc, null, lp, iv, fx);
    } else if ((al_equal(ety, "f64") &&
      al_equal(op, "l.fadd") &&
      (!(l0 === null)) &&
      al_eq(head(l0), sym("vec")))) {
      return xaAirOptLvMatchAxpy(nth(1n, args), nth(1n, l0), ety, kind, sc, true, lp, iv, fx);
    } else {
      return null;
    }
  }
}

/** Recognize three ordered scalar lanes, requiring at least one contiguous load. */
export function xaAirOptLvMapFused(op: unknown, args: unknown, ety: unknown, kind: unknown, sc: bigint, lp: unknown, iv: unknown, fx: unknown): unknown {
  const ls = xaAirOptLvMapFusedLeaves(args, ety, kind, sc, lp, iv, fx, null);
  if ((pairp(ls) && pairp(xaAirOptLvFusedBases(ls, null)))) {
    return [sym("fused"), op, ls];
  } else {
    return null;
  }
}

/**
 * Load base under the exact H2L f32 operand chain `f32(f64(l.loadx f32))`, or nil. A peeled lane must still quiet a
 * signaling NaN before FMA's operand selection.
 */
export function xaAirOptLvF32FusedLoad(a: unknown, kind: unknown, sc: bigint, lp: unknown, iv: unknown, fx: unknown): unknown {
  const w0 = xaAirOptLvCvtArg(a, "l.cvt.f32.f64", "f32", fx);
  const w = (al_truthy(w0) ? xaAirOptLvFollow1pred(w0, lp, fx) : null);
  const r0 = (al_truthy(w) ? xaAirOptLvCvtArg(w, "l.cvt.f64.f32", "f64", fx) : null);
  const r = (al_truthy(r0) ? xaAirOptLvFollow1pred(r0, lp, fx) : null);
  if (al_truthy(r)) {
    return xaAirOptLvLoadxOp(r, "f32", sc, 11n, kind, lp, iv, fx);
  } else {
    return null;
  }
}

/**
 * One f32 fused leaf: a raw or exact-chain load, or an invariant f32 value retained as is (so an invariant
 * `l.cvt.f32.f64` keeps scalar rounding and NaN quieting, and is materialized only if its input is invariant).
 */
export function xaAirOptLvF32FusedLeaf(a: unknown, kind: unknown, sc: bigint, lp: unknown, iv: unknown, fx: unknown): unknown {
  const base = xaAirOptLvLoadxOp(a, "f32", sc, 11n, kind, lp, iv, fx);
  const quietBase = (al_truthy(base) ? null : xaAirOptLvF32FusedLoad(a, kind, sc, lp, iv, fx));
  if (al_truthy(base)) {
    return [sym("vec"), base];
  } else if (al_truthy(quietBase)) {
    return [sym("vec"), quietBase, true];
  } else if ((al_truthy(xaAirOptLicmVarP(a)) &&
    al_equal(xaAirOptLicmTypeOf(nth(1n, a), al_vec_ref(fx, 2n)), "f32") &&
    al_truthy(xaAirOptLoopInvP(a, lp, fx)))) {
    return [sym("sc"), a, null];
  } else {
    return null;
  }
}

/** Resolve the operands of an FMA map at its true lane width, preserving operand order. */
export function xaAirOptLvMapFusedLeaves(args: unknown, ety: unknown, kind: unknown, sc: bigint, lp: unknown, iv: unknown, fx: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const a = xaAirOptLvFollow1pred(head(args), lp, fx);
    const l = (
      al_equal(ety, "f32")
        ? xaAirOptLvF32FusedLeaf(a, kind, sc, lp, iv, fx)
        : xaAirOptLvMapLeaf(a, ety, kind, sc, null, lp, iv, fx)
    );
    if ((l === null)) {
      return null;
    } else {
      return xaAirOptLvMapFusedLeaves(tail(args), ety, kind, sc, lp, iv, fx, cons(l, acc));
    }
  }
}

/** Collect fused map load bases in operand order for the ordinary range and alias checks. */
export function xaAirOptLvFusedBases(ls: unknown, acc: unknown): unknown {
  if ((ls === null)) {
    return reverse(acc);
  } else {
    return xaAirOptLvFusedBases(tail(ls), (al_eq(head(head(ls)), sym("vec")) ? cons(nth(1n, head(ls)), acc) : acc));
  }
}

/** Matches tagged `i32` `fx*` (`l.mul` with one untagged and one tagged operand): returns `('bin "v.mul" l0 l1)` or nil. */
export function xaAirOptLvMatchI32Mul(a0: unknown, a1: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const u0 = xaAirOptLvMapLeaf(a0, "i32", "i32-vec", 4n, null, lp, iv, fx);
  const t1 = xaAirOptLvMapLeaf(a1, "i32", "i32-vec", 4n, true, lp, iv, fx);
  if (((!(u0 === null)) &&
    (!(t1 === null)) &&
    (al_eq(head(u0), sym("vec")) || al_eq(head(t1), sym("vec"))))) {
    return [sym("bin"), "v.mul", u0, t1];
  } else {
    const t0 = xaAirOptLvMapLeaf(a0, "i32", "i32-vec", 4n, true, lp, iv, fx);
    const u1 = xaAirOptLvMapLeaf(a1, "i32", "i32-vec", 4n, null, lp, iv, fx);
    if (((!(t0 === null)) &&
      (!(u1 === null)) &&
      (al_eq(head(t0), sym("vec")) || al_eq(head(u1), sym("vec"))))) {
      return [sym("bin"), "v.mul", t0, u1];
    } else {
      return null;
    }
  }
}

/**
 * Matches `fmul(alpha, a[i])` or `fmul(a[i], alpha)` inside `fadd(..., b[i])` for `f64` only (scalar `f32` saxpy
 * widens to `f64` before adding and rounds once, whereas `mulps+addps` rounds the intermediate product), preserving
 * scalar operand order for IEEE-754 NaN payload parity: returns `('axpy a b alpha mul-swap add-swap)` or nil.
 */
export function xaAirOptLvMatchAxpy(mulOp: unknown, bVec: unknown, ety: unknown, kind: unknown, sc: bigint, addSwap: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  if (((!(al_equal(ety, "f64"))) || (!(al_equal(xaAirOptLoopDefOp(mulOp, fx), "l.fmul"))))) {
    return null;
  } else {
    const ma = xaAirOptLoopDefArgs(mulOp, fx);
    const m0 = xaAirOptLvMapLeaf(nth(0n, ma), ety, kind, sc, null, lp, iv, fx);
    const m1 = xaAirOptLvMapLeaf(nth(1n, ma), ety, kind, sc, null, lp, iv, fx);
    if (((!(m0 === null)) &&
      (!(m1 === null)) &&
      al_eq(head(m0), sym("vec")) &&
      al_eq(head(m1), sym("sc")))) {
      return [sym("axpy"), nth(1n, m0), bVec, nth(1n, m1), null, addSwap];
    } else if (((!(m0 === null)) &&
      (!(m1 === null)) &&
      al_eq(head(m1), sym("vec")) &&
      al_eq(head(m0), sym("sc")))) {
      return [sym("axpy"), nth(1n, m1), bVec, nth(1n, m0), true, addSwap];
    } else {
      return null;
    }
  }
}

/** Finds the unique `l.storex` instruction inside blocks `bids`: returns `(blk-id . inst)` or nil if != 1 storex. */
export function xaAirOptLvFindStorex(bids: unknown, blocks: unknown, found: unknown): unknown {
  if ((bids === null)) {
    return found;
  } else {
    const blk = al_vec_ref(blocks, head(bids));
    const r = xaAirOptLvFindStorexInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), head(bids), found);
    if (al_eq(r, sym("many"))) {
      return null;
    } else {
      return xaAirOptLvFindStorex(tail(bids), blocks, r);
    }
  }
}

/** Scans insts[i..n) for `l.storex`, returning 'many if more than one is found. */
export function xaAirOptLvFindStorexInsts(insts: unknown, i: bigint, n: bigint, bid: unknown, found: unknown): unknown {
  if ((i >= n)) {
    return found;
  } else {
    const ins = al_vec_ref(insts, i);
    if (al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.storex")) {
      if ((found === null)) {
        return xaAirOptLvFindStorexInsts(insts, al_wrap((i + 1n)), n, bid, cons(bid, ins));
      } else {
        return sym("many");
      }
    } else {
      return xaAirOptLvFindStorexInsts(insts, al_wrap((i + 1n)), n, bid, found);
    }
  }
}

/**
 * Recognizes an elementwise map loop (`f64-vec`, `f32-vec`, `i64-vec`, `i32-vec`, or `u8-vec`, either 1-block pure
 * store or `pwf`-guarded FBIP loop) whose single store runs on every iteration: returns `#(ety kind sc lanes dst-op
 * dst-idx pwf-idx expr)` or nil.
 */
export function xaAirOptLvMatchMap(lp: unknown, iv: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const bids = al_vec_ref(lp, 2n);
  const st = xaAirOptLvFindStorex(bids, blocks, null);
  if ((st === null)) {
    return null;
  } else {
    const sins = tail(st);
    const sargs = xaAirInstArgs(sins);
    const ety = (
      ((xaListLen(sargs) === 6n) &&
        pairp(nth(0n, sargs)) &&
        al_eq(head(nth(0n, sargs)), sym("imm-type")))
        ? al_str(nth(1n, nth(0n, sargs)))
        : null
    );
    const sc = ((al_equal(ety, "f64") || al_equal(ety, "i64")) ? 8n : ((al_equal(ety, "f32") || al_equal(ety, "i32")) ? 4n : (al_equal(ety, "i8") ? 1n : 0n)));
    const kind = (al_equal(ety, "f64") ? "f64-vec" : (al_equal(ety, "f32") ? "f32-vec" : (al_equal(ety, "i64") ? "i64-vec" : (al_equal(ety, "i32") ? "i32-vec" : (al_equal(ety, "i8") ? "u8-vec" : null)))));
    const lanes = (al_equal(ety, "i8") ? 16n : ((al_equal(ety, "f32") || al_equal(ety, "i32")) ? 4n : 2n));
    const dstop = ((sc > 0n) ? nth(1n, sargs) : null);
    const hps = xaAirBlkParams(al_vec_ref(blocks, al_vec_ref(lp, 0n)));
    if ((!((sc > 0n) &&
      al_equal(xaAirOptLoopImm(nth(4n, sargs)), 11n) &&
      al_truthy(xaAirOptLvIdxOkP(nth(2n, sargs), xaAirOptLoopImm(nth(3n, sargs)), sc, iv, fx)) &&
      al_truthy(xaAirOptLicmVarP(dstop)) &&
      al_truthy(xaAirOptLoopKindP(xaAirOptLicmFactsOf(nth(1n, dstop), al_vec_ref(fx, 2n)), kind))))) {
      return null;
    } else {
      const didx = xaAirOptLoopParamIdx(hps, nth(1n, dstop), 0n);
      const pwfIdx = xaAirOptLvFindPwfIdx(hps, 0n, xaAirBlkAttrs(al_vec_ref(blocks, al_vec_ref(lp, 0n))));
      const okIdxs = (((didx >= 0n) && (pwfIdx >= 0n)) ? [didx, pwfIdx] : ((didx >= 0n) ? [didx] : null));
      const dead = ((didx >= 0n) ? xaAirOptLvSlowBlks(bids, st, lp, fx, new Map()) : new Map());
      const each = xaAirOptLvStoreEachIterP(head(st), dead, lp, fx);
      const invOk = (
        al_truthy(each)
          ? (
            al_truthy(xaAirOptLoopInvP(dstop, lp, fx))
              ? xaAirOptLvBodySafeMapP(bids, blocks, new Map())
              : null
          )
          : null
      );
      const pwfOk = (
        al_truthy(each)
          ? ((didx >= 0n) ? xaAirOptLvPwfStoreOkP(head(st), nth(1n, dstop), didx, dead, lp, fx) : null)
          : null
      );
      const oinv = (al_truthy(each) ? xaAirOptLvOtherInvP(hps, 0n, al_vec_ref(iv, 0n), okIdxs, lp, fx) : null);
      const e3 = (
        (al_truthy(oinv) && (al_truthy(pwfOk) || (al_truthy(invOk) && (xaListLen(bids) === 2n))))
          ? xaAirOptLvMapExpr(nth(5n, sargs), ety, kind, sc, lp, iv, fx)
          : null
      );
      const expr = (
        ((e3 === null) &&
          al_truthy(oinv) &&
          (al_truthy(pwfOk) || (al_truthy(invOk) && (head(st) === al_vec_ref(lp, 3n)))))
          ? xaAirOptLvMmtExpr(nth(5n, sargs), ety, kind, sc, lp, iv, fx)
          : e3
      );
      if (((expr === null) || al_truthy(xaAirOptListHasEqP(xaAirOptLvExprVecs(expr), dstop)))) {
        return null;
      } else {
        return [ety, kind, sc, lanes, dstop, didx, pwfIdx, expr];
      }
    }
  }
}

/** Index of the `pwf` header parameter named by `(pwfc-<name>)` attribute, or -1. */
export function xaAirOptLvFindPwfIdx(hps: unknown, k: bigint, attrs: unknown): unknown {
  if ((hps === null)) {
    return -1n;
  } else if (al_truthy(xaAirOptLicmTagP(attrs, ("pwfc-" + nth(0n, head(hps)))))) {
    return k;
  } else {
    return xaAirOptLvFindPwfIdx(tail(hps), al_wrap((k + 1n)), attrs);
  }
}

/**
 * Verifies that a `pwf`-guarded store block `sbid` jumps to the latch passing `(dst, 1)`, that the latch hands that
 * value (or `dst` itself) back to header parameter `didx`, and that every body block outside `dead` (the proven-dead
 * setter slow paths, xa-air-opt-lv-slow-blks) has no calls other than `rt_w1d_vec_writable`.
 */
export function xaAirOptLvPwfStoreOkP(sbid: unknown, dnm: unknown, didx: bigint, dead: unknown, lp: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const sblk = al_vec_ref(blocks, sbid);
  const sterm = xaAirBlkTerm(sblk);
  const sargs = ((sterm === null) ? null : xaAirTermArgs(sterm));
  const lbid = al_vec_ref(lp, 3n);
  const lblk = al_vec_ref(blocks, lbid);
  const lps = xaAirBlkParams(lblk);
  const la = nth(didx, al_vec_ref(lp, 6n));
  return (
    (!(sterm === null))
      ? (
        al_equal(xaAirOptLicmOpstr(xaAirTermOp(sterm)), "jump")
          ? (
            (xaListLen(sargs) === 1n)
              ? (
                al_equal(nth(1n, head(sargs)), xaAirBlkName(lblk))
                  ? (
                    (al_equal(nth(2n, head(sargs)), [[sym("var"), dnm]]) ||
                      al_equal(nth(2n, head(sargs)), [[sym("var"), dnm], [sym("imm-i"), 1n]]))
                      ? (
                        (al_equal(la, [sym("var"), dnm]) ||
                          (pairp(lps) && al_equal(la, [sym("var"), nth(0n, head(lps))])))
                          ? xaAirOptLvBodySafeMapP(al_vec_ref(lp, 2n), blocks, dead)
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

/**
 * True when every path from the header to the latch that avoids the proven-dead setter slow paths `dead` runs through
 * store block `sbid`, so the store executes on every vector iteration and a conditional store such as `(if c
 * (f64-vec-set v i x) v)` stays scalar. Any other cold block (a generic `vec-ref`, `at` or `vec-len` slow path that
 * rejoins the body) is walked like a hot one, and xa-air-opt-lv-body-safe-map-p rejects its call.
 */
export function xaAirOptLvStoreEachIterP(sbid: unknown, dead: unknown, lp: unknown, fx: unknown): unknown {
  const h = al_vec_ref(lp, 0n);
  return xaAirOptLvNoBypassP(xaAirOptLvSuccIds(h, fx), mapPut(dead, h, true), sbid, lp, fx);
}

/**
 * Worklist walk of the loop body from the header that never enters `sbid` or a block of `seen` (the visited and the
 * proven-dead ones): nil as soon as it reaches the latch (a path that skips the store), t when the worklist drains.
 */
export function xaAirOptLvNoBypassP(wl: unknown, seen: unknown, sbid: unknown, lp: unknown, fx: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else {
    const b = head(wl);
    if ((seen.has(b) || (b === sbid) || (!((al_vec_ref(lp, 1n)).has(b))))) {
      return xaAirOptLvNoBypassP(tail(wl), seen, sbid, lp, fx);
    } else if ((b === al_vec_ref(lp, 3n))) {
      return null;
    } else {
      return xaAirOptLvNoBypassP(append(xaAirOptLvSuccIds(b, fx), tail(wl)), mapPut(seen, b, true), sbid, lp, fx);
    }
  }
}

/** Block ids of the targets of block `b`'s terminator (names missing from the block index are dropped). */
export function xaAirOptLvSuccIds(b: unknown, fx: unknown): unknown {
  return xaAirOptLvRefIds(xaAirOptLoopBlkRefs(al_vec_ref(al_vec_ref(fx, 0n), b)), al_vec_ref(fx, 1n), null);
}

/** Tail-recursive block-reference to block-id mapping for xa-air-opt-lv-succ-ids. */
export function xaAirOptLvRefIds(refs: unknown, blkidx: unknown, acc: unknown): unknown {
  if ((refs === null)) {
    return acc;
  } else {
    const tid = (blkidx.get(nth(1n, head(refs))) ?? null);
    return xaAirOptLvRefIds(tail(refs), blkidx, (numberp(tid) ? cons(tid, acc) : acc));
  }
}

/**
 * True when every block in `bids` outside `dead` (the proven-dead setter slow paths, xa-air-opt-lv-slow-blks), cold
 * ones included, has no calls other than `rt_w1d_vec_writable` and no allocations: the vector loop runs none of the
 * scalar body's blocks, so a cold block that calls a raising runtime routine (a generic `vec-ref` slow path) must
 * keep the loop scalar.
 */
export function xaAirOptLvBodySafeMapP(bids: unknown, blocks: unknown, dead: unknown): unknown {
  if ((bids === null)) {
    return true;
  } else if ((dead.has(head(bids)) ||
    al_truthy(xaAirOptLvSafeMapInstsP(xaAirBlkInsts(al_vec_ref(blocks, head(bids))), 0n, al_len(xaAirBlkInsts(al_vec_ref(blocks, head(bids)))))))) {
    return xaAirOptLvBodySafeMapP(tail(bids), blocks, dead);
  } else {
    return null;
  }
}

/**
 * Map of the blocks among `bids` that are the in-place setter's own slow path for map store `st` (`(sbid . storex)`):
 * a cold `rt_fbip_<k>_vec_set` / `rt_b_<k>_vec_set` call on the stored container, after at most a boxing of the
 * value, that rejoins the store block's successor and is entered only on the failure arm of guards the vector loop
 * proves (xa-air-opt-lv-slow-guard-p). Such a block never runs in the vector range; no other block is exempt.
 */
export function xaAirOptLvSlowBlks(bids: unknown, st: unknown, lp: unknown, fx: unknown, acc: unknown): unknown {
  if ((bids === null)) {
    return acc;
  } else {
    return xaAirOptLvSlowBlks(tail(bids), st, lp, fx, (al_truthy(xaAirOptLvSlowPathP(head(bids), st, lp, fx)) ? mapPut(acc, head(bids), true) : acc));
  }
}

/** True when block id `b` is a setter slow path for map store `st` as described at xa-air-opt-lv-slow-blks. */
export function xaAirOptLvSlowPathP(b: bigint, st: unknown, lp: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const blk = al_vec_ref(blocks, b);
  const ins = xaAirBlkInsts(blk);
  const n = al_len(ins);
  const term = xaAirBlkTerm(blk);
  const sterm = xaAirBlkTerm(al_vec_ref(blocks, head(st)));
  const call = ((n > 0n) ? al_vec_ref(ins, al_wrap((n - 1n))) : null);
  const cargs = ((call === null) ? null : xaAirInstArgs(call));
  return (
    (!(b === head(st)))
      ? (
        al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold"))
          ? (
            (!(call === null))
              ? (
                al_equal(xaAirOptLicmOpstr(xaAirInstOp(call)), "call.rt")
                  ? (
                    al_truthy(xaAirOptLvSetterRtP(xaAirVCalleeName(cargs)))
                      ? (
                        al_equal(nth(1n, cargs), nth(1n, xaAirInstArgs(tail(st))))
                          ? (
                            al_truthy(xaAirOptLvBoxInstsP(ins, 0n, al_wrap((n - 1n))))
                              ? (
                                (!(term === null))
                                  ? (
                                    (!(sterm === null))
                                      ? (
                                        al_equal(xaAirOptLicmOpstr(xaAirTermOp(term)), "jump")
                                          ? (
                                            al_equal(xaAirOptLicmOpstr(xaAirTermOp(sterm)), "jump")
                                              ? (
                                                al_equal(nth(1n, head(xaAirTermArgs(term))), nth(1n, head(xaAirTermArgs(sterm))))
                                                  ? xaAirOptLvGuardedPredsP(((al_vec_ref(fx, 3n)).get(b) ?? null), xaAirBlkName(blk), st, lp, fx)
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
              )
              : null
          )
          : null
      )
      : null
  );
}

/** True when runtime routine name `cn` is a packed-vector setter (`rt_fbip_<k>_vec_set` or `rt_b_<k>_vec_set`). */
export function xaAirOptLvSetterRtP(cn: unknown): unknown {
  return (
    al_equal(cn, "rt_fbip_f64_vec_set") ||
    (
      al_equal(cn, "rt_fbip_f32_vec_set") ||
      (
        al_equal(cn, "rt_fbip_i64_vec_set") ||
        (
          al_equal(cn, "rt_fbip_i32_vec_set") ||
          (
            al_equal(cn, "rt_fbip_u8_vec_set") ||
            (
              al_equal(cn, "rt_b_f64_vec_set") ||
              (
                al_equal(cn, "rt_b_f32_vec_set") ||
                (
                  al_equal(cn, "rt_b_i64_vec_set") ||
                  (al_equal(cn, "rt_b_i32_vec_set") || al_equal(cn, "rt_b_u8_vec_set"))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** True when insts[i..n) only box the stored value (`l.alloc`, `l.store`. */
export function xaAirOptLvBoxInstsP(insts: unknown, i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy((() => {
    const op = xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(insts, i)));
    return (al_equal(op, "l.alloc") || (al_equal(op, "l.store") || al_equal(op, "l.tag")));
  })())) {
    return xaAirOptLvBoxInstsP(insts, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/**
 * True when every predecessor (ids `ps`) of the block named `bn` is a loop block ending in `(br c T bn)` with `bn`
 * only on the failure arm (passing no values) of a guard `c` the vector loop proves for map store `st`.
 */
export function xaAirOptLvGuardedPredsP(ps: unknown, bn: unknown, st: unknown, lp: unknown, fx: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else {
    const pt = xaAirBlkTerm(al_vec_ref(al_vec_ref(fx, 0n), head(ps)));
    const pa = ((pt === null) ? null : xaAirTermArgs(pt));
    if (((al_vec_ref(lp, 1n)).has(head(ps)) &&
      (!(pt === null)) &&
      al_equal(xaAirOptLicmOpstr(xaAirTermOp(pt)), "br") &&
      (xaListLen(pa) === 3n) &&
      al_truthy(xaAirOptLoopRefP(nth(1n, pa))) &&
      al_truthy(xaAirOptLoopRefP(nth(2n, pa))) &&
      (!(al_equal(nth(1n, nth(1n, pa)), bn))) &&
      al_equal(nth(1n, nth(2n, pa)), bn) &&
      (nth(2n, nth(2n, pa)) === null) &&
      al_truthy(xaAirOptLvSlowGuardP(nth(0n, pa), st, fx)))) {
      return xaAirOptLvGuardedPredsP(tail(ps), bn, st, lp, fx);
    } else {
      return null;
    }
  }
}

/**
 * True when branch condition `c` is a setter guard the vector map loop proves for store `st` on every vector
 * iteration: `sandbox != 2` and the stored container's `rt_w1d_vec_writable` probe (checked by the preheader, no call
 * in between), `index <u len(dst)` on the store index (the preheader's length check), or the stored value's byte
 * (`<=u 255`) or `i32` range test (byte xor/and/or is closed; `i32` maps replay the scalar loop on overflow and range
 * check their scalars in the preheader).
 */
export function xaAirOptLvSlowGuardP(c: unknown, st: unknown, fx: unknown): unknown {
  const sargs = xaAirInstArgs(tail(st));
  const dst = nth(1n, sargs);
  const ety = al_str(nth(1n, nth(0n, sargs)));
  const op = xaAirOptLoopDefOp(c, fx);
  const ca = xaAirOptLoopDefArgs(c, fx);
  const k = ((xaListLen(ca) === 2n) ? xaAirOptLoopImm(nth(1n, ca)) : null);
  const vt = (
    al_equal(xaAirOptLoopDefOp(nth(5n, sargs), fx), "l.trunc")
      ? nth(1n, xaAirOptLoopDefArgs(nth(5n, sargs), fx))
      : null
  );
  const w = ((xaListLen(ca) === 2n) ? nth(0n, ca) : null);
  const wa = xaAirOptLoopDefArgs(w, fx);
  if ((w === null)) {
    return null;
  } else if ((al_equal(op, "l.ne") && al_equal(k, 2n))) {
    return xaAirOptLicmSandboxTcP(xaAirOptLoopDefOp(w, fx), wa);
  } else if ((al_equal(op, "l.ne") && al_equal(k, 0n))) {
    return xaAirOptLvProbeOfP(w, dst, fx);
  } else if (al_equal(op, "l.ult")) {
    return (
      al_equal(w, nth(2n, sargs)) &&
      (
        al_equal(xaAirOptLoopDefOp(nth(1n, ca), fx), "l.load") &&
        (
          al_equal(nth(1n, xaAirOptLoopDefArgs(nth(1n, ca), fx)), dst) &&
          al_equal(xaAirOptLoopImm(nth(2n, xaAirOptLoopDefArgs(nth(1n, ca), fx))), 3n)
        )
      )
    );
  } else if ((vt === null)) {
    return null;
  } else if (al_equal(ety, "i8")) {
    return (al_equal(op, "l.ule") && (al_equal(k, 255n) && al_equal(w, vt)));
  } else if (al_equal(ety, "i32")) {
    return (
      al_equal(w, vt) &&
      (
        (al_equal(op, "l.ge") && al_equal(k, -2147483648n)) ||
        (al_equal(op, "l.le") && al_equal(k, 2147483647n))
      )
    );
  } else {
    return null;
  }
}

/** True when `w` is `(call.rt rt_w1d_vec_writable (l.sub (l.val.bits dst) 5))`, the ownership probe of container `dst`. */
export function xaAirOptLvProbeOfP(w: unknown, dst: unknown, fx: unknown): unknown {
  const wa = xaAirOptLoopDefArgs(w, fx);
  const q = ((xaListLen(wa) === 2n) ? nth(1n, wa) : null);
  const qa = xaAirOptLoopDefArgs(q, fx);
  return (
    al_equal(xaAirOptLoopDefOp(w, fx), "call.rt") &&
    (
      al_equal(xaAirVCalleeName(wa), "rt_w1d_vec_writable") &&
      (
        al_equal(xaAirOptLoopDefOp(q, fx), "l.sub") &&
        (
          al_bool((xaListLen(qa) === 2n)) &&
          (
            al_equal(xaAirOptLoopImm(nth(1n, qa)), 5n) &&
            (
              al_equal(xaAirOptLoopDefOp(nth(0n, qa), fx), "l.val.bits") &&
              al_equal(xaAirOptLoopDefArgs(nth(0n, qa), fx), [dst])
            )
          )
        )
      )
    )
  );
}

/** Tail-recursive instruction check for xa-air-opt-lv-body-safe-map-p. */
export function xaAirOptLvSafeMapInstsP(insts: unknown, i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    if ((al_eq(xaAirOptLicmOpClass(op), sym("pure")) ||
      al_truthy(xaAirOptLvCmpOpP(op)) ||
      al_equal(op, "l.load") ||
      al_equal(op, "l.loadx") ||
      al_equal(op, "l.storex") ||
      al_equal(op, "l.tc.load") ||
      (al_equal(op, "call.rt") &&
        al_equal(xaAirVCalleeName(xaAirInstArgs(ins)), "rt_w1d_vec_writable")))) {
      return xaAirOptLvSafeMapInstsP(insts, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** Collects all source vector operands referenced by a map expression `expr` (tree leaves in order for `'mmt`). */
export function xaAirOptLvExprVecs(expr: unknown): unknown {
  if (al_eq(head(expr), sym("axpy"))) {
    return [nth(1n, expr), nth(2n, expr)];
  } else if (al_eq(head(expr), sym("fused"))) {
    return xaAirOptLvFusedBases(nth(2n, expr), null);
  } else if (al_eq(head(expr), sym("mmt"))) {
    return xaAirOptLvMmtBases(xaAirOptLvMmtLeaves(nth(1n, expr), sym("vec"), null), null);
  } else {
    const l0 = nth(2n, expr);
    const l1 = nth(3n, expr);
    return append(
      (al_eq(head(l0), sym("vec")) ? [nth(1n, l0)] : null),
      (al_eq(head(l1), sym("vec")) ? [nth(1n, l1)] : null)
    );
  }
}

/** Base operands of `('vec base)` leaves vs (in reverse leaf order), prepended to acc so the result is in leaf order. */
export function xaAirOptLvMmtBases(vs: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return acc;
  } else {
    return xaAirOptLvMmtBases(tail(vs), cons(nth(1n, head(vs)), acc));
  }
}

/**
 * Materializes all source vectors and emits bounds + pointer-disjointness (`dst != src`) checks: returns `(list
 * mat-vecs conds state)` or nil.
 */
export function xaAirOptLvMatSrcs(srcs: unknown, dstBits: unknown, uhi: unknown, lp: unknown, fx: unknown, am: unknown, ms: unknown, mvs: unknown, conds: unknown): unknown {
  if ((srcs === null)) {
    return [reverse(mvs), conds, ms];
  } else {
    const r = xaAirOptLoopMat(head(srcs), lp, fx, am, ms, 0n);
    if ((r === null)) {
      return null;
    } else {
      const cl = xaAirOptLvChkLen(head(r), 3n, uhi, tail(r), fx);
      const sb = xaAirOptLoopEmit(tail(cl), "lv_sb", "i64", "l.val.bits", [head(r)], fx);
      const cd = xaAirOptLoopEmit(tail(sb), "lv_dj", "b1", "l.ne", [dstBits, head(sb)], fx);
      return xaAirOptLvMatSrcs(tail(srcs), dstBits, uhi, lp, fx, am, tail(cd), cons(head(r), mvs), cons(head(cl), cons(head(cd), conds)));
    }
  }
}

/** Emits FBIP writability checks (`sandbox != 2` and `rt_w1d_vec_writable`) when `didx >= 0`: returns `(conds . state)`. */
export function xaAirOptLvMapWrChks(didx: bigint, mdst: unknown, ms: unknown, fx: unknown, conds: unknown): unknown {
  if ((didx < 0n)) {
    return cons(conds, ms);
  } else {
    const sb = xaAirOptLoopEmit(
      ms,
      "lv_sb",
      "i64",
      "l.tc.load",
      [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
      fx
    );
    const csb = xaAirOptLoopEmit(tail(sb), "lv_ns", "b1", "l.ne", [head(sb), [sym("imm-i"), 2n]], fx);
    const db0 = xaAirOptLoopEmit(tail(csb), "lv_d0", "i64", "l.val.bits", [mdst], fx);
    const dp = xaAirOptLoopEmit(tail(db0), "lv_dp", "i64", "l.sub", [head(db0), [sym("imm-i"), 5n]], fx);
    const wr = xaAirOptLoopEmit(
      tail(dp),
      "lv_wr",
      "i64",
      "call.rt",
      [[sym("imm-sym"), "rt_w1d_vec_writable"], head(dp)],
      fx
    );
    const cwr = xaAirOptLoopEmit(tail(wr), "lv_cw", "b1", "l.ne", [head(wr), [sym("imm-i"), 0n]], fx);
    return cons(cons(head(csb), cons(head(cwr), conds)), tail(cwr));
  }
}

/** Emits the 128-bit SIMD elementwise map loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil. */
export function xaAirOptLvEmitMap(fn: unknown, fx: unknown, lp: unknown, iv: unknown, spec: unknown): unknown {
  const dk = xaAirOptLoopDisp(lp, fx, new Map());
  const am = al_vec_ref(dk, 2n);
  const lanes = al_vec_ref(spec, 3n);
  const pr = xaAirOptLvPreRange(lp, iv, fx, dk, lanes);
  const didx = al_vec_ref(spec, 5n);
  const mdst = ((pr === null) ? null : ((didx >= 0n) ? cons((am.get(nth(1n, al_vec_ref(spec, 4n))) ?? null), al_vec_ref(pr, 4n)) : xaAirOptLoopMat(al_vec_ref(spec, 4n), lp, fx, am, al_vec_ref(pr, 4n), 0n)));
  if ((mdst === null)) {
    return null;
  } else {
    const wc = xaAirOptLvMapWrChks(didx, head(mdst), tail(mdst), fx, al_vec_ref(pr, 0n));
    const cdl = xaAirOptLvChkLen(head(mdst), 3n, al_vec_ref(pr, 3n), tail(wc), fx);
    const db = xaAirOptLoopEmit(tail(cdl), "lv_db", "i64", "l.val.bits", [head(mdst)], fx);
    const sr = xaAirOptLvMatSrcs(xaAirOptLvExprVecs(al_vec_ref(spec, 7n)), head(db), al_vec_ref(pr, 3n), lp, fx, am, tail(db), null, cons(head(cdl), head(wc)));
    if ((sr === null)) {
      return null;
    } else if (al_eq(head(al_vec_ref(spec, 7n)), sym("mmt"))) {
      return xaAirOptLvEmitMmtBuild(fn, fx, lp, iv, spec, dk, pr, head(mdst), nth(0n, sr), nth(1n, sr), nth(2n, sr));
    } else {
      return xaAirOptLvEmitMapBuild(fn, fx, lp, iv, spec, dk, pr, head(mdst), nth(0n, sr), nth(1n, sr), nth(2n, sr));
    }
  }
}

/**
 * Prepares and broadcasts a scalar operand for a map expression, adding exact-f32 or i32-range preheader guards:
 * returns `(list vsc conds state)` or nil.
 */
export function xaAirOptLvMapPrepSc(ety: unknown, vty: unknown, expr: unknown, lp: unknown, fx: unknown, am: unknown, conds: unknown, ms: unknown): unknown {
  const sv = xaAirOptLvMapScVal(ety, expr, lp, fx, am, conds, ms);
  if ((sv === null)) {
    return null;
  } else if ((nth(0n, sv) === null)) {
    return sv;
  } else {
    const vsc = xaAirOptLoopEmit(
      nth(2n, sv),
      "lv_vs",
      vty,
      "v.broadcast",
      [[sym("imm-type"), vty], nth(0n, sv)],
      fx
    );
    return [head(vsc), nth(1n, sv), tail(vsc)];
  }
}

/**
 * The loop-invariant scalar operand of map expression `expr` (an axpy multiplier or a `('sc op tag-p)` leaf)
 * materialized in the preheader as the lane value every width broadcasts: an `f32` lane takes the scalar narrowed to
 * `f32` (guarded by an exact round trip, so the scalar op is the lane op), an `i32` lane the untagged scalar (guarded
 * to the `i32` range, or to 16 bits for a multiply), any other lane the scalar itself. Returns `(list scalar-or-nil
 * conds state)`, the guards consed onto `conds`, or nil when it cannot be materialized.
 */
export function xaAirOptLvMapScVal(ety: unknown, expr: unknown, lp: unknown, fx: unknown, am: unknown, conds: unknown, ms: unknown): unknown {
  const scInfo = (al_eq(head(expr), sym("axpy")) ? [nth(3n, expr), null] : (al_eq(head(nth(2n, expr)), sym("sc")) ? [nth(1n, nth(2n, expr)), nth(2n, nth(2n, expr))] : (al_eq(head(nth(3n, expr)), sym("sc")) ? [nth(1n, nth(3n, expr)), nth(2n, nth(3n, expr))] : null)));
  const msc = ((scInfo === null) ? null : xaAirOptLoopMat(nth(0n, scInfo), lp, fx, am, ms, 0n));
  if ((scInfo === null)) {
    return [null, conds, ms];
  } else if ((msc === null)) {
    return null;
  } else if (al_equal(ety, "f32")) {
    const f32s = xaAirOptLoopEmit(tail(msc), "lv_sf", "f32", "l.cvt.f32.f64", [head(msc)], fx);
    const f64b = xaAirOptLoopEmit(tail(f32s), "lv_sb", "f64", "l.cvt.f64.f32", [head(f32s)], fx);
    const ceq = xaAirOptLoopEmit(
      tail(f64b),
      "lv_se",
      "b1",
      "l.fcmp",
      [[sym("imm-sym"), "oeq"], head(f64b), head(msc)],
      fx
    );
    return [head(f32s), cons(head(ceq), conds), tail(ceq)];
  } else if (al_equal(ety, "i32")) {
    const tagP = nth(1n, scInfo);
    const su = (
      al_truthy(tagP)
        ? xaAirOptLoopEmit(tail(msc), "lv_su", "i64", "l.sar", [head(msc), [sym("imm-i"), 3n]], fx)
        : msc
    );
    const mulP = (al_eq(head(expr), sym("bin")) && al_equal(nth(1n, expr), "v.mul"));
    const lo = (al_truthy(mulP) ? -32768n : -2147483648n);
    const hi = (al_truthy(mulP) ? 32767n : 2147483647n);
    const cge = xaAirOptLoopEmit(tail(su), "lv_s1", "b1", "l.ge", [head(su), [sym("imm-i"), lo]], fx);
    const cle = xaAirOptLoopEmit(tail(cge), "lv_s2", "b1", "l.le", [head(su), [sym("imm-i"), hi]], fx);
    return [head(su), cons(head(cge), cons(head(cle), conds)), tail(cle)];
  } else if (al_equal(ety, "i8")) {
    const tagP = nth(1n, scInfo);
    const tl = (
      al_truthy(tagP)
        ? xaAirOptLoopEmit(tail(msc), "lv_tl", "i64", "l.and", [head(msc), [sym("imm-i"), 7n]], fx)
        : null
    );
    const ct = (
      al_truthy(tagP)
        ? xaAirOptLoopEmit(tail(tl), "lv_tf", "b1", "l.eq", [head(tl), [sym("imm-i"), 0n]], fx)
        : null
    );
    const su = (
      al_truthy(tagP)
        ? xaAirOptLoopEmit(tail(ct), "lv_su", "i64", "l.sar", [head(msc), [sym("imm-i"), 3n]], fx)
        : msc
    );
    const cs0 = (al_truthy(tagP) ? cons(head(ct), conds) : conds);
    const wrapP = (al_eq(head(expr), sym("bin")) && al_equal(nth(1n, expr), "v.add"));
    if (al_truthy(wrapP)) {
      return [head(su), cs0, tail(su)];
    } else {
      const cu = xaAirOptLoopEmit(tail(su), "lv_s8", "b1", "l.ult", [head(su), [sym("imm-i"), 256n]], fx);
      return [head(su), cons(head(cu), cs0), tail(cu)];
    }
  } else {
    return [head(msc), conds, tail(msc)];
  }
}

/** Returns the `i32` overflow tracking kind for a map (`'add`, `'sub`, `'mul`), or nil when no overflow check is needed. */
export function xaAirOptLvMapOvfKind(ety: unknown, expr: unknown): unknown {
  if ((al_equal(ety, "i32") && al_eq(head(expr), sym("bin")))) {
    if (al_equal(nth(1n, expr), "v.add")) {
      return sym("add");
    } else if (al_equal(nth(1n, expr), "v.sub")) {
      return sym("sub");
    } else if (al_equal(nth(1n, expr), "v.mul")) {
      return sym("mul");
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Builds the `v_ovf` exit check block for `i32-vec` add/sub/mul maps: jumps to scalar remainder `H(hvs)` on ok or
 * replays scalar `H(dps)` if any lane overflowed (or exceeded 16-bit safe mul range).
 */
export function xaAirOptLvMapOvfExit(veNm: unknown, lp: unknown, dps: unknown, ovfKind: unknown, fx: unknown, taken: unknown): unknown {
  const hps = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
  const r = xaAirOptLoopNameVals(hps, fx, new Map(), taken);
  const eps0 = xaAirOptLoopRenParams(hps, head(r), null);
  const hvs = xaAirOptLoopParamVars(eps0, null);
  const voN = xaAirOptLicmFresh("lv_eo", "_", 0n, al_vec_ref(fx, 2n), tail(r));
  const epx = [[voN, [sym("vec"), "i32", 4n]]];
  const ms0 = xaAirOptLoopMs(mapPut(tail(r), voN, true));
  const oo = xaAirOptLvRed4I32([sym("var"), voN], "l.or", ms0, fx);
  const mask = (al_eq(ovfKind, sym("mul")) ? -65536n : -2147483648n);
  const om = xaAirOptLoopEmit(tail(oo), "lv_om", "i64", "l.and", [head(oo), [sym("imm-i"), mask]], fx);
  const ok = xaAirOptLoopEmit(tail(om), "lv_ok", "b1", "l.eq", [head(om), [sym("imm-i"), 0n]], fx);
  return xaAirMkBlk(
    -1n,
    veNm,
    append(eps0, epx),
    xaAirListToVec(reverse(al_vec_ref(tail(ok), 0n))),
    xaAirMkTerm(
      "br",
      [head(ok), [sym("blk-ref"), al_vec_ref(lp, 5n), hvs], [sym("blk-ref"), al_vec_ref(lp, 5n), dps]],
      null,
      null
    ),
    null
  );
}

/**
 * Second half of xa-air-opt-lv-emit-map: a map that also runs on 256-bit vectors (xa-air-opt-lv-map-wide) goes to
 * xa-air-opt-lv-emit-map-dual; otherwise broadcasts any scalar operand and builds `vhdr`, `vbody`, optional `vexit`,
 * and `dblk`.
 */
export function xaAirOptLvEmitMapBuild(fn: unknown, fx: unknown, lp: unknown, iv: unknown, spec: unknown, dk: unknown, pr: unknown, mdst: unknown, msrcs: unknown, conds: unknown, ms: unknown): unknown {
  if ((xaAirOptLvMapWide(spec) > 0n)) {
    return xaAirOptLvEmitMapDual(fn, fx, lp, iv, spec, dk, pr, mdst, msrcs, conds, ms);
  } else {
    return xaAirOptLvEmitMapW2(fn, fx, lp, iv, spec, dk, pr, mdst, msrcs, conds, ms);
  }
}

/**
 * Lanes of the 256-bit arm of a family 3 map, or 0 for a 128-bit-only map: every lane of the vector op must be
 * exactly the scalar op and have a register-resident AVX2 form (xa-be-x64-v-binop-opc). `f64` takes 4 lanes for an
 * add, sub, mul, div, axpy or fused FMA (`l.fmsub` and `min`/`max` keep the 2-lane form), `f32` 8 lanes for an add or
 * mul (vaddps / vmulps, each lane correctly rounded like the scalar op it replaces), `i64` 4 lanes for a wrapping
 * add, xor or or, and `i32` 8 or `i8` 32 lanes for an xor or or. An `i32` add, sub or mul, whose overflow tracking
 * needs per-lane AND and SUB forms, keeps the 128-bit loop.
 */
export function xaAirOptLvMapWide(spec: unknown): unknown {
  const ety = al_vec_ref(spec, 0n);
  const expr = al_vec_ref(spec, 7n);
  const vop = (al_eq(head(expr), sym("bin")) ? nth(1n, expr) : "");
  const bitsP = (al_equal(vop, "v.xor") || al_equal(vop, "v.or"));
  if (al_equal(ety, "f64")) {
    if ((al_eq(head(expr), sym("axpy")) ||
      (al_eq(head(expr), sym("fused")) && al_equal(nth(1n, expr), "l.fma")) ||
      al_equal(vop, "v.add") ||
      al_equal(vop, "v.sub") ||
      al_equal(vop, "v.mul") ||
      al_equal(vop, "v.div"))) {
      return 4n;
    } else {
      return 0n;
    }
  } else if (al_equal(ety, "f32")) {
    if ((al_equal(vop, "v.add") || al_equal(vop, "v.mul"))) {
      return 8n;
    } else {
      return 0n;
    }
  } else if (al_equal(ety, "i64")) {
    if ((al_truthy(bitsP) || al_equal(vop, "v.add"))) {
      return 4n;
    } else {
      return 0n;
    }
  } else if (al_equal(ety, "i32")) {
    if (al_truthy(bitsP)) {
      return 8n;
    } else {
      return 0n;
    }
  } else if (al_equal(ety, "i8")) {
    if (al_truthy(bitsP)) {
      return 32n;
    } else {
      return 0n;
    }
  } else {
    return 0n;
  }
}

/** Materialize each invariant scalar leaf of a fused FMA expression once in the dispatch block. */
// local
function xaAirOptLvFusedMat(ls: unknown, lp: unknown, fx: unknown, am: unknown, ms: unknown, acc: unknown): unknown {
  if ((ls === null)) {
    return cons(reverse(acc), ms);
  } else if (al_eq(head(head(ls)), sym("vec"))) {
    return xaAirOptLvFusedMat(tail(ls), lp, fx, am, ms, cons(null, acc));
  } else {
    const r = xaAirOptLoopMat(nth(1n, head(ls)), lp, fx, am, ms, 0n);
    if ((r === null)) {
      return null;
    } else {
      return xaAirOptLvFusedMat(tail(ls), lp, fx, am, tail(r), cons(head(r), acc));
    }
  }
}

/** Broadcast each materialized scalar of a fused FMA expression at width `vty` in an arm preheader. */
// local
function xaAirOptLvFusedBcast(scs: unknown, vty: unknown, ms: unknown, fx: unknown, acc: unknown): unknown {
  if ((scs === null)) {
    return cons(reverse(acc), ms);
  } else if ((head(scs) === null)) {
    return xaAirOptLvFusedBcast(tail(scs), vty, ms, fx, cons(null, acc));
  } else {
    const b = xaAirOptLoopEmit(ms, "lv_vs", vty, "v.broadcast", [[sym("imm-type"), vty], head(scs)], fx);
    return xaAirOptLvFusedBcast(tail(scs), vty, tail(b), fx, cons(head(b), acc));
  }
}

/**
 * One arm of a dual-width map at `w` lanes: the vector header `X <= lim` (exit redirected to the `v.zeroupper` block
 * `vz-nm` when given), a preheader `pre-nm` broadcasting the prepared scalar `msc` (nil: none, see
 * xa-air-opt-lv-map-sc-val) at that width, and the map body. Returns (list vhdr-blk pre-blk body-blk vh-name taken
 * hvars).
 */
export function xaAirOptLvMapArm(fx: unknown, lp: unknown, iv: unknown, spec: unknown, w: bigint, lim: unknown, msc: unknown, mdst: unknown, msrcs: unknown, preNm: unknown, vbNm: unknown, vzNm: unknown, vhArgs: unknown, taken: unknown): unknown {
  const vty = [sym("vec"), al_vec_ref(spec, 0n), w];
  const vh = xaAirOptLvMkVhdr(lp, iv, fx, lim, null, vbNm, null, taken);
  const bc = (al_eq(head(al_vec_ref(spec, 7n)), sym("fused")) ? xaAirOptLvFusedBcast(msc, vty, xaAirOptLoopMs(nth(5n, vh)), fx, null) : ((msc === null) ? cons(null, xaAirOptLoopMs(nth(5n, vh))) : xaAirOptLoopEmit(
    xaAirOptLoopMs(nth(5n, vh)),
    "lv_vs",
    vty,
    "v.broadcast",
    [[sym("imm-type"), vty], msc],
    fx
  )));
  const spw = [
    al_vec_ref(spec, 0n),
    al_vec_ref(spec, 1n),
    al_vec_ref(spec, 2n),
    w,
    al_vec_ref(spec, 4n),
    al_vec_ref(spec, 5n),
    al_vec_ref(spec, 6n),
    al_vec_ref(spec, 7n)
  ];
  const body = xaAirOptLvMapBody(vbNm, nth(1n, vh), nth(2n, vh), nth(3n, vh), nth(4n, vh), mdst, msrcs, head(bc), null, null, iv, spw, vty, fx, al_vec_ref(tail(bc), 1n));
  return [
    ((vzNm === null) ? nth(0n, vh) : xaAirOptLvAvx2Hexit(nth(0n, vh), vzNm)),
    xaAirMkBlk(
      -1n,
      preNm,
      null,
      xaAirListToVec(reverse(al_vec_ref(tail(bc), 0n))),
      xaAirOptLoopJump([sym("blk-ref"), nth(1n, vh), vhArgs]),
      null
    ),
    head(body),
    nth(1n, vh),
    tail(body),
    nth(2n, vh)
  ];
}

/**
 * Dual-width elementwise map: the dispatch of xa-air-opt-lv-emit-map (bounds, writability and disjointness) also
 * prepares the scalar operand once (xa-air-opt-lv-map-sc-val, its guards joining the dispatch conditions) and the
 * wide limit L - W step for the W = xa-air-opt-lv-map-wide lanes (exact: the 128-bit conditions give L >= W/2 step >=
 * 0), then an `lv-avx2` select (xa-air-opt-lv-avx2-sel) picks the W-lane loop (its broadcast in its own preheader,
 * exit through `v.zeroupper`) or the 128-bit loop; both leave fewer than one vector of iterations to the original
 * scalar loop. Returns (new-fn . (vh2-name vh4-name)) or nil.
 */
export function xaAirOptLvEmitMapDual(fn: unknown, fx: unknown, lp: unknown, iv: unknown, spec: unknown, dk: unknown, pr: unknown, mdst: unknown, msrcs: unknown, conds: unknown, ms: unknown): unknown {
  const expr = al_vec_ref(spec, 7n);
  const scv = (
    al_eq(head(expr), sym("fused"))
      ? (() => {
        const fm = xaAirOptLvFusedMat(nth(2n, expr), lp, fx, al_vec_ref(dk, 2n), ms, null);
        if ((fm === null)) {
          return null;
        } else {
          return [head(fm), conds, tail(fm)];
        }
      })()
      : xaAirOptLvMapScVal(al_vec_ref(spec, 0n), expr, lp, fx, al_vec_ref(dk, 2n), conds, ms)
  );
  const wide = xaAirOptLvMapWide(spec);
  if ((scv === null)) {
    return null;
  } else {
    const l4 = xaAirOptLoopEmit(
      nth(2n, scv),
      "lv_v4",
      "i64",
      "l.sub",
      [al_vec_ref(pr, 2n), [sym("imm-i"), al_wrap((wide * al_vec_ref(iv, 5n)))]],
      fx
    );
    const all = xaAirOptLoopAll(nth(1n, scv), tail(l4), fx);
    const nm = xaAirOptLvUDualNames(lp, fx, al_vec_ref(tail(all), 1n));
    const dps = xaAirOptLoopParamVars(al_vec_ref(dk, 1n), null);
    const pwfIdx = al_vec_ref(spec, 6n);
    const vhArgs = ((pwfIdx >= 0n) ? xaAirOptLvSetNth(dps, pwfIdx, [sym("imm-i"), 1n], 0n, null) : dps);
    const arm2 = xaAirOptLvMapArm(fx, lp, iv, spec, al_vec_ref(spec, 3n), al_vec_ref(pr, 1n), nth(0n, scv), mdst, msrcs, al_vec_ref(nm, 3n), al_vec_ref(nm, 5n), null, vhArgs, al_vec_ref(nm, 7n));
    const arm4 = xaAirOptLvMapArm(fx, lp, iv, spec, wide, head(l4), nth(0n, scv), mdst, msrcs, al_vec_ref(nm, 2n), al_vec_ref(nm, 4n), al_vec_ref(nm, 6n), vhArgs, nth(4n, arm2));
    const sel = xaAirOptLvAvx2Sel(al_vec_ref(nm, 1n), al_vec_ref(nm, 2n), al_vec_ref(nm, 3n), nth(4n, arm4), fx);
    const dblk = xaAirOptLoopDispBlk(
      dk,
      tail(all),
      xaAirMkTerm(
        "br",
        [head(all), [sym("blk-ref"), al_vec_ref(nm, 1n), null], [sym("blk-ref"), al_vec_ref(lp, 5n), dps]],
        null,
        null
      )
    );
    const vz = xaAirOptLvAvx2Vz(al_vec_ref(nm, 6n), al_vec_ref(lp, 5n), nth(5n, arm4));
    return cons(
      xaAirOptLvAvx2Eff(xaAirOptLoopAssemble(
        fn,
        fx,
        lp,
        new Map(),
        [
          dblk,
          head(sel),
          nth(1n, arm4),
          nth(0n, arm4),
          nth(2n, arm4),
          vz,
          nth(1n, arm2),
          nth(0n, arm2),
          nth(2n, arm2)
        ],
        al_vec_ref(dk, 0n)
      )),
      [nth(3n, arm2), nth(3n, arm4)]
    );
  }
}

/**
 * The 2-lane (or single-width) map build of xa-air-opt-lv-emit-map-build: broadcasts any scalar operand, builds
 * `vhdr`, `vbody`, optional `vexit`, and `dblk`.
 */
export function xaAirOptLvEmitMapW2(fn: unknown, fx: unknown, lp: unknown, iv: unknown, spec: unknown, dk: unknown, pr: unknown, mdst: unknown, msrcs: unknown, conds: unknown, ms: unknown): unknown {
  const ety = al_vec_ref(spec, 0n);
  const lanes = al_vec_ref(spec, 3n);
  const vty = [sym("vec"), ety, lanes];
  const expr = al_vec_ref(spec, 7n);
  const ovfK = xaAirOptLvMapOvfKind(ety, expr);
  const scp = (
    al_eq(head(expr), sym("fused"))
      ? xaAirOptLvFusedBroadcasts(nth(2n, expr), vty, lp, fx, al_vec_ref(dk, 2n), conds, ms, null)
      : xaAirOptLvMapPrepSc(ety, vty, expr, lp, fx, al_vec_ref(dk, 2n), conds, ms)
  );
  if ((scp === null)) {
    return null;
  } else {
    const vsc = nth(0n, scp);
    const vz = (
      (!(ovfK === null))
        ? xaAirOptLoopEmit(
          nth(2n, scp),
          "lv_vz",
          vty,
          "v.broadcast",
          [[sym("imm-type"), vty], [sym("imm-i"), 0n]],
          fx
        )
        : cons(null, nth(2n, scp))
    );
    const vb = (
      al_eq(ovfK, sym("mul"))
        ? xaAirOptLoopEmit(
          tail(vz),
          "lv_vm",
          vty,
          "v.broadcast",
          [[sym("imm-type"), vty], [sym("imm-i"), 32768n]],
          fx
        )
        : cons(null, tail(vz))
    );
    const all = xaAirOptLoopAll(nth(1n, scp), tail(vb), fx);
    const tk0 = al_vec_ref(tail(all), 1n);
    const vbNm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_vb", 0n, al_vec_ref(fx, 1n), tk0);
    const veNm = (
      (!(ovfK === null))
        ? xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_ve", 0n, al_vec_ref(fx, 1n), mapPut(tk0, vbNm, true))
        : null
    );
    const tk1 = ((!(ovfK === null)) ? mapPut(mapPut(tk0, vbNm, true), veNm, true) : mapPut(tk0, vbNm, true));
    const voNm = ((!(ovfK === null)) ? xaAirOptLicmFresh("lv_vo", "_", 0n, al_vec_ref(fx, 2n), tk1) : null);
    const eps = ((!(ovfK === null)) ? [[voNm, vty]] : null);
    const tk2 = ((!(ovfK === null)) ? mapPut(tk1, voNm, true) : tk1);
    const vh = xaAirOptLvMkVhdr(lp, iv, fx, al_vec_ref(pr, 1n), eps, vbNm, veNm, tk2);
    const vbodyR = xaAirOptLvMapBody(vbNm, nth(1n, vh), nth(2n, vh), nth(3n, vh), nth(4n, vh), mdst, msrcs, vsc, head(vb), ovfK, iv, spec, vty, fx, nth(5n, vh));
    const dps = xaAirOptLoopParamVars(al_vec_ref(dk, 1n), null);
    const pwfIdx = al_vec_ref(spec, 6n);
    const vhArgs0 = ((pwfIdx >= 0n) ? xaAirOptLvSetNth(dps, pwfIdx, [sym("imm-i"), 1n], 0n, null) : dps);
    const vhArgs = ((!(ovfK === null)) ? append(vhArgs0, [head(vz)]) : vhArgs0);
    const dterm = xaAirMkTerm(
      "br",
      [head(all), [sym("blk-ref"), nth(1n, vh), vhArgs], [sym("blk-ref"), al_vec_ref(lp, 5n), dps]],
      null,
      null
    );
    const dblk = xaAirOptLoopDispBlk(dk, tail(all), dterm);
    const newBlks = (
      (!(ovfK === null))
        ? [dblk, nth(0n, vh), head(vbodyR), xaAirOptLvMapOvfExit(veNm, lp, dps, ovfK, fx, tail(vbodyR))]
        : [dblk, nth(0n, vh), head(vbodyR)]
    );
    return cons(xaAirOptLoopAssemble(fn, fx, lp, new Map(), newBlks, al_vec_ref(dk, 0n)), nth(1n, vh));
  }
}

/** Materialize each invariant fused operand once, leaving a nil slot for each vector load. */
export function xaAirOptLvFusedBroadcasts(ls: unknown, vty: unknown, lp: unknown, fx: unknown, am: unknown, conds: unknown, ms: unknown, acc: unknown): unknown {
  if ((ls === null)) {
    return [reverse(acc), conds, ms];
  } else if (al_eq(head(head(ls)), sym("vec"))) {
    return xaAirOptLvFusedBroadcasts(tail(ls), vty, lp, fx, am, conds, ms, cons(null, acc));
  } else {
    const r = xaAirOptLoopMat(nth(1n, head(ls)), lp, fx, am, ms, 0n);
    if ((r === null)) {
      return null;
    } else {
      const b = xaAirOptLoopEmit(tail(r), "lv_vs", vty, "v.broadcast", [[sym("imm-type"), vty], head(r)], fx);
      return xaAirOptLvFusedBroadcasts(tail(ls), vty, lp, fx, am, conds, tail(b), cons(head(b), acc));
    }
  }
}

/** Multiply peeled lanes by +1 before fusion to preserve the scalar conversions' NaN quieting order. */
// local
function xaAirOptLvFusedQuiet(r: unknown, vty: unknown, fx: unknown): unknown {
  const one = xaAirOptLoopEmit(
    tail(r),
    "lv_f1",
    vty,
    "v.broadcast",
    [[sym("imm-type"), vty], [sym("imm-f"), "1.0"]],
    fx
  );
  return xaAirOptLoopEmit(tail(one), "lv_fq", vty, "v.mul", [head(r), head(one)], fx);
}

/** Assemble ordered FMA operands from vector loads and preheader broadcasts. */
export function xaAirOptLvFusedLoads(srcs: unknown, scs: unknown, leaves: unknown, off: unknown, vty: unknown, ms: unknown, fx: unknown, acc: unknown): unknown {
  if ((scs === null)) {
    return cons(reverse(acc), ms);
  } else if (al_truthy(head(scs))) {
    return xaAirOptLvFusedLoads(srcs, tail(scs), tail(leaves), off, vty, ms, fx, cons(head(scs), acc));
  } else {
    const r = xaAirOptLoopEmit(ms, "lv_fl", vty, "v.load", [[sym("imm-type"), vty], head(srcs), off], fx);
    const q = (al_truthy(nth(2n, head(leaves))) ? xaAirOptLvFusedQuiet(r, vty, fx) : r);
    return xaAirOptLvFusedLoads(tail(srcs), tail(scs), tail(leaves), off, vty, tail(q), fx, cons(head(q), acc));
  }
}

/** Lower a fused negative product per lane: no portable vector FMSUB, and negating a multiplicand changes NaN bits. */
export function xaAirOptLvFmsubStores(args: unknown, dst: unknown, off: unknown, vty: unknown, k: bigint, ms: unknown, fx: unknown): unknown {
  if ((k === nth(2n, vty))) {
    return ms;
  } else {
    const ety = nth(1n, vty);
    const ty = [sym("imm-type"), ety];
    const ix = [sym("imm-i"), k];
    const a = xaAirOptLoopEmit(ms, "lv_fa", ety, "v.extract", [ty, nth(0n, args), ix], fx);
    const b = xaAirOptLoopEmit(tail(a), "lv_fb", ety, "v.extract", [ty, nth(1n, args), ix], fx);
    const c = xaAirOptLoopEmit(tail(b), "lv_fc", ety, "v.extract", [ty, nth(2n, args), ix], fx);
    const r = xaAirOptLoopEmit(tail(c), "lv_fs", ety, "l.fmsub", [head(a), head(b), head(c)], fx);
    const delta = al_wrap((k * (al_equal(ety, "f64") ? 8n : 4n)));
    const st = xaAirMkInst(
      null,
      "l.storex",
      [ty, dst, off, [sym("imm-i"), 1n], [sym("imm-i"), delta], head(r)],
      null,
      null,
      null
    );
    const m = tail(r);
    return xaAirOptLvFmsubStores(args, dst, off, vty, al_wrap((k + 1n)), [cons(st, al_vec_ref(m, 0n)), al_vec_ref(m, 1n), al_vec_ref(m, 2n)], fx);
  }
}

/** Emit a fused map body after alias and bounds proofs, without changing the scalar epilogue. */
export function xaAirOptLvFusedMapStore(expr: unknown, msrcs: unknown, vsc: unknown, mdst: unknown, off: unknown, vty: unknown, fx: unknown): unknown {
  const r = xaAirOptLvFusedLoads(msrcs, vsc, nth(2n, expr), head(off), vty, tail(off), fx, null);
  if (al_equal(nth(1n, expr), "l.fmsub")) {
    return xaAirOptLvFmsubStores(head(r), mdst, head(off), vty, 0n, tail(r), fx);
  } else {
    const v = xaAirOptLoopEmit(tail(r), "lv_fm", vty, "v.fma", head(r), fx);
    const st = xaAirMkInst(null, "v.store", [[sym("imm-type"), vty], mdst, head(off), head(v)], null, null, null);
    const m = tail(v);
    return [cons(st, al_vec_ref(m, 0n)), al_vec_ref(m, 1n), al_vec_ref(m, 2n)];
  }
}

/** Updates `v_ovf` in `i32-vec` add/sub/mul map bodies: returns `(vo2 . state)`. */
export function xaAirOptLvMapOvfStep(ovfK: unknown, vo: unknown, o0: unknown, o1: unknown, res: unknown, v32k: unknown, vty: unknown, ms: unknown, fx: unknown): unknown {
  if (al_eq(ovfK, sym("add"))) {
    const x0 = xaAirOptLoopEmit(ms, "lv_x0", vty, "v.xor", [o0, res], fx);
    const x1 = xaAirOptLoopEmit(tail(x0), "lv_x1", vty, "v.xor", [o1, res], fx);
    const an = xaAirOptLoopEmit(tail(x1), "lv_oa", vty, "v.and", [head(x0), head(x1)], fx);
    return xaAirOptLoopEmit(tail(an), "lv_vo", vty, "v.or", [vo, head(an)], fx);
  } else if (al_eq(ovfK, sym("sub"))) {
    const x0 = xaAirOptLoopEmit(ms, "lv_x0", vty, "v.xor", [o0, o1], fx);
    const x1 = xaAirOptLoopEmit(tail(x0), "lv_x1", vty, "v.xor", [o0, res], fx);
    const an = xaAirOptLoopEmit(tail(x1), "lv_oa", vty, "v.and", [head(x0), head(x1)], fx);
    return xaAirOptLoopEmit(tail(an), "lv_vo", vty, "v.or", [vo, head(an)], fx);
  } else {
    const b0 = xaAirOptLoopEmit(ms, "lv_b0", vty, "v.add", [o0, v32k], fx);
    const b1 = xaAirOptLoopEmit(tail(b0), "lv_b1", vty, "v.add", [o1, v32k], fx);
    const or0 = xaAirOptLoopEmit(tail(b1), "lv_or", vty, "v.or", [head(b0), head(b1)], fx);
    return xaAirOptLoopEmit(tail(or0), "lv_vo", vty, "v.or", [vo, head(or0)], fx);
  }
}

/** Builds the 128-bit SIMD elementwise map body block: returns `(blk . taken)`. */
export function xaAirOptLvMapBody(vbNm: unknown, vhNm: unknown, hvars: unknown, evars: unknown, xv: unknown, mdst: unknown, msrcs: unknown, vsc: unknown, v32k: unknown, ovfK: unknown, iv: unknown, spec: unknown, vty: unknown, fx: unknown, taken: unknown): unknown {
  const ms0 = xaAirOptLoopMs(taken);
  const sc = al_vec_ref(spec, 2n);
  const lanes = al_vec_ref(spec, 3n);
  const off = xaAirOptLvByteOff(xv, iv, sc, 11n, ms0, fx);
  const expr = al_vec_ref(spec, 7n);
  const comp = (al_eq(head(expr), sym("fused")) ? null : (al_eq(head(expr), sym("axpy")) ? (() => {
    const la = xaAirOptLoopEmit(
      tail(off),
      "lv_la",
      vty,
      "v.load",
      [[sym("imm-type"), vty], nth(0n, msrcs), head(off)],
      fx
    );
    const lb = xaAirOptLoopEmit(
      tail(la),
      "lv_lb",
      vty,
      "v.load",
      [[sym("imm-type"), vty], nth(1n, msrcs), head(off)],
      fx
    );
    const margs = (al_truthy(nth(4n, expr)) ? [vsc, head(la)] : [head(la), vsc]);
    const mp = xaAirOptLoopEmit(tail(lb), "lv_mp", vty, "v.mul", margs, fx);
    const aargs = (al_truthy(nth(5n, expr)) ? [head(lb), head(mp)] : [head(mp), head(lb)]);
    const ad = xaAirOptLoopEmit(tail(mp), "lv_ad", vty, "v.add", aargs, fx);
    return [head(ad), head(la), head(lb), tail(ad)];
  })() : (() => {
    const l0 = nth(2n, expr);
    const l1 = nth(3n, expr);
    const o0 = (
      al_eq(head(l0), sym("vec"))
        ? xaAirOptLoopEmit(
          tail(off),
          "lv_la",
          vty,
          "v.load",
          [[sym("imm-type"), vty], nth(0n, msrcs), head(off)],
          fx
        )
        : cons(vsc, tail(off))
    );
    const s1 = (al_eq(head(l0), sym("vec")) ? nth(1n, msrcs) : nth(0n, msrcs));
    const o1 = (
      al_eq(head(l1), sym("vec"))
        ? xaAirOptLoopEmit(tail(o0), "lv_lb", vty, "v.load", [[sym("imm-type"), vty], s1, head(off)], fx)
        : cons(vsc, tail(o0))
    );
    const vr = xaAirOptLoopEmit(tail(o1), "lv_vr", vty, nth(1n, expr), [head(o0), head(o1)], fx);
    return [head(vr), head(o0), head(o1), tail(vr)];
  })()));
  const ms1 = (
    (comp === null)
      ? xaAirOptLvFusedMapStore(expr, msrcs, vsc, mdst, off, vty, fx)
      : (() => {
        const stIns = xaAirMkInst(
          null,
          "v.store",
          [[sym("imm-type"), vty], mdst, head(off), nth(0n, comp)],
          null,
          null,
          null
        );
        return [
          cons(stIns, al_vec_ref(nth(3n, comp), 0n)),
          al_vec_ref(nth(3n, comp), 1n),
          al_vec_ref(nth(3n, comp), 2n)
        ];
      })()
  );
  const vo2 = (
    (!(ovfK === null))
      ? xaAirOptLvMapOvfStep(ovfK, nth(0n, evars), nth(1n, comp), nth(2n, comp), nth(0n, comp), v32k, vty, ms1, fx)
      : cons(null, ms1)
  );
  const in_ = xaAirOptLvStepIv(xv, iv, lanes, tail(vo2), fx);
  const args1 = xaAirOptLvSetNth(hvars, al_vec_ref(iv, 0n), head(in_), 0n, null);
  const args2 = ((!(ovfK === null)) ? append(args1, [head(vo2)]) : args1);
  const blk = xaAirMkBlk(
    -1n,
    vbNm,
    null,
    xaAirListToVec(reverse(al_vec_ref(tail(in_), 0n))),
    xaAirOptLoopJump([sym("blk-ref"), vhNm, args2]),
    null
  );
  return cons(blk, al_vec_ref(tail(in_), 1n));
}

/** Matches an `i32-vec` sum (1 load) or dot-product (2 loads) reduction loop: returns `#(kind srcA srcB aidx aval)` or nil. */
export function xaAirOptLvMatchI32Sumdot(lp: unknown, iv: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const bids = al_vec_ref(lp, 2n);
  const tbid = ((al_vec_ref(fx, 1n)).get(nth(1n, al_vec_ref(iv, 6n))) ?? null);
  const tblk = (numberp(tbid) ? al_vec_ref(blocks, tbid) : null);
  const mc = (
    (tblk === null)
      ? null
      : xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0n, al_len(xaAirBlkInsts(tblk)), 0n, 0n)
  );
  if ((!((xaListLen(bids) === 2n) &&
    numberp(tbid) &&
    (tbid === al_vec_ref(lp, 3n)) &&
    al_truthy(xaAirOptLvPureBlkP(tblk)) &&
    (al_equal(mc, cons(1n, 0n)) || al_equal(mc, cons(2n, 0n)))))) {
    return null;
  } else {
    return xaAirOptLvFindI32SdParam(xaAirBlkParams(al_vec_ref(blocks, al_vec_ref(lp, 0n))), 0n, head(mc), lp, iv, fx);
  }
}

/** Finds the unique non-IV varying header parameter that accumulates an `i32-vec` sum or dot-product. */
export function xaAirOptLvFindI32SdParam(hps: unknown, k: bigint, nl: bigint, lp: unknown, iv: unknown, fx: unknown): unknown {
  if ((hps === null)) {
    return null;
  } else {
    const p = head(hps);
    const pn = nth(0n, p);
    const pty = nth(1n, p);
    const la = nth(k, al_vec_ref(lp, 6n));
    if (((k === al_vec_ref(iv, 0n)) || al_equal(la, [sym("var"), pn]))) {
      return xaAirOptLvFindI32SdParam(tail(hps), al_wrap((k + 1n)), nl, lp, iv, fx);
    } else {
      const aval = al_equal(pty, "val");
      const w = ((al_truthy(aval) && al_equal(xaAirOptLoopDefOp(la, fx), "l.fix.word")) ? head(xaAirOptLoopDefArgs(la, fx)) : (al_equal(pty, "i64") ? la : null));
      const wa = (
        ((!(w === null)) && al_equal(xaAirOptLoopDefOp(w, fx), "l.add"))
          ? xaAirOptLoopDefArgs(w, fx)
          : null
      );
      const hps0 = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
      if ((!((!(wa === null)) &&
        (xaListLen(wa) === 2n) &&
        ((!al_truthy(aval)) || al_truthy(xaAirOptLoopFixParamP(pn, lp, fx))) &&
        al_truthy(xaAirOptLvOtherInvP(hps0, 0n, al_vec_ref(iv, 0n), [k], lp, fx))))) {
        return null;
      } else {
        const o0 = xaAirOptLoopXP(nth(0n, wa), pn, aval, fx);
        const o1 = xaAirOptLoopXP(nth(1n, wa), pn, aval, fx);
        const eop = (al_truthy(o0) ? nth(1n, wa) : (al_truthy(o1) ? nth(0n, wa) : null));
        if ((eop === null)) {
          return null;
        } else if ((nl === 1n)) {
          const s = xaAirOptLvI32Load(eop, aval, lp, iv, fx);
          if ((s === null)) {
            return null;
          } else {
            return [sym("sum"), s, null, k, aval];
          }
        } else if (al_equal(xaAirOptLoopDefOp(eop, fx), "l.mul")) {
          const ma = xaAirOptLoopDefArgs(eop, fx);
          const s0 = xaAirOptLvI32Load(nth(0n, ma), null, lp, iv, fx);
          const s1 = xaAirOptLvI32Load(nth(1n, ma), aval, lp, iv, fx);
          const t0 = (
            (al_truthy(aval) && ((s0 === null) || (s1 === null)))
              ? xaAirOptLvI32Load(nth(0n, ma), true, lp, iv, fx)
              : null
          );
          const t1 = ((!(t0 === null)) ? xaAirOptLvI32Load(nth(1n, ma), null, lp, iv, fx) : null);
          if (((!(s0 === null)) && (!(s1 === null)))) {
            return [sym("dot"), s0, s1, k, aval];
          } else if (((!(t0 === null)) && (!(t1 === null)))) {
            return [sym("dot"), t0, t1, k, aval];
          } else {
            return xaAirOptLvMatchU8Mul(ma, k, aval, lp, iv, fx);
          }
        } else {
          return null;
        }
      }
    }
  }
}

/** Emits the 4-wide `v4i32` sum or dot-product loop with exact signed-32 overflow fallback to scalar `H(dps)`. */
export function xaAirOptLvEmitI32Sumdot(fn: unknown, fx: unknown, lp: unknown, iv: unknown, spec: unknown): unknown {
  const dk = xaAirOptLoopDisp(lp, fx, new Map());
  const am = al_vec_ref(dk, 2n);
  const dotP = al_eq(al_vec_ref(spec, 0n), sym("dot"));
  const pr = xaAirOptLvPreRange(lp, iv, fx, dk, 4n);
  const msa = (
    (pr === null)
      ? null
      : xaAirOptLoopMat(al_vec_ref(spec, 1n), lp, fx, am, al_vec_ref(pr, 4n), 0n)
  );
  const msb = ((msa === null) ? null : (al_truthy(dotP) ? xaAirOptLoopMat(al_vec_ref(spec, 2n), lp, fx, am, tail(msa), 0n) : cons(null, tail(msa))));
  if ((msb === null)) {
    return null;
  } else {
    const vty = [sym("vec"), "i32", 4n];
    const cla = xaAirOptLvChkLen(head(msa), 3n, al_vec_ref(pr, 3n), tail(msb), fx);
    const clb = (
      al_truthy(dotP)
        ? xaAirOptLvChkLen(head(msb), 3n, al_vec_ref(pr, 3n), tail(cla), fx)
        : (() => {
          const b0 = xaAirOptLoopB0(iv, dk, tail(cla), fx);
          const tc = xaAirOptLoopEmit(tail(b0), "lv_tc", "i64", "l.sub", [al_vec_ref(pr, 2n), head(b0)], fx);
          return xaAirOptLoopEmit(
            tail(tc),
            "lv_cm",
            "b1",
            "l.le",
            [head(tc), [sym("imm-i"), (al_truthy(al_vec_ref(iv, 2n)) ? 2097152n : 262144n)]],
            fx
          );
        })()
    );
    const vz = xaAirOptLoopEmit(
      tail(clb),
      "lv_vz",
      vty,
      "v.broadcast",
      [[sym("imm-type"), vty], [sym("imm-i"), 0n]],
      fx
    );
    const vb = xaAirOptLoopEmit(
      tail(vz),
      "lv_vb",
      vty,
      "v.broadcast",
      [[sym("imm-type"), vty], [sym("imm-i"), 32768n]],
      fx
    );
    const vg = (
      al_truthy(dotP)
        ? xaAirOptLoopEmit(
          tail(vb),
          "lv_vg",
          vty,
          "v.broadcast",
          [[sym("imm-type"), vty], [sym("imm-i"), 1073741824n]],
          fx
        )
        : cons(null, tail(vb))
    );
    const cs = cons(head(clb), cons(head(cla), al_vec_ref(pr, 0n)));
    const all = xaAirOptLoopAll(cs, tail(vg), fx);
    const tk0 = al_vec_ref(tail(all), 1n);
    const vbNm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_vb", 0n, al_vec_ref(fx, 1n), tk0);
    const veNm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_ve", 0n, al_vec_ref(fx, 1n), mapPut(tk0, vbNm, true));
    const tk1 = mapPut(mapPut(tk0, vbNm, true), veNm, true);
    const vaN = xaAirOptLicmFresh("lv_va", "_", 0n, al_vec_ref(fx, 2n), tk1);
    const voN = xaAirOptLicmFresh("lv_vo", "_", 0n, al_vec_ref(fx, 2n), mapPut(tk1, vaN, true));
    const vrN = (
      al_truthy(dotP)
        ? xaAirOptLicmFresh("lv_vr", "_", 0n, al_vec_ref(fx, 2n), mapPut(mapPut(tk1, vaN, true), voN, true))
        : null
    );
    const eps = (al_truthy(dotP) ? [[vaN, vty], [voN, vty], [vrN, vty]] : [[vaN, vty], [voN, vty]]);
    const tk2 = (
      al_truthy(dotP)
        ? mapPut(mapPut(mapPut(tk1, vaN, true), voN, true), vrN, true)
        : mapPut(mapPut(tk1, vaN, true), voN, true)
    );
    const vh = xaAirOptLvMkVhdr(lp, iv, fx, al_vec_ref(pr, 1n), eps, vbNm, veNm, tk2);
    const vbody = xaAirOptLvI32SdBody(vbNm, nth(1n, vh), nth(2n, vh), nth(3n, vh), nth(4n, vh), head(msa), head(msb), cons(head(vb), head(vg)), iv, dotP, fx, nth(5n, vh));
    const dps = xaAirOptLoopParamVars(al_vec_ref(dk, 1n), null);
    const vexit = xaAirOptLvI32SdExit(veNm, lp, dps, spec, fx, tail(vbody));
    const initE = (al_truthy(dotP) ? [head(vz), head(vz), head(vz)] : [head(vz), head(vz)]);
    const dterm = xaAirMkTerm(
      "br",
      [
        head(all),
        [sym("blk-ref"), nth(1n, vh), append(dps, initE)],
        [sym("blk-ref"), al_vec_ref(lp, 5n), dps]
      ],
      null,
      null
    );
    const dblk = xaAirOptLoopDispBlk(dk, tail(all), dterm);
    return cons(
      xaAirOptLoopAssemble(
        fn,
        fx,
        lp,
        new Map(),
        [dblk, nth(0n, vh), head(vbody), vexit],
        al_vec_ref(dk, 0n)
      ),
      nth(1n, vh)
    );
  }
}

/** Builds the 4-wide `v4i32` sum/dot body block with overflow and range tracking. */
export function xaAirOptLvI32SdBody(vbNm: unknown, vhNm: unknown, hvars: unknown, evars: unknown, xv: unknown, msa: unknown, msb: unknown, vk: unknown, iv: unknown, dotP: unknown, fx: unknown, taken: unknown): unknown {
  const vty = [sym("vec"), "i32", 4n];
  const v32k = head(vk);
  const ms0 = xaAirOptLoopMs(taken);
  const off = xaAirOptLvByteOff(xv, iv, 4n, 11n, ms0, fx);
  const la = xaAirOptLoopEmit(tail(off), "lv_la", vty, "v.load", [[sym("imm-type"), vty], msa, head(off)], fx);
  const step = (
    al_truthy(dotP)
      ? (() => {
        const lb = xaAirOptLoopEmit(tail(la), "lv_lb", vty, "v.load", [[sym("imm-type"), vty], msb, head(off)], fx);
        const pr = xaAirOptLoopEmit(tail(lb), "lv_pr", vty, "v.mul", [head(la), head(lb)], fx);
        const rn = xaAirOptLvMapOvfStep(sym("mul"), nth(2n, evars), head(la), head(lb), head(pr), v32k, vty, tail(pr), fx);
        const va2 = xaAirOptLoopEmit(tail(rn), "lv_va", vty, "v.add", [nth(0n, evars), head(pr)], fx);
        const ag = xaAirOptLoopEmit(tail(va2), "lv_ag", vty, "v.add", [nth(0n, evars), tail(vk)], fx);
        const vo2 = xaAirOptLoopEmit(tail(ag), "lv_vo", vty, "v.or", [nth(1n, evars), head(ag)], fx);
        return [[head(va2), head(vo2), head(rn)], tail(vo2)];
      })()
      : (() => {
        const va2 = xaAirOptLoopEmit(tail(la), "lv_va", vty, "v.add", [nth(0n, evars), head(la)], fx);
        const b0 = xaAirOptLoopEmit(tail(va2), "lv_b0", vty, "v.add", [head(la), v32k], fx);
        const vo2 = xaAirOptLoopEmit(tail(b0), "lv_vo", vty, "v.or", [nth(1n, evars), head(b0)], fx);
        return [[head(va2), head(vo2)], tail(vo2)];
      })()
  );
  const in_ = xaAirOptLvStepIv(xv, iv, 4n, nth(1n, step), fx);
  const args1 = xaAirOptLvSetNth(hvars, al_vec_ref(iv, 0n), head(in_), 0n, null);
  const blk = xaAirMkBlk(
    -1n,
    vbNm,
    null,
    xaAirListToVec(reverse(al_vec_ref(tail(in_), 0n))),
    xaAirOptLoopJump([sym("blk-ref"), vhNm, append(args1, nth(0n, step))]),
    null
  );
  return cons(blk, al_vec_ref(tail(in_), 1n));
}

/** Adds an untagged `i64` horizontal sum `sm` into raw or tagged-fixnum accumulator `av`. */
export function xaAirOptLvAddAcc(sm: unknown, av: unknown, aval: unknown, ms: unknown, fx: unknown): unknown {
  if (al_truthy(aval)) {
    const r8 = xaAirOptLoopEmit(ms, "lv_r8", "i64", "l.shl", [sm, [sym("imm-i"), 3n]], fx);
    const ab = xaAirOptLoopEmit(tail(r8), "lv_ab", "i64", "l.val.bits", [av], fx);
    const ac = xaAirOptLoopEmit(tail(ab), "lv_ac", "i64", "l.add", [head(ab), head(r8)], fx);
    return xaAirOptLoopEmit(tail(ac), "lv_af", "val", "l.fix.word", [head(ac)], fx);
  } else {
    return xaAirOptLoopEmit(ms, "lv_ac", "i64", "l.add", [av, sm], fx);
  }
}

/** Builds the `v4i32` sum/dot horizontal reduction + overflow/range check exit block. */
export function xaAirOptLvI32SdExit(veNm: unknown, lp: unknown, dps: unknown, spec: unknown, fx: unknown, taken: unknown): unknown {
  const vty = [sym("vec"), "i32", 4n];
  const dotP = al_eq(al_vec_ref(spec, 0n), sym("dot"));
  const hps = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
  const r = xaAirOptLoopNameVals(hps, fx, new Map(), taken);
  const eps0 = xaAirOptLoopRenParams(hps, head(r), null);
  const hvs = xaAirOptLoopParamVars(eps0, null);
  const vaN = xaAirOptLicmFresh("lv_ea", "_", 0n, al_vec_ref(fx, 2n), tail(r));
  const voN = xaAirOptLicmFresh("lv_eo", "_", 0n, al_vec_ref(fx, 2n), mapPut(tail(r), vaN, true));
  const vrN = (
    al_truthy(dotP)
      ? xaAirOptLicmFresh(
        "lv_er",
        "_",
        0n,
        al_vec_ref(fx, 2n),
        mapPut(mapPut(tail(r), vaN, true), voN, true)
      )
      : null
  );
  const epx = (al_truthy(dotP) ? [[vaN, vty], [voN, vty], [vrN, vty]] : [[vaN, vty], [voN, vty]]);
  const tk1 = (
    al_truthy(dotP)
      ? mapPut(mapPut(mapPut(tail(r), vaN, true), voN, true), vrN, true)
      : mapPut(mapPut(tail(r), vaN, true), voN, true)
  );
  const ms0 = xaAirOptLoopMs(tk1);
  const sm = xaAirOptLvRed4I32([sym("var"), vaN], "l.add", ms0, fx);
  const aidx = al_vec_ref(spec, 3n);
  const av = nth(aidx, hvs);
  const comb = xaAirOptLvAddAcc(head(sm), av, al_vec_ref(spec, 4n), tail(sm), fx);
  const remArgs = xaAirOptLvSetNth(hvs, aidx, head(comb), 0n, null);
  const oo = xaAirOptLvRed4I32([sym("var"), voN], "l.or", tail(comb), fx);
  const om = xaAirOptLoopEmit(
    tail(oo),
    "lv_om",
    "i64",
    "l.and",
    [head(oo), [sym("imm-i"), (al_truthy(dotP) ? -2147483648n : -65536n)]],
    fx
  );
  const chk = (
    al_truthy(dotP)
      ? (() => {
        const ro = xaAirOptLvRed4I32([sym("var"), vrN], "l.or", tail(om), fx);
        const rm = xaAirOptLoopEmit(tail(ro), "lv_rm", "i64", "l.and", [head(ro), [sym("imm-i"), -65536n]], fx);
        return xaAirOptLoopEmit(tail(rm), "lv_ob", "i64", "l.or", [head(om), head(rm)], fx);
      })()
      : om
  );
  const ok = xaAirOptLoopEmit(tail(chk), "lv_ok", "b1", "l.eq", [head(chk), [sym("imm-i"), 0n]], fx);
  return xaAirMkBlk(
    -1n,
    veNm,
    append(eps0, epx),
    xaAirListToVec(reverse(al_vec_ref(tail(ok), 0n))),
    xaAirMkTerm(
      "br",
      [head(ok), [sym("blk-ref"), al_vec_ref(lp, 5n), remArgs], [sym("blk-ref"), al_vec_ref(lp, 5n), dps]],
      null,
      null
    ),
    null
  );
}

/** Classifies `(br (cmp c0 c1) (J t-arg) (J f-arg))` as `("v.min" . acc-first-p)` or `("v.max" . acc-first-p)`, or nil. */
export function xaAirOptLvMmDir(cop: unknown, c0: unknown, c1: unknown, xCmp: unknown, aCmp: unknown, tIsX: unknown): unknown {
  const ltP = (al_equal(cop, "l.lt") || (al_equal(cop, "l.le") || al_equal(cop, "olt")));
  const gtP = (al_equal(cop, "l.gt") || (al_equal(cop, "l.ge") || al_equal(cop, "ogt")));
  if ((al_truthy(tIsX) && al_equal(c0, xCmp) && al_equal(c1, aCmp))) {
    if (al_truthy(ltP)) {
      return cons("v.min", null);
    } else if (al_truthy(gtP)) {
      return cons("v.max", null);
    } else {
      return null;
    }
  } else if ((al_truthy(tIsX) && al_equal(c0, aCmp) && al_equal(c1, xCmp))) {
    if (al_truthy(gtP)) {
      return cons("v.min", null);
    } else if (al_truthy(ltP)) {
      return cons("v.max", null);
    } else {
      return null;
    }
  } else if (((!al_truthy(tIsX)) && al_equal(c0, aCmp) && al_equal(c1, xCmp))) {
    if (al_truthy(ltP)) {
      return cons("v.min", true);
    } else if (al_truthy(gtP)) {
      return cons("v.max", true);
    } else {
      return null;
    }
  } else if (((!al_truthy(tIsX)) && al_equal(c0, xCmp) && al_equal(c1, aCmp))) {
    if (al_truthy(gtP)) {
      return cons("v.min", true);
    } else if (al_truthy(ltP)) {
      return cons("v.max", true);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Extracts integer compare `(cop c0 c1 x-val t-is-x acc-idx aval pn)` from a `br` diamond or if-converted `l.select` latch. */
export function xaAirOptLvIntMmBr(cblk: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const blkidx = al_vec_ref(fx, 1n);
  const cterm = xaAirBlkTerm(cblk);
  const cargs = ((cterm === null) ? null : xaAirTermArgs(cterm));
  const lbid = al_vec_ref(lp, 3n);
  const lblk = al_vec_ref(blocks, lbid);
  const lps = xaAirBlkParams(lblk);
  if (((!(cterm === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(cterm)), "jump"))) {
    return xaAirOptLvIntMmSel(cblk, lp, iv, fx);
  } else if ((!((!(cterm === null)) &&
    al_equal(xaAirOptLicmOpstr(xaAirTermOp(cterm)), "br") &&
    (xaListLen(cargs) === 3n) &&
    (xaListLen(lps) === 1n) &&
    (al_len(xaAirBlkInsts(lblk)) === 0n) &&
    al_equal(nth(1n, nth(1n, cargs)), xaAirBlkName(lblk)) &&
    al_equal(nth(1n, nth(2n, cargs)), xaAirBlkName(lblk)) &&
    (xaListLen(nth(2n, nth(1n, cargs))) === 1n) &&
    (xaListLen(nth(2n, nth(2n, cargs))) === 1n)))) {
    return null;
  } else {
    const cop = xaAirOptLoopDefOp(nth(0n, cargs), fx);
    const ca = xaAirOptLoopDefArgs(nth(0n, cargs), fx);
    const ta = head(nth(2n, nth(1n, cargs)));
    const fa = head(nth(2n, nth(2n, cargs)));
    const hps = xaAirBlkParams(al_vec_ref(blocks, al_vec_ref(lp, 0n)));
    const aidx = xaAirOptLvFindLatchParam(hps, 0n, nth(0n, head(lps)), lp);
    if (((aidx < 0n) ||
      (aidx === al_vec_ref(iv, 0n)) ||
      (!(xaListLen(ca) === 2n)) ||
      (!(al_truthy(xaAirOptLvOtherInvP(hps, 0n, al_vec_ref(iv, 0n), [aidx], lp, fx)))))) {
      return null;
    } else {
      const p = nth(aidx, hps);
      const pn = nth(0n, p);
      const aval = al_equal(nth(1n, p), "val");
      const tIsA = al_equal(ta, [sym("var"), pn]);
      const fIsA = al_equal(fa, [sym("var"), pn]);
      if ((!((al_equal(nth(1n, p), "i64") ||
          (al_truthy(aval) && al_truthy(xaAirOptLoopFixParamP(pn, lp, fx)))) &&
        ((al_truthy(tIsA) && (!al_truthy(fIsA))) || (al_truthy(fIsA) && (!al_truthy(tIsA))))))) {
        return null;
      } else {
        return [cop, nth(0n, ca), nth(1n, ca), (al_truthy(fIsA) ? ta : fa), fIsA, aidx, aval, pn];
      }
    }
  }
}

/** Finds the header parameter index whose latch arg is `(var vn)`, or -1. */
export function xaAirOptLvFindLatchParam(hps: unknown, k: bigint, vn: unknown, lp: unknown): unknown {
  if ((hps === null)) {
    return -1n;
  } else if (al_equal(nth(k, al_vec_ref(lp, 6n)), [sym("var"), vn])) {
    return k;
  } else {
    return xaAirOptLvFindLatchParam(tail(hps), al_wrap((k + 1n)), vn, lp);
  }
}

/**
 * Recognizes an `i32-vec` or `i64-vec` `min`/`max` reduction (direct 2/3-block or `i64` `chk61` 3/4/6/7-block): returns
 * `#(ety vop src aidx aval chk61)` or nil.
 */
export function xaAirOptLvMatchIntMm(lp: unknown, iv: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const blkidx = al_vec_ref(fx, 1n);
  const bids = al_vec_ref(lp, 2n);
  const nb = xaListLen(bids);
  const tbid = (blkidx.get(nth(1n, al_vec_ref(iv, 6n))) ?? null);
  const tblk = (numberp(tbid) ? al_vec_ref(blocks, tbid) : null);
  const dres = (
    (((nb === 2n) || (nb === 3n)) &&
      (!(tblk === null)) &&
      al_truthy(xaAirOptLvPureBlkP(tblk)) &&
      al_eq(al_bool((nb === 2n)), al_bool((tbid === al_vec_ref(lp, 3n)))) &&
      al_equal(xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0n, al_len(xaAirBlkInsts(tblk)), 0n, 0n), cons(1n, 0n)))
      ? (() => {
        const b = xaAirOptLvIntMmBr(tblk, lp, iv, fx);
        if ((b === null)) {
          return null;
        } else {
          const xv = nth(3n, b);
          const aval = nth(6n, b);
          const pn = nth(7n, b);
          const xb = (
            al_truthy(aval)
              ? (al_equal(xaAirOptLoopDefOp(xv, fx), "l.fix.word") ? head(xaAirOptLoopDefArgs(xv, fx)) : null)
              : xv
          );
          const aCmp = (al_truthy(xaAirOptLoopXP(nth(1n, b), pn, aval, fx)) ? nth(1n, b) : (al_truthy(xaAirOptLoopXP(nth(2n, b), pn, aval, fx)) ? nth(2n, b) : null));
          const dir = (
            ((xb === null) || (aCmp === null))
              ? null
              : xaAirOptLvMmDir(nth(0n, b), nth(1n, b), nth(2n, b), xb, aCmp, nth(4n, b))
          );
          const s32 = ((dir === null) ? null : xaAirOptLvI32Load(xb, aval, lp, iv, fx));
          const s64 = (
            ((dir === null) || (!(s32 === null)))
              ? null
              : (() => {
                const el = (
                  al_truthy(aval)
                    ? (
                      (al_equal(xaAirOptLoopDefOp(xb, fx), "l.shl") &&
                        al_equal(nth(1n, xaAirOptLoopDefArgs(xb, fx)), [sym("imm-i"), 3n]))
                        ? nth(0n, xaAirOptLoopDefArgs(xb, fx))
                        : null
                    )
                    : xb
                );
                if ((el === null)) {
                  return null;
                } else {
                  return xaAirOptLvLoadxOp(el, "i64", 8n, 11n, "i64-vec", lp, iv, fx);
                }
              })()
          );
          if ((!(s32 === null))) {
            return ["i32", head(dir), s32, nth(5n, b), aval, null];
          } else if ((!(s64 === null))) {
            return ["i64", head(dir), s64, nth(5n, b), aval, null];
          } else {
            return null;
          }
        }
      })()
      : null
  );
  if ((!(dres === null))) {
    return dres;
  } else if ((((nb === 3n) || (nb === 4n) || (nb === 6n) || (nb === 7n)) &&
    (!(tblk === null)) &&
    al_truthy(xaAirOptLvNoncoldPureP(bids, blocks)) &&
    al_equal(xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0n, al_len(xaAirBlkInsts(tblk)), 0n, 0n), cons(1n, 0n)))) {
    return xaAirOptLvMatchI64MmChk61(tblk, lp, iv, fx);
  } else {
    return null;
  }
}

/** Recognizes the 6/7-block (or 3/4-block direct-trap) user-level `i64-vec-ref` `min`/`max` reduction with 61-bit fixnum check. */
export function xaAirOptLvMatchI64MmChk61(tblk: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const blkidx = al_vec_ref(fx, 1n);
  const nb = xaListLen(al_vec_ref(lp, 2n));
  const tterm = xaAirBlkTerm(tblk);
  const br61 = (
    ((!(tterm === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(tterm)), "br"))
      ? xaAirOptLvChk61Branch(xaAirTermArgs(tterm), lp, iv, fx)
      : null
  );
  if ((br61 === null)) {
    return null;
  } else {
    const src = nth(0n, br61);
    const shOp = nth(1n, br61);
    const okb = nth(2n, br61);
    const slb = nth(3n, br61);
    if ((!((!(src === null)) &&
      numberp(okb) &&
      numberp(slb) &&
      al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(al_vec_ref(blocks, slb)), "cold"))))) {
      return null;
    } else if ((((nb === 3n) || (nb === 4n)) &&
      al_eq(al_bool((nb === 3n)), al_bool((okb === al_vec_ref(lp, 3n)))) &&
      al_truthy(xaAirOptLvTrapBlkP(slb, blocks)))) {
      const b = xaAirOptLvIntMmBr(al_vec_ref(blocks, okb), lp, iv, fx);
      if (((b === null) ||
        (!(al_truthy(nth(6n, b)))) ||
        (!(al_equal(xaAirOptLoopDefOp(nth(3n, b), fx), "l.fix.word") &&
          al_equal(xaAirOptLoopDefArgs(nth(3n, b), fx), [shOp]))))) {
        return null;
      } else {
        const aCmp = (al_truthy(xaAirOptLoopXP(nth(1n, b), nth(7n, b), true, fx)) ? nth(1n, b) : (al_truthy(xaAirOptLoopXP(nth(2n, b), nth(7n, b), true, fx)) ? nth(2n, b) : null));
        const dir = (
          (aCmp === null)
            ? null
            : xaAirOptLvMmDir(nth(0n, b), nth(1n, b), nth(2n, b), shOp, aCmp, nth(4n, b))
        );
        if ((dir === null)) {
          return null;
        } else {
          return ["i64", head(dir), src, nth(5n, b), true, true];
        }
      }
    } else if ((!((nb === 6n) || (nb === 7n)))) {
      return null;
    } else {
      const okt = xaAirBlkTerm(al_vec_ref(blocks, okb));
      const okRef = (
        ((!(okt === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(okt)), "jump"))
          ? head(xaAirTermArgs(okt))
          : null
      );
      const okArg = (((!(okRef === null)) && (xaListLen(nth(2n, okRef)) === 1n)) ? head(nth(2n, okRef)) : null);
      const okBox = (
        al_bool((!(okArg === null))) &&
        (
          al_equal(xaAirOptLoopDefOp(okArg, fx), "l.fix.word") &&
          al_equal(xaAirOptLoopDefArgs(okArg, fx), [shOp])
        )
      );
      const jbid = (al_truthy(okBox) ? (blkidx.get(nth(1n, okRef)) ?? null) : null);
      const jblk = (numberp(jbid) ? al_vec_ref(blocks, jbid) : null);
      const jps = ((jblk === null) ? null : xaAirBlkParams(jblk));
      const jterm = ((jblk === null) ? null : xaAirBlkTerm(jblk));
      const jargs = ((jterm === null) ? null : xaAirTermArgs(jterm));
      const cbid = (
        ((!(jblk === null)) &&
          (xaListLen(jps) === 1n) &&
          (!(jterm === null)) &&
          al_equal(xaAirOptLicmOpstr(xaAirTermOp(jterm)), "br") &&
          al_truthy(xaAirOptLvTrapBlkP((blkidx.get(nth(1n, nth(2n, jargs))) ?? null), blocks)))
          ? (blkidx.get(nth(1n, nth(1n, jargs))) ?? null)
          : null
      );
      const rvar = (
        (numberp(cbid) && al_eq(al_bool((nb === 6n)), al_bool((cbid === al_vec_ref(lp, 3n)))))
          ? xaAirOptLvFindValBits(xaAirBlkInsts(jblk), 0n, al_len(xaAirBlkInsts(jblk)), nth(0n, head(jps)))
          : null
      );
      if (((rvar === null) || (!(al_truthy(xaAirOptLvFixTagCondP(nth(0n, jargs), rvar, fx)))))) {
        return null;
      } else {
        const b = xaAirOptLvIntMmBr(al_vec_ref(blocks, cbid), lp, iv, fx);
        if (((b === null) ||
          (!(al_truthy(nth(6n, b)))) ||
          (!(al_equal(nth(3n, b), [sym("var"), nth(0n, head(jps))]))))) {
          return null;
        } else {
          const aCmp = (al_truthy(xaAirOptLoopXP(nth(1n, b), nth(7n, b), true, fx)) ? nth(1n, b) : (al_truthy(xaAirOptLoopXP(nth(2n, b), nth(7n, b), true, fx)) ? nth(2n, b) : null));
          const dir = (
            (aCmp === null)
              ? null
              : xaAirOptLvMmDir(nth(0n, b), nth(1n, b), nth(2n, b), rvar, aCmp, nth(4n, b))
          );
          if ((dir === null)) {
            return null;
          } else {
            return ["i64", head(dir), src, nth(5n, b), true, true];
          }
        }
      }
    }
  }
}

/** Emits the 4-wide `v4i32` or 2-wide `v2i64` `min`/`max` reduction loop: returns `(new-fn . vhdr-name)` or nil. */
export function xaAirOptLvEmitIntMm(fn: unknown, fx: unknown, lp: unknown, iv: unknown, spec: unknown): unknown {
  const ety = al_vec_ref(spec, 0n);
  const vop = al_vec_ref(spec, 1n);
  const i32P = al_equal(ety, "i32");
  const lanes = (al_truthy(i32P) ? 4n : 2n);
  const vty = [sym("vec"), ety, lanes];
  const chk61 = al_vec_ref(spec, 5n);
  const dk = xaAirOptLoopDisp(lp, fx, new Map());
  const am = al_vec_ref(dk, 2n);
  const pr = xaAirOptLvPreRange(lp, iv, fx, dk, lanes);
  const msrc = (
    (pr === null)
      ? null
      : xaAirOptLoopMat(al_vec_ref(spec, 2n), lp, fx, am, al_vec_ref(pr, 4n), 0n)
  );
  if ((msrc === null)) {
    return null;
  } else {
    const cl = xaAirOptLvChkLen(head(msrc), 3n, al_vec_ref(pr, 3n), tail(msrc), fx);
    const dps = xaAirOptLoopParamVars(al_vec_ref(dk, 1n), null);
    const va0 = (
      al_truthy(i32P)
        ? xaAirOptLoopEmit(
          tail(cl),
          "lv_vi",
          vty,
          "v.broadcast",
          [[sym("imm-type"), vty], [sym("imm-i"), (al_equal(vop, "v.min") ? 2147483647n : -2147483648n)]],
          fx
        )
        : (() => {
          const a0 = nth(al_vec_ref(spec, 3n), dps);
          const au = (
            al_truthy(al_vec_ref(spec, 4n))
              ? (() => {
                const ab = xaAirOptLoopEmit(tail(cl), "lv_ab", "i64", "l.val.bits", [a0], fx);
                return xaAirOptLoopEmit(tail(ab), "lv_au", "i64", "l.sar", [head(ab), [sym("imm-i"), 3n]], fx);
              })()
              : cons(a0, tail(cl))
          );
          return xaAirOptLoopEmit(tail(au), "lv_vi", vty, "v.broadcast", [[sym("imm-type"), vty], head(au)], fx);
        })()
    );
    const vb = (
      al_truthy(chk61)
        ? xaAirOptLoopEmit(
          tail(va0),
          "lv_vb",
          vty,
          "v.broadcast",
          [[sym("imm-type"), vty], [sym("imm-i"), 1152921504606846976n]],
          fx
        )
        : cons(null, tail(va0))
    );
    const vz = (
      al_truthy(chk61)
        ? xaAirOptLoopEmit(
          tail(vb),
          "lv_vz",
          vty,
          "v.broadcast",
          [[sym("imm-type"), vty], [sym("imm-i"), 0n]],
          fx
        )
        : cons(null, tail(vb))
    );
    const all = xaAirOptLoopAll(cons(head(cl), al_vec_ref(pr, 0n)), tail(vz), fx);
    const tk0 = al_vec_ref(tail(all), 1n);
    const vbNm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_vb", 0n, al_vec_ref(fx, 1n), tk0);
    const veNm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_ve", 0n, al_vec_ref(fx, 1n), mapPut(tk0, vbNm, true));
    const tk1 = mapPut(mapPut(tk0, vbNm, true), veNm, true);
    const vaN = xaAirOptLicmFresh("lv_va", "_", 0n, al_vec_ref(fx, 2n), tk1);
    const voN = (
      al_truthy(chk61)
        ? xaAirOptLicmFresh("lv_vo", "_", 0n, al_vec_ref(fx, 2n), mapPut(tk1, vaN, true))
        : null
    );
    const eps = (al_truthy(chk61) ? [[vaN, vty], [voN, vty]] : [[vaN, vty]]);
    const tk2 = (al_truthy(chk61) ? mapPut(mapPut(tk1, vaN, true), voN, true) : mapPut(tk1, vaN, true));
    const vh = xaAirOptLvMkVhdr(lp, iv, fx, al_vec_ref(pr, 1n), eps, vbNm, veNm, tk2);
    const vbody = xaAirOptLvIntMmBody(vbNm, nth(1n, vh), nth(2n, vh), nth(3n, vh), nth(4n, vh), head(msrc), head(vb), iv, spec, vty, lanes, fx, nth(5n, vh));
    const vexit = xaAirOptLvIntMmExit(veNm, lp, dps, spec, vty, fx, tail(vbody));
    const initE = (al_truthy(chk61) ? [head(va0), head(vz)] : [head(va0)]);
    const dterm = xaAirMkTerm(
      "br",
      [
        head(all),
        [sym("blk-ref"), nth(1n, vh), append(dps, initE)],
        [sym("blk-ref"), al_vec_ref(lp, 5n), dps]
      ],
      null,
      null
    );
    const dblk = xaAirOptLoopDispBlk(dk, tail(all), dterm);
    return cons(
      xaAirOptLoopAssemble(
        fn,
        fx,
        lp,
        new Map(),
        [dblk, nth(0n, vh), head(vbody), vexit],
        al_vec_ref(dk, 0n)
      ),
      nth(1n, vh)
    );
  }
}

/** Builds the `i32`/`i64` `min`/`max` reduction loop body: returns `(blk . taken)`. */
export function xaAirOptLvIntMmBody(vbNm: unknown, vhNm: unknown, hvars: unknown, evars: unknown, xv: unknown, msrc: unknown, vbias: unknown, iv: unknown, spec: unknown, vty: unknown, lanes: bigint, fx: unknown, taken: unknown): unknown {
  const sc = ((lanes === 4n) ? 4n : 8n);
  const ms0 = xaAirOptLoopMs(taken);
  const off = xaAirOptLvByteOff(xv, iv, sc, 11n, ms0, fx);
  const ld = xaAirOptLoopEmit(tail(off), "lv_ld", vty, "v.load", [[sym("imm-type"), vty], msrc, head(off)], fx);
  const va2 = xaAirOptLoopEmit(tail(ld), "lv_va", vty, al_vec_ref(spec, 1n), [nth(0n, evars), head(ld)], fx);
  const vo2 = (
    al_truthy(al_vec_ref(spec, 5n))
      ? (() => {
        const bt = xaAirOptLoopEmit(tail(va2), "lv_bt", vty, "v.add", [head(ld), vbias], fx);
        return xaAirOptLoopEmit(tail(bt), "lv_vo", vty, "v.or", [nth(1n, evars), head(bt)], fx);
      })()
      : cons(null, tail(va2))
  );
  const in_ = xaAirOptLvStepIv(xv, iv, lanes, tail(vo2), fx);
  const args1 = xaAirOptLvSetNth(hvars, al_vec_ref(iv, 0n), head(in_), 0n, null);
  const eargs = (al_truthy(al_vec_ref(spec, 5n)) ? [head(va2), head(vo2)] : [head(va2)]);
  const blk = xaAirMkBlk(
    -1n,
    vbNm,
    null,
    xaAirListToVec(reverse(al_vec_ref(tail(in_), 0n))),
    xaAirOptLoopJump([sym("blk-ref"), vhNm, append(args1, eargs)]),
    null
  );
  return cons(blk, al_vec_ref(tail(in_), 1n));
}

/** Emits scalar `i64` min/max of `a` and `b` via `l.lt`/`l.gt` + `l.select`: returns `(res . state)`. */
export function xaAirOptLvScImm(minP: unknown, a: unknown, b: unknown, ms: unknown, fx: unknown): unknown {
  const c = xaAirOptLoopEmit(ms, "lv_mc", "b1", (al_truthy(minP) ? "l.lt" : "l.gt"), [a, b], fx);
  return xaAirOptLoopEmit(tail(c), "lv_ms", "i64", "l.select", [head(c), a, b], fx);
}

/** Builds the `i32`/`i64` `min`/`max` horizontal reduction + optional `chk61` exit block. */
export function xaAirOptLvIntMmExit(veNm: unknown, lp: unknown, dps: unknown, spec: unknown, vty: unknown, fx: unknown, taken: unknown): unknown {
  const i32P = al_equal(al_vec_ref(spec, 0n), "i32");
  const minP = al_equal(al_vec_ref(spec, 1n), "v.min");
  const chk61 = al_vec_ref(spec, 5n);
  const hps = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
  const r = xaAirOptLoopNameVals(hps, fx, new Map(), taken);
  const eps0 = xaAirOptLoopRenParams(hps, head(r), null);
  const hvs = xaAirOptLoopParamVars(eps0, null);
  const vaN = xaAirOptLicmFresh("lv_ea", "_", 0n, al_vec_ref(fx, 2n), tail(r));
  const tk1 = mapPut(tail(r), vaN, true);
  const voN = (al_truthy(chk61) ? xaAirOptLicmFresh("lv_eo", "_", 0n, al_vec_ref(fx, 2n), tk1) : null);
  const epx = (al_truthy(chk61) ? [[vaN, vty], [voN, vty]] : [[vaN, vty]]);
  const ms0 = xaAirOptLoopMs((al_truthy(chk61) ? mapPut(tk1, voN, true) : tk1));
  const e0 = (
    al_truthy(i32P)
      ? xaAirOptLvExtI32([sym("var"), vaN], 0n, ms0, fx)
      : xaAirOptLoopEmit(
        ms0,
        "lv_e0",
        "i64",
        "v.extract",
        [[sym("imm-type"), "i64"], [sym("var"), vaN], [sym("imm-i"), 0n]],
        fx
      )
  );
  const e1 = (
    al_truthy(i32P)
      ? xaAirOptLvExtI32([sym("var"), vaN], 1n, tail(e0), fx)
      : xaAirOptLoopEmit(
        tail(e0),
        "lv_e1",
        "i64",
        "v.extract",
        [[sym("imm-type"), "i64"], [sym("var"), vaN], [sym("imm-i"), 1n]],
        fx
      )
  );
  const r01 = xaAirOptLvScImm(minP, head(e0), head(e1), tail(e1), fx);
  const rd = (
    al_truthy(i32P)
      ? (() => {
        const e2 = xaAirOptLvExtI32([sym("var"), vaN], 2n, tail(r01), fx);
        const e3 = xaAirOptLvExtI32([sym("var"), vaN], 3n, tail(e2), fx);
        const r23 = xaAirOptLvScImm(minP, head(e2), head(e3), tail(e3), fx);
        return xaAirOptLvScImm(minP, head(r01), head(r23), tail(r23), fx);
      })()
      : r01
  );
  const aidx = al_vec_ref(spec, 3n);
  const av = nth(aidx, hvs);
  const comb = (
    al_truthy(al_vec_ref(spec, 4n))
      ? (() => {
        const r8 = xaAirOptLoopEmit(tail(rd), "lv_r8", "i64", "l.shl", [head(rd), [sym("imm-i"), 3n]], fx);
        const ab = xaAirOptLoopEmit(tail(r8), "lv_ab", "i64", "l.val.bits", [av], fx);
        const ac = xaAirOptLvScImm(minP, head(r8), head(ab), tail(ab), fx);
        return xaAirOptLoopEmit(tail(ac), "lv_af", "val", "l.fix.word", [head(ac)], fx);
      })()
      : xaAirOptLvScImm(minP, head(rd), av, tail(rd), fx)
  );
  const remArgs = xaAirOptLvSetNth(hvs, aidx, head(comb), 0n, null);
  if ((!al_truthy(chk61))) {
    return xaAirMkBlk(
      -1n,
      veNm,
      append(eps0, epx),
      xaAirListToVec(reverse(al_vec_ref(tail(comb), 0n))),
      xaAirOptLoopJump([sym("blk-ref"), al_vec_ref(lp, 5n), remArgs]),
      null
    );
  } else {
    const o0 = xaAirOptLoopEmit(
      tail(comb),
      "lv_o0",
      "i64",
      "v.extract",
      [[sym("imm-type"), "i64"], [sym("var"), voN], [sym("imm-i"), 0n]],
      fx
    );
    const o1 = xaAirOptLoopEmit(
      tail(o0),
      "lv_o1",
      "i64",
      "v.extract",
      [[sym("imm-type"), "i64"], [sym("var"), voN], [sym("imm-i"), 1n]],
      fx
    );
    const oo = xaAirOptLoopEmit(tail(o1), "lv_oo", "i64", "l.or", [head(o0), head(o1)], fx);
    const om = xaAirOptLoopEmit(
      tail(oo),
      "lv_om",
      "i64",
      "l.and",
      [head(oo), [sym("imm-i"), -2305843009213693952n]],
      fx
    );
    const ok = xaAirOptLoopEmit(tail(om), "lv_ok", "b1", "l.eq", [head(om), [sym("imm-i"), 0n]], fx);
    return xaAirMkBlk(
      -1n,
      veNm,
      append(eps0, epx),
      xaAirListToVec(reverse(al_vec_ref(tail(ok), 0n))),
      xaAirMkTerm(
        "br",
        [head(ok), [sym("blk-ref"), al_vec_ref(lp, 5n), remArgs], [sym("blk-ref"), al_vec_ref(lp, 5n), dps]],
        null,
        null
      ),
      null
    );
  }
}

/** Match one element-first `f64`/`f32` `min`/`max` op on `(var pn)`: `(list vop xop)` for `l.fmin`/`l.fmax` or `l.select`. */
// local
function xaAirOptLvFmm2Op(la: unknown, pn: unknown, fx: unknown): unknown {
  const op = xaAirOptLoopDefOp(la, fx);
  const args = xaAirOptLoopDefArgs(la, fx);
  const av = [sym("var"), pn];
  if (((al_equal(op, "l.fmin") || al_equal(op, "l.fmax")) &&
    (xaListLen(args) === 2n) &&
    al_equal(nth(1n, args), av))) {
    return [(al_equal(op, "l.fmin") ? "v.min" : "v.max"), nth(0n, args)];
  } else if ((al_equal(op, "l.select") &&
    (xaListLen(args) === 3n) &&
    al_equal(xaAirOptLoopDefOp(nth(0n, args), fx), "l.fcmp"))) {
    const fa = xaAirOptLoopDefArgs(nth(0n, args), fx);
    const cc = (
      ((xaListLen(fa) === 3n) && pairp(nth(0n, fa)) && al_eq(head(nth(0n, fa)), sym("imm-sym")))
        ? al_str(nth(1n, nth(0n, fa)))
        : null
    );
    const tIsA = al_equal(nth(1n, args), av);
    const fIsA = al_equal(nth(2n, args), av);
    const xop = ((al_truthy(fIsA) && (!al_truthy(tIsA))) ? nth(1n, args) : ((al_truthy(tIsA) && (!al_truthy(fIsA))) ? nth(2n, args) : null));
    const dir = (
      ((al_equal(cc, "olt") || al_equal(cc, "ogt")) && (!(xop === null)))
        ? xaAirOptLvMmDir(cc, nth(1n, fa), nth(2n, fa), xop, av, fIsA)
        : null
    );
    if (((!(dir === null)) && (!al_truthy(tail(dir))))) {
      return [head(dir), xop];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Match `(l.loadx (type f64) base idx sc 11|19)` at lane `delta` (0 or 1) for unit-stride or 2x-unrolled `min`/`max`. */
// local
function xaAirOptLvFmm2Ld(xop: unknown, delta: bigint, lp: unknown, iv: unknown, fx: unknown): unknown {
  const ins = (al_truthy(xaAirOptLicmVarP(xop)) ? xaAirOptLoopDef(nth(1n, xop), fx) : null);
  const as = (
    ((!(ins === null)) && al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.loadx"))
      ? xaAirInstArgs(ins)
      : null
  );
  const pval = al_vec_ref(iv, 2n);
  const unit = (al_truthy(pval) ? 8n : 1n);
  const sc = ((xaListLen(as) === 5n) ? xaAirOptLoopImm(nth(3n, as)) : null);
  const disp = ((xaListLen(as) === 5n) ? xaAirOptLoopImm(nth(4n, as)) : null);
  const idx = ((xaListLen(as) === 5n) ? nth(2n, as) : null);
  const idxOk = ((delta === 0n) ? (al_equal(disp, 11n) ? xaAirOptLvIdxOkP(idx, sc, 8n, iv, fx) : null) : ((al_equal(disp, 19n) && al_truthy(xaAirOptLvIdxOkP(idx, sc, 8n, iv, fx))) ? true : ((al_equal(disp, 11n) &&
    al_equal(sc, (al_truthy(pval) ? 1n : 8n)) &&
    al_equal(xaAirOptLoopDefOp(idx, fx), "l.add")) ? (() => {
    const ia = xaAirOptLoopDefArgs(idx, fx);
    return (
      (xaListLen(ia) === 2n)
        ? al_or(
          (
            al_equal(xaAirOptLoopImm(nth(1n, ia)), unit)
              ? xaAirOptLvIdxOkP(nth(0n, ia), sc, 8n, iv, fx)
              : null
          ),
          () => (
            al_equal(xaAirOptLoopImm(nth(0n, ia)), unit)
              ? xaAirOptLvIdxOkP(nth(1n, ia), sc, 8n, iv, fx)
              : null
          )
        )
        : null
    );
  })() : null)));
  if ((al_truthy(idxOk) &&
    pairp(nth(0n, as)) &&
    al_eq(head(nth(0n, as)), sym("imm-type")) &&
    al_equal(al_str(nth(1n, nth(0n, as))), "f64") &&
    al_truthy(xaAirOptLicmVarP(nth(1n, as))) &&
    al_truthy(xaAirOptLoopKindP(xaAirOptLicmFactsOf(nth(1n, nth(1n, as)), al_vec_ref(fx, 2n)), "f64-vec")) &&
    al_truthy(xaAirOptLoopInvP(nth(1n, as), lp, fx)))) {
    return nth(1n, as);
  } else {
    return null;
  }
}

/** Match 2x-unrolled same-acc `min(x[i+1], min(x[i], acc))` (or `max`) returning `(list "f64" vop src)` or nil. */
// local
function xaAirOptLvFmm2S2(la: unknown, pn: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const op = xaAirOptLoopDefOp(la, fx);
  const args = xaAirOptLoopDefArgs(la, fx);
  const vop = (al_equal(op, "l.fmin") ? "v.min" : (al_equal(op, "l.fmax") ? "v.max" : null));
  const s1 = (
    ((!(vop === null)) && (xaListLen(args) === 2n))
      ? xaAirOptLvFmm2Ld(nth(0n, args), 1n, lp, iv, fx)
      : null
  );
  const m0 = ((s1 === null) ? null : xaAirOptLvFmm2Op(nth(1n, args), pn, fx));
  const s0 = (
    ((!(m0 === null)) && al_equal(head(m0), vop))
      ? xaAirOptLvFmm2Ld(nth(1n, m0), 0n, lp, iv, fx)
      : null
  );
  if (((!(s0 === null)) && al_equal(s0, s1))) {
    return ["f64", vop, s0];
  } else {
    return null;
  }
}

/** Scan 2-block header params for 1..4 element-first `f64`/`f32` `min`/`max` accumulators (and proven caches): spec or nil. */
// local
function xaAirOptLvFindFmm2All(hps: unknown, k: bigint, step2P: unknown, cmap: unknown, lp: unknown, iv: unknown, fx: unknown, ety: unknown, items: unknown, cidxs: unknown): unknown {
  if ((hps === null)) {
    if ((pairp(items) && (xaListLen(items) <= 4n) && al_truthy(xaAirOptLvFmmCidxsOkP(cidxs, items)))) {
      return [ety, reverse(items), reverse(cidxs), (al_truthy(step2P) ? 1n : (al_equal(ety, "f32") ? 4n : 2n))];
    } else {
      return null;
    }
  } else {
    const p = head(hps);
    const pn = nth(0n, p);
    const la = nth(k, al_vec_ref(lp, 6n));
    if (((k === al_vec_ref(iv, 0n)) || al_equal(la, [sym("var"), pn]))) {
      return xaAirOptLvFindFmm2All(tail(hps), al_wrap((k + 1n)), step2P, cmap, lp, iv, fx, ety, items, cidxs);
    } else if ((cmap.has(k) && al_truthy(xaAirOptLvFmmCacheLaOkP(la, pn, (cmap.get(k) ?? null), lp, fx)))) {
      return xaAirOptLvFindFmm2All(tail(hps), al_wrap((k + 1n)), step2P, cmap, lp, iv, fx, ety, items, cons(cons(k, (cmap.get(k) ?? null)), cidxs));
    } else if ((!(al_equal(nth(1n, p), "f64")))) {
      return null;
    } else if (al_truthy(step2P)) {
      const m2 = xaAirOptLvFmm2S2(la, pn, lp, iv, fx);
      if (((m2 === null) || ((!(ety === null)) && (!(al_equal(ety, "f64")))))) {
        return null;
      } else {
        return xaAirOptLvFindFmm2All(tail(hps), al_wrap((k + 1n)), step2P, cmap, lp, iv, fx, "f64", cons([nth(1n, m2), nth(2n, m2), k], items), cidxs);
      }
    } else {
      const m1 = xaAirOptLvFmm2Op(la, pn, fx);
      const s64 = ((m1 === null) ? null : xaAirOptLvLoadxOp(nth(1n, m1), "f64", 8n, 11n, "f64-vec", lp, iv, fx));
      const s32 = (((m1 === null) || (!(s64 === null))) ? null : xaAirOptLvF32Load(nth(1n, m1), lp, iv, fx));
      const nt = ((!(s64 === null)) ? "f64" : ((!(s32 === null)) ? "f32" : null));
      const src = ((!(s64 === null)) ? s64 : s32);
      if (((nt === null) || ((!(ety === null)) && (!(al_equal(ety, nt)))))) {
        return null;
      } else {
        return xaAirOptLvFindFmm2All(tail(hps), al_wrap((k + 1n)), step2P, cmap, lp, iv, fx, nt, cons([head(m1), src, k], items), cidxs);
      }
    }
  }
}

/**
 * Recognizes 1..4 element-first `f64-vec`/`f32-vec` `min`/`max` reductions (2-block `l.fmin`/`l.fmax`/`l.select`,
 * including 2x-unrolled `step=2` and multi-value `(values lo hi ...)`, or 3-block `br l.fcmp`): `#(ety items cidxs step-k)`.
 */
export function xaAirOptLvMatchFltMm(lp: unknown, iv: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const blkidx = al_vec_ref(fx, 1n);
  const bids = al_vec_ref(lp, 2n);
  const nb = xaListLen(bids);
  const unit = (al_truthy(al_vec_ref(iv, 2n)) ? 8n : 1n);
  const step2P = al_bool((al_vec_ref(iv, 5n) === al_wrap((2n * unit))));
  const tbid = (blkidx.get(nth(1n, al_vec_ref(iv, 6n))) ?? null);
  const tblk = (numberp(tbid) ? al_vec_ref(blocks, tbid) : null);
  const mc = (
    ((!(tblk === null)) && al_truthy(xaAirOptLvPureBlkP(tblk)))
      ? xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0n, al_len(xaAirBlkInsts(tblk)), 0n, 0n)
      : null
  );
  if ((!(((nb === 2n) || ((nb === 3n) && (!al_truthy(step2P)))) &&
    pairp(mc) &&
    (head(mc) >= 1n) &&
    (tail(mc) === 0n)))) {
    return null;
  } else if ((nb === 2n)) {
    if ((head(mc) > 4n)) {
      return null;
    } else {
      const hps = xaAirBlkParams(al_vec_ref(blocks, al_vec_ref(lp, 0n)));
      const cmap = xaAirOptLvMvCacheMap(lp, iv, fx);
      return xaAirOptLvFindFmm2All(hps, 0n, step2P, cmap, lp, iv, fx, null, null, null);
    }
  } else if ((head(mc) === 1n)) {
    return xaAirOptLvMatchFltMm3b(tblk, lp, iv, fx);
  } else {
    return null;
  }
}

/**
 * Matches a 3-block element-first `br (l.fcmp olt/ogt ...)` float reduction loop; a second latch value `cidx` is
 * accepted only as the proven boxed-`f64` cache of the accumulator (xa-air-opt-lv-fmm-cache-p), never as an argmin
 * index, flag or other loop-carried value the vector exit would clobber.
 */
export function xaAirOptLvMatchFltMm3b(tblk: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const lbid = al_vec_ref(lp, 3n);
  const lblk = al_vec_ref(blocks, lbid);
  const lps = xaAirBlkParams(lblk);
  const nlps = xaListLen(lps);
  const tterm = xaAirBlkTerm(tblk);
  const targs = ((tterm === null) ? null : xaAirTermArgs(tterm));
  if ((!((!(tterm === null)) &&
    al_equal(xaAirOptLicmOpstr(xaAirTermOp(tterm)), "br") &&
    (xaListLen(targs) === 3n) &&
    (al_len(xaAirBlkInsts(lblk)) === 0n) &&
    ((nlps === 1n) || (nlps === 2n)) &&
    al_equal(nth(1n, nth(1n, targs)), xaAirBlkName(lblk)) &&
    al_equal(nth(1n, nth(2n, targs)), xaAirBlkName(lblk)) &&
    al_equal(xaAirOptLoopDefOp(nth(0n, targs), fx), "l.fcmp")))) {
    return null;
  } else {
    const fa = xaAirOptLoopDefArgs(nth(0n, targs), fx);
    const cc = (
      ((xaListLen(fa) === 3n) && pairp(nth(0n, fa)) && al_eq(head(nth(0n, fa)), sym("imm-sym")))
        ? al_str(nth(1n, nth(0n, fa)))
        : null
    );
    const tAs = nth(2n, nth(1n, targs));
    const fAs = nth(2n, nth(2n, targs));
    const hps = xaAirBlkParams(al_vec_ref(blocks, al_vec_ref(lp, 0n)));
    const aidx = xaAirOptLvFindLatchParam(hps, 0n, nth(0n, nth(0n, lps)), lp);
    const cidx = ((nlps === 2n) ? xaAirOptLvFindLatchParam(hps, 0n, nth(0n, nth(1n, lps)), lp) : -1n);
    const okIs = ((cidx >= 0n) ? [aidx, cidx] : [aidx]);
    if ((!((al_equal(cc, "olt") || al_equal(cc, "ogt")) &&
      (aidx >= 0n) &&
      (!(aidx === al_vec_ref(iv, 0n))) &&
      al_equal(nth(1n, nth(aidx, hps)), "f64") &&
      ((cidx < 0n) || al_equal(nth(1n, nth(cidx, hps)), "val")) &&
      al_truthy(xaAirOptLvOtherInvP(hps, 0n, al_vec_ref(iv, 0n), okIs, lp, fx))))) {
      return null;
    } else {
      const anm = nth(0n, nth(aidx, hps));
      const tIsA = al_equal(nth(0n, tAs), [sym("var"), anm]);
      const fIsA = al_equal(nth(0n, fAs), [sym("var"), anm]);
      const xop = ((al_truthy(fIsA) && (!al_truthy(tIsA))) ? nth(0n, tAs) : ((al_truthy(tIsA) && (!al_truthy(fIsA))) ? nth(0n, fAs) : null));
      const dir = (
        (xop === null)
          ? null
          : xaAirOptLvMmDir(cc, nth(1n, fa), nth(2n, fa), xop, [sym("var"), anm], fIsA)
      );
      const s64 = (
        ((dir === null) || al_truthy(tail(dir)))
          ? null
          : xaAirOptLvLoadxOp(xop, "f64", 8n, 11n, "f64-vec", lp, iv, fx)
      );
      const s32 = (
        ((dir === null) || al_truthy(tail(dir)) || (!(s64 === null)))
          ? null
          : xaAirOptLvF32Load(xop, lp, iv, fx)
      );
      if (((s64 === null) && (s32 === null))) {
        return null;
      } else if (((cidx >= 0n) && (!(al_truthy(xaAirOptLvFmmCacheP(cidx, aidx, fIsA, tAs, fAs, lp, iv, fx)))))) {
        return null;
      } else if ((!(s64 === null))) {
        return ["f64", [[head(dir), s64, aidx]], ((cidx >= 0n) ? [cons(cidx, aidx)] : null), 2n];
      } else {
        return ["f32", [[head(dir), s32, aidx]], ((cidx >= 0n) ? [cons(cidx, aidx)] : null), 4n];
      }
    }
  }
}

/**
 * True when the second latch value (header parameter `cidx`) is the boxed-`f64` cache h2l keeps beside the unboxed
 * accumulator `aidx`, the only value the vector exit may reset to nil: the loop enters with a box whose payload the
 * accumulator loads, the winning edge passes nil and the other edge the cache unchanged (so the cache is nil or a box
 * of the accumulator's bits), and the exit only re-boxes the accumulator when it is nil (xa-air-opt-lv-fmm-rebox-p).
 */
export function xaAirOptLvFmmCacheP(cidx: bigint, aidx: bigint, fIsA: unknown, tAs: unknown, fAs: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const hps = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
  const cnm = nth(0n, nth(cidx, hps));
  const win = (al_truthy(fIsA) ? tAs : fAs);
  const keep = (al_truthy(fIsA) ? fAs : tAs);
  const pc = nth(cidx, al_vec_ref(lp, 7n));
  const pacc = nth(aidx, al_vec_ref(lp, 7n));
  const la = xaAirOptLoopDefArgs(pacc, fx);
  return (
    (xaListLen(win) === 2n)
      ? (
        (xaListLen(keep) === 2n)
          ? (
            al_equal(nth(1n, keep), [sym("var"), cnm])
              ? (
                al_equal(xaAirOptLoopDefOp(nth(1n, win), fx), "h.const")
                  ? (
                    al_equal(xaAirOptLoopDefArgs(nth(1n, win), fx), [[sym("imm-nil")]])
                      ? (
                        al_truthy(xaAirOptLicmVarP(pc))
                          ? (
                            al_equal(xaAirOptLoopDefOp(pacc, fx), "l.load")
                              ? (
                                (xaListLen(la) === 3n)
                                  ? (
                                    pairp(nth(0n, la))
                                      ? (
                                        al_eq(head(nth(0n, la)), sym("imm-type"))
                                          ? (
                                            al_equal(al_str(nth(1n, nth(0n, la))), "f64")
                                              ? (
                                                al_equal(nth(1n, la), pc)
                                                  ? (
                                                    al_equal(xaAirOptLoopImm(nth(2n, la)), 3n)
                                                      ? xaAirOptLvFmmReboxP(cnm, nth(0n, nth(aidx, hps)), iv, fx)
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

/**
 * True when the loop exit E (the guard's exit edge, passing no values) is `(br (l.eq (l.val.bits C) 7) N R)` with R
 * `(ret C)` and N returning a fresh box of accumulator `anm`, and the cache C (header parameter `cnm`) has no use in
 * the function besides E, R and the keeping latch edge, so the result is the same `f64` whether C is nil or the box.
 */
export function xaAirOptLvFmmReboxP(cnm: unknown, anm: unknown, iv: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const blkidx = al_vec_ref(fx, 1n);
  const eref = al_vec_ref(iv, 7n);
  const eb = (blkidx.get(nth(1n, eref)) ?? null);
  const eblk = (numberp(eb) ? al_vec_ref(blocks, eb) : null);
  const ins = ((eblk === null) ? null : xaAirBlkInsts(eblk));
  const eterm = ((eblk === null) ? null : xaAirBlkTerm(eblk));
  const ta = ((eterm === null) ? null : xaAirTermArgs(eterm));
  const cv = [sym("var"), cnm];
  return (
    (!(eblk === null))
      ? (
        (nth(2n, eref) === null)
          ? (
            (xaAirBlkParams(eblk) === null)
              ? (
                (al_len(ins) === 2n)
                  ? (
                    al_equal(xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(ins, 0n))), "l.val.bits")
                      ? (
                        al_equal(xaAirInstArgs(al_vec_ref(ins, 0n)), [cv])
                          ? (
                            al_equal(xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(ins, 1n))), "l.eq")
                              ? (
                                al_equal(xaAirInstArgs(al_vec_ref(ins, 1n)), [[sym("var"), nth(0n, head(xaAirInstDsts(al_vec_ref(ins, 0n))))], [sym("imm-i"), 7n]])
                                  ? (
                                    al_equal(xaAirOptLicmOpstr(xaAirTermOp(eterm)), "br")
                                      ? (
                                        (xaListLen(ta) === 3n)
                                          ? (
                                            al_equal(nth(0n, ta), [sym("var"), nth(0n, head(xaAirInstDsts(al_vec_ref(ins, 1n))))])
                                              ? (
                                                al_truthy(xaAirOptLoopRefP(nth(1n, ta)))
                                                  ? (
                                                    al_truthy(xaAirOptLoopRefP(nth(2n, ta)))
                                                      ? (
                                                        (nth(2n, nth(1n, ta)) === null)
                                                          ? (
                                                            (nth(2n, nth(2n, ta)) === null)
                                                              ? (
                                                                al_truthy(xaAirOptLvRetBlkP((blkidx.get(nth(1n, nth(2n, ta))) ?? null), cv, blocks))
                                                                  ? (
                                                                    al_truthy(xaAirOptLvBoxBlkP((blkidx.get(nth(1n, nth(1n, ta))) ?? null), anm, blocks))
                                                                      ? al_bool((xaAirOptLvVarUses(blocks, 0n, al_len(blocks), cv, 0n) === 3n))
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

/** True when block id `bid` has no parameters or instructions and ends in `(ret v)` with `v` the operand `cv`. */
export function xaAirOptLvRetBlkP(bid: unknown, cv: unknown, blocks: unknown): unknown {
  const blk = (numberp(bid) ? al_vec_ref(blocks, bid) : null);
  const term = ((blk === null) ? null : xaAirBlkTerm(blk));
  return (
    al_bool((!(term === null))) &&
    (
      al_bool((xaAirBlkParams(blk) === null)) &&
      (
        al_bool((al_len(xaAirBlkInsts(blk)) === 0n)) &&
        (al_equal(xaAirOptLicmOpstr(xaAirTermOp(term)), "ret") && al_equal(xaAirTermArgs(term), [cv]))
      )
    )
  );
}

/**
 * True when block id `bid` has no parameters and is exactly `p = alloc; store f64 p+8 <- anm; b = tag p 5; ret b`,
 * the re-boxing of accumulator `anm`.
 */
export function xaAirOptLvBoxBlkP(bid: unknown, anm: unknown, blocks: unknown): unknown {
  const blk = (numberp(bid) ? al_vec_ref(blocks, bid) : null);
  const ins = ((blk === null) ? null : xaAirBlkInsts(blk));
  const term = ((blk === null) ? null : xaAirBlkTerm(blk));
  const p = (
    ((!(ins === null)) && (al_len(ins) === 3n))
      ? [sym("var"), nth(0n, head(xaAirInstDsts(al_vec_ref(ins, 0n))))]
      : null
  );
  const sa = ((p === null) ? null : xaAirInstArgs(al_vec_ref(ins, 1n)));
  return (
    al_bool((!(p === null))) &&
    (
      al_bool((!(term === null))) &&
      (
        al_bool((xaAirBlkParams(blk) === null)) &&
        (
          al_equal(xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(ins, 0n))), "l.alloc") &&
          (
            al_equal(xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(ins, 1n))), "l.store") &&
            (
              al_bool((xaListLen(sa) === 4n)) &&
              (
                pairp(nth(0n, sa)) &&
                (
                  al_equal(al_str(nth(1n, nth(0n, sa))), "f64") &&
                  (
                    al_equal(nth(1n, sa), p) &&
                    (
                      al_equal(xaAirOptLoopImm(nth(2n, sa)), 8n) &&
                      (
                        al_equal(nth(3n, sa), [sym("var"), anm]) &&
                        (
                          al_equal(xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(ins, 2n))), "l.tag") &&
                          (
                            al_equal(xaAirInstArgs(al_vec_ref(ins, 2n)), [p, [sym("imm-i"), 5n]]) &&
                            (
                              al_equal(xaAirOptLicmOpstr(xaAirTermOp(term)), "ret") &&
                              al_equal(xaAirTermArgs(term), [[sym("var"), nth(0n, head(xaAirInstDsts(al_vec_ref(ins, 2n))))]])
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

/** Number of operands equal to `cv` in the instructions and terminators (edge arguments included) of blocks b..nb-1. */
export function xaAirOptLvVarUses(blocks: unknown, b: bigint, nb: bigint, cv: unknown, acc: bigint): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    return xaAirOptLvVarUses(blocks, al_wrap((b + 1n)), nb, cv, xaAirOptLvTermUses(((term === null) ? null : xaAirTermArgs(term)), cv, xaAirOptLvInstUses(insts, 0n, al_len(insts), cv, acc)));
  }
}

/** Adds the operands equal to `cv` in the arguments. */
export function xaAirOptLvInstUses(insts: unknown, i: bigint, n: bigint, cv: unknown, acc: bigint): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirOptLvInstUses(insts, al_wrap((i + 1n)), n, cv, xaAirOptLvFlatUses(xaAirInstArgs(al_vec_ref(insts, i)), cv, acc));
  }
}

/** Adds the terminator operands equal to `cv` to a count, edge arguments of block references and switch arms included. */
export function xaAirOptLvTermUses(as: unknown, cv: unknown, acc: bigint): unknown {
  if ((as === null)) {
    return acc;
  } else if (al_truthy(xaAirOptLoopRefP(head(as)))) {
    return xaAirOptLvTermUses(tail(as), cv, xaAirOptLvFlatUses(nth(2n, head(as)), cv, acc));
  } else if ((pairp(head(as)) &&
    al_eq(head(head(as)), sym("sw-arm")) &&
    al_truthy(xaAirOptLoopRefP(nth(2n, head(as)))))) {
    return xaAirOptLvTermUses(tail(as), cv, xaAirOptLvFlatUses(nth(2n, nth(2n, head(as))), cv, acc));
  } else {
    return xaAirOptLvTermUses(tail(as), cv, (al_equal(head(as), cv) ? al_wrap((acc + 1n)) : acc));
  }
}

/** Adds the elements of the flat operand list `as` equal to `cv` to a count. */
export function xaAirOptLvFlatUses(as: unknown, cv: unknown, acc: bigint): unknown {
  if ((as === null)) {
    return acc;
  } else if (al_equal(head(as), cv)) {
    return xaAirOptLvFlatUses(tail(as), cv, al_wrap((acc + 1n)));
  } else {
    return xaAirOptLvFlatUses(tail(as), cv, acc);
  }
}

/** Materialize & length-check each unique source vector of `items` into `smap` (`(str src) -> msrc`): `(list smap conds ms)` or nil. */
// local
function xaAirOptLvFmmSrcs(items: unknown, hi: unknown, lp: unknown, fx: unknown, am: unknown, smap: unknown, conds: unknown, ms: unknown): unknown {
  if ((items === null)) {
    return [smap, conds, ms];
  } else {
    const src = nth(1n, head(items));
    const k = al_str(src);
    if (smap.has(k)) {
      return xaAirOptLvFmmSrcs(tail(items), hi, lp, fx, am, smap, conds, ms);
    } else {
      const msrc = xaAirOptLoopMat(src, lp, fx, am, ms, 0n);
      if ((msrc === null)) {
        return null;
      } else {
        const cl = xaAirOptLvChkLen(head(msrc), 3n, hi, tail(msrc), fx);
        return xaAirOptLvFmmSrcs(tail(items), hi, lp, fx, am, mapPut(smap, k, head(msrc)), cons(head(cl), conds), tail(cl));
      }
    }
  }
}

/** Broadcast initial accumulators for `items` (with exact-`f32` guard when `f32-p`): `(list vinits conds ms)`. */
// local
function xaAirOptLvFmmInits(items: unknown, dps: unknown, f32P: unknown, vty: unknown, fx: unknown, vinits: unknown, conds: unknown, ms: unknown): unknown {
  if ((items === null)) {
    return [reverse(vinits), conds, ms];
  } else {
    const a0 = nth(nth(2n, head(items)), dps);
    if (al_truthy(f32P)) {
      const sf = xaAirOptLoopEmit(ms, "lv_sf", "f32", "l.cvt.f32.f64", [a0], fx);
      const sb = xaAirOptLoopEmit(tail(sf), "lv_sb", "f64", "l.cvt.f64.f32", [head(sf)], fx);
      const ce = xaAirOptLoopEmit(tail(sb), "lv_se", "b1", "l.fcmp", [[sym("imm-sym"), "oeq"], head(sb), a0], fx);
      const va = xaAirOptLoopEmit(tail(ce), "lv_vi", vty, "v.broadcast", [[sym("imm-type"), vty], head(sf)], fx);
      return xaAirOptLvFmmInits(tail(items), dps, f32P, vty, fx, cons(head(va), vinits), cons(head(ce), conds), tail(va));
    } else {
      const va = xaAirOptLoopEmit(ms, "lv_vi", vty, "v.broadcast", [[sym("imm-type"), vty], a0], fx);
      return xaAirOptLvFmmInits(tail(items), dps, f32P, vty, fx, cons(head(va), vinits), conds, tail(va));
    }
  }
}

/** Allocate fresh `(name vty)` params for `items`: `(eps . taken)`. */
// local
function xaAirOptLvFmmEps(items: unknown, vty: unknown, fx: unknown, taken: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return cons(reverse(acc), taken);
  } else {
    const nm = xaAirOptLicmFresh("lv_va", "_", 0n, al_vec_ref(fx, 2n), taken);
    return xaAirOptLvFmmEps(tail(items), vty, fx, mapPut(taken, nm, true), cons([nm, vty], acc));
  }
}

/** Emits the 2-wide `v2f64` or 4-wide `v4f32` `min`/`max` reduction loop for 1..4 accumulators with D1 trip filter and exact exit guard. */
export function xaAirOptLvEmitFltMm(fn: unknown, fx: unknown, lp: unknown, iv: unknown, spec: unknown): unknown {
  const ety = al_vec_ref(spec, 0n);
  const items = al_vec_ref(spec, 1n);
  const stepK = al_vec_ref(spec, 3n);
  const f32P = al_equal(ety, "f32");
  const lanes = (al_truthy(f32P) ? 4n : 2n);
  const vty = [sym("vec"), ety, lanes];
  const dk = xaAirOptLoopDisp(lp, fx, new Map());
  const am = al_vec_ref(dk, 2n);
  const pr = xaAirOptLvPreRange(lp, iv, fx, dk, stepK);
  const unit = (al_truthy(al_vec_ref(iv, 2n)) ? 8n : 1n);
  const minD = al_wrap((8n * unit));
  const b0 = ((pr === null) ? null : xaAirOptLoopB0(iv, dk, al_vec_ref(pr, 4n), fx));
  const mt = (
    (b0 === null)
      ? null
      : xaAirOptLoopEmit2(
        tail(b0),
        "lv_mt",
        "i64",
        "lv_mo",
        "b1",
        "l.sub.ovf",
        [al_vec_ref(pr, 2n), [sym("imm-i"), minD]],
        fx
      )
  );
  const mc = (
    (mt === null)
      ? null
      : xaAirOptLoopEmit(nth(2n, mt), "lv_mc", "b1", "l.le", [head(b0), nth(0n, mt)], fx)
  );
  const nf = (
    (mc === null)
      ? null
      : xaAirOptLvUNoflags([nth(1n, mt)], tail(mc), fx, cons(head(mc), al_vec_ref(pr, 0n)))
  );
  const sr = (
    (nf === null)
      ? null
      : xaAirOptLvFmmSrcs(items, al_vec_ref(pr, 3n), lp, fx, am, new Map(), head(nf), tail(nf))
  );
  if ((sr === null)) {
    return null;
  } else {
    const dps = xaAirOptLoopParamVars(al_vec_ref(dk, 1n), null);
    const prep = xaAirOptLvFmmInits(items, dps, f32P, vty, fx, null, nth(1n, sr), nth(2n, sr));
    const all = xaAirOptLoopAll(nth(1n, prep), nth(2n, prep), fx);
    const tk0 = al_vec_ref(tail(all), 1n);
    const vbNm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_vb", 0n, al_vec_ref(fx, 1n), tk0);
    const veNm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_ve", 0n, al_vec_ref(fx, 1n), mapPut(tk0, vbNm, true));
    const epr = xaAirOptLvFmmEps(items, vty, fx, mapPut(mapPut(tk0, vbNm, true), veNm, true), null);
    const vh = xaAirOptLvMkVhdr(lp, iv, fx, al_vec_ref(pr, 1n), head(epr), vbNm, veNm, tail(epr));
    const vbody = xaAirOptLvFltMmBody(vbNm, nth(1n, vh), nth(2n, vh), nth(3n, vh), nth(4n, vh), nth(0n, sr), iv, spec, vty, lanes, fx, nth(5n, vh));
    const vexit = xaAirOptLvFltMmExit(veNm, lp, dps, spec, vty, fx, tail(vbody));
    const dterm = xaAirMkTerm(
      "br",
      [
        head(all),
        [sym("blk-ref"), nth(1n, vh), append(dps, nth(0n, prep))],
        [sym("blk-ref"), al_vec_ref(lp, 5n), dps]
      ],
      null,
      null
    );
    const dblk = xaAirOptLoopDispBlk(dk, tail(all), dterm);
    return cons(
      xaAirOptLoopAssemble(
        fn,
        fx,
        lp,
        new Map(),
        [dblk, nth(0n, vh), head(vbody), vexit],
        al_vec_ref(dk, 0n)
      ),
      nth(1n, vh)
    );
  }
}

/** Emit shared `v.load`s and element-first `v.min`/`v.max` updates for `items`: `(new-vas . ms)`. */
// local
function xaAirOptLvFmmSteps(items: unknown, evars: unknown, smap: unknown, off: unknown, vty: unknown, ms: unknown, fx: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return cons(reverse(acc), ms);
  } else {
    const it = head(items);
    const k = al_str(nth(1n, it));
    const ld = (
      (al_vec_ref(ms, 2n)).has(k)
        ? cons(((al_vec_ref(ms, 2n)).get(k) ?? null), ms)
        : (() => {
          const r = xaAirOptLoopEmit(
            ms,
            "lv_ld",
            vty,
            "v.load",
            [[sym("imm-type"), vty], (smap.get(k) ?? null), off],
            fx
          );
          return cons(
            head(r),
            [al_vec_ref(tail(r), 0n), al_vec_ref(tail(r), 1n), mapPut(al_vec_ref(tail(r), 2n), k, head(r))]
          );
        })()
    );
    const va2 = xaAirOptLoopEmit(tail(ld), "lv_va", vty, nth(0n, it), [head(ld), head(evars)], fx);
    return xaAirOptLvFmmSteps(tail(items), tail(evars), smap, off, vty, tail(va2), fx, cons(head(va2), acc));
  }
}

/** Builds the element-first `f32`/`f64` `min`/`max` reduction loop body for 1..4 accumulators: returns `(blk . taken)`. */
export function xaAirOptLvFltMmBody(vbNm: unknown, vhNm: unknown, hvars: unknown, evars: unknown, xv: unknown, smap: unknown, iv: unknown, spec: unknown, vty: unknown, lanes: bigint, fx: unknown, taken: unknown): unknown {
  const sc = ((lanes === 4n) ? 4n : 8n);
  const ms0 = xaAirOptLoopMs(taken);
  const off = xaAirOptLvByteOff(xv, iv, sc, 11n, ms0, fx);
  const st = xaAirOptLvFmmSteps(al_vec_ref(spec, 1n), evars, smap, head(off), vty, tail(off), fx, null);
  const in_ = xaAirOptLvStepIv(xv, iv, al_vec_ref(spec, 3n), tail(st), fx);
  const args1 = xaAirOptLvSetNth(hvars, al_vec_ref(iv, 0n), head(in_), 0n, null);
  const blk = xaAirMkBlk(
    -1n,
    vbNm,
    null,
    xaAirListToVec(reverse(al_vec_ref(tail(in_), 0n))),
    xaAirOptLoopJump([sym("blk-ref"), vhNm, append(args1, head(st))]),
    null
  );
  return cons(blk, al_vec_ref(tail(in_), 1n));
}

/** Extracts lane `k` of `vop` (`f64` or `f32` widened to `f64`) and combines element-first with `acc` via `l.fmin`/`l.fmax`. */
export function xaAirOptLvFltMmLane(vop: unknown, k: bigint, f32P: unknown, sop: unknown, acc: unknown, ms: unknown, fx: unknown): unknown {
  const e0 = xaAirOptLoopEmit(
    ms,
    "lv_el",
    (al_truthy(f32P) ? "f32" : "f64"),
    "v.extract",
    [[sym("imm-type"), (al_truthy(f32P) ? "f32" : "f64")], vop, [sym("imm-i"), k]],
    fx
  );
  const ef = (
    al_truthy(f32P)
      ? xaAirOptLoopEmit(tail(e0), "lv_ew", "f64", "l.cvt.f64.f32", [head(e0)], fx)
      : e0
  );
  return xaAirOptLoopEmit(tail(ef), "lv_rd", "f64", sop, [head(ef), acc], fx);
}

/** Horizontally reduce each accumulator in `items` and collect reduced float results `rfs`: `(list hvs rfs ms)`. */
// local
function xaAirOptLvFmmExAll(items: unknown, evars: unknown, f32P: unknown, hvs: unknown, rfs: unknown, ms: unknown, fx: unknown): unknown {
  if ((items === null)) {
    return [hvs, rfs, ms];
  } else {
    const it = head(items);
    const sop = (al_equal(nth(0n, it), "v.min") ? "l.fmin" : "l.fmax");
    const aidx = nth(2n, it);
    const vop = head(evars);
    const r0 = xaAirOptLvFltMmLane(vop, 0n, f32P, sop, nth(aidx, hvs), ms, fx);
    const r1 = xaAirOptLvFltMmLane(vop, 1n, f32P, sop, head(r0), tail(r0), fx);
    const rf = (
      al_truthy(f32P)
        ? (() => {
          const r2 = xaAirOptLvFltMmLane(vop, 2n, true, sop, head(r1), tail(r1), fx);
          return xaAirOptLvFltMmLane(vop, 3n, true, sop, head(r2), tail(r2), fx);
        })()
        : r1
    );
    return xaAirOptLvFmmExAll(tail(items), tail(evars), f32P, xaAirOptLvSetNth(hvs, aidx, head(rf), 0n, null), cons(head(rf), rfs), tail(rf), fx);
  }
}

/** For each `(cidx . uidx)` pair in `cprs`, keep entry cache box when `uidx` is bit-identical to entry, else `nl`: `(hvs . ms)`. */
// local
function xaAirOptLvFmmUpdCs(cprs: unknown, hvs0: unknown, hvs1: unknown, nl: unknown, ms: unknown, fx: unknown): unknown {
  if ((cprs === null)) {
    return cons(hvs1, ms);
  } else {
    const ci = head(head(cprs));
    const ui = tail(head(cprs));
    const b0 = xaAirOptLoopEmit(ms, "lv_c0", "i64", "l.bitcast", [[sym("imm-type"), "i64"], nth(ui, hvs0)], fx);
    const b1 = xaAirOptLoopEmit(
      tail(b0),
      "lv_c1",
      "i64",
      "l.bitcast",
      [[sym("imm-type"), "i64"], nth(ui, hvs1)],
      fx
    );
    const eq = xaAirOptLoopEmit(tail(b1), "lv_ce", "b1", "l.eq", [head(b0), head(b1)], fx);
    const sv = xaAirOptLoopEmit(tail(eq), "lv_cs", "val", "l.select", [head(eq), nth(ci, hvs0), nl], fx);
    return xaAirOptLvFmmUpdCs(tail(cprs), hvs0, xaAirOptLvSetNth(hvs1, ci, head(sv), 0n, null), nl, tail(sv), fx);
  }
}

/** Builds the `f32`/`f64` `min`/`max` horizontal reduction + signed-zero fallback exit block for 1..4 accumulators. */
export function xaAirOptLvFltMmExit(veNm: unknown, lp: unknown, dps: unknown, spec: unknown, vty: unknown, fx: unknown, taken: unknown): unknown {
  const f32P = al_equal(al_vec_ref(spec, 0n), "f32");
  const items = al_vec_ref(spec, 1n);
  const cprs = al_vec_ref(spec, 2n);
  const hps = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
  const r = xaAirOptLoopNameVals(hps, fx, new Map(), taken);
  const eps0 = xaAirOptLoopRenParams(hps, head(r), null);
  const hvs = xaAirOptLoopParamVars(eps0, null);
  const epr = xaAirOptLvFmmEps(items, vty, fx, tail(r), null);
  const ex = xaAirOptLvFmmExAll(items, xaAirOptLoopParamVars(head(epr), null), f32P, hvs, null, xaAirOptLoopMs(tail(epr)), fx);
  const cnil = (
    pairp(cprs)
      ? xaAirOptLoopEmit(nth(2n, ex), "lv_nl", "val", "h.const", [[sym("imm-nil")]], fx)
      : cons(null, nth(2n, ex))
  );
  const cu = (
    pairp(cprs)
      ? xaAirOptLvFmmUpdCs(cprs, hvs, nth(0n, ex), head(cnil), tail(cnil), fx)
      : cons(nth(0n, ex), tail(cnil))
  );
  const cz = (
    (tail(nth(1n, ex)) === null)
      ? xaAirOptLoopEmit(
        tail(cu),
        "lv_cz",
        "b1",
        "l.fcmp",
        [[sym("imm-sym"), "oeq"], head(nth(1n, ex)), [sym("imm-f"), "0.0"]],
        fx
      )
      : (() => {
        const zs = xaAirOptLvFmmCzAll(nth(1n, ex), null, tail(cu), fx);
        const o = xaAirOptLoopFold("l.or", head(zs), tail(zs), fx);
        return xaAirOptLoopEmit(tail(o), "lv_az", "b1", "l.ne", [head(o), [sym("imm-i"), 0n]], fx);
      })()
  );
  return xaAirMkBlk(
    -1n,
    veNm,
    append(eps0, head(epr)),
    xaAirListToVec(reverse(al_vec_ref(tail(cz), 0n))),
    xaAirMkTerm(
      "br",
      [
        head(cz),
        [sym("blk-ref"), al_vec_ref(lp, 5n), dps],
        [sym("blk-ref"), al_vec_ref(lp, 5n), head(cu)]
      ],
      null,
      null
    ),
    null
  );
}

/** Emit `(l.fcmp (sym oeq) rf 0.0)` for every reduced float value in `rfs`: `(czs . ms)`. */
// local
function xaAirOptLvFmmCzAll(rfs: unknown, acc: unknown, ms: unknown, fx: unknown): unknown {
  if ((rfs === null)) {
    return cons(acc, ms);
  } else {
    const cz = xaAirOptLoopEmit(
      ms,
      "lv_cz",
      "b1",
      "l.fcmp",
      [[sym("imm-sym"), "oeq"], head(rfs), [sym("imm-f"), "0.0"]],
      fx
    );
    return xaAirOptLvFmmCzAll(tail(rfs), cons(head(cz), acc), tail(cz), fx);
  }
}

/**
 * Whether operand c is the compare-side form of phi argument arg: c itself (float diamonds), `(l.val.bits arg)`, the
 * word of `(l.fix.word c)`, or the tagged immediate `8k` of a forwarded fixnum constant `('kconst k)`.
 */
export function xaAirOptLvMmtSameP(arg: unknown, c: unknown, fx: unknown): unknown {
  if ((pairp(arg) && al_eq(head(arg), sym("kconst")))) {
    return al_equal(c, [sym("imm-i"), (8n * nth(1n, arg))]);
  } else if (al_equal(arg, c)) {
    return true;
  } else if ((al_equal(xaAirOptLoopDefOp(c, fx), "l.val.bits") &&
    al_equal(head(xaAirOptLoopDefArgs(c, fx)), arg))) {
    return true;
  } else {
    return (
      al_equal(xaAirOptLoopDefOp(arg, fx), "l.fix.word") &&
      al_equal(head(xaAirOptLoopDefArgs(arg, fx)), c)
    );
  }
}

/** The compare operand (c0 or c1) standing for phi argument arg, or nil. */
export function xaAirOptLvMmtCorr(arg: unknown, c0: unknown, c1: unknown, fx: unknown): unknown {
  if (al_truthy(xaAirOptLvMmtSameP(arg, c0, fx))) {
    return c0;
  } else if (al_truthy(xaAirOptLvMmtSameP(arg, c1, fx))) {
    return c1;
  } else {
    return null;
  }
}

/** Loop blocks among bids whose terminator references block name jn. */
export function xaAirOptLvMmtPreds(bids: unknown, blocks: unknown, jn: unknown, acc: unknown): unknown {
  if ((bids === null)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, head(bids));
    return xaAirOptLvMmtPreds(tail(bids), blocks, jn, (al_truthy(xaAirOptLvMmtRefP(xaAirOptLoopBlkRefs(blk), jn)) ? cons(blk, acc) : acc));
  }
}

/** Whether any block reference in refs targets block name jn. */
export function xaAirOptLvMmtRefP(refs: unknown, jn: unknown): unknown {
  if ((refs === null)) {
    return null;
  } else if (al_equal(nth(1n, head(refs)), jn)) {
    return true;
  } else {
    return xaAirOptLvMmtRefP(tail(refs), jn);
  }
}

/**
 * Phi argument that branch target ref delivers to join jn: its one argument when ref targets jn, `('kconst k)` when
 * it targets a forwarding block holding only `(h.const (i k))` and a jump to jn with that value, else nil.
 */
export function xaAirOptLvMmtEdgeArg(ref: unknown, jn: unknown, fx: unknown): unknown {
  if (al_equal(nth(1n, ref), jn)) {
    if ((xaListLen(nth(2n, ref)) === 1n)) {
      return head(nth(2n, ref));
    } else {
      return null;
    }
  } else {
    const eb = ((al_vec_ref(fx, 1n)).get(nth(1n, ref)) ?? null);
    const blk = ((numberp(eb) && (nth(2n, ref) === null)) ? al_vec_ref(al_vec_ref(fx, 0n), eb) : null);
    const ins = (
      ((!(blk === null)) && (al_len(xaAirBlkInsts(blk)) === 1n))
        ? al_vec_ref(xaAirBlkInsts(blk), 0n)
        : null
    );
    const term = ((ins === null) ? null : xaAirBlkTerm(blk));
    const ja = (
      ((!(term === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(term)), "jump"))
        ? head(xaAirTermArgs(term))
        : null
    );
    const ia = ((ins === null) ? null : xaAirInstArgs(ins));
    const dn = ((ins === null) ? null : xaAirInstDsts(ins));
    if (((!(ja === null)) &&
      al_equal(nth(1n, ja), jn) &&
      al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "h.const") &&
      (xaListLen(dn) === 1n) &&
      al_equal(nth(2n, ja), [[sym("var"), nth(0n, head(dn))]]) &&
      (xaListLen(ia) === 1n) &&
      al_eq(head(head(ia)), sym("imm-i")) &&
      numberp(nth(1n, head(ia))) &&
      (nth(1n, head(ia)) < 1073741824n) &&
      (nth(1n, head(ia)) > -1073741824n))) {
      return [sym("kconst"), nth(1n, head(ia))];
    } else {
      return null;
    }
  }
}

/** Compare `(cop c0 c1)` of branch condition operand c (integer compares, or `l.fcmp` with its `olt`/`ogt` predicate). */
export function xaAirOptLvMmtCmp(c: unknown, fx: unknown): unknown {
  const op = xaAirOptLoopDefOp(c, fx);
  const ca = xaAirOptLoopDefArgs(c, fx);
  if ((al_equal(op, "l.fcmp") && (xaListLen(ca) === 3n) && al_eq(head(head(ca)), sym("imm-sym")))) {
    const pr = stringDowncase(al_str(nth(1n, head(ca))));
    return [(al_equal(pr, "<") ? "olt" : (al_equal(pr, ">") ? "ogt" : pr)), nth(1n, ca), nth(2n, ca)];
  } else if ((stringp(op) && (xaListLen(ca) === 2n))) {
    return [op, nth(0n, ca), nth(1n, ca)];
  } else {
    return null;
  }
}

/**
 * The `(cop c0 c1 t-arg f-arg)` of join block jn (one parameter) whose loop predecessors are one block ending in `(br
 * (cmp c0 c1) T F)` (T, F reaching jn directly or through a constant forwarding block), or nil.
 */
export function xaAirOptLvMmtDmd(jn: unknown, lp: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const jb = ((al_vec_ref(fx, 1n)).get(jn) ?? null);
  const ps = xaAirOptLvMmtPreds(al_vec_ref(lp, 2n), blocks, jn, null);
  const br = ((!(numberp(jb) && (xaListLen(xaAirBlkParams(al_vec_ref(blocks, jb))) === 1n))) ? null : ((xaListLen(ps) === 1n) ? head(ps) : ((xaListLen(ps) === 2n) ? (
    al_equal(xaAirOptLicmOpstr(xaAirTermOp(xaAirBlkTerm(head(ps)))), "br")
      ? head(ps)
      : nth(1n, ps)
  ) : null)));
  const term = ((br === null) ? null : xaAirBlkTerm(br));
  const ta = (
    ((!(term === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(term)), "br"))
      ? xaAirTermArgs(term)
      : null
  );
  const cm = ((xaListLen(ta) === 3n) ? xaAirOptLvMmtCmp(nth(0n, ta), fx) : null);
  const tArg = ((cm === null) ? null : xaAirOptLvMmtEdgeArg(nth(1n, ta), jn, fx));
  const fArg = ((tArg === null) ? null : xaAirOptLvMmtEdgeArg(nth(2n, ta), jn, fx));
  const fwd = al_wrap((2n - al_wrap(((al_equal(nth(1n, nth(1n, ta)), jn) ? 1n : 0n) + (al_equal(nth(1n, nth(2n, ta)), jn) ? 1n : 0n)))));
  if (((!(fArg === null)) &&
    (fwd < 2n) &&
    (xaListLen(ps) === al_wrap((1n + fwd))) &&
    ((fwd === 0n) || al_truthy(xaAirOptLvMmtFwdOkP(ta, jn, lp, fx))))) {
    return [nth(0n, cm), nth(1n, cm), nth(2n, cm), tArg, fArg];
  } else {
    return null;
  }
}

/**
 * Whether every forwarding block of branch args ta (a target other than jn) has the branch block as its only loop
 * predecessor.
 */
export function xaAirOptLvMmtFwdOkP(ta: unknown, jn: unknown, lp: unknown, fx: unknown): unknown {
  const r1 = nth(1n, ta);
  const r2 = nth(2n, ta);
  return (
    (
      al_equal(nth(1n, r1), jn) ||
      al_bool((xaListLen(xaAirOptLvMmtPreds(al_vec_ref(lp, 2n), al_vec_ref(fx, 0n), nth(1n, r1), null)) === 1n))
    ) &&
    (
      al_equal(nth(1n, r2), jn) ||
      al_bool((xaListLen(xaAirOptLvMmtPreds(al_vec_ref(lp, 2n), al_vec_ref(fx, 0n), nth(1n, r2), null)) === 1n))
    )
  );
}

/**
 * Resolves a float operand: `l.fmin`/`l.fmax`, or a diamond join on `olt`/`ogt` (`(T < F) ? T : F` is exactly `v.min
 * T F`), becomes `('mm vop A B)` (depth d left), else a float map leaf. An `f32` node needs a load or node first and
 * an (exact-f32, so non-NaN) scalar second, so no NaN lane is ever selected.
 */
export function xaAirOptLvMmtFlt(a: unknown, ety: unknown, kind: unknown, sc: bigint, d: bigint, lp: unknown, iv: unknown, fx: unknown): unknown {
  const op = xaAirOptLoopDefOp(a, fx);
  const mmP = (al_equal(op, "l.fmin") || al_equal(op, "l.fmax"));
  const hit = (
    ((d > 0n) && (!al_truthy(mmP)) && al_truthy(xaAirOptLicmVarP(a)))
      ? xaAirOptLvFindBparam(al_vec_ref(lp, 2n), al_vec_ref(lp, 0n), al_vec_ref(fx, 0n), nth(1n, a))
      : null
  );
  const dm = ((hit === null) ? null : xaAirOptLvMmtDmd(head(hit), lp, fx));
  const dir = (
    ((dm === null) ||
      (!(al_truthy(xaAirOptLicmVarP(nth(3n, dm))))) ||
      al_equal(nth(3n, dm), nth(4n, dm)))
      ? null
      : xaAirOptLvMmDir(nth(0n, dm), nth(1n, dm), nth(2n, dm), nth(3n, dm), nth(4n, dm), true)
  );
  const args = (((d > 0n) && al_truthy(mmP)) ? xaAirOptLoopDefArgs(a, fx) : ((!(dir === null)) ? [nth(3n, dm), nth(4n, dm)] : null));
  const vop = ((!(dir === null)) ? head(dir) : (al_equal(op, "l.fmin") ? "v.min" : "v.max"));
  if (((!(hit === null)) && (dir === null))) {
    return null;
  } else if ((args === null)) {
    return xaAirOptLvMapLeaf(a, ety, kind, sc, null, lp, iv, fx);
  } else {
    return xaAirOptLvMmtFltNode(vop, args, ety, kind, sc, d, lp, iv, fx);
  }
}

/**
 * `('mm vop A B)` over float operands args (resolved by xa-air-opt-lv-mmt-flt at depth d - 1, with the `f32`
 * load-or-node-first, scalar-second rule), or nil.
 */
export function xaAirOptLvMmtFltNode(vop: unknown, args: unknown, ety: unknown, kind: unknown, sc: bigint, d: bigint, lp: unknown, iv: unknown, fx: unknown): unknown {
  const na = xaAirOptLvMmtFlt(nth(0n, args), ety, kind, sc, al_wrap((d - 1n)), lp, iv, fx);
  const nb = (
    (na === null)
      ? null
      : xaAirOptLvMmtFlt(nth(1n, args), ety, kind, sc, al_wrap((d - 1n)), lp, iv, fx)
  );
  if (((na === null) || (nb === null))) {
    return null;
  } else if ((al_equal(ety, "f32") && (al_eq(head(na), sym("sc")) || (!(al_eq(head(nb), sym("sc"))))))) {
    return null;
  } else {
    return [sym("mm"), vop, na, nb];
  }
}

/** Leaves of min/max tree node tagged k ('vec or 'sc) in reverse left-to-right order, prepended to acc. */
export function xaAirOptLvMmtLeaves(node: unknown, k: unknown, acc: unknown): unknown {
  return xaAirOptLvMmtLeavesStk([node], k, acc);
}

/** Explicit-stack walk of xa-air-opt-lv-mmt-leaves (left child popped first). */
export function xaAirOptLvMmtLeavesStk(stk: unknown, k: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if (al_eq(head(head(stk)), sym("mm"))) {
    return xaAirOptLvMmtLeavesStk(cons(nth(2n, head(stk)), cons(nth(3n, head(stk)), tail(stk))), k, acc);
  } else if (al_eq(head(head(stk)), k)) {
    return xaAirOptLvMmtLeavesStk(tail(stk), k, cons(head(stk), acc));
  } else {
    return xaAirOptLvMmtLeavesStk(tail(stk), k, acc);
  }
}

/**
 * Recognizes a min/max tree map value (strips the `i32` store's `trunc`/`sar 3` and the `f32` store's conversion):
 * returns `('mmt tree)` for a depth 1..2 tree with at least one load and at most 3 scalars, or nil.
 */
export function xaAirOptLvMmtExpr(val: unknown, ety: unknown, kind: unknown, sc: bigint, lp: unknown, iv: unknown, fx: unknown): unknown {
  const v1 = xaAirOptLvFollow1pred(val, lp, fx);
  const cvP = al_equal(xaAirOptLoopDefOp(v1, fx), "l.cvt.f32.f64");
  const v2 = (al_truthy(cvP) ? xaAirOptLvFollow1pred(head(xaAirOptLoopDefArgs(v1, fx)), lp, fx) : v1);
  const tr = (al_equal(xaAirOptLoopDefOp(v2, fx), "l.trunc") ? nth(1n, xaAirOptLoopDefArgs(v2, fx)) : null);
  const tb = (
    ((!(tr === null)) &&
      al_equal(xaAirOptLoopDefOp(tr, fx), "l.sar") &&
      al_equal(nth(1n, xaAirOptLoopDefArgs(tr, fx)), [sym("imm-i"), 3n]))
      ? nth(0n, xaAirOptLoopDefArgs(tr, fx))
      : null
  );
  const tree = (al_equal(ety, "i32") ? ((!(tb === null)) ? xaAirOptLvMmtI32(tb, 2n, true, lp, iv, fx) : ((!(tr === null)) ? xaAirOptLvMmtI32(tr, 2n, null, lp, iv, fx) : null)) : (al_equal(ety, "f32") ? (al_truthy(cvP) ? xaAirOptLvMmtFlt(v2, ety, kind, sc, 2n, lp, iv, fx) : null) : (al_equal(ety, "f64") ? xaAirOptLvMmtFlt(v2, ety, kind, sc, 2n, lp, iv, fx) : null)));
  if ((pairp(tree) &&
    al_eq(head(tree), sym("mm")) &&
    pairp(xaAirOptLvMmtLeaves(tree, sym("vec"), null)) &&
    (xaListLen(xaAirOptLvMmtLeaves(tree, sym("sc"), null)) <= 3n))) {
    return [sym("mmt"), tree];
  } else {
    return null;
  }
}

/** Broadcasts the scalar leaves scs (with their `i32` range / exact-`f32` guards): returns `(vscs conds state)` or nil. */
export function xaAirOptLvMmtBcast(scs: unknown, ety: unknown, vty: unknown, lp: unknown, fx: unknown, am: unknown, conds: unknown, ms: unknown, acc: unknown): unknown {
  if ((scs === null)) {
    return [reverse(acc), conds, ms];
  } else {
    const p = xaAirOptLvMapPrepSc(ety, vty, [sym("bin"), "v.min", [sym("vec"), null], head(scs)], lp, fx, am, conds, ms);
    if ((p === null)) {
      return null;
    } else {
      return xaAirOptLvMmtBcast(tail(scs), ety, vty, lp, fx, am, nth(1n, p), nth(2n, p), cons(nth(0n, p), acc));
    }
  }
}

/**
 * Emits tree node in the vector body (loads of `msrcs` and broadcasts `vscs` consumed in leaf order): returns `(list
 * vec-op msrcs vscs state)`.
 */
export function xaAirOptLvMmtEmit(node: unknown, vty: unknown, msrcs: unknown, vscs: unknown, off: unknown, ms: unknown, fx: unknown): unknown {
  if (al_eq(head(node), sym("vec"))) {
    const l = xaAirOptLoopEmit(ms, "lv_la", vty, "v.load", [[sym("imm-type"), vty], head(msrcs), off], fx);
    return [head(l), tail(msrcs), vscs, tail(l)];
  } else if (al_eq(head(node), sym("sc"))) {
    return [head(vscs), msrcs, tail(vscs), ms];
  } else {
    return xaAirOptLvMmtEmitMm(node, vty, msrcs, vscs, off, ms, fx);
  }
}

/** Emits a `('mm vop A B)` node of xa-air-opt-lv-mmt-emit: A, then B, then `vop A B` in AIR operand order. */
export function xaAirOptLvMmtEmitMm(node: unknown, vty: unknown, msrcs: unknown, vscs: unknown, off: unknown, ms: unknown, fx: unknown): unknown {
  const ra = xaAirOptLvMmtEmit(nth(2n, node), vty, msrcs, vscs, off, ms, fx);
  const rb = xaAirOptLvMmtEmit(nth(3n, node), vty, nth(1n, ra), nth(2n, ra), off, nth(3n, ra), fx);
  const r = xaAirOptLoopEmit(nth(3n, rb), "lv_vr", vty, nth(1n, node), [nth(0n, ra), nth(0n, rb)], fx);
  return [head(r), nth(1n, rb), nth(2n, rb), tail(r)];
}

/** Builds the min/max tree map body block (loads, tree, `v.store`, IV step): returns `(blk . taken)`. */
export function xaAirOptLvMmtBody(vbNm: unknown, vhNm: unknown, hvars: unknown, xv: unknown, mdst: unknown, msrcs: unknown, vscs: unknown, iv: unknown, spec: unknown, vty: unknown, fx: unknown, taken: unknown): unknown {
  const ms0 = xaAirOptLoopMs(taken);
  const off = xaAirOptLvByteOff(xv, iv, al_vec_ref(spec, 2n), 11n, ms0, fx);
  const r = xaAirOptLvMmtEmit(nth(1n, al_vec_ref(spec, 7n)), vty, msrcs, vscs, head(off), tail(off), fx);
  const stIns = xaAirMkInst(
    null,
    "v.store",
    [[sym("imm-type"), vty], mdst, head(off), nth(0n, r)],
    null,
    null,
    null
  );
  const ms1 = [cons(stIns, al_vec_ref(nth(3n, r), 0n)), al_vec_ref(nth(3n, r), 1n), al_vec_ref(nth(3n, r), 2n)];
  const in_ = xaAirOptLvStepIv(xv, iv, al_vec_ref(spec, 3n), ms1, fx);
  const blk = xaAirMkBlk(
    -1n,
    vbNm,
    null,
    xaAirListToVec(reverse(al_vec_ref(tail(in_), 0n))),
    xaAirOptLoopJump([sym("blk-ref"), vhNm, xaAirOptLvSetNth(hvars, al_vec_ref(iv, 0n), head(in_), 0n, null)]),
    null
  );
  return cons(blk, al_vec_ref(tail(in_), 1n));
}

/**
 * Family 6 counterpart of xa-air-opt-lv-emit-map-build: broadcasts the tree's scalars, then builds `dblk`, `vhdr` and
 * the body (no exit block: the vector header leaves to the untouched scalar loop).
 */
export function xaAirOptLvEmitMmtBuild(fn: unknown, fx: unknown, lp: unknown, iv: unknown, spec: unknown, dk: unknown, pr: unknown, mdst: unknown, msrcs: unknown, conds: unknown, ms: unknown): unknown {
  const ety = al_vec_ref(spec, 0n);
  const vty = [sym("vec"), ety, al_vec_ref(spec, 3n)];
  const bp = xaAirOptLvMmtBcast(reverse(xaAirOptLvMmtLeaves(nth(1n, al_vec_ref(spec, 7n)), sym("sc"), null)), ety, vty, lp, fx, al_vec_ref(dk, 2n), conds, ms, null);
  if ((bp === null)) {
    return null;
  } else {
    const all = xaAirOptLoopAll(nth(1n, bp), nth(2n, bp), fx);
    const tk0 = al_vec_ref(tail(all), 1n);
    const vbNm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_vb", 0n, al_vec_ref(fx, 1n), tk0);
    const vh = xaAirOptLvMkVhdr(lp, iv, fx, al_vec_ref(pr, 1n), null, vbNm, null, mapPut(tk0, vbNm, true));
    const vbody = xaAirOptLvMmtBody(vbNm, nth(1n, vh), nth(2n, vh), nth(4n, vh), mdst, msrcs, nth(0n, bp), iv, spec, vty, fx, nth(5n, vh));
    const dps = xaAirOptLoopParamVars(al_vec_ref(dk, 1n), null);
    const pwfIdx = al_vec_ref(spec, 6n);
    const vhArgs = ((pwfIdx >= 0n) ? xaAirOptLvSetNth(dps, pwfIdx, [sym("imm-i"), 1n], 0n, null) : dps);
    const dterm = xaAirMkTerm(
      "br",
      [head(all), [sym("blk-ref"), nth(1n, vh), vhArgs], [sym("blk-ref"), al_vec_ref(lp, 5n), dps]],
      null,
      null
    );
    return cons(
      xaAirOptLoopAssemble(
        fn,
        fx,
        lp,
        new Map(),
        [xaAirOptLoopDispBlk(dk, tail(all), dterm), nth(0n, vh), head(vbody)],
        al_vec_ref(dk, 0n)
      ),
      nth(1n, vh)
    );
  }
}

/** True when every non-header successor of body blocks `bids` is either in `body` or a terminal `trap` block. */
export function xaAirOptLvClosedOrTrapP(bids: unknown, h: unknown, body: unknown, blocks: unknown, blkidx: unknown): unknown {
  if ((bids === null)) {
    return true;
  } else if ((head(bids) === h)) {
    return xaAirOptLvClosedOrTrapP(tail(bids), h, body, blocks, blkidx);
  } else if (al_truthy(xaAirOptLvRefsInOrTrapP(xaAirOptLoopBlkRefs(al_vec_ref(blocks, head(bids))), body, blocks, blkidx))) {
    return xaAirOptLvClosedOrTrapP(tail(bids), h, body, blocks, blkidx);
  } else {
    return null;
  }
}

/** True when every block reference targets either a body block or a terminal `trap` block. */
export function xaAirOptLvRefsInOrTrapP(refs: unknown, body: unknown, blocks: unknown, blkidx: unknown): unknown {
  if ((refs === null)) {
    return true;
  } else {
    const tid = (blkidx.get(nth(1n, head(refs))) ?? null);
    if ((numberp(tid) && (body.has(tid) || al_truthy(xaAirOptLvTrapBlkP(tid, blocks))))) {
      return xaAirOptLvRefsInOrTrapP(tail(refs), body, blocks, blkidx);
    } else {
      return null;
    }
  }
}

/** Attempts SIMD auto-vectorization on one canonical unit-stride or 2x-unrolled loop `lp`: `(new-fn . vhdr-name)` or nil. */
export function xaAirOptLvTryLoop(fn: unknown, fx: unknown, lp: unknown, iv: unknown): unknown {
  const step = (al_truthy(al_vec_ref(iv, 2n)) ? 8n : 1n);
  const s1P = al_bool((al_vec_ref(iv, 5n) === step));
  const s2P = al_bool((al_vec_ref(iv, 5n) === al_wrap((2n * step))));
  const hblk = al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n));
  const closed = xaAirOptLoopClosedP(
    al_vec_ref(lp, 2n),
    al_vec_ref(lp, 0n),
    al_vec_ref(lp, 1n),
    al_vec_ref(fx, 0n),
    al_vec_ref(fx, 1n)
  );
  const closedTrap = (
    al_truthy(closed)
      ? closed
      : xaAirOptLvClosedOrTrapP(al_vec_ref(lp, 2n), al_vec_ref(lp, 0n), al_vec_ref(lp, 1n), al_vec_ref(fx, 0n), al_vec_ref(fx, 1n))
  );
  const noMap = xaAirOptLicmTagP(xaAirFnAttrs(fn), "acr-preempt");
  if ((!(al_eq(al_vec_ref(iv, 8n), sym("add")) &&
    (al_truthy(s1P) || al_truthy(s2P)) &&
    al_truthy(xaAirOptLvPureBlkP(hblk))))) {
    return null;
  } else if (al_truthy(s2P)) {
    const mm2 = (al_truthy(closed) ? xaAirOptLvMatchFltMm(lp, iv, fx) : null);
    if ((!(mm2 === null))) {
      return xaAirOptLvEmitFltMm(fn, fx, lp, iv, mm2);
    } else {
      const fr2 = (al_truthy(closed) ? xaAirOptLvTryF64Red(fn, fx, lp, iv) : null);
      if ((!(fr2 === null))) {
        return fr2;
      } else if (al_truthy(noMap)) {
        return null;
      } else {
        return xaAirOptLvSTry(fn, fx, lp, iv);
      }
    }
  } else {
    const s1 = (al_truthy(closed) ? xaAirOptLvMatchBeq(lp, iv, fx) : null);
    if ((!(s1 === null))) {
      return xaAirOptLvEmitBeq(fn, fx, lp, iv, s1);
    } else {
      const s2 = (al_truthy(closed) ? xaAirOptLvMatchRedDirect(lp, iv, fx) : null);
      if ((!(s2 === null))) {
        return xaAirOptLvEmitI64Red(fn, fx, lp, iv, s2);
      } else {
        const s3 = (al_truthy(closedTrap) ? xaAirOptLvMatchRedChk61(lp, iv, fx) : null);
        if ((!(s3 === null))) {
          return xaAirOptLvEmitI64Red(fn, fx, lp, iv, s3);
        } else {
          const s4 = (al_truthy(closed) ? xaAirOptLvMatchI32Sumdot(lp, iv, fx) : null);
          if ((!(s4 === null))) {
            const r4 = (
              al_eq(al_vec_ref(s4, 0n), sym("u8sdot"))
                ? xaAirOptLvEmitU8Sdot(fn, fx, lp, iv, s4)
                : xaAirOptLvEmitI32Sumdot(fn, fx, lp, iv, s4)
            );
            if ((!(r4 === null))) {
              return r4;
            } else if (al_truthy(noMap)) {
              return null;
            } else {
              return xaAirOptLvSTry(fn, fx, lp, iv);
            }
          } else {
            const s5 = (al_truthy(closedTrap) ? xaAirOptLvMatchIntMm(lp, iv, fx) : null);
            if ((!(s5 === null))) {
              return xaAirOptLvEmitIntMm(fn, fx, lp, iv, s5);
            } else {
              const s6 = (al_truthy(closed) ? xaAirOptLvMatchFltMm(lp, iv, fx) : null);
              if ((!(s6 === null))) {
                return xaAirOptLvEmitFltMm(fn, fx, lp, iv, s6);
              } else {
                const s6b = (al_truthy(closed) ? xaAirOptLvTryF64Red(fn, fx, lp, iv) : null);
                if ((!(s6b === null))) {
                  return s6b;
                } else {
                  const s7 = ((al_truthy(closed) && (!al_truthy(noMap))) ? xaAirOptLvMatchMap(lp, iv, fx) : null);
                  if ((!(s7 === null))) {
                    return xaAirOptLvEmitMap(fn, fx, lp, iv, s7);
                  } else if (al_truthy(noMap)) {
                    return null;
                  } else {
                    return xaAirOptLvSTry(fn, fx, lp, iv);
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}

/** Tries vectorization on the headers `hdrs` (inner loops first): returns `(fn done real-p)` or nil. */
export function xaAirOptLvTryHdrs(hdrs: unknown, fn: unknown, fx: unknown, done: unknown): unknown {
  if ((hdrs === null)) {
    return null;
  } else {
    const h = head(hdrs);
    const hn = xaAirBlkName(al_vec_ref(al_vec_ref(fx, 0n), h));
    const bi = al_vec_ref(fx, 1n);
    const key = ("vec:" + hn);
    const skip = (
      al_bool(done.has(key)) ||
      (
        al_bool(bi.has((hn + "_lf0"))) ||
        (
          al_bool(bi.has((hn + "_lvd0"))) ||
          (al_bool(bi.has((hn + "_lve0"))) || al_bool(bi.has((hn + "_vec0"))))
        )
      )
    );
    const lp = (al_truthy(skip) ? null : xaAirOptLoopRec(h, fx));
    const iv = ((lp === null) ? null : xaAirOptLoopIv(lp, fx));
    if (al_truthy(skip)) {
      return xaAirOptLvTryHdrs(tail(hdrs), fn, fx, mapPut(done, key, true));
    } else if (((iv === null) && (!(lp === null)))) {
      return xaAirOptLvTryHdrs(tail(hdrs), fn, fx, mapPut(done, key, true));
    } else if (((!(lp === null)) && al_eq(al_vec_ref(lp, 4n), sym("entry")))) {
      return [xaAirOptLoopCanonEntry(fn, fx), done, null];
    } else {
      const r = ((lp === null) ? xaAirOptLvUTry(fn, fx, h) : xaAirOptLvTryLoop(fn, fx, lp, iv));
      if (al_eq(r, sym("entry"))) {
        return [xaAirOptLoopCanonEntry(fn, fx), done, null];
      } else if (((r === null) || (!al_truthy(xaAirOptLoopFnOkP(head(r)))))) {
        return xaAirOptLvTryHdrs(tail(hdrs), fn, fx, mapPut(done, key, true));
      } else {
        return [head(r), xaAirOptLvDoneVhs(mapPut(done, key, true), (pairp(tail(r)) ? tail(r) : [tail(r)])), true];
      }
    }
  }
}

/**
 * `done` with the vectorization, strength-reduction and unrolling keys of every new vector header name of `vhs` set,
 * so later phases leave the vector loops (both arms of a dual-width rewrite) alone.
 */
export function xaAirOptLvDoneVhs(done: unknown, vhs: unknown): unknown {
  if ((vhs === null)) {
    return done;
  } else {
    return xaAirOptLvDoneVhs(mapPut(mapPut(mapPut(done, ("vec:" + head(vhs)), true), ("lsr:" + head(vhs)), true), ("unroll:" + head(vhs)), true), tail(vhs));
  }
}

/** Runs loop `f64` box unboxing once, then SIMD auto-vectorization until no candidate remains or `left` is spent. */
export function xaAirOptLoopVecPhase(fn0: unknown, done0: unknown, cnt: bigint, left: bigint): unknown {
  const ubP = al_bool((!done0.has("ubx")));
  const fn1 = (al_truthy(ubP) ? xaAirOptLvUnboxF64Fn(fn0, 8n) : fn0);
  const fn = (al_eq(fn1, fn0) ? fn0 : xaAirOptLFnCore(fn1));
  const cnt1 = (al_eq(fn1, fn0) ? cnt : al_wrap((cnt + 1n)));
  const done = (al_truthy(ubP) ? mapPut(done0, "ubx", true) : done0);
  const fx = (((left <= 0n) || (al_len(xaAirFnBlocks(fn)) > 600n)) ? null : xaAirOptLoopFcx(fn));
  if ((fx === null)) {
    return [fn, done, cnt1];
  } else {
    const r = xaAirOptLvTryHdrs(xaAirOptLicmHeaders(al_vec_ref(fx, 4n), al_vec_ref(fx, 6n), null), fn, fx, done);
    if ((r === null)) {
      return [fn, done, cnt1];
    } else {
      return xaAirOptLoopVecPhase(nth(0n, r), nth(1n, r), (al_truthy(nth(2n, r)) ? al_wrap((cnt1 + 1n)) : cnt1), al_wrap((left - 1n)));
    }
  }
}

/**
 * Map fixtures over a loop-carried `dst`: `lp_fcarry` stores on every iteration (vectorized), `lp_fcond` skips the
 * store on odd `i` and `lp_fswap` hands another vector back to the header (both must stay scalar).
 */
export function xaAirOptLvStSrc(): unknown {
  return (xaAirOptLvStFn("lp_fcarry", "      (jump st))\n", "(hdr mv i2)") + xaAirOptLvStFn("lp_fcond", "      (= (bt i64) (l.and i (i 1)))\n      (= (on b1) (l.eq bt (i 0)))\n      (br on st (lat dv)))\n", "(hdr mv i2)") + xaAirOptLvStFn("lp_fswap", "      (jump st))\n", "(hdr a i2)") + xaAirOptLvStFn("lp_fslow", ("      (= (el i64) (l.load (type i64) e (i 3)))\n      (= (ok b1) (l.ult i el))\n      (br ok st slow))\n" + "    (block slow () (attrs cold)\n      (= (r val) (call.rt (sym rt_b_vec_ref) e e))\n      (jump st))\n"), "(hdr mv i2)") + xaAirOptLvStFmm("lp_amin", "(lat x a)", "      (ret cv)))\n") + xaAirOptLvStFmm("lp_fcache", "(lat x nl)", ("      (= (cb i64) (l.val.bits cv))\n      (= (cn b1) (l.eq cb (i 7)))\n      (br cn rebox back))\n" + "    (block rebox ()\n      (= (p ptr) (l.alloc (i 16) (i 4312)))\n      (l.store (type f64) p (i 8) acc)\n" + "      (= (bx val) (l.tag p (i 5)))\n      (ret bx))\n    (block back ()\n      (ret cv)))\n")));
}

/**
 * One 3-block `f64` minimum fixture named `name` whose winning edge is the block reference text `win` (the other edge
 * keeps the accumulator and the second value `cv`, entered as the box `b` the accumulator loads) and whose exit block
 * `done` holds the text `exit`.
 */
export function xaAirOptLvStFmm(name: unknown, win: unknown, exit: unknown): unknown {
  return ("  (func " + name + " ((a val ((kind f64-vec))) (n i64) (b val ((kind f64)))) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div) loop-opt)\n" + "    (block entry ((a val ((kind f64-vec))) (n i64) (b val ((kind f64))))\n" + "      (= (b0 f64) (l.load (type f64) b (i 3)))\n" + "      (jump (hdr (i 0) b0 b)))\n" + "    (block hdr ((i i64) (acc f64) (cv val)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (x f64) (l.loadx (type f64) a i (i 8) (i 11)))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (= (lt b1) (l.fcmp (sym olt) x acc))\n" + "      (= (nl val) (h.const nil))\n" + "      (br lt " + win + " (lat acc cv)))\n" + "    (block lat ((m f64) (cc val))\n" + "      (jump (hdr i2 m cc)))\n" + "    (block done ()\n" + exit);
}

/**
 * One `dst[i] = a[i] * k` fixture named `name` (with a spare generic vector `e`): the `body` block text runs after
 * the header guard, block `st` stores and jumps to the latch `lat`, whose back edge is the block reference text
 * `back`.
 */
export function xaAirOptLvStFn(name: unknown, body: unknown, back: unknown): unknown {
  return ("  (func " + name + " ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (e val ((kind vec))) (n i64) (k f64)) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div) loop-opt)\n" + "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (e val ((kind vec))) (n i64) (k f64))\n" + "      (jump (hdr d (i 0))))\n" + "    (block hdr ((dv val ((kind f64-vec))) (i i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + body + "    (block st ()\n" + "      (= (xa f64) (l.loadx (type f64) a i (i 8) (i 11)))\n" + "      (= (xm f64) (l.fmul xa k))\n" + "      (l.storex (type f64) dv i (i 8) (i 11) xm)\n" + "      (jump (lat dv)))\n" + "    (block lat ((mv val ((kind f64-vec))))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump " + back + "))\n" + "    (block done ()\n" + "      (ret dv)))\n");
}

/**
 * Carried-`dst` map (a dual-width `f64` map whose stripped form is the 2-lane loop), cold-call map, second-value
 * min/max, and soundness guard checks over the transformed loop self-test module `m`: nil when all pass, else
 * failures.
 */
export function xaAirOptLvStChecks(m: unknown): unknown {
  return xaAirOptLicmStFails(
    [
      xaAirOptLicmStCheck(
        (
          (xaAirOptLoopStN(m, "lp_fcarry", "v.mul") === 2n)
            ? xaAirOptLvStDualOk(m, "lp_fcarry", 2n, 1n)
            : null
        ),
        "loop-vec-carried-map"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_fcond", "v.mul") === 0n)),
        "loop-vec-cond-store-kept"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_fswap", "v.mul") === 0n)),
        "loop-vec-swapped-dst-kept"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_fslow", "v.mul") === 0n)),
        "loop-vec-cold-call-kept"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_amin", "v.min") === 0n)),
        "loop-vec-fmm-carry-kept"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_fcache", "v.min") === 1n)),
        "loop-vec-fmm-cache"
      ),
      xaAirOptLicmStCheck(xaAirOptLvStSarOvfOkP(), "loop-sar-u-ovf-kept"),
      xaAirOptLicmStCheck(xaAirOptLvStVsumDomOkP(), "vsum-jump-dom-kept")
    ],
    null
  );
}

/** Verify `xa-air-opt-loop-fn` does not BCE-version `(l.sub (l.sar (l.add x 80) 3) base)` where `x + 80` can wrap. */
// local
function xaAirOptLvStSarOvfOkP(): unknown {
  const s = "(air-module m (func f ((v val ((kind u8-vec))) (i0 val (fix)) (lim val (fix)) (base i64)) -> (i64) (attrs loop-opt) (block entry ((v val ((kind u8-vec))) (i0 val (fix)) (lim val (fix)) (base i64)) (= (ln i64) (l.load (type i64) v (i 3))) (jump hdr i0 (i 0))) (block hdr ((bi val (fix)) (acc i64)) (attrs loop-header) (= (x i64) (l.val.bits bi)) (= (lm i64) (l.val.bits lim)) (= (c b1) (l.lt x lm)) (br c bd done)) (block bd () (= (x1 i64) (l.add x (i 80))) (= (u1 i64) (l.sar x1 (i 3))) (= (idx i64) (l.sub u1 base)) (= (ok b1) (l.ult idx ln)) (br ok rd oob)) (block rd () (= (b i8) (l.loadx (type i8) v idx (i 1) (i 11))) (= (bu i64) (l.zext (type i64) b)) (= (nacc i64) (l.add acc bu)) (= (nx i64) (l.add x (i 8))) (= (nbi val) (l.fix.word nx) (attr tag0 t)) (jump hdr nbi nacc)) (block oob () (attrs cold) (trap (sym bounds))) (block done () (ret acc))))";
  const m0 = tail(xaAirParseMod(head(xaStdParseLisp(s))));
  const f1 = xaAirOptLoopFn(head(xaAirModFuncs(m0)));
  return al_bool((xaAirOptLoopStCount(xaAirFnBlocks(f1), 0n, al_len(xaAirFnBlocks(f1)), sym("loop-header"), 0n) === 1n));
}

/** Verify `xa-air-opt-licm-vsum-fn` does not clone a `jump` exit block when the post-loop block uses header/exit defs. */
// local
function xaAirOptLvStVsumDomOkP(): unknown {
  const s = "(air-module m (func f ((v val ((kind u8-vec))) (n i64) (acc0 i64)) -> (i64) (attrs (effects read write alloc move hp trap div) loop-opt) (block entry ((v val ((kind u8-vec))) (n i64) (acc0 i64)) (jump hdr (i 0) acc0)) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.ge i n)) (br c ex bd)) (block ex () (= (ev i64) (l.add acc (i 7))) (jump after)) (block after () (= (out i64) (l.add ev i)) (ret out)) (block bd () (= (s val) (call.rt (sym rt_b_u8_vec_sum) v)) (= (sw i64) (l.val.bits s)) (= (su i64) (l.sar sw (i 3))) (= (nacc i64) (l.add acc su)) (= (ni i64) (l.add i (i 1))) (jump hdr ni nacc))))";
  const m0 = tail(xaAirParseMod(head(xaStdParseLisp(s))));
  const f0 = head(xaAirModFuncs(m0));
  const f1 = xaAirOptLicmVsumFn(f0);
  const m1 = xaAirMkMod(xaAirModName(m0), xaAirModAttrs(m0), xaAirModData(m0), [f1]);
  return (al_eq(f1, f0) ? head(xaAirVerifyMod(m1)) : null);
}

/**
 * Top-level `'u` linear form `(1 nil nil q+c)` for `(l.sar (l.add|l.sub X (8*q)) 3)` or that shift plus/minus a small
 * constant `|c| <= 2^20` (no invariant terms or negative scale, so `0 <= u + q + c < len` guarantees `X + 8*q` never
 * wraps).
 */
export function xaAirOptLoopIdxSarU(i: unknown, iv: unknown, fx: unknown): unknown {
  const op = xaAirOptLoopDefOp(i, fx);
  const as = xaAirOptLoopDefArgs(i, fx);
  if ((!(xaListLen(as) === 2n))) {
    return null;
  } else if ((al_equal(op, "l.sar") && al_equal(xaAirOptLoopImm(nth(1n, as)), 3n))) {
    return xaAirOptLoopLinSarU(nth(0n, as), iv, fx);
  } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub"))) {
    const subP = al_equal(op, "l.sub");
    const a0 = nth(0n, as);
    const a1 = nth(1n, as);
    const k0 = xaAirOptLoopImm(a0);
    const k1 = xaAirOptLoopImm(a1);
    const sr = ((numberp(k1) && (k1 >= -1048576n) && (k1 <= 1048576n)) ? cons(a0, (al_truthy(subP) ? (0n - k1) : k1)) : (((!al_truthy(subP)) && numberp(k0) && (k0 >= -1048576n) && (k0 <= 1048576n)) ? cons(a1, k0) : null));
    const base = ((sr === null) ? null : xaAirOptLoopIdxSarUBase(head(sr), iv, fx));
    if ((base === null)) {
      return null;
    } else {
      return [1n, null, null, al_wrap((nth(3n, base) + tail(sr)))];
    }
  } else {
    return null;
  }
}

/** Unwrap `(l.sar x 3)` into `xa-air-opt-loop-lin-sar-u`, else nil. */
// local
function xaAirOptLoopIdxSarUBase(a: unknown, iv: unknown, fx: unknown): unknown {
  const as = xaAirOptLoopDefArgs(a, fx);
  if ((al_equal(xaAirOptLoopDefOp(a, fx), "l.sar") &&
    (xaListLen(as) === 2n) &&
    al_equal(xaAirOptLoopImm(nth(1n, as)), 3n))) {
    return xaAirOptLoopLinSarU(nth(0n, as), iv, fx);
  } else {
    return null;
  }
}

/**
 * Linear form `(1 nil nil q)` in `'u` for `(l.sar (l.add|l.sub X (8*q)) 3)` over a tagged IV `X` (`|q| <= 2^20`),
 * unifying multi-word byte offsets (`bytes-u32-at s (+ i 4)` first & last-byte checks) into one BCE group.
 */
export function xaAirOptLoopLinSarU(x: unknown, iv: unknown, fx: unknown): unknown {
  const op = xaAirOptLoopDefOp(x, fx);
  const as = xaAirOptLoopDefArgs(x, fx);
  const subP = al_equal(op, "l.sub");
  if ((!((al_equal(op, "l.add") || al_truthy(subP)) && (xaListLen(as) === 2n)))) {
    return null;
  } else {
    const a0 = nth(0n, as);
    const a1 = nth(1n, as);
    const k0 = xaAirOptLoopImm(a0);
    const k1 = xaAirOptLoopImm(a1);
    const pn = al_vec_ref(iv, 1n);
    const k = ((numberp(k1) && al_truthy(xaAirOptLoopXP(a0, pn, true, fx))) ? (al_truthy(subP) ? (0n - k1) : k1) : (((!al_truthy(subP)) && numberp(k0) && al_truthy(xaAirOptLoopXP(a1, pn, true, fx))) ? k0 : null));
    if ((numberp(k) && ((k & 7n) === 0n))) {
      const q = (k >> 3n);
      if (((q >= -1048576n) && (q <= 1048576n))) {
        return [1n, null, null, q];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Collect all single-result `i64` SSA instruction defs across every block in the function (excluding block params). */
export function xaAirS3CollectDefs(blocks: readonly unknown[], b: bigint, nb: bigint, defM: unknown): unknown {
  if ((b >= nb)) {
    return defM;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirS3CollectDefs(blocks, al_wrap((b + 1n)), nb, xaAirS3CollectInsts(insts, 0n, al_len(insts), defM));
  }
}

// local
function xaAirS3CollectInsts(insts: readonly unknown[], i: bigint, n: bigint, defM: unknown): unknown {
  if ((i >= n)) {
    return defM;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    return xaAirS3CollectInsts(insts, al_wrap((i + 1n)), n, (
      (pairp(ds) && (tail(ds) === null) && al_equal(al_str(xaAirVDstType(head(ds))), "i64"))
        ? mapPut(defM, xaAirVDstName(head(ds)), ins)
        : defM
    ));
  }
}

/** Bounded 3-round unsigned bit-width propagation over function-wide `def-m` (monotone, no phi cycles). */
export function xaAirS3PropUw(blocks: readonly unknown[], rounds: bigint, uwM: unknown, valtbl: unknown): unknown {
  if ((rounds <= 0n)) {
    return uwM;
  } else {
    return xaAirS3PropUw(blocks, al_wrap((rounds - 1n)), xaAirS3UwBlks(blocks, 0n, al_len(blocks), uwM, valtbl), valtbl);
  }
}

// local
function xaAirS3UwBlks(blocks: readonly unknown[], b: bigint, nb: bigint, uwM: unknown, valtbl: unknown): unknown {
  if ((b >= nb)) {
    return uwM;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirS3UwBlks(blocks, al_wrap((b + 1n)), nb, xaAirS3UwInsts(insts, 0n, al_len(insts), uwM, valtbl), valtbl);
  }
}

// local
function xaAirS3UwInsts(insts: readonly unknown[], i: bigint, n: bigint, uwM: unknown, valtbl: unknown): unknown {
  if ((i >= n)) {
    return uwM;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) && (tail(ds) === null) && al_equal(al_str(xaAirVDstType(head(ds))), "i64"))) {
      const d0 = xaAirVDstName(head(ds));
      const nw = xaAirS3InstUw(al_str(xaAirInstOp(ins)), xaAirInstArgs(ins), uwM, valtbl);
      const cur = (uwM.get(d0) ?? null);
      return xaAirS3UwInsts(insts, al_wrap((i + 1n)), n, (((nw >= 0n) && (nw < 64n) && ((cur === null) || (nw < cur))) ? mapPut(uwM, d0, nw) : uwM), valtbl);
    } else {
      return xaAirS3UwInsts(insts, al_wrap((i + 1n)), n, uwM, valtbl);
    }
  }
}

/** True when `op` is a signed/equality 64-bit integer comparison safe for `shl 3` cancellation under `fits60`. */
export function xaAirS3CmpOpP(op: unknown): unknown {
  return (
    al_equal(op, "l.eq") ||
    (
      al_equal(op, "l.ne") ||
      (
        al_equal(op, "l.lt") ||
        (al_equal(op, "l.le") || (al_equal(op, "l.gt") || al_equal(op, "l.ge")))
      )
    )
  );
}

/** Match `(l.shl x (i 3))` with `fits60(x)` -> `x`, else nil. */
export function xaAirS3Shl3Fit(v: unknown, defM: unknown, uwM: unknown, valtbl: unknown): unknown {
  const ins = (defM.get(v) ?? null);
  if ((ins === null)) {
    return null;
  } else {
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "l.shl") &&
      pairp(as) &&
      pairp(tail(as)) &&
      (tail(tail(as)) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n) &&
      al_truthy(xaAirS3Fits60P(xaAirVOpArg1(nth(0n, as)), defM, uwM, valtbl)))) {
      return xaAirVOpArg1(nth(0n, as));
    } else {
      return null;
    }
  }
}

/** Match `(l.and (l.shl x (i 3)) (i M))` (either order) with `M >= 0` and `(M & 7) == 0` -> `(cons x (fxshr M 3))`. */
export function xaAirS3AndShl3(v: unknown, defM: unknown): unknown {
  const ins = (defM.get(v) ?? null);
  if ((ins === null)) {
    return null;
  } else {
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((!(al_equal(op, "l.and") && pairp(as) && pairp(tail(as)) && (tail(tail(as)) === null)))) {
      return null;
    } else {
      const t0 = xaAirVOpTag(nth(0n, as));
      const t1 = xaAirVOpTag(nth(1n, as));
      const vp = ((al_eq(t0, sym("var")) && al_eq(t1, sym("imm-i"))) ? cons(xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(1n, as))) : ((al_eq(t1, sym("var")) && al_eq(t0, sym("imm-i"))) ? cons(xaAirVOpArg1(nth(1n, as)), xaAirVOpArg1(nth(0n, as))) : null));
      if ((vp === null)) {
        return null;
      } else {
        const m = tail(vp);
        const sins = (defM.get(head(vp)) ?? null);
        if ((al_truthy(xaAirS3FixnumP(m)) &&
          (m >= 0n) &&
          ((m & 7n) === 0n) &&
          (!(sins === null)) &&
          al_equal(al_str(xaAirInstOp(sins)), "l.shl") &&
          al_truthy((() => {
            const sas = xaAirInstArgs(sins);
            return (
              pairp(sas) &&
              (
                pairp(tail(sas)) &&
                (
                  al_bool((tail(tail(sas)) === null)) &&
                  (
                    al_eq(xaAirVOpTag(nth(0n, sas)), sym("var")) &&
                    (al_eq(xaAirVOpTag(nth(1n, sas)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, sas)), 3n))
                  )
                )
              )
            );
          })()))) {
          return cons(xaAirVOpArg1(nth(0n, xaAirInstArgs(sins))), (m >> 3n));
        } else {
          return null;
        }
      }
    }
  }
}

/** Peel up to `d` invariant `l.add` addends and optional +1 lane step from `idx` down to the IV: `(invs . delta)` or nil. */
export function xaAirOptLvFrPeelIdx(idx: unknown, iv: unknown, lp: unknown, fx: unknown, invs: unknown, delta: bigint, d: bigint): unknown {
  const pn = al_vec_ref(iv, 1n);
  const pval = al_vec_ref(iv, 2n);
  const unit = (al_truthy(pval) ? 8n : 1n);
  if (((al_truthy(pval) && al_truthy(xaAirOptLoopXP(idx, pn, true, fx))) ||
    ((!al_truthy(pval)) && al_truthy(xaAirOptLoopUP(idx, pn, null, fx))))) {
    if (((delta === 0n) || (delta === 1n))) {
      return cons(reverse(invs), delta);
    } else {
      return null;
    }
  } else if ((d <= 0n)) {
    return null;
  } else if ((al_equal(xaAirOptLoopDefOp(idx, fx), "l.add") &&
    (xaListLen(xaAirOptLoopDefArgs(idx, fx)) === 2n))) {
    const as = xaAirOptLoopDefArgs(idx, fx);
    const a0 = nth(0n, as);
    const a1 = nth(1n, as);
    const k0 = xaAirOptLoopImm(a0);
    const k1 = xaAirOptLoopImm(a1);
    if (al_equal(k1, unit)) {
      return xaAirOptLvFrPeelIdx(a0, iv, lp, fx, invs, al_wrap((delta + 1n)), al_wrap((d - 1n)));
    } else if (al_equal(k0, unit)) {
      return xaAirOptLvFrPeelIdx(a1, iv, lp, fx, invs, al_wrap((delta + 1n)), al_wrap((d - 1n)));
    } else if (al_truthy(xaAirOptLoopInvI64P(a1, lp, fx))) {
      return xaAirOptLvFrPeelIdx(a0, iv, lp, fx, cons(a1, invs), delta, al_wrap((d - 1n)));
    } else if (al_truthy(xaAirOptLoopInvI64P(a0, lp, fx))) {
      return xaAirOptLvFrPeelIdx(a1, iv, lp, fx, cons(a0, invs), delta, al_wrap((d - 1n)));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Match `(l.loadx (type f64) base idx sc 11|19)` from invariant `f64-vec`: `(list base invs delta)` or nil. */
export function xaAirOptLvFrLd(op: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const ins = (al_truthy(xaAirOptLicmVarP(op)) ? xaAirOptLoopDef(nth(1n, op), fx) : null);
  const as = (
    ((!(ins === null)) && al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.loadx"))
      ? xaAirInstArgs(ins)
      : null
  );
  const sc = ((xaListLen(as) === 5n) ? xaAirOptLoopImm(nth(3n, as)) : null);
  const disp = ((xaListLen(as) === 5n) ? xaAirOptLoopImm(nth(4n, as)) : null);
  const wantSc = (al_truthy(al_vec_ref(iv, 2n)) ? 1n : 8n);
  const d0 = (al_equal(disp, 11n) ? 0n : (al_equal(disp, 19n) ? 1n : -1n));
  if (((d0 >= 0n) &&
    al_equal(sc, wantSc) &&
    pairp(nth(0n, as)) &&
    al_eq(head(nth(0n, as)), sym("imm-type")) &&
    al_equal(al_str(nth(1n, nth(0n, as))), "f64") &&
    al_truthy(xaAirOptLicmVarP(nth(1n, as))) &&
    al_truthy(xaAirOptLoopKindP(xaAirOptLicmFactsOf(nth(1n, nth(1n, as)), al_vec_ref(fx, 2n)), "f64-vec")) &&
    al_truthy(xaAirOptLoopInvP(nth(1n, as), lp, fx)))) {
    const p = xaAirOptLvFrPeelIdx(nth(2n, as), iv, lp, fx, null, d0, 4n);
    if ((p === null)) {
      return null;
    } else {
      return [nth(1n, as), head(p), tail(p)];
    }
  } else {
    return null;
  }
}

/** Match a pure `f64` per-lane expression tree at lane `delta` (depth <= 6): `'ld`, `'sc`, `'un`, `'bin`, or `'fma`. */
export function xaAirOptLvFrTree(op: unknown, delta: bigint, lp: unknown, iv: unknown, fx: unknown, d: bigint): unknown {
  if (((d > 6n) ||
    (!al_truthy(xaAirOptLicmVarP(op))) ||
    (!(al_equal(xaAirOptLicmTypeOf(nth(1n, op), al_vec_ref(fx, 2n)), "f64"))))) {
    return null;
  } else if (al_truthy((() => {
    const ld = xaAirOptLvFrLd(op, lp, iv, fx);
    return (al_bool((!(ld === null))) && al_bool((nth(2n, ld) === delta)));
  })())) {
    const ld = xaAirOptLvFrLd(op, lp, iv, fx);
    return [sym("ld"), nth(0n, ld), nth(1n, ld)];
  } else if ((al_truthy(xaAirOptLoopInvP(op, lp, fx)) ||
    (al_equal(xaAirOptLoopDefOp(op, fx), "l.bitcast") &&
      (xaListLen(xaAirOptLoopDefArgs(op, fx)) === 2n) &&
      numberp(xaAirOptLoopImm(nth(1n, xaAirOptLoopDefArgs(op, fx))))))) {
    return [sym("sc"), op];
  } else {
    return xaAirOptLvFrTreeOp(op, delta, lp, iv, fx, d);
  }
}

/** Arithmetic node case of `xa-air-opt-lv-fr-tree` (mutual helper, zero non-tail self-recursion). */
export function xaAirOptLvFrTreeOp(op: unknown, delta: bigint, lp: unknown, iv: unknown, fx: unknown, d: bigint): unknown {
  const iop = xaAirOptLoopDefOp(op, fx);
  const as = xaAirOptLoopDefArgs(op, fx);
  const vop = xaAirOptLvMapVop(iop, "f64");
  const site = xaAirOptLicmSite(nth(1n, op), al_vec_ref(fx, 2n), al_vec_ref(fx, 0n));
  if (((vop === null) ||
    al_equal(vop, "v.min") ||
    al_equal(vop, "v.max") ||
    (site === null) ||
    (!((al_vec_ref(lp, 1n)).has(nth(0n, site)))))) {
    return null;
  } else if ((al_equal(vop, "v.sqrt") && (xaListLen(as) === 1n))) {
    const tx = xaAirOptLvFrTree(nth(0n, as), delta, lp, iv, fx, al_wrap((d + 1n)));
    if (al_truthy(tx)) {
      return [sym("un"), vop, tx];
    } else {
      return null;
    }
  } else if ((al_equal(vop, "v.fma") && (xaListLen(as) === 3n))) {
    const tx = xaAirOptLvFrTree(nth(0n, as), delta, lp, iv, fx, al_wrap((d + 1n)));
    const ty = (al_truthy(tx) ? xaAirOptLvFrTree(nth(1n, as), delta, lp, iv, fx, al_wrap((d + 1n))) : null);
    const tz = (al_truthy(ty) ? xaAirOptLvFrTree(nth(2n, as), delta, lp, iv, fx, al_wrap((d + 1n))) : null);
    if (al_truthy(tz)) {
      return [sym("fma"), tx, ty, tz];
    } else {
      return null;
    }
  } else if ((xaListLen(as) === 2n)) {
    const tx = xaAirOptLvFrTree(nth(0n, as), delta, lp, iv, fx, al_wrap((d + 1n)));
    const ty = (al_truthy(tx) ? xaAirOptLvFrTree(nth(1n, as), delta, lp, iv, fx, al_wrap((d + 1n))) : null);
    if (al_truthy(ty)) {
      return [sym("bin"), vop, tx, ty];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Collect `(list lds scs has-ld nops)` from tree worklist `wl` (deduplicated). */
export function xaAirOptLvFrScan(wl: unknown, lds: unknown, scs: unknown, hasLd: unknown, nops: bigint): unknown {
  if ((wl === null)) {
    return [lds, scs, hasLd, nops];
  } else {
    const nd = head(wl);
    const tg = (pairp(nd) ? head(nd) : null);
    if (al_eq(tg, sym("ld"))) {
      const lk = cons(nth(1n, nd), nth(2n, nd));
      return xaAirOptLvFrScan(tail(wl), (al_truthy(xaAirOptLvMemOpP(lk, lds)) ? lds : cons(lk, lds)), scs, true, nops);
    } else if (al_eq(tg, sym("sc"))) {
      const s = nth(1n, nd);
      return xaAirOptLvFrScan(tail(wl), lds, (al_truthy(xaAirOptLvMemOpP(s, scs)) ? scs : cons(s, scs)), hasLd, nops);
    } else if (al_eq(tg, sym("un"))) {
      return xaAirOptLvFrScan(cons(nth(2n, nd), tail(wl)), lds, scs, hasLd, al_wrap((nops + 1n)));
    } else if (al_eq(tg, sym("bin"))) {
      return xaAirOptLvFrScan(cons(nth(2n, nd), cons(nth(3n, nd), tail(wl))), lds, scs, hasLd, al_wrap((nops + 1n)));
    } else if (al_eq(tg, sym("fma"))) {
      return xaAirOptLvFrScan(cons(nth(1n, nd), cons(nth(2n, nd), cons(nth(3n, nd), tail(wl)))), lds, scs, hasLd, al_wrap((nops + 1n)));
    } else {
      return xaAirOptLvFrScan(tail(wl), lds, scs, hasLd, nops);
    }
  }
}

/** True when latch arg `la` unconditionally resets cache param `cnm` to `nil` and `cnm` has no in-loop uses (2 exit uses). */
export function xaAirOptLvFrCacheLaOkP(la: unknown, cnm: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  return (
    al_equal(xaAirOptLoopDefOp(la, fx), "h.const") &&
    (
      al_equal(xaAirOptLoopDefArgs(la, fx), [[sym("imm-nil")]]) &&
      al_bool((xaAirOptLvVarUses(blocks, 0n, al_len(blocks), [sym("var"), cnm], 0n) === 2n))
    )
  );
}

/** Classify header params `hps[k..]`: returns `(accs . cidxs)` when every param is IV, invariant, proven cache, or `f64` acc. */
export function xaAirOptLvFrParams(hps: unknown, k: bigint, iv: unknown, lp: unknown, cmap: unknown, fx: unknown, accs: unknown, cidxs: unknown): unknown {
  if ((hps === null)) {
    return cons(reverse(accs), reverse(cidxs));
  } else {
    const p = head(hps);
    const pn = nth(0n, p);
    const la = nth(k, al_vec_ref(lp, 6n));
    if (((k === al_vec_ref(iv, 0n)) || al_equal(la, [sym("var"), pn]))) {
      return xaAirOptLvFrParams(tail(hps), al_wrap((k + 1n)), iv, lp, cmap, fx, accs, cidxs);
    } else if ((cmap.has(k) && al_truthy(xaAirOptLvFrCacheLaOkP(la, pn, fx)))) {
      return xaAirOptLvFrParams(tail(hps), al_wrap((k + 1n)), iv, lp, cmap, fx, accs, cons(k, cidxs));
    } else if (al_equal(nth(1n, p), "f64")) {
      return xaAirOptLvFrParams(tail(hps), al_wrap((k + 1n)), iv, lp, cmap, fx, cons(k, accs), cidxs);
    } else {
      return null;
    }
  }
}

/** Match Mode A update of `f64` acc `(k, pn)` at lane `delta`: `('ufma tx ty)` or `('ubin vop af t)` or nil. */
export function xaAirOptLvFrUpdA(la: unknown, pn: unknown, delta: bigint, lp: unknown, iv: unknown, fx: unknown): unknown {
  const op = xaAirOptLoopDefOp(la, fx);
  const as = xaAirOptLoopDefArgs(la, fx);
  const av = [sym("var"), pn];
  if ((al_equal(op, "l.fma") && (xaListLen(as) === 3n) && al_equal(nth(2n, as), av))) {
    const tx = xaAirOptLvFrTree(nth(0n, as), delta, lp, iv, fx, 0n);
    const ty = (al_truthy(tx) ? xaAirOptLvFrTree(nth(1n, as), delta, lp, iv, fx, 0n) : null);
    if ((al_truthy(tx) &&
      al_truthy(ty) &&
      al_truthy(nth(2n, xaAirOptLvFrScan([tx, ty], null, null, null, 0n))))) {
      return [sym("ufma"), tx, ty];
    } else {
      return null;
    }
  } else if (((xaListLen(as) === 2n) &&
    (al_equal(op, "l.fadd") || al_equal(op, "l.fsub") || al_equal(op, "l.fmul")))) {
    const vop = xaAirOptLvMapVop(op, "f64");
    const af = al_equal(nth(0n, as), av);
    const bs = al_equal(nth(1n, as), av);
    const t0 = ((al_truthy(af) && (!al_truthy(bs))) ? xaAirOptLvFrTree(nth(1n, as), delta, lp, iv, fx, 0n) : ((al_truthy(bs) && (!al_truthy(af))) ? xaAirOptLvFrTree(nth(0n, as), delta, lp, iv, fx, 0n) : null));
    if ((al_truthy(t0) && al_truthy(nth(2n, xaAirOptLvFrScan([t0], null, null, null, 0n))))) {
      return [sym("ubin"), vop, af, t0];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Partition `accs` into `(d0-list . d1-list)` of `(k . upd)` for Mode A, or nil. */
export function xaAirOptLvFrSplitA(accs: unknown, hps: unknown, lp: unknown, iv: unknown, fx: unknown, d0: unknown, d1: unknown): unknown {
  if ((accs === null)) {
    return cons(reverse(d0), reverse(d1));
  } else {
    const k = head(accs);
    const pn = nth(0n, nth(k, hps));
    const la = nth(k, al_vec_ref(lp, 6n));
    const u0 = xaAirOptLvFrUpdA(la, pn, 0n, lp, iv, fx);
    const u1 = (al_truthy(u0) ? null : xaAirOptLvFrUpdA(la, pn, 1n, lp, iv, fx));
    if ((!(u0 === null))) {
      return xaAirOptLvFrSplitA(tail(accs), hps, lp, iv, fx, cons(cons(k, u0), d0), d1);
    } else if ((!(u1 === null))) {
      return xaAirOptLvFrSplitA(tail(accs), hps, lp, iv, fx, d0, cons(cons(k, u1), d1));
    } else {
      return null;
    }
  }
}

/** Pair every `(k0 . upd)` in `d0` with an unused matching `(k1 . upd)` in `d1`: list of `(list k0 k1 upd)` or nil. */
export function xaAirOptLvFrPairA(d0: unknown, d1: unknown, used: unknown, acc: unknown): unknown {
  if ((d0 === null)) {
    if ((al_len(used) === xaListLen(d1))) {
      return reverse(acc);
    } else {
      return null;
    }
  } else {
    const m = xaAirOptLvFrFindA(tail(head(d0)), d1, used);
    if ((m === null)) {
      return null;
    } else {
      return xaAirOptLvFrPairA(tail(d0), d1, mapPut(used, m, true), cons([head(head(d0)), m, tail(head(d0))], acc));
    }
  }
}

/** Find first unused `(k1 . u1)` in `d1` with `u1 == want`, returning `k1` or nil. */
export function xaAirOptLvFrFindA(want: unknown, d1: unknown, used: unknown): unknown {
  if ((d1 === null)) {
    return null;
  } else if (((!used.has(head(head(d1)))) && al_equal(tail(head(d1)), want))) {
    return head(head(d1));
  } else {
    return xaAirOptLvFrFindA(want, tail(d1), used);
  }
}

/** Match Mode B updates for `accs` (`step = 1`, `2..4` accs): list of `(list k sop af tree)` or nil. */
export function xaAirOptLvFrMatchB(accs: unknown, hps: unknown, lp: unknown, iv: unknown, fx: unknown, out: unknown): unknown {
  if ((accs === null)) {
    return reverse(out);
  } else {
    const k = head(accs);
    const pn = nth(0n, nth(k, hps));
    const av = [sym("var"), pn];
    const la = nth(k, al_vec_ref(lp, 6n));
    const op = xaAirOptLoopDefOp(la, fx);
    const as = xaAirOptLoopDefArgs(la, fx);
    const ok = (al_bool((xaListLen(as) === 2n)) && (al_equal(op, "l.fadd") || al_equal(op, "l.fsub")));
    const af = (al_truthy(ok) ? al_equal(nth(0n, as), av) : null);
    const bs = (al_truthy(ok) ? (al_equal(op, "l.fadd") && al_equal(nth(1n, as), av)) : null);
    const t0 = ((al_truthy(af) && (!al_truthy(bs))) ? xaAirOptLvFrTree(nth(1n, as), 0n, lp, iv, fx, 0n) : ((al_truthy(bs) && (!al_truthy(af))) ? xaAirOptLvFrTree(nth(0n, as), 0n, lp, iv, fx, 0n) : null));
    if ((al_truthy(t0) && al_truthy(nth(2n, xaAirOptLvFrScan([t0], null, null, null, 0n))))) {
      return xaAirOptLvFrMatchB(tail(accs), hps, lp, iv, fx, cons([k, op, af, t0], out));
    } else {
      return null;
    }
  }
}

