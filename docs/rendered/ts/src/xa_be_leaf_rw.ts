// [Alien pure view (ts) | 160 fns, 0 structs | 0 effectful]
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

/** Block record of the replay state: `(name params insts term attrs)` with insts a list. */
export function xaBeLeafRbMk(name: unknown, params: unknown, insts: unknown, term: unknown, attrs: unknown): unknown {
  return [name, params, insts, term, attrs];
}

export function xaBeLeafRbName(b: unknown): unknown {
  return nth(0n, b);
}

export function xaBeLeafRbParams(b: unknown): unknown {
  return nth(1n, b);
}

export function xaBeLeafRbInsts(b: unknown): unknown {
  return nth(2n, b);
}

export function xaBeLeafRbTerm(b: unknown): unknown {
  return nth(3n, b);
}

export function xaBeLeafRbAttrs(b: unknown): unknown {
  return nth(3n, tail(b));
}

/** Convert an instruction vector or list to a list. */
export function xaBeLeafRwInstsList(insts: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaBeLeafRwInstsList(insts, al_wrap((i + 1n)), n, cons(xaAirVInstAt(insts, i), acc));
  }
}

/** Collect the blocks of AIR function blocks into `(order . blkmap)`. */
export function xaBeLeafRwBlksOf(blks: unknown, b: unknown, nb: unknown, order: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return cons(reverse(order), m);
  } else {
    const blk = xaAirVBlkAt(blks, b);
    const nm = xaAirBlkName(blk);
    const is = xaAirBlkInsts(blk);
    return xaBeLeafRwBlksOf(blks, al_wrap((b + 1n)), nb, cons(nm, order), mapPut(m, nm, xaBeLeafRbMk(nm, xaAirBlkParams(blk), xaBeLeafRwInstsList(is, 0n, xaAirVNinsts(is), null), xaAirBlkTerm(blk), xaAirBlkAttrs(blk))));
  }
}

/**
 * Initial replay state `ref := fn-pre` for C parameters cps (FFI descriptors), C return type cret, and optional
 * immutable module BigInt map `bigs` (`sym -> exact-int` outside 61-bit fixnum range). Maintains exact incremental
 * indexes (`defm`, `uc`, `useb`, `pc`, `preds`) across all block mutations so def/use/pred lookups stay O(1).
 */
export function xaBeLeafRwOfFnEx(fn: unknown, cps: unknown, cret: unknown, bigs: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const ob = xaBeLeafRwBlksOf(blks, 0n, xaAirVNblks(blks), null, new Map());
  const r0 = xaBeLeafIvPuts(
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
      "bigs",
      (mapp(bigs) ? bigs : new Map()),
      "defm",
      new Map(),
      "uc",
      new Map(),
      "useb",
      new Map(),
      "pc",
      new Map(),
      "preds",
      new Map(),
      "tch",
      null,
      "tch-stale",
      null,
      "log",
      null,
      "an",
      null,
      "r6-an",
      null,
      "r6-tch",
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
  return xaBeLeafRwIdxInit(r0, head(ob));
}

/** Populate incremental def/use/pred indexes across initial block list ns in O(N). */
export function xaBeLeafRwIdxInit(ref: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return ref;
  } else {
    return xaBeLeafRwIdxInit(xaBeLeafRwIdxBlkDelta(ref, xaBeLeafRwBlk(ref, head(ns)), 1n), tail(ns));
  }
}

/** Incremental index helpers: update `uc`/`useb` for one var use, operand lists, instructions, `defm`, and `pc`/`preds`. */
export function xaBeLeafRwIdxUop(st: unknown, bn: unknown, nm: unknown, d: unknown): unknown {
  const uc = head(st);
  const ub = tail(st);
  const c = al_wrap(((uc.has(nm) ? (uc.get(nm) ?? null) : 0n) + d));
  const uc1 = ((c > 0n) ? mapPut(uc, nm, c) : mapDel(uc, nm));
  const bm = (ub.has(nm) ? (ub.get(nm) ?? null) : new Map());
  const bc = al_wrap(((bm.has(bn) ? (bm.get(bn) ?? null) : 0n) + d));
  const bm1 = ((bc > 0n) ? mapPut(bm, bn, bc) : mapDel(bm, bn));
  const ub1 = ((al_len(bm1) > 0n) ? mapPut(ub, nm, bm1) : mapDel(ub, nm));
  return cons(uc1, ub1);
}

export function xaBeLeafRwIdxOps(st: unknown, bn: unknown, os: unknown, d: unknown): unknown {
  if ((os === null)) {
    return st;
  } else if ((!pairp(head(os)))) {
    return xaBeLeafRwIdxOps(st, bn, tail(os), d);
  } else if ((al_eq(head(head(os)), sym("var")) && stringp(nth(1n, head(os))))) {
    return xaBeLeafRwIdxOps(xaBeLeafRwIdxUop(st, bn, nth(1n, head(os)), d), bn, tail(os), d);
  } else if (al_eq(head(head(os)), sym("blk-ref"))) {
    return xaBeLeafRwIdxOps(st, bn, xaAppendFast(nth(2n, head(os)), tail(os)), d);
  } else if (al_eq(head(head(os)), sym("sw-arm"))) {
    return xaBeLeafRwIdxOps(st, bn, xaAppendFast(tail(tail(head(os))), tail(os)), d);
  } else {
    return xaBeLeafRwIdxOps(st, bn, tail(os), d);
  }
}

export function xaBeLeafRwIdxInstsU(st: unknown, bn: unknown, is: unknown, d: unknown): unknown {
  if ((is === null)) {
    return st;
  } else {
    return xaBeLeafRwIdxInstsU(xaBeLeafRwIdxOps(st, bn, xaAirInstArgs(head(is)), d), bn, tail(is), d);
  }
}

export function xaBeLeafRwIdxDefsPs(dm: unknown, bn: unknown, ps: unknown, addP: unknown): unknown {
  if ((ps === null)) {
    return dm;
  } else {
    const nm = head(head(ps));
    return xaBeLeafRwIdxDefsPs((al_truthy(addP) ? mapPut(dm, nm, cons(bn, sym("param"))) : mapDel(dm, nm)), bn, tail(ps), addP);
  }
}

export function xaBeLeafRwIdxDefsDs(dm: unknown, bn: unknown, ins: unknown, ds: unknown, addP: unknown): unknown {
  if ((ds === null)) {
    return dm;
  } else {
    const nm = xaAirVDstName(head(ds));
    return xaBeLeafRwIdxDefsDs((al_truthy(addP) ? mapPut(dm, nm, cons(bn, ins)) : mapDel(dm, nm)), bn, ins, tail(ds), addP);
  }
}

export function xaBeLeafRwIdxDefsIs(dm: unknown, bn: unknown, is: unknown, addP: unknown): unknown {
  if ((is === null)) {
    return dm;
  } else {
    return xaBeLeafRwIdxDefsIs(xaBeLeafRwIdxDefsDs(dm, bn, head(is), xaAirInstDsts(head(is)), addP), bn, tail(is), addP);
  }
}

export function xaBeLeafRwIdxEdges(st: unknown, bn: unknown, rs: unknown, d: unknown): unknown {
  if ((rs === null)) {
    return st;
  } else {
    const pc = head(st);
    const pr = tail(st);
    const tgt = nth(1n, head(rs));
    const c = al_wrap(((pc.has(tgt) ? (pc.get(tgt) ?? null) : 0n) + d));
    const pc1 = ((c > 0n) ? mapPut(pc, tgt, c) : mapDel(pc, tgt));
    const pm = (pr.has(tgt) ? (pr.get(tgt) ?? null) : new Map());
    const ec = al_wrap(((pm.has(bn) ? (pm.get(bn) ?? null) : 0n) + d));
    const pm1 = ((ec > 0n) ? mapPut(pm, bn, ec) : mapDel(pm, bn));
    const pr1 = ((al_len(pm1) > 0n) ? mapPut(pr, tgt, pm1) : mapDel(pr, tgt));
    return xaBeLeafRwIdxEdges(cons(pc1, pr1), bn, tail(rs), d);
  }
}

export function xaBeLeafRwIdxBlkDelta(ref: unknown, b: unknown, d: unknown): unknown {
  const bn = xaBeLeafRbName(b);
  const addP = al_bool((d > 0n));
  const dm1 = xaBeLeafRwIdxDefsIs(xaBeLeafRwIdxDefsPs((ref.get("defm") ?? null), bn, xaBeLeafRbParams(b), addP), bn, xaBeLeafRbInsts(b), addP);
  const u0 = cons((ref.get("uc") ?? null), (ref.get("useb") ?? null));
  const u1 = xaBeLeafRwIdxOps(xaBeLeafRwIdxInstsU(u0, bn, xaBeLeafRbInsts(b), d), bn, xaAirTermArgs(xaBeLeafRbTerm(b)), d);
  const e1 = xaBeLeafRwIdxEdges(cons((ref.get("pc") ?? null), (ref.get("preds") ?? null)), bn, xaBeLeafIvTermRefs(xaBeLeafRbTerm(b)), d);
  return xaBeLeafIvPuts(
    ref,
    ["defm", dm1, "uc", head(u1), "useb", tail(u1), "pc", head(e1), "preds", tail(e1)]
  );
}

/** Legacy 3-arg wrapper without module BigInt map. */
export function xaBeLeafRwOfFn(fn: unknown, cps: unknown, cret: unknown): unknown {
  return xaBeLeafRwOfFnEx(fn, cps, cret, null);
}

/**
 * Initial representation tag of every parameter from its C type (Section 3.4); `raw-u64-mod`, `raw-bool`, and
 * `raw-f64` are only reached through an R11 transaction, so `u64`/`i64`/`int` start tagged and bool/f64 untagged.
 */
export function xaBeLeafRwInitTags(fps: unknown, cps: unknown, m: unknown): unknown {
  if (((fps === null) || (cps === null))) {
    return m;
  } else {
    const fty = xaBeX64ParamFty(head(cps));
    return xaBeLeafRwInitTags(tail(fps), tail(cps), mapPut(m, xaAirVParamName(head(fps)), ((al_equal(fty, "i64") || al_equal(fty, "int")) ? "tagged-61-signed" : (al_equal(fty, "u64") ? "tagged-60-unsigned" : (al_equal(fty, "c-ptr") ? "tagged-56-ptr" : (al_equal(fty, "i32") ? "raw-i32" : (al_equal(fty, "u32") ? "raw-u32" : (al_equal(fty, "bool") ? "val-bool-pending" : (al_equal(fty, "f64") ? "f64-pending" : "unsupported")))))))));
  }
}

