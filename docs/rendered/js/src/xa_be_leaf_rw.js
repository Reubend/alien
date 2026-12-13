// [Alien pure view (js) | 116 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Block record of the replay state: `(name params insts term attrs)` with insts a list. */
function xaBeLeafRbMk(name, params, insts, term, attrs) {
  return [name, params, insts, term, attrs];
}

function xaBeLeafRbName(b) {
  return nth(0n, b);
}

function xaBeLeafRbParams(b) {
  return nth(1n, b);
}

function xaBeLeafRbInsts(b) {
  return nth(2n, b);
}

function xaBeLeafRbTerm(b) {
  return nth(3n, b);
}

function xaBeLeafRbAttrs(b) {
  return nth(3n, tail(b));
}

/** Convert an instruction vector or list to a list. */
function xaBeLeafRwInstsList(insts, i, n, acc) {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaBeLeafRwInstsList(insts, al_wrap((i + 1n)), n, cons(xaAirVInstAt(insts, i), acc));
  }
}

/** Collect the blocks of AIR function blocks into `(order . blkmap)`. */
function xaBeLeafRwBlksOf(blks, b, nb, order, m) {
  if ((b >= nb)) {
    return cons(reverse(order), m);
  } else {
    const blk = xaAirVBlkAt(blks, b);
    const nm = xaAirBlkName(blk);
    const is = xaAirBlkInsts(blk);
    return xaBeLeafRwBlksOf(blks, al_wrap((b + 1n)), nb, cons(nm, order), mapPut(m, nm, xaBeLeafRbMk(nm, xaAirBlkParams(blk), xaBeLeafRwInstsList(is, 0n, xaAirVNinsts(is), null), xaAirBlkTerm(blk), xaAirBlkAttrs(blk))));
  }
}

/** Initial replay state `ref := fn-pre` for C parameters cps (FFI descriptors) and C return type cret. */
function xaBeLeafRwOfFn(fn, cps, cret) {
  const blks = xaAirFnBlocks(fn);
  const ob = xaBeLeafRwBlksOf(blks, 0n, xaAirVNblks(blks), null, new Map());
  return xaBeLeafIvPuts(
    new Map(),
    [
      "name",
      xaAirFnName(fn),
      "params",
      xaAirFnParams(fn),
      "rets",
      xaAirFnRets(fn),
      "eff",
      xaAirFnEffects(fn),
      "caps",
      xaAirFnCaps(fn),
      "attrs",
      xaAirFnAttrs(fn),
      "order",
      head(ob),
      "blk",
      tail(ob),
      "tags",
      xaBeLeafRwInitTags(xaAirFnParams(fn), cps, new Map()),
      "rp",
      new Map(),
      "nz",
      new Map(),
      "log",
      null,
      "an",
      null,
      "dirty",
      true,
      "cps",
      cps,
      "cret",
      cret,
      "round",
      0n,
      "fresh",
      0n
    ]
  );
}

/**
 * Initial representation tag of every parameter from its C type (Section 3.4); `raw-u64-mod`, `raw-bool`, and
 * `raw-f64` are only reached through an R11 transaction, so `u64`/`i64`/`int` start tagged and bool/f64 untagged.
 */
function xaBeLeafRwInitTags(fps, cps, m) {
  if (((fps === null) || (cps === null))) {
    return m;
  } else {
    const fty = xaBeX64ParamFty(head(cps));
    return xaBeLeafRwInitTags(tail(fps), tail(cps), mapPut(m, xaAirVParamName(head(fps)), ((al_equal(fty, "i64") || al_equal(fty, "int")) ? "tagged-61-signed" : (al_equal(fty, "u64") ? "tagged-60-unsigned" : (al_equal(fty, "c-ptr") ? "tagged-56-ptr" : (al_equal(fty, "i32") ? "raw-i32" : (al_equal(fty, "u32") ? "raw-u32" : (al_equal(fty, "bool") ? "val-bool-pending" : (al_equal(fty, "f64") ? "f64-pending" : "unsupported")))))))));
  }
}

/** Rebuild an AIR-L function from replay state ref (blocks numbered by position). */
function xaBeLeafRwToFn(ref) {
  const bl = xaBeLeafRwMkBlks(ref, (ref.get("order") ?? null), 0n, null);
  const bv = xaAirListToVec(bl);
  const f0 = xaAirMkFn(
    (ref.get("name") ?? null),
    (ref.get("params") ?? null),
    (ref.get("rets") ?? null),
    (ref.get("eff") ?? null),
    (ref.get("caps") ?? null),
    bv,
    null,
    null,
    null,
    (ref.get("attrs") ?? null)
  );
  return xaAirOptRebuildFn(f0, bv);
}

function xaBeLeafRwMkBlks(ref, names, i, acc) {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const b = xaBeLeafRwBlk(ref, head(names));
    return xaBeLeafRwMkBlks(ref, tail(names), al_wrap((i + 1n)), cons(
      xaAirMkBlk(
        i,
        xaBeLeafRbName(b),
        xaBeLeafRbParams(b),
        xaAirListToVec(xaBeLeafRbInsts(b)),
        xaBeLeafRbTerm(b),
        xaBeLeafRbAttrs(b)
      ),
      acc
    ));
  }
}

/** Block record of name nm, or nil. */
function xaBeLeafRwBlk(ref, nm) {
  const m = (ref.get("blk") ?? null);
  if (m.has(nm)) {
    return (m.get(nm) ?? null);
  } else {
    return null;
  }
}

/** Replace (or add) block record b. */
function xaBeLeafRwPutBlk(ref, b) {
  return mapPut(ref, "blk", mapPut((ref.get("blk") ?? null), xaBeLeafRbName(b), b));
}

/** Mark ref dirty (its cached analysis must be recomputed before the next interval proof). */
function xaBeLeafRwDirty(ref) {
  return mapPut(mapPut(ref, "dirty", true), "an", null);
}

/** Append a deletion/rewrite record to the accounting log. */
function xaBeLeafRwLog(ref, e) {
  return mapPut(ref, "log", cons(e, (ref.get("log") ?? null)));
}

/** The analysis of the current ref (recomputed when dirty), or 'fail. Seeds come from the current tags. */
function xaBeLeafRwAn(ref) {
  if (((!(al_truthy((ref.get("dirty") ?? null)))) && (!((ref.get("an") ?? null) === null)))) {
    return cons(ref, (ref.get("an") ?? null));
  } else {
    const an = xaBeLeafIvAnalyze(xaBeLeafRwToFn(ref), xaBeLeafRwSeeds(ref, (ref.get("params") ?? null), new Map()));
    return cons(mapPut(mapPut(ref, "an", an), "dirty", null), an);
  }
}

/** Analysis seeds of the function parameters from their current representation tags. */
function xaBeLeafRwSeeds(ref, ps, m) {
  if ((ps === null)) {
    return m;
  } else {
    const pn = xaAirVParamName(head(ps));
    const tg = ((ref.get("tags") ?? null).get(pn) ?? null);
    return xaBeLeafRwSeeds(ref, tail(ps), mapPut(m, pn, xaBeLeafIvSeed(tg)));
  }
}

/** True when operand o is `(var nm)`. */
function xaBeLeafRwVarP(o, nm) {
  return (pairp(o) && (al_eq(head(o), sym("var")) && al_equal(nth(1n, o), nm)));
}

