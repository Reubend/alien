// [Alien pure view (ts) | 148 fns, 0 structs | 0 effectful]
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

/** Private bailout label of export c-sym (a dot label: never a symbol). */
export function xaBeLeafBailLbl(cSym: unknown): unknown {
  return (".Lleaf_bail_" + cSym);
}

/** Local non-dot fast-body symbol of export c-sym. */
export function xaBeLeafFastLbl(cSym: unknown): unknown {
  return ("xa_lf_fast_" + cSym);
}

/** Local non-dot general-trampoline symbol of export c-sym. */
export function xaBeLeafSlowLbl(cSym: unknown): unknown {
  return ("xa_lf_slow_" + cSym);
}

/**
 * The data map handed to the backend by the clone compilers only: a symbol key no user data label can spell, so the
 * `no-tc` attribute alone (privileged runtime routines carry it too) never enables `leaf_bail` lowering.
 */
export function xaBeLeafCtxDataMap(cSym: unknown, plan: unknown): unknown {
  return mapPut(new Map(), sym("xa-leaf-clone-ctx"), [sym("leaf-ctx"), cSym, xaBeLeafBailLbl(cSym), plan]);
}

/**
 * lfn with the codegen-only `leaf-nojt` function attribute, added at the clone compile after the translation validator
 * and the `("no-tc" "noguard")` attribute check: the backends lower its switches of at most xa-be-leaf-nojt-max-arms
 * arms as compare chains instead of a jump table (whose table is cmod data the clone compile declines, and whose
 * indirect branch the clone MIR checks reject), so a small dense `case` still compiles to a register-only clone.
 * The attribute is added only while the jump-table switches of lfn total at most that many arms and none of them lies
 * on a CFG cycle, so the converted switches add at most one maximal switch's worth of chained compares per call (switches
 * that were compare chains already are unchanged); larger, more numerous or
 * looping switches keep their jump tables (and so the general path), where the chains would cost more than the entry
 * saves. a64-p picks the AArch64 jump-table rule. The clone stays subject to every independent MIR check.
 */
export function xaBeLeafNojtFn(lfn: unknown, a64P: unknown): unknown {
  if ((xaBeLeafNojtArms(xaAirFnBlocks(lfn), 0n, xaAirFnValtbl(lfn), a64P, 0n) > xaBeLeafNojtMaxArms())) {
    return lfn;
  } else {
    return xaAirMkFn(
      xaAirFnName(lfn),
      xaAirFnParams(lfn),
      xaAirFnRets(lfn),
      xaAirFnEffects(lfn),
      xaAirFnCaps(lfn),
      xaAirFnBlocks(lfn),
      xaAirFnValtbl(lfn),
      xaAirFnValord(lfn),
      xaAirFnBlkidx(lfn),
      cons("leaf-nojt", xaAirFnAttrs(lfn))
    );
  }
}

/**
 * Total arms of the jump-table switches in blocks i.. of bs (acc running), under the x86-64 or AArch64 rule; a
 * jump-table switch on a CFG cycle counts as over budget. Stops at the first excess, so at most 4 cycle walks run
 * (every jump-table switch has at least 4 arms).
 */
export function xaBeLeafNojtArms(bs: unknown, i: unknown, valtbl: unknown, a64P: unknown, acc: unknown): unknown {
  if ((i >= xaAirVNblks(bs))) {
    return acc;
  } else {
    const blk = xaAirVBlkAt(bs, i);
    const tm = xaAirBlkTerm(blk);
    const ji = (
      ((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "switch"))
        ? (
          al_truthy(a64P)
            ? xaBeA64SwitchJtblInfo(xaAirTermArgs(tm), valtbl)
            : xaBeX64SwitchJtblInfo(xaAirTermArgs(tm), valtbl)
        )
        : null
    );
    const nacc = ((ji === null) ? acc : al_wrap((acc + xaListLen(nth(4n, ji)))));
    if ((nacc > xaBeLeafNojtMaxArms())) {
      return nacc;
    } else if (((!(ji === null)) &&
      al_truthy(xaBeLeafNojtReachP(bs, xaBeLeafNojtBmap(bs, 0n, new Map()), xaBeLeafNojtSuccs(tm), new Map(), xaAirBlkName(blk))))) {
      return al_wrap((xaBeLeafNojtMaxArms() + 1n));
    } else {
      return xaBeLeafNojtArms(bs, al_wrap((i + 1n)), valtbl, a64P, nacc);
    }
  }
}

/** Map block name -> index for blocks i.. of bs. */
export function xaBeLeafNojtBmap(bs: unknown, i: unknown, m: unknown): unknown {
  if ((i >= xaAirVNblks(bs))) {
    return m;
  } else {
    return xaBeLeafNojtBmap(bs, al_wrap((i + 1n)), mapPut(m, xaAirBlkName(xaAirVBlkAt(bs, i)), i));
  }
}

/** Successor block names of terminator tm (every jump, br and switch target; none for ret, trap or a missing term). */
export function xaBeLeafNojtSuccs(tm: unknown): unknown {
  if ((tm === null)) {
    return null;
  } else {
    return xaAirIpaFwdNames(xaBeLeafIvTermRefs(tm), null);
  }
}

/**
 * True when block target is reachable from the worklist of block names (seen: names already expanded). An unknown
 * name counts as reaching target, so a malformed CFG keeps the jump tables.
 */
export function xaBeLeafNojtReachP(bs: unknown, bmap: unknown, work: unknown, seen: unknown, target: unknown): unknown {
  if ((work === null)) {
    return null;
  } else if (al_equal(head(work), target)) {
    return true;
  } else if (seen.has(head(work))) {
    return xaBeLeafNojtReachP(bs, bmap, tail(work), seen, target);
  } else if ((!bmap.has(head(work)))) {
    return true;
  } else {
    return xaBeLeafNojtReachP(bs, bmap, xaAppendFast(
      xaBeLeafNojtSuccs(xaAirBlkTerm(xaAirVBlkAt(bs, (bmap.get(head(work)) ?? null)))),
      tail(work)
    ), mapPut(seen, head(work), true), target);
  }
}

/** True when air-fn carries the `leaf-nojt` attribute set by xa-be-leaf-nojt-fn. */
export function xaBeLeafNojtP(airFn: unknown): unknown {
  return xaAirVHasAttrP(xaAirFnAttrs(airFn), "leaf-nojt");
}

/** Most arms a `leaf-nojt` switch lowers as a compare chain, and most jump-table arms a clone may convert in total. */
export function xaBeLeafNojtMaxArms(): unknown {
  return 16n;
}

/** Jump-table metadata ji (arms in slot 4) as a `leaf-nojt` fn sees it: nil (compare chain) for small switches. */
export function xaBeLeafNojtJinfo(nojt: unknown, ji: unknown): unknown {
  if ((al_truthy(nojt) && (!(ji === null)) && (xaListLen(nth(4n, ji)) <= xaBeLeafNojtMaxArms()))) {
    return null;
  } else {
    return ji;
  }
}

/** The clone context `#(leaf-ctx c-sym bail-lbl plan)` carried by data-map, or nil outside a clone compile. */
export function xaBeLeafCtxOf(dataMap: unknown): unknown {
  if ((mapp(dataMap) && dataMap.has(sym("xa-leaf-clone-ctx")))) {
    const c = (dataMap.get(sym("xa-leaf-clone-ctx")) ?? null);
    if ((vecp(c) &&
      (al_len(c) === 4n) &&
      al_eq(al_vec_ref(c, 0n), sym("leaf-ctx")) &&
      stringp(al_vec_ref(c, 2n)))) {
      return c;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Lower `(trap "leaf_bail")` on x86-64: an unconditional `jmp .Lleaf_bail_<c-sym>` inside a clone context, else the
 * hard compiler error.
 */
export function xaBeX64LeafBailLower(dataMap: unknown, st: unknown): unknown {
  const c = xaBeLeafCtxOf(dataMap);
  if ((c === null)) {
    throw new Error("x86-64: (trap \"leaf_bail\") lowered outside an explicit internal leaf clone context");
  } else {
    return xaBeX64Emit([7n, al_vec_ref(c, 2n)], st);
  }
}

/** Lower `(trap "leaf_bail")` on AArch64: `b .Lleaf_bail_<c-sym>` inside a clone context, else the hard error. */
export function xaBeA64LeafBailLower(dataMap: unknown, st: unknown): unknown {
  const c = xaBeLeafCtxOf(dataMap);
  if ((c === null)) {
    throw new Error("aarch64: (trap \"leaf_bail\") lowered outside an explicit internal leaf clone context");
  } else {
    return xaBeA64Emit([sym("b"), al_vec_ref(c, 2n)], st);
  }
}

/**
 * Per-division identity tags (Section 3.4 (a)-(d); Sol R2-H1). Inside an explicit clone context ONLY, the selector tags
 * the division it just emitted (the newest `div-r`/`idiv-r`, resp. `sdiv`/`udiv`, between the code accumulator of st1
 * and the shared tail of st0) with `(xa-div name aloc bloc)`: the AIR division's SSA destination name, which keys the
 * validator's per-division witness record, and the resolved locations of its dividend and divisor operands
 * (`(gpr . r)`, `(mem . off)`, `(imm . word)`, or `(unk)`). The MIR verifier matches each MIR division to its own record
 * and binds the divisor and dividend registers to those locations; the clone drivers strip every tag before encoding,
 * and outside a clone context st1 is returned unchanged (ordinary codegen is byte-identical).
 */
export function xaBeLeafTagDiv(dataMap: unknown, ops: unknown, d0: unknown, aloc: unknown, bloc: unknown, st0: unknown, st1: unknown): unknown {
  if (((xaBeLeafCtxOf(dataMap) === null) || (d0 === null))) {
    return st1;
  } else {
    return cons(
      xaBeLeafTagSeg(head(st1), head(st0), ops, [sym("xa-div"), xaAirVDstName(d0), aloc, bloc]),
      tail(st1)
    );
  }
}

/**
 * Copy of the newest-first accumulator segment xs down to the shared tail old, the newest instruction whose opcode is
 * in ops gaining the trailing tag.
 */
export function xaBeLeafTagSeg(xs: unknown, old: unknown, ops: unknown, tag: unknown): unknown {
  return xaBeLeafTagSegAcc(xs, old, ops, tag, null);
}

export function xaBeLeafTagSegAcc(xs: unknown, old: unknown, ops: unknown, tag: unknown, acc: unknown): unknown {
  if (((xs === null) || al_eq(xs, old))) {
    return xaRevPrepend(acc, xs);
  } else if ((pairp(head(xs)) && al_truthy(xaBeX64LeafInP(head(head(xs)), ops)))) {
    return xaRevPrepend(acc, cons(xaAppendFast(head(xs), [tag]), tail(xs)));
  } else {
    return xaBeLeafTagSegAcc(tail(xs), old, ops, tag, cons(head(xs), acc));
  }
}

/** Tag location of AIR operand op whose register / slot resolution is xloc (nil for an immediate). */
export function xaBeLeafOpTagLoc(op: unknown, xloc: unknown): unknown {
  if ((al_eq(xaAirVOpTag(op), sym("imm-i")) && numberp(xaAirVOpArg1(op)) && (!f64p(xaAirVOpArg1(op))))) {
    return cons(sym("imm"), tail(xaBeLeafIvWord(xaAirVOpArg1(op))));
  } else if ((pairp(xloc) &&
    al_truthy(xaBeX64LeafInP(head(xloc), [sym("gpr"), sym("mem")])) &&
    numberp(tail(xloc)))) {
    return cons(head(xloc), tail(xloc));
  } else {
    return [sym("unk")];
  }
}

/** x86-64 selector hook: tag the division just emitted for AIR operands op-a (dividend) and op-b (divisor). */
export function xaBeX64LeafTagDiv(dataMap: unknown, d0: unknown, opA: unknown, opB: unknown, locMap: unknown, vmap: unknown, fr: unknown, st0: unknown, st1: unknown): unknown {
  if ((xaBeLeafCtxOf(dataMap) === null)) {
    return st1;
  } else {
    return xaBeLeafTagDiv(dataMap, [65n, 66n, 238n], d0, xaBeLeafOpTagLoc(opA, (
      al_eq(xaAirVOpTag(opA), sym("var"))
        ? xaBeX64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr)
        : null
    )), xaBeLeafOpTagLoc(opB, (
      al_eq(xaAirVOpTag(opB), sym("var"))
        ? xaBeX64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr)
        : null
    )), st0, st1);
  }
}

/** AArch64 selector hook: tag the division just emitted for AIR operands op-a (dividend) and op-b (divisor). */
export function xaBeA64LeafTagDiv(dataMap: unknown, d0: unknown, opA: unknown, opB: unknown, locMap: unknown, vmap: unknown, fr: unknown, st0: unknown, st1: unknown): unknown {
  if ((xaBeLeafCtxOf(dataMap) === null)) {
    return st1;
  } else {
    return xaBeLeafTagDiv(dataMap, [sym("sdiv"), sym("udiv"), sym("udiv32")], d0, xaBeLeafOpTagLoc(opA, (
      al_eq(xaAirVOpTag(opA), sym("var"))
        ? xaBeA64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr)
        : null
    )), xaBeLeafOpTagLoc(opB, (
      al_eq(xaAirVOpTag(opB), sym("var"))
        ? xaBeA64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr)
        : null
    )), st0, st1);
  }
}

/** True when x is a division identity tag `(xa-div name aloc bloc)`. */
export function xaBeLeafDivTagP(x: unknown): unknown {
  return (
    pairp(x) &&
    (
      al_eq(head(x), sym("xa-div")) &&
      (
        al_bool((xaListLen(x) === 4n)) &&
        (stringp(nth(1n, x)) && (pairp(nth(2n, x)) && pairp(nth(3n, x))))
      )
    )
  );
}

/**
 * Rebuilt AArch64 3-register instruction new keeping the division identity tag of the instruction old it replaces, so a
 * copy-propagation or move fold carries the identity to the MIR verifier (which re-proves the operand binding).
 */
export function xaBeLeafKeepDivTag(old: unknown, new_: unknown): unknown {
  if (((xaListLen(old) === 5n) && al_truthy(xaBeLeafDivTagP(nth(4n, old))))) {
    return xaAppendFast(new_, [nth(4n, old)]);
  } else {
    return new_;
  }
}

/** MIR list xs with every division identity tag removed (the instruction's last element), for final encoding. */
export function xaBeLeafStripDivTags(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(head(xs)) && al_truthy(xaBeLeafDivTagP(xaBeLeafLast(head(xs)))))) {
    return xaBeLeafStripDivTags(tail(xs), cons(xaBeLeafButlast(head(xs)), acc));
  } else {
    return xaBeLeafStripDivTags(tail(xs), cons(head(xs), acc));
  }
}

export function xaBeLeafLast(xs: unknown): unknown {
  if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xaBeLeafLast(tail(xs));
  }
}

export function xaBeLeafButlast(xs: unknown): unknown {
  return reverse(tail(reverse(xs)));
}

/** Build a descriptor (see the file header). */
export function xaBeLeafMkDesc(isa: unknown, abi: unknown, framedP: unknown, rawP: unknown, cs: unknown, n: unknown, saves: unknown): unknown {
  return [sym("leaf-frame"), isa, abi, framedP, rawP, cs, n, saves];
}

/** Descriptor accessors. */
export function xaBeLeafDescIsa(d: unknown): unknown {
  return al_vec_ref(d, 1n);
}

export function xaBeLeafDescAbi(d: unknown): unknown {
  return al_vec_ref(d, 2n);
}

export function xaBeLeafDescFramedP(d: unknown): unknown {
  return al_vec_ref(d, 3n);
}

export function xaBeLeafDescRawP(d: unknown): unknown {
  return al_vec_ref(d, 4n);
}

export function xaBeLeafDescCs(d: unknown): unknown {
  return al_vec_ref(d, 5n);
}

export function xaBeLeafDescN(d: unknown): unknown {
  return al_vec_ref(d, 6n);
}

export function xaBeLeafDescSaves(d: unknown): unknown {
  return al_vec_ref(d, 7n);
}

/** The frameless Tier-1 descriptor (no frame, packed entry). */
export function xaBeLeafFramelessDesc(isa: unknown, abi: unknown): unknown {
  return xaBeLeafMkDesc(isa, abi, null, null, null, 0n, null);
}

/** Round n up to a multiple of 16. */
export function xaBeLeafAlign16(n: unknown): unknown {
  return (al_wrap((n + 15n)) & -16n);
}

/**
 * Raw-argument save slots `(kind reg off)` for the argument registers `args` (`(kind . reg)` in ABI order), the
 * first at offset `top - 8` and each next 8 bytes lower.
 */
export function xaBeLeafSaveSlots(args: unknown, top: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafSaveSlots(tail(args), al_wrap((top - 8n)), cons([head(head(args)), tail(head(args)), al_wrap((top - 8n))], acc));
  }
}

/** Extract the Wave 4A-3 `"leaf-c-abi"` plan `#(leaf-c-abi cls-list tags td)` from data-map, or nil. */
export function xaBeLeafCAbiPlan(dataMap: unknown): unknown {
  const c = xaBeLeafCtxOf(dataMap);
  const p = ((c === null) ? null : al_vec_ref(c, 3n));
  if ((vecp(p) && (al_len(p) === 4n) && al_eq(al_vec_ref(p, 0n), sym("leaf-c-abi")))) {
    return p;
  } else {
    return null;
  }
}

/** True when any entry `(idx class slot sz)` of `cls-list` is passed on the caller stack (`"stack"`). */
export function xaBeLeafClsHasStackP(clsList: unknown): unknown {
  if ((clsList === null)) {
    return null;
  } else if (al_equal(nth(1n, head(clsList)), "stack")) {
    return true;
  } else {
    return xaBeLeafClsHasStackP(tail(clsList));
  }
}

/** Count `(ngpr . nfpr)` register-passed arguments in `cls-list` (never counts `"stack"` entries). */
export function xaBeLeafClsRegCounts(clsList: unknown, ng: unknown, nf: unknown): unknown {
  if ((clsList === null)) {
    return cons(ng, nf);
  } else {
    const cls = nth(1n, head(clsList));
    return xaBeLeafClsRegCounts(tail(clsList), (al_equal(cls, "gpr") ? al_wrap((ng + 1n)) : ng), (al_equal(cls, "fpr") ? al_wrap((nf + 1n)) : nf));
  }
}

/**
 * x86-64 descriptor with explicit `force-frame-p` (mandatory for Wave 4A-3 stack-arg leaves): pushes `cs` after
 * `push rbp`, then `sub rsp, n` holding the raw-argument slots right below the pushed registers and the `spill`
 * bytes of private RA spill slots below them, with `(8 + 8k + n) % 16 == 8` so the body runs with `rsp % 16 == 0`.
 */
export function xaBeX64LeafMkDescEx(abi: unknown, cs: unknown, rawP: unknown, args: unknown, spill: unknown, forceFrameP: unknown): unknown {
  const k = xaListLen(cs);
  const saves = (al_truthy(rawP) ? xaBeLeafSaveSlots(args, al_wrap((0n - al_wrap((8n * k)))), null) : null);
  const base = al_wrap((spill + al_wrap((8n * xaListLen(saves)))));
  const pad = (al_wrap((16n - (al_wrap((al_wrap((8n * k)) + base)) & 15n))) & 15n);
  return xaBeLeafMkDesc("x86-64", abi, (al_truthy(rawP) ? rawP : (pairp(cs) ? true : ((spill > 0n) ? true : forceFrameP))), rawP, cs, al_wrap((base + pad)), saves);
}