/** Rebuild an AIR-L function from replay state ref (blocks numbered by position). */
export function xaBeLeafRwToFn(ref: unknown): unknown {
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

export function xaBeLeafRwMkBlks(ref: unknown, names: unknown, i: unknown, acc: unknown): unknown {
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
export function xaBeLeafRwBlk(ref: unknown, nm: unknown): unknown {
  const m = (ref.get("blk") ?? null);
  if (m.has(nm)) {
    return (m.get(nm) ?? null);
  } else {
    return null;
  }
}

/** Replace (or add) block record b, incrementally updating `defm`/`uc`/`useb`/`pc`/`preds` on changed parts only. */
export function xaBeLeafRwPutBlk(ref: unknown, b: unknown): unknown {
  const bn = xaBeLeafRbName(b);
  const old = xaBeLeafRwBlk(ref, bn);
  if ((old === null)) {
    return mapPut(xaBeLeafRwIdxBlkDelta(ref, b, 1n), "blk", mapPut((ref.get("blk") ?? null), bn, b));
  } else {
    const pChg = al_bool((!(al_eq(xaBeLeafRbParams(old), xaBeLeafRbParams(b)))));
    const iChg = al_bool((!(al_eq(xaBeLeafRbInsts(old), xaBeLeafRbInsts(b)))));
    const tChg = al_bool((!(al_eq(xaBeLeafRbTerm(old), xaBeLeafRbTerm(b)))));
    const dm0 = (ref.get("defm") ?? null);
    const dm1 = (al_truthy(pChg) ? xaBeLeafRwIdxDefsPs(dm0, bn, xaBeLeafRbParams(old), null) : dm0);
    const dm2 = (al_truthy(iChg) ? xaBeLeafRwIdxDefsIs(dm1, bn, xaBeLeafRbInsts(old), null) : dm1);
    const dm3 = (al_truthy(pChg) ? xaBeLeafRwIdxDefsPs(dm2, bn, xaBeLeafRbParams(b), true) : dm2);
    const dm4 = (al_truthy(iChg) ? xaBeLeafRwIdxDefsIs(dm3, bn, xaBeLeafRbInsts(b), true) : dm3);
    const u0 = cons((ref.get("uc") ?? null), (ref.get("useb") ?? null));
    const u1 = (
      al_truthy(iChg)
        ? xaBeLeafRwIdxInstsU(xaBeLeafRwIdxInstsU(u0, bn, xaBeLeafRbInsts(old), -1n), bn, xaBeLeafRbInsts(b), 1n)
        : u0
    );
    const u2 = (
      al_truthy(tChg)
        ? xaBeLeafRwIdxOps(xaBeLeafRwIdxOps(u1, bn, xaAirTermArgs(xaBeLeafRbTerm(old)), -1n), bn, xaAirTermArgs(xaBeLeafRbTerm(b)), 1n)
        : u1
    );
    const e0 = cons((ref.get("pc") ?? null), (ref.get("preds") ?? null));
    const e1 = (
      al_truthy(tChg)
        ? xaBeLeafRwIdxEdges(xaBeLeafRwIdxEdges(e0, bn, xaBeLeafIvTermRefs(xaBeLeafRbTerm(old)), -1n), bn, xaBeLeafIvTermRefs(xaBeLeafRbTerm(b)), 1n)
        : e0
    );
    return xaBeLeafIvPuts(
      ref,
      [
        "blk",
        mapPut((ref.get("blk") ?? null), bn, b),
        "defm",
        dm4,
        "uc",
        head(u2),
        "useb",
        tail(u2),
        "pc",
        head(e1),
        "preds",
        tail(e1)
      ]
    );
  }
}

/** Remove block record named bn and subtract its defs/uses/edges from incremental indexes. */
export function xaBeLeafRwDelBlk(ref: unknown, bn: unknown): unknown {
  const old = xaBeLeafRwBlk(ref, bn);
  if ((old === null)) {
    return ref;
  } else {
    return mapPut(xaBeLeafRwIdxBlkDelta(ref, old, -1n), "blk", mapDel((ref.get("blk") ?? null), bn));
  }
}

/** Mark ref dirty (its cached analysis and `touched` map must be recomputed before the next interval/PRE proof). */
export function xaBeLeafRwDirty(ref: unknown): unknown {
  return xaBeLeafIvPuts(
    ref,
    ["dirty", true, "an", null, "r6-an", null, "r6-tch", null, "tch", null, "tch-stale", null]
  );
}

/** Append a deletion/rewrite record to the accounting log. */
export function xaBeLeafRwLog(ref: unknown, e: unknown): unknown {
  return mapPut(ref, "log", cons(e, (ref.get("log") ?? null)));
}

/** The analysis of the current ref (recomputed when dirty), or 'fail. Seeds come from the current tags. */
export function xaBeLeafRwAn(ref: unknown): unknown {
  if (((!(al_truthy((ref.get("dirty") ?? null)))) && (!((ref.get("an") ?? null) === null)))) {
    return cons(ref, (ref.get("an") ?? null));
  } else {
    const an = xaBeLeafIvAnalyze(xaBeLeafRwToFn(ref), xaBeLeafRwSeeds(ref, (ref.get("params") ?? null), new Map()));
    return cons(mapPut(mapPut(ref, "an", an), "dirty", null), an);
  }
}

/** Analysis seeds of the function parameters from their current representation tags. */
export function xaBeLeafRwSeeds(ref: unknown, ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const pn = xaAirVParamName(head(ps));
    const tg = ((ref.get("tags") ?? null).get(pn) ?? null);
    return xaBeLeafRwSeeds(ref, tail(ps), mapPut(m, pn, xaBeLeafIvSeed(tg)));
  }
}

/** True when operand o is `(var nm)`. */
export function xaBeLeafRwVarP(o: unknown, nm: unknown): unknown {
  return (pairp(o) && (al_eq(head(o), sym("var")) && al_equal(nth(1n, o), nm)));
}

/** SSA name of `(var x)` operand o, else nil. */
export function xaBeLeafRwVname(o: unknown): unknown {
  if ((pairp(o) && al_eq(head(o), sym("var")) && stringp(nth(1n, o)))) {
    return nth(1n, o);
  } else {
    return null;
  }
}

/** Count reads of nm inside operand list os (block-ref and switch-arm arguments included). */
export function xaBeLeafRwCountOps(os: unknown, nm: unknown, n: unknown): unknown {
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

/** Number of reads of SSA name nm anywhere in ref (O(1) via incremental `uc` index). */
export function xaBeLeafRwNuses(ref: unknown, nm: unknown): unknown {
  const uc = (ref.get("uc") ?? null);
  if (uc.has(nm)) {
    return (uc.get(nm) ?? null);
  } else {
    return 0n;
  }
}

/** Use sites of nm: list of `(blkname kind inst)` with kind 'inst or 'term, scanning only blocks in `useb[nm]`. */
export function xaBeLeafRwSites(ref: unknown, nm: unknown): unknown {
  const ub = (ref.get("useb") ?? null);
  const bm = (ub.has(nm) ? (ub.get(nm) ?? null) : null);
  if ((bm === null)) {
    return null;
  } else {
    return xaBeLeafRwSitesBlks(ref, mapKeys(bm), nm, null);
  }
}

export function xaBeLeafRwSitesBlks(ref: unknown, names: unknown, nm: unknown, acc: unknown): unknown {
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

export function xaBeLeafRwSitesInsts(bn: unknown, is: unknown, nm: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return acc;
  } else if ((xaBeLeafRwCountOps(xaAirInstArgs(head(is)), nm, 0n) > 0n)) {
    return xaBeLeafRwSitesInsts(bn, tail(is), nm, cons([bn, sym("inst"), head(is)], acc));
  } else {
    return xaBeLeafRwSitesInsts(bn, tail(is), nm, acc);
  }
}

/** Defining `(blkname . inst)` of SSA name nm, `(blkname . 'param)` for a block parameter, or nil (O(1) via `defm`). */
export function xaBeLeafRwDef(ref: unknown, nm: unknown): unknown {
  const dm = (ref.get("defm") ?? null);
  if ((al_truthy(nm) && dm.has(nm))) {
    return (dm.get(nm) ?? null);
  } else {
    return null;
  }
}

/** Defining instruction of nm or nil. */
export function xaBeLeafRwDinst(ref: unknown, nm: unknown): unknown {
  const d = xaBeLeafRwDef(ref, nm);
  if ((pairp(d) && (!(al_eq(tail(d), sym("param")))))) {
    return tail(d);
  } else {
    return null;
  }
}

/** Opcode string of instruction ins. */
export function xaBeLeafRwOp(ins: unknown): unknown {
  return al_str(xaAirInstOp(ins));
}

/** First destination name of ins, or nil. */
export function xaBeLeafRwD0(ins: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  if (pairp(ds)) {
    return xaAirVDstName(head(ds));
  } else {
    return null;
  }
}

/** First destination type string of ins, or "". */
export function xaBeLeafRwDty(ins: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  if (pairp(ds)) {
    return al_str(xaAirVDstType(head(ds)));
  } else {
    return "";
  }
}

/** Substitute operand o for every read of nm inside operand list os. */
export function xaBeLeafRwSubstOps(os: unknown, nm: unknown, o: unknown): unknown {
  return xaBeLeafRwSubstOpsAcc(os, nm, o, null);
}

export function xaBeLeafRwSubstOpsAcc(os: unknown, nm: unknown, o: unknown, acc: unknown): unknown {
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
export function xaBeLeafRwSubstFlat(os: unknown, nm: unknown, o: unknown, acc: unknown): unknown {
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
export function xaBeLeafRwSubstInst(ins: unknown, nm: unknown, o: unknown): unknown {
  if ((xaBeLeafRwCountOps(xaAirInstArgs(ins), nm, 0n) === 0n)) {
    return ins;
  } else {
    return xaBeLeafRwSubstInst1(ins, nm, o);
  }
}

export function xaBeLeafRwSubstInst1(ins: unknown, nm: unknown, o: unknown): unknown {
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
export function xaBeLeafRwSubstTerm(tm: unknown, nm: unknown, o: unknown): unknown {
  if ((xaBeLeafRwCountOps(xaAirTermArgs(tm), nm, 0n) === 0n)) {
    return tm;
  } else {
    return xaBeLeafRwSubstTerm1(tm, nm, o);
  }
}

export function xaBeLeafRwSubstTerm1(tm: unknown, nm: unknown, o: unknown): unknown {
  return xaAirMkTerm(
    xaAirTermOp(tm),
    xaBeLeafRwSubstOps(xaAirTermArgs(tm), nm, o),
    xaAirTermSrc(tm),
    xaAirTermAttrs(tm)
  );
}

/** Replace every read of nm in ref by operand o, visiting only blocks in `useb[nm]`. */
export function xaBeLeafRwSubst(ref: unknown, nm: unknown, o: unknown): unknown {
  const ub = (ref.get("useb") ?? null);
  const bm = (ub.has(nm) ? (ub.get(nm) ?? null) : null);
  if ((bm === null)) {
    return ref;
  } else {
    return xaBeLeafRwSubstBlks(ref, mapKeys(bm), nm, o);
  }
}

export function xaBeLeafRwSubstBlks(ref: unknown, names: unknown, nm: unknown, o: unknown): unknown {
  if ((names === null)) {
    return ref;
  } else {
    const b = xaBeLeafRwBlk(ref, head(names));
    return xaBeLeafRwSubstBlks(xaBeLeafRwPutBlk(ref, xaBeLeafRbMk(xaBeLeafRbName(b), xaBeLeafRbParams(b), xaBeLeafRwSubstIs(xaBeLeafRbInsts(b), nm, o, null), xaBeLeafRwSubstTerm(xaBeLeafRbTerm(b), nm, o), xaBeLeafRbAttrs(b))), tail(names), nm, o);
  }
}

export function xaBeLeafRwSubstIs(is: unknown, nm: unknown, o: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafRwSubstIs(tail(is), nm, o, cons(xaBeLeafRwSubstInst(head(is), nm, o), acc));
  }
}

/**
 * Delete the instruction defining nm (logged as `(rule blk dst op)`): O(1) index lookup/delta on `defm`/`uc`/`useb`,
 * plus O(I) instruction-list prefix scan and rebuild via `xa-be-leaf-rw-rm-inst` (up to O(I^2) for I dead defs in one block).
 */
export function xaBeLeafRwDelDef(ref: unknown, nm: unknown, rule: unknown): unknown {
  const d = xaBeLeafRwDef(ref, nm);
  if (((d === null) || al_eq(tail(d), sym("param")))) {
    return ref;
  } else {
    const bn = head(d);
    const ins = tail(d);
    const b = xaBeLeafRwBlk(ref, bn);
    const nb = xaBeLeafRbMk(bn, xaBeLeafRbParams(b), xaBeLeafRwRmInst(xaBeLeafRbInsts(b), ins, null), xaBeLeafRbTerm(b), xaBeLeafRbAttrs(b));
    const dm1 = xaBeLeafRwIdxDefsDs((ref.get("defm") ?? null), bn, ins, xaAirInstDsts(ins), null);
    const u1 = xaBeLeafRwIdxOps(cons((ref.get("uc") ?? null), (ref.get("useb") ?? null)), bn, xaAirInstArgs(ins), -1n);
    return xaBeLeafRwLog(xaBeLeafIvPuts(
      ref,
      ["blk", mapPut((ref.get("blk") ?? null), bn, nb), "defm", dm1, "uc", head(u1), "useb", tail(u1)]
    ), [rule, bn, nm, xaBeLeafRwOp(ins)]);
  }
}

export function xaBeLeafRwRmInst(is: unknown, ins: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return reverse(acc);
  } else if (al_eq(head(is), ins)) {
    return xaAppendFast(reverse(acc), tail(is));
  } else {
    return xaBeLeafRwRmInst(tail(is), ins, cons(head(is), acc));
  }
}

/** Replace instruction old (by identity) with new in ref, applying the index delta only when old was found in block bn. */
export function xaBeLeafRwReplInst(ref: unknown, bn: unknown, old: unknown, new_: unknown): unknown {
  const b = xaBeLeafRwBlk(ref, bn);
  const nis = (al_truthy(b) ? xaBeLeafRwReplIs(xaBeLeafRbInsts(b), old, new_, null) : null);
  if ((nis === null)) {
    return ref;
  } else {
    const nb = xaBeLeafRbMk(bn, xaBeLeafRbParams(b), nis, xaBeLeafRbTerm(b), xaBeLeafRbAttrs(b));
    const dm1 = xaBeLeafRwIdxDefsDs(xaBeLeafRwIdxDefsDs((ref.get("defm") ?? null), bn, old, xaAirInstDsts(old), null), bn, new_, xaAirInstDsts(new_), true);
    const u1 = xaBeLeafRwIdxOps(xaBeLeafRwIdxOps(cons((ref.get("uc") ?? null), (ref.get("useb") ?? null)), bn, xaAirInstArgs(old), -1n), bn, xaAirInstArgs(new_), 1n);
    return xaBeLeafIvPuts(
      ref,
      ["blk", mapPut((ref.get("blk") ?? null), bn, nb), "defm", dm1, "uc", head(u1), "useb", tail(u1)]
    );
  }
}

export function xaBeLeafRwReplIs(is: unknown, old: unknown, new_: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return null;
  } else if (al_eq(head(is), old)) {
    return xaAppendFast(reverse(cons(new_, acc)), tail(is));
  } else {
    return xaBeLeafRwReplIs(tail(is), old, new_, cons(head(is), acc));
  }
}

/** Replace instruction old (by identity) with a list of instructions news in block bn of ref. */
export function xaBeLeafRwReplInstMany(ref: unknown, bn: unknown, old: unknown, news: unknown): unknown {
  const b = xaBeLeafRwBlk(ref, bn);
  const nb = xaBeLeafRbMk(bn, xaBeLeafRbParams(b), xaBeLeafRwReplIsMany(xaBeLeafRbInsts(b), old, news, null), xaBeLeafRbTerm(b), xaBeLeafRbAttrs(b));
  const dm1 = xaBeLeafRwIdxDefsIs(xaBeLeafRwIdxDefsDs((ref.get("defm") ?? null), bn, old, xaAirInstDsts(old), null), bn, news, true);
  const u1 = xaBeLeafRwIdxInstsU(xaBeLeafRwIdxOps(cons((ref.get("uc") ?? null), (ref.get("useb") ?? null)), bn, xaAirInstArgs(old), -1n), bn, news, 1n);
  return xaBeLeafIvPuts(
    ref,
    ["blk", mapPut((ref.get("blk") ?? null), bn, nb), "defm", dm1, "uc", head(u1), "useb", tail(u1)]
  );
}

export function xaBeLeafRwReplIsMany(is: unknown, old: unknown, news: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return reverse(acc);
  } else if (al_eq(head(is), old)) {
    return xaRevPrepend(acc, xaAppendFast(news, tail(is)));
  } else {
    return xaBeLeafRwReplIsMany(tail(is), old, news, cons(head(is), acc));
  }
}

/** Replace the terminator of block bn. */
export function xaBeLeafRwSetTerm(ref: unknown, bn: unknown, tm: unknown): unknown {
  const b = xaBeLeafRwBlk(ref, bn);
  return xaBeLeafRwPutBlk(ref, xaBeLeafRbMk(bn, xaBeLeafRbParams(b), xaBeLeafRbInsts(b), tm, xaBeLeafRbAttrs(b)));
}

/**
 * Every reference `(pblk slot args)` to block nm from terminators of ref, in block order: avoids an `order` scan when
 * nm has 0 or 1 distinct predecessor via `preds[nm]` (scanned predecessor terminators and returned edges still cost
 * work), and scans `order` (O(V)) when nm has >= 2 distinct predecessor blocks to preserve block order.
 */
export function xaBeLeafRwRefsTo(ref: unknown, nm: unknown): unknown {
  const pr = (ref.get("preds") ?? null);
  const pm = (pr.has(nm) ? (pr.get(nm) ?? null) : null);
  if ((pm === null)) {
    return null;
  } else if ((al_len(pm) === 1n)) {
    return xaBeLeafRwRefsToBlks(ref, mapKeys(pm), nm, null);
  } else {
    return xaBeLeafRwRefsToIn(ref, (ref.get("order") ?? null), pm, nm, null);
  }
}

export function xaBeLeafRwRefsToBlks(ref: unknown, names: unknown, nm: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafRwRefsToBlks(ref, tail(names), nm, xaBeLeafRwRefsMatch(head(names), xaBeLeafIvTermRefs(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, head(names)))), nm, acc));
  }
}