/** SSA name of `(var x)` operand o, else nil. */
function xaBeLeafRwVname(o) {
  if ((pairp(o) && al_eq(head(o), sym("var")) && stringp(nth(1n, o)))) {
    return nth(1n, o);
  } else {
    return null;
  }
}

/** Count reads of nm inside operand list os (block-ref and switch-arm arguments included). */
function xaBeLeafRwCountOps(os, nm, n) {
  if ((os === null)) {
    return n;
  } else if ((!pairp(head(os)))) {
    return xaBeLeafRwCountOps(tail(os), nm, n);
  } else if (al_truthy(xaBeLeafRwVarP(head(os), nm))) {
    return xaBeLeafRwCountOps(tail(os), nm, al_wrap((n + 1n)));
  } else if (al_eq(head(head(os)), sym("blk-ref"))) {
    return xaBeLeafRwCountOps(xaAppendFast(nth(2n, head(os)), tail(os)), nm, n);
  } else if (al_eq(head(head(os)), sym("sw-arm"))) {
    return xaBeLeafRwCountOps(xaAppendFast(tail(tail(head(os))), tail(os)), nm, n);
  } else {
    return xaBeLeafRwCountOps(tail(os), nm, n);
  }
}

/** Number of reads of SSA name nm anywhere in ref (instructions, terminators, edge arguments). */
function xaBeLeafRwNuses(ref, nm) {
  return xaBeLeafRwNusesBlks(ref, (ref.get("order") ?? null), nm, 0n);
}

function xaBeLeafRwNusesBlks(ref, names, nm, n) {
  if ((names === null)) {
    return n;
  } else {
    const b = xaBeLeafRwBlk(ref, head(names));
    return xaBeLeafRwNusesBlks(ref, tail(names), nm, xaBeLeafRwCountOps(xaAirTermArgs(xaBeLeafRbTerm(b)), nm, xaBeLeafRwNusesInsts(xaBeLeafRbInsts(b), nm, n)));
  }
}

function xaBeLeafRwNusesInsts(is, nm, n) {
  if ((is === null)) {
    return n;
  } else {
    return xaBeLeafRwNusesInsts(tail(is), nm, xaBeLeafRwCountOps(xaAirInstArgs(head(is)), nm, n));
  }
}

/** Use sites of nm: list of `(blkname kind inst)` with kind 'inst (inst record) or 'term (terminator). */
function xaBeLeafRwSites(ref, nm) {
  return xaBeLeafRwSitesBlks(ref, (ref.get("order") ?? null), nm, null);
}

function xaBeLeafRwSitesBlks(ref, names, nm, acc) {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const b = xaBeLeafRwBlk(ref, head(names));
    const a1 = xaBeLeafRwSitesInsts(head(names), xaBeLeafRbInsts(b), nm, acc);
    const a2 = (
      (xaBeLeafRwCountOps(xaAirTermArgs(xaBeLeafRbTerm(b)), nm, 0n) > 0n)
        ? cons([head(names), sym("term"), xaBeLeafRbTerm(b)], a1)
        : a1
    );
    return xaBeLeafRwSitesBlks(ref, tail(names), nm, a2);
  }
}

function xaBeLeafRwSitesInsts(bn, is, nm, acc) {
  if ((is === null)) {
    return acc;
  } else if ((xaBeLeafRwCountOps(xaAirInstArgs(head(is)), nm, 0n) > 0n)) {
    return xaBeLeafRwSitesInsts(bn, tail(is), nm, cons([bn, sym("inst"), head(is)], acc));
  } else {
    return xaBeLeafRwSitesInsts(bn, tail(is), nm, acc);
  }
}

/** Defining `(blkname . inst)` of SSA name nm, `(blkname . 'param)` for a block parameter, or nil. */
function xaBeLeafRwDef(ref, nm) {
  return xaBeLeafRwDefBlks(ref, (ref.get("order") ?? null), nm);
}

function xaBeLeafRwDefBlks(ref, names, nm) {
  if ((names === null)) {
    return null;
  } else {
    const b = xaBeLeafRwBlk(ref, head(names));
    const i = xaBeLeafRwDefInsts(xaBeLeafRbInsts(b), nm);
    if ((!(i === null))) {
      return cons(head(names), i);
    } else if (al_truthy(xaBeX64LeafInP(nm, xaBeX64LeafNames(xaBeLeafRbParams(b), null)))) {
      return cons(head(names), sym("param"));
    } else {
      return xaBeLeafRwDefBlks(ref, tail(names), nm);
    }
  }
}

function xaBeLeafRwDefInsts(is, nm) {
  if ((is === null)) {
    return null;
  } else if (al_truthy(xaBeX64LeafInP(nm, xaBeX64LeafNames(xaAirInstDsts(head(is)), null)))) {
    return head(is);
  } else {
    return xaBeLeafRwDefInsts(tail(is), nm);
  }
}

/** Defining instruction of nm or nil. */
function xaBeLeafRwDinst(ref, nm) {
  const d = xaBeLeafRwDef(ref, nm);
  if ((pairp(d) && (!(al_eq(tail(d), sym("param")))))) {
    return tail(d);
  } else {
    return null;
  }
}

/** Opcode string of instruction ins. */
function xaBeLeafRwOp(ins) {
  return al_str(xaAirInstOp(ins));
}

/** First destination name of ins, or nil. */
function xaBeLeafRwD0(ins) {
  const ds = xaAirInstDsts(ins);
  if (pairp(ds)) {
    return xaAirVDstName(head(ds));
  } else {
    return null;
  }
}

/** First destination type string of ins, or "". */
function xaBeLeafRwDty(ins) {
  const ds = xaAirInstDsts(ins);
  if (pairp(ds)) {
    return al_str(xaAirVDstType(head(ds)));
  } else {
    return "";
  }
}

/** Substitute operand o for every read of nm inside operand list os. */
function xaBeLeafRwSubstOps(os, nm, o) {
  return xaBeLeafRwSubstOpsAcc(os, nm, o, null);
}

function xaBeLeafRwSubstOpsAcc(os, nm, o, acc) {
  if ((os === null)) {
    return reverse(acc);
  } else if ((!pairp(head(os)))) {
    return xaBeLeafRwSubstOpsAcc(tail(os), nm, o, cons(head(os), acc));
  } else if (al_truthy(xaBeLeafRwVarP(head(os), nm))) {
    return xaBeLeafRwSubstOpsAcc(tail(os), nm, o, cons(o, acc));
  } else if (al_eq(head(head(os)), sym("blk-ref"))) {
    return xaBeLeafRwSubstOpsAcc(tail(os), nm, o, cons([sym("blk-ref"), nth(1n, head(os)), xaBeLeafRwSubstFlat(nth(2n, head(os)), nm, o, null)], acc));
  } else if (al_eq(head(head(os)), sym("sw-arm"))) {
    return xaBeLeafRwSubstOpsAcc(tail(os), nm, o, cons(
      cons(sym("sw-arm"), cons(nth(1n, head(os)), xaBeLeafRwSubstOps(tail(tail(head(os))), nm, o))),
      acc
    ));
  } else {
    return xaBeLeafRwSubstOpsAcc(tail(os), nm, o, cons(head(os), acc));
  }
}

/** Substitute o for `(var nm)` in a flat operand list (block-reference arguments). */
function xaBeLeafRwSubstFlat(os, nm, o, acc) {
  if ((os === null)) {
    return reverse(acc);
  } else if (al_truthy(xaBeLeafRwVarP(head(os), nm))) {
    return xaBeLeafRwSubstFlat(tail(os), nm, o, cons(o, acc));
  } else {
    return xaBeLeafRwSubstFlat(tail(os), nm, o, cons(head(os), acc));
  }
}