/**
 * AArch64 descriptor with explicit `spill` and `force-frame-p`: `n` (16-aligned) holds the `<cs>` pair slots at
 * `[x29, #-16]`, ..., the raw-argument slots right below them, and the `spill` bytes of private RA spill slots below.
 */
export function xaBeA64LeafMkDescEx(cs: unknown, rawP: unknown, args: unknown, spill: unknown, forceFrameP: unknown): unknown {
  const csBytes = al_wrap((16n * (al_wrap((xaListLen(cs) + 1n)) >> 1n)));
  const saves = (al_truthy(rawP) ? xaBeLeafSaveSlots(args, al_wrap((0n - csBytes)), null) : null);
  const n = xaBeLeafAlign16(al_wrap((csBytes + al_wrap((al_wrap((8n * xaListLen(saves))) + spill)))));
  return xaBeLeafMkDesc("aarch64", "aapcs64", (al_truthy(rawP) ? rawP : (pairp(cs) ? true : ((spill > 0n) ? true : forceFrameP))), rawP, cs, n, saves);
}

/** True when register r appears at most once in xs. */
export function xaBeLeafUniqP(xs: unknown, seen: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (seen.has(head(xs))) {
    return null;
  } else {
    return xaBeLeafUniqP(tail(xs), mapPut(seen, head(xs), true));
  }
}

/**
 * True when every save slot of `saves` is 8-byte aligned, inside `[lo, hi)`, and pairwise disjoint (distinct
 * offsets of 8-byte slots), and names each `(kind . reg)` once.
 */