export function xaBeLeafRwRefsToIn(ref: unknown, names: unknown, pm: unknown, nm: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else if (pm.has(head(names))) {
    return xaBeLeafRwRefsToIn(ref, tail(names), pm, nm, xaBeLeafRwRefsMatch(head(names), xaBeLeafIvTermRefs(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, head(names)))), nm, acc));
  } else {
    return xaBeLeafRwRefsToIn(ref, tail(names), pm, nm, acc);
  }
}

export function xaBeLeafRwRefsMatch(pb: unknown, rs: unknown, nm: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else if (al_equal(nth(1n, head(rs)), nm)) {
    return xaBeLeafRwRefsMatch(pb, tail(rs), nm, cons([pb, nth(0n, head(rs)), nth(2n, head(rs))], acc));
  } else {
    return xaBeLeafRwRefsMatch(pb, tail(rs), nm, acc);
  }
}

/** True when block attrs carry `cold`. */
export function xaBeLeafRwColdP(b: unknown): unknown {
  return xaAirVHasAttrP(xaBeLeafRbAttrs(b), "cold");
}

/** Terminator opcode string of block b. */
export function xaBeLeafRwTop(b: unknown): unknown {
  return al_str(xaAirTermOp(xaBeLeafRbTerm(b)));
}

/** Fresh SSA/block name derived from base that is unused in ref; returns `(name . ref)`. */
export function xaBeLeafRwFresh(ref: unknown, base: unknown): unknown {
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
export function xaBeLeafRwRetarget(ref: unknown, pb: unknown, slot: unknown, tgt: unknown): unknown {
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

export function xaBeLeafRwRenameBref(r: unknown, tgt: unknown): unknown {
  return [sym("blk-ref"), tgt, nth(2n, r)];
}

export function xaBeLeafRwRetargetSw(os: unknown, k: unknown, slot: unknown, tgt: unknown): unknown {
  return xaBeLeafRwRetargetSwAcc(os, k, slot, tgt, null);
}

export function xaBeLeafRwRetargetSwAcc(os: unknown, k: unknown, slot: unknown, tgt: unknown, acc: unknown): unknown {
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
export function xaBeLeafRwPrune(ref: unknown): unknown {
  const seen = xaBeLeafRwReach(ref, [head((ref.get("order") ?? null))], new Map());
  const dead = xaBeLeafRwUnseen((ref.get("order") ?? null), seen, null);
  return xaBeLeafRwRmBlks(ref, dead);
}

export function xaBeLeafRwReach(ref: unknown, wl: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return seen;
  } else if (seen.has(head(wl))) {
    return xaBeLeafRwReach(ref, tail(wl), seen);
  } else {
    return xaBeLeafRwReach(ref, xaBeLeafRwRefNames(xaBeLeafIvTermRefs(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, head(wl)))), tail(wl)), mapPut(seen, head(wl), true));
  }
}