/**
 * Instruction ins with its operands rewritten by `(xa-be-leaf-rw-subst-ops args nm o)` (the identical record when
 * it does not read nm, so instruction identity survives unrelated substitutions).
 */
function xaBeLeafRwSubstInst(ins, nm, o) {
  if ((xaBeLeafRwCountOps(xaAirInstArgs(ins), nm, 0n) === 0n)) {
    return ins;
  } else {
    return xaBeLeafRwSubstInst1(ins, nm, o);
  }
}

function xaBeLeafRwSubstInst1(ins, nm, o) {
  return xaAirMkInst(
    xaAirInstDsts(ins),
    xaAirInstOp(ins),
    xaBeLeafRwSubstOps(xaAirInstArgs(ins), nm, o),
    xaAirInstFacts(ins),
    xaAirInstSrc(ins),
    xaAirInstAttrs(ins)
  );
}

/** Terminator tm with operands rewritten (identical when it does not read nm). */
function xaBeLeafRwSubstTerm(tm, nm, o) {
  if ((xaBeLeafRwCountOps(xaAirTermArgs(tm), nm, 0n) === 0n)) {
    return tm;
  } else {
    return xaBeLeafRwSubstTerm1(tm, nm, o);
  }
}

function xaBeLeafRwSubstTerm1(tm, nm, o) {
  return xaAirMkTerm(
    xaAirTermOp(tm),
    xaBeLeafRwSubstOps(xaAirTermArgs(tm), nm, o),
    xaAirTermSrc(tm),
    xaAirTermAttrs(tm)
  );
}

/** Replace every read of nm in ref by operand o. */
function xaBeLeafRwSubst(ref, nm, o) {
  return xaBeLeafRwSubstBlks(ref, (ref.get("order") ?? null), nm, o);
}

function xaBeLeafRwSubstBlks(ref, names, nm, o) {
  if ((names === null)) {
    return ref;
  } else {
    const b = xaBeLeafRwBlk(ref, head(names));
    return xaBeLeafRwSubstBlks(xaBeLeafRwPutBlk(ref, xaBeLeafRbMk(xaBeLeafRbName(b), xaBeLeafRbParams(b), xaBeLeafRwSubstIs(xaBeLeafRbInsts(b), nm, o, null), xaBeLeafRwSubstTerm(xaBeLeafRbTerm(b), nm, o), xaBeLeafRbAttrs(b))), tail(names), nm, o);
  }
}

function xaBeLeafRwSubstIs(is, nm, o, acc) {
  if ((is === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafRwSubstIs(tail(is), nm, o, cons(xaBeLeafRwSubstInst(head(is), nm, o), acc));
  }
}

/** Delete the instruction defining nm (logged as `(rule blk dst op)`), wherever it is. */
function xaBeLeafRwDelDef(ref, nm, rule) {
  const d = xaBeLeafRwDef(ref, nm);
  if (((d === null) || al_eq(tail(d), sym("param")))) {
    return ref;
  } else {
    const b = xaBeLeafRwBlk(ref, head(d));
    return xaBeLeafRwLog(xaBeLeafRwPutBlk(ref, xaBeLeafRbMk(xaBeLeafRbName(b), xaBeLeafRbParams(b), xaBeLeafRwRmInst(xaBeLeafRbInsts(b), tail(d), null), xaBeLeafRbTerm(b), xaBeLeafRbAttrs(b))), [rule, head(d), nm, xaBeLeafRwOp(tail(d))]);
  }
}

function xaBeLeafRwRmInst(is, ins, acc) {
  if ((is === null)) {
    return reverse(acc);
  } else if (al_eq(head(is), ins)) {
    return xaAppendFast(reverse(acc), tail(is));
  } else {
    return xaBeLeafRwRmInst(tail(is), ins, cons(head(is), acc));
  }
}

/** Replace instruction old (by identity) with new in ref. */
function xaBeLeafRwReplInst(ref, bn, old, new_) {
  const b = xaBeLeafRwBlk(ref, bn);
  return xaBeLeafRwPutBlk(ref, xaBeLeafRbMk(bn, xaBeLeafRbParams(b), xaBeLeafRwReplIs(xaBeLeafRbInsts(b), old, new_, null), xaBeLeafRbTerm(b), xaBeLeafRbAttrs(b)));
}

function xaBeLeafRwReplIs(is, old, new_, acc) {
  if ((is === null)) {
    return reverse(acc);
  } else if (al_eq(head(is), old)) {
    return xaAppendFast(reverse(cons(new_, acc)), tail(is));
  } else {
    return xaBeLeafRwReplIs(tail(is), old, new_, cons(head(is), acc));
  }
}

/** Replace instruction old (by identity) with a list of instructions news in block bn of ref. */
function xaBeLeafRwReplInstMany(ref, bn, old, news) {
  const b = xaBeLeafRwBlk(ref, bn);
  return xaBeLeafRwPutBlk(ref, xaBeLeafRbMk(bn, xaBeLeafRbParams(b), xaBeLeafRwReplIsMany(xaBeLeafRbInsts(b), old, news, null), xaBeLeafRbTerm(b), xaBeLeafRbAttrs(b)));
}

function xaBeLeafRwReplIsMany(is, old, news, acc) {
  if ((is === null)) {
    return reverse(acc);
  } else if (al_eq(head(is), old)) {
    return xaRevPrepend(acc, xaAppendFast(news, tail(is)));
  } else {
    return xaBeLeafRwReplIsMany(tail(is), old, news, cons(head(is), acc));
  }
}

/** Replace the terminator of block bn. */
function xaBeLeafRwSetTerm(ref, bn, tm) {
  const b = xaBeLeafRwBlk(ref, bn);
  return xaBeLeafRwPutBlk(ref, xaBeLeafRbMk(bn, xaBeLeafRbParams(b), xaBeLeafRbInsts(b), tm, xaBeLeafRbAttrs(b)));
}

/** Every reference `(pblk slot args)` to block nm from the terminators of ref, in block order. */
function xaBeLeafRwRefsTo(ref, nm) {
  return xaBeLeafRwRefsToBlks(ref, (ref.get("order") ?? null), nm, null);
}

function xaBeLeafRwRefsToBlks(ref, names, nm, acc) {
  if ((names === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafRwRefsToBlks(ref, tail(names), nm, xaBeLeafRwRefsMatch(head(names), xaBeLeafIvTermRefs(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, head(names)))), nm, acc));
  }
}

function xaBeLeafRwRefsMatch(pb, rs, nm, acc) {
  if ((rs === null)) {
    return acc;
  } else if (al_equal(nth(1n, head(rs)), nm)) {
    return xaBeLeafRwRefsMatch(pb, tail(rs), nm, cons([pb, nth(0n, head(rs)), nth(2n, head(rs))], acc));
  } else {
    return xaBeLeafRwRefsMatch(pb, tail(rs), nm, acc);
  }
}

/** True when block attrs carry `cold`. */
function xaBeLeafRwColdP(b) {
  return xaAirVHasAttrP(xaBeLeafRbAttrs(b), "cold");
}

/** Terminator opcode string of block b. */
function xaBeLeafRwTop(b) {
  return al_str(xaAirTermOp(xaBeLeafRbTerm(b)));
}