export function xaBeLeafSavesOkP(saves: unknown, lo: unknown, hi: unknown, offs: unknown, regs: unknown): unknown {
  if ((saves === null)) {
    return true;
  } else {
    const s = head(saves);
    const off = nth(2n, s);
    const key = (al_str(nth(0n, s)) + ":" + al_str(nth(1n, s)));
    return (
      numberp(off)
        ? (
          ((off & 7n) === 0n)
            ? (
              (off >= lo)
                ? (
                  (al_wrap((off + 8n)) <= hi)
                    ? (
                      (!offs.has(off))
                        ? (
                          (!regs.has(key))
                            ? (
                              (al_eq(nth(0n, s), sym("g")) || al_eq(nth(0n, s), sym("f")))
                                ? xaBeLeafSavesOkP(tail(saves), lo, hi, mapPut(offs, off, true), mapPut(regs, key, true))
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
}

/** Allowed callee-saved GPRs of a framed leaf: SysV rbx/r12..r15, Win64 also rdi/rsi, AArch64 x19..x27 ONLY. */
export function xaBeLeafCsAllowed(isa: unknown, abi: unknown): unknown {
  if (al_equal(isa, "aarch64")) {
    return [19n, 20n, 21n, 22n, 23n, 24n, 25n, 26n, 27n];
  } else if (al_equal(abi, "win64")) {
    return [3n, 6n, 7n, 12n, 13n, 14n, 15n];
  } else {
    return [3n, 12n, 13n, 14n, 15n];
  }
}

/** True when every element of xs is in ys. */
export function xaBeLeafSubsetP(xs: unknown, ys: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xaBeX64LeafInP(head(xs), ys))) {
    return xaBeLeafSubsetP(tail(xs), ys);
  } else {
    return null;
  }
}

/**
 * Check a descriptor (Section 3.6): allowed unique callee-saved set, `n` within 4096 B (Win64 Tier 2 within
 * 1024 B, its live-qualified cap, swept natively up to N = 1016 B; Section 7.7), ISA alignment (x86-64 `(8k + n) % 16 == 0`; AArch64 `n % 16 == 0`), save slots disjoint and inside the
 * private allocation below the callee-saved area, a frameless descriptor carrying nothing.
 */
export function xaBeLeafDescOkP(d: unknown, tier: unknown): unknown {
  const isa = xaBeLeafDescIsa(d);
  const abi = xaBeLeafDescAbi(d);
  const cs = xaBeLeafDescCs(d);
  const n = xaBeLeafDescN(d);
  const k = xaListLen(cs);
  const csBytes = (al_equal(isa, "aarch64") ? al_wrap((16n * (al_wrap((k + 1n)) >> 1n))) : al_wrap((8n * k)));
  if ((!(vecp(d) && al_eq(al_vec_ref(d, 0n), sym("leaf-frame")) && numberp(n) && (n >= 0n)))) {
    return null;
  } else if ((!al_truthy(xaBeLeafDescFramedP(d)))) {
    return (
      al_bool((cs === null)) &&
      (
        al_bool((n === 0n)) &&
        (al_bool((xaBeLeafDescSaves(d) === null)) && al_bool((!al_truthy(xaBeLeafDescRawP(d)))))
      )
    );
  } else {
    return (
      al_truthy(xaBeLeafSubsetP(cs, xaBeLeafCsAllowed(isa, abi)))
        ? (
          al_truthy(xaBeLeafUniqP(cs, new Map()))
            ? (
              (n <= ((al_equal(abi, "win64") && (tier === 2n)) ? 1024n : 4096n))
                ? (
                  al_truthy((
                    al_equal(isa, "aarch64")
                      ? al_bool(((n & 15n) === 0n))
                      : al_bool(((al_wrap((al_wrap((8n * k)) + n)) & 15n) === 0n))
                  ))
                    ? (
                      al_truthy((al_equal(isa, "aarch64") ? al_bool((n >= csBytes)) : true))
                        ? (
                          al_truthy(al_or(xaBeLeafDescRawP(d), () => al_bool((xaBeLeafDescSaves(d) === null))))
                            ? xaBeLeafSavesOkP(xaBeLeafDescSaves(d), (al_equal(isa, "aarch64") ? al_wrap((0n - n)) : al_wrap((0n - al_wrap((csBytes + n))))), al_wrap((0n - csBytes)), new Map(), new Map())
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
}

/**
 * Raw-argument registers `(kind . reg)` of params on x86-64 in ABI order: SysV GPRs rdi..r9 and xmm0..7; Win64
 * positional slots rcx/rdx/r8/r9 or xmm<pos>.
 */
export function xaBeX64LeafArgRegs(params: unknown, win64P: unknown, pos: unknown, gi: unknown, fi: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else {
    const f64P = al_equal(xaBeX64ParamFty(head(params)), "f64");
    return xaBeX64LeafArgRegs(tail(params), win64P, al_wrap((pos + 1n)), (al_truthy(f64P) ? gi : al_wrap((gi + 1n))), (al_truthy(f64P) ? al_wrap((fi + 1n)) : fi), cons(
      ((al_truthy(f64P) && al_truthy(win64P)) ? cons(sym("f"), pos) : (al_truthy(f64P) ? cons(sym("f"), fi) : (al_truthy(win64P) ? cons(sym("g"), nth(pos, [1n, 2n, 8n, 9n])) : cons(sym("g"), nth(gi, [7n, 6n, 2n, 1n, 8n, 9n]))))),
      acc
    ));
  }
}

/** Store (`store-p`) or reload every raw-argument slot of saves (base rbp): `mov [rbp+off], r` / `movsd [rbp+off], x`. */
export function xaBeX64LeafSlotMoves(saves: unknown, storeP: unknown, acc: unknown): unknown {
  if ((saves === null)) {
    return reverse(acc);
  } else {
    const s = head(saves);
    const gP = al_eq(nth(0n, s), sym("g"));
    const r = nth(1n, s);
    const off = nth(2n, s);
    return xaBeX64LeafSlotMoves(tail(saves), storeP, cons(
      ((al_truthy(storeP) && al_truthy(gP)) ? [3n, 5n, off, r] : (al_truthy(storeP) ? [96n, 5n, off, r] : (al_truthy(gP) ? [2n, r, 5n, off] : [95n, r, 5n, off]))),
      acc
    ));
  }
}

/** Framed prologue: `push rbp; mov rbp, rsp; push <cs_1..k>; [sub rsp, n]` then the Tier-2 raw-argument saves. */
export function xaBeX64LeafPrologue(d: unknown): unknown {
  return xaAppendFast(
    xaAppendFast([[18n, 5n], [1n, 5n, 4n]], xaBeX64LeafPushList(xaBeLeafDescCs(d), null)),
    xaAppendFast(
      ((xaBeLeafDescN(d) > 0n) ? [[12n, 4n, xaBeLeafDescN(d)]] : null),
      (al_truthy(xaBeLeafDescRawP(d)) ? xaBeX64LeafSlotMoves(xaBeLeafDescSaves(d), true, null) : null)
    )
  );
}

/** `push r` for each register of cs, in order. */
export function xaBeX64LeafPushList(cs: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return reverse(acc);
  } else {
    return xaBeX64LeafPushList(tail(cs), cons([18n, head(cs)], acc));
  }
}

/** Framed epilogue ending in `tail`: `[add rsp, n;] pop <cs_k..1>; pop rbp; tail`, with nothing after the last pop. */
export function xaBeX64LeafEpilogue(d: unknown, tail_2: unknown): unknown {
  return xaAppendFast(
    ((xaBeLeafDescN(d) > 0n) ? [[11n, 4n, xaBeLeafDescN(d)]] : null),
    xaAppendFast(xaBeX64LeafPopRev(xaBeLeafDescCs(d), null), [[19n, 5n], tail_2])
  );
}

/** `pop r` for each register of cs, in reverse push order (the last pushed register is popped first). */
export function xaBeX64LeafPopRev(cs: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else {
    return xaBeX64LeafPopRev(tail(cs), cons([19n, head(cs)], acc));
  }
}

/** The Tier-2 bailout stub: restore every raw argument, tear the frame down, and `jmp xa_lf_slow_<c-sym>`. */
export function xaBeX64LeafBailStub(d: unknown, cSym: unknown): unknown {
  return cons(
    [0n, xaBeLeafBailLbl(cSym)],
    xaAppendFast(
      xaBeX64LeafSlotMoves(xaBeLeafDescSaves(d), null, null),
      xaBeX64LeafEpilogue(d, [7n, xaBeLeafSlowLbl(cSym)])
    )
  );
}

/** Replace every `ret` of the swept clone body with the framed epilogue (frameless bodies are returned unchanged). */
export function xaBeX64LeafFrameRets(body: unknown, d: unknown, acc: unknown): unknown {
  if ((body === null)) {
    return reverse(acc);
  } else if ((al_truthy(xaBeLeafDescFramedP(d)) && al_equal(head(body), [21n]))) {
    return xaBeX64LeafFrameRets(tail(body), d, xaRevPrepend(xaBeX64LeafEpilogue(d, [21n]), acc));
  } else {
    return xaBeX64LeafFrameRets(tail(body), d, cons(head(body), acc));
  }
}

/**
 * The complete `xa_lf_fast_<c-sym>` body: label, prologue (framed), the raw-entry packing `pack` (Tier-2 raw
 * convention), the clone with framed returns, and the bailout stub for Tier 2 only.
 */
export function xaBeX64LeafFastBody(cSym: unknown, body: unknown, d: unknown, tier: unknown, pack: unknown): unknown {
  return cons(
    [0n, xaBeLeafFastLbl(cSym)],
    xaAppendFast(
      (al_truthy(xaBeLeafDescFramedP(d)) ? xaBeX64LeafPrologue(d) : null),
      xaAppendFast(
        pack,
        xaAppendFast(
          xaBeX64LeafFrameRets(body, d, null),
          ((tier === 2n) ? xaBeX64LeafBailStub(d, cSym) : null)
        )
      )
    )
  );
}

/**
 * GPR mask a leaf may touch: SysV rax/rcx/rdx/rsi/rdi/r8..r11, Win64 rax/rcx/rdx/r8..r11, plus the allowed
 * callee-saved set when cs-p (a framed leaf saves exactly the ones it uses).
 */
export function xaBeX64LeafRmask(win64P: unknown, csP: unknown): unknown {
  return ((al_truthy(win64P) ? 3847n : 4039n) | (al_truthy(csP) ? (al_truthy(win64P) ? 61640n : 61448n) : 0n));
}

/** Bit of GPR r when allowed by rmask, else -1. */
export function xaBeX64LeafRbit(r: unknown, rmask: unknown): unknown {
  if ((numberp(r) && (r >= 0n) && (r <= 15n) && (!((rmask & al_wrap((1n << (r & 63n)))) === 0n)))) {
    return al_wrap((1n << (r & 63n)));
  } else {
    return -1n;
  }
}

/** OR of the bits of the GPR operands of ins at positions ps (all allowed), or -1. */
export function xaBeX64LeafRbits(ins: unknown, ps: unknown, rmask: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const b = xaBeX64LeafRbit(nth(head(ps), ins), rmask);
    if ((b < 0n)) {
      return -1n;
    } else {
      return xaBeX64LeafRbits(ins, tail(ps), rmask, (acc | b));
    }
  }
}

/** True when every XMM operand of ins at positions ps passes `xa-be-x64-leaf-xmm-ok-p` (xmm0..5 only on Win64). */
export function xaBeX64LeafXmmsOkP(ins: unknown, ps: unknown, win64P: unknown): unknown {
  return (
    (ps === null)
      ? true
      : (
        al_truthy(xaBeX64LeafXmmOkP(nth(head(ps), ins), win64P))
          ? xaBeX64LeafXmmsOkP(ins, tail(ps), win64P)
          : null
      )
  );
}

/** True when x is an int32 displacement or immediate. */
export function xaBeX64LeafI32P(x: unknown): unknown {
  return (
    numberp(x) &&
    (al_bool((!f64p(x))) && (al_bool((x >= -2147483648n)) && al_bool((x <= 2147483647n))))
  );
}

/** Displacement of an indexed SIB form (optional 5th field, default 0). */
export function xaBeX64LeafIdxDisp(ins: unknown): unknown {
  if ((xaListLen(ins) > 4n)) {
    return nth(4n, ins);
  } else {
    return 0n;
  }
}

/** True when r may be a SIB index (never rsp = 4; r12 = 12 is valid with REX.X = 1 per Intel SDM Vol 2 Table 2-3). */
export function xaBeX64LeafIdxOkP(r: unknown): unknown {
  return (numberp(r) && al_bool((!(al_equal(r, 4n)))));
}

/**
 * Audited x86-64 leaf MIR allowlist (Section 3.3): return the mask of GPRs ins names, or -1 to fail closed.
 * Register-only integer and scalar SSE2 forms over the allowed GPRs and XMMs; with mem-p the base+disp, indexed SIB
 * and scalar SSE foreign loads/stores of the catalogue (int32 displacements, index never rsp (r12 allowed via
 * REX.X=1), no gs:/fs:, no RIP-relative write); multiply / divide forms (`cqo`, `mul`, `imul`, `div`, `idiv`; never
 * `div r32` 238); branches only to clone labels (keys of lm, the bailout label included).
 */
export function xaBeX64LeafMirRegs(ins: unknown, lm: unknown, rmask: unknown, win64P: unknown, mo: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  const memP = (vecp(mo) ? al_vec_ref(mo, 0n) : mo);
  if ((!numberp(op))) {
    return -1n;
  } else if (al_truthy(xaBeX64LeafSpillP(ins, mo))) {
    if (al_truthy(xaBeX64LeafInP(op, [2n, 3n]))) {
      return xaBeX64LeafRbits(ins, ((op === 2n) ? [1n] : [3n]), rmask, 0n);
    } else if ((op === 142n)) {
      if (numberp(nth(3n, ins))) {
        return 0n;
      } else {
        return -1n;
      }
    } else if (al_truthy(xaBeX64LeafXmmsOkP(ins, ((op === 95n) ? [1n] : [3n]), win64P))) {
      return 0n;
    } else {
      return -1n;
    }
  } else if (al_truthy(xaBeX64LeafStkP(ins, mo, win64P))) {
    if (al_truthy(xaBeX64LeafInP(op, [2n, 38n, 135n]))) {
      return xaBeX64LeafRbits(ins, [1n], rmask, 0n);
    } else if (al_truthy(xaBeX64LeafXmmsOkP(ins, [1n], win64P))) {
      return 0n;
    } else {
      return -1n;
    }
  } else if (al_truthy(xaBeX64LeafInP(op, [0n, 21n, 51n, 191n, 267n, 52n]))) {
    return 0n;
  } else if (((op === 5n) || (op === 6n))) {
    if ((stringp(nth(1n, ins)) && lm.has(nth(2n, ins)))) {
      return 0n;
    } else {
      return -1n;
    }
  } else if (((op === 7n) || (op === 8n))) {
    if (lm.has(nth(1n, ins))) {
      return 0n;
    } else {
      return -1n;
    }
  } else if ((op === 14n)) {
    if (al_truthy(xaBeX64LeafI32P(nth(3n, ins)))) {
      return xaBeX64LeafRbits(ins, [1n, 2n], rmask, 0n);
    } else {
      return -1n;
    }
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [1n, 22n, 23n, 24n, 25n, 26n, 27n, 28n, 29n, 30n, 37n, 56n, 69n, 77n, 78n, 189n, 139n, 163n, 263n]
  ))) {
    return xaBeX64LeafRbits(ins, [1n, 2n], rmask, 0n);
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      4n,
      10n,
      11n,
      12n,
      13n,
      31n,
      32n,
      33n,
      34n,
      35n,
      36n,
      57n,
      58n,
      61n,
      62n,
      67n,
      137n,
      183n,
      138n,
      207n,
      141n,
      63n,
      64n,
      65n,
      66n,
      266n
    ]
  ))) {
    return xaBeX64LeafRbits(ins, [1n], rmask, (al_truthy(xaBeX64LeafInP(op, [57n, 58n, 67n, 63n, 64n, 65n, 66n])) ? 7n : 0n));
  } else if ((op === 148n)) {
    return xaBeX64LeafRbits(ins, [1n, 2n, 3n], rmask, 0n);
  } else if ((op === 76n)) {
    return xaBeX64LeafRbits(ins, [2n, 3n], rmask, 0n);
  } else if ((op === 140n)) {
    return xaBeX64LeafRbits(ins, [2n], rmask, 0n);
  } else if ((op === 145n)) {
    if (al_truthy(xaBeX64LeafInP(nth(1n, ins), [8n, 16n, 32n]))) {
      return xaBeX64LeafRbits(ins, [2n, 3n], rmask, 0n);
    } else {
      return -1n;
    }
  } else if ((op === 16n)) {
    if (al_equal(nth(2n, ins), "rt_val_t")) {
      return xaBeX64LeafRbits(ins, [1n], rmask, 0n);
    } else {
      return -1n;
    }
  } else if (al_truthy(xaBeX64LeafInP(op, [79n, 92n]))) {
    if (al_truthy(xaBeX64LeafXmmsOkP(ins, [1n], win64P))) {
      return xaBeX64LeafRbits(ins, [2n], rmask, 0n);
    } else {
      return -1n;
    }
  } else if ((op === 80n)) {
    if (al_truthy(xaBeX64LeafXmmsOkP(ins, [2n], win64P))) {
      return xaBeX64LeafRbits(ins, [1n], rmask, 0n);
    } else {
      return -1n;
    }
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [83n, 86n, 87n, 88n, 89n, 90n, 91n, 94n, 152n, 168n, 184n, 185n, 195n, 116n, 117n]
  ))) {
    if (al_truthy(xaBeX64LeafXmmsOkP(ins, [1n, 2n], win64P))) {
      return 0n;
    } else {
      return -1n;
    }
  } else if ((!al_truthy(memP))) {
    return -1n;
  } else {
    return xaBeX64LeafMirMemRegs(ins, op, rmask, win64P);
  }
}

/**
 * True when ins is a private RA spill or reload in the clone's own frame: `mov r, [rbp+off]` (2), `mov [rbp+off], r`
 * (3), `mov qword [rbp+off], imm32` (142), `movsd x, [rbp+off]` (95) or `movsd [rbp+off], x` (96) with off an 8-aligned
 * negative slot of the RA spill range `[lo, hi)` carried by mode mo `#(mem-p lo hi [stk-desc])`.
 */
export function xaBeX64LeafSpillP(ins: unknown, mo: unknown): unknown {
  return (
    vecp(mo)
      ? (
        pairp(ins)
          ? (() => {
            const op = head(ins);
            const base = (al_truthy(xaBeX64LeafInP(op, [2n, 95n])) ? nth(2n, ins) : (al_truthy(xaBeX64LeafInP(op, [3n, 96n, 142n])) ? nth(1n, ins) : -1n));
            const off = (al_truthy(xaBeX64LeafInP(op, [2n, 95n])) ? nth(3n, ins) : (al_truthy(xaBeX64LeafInP(op, [3n, 96n, 142n])) ? nth(2n, ins) : null));
            return (
              al_equal(base, 5n) &&
              (
                numberp(off) &&
                (
                  al_bool((off < 0n)) &&
                  (
                    al_bool(((off & 7n) === 0n)) &&
                    (al_bool((off >= al_vec_ref(mo, 1n))) && al_bool((al_wrap((off + 8n)) <= al_vec_ref(mo, 2n))))
                  )
                )
              )
            );
          })()
          : null
      )
      : null
  );
}

/**
 * True when ins is a read-only Wave 4A-3 caller-stack load `[rbp + 16 + slot]` matching an entry of `stk-desc`
 * carried in slot 3 of mode mo (never a store; pair adjacency and exact home/bounds are checked by
 * `xa-be-leaf-prefix-ok-ex-p`).
 */
export function xaBeX64LeafStkP(ins: unknown, mo: unknown, win64P: unknown): unknown {
  return (
    vecp(mo)
      ? (
        (al_len(mo) > 3n)
          ? (
            pairp(al_vec_ref(mo, 3n))
              ? (
                pairp(ins)
                  ? (() => {
                    const op = head(ins);
                    const base = (al_truthy(xaBeX64LeafInP(op, [2n, 38n, 95n, 135n])) ? nth(2n, ins) : -1n);
                    const disp = (al_equal(base, 5n) ? nth(3n, ins) : -1n);
                    const e = ((numberp(disp) && (disp >= 16n)) ? xaBeLeafStkEntry(al_vec_ref(mo, 3n), disp) : null);
                    return (
                      (!(e === null))
                        ? (
                          (!(al_eq(nth(3n, e), sym("dead"))))
                            ? (() => {
                              const tag = nth(1n, e);
                              const home = nth(3n, e);
                              if (al_equal(tag, "raw-f64")) {
                                if ((pairp(home) && al_eq(head(home), sym("mem")))) {
                                  return (al_bool((op === 2n)) && al_equal(nth(1n, ins), 11n));
                                } else {
                                  return ((op === 95n) ? xaBeX64LeafXmmOkP(nth(1n, ins), win64P) : null);
                                }
                              } else if ((al_equal(tag, "raw-i32") || al_equal(tag, "raw-u32"))) {
                                return al_bool((op === 135n));
                              } else if (al_equal(tag, "raw-bool")) {
                                return al_bool((op === 38n));
                              } else {
                                return al_bool((op === 2n));
                              }
                            })()
                            : null
                        )
                        : null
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

/** Foreign-memory half of `xa-be-x64-leaf-mir-regs` (Section 3.3 MIR catalogue). */
export function xaBeX64LeafMirMemRegs(ins: unknown, op: unknown, rmask: unknown, win64P: unknown): unknown {
  if (al_truthy(xaBeX64LeafInP(op, [2n, 38n, 135n, 143n, 245n]))) {
    if (al_truthy(xaBeX64LeafI32P(nth(3n, ins)))) {
      return xaBeX64LeafRbits(ins, [1n, 2n], rmask, 0n);
    } else {
      return -1n;
    }
  } else if (al_truthy(xaBeX64LeafInP(op, [3n, 39n, 136n, 144n]))) {
    if (al_truthy(xaBeX64LeafI32P(nth(2n, ins)))) {
      return xaBeX64LeafRbits(ins, [1n, 3n], rmask, 0n);
    } else {
      return -1n;
    }
  } else if ((op === 142n)) {
    if ((al_truthy(xaBeX64LeafI32P(nth(2n, ins))) && al_truthy(xaBeX64LeafI32P(nth(3n, ins))))) {
      return xaBeX64LeafRbits(ins, [1n], rmask, 0n);
    } else {
      return -1n;
    }
  } else if (al_truthy(xaBeX64LeafInP(op, [40n, 42n, 44n, 120n, 187n, 246n, 247n]))) {
    if ((al_truthy(xaBeX64LeafIdxOkP(nth(3n, ins))) &&
      al_truthy(xaBeX64LeafI32P(xaBeX64LeafIdxDisp(ins))))) {
      return xaBeX64LeafRbits(ins, [1n, 2n, 3n], rmask, 0n);
    } else {
      return -1n;
    }
  } else if (al_truthy(xaBeX64LeafInP(op, [41n, 43n, 45n, 188n, 248n]))) {
    if ((al_truthy(xaBeX64LeafIdxOkP(nth(2n, ins))) &&
      al_truthy(xaBeX64LeafI32P(xaBeX64LeafIdxDisp(ins))))) {
      return xaBeX64LeafRbits(ins, [1n, 2n, 3n], rmask, 0n);
    } else {
      return -1n;
    }
  } else if (al_truthy(xaBeX64LeafInP(op, [95n, 114n]))) {
    if ((al_truthy(xaBeX64LeafI32P(nth(3n, ins))) && al_truthy(xaBeX64LeafXmmsOkP(ins, [1n], win64P)))) {
      return xaBeX64LeafRbits(ins, [2n], rmask, 0n);
    } else {
      return -1n;
    }
  } else if (al_truthy(xaBeX64LeafInP(op, [96n, 115n]))) {
    if ((al_truthy(xaBeX64LeafI32P(nth(2n, ins))) && al_truthy(xaBeX64LeafXmmsOkP(ins, [3n], win64P)))) {
      return xaBeX64LeafRbits(ins, [1n], rmask, 0n);
    } else {
      return -1n;
    }
  } else if (al_truthy(xaBeX64LeafInP(op, [196n, 197n]))) {
    if ((al_truthy(xaBeX64LeafIdxOkP(nth(3n, ins))) &&
      al_truthy(xaBeX64LeafI32P(nth(4n, ins))) &&
      al_truthy(xaBeX64LeafInP(nth(5n, ins), [0n, 1n, 2n, 3n])) &&
      al_truthy(xaBeX64LeafXmmsOkP(ins, [1n], win64P)))) {
      return xaBeX64LeafRbits(ins, [2n, 3n], rmask, 0n);
    } else {
      return -1n;
    }
  } else {
    return -1n;
  }
}

/**
 * Scan one block up to its first ret/jmp: `(successors . falls-through-p)`, 'fail on a branch outside lm. A branch
 * to the bailout label `bail` is an exit (the stub is appended later, only for Tier 2).
 */
export function xaBeX64LeafUSuccs(xs: unknown, lm: unknown, bail: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(acc, true);
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    if (al_equal(op, 21n)) {
      return cons(acc, null);
    } else if ((al_equal(op, 7n) || al_equal(op, 8n))) {
      if (al_equal(nth(1n, ins), bail)) {
        return cons(acc, null);
      } else if (lm.has(nth(1n, ins))) {
        return cons(cons(nth(1n, ins), acc), null);
      } else {
        return sym("fail");
      }
    } else if ((al_equal(op, 5n) || al_equal(op, 6n))) {
      if (al_equal(nth(2n, ins), bail)) {
        return xaBeX64LeafUSuccs(tail(xs), lm, bail, acc);
      } else if (lm.has(nth(2n, ins))) {
        return xaBeX64LeafUSuccs(tail(xs), lm, bail, cons(nth(2n, ins), acc));
      } else {
        return sym("fail");
      }
    } else {
      return xaBeX64LeafUSuccs(tail(xs), lm, bail, acc);
    }
  }
}

/**
 * Unreachable-MIR sweep: mark every block reachable from wl (branches and fallthrough; bailout jumps are exits);
 * 'fail when a reachable block falls off the end or branches outside the clone.
 */
export function xaBeX64LeafUReach(wl: unknown, bm: unknown, nxt: unknown, lm: unknown, bail: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return seen;
  } else if (al_truthy((seen.get(head(wl)) ?? null))) {
    return xaBeX64LeafUReach(tail(wl), bm, nxt, lm, bail, seen);
  } else if ((!bm.has(head(wl)))) {
    return sym("fail");
  } else {
    const sr = xaBeX64LeafUSuccs((bm.get(head(wl)) ?? null), lm, bail, null);
    if (al_eq(sr, sym("fail"))) {
      return sym("fail");
    } else if ((al_truthy(tail(sr)) && (!nxt.has(head(wl))))) {
      return sym("fail");
    } else {
      return xaBeX64LeafUReach(xaRevPrepend(
        head(sr),
        (al_truthy(tail(sr)) ? cons((nxt.get(head(wl)) ?? null), tail(wl)) : tail(wl))
      ), bm, nxt, lm, bail, mapPut(seen, head(wl), true));
    }
  }
}

/**
 * Copy one reachable block up to its first ret/jmp (align16 padding kept after it), renaming branch targets through
 * lm (short branches widened), each instruction checked by `xa-be-x64-leaf-mir-regs`. Returns
 * `(rev-acc . used-mask)` or 'fail.
 */
export function xaBeX64LeafUEmitInsts(xs: unknown, lm: unknown, rmask: unknown, win64P: unknown, memP: unknown, dead: unknown, acc: unknown, used: unknown): unknown {
  if ((xs === null)) {
    return cons(acc, used);
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    if (al_truthy(dead)) {
      return xaBeX64LeafUEmitInsts(tail(xs), lm, rmask, win64P, memP, true, (
        (al_equal(ins, [51n]) || al_equal(ins, [191n]) || al_equal(ins, [267n]))
          ? cons(ins, acc)
          : acc
      ), used);
    } else {
      const m = xaBeX64LeafMirRegs(ins, lm, rmask, win64P, memP);
      if ((m < 0n)) {
        return sym("fail");
      } else if (al_equal(op, 21n)) {
        return xaBeX64LeafUEmitInsts(tail(xs), lm, rmask, win64P, memP, true, cons(ins, acc), (used | m));
      } else if ((al_equal(op, 7n) || al_equal(op, 8n))) {
        return xaBeX64LeafUEmitInsts(tail(xs), lm, rmask, win64P, memP, true, cons([7n, (lm.get(nth(1n, ins)) ?? null)], acc), used);
      } else if ((al_equal(op, 5n) || al_equal(op, 6n))) {
        return xaBeX64LeafUEmitInsts(tail(xs), lm, rmask, win64P, memP, null, cons([5n, nth(1n, ins), (lm.get(nth(2n, ins)) ?? null)], acc), used);
      } else {
        return xaBeX64LeafUEmitInsts(tail(xs), lm, rmask, win64P, memP, null, cons(ins, acc), (used | m));
      }
    }
  }
}

/** Emit the swept blocks in layout order under their clone labels: `(rev-acc . used-mask)` or 'fail. */
export function xaBeX64LeafUEmitBlks(blks: unknown, seen: unknown, lm: unknown, rmask: unknown, win64P: unknown, memP: unknown, acc: unknown, used: unknown): unknown {
  if ((blks === null)) {
    return cons(acc, used);
  } else if (((seen.get(head(head(blks))) ?? null) === null)) {
    return xaBeX64LeafUEmitBlks(tail(blks), seen, lm, rmask, win64P, memP, acc, used);
  } else {
    const r = xaBeX64LeafUEmitInsts(tail(head(blks)), lm, rmask, win64P, memP, null, cons([0n, (lm.get(head(head(blks))) ?? null)], acc), used);
    if (al_eq(r, sym("fail"))) {
      return sym("fail");
    } else {
      return xaBeX64LeafUEmitBlks(tail(blks), seen, lm, rmask, win64P, memP, head(r), tail(r));
    }
  }
}

/** Number of branches to the bailout label left in the swept stream (Tier 2 iff positive). */
export function xaBeLeafBailRefs(xs: unknown, bail: unknown, n: unknown): unknown {
  if ((xs === null)) {
    return n;
  } else if ((pairp(head(xs)) &&
    ((al_truthy(xaBeX64LeafInP(head(head(xs)), [5n, 6n])) && al_equal(nth(2n, head(xs)), bail)) ||
      (al_truthy(xaBeX64LeafInP(head(head(xs)), [7n, 8n])) && al_equal(nth(1n, head(xs)), bail))))) {
    return xaBeLeafBailRefs(tail(xs), bail, al_wrap((n + 1n)));
  } else {
    return xaBeLeafBailRefs(tail(xs), bail, n);
  }
}

/** Callee-saved registers (in cs-order) whose bit is set in used. */
export function xaBeLeafUsedCs(order: unknown, used: unknown, acc: unknown): unknown {
  if ((order === null)) {
    return reverse(acc);
  } else if ((!((used & al_wrap((1n << (head(order) & 63n)))) === 0n))) {
    return xaBeLeafUsedCs(tail(order), used, cons(head(order), acc));
  } else {
    return xaBeLeafUsedCs(tail(order), used, acc);
  }
}

/**
 * Strip the RA-emitted frame of a spilling clone body: `push rbp; mov rbp, rsp; [push imm;] [sub rsp, S]` at entry and
 * `mov rsp, rbp; pop rbp; ret` at every exit (the canonical leaf template replaces both). Returns `#(body h s)` with
 * the RA spill slots in `[-(h + s), -h)` (h = 8 with the header push), `#(xs 0 0)` for a frameless body, or 'fail.
 */
export function xaBeX64LeafRaUnframe(xs: unknown): unknown {
  if ((!(pairp(xs) && al_equal(head(xs), [18n, 5n])))) {
    return [xs, 0n, 0n];
  } else if ((!(pairp(tail(xs)) && al_equal(nth(1n, xs), [1n, 5n, 4n])))) {
    return sym("fail");
  } else {
    const r1 = tail(tail(xs));
    const h = ((pairp(r1) && pairp(head(r1)) && al_equal(head(head(r1)), 20n)) ? 8n : 0n);
    const r2 = ((h === 8n) ? tail(r1) : r1);
    const s = (
      (pairp(r2) &&
        pairp(head(r2)) &&
        al_equal(head(head(r2)), 12n) &&
        al_equal(nth(1n, head(r2)), 4n) &&
        numberp(nth(2n, head(r2))))
        ? nth(2n, head(r2))
        : 0n
    );
    const r3 = ((s > 0n) ? tail(r2) : r2);
    if (((!((s & 7n) === 0n)) || (s > 2048n))) {
      return sym("fail");
    } else {
      return [xaBeX64LeafUnframeExits(r3, null), h, s];
    }
  }
}

/** Replace every `mov rsp, rbp; pop rbp; ret` exit with a plain `ret`. */
export function xaBeX64LeafUnframeExits(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((al_equal(head(xs), [1n, 4n, 5n]) &&
    pairp(tail(xs)) &&
    al_equal(nth(1n, xs), [19n, 5n]) &&
    pairp(tail(tail(xs))) &&
    al_equal(nth(2n, xs), [21n]))) {
    return xaBeX64LeafUnframeExits(tail(tail(tail(xs))), cons([21n], acc));
  } else {
    return xaBeX64LeafUnframeExits(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Remap the private negative RA spill slot offsets of a clone body into the descriptor's private spill area: a slot
 * `off < 0` of the RA frame (header h) moves to `off + h - 8k - 8 * nsaves` below the callee-saved pushes and the
 * raw-argument slots. Positive `[rbp + 16 + slot]` caller-stack argument loads are NEVER modified.
 */
export function xaBeX64LeafRemapSpills(xs: unknown, delta: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    return xaBeX64LeafRemapSpills(tail(xs), delta, cons(
      ((al_truthy(xaBeX64LeafInP(op, [2n, 95n])) &&
        al_equal(nth(2n, ins), 5n) &&
        numberp(nth(3n, ins)) &&
        (nth(3n, ins) < 0n)) ? [op, nth(1n, ins), 5n, al_wrap((nth(3n, ins) + delta))] : ((al_truthy(xaBeX64LeafInP(op, [3n, 96n, 142n])) &&
        al_equal(nth(1n, ins), 5n) &&
        numberp(nth(2n, ins)) &&
        (nth(2n, ins) < 0n)) ? [op, 5n, al_wrap((nth(2n, ins) + delta)), nth(3n, ins)] : ins)),
      acc
    ));
  }
}

/** Minimum negative `[rbp + off]` spill offset used in xs (0 if none). */
export function xaBeX64LeafMinNegRbp(xs: unknown, mn: unknown): unknown {
  if ((xs === null)) {
    return mn;
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    const off = ((al_truthy(xaBeX64LeafInP(op, [2n, 95n])) &&
      al_equal(nth(2n, ins), 5n) &&
      numberp(nth(3n, ins)) &&
      (nth(3n, ins) < 0n)) ? nth(3n, ins) : ((al_truthy(xaBeX64LeafInP(op, [3n, 96n, 142n])) &&
      al_equal(nth(1n, ins), 5n) &&
      numberp(nth(2n, ins)) &&
      (nth(2n, ins) < 0n)) ? nth(2n, ins) : 0n));
    return xaBeX64LeafMinNegRbp(tail(xs), ((off < mn) ? off : mn));
  }
}

/** True when x86-64 MIR list xs references private slot `[rbp + off]`. */
export function xaBeX64LeafUsesRbpOffP(xs: unknown, off: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy((() => {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    return al_or(
      (
        al_truthy(xaBeX64LeafInP(op, [2n, 95n]))
          ? (al_equal(nth(2n, ins), 5n) && al_equal(nth(3n, ins), off))
          : null
      ),
      () => (
        al_truthy(xaBeX64LeafInP(op, [3n, 96n, 142n]))
          ? (al_equal(nth(1n, ins), 5n) && al_equal(nth(2n, ins), off))
          : null
      )
    );
  })())) {
    return true;
  } else {
    return xaBeX64LeafUsesRbpOffP(tail(xs), off);
  }
}

/** Verify `stk-desc` matches every `"stack"` entry of canonical classifier `cls-list` paired with `tags` in exact order. */
export function xaBeLeafStkDescMatchesClsP(stkDesc: unknown, clsList: unknown, tags: unknown): unknown {
  if (((clsList === null) || (tags === null))) {
    return al_bool((stkDesc === null));
  } else if ((!(al_equal(nth(1n, head(clsList)), "stack")))) {
    return xaBeLeafStkDescMatchesClsP(stkDesc, tail(clsList), tail(tags));
  } else if ((stkDesc === null)) {
    return null;
  } else {
    const c = head(clsList);
    const e = head(stkDesc);
    return (
      pairp(e)
        ? (
          (xaListLen(e) === 4n)
            ? (
              al_equal(nth(0n, e), al_wrap((16n + nth(2n, c))))
                ? (
                  al_equal(nth(1n, e), head(tags))
                    ? (
                      al_equal(nth(2n, e), nth(3n, c))
                        ? xaBeLeafStkDescMatchesClsP(tail(stkDesc), tail(clsList), tail(tags))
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
}

/** True when any entry of `stk-desc` already has register home `(gpr . r)`. */
export function xaBeLeafStkHasGprP(stkDesc: unknown, r: unknown): unknown {
  if ((stkDesc === null)) {
    return null;
  } else if (al_equal(nth(3n, head(stkDesc)), cons(sym("gpr"), r))) {
    return true;
  } else {
    return xaBeLeafStkHasGprP(tail(stkDesc), r);
  }
}

/**
 * Locate the exact straight-line entry caller-stack load of `disp` for `tg` into scratch register `scratch`:
 * returns the index right after the load (or `raw-i32` pair), or -1 if absent before any branch/label/terminator.
 */
export function xaBeLeafPromoFindLoad(code: unknown, i: unknown, disp: unknown, tg: unknown, isa: unknown, scratch: unknown): unknown {
  if ((i >= al_len(code))) {
    return -1n;
  } else {
    const ins = al_vec_ref(code, i);
    const x64P = al_equal(isa, "x86-64");
    const op = (pairp(ins) ? head(ins) : null);
    if ((!pairp(ins))) {
      return -1n;
    } else if (((i > 0n) && al_equal(op, (al_truthy(x64P) ? 0n : sym("lbl"))))) {
      return -1n;
    } else if ((al_truthy(x64P) && al_equal(tg, "raw-i32") && al_equal(ins, [135n, scratch, 5n, disp]))) {
      if (((al_wrap((i + 1n)) < al_len(code)) &&
        al_equal(al_vec_ref(code, al_wrap((i + 1n))), [145n, 32n, scratch, scratch]))) {
        return al_wrap((i + 2n));
      } else {
        return -1n;
      }
    } else if ((al_truthy(x64P) && al_equal(tg, "raw-u32") && al_equal(ins, [135n, scratch, 5n, disp]))) {
      return al_wrap((i + 1n));
    } else if ((al_truthy(x64P) && al_equal(tg, "raw-bool") && al_equal(ins, [38n, scratch, 5n, disp]))) {
      return al_wrap((i + 1n));
    } else if ((al_truthy(x64P) &&
      (!(al_equal(tg, "raw-i32"))) &&
      (!(al_equal(tg, "raw-u32"))) &&
      (!(al_equal(tg, "raw-bool"))) &&
      al_equal(ins, [2n, scratch, 5n, disp]))) {
      return al_wrap((i + 1n));
    } else if (((!al_truthy(x64P)) &&
      al_equal(tg, "raw-i32") &&
      al_equal(ins, [sym("ldrsw-x"), scratch, 29n, disp]))) {
      return al_wrap((i + 1n));
    } else if (((!al_truthy(x64P)) &&
      al_equal(tg, "raw-u32") &&
      al_equal(ins, [sym("ldr-w"), scratch, 29n, disp]))) {
      return al_wrap((i + 1n));
    } else if (((!al_truthy(x64P)) &&
      al_equal(tg, "raw-bool") &&
      al_equal(ins, [sym("ldr-b"), scratch, 29n, disp]))) {
      return al_wrap((i + 1n));
    } else if (((!al_truthy(x64P)) &&
      (!(al_equal(tg, "raw-i32"))) &&
      (!(al_equal(tg, "raw-u32"))) &&
      (!(al_equal(tg, "raw-bool"))) &&
      al_equal(ins, [sym("ldr-x"), scratch, 29n, disp]))) {
      return al_wrap((i + 1n));
    } else if ((al_truthy(xaBeLeafMirTermP(ins, isa)) || (!(xaBeLeafMirBrLbl(ins, isa) === null)))) {
      return -1n;
    } else {
      return xaBeLeafPromoFindLoad(code, al_wrap((i + 1n)), disp, tg, isa, scratch);
    }
  }
}

/** Skip 0..fuel straight-line in-place scratch tag-conversion ops starting at index j. */
export function xaBeLeafPromoSkipConv(code: unknown, j: unknown, isa: unknown, fuel: unknown): unknown {
  if (((j >= al_len(code)) || (fuel <= 0n))) {
    return j;
  } else if (al_truthy((
    al_equal(isa, "x86-64")
      ? xaBeLeafX64R11ConvP(al_vec_ref(code, j))
      : xaBeLeafA64X16ConvP(al_vec_ref(code, j))
  ))) {
    return xaBeLeafPromoSkipConv(code, al_wrap((j + 1n)), isa, al_wrap((fuel - 1n)));
  } else {
    return j;
  }
}

/**
 * True when `ins` is a read-only frame-pointer load (`[rbp + disp]` on x86-64, `[x29, #disp]` on AArch64) into a
 * non-frame register. Every other instruction touching `rbp`/`rsp` (x86-64) or `x29`/`x30`/`sp` (AArch64), including
 * ANY private stack store (GPR, FPR, vector, narrow, wide, pair, immediate, indexed, push, RMW, or address-taking
 * `lea`/`add` of `rbp`/`x29`/`sp`), is rejected by `xa-be-leaf-promo-priv-store-p`.
 */
export function xaBeLeafPromoFpLoadP(ins: unknown, isa: unknown): unknown {
  return (
    pairp(ins)
      ? (() => {
        const op = head(ins);
        if (al_equal(isa, "x86-64")) {
          return (
            al_truthy(xaBeX64LeafInP(op, [2n, 38n, 95n, 135n]))
              ? (
                al_equal(nth(2n, ins), 5n) &&
                (
                  numberp(nth(3n, ins)) &&
                  (al_bool((op === 95n)) || al_bool((!(al_truthy(xaBeLeafX64FpSpP(nth(1n, ins)))))))
                )
              )
              : null
          );
        } else {
          return (
            al_truthy(xaBeX64LeafInP(
              op,
              [
                sym("ldr-x"),
                sym("ldr-w"),
                sym("ldrsw-x"),
                sym("ldr-b"),
                sym("ldr-d"),
                sym("ldur-x"),
                sym("ldur-d")
              ]
            ))
              ? (
                al_equal(nth(2n, ins), 29n)
                  ? (
                    numberp(nth(3n, ins))
                      ? al_or(
                        xaBeX64LeafInP(op, [sym("ldr-d"), sym("ldur-d")]),
                        () => al_bool((!(al_truthy(xaBeLeafA64FpSpP(nth(1n, ins))))))
                      )
                      : null
                  )
                  : null
              )
              : null
          );
        }
      })()
      : null
  );
}

/**
 * True when `ins` is ANY private stack store or other forbidden frame/stack-pointer access (GPR, FPR, vector,
 * narrow, wide, pair, immediate, indexed, push/pop/call/probe, RMW, or address-taking `lea`/`add` of `rbp`/`rsp`/
 * `x29`/`x30`/`sp`): rejects promotion unconditionally with zero copy-tracking heuristics (Sol-R3-H1 / Opus-R3-L1).
 */
export function xaBeLeafPromoPrivStoreP(ins: unknown, isa: unknown): unknown {
  if ((!pairp(ins))) {
    return true;
  } else if (al_truthy(xaBeLeafPromoFpLoadP(ins, isa))) {
    return null;
  } else if (al_equal(isa, "x86-64")) {
    return xaBeLeafX64TouchesFpSpP(ins);
  } else {
    return xaBeLeafA64TouchesFpSpP(ins);
  }
}

/**
 * Update scratch-liveness across known leaf MIR instruction `ins`: returns `'keep`, `'kill` (writes `scratch`),
 * or `'bad` on any unknown opcode (fail closed). No copy-alias heuristics are needed because ANY reachable private
 * stack store after the promoted load rejects promotion unconditionally.
 */
export function xaBeLeafPromoStep(ins: unknown, isa: unknown, scratch: unknown): unknown {
  if ((!pairp(ins))) {
    return sym("bad");
  } else {
    const op = head(ins);
    if (al_equal(isa, "x86-64")) {
      if ((!numberp(op))) {
        return sym("bad");
      } else if (al_truthy(xaBeX64LeafInP(
        op,
        [
          0n,
          5n,
          6n,
          7n,
          8n,
          21n,
          51n,
          191n,
          267n,
          10n,
          13n,
          22n,
          28n,
          91n,
          3n,
          39n,
          136n,
          144n,
          142n,
          41n,
          43n,
          45n,
          188n,
          248n,
          96n,
          115n,
          83n,
          86n,
          87n,
          88n,
          89n,
          90n,
          94n,
          95n,
          114n,
          116n,
          117n,
          152n,
          168n,
          184n,
          185n,
          195n,
          196n,
          197n,
          79n,
          92n
        ]
      ))) {
        return sym("keep");
      } else if (al_truthy(xaBeX64LeafInP(op, [63n, 64n, 65n, 66n]))) {
        if ((al_equal(scratch, 0n) || al_equal(scratch, 2n))) {
          return sym("kill");
        } else {
          return sym("keep");
        }
      } else if ((op === 52n)) {
        if (al_equal(scratch, 2n)) {
          return sym("kill");
        } else {
          return sym("keep");
        }
      } else if (al_truthy(xaBeX64LeafInP(op, [76n, 140n, 145n]))) {
        if (al_equal(nth(2n, ins), scratch)) {
          return sym("kill");
        } else {
          return sym("keep");
        }
      } else if (al_truthy(xaBeX64LeafInP(
        op,
        [
          1n,
          2n,
          4n,
          11n,
          12n,
          14n,
          16n,
          23n,
          24n,
          25n,
          26n,
          27n,
          29n,
          30n,
          31n,
          32n,
          33n,
          34n,
          35n,
          36n,
          37n,
          38n,
          40n,
          42n,
          44n,
          56n,
          57n,
          58n,
          61n,
          62n,
          67n,
          69n,
          77n,
          78n,
          80n,
          120n,
          135n,
          137n,
          138n,
          139n,
          141n,
          143n,
          148n,
          163n,
          183n,
          187n,
          189n,
          207n,
          245n,
          246n,
          247n,
          266n
        ]
      ))) {
        if (al_equal(nth(1n, ins), scratch)) {
          return sym("kill");
        } else {
          return sym("keep");
        }
      } else {
        return sym("bad");
      }
    } else if ((!symbolp(op))) {
      return sym("bad");
    } else if (al_truthy(xaBeX64LeafInP(
      op,
      [
        sym("lbl"),
        sym("nop"),
        sym("ret"),
        sym("b"),
        sym("bcond"),
        sym("cbz"),
        sym("cbnz"),
        sym("tbz"),
        sym("tbnz"),
        sym("cmp-i"),
        sym("cmn-i"),
        sym("cmp-i12"),
        sym("cmn-i12"),
        sym("tst-bm"),
        sym("tst-bm0"),
        sym("ccmp-i"),
        sym("cmp-r"),
        sym("cmp-r-asr63"),
        sym("tst-r"),
        sym("cmp-r-lsl"),
        sym("cmp-r-lsr"),
        sym("cmp-r-asr"),
        sym("tst-r-lsl"),
        sym("tst-r-lsr"),
        sym("tst-r-asr"),
        sym("str-x"),
        sym("str-w"),
        sym("str-h"),
        sym("str-b"),
        sym("stur-x"),
        sym("stur-w"),
        sym("stur-h"),
        sym("stur-b"),
        sym("str-rx"),
        sym("str-rw"),
        sym("str-rh"),
        sym("str-rb"),
        sym("stp-off"),
        sym("ldr-d"),
        sym("ldr-s"),
        sym("ldur-d"),
        sym("ldur-s"),
        sym("str-d"),
        sym("str-s"),
        sym("stur-d"),
        sym("stur-s"),
        sym("ldr-rd"),
        sym("ldr-rs"),
        sym("str-rd"),
        sym("str-rs"),
        sym("fadd-d"),
        sym("fsub-d"),
        sym("fmul-d"),
        sym("fdiv-d"),
        sym("fsqrt-d"),
        sym("frintm-d"),
        sym("frintp-d"),
        sym("frintz-d"),
        sym("fmov-dd"),
        sym("fcvt-ds"),
        sym("fcvt-sd"),
        sym("fmadd-d"),
        sym("fmsub-d"),
        sym("fcmp-d"),
        sym("fcsel-d"),
        sym("fmov-dx"),
        sym("scvtf-dx")
      ]
    ))) {
      return sym("keep");
    } else if (al_eq(op, sym("ldp-off"))) {
      if ((al_equal(nth(1n, ins), scratch) || al_equal(nth(2n, ins), scratch))) {
        return sym("kill");
      } else {
        return sym("keep");
      }
    } else if (al_truthy(xaBeX64LeafInP(
      op,
      [
        sym("mov-rr"),
        sym("movz"),
        sym("movn"),
        sym("movk"),
        sym("neg-r"),
        sym("mvn-r"),
        sym("clz"),
        sym("rbit"),
        sym("rev"),
        sym("rev32"),
        sym("add-i"),
        sym("sub-i"),
        sym("add-i12"),
        sym("sub-i12"),
        sym("ror-i32"),
        sym("ror-i64"),
        sym("ubfm"),
        sym("sbfm"),
        sym("and-bm"),
        sym("orr-bm"),
        sym("eor-bm"),
        sym("and-bm0"),
        sym("orr-bm0"),
        sym("eor-bm0"),
        sym("add-r"),
        sym("sub-r"),
        sym("and-r"),
        sym("bic-r"),
        sym("orr-r"),
        sym("orn-r"),
        sym("eor-r"),
        sym("mul"),
        sym("smulh"),
        sym("umulh"),
        sym("lslv"),
        sym("lsrv"),
        sym("asrv"),
        sym("rorv"),
        sym("rorv32"),
        sym("sdiv"),
        sym("udiv"),
        sym("madd"),
        sym("msub"),
        sym("add-r-lsl"),
        sym("add-r-lsr"),
        sym("add-r-asr"),
        sym("sub-r-lsl"),
        sym("sub-r-lsr"),
        sym("sub-r-asr"),
        sym("and-r-lsl"),
        sym("and-r-lsr"),
        sym("and-r-asr"),
        sym("orr-r-lsl"),
        sym("orr-r-lsr"),
        sym("orr-r-asr"),
        sym("eor-r-lsl"),
        sym("eor-r-lsr"),
        sym("eor-r-asr"),
        sym("adds-r"),
        sym("subs-r"),
        sym("adds-i"),
        sym("subs-i"),
        sym("adds-i12"),
        sym("subs-i12"),
        sym("csel"),
        sym("csinc"),
        sym("csinv"),
        sym("csneg"),
        sym("cset"),
        sym("adr-ldr-x"),
        sym("fmov-xd"),
        sym("ldr-x"),
        sym("ldr-w"),
        sym("ldrsw-x"),
        sym("ldr-h"),
        sym("ldrsh-x"),
        sym("ldr-b"),
        sym("ldrsb-x"),
        sym("ldur-x"),
        sym("ldur-w"),
        sym("ldursw-x"),
        sym("ldur-h"),
        sym("ldursh-x"),
        sym("ldur-b"),
        sym("ldursb-x"),
        sym("ldr-rx"),
        sym("ldr-rw"),
        sym("ldr-rh"),
        sym("ldr-rb"),
        sym("ldrsw-rx"),
        sym("ldrsh-rx"),
        sym("ldrsb-rx")
      ]
    ))) {
      if (al_equal(nth(1n, ins), scratch)) {
        return sym("kill");
      } else {
        return sym("keep");
      }
    } else {
      return sym("bad");
    }
  }
}

/**
 * Forward CFG walk from `j1` (right after a promoted candidate load + in-place conversions): visits EVERY instruction
 * reachable from `j1` (never stopping on scratch kill), rejects immediately on ANY private stack store (GPR, FPR,
 * vector, narrow, wide, pair, immediate, indexed, push, RMW, or any non-load access to `rbp`/`rsp`/`x29`/`x30`/`sp`)
 * or any unknown opcode / bad branch / fall-off, and requires `scratch` to actually be read before overwrite on at
 * least one path (blocking omitted/dead stores).
 */
export function xaBeLeafPromoWalk(code: unknown, wl: unknown, isa: unknown, scratch: unknown, lbls: unknown, bail: unknown, seen: unknown, anyRead: unknown): unknown {
  if ((wl === null)) {
    return anyRead;
  } else {
    const i = head(head(wl));
    const live = tail(head(wl));
    const rest = tail(wl);
    const bit = (al_truthy(live) ? 2n : 1n);
    if (((i < 0n) || (i >= al_len(code)))) {
      return null;
    } else {
      const old = (seen.has(i) ? (seen.get(i) ?? null) : 0n);
      if ((!((old & bit) === 0n))) {
        return xaBeLeafPromoWalk(code, rest, isa, scratch, lbls, bail, seen, anyRead);
      } else {
        const seen1 = mapPut(seen, i, (old | bit));
        const ins = al_vec_ref(code, i);
        const x64P = al_equal(isa, "x86-64");
        const op = (pairp(ins) ? head(ins) : null);
        if ((!pairp(ins))) {
          return null;
        } else if (al_equal(op, (al_truthy(x64P) ? 0n : sym("lbl")))) {
          return xaBeLeafPromoWalk(code, cons(cons(al_wrap((i + 1n)), live), rest), isa, scratch, lbls, bail, seen1, anyRead);
        } else if (al_truthy(xaBeLeafPromoPrivStoreP(ins, isa))) {
          return null;
        } else {
          const rdHit = (
            al_truthy(live)
              ? (al_truthy(x64P) ? xaBeX64LeafReadsRegP(ins, scratch) : xaBeA64LeafReadsGprP(ins, scratch))
              : null
          );
          const ar1 = (al_truthy(anyRead) ? anyRead : rdHit);
          const st = xaBeLeafPromoStep(ins, isa, scratch);
          const live1 = (al_truthy(live) ? al_eq(st, sym("keep")) : null);
          const l = xaBeLeafMirBrLbl(ins, isa);
          const bailP = (al_bool((!(bail === null))) && al_equal(l, bail));
          if (al_eq(st, sym("bad"))) {
            return null;
          } else if (al_truthy(xaBeLeafMirTermP(ins, isa))) {
            if (((l === null) || al_truthy(bailP))) {
              return xaBeLeafPromoWalk(code, rest, isa, scratch, lbls, bail, seen1, ar1);
            } else if (lbls.has(l)) {
              return xaBeLeafPromoWalk(code, cons(cons((lbls.get(l) ?? null), live1), rest), isa, scratch, lbls, bail, seen1, ar1);
            } else {
              return null;
            }
          } else if ((!(l === null))) {
            if (al_truthy(bailP)) {
              return xaBeLeafPromoWalk(code, cons(cons(al_wrap((i + 1n)), live1), rest), isa, scratch, lbls, bail, seen1, ar1);
            } else if (lbls.has(l)) {
              return xaBeLeafPromoWalk(code, cons(cons(al_wrap((i + 1n)), live1), cons(cons((lbls.get(l) ?? null), live1), rest)), isa, scratch, lbls, bail, seen1, ar1);
            } else {
              return null;
            }
          } else {
            return xaBeLeafPromoWalk(code, cons(cons(al_wrap((i + 1n)), live1), rest), isa, scratch, lbls, bail, seen1, ar1);
          }
        }
      }
    }
  }
}

/**
 * True iff a non-`raw-f64` spilled parameter whose RA slot disappeared from `code` is a genuine peephole-forwarded
 * scratch home: its exact caller-stack load into `scratch` sits in the straight-line entry prefix, NO private stack
 * store of any kind is reachable after the promoted load, and `scratch` is actually read before kill.
 */
export function xaBeLeafPromoForwardedP(code: unknown, disp: unknown, tg: unknown, isa: unknown, scratch: unknown, lbls: unknown, bail: unknown): unknown {
  const x64P = al_equal(isa, "x86-64");
  const lbl0P = (
    al_bool((al_len(code) > 0n)) &&
    (
      pairp(al_vec_ref(code, 0n)) &&
      al_equal(head(al_vec_ref(code, 0n)), (al_truthy(x64P) ? 0n : sym("lbl")))
    )
  );
  const j0 = xaBeLeafPromoFindLoad(code, (al_truthy(lbl0P) ? 1n : 0n), disp, tg, isa, scratch);
  if ((j0 < 0n)) {
    return null;
  } else {
    const j1 = xaBeLeafPromoSkipConv(code, j0, isa, (al_truthy(x64P) ? 4n : 3n));
    return xaBeLeafPromoWalk(code, [cons(j1, true)], isa, scratch, lbls, bail, new Map(), null);
  }
}

/**
 * Remap any `(mem . ra-off)` spill homes in `stk-desc` by `delta` into final descriptor offsets; when a non-`raw-f64`
 * integer/bool/ptr RA spill slot was genuinely eliminated by peephole forwarding into scratch register `scratch`
 * (at most ONE promoted home per scratch register, ZERO reachable private stack stores after the promoted load, and
 * scratch actually read before kill), promote its exact home to `(gpr . scratch)`. Never promotes `raw-f64`.
 */
export function xaBeLeafRemapStkDescBodyEx(stkDesc: unknown, delta: unknown, body: unknown, isa: unknown, scratch: unknown, bail: unknown): unknown {
  const code = xaAirListToVec(body);
  const lbls = xaBeLeafMirLabels(code, 0n, (al_equal(isa, "x86-64") ? 0n : sym("lbl")), new Map());
  const pused = xaBeLeafStkHasGprP(stkDesc, scratch);
  return xaBeLeafRemapStkDescLoop(stkDesc, delta, body, code, isa, scratch, lbls, bail, pused, null);
}

export function xaBeLeafRemapStkDescLoop(stkDesc: unknown, delta: unknown, body: unknown, code: unknown, isa: unknown, scratch: unknown, lbls: unknown, bail: unknown, pused: unknown, acc: unknown): unknown {
  if ((stkDesc === null)) {
    return reverse(acc);
  } else {
    const e = head(stkDesc);
    const disp = nth(0n, e);
    const tg = nth(1n, e);
    const h = nth(3n, e);
    const promo = (
      (!al_truthy(pused))
        ? (
          pairp(h)
            ? (
              al_eq(head(h), sym("mem"))
                ? (
                  (!(al_equal(tg, "raw-f64")))
                    ? (
                      (!(al_truthy((
                        al_equal(isa, "x86-64")
                          ? xaBeX64LeafUsesRbpOffP(body, tail(h))
                          : xaBeA64LeafUsesFpOffP(body, tail(h))
                      ))))
                        ? xaBeLeafPromoForwardedP(code, disp, tg, isa, scratch, lbls, bail)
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
    const h1 = ((!(pairp(h) && al_eq(head(h), sym("mem")))) ? h : (al_truthy(promo) ? cons(sym("gpr"), scratch) : cons(sym("mem"), al_wrap((tail(h) + delta)))));
    return xaBeLeafRemapStkDescLoop(tail(stkDesc), delta, body, code, isa, scratch, lbls, bail, (al_truthy(pused) ? pused : promo), cons([disp, tg, nth(2n, e), h1], acc));
  }
}

/** x86-64 MIR clone of a unified leaf body with optional Wave 4A-3 caller-stack descriptor `stk-desc`. */
export function xaBeX64LeafCloneUEx(uIr: unknown, flbl: unknown, cSym: unknown, fixr: unknown, win64P: unknown, csP: unknown, memP: unknown, spillP: unknown, stkDesc: unknown): unknown {
  const ir = xaNormInsts(uIr);
  const bail = xaBeLeafBailLbl(cSym);
  const stkP = pairp(stkDesc);
  const uf = (
    (pairp(ir) && al_equal(head(ir), [0n, flbl]))
      ? xaBeX64LeafRaUnframe(xaBeX64LeafStripGs224(xaBeX64LeafStripDbg(tail(ir), null), null))
      : sym("fail")
  );
  const body0 = (
    (al_eq(uf, sym("fail")) ||
      ((!al_truthy(spillP)) && (!al_truthy(stkP)) && (al_vec_ref(uf, 2n) > 0n)))
      ? sym("fail")
      : al_vec_ref(uf, 0n)
  );
  const mo = (al_eq(uf, sym("fail")) ? memP : (((al_vec_ref(uf, 2n) > 0n) || al_truthy(stkP)) ? [
    memP,
    al_wrap((0n - al_wrap((al_vec_ref(uf, 1n) + al_vec_ref(uf, 2n))))),
    al_wrap((0n - al_vec_ref(uf, 1n))),
    stkDesc
  ] : memP));
  const lm0 = (
    al_eq(body0, sym("fail"))
      ? sym("fail")
      : xaBeX64LeafLabelMap(body0, flbl, (".Llf_" + (cSym + "_")), new Map(), new Map())
  );
  const lm = ((al_eq(lm0, sym("fail")) || lm0.has(bail)) ? sym("fail") : mapPut(lm0, bail, bail));
  const tails = (al_eq(lm, sym("fail")) ? null : mapPut(xaBeX64LeafLabelTails(body0, new Map()), bail, [[21n]]));
  const sh = (
    (al_eq(lm, sym("fail")) || al_truthy(xaBeX64LeafRefsP(body0, flbl)))
      ? sym("fail")
      : xaBeX64LeafStripHead(body0, fixr, null, null, tails)
  );
  const body = (al_eq(sh, sym("fail")) ? sym("fail") : tail(sh));
  const blks = (al_eq(body, sym("fail")) ? null : xaBeX64LeafSplit(body, flbl, null, null));
  const seen = (
    al_eq(body, sym("fail"))
      ? sym("fail")
      : xaBeX64LeafUReach([flbl], xaBeX64LeafBlkMap(blks, new Map()), xaBeX64LeafNextMap(blks, new Map()), lm, bail, new Map())
  );
  const rmask = xaBeX64LeafRmask(win64P, csP);
  const r = (
    al_eq(seen, sym("fail"))
      ? sym("fail")
      : xaBeX64LeafUEmitBlks(blks, seen, mapPut(lm, flbl, (".Lleaf_" + cSym)), rmask, win64P, mo, null, 0n)
  );
  const fwd = (al_eq(r, sym("fail")) ? null : reverse(head(r)));
  const mneg = ((al_truthy(stkP) && (!(al_eq(r, sym("fail"))))) ? xaBeX64LeafMinNegRbp(fwd, 0n) : 0n);
  const spill1 = ((!al_truthy(stkP)) ? (al_eq(uf, sym("fail")) ? 0n : al_vec_ref(uf, 2n)) : ((mneg < 0n) ? al_wrap((al_wrap((0n - al_vec_ref(uf, 1n))) - mneg)) : 0n));
  const h1 = ((!al_truthy(stkP)) ? (al_eq(uf, sym("fail")) ? 0n : al_vec_ref(uf, 1n)) : ((mneg < 0n) ? al_vec_ref(uf, 1n) : 0n));
  if (((!(al_eq(r, sym("fail")))) &&
    (al_truthy(spillP) || (spill1 === 0n)) &&
    al_truthy(xaBeX64LeafEndsP(head(r))) &&
    ((!al_truthy(head(sh))) ||
      al_truthy(xaBeX64LeafR11DeadP(
        fwd,
        11n,
        mapPut(xaBeX64LeafLabelTails(fwd, new Map()), bail, [[21n]]),
        new Map()
      ))))) {
    return [
      fwd,
      ((xaBeLeafBailRefs(fwd, bail, 0n) > 0n) ? 2n : 1n),
      xaBeLeafUsedCs((al_truthy(win64P) ? [3n, 6n, 7n, 12n, 13n, 14n, 15n] : [3n, 12n, 13n, 14n, 15n]), tail(r), null),
      spill1,
      h1
    ];
  } else {
    return null;
  }
}

/** True when every parameter has an admitted leaf C type (`i64`/`int`/`u64`/`c-ptr`/`i32`/`u32`/`bool`/`f64`). */
export function xaBeLeafCParamsOkP(params: unknown): unknown {
  if ((params === null)) {
    return true;
  } else if (al_truthy((() => {
    const fty = xaBeX64ParamFty(head(params));
    return (al_equal(fty, "f64") ? true : (al_equal(fty, "bool") ? true : xaBeX64LeafIntFtyP(fty)));
  })())) {
    return xaBeLeafCParamsOkP(tail(params));
  } else {
    return null;
  }
}

/**
 * Unified x86-64 signature gate (Sections 3.1, 3.8): admits register-only signatures AND framed C-stack
 * signatures up to 16 total parameters via `xa-ffi-classify-args`.
 */
export function xaBeX64LeafUSigP(params: unknown, retTy: unknown, win64P: unknown): unknown {
  return (
    al_truthy(xaBeX64LeafInP(retTy, ["i64", "int", "u64", "i32", "u32", "bool", "void", "f64"]))
      ? (
        al_truthy(xaBeLeafCParamsOkP(params))
          ? al_or(
            xaBeX64LeafSigOkTdP(params, "i64", win64P, 0n, 0n),
            () => al_bool((xaListLen(params) <= 16n))
          )
          : null
      )
      : null
  );
}

/**
 * Wave 4A-3 `"leaf-c-abi"` entry parameter split on x86-64 driven by `xa-ffi-classify-args`:
 * returns `(list reg-pairs stk-loads)` where each `stk-loads` item is `(list slot sz tag loc)`.
 */
export function xaBeX64LeafCabiSplit(params: unknown, clsList: unknown, tags: unknown, locMap: unknown, vmap: unknown, liveM: unknown, win64P: unknown, regPairs: unknown, stkLoads: unknown): unknown {
  if (((params === null) || (clsList === null) || (tags === null))) {
    return [reverse(regPairs), reverse(stkLoads)];
  } else {
    const p = head(params);
    const e = head(clsList);
    const tg = head(tags);
    const cls = nth(1n, e);
    const slot = nth(2n, e);
    const sz = nth(3n, e);
    const vid0 = xaAirRaVmapGet(vmap, xaAirVParamName(p));
    const vid = ((vid0 === null) ? -1n : vid0);
    const liveP = ((vid >= 0n) ? xaBeX64LiveVidP(liveM, vid) : null);
    const loc = (al_truthy(liveP) ? (locMap.get(vid) ?? null) : null);
    if (al_equal(cls, "gpr")) {
      const src = nth(
        slot,
        (al_truthy(win64P) ? ["rcx", "rdx", "r8", "r9"] : ["rdi", "rsi", "rdx", "rcx", "r8", "r9"])
      );
      return xaBeX64LeafCabiSplit(tail(params), tail(clsList), tail(tags), locMap, vmap, liveM, win64P, ((loc === null) ? regPairs : cons(cons(loc, src), regPairs)), stkLoads);
    } else if (al_equal(cls, "fpr")) {
      const src = nth(slot, ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7"]);
      return xaBeX64LeafCabiSplit(tail(params), tail(clsList), tail(tags), locMap, vmap, liveM, win64P, ((loc === null) ? regPairs : cons(cons(loc, src), regPairs)), stkLoads);
    } else if (al_equal(cls, "stack")) {
      return xaBeX64LeafCabiSplit(tail(params), tail(clsList), tail(tags), locMap, vmap, liveM, win64P, regPairs, ((loc === null) ? stkLoads : cons([slot, sz, tg, loc], stkLoads)));
    } else {
      throw new Error(("x64 leaf-c-abi: unexpected arg class: " + al_str(cls)));
    }
  }
}

/** Emit read-only per-tag caller-stack loads `[rbp + 16 + slot]` for Wave 4A-3 `"leaf-c-abi"` (Sections 3.4, 3.5, 3.8). */
export function xaBeX64LeafCabiLoadStk(stkLoads: unknown, fr: unknown, st: unknown): unknown {
  if ((stkLoads === null)) {
    return st;
  } else {
    const it = head(stkLoads);
    const slot = nth(0n, it);
    const tg = nth(2n, it);
    const xloc = xaBeX64ResolveLoc(nth(3n, it), fr);
    const disp = al_wrap((16n + slot));
    const gprP = al_eq(head(xloc), sym("gpr"));
    const xmmP = al_eq(head(xloc), sym("xmm"));
    const r = (al_truthy(gprP) ? tail(xloc) : 11n);
    const st1 = (al_equal(tg, "raw-f64") ? (
      al_truthy(xmmP)
        ? xaBeX64Emit([95n, tail(xloc), 5n, disp], st)
        : (() => {
          const __th_1 = st;
          const __th_2 = xaBeX64Emit([2n, 11n, 5n, disp], __th_1);
          return xaBeX64StoreGpr(xloc, 11n, __th_2);
        })()
    ) : (al_equal(tg, "raw-i32") ? (() => {
      const s0 = (() => {
        const __th_1 = st;
        const __th_2 = xaBeX64Emit([135n, 11n, 5n, disp], __th_1);
        const __th_3 = xaBeX64Emit([145n, 32n, r, 11n], __th_2);
        return xaBeX64Emit([34n, r, 3n], __th_3);
      })();
      if (al_truthy(gprP)) {
        return s0;
      } else {
        return xaBeX64StoreGpr(xloc, 11n, s0);
      }
    })() : (al_equal(tg, "raw-u32") ? (() => {
      const s0 = (() => {
        const __th_1 = st;
        const __th_2 = xaBeX64Emit([135n, r, 5n, disp], __th_1);
        return xaBeX64Emit([34n, r, 3n], __th_2);
      })();
      if (al_truthy(gprP)) {
        return s0;
      } else {
        return xaBeX64StoreGpr(xloc, 11n, s0);
      }
    })() : (al_equal(tg, "raw-bool") ? (() => {
      const s0 = (() => {
        const __th_1 = st;
        const __th_2 = xaBeX64Emit([38n, r, 5n, disp], __th_1);
        const __th_3 = xaBeX64Emit([28n, r, r], __th_2);
        const __th_4 = xaBeX64Emit([140n, "ne", r], __th_3);
        return xaBeX64Emit([141n, r], __th_4);
      })();
      if (al_truthy(gprP)) {
        return s0;
      } else {
        return xaBeX64StoreGpr(xloc, 11n, s0);
      }
    })() : ((al_equal(tg, "raw-u64-mod") || al_equal(tg, "raw-ptr56")) ? (() => {
      const s0 = xaBeX64Emit([2n, r, 5n, disp], st);
      if (al_truthy(gprP)) {
        return s0;
      } else {
        return xaBeX64StoreGpr(xloc, 11n, s0);
      }
    })() : (() => {
      const s0 = (() => {
        const __th_1 = st;
        const __th_2 = xaBeX64Emit([2n, r, 5n, disp], __th_1);
        return xaBeX64Emit([34n, r, 3n], __th_2);
      })();
      if (al_truthy(gprP)) {
        return s0;
      } else {
        return xaBeX64StoreGpr(xloc, 11n, s0);
      }
    })())))));
    return xaBeX64LeafCabiLoadStk(tail(stkLoads), fr, st1);
  }
}

/** Emit x86-64 `"leaf-c-abi"` entry parameter copies: register parcopy first, then read-only `[rbp + 16 + slot]` loads. */
export function xaBeX64EmitEntryParamsLeafCAbi(airFn: unknown, raRes: unknown, locMap: unknown, vmap: unknown, fr: unknown, target: unknown, cloSelfVids: unknown, plan: unknown, st: unknown): unknown {
  const params = xaAirFnParams(airFn);
  const liveM = xaBeX64FrLiveM(fr);
  const win64P = xaTgtWin64AbiP(al_vec_ref(plan, 3n));
  const sp = xaBeX64LeafCabiSplit(params, al_vec_ref(plan, 1n), al_vec_ref(plan, 2n), locMap, vmap, liveM, win64P, null, null);
  const regPairs = xaAppendFast(nth(0n, sp), xaBeX64CloSelfPairs(cloSelfVids, locMap, liveM, null));
  const movs = ((regPairs === null) ? null : xaBeX64ResolveParcopyFr(regPairs, fr));
  if ((pairp(movs) && al_eq(head(movs), sym("err")))) {
    throw new Error(("x64 leaf-c-abi parcopy error: " + nth(1n, movs)));
  } else {
    const __th_1 = st;
    const __th_2 = xaBeX64EmitParcopyMovs(movs, fr, __th_1);
    return xaBeX64LeafCabiLoadStk(nth(1n, sp), fr, __th_2);
  }
}

/**
 * Build the initial caller-stack descriptor `(disp tag sz home)` from exact RA locations for a `"leaf-c-abi"` clone:
 * `'dead`, `(gpr . id)`, `(fpr . id)`, or `(mem . ra-off)` (never erased to `'reg`).
 */
export function xaBeX64LeafParamHomes(airFn: unknown, plan: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  return xaBeX64LeafParamHomesLoop(xaAirFnParams(airFn), al_vec_ref(plan, 1n), al_vec_ref(plan, 2n), locMap, vmap, xaBeX64FrLiveM(fr), fr, null);
}

export function xaBeX64LeafParamHomesLoop(params: unknown, clsList: unknown, tags: unknown, locMap: unknown, vmap: unknown, liveM: unknown, fr: unknown, acc: unknown): unknown {
  if (((params === null) || (clsList === null) || (tags === null))) {
    return reverse(acc);
  } else {
    const e = head(clsList);
    const tg = head(tags);
    if ((!(al_equal(nth(1n, e), "stack")))) {
      return xaBeX64LeafParamHomesLoop(tail(params), tail(clsList), tail(tags), locMap, vmap, liveM, fr, acc);
    } else {
      const vid0 = xaAirRaVmapGet(vmap, xaAirVParamName(head(params)));
      const vid = ((vid0 === null) ? -1n : vid0);
      const loc = (((vid >= 0n) && al_truthy(xaBeX64LiveVidP(liveM, vid))) ? (locMap.get(vid) ?? null) : null);
      const xloc = ((loc === null) ? null : xaBeX64ResolveLoc(loc, fr));
      const home = ((xloc === null) ? sym("dead") : (al_eq(head(xloc), sym("mem")) ? cons(sym("mem"), tail(xloc)) : (al_eq(head(xloc), sym("gpr")) ? cons(sym("gpr"), tail(xloc)) : (al_eq(head(xloc), sym("xmm")) ? cons(sym("fpr"), tail(xloc)) : sym("bad")))));
      return xaBeX64LeafParamHomesLoop(tail(params), tail(clsList), tail(tags), locMap, vmap, liveM, fr, cons([al_wrap((16n + nth(2n, e))), tg, nth(3n, e), home], acc));
    }
  }
}

/** Raw-argument register list `(kind . reg)` for Tier-2 `arg_save`, driven by `cls-list` (never saves `"stack"` slots). */
export function xaBeX64LeafArgRegsCls(clsList: unknown, win64P: unknown, acc: unknown): unknown {
  if ((clsList === null)) {
    return reverse(acc);
  } else {
    const e = head(clsList);
    const cls = nth(1n, e);
    const slot = nth(2n, e);
    return xaBeX64LeafArgRegsCls(tail(clsList), win64P, (al_equal(cls, "gpr") ? cons(
      cons(sym("g"), nth(slot, (al_truthy(win64P) ? [1n, 2n, 8n, 9n] : [7n, 6n, 2n, 1n, 8n, 9n]))),
      acc
    ) : (al_equal(cls, "fpr") ? cons(cons(sym("f"), slot), acc) : acc)));
  }
}

/** Register-passed tagged fixnum GPRs from `cls-list` and `tags` (excludes `"fpr"` and `"stack"` entries). */
export function xaBeX64LeafFixRegsCls(clsList: unknown, tags: unknown, win64P: unknown, acc: unknown): unknown {
  if (((clsList === null) || (tags === null))) {
    return acc;
  } else {
    const e = head(clsList);
    const tg = head(tags);
    const regs = (al_truthy(win64P) ? [1n, 2n, 8n, 9n] : [7n, 6n, 2n, 1n, 8n, 9n]);
    return xaBeX64LeafFixRegsCls(tail(clsList), tail(tags), win64P, (
      (al_equal(nth(1n, e), "gpr") &&
        al_truthy(member(tg, ["tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32"])))
        ? cons(nth(nth(2n, e), regs), acc)
        : acc
    ));
  }
}

/** Count `tagged-61-signed` parameters in `tags` (for 2^60 bias amortization). */
export function xaBeLeafCntTag61(tags: unknown, n: unknown): unknown {
  if ((tags === null)) {
    return n;
  } else if (al_equal(head(tags), "tagged-61-signed")) {
    return xaBeLeafCntTag61(tail(tags), al_wrap((n + 1n)));
  } else {
    return xaBeLeafCntTag61(tail(tags), n);
  }
}

/**
 * Classifier-driven x86-64 `c-sym` entry checks (register GPRs and read-only `[rsp + 8 + slot]` stack args) onto
 * reversed `acc`, branching `jne l-slow` immediately on failure while preserving `r11`, `rsp`, and all arg regs.
 */
export function xaBeX64LeafChkCls(clsList: unknown, tags: unknown, win64P: unknown, lSlow: unknown, acc: unknown): unknown {
  const useBias = al_bool((xaBeLeafCntTag61(tags, 0n) >= 2n));
  const a0 = (al_truthy(useBias) ? cons([4n, 10n, 1152921504606846976n], acc) : acc);
  return xaBeX64LeafChkClsLoop(clsList, tags, win64P, lSlow, useBias, a0);
}

export function xaBeX64LeafChkClsLoop(clsList: unknown, tags: unknown, win64P: unknown, lSlow: unknown, useBias: unknown, acc: unknown): unknown {
  if (((clsList === null) || (tags === null))) {
    return acc;
  } else {
    const e = head(clsList);
    const cls = nth(1n, e);
    const slot = nth(2n, e);
    const tg = head(tags);
    const regs = (al_truthy(win64P) ? [1n, 2n, 8n, 9n] : [7n, 6n, 2n, 1n, 8n, 9n]);
    const a1 = (al_equal(cls, "gpr") ? (() => {
      const reg = nth(slot, regs);
      if ((al_truthy(useBias) && al_equal(tg, "tagged-61-signed"))) {
        const __th_1 = acc;
        const __th_2 = cons([148n, 0n, reg, 10n, 0n, 0n], __th_1);
        const __th_3 = cons([35n, 0n, 61n], __th_2);
        return cons([5n, "ne", lSlow], __th_3);
      } else if (al_equal(tg, "tagged-61-signed")) {
        const __th_1 = acc;
        const __th_2 = cons([1n, 0n, reg], __th_1);
        const __th_3 = cons([34n, 0n, 3n], __th_2);
        const __th_4 = cons([36n, 0n, 3n], __th_3);
        const __th_5 = cons([27n, 0n, reg], __th_4);
        return cons([5n, "ne", lSlow], __th_5);
      } else if ((al_equal(tg, "tagged-60-unsigned") ||
        al_equal(tg, "tagged-56-ptr") ||
        al_equal(tg, "raw-ptr56"))) {
        const __th_1 = acc;
        const __th_2 = cons([1n, 0n, reg], __th_1);
        const __th_3 = cons([35n, 0n, (al_equal(tg, "tagged-60-unsigned") ? 60n : 56n)], __th_2);
        return cons([5n, "ne", lSlow], __th_3);
      } else {
        return acc;
      }
    })() : (al_equal(cls, "stack") ? (() => {
      const disp = al_wrap((8n + slot));
      if ((al_truthy(useBias) && al_equal(tg, "tagged-61-signed"))) {
        const __th_1 = acc;
        const __th_2 = cons([2n, 0n, 4n, disp], __th_1);
        const __th_3 = cons([148n, 0n, 0n, 10n, 0n, 0n], __th_2);
        const __th_4 = cons([35n, 0n, 61n], __th_3);
        return cons([5n, "ne", lSlow], __th_4);
      } else if (al_equal(tg, "tagged-61-signed")) {
        const __th_1 = acc;
        const __th_2 = cons([2n, 0n, 4n, disp], __th_1);
        const __th_3 = cons([1n, 10n, 0n], __th_2);
        const __th_4 = cons([34n, 10n, 3n], __th_3);
        const __th_5 = cons([36n, 10n, 3n], __th_4);
        const __th_6 = cons([27n, 10n, 0n], __th_5);
        return cons([5n, "ne", lSlow], __th_6);
      } else if ((al_equal(tg, "tagged-60-unsigned") ||
        al_equal(tg, "tagged-56-ptr") ||
        al_equal(tg, "raw-ptr56"))) {
        const __th_1 = acc;
        const __th_2 = cons([2n, 0n, 4n, disp], __th_1);
        const __th_3 = cons([35n, 0n, (al_equal(tg, "tagged-60-unsigned") ? 60n : 56n)], __th_2);
        return cons([5n, "ne", lSlow], __th_3);
      } else {
        return acc;
      }
    })() : acc));
    return xaBeX64LeafChkClsLoop(tail(clsList), tail(tags), win64P, lSlow, useBias, a1);
  }
}

/**
 * Classifier-driven in-place register tagging for x86-64 `"leaf-c-abi"` (tags `"gpr"` regs in place; `"fpr"` and
 * `"stack"` entries are untouched).
 */
export function xaBeX64LeafTagCls(clsList: unknown, tags: unknown, win64P: unknown, acc: unknown): unknown {
  if (((clsList === null) || (tags === null))) {
    return acc;
  } else {
    const e = head(clsList);
    const tg = head(tags);
    const regs = (al_truthy(win64P) ? [1n, 2n, 8n, 9n] : [7n, 6n, 2n, 1n, 8n, 9n]);
    const a1 = (
      (!(al_equal(nth(1n, e), "gpr")))
        ? acc
        : (() => {
          const reg = nth(nth(2n, e), regs);
          if ((al_equal(tg, "tagged-61-signed") ||
            al_equal(tg, "tagged-60-unsigned") ||
            al_equal(tg, "tagged-56-ptr"))) {
            return cons([34n, reg, 3n], acc);
          } else if ((al_equal(tg, "raw-u64-mod") || al_equal(tg, "raw-ptr56"))) {
            return acc;
          } else if (al_equal(tg, "raw-bool")) {
            const __th_1 = acc;
            const __th_2 = cons([141n, reg], __th_1);
            const __th_3 = cons([28n, reg, reg], __th_2);
            const __th_4 = cons([140n, "ne", reg], __th_3);
            return cons([141n, reg], __th_4);
          } else if (al_equal(tg, "raw-i32")) {
            return cons([34n, reg, 3n], cons([145n, 32n, reg, reg], acc));
          } else if (al_equal(tg, "raw-u32")) {
            return cons([34n, reg, 3n], cons([56n, reg, reg], acc));
          } else {
            return acc;
          }
        })()
    );
    return xaBeX64LeafTagCls(tail(clsList), tail(tags), win64P, a1);
  }
}

/**
 * Framed-leaf RA target: the volatile set first, then the allowed callee-saved GPRs as allocatable scratch (the leaf
 * template saves exactly the ones the body uses), rbp/rsp pinned; Win64 keeps xmm0..5 only.
 */
export function xaBeX64LeafRaTgtCs(win64P: unknown): unknown {
  if (al_truthy(win64P)) {
    return xaAirRaMkTarget(
      "x86-64",
      null,
      null,
      ["rax", "rcx", "rdx", "r8", "r9", "r10", "rbx", "rsi", "rdi", "r12", "r13", "r14", "r15"],
      ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"],
      null,
      ["rbp", "rsp"],
      ["r11"],
      8n,
      ["rcx", "rdx", "r8", "r9"],
      ["rax", "rdx", "rcx", "r8"]
    );
  } else {
    return xaAirRaMkTarget(
      "x86-64",
      null,
      null,
      ["rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "rbx", "r12", "r13", "r14", "r15"],
      [
        "xmm0",
        "xmm1",
        "xmm2",
        "xmm3",
        "xmm4",
        "xmm5",
        "xmm6",
        "xmm7",
        "xmm8",
        "xmm9",
        "xmm10",
        "xmm11",
        "xmm12",
        "xmm13",
        "xmm14"
      ],
      null,
      ["rbp", "rsp"],
      ["r11", "xmm15"],
      8n,
      ["rdi", "rsi", "rdx", "rcx", "r8", "r9"],
      ["rax", "rdx", "rcx", "r8"]
    );
  }
}

/**
 * Compile lfn under the explicit clone context of c-sym with optional `"leaf-c-abi"` plan: returns `(cons ir homes)`
 * or nil (any compile error or `.rodata` cmod data declines).
 */
export function xaBeX64LeafUCompilePlan(lfn: unknown, flbl: unknown, cSym: unknown, raTgt: unknown, td: unknown, plan: unknown): unknown {
  const fm = mapPut(new Map(), xaAirFnName(lfn), [flbl, ""]);
  const cr = xaBeX64CompileFnRaSvTdNhr(
    xaBeLeafNojtFn(lfn, null),
    fm,
    xaBeLeafCtxDataMap(cSym, plan),
    xaCmodNew(),
    null,
    true,
    raTgt,
    new Map(),
    td,
    null,
    null
  );
  if ((al_truthy(xaAirErrP(cr)) || (!(xaCmodXcmdata(nth(1n, tail(cr))) === null)))) {
    return null;
  } else {
    const meta = nth(2n, tail(cr));
    const homes = ((pairp(meta) && (xaListLen(meta) > 5n)) ? nth(5n, meta) : null);
    return cons(nth(0n, tail(cr)), homes);
  }
}

/** True when some AIR instruction of f has an opcode in ops. */
export function xaBeLeafFnHasOpP(f: unknown, ops: unknown): unknown {
  return xaBeLeafHasOpBlks(xaAirFnBlocks(f), 0n, ops);
}

export function xaBeLeafHasOpBlks(bs: unknown, i: unknown, ops: unknown): unknown {
  if ((i >= xaAirVNblks(bs))) {
    return null;
  } else if (al_truthy(xaBeLeafHasOpInsts(xaAirBlkInsts(xaAirVBlkAt(bs, i)), 0n, ops))) {
    return true;
  } else {
    return xaBeLeafHasOpBlks(bs, al_wrap((i + 1n)), ops);
  }
}

export function xaBeLeafHasOpInsts(xs: unknown, i: unknown, ops: unknown): unknown {
  if ((i >= xaAirVNinsts(xs))) {
    return null;
  } else if (al_truthy(xaBeX64LeafInP(al_str(xaAirInstOp(xaAirVInstAt(xs, i))), ops))) {
    return true;
  } else {
    return xaBeLeafHasOpInsts(xs, al_wrap((i + 1n)), ops);
  }
}

/**
 * Foreign-memory admission for the MIR allowlist (Section 3.3): the clone performs `l.load*`/`l.store*`/`l.memcpy`
 * only through `l.i64.to.ptr` under the `ffi` capability, and some C parameter carries an address-capable
 * representation tag (`tagged-56-ptr`, `raw-ptr56`, `tagged-61-signed`, `tagged-60-unsigned`, `raw-u64-mod`). Otherwise every
 * memory instruction in the clone MIR fails closed.
 */
export function xaBeLeafMemOkP(lfn: unknown, tags: unknown): unknown {
  return (
    al_truthy(xaBeLeafFnHasOpP(lfn, ["l.i64.to.ptr"]))
      ? (
        al_truthy(xaAirCapAllowedP(xaAirCapBit("ffi"), xaAirFnCaps(lfn)))
          ? xaBeLeafAddrTagP(tags)
          : null
      )
      : null
  );
}

export function xaBeLeafAddrTagP(tags: unknown): unknown {
  if ((tags === null)) {
    return null;
  } else if (al_truthy(member(
    head(tags),
    ["tagged-56-ptr", "raw-ptr56", "tagged-61-signed", "tagged-60-unsigned", "raw-u64-mod"]
  ))) {
    return true;
  } else {
    return xaBeLeafAddrTagP(tail(tags));
  }
}

/**
 * Clone the compiled body and run the independent MIR checks: division reaching-definition / reaching-flag proof FIRST
 * (matching each division by its identity tag to the validator's per-division witness record in wits, proving zero
 * `#DE` on every path), then prefix classification for Tier 2 (verified non-trapping divisions are replayable in PRE).
 * Returns `#(body tier cs spill h stk-desc div-ok)` with every division identity tag stripped for encoding, or nil.
 */
export function xaBeX64LeafUCloneCheckedEx(irH: unknown, flbl: unknown, cSym: unknown, fixr: unknown, win64P: unknown, csP: unknown, memP: unknown, spillP: unknown, wits: unknown): unknown {
  const ir = (pairp(irH) ? head(irH) : null);
  const homes = (pairp(irH) ? tail(irH) : null);
  const r = (
    (ir === null)
      ? null
      : xaBeX64LeafCloneUEx(ir, flbl, cSym, fixr, win64P, csP, memP, spillP, homes)
  );
  const divOk = ((!(r === null)) ? xaBeX64LeafDivOkP(al_vec_ref(r, 0n), wits, fixr) : null);
  if ((al_truthy(divOk) &&
    (pairp(homes) ||
      (al_vec_ref(r, 1n) === 1n) ||
      al_truthy(xaBeLeafPrefixOkEx2P(
        xaAirListToVec(al_vec_ref(r, 0n)),
        "x86-64",
        xaBeLeafBailLbl(cSym),
        null,
        -4096n,
        0n,
        null,
        true
      ))))) {
    return [
      xaBeLeafStripDivTags(al_vec_ref(r, 0n), null),
      al_vec_ref(r, 1n),
      al_vec_ref(r, 2n),
      al_vec_ref(r, 3n),
      al_vec_ref(r, 4n),
      homes,
      true
    ];
  } else {
    return null;
  }
}

/**
 * Unified x86-64 leaf of export d (target label flbl) for target td: `#(leaf-clone fast desc tier tags cls-list)`
 * where fast is the complete `xa_lf_fast_<c-sym>` instruction list, or nil to keep the general trampoline.
 * Wave 4A-3 stack-arg signatures compile strictly framed under `"leaf-c-abi"` (volatile target first, then cs).
 * Win64 Tier 2 is opt-in through `--win64-leaf-tier2` (Section 7.7, qualified live on Windows 11 build 22631); without
 * it a Win64 Tier-2 outcome declines. Its `N <= 1024 B` cap (swept live up to 1016 B) is enforced by
 * `xa-be-leaf-desc-ok-p`. A backend decline of a clone with untagging steps is retried without them; a Win64-default
 * Tier-2 refusal is retried only for an R9g-carrying untag script, as a backstop to the AIR-level strictly-better-tier
 * fallback in `xa-be-leaf-ub-finish-pick`.
 */
export function xaBeX64LeafUTry(d: unknown, flbl: unknown, idx: unknown, td: unknown): unknown {
  const r = xaBeX64LeafUTryOpt(d, flbl, idx, td, true);
  if (al_eq(head(r), sym("t2-refused"))) {
    if (al_eq(tail(r), sym("r9g"))) {
      return xaBeX64LeafUTryPlain(head(xaBeX64LeafUTryOpt(d, flbl, idx, td, null)));
    } else {
      return null;
    }
  } else if (((head(r) === null) && al_truthy(tail(r)))) {
    return xaBeX64LeafUTryPlain(head(xaBeX64LeafUTryOpt(d, flbl, idx, td, null)));
  } else {
    return head(r);
  }
}

/** A no-untag attempt's clone, with the Win64 Tier-2 refusal marker mapped to nil. */
export function xaBeX64LeafUTryPlain(c: unknown): unknown {
  if (al_eq(c, sym("t2-refused"))) {
    return null;
  } else {
    return c;
  }
}

/**
 * One driver attempt with the untagging passes enabled only when untag-p: `(clone . retry)`, clone nil on a backend
 * decline or 't2-refused when only the Win64 Tier-2 opt-in refused it, retry from
 * `xa-be-leaf-unbox-air-wits-mod-data-opt`. Declines of an untagged clone are retried without the untagging passes;
 * a Win64 Tier-2 refusal only when untagging also added an R9g bailout (otherwise the clone without it is Tier 2 too).
 */
export function xaBeX64LeafUTryOpt(d: unknown, flbl: unknown, idx: unknown, td: unknown, untagP: unknown): unknown {
  const params = xaFfiExpParams(d);
  const retTy = al_str(xaFfiExpRet(d));
  const cSym = xaFfiExpCSym(d);
  const td0 = ((td === null) ? xaTgtLookup("x86-64-linux") : td);
  const win64P = xaTgtWin64AbiP(td0);
  const hit = ((idx === null) ? null : (idx.get(flbl) ?? null));
  const ok = (
    pairp(hit)
      ? (
        al_truthy(xaBeX64LeafUSigP(params, retTy, win64P))
          ? al_equal(stringDowncase(al_str(xaAirFnName(head(hit)))), stringDowncase(al_str(xaFfiExpAlienFn(d))))
          : null
      )
      : null
  );
  const clsList = (al_truthy(ok) ? xaFfiClassifyArgs(params, td0, 0n) : null);
  const hasStkP = (al_truthy(ok) ? xaBeLeafClsHasStackP(clsList) : null);
  const u = (
    (al_truthy(ok) && ((!al_truthy(hasStkP)) || (xaListLen(params) <= 16n)))
      ? xaBeLeafUnboxAirWitsModDataOpt(
        head(hit),
        (al_truthy(xaBeLeafFnHasCallsP(head(hit))) ? xaBeLeafIdxFnMap(idx) : null),
        params,
        retTy,
        xaBeLeafIdxModData(idx),
        untagP
      )
      : null
  );
  return cons(
    (
      (u === null)
        ? null
        : (() => {
          const lfn = nth(0n, u);
          const tags = nth(1n, u);
          const wits = nth(2n, u);
          const plan = (al_truthy(hasStkP) ? [sym("leaf-c-abi"), clsList, tags, td0] : null);
          const eps = xaBeLeafEntryParams(params, tags);
          const fixr = (
            al_truthy(hasStkP)
              ? xaBeX64LeafFixRegsCls(clsList, tags, win64P, null)
              : xaBeX64LeafFixRegsTags(
                eps,
                (al_truthy(win64P) ? [1n, 2n, 8n, 9n] : [7n, 6n, 2n, 1n, 8n, 9n]),
                0n,
                null
              )
          );
          const memP = xaBeLeafMemOkP(lfn, tags);
          const vtgt = (al_truthy(win64P) ? xaBeX64LeafRaTgtWin64() : xaBeX64LeafRaTgtSysv());
          const r0 = xaBeX64LeafUCloneCheckedEx(xaBeX64LeafUCompilePlan(lfn, flbl, cSym, vtgt, td, plan), flbl, cSym, fixr, win64P, null, memP, null, wits);
          const r1 = (
            (r0 === null)
              ? xaBeX64LeafUCloneCheckedEx(xaBeX64LeafUCompilePlan(lfn, flbl, cSym, xaBeX64LeafRaTgtCs(win64P), td, plan), flbl, cSym, fixr, win64P, true, memP, true, wits)
              : r0
          );
          const r2 = (
            (r1 === null)
              ? xaBeX64LeafUCloneCheckedEx(xaBeX64LeafUCompilePlan(lfn, flbl, cSym, vtgt, td, plan), flbl, cSym, fixr, win64P, null, memP, true, wits)
              : r1
          );
          if ((r2 === null)) {
            return null;
          } else if ((al_truthy(win64P) && (al_vec_ref(r2, 1n) === 2n) && (!al_truthy(xaBeLeafWin64T2P(td0))))) {
            return sym("t2-refused");
          } else {
            return xaBeX64LeafUAssemble(cSym, params, r2, td0, tags, (al_truthy(hasStkP) ? clsList : null));
          }
        })()
    ),
    (pairp(u) ? nth(3n, u) : null)
  );
}

/**
 * Win64 Tier-2 bailout leaves are opt-in (Section 7.7): true when the target descriptor's implementation chain carries
 * `"win64-leaf-tier2"`, which the object CLI adds for `--win64-leaf-tier2` (`xa-tgt-with-win64-leaf-tier2`).
 */
export function xaBeLeafWin64T2P(td: unknown): unknown {
  return (pairp(td) ? xaTgtImplHasP(nth(7n, td), "win64-leaf-tier2") : null);
}

/**
 * Build the descriptor and the `xa_lf_fast_<c-sym>` body from a checked clone result r, verify the caller-stack
 * prefix exception on the final remapped stream (Section 3.5) and the final-stream structural check;
 * returns `#(leaf-clone fast desc tier tags cls-list)` or nil.
 */
export function xaBeX64LeafUAssemble(cSym: unknown, params: unknown, r: unknown, td: unknown, tags: unknown, stkCls: unknown): unknown {
  const win64P = ((!(td === null)) ? xaTgtWin64AbiP(td) : null);
  const abi = (al_truthy(win64P) ? "win64" : "sysv");
  const tier = al_vec_ref(r, 1n);
  const rawP = al_bool((tier === 2n));
  const hasStkP = al_bool((!(stkCls === null)));
  const eps = xaBeLeafEntryParams(params, tags);
  const args = (
    al_truthy(hasStkP)
      ? xaBeX64LeafArgRegsCls(stkCls, win64P, null)
      : xaBeX64LeafArgRegs(params, win64P, 0n, 0n, 0n, null)
  );
  const desc = xaBeX64LeafMkDescEx(abi, al_vec_ref(r, 2n), rawP, args, al_vec_ref(r, 3n), hasStkP);
  const k = xaListLen(al_vec_ref(r, 2n));
  const ns = xaListLen(xaBeLeafDescSaves(desc));
  const delta = al_wrap((al_vec_ref(r, 4n) - al_wrap((8n * al_wrap((k + ns))))));
  const body0 = al_vec_ref(r, 0n);
  const body1 = ((al_vec_ref(r, 3n) > 0n) ? xaBeX64LeafRemapSpills(body0, delta, null) : body0);
  const stkDesc = (
    al_truthy(hasStkP)
      ? xaBeLeafRemapStkDescBodyEx(al_vec_ref(r, 5n), delta, body0, "x86-64", 11n, (al_truthy(rawP) ? xaBeLeafBailLbl(cSym) : null))
      : null
  );
  const flo = al_wrap((0n - al_wrap((al_wrap((8n * k)) + xaBeLeafDescN(desc)))));
  const fhi = al_wrap((0n - al_wrap((8n * al_wrap((k + ns))))));
  const divOk = ((al_len(r) > 6n) ? al_vec_ref(r, 6n) : null);
  const stkOk = (
    (!al_truthy(hasStkP))
      ? true
      : (
        al_truthy(xaBeLeafDescFramedP(desc))
          ? (
            al_truthy(xaBeLeafStkDescMatchesClsP(stkDesc, stkCls, tags))
              ? xaBeLeafPrefixOkEx2P(
                xaAirListToVec(body1),
                "x86-64",
                (al_truthy(rawP) ? xaBeLeafBailLbl(cSym) : null),
                stkDesc,
                flo,
                fhi,
                win64P,
                divOk
              )
              : null
          )
          : null
      )
  );
  const pack = ((!al_truthy(rawP)) ? null : (al_truthy(hasStkP) ? reverse(xaBeX64LeafTagCls(stkCls, tags, win64P, null)) : reverse(xaBeX64LeafTagArgsTd(eps, 0n, 0n, 0n, win64P, null))));
  const fast = xaBeX64LeafFastBody(cSym, body1, desc, tier, pack);
  if ((al_truthy(stkOk) &&
    al_truthy(xaBeLeafDescOkP(desc, tier)) &&
    al_truthy(xaBeX64LeafFinalOkP(fast, desc, tier, cSym)))) {
    return [sym("leaf-clone"), fast, desc, tier, tags, stkCls];
  } else {
    return null;
  }
}

/**
 * Final-stream structural check of `xa_lf_fast_<c-sym>` (Section 3.6): the exact prologue for a framed body, every
 * `ret` and the bailout `jmp xa_lf_slow_<c-sym>` IMMEDIATELY preceded by the exact epilogue (zero instructions in
 * between), the bailout label defined exactly once iff Tier 2 and named only by in-clone branches, no stack probe
 * (op 182), no branch to an undefined label, and nothing but the frame code touching rsp/rbp (the allowlist already
 * excluded both from the clone body).
 */
export function xaBeX64LeafFinalOkP(fast: unknown, d: unknown, tier: unknown, cSym: unknown): unknown {
  const code = xaAirListToVec(fast);
  const lbls = xaBeLeafMirLabels(code, 0n, 0n, new Map());
  const bail = xaBeLeafBailLbl(cSym);
  const slow = xaBeLeafSlowLbl(cSym);
  const pro = (al_truthy(xaBeLeafDescFramedP(d)) ? xaBeX64LeafPrologue(d) : null);
  const epiN = al_wrap((xaListLen(xaBeLeafDescCs(d)) + ((xaBeLeafDescN(d) > 0n) ? 2n : 1n)));
  return (
    al_equal(al_vec_ref(code, 0n), [0n, xaBeLeafFastLbl(cSym)])
      ? (
        al_truthy(xaBeLeafMirCapOkP(fast, 0n))
          ? (
            al_truthy(xaBeLeafPrefixEqP(code, 1n, pro))
              ? (
                al_truthy(((tier === 2n) ? al_bool(lbls.has(bail)) : al_bool((!lbls.has(bail)))))
                  ? xaBeX64LeafFinalScan(code, 0n, lbls, d, epiN, bail, slow)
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
 * Section 6.3 per-export MIR cap (Sol R1 C4): the complete `xa_lf_fast_<c-sym>` body AFTER frame expansion (prologue,
 * Tier-2 raw saves and packing, clone, epilogues, bailout stub) holds at most 2048 MIR instructions, labels excluded
 * (alignment padding counts). Separate from the 2048-byte RA spill bound.
 */
export function xaBeLeafMirMax(): unknown {
  return 2048n;
}

export function xaBeLeafMirCapOkP(fast: unknown, n: unknown): unknown {
  if ((n > xaBeLeafMirMax())) {
    return null;
  } else if ((fast === null)) {
    return true;
  } else if ((pairp(head(fast)) && (al_equal(head(head(fast)), 0n) || al_eq(head(head(fast)), sym("lbl"))))) {
    return xaBeLeafMirCapOkP(tail(fast), n);
  } else {
    return xaBeLeafMirCapOkP(tail(fast), al_wrap((n + 1n)));
  }
}

/** True when the instructions of code from index i begin with the list xs. */
export function xaBeLeafPrefixEqP(code: unknown, i: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((i >= al_len(code))) {
    return null;
  } else if (al_equal(al_vec_ref(code, i), head(xs))) {
    return xaBeLeafPrefixEqP(code, al_wrap((i + 1n)), tail(xs));
  } else {
    return null;
  }
}

/**
 * Walk the fast body: branches resolve to defined labels (or the slow symbol from the stub), no op 182, and each
 * `ret` / `jmp slow` of a framed body sits right after the exact epilogue of length epi-n.
 */
export function xaBeX64LeafFinalScan(code: unknown, i: unknown, lbls: unknown, d: unknown, epiN: unknown, bail: unknown, slow: unknown): unknown {
  if ((i >= al_len(code))) {
    return true;
  } else {
    const ins = al_vec_ref(code, i);
    const op = head(ins);
    const l = xaBeLeafMirBrLbl(ins, "x86-64");
    return (
      (!(al_equal(op, 182n)))
        ? (
          ((l === null) || lbls.has(l) || (al_equal(l, slow) && al_equal(op, 7n)))
            ? (
              al_truthy((
                (al_truthy(xaBeLeafDescFramedP(d)) &&
                  (al_equal(op, 21n) || (al_equal(op, 7n) && al_equal(l, slow))))
                  ? (
                    (i >= epiN)
                      ? (
                        al_truthy(xaBeLeafPrefixEqP(code, al_wrap((i - epiN)), xaBeX64LeafEpilogue(d, ins)))
                          ? xaBeX64LeafEpiIndepP(code, al_wrap((i - 1n)), xaBeX64LeafCodePushes(code, 3n, null), xaBeX64LeafCodeAlloc(code))
                          : null
                      )
                      : null
                  )
                  : al_bool((!(al_equal(op, 7n) && al_equal(l, slow))))
              ))
                ? xaBeX64LeafFinalScan(code, al_wrap((i + 1n)), lbls, d, epiN, bail, slow)
                : null
            )
            : null
        )
        : null
    );
  }
}

/**
 * Assemble the three-symbol x86-64 leaf of export c-sym (Section 3.6): `c-sym` (frameless guard: the RIP-relative
 * `rt_lib_init_state` load first, then each per-tag entry check ending in its own flag-setting op and `jne
 * xa_lf_slow_<c-sym>`, so an argument that fails its entry check leaves after that check alone (the Section 6.3
 * forced-slow no-regression rule), then `init_state ^ 1`, `rt_lib_err_active`, and the `rt_lib_init_errbuf` byte OR-ed
 * into r11 with the final `jne`; the checks use r11/r10/rax/r9 (r9 only on SysV) and never touch an argument register;
 * Tier 1 then packs the arguments), `xa_lf_fast_<c-sym>` (the clone record's fast body), and `xa_lf_slow_<c-sym>` (the
 * general trampoline), contiguous and in that order.
 */
export function xaBeX64LeafEmitTramp3(cSym: unknown, alienFn: unknown, params: unknown, retTy: unknown, onErr: unknown, cl: unknown, td: unknown, tags: unknown): unknown {
  const eps = xaBeLeafEntryParams(params, tags);
  const win64P = ((!(td === null)) ? xaTgtWin64AbiP(td) : null);
  const tcR15P = ((!(td === null)) ? xaTgtTcR15P(td) : null);
  const lSlow = xaBeLeafSlowLbl(cSym);
  const rawP = xaBeLeafDescRawP(al_vec_ref(cl, 2n));
  const stkCls = ((al_len(cl) > 5n) ? al_vec_ref(cl, 5n) : null);
  const slow0 = (
    al_truthy(win64P)
      ? xaBeX64EmitExportCTrampWin64Err(cSym, alienFn, params, retTy, onErr)
      : xaBeX64EmitExportCTrampSysvV2Err(cSym, alienFn, params, retTy, tcR15P, onErr)
  );
  const g0 = (() => {
    const __th_1 = [[0n, cSym], [51n]];
    return cons([16n, 11n, "rt_lib_init_state"], __th_1);
  })();
  const ga = (
    (!(stkCls === null))
      ? xaBeX64LeafChkCls(stkCls, tags, win64P, lSlow, g0)
      : xaAppendFast(xaBeX64LeafGEarly(xaBeX64LeafChkArgsTd(eps, win64P, null), lSlow, null), g0)
  );
  const g1 = (() => {
    const __th_1 = ga;
    const __th_2 = cons([33n, 11n, 1n], __th_1);
    const __th_3 = cons([16n, 0n, "rt_lib_err_active"], __th_2);
    const __th_4 = cons([25n, 11n, 0n], __th_3);
    const __th_5 = cons([16n, 10n, "rt_lib_init_errbuf"], __th_4);
    const __th_6 = cons([31n, 10n, 255n], __th_5);
    const __th_7 = cons([25n, 11n, 10n], __th_6);
    return cons([5n, "ne", lSlow], __th_7);
  })();
  const g2 = (al_truthy(rawP) ? g1 : ((!(stkCls === null)) ? xaBeX64LeafTagCls(stkCls, tags, win64P, g1) : xaBeX64LeafTagArgsTd(eps, 0n, 0n, 0n, win64P, g1)));
  if (al_equal(head(slow0), [0n, cSym])) {
    return xaRevPrepend(
      g2,
      cons([51n], xaAppendFast(al_vec_ref(cl, 1n), cons([51n], cons([0n, lSlow], tail(slow0)))))
    );
  } else {
    throw new Error(("xa-be-x64-leaf-emit-tramp3: general trampoline must start at its C symbol: " + cSym));
  }
}

/**
 * The reversed entry-check stream rcode with every check's final `or r11, rax` / `or r11, r9` (each check's result is
 * zero iff its argument passes, and the op before it sets ZF from that result: `shr`, or the `xor` of the 61-bit
 * round trip) replaced by `jne slow`, in the same reversed order.
 */
export function xaBeX64LeafGEarly(rcode: unknown, slow: unknown, acc: unknown): unknown {
  if ((rcode === null)) {
    return reverse(acc);
  } else if ((al_equal(head(rcode), [25n, 11n, 0n]) || al_equal(head(rcode), [25n, 11n, 9n]))) {
    return xaBeX64LeafGEarly(tail(rcode), slow, cons([5n, "ne", slow], acc));
  } else {
    return xaBeX64LeafGEarly(tail(rcode), slow, cons(head(rcode), acc));
  }
}

/** True when fn names a framed leaf fast body (`xa_lf_fast_*`). */
export function xaObjX64LeafFastP(fn: unknown): unknown {
  return (stringp(fn) ? ((al_len(fn) > 11n) ? stringEqAt(fn, 0n, "xa_lf_fast_") : null) : null);
}

/** True when the reversed unwind op list holds an 8-byte alloc (a `push imm`, op 20, in the prologue). */
export function xaObjX64UnwHasAllocP(ops: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if (al_eq(head(head(ops)), sym("alloc"))) {
    return true;
  } else {
    return xaObjX64UnwHasAllocP(tail(ops));
  }
}

/**
 * Close an rbp frame at its first non-push instruction ins (ending at prolog offset rel): for an `xa_lf_fast_*`
 * leaf whose prologue holds no `push imm` and whose first non-push is `sub rsp, N` (N > 0), the record is exactly
 * `PUSH_NONVOL rbp`, `PUSH_NONVOL <cs_1..k>`, `ALLOC N` with the prolog ending after `sub rsp, N`, a fixed
 * RSP-relative frame (FrameRegister = 0) and NO `SET_FPREG` (rsp never moves between prolog and epilogue); every other
 * frame (and a leaf with N = 0) keeps `xa-obj-x64-unw-fp-close`. Returns `(prolog-end . reversed-ops)`.
 */
export function xaObjX64LeafUnwClose(fn: unknown, ins: unknown, ops: unknown, pro: unknown, rel: unknown, nk: unknown): unknown {
  if ((al_truthy(xaObjX64LeafFastP(fn)) &&
    al_equal(head(ins), 12n) &&
    al_equal(nth(1n, ins), 4n) &&
    numberp(nth(2n, ins)) &&
    (nth(2n, ins) > 0n) &&
    ((nth(2n, ins) & 7n) === 0n) &&
    (!al_truthy(xaObjX64UnwHasAllocP(ops))))) {
    return cons(rel, cons([sym("alloc"), rel, nth(2n, ins)], ops));
  } else {
    return cons(pro, xaObjX64UnwFpClose(fn, ops, pro, nk));
  }
}

/** Pushes `(r ...)` of a framed fast body read back from its code (after `push rbp; mov rbp, rsp`, from index i). */
export function xaBeX64LeafCodePushes(code: unknown, i: unknown, acc: unknown): unknown {
  if (((i < al_len(code)) && al_equal(head(al_vec_ref(code, i)), 18n))) {
    return xaBeX64LeafCodePushes(code, al_wrap((i + 1n)), cons(nth(1n, al_vec_ref(code, i)), acc));
  } else {
    return acc;
  }
}

/** The `sub rsp, N` allocation of a framed fast body read back from its code (0 when absent). */
export function xaBeX64LeafCodeAlloc(code: unknown): unknown {
  return xaBeX64LeafCodeAllocAt(code, al_wrap((3n + xaListLen(xaBeX64LeafCodePushes(code, 3n, null)))));
}

export function xaBeX64LeafCodeAllocAt(code: unknown, i: unknown): unknown {
  const ins = ((i < al_len(code)) ? al_vec_ref(code, i) : null);
  if ((pairp(ins) && al_equal(head(ins), 12n) && al_equal(nth(1n, ins), 4n))) {
    return nth(2n, ins);
  } else {
    return 0n;
  }
}

/**
 * Independent epilogue check ending at index p (the instruction right before `ret` / `jmp slow`): `pop rbp`, then the
 * pops of rpushes (the pushes in reverse push order, last pushed first, as read from the prologue), then
 * `add rsp, alloc` when the prologue allocated.
 */
export function xaBeX64LeafEpiIndepP(code: unknown, p: unknown, rpushes: unknown, alloc: unknown): unknown {
  return (
    (p >= 0n)
      ? (
        al_equal(al_vec_ref(code, p), [19n, 5n])
          ? xaBeX64LeafEpiPopsP(code, al_wrap((p - 1n)), reverse(rpushes), alloc)
          : null
      )
      : null
  );
}

export function xaBeX64LeafEpiPopsP(code: unknown, p: unknown, pushes: unknown, alloc: unknown): unknown {
  if ((pushes === null)) {
    return (
      al_bool((alloc === 0n)) ||
      (al_bool((p >= 0n)) && al_equal(al_vec_ref(code, p), [11n, 4n, alloc]))
    );
  } else if (((p >= 0n) && al_equal(al_vec_ref(code, p), [19n, head(pushes)]))) {
    return xaBeX64LeafEpiPopsP(code, al_wrap((p - 1n)), tail(pushes), alloc);
  } else {
    return null;
  }
}

/** Map boxed `!ffi` zero-copy crypto runtime label `rtn` (with exact arity `n`) to its `no-tc` kernel label, or nil. */
export function xaBeLeafZcRtTarget(rtn: unknown, n: unknown): unknown {
  if (((n === 4n) && al_equal(rtn, "rt_ffi_zc_sha256"))) {
    return "rt_zc_sha256_raw";
  } else if (((n === 6n) && al_equal(rtn, "rt_ffi_zc_hmac_sha256"))) {
    return "rt_zc_hmac_sha256_raw";
  } else if (((n === 12n) && al_equal(rtn, "rt_ffi_zc_aes128_gcm_seal"))) {
    return "rt_zc_aes128_gcm_seal_ctx";
  } else if (((n === 12n) && al_equal(rtn, "rt_ffi_zc_aes128_gcm_open"))) {
    return "rt_zc_aes128_gcm_open_ctx";
  } else if (((n === 12n) && al_equal(rtn, "rt_ffi_zc_aes256_gcm_seal"))) {
    return "rt_zc_aes256_gcm_seal_ctx";
  } else if (((n === 12n) && al_equal(rtn, "rt_ffi_zc_aes256_gcm_open"))) {
    return "rt_zc_aes256_gcm_open_ctx";
  } else if (((n === 12n) && al_equal(rtn, "rt_ffi_zc_chacha20_poly1305_seal"))) {
    return "rt_zc_chacha20_poly1305_seal_ctx";
  } else if (((n === 12n) && al_equal(rtn, "rt_ffi_zc_chacha20_poly1305_open"))) {
    return "rt_zc_chacha20_poly1305_open_ctx";
  } else {
    return null;
  }
}

/** True when `params` is a non-empty list of alternating `(c-ptr, i64)` pairs. */
// local
function xaBeLeafZcParamsOkP(params: unknown): unknown {
  if ((params === null)) {
    return true;
  } else if ((tail(params) === null)) {
    return null;
  } else if ((al_equal(xaBeX64ParamFty(head(params)), "c-ptr") &&
    al_equal(xaBeX64ParamFty(head(tail(params))), "i64"))) {
    return xaBeLeafZcParamsOkP(tail(tail(params)));
  } else {
    return null;
  }
}

/** Build name -> block map for AIR-L function blocks `blks` from index `i` to `nb`. */
// local
function xaBeLeafZcBlkMap(blks: unknown, i: unknown, nb: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return acc;
  } else {
    const b = xaAirVBlkAt(blks, i);
    return xaBeLeafZcBlkMap(blks, al_wrap((i + 1n)), nb, mapPut(acc, al_str(xaAirBlkName(b)), b));
  }
}

/** Extract SSA variable name from AIR operand `o` (resolved through `alias`), or nil. */
// local
function xaBeLeafZcVar(o: unknown, alias: unknown): unknown {
  if ((pairp(o) && al_eq(xaAirVOpTag(o), sym("var")))) {
    const nm = al_str(xaAirVOpArg1(o));
    const hit = (alias.get(nm) ?? null);
    if ((hit === null)) {
      return nm;
    } else {
      return hit;
    }
  } else {
    return null;
  }
}

/** Extract integer immediate from AIR operand `o`, or nil. */
// local
function xaBeLeafZcImmi(o: unknown): unknown {
  if ((pairp(o) && al_eq(xaAirVOpTag(o), sym("imm-i")) && numberp(xaAirVOpArg1(o)))) {
    return xaAirVOpArg1(o);
  } else {
    return null;
  }
}

/** Extract symbol string from an `imm-sym` AIR operand, or nil. */
// local
function xaBeLeafZcSym(o: unknown): unknown {
  if ((pairp(o) && al_eq(xaAirVOpTag(o), sym("imm-sym")))) {
    return al_str(xaAirVOpArg1(o));
  } else {
    return null;
  }
}

/** Extract target block name from a zero-arg `(blk-ref name nil)` terminator operand, or nil. */
// local
function xaBeLeafZcBref(r: unknown): unknown {
  if ((pairp(r) && al_eq(head(r), sym("blk-ref")) && (nth(2n, r) === null))) {
    return al_str(nth(1n, r));
  } else {
    return null;
  }
}

/** Extract single destination variable name of AIR instruction `ins`, or nil. */
// local
function xaBeLeafZcDst1(ins: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  if ((pairp(ds) && (tail(ds) === null))) {
    return al_str(xaAirVParamName(head(ds)));
  } else {
    return null;
  }
}

/** True when `cargs` match entry parameter names `pnames` in exact order through `alias`. */
// local
function xaBeLeafZcArgsOkP(cargs: unknown, pnames: unknown, alias: unknown): unknown {
  if (((cargs === null) && (pnames === null))) {
    return true;
  } else if (((cargs === null) || (pnames === null))) {
    return null;
  } else if (al_equal(xaBeLeafZcVar(head(cargs), alias), head(pnames))) {
    return xaBeLeafZcArgsOkP(tail(cargs), tail(pnames), alias);
  } else {
    return null;
  }
}

/** Consume leading pure alias instructions (`h.refine`/`l.copy`) in `insts` from `i` to `n`; returns `(next-i . alias)`. */
// local
function xaBeLeafZcSkipAlias(insts: unknown, i: unknown, n: unknown, alias: unknown): unknown {
  if ((i >= n)) {
    return cons(i, alias);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const d = xaBeLeafZcDst1(ins);
    const sv = (
      (pairp(args) && (al_equal(op, "h.refine") || al_equal(op, "l.copy")))
        ? xaBeLeafZcVar(head(args), alias)
        : null
    );
    if (((!(d === null)) && (!(sv === null)))) {
      return xaBeLeafZcSkipAlias(insts, al_wrap((i + 1n)), n, mapPut(alias, d, sv));
    } else {
      return cons(i, alias);
    }
  }
}

/** True when `big-b` is the exact BigInt (`tag == 6`) companion block of an `int` guard diamond targeting `ok-nm`. */
// local
function xaBeLeafZcIntBigOkP(bmap: unknown, bigNm: unknown, okNm: unknown, tgNm: unknown): unknown {
  const bb = (bmap.get(bigNm) ?? null);
  if (((bb === null) || (!(xaAirBlkParams(bb) === null)))) {
    return null;
  } else {
    const is = xaAirBlkInsts(bb);
    const tm = xaAirBlkTerm(bb);
    const targs = xaAirTermArgs(tm);
    if ((!((xaAirVNinsts(is) === 1n) &&
      al_equal(al_str(xaAirTermOp(tm)), "br") &&
      (xaListLen(targs) === 3n)))) {
      return null;
    } else {
      const i0 = xaAirVInstAt(is, 0n);
      const d0 = xaBeLeafZcDst1(i0);
      const a0 = xaAirInstArgs(i0);
      const tb = xaBeLeafZcBref(nth(1n, targs));
      const fb = xaBeLeafZcBref(nth(2n, targs));
      const trp = ((fb === null) ? null : (bmap.get(fb) ?? null));
      return (
        al_bool((!(d0 === null))) &&
        (
          al_equal(al_str(xaAirInstOp(i0)), "l.eq") &&
          (
            al_bool((xaListLen(a0) === 2n)) &&
            (
              al_equal(xaBeLeafZcVar(nth(0n, a0), new Map()), tgNm) &&
              (
                al_equal(xaBeLeafZcImmi(nth(1n, a0)), 6n) &&
                (
                  al_equal(xaBeLeafZcVar(nth(0n, targs), new Map()), d0) &&
                  (
                    al_equal(tb, okNm) &&
                    (
                      al_bool((!(trp === null))) &&
                      (
                        al_bool((xaAirBlkParams(trp) === null)) &&
                        (
                          al_bool((xaAirVNinsts(xaAirBlkInsts(trp)) === 0n)) &&
                          al_equal(al_str(xaAirTermOp(xaAirBlkTerm(trp))), "trap")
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
}

/**
 * Check whether block `blk` starting at instruction `i` is a sound `int` (`tag == 0 || tag == 6`) parameter guard
 * diamond on a member of `pset`; returns the next block name `ok-nm` or nil.
 */
// local
function xaBeLeafZcIntGuardNext(bmap: unknown, blk: unknown, i: unknown, n: unknown, pset: unknown, alias: unknown): unknown {
  const is = xaAirBlkInsts(blk);
  const tm = xaAirBlkTerm(blk);
  const targs = xaAirTermArgs(tm);
  if ((!((al_wrap((n - i)) === 3n) &&
    al_equal(al_str(xaAirTermOp(tm)), "br") &&
    (xaListLen(targs) === 3n)))) {
    return null;
  } else {
    const i0 = xaAirVInstAt(is, i);
    const i1 = xaAirVInstAt(is, al_wrap((i + 1n)));
    const i2 = xaAirVInstAt(is, al_wrap((i + 2n)));
    const d0 = xaBeLeafZcDst1(i0);
    const d1 = xaBeLeafZcDst1(i1);
    const d2 = xaBeLeafZcDst1(i2);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    const a2 = xaAirInstArgs(i2);
    const pv = (
      (al_equal(al_str(xaAirInstOp(i0)), "l.val.bits") && (xaListLen(a0) === 1n))
        ? xaBeLeafZcVar(nth(0n, a0), alias)
        : null
    );
    const okNm = xaBeLeafZcBref(nth(1n, targs));
    const bigNm = xaBeLeafZcBref(nth(2n, targs));
    if (((!(pv === null)) &&
      (!((pset.get(pv) ?? null) === null)) &&
      (!(d0 === null)) &&
      (!(d1 === null)) &&
      (!(d2 === null)) &&
      al_equal(al_str(xaAirInstOp(i1)), "l.and") &&
      (xaListLen(a1) === 2n) &&
      al_equal(xaBeLeafZcVar(nth(0n, a1), new Map()), d0) &&
      al_equal(xaBeLeafZcImmi(nth(1n, a1)), 7n) &&
      al_equal(al_str(xaAirInstOp(i2)), "l.eq") &&
      (xaListLen(a2) === 2n) &&
      al_equal(xaBeLeafZcVar(nth(0n, a2), new Map()), d1) &&
      al_equal(xaBeLeafZcImmi(nth(1n, a2)), 0n) &&
      al_equal(xaBeLeafZcVar(nth(0n, targs), new Map()), d2) &&
      (!(okNm === null)) &&
      (!(bigNm === null)) &&
      al_truthy(xaBeLeafZcIntBigOkP(bmap, bigNm, okNm, d1)))) {
      return okNm;
    } else {
      return null;
    }
  }
}

/**
 * Walk `lfn` blocks from `blk` verifying only sound `int` param guards + exact forwarding `call.rt`/`tailcall.rt`
 * to a `rt_ffi_zc_*` kernel; returns `(rt-zc-sym . nparams)` or nil.
 */
// local
function xaBeLeafZcWalk(bmap: unknown, blk: unknown, pnames: unknown, pset: unknown, nparams: unknown, alias: unknown, fuel: unknown): unknown {
  if (((blk === null) || (fuel <= 0n))) {
    return null;
  } else {
    const is = xaAirBlkInsts(blk);
    const n = xaAirVNinsts(is);
    const sk = xaBeLeafZcSkipAlias(is, 0n, n, alias);
    const i = head(sk);
    const al1 = tail(sk);
    const tm = xaAirBlkTerm(blk);
    const top = al_str(xaAirTermOp(tm));
    const targs = xaAirTermArgs(tm);
    if (((i === n) && al_equal(top, "jmp") && (xaListLen(targs) === 1n))) {
      const nx = xaBeLeafZcBref(nth(0n, targs));
      const nb = ((nx === null) ? null : (bmap.get(nx) ?? null));
      if (((!(nb === null)) && (xaAirBlkParams(nb) === null))) {
        return xaBeLeafZcWalk(bmap, nb, pnames, pset, nparams, al1, al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    } else if (((i === n) && al_equal(top, "tailcall.rt") && pairp(targs))) {
      const tgt = xaBeLeafZcRtTarget(xaBeLeafZcSym(head(targs)), nparams);
      if (((!(tgt === null)) && al_truthy(xaBeLeafZcArgsOkP(tail(targs), pnames, al1)))) {
        return cons(tgt, nparams);
      } else {
        return null;
      }
    } else if ((i < n)) {
      const ins = xaAirVInstAt(is, i);
      const iop = al_str(xaAirInstOp(ins));
      if (al_equal(iop, "call.rt")) {
        const ia = xaAirInstArgs(ins);
        const rd = xaBeLeafZcDst1(ins);
        const tgt = (pairp(ia) ? xaBeLeafZcRtTarget(xaBeLeafZcSym(head(ia)), nparams) : null);
        const sk2 = xaBeLeafZcSkipAlias(is, al_wrap((i + 1n)), n, al1);
        if (((!(rd === null)) &&
          (!(tgt === null)) &&
          (head(sk2) === n) &&
          al_equal(top, "ret") &&
          (xaListLen(targs) === 1n) &&
          al_equal(xaBeLeafZcVar(nth(0n, targs), tail(sk2)), rd) &&
          al_truthy(xaBeLeafZcArgsOkP(tail(ia), pnames, al1)))) {
          return cons(tgt, nparams);
        } else {
          return null;
        }
      } else {
        const nx = xaBeLeafZcIntGuardNext(bmap, blk, i, n, pset, al1);
        const nb = ((nx === null) ? null : (bmap.get(nx) ?? null));
        if (((!(nb === null)) && (xaAirBlkParams(nb) === null))) {
          return xaBeLeafZcWalk(bmap, nb, pnames, pset, nparams, al1, al_wrap((fuel - 1n)));
        } else {
          return null;
        }
      }
    } else {
      return null;
    }
  }
}

/** Collect string names of AIR parameter list `ps` into a list and membership map `(pnames . pset)`. */
// local
function xaBeLeafZcPnames(ps: unknown, nacc: unknown, macc: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(nacc), macc);
  } else {
    const nm = al_str(xaAirVParamName(head(ps)));
    return xaBeLeafZcPnames(tail(ps), cons(nm, nacc), mapPut(macc, nm, true));
  }
}

/**
 * Match an `export-c` descriptor `d` whose AIR-L target `flbl` in `idx` is an exact zero-copy crypto forwarder
 * with alternating `(c-ptr, i64)` params returning `i64`; returns `(rt-zc-sym . nparams)` or nil.
 */
export function xaBeLeafZcCryptoMatch(d: unknown, flbl: unknown, idx: unknown): unknown {
  const hit = ((idx === null) ? null : (idx.get(flbl) ?? null));
  const params = xaFfiExpParams(d);
  const nparams = xaListLen(params);
  const retTy = al_str(xaFfiExpRet(d));
  if ((!(pairp(hit) &&
    ((nparams === 4n) || (nparams === 6n) || (nparams === 12n)) &&
    (al_equal(retTy, "i64") || al_equal(retTy, "int")) &&
    al_truthy(xaBeLeafZcParamsOkP(params)) &&
    al_equal(stringDowncase(al_str(xaAirFnName(head(hit)))), stringDowncase(al_str(xaFfiExpAlienFn(d))))))) {
    return null;
  } else {
    const lfn = head(hit);
    const blks = xaAirFnBlocks(lfn);
    const nb = xaAirVNblks(blks);
    const eblk = ((nb > 0n) ? xaAirVBlkAt(blks, 0n) : null);
    const ep = ((eblk === null) ? null : xaAirBlkParams(eblk));
    const pm = xaBeLeafZcPnames(ep, null, new Map());
    if ((!(xaListLen(head(pm)) === nparams))) {
      return null;
    } else {
      return xaBeLeafZcWalk(xaBeLeafZcBlkMap(blks, 0n, nb, new Map()), eblk, head(pm), tail(pm), nparams, new Map(), 64n);
    }
  }
}

/**
 * Build the SysV x86-64 `xa_lf_fast_<c-sym>` MIR body for a zero-copy crypto leaf (`rt-zc-sym`, `nparams` 4/6/12):
 * frameless 1-instruction tail jump for 4/6-arg hashes; canonical 96B framed stack-arg packer for 12-arg AEAD.
 */
// local
function xaBeX64LeafZcFastBody(cSym: unknown, rtZcSym: unknown, nparams: unknown): unknown {
  if ((nparams <= 6n)) {
    return [[0n, xaBeLeafFastLbl(cSym)], [7n, rtZcSym]];
  } else {
    const d = xaBeLeafMkDesc("x86-64", "sysv", true, null, null, 96n, null);
    return cons(
      [0n, xaBeLeafFastLbl(cSym)],
      xaAppendFast(
        xaBeX64LeafPrologue(d),
        xaAppendFast(
          [
            [3n, 5n, -96n, 7n],
            [3n, 5n, -88n, 6n],
            [3n, 5n, -80n, 2n],
            [3n, 5n, -72n, 1n],
            [3n, 5n, -64n, 8n],
            [3n, 5n, -56n, 9n],
            [2n, 0n, 5n, 16n],
            [2n, 10n, 5n, 24n],
            [3n, 5n, -48n, 0n],
            [3n, 5n, -40n, 10n],
            [2n, 0n, 5n, 32n],
            [2n, 10n, 5n, 40n],
            [3n, 5n, -32n, 0n],
            [3n, 5n, -24n, 10n],
            [2n, 0n, 5n, 48n],
            [2n, 10n, 5n, 56n],
            [3n, 5n, -16n, 0n],
            [3n, 5n, -8n, 10n],
            [1n, 7n, 4n],
            [9n, rtZcSym]
          ],
          xaBeX64LeafEpilogue(d, [21n])
        )
      )
    );
  }
}

/**
 * Emit the 3-symbol TC-free x86-64 SysV leaf trampoline (`--lib-tc=gs` and `--lib-tc=r15`) for a zero-copy crypto
 * forwarder export `d`, or nil on Win64 / non-matching exports (preserving general trampoline fallback).
 */
export function xaBeX64LeafZcTrampTry(d: unknown, flbl: unknown, idx: unknown, td: unknown): unknown {
  const td0 = ((td === null) ? xaTgtLookup("x86-64-linux") : td);
  const m = (al_truthy(xaTgtWin64AbiP(td0)) ? null : xaBeLeafZcCryptoMatch(d, flbl, idx));
  if ((m === null)) {
    return null;
  } else {
    const cSym = xaFfiExpCSym(d);
    const params = xaFfiExpParams(d);
    const retTy = al_str(xaFfiExpRet(d));
    const onErr = xaFfiExpOnError(d);
    const tcR15P = xaTgtTcR15P(td0);
    const lSlow = xaBeLeafSlowLbl(cSym);
    const slow0 = xaBeX64EmitExportCTrampSysvV2Err(cSym, flbl, params, retTy, tcR15P, onErr);
    const g1 = (() => {
      const __th_1 = [[0n, cSym], [51n]];
      const __th_2 = cons([16n, 11n, "rt_lib_init_state"], __th_1);
      const __th_3 = cons([33n, 11n, 1n], __th_2);
      const __th_4 = cons([16n, 0n, "rt_lib_err_active"], __th_3);
      const __th_5 = cons([25n, 11n, 0n], __th_4);
      const __th_6 = cons([16n, 10n, "rt_lib_init_errbuf"], __th_5);
      const __th_7 = cons([31n, 10n, 255n], __th_6);
      const __th_8 = cons([25n, 11n, 10n], __th_7);
      return cons([5n, "ne", lSlow], __th_8);
    })();
    const fast = xaBeX64LeafZcFastBody(cSym, head(m), tail(m));
    if (al_equal(head(slow0), [0n, cSym])) {
      return xaRevPrepend(g1, cons([51n], xaAppendFast(fast, cons([51n], cons([0n, lSlow], tail(slow0))))));
    } else {
      throw new Error(("xa-be-x64-leaf-zc-tramp-try: general trampoline must start at its C symbol: " + cSym));
    }
  }
}