export function xaBeLeafRwRefNames(rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    return xaBeLeafRwRefNames(tail(rs), cons(nth(1n, head(rs)), acc));
  }
}

export function xaBeLeafRwUnseen(names: unknown, seen: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else if (seen.has(head(names))) {
    return xaBeLeafRwUnseen(tail(names), seen, acc);
  } else {
    return xaBeLeafRwUnseen(tail(names), seen, cons(head(names), acc));
  }
}

export function xaBeLeafRwRmBlks(ref: unknown, dead: unknown): unknown {
  if ((dead === null)) {
    return ref;
  } else {
    const dm = xaBeLeafRwSetAdd(new Map(), dead);
    return xaBeLeafRwRmBlksLog(mapPut(xaBeLeafRwDelBlks(ref, dead), "order", xaBeLeafRwOrderKeep((ref.get("order") ?? null), dm, null)), dead);
  }
}

export function xaBeLeafRwDelBlks(ref: unknown, dead: unknown): unknown {
  if ((dead === null)) {
    return ref;
  } else {
    return xaBeLeafRwDelBlks(xaBeLeafRwDelBlk(ref, head(dead)), tail(dead));
  }
}

export function xaBeLeafRwOrderKeep(ord: unknown, dm: unknown, acc: unknown): unknown {
  if ((ord === null)) {
    return reverse(acc);
  } else if (dm.has(head(ord))) {
    return xaBeLeafRwOrderKeep(tail(ord), dm, acc);
  } else {
    return xaBeLeafRwOrderKeep(tail(ord), dm, cons(head(ord), acc));
  }
}

export function xaBeLeafRwRmBlksLog(ref: unknown, dead: unknown): unknown {
  if ((dead === null)) {
    return ref;
  } else {
    return xaBeLeafRwRmBlksLog(xaBeLeafRwLog(ref, [sym("prune"), head(dead)]), tail(dead));
  }
}

export function xaBeLeafRwListRm(xs: unknown, x: unknown): unknown {
  return xaBeLeafRwListRmAcc(xs, x, null);
}

export function xaBeLeafRwListRmAcc(xs: unknown, x: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_equal(head(xs), x)) {
    return xaRevPrepend(acc, tail(xs));
  } else {
    return xaBeLeafRwListRmAcc(tail(xs), x, cons(head(xs), acc));
  }
}

export function xaBeLeafRwMapRm(m: unknown, k: unknown): unknown {
  return mapDel(m, k);
}

/** Positive whitelist PRE_OPS (Section 3.5); every other opcode is NON_PRE. */
export function xaBeLeafRwPreOpP(op: unknown): unknown {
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
export function xaBeLeafRwPreInstP(ins: unknown): unknown {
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

/** True when ins is a pure immutable module BigInt constant `(h.const (data sym))` with `sym` in `bigs`. */
export function xaBeLeafRwPreBigP(ref: unknown, ins: unknown): unknown {
  const bigs = (ref.get("bigs") ?? null);
  const a = xaAirInstArgs(ins);
  return (
    mapp(bigs) &&
    (
      al_bool((al_len(bigs) > 0n)) &&
      (
        al_equal(xaBeLeafRwOp(ins), "h.const") &&
        (
          pairp(a) &&
          (
            pairp(head(a)) &&
            (al_eq(head(head(a)), sym("imm-data")) && al_bool(bigs.has(al_str(nth(1n, head(a))))))
          )
        )
      )
    )
  );
}

/**
 * True when block b contains a NON_PRE instruction under `ref` (divisions are NON_PRE here; read-only module
 * BigInt constants in `bigs` are side-effect-free in PRE, while `lfn-unpriv` still enforces empty `data-map`).
 */
export function xaBeLeafRwNonpreBlkRefP(ref: unknown, b: unknown): unknown {
  return xaBeLeafRwAnyNonpreRefP(ref, xaBeLeafRbInsts(b));
}

export function xaBeLeafRwAnyNonpreRefP(ref: unknown, is: unknown): unknown {
  if ((is === null)) {
    return null;
  } else if ((al_truthy(xaBeLeafRwPreInstP(head(is))) || al_truthy(xaBeLeafRwPreBigP(ref, head(is))))) {
    return xaBeLeafRwAnyNonpreRefP(ref, tail(is));
  } else {
    return true;
  }
}

/** True when block b contains a NON_PRE instruction (context-free opcode check; divisions are NON_PRE here). */
export function xaBeLeafRwNonpreBlkP(b: unknown): unknown {
  return xaBeLeafRwAnyNonpreP(xaBeLeafRbInsts(b));
}

export function xaBeLeafRwAnyNonpreP(is: unknown): unknown {
  if ((is === null)) {
    return null;
  } else if ((!al_truthy(xaBeLeafRwPreInstP(head(is))))) {
    return true;
  } else {
    return xaBeLeafRwAnyNonpreP(tail(is));
  }
}

/**
 * True when block bn contains a NON_PRE instruction under analysis an: a 64-bit integer division (`l.sdiv`/`l.srem`/
 * `l.udiv`/`l.urem`) is replayable in PRE ONLY when it already has a re-derived W1/W2 nonzero divisor witness
 * (every idiv is either guarded or has a proven non-INT64_MIN dividend, and the MIR re-verifies every division `#DE`-free).
 */
export function xaBeLeafRwNonpreBlkAtP(ref: unknown, an: unknown, bn: unknown, b: unknown): unknown {
  return xaBeLeafRwAnyNonpreAtP(ref, an, bn, xaBeLeafRbInsts(b));
}

export function xaBeLeafRwAnyNonpreAtP(ref: unknown, an: unknown, bn: unknown, is: unknown): unknown {
  if ((is === null)) {
    return null;
  } else if ((al_truthy(xaBeLeafRwPreInstP(head(is))) || al_truthy(xaBeLeafRwPreBigP(ref, head(is))))) {
    return xaBeLeafRwAnyNonpreAtP(ref, an, bn, tail(is));
  } else if (((!(al_eq(an, sym("fail")))) && (!(xaBeLeafRwDivWit(ref, an, bn, head(is)) === null)))) {
    return xaBeLeafRwAnyNonpreAtP(ref, an, bn, tail(is));
  } else {
    return true;
  }
}

/** Indexed variant of `nonpre-blk-at-p` using precomputed W2 witness index `wm` (alias resolution + `idom` walks per div). */
export function xaBeLeafRwNonpreBlkWmP(ref: unknown, an: unknown, wm: unknown, bn: unknown, b: unknown): unknown {
  return xaBeLeafRwAnyNonpreWmP(ref, an, wm, bn, xaBeLeafRbInsts(b));
}

export function xaBeLeafRwAnyNonpreWmP(ref: unknown, an: unknown, wm: unknown, bn: unknown, is: unknown): unknown {
  if ((is === null)) {
    return null;
  } else if ((al_truthy(xaBeLeafRwPreInstP(head(is))) || al_truthy(xaBeLeafRwPreBigP(ref, head(is))))) {
    return xaBeLeafRwAnyNonpreWmP(ref, an, wm, bn, tail(is));
  } else if (((!(al_eq(an, sym("fail")))) && (!(xaBeLeafRwDivWitWm(ref, an, wm, bn, head(is)) === null)))) {
    return xaBeLeafRwAnyNonpreWmP(ref, an, wm, bn, tail(is));
  } else {
    return true;
  }
}

/** True when any instruction of ref is a 64-bit integer division (`l.sdiv`/`l.srem`/`l.udiv`/`l.urem`). */
export function xaBeLeafRwHasDivP(ref: unknown): unknown {
  return xaBeLeafRwHasDivNs(ref, (ref.get("order") ?? null));
}

export function xaBeLeafRwHasDivNs(ref: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return null;
  } else if (al_truthy(xaBeLeafRwHasDivIs(xaBeLeafRbInsts(xaBeLeafRwBlk(ref, head(ns)))))) {
    return true;
  } else {
    return xaBeLeafRwHasDivNs(ref, tail(ns));
  }
}

export function xaBeLeafRwHasDivIs(is: unknown): unknown {
  if ((is === null)) {
    return null;
  } else if (al_truthy(xaBeX64LeafInP(xaBeLeafRwOp(head(is)), ["l.sdiv", "l.srem", "l.udiv", "l.urem"]))) {
    return true;
  } else {
    return xaBeLeafRwHasDivIs(tail(is));
  }
}

/** Incremental use-count map `ssa-name -> count` across all instructions and terminators of ref (O(1) lookup). */
export function xaBeLeafRwUseCounts(ref: unknown): unknown {
  return (ref.get("uc") ?? null);
}

/** Incremental incoming CFG reference count map `blk-name -> count` across all terminators of ref (O(1) lookup). */
export function xaBeLeafRwPredCounts(ref: unknown): unknown {
  return (ref.get("pc") ?? null);
}

/**
 * Conservative cached `touched-effect` map `(ref1 . tm)`: OR over all incoming edges of `touched-effect-out[pred]`,
 * entry receiving one synthetic `false` edge. Cost separates into optional `iv-analyze`, W2 witness index construction
 * (`single-entry-p`/`refs-to` can scan `order` on multi-pred joins), NON_PRE seed classification (`alias-src` + `idom`
 * chain walks per division), and O(V + E) BFS worklist reachability propagation. Cached `tch` is a conservative
 * over-approximation: R10 deleting a dead pure non-PRE `h.const` can leave a stale positive bit that only declines a
 * subsequent R8 (never falsely authorizes a bailout) and is cleared on round reset or invalidation.
 */
export function xaBeLeafRwTouchedRes(ref: unknown): unknown {
  if ((!((ref.get("tch") ?? null) === null))) {
    return cons(ref, (ref.get("tch") ?? null));
  } else {
    const divP = xaBeLeafRwHasDivP(ref);
    const ra = (al_truthy(divP) ? xaBeLeafRwAn(ref) : cons(ref, null));
    const ref1 = head(ra);
    const an = tail(ra);
    const wm = ((al_truthy(divP) && (!(al_eq(an, sym("fail"))))) ? xaBeLeafRwW2Index(ref1, an) : null);
    const tm = xaBeLeafRwTouchedWl(ref1, an, wm);
    return cons(mapPut(mapPut(ref1, "tch", tm), "tch-stale", null), tm);
  }
}

export function xaBeLeafRwTouched(ref: unknown): unknown {
  return tail(xaBeLeafRwTouchedRes(ref));
}

export function xaBeLeafRwTouchedWl(ref: unknown, an: unknown, wm: unknown): unknown {
  const seed = xaBeLeafRwTouchedSeed(ref, an, wm, (ref.get("order") ?? null), new Map(), null);
  return xaBeLeafRwTouchedBfs(ref, tail(seed), head(seed));
}

export function xaBeLeafRwTouchedSeed(ref: unknown, an: unknown, wm: unknown, ns: unknown, tm: unknown, wl: unknown): unknown {
  if ((ns === null)) {
    return cons(tm, wl);
  } else {
    const bn = head(ns);
    const b = xaBeLeafRwBlk(ref, bn);
    const np = ((an === null) ? xaBeLeafRwNonpreBlkRefP(ref, b) : xaBeLeafRwNonpreBlkWmP(ref, an, wm, bn, b));
    if (al_truthy(np)) {
      const st = xaBeLeafRwPushSuccs(xaBeLeafIvTermRefs(xaBeLeafRbTerm(b)), tm, wl);
      return xaBeLeafRwTouchedSeed(ref, an, wm, tail(ns), head(st), tail(st));
    } else {
      return xaBeLeafRwTouchedSeed(ref, an, wm, tail(ns), tm, wl);
    }
  }
}

export function xaBeLeafRwTouchedBfs(ref: unknown, wl: unknown, tm: unknown): unknown {
  if ((wl === null)) {
    return tm;
  } else {
    const b = xaBeLeafRwBlk(ref, head(wl));
    const st = (
      al_truthy(b)
        ? xaBeLeafRwPushSuccs(xaBeLeafIvTermRefs(xaBeLeafRbTerm(b)), tm, tail(wl))
        : cons(tm, tail(wl))
    );
    return xaBeLeafRwTouchedBfs(ref, tail(st), head(st));
  }
}

export function xaBeLeafRwPushSuccs(rs: unknown, tm: unknown, wl: unknown): unknown {
  if ((rs === null)) {
    return cons(tm, wl);
  } else {
    const t0 = nth(1n, head(rs));
    if (tm.has(t0)) {
      return xaBeLeafRwPushSuccs(tail(rs), tm, wl);
    } else {
      return xaBeLeafRwPushSuccs(tail(rs), mapPut(tm, t0, true), cons(t0, wl));
    }
  }
}

/** True when a `(trap "leaf_bail")` terminator tm is in its canonical form (kind operand only, no extra operands). */
export function xaBeLeafRwBailTermP(tm: unknown): unknown {
  return (
    al_equal(al_str(xaAirTermOp(tm)), "trap") &&
    (
      al_equal(xaAirVTrapKindNorm(head(xaAirTermArgs(tm))), "leaf_bail") &&
      al_bool((tail(xaAirTermArgs(tm)) === null))
    )
  );
}

/** The canonical bailout terminator. */
export function xaBeLeafRwBailTerm(): unknown {
  return xaAirMkTerm("trap", [[sym("imm-str"), "leaf_bail"]], null, null);
}

/** Rename every destination and block parameter of block b with suffix sfx, returning the renamed block. */
export function xaBeLeafRwRenameBlk(b: unknown, sfx: unknown): unknown {
  const names = xaAppendFast(
    xaBeX64LeafNames(xaBeLeafRbParams(b), null),
    xaBeLeafRwBlkDsts(xaBeLeafRbInsts(b), null)
  );
  const b1 = xaBeLeafRbMk((xaBeLeafRbName(b) + sfx), xaBeLeafRwRenamePs(xaBeLeafRbParams(b), sfx), xaBeLeafRwRenameIs(xaBeLeafRbInsts(b), sfx), xaBeLeafRbTerm(b), xaBeLeafRbAttrs(b));
  return xaBeLeafRwRenameUses(b1, names, sfx);
}

export function xaBeLeafRwBlkDsts(is: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafRwBlkDsts(tail(is), xaRevPrepend(xaBeX64LeafNames(xaAirInstDsts(head(is)), null), acc));
  }
}