/** Fresh SSA/block name derived from base that is unused in ref; returns `(name . ref)`. */
function xaBeLeafRwFresh(ref, base) {
  const k = (ref.get("fresh") ?? null);
  const nm = (base + "__lf" + al_str(k));
  if ((al_truthy(xaBeLeafRwBlk(ref, nm)) ||
    al_truthy(xaBeLeafRwDef(ref, nm)) ||
    (xaBeLeafRwNuses(ref, nm) > 0n))) {
    return xaBeLeafRwFresh(mapPut(ref, "fresh", al_wrap((k + 1n))), base);
  } else {
    return cons(nm, mapPut(ref, "fresh", al_wrap((k + 1n))));
  }
}

/** Retarget slot `slot` of the terminator of block pb to block name tgt (keeping its arguments). */
function xaBeLeafRwRetarget(ref, pb, slot, tgt) {
  const tm = xaBeLeafRbTerm(xaBeLeafRwBlk(ref, pb));
  const op = al_str(xaAirTermOp(tm));
  const ta = xaAirTermArgs(tm);
  return xaBeLeafRwSetTerm(ref, pb, xaAirMkTerm(
    xaAirTermOp(tm),
    (al_equal(op, "jump") ? [xaBeLeafRwRenameBref(head(ta), tgt)] : (al_equal(op, "br") ? [
      head(ta),
      ((slot === 1n) ? xaBeLeafRwRenameBref(nth(1n, ta), tgt) : nth(1n, ta)),
      ((slot === 2n) ? xaBeLeafRwRenameBref(nth(2n, ta), tgt) : nth(2n, ta))
    ] : cons(head(ta), xaBeLeafRwRetargetSw(tail(ta), 3n, slot, tgt)))),
    xaAirTermSrc(tm),
    xaAirTermAttrs(tm)
  ));
}

function xaBeLeafRwRenameBref(r, tgt) {
  return [sym("blk-ref"), tgt, nth(2n, r)];
}

function xaBeLeafRwRetargetSw(os, k, slot, tgt) {
  return xaBeLeafRwRetargetSwAcc(os, k, slot, tgt, null);
}

function xaBeLeafRwRetargetSwAcc(os, k, slot, tgt, acc) {
  if ((os === null)) {
    return reverse(acc);
  } else if ((pairp(head(os)) && al_eq(head(head(os)), sym("blk-ref")))) {
    return xaBeLeafRwRetargetSwAcc(tail(os), al_wrap((k + 1n)), slot, tgt, cons(((k === slot) ? xaBeLeafRwRenameBref(head(os), tgt) : head(os)), acc));
  } else if ((pairp(head(os)) && al_eq(head(head(os)), sym("sw-arm")))) {
    return xaBeLeafRwRetargetSwAcc(tail(os), al_wrap((k + 1n)), slot, tgt, cons(
      (
        (k === slot)
          ? [sym("sw-arm"), nth(1n, head(os)), xaBeLeafRwRenameBref(nth(2n, head(os)), tgt)]
          : head(os)
      ),
      acc
    ));
  } else {
    return xaBeLeafRwRetargetSwAcc(tail(os), k, slot, tgt, cons(head(os), acc));
  }
}

/** Remove every block not reachable from entry in the current ref structurally (logged as `('prune blk)`). */
function xaBeLeafRwPrune(ref) {
  const seen = xaBeLeafRwReach(ref, [head((ref.get("order") ?? null))], new Map());
  const dead = xaBeLeafRwUnseen((ref.get("order") ?? null), seen, null);
  return xaBeLeafRwRmBlks(ref, dead);
}

function xaBeLeafRwReach(ref, wl, seen) {
  if ((wl === null)) {
    return seen;
  } else if (seen.has(head(wl))) {
    return xaBeLeafRwReach(ref, tail(wl), seen);
  } else {
    return xaBeLeafRwReach(ref, xaBeLeafRwRefNames(xaBeLeafIvTermRefs(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, head(wl)))), tail(wl)), mapPut(seen, head(wl), true));
  }
}

function xaBeLeafRwRefNames(rs, acc) {
  if ((rs === null)) {
    return acc;
  } else {
    return xaBeLeafRwRefNames(tail(rs), cons(nth(1n, head(rs)), acc));
  }
}

function xaBeLeafRwUnseen(names, seen, acc) {
  if ((names === null)) {
    return reverse(acc);
  } else if (seen.has(head(names))) {
    return xaBeLeafRwUnseen(tail(names), seen, acc);
  } else {
    return xaBeLeafRwUnseen(tail(names), seen, cons(head(names), acc));
  }
}

function xaBeLeafRwRmBlks(ref, dead) {
  if ((dead === null)) {
    return ref;
  } else {
    return xaBeLeafRwRmBlks(xaBeLeafRwLog(mapPut(mapPut(ref, "order", xaBeLeafRwListRm((ref.get("order") ?? null), head(dead))), "blk", xaBeLeafRwMapRm((ref.get("blk") ?? null), head(dead))), [sym("prune"), head(dead)]), tail(dead));
  }
}

function xaBeLeafRwListRm(xs, x) {
  return xaBeLeafRwListRmAcc(xs, x, null);
}

function xaBeLeafRwListRmAcc(xs, x, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_equal(head(xs), x)) {
    return xaRevPrepend(acc, tail(xs));
  } else {
    return xaBeLeafRwListRmAcc(tail(xs), x, cons(head(xs), acc));
  }
}

function xaBeLeafRwMapRm(m, k) {
  return xaBeLeafRwMapRmKs(m, mapKeys(m), k, new Map());
}

function xaBeLeafRwMapRmKs(m, ks, k, acc) {
  if ((ks === null)) {
    return acc;
  } else if (al_equal(head(ks), k)) {
    return xaBeLeafRwMapRmKs(m, tail(ks), k, acc);
  } else {
    return xaBeLeafRwMapRmKs(m, tail(ks), k, mapPut(acc, head(ks), (m.get(head(ks)) ?? null)));
  }
}

/** Positive whitelist PRE_OPS (Section 3.5); every other opcode is NON_PRE. */
function xaBeLeafRwPreOpP(op) {
  return xaBeX64LeafInP(
    op,
    [
      "h.refine",
      "l.val.bits",
      "l.fix.word",
      "l.add",
      "l.sub",
      "l.mul",
      "l.and",
      "l.or",
      "l.xor",
      "l.not",
      "l.neg",
      "l.shl",
      "l.shr",
      "l.sar",
      "l.rotr32",
      "l.bswap",
      "l.clz",
      "l.ctz",
      "l.umulh",
      "l.mulh",
      "l.add.c",
      "l.sub.c",
      "l.add.ovf",
      "l.sub.ovf",
      "l.mul.ovf",
      "l.eq",
      "l.ne",
      "l.lt",
      "l.le",
      "l.gt",
      "l.ge",
      "l.ult",
      "l.ule",
      "l.ugt",
      "l.uge",
      "l.sext",
      "l.zext",
      "l.trunc",
      "l.select",
      "l.i64.to.ptr"
    ]
  );
}

/**
 * True when instruction ins is in PRE_OPS: `h.const` only for an in-range `imm-i` (signed 61-bit) or `imm-nil`
 * (NEVER `imm-data`, an out-of-range BigInt, or an uncanonicalized `imm-t`).
 */
function xaBeLeafRwPreInstP(ins) {
  const op = xaBeLeafRwOp(ins);
  const a = xaAirInstArgs(ins);
  if (al_equal(op, "h.const")) {
    return (
      pairp(a)
        ? (
          pairp(head(a))
            ? al_or(
              (al_eq(head(head(a)), sym("imm-i")) ? xaBeLeafIvFixP(nth(1n, head(a))) : null),
              () => al_eq(head(head(a)), sym("imm-nil"))
            )
            : null
        )
        : null
    );
  } else {
    return xaBeLeafRwPreOpP(op);
  }
}

/** True when block b contains a NON_PRE instruction. */
function xaBeLeafRwNonpreBlkP(b) {
  return xaBeLeafRwAnyNonpreP(xaBeLeafRbInsts(b));
}

function xaBeLeafRwAnyNonpreP(is) {
  if ((is === null)) {
    return null;
  } else if ((!al_truthy(xaBeLeafRwPreInstP(head(is))))) {
    return true;
  } else {
    return xaBeLeafRwAnyNonpreP(tail(is));
  }
}

/**
 * `touched-effect[b]` for every block: OR over ALL incoming edges of `touched-effect-out[pred]`, the entry block
 * receiving ONE synthetic `false` edge (the C call); real backedges into entry are ordinary edges. Returns a map
 * name -> t for every touched block.
 */
function xaBeLeafRwTouched(ref) {
  return xaBeLeafRwTouchedFix(ref, new Map(), al_wrap((al_wrap((2n * xaListLen((ref.get("order") ?? null)))) + 2n)));
}

function xaBeLeafRwTouchedFix(ref, tm, fuel) {
  const r = xaBeLeafRwTouchedPass(ref, (ref.get("order") ?? null), tm, null);
  if (((!al_truthy(tail(r))) || (fuel <= 0n))) {
    return head(r);
  } else {
    return xaBeLeafRwTouchedFix(ref, head(r), al_wrap((fuel - 1n)));
  }
}

function xaBeLeafRwTouchedPass(ref, names, tm, chg) {
  if ((names === null)) {
    return cons(tm, chg);
  } else {
    const b = xaBeLeafRwBlk(ref, head(names));
    const out = (tm.has(head(names)) ? true : xaBeLeafRwNonpreBlkP(b));
    const tm1 = (al_truthy(out) ? xaBeLeafRwMarkSuccs(xaBeLeafIvTermRefs(xaBeLeafRbTerm(b)), tm) : tm);
    return xaBeLeafRwTouchedPass(ref, tail(names), tm1, (al_truthy(chg) ? chg : al_bool((!(al_len(tm1) === al_len(tm))))));
  }
}

function xaBeLeafRwMarkSuccs(rs, tm) {
  if ((rs === null)) {
    return tm;
  } else {
    return xaBeLeafRwMarkSuccs(tail(rs), mapPut(tm, nth(1n, head(rs)), true));
  }
}

/** True when a `(trap "leaf_bail")` terminator tm is in its canonical form (kind operand only, no extra operands). */
function xaBeLeafRwBailTermP(tm) {
  return (
    al_equal(al_str(xaAirTermOp(tm)), "trap") &&
    (
      al_equal(xaAirVTrapKindNorm(head(xaAirTermArgs(tm))), "leaf_bail") &&
      al_bool((tail(xaAirTermArgs(tm)) === null))
    )
  );
}

/** The canonical bailout terminator. */
function xaBeLeafRwBailTerm() {
  return xaAirMkTerm("trap", [[sym("imm-str"), "leaf_bail"]], null, null);
}

/** Rename every destination and block parameter of block b with suffix sfx, returning the renamed block. */
function xaBeLeafRwRenameBlk(b, sfx) {
  const names = xaAppendFast(
    xaBeX64LeafNames(xaBeLeafRbParams(b), null),
    xaBeLeafRwBlkDsts(xaBeLeafRbInsts(b), null)
  );
  const b1 = xaBeLeafRbMk((xaBeLeafRbName(b) + sfx), xaBeLeafRwRenamePs(xaBeLeafRbParams(b), sfx), xaBeLeafRwRenameIs(xaBeLeafRbInsts(b), sfx), xaBeLeafRbTerm(b), xaBeLeafRbAttrs(b));
  return xaBeLeafRwRenameUses(b1, names, sfx);
}

function xaBeLeafRwBlkDsts(is, acc) {
  if ((is === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafRwBlkDsts(tail(is), xaRevPrepend(xaBeX64LeafNames(xaAirInstDsts(head(is)), null), acc));
  }
}

function xaBeLeafRwRenamePs(ps, sfx) {
  return xaBeLeafRwRenamePsAcc(ps, sfx, null);
}

function xaBeLeafRwRenamePsAcc(ps, sfx, acc) {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafRwRenamePsAcc(tail(ps), sfx, cons(cons((head(head(ps)) + sfx), tail(head(ps))), acc));
  }
}

function xaBeLeafRwRenameIs(is, sfx) {
  return xaBeLeafRwRenameIsAcc(is, sfx, null);
}