export function xaBeLeafRwRenamePs(ps: unknown, sfx: unknown): unknown {
  return xaBeLeafRwRenamePsAcc(ps, sfx, null);
}

export function xaBeLeafRwRenamePsAcc(ps: unknown, sfx: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafRwRenamePsAcc(tail(ps), sfx, cons(cons((head(head(ps)) + sfx), tail(head(ps))), acc));
  }
}

export function xaBeLeafRwRenameIs(is: unknown, sfx: unknown): unknown {
  return xaBeLeafRwRenameIsAcc(is, sfx, null);
}

export function xaBeLeafRwRenameIsAcc(is: unknown, sfx: unknown, acc: unknown): unknown {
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

export function xaBeLeafRwRenameUses(b: unknown, names: unknown, sfx: unknown): unknown {
  if ((names === null)) {
    return b;
  } else {
    const o = [sym("var"), (head(names) + sfx)];
    return xaBeLeafRwRenameUses(xaBeLeafRbMk(xaBeLeafRbName(b), xaBeLeafRbParams(b), xaBeLeafRwSubstIs(xaBeLeafRbInsts(b), head(names), o, null), xaBeLeafRwSubstTerm(xaBeLeafRbTerm(b), head(names), o), xaBeLeafRbAttrs(b)), tail(names), sfx);
  }
}

/** True when no value defined in block b (parameter or destination) is read outside b. */
export function xaBeLeafRwLocalDefsP(ref: unknown, b: unknown): unknown {
  return xaBeLeafRwLocalNamesP(ref, xaBeLeafRbName(b), xaAppendFast(
    xaBeX64LeafNames(xaBeLeafRbParams(b), null),
    xaBeLeafRwBlkDsts(xaBeLeafRbInsts(b), null)
  ));
}

export function xaBeLeafRwLocalNamesP(ref: unknown, bn: unknown, names: unknown): unknown {
  if ((names === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwSitesAllInP(xaBeLeafRwSites(ref, head(names)), bn))) {
    return xaBeLeafRwLocalNamesP(ref, bn, tail(names));
  } else {
    return null;
  }
}

export function xaBeLeafRwSitesAllInP(ss: unknown, bn: unknown): unknown {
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
export function xaBeLeafRwR0(ref: unknown, bn: unknown): unknown {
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

export function xaBeLeafRwR0Copies(ref: unknown, b: unknown, rs: unknown, k: unknown, names: unknown): unknown {
  if ((rs === null)) {
    const ord = xaBeLeafRwSplice((ref.get("order") ?? null), xaBeLeafRbName(b), reverse(names));
    return xaBeLeafRwDirty(xaBeLeafRwLog(mapPut(xaBeLeafRwDelBlk(ref, xaBeLeafRbName(b)), "order", ord), [sym("r0"), xaBeLeafRbName(b), reverse(names)]));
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

export function xaBeLeafRwSplice(order: unknown, bn: unknown, names: unknown): unknown {
  return xaBeLeafRwSpliceAcc(order, bn, names, null);
}

export function xaBeLeafRwSpliceAcc(order: unknown, bn: unknown, names: unknown, acc: unknown): unknown {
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
 * prune unreachable blocks via a CFG walk (prove before prune: the decision is computed before any removal).
 * Keeps cached `an` valid within the current round (dead edges pruned) and clears cached `tch` so subsequent R8 sees
 * newly-untouched blocks immediately.
 */
export function xaBeLeafRwR1(ref: unknown, bn: unknown): unknown {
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
    return xaBeLeafIvPuts(
      xaBeLeafRwPrune(xaBeLeafRwLog(xaBeLeafRwSetTerm(ref1, bn, tm), [sym("r1"), bn, d])),
      ["tch", null, "tch-stale", null]
    );
  }
}

/**
 * (R1b) Constant-BigInt comparison collapse at block hn: checks structural `H -> (F, C)` + `bigs` match FIRST
 * before computing/reading the post-fixpoint `an` to prove `Z(x) == true`.
 */
export function xaBeLeafRwR1b(ref: unknown, hn: unknown): unknown {
  const bigs = (ref.get("bigs") ?? null);
  const m = ((mapp(bigs) && (al_len(bigs) > 0n)) ? xaBeLeafRwR1bMatch(ref, bigs, hn) : null);
  if ((m === null)) {
    return sym("fail");
  } else {
    const ra = xaBeLeafRwAn(ref);
    const ref1 = head(ra);
    const an = tail(ra);
    const xn = nth(3n, m);
    if ((al_eq(an, sym("fail")) || (!(al_truthy(xaBeLeafIvZ(xaBeLeafRwAv(an, hn, [sym("var"), xn]))))))) {
      return sym("fail");
    } else {
      const keep = nth(0n, m);
      const sw = nth(1n, m);
      const sym_2 = nth(2n, m);
      const r1 = xaBeLeafRwSetTerm(ref1, hn, xaAirMkTerm("jump", [keep], null, null));
      const r2 = xaBeLeafRwPrune(r1);
      const r3 = xaBeLeafRwSweep(r2, sw);
      return xaBeLeafRwDirty(xaBeLeafRwLog(r3, [sym("r1b"), hn, sym_2]));
    }
  }
}

/** True when every instruction in list is is pure. */
export function xaBeLeafRwAllPureP(is: unknown): unknown {
  if ((is === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwPureP(head(is)))) {
    return xaBeLeafRwAllPureP(tail(is));
  } else {
    return null;
  }
}

/** Exact boolean result of comparing any 61-bit fixnum `x in [-2^60, 2^60 - 1]` against exact BigInt B outside that range. */
export function xaBeLeafRwBigCmpEval(rtsym: unknown, bval: unknown, swapped: unknown): unknown {
  const bpos = al_bool((bval > 1152921504606846975n));
  if (al_equal(rtsym, "rt_b_num_eq")) {
    return null;
  } else if ((al_equal(rtsym, "rt_b_lt") || al_equal(rtsym, "rt_b_le"))) {
    if (al_truthy(swapped)) {
      return al_bool((!al_truthy(bpos)));
    } else {
      return bpos;
    }
  } else if ((al_equal(rtsym, "rt_b_gt") || al_equal(rtsym, "rt_b_ge"))) {
    if (al_truthy(swapped)) {
      return bpos;
    } else {
      return al_bool((!al_truthy(bpos)));
    }
  } else {
    return null;
  }
}

/** Structural match of the R1b constant-BigInt comparison diamond headed by hn: `(keep-bref sweep-names sym xname)` or nil. */
export function xaBeLeafRwR1bMatch(ref: unknown, bigs: unknown, hn: unknown): unknown {
  const hb = xaBeLeafRwBlk(ref, hn);
  const ta = (
    (al_truthy(hb) && al_equal(xaBeLeafRwTop(hb), "br"))
      ? xaAirTermArgs(xaBeLeafRbTerm(hb))
      : null
  );
  const c = (al_truthy(ta) ? xaBeLeafRwVname(head(ta)) : null);
  const fn = (al_truthy(ta) ? nth(1n, nth(1n, ta)) : null);
  const cn = (al_truthy(ta) ? nth(1n, nth(2n, ta)) : null);
  const fb = (al_truthy(fn) ? xaBeLeafRwBlk(ref, fn) : null);
  const cb = (al_truthy(cn) ? xaBeLeafRwBlk(ref, cn) : null);
  if ((!(al_truthy(c) &&
    al_truthy(fb) &&
    al_truthy(cb) &&
    (!(al_equal(fn, cn))) &&
    (nth(2n, nth(1n, ta)) === null) &&
    (nth(2n, nth(2n, ta)) === null) &&
    al_truthy(xaBeLeafRwColdP(cb)) &&
    (xaListLen(xaBeLeafRbInsts(cb)) === 3n) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, fn, hn, 1n)) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, cn, hn, 2n)) &&
    al_truthy(xaBeLeafRwAllPureP(xaBeLeafRbInsts(fb))) &&
    al_truthy(xaBeLeafRwLocalDefsP(ref, fb)) &&
    al_truthy(xaBeLeafRwLocalDefsP(ref, cb))))) {
    return null;
  } else {
    const cis = xaBeLeafRbInsts(cb);
    const ctm = xaBeLeafRbTerm(cb);
    const cta = (al_equal(xaBeLeafRwTop(cb), "br") ? xaAirTermArgs(ctm) : null);
    const i0 = (al_truthy(cta) ? nth(0n, cis) : null);
    const i1 = (al_truthy(i0) ? nth(1n, cis) : null);
    const i2 = (al_truthy(i0) ? nth(2n, cis) : null);
    const rts = (al_truthy(i0) ? xaBeLeafRwRtSym(i0) : "");
    const cOk = (
      al_truthy(i0)
        ? (
          al_truthy(xaBeX64LeafInP(rts, ["rt_b_lt", "rt_b_le", "rt_b_gt", "rt_b_ge", "rt_b_num_eq"]))
            ? (
              (xaListLen(xaAirInstArgs(i0)) === 3n)
                ? (
                  al_equal(xaBeLeafRwOp(i1), "l.val.bits")
                    ? (
                      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i1, 0n), xaBeLeafRwD0(i0)))
                        ? (
                          al_equal(xaBeLeafRwOp(i2), "l.ne")
                            ? (
                              al_truthy(al_or(
                                (
                                  al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i2, 0n), xaBeLeafRwD0(i1)))
                                    ? xaBeLeafRwImmP(xaBeLeafRwArg(i2, 1n), 7n)
                                    : null
                                ),
                                () => (
                                  al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i2, 1n), xaBeLeafRwD0(i1)))
                                    ? xaBeLeafRwImmP(xaBeLeafRwArg(i2, 0n), 7n)
                                    : null
                                )
                              ))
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
    );
    const a1 = (al_truthy(cOk) ? xaBeLeafRwVname(xaBeLeafRwArg(i0, 1n)) : null);
    const a2 = (al_truthy(cOk) ? xaBeLeafRwVname(xaBeLeafRwArg(i0, 2n)) : null);
    const k1 = (al_truthy(a1) ? xaBeLeafRwR1bBigSym(ref, bigs, a1) : null);
    const k2 = (al_truthy(a2) ? xaBeLeafRwR1bBigSym(ref, bigs, a2) : null);
    const sw = (al_truthy(k1) ? al_bool((k2 === null)) : null);
    const kn = ((al_truthy(k2) && (k1 === null)) ? a2 : (al_truthy(sw) ? a1 : null));
    const sym_2 = ((al_truthy(k2) && (k1 === null)) ? k2 : (al_truthy(sw) ? k1 : null));
    const xn = ((al_truthy(k2) && (k1 === null)) ? a1 : (al_truthy(sw) ? a2 : null));
    const swp = (
      (al_truthy(kn) && al_truthy(xn) && al_equal(xaBeLeafRwTy(ref, xn), "val"))
        ? xaBeLeafRwR1bTagChain(ref, c, kn)
        : null
    );
    if ((swp === null)) {
      return null;
    } else {
      return [
        (
          al_truthy(xaBeLeafRwBigCmpEval(rts, (bigs.get(sym_2) ?? null), sw))
            ? nth(1n, cta)
            : nth(2n, cta)
        ),
        xaAppendFast(swp, [kn]),
        sym_2,
        xn
      ];
    }
  }
}