function xaBeLeafRwRenameIsAcc(is, sfx, acc) {
  if ((is === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafRwRenameIsAcc(tail(is), sfx, cons(
      xaAirMkInst(
        xaBeLeafRwRenamePs(xaAirInstDsts(head(is)), sfx),
        xaAirInstOp(head(is)),
        xaAirInstArgs(head(is)),
        xaAirInstFacts(head(is)),
        xaAirInstSrc(head(is)),
        xaAirInstAttrs(head(is))
      ),
      acc
    ));
  }
}

function xaBeLeafRwRenameUses(b, names, sfx) {
  if ((names === null)) {
    return b;
  } else {
    const o = [sym("var"), (head(names) + sfx)];
    return xaBeLeafRwRenameUses(xaBeLeafRbMk(xaBeLeafRbName(b), xaBeLeafRbParams(b), xaBeLeafRwSubstIs(xaBeLeafRbInsts(b), head(names), o, null), xaBeLeafRwSubstTerm(xaBeLeafRbTerm(b), head(names), o), xaBeLeafRbAttrs(b)), tail(names), sfx);
  }
}

/** True when no value defined in block b (parameter or destination) is read outside b. */
function xaBeLeafRwLocalDefsP(ref, b) {
  return xaBeLeafRwLocalNamesP(ref, xaBeLeafRbName(b), xaAppendFast(
    xaBeX64LeafNames(xaBeLeafRbParams(b), null),
    xaBeLeafRwBlkDsts(xaBeLeafRbInsts(b), null)
  ));
}

function xaBeLeafRwLocalNamesP(ref, bn, names) {
  if ((names === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwSitesAllInP(xaBeLeafRwSites(ref, head(names)), bn))) {
    return xaBeLeafRwLocalNamesP(ref, bn, tail(names));
  } else {
    return null;
  }
}

function xaBeLeafRwSitesAllInP(ss, bn) {
  if ((ss === null)) {
    return true;
  } else if (al_equal(nth(0n, head(ss)), bn)) {
    return xaBeLeafRwSitesAllInP(tail(ss), bn);
  } else {
    return null;
  }
}

/**
 * (R0) Split a shared `("cold")` block bn with multiple incoming references into one private copy per reference,
 * each repeating the original body exactly (SSA names suffixed `__e<k>`), placed at bn's position.
 */
function xaBeLeafRwR0(ref, bn) {
  const b = xaBeLeafRwBlk(ref, bn);
  const rs = (al_truthy(b) ? xaBeLeafRwRefsTo(ref, bn) : null);
  if (((b === null) ||
    (!al_truthy(xaBeLeafRwColdP(b))) ||
    (xaListLen(rs) < 2n) ||
    al_equal(bn, head((ref.get("order") ?? null))) ||
    (!(al_truthy(xaBeLeafRwLocalDefsP(ref, b)))))) {
    return sym("fail");
  } else {
    return xaBeLeafRwR0Copies(ref, b, rs, 0n, null);
  }
}

function xaBeLeafRwR0Copies(ref, b, rs, k, names) {
  if ((rs === null)) {
    const ord = xaBeLeafRwSplice((ref.get("order") ?? null), xaBeLeafRbName(b), reverse(names));
    return xaBeLeafRwDirty(xaBeLeafRwLog(mapPut(mapPut(ref, "order", ord), "blk", xaBeLeafRwMapRm((ref.get("blk") ?? null), xaBeLeafRbName(b))), [sym("r0"), xaBeLeafRbName(b), reverse(names)]));
  } else {
    const sfx = ("__e" + al_str(k));
    const c = xaBeLeafRwRenameBlk(b, sfx);
    if (al_truthy(xaBeLeafRwBlk(ref, xaBeLeafRbName(c)))) {
      return sym("fail");
    } else {
      return xaBeLeafRwR0Copies(xaBeLeafRwRetarget(xaBeLeafRwPutBlk(ref, c), nth(0n, head(rs)), nth(1n, head(rs)), xaBeLeafRbName(c)), b, tail(rs), al_wrap((k + 1n)), cons(xaBeLeafRbName(c), names));
    }
  }
}

function xaBeLeafRwSplice(order, bn, names) {
  return xaBeLeafRwSpliceAcc(order, bn, names, null);
}

function xaBeLeafRwSpliceAcc(order, bn, names, acc) {
  if ((order === null)) {
    return reverse(acc);
  } else if (al_equal(head(order), bn)) {
    return xaRevPrepend(acc, xaAppendFast(names, tail(order)));
  } else {
    return xaBeLeafRwSpliceAcc(tail(order), bn, names, cons(head(order), acc));
  }
}

/**
 * (R1) Fold the `br` of block bn to a `jump` on a b1 proved constant in the post-fixpoint of the CURRENT ref, then
 * remove every block unreachable after the fold (prove before prune: the decision is computed before any removal).
 */
function xaBeLeafRwR1(ref, bn) {
  const ra = xaBeLeafRwAn(ref);
  const ref1 = head(ra);
  const an = tail(ra);
  const b = xaBeLeafRwBlk(ref1, bn);
  const bi = ((al_eq(an, sym("fail")) || (b === null)) ? null : xaBeLeafIvBidx(an, bn));
  const d = ((al_truthy(bi) && al_equal(xaBeLeafRwTop(b), "br")) ? xaBeLeafIvDecision(an, bi) : null);
  if ((d === null)) {
    return sym("fail");
  } else {
    const ta = xaAirTermArgs(xaBeLeafRbTerm(b));
    const keep = (al_eq(d, sym("true")) ? nth(1n, ta) : nth(2n, ta));
    const tm = xaAirMkTerm("jump", [keep], xaAirTermSrc(xaBeLeafRbTerm(b)), xaAirTermAttrs(xaBeLeafRbTerm(b)));
    return xaBeLeafRwPrune(xaBeLeafRwLog(xaBeLeafRwSetTerm(ref1, bn, tm), [sym("r1"), bn, d]));
  }
}

/**
 * (R2) Invariant I1 sandbox fold at the `br` of block bn: ONLY `(l.tc.load i64 sandbox) == 2 -> false` and
 * `!= 2 -> true` (never `== 0`, `== 3`, or a bare value use), deleting the compare and, when its only use was that
 * compare, the then-dead `l.tc.load`.
 */
function xaBeLeafRwR2(ref, bn) {
  const b = xaBeLeafRwBlk(ref, bn);
  const ta = ((al_truthy(b) && al_equal(xaBeLeafRwTop(b), "br")) ? xaAirTermArgs(xaBeLeafRbTerm(b)) : null);
  const cn = (al_truthy(ta) ? xaBeLeafRwVname(head(ta)) : null);
  const ci = (al_truthy(cn) ? xaBeLeafRwDinst(ref, cn) : null);
  const cop = (al_truthy(ci) ? xaBeLeafRwOp(ci) : "");
  const tn = (al_truthy(ci) ? xaBeLeafRwSbOperand(ref, ci) : null);
  if (((tn === null) ||
    (!(al_equal(cop, "l.eq") || al_equal(cop, "l.ne"))) ||
    (!(xaBeLeafRwNuses(ref, cn) === 1n)))) {
    return sym("fail");
  } else {
    const keep = (al_equal(cop, "l.eq") ? nth(2n, ta) : nth(1n, ta));
    const r1 = xaBeLeafRwSetTerm(ref, bn, xaAirMkTerm("jump", [keep], xaAirTermSrc(xaBeLeafRbTerm(b)), null));
    const r2 = xaBeLeafRwDelDef(r1, cn, sym("r2"));
    const r3 = ((xaBeLeafRwNuses(r2, tn) === 0n) ? xaBeLeafRwDelDef(r2, tn, sym("r2")) : r2);
    return xaBeLeafRwDirty(xaBeLeafRwPrune(xaBeLeafRwLog(r3, [sym("r2"), bn])));
  }
}

/**
 * (R2z) Invariant I1 sandbox fold on a zext'd compare `z = (l.zext i64 (l.eq|l.ne (l.tc.load i64 sandbox) 2))`
 * (emitted by `-O2` loop versioning): `== 2 -> 0`, `!= 2 -> 1`, deleting z, the compare, and the then-dead `l.tc.load`.
 */
function xaBeLeafRwR2z(ref, zn) {
  const zi = xaBeLeafRwDop(ref, zn, "l.zext");
  const zas = (al_truthy(zi) ? xaAirInstArgs(zi) : null);
  const cn = (
    (al_truthy(zi) &&
      al_equal(xaBeLeafRwDty(zi), "i64") &&
      (xaListLen(zas) === 2n) &&
      pairp(head(zas)) &&
      al_eq(head(head(zas)), sym("imm-type")) &&
      al_equal(al_str(nth(1n, head(zas))), "i64"))
      ? xaBeLeafRwVname(nth(1n, zas))
      : null
  );
  const ci = (al_truthy(cn) ? xaBeLeafRwDinst(ref, cn) : null);
  const cop = (al_truthy(ci) ? xaBeLeafRwOp(ci) : "");
  const tn = (al_truthy(ci) ? xaBeLeafRwSbOperand(ref, ci) : null);
  if (((tn === null) ||
    (!(al_equal(cop, "l.eq") || al_equal(cop, "l.ne"))) ||
    (!(xaBeLeafRwNuses(ref, cn) === 1n)))) {
    return sym("fail");
  } else {
    const imm = [sym("imm-i"), (al_equal(cop, "l.eq") ? 0n : 1n)];
    const r1 = xaBeLeafRwDelDef(xaBeLeafRwSubst(ref, zn, imm), zn, sym("r2"));
    const r2 = xaBeLeafRwDelDef(r1, cn, sym("r2"));
    const r3 = ((xaBeLeafRwNuses(r2, tn) === 0n) ? xaBeLeafRwDelDef(r2, tn, sym("r2")) : r2);
    return xaBeLeafRwDirty(xaBeLeafRwLog(r3, [sym("r2z"), zn]));
  }
}

/** Name of the `(l.tc.load (type i64) (sym sandbox))` operand of compare ci against the immediate 2, else nil. */
function xaBeLeafRwSbOperand(ref, ci) {
  const as = xaAirInstArgs(ci);
  const a = (pairp(as) ? head(as) : null);
  const b = ((pairp(as) && pairp(tail(as))) ? nth(1n, as) : null);
  const vn = ((al_truthy(xaBeLeafRwVname(a)) && al_equal(b, [sym("imm-i"), 2n])) ? xaBeLeafRwVname(a) : ((al_truthy(xaBeLeafRwVname(b)) && al_equal(a, [sym("imm-i"), 2n])) ? xaBeLeafRwVname(b) : null));
  const ti = (al_truthy(vn) ? xaBeLeafRwDinst(ref, vn) : null);
  if ((al_truthy(ti) && al_equal(xaBeLeafRwOp(ti), "l.tc.load") && al_truthy(xaBeLeafRwSbLoadP(ti)))) {
    return vn;
  } else {
    return null;
  }
}

function xaBeLeafRwSbLoadP(ti) {
  const as = xaAirInstArgs(ti);
  return (
    al_equal(xaBeLeafRwDty(ti), "i64") &&
    (
      al_bool((xaListLen(as) === 2n)) &&
      (
        pairp(head(as)) &&
        (
          al_eq(head(head(as)), sym("imm-type")) &&
          (
            al_equal(al_str(nth(1n, head(as))), "i64") &&
            (
              pairp(nth(1n, as)) &&
              (al_eq(head(nth(1n, as)), sym("imm-sym")) && al_equal(al_str(nth(1n, nth(1n, as))), "sandbox"))
            )
          )
        )
      )
    )
  );
}

/**
 * Positive purity whitelist (Sol R1 A2): the ONLY opcodes R10 and the transaction sweeps may delete once dead, and the
 * only ones the Section 3.4 (b) effect trace omits. An opcode is pure only when it is listed here AND the AIR operation
 * table (`xa-air-op-info`) gives it a zero effect mask, so an opcode whose AIR semantics allocate, read, write, trap,
 * divide or synchronize (`l.xadd`, `l.cas`, `l.alloc.fill`, `l.sys`, `l.fence`, ...) and every unknown or future opcode
 * is effectful. FP ops (status flags), `l.cvt.*` and `l.bitcast` stay effectful by design although their mask is 0.
 */
function xaBeLeafRwPureOpP(op) {
  return (
    al_truthy(xaBeX64LeafInP(
      op,
      [
        "h.const",
        "h.refine",
        "l.val.bits",
        "l.fix.word",
        "l.tag",
        "l.add",
        "l.sub",
        "l.mul",
        "l.and",
        "l.or",
        "l.xor",
        "l.not",
        "l.neg",
        "l.shl",
        "l.shr",
        "l.sar",
        "l.rotr32",
        "l.bswap",
        "l.clz",
        "l.ctz",
        "l.popcnt",
        "l.umulh",
        "l.mulh",
        "l.add.c",
        "l.sub.c",
        "l.add.ovf",
        "l.sub.ovf",
        "l.mul.ovf",
        "l.eq",
        "l.ne",
        "l.lt",
        "l.le",
        "l.gt",
        "l.ge",
        "l.ult",
        "l.ule",
        "l.ugt",
        "l.uge",
        "l.sext",
        "l.zext",
        "l.trunc",
        "l.select",
        "l.i64.to.ptr"
      ]
    ))
      ? (() => {
        const oi = xaAirOpInfo(op);
        return (pairp(oi) && al_equal(nth(4n, oi), 0n));
      })()
      : null
  );
}

/**
 * Conservative effect classifier of the independent replay effect accounting (Section 3.4 (b)): every opcode outside
 * the purity whitelist is traced (allocation, memory, TC, calls, divisions, FP, atomics, syscalls, unknown ops).
 */
function xaBeLeafRwEffectOpP(op) {
  return al_bool((!al_truthy(xaBeLeafRwPureOpP(op))));
}

/** True when ins is a pure instruction R10 may delete once dead (never an effect-traced op or a trap). */
function xaBeLeafRwPureP(ins) {
  return xaBeLeafRwPureOpP(xaBeLeafRwOp(ins));
}

/** (R10) Delete the pure instruction defining nm when none of its destinations has a remaining use. */
function xaBeLeafRwR10(ref, nm) {
  const ins = xaBeLeafRwDinst(ref, nm);
  if (((ins === null) ||
    (!al_truthy(xaBeLeafRwPureP(ins))) ||
    (!(al_truthy(xaBeLeafRwAllDeadP(ref, xaBeX64LeafNames(xaAirInstDsts(ins), null))))))) {
    return sym("fail");
  } else {
    return xaBeLeafRwDirty(xaBeLeafRwDelDef(ref, nm, sym("r10")));
  }
}

function xaBeLeafRwAllDeadP(ref, ns) {
  if ((ns === null)) {
    return true;
  } else if ((xaBeLeafRwNuses(ref, head(ns)) === 0n)) {
    return xaBeLeafRwAllDeadP(ref, tail(ns));
  } else {
    return null;
  }
}

/**
 * (R10) Prune the unused parameter at index j of non-entry block bn together with the matching argument of EVERY
 * incoming CFG reference (every jump, both br targets, every switch target).
 */
function xaBeLeafRwR10p(ref, bn, j) {
  const b = xaBeLeafRwBlk(ref, bn);
  const ps = (al_truthy(b) ? xaBeLeafRbParams(b) : null);
  const pn = ((al_truthy(ps) && (j < xaListLen(ps))) ? xaAirVParamName(nth(j, ps)) : null);
  if (((pn === null) ||
    al_equal(bn, head((ref.get("order") ?? null))) ||
    (!(xaBeLeafRwNuses(ref, pn) === 0n)))) {
    return sym("fail");
  } else {
    return xaBeLeafRwDirty(xaBeLeafRwLog(xaBeLeafRwDropArgRefs(xaBeLeafRwPutBlk(ref, xaBeLeafRbMk(bn, xaBeLeafRwDropNth(ps, j), xaBeLeafRbInsts(b), xaBeLeafRbTerm(b), xaBeLeafRbAttrs(b))), (ref.get("order") ?? null), bn, j), [sym("r10p"), bn, pn]));
  }
}

function xaBeLeafRwDropNth(xs, j) {
  return xaBeLeafRwDropNthAcc(xs, j, null);
}

function xaBeLeafRwDropNthAcc(xs, j, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((j === 0n)) {
    return xaRevPrepend(acc, tail(xs));
  } else {
    return xaBeLeafRwDropNthAcc(tail(xs), al_wrap((j - 1n)), cons(head(xs), acc));
  }
}

function xaBeLeafRwDropArgRefs(ref, names, bn, j) {
  if ((names === null)) {
    return ref;
  } else {
    const tm = xaBeLeafRbTerm(xaBeLeafRwBlk(ref, head(names)));
    return xaBeLeafRwDropArgRefs(xaBeLeafRwSetTerm(ref, head(names), xaAirMkTerm(
      xaAirTermOp(tm),
      xaBeLeafRwDropArgOps(xaAirTermArgs(tm), bn, j),
      xaAirTermSrc(tm),
      xaAirTermAttrs(tm)
    )), tail(names), bn, j);
  }
}

function xaBeLeafRwDropArgOps(os, bn, j) {
  return xaBeLeafRwDropArgAcc(os, bn, j, null);
}

function xaBeLeafRwDropArgAcc(os, bn, j, acc) {
  if ((os === null)) {
    return reverse(acc);
  } else if ((pairp(head(os)) && al_eq(head(head(os)), sym("blk-ref")) && al_equal(nth(1n, head(os)), bn))) {
    return xaBeLeafRwDropArgAcc(tail(os), bn, j, cons([sym("blk-ref"), bn, xaBeLeafRwDropNth(nth(2n, head(os)), j)], acc));
  } else if ((pairp(head(os)) &&
    al_eq(head(head(os)), sym("sw-arm")) &&
    pairp(nth(2n, head(os))) &&
    al_equal(nth(1n, nth(2n, head(os))), bn))) {
    return xaBeLeafRwDropArgAcc(tail(os), bn, j, cons(
      [
        sym("sw-arm"),
        nth(1n, head(os)),
        [sym("blk-ref"), bn, xaBeLeafRwDropNth(nth(2n, nth(2n, head(os))), j)]
      ],
      acc
    ));
  } else {
    return xaBeLeafRwDropArgAcc(tail(os), bn, j, cons(head(os), acc));
  }
}

/**
 * R8 footprint (Theorem 2 dead cold-boxing, Sol R1 A3, Sol R2-M1; Sections 3.4-3.5), checked over the WHOLE block:
 * only PRE_OPS instructions and dead boxing (a fresh `l.alloc`, an `l.store` whose DESTINATION operand is such a box and
 * whose type, offset and value operands name no box, an `l.tag` of a box) precede the single slow `call.rt`, which MUST
 * be the block's LAST instruction, immediately before its `ret` / `jump` / `br` / `trap` terminator: no instruction,
 * not even a pure one, follows the call. A block without a call must end in `trap`. Every box and tagged box stays
 * private: read only by instructions of the block (its stores as their destination, its tag, the terminal call), never
 * by a terminator or another block. Returns t or nil.
 */
function xaBeLeafRwR8BodyOkP(ref, b) {
  const r = xaBeLeafRwR8Scan(xaBeLeafRbInsts(b), null, null, null);
  return (
    (!(al_eq(r, sym("fail"))))
      ? (
        al_truthy((
          al_truthy(nth(0n, r))
            ? xaBeX64LeafInP(xaBeLeafRwTop(b), ["ret", "jump", "br", "trap"])
            : al_equal(xaBeLeafRwTop(b), "trap")
        ))
          ? xaBeLeafRwR8PrivateP(ref, xaBeLeafRbName(b), xaAppendFast(nth(1n, r), nth(2n, r)))
          : null
      )
      : null
  );
}

/** Scan state `(call-p boxes tags)` after instructions is, or 'fail (a second call, or any instruction after the call). */
function xaBeLeafRwR8Scan(is, callP, boxes, tags) {
  if ((is === null)) {
    return [callP, boxes, tags];
  } else {
    const i = head(is);
    const op = xaBeLeafRwOp(i);
    const as = xaAirInstArgs(i);
    const bt = xaAppendFast(boxes, tags);
    if (al_truthy(callP)) {
      return sym("fail");
    } else if (al_equal(op, "call.rt")) {
      return xaBeLeafRwR8Scan(tail(is), true, boxes, tags);
    } else if (al_truthy(xaBeLeafRwPreInstP(i))) {
      if (al_truthy(xaBeLeafRwNamesAnyP(as, bt))) {
        return sym("fail");
      } else {
        return xaBeLeafRwR8Scan(tail(is), null, boxes, tags);
      }
    } else if ((al_equal(op, "l.alloc") &&
      (!(al_truthy(xaBeLeafRwNamesAnyP(as, bt)))) &&
      al_truthy(xaBeLeafRwD0(i)))) {
      return xaBeLeafRwR8Scan(tail(is), null, cons(xaBeLeafRwD0(i), boxes), tags);
    } else if ((al_equal(op, "l.store") &&
      (xaListLen(as) === 4n) &&
      al_truthy(xaBeLeafRwVname(nth(1n, as))) &&
      al_truthy(member(xaBeLeafRwVname(nth(1n, as)), boxes)) &&
      (!(al_truthy(xaBeLeafRwNamesAnyP([nth(0n, as), nth(2n, as), nth(3n, as)], bt)))))) {
      return xaBeLeafRwR8Scan(tail(is), null, boxes, tags);
    } else if ((al_equal(op, "l.tag") &&
      (xaListLen(as) === 2n) &&
      al_truthy(xaBeLeafRwVname(head(as))) &&
      al_truthy(member(xaBeLeafRwVname(head(as)), boxes)) &&
      (!(al_truthy(xaBeLeafRwNamesAnyP(tail(as), bt)))) &&
      al_truthy(xaBeLeafRwD0(i)))) {
      return xaBeLeafRwR8Scan(tail(is), null, boxes, cons(xaBeLeafRwD0(i), tags));
    } else {
      return sym("fail");
    }
  }
}

/** True when some operand of os reads a name of ns. */
function xaBeLeafRwNamesAnyP(os, ns) {
  if ((ns === null)) {
    return null;
  } else if ((xaBeLeafRwCountOps(os, head(ns), 0n) > 0n)) {
    return true;
  } else {
    return xaBeLeafRwNamesAnyP(os, tail(ns));
  }
}

/** True when every read of every name of ns is an instruction of block bn (no terminator, no other block). */
function xaBeLeafRwR8PrivateP(ref, bn, ns) {
  if ((ns === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwR8SitesInP(xaBeLeafRwSites(ref, head(ns)), bn))) {
    return xaBeLeafRwR8PrivateP(ref, bn, tail(ns));
  } else {
    return null;
  }
}

function xaBeLeafRwR8SitesInP(ss, bn) {
  if ((ss === null)) {
    return true;
  } else if ((al_equal(nth(0n, head(ss)), bn) && al_eq(nth(1n, head(ss)), sym("inst")))) {
    return xaBeLeafRwR8SitesInP(tail(ss), bn);
  } else {
    return null;
  }
}

/**
 * (R8) Rewrite the reachable `("cold")` or trap block bn with `touched-effect[bn] == false` (strictly inside PRE)
 * from its entry to the single terminator `(trap "leaf_bail")`, dropping dead boxing; the bailout re-runs the whole
 * call on `xa_lf_slow_<c-sym>` from unchanged inputs (Theorem 2).
 */
function xaBeLeafRwR8(ref, bn) {
  const b = xaBeLeafRwBlk(ref, bn);
  const tch = xaBeLeafRwTouched(ref);
  if (((b === null) ||
    tch.has(bn) ||
    al_truthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b))) ||
    (!(al_truthy(xaBeLeafRwColdP(b)) || al_equal(xaBeLeafRwTop(b), "trap"))) ||
    (!(al_truthy(xaBeLeafRwR8BodyOkP(ref, b)))))) {
    return sym("fail");
  } else {
    return xaBeLeafRwDirty(xaBeLeafRwPrune(xaBeLeafRwLog(xaBeLeafRwPutBlk(ref, xaBeLeafRbMk(bn, xaBeLeafRbParams(b), null, xaBeLeafRwBailTerm(), xaBeLeafRbAttrs(b))), [sym("r8"), bn])));
  }
}