/** Immutable module BigInt symbol of `(h.const (data sym))` value vn when `bigs[sym]` is outside 61-bit fixnum range. */
export function xaBeLeafRwR1bBigSym(ref: unknown, bigs: unknown, vn: unknown): unknown {
  const hi = xaBeLeafRwDop(ref, vn, "h.const");
  const a0 = ((al_truthy(hi) && al_equal(xaBeLeafRwDty(hi), "val")) ? xaBeLeafRwArg(hi, 0n) : null);
  const sym_2 = ((pairp(a0) && al_eq(head(a0), sym("imm-data"))) ? al_str(nth(1n, a0)) : null);
  const bv = ((al_truthy(sym_2) && bigs.has(sym_2)) ? (bigs.get(sym_2) ?? null) : null);
  if ((numberp(bv) && (!f64p(bv)) && (!al_truthy(xaBeLeafIvFixP(bv))))) {
    return sym_2;
  } else {
    return null;
  }
}

/** Verify `c = (l.eq (l.and (l.or _ wk | wk) 7) 0)` where `wk = (l.val.bits kn)`: returns dead chain names or nil. */
export function xaBeLeafRwR1bTagChain(ref: unknown, c: unknown, kn: unknown): unknown {
  const ci = xaBeLeafRwDop(ref, c, "l.eq");
  const tv = ((ci === null) ? null : (al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1n), 0n)) ? xaBeLeafRwVname(xaBeLeafRwArg(ci, 0n)) : (al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 0n), 0n)) ? xaBeLeafRwVname(xaBeLeafRwArg(ci, 1n)) : null)));
  const ti = xaBeLeafRwDop(ref, tv, "l.and");
  const mv = ((ti === null) ? null : (al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 1n), 7n)) ? xaBeLeafRwVname(xaBeLeafRwArg(ti, 0n)) : (al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 0n), 7n)) ? xaBeLeafRwVname(xaBeLeafRwArg(ti, 1n)) : null)));
  const oi = xaBeLeafRwDop(ref, mv, "l.or");
  const wk = ((al_truthy(mv) && al_truthy(xaBeLeafRwWordOfP(ref, mv, kn))) ? mv : ((al_truthy(oi) && al_truthy(xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(oi, 0n)), kn))) ? xaBeLeafRwVname(xaBeLeafRwArg(oi, 0n)) : ((al_truthy(oi) && al_truthy(xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(oi, 1n)), kn))) ? xaBeLeafRwVname(xaBeLeafRwArg(oi, 1n)) : null)));
  if (al_truthy(wk)) {
    return [c, tv, mv, wk];
  } else {
    return null;
  }
}

/**
 * (R1bt) Constant-BigInt tag-6 non-fixnum branch fold at block hn: any `(br c T F)` where `c` is
 * `(l.eq (l.and (l.or _ wk | wk) 7) 0)` and `wk = (l.val.bits kn)` for an immutable out-of-fixnum module BigInt
 * constant `kn` (`bigs[sym]`) is unconditionally false (tag 6 sets bits 1..2), so `hn` folds to `(jump F)`.
 */
export function xaBeLeafRwR1bt(ref: unknown, hn: unknown): unknown {
  const bigs = (ref.get("bigs") ?? null);
  const hb = ((mapp(bigs) && (al_len(bigs) > 0n)) ? xaBeLeafRwBlk(ref, hn) : null);
  const ta = (
    (al_truthy(hb) && al_equal(xaBeLeafRwTop(hb), "br"))
      ? xaAirTermArgs(xaBeLeafRbTerm(hb))
      : null
  );
  const c = (al_truthy(ta) ? xaBeLeafRwVname(head(ta)) : null);
  const m = (al_truthy(c) ? xaBeLeafRwR1btMatch(ref, bigs, c) : null);
  if ((m === null)) {
    return sym("fail");
  } else {
    const r1 = xaBeLeafRwSetTerm(ref, hn, xaAirMkTerm("jump", [nth(2n, ta)], null, null));
    const r2 = xaBeLeafRwPrune(r1);
    const r3 = xaBeLeafRwSweep(r2, tail(m));
    return xaBeLeafRwDirty(xaBeLeafRwLog(r3, [sym("r1bt"), hn, head(m)]));
  }
}

export function xaBeLeafRwR1btMatch(ref: unknown, bigs: unknown, c: unknown): unknown {
  const ci = xaBeLeafRwDop(ref, c, "l.eq");
  const tv = ((ci === null) ? null : (al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1n), 0n)) ? xaBeLeafRwVname(xaBeLeafRwArg(ci, 0n)) : (al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 0n), 0n)) ? xaBeLeafRwVname(xaBeLeafRwArg(ci, 1n)) : null)));
  const ti = xaBeLeafRwDop(ref, tv, "l.and");
  const mv = ((ti === null) ? null : (al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 1n), 7n)) ? xaBeLeafRwVname(xaBeLeafRwArg(ti, 0n)) : (al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 0n), 7n)) ? xaBeLeafRwVname(xaBeLeafRwArg(ti, 1n)) : null)));
  const oi = xaBeLeafRwDop(ref, mv, "l.or");
  const hit = ((mv === null) ? null : (al_truthy(xaBeLeafRwR1btWord(ref, bigs, mv)) ? cons(mv, xaBeLeafRwR1btWord(ref, bigs, mv)) : ((al_truthy(oi) &&
    al_truthy(xaBeLeafRwR1btWord(ref, bigs, xaBeLeafRwVname(xaBeLeafRwArg(oi, 0n))))) ? cons(
    xaBeLeafRwVname(xaBeLeafRwArg(oi, 0n)),
    xaBeLeafRwR1btWord(ref, bigs, xaBeLeafRwVname(xaBeLeafRwArg(oi, 0n)))
  ) : ((al_truthy(oi) &&
    al_truthy(xaBeLeafRwR1btWord(ref, bigs, xaBeLeafRwVname(xaBeLeafRwArg(oi, 1n))))) ? cons(
    xaBeLeafRwVname(xaBeLeafRwArg(oi, 1n)),
    xaBeLeafRwR1btWord(ref, bigs, xaBeLeafRwVname(xaBeLeafRwArg(oi, 1n)))
  ) : null))));
  if (al_truthy(hit)) {
    return cons(tail(tail(hit)), [c, tv, mv, head(hit), head(tail(hit))]);
  } else {
    return null;
  }
}

export function xaBeLeafRwR1btWord(ref: unknown, bigs: unknown, w: unknown): unknown {
  const wi = xaBeLeafRwDop(ref, w, "l.val.bits");
  const kn = (al_truthy(wi) ? xaBeLeafRwVname(xaBeLeafRwArg(wi, 0n)) : null);
  const sym_2 = (al_truthy(kn) ? xaBeLeafRwR1bBigSym(ref, bigs, kn) : null);
  if (al_truthy(sym_2)) {
    return cons(kn, sym_2);
  } else {
    return null;
  }
}

/**
 * (R2) Invariant I1 sandbox fold at the `br` of block bn: ONLY `(l.tc.load i64 sandbox) == 2 -> false` and
 * `!= 2 -> true` (never `== 0`, `== 3`, or a bare value use), deleting the compare and, when its only use was that
 * compare, the then-dead `l.tc.load`.
 */
export function xaBeLeafRwR2(ref: unknown, bn: unknown): unknown {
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
export function xaBeLeafRwR2z(ref: unknown, zn: unknown): unknown {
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
export function xaBeLeafRwSbOperand(ref: unknown, ci: unknown): unknown {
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

export function xaBeLeafRwSbLoadP(ti: unknown): unknown {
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
export function xaBeLeafRwPureOpP(op: unknown): unknown {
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
export function xaBeLeafRwEffectOpP(op: unknown): unknown {
  return al_bool((!al_truthy(xaBeLeafRwPureOpP(op))));
}

/** True when ins is a pure instruction R10 may delete once dead (never an effect-traced op or a trap). */
export function xaBeLeafRwPureP(ins: unknown): unknown {
  return xaBeLeafRwPureOpP(xaBeLeafRwOp(ins));
}

/**
 * (R10) Delete the pure instruction defining nm when none of its destinations has a remaining use (O(1) `defm`/`uc`
 * lookup plus O(I) instruction-list prefix rebuild via `del-def`). Preserves live values, CFG edges, and dominance
 * (`an` stays valid); cached `tch` stays a conservative over-approximation (deleting a dead pure non-PRE `h.const` can
 * leave a stale positive bit that only declines a subsequent R8 until round reset/invalidation, never falsely allows one).
 */
export function xaBeLeafRwR10(ref: unknown, nm: unknown): unknown {
  const ins = xaBeLeafRwDinst(ref, nm);
  if (((ins === null) ||
    (!al_truthy(xaBeLeafRwPureP(ins))) ||
    (!(al_truthy(xaBeLeafRwAllDeadP(ref, xaBeX64LeafNames(xaAirInstDsts(ins), null))))))) {
    return sym("fail");
  } else {
    return xaBeLeafRwDelDef(ref, nm, sym("r10"));
  }
}

export function xaBeLeafRwAllDeadP(ref: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return true;
  } else if ((xaBeLeafRwNuses(ref, head(ns)) === 0n)) {
    return xaBeLeafRwAllDeadP(ref, tail(ns));
  } else {
    return null;
  }
}

/**
 * (R10p) Prune unused parameter j of non-entry block bn together with the matching argument of EVERY incoming CFG
 * reference, touching only predecessor blocks in `preds[bn]` (work scales with target parameter width plus the total
 * inspected predecessor terminator and operand size, including multi-arm switches, not the whole CFG). Preserves
 * live values, CFG edges, dominance, and conservative `an`/`tch`.
 * (R10s) Substitute and remove all block parameters of non-entry block `bn` when it has exactly one incoming edge
 * `(pbn slot args)` with `pbn != bn` (so `pbn` strictly dominates `bn` and every `args[j]` dominates all uses of `ps[j]`).
 */
export function xaBeLeafRwR10s(ref: unknown, bn: unknown): unknown {
  const b = xaBeLeafRwBlk(ref, bn);
  const ps = (al_truthy(b) ? xaBeLeafRbParams(b) : null);
  const rs = (
    (al_truthy(ps) && (!(al_equal(bn, head((ref.get("order") ?? null))))))
      ? xaBeLeafRwRefsTo(ref, bn)
      : null
  );
  if ((!(pairp(rs) &&
    (tail(rs) === null) &&
    (!(al_equal(nth(0n, head(rs)), bn))) &&
    (xaListLen(nth(2n, head(rs))) === xaListLen(ps))))) {
    return sym("fail");
  } else {
    const pbn = nth(0n, head(rs));
    const as = nth(2n, head(rs));
    const r1 = xaBeLeafRwR10sSubst(ref, ps, as);
    const r2 = xaBeLeafRwR10sDrop(r1, pbn, bn, al_wrap((xaListLen(ps) - 1n)));
    return xaBeLeafRwDirty(xaBeLeafRwLog(r2, [sym("r10s"), bn]));
  }
}

export function xaBeLeafRwR10sSubst(ref: unknown, ps: unknown, as: unknown): unknown {
  if (((ps === null) || (as === null))) {
    return ref;
  } else {
    return xaBeLeafRwR10sSubst(xaBeLeafRwSubst(ref, xaAirVParamName(head(ps)), head(as)), tail(ps), tail(as));
  }
}

export function xaBeLeafRwR10sDrop(ref: unknown, pbn: unknown, bn: unknown, j: unknown): unknown {
  if ((j < 0n)) {
    return ref;
  } else {
    const b = xaBeLeafRwBlk(ref, bn);
    return xaBeLeafRwR10sDrop(xaBeLeafRwDropArgRefs(xaBeLeafRwPutBlk(ref, xaBeLeafRbMk(bn, xaBeLeafRwDropNth(xaBeLeafRbParams(b), j), xaBeLeafRbInsts(b), xaBeLeafRbTerm(b), xaBeLeafRbAttrs(b))), [pbn], bn, j), pbn, bn, al_wrap((j - 1n)));
  }
}

export function xaBeLeafRwR10p(ref: unknown, bn: unknown, j: unknown): unknown {
  const b = xaBeLeafRwBlk(ref, bn);
  const ps = (al_truthy(b) ? xaBeLeafRbParams(b) : null);
  const pn = ((al_truthy(ps) && (j < xaListLen(ps))) ? xaAirVParamName(nth(j, ps)) : null);
  if (((pn === null) ||
    al_equal(bn, head((ref.get("order") ?? null))) ||
    (!(xaBeLeafRwNuses(ref, pn) === 0n)))) {
    return sym("fail");
  } else {
    const pr = (ref.get("preds") ?? null);
    const pns = (pr.has(bn) ? mapKeys((pr.get(bn) ?? null)) : null);
    return xaBeLeafRwLog(xaBeLeafRwDropArgRefs(xaBeLeafRwPutBlk(ref, xaBeLeafRbMk(bn, xaBeLeafRwDropNth(ps, j), xaBeLeafRbInsts(b), xaBeLeafRbTerm(b), xaBeLeafRbAttrs(b))), pns, bn, j), [sym("r10p"), bn, pn]);
  }
}

export function xaBeLeafRwDropNth(xs: unknown, j: unknown): unknown {
  return xaBeLeafRwDropNthAcc(xs, j, null);
}

export function xaBeLeafRwDropNthAcc(xs: unknown, j: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((j === 0n)) {
    return xaRevPrepend(acc, tail(xs));
  } else {
    return xaBeLeafRwDropNthAcc(tail(xs), al_wrap((j - 1n)), cons(head(xs), acc));
  }
}

export function xaBeLeafRwDropArgRefs(ref: unknown, names: unknown, bn: unknown, j: unknown): unknown {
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

export function xaBeLeafRwDropArgOps(os: unknown, bn: unknown, j: unknown): unknown {
  return xaBeLeafRwDropArgAcc(os, bn, j, null);
}

export function xaBeLeafRwDropArgAcc(os: unknown, bn: unknown, j: unknown, acc: unknown): unknown {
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
 * (R10m) Merge non-cold single-predecessor jump successor `tgt` into non-cold block `pn` when `pn` ends in
 * `(jump tgt args)` (all block-arg values are `var`s so R6/R9 operand forms stay intact, `tgt != pn`, `tgt != entry`,
 * `tgt` is non-cold and not a `trap` block, and `tgt`'s sole incoming CFG reference is `pn` slot 0). Eliminates
 * trivial straight-line jump chains left behind by folded fixnum/FFI/sandbox guards before the post-unbox block cap.
 */
export function xaBeLeafRwR10m(ref: unknown, pn: unknown): unknown {
  const pb = xaBeLeafRwBlk(ref, pn);
  const ta = (
    (al_truthy(pb) && (!al_truthy(xaBeLeafRwColdP(pb))) && al_equal(xaBeLeafRwTop(pb), "jump"))
      ? xaAirTermArgs(xaBeLeafRbTerm(pb))
      : null
  );
  const bref = ((pairp(ta) && pairp(head(ta)) && al_eq(head(head(ta)), sym("blk-ref"))) ? head(ta) : null);
  const tgt = (al_truthy(bref) ? nth(1n, bref) : null);
  const jargs = (al_truthy(bref) ? nth(2n, bref) : null);
  const tb = (
    (al_truthy(tgt) &&
      (!(al_equal(tgt, pn))) &&
      (!(al_equal(tgt, head((ref.get("order") ?? null))))))
      ? xaBeLeafRwBlk(ref, tgt)
      : null
  );
  const rs = (al_truthy(tb) ? xaBeLeafRwRefsTo(ref, tgt) : null);
  const tps = (al_truthy(tb) ? xaBeLeafRbParams(tb) : null);
  const cv = (ref.get("conv") ?? null);
  if ((!(al_truthy(tb) &&
    (!al_truthy(xaBeLeafRwColdP(tb))) &&
    (!(al_equal(xaBeLeafRwTop(tb), "trap"))) &&
    (!(mapp(cv) && (cv.has(pn) || cv.has(tgt)))) &&
    pairp(rs) &&
    (tail(rs) === null) &&
    al_equal(nth(0n, head(rs)), pn) &&
    (nth(1n, head(rs)) === 0n) &&
    (xaListLen(tps) === xaListLen(jargs)) &&
    al_truthy(xaBeLeafRwAllVarsP(jargs)) &&
    (!(al_truthy(xaBeLeafRwNamesAnyP(jargs, xaBeX64LeafNames(tps, null)))))))) {
    return sym("fail");
  } else {
    const r1 = xaBeLeafRwR10mSubst(ref, tps, jargs);
    if (al_eq(r1, sym("fail"))) {
      return sym("fail");
    } else {
      const pb1 = xaBeLeafRwBlk(r1, pn);
      const tb1 = xaBeLeafRwBlk(r1, tgt);
      const mb = xaBeLeafRbMk(pn, xaBeLeafRbParams(pb1), xaAppendFast(xaBeLeafRbInsts(pb1), xaBeLeafRbInsts(tb1)), xaBeLeafRbTerm(tb1), xaBeLeafRbAttrs(pb1));
      const r2 = mapPut(xaBeLeafRwPutBlk(xaBeLeafRwDelBlk(r1, tgt), mb), "order", xaBeLeafRwListRm((r1.get("order") ?? null), tgt));
      return xaBeLeafRwDirty(xaBeLeafRwLog(r2, [sym("r10m"), pn, tgt]));
    }
  }
}

/** True when every operand in os is a `(var nm)`. */
export function xaBeLeafRwAllVarsP(os: unknown): unknown {
  if ((os === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwVname(head(os)))) {
    return xaBeLeafRwAllVarsP(tail(os));
  } else {
    return null;
  }
}

/** Substitute merged block parameters `tps` with their single-edge `var` arguments `jargs`, propagating `vb`/`rp`. */
export function xaBeLeafRwR10mSubst(ref: unknown, tps: unknown, jargs: unknown): unknown {
  if ((tps === null)) {
    return ref;
  } else {
    const pnm = head(head(tps));
    const anm = xaBeLeafRwVname(head(jargs));
    const rp = (ref.get("rp") ?? null);
    const vb = (((ref.get("vb") ?? null) === null) ? new Map() : (ref.get("vb") ?? null));
    const prp = ((al_truthy(rp) && rp.has(pnm)) ? (rp.get(pnm) ?? null) : null);
    const arp = ((al_truthy(rp) && rp.has(anm)) ? (rp.get(anm) ?? null) : null);
    if ((al_truthy(prp) && al_truthy(arp) && (!(al_eq(prp, arp))))) {
      return sym("fail");
    } else {
      const r1 = xaBeLeafRwSubst(ref, pnm, head(jargs));
      const r2 = (
        (al_truthy(prp) && (arp === null))
          ? mapPut(r1, "rp", mapPut((r1.get("rp") ?? null), anm, prp))
          : r1
      );
      const r3 = (vb.has(pnm) ? mapPut(r2, "vb", mapPut(vb, anm, true)) : r2);
      return xaBeLeafRwR10mSubst(r3, tail(tps), tail(jargs));
    }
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
export function xaBeLeafRwR8BodyOkP(ref: unknown, b: unknown): unknown {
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
export function xaBeLeafRwR8Scan(is: unknown, callP: unknown, boxes: unknown, tags: unknown): unknown {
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
export function xaBeLeafRwNamesAnyP(os: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return null;
  } else if ((xaBeLeafRwCountOps(os, head(ns), 0n) > 0n)) {
    return true;
  } else {
    return xaBeLeafRwNamesAnyP(os, tail(ns));
  }
}

/** True when every read of every name of ns is an instruction of block bn (no terminator, no other block). */
export function xaBeLeafRwR8PrivateP(ref: unknown, bn: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwR8SitesInP(xaBeLeafRwSites(ref, head(ns)), bn))) {
    return xaBeLeafRwR8PrivateP(ref, bn, tail(ns));
  } else {
    return null;
  }
}

export function xaBeLeafRwR8SitesInP(ss: unknown, bn: unknown): unknown {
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
 * from its entry to the single terminator `(trap "leaf_bail")`, dropping dead boxing (pruning unreachable blocks via
 * a CFG walk on success). Checks body shape FIRST before computing/reading conservative cached `tch`. Within a round,
 * keeps `an` and over-approximating `tch`, marking `"tch-stale"` when `bn` had outgoing edges so any later `R8` in the
 * same round hitting a positive `tch` entry refreshes `tch` once (reusing cached `an`, zero extra `iv-analyze`).
 */
export function xaBeLeafRwR8(ref: unknown, bn: unknown): unknown {
  const b = xaBeLeafRwBlk(ref, bn);
  if (((b === null) ||
    al_truthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b))) ||
    (!(al_truthy(xaBeLeafRwColdP(b)) || al_equal(xaBeLeafRwTop(b), "trap"))) ||
    (!(al_truthy(xaBeLeafRwR8BodyOkP(ref, b)))))) {
    return sym("fail");
  } else {
    const rt0 = xaBeLeafRwTouchedRes(ref);
    const rt = (
      (tail(rt0).has(bn) && al_truthy((head(rt0).get("tch-stale") ?? null)))
        ? xaBeLeafRwTouchedRes(mapPut(mapPut(head(rt0), "tch", null), "tch-stale", null))
        : rt0
    );
    const ref1 = head(rt);
    const tch = tail(rt);
    if (tch.has(bn)) {
      return sym("fail");
    } else {
      const hadOut = pairp(xaBeLeafIvTermRefs(xaBeLeafRbTerm(b)));
      const r2 = xaBeLeafRwPrune(xaBeLeafRwLog(xaBeLeafRwPutBlk(ref1, xaBeLeafRbMk(bn, xaBeLeafRbParams(b), null, xaBeLeafRwBailTerm(), xaBeLeafRbAttrs(b))), [sym("r8"), bn]));
      if (al_truthy(hadOut)) {
        return mapPut(r2, "tch-stale", true);
      } else {
        return r2;
      }
    }
  }
}

/** True when ref has at least one reachable block ending in `ret`. */
export function xaBeLeafRwHasRetP(ref: unknown): unknown {
  return xaBeLeafRwHasRetNs(ref, (ref.get("order") ?? null));
}

export function xaBeLeafRwHasRetNs(ref: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return null;
  } else if (al_equal(xaBeLeafRwTop(xaBeLeafRwBlk(ref, head(ns))), "ret")) {
    return true;
  } else {
    return xaBeLeafRwHasRetNs(ref, tail(ns));
  }
}

/** True when block b contains at least one instruction not admitted by `xa-be-leaf-ub-inst-ok-p` or ends in a non-bail trap. */
export function xaBeLeafRwHasIrredP(ref: unknown, b: unknown): unknown {
  return (
    (al_equal(xaBeLeafRwTop(b), "trap") && (!al_truthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b)))))
      ? true
      : xaBeLeafRwAnyIrredIs(ref, xaBeLeafRbInsts(b))
  );
}

export function xaBeLeafRwAnyIrredIs(ref: unknown, is: unknown): unknown {
  if ((is === null)) {
    return null;
  } else if (al_truthy((() => {
    const i = head(is);
    const a0 = (al_equal(xaBeLeafRwOp(i), "h.const") ? xaBeLeafRwArg(i, 0n) : null);
    return (
      al_bool((!(al_truthy(xaBeLeafUbInstOkP(ref, i))))) &&
      al_bool((!(pairp(a0) && (al_eq(head(a0), sym("imm-nil")) || al_eq(head(a0), sym("imm-t"))))))
    );
  })())) {
    return true;
  } else {
    return xaBeLeafRwAnyIrredIs(ref, tail(is));
  }
}

/**
 * (R8nc) Late Theorem-2 bailout of a non-entry (possibly non-cold) block bn strictly inside PRE (`touched-effect[bn] == false`):
 * replaces the whole block from its entry by `(trap "leaf_bail")` (zero instructions of bn execute before bailout), prunes
 * unreachable blocks, and requires at least one `ret` block to remain reachable so no degenerate all-bailout leaf is ever emitted.
 */
export function xaBeLeafRwR8nc(ref: unknown, bn: unknown): unknown {
  const ord = (ref.get("order") ?? null);
  const b = ((pairp(ord) && (!(al_equal(bn, head(ord))))) ? xaBeLeafRwBlk(ref, bn) : null);
  if (((b === null) || al_truthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b))))) {
    return sym("fail");
  } else {
    const rt0 = xaBeLeafRwTouchedRes(ref);
    const rt = (
      (tail(rt0).has(bn) && al_truthy((head(rt0).get("tch-stale") ?? null)))
        ? xaBeLeafRwTouchedRes(mapPut(mapPut(head(rt0), "tch", null), "tch-stale", null))
        : rt0
    );
    const ref1 = head(rt);
    const tch = tail(rt);
    if (tch.has(bn)) {
      return sym("fail");
    } else {
      const hadOut = pairp(xaBeLeafIvTermRefs(xaBeLeafRbTerm(b)));
      const r2 = xaBeLeafRwPrune(xaBeLeafRwLog(xaBeLeafRwPutBlk(ref1, xaBeLeafRbMk(bn, xaBeLeafRbParams(b), null, xaBeLeafRwBailTerm(), xaBeLeafRbAttrs(b))), [sym("r8"), bn]));
      if ((!al_truthy(xaBeLeafRwHasRetP(r2)))) {
        return sym("fail");
      } else if (al_truthy(hadOut)) {
        return mapPut(r2, "tch-stale", true);
      } else {
        return r2;
      }
    }
  }
}

