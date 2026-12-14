// [Alien pure view (ts) | 248 fns, 0 structs | 0 effectful]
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

/** Finds the instruction index defining SSA variable `nm` in `insts`, or -1. */
export function xaAirIpaFindDefIdx(insts: unknown, i: bigint, n: bigint, nm: unknown): unknown {
  if ((i >= n)) {
    return -1n;
  } else if (al_equal(xaAirSroaDst1(al_vec_ref(insts, i)), nm)) {
    return i;
  } else {
    return xaAirIpaFindDefIdx(insts, al_wrap((i + 1n)), n, nm);
  }
}

/** Resolves `opnd` to a constant symbol name if defined in `fn` by `(h.const (sym S))`, else nil. */
export function xaAirIpaConstSymOf(opnd: unknown, fn: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const ve = (xaAirFnValtbl(fn).get(xaAirVOpArg1(opnd)) ?? null);
    if (((ve === null) || (!(al_equal(nth(5n, ve), "h.const"))))) {
      return null;
    } else {
      const ins = al_vec_ref(xaAirBlkInsts(al_vec_ref(xaAirFnBlocks(fn), nth(3n, ve))), nth(4n, ve));
      const args = xaAirInstArgs(ins);
      if ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))) {
        return al_str(xaAirVOpArg1(head(args)));
      } else {
        return null;
      }
    }
  }
}

/**
 * Scans the instructions between `alloc-idx+1` and `tag-idx-1` for the stores of raw struct `pnm` whose `nf` fields
 * have type `fty`. Returns `(sym-name slots-map del-map store-cnt)` or nil on any other use.
 */
export function xaAirIpaScanRawStores(insts: unknown, i: bigint, end: bigint, pnm: unknown, nf: bigint, fty: unknown, fn: unknown, symNm: unknown, slots: unknown, dels: unknown, scnt: bigint): unknown {
  if ((i >= end)) {
    if (((!(symNm === null)) && (al_len(slots) === nf) && (scnt === al_wrap((nf + 1n))))) {
      return [symNm, slots, dels, scnt];
    } else {
      return null;
    }
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const pUsed = xaAirIpaOpsRefP(args, mapPut(new Map(), pnm, true));
    if ((!al_truthy(pUsed))) {
      return xaAirIpaScanRawStores(insts, al_wrap((i + 1n)), end, pnm, nf, fty, fn, symNm, slots, dels, scnt);
    } else if ((!(al_equal(op, "l.store") &&
      (xaListLen(args) === 4n) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, args)), pnm) &&
      (!(al_truthy(xaAirIpaOpsRefP([nth(3n, args)], mapPut(new Map(), pnm, true)))))))) {
      return null;
    } else {
      const sty = xaAirSroaImmType(nth(0n, args));
      const off = xaAirSroaImmInt(nth(2n, args));
      const valOp = nth(3n, args);
      if ((al_equal(sty, "val") && (!(off === null)) && (off === 8n) && (symNm === null))) {
        const sn = xaAirIpaConstSymOf(valOp, fn);
        if ((sn === null)) {
          return null;
        } else {
          return xaAirIpaScanRawStores(insts, al_wrap((i + 1n)), end, pnm, nf, fty, fn, sn, slots, mapPut(dels, i, true), al_wrap((scnt + 1n)));
        }
      } else if ((al_equal(sty, fty) &&
        (!(off === null)) &&
        (off >= 16n) &&
        (al_mod(al_wrap((off - 16n)), 8n) === 0n))) {
        const slot = al_wrap(al_div(al_wrap((off - 16n)), 8n));
        if (((slot < 0n) || (slot >= nf) || slots.has(slot))) {
          return null;
        } else {
          return xaAirIpaScanRawStores(insts, al_wrap((i + 1n)), end, pnm, nf, fty, fn, symNm, mapPut(slots, slot, valOp), mapPut(dels, i, true), al_wrap((scnt + 1n)));
        }
      } else {
        return null;
      }
    }
  }
}

/** Collects ordered slot operands `0..nf-1` from `slots-map`. */
export function xaAirIpaSlotsList(slots: unknown, k: bigint, nf: bigint, acc: unknown): unknown {
  if ((k >= nf)) {
    return reverse(acc);
  } else {
    return xaAirIpaSlotsList(slots, al_wrap((k + 1n)), nf, cons((slots.get(k) ?? null), acc));
  }
}

/**
 * Recognizes a fresh raw `i64` (header subtag 152) or `f64` (120) struct of 1..4 fields tagged at `tag-idx` of
 * `insts`, returning the site record `('raw fops fty (size hdr sym) nil dels)` or nil.
 */
export function xaAirIpaMatchRawRet(insts: unknown, tagIdx: bigint, tagIns: unknown, fn: unknown, useCnt: unknown): unknown {
  const targs = xaAirInstArgs(tagIns);
  if ((!((xaListLen(targs) === 2n) &&
    al_eq(xaAirVOpTag(head(targs)), sym("var")) &&
    al_equal(xaAirSroaImmInt(nth(1n, targs)), 5n)))) {
    return null;
  } else {
    const pnm = xaAirVOpArg1(head(targs));
    const aidx = xaAirIpaFindDefIdx(insts, 0n, tagIdx, pnm);
    if ((aidx < 0n)) {
      return null;
    } else {
      const ains = al_vec_ref(insts, aidx);
      const aop = al_str(xaAirInstOp(ains));
      const aargs = xaAirInstArgs(ains);
      const sz = (
        (al_equal(aop, "l.alloc") && (xaListLen(aargs) === 2n))
          ? xaAirSroaImmInt(nth(0n, aargs))
          : null
      );
      const hdr = ((!(sz === null)) ? xaAirSroaImmInt(nth(1n, aargs)) : null);
      const sub = ((hdr === null) ? -1n : (hdr & 255n));
      const fty = ((sub === 152n) ? "i64" : ((sub === 120n) ? "f64" : null));
      const nf = (
        ((!(sz === null)) && (sz >= 24n) && (al_mod(al_wrap((sz - 16n)), 8n) === 0n))
          ? al_wrap(al_div(al_wrap((sz - 16n)), 8n))
          : -1n
      );
      if (((nf < 1n) ||
        (nf > 4n) ||
        (fty === null) ||
        (!(xaAirIpaGetCnt(useCnt, pnm) === al_wrap((nf + 2n)))))) {
        return null;
      } else {
        const sr = xaAirIpaScanRawStores(insts, al_wrap((aidx + 1n)), tagIdx, pnm, nf, fty, fn, null, new Map(), mapPut(mapPut(new Map(), aidx, true), tagIdx, true), 0n);
        if ((sr === null)) {
          return null;
        } else {
          return [
            sym("raw"),
            xaAirIpaSlotsList(nth(1n, sr), 0n, nf, null),
            fty,
            [sz, hdr, nth(0n, sr)],
            null,
            nth(2n, sr)
          ];
        }
      }
    }
  }
}

/** True when `ops` are exactly `(var p)` of the parameters `ps`, in order. */
export function xaAirIpaOpsAreParamsP(ops: unknown, ps: unknown): unknown {
  if (((ops === null) && (ps === null))) {
    return true;
  } else if (((ops === null) || (ps === null))) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("var")) &&
    al_equal(xaAirVOpArg1(head(ops)), xaAirVParamName(head(ps))))) {
    return xaAirIpaOpsAreParamsP(tail(ops), tail(ps));
  } else {
    return null;
  }
}

/**
 * Return-join role of block `b` for `n` return slots: `t` for a root (an instruction-free, non-entry, non-handler block
 * of `n` parameters whose `ret` returns exactly them), the parent block name for an inner join (one that `jump`s
 * exactly its parameters to another block), or nil.
 */
export function xaAirIpaRjRole(blk: unknown, b: bigint, n: bigint): unknown {
  const term = xaAirBlkTerm(blk);
  const op = ((term === null) ? "" : al_str(xaAirTermOp(term)));
  const ps = xaAirBlkParams(blk);
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  if (((b === 0n) ||
    (al_len(xaAirBlkInsts(blk)) > 0n) ||
    (!(xaListLen(ps) === n)) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) {
    return null;
  } else if (al_equal(op, "ret")) {
    if (al_truthy(xaAirIpaOpsAreParamsP(targs, ps))) {
      return true;
    } else {
      return null;
    }
  } else if ((al_equal(op, "jump") &&
    pairp(targs) &&
    (tail(targs) === null) &&
    al_eq(xaAirVOpTag(head(targs)), sym("blk-ref")) &&
    al_truthy(xaAirIpaOpsAreParamsP(xaAirVOpArg2(head(targs)), ps)))) {
    return xaAirVOpArg1(head(targs));
  } else {
    return null;
  }
}

/**
 * Records each block-reference target of the operands `ops` of block `b` in `inc` (name -> list of `(b kind args)`,
 * `kind` 'j for a `jump` and 'o for any other terminator or instruction).
 */
export function xaAirIpaIncOps(ops: unknown, b: bigint, kind: unknown, inc: unknown): unknown {
  if ((ops === null)) {
    return inc;
  } else if (al_eq(xaAirVOpTag(head(ops)), sym("blk-ref"))) {
    const nm = xaAirVOpArg1(head(ops));
    return xaAirIpaIncOps(tail(ops), b, kind, mapPut(inc, nm, cons([b, kind, xaAirVOpArg2(head(ops))], (inc.get(nm) ?? null))));
  } else if (al_eq(xaAirVOpTag(head(ops)), sym("sw-arm"))) {
    return xaAirIpaIncOps(cons(nth(2n, head(ops)), tail(ops)), b, kind, inc);
  } else {
    return xaAirIpaIncOps(tail(ops), b, kind, inc);
  }
}

/**
 * Incoming edges of every block (`xa-air-ipa-inc-ops`); targets of instruction operands (handlers, `h.case` arms) get
 * `(-1 o nil)` edges, so they never count as return joins or single-edge blocks.
 */
export function xaAirIpaIncBlks(blocks: unknown, b: bigint, nb: bigint, inc: unknown): unknown {
  if ((b >= nb)) {
    return inc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const k = (((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "jump")) ? sym("j") : sym("o"));
    const inc1 = ((term === null) ? inc : xaAirIpaIncOps(xaAirTermArgs(term), b, k, inc));
    return xaAirIpaIncBlks(blocks, al_wrap((b + 1n)), nb, xaAirIpaIncInsts(xaAirBlkInsts(blk), 0n, inc1));
  }
}

/** Records the block-reference targets of instruction operands as `(-1 o nil)` edges. */
export function xaAirIpaIncInsts(insts: unknown, i: bigint, inc: unknown): unknown {
  if ((i >= al_len(insts))) {
    return inc;
  } else {
    return xaAirIpaIncInsts(insts, al_wrap((i + 1n)), xaAirIpaIncOps(xaAirInstArgs(al_vec_ref(insts, i)), -1n, sym("o"), inc));
  }
}

/** True when every edge of `es` comes from a `jump` terminator. */
export function xaAirIpaAllJumpsP(es: unknown): unknown {
  if ((es === null)) {
    return true;
  } else if ((!(al_eq(nth(1n, head(es)), sym("j"))))) {
    return null;
  } else {
    return xaAirIpaAllJumpsP(tail(es));
  }
}

/**
 * Candidate return joins of `blocks` from `b`: block name -> role for each block with a role whose incoming edges are
 * all `jump`s.
 */
export function xaAirIpaRjCands(blocks: unknown, b: bigint, nb: bigint, n: bigint, inc: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const role = xaAirIpaRjRole(blk, b, n);
    const es = ((role === null) ? null : (inc.get(xaAirBlkName(blk)) ?? null));
    return xaAirIpaRjCands(blocks, al_wrap((b + 1n)), nb, n, inc, (
      ((!(role === null)) && pairp(es) && al_truthy(xaAirIpaAllJumpsP(es)))
        ? mapPut(acc, xaAirBlkName(blk), role)
        : acc
    ));
  }
}

/** True when following the parent roles from join `nm` reaches a root within `fuel` steps. */
export function xaAirIpaRjRootedP(nm: unknown, cands: unknown, fuel: bigint): unknown {
  const role = (cands.get(nm) ?? null);
  if (al_eq(role, true)) {
    return true;
  } else if (((role === null) || (fuel <= 0n))) {
    return null;
  } else {
    return xaAirIpaRjRootedP(role, cands, al_wrap((fuel - 1n)));
  }
}

/** The candidate joins of `ks` whose parent chain reaches a root. */
export function xaAirIpaRjKeep(ks: unknown, cands: unknown, fuel: bigint, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaAirIpaRjKeep(tail(ks), cands, fuel, (
      al_truthy(xaAirIpaRjRootedP(head(ks), cands, fuel))
        ? mapPut(acc, head(ks), (cands.get(head(ks)) ?? null))
        : acc
    ));
  }
}

/**
 * Return sites of `blocks` from `b`: returns `(sites fwds)` with sites `(b ops)` (the block whose `ret`, or `jump` into
 * a return join of `joins`, supplies the slot operands `ops`) and fwds `(b callee args)` (a plain `tailcall` of a
 * direct callee), or nil when a path ends in any other terminator.
 */
export function xaAirIpaRetSites(blocks: unknown, b: bigint, nb: bigint, joins: unknown, sites: unknown, fwds: unknown): unknown {
  if ((b >= nb)) {
    return [sites, fwds];
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const op = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    const jP = al_bool(joins.has(xaAirBlkName(blk)));
    if ((al_equal(op, "trap") ||
      al_equal(op, "unreachable") ||
      al_equal(op, "br") ||
      al_equal(op, "switch"))) {
      return xaAirIpaRetSites(blocks, al_wrap((b + 1n)), nb, joins, sites, fwds);
    } else if (al_equal(op, "jump")) {
      const tgt = xaAirVOpArg1(head(targs));
      return xaAirIpaRetSites(blocks, al_wrap((b + 1n)), nb, joins, ((joins.has(tgt) && (!al_truthy(jP))) ? cons([b, xaAirVOpArg2(head(targs))], sites) : sites), fwds);
    } else if (al_equal(op, "ret")) {
      return xaAirIpaRetSites(blocks, al_wrap((b + 1n)), nb, joins, (al_truthy(jP) ? sites : cons([b, targs], sites)), fwds);
    } else if ((al_equal(op, "tailcall") &&
      (xaAirTermAttrs(term) === null) &&
      pairp(targs) &&
      al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")))) {
      return xaAirIpaRetSites(blocks, al_wrap((b + 1n)), nb, joins, sites, cons([b, al_str(xaAirVOpArg1(head(targs))), tail(targs)], fwds));
    } else {
      return null;
    }
  }
}

/**
 * Sole incoming argument lists: block name -> arguments, for every non-entry block of `ks` with exactly one incoming
 * terminator edge.
 */
export function xaAirIpaInc1(ks: unknown, inc: unknown, entry: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const es = (inc.get(head(ks)) ?? null);
    return xaAirIpaInc1(tail(ks), inc, entry, (
      (pairp(es) &&
        (tail(es) === null) &&
        (nth(0n, head(es)) >= 0n) &&
        (!(al_equal(head(ks), entry))))
        ? mapPut(acc, head(ks), nth(2n, head(es)))
        : acc
    ));
  }
}

/** Index of parameter `nm` in `ps`, or -1. */
export function xaAirIpaParamIdx(ps: unknown, nm: unknown, j: bigint): unknown {
  if ((ps === null)) {
    return -1n;
  } else if (al_equal(xaAirVParamName(head(ps)), nm)) {
    return j;
  } else {
    return xaAirIpaParamIdx(tail(ps), nm, al_wrap((j + 1n)));
  }
}

/** Defining instruction of variable `nm` under value table `vt` (nil for a parameter or an unknown name). */
export function xaAirIpaDefInst(nm: unknown, vt: unknown, blocks: unknown): unknown {
  const ve = (vt.get(nm) ?? null);
  if (((ve === null) ||
    (!(numberp(nth(4n, ve)))) ||
    (nth(4n, ve) < 0n) ||
    (nth(3n, ve) >= al_len(blocks)))) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, nth(3n, ve)));
    if ((nth(4n, ve) >= al_len(insts))) {
      return null;
    } else {
      return al_vec_ref(insts, nth(4n, ve));
    }
  }
}

/**
 * Operand whose value `op` carries: walks `h.check` / `h.refine` sources and the parameters of single-edge blocks
 * (`inc1`) for at most `fuel` steps.
 */
export function xaAirIpaResolve(op: unknown, vt: unknown, blocks: unknown, inc1: unknown, fuel: bigint): unknown {
  if (((fuel <= 0n) || (!(al_eq(xaAirVOpTag(op), sym("var")))))) {
    return op;
  } else {
    const nm = xaAirVOpArg1(op);
    const ve = (vt.get(nm) ?? null);
    const dop = ((ve === null) ? "" : nth(5n, ve));
    if (al_equal(dop, "param")) {
      const blk = al_vec_ref(blocks, nth(3n, ve));
      const args = (inc1.get(xaAirBlkName(blk)) ?? null);
      const j = ((args === null) ? -1n : xaAirIpaParamIdx(xaAirBlkParams(blk), nm, 0n));
      if (((j < 0n) || (j >= xaListLen(args)))) {
        return op;
      } else {
        return xaAirIpaResolve(nth(j, args), vt, blocks, inc1, al_wrap((fuel - 1n)));
      }
    } else if ((al_equal(dop, "h.check") || al_equal(dop, "h.refine"))) {
      const ins = xaAirIpaDefInst(nm, vt, blocks);
      const args = ((ins === null) ? null : xaAirInstArgs(ins));
      const src = (al_equal(dop, "h.check") ? nth(1n, args) : head(args));
      if ((src === null)) {
        return op;
      } else {
        return xaAirIpaResolve(src, vt, blocks, inc1, al_wrap((fuel - 1n)));
      }
    } else {
      return op;
    }
  }
}

/**
 * Box class of slot operand `op` (`ctx` = `(vt blocks inc1 dk use-cnt)`): 'fresh for a single-use `h.f64.box` result
 * or an `f64` runtime result that H-to-L boxes (`rt_b_f64*`, `rt_b_f32_vec*`), 'const for a single-use `f64` datum,
 * 'f64 for any other proven `f64` (a shared box or datum, parameter, or field whose box already exists), or nil.
 */
export function xaAirIpaF64Class(op: unknown, ctx: unknown): unknown {
  const r = xaAirIpaResolve(op, nth(0n, ctx), nth(1n, ctx), nth(2n, ctx), 16n);
  if ((!(al_eq(xaAirVOpTag(r), sym("var"))))) {
    return null;
  } else {
    const nm = xaAirVOpArg1(r);
    const ve = ((nth(0n, ctx)).get(nm) ?? null);
    const ins = xaAirIpaDefInst(nm, nth(0n, ctx), nth(1n, ctx));
    if ((ve === null)) {
      return null;
    } else if ((ins === null)) {
      if (al_truthy(xaAirOptHFactsSatisfyP(nth(2n, ve), "f64"))) {
        return sym("f64");
      } else {
        return null;
      }
    } else {
      const opstr = al_str(xaAirInstOp(ins));
      const args = xaAirInstArgs(ins);
      if ((!(al_truthy(xaAirSroaBxDefF64P(ins, opstr, args, nth(3n, ctx)))))) {
        return null;
      } else if ((al_equal(opstr, "h.f64.box") ||
        (al_equal(opstr, "call.rt") && al_truthy(xaAirSroaBxRawDefP(opstr, args, true))))) {
        return xaAirIpaFreshCls(op, ctx);
      } else if (al_equal(opstr, "h.const")) {
        if (al_eq(xaAirIpaFreshCls(op, ctx), sym("fresh"))) {
          return sym("const");
        } else {
          return sym("f64");
        }
      } else {
        return sym("f64");
      }
    }
  }
}

/**
 * True when an operand of box class `c` may travel as a raw `f64` lane in an aggregate record: only a fresh private
 * box (`'fresh`) may be unboxed and re-boxed without breaking `eq` identity against interned `.rodata` `f64` datums.
 */
export function xaAirIpaUnboxableP(c: unknown): unknown {
  return al_eq(c, sym("fresh"));
}

/** Constant immediate a field operand stands for (a fixnum, symbol, nil or t immediate, or the `h.const` of one), or nil. */
export function xaAirIpaConstImm(op: unknown, ctx: unknown): unknown {
  const tag = xaAirVOpTag(op);
  if ((al_eq(tag, sym("imm-sym")) || al_eq(tag, sym("imm-nil")) || al_eq(tag, sym("imm-t")))) {
    return op;
  } else if (al_eq(tag, sym("imm-i"))) {
    if ((xaAirSroaImmInt(op) === null)) {
      return null;
    } else {
      return op;
    }
  } else if (al_eq(tag, sym("var"))) {
    const ins = xaAirIpaDefInst(xaAirVOpArg1(op), nth(0n, ctx), nth(1n, ctx));
    if (((!(ins === null)) &&
      al_equal(al_str(xaAirInstOp(ins)), "h.const") &&
      pairp(xaAirInstArgs(ins)) &&
      (!(al_eq(xaAirVOpTag(head(xaAirInstArgs(ins))), sym("var")))))) {
      return xaAirIpaConstImm(head(xaAirInstArgs(ins)), ctx);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Record a site returns in its single slot: `(kind fops fty rinfo nil dels)` for an `h.cons` (`pair`), an
 * `h.vec.new` of 1..8 elements (`vec`) or a raw struct (`raw`), defined in the site block `b` and used only by the
 * site; `dels` holds the indices of its construction. Nil otherwise.
 */
export function xaAirIpaSiteRec(op: unknown, b: bigint, fn: unknown, useCnt: unknown): unknown {
  const nm = (al_eq(xaAirVOpTag(op), sym("var")) ? xaAirVOpArg1(op) : null);
  const ve = ((nm === null) ? null : (xaAirFnValtbl(fn).get(nm) ?? null));
  if (((ve === null) ||
    (!(al_equal(nth(3n, ve), b))) ||
    (!(numberp(nth(4n, ve)))) ||
    (nth(4n, ve) < 0n) ||
    (!(xaAirIpaGetCnt(useCnt, nm) === 1n)))) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(xaAirFnBlocks(fn), b));
    const didx = nth(4n, ve);
    const ins = al_vec_ref(insts, didx);
    const opstr = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const na = xaListLen(args);
    if ((al_equal(opstr, "h.cons") && (na === 2n))) {
      return [sym("pair"), args, null, null, null, mapPut(new Map(), didx, true)];
    } else if ((al_equal(opstr, "h.vec.new") && (na >= 1n) && (na <= 8n))) {
      return [sym("vec"), args, null, null, null, mapPut(new Map(), didx, true)];
    } else if (al_equal(opstr, "l.tag")) {
      return xaAirIpaMatchRawRet(insts, didx, ins, fn, useCnt);
    } else {
      return null;
    }
  }
}

/**
 * Site records of every site of `sites` (in order), or nil when one site returns no fresh record of the first one's
 * kind, arity and raw layout.
 */
export function xaAirIpaSiteRecs(sites: unknown, fn: unknown, useCnt: unknown, r0: unknown, acc: unknown): unknown {
  if ((sites === null)) {
    return reverse(acc);
  } else {
    const s = head(sites);
    const ops = nth(1n, s);
    const r = (
      (pairp(ops) && (tail(ops) === null))
        ? xaAirIpaSiteRec(head(ops), nth(0n, s), fn, useCnt)
        : null
    );
    if (((r === null) ||
      ((!(r0 === null)) &&
        (!(al_eq(nth(0n, r), nth(0n, r0)) &&
          (xaListLen(nth(1n, r)) === xaListLen(nth(1n, r0))) &&
          al_equal(nth(2n, r), nth(2n, r0)) &&
          al_equal(nth(3n, r), nth(3n, r0))))))) {
      return null;
    } else {
      return xaAirIpaSiteRecs(tail(sites), fn, useCnt, ((r0 === null) ? r : r0), cons(r, acc));
    }
  }
}

/** Field operands `k` of every site record of `recs`. */
export function xaAirIpaFieldOps(recs: unknown, k: bigint, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else {
    return xaAirIpaFieldOps(tail(recs), k, cons(nth(k, nth(1n, head(recs))), acc));
  }
}

/** True when every element of `xs` is non-nil and `equal` to `x0`. */
export function xaAirIpaAllSameP(xs: unknown, x0: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (((head(xs) === null) || (!(al_equal(head(xs), x0))))) {
    return null;
  } else {
    return xaAirIpaAllSameP(tail(xs), x0);
  }
}

/** True when no element of `xs` is nil. */
export function xaAirIpaAllSomeP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((head(xs) === null)) {
    return null;
  } else {
    return xaAirIpaAllSomeP(tail(xs));
  }
}

/** Mapping over `ops`: the constant immediate of each operand (`xa-air-ipa-const-imm`). */
export function xaAirIpaMapConst(ops: unknown, ctx: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    return xaAirIpaMapConst(tail(ops), ctx, cons(xaAirIpaConstImm(head(ops), ctx), acc));
  }
}

/** Mapping over `ops`: `t` for each operand that may travel as a raw `f64` lane (`xa-air-ipa-unboxable-p`), else nil. */
export function xaAirIpaMapF64(ops: unknown, ctx: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    return xaAirIpaMapF64(tail(ops), ctx, cons(xaAirIpaUnboxableP(xaAirIpaF64Class(head(ops), ctx)), acc));
  }
}

/**
 * Tags (`tags`, one per site) whose sites hold an unboxable `f64` (`fs`) when the tags decide the class consistently:
 * returns `(ftags . ok)`.
 */
export function xaAirIpaMixTags(tags: unknown, fs: unknown, ftags: unknown, vtags: unknown): unknown {
  if ((tags === null)) {
    return cons(ftags, true);
  } else if ((!(head(fs) === null))) {
    if (al_truthy(xaAirVInListP(head(tags), vtags))) {
      return cons(null, null);
    } else {
      return xaAirIpaMixTags(tail(tags), tail(fs), (al_truthy(xaAirVInListP(head(tags), ftags)) ? ftags : cons(head(tags), ftags)), vtags);
    }
  } else {
    if (al_truthy(xaAirVInListP(head(tags), ftags))) {
      return cons(null, null);
    } else {
      return xaAirIpaMixTags(tail(tags), tail(fs), ftags, (al_truthy(xaAirVInListP(head(tags), vtags)) ? vtags : cons(head(tags), vtags)));
    }
  }
}

/**
 * Class of field `k` of record kind `kind` over the site operands `ops` (`tags` = the per-site constant tags of field
 * 0, or nil when one is not constant).
 */
export function xaAirIpaFieldCls(kind: unknown, k: bigint, fty: unknown, ops: unknown, tags: unknown, ctx: unknown): unknown {
  if (al_eq(kind, sym("raw"))) {
    if (al_equal(fty, "i64")) {
      return [sym("i64")];
    } else {
      return [sym("rf64")];
    }
  } else {
    const cs = xaAirIpaMapConst(ops, ctx, null);
    const fs = xaAirIpaMapF64(ops, ctx, null);
    if (al_truthy(xaAirIpaAllSameP(cs, head(cs)))) {
      return [sym("const"), head(cs)];
    } else if (al_truthy(xaAirIpaAllSomeP(fs))) {
      return [sym("f64")];
    } else if ((al_eq(kind, sym("vec")) &&
      (k > 0n) &&
      al_truthy(xaAirIpaAllSomeP(tags)) &&
      (!(al_truthy(xaAirIpaAllSameP(tags, head(tags))))))) {
      const mt = xaAirIpaMixTags(tags, fs, null, null);
      if ((al_truthy(tail(mt)) && pairp(head(mt)))) {
        return [sym("mix"), head(mt)];
      } else {
        return [sym("val")];
      }
    } else {
      return [sym("val")];
    }
  }
}

/** Classes of fields `k..nf-1` of the site records `recs`. */
export function xaAirIpaFieldsCls(recs: unknown, kind: unknown, k: bigint, nf: bigint, fty: unknown, tags: unknown, ctx: unknown, acc: unknown): unknown {
  if ((k >= nf)) {
    return reverse(acc);
  } else {
    return xaAirIpaFieldsCls(recs, kind, al_wrap((k + 1n)), nf, fty, tags, ctx, cons(xaAirIpaFieldCls(kind, k, fty, xaAirIpaFieldOps(recs, k, null), tags, ctx), acc));
  }
}

/** Distinct elements of `xs` in first-seen order. */
export function xaAirIpaDistinct(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_truthy(xaAirVInListP(head(xs), acc))) {
    return xaAirIpaDistinct(tail(xs), acc);
  } else {
    return xaAirIpaDistinct(tail(xs), cons(head(xs), acc));
  }
}

/** True when some field class of `fcls` is `mix`. */
export function xaAirIpaHasMixP(fcls: unknown): unknown {
  if ((fcls === null)) {
    return null;
  } else if (al_eq(head(head(fcls)), sym("mix"))) {
    return true;
  } else {
    return xaAirIpaHasMixP(tail(fcls));
  }
}

/** Return lane types of a spec: one per `val` / `f64` / `i64` / `rf64` lane, two for `mix`, none for `const`. */
export function xaAirIpaSpecRets(sp: unknown): unknown {
  if (al_eq(head(sp), sym("mv"))) {
    return xaAirIpaMvRets(nth(1n, sp), null);
  } else {
    return xaAirIpaAggRets(nth(3n, sp), null);
  }
}

/** Lane types of `mv` slot classes. */
export function xaAirIpaMvRets(cls: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return reverse(acc);
  } else {
    return xaAirIpaMvRets(tail(cls), cons((al_eq(head(cls), sym("f64")) ? "f64" : "val"), acc));
  }
}

/** Lane types of aggregate field classes. */
export function xaAirIpaAggRets(fcls: unknown, acc: unknown): unknown {
  if ((fcls === null)) {
    return reverse(acc);
  } else {
    const c = head(head(fcls));
    return xaAirIpaAggRets(tail(fcls), (al_eq(c, sym("const")) ? acc : (al_eq(c, sym("mix")) ? cons("f64", cons("val", acc)) : ((al_eq(c, sym("f64")) || al_eq(c, sym("rf64"))) ? cons("f64", acc) : (al_eq(c, sym("i64")) ? cons("i64", acc) : cons("val", acc))))));
  }
}

/** Number of lanes of type `f64` (`fp` true) or of any other type among `rets`. */
export function xaAirIpaCountLanes(rets: unknown, fp: unknown, n: bigint): unknown {
  if ((rets === null)) {
    return n;
  } else {
    return xaAirIpaCountLanes(tail(rets), fp, (al_eq(al_equal(head(rets), "f64"), fp) ? al_wrap((n + 1n)) : n));
  }
}

/**
 * True when the lanes of spec `sp` fit every target's return registers (1..4 GPR-class and 0..4 `f64` lanes; the
 * x86-64, AArch64 and wasm32 conventions all return up to 4 of each without spilling).
 */
export function xaAirIpaLanesOkP(sp: unknown): unknown {
  const rets = xaAirIpaSpecRets(sp);
  return (
    pairp(rets) &&
    (
      al_bool((xaAirIpaCountLanes(rets, null, 0n) <= 4n)) &&
      al_bool((xaAirIpaCountLanes(rets, true, 0n) <= 4n))
    )
  );
}

/**
 * Per-site tags `cs` when every one is a fixnum immediate (an ADT constructor tag, compared by value), else nil, so a
 * `mix` field never has to tell two spellings of one symbol apart.
 */
export function xaAirIpaFixTags(cs: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return reverse(acc);
  } else if ((!(al_eq(xaAirVOpTag(head(cs)), sym("imm-i"))))) {
    return null;
  } else {
    return xaAirIpaFixTags(tail(cs), cons(head(cs), acc));
  }
}

/** Aggregate spec of the site records `recs`, or nil (more than 4 tags, or no lane to return). */
export function xaAirIpaAggSpec(recs: unknown, ctx: unknown): unknown {
  const r0 = head(recs);
  const kind = nth(0n, r0);
  const nf = xaListLen(nth(1n, r0));
  const tags = (
    al_eq(kind, sym("vec"))
      ? xaAirIpaFixTags(xaAirIpaMapConst(xaAirIpaFieldOps(recs, 0n, null), ctx, null), null)
      : null
  );
  const fcls = xaAirIpaFieldsCls(recs, kind, 0n, nf, nth(2n, r0), tags, ctx, null);
  const dtags = (al_truthy(xaAirIpaHasMixP(fcls)) ? xaAirIpaDistinct(tags, null) : null);
  const sp = [sym("agg"), kind, nf, fcls, nth(3n, r0), dtags];
  if (((xaListLen(dtags) > 4n) || (!al_truthy(xaAirIpaLanesOkP(sp))))) {
    return null;
  } else {
    return sp;
  }
}

/** Slot classes of an `mv` spec over `sites` from slot `j`: 'f64 when every site's operand is a fresh box. */
export function xaAirIpaMvCls(sites: unknown, j: bigint, n: bigint, ctx: unknown, acc: unknown): unknown {
  if ((j >= n)) {
    return reverse(acc);
  } else {
    return xaAirIpaMvCls(sites, al_wrap((j + 1n)), n, ctx, cons((al_truthy(xaAirIpaSitesFreshP(sites, j, ctx)) ? sym("f64") : sym("val")), acc));
  }
}

/** True when slot `j` of every site of `sites` is a fresh `f64` box. */
export function xaAirIpaSitesFreshP(sites: unknown, j: bigint, ctx: unknown): unknown {
  if ((sites === null)) {
    return true;
  } else if ((!(al_eq(xaAirIpaF64Class(nth(j, nth(1n, head(sites))), ctx), sym("fresh"))))) {
    return null;
  } else {
    return xaAirIpaSitesFreshP(tail(sites), j, ctx);
  }
}

/** True when every site of `sites` supplies exactly `n` operands. */
export function xaAirIpaSitesArityP(sites: unknown, n: bigint): unknown {
  if ((sites === null)) {
    return true;
  } else if ((!(xaListLen(nth(1n, head(sites))) === n))) {
    return null;
  } else {
    return xaAirIpaSitesArityP(tail(sites), n);
  }
}

/**
 * Spec of the local return sites `sites` of a function with `n` slots: an aggregate spec when `n` = 1 and every site
 * returns a fresh record, else an `mv` spec when some slot unboxes; nil otherwise.
 */
export function xaAirIpaSitesSpec(sites: unknown, n: bigint, fn: unknown, useCnt: unknown, ctx: unknown): unknown {
  if ((!(al_truthy(xaAirIpaSitesArityP(sites, n))))) {
    return null;
  } else {
    const recs = ((n === 1n) ? xaAirIpaSiteRecs(sites, fn, useCnt, null, null) : null);
    if (pairp(recs)) {
      return xaAirIpaAggSpec(recs, ctx);
    } else {
      const cls = xaAirIpaMvCls(sites, 0n, n, ctx, null);
      const sp = [sym("mv"), cls];
      if ((al_truthy(xaAirVInListP(sym("f64"), cls)) && al_truthy(xaAirIpaLanesOkP(sp)))) {
        return sp;
      } else {
        return null;
      }
    }
  }
}

/**
 * Local return analysis of `fn`: `(sites fwds joins spec ctx use-cnt)` (`spec` from the local sites alone, nil when they
 * do not agree on one), or nil when `fn` returns a non-`val` slot, holds a handler, exceeds 600 instructions or ends a
 * path in an unsupported terminator.
 */
export function xaAirIpaRetLocal(fn: unknown, dk: unknown): unknown {
  const rets = xaAirFnRets(fn);
  if (((rets === null) ||
    (!al_truthy(xaAirIpaAllValP(rets))) ||
    (xaListLen(rets) > 4n) ||
    (!(al_truthy(xaAirIpaCalleeOkP(fn, 600n)))))) {
    return null;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const n = xaListLen(rets);
    const inc = xaAirIpaIncBlks(blocks, 0n, nb, new Map());
    const rc = xaAirIpaRjCands(blocks, 0n, nb, n, inc, new Map());
    const joins = xaAirIpaRjKeep(mapKeys(rc), rc, al_wrap((al_len(rc) + 1n)), new Map());
    const sf = xaAirIpaRetSites(blocks, 0n, nb, joins, null, null);
    if (((sf === null) || ((nth(0n, sf) === null) && (nth(1n, sf) === null)))) {
      return null;
    } else {
      const vt = xaAirFnValtbl(fn);
      const useCnt = xaAirOptCountUsesBlks(blocks, 0n, nb, new Map());
      const ctx = [
        vt,
        blocks,
        xaAirIpaInc1(mapKeys(inc), inc, xaAirBlkName(al_vec_ref(blocks, 0n)), new Map()),
        dk,
        useCnt
      ];
      const sp = ((nth(0n, sf) === null) ? null : xaAirIpaSitesSpec(nth(0n, sf), n, fn, useCnt, ctx));
      return [nth(0n, sf), nth(1n, sf), joins, sp, ctx, useCnt];
    }
  }
}

/** True when every type of `tys` is `val`. */
export function xaAirIpaAllValP(tys: unknown): unknown {
  if ((tys === null)) {
    return true;
  } else if ((!(al_equal(al_str(head(tys)), "val")))) {
    return null;
  } else {
    return xaAirIpaAllValP(tail(tys));
  }
}

/**
 * Spec of a function from its local analysis `lc` and the specs `specs` known so far: 'pending while a forwarding
 * target is unresolved, 'none when no spec exists, else the spec its own sites and every target agree on.
 */
export function xaAirIpaFnSpec(nm: unknown, lc: unknown, specs: unknown, fm: unknown, lcs: unknown): unknown {
  const fw = xaAirIpaFwdSpec(nth(1n, lc), nm, specs, fm, lcs, null);
  const own = nth(3n, lc);
  if (al_eq(fw, sym("none"))) {
    return sym("none");
  } else if (al_eq(fw, sym("pending"))) {
    return sym("pending");
  } else if ((fw === null)) {
    if ((own === null)) {
      return sym("none");
    } else {
      return own;
    }
  } else if ((nth(0n, lc) === null)) {
    return fw;
  } else if (al_equal(own, fw)) {
    return fw;
  } else {
    return sym("none");
  }
}

/**
 * Common spec of the forwarding sites `fwds` of function `nm` (self-forwards skipped): nil without other targets,
 * 'pending while one is unknown, 'none when one disagrees or is ineligible, else the spec.
 */
export function xaAirIpaFwdSpec(fwds: unknown, nm: unknown, specs: unknown, fm: unknown, lcs: unknown, acc: unknown): unknown {
  if ((fwds === null)) {
    return acc;
  } else {
    const g = nth(1n, head(fwds));
    const gs = (specs.get(g) ?? null);
    const gfn = (fm.get(g) ?? null);
    if (al_equal(g, nm)) {
      return xaAirIpaFwdSpec(tail(fwds), nm, specs, fm, lcs, acc);
    } else if (((gfn === null) ||
      ((lcs.get(g) ?? null) === null) ||
      al_eq(gs, sym("none")) ||
      (!(al_equal(xaAirFnRets(gfn), xaAirFnRets((fm.get(nm) ?? null))))) ||
      (!(al_truthy(xaAirOptHInlineArgsMatchP(
        nth(2n, head(fwds)),
        xaAirFnParams(gfn),
        xaAirFnValtbl((fm.get(nm) ?? null))
      )))))) {
      return sym("none");
    } else if (((gs === null) || al_eq(gs, sym("pending")))) {
      return sym("pending");
    } else if (((!(acc === null)) && (!(al_equal(acc, gs))))) {
      return sym("none");
    } else {
      return xaAirIpaFwdSpec(tail(fwds), nm, specs, fm, lcs, gs);
    }
  }
}

/** Direct callees named by `call` instructions of the `loop-opt` functions of `fs` (the only sites Pass B rewrites). */
export function xaAirIpaCalledNames(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return acc;
  } else {
    const fn = head(fs);
    return xaAirIpaCalledNames(tail(fs), (
      al_truthy(xaAirIpaLoopOptP(fn))
        ? xaAirIpaCalledBlks(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)), acc)
        : acc
    ));
  }
}

/** Adds the direct `call` callees of `blocks` from `b` to the set `acc`. */
export function xaAirIpaCalledBlks(blocks: unknown, b: bigint, nb: bigint, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirIpaCalledBlks(blocks, al_wrap((b + 1n)), nb, xaAirIpaCalledInsts(insts, 0n, al_len(insts), acc));
  }
}

/** Adds the direct `call` callees of `insts` from `i` to the set `acc`. */
export function xaAirIpaCalledInsts(insts: unknown, i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const args = xaAirInstArgs(ins);
    return xaAirIpaCalledInsts(insts, al_wrap((i + 1n)), n, (
      (al_equal(al_str(xaAirInstOp(ins)), "call") &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
        ? mapPut(acc, al_str(xaAirVOpArg1(head(args))), true)
        : acc
    ));
  }
}

/**
 * Local analyses of the functions named in `work` and, transitively, of their forwarding targets: name -> analysis
 * (absent when ineligible). `seen` bounds the walk.
 */
export function xaAirIpaRetLocals(work: unknown, fm: unknown, dk: unknown, seen: unknown, acc: unknown): unknown {
  if ((work === null)) {
    return acc;
  } else if (seen.has(head(work))) {
    return xaAirIpaRetLocals(tail(work), fm, dk, seen, acc);
  } else {
    const nm = head(work);
    const fn = (fm.get(nm) ?? null);
    const lc = ((fn === null) ? null : xaAirIpaRetLocal(fn, dk));
    return xaAirIpaRetLocals(((lc === null) ? tail(work) : xaAirIpaFwdNames(nth(1n, lc), tail(work))), fm, dk, mapPut(seen, nm, true), ((lc === null) ? acc : mapPut(acc, nm, lc)));
  }
}

/** Pushes the forwarding target names of `fwds` onto `work`. */
export function xaAirIpaFwdNames(fwds: unknown, work: unknown): unknown {
  if ((fwds === null)) {
    return work;
  } else {
    return xaAirIpaFwdNames(tail(fwds), cons(nth(1n, head(fwds)), work));
  }
}

/** One resolution round over `ks`: records every spec or 'none that can now be decided. Returns `(specs . changed)`. */
export function xaAirIpaSpecRound(ks: unknown, lcs: unknown, specs: unknown, fm: unknown, chg: unknown): unknown {
  if ((ks === null)) {
    return cons(specs, chg);
  } else {
    const nm = head(ks);
    const cur = (specs.get(nm) ?? null);
    if (((!(cur === null)) && (!(al_eq(cur, sym("pending")))))) {
      return xaAirIpaSpecRound(tail(ks), lcs, specs, fm, chg);
    } else {
      const sp = xaAirIpaFnSpec(nm, (lcs.get(nm) ?? null), specs, fm, lcs);
      return xaAirIpaSpecRound(tail(ks), lcs, mapPut(specs, nm, sp), fm, (al_truthy(chg) ? chg : al_bool((!(al_equal(sp, cur))))));
    }
  }
}

/** Specs of every analyzed function: rounds until stable (bounded by `fuel`); a still-pending forwarder gets 'none. */
export function xaAirIpaSpecFix(ks: unknown, lcs: unknown, specs: unknown, fm: unknown, fuel: bigint): unknown {
  const r = xaAirIpaSpecRound(ks, lcs, specs, fm, null);
  if ((al_truthy(tail(r)) && (fuel > 0n))) {
    return xaAirIpaSpecFix(ks, lcs, head(r), fm, al_wrap((fuel - 1n)));
  } else {
    return xaAirIpaSpecSettle(ks, head(r));
  }
}

/** Replaces every 'pending spec of `ks` by 'none. */
export function xaAirIpaSpecSettle(ks: unknown, specs: unknown): unknown {
  if ((ks === null)) {
    return specs;
  } else if (al_eq((specs.get(head(ks)) ?? null), sym("pending"))) {
    return xaAirIpaSpecSettle(tail(ks), mapPut(specs, head(ks), sym("none")));
  } else {
    return xaAirIpaSpecSettle(tail(ks), specs);
  }
}

/** Fresh SSA name `base` + n in neither `vt` nor `taken`; returns `(name . taken2)`. */
export function xaAirIpaFresh(base: unknown, vt: unknown, taken: unknown): unknown {
  const nm = xaAirOptLicmFresh(base, "", 0n, vt, taken);
  return cons(nm, mapPut(taken, nm, true));
}

/** Unboxes operand `op` into a fresh `f64` lane. Returns `(lane-op insts-rev taken)`. */
export function xaAirIpaUnboxLane(op: unknown, src: unknown, vt: unknown, taken: unknown, acc: unknown): unknown {
  const fr = xaAirIpaFresh("ipa_u", vt, taken);
  return [
    [sym("var"), head(fr)],
    cons(xaAirMkInst([[head(fr), "f64"]], "h.f64.unbox", [op], null, src, null), acc),
    tail(fr)
  ];
}

/**
 * Materializes a raw `0.0` lane (the unused `f64` lane of a `mix` field holding a `val`). Returns `(lane-op insts-rev
 * taken)`.
 */
export function xaAirIpaZeroLane(src: unknown, vt: unknown, taken: unknown, acc: unknown): unknown {
  const fr = xaAirIpaFresh("ipa_z", vt, taken);
  return [
    [sym("var"), head(fr)],
    cons(
      xaAirMkInst(
        [[head(fr), "f64"]],
        "l.bitcast",
        [[sym("imm-type"), "f64"], [sym("imm-i"), 0n]],
        null,
        src,
        null
      ),
      acc
    ),
    tail(fr)
  ];
}

/** Lanes of an `mv` site: slot operands `ops` under classes `cls`. Returns `(lanes-rev insts-rev taken)`. */
export function xaAirIpaMvLanes(cls: unknown, ops: unknown, src: unknown, vt: unknown, taken: unknown, lanes: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return [lanes, acc, taken];
  } else if (al_eq(head(cls), sym("f64"))) {
    const u = xaAirIpaUnboxLane(head(ops), src, vt, taken, acc);
    return xaAirIpaMvLanes(tail(cls), tail(ops), src, vt, nth(2n, u), cons(nth(0n, u), lanes), nth(1n, u));
  } else {
    return xaAirIpaMvLanes(tail(cls), tail(ops), src, vt, taken, cons(head(ops), lanes), acc);
  }
}

/**
 * Lanes of an aggregate site: the field operands `fops` under the field classes `fcls` (`ctx` decides each `mix`
 * operand's lane). Returns `(lanes-rev insts-rev taken)`.
 */
export function xaAirIpaAggLanes(fcls: unknown, fops: unknown, ctx: unknown, src: unknown, vt: unknown, taken: unknown, lanes: unknown, acc: unknown): unknown {
  if ((fcls === null)) {
    return [lanes, acc, taken];
  } else {
    const c = head(head(fcls));
    const o = head(fops);
    if (al_eq(c, sym("const"))) {
      return xaAirIpaAggLanes(tail(fcls), tail(fops), ctx, src, vt, taken, lanes, acc);
    } else if (al_eq(c, sym("f64"))) {
      const u = xaAirIpaUnboxLane(o, src, vt, taken, acc);
      return xaAirIpaAggLanes(tail(fcls), tail(fops), ctx, src, vt, nth(2n, u), cons(nth(0n, u), lanes), nth(1n, u));
    } else if (al_eq(c, sym("mix"))) {
      if ((!(al_truthy(xaAirIpaUnboxableP(xaAirIpaF64Class(o, ctx)))))) {
        const z = xaAirIpaZeroLane(src, vt, taken, acc);
        return xaAirIpaAggLanes(tail(fcls), tail(fops), ctx, src, vt, nth(2n, z), cons(nth(0n, z), cons(o, lanes)), nth(1n, z));
      } else {
        const u = xaAirIpaUnboxLane(o, src, vt, taken, acc);
        return xaAirIpaAggLanes(tail(fcls), tail(fops), ctx, src, vt, nth(2n, u), cons(nth(0n, u), cons([sym("imm-nil")], lanes)), nth(1n, u));
      }
    } else {
      return xaAirIpaAggLanes(tail(fcls), tail(fops), ctx, src, vt, taken, cons(o, lanes), acc);
    }
  }
}

/**
 * Rewrites site block `blk` (index `b`, slot operands `ops`) of the clone: the record construction is dropped and its
 * terminator returns or forwards the lanes of spec `sp`. Returns `(block . taken)`.
 */
export function xaAirIpaCloneSite(blk: unknown, b: bigint, ops: unknown, sp: unknown, lc: unknown, fn: unknown, taken: unknown): unknown {
  const vt = xaAirFnValtbl(fn);
  const term = xaAirBlkTerm(blk);
  const src = xaAirTermSrc(term);
  const aggP = al_eq(head(sp), sym("agg"));
  const rec = (al_truthy(aggP) ? xaAirIpaSiteRec(head(ops), b, fn, nth(5n, lc)) : null);
  const lr = (
    al_truthy(aggP)
      ? xaAirIpaAggLanes(nth(3n, sp), nth(1n, rec), nth(4n, lc), src, vt, taken, null, null)
      : xaAirIpaMvLanes(nth(1n, sp), ops, src, vt, taken, null, null)
  );
  const insts = xaAirBlkInsts(blk);
  const kept = (al_truthy(aggP) ? xaAirIpaDropInstIdxs(insts, 0n, al_len(insts), nth(5n, rec), null) : insts);
  const ninsts = xaAirListToVec(xaAppendFast(xaAirOptLicmVecToList(kept, al_wrap((al_len(kept) - 1n)), null), reverse(nth(1n, lr))));
  const lanes = reverse(nth(0n, lr));
  const targs = xaAirTermArgs(term);
  const nterm = (
    al_equal(al_str(xaAirTermOp(term)), "ret")
      ? xaAirMkTerm("ret", lanes, src, null)
      : xaAirMkTerm("jump", [[sym("blk-ref"), xaAirVOpArg1(head(targs)), lanes]], src, null)
  );
  return cons(
    xaAirMkBlk(
      xaAirBlkId(blk),
      xaAirBlkName(blk),
      xaAirBlkParams(blk),
      ninsts,
      nterm,
      xaAirBlkAttrs(blk)
    ),
    nth(2n, lr)
  );
}

/** Fresh return-join parameters for the lane types `tys`. Returns `(params vars taken)`. */
export function xaAirIpaJoinParams(tys: unknown, vt: unknown, taken: unknown, ps: unknown, vs: unknown): unknown {
  if ((tys === null)) {
    return [reverse(ps), reverse(vs), taken];
  } else {
    const fr = xaAirIpaFresh("ipa_j", vt, taken);
    return xaAirIpaJoinParams(tail(tys), vt, tail(fr), cons([head(fr), head(tys)], ps), cons([sym("var"), head(fr)], vs));
  }
}

/** Rewrites return join `blk` (role `role`) of the clone to carry the lanes `tys`. Returns `(block . taken)`. */
export function xaAirIpaCloneJoin(blk: unknown, role: unknown, tys: unknown, vt: unknown, taken: unknown): unknown {
  const jp = xaAirIpaJoinParams(tys, vt, taken, null, null);
  const src = xaAirTermSrc(xaAirBlkTerm(blk));
  const nterm = (
    al_eq(role, true)
      ? xaAirMkTerm("ret", nth(1n, jp), src, null)
      : xaAirMkTerm("jump", [[sym("blk-ref"), role, nth(1n, jp)]], src, null)
  );
  return cons(
    xaAirMkBlk(
      xaAirBlkId(blk),
      xaAirBlkName(blk),
      nth(0n, jp),
      xaAirBlkInsts(blk),
      nterm,
      xaAirBlkAttrs(blk)
    ),
    nth(2n, jp)
  );
}

/** Map of the blocks of `xs` (`(b ...)` records) by block index. */
export function xaAirIpaByBlk(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirIpaByBlk(tail(xs), mapPut(acc, nth(0n, head(xs)), head(xs)));
  }
}

/**
 * Rewrites every block of `fn` from `b` for its clone: sites (`sm`), return joins (`joins`) and forwarding tail calls
 * (`fwm`, retargeted through `names`). Returns the block list (reversed in `acc`).
 */
export function xaAirIpaCloneBlks(blocks: unknown, b: bigint, nb: bigint, fn: unknown, sp: unknown, lc: unknown, sm: unknown, fwm: unknown, names: unknown, tys: unknown, taken: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const site = (sm.get(b) ?? null);
    const fwd = (fwm.get(b) ?? null);
    const role = ((nth(2n, lc)).get(xaAirBlkName(blk)) ?? null);
    const r = ((!(site === null)) ? xaAirIpaCloneSite(blk, b, nth(1n, site), sp, lc, fn, taken) : ((!(role === null)) ? xaAirIpaCloneJoin(blk, role, tys, xaAirFnValtbl(fn), taken) : ((!(fwd === null)) ? (() => {
      const t0 = xaAirBlkTerm(blk);
      return cons(
        xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          xaAirBlkInsts(blk),
          xaAirMkTerm(
            "tailcall",
            cons([sym("imm-sym"), (names.get(nth(1n, fwd)) ?? null)], nth(2n, fwd)),
            xaAirTermSrc(t0),
            null
          ),
          xaAirBlkAttrs(blk)
        ),
        taken
      );
    })() : cons(blk, taken))));
    return xaAirIpaCloneBlks(blocks, al_wrap((b + 1n)), nb, fn, sp, lc, sm, fwm, names, tys, tail(r), cons(head(r), acc));
  }
}

/**
 * Clones `fn` (local analysis `lc`, spec `sp`) into `new-name` returning the lanes of `sp`; forwarding tail calls
 * target the clones named in `names` (original name -> clone name).
 */
export function xaAirIpaRetClone(fn: unknown, newName: unknown, sp: unknown, lc: unknown, names: unknown, callerAttrs: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const tys = xaAirIpaSpecRets(sp);
  const nblks = xaAirIpaCloneBlks(blocks, 0n, al_len(blocks), fn, sp, lc, xaAirIpaByBlk(nth(0n, lc), new Map()), xaAirIpaByBlk(nth(1n, lc), new Map()), names, tys, new Map(), null);
  const nattrs = xaAirIpaCloneAttrs(xaAirFnAttrs(fn), callerAttrs, xaAirIpaOriginName(fn));
  return xaAirOptRebuildFn(
    xaAirMkFn(
      newName,
      xaAirFnParams(fn),
      tys,
      (
        al_truthy(xaAirIpaSpecUnboxP(sp))
          ? (xaAirFnEffects(fn) | xaAirEffBit("trap"))
          : xaAirFnEffects(fn)
      ),
      xaAirFnCaps(fn),
      nblks,
      new Map(),
      null,
      new Map(),
      nattrs
    ),
    nblks
  );
}

/**
 * True when a clone under spec `sp` unboxes a site value into an `f64` lane (`h.f64.unbox`, which carries the trap
 * effect): an `f64` slot of an `mv` spec, or an `f64` or `mix` field of an aggregate one.
 */
export function xaAirIpaSpecUnboxP(sp: unknown): unknown {
  if (al_eq(head(sp), sym("mv"))) {
    return al_bool((!(xaAirIpaMemqSym(sym("f64"), nth(1n, sp)) === null)));
  } else {
    return xaAirIpaFclsUnboxP(nth(3n, sp));
  }
}

/** True when a field class of `fcls` is `f64` or `mix`. */
export function xaAirIpaFclsUnboxP(fcls: unknown): unknown {
  if ((fcls === null)) {
    return null;
  } else if ((al_eq(head(head(fcls)), sym("f64")) || al_eq(head(head(fcls)), sym("mix")))) {
    return true;
  } else {
    return xaAirIpaFclsUnboxP(tail(fcls));
  }
}

/** Tail of `xs` starting at the symbol `x`, or nil. */
export function xaAirIpaMemqSym(x: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_eq(head(xs), x)) {
    return xs;
  } else {
    return xaAirIpaMemqSym(x, tail(xs));
  }
}

/** Drops instruction indices in `dels` from `insts`. */
export function xaAirIpaDropInstIdxs(insts: unknown, i: bigint, n: bigint, dels: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirIpaDropInstIdxs(insts, al_wrap((i + 1n)), n, dels, (dels.has(i) ? acc : cons(al_vec_ref(insts, i), acc)));
  }
}

/** Names of `fs` not yet cloned (`rc`) plus, transitively, their forwarding targets, in discovery order. */
export function xaAirIpaCloneClosure(work: unknown, lcs: unknown, rc: unknown, seen: unknown, acc: unknown): unknown {
  if ((work === null)) {
    return reverse(acc);
  } else if ((seen.has(head(work)) || rc.has(head(work)))) {
    return xaAirIpaCloneClosure(tail(work), lcs, rc, seen, acc);
  } else {
    const lc = (lcs.get(head(work)) ?? null);
    return xaAirIpaCloneClosure(xaAirIpaFwdNames(nth(1n, lc), tail(work)), lcs, rc, mapPut(seen, head(work), true), cons(head(work), acc));
  }
}

/** Total instruction count of the functions named by `ns`. */
export function xaAirIpaNamesInsts(ns: unknown, fm: unknown, acc: bigint): unknown {
  if ((ns === null)) {
    return acc;
  } else {
    const blks = xaAirFnBlocks((fm.get(head(ns)) ?? null));
    return xaAirIpaNamesInsts(tail(ns), fm, al_wrap((acc + xaAirOptHInlineCountInstsBlks(blks, 0n, al_len(blks), 0n))));
  }
}

/** Allocates a fresh clone name for each of `ns`. Returns `(names . next-id)`. */
export function xaAirIpaAllocNames(ns: unknown, fm: unknown, names: unknown, id: bigint): unknown {
  if ((ns === null)) {
    return cons(names, id);
  } else {
    const fr = xaAirIpaFreshName("ret", id, fm);
    return xaAirIpaAllocNames(tail(ns), mapPut(fm, head(fr), true), mapPut(names, head(ns), head(fr)), tail(fr));
  }
}

/** Builds the clones of `ns` under `names`, adding them to `fm` and `new-fns`. Returns `(fm . new-fns)`. */
export function xaAirIpaBuildClones(ns: unknown, st: unknown, names: unknown, callerAttrs: unknown, fm: unknown, newFns: unknown): unknown {
  if ((ns === null)) {
    return cons(fm, newFns);
  } else {
    const nm = head(ns);
    const cf = xaAirIpaRetClone(((nth(0n, st)).get(nm) ?? null), (names.get(nm) ?? null), ((nth(1n, st)).get(nm) ?? null), ((nth(7n, st)).get(nm) ?? null), names, callerAttrs);
    return xaAirIpaBuildClones(tail(ns), st, names, callerAttrs, mapPut(fm, xaAirFnName(cf), cf), cons(cf, newFns));
  }
}

/**
 * Obtains or builds the unboxed clone of `hname` (and of the forwarding targets it reaches) in state
 * `st = (fm specs rcache nclones ninsts next-id new-fns lcs)`, within 64 clones and 24000 cloned instructions per module.
 * Returns `(clone-name . st2)` or nil.
 */
export function xaAirIpaGetRetSpec(hname: unknown, callerAttrs: unknown, st: unknown): unknown {
  const hit = ((nth(2n, st)).get(hname) ?? null);
  if ((!(hit === null))) {
    return cons(hit, st);
  } else {
    const ns = xaAirIpaCloneClosure([hname], nth(7n, st), nth(2n, st), new Map(), null);
    const ni = xaAirIpaNamesInsts(ns, nth(0n, st), 0n);
    if (((al_wrap((nth(3n, st) + xaListLen(ns))) > 64n) || (al_wrap((nth(4n, st) + ni)) > 24000n))) {
      return null;
    } else {
      const an = xaAirIpaAllocNames(ns, nth(0n, st), nth(2n, st), nth(5n, st));
      const bc = xaAirIpaBuildClones(ns, st, head(an), callerAttrs, nth(0n, st), nth(6n, st));
      return cons(
        (head(an).get(hname) ?? null),
        [
          head(bc),
          nth(1n, st),
          head(an),
          al_wrap((nth(3n, st) + xaListLen(ns))),
          al_wrap((nth(4n, st) + ni)),
          tail(an),
          tail(bc),
          nth(7n, st)
        ]
      );
    }
  }
}

/** True when `nm` immediately escapes in `insts` (passed to any call or compared by `h.eq`). */
export function xaAirIpaVarEscapesInstsP(insts: unknown, i: bigint, n: bigint, vset: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    if (((al_equal(op, "call") ||
        al_equal(op, "call.u") ||
        al_equal(op, "call.rt") ||
        al_equal(op, "call.clo") ||
        al_equal(op, "h.mv.call") ||
        al_equal(op, "h.eq")) &&
      al_truthy(xaAirIpaOpsRefP(xaAirInstArgs(ins), vset)))) {
      return true;
    } else {
      return xaAirIpaVarEscapesInstsP(insts, al_wrap((i + 1n)), n, vset);
    }
  }
}

/** True when `nm` immediately escapes in non-cold `blocks` (direct `ret`, `tailcall*`, call arg, or `h.eq`). */
export function xaAirIpaVarEscapesP(blocks: unknown, b: bigint, nb: bigint, vset: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const coldP = xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold");
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    if (((!al_truthy(coldP)) &&
      (al_truthy(xaAirIpaVarEscapesInstsP(insts, 0n, al_len(insts), vset)) ||
        ((al_equal(top, "ret") ||
            al_equal(top, "tailcall") ||
            al_equal(top, "tailcall.u") ||
            al_equal(top, "tailcall.clo")) &&
          al_truthy(xaAirIpaOpsRefP(xaAirTermArgs(term), vset)))))) {
      return true;
    } else {
      return xaAirIpaVarEscapesP(blocks, al_wrap((b + 1n)), nb, vset);
    }
  }
}

/** Allocates fresh SSA destination specs `(name ty)` for each lane type in `ftys`. */
export function xaAirIpaFreshDsts(ftys: unknown, used: unknown, cnt: bigint, dsts: unknown, vars: unknown): unknown {
  if ((ftys === null)) {
    return [reverse(dsts), reverse(vars), used, cnt];
  } else {
    const fr = xaAirOptFreshVar("ipa_f", cnt, used);
    const nm = head(fr);
    const ncnt = tail(fr);
    return xaAirIpaFreshDsts(tail(ftys), mapPut(used, nm, true), ncnt, cons([nm, head(ftys)], dsts), cons([sym("var"), nm], vars));
  }
}

/**
 * Element of field class `c` rebuilt from `lanes`: a fresh `h.const` for `const`, a fresh box for `f64`, else the lane.
 * Returns `(elem lanes-rest insts-rev used cnt)`.
 */
export function xaAirIpaReconElem(c: unknown, lanes: unknown, src: unknown, used: unknown, cnt: bigint, acc: unknown): unknown {
  const k = head(c);
  if (al_eq(k, sym("const"))) {
    const fr = xaAirOptFreshVar("ipa_s", cnt, used);
    return [
      [sym("var"), head(fr)],
      lanes,
      cons(xaAirMkInst([[head(fr), "val"]], "h.const", [nth(1n, c)], null, src, null), acc),
      mapPut(used, head(fr), true),
      tail(fr)
    ];
  } else if (al_eq(k, sym("f64"))) {
    const fr = xaAirOptFreshVar("ipa_b", cnt, used);
    return [
      [sym("var"), head(fr)],
      tail(lanes),
      cons(
        xaAirMkInst([[head(fr), "val"]], "h.f64.box", [head(lanes)], [["kind", "f64"]], src, null),
        acc
      ),
      mapPut(used, head(fr), true),
      tail(fr)
    ];
  } else {
    return [head(lanes), tail(lanes), acc, used, cnt];
  }
}

/**
 * Elements of a record rebuilt from `lanes` under the field classes `fcls`; the constant `tag` of a dispatch arm (or
 * nil) decides each `mix` field. Returns `(elems insts-rev used cnt)`.
 */
export function xaAirIpaReconElems(fcls: unknown, lanes: unknown, tag: unknown, src: unknown, used: unknown, cnt: bigint, elems: unknown, acc: unknown): unknown {
  if ((fcls === null)) {
    return [reverse(elems), acc, used, cnt];
  } else {
    const c = head(fcls);
    const mixP = al_eq(head(c), sym("mix"));
    const r = ((!al_truthy(mixP)) ? xaAirIpaReconElem(c, lanes, src, used, cnt, acc) : (al_truthy(xaAirVInListP(tag, nth(1n, c))) ? xaAirIpaReconElem([sym("f64")], tail(lanes), src, used, cnt, acc) : [head(lanes), tail(tail(lanes)), acc, used, cnt]));
    return xaAirIpaReconElems(tail(fcls), nth(1n, r), tag, src, nth(3n, r), nth(4n, r), cons(nth(0n, r), elems), nth(2n, r));
  }
}

/** Emits raw struct field stores of type `fty` at offsets `16 + 8k` onto reversed `acc`. */
export function xaAirIpaEmitRawStores(fvars: unknown, pvar: unknown, k: bigint, fty: unknown, src: unknown, acc: unknown): unknown {
  if ((fvars === null)) {
    return acc;
  } else {
    return xaAirIpaEmitRawStores(tail(fvars), pvar, al_wrap((k + 1n)), fty, src, cons(
      xaAirMkInst(
        null,
        "l.store",
        [[sym("imm-type"), fty], pvar, [sym("imm-i"), al_wrap((16n + al_wrap((k * 8n))))], head(fvars)],
        null,
        src,
        null
      ),
      acc
    ));
  }
}

/**
 * Instructions (reversed onto `acc`) rebuilding record `r-dst` of aggregate spec `sp` from `elems`. Returns
 * `(insts-rev used cnt)`.
 */
export function xaAirIpaReconRec(sp: unknown, rDst: unknown, elems: unknown, src: unknown, used: unknown, cnt: bigint, acc: unknown): unknown {
  const kind = nth(1n, sp);
  if (al_eq(kind, sym("pair"))) {
    return [cons(xaAirMkInst([rDst], "h.cons", elems, null, src, null), acc), used, cnt];
  } else if (al_eq(kind, sym("vec"))) {
    return [cons(xaAirMkInst([rDst], "h.vec.new", elems, null, src, null), acc), used, cnt];
  } else {
    const ri = nth(4n, sp);
    const f1 = xaAirOptFreshVar("ipa_s", cnt, used);
    const u1 = mapPut(used, head(f1), true);
    const f2 = xaAirOptFreshVar("ipa_p", tail(f1), u1);
    const pvar = [sym("var"), head(f2)];
    const fty = (al_eq(head(head(nth(3n, sp))), sym("i64")) ? "i64" : "f64");
    const cins = xaAirMkInst([[head(f1), "val"]], "h.const", [[sym("imm-sym"), nth(2n, ri)]], null, src, null);
    const ains = xaAirMkInst(
      [[head(f2), "ptr"]],
      "l.alloc",
      [[sym("imm-i"), nth(0n, ri)], [sym("imm-i"), nth(1n, ri)]],
      null,
      src,
      null
    );
    const s0 = xaAirMkInst(
      null,
      "l.store",
      [[sym("imm-type"), "val"], pvar, [sym("imm-i"), 8n], [sym("var"), head(f1)]],
      null,
      src,
      null
    );
    const acc1 = xaAirIpaEmitRawStores(elems, pvar, 0n, fty, src, cons(s0, cons(ains, cons(cins, acc))));
    return [
      cons(xaAirMkInst([rDst], "l.tag", [pvar, [sym("imm-i"), 5n]], null, src, null), acc1),
      mapPut(u1, head(f2), true),
      tail(f2)
    ];
  }
}

/**
 * Destinations of an `mv` call (the original `dsts`, with a fresh `f64` lane for each unboxed slot) and the re-boxing
 * of those slots. Returns `(dsts insts-rev used cnt)`.
 */
export function xaAirIpaMvDsts(cls: unknown, dsts: unknown, src: unknown, used: unknown, cnt: bigint, nd: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return [reverse(nd), acc, used, cnt];
  } else if (al_eq(head(cls), sym("f64"))) {
    const fr = xaAirOptFreshVar("ipa_f", cnt, used);
    return xaAirIpaMvDsts(tail(cls), tail(dsts), src, mapPut(used, head(fr), true), tail(fr), cons([head(fr), "f64"], nd), cons(
      xaAirMkInst(
        [[xaAirVDstName(head(dsts)), "val"]],
        "h.f64.box",
        [[sym("var"), head(fr)]],
        [["kind", "f64"]],
        src,
        null
      ),
      acc
    ));
  } else {
    return xaAirIpaMvDsts(tail(cls), tail(dsts), src, used, cnt, cons(head(dsts), nd), acc);
  }
}

/**
 * Call-site entry of `ins` in caller `caller`: `(callee spec)` for a plain direct `call` of a callee with a spec other
 * than `caller` itself, whose capabilities, arguments and `val` results match, or nil.
 */
export function xaAirIpaSiteSpec(ins: unknown, caller: unknown, vt: unknown, ccaps: unknown, st: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const hname = (
    (al_equal(al_str(xaAirInstOp(ins)), "call") &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
      ? al_str(xaAirVOpArg1(head(args)))
      : null
  );
  const sp = (
    ((hname === null) || al_equal(hname, xaAirFnName(caller)))
      ? null
      : ((nth(1n, st)).get(hname) ?? null)
  );
  const hfn = (
    ((!pairp(sp)) || al_eq(sp, sym("none")) || al_eq(sp, sym("pending")))
      ? null
      : ((nth(0n, st)).get(hname) ?? null)
  );
  if (((!(hfn === null)) &&
    al_truthy(xaAirIpaCallOkP(ins, vt)) &&
    al_truthy(xaAirCapAllowedP(
      (() => {
        const c = xaAirFnCaps(hfn);
        if (numberp(c)) {
          return c;
        } else {
          return 0n;
        }
      })(),
      ccaps
    )) &&
    al_truthy(xaAirOptHInlineArgsMatchP(tail(args), xaAirFnParams(hfn), vt)) &&
    al_truthy(xaAirOptHInlineDstsMatchP(xaAirInstDsts(ins), xaAirFnRets(hfn))))) {
    return [hname, sp];
  } else {
    return null;
  }
}

/** Block under construction `(name params attrs insts-rev)` with `ins` appended. */
export function xaAirIpaRcPush(cur: unknown, ins: unknown): unknown {
  return [nth(0n, cur), nth(1n, cur), nth(2n, cur), cons(ins, nth(3n, cur))];
}

/** Block under construction with the reversed instructions `insts-rev` appended. */
export function xaAirIpaRcPushAll(cur: unknown, instsRev: unknown): unknown {
  return [nth(0n, cur), nth(1n, cur), nth(2n, cur), xaAppendFast(instsRev, nth(3n, cur))];
}

/** Finished block of `cur` ending in `term` (the rebuild renumbers ids). */
export function xaAirIpaRcClose(cur: unknown, term: unknown): unknown {
  return xaAirMkBlk(
    0n,
    nth(0n, cur),
    nth(1n, cur),
    xaAirListToVec(reverse(nth(3n, cur))),
    term,
    nth(2n, cur)
  );
}

/** Fresh block names for `k` blocks. Returns `(names used cnt)`. */
export function xaAirIpaFreshBlks(k: bigint, used: unknown, cnt: bigint, acc: unknown): unknown {
  if ((k <= 0n)) {
    return [reverse(acc), used, cnt];
  } else {
    const fr = xaAirOptFreshVar("ipa_rb", cnt, used);
    return xaAirIpaFreshBlks(al_wrap((k - 1n)), mapPut(used, head(fr), true), tail(fr), cons(head(fr), acc));
  }
}

/**
 * Dispatch arm rebuilding the `mix` record with constant `tag` from the call `lanes` (the tag lane first) and jumping
 * to `kname` with it. Returns `(block used cnt)`.
 */
export function xaAirIpaRcArm(sp: unknown, tag: unknown, lanes: unknown, aname: unknown, kname: unknown, src: unknown, attrs: unknown, used: unknown, cnt: bigint): unknown {
  const er = xaAirIpaReconElems(cons([sym("const"), tag], tail(nth(3n, sp))), tail(lanes), tag, src, used, cnt, null, null);
  const fr = xaAirOptFreshVar("ipa_r", nth(3n, er), nth(2n, er));
  const rr = xaAirIpaReconRec(sp, [head(fr), "val"], nth(0n, er), src, mapPut(nth(2n, er), head(fr), true), tail(fr), nth(1n, er));
  const term = xaAirMkTerm("jump", [[sym("blk-ref"), kname, [[sym("var"), head(fr)]]]], src, null);
  return [xaAirIpaRcClose([aname, null, attrs, nth(0n, rr)], term), nth(1n, rr), nth(2n, rr)];
}

/**
 * Test instructions (reversed onto `acc`) and branch of one dispatch step: `tag-lane == tag` goes to `then`.
 * Returns `(insts-rev term used cnt)`.
 */
export function xaAirIpaRcTest(tag: unknown, tagLane: unknown, then: unknown, els: unknown, src: unknown, used: unknown, cnt: bigint, acc: unknown): unknown {
  const f1 = xaAirOptFreshVar("ipa_k", cnt, used);
  const u1 = mapPut(used, head(f1), true);
  const f2 = xaAirOptFreshVar("ipa_q", tail(f1), u1);
  return [
    cons(
      xaAirMkInst([[head(f2), "b1"]], "h.eq", [tagLane, [sym("var"), head(f1)]], null, src, null),
      cons(xaAirMkInst([[head(f1), "val"]], "h.const", [tag], null, src, null), acc)
    ),
    xaAirMkTerm(
      "br",
      [[sym("var"), head(f2)], [sym("blk-ref"), then, null], [sym("blk-ref"), els, null]],
      src,
      null
    ),
    mapPut(u1, head(f2), true),
    tail(f2)
  ];
}

/**
 * Emits the dispatch of the remaining tags `tags` (arm names `anames`, test block names `tnames`): `cur` is closed with
 * the test of the first tag, the later tests and every arm are added to `out`. Returns `(out used cnt)`.
 */
export function xaAirIpaRcChain(sp: unknown, tags: unknown, anames: unknown, tnames: unknown, lanes: unknown, kname: unknown, cur: unknown, out: unknown, src: unknown, attrs: unknown, used: unknown, cnt: bigint): unknown {
  const ar = xaAirIpaRcArm(sp, head(tags), lanes, head(anames), kname, src, attrs, used, cnt);
  if ((tail(tags) === null)) {
    return [
      cons(
        nth(0n, ar),
        cons(
          xaAirIpaRcClose(cur, xaAirMkTerm("jump", [[sym("blk-ref"), head(anames), null]], src, null)),
          out
        )
      ),
      nth(1n, ar),
      nth(2n, ar)
    ];
  } else {
    const els = ((tail(tail(tags)) === null) ? head(tail(anames)) : head(tnames));
    const tr = xaAirIpaRcTest(head(tags), head(lanes), head(anames), els, src, nth(1n, ar), nth(2n, ar), nth(3n, cur));
    const closed = xaAirIpaRcClose([nth(0n, cur), nth(1n, cur), nth(2n, cur), nth(0n, tr)], nth(1n, tr));
    const out1 = cons(nth(0n, ar), cons(closed, out));
    if ((tail(tail(tags)) === null)) {
      const lr = xaAirIpaRcArm(sp, head(tail(tags)), lanes, head(tail(anames)), kname, src, attrs, nth(2n, tr), nth(3n, tr));
      return [cons(nth(0n, lr), out1), nth(1n, lr), nth(2n, lr)];
    } else {
      return xaAirIpaRcChain(sp, tail(tags), tail(anames), tail(tnames), lanes, kname, [head(tnames), null, attrs, null], out1, src, attrs, nth(2n, tr), nth(3n, tr));
    }
  }
}

/**
 * Rewrites call `ins` (callee `snm`, spec `sp`) onto block `cur`: an `mv` or plain aggregate site in place; a `mix`
 * site closes `cur` with its tag dispatch and continues in a fresh block taking the record. Returns
 * `(cur out used cnt)`.
 */
export function xaAirIpaRcSite(ins: unknown, snm: unknown, sp: unknown, cur: unknown, out: unknown, attrs: unknown, used: unknown, cnt: bigint): unknown {
  const dsts = xaAirInstDsts(ins);
  const src = xaAirInstSrc(ins);
  const tys = xaAirIpaSpecRets(sp);
  const cattrs = ((xaListLen(tys) >= 2n) ? [["mv-exact", true]] : null);
  const cargs = cons([sym("imm-sym"), snm], tail(xaAirInstArgs(ins)));
  if (al_eq(head(sp), sym("mv"))) {
    const md = xaAirIpaMvDsts(nth(1n, sp), dsts, src, used, cnt, null, null);
    const cins = xaAirMkInst(nth(0n, md), "call", cargs, null, src, cattrs);
    return [xaAirIpaRcPushAll(cur, xaAppendFast(nth(1n, md), [cins])), out, nth(2n, md), nth(3n, md)];
  } else {
    const fd = xaAirIpaFreshDsts(tys, used, cnt, null, null);
    const cins = xaAirMkInst(nth(0n, fd), "call", cargs, null, src, cattrs);
    const cur1 = xaAirIpaRcPush(cur, cins);
    if ((nth(5n, sp) === null)) {
      const er = xaAirIpaReconElems(nth(3n, sp), nth(1n, fd), null, src, nth(2n, fd), nth(3n, fd), null, null);
      const rr = xaAirIpaReconRec(sp, head(dsts), nth(0n, er), src, nth(2n, er), nth(3n, er), nth(1n, er));
      return [xaAirIpaRcPushAll(cur1, nth(0n, rr)), out, nth(1n, rr), nth(2n, rr)];
    } else {
      const m = xaListLen(nth(5n, sp));
      const bn = xaAirIpaFreshBlks(al_wrap((al_wrap((m + al_wrap((m - 2n)))) + 1n)), nth(2n, fd), nth(3n, fd), null);
      const names = nth(0n, bn);
      const kname = head(names);
      const anames = xaAirIpaTake(tail(names), m, null);
      const tnames = xaAirIpaDrop(tail(names), m);
      const cr = xaAirIpaRcChain(sp, nth(5n, sp), anames, tnames, nth(1n, fd), kname, cur1, out, src, attrs, nth(1n, bn), nth(2n, bn));
      return [[kname, [[xaAirVDstName(head(dsts)), "val"]], attrs, null], nth(0n, cr), nth(1n, cr), nth(2n, cr)];
    }
  }
}

/** First `k` elements of `xs`. */
export function xaAirIpaTake(xs: unknown, k: bigint, acc: unknown): unknown {
  if (((k <= 0n) || (xs === null))) {
    return reverse(acc);
  } else {
    return xaAirIpaTake(tail(xs), al_wrap((k - 1n)), cons(head(xs), acc));
  }
}

/** `xs` without its first `k` elements. */
export function xaAirIpaDrop(xs: unknown, k: bigint): unknown {
  if (((k <= 0n) || (xs === null))) {
    return xs;
  } else {
    return xaAirIpaDrop(tail(xs), al_wrap((k - 1n)));
  }
}

/**
 * True when an aggregate call site with destination record `r` may be rewritten under spec `sp` in caller context `cx`:
 * the record must not escape, and a `mix` site needs a caller whose blocks may be split.
 */
export function xaAirIpaAggSiteOkP(sp: unknown, r: unknown, cx: unknown): unknown {
  return (
    (!(al_truthy(xaAirIpaVarEscapesP(nth(2n, cx), 0n, nth(3n, cx), mapPut(new Map(), r, true)))))
      ? ((nth(5n, sp) === null) ? true : nth(5n, cx))
      : null
  );
}

/**
 * Rewrites the call sites of `insts` from `i` in the non-cold caller block `blk` (`cx` = `(caller ccaps cblocks cnb vt
 * split-ok)`): `cur` is the block being built `(name params attrs insts-rev)` and `out` the finished blocks
 * (reversed). Returns `(out st used cnt chg)`.
 */
export function xaAirIpaRcInsts(insts: unknown, i: bigint, n: bigint, blk: unknown, cx: unknown, cur: unknown, out: unknown, st: unknown, used: unknown, cnt: bigint, chg: unknown): unknown {
  if ((i >= n)) {
    return [cons(xaAirIpaRcClose(cur, xaAirBlkTerm(blk)), out), st, used, cnt, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const ss = (
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"))
        ? null
        : xaAirIpaSiteSpec(ins, nth(0n, cx), nth(4n, cx), nth(1n, cx), st)
    );
    const sp = ((ss === null) ? null : nth(1n, ss));
    const ok = (
      (!(sp === null))
        ? (
          al_eq(head(sp), sym("mv"))
            ? true
            : xaAirIpaAggSiteOkP(sp, xaAirVDstName(head(xaAirInstDsts(ins))), cx)
        )
        : null
    );
    const sr = (al_truthy(ok) ? xaAirIpaGetRetSpec(nth(0n, ss), xaAirFnAttrs(nth(0n, cx)), st) : null);
    if ((sr === null)) {
      return xaAirIpaRcInsts(insts, al_wrap((i + 1n)), n, blk, cx, xaAirIpaRcPush(cur, ins), out, st, used, cnt, chg);
    } else {
      const r = xaAirIpaRcSite(ins, head(sr), sp, cur, out, (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")) ? ["cold"] : null), used, cnt);
      return xaAirIpaRcInsts(insts, al_wrap((i + 1n)), n, blk, cx, nth(0n, r), nth(1n, r), tail(sr), nth(2n, r), nth(3n, r), true);
    }
  }
}

/** Rewrites the call sites of every block of the caller from `b`. Returns `(blocks-rev st used cnt chg)`. */
export function xaAirIpaRcBlks(blocks: unknown, b: bigint, nb: bigint, cx: unknown, st: unknown, used: unknown, cnt: bigint, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [acc, st, used, cnt, chg];
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirIpaRcInsts(insts, 0n, al_len(insts), blk, cx, [xaAirBlkName(blk), xaAirBlkParams(blk), xaAirBlkAttrs(blk), null], null, st, used, cnt, null);
    return xaAirIpaRcBlks(blocks, al_wrap((b + 1n)), nb, cx, nth(1n, r), nth(2n, r), nth(3n, r), (al_truthy(nth(4n, r)) ? xaAppendFast(nth(0n, r), acc) : cons(blk, acc)), (al_truthy(chg) ? chg : nth(4n, r)));
  }
}

/** True when a caller may have blocks split at call sites: no handler block and no catch, arena or `h.case` op. */
export function xaAirIpaSplitOkP(blocks: unknown, b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return true;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "handler"))) {
    return null;
  } else if (al_truthy(xaAirIpaRegionInstsP(xaAirBlkInsts(al_vec_ref(blocks, b)), 0n))) {
    return null;
  } else {
    return xaAirIpaSplitOkP(blocks, al_wrap((b + 1n)), nb);
  }
}

/** True when an instruction of `insts` from `i` opens or closes a catch or arena region or is an `h.case`. */
export function xaAirIpaRegionInstsP(insts: unknown, i: bigint): unknown {
  if ((i >= al_len(insts))) {
    return null;
  } else if (al_truthy((() => {
    const op = al_str(xaAirInstOp(al_vec_ref(insts, i)));
    return al_or(xaAirSroaBxRegionOpP(op), () => al_equal(op, "h.case"));
  })())) {
    return true;
  } else {
    return xaAirIpaRegionInstsP(insts, al_wrap((i + 1n)));
  }
}

/** Adds every block name of `blocks` from `b` to the name set `used`. */
export function xaAirIpaBlkNames(blocks: unknown, b: bigint, nb: bigint, used: unknown): unknown {
  if ((b >= nb)) {
    return used;
  } else {
    return xaAirIpaBlkNames(blocks, al_wrap((b + 1n)), nb, mapPut(used, xaAirBlkName(al_vec_ref(blocks, b)), true));
  }
}

/** Applies return-value rewriting to the call sites of one `-O2` (`loop-opt`) caller. */
export function xaAirIpaRetCaller(fn: unknown, st: unknown): unknown {
  if ((!al_truthy(xaAirIpaLoopOptP(fn)))) {
    return cons(fn, st);
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const vt = xaAirFnValtbl(fn);
    const ccaps = (() => {
      const c = xaAirFnCaps(fn);
      if (numberp(c)) {
        return c;
      } else {
        return 0n;
      }
    })();
    const cx = [fn, ccaps, blocks, nb, vt, xaAirIpaSplitOkP(blocks, 0n, nb)];
    const used = xaAirIpaBlkNames(blocks, 0n, nb, (mapp(vt) ? vt : new Map()));
    const r = xaAirIpaRcBlks(blocks, 0n, nb, cx, st, used, 0n, null, null);
    if (al_truthy(nth(4n, r))) {
      return cons(xaAirOptRebuildFn(fn, xaAirListToVec(reverse(nth(0n, r)))), nth(1n, r));
    } else {
      return cons(fn, nth(1n, r));
    }
  }
}

/** True when a block of `blocks` from `b` is a `loop-header` (the caller is a loop). */
export function xaAirIpaLoopFnP(blocks: unknown, b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "loop-header"))) {
    return true;
  } else {
    return xaAirIpaLoopFnP(blocks, al_wrap((b + 1n)), nb);
  }
}

/**
 * One Pass B sweep over `fs` rewriting the callers whose loop-ness is `loops` (loops first, so the module clone
 * budget goes to the call sites that repeat). Returns `(funcs st changed)`.
 */
export function xaAirIpaRetSroaLoop(fs: unknown, loops: unknown, st: unknown, acc: unknown, chg: unknown): unknown {
  if ((fs === null)) {
    return [reverse(acc), st, chg];
  } else {
    const fn = head(fs);
    const blks = xaAirFnBlocks(fn);
    const r = (
      al_eq(loops, xaAirIpaLoopFnP(blks, 0n, al_len(blks)))
        ? xaAirIpaRetCaller(fn, st)
        : cons(fn, st)
    );
    const nfn = head(r);
    return xaAirIpaRetSroaLoop(tail(fs), loops, tail(r), cons(nfn, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nfn, fn))))));
  }
}

/** True when some name of `ks` has a spec in `specs`. */
export function xaAirIpaAnySpecP(ks: unknown, specs: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (pairp((specs.get(head(ks)) ?? null))) {
    return true;
  } else {
    return xaAirIpaAnySpecP(tail(ks), specs);
  }
}

/**
 * Pass B entry point: unboxes the returns of the callees of `-O2` (`loop-opt`) callers (module data kinds
 * `data-kinds` name the `f64` literals).
 */
export function xaAirIpaRetSroa(funcs: unknown, dataKinds: unknown): unknown {
  if ((pairp(funcs) && al_truthy(xaAirVHasAttrP(xaAirFnAttrs(head(funcs)), "wasm-compact")))) {
    return funcs;
  } else {
    const fm = xaAirSroaFnMap(funcs, new Map());
    const lcs = xaAirIpaRetLocals(mapKeys(xaAirIpaCalledNames(funcs, new Map())), fm, dataKinds, new Map(), new Map());
    if ((al_len(lcs) === 0n)) {
      return funcs;
    } else {
      const specs = xaAirIpaSpecFix(mapKeys(lcs), lcs, new Map(), fm, al_wrap((al_len(lcs) + 1n)));
      if ((!(al_truthy(xaAirIpaAnySpecP(mapKeys(specs), specs))))) {
        return funcs;
      } else {
        const p1 = xaAirIpaRetSroaLoop(funcs, true, [fm, specs, new Map(), 0n, 0n, 0n, null, lcs], null, null);
        const p2 = xaAirIpaRetSroaLoop(nth(0n, p1), null, nth(1n, p1), null, null);
        const c1 = reverse(nth(6n, nth(1n, p2)));
        const st2 = xaAirIpaStNewFns(nth(1n, p2), null);
        const p3 = xaAirIpaRetSroaLoop(c1, true, st2, null, null);
        const p4 = xaAirIpaRetSroaLoop(nth(0n, p3), null, nth(1n, p3), null, null);
        if ((al_truthy(nth(2n, p1)) || al_truthy(nth(2n, p2)))) {
          return xaAppendFast(nth(0n, p2), xaAppendFast(nth(0n, p4), reverse(nth(6n, nth(1n, p4)))));
        } else {
          return funcs;
        }
      }
    }
  }
}

/** Pass B state `st` with its list of new clones replaced by `fns`. */
export function xaAirIpaStNewFns(st: unknown, fns: unknown): unknown {
  return [nth(0n, st), nth(1n, st), nth(2n, st), nth(3n, st), nth(4n, st), nth(5n, st), fns, nth(7n, st)];
}

/** Operand `op` as a comparable immediate (a fixnum, symbol, `nil` or `t`), or nil. */
export function xaAirSroaTtImm(op: unknown): unknown {
  const tag = (pairp(op) ? head(op) : null);
  if (al_eq(tag, sym("imm-i"))) {
    if ((xaAirSroaImmInt(op) === null)) {
      return null;
    } else {
      return op;
    }
  } else if ((al_eq(tag, sym("imm-sym")) || al_eq(tag, sym("imm-nil")) || al_eq(tag, sym("imm-t")))) {
    return op;
  } else {
    return null;
  }
}

/**
 * Value of operand `op` during a thread walk: its binding in `env` (an operand, `(cst imm)` for a skipped `h.const`, or
 * 'true / 'false for a decided test), then the `h.const` immediate `cvm` records for a variable, else the operand.
 */
export function xaAirSroaTtVal(op: unknown, env: unknown, cvm: unknown): unknown {
  const nm = xaAirSroaVname(op);
  const v0 = (((!(nm === null)) && env.has(nm)) ? (env.get(nm) ?? null) : op);
  const v = ((pairp(v0) && al_eq(head(v0), sym("cst"))) ? nth(1n, v0) : v0);
  const vn = (symbolp(v) ? null : xaAirSroaVname(v));
  if (((!(vn === null)) && cvm.has(vn))) {
    return (cvm.get(vn) ?? null);
  } else {
    return v;
  }
}

/**
 * Truth ('true / 'false) of `h.eq` on two walk values, decided like AIR-H constant folding (`xa-air-opt-h-eval-eq`:
 * symbols compare case-insensitively and `t` is the symbol `t`), or nil unless both are comparable immediates.
 */
export function xaAirSroaTtEq(a: unknown, b: unknown): unknown {
  const ia = (symbolp(a) ? null : xaAirSroaTtImm(a));
  const ib = (symbolp(b) ? null : xaAirSroaTtImm(b));
  if (((ia === null) || (ib === null))) {
    return null;
  } else {
    const r = xaAirOptHEvalEq(ia, ib, new Map());
    if ((r === null)) {
      return null;
    } else if (al_truthy(tail(r))) {
      return sym("true");
    } else {
      return sym("false");
    }
  }
}

/**
 * Walk environment after the constant and test instructions of a skipped block: constants bind `(cst imm)` (their
 * immediate for tests only: an edge argument never becomes an immediate, which a `val` parameter would read as a raw
 * word), decided tests their truth and undecided ones their own name. Returns nil at any other instruction (the walk
 * stops before such a block).
 */
export function xaAirSroaTtInsts(insts: unknown, i: unknown, n: unknown, env: unknown, cvm: unknown): unknown {
  if ((i >= n)) {
    return env;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const d = xaAirSroaDst1(ins);
    const args = xaAirInstArgs(ins);
    if (((d === null) || (!pairp(args)))) {
      return null;
    } else if (al_equal(op, "h.const")) {
      const c = xaAirSroaTtImm(head(args));
      return xaAirSroaTtInsts(insts, al_wrap((i + 1n)), n, mapPut(env, d, ((c === null) ? [sym("var"), d] : [sym("cst"), c])), cvm);
    } else if (((al_equal(op, "h.eq") || al_equal(op, "h.ne")) && pairp(tail(args)))) {
      const r = xaAirSroaTtEq(xaAirSroaTtVal(nth(0n, args), env, cvm), xaAirSroaTtVal(nth(1n, args), env, cvm));
      return xaAirSroaTtInsts(insts, al_wrap((i + 1n)), n, mapPut(env, d, ((r === null) ? [sym("var"), d] : (al_equal(op, "h.eq") ? r : (al_eq(r, sym("true")) ? sym("false") : sym("true"))))), cvm);
    } else {
      return null;
    }
  }
}

/**
 * Edge arguments `args` under the walk environment (a decided test or a skipped constant stands for its own,
 * region-local, name, which the safety check then rejects).
 */
export function xaAirSroaTtArgs(args: unknown, env: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const a = head(args);
    const nm = xaAirSroaVname(a);
    const v = (((!(nm === null)) && env.has(nm)) ? (env.get(nm) ?? null) : a);
    return xaAirSroaTtArgs(tail(args), env, cons(((symbolp(v) || al_eq(head(v), sym("cst"))) ? a : v), acc));
  }
}

/**
 * Successor edge `(name args decided)` of a skipped block's terminator under `env`: a `jump`, or the arm of a `br`
 * whose condition the walk decided. Nil for any other terminator or an undecided `br`.
 */
export function xaAirSroaTtNext(term: unknown, env: unknown): unknown {
  const op = al_str(xaAirTermOp(term));
  const args = xaAirTermArgs(term);
  const c = ((al_equal(op, "br") && pairp(args)) ? xaAirSroaTtVal(head(args), env, new Map()) : null);
  const e = (al_equal(op, "jump") ? head(args) : (al_eq(c, sym("true")) ? nth(1n, args) : (al_eq(c, sym("false")) ? nth(2n, args) : null)));
  if (al_eq(xaAirVOpTag(e), sym("blk-ref"))) {
    return [nth(1n, e), xaAirSroaTtArgs(nth(2n, e), env, null), al_bool((!(al_equal(op, "jump"))))];
  } else {
    return null;
  }
}

/** Binds block parameters to the walk values of their edge arguments. */
export function xaAirSroaTtBind(ps: unknown, args: unknown, env: unknown): unknown {
  if (((ps === null) || (args === null))) {
    return env;
  } else {
    return xaAirSroaTtBind(tail(ps), tail(args), mapPut(env, xaAirVParamName(head(ps)), head(args)));
  }
}

/**
 * Follows the edge into block `name` carrying `args` (`cx` = `(blocks blkidx inc badt cvm)`). The first block (the
 * join) may have any number of predecessors; each later one is skipped only when the previous block is its sole
 * predecessor and it holds nothing but constants and tests. Returns `(target targs decided region)` for the first block
 * the walk cannot skip, or nil to abort (a loop header, a special block, an arity mismatch, a cycle, or too long a
 * chain). A loop header is never walked through: the retargeted edge would enter its loop below the header, leaving a
 * cycle without one.
 */
export function xaAirSroaTtWalk(name: unknown, args: unknown, env: unknown, cx: unknown, steps: bigint, decided: unknown, region: unknown): unknown {
  const bi = ((nth(1n, cx)).get(name) ?? null);
  const blk = ((bi === null) ? null : al_vec_ref(nth(0n, cx), bi));
  const first = al_bool((al_len(region) === 0n));
  if (((blk === null) ||
    (nth(3n, cx)).has(name) ||
    region.has(name) ||
    (steps <= 0n) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "loop-header")) ||
    (!(xaListLen(xaAirBlkParams(blk)) === xaListLen(args))))) {
    return null;
  } else {
    const single = (al_truthy(first) ? first : al_bool((xaListLen(((nth(2n, cx)).get(name) ?? null)) === 1n)));
    const insts = xaAirBlkInsts(blk);
    const env1 = xaAirSroaTtBind(xaAirBlkParams(blk), args, env);
    const env2 = (al_truthy(single) ? xaAirSroaTtInsts(insts, 0n, al_len(insts), env1, nth(4n, cx)) : null);
    const nx = ((env2 === null) ? null : xaAirSroaTtNext(xaAirBlkTerm(blk), env2));
    if ((!(nx === null))) {
      return xaAirSroaTtWalk(nth(0n, nx), nth(1n, nx), env2, cx, al_wrap((steps - 1n)), (al_truthy(decided) ? decided : nth(2n, nx)), mapPut(region, name, true));
    } else if (al_truthy(first)) {
      return null;
    } else {
      return [name, args, decided, region];
    }
  }
}

/** Adds the parameters and destinations of the region blocks `names` to the set `s`. */
export function xaAirSroaTtDefs(names: unknown, cx: unknown, s: unknown): unknown {
  if ((names === null)) {
    return s;
  } else {
    const blk = al_vec_ref(nth(0n, cx), ((nth(1n, cx)).get(head(names)) ?? null));
    return xaAirSroaTtDefs(tail(names), cx, xaAirSroaDefsInsts(
      xaAirBlkInsts(blk),
      0n,
      al_len(xaAirBlkInsts(blk)),
      xaAirSroaDefsDsts(xaAirBlkParams(blk), s)
    ));
  }
}

/** True when an operand of `ops` (block-reference arguments included) names a member of `rn`. */
export function xaAirSroaTtOpsUseP(ops: unknown, rn: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    if ((al_eq(tag, sym("var")) && rn.has(nth(1n, op)))) {
      return true;
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaAirSroaTtOpsUseP(xaAppendFast(nth(2n, op), tail(ops)), rn);
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaAirSroaTtOpsUseP(cons(nth(2n, op), tail(ops)), rn);
    } else {
      return xaAirSroaTtOpsUseP(tail(ops), rn);
    }
  }
}

/** True when a `len-of` fact of `facts` names a member of `rn`. */
export function xaAirSroaTtFactsUseP(facts: unknown, rn: unknown): unknown {
  if ((facts === null)) {
    return null;
  } else if ((pairp(head(facts)) && al_equal(head(head(facts)), "len-of") && rn.has(nth(1n, head(facts))))) {
    return true;
  } else {
    return xaAirSroaTtFactsUseP(tail(facts), rn);
  }
}

/** True when an instruction of `insts` from `i` reads a member of `rn`. */
export function xaAirSroaTtInstsUseP(insts: unknown, i: unknown, n: unknown, rn: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if ((al_truthy(xaAirSroaTtOpsUseP(xaAirInstArgs(al_vec_ref(insts, i)), rn)) ||
    al_truthy(xaAirSroaTtFactsUseP(xaAirInstFacts(al_vec_ref(insts, i)), rn)))) {
    return true;
  } else {
    return xaAirSroaTtInstsUseP(insts, al_wrap((i + 1n)), n, rn);
  }
}

/** True when the facts of a block parameter of `ps` name a member of `rn` (a `len-of` fact). */
export function xaAirSroaTtParamsUseP(ps: unknown, rn: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_truthy(xaAirSroaTtFactsUseP(((pairp(tail(head(ps))) && pairp(tail(tail(head(ps))))) ? nth(2n, head(ps)) : null), rn))) {
    return true;
  } else {
    return xaAirSroaTtParamsUseP(tail(ps), rn);
  }
}

/**
 * Worklist search from the thread target: true when a block reachable without entering the region reads a region
 * name in an instruction, a terminator or a parameter fact (the retargeted edge would bypass its definition).
 */
export function xaAirSroaTtUnsafeP(work: unknown, cx: unknown, region: unknown, rn: unknown, seen: unknown): unknown {
  if ((work === null)) {
    return null;
  } else {
    const nm = head(work);
    const bi = ((nth(1n, cx)).get(nm) ?? null);
    if ((seen.has(nm) || region.has(nm) || (bi === null))) {
      return xaAirSroaTtUnsafeP(tail(work), cx, region, rn, seen);
    } else {
      const blk = al_vec_ref(nth(0n, cx), bi);
      const insts = xaAirBlkInsts(blk);
      if ((al_truthy(xaAirSroaTtInstsUseP(insts, 0n, al_len(insts), rn)) ||
        al_truthy(xaAirSroaTtParamsUseP(xaAirBlkParams(blk), rn)) ||
        al_truthy(xaAirSroaTtOpsUseP(xaAirTermArgs(xaAirBlkTerm(blk)), rn)))) {
        return true;
      } else {
        return xaAirSroaTtUnsafeP(xaAppendFast(xaAirSroaSuccNames(blk, new Map()), tail(work)), cx, region, rn, mapPut(seen, nm, true));
      }
    }
  }
}

/**
 * Threaded replacement of the edge `e` leaving block `pname`, or nil: the walk must decide a branch, end at an
 * ordinary block other than `pname` that is not a loop header, pass it only values defined outside the region, and no
 * block it reaches without re-entering the region may read a region name.
 */
export function xaAirSroaTtEdge(e: unknown, pname: unknown, cx: unknown): unknown {
  const w = (
    al_eq(xaAirVOpTag(e), sym("blk-ref"))
      ? xaAirSroaTtWalk(nth(1n, e), nth(2n, e), new Map(), cx, 12n, null, new Map())
      : null
  );
  if (((w === null) ||
    (!(al_truthy(nth(2n, w)))) ||
    al_equal(nth(0n, w), pname) ||
    (nth(3n, w)).has(pname))) {
    return null;
  } else {
    const tb = al_vec_ref(nth(0n, cx), ((nth(1n, cx)).get(nth(0n, w)) ?? null));
    const rn = xaAirSroaTtDefs(mapKeys(nth(3n, w)), cx, new Map());
    if ((al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(tb), "loop-header")) ||
      al_truthy(xaAirSroaTtOpsUseP(nth(1n, w), rn)) ||
      al_truthy(xaAirSroaTtUnsafeP([nth(0n, w)], cx, nth(3n, w), rn, new Map())))) {
      return null;
    } else {
      return [sym("blk-ref"), nth(0n, w), nth(1n, w)];
    }
  }
}

/** Terminator arguments `ops` with the first threadable block reference replaced. Returns `(ops . changed)`. */
export function xaAirSroaTtTermOps(ops: unknown, pname: unknown, cx: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return cons(reverse(acc), null);
  } else {
    const ne = xaAirSroaTtEdge(head(ops), pname, cx);
    if ((ne === null)) {
      return xaAirSroaTtTermOps(tail(ops), pname, cx, cons(head(ops), acc));
    } else {
      return cons(xaAppendFast(reverse(acc), cons(ne, tail(ops))), true);
    }
  }
}

/** Blocks with the first threadable `jump` / `br` edge (from block `b`) retargeted, or nil when no edge threads. */
export function xaAirSroaTtScan(blocks: unknown, b: bigint, nb: bigint, cx: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const op = al_str(xaAirTermOp(term));
    const r = (
      (al_equal(op, "jump") || al_equal(op, "br"))
        ? xaAirSroaTtTermOps(xaAirTermArgs(term), xaAirBlkName(blk), cx, null)
        : null
    );
    if (((r === null) || (!al_truthy(tail(r))))) {
      return xaAirSroaTtScan(blocks, al_wrap((b + 1n)), nb, cx);
    } else {
      return xaAirOptHMergeBlks(
        blocks,
        0n,
        nb,
        mapPut(new Map(), b, xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          xaAirBlkInsts(blk),
          xaAirMkTerm(op, head(r), xaAirTermSrc(term), xaAirTermAttrs(term)),
          xaAirBlkAttrs(blk)
        )),
        null
      );
    }
  }
}

/** Threads up to `fuel` edges, one per round over a freshly indexed CFG. Returns the new blocks, or nil if none threads. */
export function xaAirSroaTtLoop(blocks: unknown, nb: bigint, blkidx: unknown, cvm: unknown, fuel: bigint, chg: unknown): unknown {
  if ((fuel <= 0n)) {
    if (al_truthy(chg)) {
      return blocks;
    } else {
      return null;
    }
  } else {
    const cfg = xaAirSroaCfgLoop(blocks, 0n, nb, new Map(), new Map());
    const r = xaAirSroaTtScan(blocks, 0n, nb, [blocks, blkidx, head(cfg), tail(cfg), cvm]);
    if ((r === null)) {
      if (al_truthy(chg)) {
        return blocks;
      } else {
        return null;
      }
    } else {
      return xaAirSroaTtLoop(r, nb, blkidx, cvm, al_wrap((fuel - 1n)), true);
    }
  }
}

/** Constant-tag jump threading of a handler-free function of at most 600 blocks (`fn` itself when nothing threads). */
export function xaAirSroaTtFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if (((nb < 3n) || (nb > 600n) || al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) {
    return fn;
  } else {
    const r = xaAirSroaTtLoop(blocks, nb, xaAirSroaBlkidx(blocks, 0n, nb, new Map()), xaAirSroaCvScan(blocks, 0n, nb, new Map()), 8n, null);
    if ((r === null)) {
      return fn;
    } else {
      return xaAirOptRebuildFn(fn, r);
    }
  }
}

/**
 * Adds, for each fact-free parameter of `ps` whose argument is a variable, `param -> argument` to `subst` and its index
 * to the dropped list of block `bname` in `drop`. Returns `(subst . drop)`.
 */
export function xaAirSroaF1Params(ps: unknown, args: unknown, j: bigint, bname: unknown, acc: unknown): unknown {
  if (((ps === null) || (args === null))) {
    return acc;
  } else {
    const p = head(ps);
    const a = head(args);
    const ok = (
      al_bool((((pairp(tail(p)) && pairp(tail(tail(p)))) ? nth(2n, p) : null) === null)) &&
      (
        al_bool((!(xaAirSroaVname(a) === null))) &&
        al_bool((!(al_equal(xaAirSroaVname(a), xaAirVParamName(p)))))
      )
    );
    return xaAirSroaF1Params(tail(ps), tail(args), al_wrap((j + 1n)), bname, (
      al_truthy(ok)
        ? cons(
          mapPut(head(acc), xaAirVParamName(p), a),
          mapPut(tail(acc), bname, cons(j, (tail(acc).get(bname) ?? null)))
        )
        : acc
    ));
  }
}

/**
 * Folding plan of blocks `b`.. with exactly one incoming terminator edge (`inc` maps a block to its incoming argument
 * lists; entry, handler and instruction-target blocks excluded). Returns `(subst . drop)`.
 */
export function xaAirSroaF1Plan(blocks: unknown, b: bigint, nb: bigint, inc: unknown, badt: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const nm = xaAirBlkName(blk);
    const es = (inc.get(nm) ?? null);
    return xaAirSroaF1Plan(blocks, al_wrap((b + 1n)), nb, inc, badt, (
      ((xaAirBlkParams(blk) === null) || badt.has(nm) || (!pairp(es)) || (!(tail(es) === null)))
        ? acc
        : xaAirSroaF1Params(xaAirBlkParams(blk), head(es), 0n, nm, acc)
    ));
  }
}

/**
 * Final operand of the substitution chain from `op` (at most `fuel` steps), or nil when the chain does not end within
 * them (a cycle).
 */
export function xaAirSroaF1Final(op: unknown, subst: unknown, fuel: bigint): unknown {
  const nm = xaAirSroaVname(op);
  const rep = ((nm === null) ? null : (subst.get(nm) ?? null));
  if ((rep === null)) {
    return op;
  } else if ((fuel <= 0n)) {
    return null;
  } else {
    return xaAirSroaF1Final(rep, subst, al_wrap((fuel - 1n)));
  }
}

/**
 * `subst` with every chain of `keys` resolved to its final operand, or nil when one does not end. Flattening first
 * keeps the rewrite independent of `xa-air-sroa-resolve`'s fixed step bound, which a longer chain of folded
 * single-predecessor parameters would exceed and leave a dropped parameter in use.
 */
export function xaAirSroaF1Flatten(keys: unknown, subst: unknown, out: unknown): unknown {
  if ((keys === null)) {
    return out;
  } else {
    const fin = xaAirSroaF1Final((subst.get(head(keys)) ?? null), subst, al_len(subst));
    if ((fin === null)) {
      return null;
    } else {
      return xaAirSroaF1Flatten(tail(keys), subst, mapPut(out, head(keys), fin));
    }
  }
}

/**
 * Replaces the fact-free parameters of every single-predecessor block by the arguments of its incoming edge (`fn`
 * itself when none folds, or when a substitution chain is cyclic: unreachable blocks are pruned first, so none is).
 */
export function xaAirSroaF1Fn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const cfg = xaAirSroaCfgLoop(blocks, 0n, nb, new Map(), new Map());
  const pl = xaAirSroaF1Plan(blocks, 1n, nb, head(cfg), tail(cfg), cons(new Map(), new Map()));
  const flat = ((al_len(head(pl)) === 0n) ? null : xaAirSroaF1Flatten(mapKeys(head(pl)), head(pl), new Map()));
  if ((flat === null)) {
    return fn;
  } else {
    return xaAirOptRebuildFn(
      fn,
      xaAirSroaRwBlocks(
        blocks,
        0n,
        nb,
        xaAirSroaBlkidx(blocks, 0n, nb, new Map()),
        new Map(),
        [new Map(), flat, new Map(), tail(pl), new Map(), null],
        null
      )
    );
  }
}

/**
 * Parameter folding, constant folding and pruning, repeated (at most `fuel` more times) while one of them changes
 * the function: a dispatch whose tag a fold made constant then loses its dead arm and its join a predecessor.
 */
export function xaAirSroaTtSettle(fn: unknown, fuel: bigint): unknown {
  const f1 = xaAirSroaF1Fn(fn);
  const cf = xaAirOptHCfold(f1);
  const pr = xaAirOptPruneUnreachable(cf);
  if (((fuel <= 0n) || (al_eq(f1, fn) && al_eq(cf, f1) && al_eq(pr, cf)))) {
    return pr;
  } else {
    return xaAirSroaTtSettle(pr, al_wrap((fuel - 1n)));
  }
}

/** Constant-tag threading of `fn` followed by the settle loop, or `fn` itself when nothing threads. */
export function xaAirSroaTtClean(fn: unknown): unknown {
  const t1 = xaAirSroaTtFn(fn);
  if (al_eq(t1, fn)) {
    return fn;
  } else {
    return xaAirSroaTtSettle(xaAirOptPruneUnreachable(t1), 4n);
  }
}

/**
 * Self-test fixture functions, part 1: an `f64` pair returner, its tailcall forwarder and their callers (unboxed
 * `(f64 f64)` lanes), and a raw-f64-struct constructor read field by field (unboxed fields, no allocation left).
 */
export function xaAirIpaRetStSrcA(): unknown {
  const lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  return ("  (func rmv_loop ((a f64) (b f64)) -> (val val)\n" + lo + "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n" + "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" + "    (block bd ()\n      (= (x1 f64) (l.fadd x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n" + "    (block dn ()\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n      (= (by val) (h.f64.box y) (facts (kind f64)))\n" + "      (ret bx by)))\n" + "  (func rmv_fwd ((a f64) (b f64)) -> (val val)\n" + lo + "    (block entry ((a f64) (b f64))\n      (tailcall (sym rmv_loop) a b)))\n" + "  (func use_rmv ((a f64) (b f64)) -> (f64)\n" + lo + "    (block entry ((a f64) (b f64))\n      (= ((p val) (q val)) (call (sym rmv_fwd) a b) (attr mv-exact t))\n" + "      (= (u f64) (h.f64.unbox p))\n      (= (w f64) (h.f64.unbox q))\n      (= (s f64) (l.fadd u w))\n      (ret s)))\n" + "  (func rv2_loop ((a f64) (b f64)) -> (val)\n" + lo + "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n" + "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" + "    (block bd ()\n      (= (x1 f64) (l.fmul x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n" + "    (block dn ()\n      (= (s val) (h.const (sym __struct_v2)))\n      (= (p ptr) (l.alloc (i 32) (i 8312)))\n" + "      (l.store (type val) p (i 8) s)\n      (l.store (type f64) p (i 16) x)\n      (l.store (type f64) p (i 24) y)\n" + "      (= (r val) (l.tag p (i 5)))\n      (ret r)))\n" + "  (func use_rv2 ((a f64) (b f64)) -> (f64)\n" + lo + "    (block entry ((a f64) (b f64))\n      (= (r val) (call (sym rv2_loop) a b))\n" + "      (= (x f64) (l.load (type f64) r (i 11)))\n      (= (y f64) (l.load (type f64) r (i 19)))\n" + "      (= (z f64) (l.fadd x y))\n      (ret z)))\n");
}

/**
 * Self-test fixture functions, part 2: a `Result`-shaped returner (`Ok` tag 7 with a fresh `f64` box, `Err` tag 8 with
 * a symbol) read by a caller (a `(val val f64)` clone and a tag dispatch at the call site), the same returner whose
 * record escapes (kept), and a join of two such records dispatched on their constant tags (threaded: no box left).
 */
export function xaAirIpaRetStSrcB(): unknown {
  const lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  return ("  (func rres_loop ((a f64) (n i64)) -> (val)\n" + lo + "    (block entry ((a f64) (n i64))\n      (jump lp a n))\n" + "    (block lp ((x f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" + "    (block bd ()\n      (= (k1 i64) (l.sub k (i 1)))\n      (= (ng b1) (l.lt k1 (i 0)))\n      (br ng er lp2))\n" + "    (block lp2 ()\n      (jump lp x k1))\n" + "    (block er ()\n      (= (te val) (h.const (i 8)))\n      (= (m val) (h.const (sym oops)))\n" + "      (= (e val) (h.vec.new te m))\n      (ret e))\n" + "    (block dn ()\n      (= (to val) (h.const (i 7)))\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n" + "      (= (o val) (h.vec.new to bx))\n      (ret o)))\n" + "  (func use_rres ((a f64)) -> (val)\n" + lo + "    (block entry ((a f64))\n      (= (r val) (call (sym rres_loop) a (i 2)))\n" + "      (= (i1 val) (h.const (i 1)))\n      (= (pv val) (h.vec.ref r i1))\n      (ret pv)))\n" + "  (func use_rres_esc ((a f64)) -> (val)\n" + lo + "    (block entry ((a f64))\n      (= (r val) (call (sym rres_loop) a (i 2)))\n      (ret r)))\n" + "  (func tt_join ((a f64) (f b1)) -> (f64)\n" + lo + "    (block entry ((a f64) (f b1))\n      (br f ok er))\n" + "    (block ok ()\n      (= (t1 val) (h.const (i 7)))\n      (= (bx val) (h.f64.box a) (facts (kind f64)))\n" + "      (= (r1 val) (h.vec.new t1 bx))\n      (jump j r1))\n" + "    (block er ()\n      (= (t2 val) (h.const (i 8)))\n      (= (m val) (h.const (sym oops)))\n" + "      (= (r2 val) (h.vec.new t2 m))\n      (jump j r2))\n" + "    (block j ((r val))\n      (= (i0 val) (h.const (i 0)))\n      (= (tg val) (h.vec.ref r i0))\n      (jump d tg))\n" + "    (block d ((g val))\n      (= (k7 val) (h.const (i 7)))\n      (= (c b1) (h.eq g k7))\n      (br c hit miss))\n" + "    (block hit ()\n      (= (i1 val) (h.const (i 1)))\n      (= (pv val) (h.vec.ref r i1))\n" + "      (= (u f64) (h.f64.unbox pv))\n      (ret u))\n" + "    (block miss ()\n      (= (w f64) (l.fadd a a))\n      (ret w))))\n");
}

/**
 * Self-test fixture functions, part 3: a loop whose back edge passes the constant its header dispatches on (never
 * threaded past the header), a dispatch whose target block carries a `len-of` fact on a join parameter (never
 * threaded), and an `f64` pair returner declared without the trap effect (its clone unboxes, so it gains it).
 */
export function xaAirIpaRetStSrcC(): unknown {
  const lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  return ("  (func tt_work ((x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((x val))\n      (ret x)))\n" + "  (func tt_hdr ((k val) (tag val)) -> (val)\n" + lo + "    (block entry ((k val) (tag val))\n      (jump hd k tag))\n" + "    (block hd ((a val) (tv val))\n      (attrs loop-header)\n      (= (g val) (h.const (sym go)))\n" + "      (= (c b1) (h.eq tv g))\n      (br c th el))\n" + "    (block th ()\n      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym tt_work) z))\n" + "      (= (n val) (h.const (i 999)))\n      (= (d b1) (h.eq r n))\n      (br d dn bk))\n" + "    (block dn ()\n      (ret r))\n" + "    (block bk ()\n      (= (o val) (h.const (i 1)))\n      (= (g2 val) (h.const (sym go)))\n      (jump hd o g2))\n" + "    (block el ()\n      (= (q val) (h.const (i 0)))\n      (ret q)))\n" + "  (func tt_lenf ((x val) (c b1)) -> (val)\n" + lo + "    (block entry ((x val) (c b1))\n      (br c pa pb))\n" + "    (block pa ()\n      (= (k7 val) (h.const (i 7)))\n      (jump jn k7 x))\n" + "    (block pb ()\n      (= (k8 val) (h.const (i 8)))\n      (jump jn k8 x))\n" + "    (block jn ((tv val) (v val))\n      (= (s7 val) (h.const (i 7)))\n      (= (e b1) (h.eq tv s7))\n" + "      (br e (tg x) (ot x)))\n" + "    (block tg ((w val ((len-of v))))\n      (ret w))\n" + "    (block ot ((u val))\n      (ret u)))\n" + "  (func rmv_nt ((a f64) (b f64)) -> (val val)\n    (attrs (effects read write alloc move hp div) loop-opt)\n" + "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n" + "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" + "    (block bd ()\n      (= (x1 f64) (l.fadd x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n" + "    (block dn ()\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n      (= (by val) (h.f64.box y) (facts (kind f64)))\n" + "      (ret bx by)))\n" + "  (func use_rmv_nt ((a f64) (b f64)) -> (f64)\n" + lo + "    (block entry ((a f64) (b f64))\n      (= ((p val) (q val)) (call (sym rmv_nt) a b) (attr mv-exact t))\n" + "      (= (u f64) (h.f64.unbox p))\n      (= (w f64) (h.f64.unbox q))\n      (= (s f64) (l.fadd u w))\n      (ret s)))\n");
}

/** Blocks `c<k>`..`c<n>` of the chain fixture, each passing its parameter to the next and the last returning it. */
export function xaAirIpaRetStChainBlks(k: bigint, n: bigint, acc: unknown): unknown {
  if ((k > n)) {
    return acc;
  } else {
    const ks = al_str(k);
    const hdr = ("    (block c" + (ks + (" ((p" + (ks + " val))\n"))));
    const term = (
      (k === n)
        ? ("      (ret p" + (ks + ")))\n"))
        : ("      (jump c" + (al_str(al_wrap((k + 1n))) + (" p" + (ks + "))\n"))))
    );
    return xaAirIpaRetStChainBlks(al_wrap((k + 1n)), n, (acc + (hdr + term)));
  }
}

/**
 * Self-test fixture: `f1_chain`, a chain of `n` single-predecessor blocks each forwarding one parameter, longer than
 * the step bound of `xa-air-sroa-resolve`, so folding them must flatten the substitution first.
 */
export function xaAirIpaRetStChainSrc(n: bigint): unknown {
  return ("  (func f1_chain ((x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n" + ("    (block entry ((x val))\n      (jump c1 x))\n" + xaAirIpaRetStChainBlks(1n, n, "")));
}

/** First block-reference target of the terminator of block `bname` in `fn`, or nil. */
export function xaAirIpaRetStTarget(fn: unknown, bname: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const bi = ((xaAirSroaBlkidx(blocks, 0n, al_len(blocks), new Map())).get(bname) ?? null);
  const ops = ((bi === null) ? null : xaAirTermArgs(xaAirBlkTerm(al_vec_ref(blocks, bi))));
  const ref = xaAirIpaRetStFirstRef(ops);
  if ((ref === null)) {
    return null;
  } else {
    return nth(1n, ref);
  }
}

/** First block reference among the terminator operands `ops`, or nil. */
export function xaAirIpaRetStFirstRef(ops: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if (al_eq(xaAirVOpTag(head(ops)), sym("blk-ref"))) {
    return head(ops);
  } else {
    return xaAirIpaRetStFirstRef(tail(ops));
  }
}

/** Operand returned by the last block of `fn`. */
export function xaAirIpaRetStLastRet(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  return head(xaAirTermArgs(xaAirBlkTerm(al_vec_ref(blocks, al_wrap((al_len(blocks) - 1n))))));
}

/**
 * Second half of the return-slot self-test: a 75-block parameter chain folds to the entry parameter and verifies,
 * threading never passes a loop header or a `len-of` parameter fact naming a skipped value, and a clone that unboxes
 * declares the trap effect. Returns the failing check names consed onto `acc`.
 */
export function xaAirIpaRetSelftestB(acc: unknown): unknown {
  const pr = xaAirParseStr(("(air-module st_ipa_ret_b\n" + (xaAirIpaRetStSrcC() + (xaAirIpaRetStChainSrc(75n) + ")\n"))));
  if (al_truthy(xaAirErrP(pr))) {
    return cons(("ipa-ret-b-parse: " + al_str(tail(pr))), acc);
  } else {
    const m0 = tail(pr);
    const ch = xaAirSroaF1Fn(xaAirOptLicmStFindFn(m0, "f1_chain"));
    const hd = xaAirSroaTtClean(xaAirOptLicmStFindFn(m0, "tt_hdr"));
    const lf = xaAirSroaTtClean(xaAirOptLicmStFindFn(m0, "tt_lenf"));
    const f1 = xaAirIpaRetSroa(xaAirModFuncs(m0), new Map());
    const nt = xaAirIpaRetStClone(f1, "rmv_nt");
    const v0 = xaAirVerifyMod(m0);
    const v1 = xaAirVerifyMod(xaAirIpaRetStMod(m0, [xaAirOptLicmStFindFn(m0, "tt_work"), ch, hd, lf]));
    const v2 = xaAirVerifyMod(xaAirIpaRetStMod(m0, f1));
    return xaAppendFast(
      xaAirOptLicmStFails(
        [
          xaAirOptLicmStCheck(al_bool((!(head(v0) === null))), "ipa-ret-b-fixture-verify"),
          xaAirOptLicmStCheck(
            al_equal(xaAirIpaRetStLastRet(ch), [sym("var"), "x"]),
            "ipa-ret-f1-chain75-flattened"
          ),
          xaAirOptLicmStCheck(al_bool((!(head(v1) === null))), "ipa-ret-f1-thread-verify"),
          xaAirOptLicmStCheck(
            al_equal(xaAirIpaRetStTarget(hd, "bk"), "hd"),
            "ipa-ret-thread-keeps-loop-header"
          ),
          xaAirOptLicmStCheck(al_equal(xaAirIpaRetStTarget(lf, "pa"), "jn"), "ipa-ret-thread-param-fact-use"),
          xaAirOptLicmStCheck(
            (al_bool((!(nt === null))) && al_bool((!((xaAirFnEffects(nt) & xaAirEffBit("trap")) === 0n)))),
            "ipa-ret-clone-trap-effect"
          ),
          xaAirOptLicmStCheck(al_bool((!(head(v2) === null))), "ipa-ret-b-out-verify")
        ],
        null
      ),
      acc
    );
  }
}

/** Module `m0` with its functions replaced by `fs`. */
export function xaAirIpaRetStMod(m0: unknown, fs: unknown): unknown {
  return xaAirMkMod(xaAirModName(m0), xaAirModData(m0), fs, xaAirModAttrs(m0));
}

/** First Pass B clone in `fns` whose `ipa-owner` is `owner`, or nil. */
export function xaAirIpaRetStClone(fns: unknown, owner: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else if (al_equal(xaAirVGetAttr(xaAirFnAttrs(head(fns)), "ipa-owner"), cons(true, owner))) {
    return head(fns);
  } else {
    return xaAirIpaRetStClone(tail(fns), owner);
  }
}

/** Return types of the first function of `fns` whose `ipa-owner` attribute is `owner` (a Pass B clone), or nil. */
export function xaAirIpaRetStRets(fns: unknown, owner: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else if (al_equal(xaAirVGetAttr(xaAirFnAttrs(head(fns)), "ipa-owner"), cons(true, owner))) {
    return xaAirFnRets(head(fns));
  } else {
    return xaAirIpaRetStRets(tail(fns), owner);
  }
}

/**
 * Runs the return-slot self-test: Pass B over the fixtures (clone lane types, rewritten and kept call sites), SROA
 * after it (no allocation left in the readers), the threading pipeline on the merged dispatch, and the AIR verifier on
 * every result. Returns nil on success or a list of failing check names.
 */
export function xaAirIpaRetSelftest(): unknown {
  const pr = xaAirParseStr(("(air-module st_ipa_ret\n" + (xaAirIpaRetStSrcA() + xaAirIpaRetStSrcB())));
  if (al_truthy(xaAirErrP(pr))) {
    return [("ipa-ret-parse: " + al_str(tail(pr)))];
  } else {
    const m0 = tail(pr);
    const f1 = xaAirIpaRetSroa(xaAirModFuncs(m0), new Map());
    const f2 = xaAirSroaStMap(f1, null);
    const mb = xaAirMkMod(xaAirModName(m0), xaAirModData(m0), f1, xaAirModAttrs(m0));
    const m = xaAirMkMod(xaAirModName(m0), xaAirModData(m0), f2, xaAirModAttrs(m0));
    const tj = xaAirOptHFnDk(xaAirOptLicmStFindFn(m0, "tt_join"), new Map());
    const mt = xaAirMkMod(xaAirModName(m0), xaAirModData(m0), [tj], xaAirModAttrs(m0));
    const v0 = xaAirVerifyMod(m0);
    const v1 = xaAirVerifyMod(m);
    const v2 = xaAirVerifyMod(mt);
    return xaAirOptLicmStFails(
      [
        xaAirOptLicmStCheck(al_bool((!(head(v0) === null))), "ipa-ret-fixture-verify"),
        xaAirOptLicmStCheck(al_bool((!(head(v1) === null))), "ipa-ret-out-verify"),
        xaAirOptLicmStCheck(
          al_equal(xaAirIpaRetStRets(f1, "rmv_loop"), ["f64", "f64"]),
          "ipa-ret-mv-f64-lanes"
        ),
        xaAirOptLicmStCheck(
          al_equal(xaAirIpaRetStRets(f1, "rmv_fwd"), ["f64", "f64"]),
          "ipa-ret-mv-forwarder"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirSroaStN(m, "use_rmv", "call") === 1n)) &&
            al_bool((xaAirSroaStN(m, "use_rmv", "h.f64.box") === 0n))
          ),
          "ipa-ret-mv-caller-unboxed"
        ),
        xaAirOptLicmStCheck(
          al_equal(xaAirIpaRetStRets(f1, "rv2_loop"), ["f64", "f64"]),
          "ipa-ret-raw-f64-lanes"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "use_rv2", "l.alloc") === 0n)),
          "ipa-ret-raw-f64-zero-alloc"
        ),
        xaAirOptLicmStCheck(
          al_equal(xaAirIpaRetStRets(f1, "rres_loop"), ["val", "val", "f64"]),
          "ipa-ret-mix-lanes"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirSroaStN(mb, "use_rres", "h.vec.new") === 2n)) &&
            al_bool((xaAirSroaStN(mb, "use_rres", "h.eq") === 1n))
          ),
          "ipa-ret-mix-tag-dispatch"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "use_rres", "h.vec.new") === 0n)),
          "ipa-ret-mix-record-gone"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirSroaStN(mb, "use_rres_esc", "h.vec.new") === 0n)) &&
            al_eq(xaAirOptLicmStFindFn(mb, "use_rres_esc"), xaAirOptLicmStFindFn(m0, "use_rres_esc"))
          ),
          "ipa-ret-mix-escape-not-rewritten"
        ),
        xaAirOptLicmStCheck(al_bool((!(head(v2) === null))), "ipa-ret-thread-verify"),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirSroaStN(mt, "tt_join", "h.f64.box") === 0n)) &&
            al_bool((xaAirSroaStN(mt, "tt_join", "h.vec.new") === 0n))
          ),
          "ipa-ret-thread-box-gone"
        )
      ],
      xaAirOptLlSbSelftest(xaAirIpaRetSelftestB(null))
    );
  }
}

/** AIR-L fixture for Pass E forwarding-block dominance preservation (r13 defined in `fwd` and read in `hot`). */
// local
function xaAirOptSbStFwdSrc(): unknown {
  return ("(air-module st_sb_fwd\n" + "  (func f_sb ((s val ((kind string))) (i val (fix)) (n val (fix)) (f b1)) -> (val)\n" + "    (attrs (effects read trap noreturn) loop-opt)\n" + "    (block entry ((s val ((kind string))) (i val (fix)) (n val (fix)) (f b1)) (br f chk pre2))\n" + "    (block chk () (= (ib i64) (l.val.bits i)) (= (ix i64) (l.sar ib (i 3))) (= (sl i64) (l.load (type i64) s (i 6))) (= (ok b1) (l.ult ix sl)) (br ok pre1 pre2))\n" + "    (block pre1 () (= (b8 i8) (l.loadx (type i8) s ix (i 1) (i 14))) (= (bz i64) (l.zext (type i64) b8)) (jump (fwd i)))\n" + "    (block pre2 () (jump (fwd n)))\n" + "    (block fwd ((r13 val)) (jump (join r13)))\n" + "    (block join ((p0 val)) (= (pb i64) (l.val.bits p0)) (= (nb i64) (l.val.bits n)) (= (rc b1) (l.lt pb nb)) (br rc bchk (done p0)))\n" + "    (block bchk () (= (px i64) (l.sar pb (i 3))) (= (sl2 i64) (l.load (type i64) s (i 6))) (= (u2 b1) (l.ult px sl2)) (br u2 bload oob))\n" + "    (block bload () (= (l8 i8) (l.loadx (type i8) s px (i 1) (i 14))) (= (lz i64) (l.zext (type i64) l8)) (= (ls i64) (l.shl lz (i 3))) (= (eq b1) (l.eq ls (i 472))) (br eq (done p0) hot))\n" + "    (block hot () (ret r13))\n" + "    (block oob () (attrs cold) (trap (sym bounds)))\n" + "    (block done ((rv val)) (ret rv))))\n");
}

/** AIR-H fixture for Pass C relational `len-of` collision and cycle `div` effect-mask guards. */
// local
function xaAirOptLlStGuardSrc(): unknown {
  return ("(air-module st_ll_guard\n" + "  (func leaf_len ((x val ((kind vec))) (n i64)) -> (val)\n" + "    (attrs (effects read div) loop-opt)\n" + "    (block h ((x val ((kind vec))) (n i64)) (attrs loop-header) (= (c b1) (l.le n (i 0))) (br c done step))\n" + "    (block step () (= (n1 i64) (l.sub n (i 1))) (jump (h x n1)))\n" + "    (block done () (= (r val) (h.const (i 0)) (facts (len-of x))) (ret r)))\n" + "  (func c_lenof ((x val ((kind vec))) (y val ((kind vec)))) -> (val)\n" + "    (attrs (effects read trap div) loop-opt)\n" + "    (block b0 ((x val ((kind vec))) (y val ((kind vec)))) (= (res val) (call (sym leaf_len) y (i 5)) (facts (len-of x))) (ret res)))\n" + "  (func leaf_tot ((n i64)) -> (val)\n" + "    (attrs (effects read) total loop-opt)\n" + "    (block h ((n i64)) (attrs loop-header) (= (c b1) (l.le n (i 0))) (br c done step))\n" + "    (block step () (= (n1 i64) (l.sub n (i 1))) (jump (h n1)))\n" + "    (block done () (= (r val) (h.const (i 0))) (ret r)))\n" + "  (func c_nodiv () -> (val)\n" + "    (attrs (effects read trap) loop-opt)\n" + "    (block b0 () (= (res val) (call (sym leaf_tot) (i 3))) (ret res))))\n");
}

/** Self-test pinning Pass C (`len-of` collision, `div` effect mask) and Pass E (`peel-fwd` dominance). */
// local
function xaAirOptLlSbSelftest(acc: unknown): unknown {
  const ps = xaAirParseStr(xaAirOptSbStFwdSrc());
  const ms = (al_truthy(head(ps)) ? tail(ps) : null);
  const fs1 = (al_truthy(ms) ? xaAirOptLStrBypassFn(head(xaAirModFuncs(ms))) : null);
  const ms1 = (
    al_truthy(fs1)
      ? xaAirMkMod(xaAirModName(ms), xaAirModData(ms), [fs1], xaAirModAttrs(ms))
      : null
  );
  const pl = xaAirParseStr(xaAirOptLlStGuardSrc());
  const ml = (al_truthy(head(pl)) ? tail(pl) : null);
  const fl1 = (al_truthy(ml) ? xaAirOptHInlineLeafLoopsFns(xaAirModFuncs(ml), new Map()) : null);
  const ml1 = (al_truthy(fl1) ? xaAirMkMod(xaAirModName(ml), xaAirModData(ml), fl1, xaAirModAttrs(ml)) : null);
  const fc1 = (al_truthy(ml1) ? xaAirOptLicmStFindFn(ml1, "c_lenof") : null);
  const fc2 = (al_truthy(ml1) ? xaAirOptLicmStFindFn(ml1, "c_nodiv") : null);
  return xaAirOptLicmStFails(
    [
      xaAirOptLicmStCheck(
        (al_bool((!(ms1 === null))) && al_bool((!(head(xaAirVerifyMod(ms1)) === null)))),
        "sb-peel-fwd-dom"
      ),
      xaAirOptLicmStCheck(
        (al_bool((!(ml1 === null))) && al_bool((!(head(xaAirVerifyMod(ml1)) === null)))),
        "ll-guard-verify"
      ),
      xaAirOptLicmStCheck(
        (al_bool((!(fc1 === null))) && al_bool((al_len(xaAirFnBlocks(fc1)) === 1n))),
        "ll-lenof-reject"
      ),
      xaAirOptLicmStCheck(
        (al_bool((!(fc2 === null))) && al_bool((!((xaAirFnEffects(fc2) & 64n) === 0n)))),
        "ll-div-eff-prop"
      )
    ],
    acc
  );
}

/** True when block parameters `ps` carry no ownership/allocation-site or relational (`len-of`) fact. */
export function xaAirOptLlParamsOkP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else {
    const fs = xaAirVParamFacts(head(ps));
    if ((al_truthy(xaAirVHasFactP(fs, "unique")) ||
      al_truthy(xaAirVHasFactP(fs, "young")) ||
      al_truthy(xaAirVHasFactP(fs, "consuming")) ||
      al_truthy(xaAirVHasFactP(fs, "noescape")) ||
      al_truthy(xaAirVHasFactP(fs, "len-of")))) {
      return null;
    } else {
      return xaAirOptLlParamsOkP(tail(ps));
    }
  }
}

// local
function xaAirOptLlPureRtP(rtn: unknown): unknown {
  return (
    al_equal(rtn, "rt_b_i64_vec_ref") ||
    (
      al_equal(rtn, "rt_b_i32_vec_ref") ||
      (
        al_equal(rtn, "rt_b_i64_vec_set") ||
        (
          al_equal(rtn, "rt_b_i32_vec_set") ||
          (
            al_equal(rtn, "rt_fbip_i64_vec_set") ||
            (
              al_equal(rtn, "rt_fbip_i32_vec_set") ||
              (al_equal(rtn, "rt_b_i64_vec_len") || al_equal(rtn, "rt_b_i32_vec_len"))
            )
          )
        )
      )
    )
  );
}

/**
 * True when instruction `ins` is pure read-only leaf AIR-H (under `-O2` without `keep-frames`, single-caller leaf
 * loops also admit integer typed-vector ref/set/len primitive ops without `unique`/`consuming`/`ret-guard`/`caps`).
 */
// local
function xaAirOptLlInstOkP(ins: unknown, valtbl: unknown, dataKinds: unknown, cname: unknown, vecOk: unknown): unknown {
  const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
  const info = xaAirOpInfo(op);
  const as = xaAirInstArgs(ins);
  const at = xaAirInstAttrs(ins);
  const sF64Ok = (
    al_truthy(vecOk)
      ? (
        al_equal(op, "call.rt")
          ? (
            pairp(as)
              ? (
                al_eq(xaAirVOpTag(head(as)), sym("imm-sym"))
                  ? xaAirOptLlPureRtP(al_str(xaAirVOpArg1(head(as))))
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  return (
    (!(info === null))
      ? (
        al_truthy(sF64Ok)
          ? (
            (!al_truthy(xaAirVIsConsumingP(ins)))
              ? (
                (!(al_truthy(xaAirVHasAttrP(at, "ret-guard"))))
                  ? (
                    (!(al_truthy(xaAirVHasAttrP(at, "handler"))))
                      ? (
                        (!(al_truthy(xaAirVHasAttrP(at, "noinline"))))
                          ? (
                            (!(al_truthy(xaAirVHasAttrP(at, "caps"))))
                              ? (
                                (!(al_truthy(xaAirVHasAttrP(at, "safepoint"))))
                                  ? (
                                    (xaAirVGetAttr(at, "cap") === null)
                                      ? (
                                        (!(al_truthy(xaAirVHasFactP(xaAirInstFacts(ins), "unique"))))
                                          ? (
                                            (!(al_truthy(xaAirOptHInlineDstsUniqueP(xaAirInstDsts(ins), valtbl))))
                                              ? xaAirOptHInlineDataOkP(as, dataKinds)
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
          : (
            (!al_truthy(xaAirVAnyCallOpP(op)))
              ? (
                (!(al_equal(op, "h.cons")))
                  ? (
                    (!(al_equal(op, "h.vec.new")))
                      ? (
                        (!(al_equal(op, "h.f64.box")))
                          ? (
                            (!(al_equal(op, "h.clo.new")))
                              ? (
                                (!(al_equal(op, "h.vec.make")))
                                  ? (
                                    (!(al_equal(op, "h.pvec.new")))
                                      ? (
                                        (!(al_equal(op, "l.alloc")))
                                          ? (
                                            (!(al_equal(op, "l.store")))
                                              ? (
                                                (!(al_equal(op, "l.storex")))
                                                  ? (
                                                    (!(al_equal(op, "l.store.wb")))
                                                      ? (
                                                        (!(al_equal(op, "l.tc.store")))
                                                          ? (
                                                            (!(al_equal(op, "l.alloca")))
                                                              ? (
                                                                ((nth(4n, info) & 158n) === 0n)
                                                                  ? (
                                                                    ((nth(5n, info) & 193n) === 0n)
                                                                      ? xaAirOptHInlineInstOkP(ins, valtbl, dataKinds, true, cname)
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
      )
      : null
  );
}

/** Validates every instruction in `insts[i..n)` as pure read-only leaf AIR-H. */
export function xaAirOptLlInstsOkP(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, dataKinds: unknown, cname: unknown, singleP: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if ((!(al_truthy(xaAirOptLlInstOkP(al_vec_ref(insts, i), valtbl, dataKinds, cname, singleP))))) {
    return null;
  } else {
    return xaAirOptLlInstsOkP(insts, al_wrap((i + 1n)), n, valtbl, dataKinds, cname, singleP);
  }
}

/** Validates every block `b..nb-1` of a candidate leaf-loop callee; returns total instruction count or -1 on reject. */
// local
function xaAirOptLlBlksOk(blocks: readonly unknown[], b: bigint, nb: bigint, valtbl: unknown, blkidx: unknown, dataKinds: unknown, cname: unknown, singleP: unknown, ni: bigint, nret: bigint, maxI: bigint): unknown {
  if ((b >= nb)) {
    if ((nret >= 1n)) {
      return ni;
    } else {
      return -1n;
    }
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const k = al_len(insts);
    const ni1 = al_wrap((ni + k));
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : xaAirOptLicmOpstr(xaAirTermOp(tm)));
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    const tmOk = (
      (!(tm === null))
        ? (
          al_truthy(xaAirOptHInlineDataOkP(tas, dataKinds))
            ? (
              al_truthy(xaAirOptHInlineTermRefsValidP(tas, blkidx))
                ? (
                  (xaAirTermAttrs(tm) === null)
                    ? (
                      al_equal(top, "jump")
                        ? true
                        : (
                          al_equal(top, "br")
                            ? true
                            : (
                              al_equal(top, "switch")
                                ? true
                                : al_or(
                                  xaAirOptNonuserTrapP(top, tas),
                                  () => (al_equal(top, "ret") ? ((xaListLen(tas) === 1n) ? xaAirOptLicmVarP(head(tas)) : null) : null)
                                )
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
    if (((ni1 <= maxI) &&
      al_truthy(tmOk) &&
      (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
      al_truthy(xaAirOptHInlineParamsOkP(xaAirBlkParams(blk), valtbl)) &&
      al_truthy(xaAirOptLlParamsOkP(xaAirBlkParams(blk))) &&
      al_truthy(xaAirOptLlInstsOkP(insts, 0n, k, valtbl, dataKinds, cname, singleP)))) {
      return xaAirOptLlBlksOk(blocks, al_wrap((b + 1n)), nb, valtbl, blkidx, dataKinds, cname, singleP, ni1, (al_equal(top, "ret") ? al_wrap((nret + 1n)) : nret), maxI);
    } else {
      return -1n;
    }
  }
}

/** Counts direct `call`/`call.u`/`tailcall`/`tailcall.u` references to each function across the module. */
// local
function xaAirOptLlCntInsts(insts: readonly unknown[], i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    return xaAirOptLlCntInsts(insts, al_wrap((i + 1n)), n, (
      ((al_equal(op, "call") || al_equal(op, "call.u")) &&
        pairp(as) &&
        al_eq(xaAirVOpTag(head(as)), sym("imm-sym")))
        ? (() => {
          const nm = al_str(xaAirVOpArg1(head(as)));
          const old = (acc.get(nm) ?? null);
          return mapPut(acc, nm, ((old === null) ? 1n : al_wrap((old + 1n))));
        })()
        : acc
    ));
  }
}

/** Counts direct calls across blocks `b..nb-1` of one function. */
// local
function xaAirOptLlCntBlks(blocks: readonly unknown[], b: bigint, nb: bigint, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const a1 = xaAirOptLlCntInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), acc);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : xaAirOptLicmOpstr(xaAirTermOp(tm)));
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    const a2 = (
      ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
        pairp(tas) &&
        al_eq(xaAirVOpTag(head(tas)), sym("imm-sym")))
        ? (() => {
          const nm = al_str(xaAirVOpArg1(head(tas)));
          const old = (a1.get(nm) ?? null);
          return mapPut(a1, nm, ((old === null) ? 1n : al_wrap((old + 1n))));
        })()
        : a1
    );
    return xaAirOptLlCntBlks(blocks, al_wrap((b + 1n)), nb, a2);
  }
}

export function xaAirOptLlCntFns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const blks = xaAirFnBlocks(head(fns));
    return xaAirOptLlCntFns(tail(fns), xaAirOptLlCntBlks(blks, 0n, al_len(blks), acc));
  }
}

// local
function xaAirOptLlOneLhP(blocks: readonly unknown[], b: bigint, nb: bigint, cnt: bigint): unknown {
  if ((cnt > 1n)) {
    return null;
  } else if ((b >= nb)) {
    return true;
  } else {
    return xaAirOptLlOneLhP(blocks, al_wrap((b + 1n)), nb, (
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "loop-header"))
        ? al_wrap((cnt + 1n))
        : cnt
    ));
  }
}

/**
 * Collects eligible tiny pure leaf-loop callees (`<= 8` blocks, `<= 16` insts, e.g. `memq`, `list-len-loop`,
 * `find-bs-before`, `scan-fixnum`, `all-digits`). Returns map `fname -> (fn . ninsts)`.
 */
// local
function xaAirOptLlBuildCands(fns: unknown, dataKinds: unknown, cnts: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const attrs = xaAirFnAttrs(fn);
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const sites = (() => {
      const c = (cnts.get(nm) ?? null);
      if ((c === null)) {
        return 0n;
      } else {
        return c;
      }
    })();
    const sizeP = al_or(xaAirVHasAttrP(attrs, "opt-size"), () => xaAirVHasAttrP(attrs, "wasm-compact"));
    const singleP = (
      al_bool((sites === 1n)) &&
      (
        al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "entry"))))) &&
        al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "ffi-export")))))
      )
    );
    const vecOk = (
      al_truthy(singleP)
        ? (
          al_bool(((dataKinds.get(sym("keep-frames")) ?? null) === null)) &&
          al_bool((!al_truthy(sizeP)))
        )
        : null
    );
    const ok0 = (
      al_truthy(xaAirOptLicmTagP(attrs, "loop-opt"))
        ? (
          (!(al_truthy(xaAirVHasAttrP(attrs, "wproof-body"))))
            ? (
              (!al_truthy(xaAirOptHInlineFnForbiddenAttrP(fn)))
                ? (
                  al_equal(xaAirFnCaps(fn), 0n)
                    ? (
                      (xaListLen(xaAirFnRets(fn)) === 1n)
                        ? (
                          (nb >= 2n)
                            ? (
                              (nb <= ((al_truthy(singleP) && al_truthy(vecOk)) ? 14n : 8n))
                                ? (
                                  al_truthy((al_truthy(sizeP) ? al_bool((sites === 1n)) : al_bool((sites >= 1n))))
                                    ? (
                                      (xaListLen(xaAirBlkParams(al_vec_ref(blocks, 0n))) === xaListLen(xaAirFnParams(fn)))
                                        ? (
                                          al_truthy(xaAirOptLlOneLhP(blocks, 0n, nb, 0n))
                                            ? al_bool((!(al_truthy(xaAirOptHInlineAcyclicP(blocks, xaAirFnBlkidx(fn))))))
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
    const ni = (
      al_truthy(ok0)
        ? xaAirOptLlBlksOk(blocks, 0n, nb, xaAirFnValtbl(fn), xaAirFnBlkidx(fn), mapPut(dataKinds, sym("trap-ok"), true), nm, vecOk, 0n, 0n, (al_truthy(singleP) ? (al_truthy(vecOk) ? 32n : 24n) : 16n))
        : -1n
    );
    return xaAirOptLlBuildCands(tail(fns), dataKinds, cnts, ((ni >= 0n) ? mapPut(acc, nm, cons(fn, ni)) : acc));
  }
}

/** Returns proven facts of call-site argument `opnd` in `caller`: `valtbl` facts plus `h.const` / `imm-i` fixnum fact. */
// local
function xaAirOptLlArgFacts(opnd: unknown, valtbl: unknown, blocks: unknown): unknown {
  const tg = xaAirVOpTag(opnd);
  if (al_eq(tg, sym("imm-i"))) {
    if (al_truthy(xaAirLFixnumFits(xaAirVOpArg1(opnd)))) {
      return ["fix"];
    } else {
      return null;
    }
  } else if (al_eq(tg, sym("imm-nil"))) {
    return [["tag", 7n]];
  } else if (al_eq(tg, sym("var"))) {
    const vn = xaAirVOpArg1(opnd);
    const ve = xaAirVValEntry(vn, valtbl);
    const fs = ((ve === null) ? null : nth(2n, ve));
    const b = ((ve === null) ? -1n : nth(3n, ve));
    const idx = ((ve === null) ? -1n : nth(4n, ve));
    if ((numberp(b) && (b >= 0n) && numberp(idx) && (idx >= 0n))) {
      const ins = al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, b)), idx);
      const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      const pf = ((al_equal(op, "call.rt") && pairp(as) && al_eq(xaAirVOpTag(head(as)), sym("imm-sym"))) ? (() => {
        const rn = al_str(xaAirVOpArg1(head(as)));
        if ((al_equal(rn, "rt_b_bytes_find_byte") ||
          al_equal(rn, "rt_b_bytes_skip_ws") ||
          al_equal(rn, "rt_b_bytes_scan_atom") ||
          al_equal(rn, "rt_b_bytes_find_json_special"))) {
          return "fix";
        } else if ((al_equal(rn, "rt_fbip_f64_vec_set") || al_equal(rn, "rt_b_f64_vec_set"))) {
          return ["kind", "f64-vec"];
        } else if ((al_equal(rn, "rt_fbip_f32_vec_set") || al_equal(rn, "rt_b_f32_vec_set"))) {
          return ["kind", "f32-vec"];
        } else if ((al_equal(rn, "rt_fbip_i64_vec_set") || al_equal(rn, "rt_b_i64_vec_set"))) {
          return ["kind", "i64-vec"];
        } else if ((al_equal(rn, "rt_fbip_i32_vec_set") || al_equal(rn, "rt_b_i32_vec_set"))) {
          return ["kind", "i32-vec"];
        } else if ((al_equal(rn, "rt_fbip_u8_vec_set") || al_equal(rn, "rt_b_u8_vec_set"))) {
          return ["kind", "u8-vec"];
        } else {
          return xaAirOptHDefProvenFact(op, as);
        }
      })() : ((al_equal(op, "h.const") &&
        pairp(as) &&
        al_eq(xaAirVOpTag(head(as)), sym("imm-i")) &&
        al_truthy(xaAirLFixnumFits(xaAirVOpArg1(head(as))))) ? ["range", xaAirVOpArg1(head(as)), xaAirVOpArg1(head(as))] : ((al_equal(op, "l.fix.word") &&
        pairp(as) &&
        al_eq(xaAirVOpTag(head(as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(head(as)))) &&
        ((xaAirVOpArg1(head(as)) & 7n) === 0n) &&
        al_truthy(xaAirLFixnumFits(al_div(xaAirVOpArg1(head(as)), 8n)))) ? (() => {
        const kv = al_div(xaAirVOpArg1(head(as)), 8n);
        return ["range", kv, kv];
      })() : ((al_equal(op, "l.fix.word") &&
        pairp(as) &&
        al_eq(xaAirVOpTag(head(as)), sym("var")) &&
        al_truthy(xaAirOptR16FixwordI32P(xaAirVOpArg1(head(as)), valtbl, blocks))) ? ["range", -2147483648n, 2147483647n] : (al_truthy(xaAirOptR16FixwordTag0P(ins)) ? "fix" : xaAirOptHDefProvenFact(op, as))))));
      const fs1 = ((pf === null) ? fs : xaAirOptFactsAdd(fs, pf));
      if ((pairp(pf) && al_equal(head(pf), "range"))) {
        return xaAirOptFactsAdd(fs1, "fix");
      } else {
        return fs1;
      }
    } else {
      return fs;
    }
  } else {
    return null;
  }
}

export function xaAirOptLlFactsCoverP(need: unknown, have: unknown): unknown {
  if ((need === null)) {
    return true;
  } else if (al_truthy(xaAirOptLicmFactsSubP([head(need)], have))) {
    return xaAirOptLlFactsCoverP(tail(need), have);
  } else if ((pairp(head(need)) &&
    al_equal(al_str(head(head(need))), "range") &&
    (xaListLen(head(need)) === 3n))) {
    const hr = xaAirOptBwRangeFact(have);
    if (((!(hr === null)) && (nth(1n, head(need)) <= head(hr)) && (tail(hr) <= nth(2n, head(need))))) {
      return xaAirOptLlFactsCoverP(tail(need), have);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

export function xaAirOptLlArgsOkP(cargs: unknown, cparams: unknown, valtbl: unknown, blocks: unknown): unknown {
  if (((cargs === null) && (cparams === null))) {
    return true;
  } else if (((cargs === null) || (cparams === null))) {
    return null;
  } else {
    const a = head(cargs);
    const p = head(cparams);
    const aty = xaAirVOpType(a, valtbl);
    const pfs = xaAirVParamFacts(p);
    if (((!(aty === null)) &&
      al_truthy(xaAirTypeEqP(aty, xaAirVParamType(p))) &&
      ((pfs === null) || al_truthy(xaAirOptLlFactsCoverP(pfs, xaAirOptLlArgFacts(a, valtbl, blocks)))))) {
      return xaAirOptLlArgsOkP(tail(cargs), tail(cparams), valtbl, blocks);
    } else {
      return null;
    }
  }
}

// local
function xaAirOptLlRetsCoverP(cblocks: readonly unknown[], b: bigint, nb: bigint, cvaltbl: unknown, needFacts: unknown): unknown {
  if (((needFacts === null) || (b >= nb))) {
    return true;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(cblocks, b));
    if (((!(tm === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "ret"))) {
      if (al_truthy(xaAirOptLlFactsCoverP(needFacts, xaAirOptLlArgFacts(head(xaAirTermArgs(tm)), cvaltbl, cblocks)))) {
        return xaAirOptLlRetsCoverP(cblocks, al_wrap((b + 1n)), nb, cvaltbl, needFacts);
      } else {
        return null;
      }
    } else {
      return xaAirOptLlRetsCoverP(cblocks, al_wrap((b + 1n)), nb, cvaltbl, needFacts);
    }
  }
}

/** Picks a fresh `ll<k>#` prefix unused by any block name in `blkidx` or SSA name in `valtbl`. */
// local
function xaAirOptLlFindFree(k: bigint, usedM: unknown): unknown {
  const pfx = ("ll" + al_str(k) + "#");
  if (usedM.has(pfx)) {
    return xaAirOptLlFindFree(al_wrap((k + 1n)), usedM);
  } else {
    return pfx;
  }
}

export function xaAirOptLlPickPfx(k: bigint, blkidx: unknown, valtbl: unknown): unknown {
  return xaAirOptLlFindFree(k, xaAirR5LlUsedPfx(valtbl, xaAirR5LlUsedPfx(blkidx, new Map())));
}

/** Builds `(vren . bren)` renaming maps for cloning every block, block param, and instruction dst of `cblocks`. */
export function xaAirOptLlRenMaps(cblocks: readonly unknown[], b: bigint, nb: bigint, pfx: unknown, vren: unknown, bren: unknown): unknown {
  if ((b >= nb)) {
    return cons(vren, bren);
  } else {
    const blk = al_vec_ref(cblocks, b);
    const v1 = xaAirOptLlRenPs(xaAirBlkParams(blk), pfx, vren);
    const v2 = xaAirOptLlRenIs(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), pfx, v1);
    return xaAirOptLlRenMaps(cblocks, al_wrap((b + 1n)), nb, pfx, v2, mapPut(bren, xaAirBlkName(blk), (pfx + xaAirBlkName(blk))));
  }
}

// local
function xaAirOptLlRenPs(ps: unknown, pfx: unknown, vren: unknown): unknown {
  if ((ps === null)) {
    return vren;
  } else {
    const nm = head(head(ps));
    return xaAirOptLlRenPs(tail(ps), pfx, mapPut(vren, nm, [sym("var"), (pfx + nm)]));
  }
}

// local
function xaAirOptLlRenIs(insts: readonly unknown[], i: bigint, n: bigint, pfx: unknown, vren: unknown): unknown {
  if ((i >= n)) {
    return vren;
  } else {
    return xaAirOptLlRenIs(insts, al_wrap((i + 1n)), n, pfx, xaAirOptLlRenPs(xaAirInstDsts(al_vec_ref(insts, i)), pfx, vren));
  }
}

/** Materializes any non-var `val` argument in `cargs` as an `h.const` temp; returns `(arg-ops . const-insts)`. */
export function xaAirOptLlPrepArgs(cargs: unknown, cparams: unknown, pfx: unknown, j: bigint, src: unknown, opsAcc: unknown, insAcc: unknown): unknown {
  if ((cargs === null)) {
    return cons(reverse(opsAcc), reverse(insAcc));
  } else {
    const a = head(cargs);
    const pty = al_str(xaAirVParamType(head(cparams)));
    if (((!al_truthy(xaAirOptLicmVarP(a))) && al_equal(pty, "val"))) {
      const tn = (pfx + "a" + al_str(j));
      const pf = xaAirOptHDefProvenFact("h.const", [a]);
      const ci = xaAirMkInst([[tn, "val"]], "h.const", [a], ((pf === null) ? null : [pf]), src, null);
      return xaAirOptLlPrepArgs(tail(cargs), tail(cparams), pfx, al_wrap((j + 1n)), src, cons([sym("var"), tn], opsAcc), cons(ci, insAcc));
    } else {
      return xaAirOptLlPrepArgs(tail(cargs), tail(cparams), pfx, al_wrap((j + 1n)), src, cons(a, opsAcc), insAcc);
    }
  }
}

/** Clones callee blocks `b..nb-1`, rewriting `ret r0` to `jump (post-name r0)` when `post-name` is non-empty. */
// local
function xaAirOptLlCloneBlks(cblocks: readonly unknown[], b: bigint, nb: bigint, vren: unknown, bren: unknown, postName: unknown, callSrc: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(cblocks, b);
    const tm = xaAirBlkTerm(blk);
    const top = xaAirOptLicmOpstr(xaAirTermOp(tm));
    const tsrc = (() => {
      const s = xaAirTermSrc(tm);
      if ((s === null)) {
        return callSrc;
      } else {
        return s;
      }
    })();
    const ntm = (
      (al_equal(top, "ret") && (al_len(postName) > 0n))
        ? (() => {
          const rv = xaAirOptBwRenOp(head(xaAirTermArgs(tm)), vren, bren);
          return xaAirMkTerm("jump", [[sym("blk-ref"), postName, [rv]]], tsrc, null);
        })()
        : xaAirOptBwRenTerm(tm, vren, bren, "", null)
    );
    const nblk = xaAirMkBlk(
      -1n,
      (bren.get(xaAirBlkName(blk)) ?? null),
      xaAirOptBwRenDefs(xaAirBlkParams(blk), vren, null),
      xaAirOptBwRenInsts(xaAirBlkInsts(blk), 0n, vren, bren, null),
      ntm,
      xaAirBlkAttrs(blk)
    );
    return xaAirOptLlCloneBlks(cblocks, al_wrap((b + 1n)), nb, vren, bren, postName, callSrc, cons(nblk, acc));
  }
}

/** Copies instructions `insts[i..end)` into a fresh vector. */
// local
function xaAirOptLlVecSlice(insts: readonly unknown[], i: bigint, end: bigint, acc: unknown): unknown {
  if ((i >= end)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirOptLlVecSlice(insts, al_wrap((i + 1n)), end, cons(al_vec_ref(insts, i), acc));
  }
}

/** Updates `fn`'s effect mask to cover inlined cyclic callee `cfn` (including cycle `div` bit 64 unless `fn` is `total`). */
export function xaAirOptLlMergeEff(fn: unknown, cfn: unknown): unknown {
  const fe = (() => {
    const e = xaAirFnEffects(fn);
    if (numberp(e)) {
      return e;
    } else {
      return 0n;
    }
  })();
  const ce = (() => {
    const e = xaAirFnEffects(cfn);
    if (numberp(e)) {
      return e;
    } else {
      return 0n;
    }
  })();
  const dv = (al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "total")) ? 0n : 64n);
  const ne = (fe | (ce | dv));
  if ((ne === fe)) {
    return fn;
  } else {
    return xaAirMkFn(
      xaAirFnName(fn),
      xaAirFnParams(fn),
      xaAirFnRets(fn),
      ne,
      xaAirFnCaps(fn),
      xaAirFnBlocks(fn),
      xaAirFnValtbl(fn),
      xaAirFnValord(fn),
      xaAirFnBlkidx(fn),
      xaAirFnAttrs(fn)
    );
  }
}

/**
 * Enforce effect-mask subsumption when inlining a callee with write/alloc/move/hp bits (bits 2|4|8|16 = 30):
 * every effect bit of `cfn` must already be present in the caller's effect mask `ceff` (which also runs `ll-merge-eff`).
 */
// local
function xaAirOptLlEffOkP(cfn: unknown, ceff: bigint): unknown {
  const e = (() => {
    const v = xaAirFnEffects(cfn);
    if (numberp(v)) {
      return v;
    } else {
      return 0n;
    }
  })();
  return (al_bool(((e & 30n) === 0n)) || al_bool(((e & ceff) === e)));
}

/**
 * Finds the first eligible leaf-loop call or tailcall in block `b`'s instructions/terminator.
 * Returns `('call b idx callee-fn ninsts)` or `('tc b -1 callee-fn ninsts)` or nil.
 */
// local
function xaAirOptLlFindInBlk(b: bigint, callerNm: unknown, callerRets: unknown, ceff: bigint, blocks: readonly unknown[], valtbl: unknown, cands: unknown, budget: bigint, nb: bigint, maxNb: bigint): unknown {
  const blk = al_vec_ref(blocks, b);
  const insts = xaAirBlkInsts(blk);
  const hit = xaAirOptLlFindInst(insts, 0n, al_len(insts), b, callerNm, ceff, blocks, valtbl, cands, budget, nb, maxNb);
  if ((!(hit === null))) {
    return hit;
  } else {
    const tm = xaAirBlkTerm(blk);
    if (((tm === null) || (!(xaAirTermAttrs(tm) === null)))) {
      return null;
    } else {
      const top = xaAirOptLicmOpstr(xaAirTermOp(tm));
      const tas = xaAirTermArgs(tm);
      if (((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
        pairp(tas) &&
        al_eq(xaAirVOpTag(head(tas)), sym("imm-sym")))) {
        const cnm = al_str(xaAirVOpArg1(head(tas)));
        const cent = (al_equal(cnm, callerNm) ? null : (cands.get(cnm) ?? null));
        if (((!(cent === null)) &&
          (tail(cent) <= budget) &&
          al_truthy(xaAirOptLlEffOkP(head(cent), ceff)) &&
          (al_wrap((nb + al_len(xaAirFnBlocks(head(cent))))) <= maxNb) &&
          al_equal(callerRets, xaAirFnRets(head(cent))) &&
          al_truthy(xaAirOptLlArgsOkP(tail(tas), xaAirFnParams(head(cent)), valtbl, blocks)))) {
          return [sym("tc"), b, -1n, head(cent), tail(cent)];
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** Scans `insts[i..n)` of block `b` for an eligible leaf-loop `call`/`call.u`. */
// local
function xaAirOptLlFindInst(insts: readonly unknown[], i: bigint, n: bigint, b: bigint, callerNm: unknown, ceff: bigint, blocks: readonly unknown[], valtbl: unknown, cands: unknown, budget: bigint, nb: bigint, maxNb: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    if (((al_equal(op, "call") || al_equal(op, "call.u")) &&
      pairp(ds) &&
      (tail(ds) === null) &&
      pairp(as) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
      (xaAirVGetAttr(xaAirInstAttrs(ins), "abi") === null) &&
      al_truthy(xaAirIpaCallOkP(ins, valtbl)))) {
      const cnm = al_str(xaAirVOpArg1(head(as)));
      const cent = (al_equal(cnm, callerNm) ? null : (cands.get(cnm) ?? null));
      const cfn = ((cent === null) ? null : head(cent));
      const cblks = ((cfn === null) ? null : xaAirFnBlocks(cfn));
      if (((!(cfn === null)) &&
        (tail(cent) <= budget) &&
        al_truthy(xaAirOptLlEffOkP(cfn, ceff)) &&
        (al_wrap((nb + al_wrap((al_len(cblks) + 1n)))) <= maxNb) &&
        al_truthy(xaAirOptHInlineDstsMatchP(ds, xaAirFnRets(cfn))) &&
        al_truthy(xaAirOptLlParamsOkP([[xaAirVDstName(head(ds)), xaAirVDstType(head(ds)), xaAirInstFacts(ins)]])) &&
        al_truthy(xaAirOptLlArgsOkP(tail(as), xaAirFnParams(cfn), valtbl, blocks)) &&
        al_truthy(xaAirR19llRetsCoverP(cfn, cblks, tail(as), valtbl, blocks, xaAirInstFacts(ins))))) {
        return [sym("call"), b, i, cfn, tail(cent)];
      } else {
        return xaAirOptLlFindInst(insts, al_wrap((i + 1n)), n, b, callerNm, ceff, blocks, valtbl, cands, budget, nb, maxNb);
      }
    } else {
      return xaAirOptLlFindInst(insts, al_wrap((i + 1n)), n, b, callerNm, ceff, blocks, valtbl, cands, budget, nb, maxNb);
    }
  }
}

/** Finds the first eligible leaf-loop call site across blocks `b..nb-1` with explicit max-nb cap. */
export function xaAirOptLlFindSiteEx(b: bigint, nb: bigint, callerNm: unknown, callerRets: unknown, ceff: bigint, blocks: readonly unknown[], valtbl: unknown, cands: unknown, budget: bigint, maxNb: bigint, hotOnlyP: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const hit = (
      (al_truthy(hotOnlyP) && al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "cold")))
        ? null
        : xaAirOptLlFindInBlk(b, callerNm, callerRets, ceff, blocks, valtbl, cands, budget, nb, maxNb)
    );
    if ((!(hit === null))) {
      return hit;
    } else {
      return xaAirOptLlFindSiteEx(al_wrap((b + 1n)), nb, callerNm, callerRets, ceff, blocks, valtbl, cands, budget, maxNb, hotOnlyP);
    }
  }
}

/** Inserts `extra` blocks right after block `b` (replacing `blocks[b]` with `new-b`), preserving hot block layout. */
export function xaAirOptLlSpliceBlks(blocks: readonly unknown[], i: bigint, nb: bigint, b: bigint, newB: unknown, extra: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else if ((i === b)) {
    return xaAirOptLlSpliceBlks(blocks, al_wrap((i + 1n)), nb, b, newB, extra, xaAirOptBwRevOnto(extra, cons(newB, acc)));
  } else {
    return xaAirOptLlSpliceBlks(blocks, al_wrap((i + 1n)), nb, b, newB, extra, cons(al_vec_ref(blocks, i), acc));
  }
}

/** Applies one leaf-loop inline site `hit` to `fn` and returns the rebuilt function. */
export function xaAirOptLlApplyPub(fn: unknown, hit: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  const valtbl = xaAirFnValtbl(fn);
  const kind = nth(0n, hit);
  const b = nth(1n, hit);
  const k = nth(2n, hit);
  const cfn = nth(3n, hit);
  const cblocks = xaAirFnBlocks(cfn);
  const cnb = al_len(cblocks);
  const blk = al_vec_ref(blocks, b);
  const insts = xaAirBlkInsts(blk);
  const pfx = xaAirOptLlPickPfx(0n, blkidx, valtbl);
  const rm = xaAirOptLlRenMaps(cblocks, 0n, cnb, pfx, new Map(), new Map());
  const vren = head(rm);
  const bren = tail(rm);
  const centry = (bren.get(xaAirBlkName(al_vec_ref(cblocks, 0n))) ?? null);
  if (al_eq(kind, sym("tc"))) {
    const tm = xaAirBlkTerm(blk);
    const tsrc = xaAirTermSrc(tm);
    const pa = xaAirOptLlPrepArgs(tail(xaAirTermArgs(tm)), xaAirFnParams(cfn), pfx, 0n, tsrc, null, null);
    const ninsts = ((tail(pa) === null) ? insts : xaAirOptLicmVecAppend(insts, 0n, al_len(insts), tail(pa), null));
    const ntm = xaAirMkTerm("jump", [[sym("blk-ref"), centry, head(pa)]], tsrc, null);
    const nblk = xaAirMkBlk(-1n, xaAirBlkName(blk), xaAirBlkParams(blk), ninsts, ntm, xaAirBlkAttrs(blk));
    const cblks = xaAirOptLlCloneBlks(cblocks, 0n, cnb, vren, bren, "", tsrc, null);
    return xaAirOptLlMergeEff(xaAirOptRebuildFn(fn, xaAirOptLlSpliceBlks(blocks, 0n, nb, b, nblk, cblks, null)), cfn);
  } else {
    const ins = al_vec_ref(insts, k);
    const csrc = xaAirInstSrc(ins);
    const d0 = head(xaAirInstDsts(ins));
    const dfacts = xaAirInstFacts(ins);
    const pdef = (
      (dfacts === null)
        ? [xaAirVDstName(d0), xaAirVDstType(d0)]
        : [xaAirVDstName(d0), xaAirVDstType(d0), dfacts]
    );
    const pa = xaAirOptLlPrepArgs(tail(xaAirInstArgs(ins)), xaAirFnParams(cfn), pfx, 0n, csrc, null, null);
    const pre0 = xaAirOptLlVecSlice(insts, 0n, k, null);
    const prei = ((tail(pa) === null) ? pre0 : xaAirOptLicmVecAppend(pre0, 0n, al_len(pre0), tail(pa), null));
    const postNm = (pfx + "post");
    const preBlk = xaAirMkBlk(
      -1n,
      xaAirBlkName(blk),
      xaAirBlkParams(blk),
      prei,
      xaAirMkTerm("jump", [[sym("blk-ref"), centry, head(pa)]], csrc, null),
      xaAirBlkAttrs(blk)
    );
    const postBlk = xaAirMkBlk(
      -1n,
      postNm,
      [pdef],
      xaAirOptLlVecSlice(insts, al_wrap((k + 1n)), al_len(insts), null),
      xaAirBlkTerm(blk),
      null
    );
    const cblks = xaAirOptLlCloneBlks(cblocks, 0n, cnb, vren, bren, postNm, csrc, null);
    return xaAirOptLlMergeEff(xaAirOptRebuildFn(
      fn,
      xaAirOptLlSpliceBlks(blocks, 0n, nb, b, preBlk, xaAppendFast(cblks, [postBlk]), null)
    ), cfn);
  }
}

export function xaAirOptLlFnLoop(fn: unknown, cands: unknown, rem: bigint, budget: bigint): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const ceff = (() => {
    const v = xaAirFnEffects(fn);
    if (numberp(v)) {
      return v;
    } else {
      return 0n;
    }
  })();
  if (((rem <= 0n) || (budget <= 0n) || (nb > 190n))) {
    return fn;
  } else {
    const hit = xaAirOptLlFindSiteEx(0n, nb, xaAirFnName(fn), xaAirFnRets(fn), ceff, blocks, xaAirFnValtbl(fn), cands, budget, 220n, null);
    if ((hit === null)) {
      return fn;
    } else {
      return xaAirOptLlFnLoop(xaAirOptLlApplyPub(fn, hit), cands, al_wrap((rem - 1n)), al_wrap((budget - nth(4n, hit))));
    }
  }
}

export function xaAirOptLlMapFns(fns: unknown, cands: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const attrs = xaAirFnAttrs(fn);
    const blocks = xaAirFnBlocks(fn);
    const nfn = (
      (al_truthy(xaAirOptLicmTagP(attrs, "loop-opt")) &&
        (!al_truthy(xaAirIpaTopInitP(fn))) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "wproof-body")))) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "pure")))) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "noalloc")))) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "total")))) &&
        (!(al_truthy(xaAirOptHasHandlerP(blocks, 0n, al_len(blocks))))))
        ? xaAirOptLlFnLoop(fn, cands, 8n, 140n)
        : fn
    );
    return xaAirOptLlMapFns(tail(fns), cands, cons(nfn, acc));
  }
}

/** Count direct calls across live functions (including any closure/fn-ref `imm-sym` referenced function!). */
// local
function xaAirOptLlCntLiveFns(fns: unknown, refM: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const at = xaAirFnAttrs(fn);
    const live = (
      refM.has(nm)
        ? true
        : al_or(
          xaAirVHasAttrP(at, "entry"),
          () => al_or(
            xaAirVHasAttrP(at, "ffi-export"),
            () => (
              al_bool((!(al_truthy(xaAirVHasAttrP(at, "mod-local"))))) &&
              al_bool((!(al_truthy(xaAirVHasAttrP(at, "closed-world")))))
            )
          )
        )
    );
    return xaAirOptLlCntLiveFns(tail(fns), refM, (
      al_truthy(live)
        ? (() => {
          const blks = xaAirFnBlocks(fn);
          return xaAirOptLlCntBlks(blks, 0n, al_len(blks), acc);
        })()
        : acc
    ));
  }
}

// local
function xaAirOptLlRound(fns: unknown, dataKinds: unknown): unknown {
  const refM = xaAirR7mRefFns(fns, new Map());
  const cnts = xaAirOptLlCntLiveFns(fns, refM, new Map());
  const cands = xaAirOptLlBuildCands(fns, dataKinds, cnts, new Map());
  if ((al_len(cands) === 0n)) {
    return fns;
  } else {
    return xaAirOptLlMapFns(fns, cands, null);
  }
}

export function xaAirOptHInlineLeafLoopsFns(fns: unknown, dataKinds: unknown): unknown {
  const f1 = xaAirOptLlRound(fns, dataKinds);
  const f2 = (al_eq(f1, fns) ? fns : xaAirOptLlRound(f1, dataKinds));
  return xaAirOptHFuseMutualTcFns(f2, dataKinds);
}

/** Recognizes a plain scalar instruction whose only destination is the requested SSA name. */
// local
function xaAirOptLGuardDefP(ins: unknown, name: unknown, op: unknown, ty: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  return (
    pairp(ds) &&
    (
      al_bool((tail(ds) === null)) &&
      (
        al_equal(xaAirVDstName(head(ds)), name) &&
        (
          al_equal(xaAirVDstType(head(ds)), ty) &&
          (
            al_equal(xaAirInstOp(ins), op) &&
            (al_bool((xaAirInstFacts(ins) === null)) && al_bool((xaAirInstAttrs(ins) === null)))
          )
        )
      )
    )
  );
}

/** Hoist `word & 7 == 1` past `word == 7`, moving the original nil comparison only when its old terminator is the sole user. */
// local
function xaAirOptLPairFirstRewrite(b: unknown, p: unknown, pi: unknown, pn: unknown, pa: unknown, n: unknown, s: unknown, si: unknown, st: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, nilTest: unknown): unknown {
  const sn = al_len(si);
  const ma = al_at(si, al_wrap((sn - 2n)));
  const te = al_at(si, al_wrap((sn - 1n)));
  const sa = xaAirTermArgs(st);
  const m = xaAirOptLKgfVarImm(xaAirInstArgs(ma));
  const c = xaAirOptLKgfVarImm(xaAirInstArgs(te));
  const err = nth(2n, sa);
  const errId = (blkidx.get(xaAirVOpArg1(err)) ?? null);
  if ((pairp(m) &&
    al_equal(tail(m), 7n) &&
    pairp(c) &&
    al_equal(tail(c), 1n) &&
    al_truthy((
      (sn === 2n)
        ? al_equal(head(m), head(n))
        : (() => {
          const v = al_at(si, 0n);
          const pv = al_at(pi, al_wrap((pn - 2n)));
          return (
            al_truthy(xaAirOptLGuardDefP(v, head(m), "l.val.bits", "i64"))
              ? (
                al_truthy(xaAirOptLGuardDefP(pv, head(n), "l.val.bits", "i64"))
                  ? al_equal(xaAirInstArgs(v), xaAirInstArgs(pv))
                  : null
              )
              : null
          );
        })()
    )) &&
    al_equal(xaAirVValType(head(n), valtbl), "i64") &&
    al_truthy(xaAirOptLGuardDefP(ma, head(c), "l.and", "i64")) &&
    al_eq(xaAirVOpTag(head(sa)), sym("var")) &&
    al_truthy(xaAirOptLGuardDefP(te, xaAirVOpArg1(head(sa)), "l.eq", "b1")) &&
    (!(errId === null)) &&
    (errId > 0n) &&
    (!(errId === b)) &&
    (!(al_equal(xaAirVOpArg1(nth(1n, sa)), xaAirVOpArg1(err)))) &&
    al_truthy((() => {
      const eb = al_at(blocks, errId);
      return (
        al_bool((al_len(xaAirBlkInsts(eb)) === 0n)) &&
        (
          al_equal(xaAirTermOp(xaAirBlkTerm(eb)), "trap") &&
          al_equal(xaAirTermArgs(xaAirBlkTerm(eb)), [[sym("imm-sym"), "pair"]])
        )
      );
    })()) &&
    al_truthy((() => {
      const name = xaAirVOpArg1(head(pa));
      return al_equal(((xaAirOptLFdCountWant(blocks, 0n, al_len(blocks), mapPut(new Map(), name, true), new Map())).get(name) ?? null), 1n);
    })()))) {
    const src = xaAirTermSrc(st);
    const si1 = [nilTest];
    const pi1 = xaAirListToVec(reverse(xaAirOptVecToRevList(si, 0n, sn, xaAirOptVecToRevList(pi, 0n, al_wrap((pn - 1n)), null))));
    const pt1 = xaAirMkTerm("br", [head(sa), nth(1n, sa), nth(2n, pa)], src, null);
    const st1 = xaAirMkTerm("br", [head(pa), nth(1n, pa), err], src, null);
    const p1 = xaAirMkBlk(b, xaAirBlkName(p), xaAirBlkParams(p), pi1, pt1, xaAirBlkAttrs(p));
    const s1 = xaAirMkBlk(xaAirBlkId(s), xaAirBlkName(s), null, si1, st1, ["cold"]);
    return [p1, xaAirBlkId(s), s1];
  } else {
    return null;
  }
}

/** Checks whether loop-header block `b` matches a nil-first list loop and returns `(p1 sid s1)` or nil. */
// local
function xaAirOptLPairFirstBlk(b: unknown, blocks: unknown, blkidx: unknown, inCnt: unknown, valtbl: unknown): unknown {
  const p = al_at(blocks, b);
  const pi = xaAirBlkInsts(p);
  const pn = al_len(pi);
  const pt = xaAirBlkTerm(p);
  if (((pn >= 2n) &&
    al_equal(xaAirTermOp(pt), "br") &&
    (xaAirTermAttrs(pt) === null) &&
    al_truthy(xaAirOptTagsHasP(xaAirBlkAttrs(p), "loop-header")))) {
    const pa = xaAirTermArgs(pt);
    const nilTest = al_at(pi, al_wrap((pn - 1n)));
    const n = (
      (al_eq(xaAirVOpTag(head(pa)), sym("var")) &&
        al_truthy(xaAirOptLGuardDefP(nilTest, xaAirVOpArg1(head(pa)), "l.eq", "b1")))
        ? xaAirOptLKgfVarImm(xaAirInstArgs(nilTest))
        : null
    );
    const second = nth(2n, pa);
    const sid = (
      (pairp(n) &&
        al_equal(tail(n), 7n) &&
        (xaAirVOpArg2(second) === null) &&
        (!(al_equal(xaAirVOpArg1(nth(1n, pa)), xaAirVOpArg1(second)))))
        ? (blkidx.get(xaAirVOpArg1(second)) ?? null)
        : null
    );
    if (((!(sid === null)) && (sid > 0n) && (!(sid === b)) && al_equal((inCnt.get(sid) ?? null), 1n))) {
      const s = al_at(blocks, sid);
      const si = xaAirBlkInsts(s);
      const st = xaAirBlkTerm(s);
      if ((((al_len(si) === 2n) || (al_len(si) === 3n)) &&
        (xaAirBlkParams(s) === null) &&
        (xaAirBlkAttrs(s) === null) &&
        al_equal(xaAirTermOp(st), "br") &&
        (xaAirTermAttrs(st) === null))) {
        return xaAirOptLPairFirstRewrite(b, p, pi, pn, pa, n, s, si, st, blocks, blkidx, valtbl, nilTest);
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

/** Loops over all blocks `b..nb-1` collecting disjoint pair-first loop-header rewrites into `acc`. */
// local
function xaAirOptLPairFirstLoop(b: unknown, nb: unknown, blocks: unknown, blkidx: unknown, inCnt: unknown, valtbl: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    if ((al_len(acc) === 0n)) {
      return null;
    } else {
      return acc;
    }
  } else {
    const r = (acc.has(b) ? null : xaAirOptLPairFirstBlk(b, blocks, blkidx, inCnt, valtbl));
    return xaAirOptLPairFirstLoop(al_wrap((b + 1n)), nb, blocks, blkidx, inCnt, valtbl, (
      ((!(r === null)) && (!(acc.has(nth(1n, r)))))
        ? mapPut(mapPut(acc, b, nth(0n, r)), nth(1n, r), nth(2n, r))
        : acc
    ));
  }
}

/** Public entry flipping every eligible nil-first list loop header in `blocks` to pair-first. */
export function xaAirOptLPairFirst(blocks: unknown, blkidx: unknown, inCnt: unknown, valtbl: unknown): unknown {
  return xaAirOptLPairFirstLoop(0n, al_len(blocks), blocks, blkidx, inCnt, valtbl, new Map());
}

/** Builds `var-name -> (blk-id . inst)` for every single-result instruction across blocks `b..nb-1`. */
// local
function xaAirOptSbDefsIs(insts: readonly unknown[], i: bigint, n: bigint, b: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    return xaAirOptSbDefsIs(insts, al_wrap((i + 1n)), n, b, ((pairp(ds) && (tail(ds) === null)) ? mapPut(acc, xaAirVDstName(head(ds)), cons(b, ins)) : acc));
  }
}

/** Walks blocks `b..nb-1` collecting single-result instruction definitions. */
// local
function xaAirOptSbDefsBs(blocks: readonly unknown[], b: bigint, nb: bigint, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirOptSbDefsBs(blocks, al_wrap((b + 1n)), nb, xaAirOptSbDefsIs(insts, 0n, al_len(insts), b, acc));
  }
}

/** True when `ln` is `(l.load (type i64) (var s-nm) (i 6))`. */
// local
function xaAirOptSbStrLenP(ln: unknown, sNm: unknown, defM: unknown): unknown {
  const e = (defM.get(ln) ?? null);
  if ((e === null)) {
    return null;
  } else {
    const ins = tail(e);
    const as = xaAirInstArgs(ins);
    return (
      al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.load")
        ? (
          (xaListLen(as) === 3n)
            ? (
              pairp(nth(0n, as))
                ? (
                  al_eq(head(nth(0n, as)), sym("imm-type"))
                    ? (
                      al_equal(al_str(nth(1n, nth(0n, as))), "i64")
                        ? (
                          al_truthy(xaAirOptLicmVarP(nth(1n, as)))
                            ? (al_equal(nth(1n, nth(1n, as)), sNm) && al_equal(xaAirOptLoopImm(nth(2n, as)), 6n))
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

/** True when `cn` is `(l.ult (var idx-nm) (var len-nm))` against `s-nm`'s length. */
// local
function xaAirOptSbUltLenP(cn: unknown, idxNm: unknown, sNm: unknown, defM: unknown): unknown {
  const e = (defM.get(cn) ?? null);
  if ((e === null)) {
    return null;
  } else {
    const ins = tail(e);
    const as = xaAirInstArgs(ins);
    return (
      al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.ult")
        ? (
          (xaListLen(as) === 2n)
            ? (
              al_truthy(xaAirOptLicmVarP(nth(0n, as)))
                ? (
                  al_equal(nth(1n, nth(0n, as)), idxNm)
                    ? (
                      al_truthy(xaAirOptLicmVarP(nth(1n, as)))
                        ? xaAirOptSbStrLenP(nth(1n, nth(1n, as)), sNm, defM)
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

/** True when `cn` is `(l.eq (l.and (var bits-nm) (i 7)) (i 0))`. */
// local
function xaAirOptSbFixChkP(cn: unknown, bitsNm: unknown, defM: unknown): unknown {
  const e = (defM.get(cn) ?? null);
  if ((e === null)) {
    return null;
  } else {
    const ins = tail(e);
    const as = xaAirInstArgs(ins);
    return (
      al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.eq")
        ? (
          (xaListLen(as) === 2n)
            ? (
              al_truthy(xaAirOptLicmVarP(nth(0n, as)))
                ? (
                  al_equal(xaAirOptLoopImm(nth(1n, as)), 0n)
                    ? (() => {
                      const me = (defM.get(nth(1n, nth(0n, as))) ?? null);
                      return (
                        (!(me === null))
                          ? (
                            al_equal(xaAirOptLicmOpstr(xaAirInstOp(tail(me))), "l.and")
                              ? (() => {
                                const mas = xaAirInstArgs(tail(me));
                                return (
                                  (xaListLen(mas) === 2n)
                                    ? (
                                      al_truthy(xaAirOptLicmVarP(nth(0n, mas)))
                                        ? (al_equal(nth(1n, nth(0n, mas)), bitsNm) && al_equal(xaAirOptLoopImm(nth(1n, mas)), 7n))
                                        : null
                                    )
                                    : null
                                );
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
}

/** True when `b` is strictly dominated by the true arm of a `br` satisfying `kind` (`'ult` or `'fix`). */
// local
function xaAirOptSbDomTrueP(b: bigint, blocks: readonly unknown[], blkidx: unknown, predsM: unknown, idom: unknown, defM: unknown, kind: unknown, a: unknown, bArg: unknown, steps: bigint): unknown {
  const p = (idom.get(b) ?? null);
  if (((p === null) || (p === b) || (steps <= 0n))) {
    return null;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, p));
    const hit = (
      (!(tm === null))
        ? (
          al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br")
            ? (
              al_equal((predsM.get(b) ?? null), [p])
                ? (() => {
                  const tas = xaAirTermArgs(tm);
                  const c = nth(0n, tas);
                  const tr = nth(1n, tas);
                  const fr = nth(2n, tas);
                  return (
                    al_truthy(xaAirOptLicmVarP(c))
                      ? (
                        al_truthy(xaAirOptLoopRefP(tr))
                          ? (
                            al_truthy(xaAirOptLoopRefP(fr))
                              ? (
                                al_equal((blkidx.get(nth(1n, tr)) ?? null), b)
                                  ? (
                                    (!(al_equal((blkidx.get(nth(1n, fr)) ?? null), b)))
                                      ? (
                                        al_eq(kind, sym("ult"))
                                          ? xaAirOptSbUltLenP(nth(1n, c), a, bArg, defM)
                                          : xaAirOptSbFixChkP(nth(1n, c), a, defM)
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
                })()
                : null
            )
            : null
        )
        : null
    );
    if (al_truthy(hit)) {
      return true;
    } else {
      return xaAirOptSbDomTrueP(p, blocks, blkidx, predsM, idom, defM, kind, a, bArg, al_wrap((steps - 1n)));
    }
  }
}

/** True when `vn` is proven a fixnum at block `b`. */
// local
function xaAirOptSbProvenFixP(vn: unknown, bitsNm: unknown, b: bigint, blocks: readonly unknown[], blkidx: unknown, predsM: unknown, idom: unknown, defM: unknown, valtbl: unknown): unknown {
  return al_or(
    xaAirVHasFactP(xaAirOptLicmFactsOf(vn, valtbl), "fix"),
    () => xaAirOptSbDomTrueP(b, blocks, blkidx, predsM, idom, defM, sym("fix"), bitsNm, null, 8n)
  );
}

/** Returns `(arg-bits-var)` when `arg-nm` matches untagged `idx-nm` at block `b` (delta 0 or 1..8), else nil. */
// local
function xaAirOptSbMatchIdx(argNm: unknown, idxNm: unknown, b: bigint, blocks: readonly unknown[], blkidx: unknown, predsM: unknown, idom: unknown, defM: unknown, valtbl: unknown): unknown {
  const ie = (defM.get(idxNm) ?? null);
  if ((ie === null)) {
    return null;
  } else {
    const iins = tail(ie);
    const iop = xaAirOptLicmOpstr(xaAirInstOp(iins));
    const ias = xaAirInstArgs(iins);
    if ((al_equal(iop, "l.sar") &&
      (xaListLen(ias) === 2n) &&
      al_truthy(xaAirOptLicmVarP(nth(0n, ias))) &&
      al_equal(xaAirOptLoopImm(nth(1n, ias)), 3n))) {
      const bnm = nth(1n, nth(0n, ias));
      const be = (defM.get(bnm) ?? null);
      if (((!(be === null)) &&
        al_equal(xaAirOptLicmOpstr(xaAirInstOp(tail(be))), "l.val.bits") &&
        al_truthy((() => {
          const bas = xaAirInstArgs(tail(be));
          return (
            (xaListLen(bas) === 1n)
              ? (
                al_truthy(xaAirOptLicmVarP(head(bas)))
                  ? (
                    al_equal(nth(1n, head(bas)), argNm)
                      ? xaAirOptSbProvenFixP(argNm, bnm, b, blocks, blkidx, predsM, idom, defM, valtbl)
                      : null
                  )
                  : null
              )
              : null
          );
        })()))) {
        return bnm;
      } else {
        return null;
      }
    } else if ((al_equal(iop, "l.add") &&
      (xaListLen(ias) === 2n) &&
      al_truthy(xaAirOptLicmVarP(nth(0n, ias))) &&
      al_truthy((() => {
        const d = xaAirOptLoopImm(nth(1n, ias));
        return (numberp(d) && (al_bool((d >= 1n)) && al_bool((d <= 8n))));
      })()))) {
      const d = xaAirOptLoopImm(nth(1n, ias));
      const s0e = (defM.get(nth(1n, nth(0n, ias))) ?? null);
      const ae = (defM.get(argNm) ?? null);
      if (((s0e === null) ||
        (ae === null) ||
        (!(al_equal(xaAirOptLicmOpstr(xaAirInstOp(tail(s0e))), "l.sar"))) ||
        (!(al_equal(xaAirOptLicmOpstr(xaAirInstOp(tail(ae))), "l.fix.word"))))) {
        return null;
      } else {
        const s0as = xaAirInstArgs(tail(s0e));
        const aas = xaAirInstArgs(tail(ae));
        const sumnm = (
          ((xaListLen(aas) === 1n) && al_truthy(xaAirOptLicmVarP(head(aas))))
            ? nth(1n, head(aas))
            : null
        );
        const sume = ((sumnm === null) ? null : (defM.get(sumnm) ?? null));
        if (((sume === null) ||
          (!(xaListLen(s0as) === 2n)) ||
          (!(al_equal(xaAirOptLoopImm(nth(1n, s0as)), 3n))) ||
          (!(al_truthy(xaAirOptLicmVarP(nth(0n, s0as))))) ||
          (!(al_equal(xaAirOptLicmOpstr(xaAirInstOp(tail(sume))), "l.add"))))) {
          return null;
        } else {
          const bnm = nth(1n, nth(0n, s0as));
          const sumas = xaAirInstArgs(tail(sume));
          const be = (defM.get(bnm) ?? null);
          if (((xaListLen(sumas) === 2n) &&
            al_truthy(xaAirOptLicmVarP(nth(0n, sumas))) &&
            al_equal(nth(1n, nth(0n, sumas)), bnm) &&
            al_equal(xaAirOptLoopImm(nth(1n, sumas)), al_wrap((d * 8n))) &&
            (!(be === null)) &&
            al_equal(xaAirOptLicmOpstr(xaAirInstOp(tail(be))), "l.val.bits") &&
            al_truthy((() => {
              const bas = xaAirInstArgs(tail(be));
              return (
                (xaListLen(bas) === 1n)
                  ? (
                    al_truthy(xaAirOptLicmVarP(head(bas)))
                      ? xaAirOptSbProvenFixP(nth(1n, head(bas)), bnm, b, blocks, blkidx, predsM, idom, defM, valtbl)
                      : null
                  )
                  : null
              );
            })()))) {
            return sumnm;
          } else {
            return null;
          }
        }
      }
    } else {
      return null;
    }
  }
}

/** Scans block `cur` for `(l.zext i64 (l.loadx i8 s-nm idx 1 14))` matching `arg-nm` at pred `p`; returns `(b-var . bits-var)`. */
// local
function xaAirOptSbScanPre(insts: readonly unknown[], i: bigint, n: bigint, sNm: unknown, argNm: unknown, p: bigint, blocks: readonly unknown[], blkidx: unknown, predsM: unknown, idom: unknown, defM: unknown, valtbl: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    if ((al_equal(op, "l.zext") &&
      pairp(ds) &&
      (tail(ds) === null) &&
      (xaListLen(as) === 2n) &&
      pairp(nth(0n, as)) &&
      al_equal(al_str(nth(1n, nth(0n, as))), "i64") &&
      al_truthy(xaAirOptLicmVarP(nth(1n, as))))) {
      const le = (defM.get(nth(1n, nth(1n, as))) ?? null);
      if (((!(le === null)) && al_equal(xaAirOptLicmOpstr(xaAirInstOp(tail(le))), "l.loadx"))) {
        const las = xaAirInstArgs(tail(le));
        const idxNm = (
          ((xaListLen(las) === 5n) &&
            pairp(nth(0n, las)) &&
            al_equal(al_str(nth(1n, nth(0n, las))), "i8") &&
            al_truthy(xaAirOptLicmVarP(nth(1n, las))) &&
            al_equal(nth(1n, nth(1n, las)), sNm) &&
            al_truthy(xaAirOptLicmVarP(nth(2n, las))) &&
            al_equal(xaAirOptLoopImm(nth(3n, las)), 1n) &&
            al_equal(xaAirOptLoopImm(nth(4n, las)), 14n))
            ? nth(1n, nth(2n, las))
            : null
        );
        const bv = (
          ((!(idxNm === null)) &&
            al_truthy(xaAirOptSbDomTrueP(p, blocks, blkidx, predsM, idom, defM, sym("ult"), idxNm, sNm, 6n)))
            ? xaAirOptSbMatchIdx(argNm, idxNm, p, blocks, blkidx, predsM, idom, defM, valtbl)
            : null
        );
        if ((!(bv === null))) {
          return cons(xaAirVDstName(head(ds)), bv);
        } else {
          return xaAirOptSbScanPre(insts, al_wrap((i + 1n)), n, sNm, argNm, p, blocks, blkidx, predsM, idom, defM, valtbl);
        }
      } else {
        return xaAirOptSbScanPre(insts, al_wrap((i + 1n)), n, sNm, argNm, p, blocks, blkidx, predsM, idom, defM, valtbl);
      }
    } else {
      return xaAirOptSbScanPre(insts, al_wrap((i + 1n)), n, sNm, argNm, p, blocks, blkidx, predsM, idom, defM, valtbl);
    }
  }
}

/** Walks up `cur`'s dominator chain (<= 6 steps) seeking `(b-var . bits-var)` for `(s-nm, arg-nm)`. */
// local
function xaAirOptSbFindPre(cur: bigint, p: bigint, sNm: unknown, argNm: unknown, blocks: readonly unknown[], blkidx: unknown, predsM: unknown, idom: unknown, defM: unknown, valtbl: unknown, steps: bigint): unknown {
  const insts = xaAirBlkInsts(al_vec_ref(blocks, cur));
  const hit = xaAirOptSbScanPre(insts, 0n, al_len(insts), sNm, argNm, p, blocks, blkidx, predsM, idom, defM, valtbl);
  if ((!(hit === null))) {
    return hit;
  } else {
    const par = (idom.get(cur) ?? null);
    if (((par === null) || (par === cur) || (steps <= 0n))) {
      return null;
    } else {
      return xaAirOptSbFindPre(par, p, sNm, argNm, blocks, blkidx, predsM, idom, defM, valtbl, al_wrap((steps - 1n)));
    }
  }
}

/**
 * Resolves optional 1-param empty forwarding jump `b -> target` (such as `lb_5 ((r13 val)) (jump cdj_5 r13)`),
 * only when its parameter has a single use (the forwarding jump itself) so bypassing `b` preserves SSA dominance.
 */
// local
function xaAirOptSbPeelFwd(b: bigint, blocks: readonly unknown[], blkidx: unknown): unknown {
  const blk = al_vec_ref(blocks, b);
  const ps = xaAirBlkParams(blk);
  const tm = xaAirBlkTerm(blk);
  if (((b > 0n) &&
    (al_len(xaAirBlkInsts(blk)) === 0n) &&
    (xaAirBlkAttrs(blk) === null) &&
    pairp(ps) &&
    (tail(ps) === null) &&
    (!(tm === null)) &&
    al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "jump") &&
    al_truthy((() => {
      const ref = head(xaAirTermArgs(tm));
      const eas = (al_truthy(xaAirOptLoopRefP(ref)) ? nth(2n, ref) : null);
      const pnm = xaAirVParamName(head(ps));
      return (
        pairp(eas)
          ? (
            (tail(eas) === null)
              ? (
                al_truthy(xaAirOptLicmVarP(head(eas)))
                  ? (
                    al_equal(nth(1n, head(eas)), pnm) &&
                    al_equal(((xaAirOptLFdCountWant(blocks, 0n, al_len(blocks), mapPut(new Map(), pnm, true), new Map())).get(pnm) ?? null), 1n)
                  )
                  : null
              )
              : null
          )
          : null
      );
    })()))) {
    const tid = (blkidx.get(nth(1n, head(xaAirTermArgs(tm)))) ?? null);
    if ((numberp(tid) && (!(tid === b)))) {
      return tid;
    } else {
      return b;
    }
  } else {
    return b;
  }
}

/**
 * Matches `B_load` ending in `(l.loadx i8) -> (l.zext i64) -> [(l.shl 3) -> [l.fix.word]] -> (l.eq _ K|8*K) -> br`.
 * Returns `(b-load K t-ref f-ref bval-nm bz-nm bsh-nm)` or nil.
 */
// local
function xaAirOptSbMatchLoad(bLoad: bigint, sNm: unknown, idxV: unknown, trArgs: unknown, blocks: readonly unknown[], blkidx: unknown): unknown {
  const lblk = al_vec_ref(blocks, bLoad);
  const lps = xaAirBlkParams(lblk);
  const linsts = xaAirBlkInsts(lblk);
  const ni = al_len(linsts);
  const tm = xaAirBlkTerm(lblk);
  const idxRef = ((lps === null) ? idxV : ((pairp(lps) &&
    (tail(lps) === null) &&
    al_equal(al_str(xaAirVParamType(head(lps))), "i64") &&
    pairp(trArgs) &&
    (tail(trArgs) === null) &&
    al_truthy(xaAirOptLicmVarP(head(trArgs))) &&
    al_equal(nth(1n, head(trArgs)), idxV)) ? xaAirVParamName(head(lps)) : null));
  if (((idxRef === null) ||
    (ni < 3n) ||
    (ni > 5n) ||
    (tm === null) ||
    (!(al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br"))) ||
    al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(lblk), "handler")) ||
    al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(lblk), "loop-header")))) {
    return null;
  } else {
    const i0 = al_vec_ref(linsts, 0n);
    const i1 = al_vec_ref(linsts, 1n);
    const iCmp = al_vec_ref(linsts, al_wrap((ni - 1n)));
    const d0 = xaAirInstDsts(i0);
    const a0 = xaAirInstArgs(i0);
    const d1 = xaAirInstDsts(i1);
    const a1 = xaAirInstArgs(i1);
    const b8 = (
      (al_equal(xaAirOptLicmOpstr(xaAirInstOp(i0)), "l.loadx") &&
        pairp(d0) &&
        (tail(d0) === null) &&
        (xaListLen(a0) === 5n) &&
        pairp(nth(0n, a0)) &&
        al_equal(al_str(nth(1n, nth(0n, a0))), "i8") &&
        al_truthy(xaAirOptLicmVarP(nth(1n, a0))) &&
        al_equal(nth(1n, nth(1n, a0)), sNm) &&
        al_truthy(xaAirOptLicmVarP(nth(2n, a0))) &&
        al_equal(nth(1n, nth(2n, a0)), idxRef) &&
        al_equal(xaAirOptLoopImm(nth(3n, a0)), 1n) &&
        al_equal(xaAirOptLoopImm(nth(4n, a0)), 14n))
        ? xaAirVDstName(head(d0))
        : null
    );
    const bz = (
      ((!(b8 === null)) &&
        al_equal(xaAirOptLicmOpstr(xaAirInstOp(i1)), "l.zext") &&
        pairp(d1) &&
        (tail(d1) === null) &&
        (xaListLen(a1) === 2n) &&
        al_truthy(xaAirOptLicmVarP(nth(1n, a1))) &&
        al_equal(nth(1n, nth(1n, a1)), b8))
        ? xaAirVDstName(head(d1))
        : null
    );
    const bsh = (
      ((!(bz === null)) && (ni >= 4n))
        ? (() => {
          const i2 = al_vec_ref(linsts, 2n);
          const d2 = xaAirInstDsts(i2);
          const a2 = xaAirInstArgs(i2);
          if ((al_equal(xaAirOptLicmOpstr(xaAirInstOp(i2)), "l.shl") &&
            pairp(d2) &&
            (tail(d2) === null) &&
            (xaListLen(a2) === 2n) &&
            al_truthy(xaAirOptLicmVarP(nth(0n, a2))) &&
            al_equal(nth(1n, nth(0n, a2)), bz) &&
            al_equal(xaAirOptLoopImm(nth(1n, a2)), 3n))) {
            return xaAirVDstName(head(d2));
          } else {
            return sym("bad");
          }
        })()
        : null
    );
    const bval = (
      ((!(bsh === null)) && (!(al_eq(bsh, sym("bad")))) && (ni === 5n))
        ? (() => {
          const i3 = al_vec_ref(linsts, 3n);
          const d3 = xaAirInstDsts(i3);
          const a3 = xaAirInstArgs(i3);
          if ((al_equal(xaAirOptLicmOpstr(xaAirInstOp(i3)), "l.fix.word") &&
            pairp(d3) &&
            (tail(d3) === null) &&
            (xaListLen(a3) === 1n) &&
            al_truthy(xaAirOptLicmVarP(head(a3))) &&
            al_equal(nth(1n, head(a3)), bsh))) {
            return xaAirVDstName(head(d3));
          } else {
            return sym("bad");
          }
        })()
        : null
    );
    const dc = xaAirInstDsts(iCmp);
    const ac = xaAirInstArgs(iCmp);
    const tas = xaAirTermArgs(tm);
    const cvar = (
      ((!(bz === null)) &&
        (!(al_eq(bsh, sym("bad")))) &&
        (!(al_eq(bval, sym("bad")))) &&
        al_equal(xaAirOptLicmOpstr(xaAirInstOp(iCmp)), "l.eq") &&
        pairp(dc) &&
        (tail(dc) === null) &&
        (xaListLen(ac) === 2n) &&
        al_truthy(xaAirOptLicmVarP(nth(0n, ac))) &&
        al_truthy(xaAirOptLicmVarP(nth(0n, tas))) &&
        al_equal(nth(1n, nth(0n, tas)), xaAirVDstName(head(dc))))
        ? nth(1n, nth(0n, ac))
        : null
    );
    const kv = (() => {
      const imm = ((cvar === null) ? null : xaAirOptLoopImm(nth(1n, ac)));
      if (((!(bsh === null)) &&
        al_equal(cvar, bsh) &&
        numberp(imm) &&
        (imm >= 0n) &&
        (imm <= 2040n) &&
        (al_mod(imm, 8n) === 0n))) {
        return (imm >> 3n);
      } else if ((al_equal(cvar, bz) && numberp(imm) && (imm >= 0n) && (imm <= 255n))) {
        return imm;
      } else {
        return null;
      }
    })();
    if ((numberp(kv) &&
      al_truthy(xaAirOptLoopRefP(nth(1n, tas))) &&
      al_truthy(xaAirOptLoopRefP(nth(2n, tas))))) {
      return [bLoad, kv, nth(1n, tas), nth(2n, tas), bval, bz, bsh];
    } else {
      return null;
    }
  }
}

/** Collects all blocks reachable from `wl` without entering `stop-b` into `vis`. */
// local
function xaAirOptSbReach(wl: unknown, stopB: bigint, blocks: readonly unknown[], blkidx: unknown, vis: unknown): unknown {
  if ((wl === null)) {
    return vis;
  } else if (((head(wl) === stopB) || vis.has(head(wl)))) {
    return xaAirOptSbReach(tail(wl), stopB, blocks, blkidx, vis);
  } else {
    const ss = xaAirOptBlkSuccs(al_vec_ref(blocks, head(wl)), blkidx);
    return xaAirOptSbReach(xaAppendFast(ss, tail(wl)), stopB, blocks, blkidx, mapPut(vis, head(wl), true));
  }
}

/** True when no block in `bids` reads any SSA variable in `def-set`. */
// local
function xaAirOptSbCleanReadsP(bids: unknown, blocks: readonly unknown[], defSet: unknown): unknown {
  if ((bids === null)) {
    return true;
  } else {
    const blk = al_vec_ref(blocks, head(bids));
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    if ((al_truthy(xaAirOptSbReadsInstsP(insts, 0n, al_len(insts), defSet)) ||
      ((!(tm === null)) && al_truthy(xaAirOptSbReadsOpsP(xaAirTermArgs(tm), defSet))))) {
      return null;
    } else {
      return xaAirOptSbCleanReadsP(tail(bids), blocks, defSet);
    }
  }
}

/** True when any instruction in `insts[i..n)` reads a variable in `def-set`. */
// local
function xaAirOptSbReadsInstsP(insts: readonly unknown[], i: bigint, n: bigint, defSet: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirOptSbReadsOpsP(xaAirInstArgs(al_vec_ref(insts, i)), defSet))) {
    return true;
  } else {
    return xaAirOptSbReadsInstsP(insts, al_wrap((i + 1n)), n, defSet);
  }
}

/** True when any operand in `ops` (including `blk-ref` and `sw-arm` args) reads a variable in `def-set`. */
// local
function xaAirOptSbReadsOpsP(ops: unknown, defSet: unknown): unknown {
  if ((!pairp(ops))) {
    return null;
  } else {
    const o = head(ops);
    if ((al_truthy(xaAirOptLicmVarP(o)) && defSet.has(nth(1n, o)))) {
      return true;
    } else if (al_truthy(xaAirOptLoopRefP(o))) {
      return xaAirOptSbReadsOpsP(xaAppendFast(nth(2n, o), tail(ops)), defSet);
    } else if ((pairp(o) && al_eq(head(o), sym("sw-arm")))) {
      return xaAirOptSbReadsOpsP(xaAppendFast(tail(tail(o)), tail(ops)), defSet);
    } else {
      return xaAirOptSbReadsOpsP(tail(ops), defSet);
    }
  }
}

/** Collects every SSA name defined (params + inst dsts) across block ids `bids` into `acc`. */
// local
function xaAirOptSbCollectDefs(bids: unknown, blocks: readonly unknown[], acc: unknown): unknown {
  if ((bids === null)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, head(bids));
    const a1 = xaAirOptSbAddPs(xaAirBlkParams(blk), acc);
    const insts = xaAirBlkInsts(blk);
    return xaAirOptSbCollectDefs(tail(bids), blocks, xaAirOptSbAddIs(insts, 0n, al_len(insts), a1));
  }
}

/** Adds param/dst names in `ps` to set `acc`. */
// local
function xaAirOptSbAddPs(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    return xaAirOptSbAddPs(tail(ps), mapPut(acc, head(head(ps)), true));
  }
}

/** Adds instruction dst names in `insts[i..n)` to set `acc`. */
// local
function xaAirOptSbAddIs(insts: readonly unknown[], i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirOptSbAddIs(insts, al_wrap((i + 1n)), n, xaAirOptSbAddPs(xaAirInstDsts(al_vec_ref(insts, i)), acc));
  }
}

/**
 * Checks whether `b-chk` is a valid `(sar bits 3) <u len(s)` block feeding `b-load` matching `xa-air-opt-sb-match-load`.
 * Returns `(s-nm load-match)` or nil.
 */
// local
function xaAirOptSbMatchChk(bChk: bigint, bitsV: unknown, j: bigint, blocks: readonly unknown[], blkidx: unknown, predCnt: unknown, idom: unknown, defM: unknown, valtbl: unknown): unknown {
  const blk = al_vec_ref(blocks, bChk);
  const insts = xaAirBlkInsts(blk);
  const ni = al_len(insts);
  const tm = xaAirBlkTerm(blk);
  if (((!(al_equal((predCnt.get(bChk) ?? null), 1n))) ||
    pairp(xaAirBlkParams(blk)) ||
    (!(xaAirBlkAttrs(blk) === null)) ||
    (ni < 2n) ||
    (ni > 3n) ||
    (tm === null) ||
    (!(al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br"))))) {
    return null;
  } else {
    const tas = xaAirTermArgs(tm);
    const c = nth(0n, tas);
    const tr = nth(1n, tas);
    const i0 = al_vec_ref(insts, 0n);
    const d0 = xaAirInstDsts(i0);
    const a0 = xaAirInstArgs(i0);
    const idxV = (
      (al_equal(xaAirOptLicmOpstr(xaAirInstOp(i0)), "l.sar") &&
        pairp(d0) &&
        (tail(d0) === null) &&
        (xaListLen(a0) === 2n) &&
        al_truthy(xaAirOptLicmVarP(nth(0n, a0))) &&
        al_equal(nth(1n, nth(0n, a0)), bitsV) &&
        al_equal(xaAirOptLoopImm(nth(1n, a0)), 3n))
        ? xaAirVDstName(head(d0))
        : null
    );
    const iu = al_vec_ref(insts, al_wrap((ni - 1n)));
    const du = xaAirInstDsts(iu);
    const au = xaAirInstArgs(iu);
    const okU = (
      (!(idxV === null))
        ? (
          pairp(du)
            ? (
              (tail(du) === null)
                ? (
                  al_equal(xaAirOptLicmOpstr(xaAirInstOp(iu)), "l.ult")
                    ? (
                      (xaListLen(au) === 2n)
                        ? (
                          al_truthy(xaAirOptLicmVarP(nth(0n, au)))
                            ? (
                              al_equal(nth(1n, nth(0n, au)), idxV)
                                ? (
                                  al_truthy(xaAirOptLicmVarP(nth(1n, au)))
                                    ? (
                                      al_truthy(xaAirOptLicmVarP(c))
                                        ? (al_equal(nth(1n, c), xaAirVDstName(head(du))) ? xaAirOptLoopRefP(tr) : null)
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
    const sle = (al_truthy(okU) ? (defM.get(nth(1n, nth(1n, au))) ?? null) : null);
    const sNm = (
      ((!(sle === null)) && al_equal(xaAirOptLicmOpstr(xaAirInstOp(tail(sle))), "l.load"))
        ? (() => {
          const las = xaAirInstArgs(tail(sle));
          if (((xaListLen(las) === 3n) &&
            pairp(nth(0n, las)) &&
            al_equal(al_str(nth(1n, nth(0n, las))), "i64") &&
            al_truthy(xaAirOptLicmVarP(nth(1n, las))) &&
            al_equal(xaAirOptLoopImm(nth(2n, las)), 6n))) {
            return nth(1n, nth(1n, las));
          } else {
            return null;
          }
        })()
        : null
    );
    const se = ((sNm === null) ? null : xaAirVValEntry(sNm, valtbl));
    const midOk = (
      (ni === 2n)
        ? true
        : (() => {
          const i1 = al_vec_ref(insts, 1n);
          const a1 = xaAirInstArgs(i1);
          return (
            al_equal(xaAirOptLicmOpstr(xaAirInstOp(i1)), "l.load")
              ? (
                (xaListLen(a1) === 3n)
                  ? (
                    pairp(nth(0n, a1))
                      ? (
                        al_equal(al_str(nth(1n, nth(0n, a1))), "i64")
                          ? (
                            al_truthy(xaAirOptLicmVarP(nth(1n, a1)))
                              ? (al_equal(nth(1n, nth(1n, a1)), sNm) && al_equal(xaAirOptLoopImm(nth(2n, a1)), 6n))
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
        })()
    );
    const bLoad = (al_truthy(okU) ? (blkidx.get(nth(1n, tr)) ?? null) : null);
    if (((sNm === null) ||
      (se === null) ||
      (!al_truthy(midOk)) ||
      (bLoad === null) ||
      (bLoad === j) ||
      (bLoad === bChk) ||
      (!(al_truthy(xaAirOptLicmStrKindP(nth(2n, se))))) ||
      (!(numberp(nth(3n, se)) && al_truthy(xaAirVDomP(nth(3n, se), j, idom)))))) {
      return null;
    } else {
      const lm = xaAirOptSbMatchLoad(bLoad, sNm, idxV, nth(2n, tr), blocks, blkidx);
      if ((lm === null)) {
        return null;
      } else {
        return cons(sNm, lm);
      }
    }
  }
}

/** Extracts `(rng-op lim-val-var rng-true-is-chk)` from a range check `(cmp bits-v (val.bits lim-val))` in `rblk`. */
// local
function xaAirOptSbRngInfo(rblk: unknown, bitsV: unknown, bChkNm: unknown, j: bigint, idom: unknown, defM: unknown, valtbl: unknown): unknown {
  const tm = xaAirBlkTerm(rblk);
  const tas = ((tm === null) ? null : xaAirTermArgs(tm));
  const ce = (
    ((!(tm === null)) &&
      al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br") &&
      al_truthy(xaAirOptLicmVarP(nth(0n, tas))) &&
      al_truthy(xaAirOptLoopRefP(nth(1n, tas))) &&
      al_truthy(xaAirOptLoopRefP(nth(2n, tas))))
      ? (defM.get(nth(1n, nth(0n, tas))) ?? null)
      : null
  );
  if ((ce === null)) {
    return null;
  } else {
    const cins = tail(ce);
    const cop = xaAirOptLicmOpstr(xaAirInstOp(cins));
    const cas = xaAirInstArgs(cins);
    const trIsChk = al_equal(nth(1n, nth(1n, tas)), bChkNm);
    const frIsChk = al_equal(nth(1n, nth(2n, tas)), bChkNm);
    if (((al_equal(cop, "l.lt") ||
        al_equal(cop, "l.ge") ||
        al_equal(cop, "l.le") ||
        al_equal(cop, "l.gt")) &&
      (al_truthy(trIsChk) || al_truthy(frIsChk)) &&
      (!(al_truthy(trIsChk) && al_truthy(frIsChk))) &&
      (xaListLen(cas) === 2n) &&
      al_truthy(xaAirOptLicmVarP(nth(0n, cas))) &&
      al_equal(nth(1n, nth(0n, cas)), bitsV) &&
      al_truthy(xaAirOptLicmVarP(nth(1n, cas))))) {
      const lbe = (defM.get(nth(1n, nth(1n, cas))) ?? null);
      const limV = (
        ((!(lbe === null)) && al_equal(xaAirOptLicmOpstr(xaAirInstOp(tail(lbe))), "l.val.bits"))
          ? (() => {
            const las = xaAirInstArgs(tail(lbe));
            if (((xaListLen(las) === 1n) && al_truthy(xaAirOptLicmVarP(head(las))))) {
              return nth(1n, head(las));
            } else {
              return null;
            }
          })()
          : null
      );
      const le = ((limV === null) ? null : xaAirVValEntry(limV, valtbl));
      if (((!(le === null)) &&
        numberp(nth(3n, le)) &&
        (!(nth(3n, le) === j)) &&
        al_truthy(xaAirVDomP(nth(3n, le), j, idom)))) {
        return [cop, limV, trIsChk];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** True when every instruction in `insts[i..n)` is pure and trap-free (so bypassing the block skips no side effect). */
// local
function xaAirOptSbPureInstsP(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const ok = (
      al_equal(op, "l.val.bits")
        ? true
        : (
          al_equal(op, "l.and")
            ? true
            : (
              al_equal(op, "l.eq")
                ? true
                : (
                  al_equal(op, "l.ne")
                    ? true
                    : (
                      al_equal(op, "l.lt")
                        ? true
                        : (
                          al_equal(op, "l.le")
                            ? true
                            : (
                              al_equal(op, "l.gt")
                                ? true
                                : (
                                  al_equal(op, "l.ge")
                                    ? true
                                    : (al_equal(op, "l.load") ? xaAirOptLicmVecLenArgsP(xaAirInstArgs(ins), valtbl) : null)
                                )
                            )
                        )
                    )
                )
            )
        )
    );
    if (al_truthy(ok)) {
      return xaAirOptSbPureInstsP(insts, al_wrap((i + 1n)), n, valtbl);
    } else {
      return null;
    }
  }
}

/** True when every variable in `eas` (other than `p0` and `bval`) is defined in a block dominating `b`. */
// local
function xaAirOptSbArgsDomP(eas: unknown, p0: unknown, bval: unknown, b: bigint, valtbl: unknown, idom: unknown): unknown {
  if ((eas === null)) {
    return true;
  } else {
    const a = head(eas);
    if ((al_truthy(xaAirOptLicmVarP(a)) &&
      (!(al_equal(nth(1n, a), p0))) &&
      (!(stringp(bval) && al_equal(nth(1n, a), bval))))) {
      const e = xaAirVValEntry(nth(1n, a), valtbl);
      if (((!(e === null)) && numberp(nth(3n, e)) && al_truthy(xaAirVDomP(nth(3n, e), b, idom)))) {
        return xaAirOptSbArgsDomP(tail(eas), p0, bval, b, valtbl, idom);
      } else {
        return null;
      }
    } else {
      return xaAirOptSbArgsDomP(tail(eas), p0, bval, b, valtbl, idom);
    }
  }
}

/**
 * Checks if join `j` matches a bypassable string-byte dispatch spine; returns a plan vector or nil.
 * Plan: #(j p0 s-nm rng-info b-load K hot-is-true hot-ref hot-tgt bval-nm need-p0-param spine-set)
 */
// local
function xaAirOptSbPlanJoin(j: bigint, blocks: readonly unknown[], blkidx: unknown, predCnt: unknown, idom: unknown, defM: unknown, valtbl: unknown): unknown {
  const jblk = al_vec_ref(blocks, j);
  const jps = xaAirBlkParams(jblk);
  const jinsts = xaAirBlkInsts(jblk);
  const jni = al_len(jinsts);
  const jtm = xaAirBlkTerm(jblk);
  if (((j <= 0n) ||
    (!pairp(jps)) ||
    (!(tail(jps) === null)) ||
    (!(al_equal(al_str(xaAirVParamType(head(jps))), "val"))) ||
    (!al_truthy(xaAirOptLlParamsOkP(jps))) ||
    al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(jblk), "handler")) ||
    al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(jblk), "loop-header")) ||
    (jni < 2n) ||
    (jtm === null) ||
    (!(al_equal(xaAirOptLicmOpstr(xaAirTermOp(jtm)), "br"))) ||
    (!(al_truthy(xaAirOptSbPureInstsP(jinsts, 0n, jni, valtbl)))))) {
    return null;
  } else {
    const p0 = xaAirVParamName(head(jps));
    const i0 = al_vec_ref(jinsts, 0n);
    const d0 = xaAirInstDsts(i0);
    const a0 = xaAirInstArgs(i0);
    const bitsV = (
      (al_equal(xaAirOptLicmOpstr(xaAirInstOp(i0)), "l.val.bits") &&
        pairp(d0) &&
        (tail(d0) === null) &&
        (xaListLen(a0) === 1n) &&
        al_truthy(xaAirOptLicmVarP(head(a0))) &&
        al_equal(nth(1n, head(a0)), p0))
        ? xaAirVDstName(head(d0))
        : null
    );
    const jtas = xaAirTermArgs(jtm);
    const tid = (
      ((!(bitsV === null)) &&
        al_truthy(xaAirOptLoopRefP(nth(1n, jtas))) &&
        (nth(2n, nth(1n, jtas)) === null))
        ? (blkidx.get(nth(1n, nth(1n, jtas))) ?? null)
        : null
    );
    const fid = (
      ((!(bitsV === null)) &&
        al_truthy(xaAirOptLoopRefP(nth(2n, jtas))) &&
        (nth(2n, nth(2n, jtas)) === null))
        ? (blkidx.get(nth(1n, nth(2n, jtas))) ?? null)
        : null
    );
    if ((bitsV === null)) {
      return null;
    } else {
      const caT = (
        numberp(tid)
          ? xaAirOptSbMatchChk(tid, bitsV, j, blocks, blkidx, predCnt, idom, defM, valtbl)
          : null
      );
      const caF = (
        ((caT === null) && numberp(fid))
          ? xaAirOptSbMatchChk(fid, bitsV, j, blocks, blkidx, predCnt, idom, defM, valtbl)
          : null
      );
      const found = ((!(caT === null)) ? [
        -1n,
        tid,
        caT,
        xaAirOptSbRngInfo(jblk, bitsV, xaAirBlkName(al_vec_ref(blocks, tid)), j, idom, defM, valtbl)
      ] : ((!(caF === null)) ? [
        -1n,
        fid,
        caF,
        xaAirOptSbRngInfo(jblk, bitsV, xaAirBlkName(al_vec_ref(blocks, fid)), j, idom, defM, valtbl)
      ] : (((jni >= 3n) &&
        al_truthy(xaAirOptLicmVarP(nth(0n, jtas))) &&
        al_truthy(xaAirOptSbFixChkP(nth(1n, nth(0n, jtas)), bitsV, defM)) &&
        numberp(tid) &&
        al_equal((predCnt.get(tid) ?? null), 1n)) ? (() => {
        const rblk = al_vec_ref(blocks, tid);
        const rinsts = xaAirBlkInsts(rblk);
        const rtm = xaAirBlkTerm(rblk);
        const rtas = (
          ((!(rtm === null)) &&
            al_equal(xaAirOptLicmOpstr(xaAirTermOp(rtm)), "br") &&
            al_truthy(xaAirOptSbPureInstsP(rinsts, 0n, al_len(rinsts), valtbl)))
            ? xaAirTermArgs(rtm)
            : null
        );
        const rtid = (
          ((!(rtas === null)) &&
            al_truthy(xaAirOptLoopRefP(nth(1n, rtas))) &&
            (nth(2n, nth(1n, rtas)) === null))
            ? (blkidx.get(nth(1n, nth(1n, rtas))) ?? null)
            : null
        );
        const rfid = (
          ((!(rtas === null)) &&
            al_truthy(xaAirOptLoopRefP(nth(2n, rtas))) &&
            (nth(2n, nth(2n, rtas)) === null))
            ? (blkidx.get(nth(1n, nth(2n, rtas))) ?? null)
            : null
        );
        const cbT = (
          numberp(rtid)
            ? xaAirOptSbMatchChk(rtid, bitsV, j, blocks, blkidx, predCnt, idom, defM, valtbl)
            : null
        );
        const cbF = (
          ((cbT === null) && numberp(rfid))
            ? xaAirOptSbMatchChk(rfid, bitsV, j, blocks, blkidx, predCnt, idom, defM, valtbl)
            : null
        );
        if ((!(cbT === null))) {
          return [
            tid,
            rtid,
            cbT,
            xaAirOptSbRngInfo(rblk, bitsV, xaAirBlkName(al_vec_ref(blocks, rtid)), j, idom, defM, valtbl)
          ];
        } else if ((!(cbF === null))) {
          return [
            tid,
            rfid,
            cbF,
            xaAirOptSbRngInfo(rblk, bitsV, xaAirBlkName(al_vec_ref(blocks, rfid)), j, idom, defM, valtbl)
          ];
        } else {
          return null;
        }
      })() : null)));
      if (((found === null) || (nth(3n, found) === null))) {
        return null;
      } else {
        return xaAirOptSbPickHot(j, p0, nth(0n, found), nth(1n, found), nth(2n, found), nth(3n, found), blocks, blkidx);
      }
    }
  }
}

/** Verifies whether one arm (`tref` or `fref`) of `b-load`'s branch is a clean direct-bypass target; returns plan vec or nil. */
// local
function xaAirOptSbPickHot(j: bigint, p0: unknown, bRng: bigint, bChk: bigint, chkm: unknown, rngInfo: unknown, blocks: readonly unknown[], blkidx: unknown): unknown {
  const sNm = head(chkm);
  const lm = tail(chkm);
  const bLoad = nth(0n, lm);
  const kVal = nth(1n, lm);
  const tref = nth(2n, lm);
  const fref = nth(3n, lm);
  const bval = nth(4n, lm);
  const sbids = ((bRng >= 0n) ? [j, bRng, bChk, bLoad] : [j, bChk, bLoad]);
  const spineM = xaAirOptSbListSet(sbids, new Map());
  const defSet = xaAirOptSbCollectDefs(sbids, blocks, new Map());
  const rf = xaAirOptSbArmOk(fref, j, p0, bval, defSet, blocks, blkidx);
  const rt = ((!(rf === null)) ? null : xaAirOptSbArmOk(tref, j, p0, bval, defSet, blocks, blkidx));
  if ((!(rf === null))) {
    return [j, p0, sNm, rngInfo, bLoad, kVal, null, fref, rf, bval, spineM];
  } else if ((!(rt === null))) {
    return [j, p0, sNm, rngInfo, bLoad, kVal, true, tref, rt, bval, spineM];
  } else {
    return null;
  }
}

/** Builds a membership map from integer list `xs`. */
// local
function xaAirOptSbListSet(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirOptSbListSet(tail(xs), mapPut(acc, head(xs), true));
  }
}

/** True when `hot-ref` is a clean bypass target (reads zero SSA defs from `def-set`); returns `hot-tgt` or nil. */
// local
function xaAirOptSbArmOk(hotRef: unknown, j: bigint, p0: unknown, bval: unknown, defSet: unknown, blocks: readonly unknown[], blkidx: unknown): unknown {
  const tid = (blkidx.get(nth(1n, hotRef)) ?? null);
  const eas = nth(2n, hotRef);
  if (((tid === null) ||
    (tid === j) ||
    al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(al_vec_ref(blocks, tid)), "cold")) ||
    al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(al_vec_ref(blocks, tid)), "handler")) ||
    (!(al_truthy(xaAirOptSbHotArgsOkP(eas, p0, bval, defSet)))))) {
    return null;
  } else {
    const reach = xaAirOptSbReach([tid], j, blocks, blkidx, new Map());
    if (al_truthy(xaAirOptSbCleanReadsP(mapKeys(reach), blocks, defSet))) {
      return tid;
    } else {
      return null;
    }
  }
}

/** True when every edge argument in `eas` is either `p0`, `bval`, or defined outside `def-set`. */
// local
function xaAirOptSbHotArgsOkP(eas: unknown, p0: unknown, bval: unknown, defSet: unknown): unknown {
  if ((eas === null)) {
    return true;
  } else {
    const a = head(eas);
    if ((al_truthy(xaAirOptLicmVarP(a)) &&
      defSet.has(nth(1n, a)) &&
      (!(al_equal(nth(1n, a), p0))) &&
      (!(stringp(bval) && al_equal(nth(1n, a), bval))))) {
      return null;
    } else {
      return xaAirOptSbHotArgsOkP(tail(eas), p0, bval, defSet);
    }
  }
}

/** Finds preloaded edges `(pred-b slot arg-nm b-var bits-var orig-ref)` targeting `j` outside `spine-m`. */
// local
function xaAirOptSbFindEdges(blocks: readonly unknown[], b: bigint, nb: bigint, plan: unknown, blkidx: unknown, predsM: unknown, idom: unknown, defM: unknown, valtbl: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    if (((tm === null) ||
      (al_at(plan, 10n)).has(b) ||
      al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold")))) {
      return xaAirOptSbFindEdges(blocks, al_wrap((b + 1n)), nb, plan, blkidx, predsM, idom, defM, valtbl, acc);
    } else {
      const top = xaAirOptLicmOpstr(xaAirTermOp(tm));
      const tas = xaAirTermArgs(tm);
      if ((al_equal(top, "jump") && (xaListLen(tas) === 1n))) {
        const hit = xaAirOptSbEdgeMatch(b, 0n, head(tas), plan, blocks, blkidx, predsM, idom, defM, valtbl);
        return xaAirOptSbFindEdges(blocks, al_wrap((b + 1n)), nb, plan, blkidx, predsM, idom, defM, valtbl, ((hit === null) ? acc : cons(hit, acc)));
      } else if ((al_equal(top, "br") && (xaListLen(tas) === 3n))) {
        const h1 = xaAirOptSbEdgeMatch(b, 1n, nth(1n, tas), plan, blocks, blkidx, predsM, idom, defM, valtbl);
        const a1 = ((h1 === null) ? acc : cons(h1, acc));
        const h2 = xaAirOptSbEdgeMatch(b, 2n, nth(2n, tas), plan, blocks, blkidx, predsM, idom, defM, valtbl);
        return xaAirOptSbFindEdges(blocks, al_wrap((b + 1n)), nb, plan, blkidx, predsM, idom, defM, valtbl, ((h2 === null) ? a1 : cons(h2, a1)));
      } else {
        return xaAirOptSbFindEdges(blocks, al_wrap((b + 1n)), nb, plan, blkidx, predsM, idom, defM, valtbl, acc);
      }
    }
  }
}

/** True when every param of `hot-tgt` corresponding to a rewritten `p0` or `bval` edge arg has facts covered on the bypass. */
// local
function xaAirOptSbHotPfactsOkP(eas: unknown, hps: unknown, p0: unknown, bval: unknown, anm: unknown, valtbl: unknown): unknown {
  if (((eas === null) || (hps === null))) {
    return true;
  } else {
    const a = head(eas);
    const pfs = xaAirVParamFacts(head(hps));
    const ok = ((pfs === null) ? true : ((al_truthy(xaAirOptLicmVarP(a)) && al_equal(nth(1n, a), p0)) ? xaAirOptLicmFactsSubP(pfs, xaAirOptFactsAdd(xaAirOptLicmFactsOf(anm, valtbl), "fix")) : ((al_truthy(xaAirOptLicmVarP(a)) && stringp(bval) && al_equal(nth(1n, a), bval)) ? xaAirOptLicmFactsSubP(pfs, ["fix"]) : true)));
    if (al_truthy(ok)) {
      return xaAirOptSbHotPfactsOkP(tail(eas), tail(hps), p0, bval, anm, valtbl);
    } else {
      return null;
    }
  }
}

/** Checks one outgoing `blk-ref` of block `b` (at arg slot `slot`) against `plan`, verifying full dominance at `b`. */
// local
function xaAirOptSbEdgeMatch(b: bigint, slot: bigint, ref: unknown, plan: unknown, blocks: readonly unknown[], blkidx: unknown, predsM: unknown, idom: unknown, defM: unknown, valtbl: unknown): unknown {
  if ((!(al_truthy(xaAirOptLoopRefP(ref)) &&
    pairp(nth(2n, ref)) &&
    (tail(nth(2n, ref)) === null) &&
    al_truthy(xaAirOptLicmVarP(head(nth(2n, ref))))))) {
    return null;
  } else {
    const j = al_at(plan, 0n);
    const sNm = al_at(plan, 2n);
    const limV = nth(1n, al_at(plan, 3n));
    const rawTid = (blkidx.get(nth(1n, ref)) ?? null);
    const tgt = (numberp(rawTid) ? xaAirOptSbPeelFwd(rawTid, blocks, blkidx) : -1n);
    const se = xaAirVValEntry(sNm, valtbl);
    const le = xaAirVValEntry(limV, valtbl);
    const anm = nth(1n, head(nth(2n, ref)));
    const htgt = al_at(plan, 8n);
    if (((!(tgt === j)) ||
      (se === null) ||
      (le === null) ||
      (!(numberp(nth(3n, se)) && al_truthy(xaAirVDomP(nth(3n, se), b, idom)))) ||
      (!(numberp(nth(3n, le)) && al_truthy(xaAirVDomP(nth(3n, le), b, idom)))) ||
      (!(al_truthy(xaAirOptSbArgsDomP(nth(2n, al_at(plan, 7n)), al_at(plan, 1n), al_at(plan, 9n), b, valtbl, idom)))) ||
      (!(al_truthy(xaAirOptSbHotPfactsOkP(nth(2n, al_at(plan, 7n)), xaAirBlkParams(al_vec_ref(blocks, htgt)), al_at(plan, 1n), al_at(plan, 9n), anm, valtbl)))))) {
      return null;
    } else {
      const pre = xaAirOptSbFindPre(b, b, sNm, anm, blocks, blkidx, predsM, idom, defM, valtbl, 6n);
      if ((pre === null)) {
        return null;
      } else {
        return [b, slot, anm, head(pre), tail(pre), ref];
      }
    }
  }
}

/** Rewrites `hot-ref`'s argument list for a bypass edge, mapping `p0 -> arg-nm` and `bval -> bval-new`. */
// local
function xaAirOptSbMapHotArgs(eas: unknown, p0: unknown, bval: unknown, argNm: unknown, bvalNew: unknown, acc: unknown): unknown {
  if ((eas === null)) {
    return reverse(acc);
  } else {
    const a = head(eas);
    return xaAirOptSbMapHotArgs(tail(eas), p0, bval, argNm, bvalNew, cons(
      ((al_truthy(xaAirOptLicmVarP(a)) && al_equal(nth(1n, a), p0)) ? [sym("var"), argNm] : ((al_truthy(xaAirOptLicmVarP(a)) && stringp(bval) && al_equal(nth(1n, a), bval)) ? [sym("var"), bvalNew] : a)),
      acc
    ));
  }
}

/**
 * Builds the 2 or 3 tiny inline bypass blocks for one preloaded edge `ed`; returns `(entry-bname . new-blks)`.
 * Emits an explicit `(attrs cold)` fallback block so hot `br` arms stay 0-arg fallthroughs with zero trampolines.
 */
// local
function xaAirOptSbMkBypass(ed: unknown, idx: bigint, plan: unknown, pfx: unknown): unknown {
  const p0 = al_at(plan, 1n);
  const rng = al_at(plan, 3n);
  const kVal = al_at(plan, 5n);
  const hotT = al_at(plan, 6n);
  const hotRef = al_at(plan, 7n);
  const bval = al_at(plan, 9n);
  const anm = nth(2n, ed);
  const bvar = nth(3n, ed);
  const bitsv = nth(4n, ed);
  const origRef = nth(5n, ed);
  const epfx = (pfx + "e" + al_str(idx) + "_");
  const b0Nm = (epfx + "r");
  const b1Nm = (epfx + "c");
  const b2Nm = (epfx + "v");
  const fbNm = (epfx + "fb");
  const nbV = (epfx + "nb");
  const rcV = (epfx + "rc");
  const ccV = (epfx + "cc");
  const shV = (epfx + "sh");
  const fvV = (epfx + "fv");
  const fbRef = [sym("blk-ref"), fbNm, null];
  const fbBlk = xaAirMkBlk(-1n, fbNm, null, [], xaAirMkTerm("jump", [origRef], null, null), ["cold"]);
  const iNb = xaAirMkInst([[nbV, "i64"]], "l.val.bits", [[sym("var"), nth(1n, rng)]], null, null, null);
  const iRc = xaAirMkInst([[rcV, "b1"]], nth(0n, rng), [[sym("var"), bitsv], [sym("var"), nbV]], null, null, null);
  const rTr = (al_truthy(nth(2n, rng)) ? [sym("blk-ref"), b1Nm, null] : fbRef);
  const rFr = (al_truthy(nth(2n, rng)) ? fbRef : [sym("blk-ref"), b1Nm, null]);
  const blk0 = xaAirMkBlk(
    -1n,
    b0Nm,
    null,
    [iNb, iRc],
    xaAirMkTerm("br", [[sym("var"), rcV], rTr, rFr], null, null),
    null
  );
  const needV = (stringp(bval) ? xaAirOptSbHotArgsUsesP(nth(2n, hotRef), bval) : null);
  const hargs = xaAirOptSbMapHotArgs(nth(2n, hotRef), p0, bval, anm, fvV, null);
  const hrefNew = [sym("blk-ref"), nth(1n, hotRef), hargs];
  const iCc = xaAirMkInst([[ccV, "b1"]], "l.eq", [[sym("var"), bvar], [sym("imm-i"), kVal]], null, null, null);
  const needB2 = (al_truthy(needV) ? needV : pairp(hargs));
  const htgt = (al_truthy(needB2) ? [sym("blk-ref"), b2Nm, null] : hrefNew);
  const cTr = (al_truthy(hotT) ? htgt : fbRef);
  const cFr = (al_truthy(hotT) ? fbRef : htgt);
  const blk1 = xaAirMkBlk(
    -1n,
    b1Nm,
    null,
    [iCc],
    xaAirMkTerm("br", [[sym("var"), ccV], cTr, cFr], null, null),
    null
  );
  if (al_truthy(needV)) {
    const iSh = xaAirMkInst([[shV, "i64"]], "l.shl", [[sym("var"), bvar], [sym("imm-i"), 3n]], null, null, null);
    const iFv = xaAirMkInst([[fvV, "val"]], "l.fix.word", [[sym("var"), shV]], ["fix"], null, [["tag0", true]]);
    const blk2 = xaAirMkBlk(-1n, b2Nm, null, [iSh, iFv], xaAirMkTerm("jump", [hrefNew], null, null), null);
    return cons(b0Nm, [blk0, blk1, blk2, fbBlk]);
  } else if (al_truthy(needB2)) {
    return cons(
      b0Nm,
      [
        blk0,
        blk1,
        xaAirMkBlk(-1n, b2Nm, null, [], xaAirMkTerm("jump", [hrefNew], null, null), null),
        fbBlk
      ]
    );
  } else {
    return cons(b0Nm, [blk0, blk1, fbBlk]);
  }
}

/** True when operand list `eas` references `vn`. */
// local
function xaAirOptSbHotArgsUsesP(eas: unknown, vn: unknown): unknown {
  if ((eas === null)) {
    return null;
  } else if ((al_truthy(xaAirOptLicmVarP(head(eas))) && al_equal(nth(1n, head(eas)), vn))) {
    return true;
  } else {
    return xaAirOptSbHotArgsUsesP(tail(eas), vn);
  }
}

/** Builds `pred-blk-id -> ((slot . bypass-bname) ...)` and collects all new bypass blocks per pred. */
// local
function xaAirOptSbBuildBypasses(edges: unknown, idx: bigint, plan: unknown, pfx: unknown, redirM: unknown, blksM: unknown): unknown {
  if ((edges === null)) {
    return cons(redirM, blksM);
  } else {
    const ed = head(edges);
    const pb = nth(0n, ed);
    const slot = nth(1n, ed);
    const mk = xaAirOptSbMkBypass(ed, idx, plan, pfx);
    const oldR = (redirM.get(pb) ?? null);
    const oldB = (blksM.get(pb) ?? null);
    return xaAirOptSbBuildBypasses(tail(edges), al_wrap((idx + 1n)), plan, pfx, mapPut(redirM, pb, cons(cons(slot, head(mk)), ((oldR === null) ? null : oldR))), mapPut(blksM, pb, xaAppendFast(((oldB === null) ? null : oldB), tail(mk))));
  }
}

/** Rewrites terminator of block `b` redirecting any bypassed `(slot . bname)` entries to `(blk-ref bname nil)`. */
// local
function xaAirOptSbRedirTerm(tm: unknown, rlist: unknown): unknown {
  const top = xaAirOptLicmOpstr(xaAirTermOp(tm));
  const tas = xaAirTermArgs(tm);
  if (al_equal(top, "jump")) {
    const h = assoc(0n, rlist);
    if ((h === null)) {
      return tm;
    } else {
      return xaAirMkTerm("jump", [[sym("blk-ref"), tail(h), null]], xaAirTermSrc(tm), xaAirTermAttrs(tm));
    }
  } else if (al_equal(top, "br")) {
    const h1 = assoc(1n, rlist);
    const h2 = assoc(2n, rlist);
    const nt = ((h1 === null) ? nth(1n, tas) : [sym("blk-ref"), tail(h1), null]);
    const nf = ((h2 === null) ? nth(2n, tas) : [sym("blk-ref"), tail(h2), null]);
    return xaAirMkTerm("br", [nth(0n, tas), nt, nf], xaAirTermSrc(tm), xaAirTermAttrs(tm));
  } else {
    return tm;
  }
}

/** Applies one verified string-byte bypass plan `plan` + `edges` to `fn` and cleans up via `xa-air-opt-l-fn-core`. */
// local
function xaAirOptSbApply(fn: unknown, plan: unknown, edges: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const pfx = xaAirOptSbPickPfx(0n, xaAirFnBlkidx(fn), xaAirFnValtbl(fn));
  const built = xaAirOptSbBuildBypasses(edges, 0n, plan, pfx, new Map(), new Map());
  const nblks = xaAirOptSbEmitBlks(blocks, 0n, nb, head(built), tail(built), null);
  return xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirListToVec(nblks)));
}

/** Picks a fresh `bp<k>#` prefix unused in `blkidx` and `valtbl`. */
// local
function xaAirOptSbPickPfx(k: bigint, blkidx: unknown, valtbl: unknown): unknown {
  const pfx = ("bp" + al_str(k) + "#");
  if ((al_truthy(xaAirOptBwPfxFreeM(blkidx, pfx)) && al_truthy(xaAirOptBwPfxFreeM(valtbl, pfx)))) {
    return pfx;
  } else {
    return xaAirOptSbPickPfx(al_wrap((k + 1n)), blkidx, valtbl);
  }
}

/** Assembles all blocks, inserting bypass blocks right after each matched predecessor for tight fallthrough locality. */
// local
function xaAirOptSbEmitBlks(blocks: readonly unknown[], b: bigint, nb: bigint, redirM: unknown, blksM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm0 = xaAirBlkTerm(blk);
    const rlist = (redirM.get(b) ?? null);
    const tm1 = (((!(rlist === null)) && (!(tm0 === null))) ? xaAirOptSbRedirTerm(tm0, rlist) : tm0);
    const nblk = xaAirMkBlk(-1n, xaAirBlkName(blk), xaAirBlkParams(blk), xaAirBlkInsts(blk), tm1, xaAirBlkAttrs(blk));
    const extra = (blksM.get(b) ?? null);
    const acc1 = ((extra === null) ? cons(nblk, acc) : xaAirOptBwRevOnto(extra, cons(nblk, acc)));
    return xaAirOptSbEmitBlks(blocks, al_wrap((b + 1n)), nb, redirM, blksM, acc1);
  }
}

/** Tries each RPO block not in `done-j` as a bypassable string-byte join; returns `(updated-fn . jname)` or nil. */
// local
function xaAirOptSbTryRpo(fn: unknown, rpo: unknown, blocks: readonly unknown[], blkidx: unknown, predsM: unknown, predCnt: unknown, idom: unknown, defM: unknown, valtbl: unknown, doneJ: unknown): unknown {
  if ((rpo === null)) {
    return null;
  } else {
    const j = head(rpo);
    const jnm = xaAirBlkName(al_vec_ref(blocks, j));
    const plan = (doneJ.has(jnm) ? null : xaAirOptSbPlanJoin(j, blocks, blkidx, predCnt, idom, defM, valtbl));
    if ((plan === null)) {
      return xaAirOptSbTryRpo(fn, tail(rpo), blocks, blkidx, predsM, predCnt, idom, defM, valtbl, doneJ);
    } else {
      const edges = xaAirOptSbFindEdges(blocks, 0n, al_len(blocks), plan, blkidx, predsM, idom, defM, valtbl, null);
      if ((edges === null)) {
        return xaAirOptSbTryRpo(fn, tail(rpo), blocks, blkidx, predsM, predCnt, idom, defM, valtbl, doneJ);
      } else {
        return cons(xaAirOptSbApply(fn, plan, edges), jnm);
      }
    }
  }
}

/** Bounded driver (up to `rem` distinct joins per function; `done-j` prevents re-matching cold fallback edges). */
// local
function xaAirOptSbRounds(fn: unknown, rem: bigint, doneJ: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  if (((rem <= 0n) ||
    (nb < 5n) ||
    (blkidx === null) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)) ||
    al_truthy(xaAirOptRpoHasHcaseP(xaAirOptLicmIota(0n, nb, null), blocks)))) {
    return fn;
  } else {
    const pri = xaAirOptBlksPri(blocks, blkidx);
    const predCnt = xaAirOptLDpPredCounts(blocks, 0n, nb, blkidx, new Map());
    const res = xaAirOptSbTryRpo(fn, nth(1n, pri), blocks, blkidx, nth(0n, pri), predCnt, nth(2n, pri), xaAirOptSbDefsBs(blocks, 0n, nb, new Map()), xaAirFnValtbl(fn), doneJ);
    if ((res === null)) {
      return fn;
    } else {
      return xaAirOptSbRounds(head(res), al_wrap((rem - 1n)), mapPut(doneJ, tail(res), true));
    }
  }
}

/** Public `-O2` zero-trampoline post-join immutable string-byte bypass pass for `loop-opt` functions. */
export function xaAirOptLStrBypassFn(fn: unknown): unknown {
  const attrs = xaAirFnAttrs(fn);
  if (((!(al_truthy(xaAirOptLicmTagP(attrs, "loop-opt")))) ||
    al_truthy(xaAirVHasAttrP(attrs, "wproof-body")))) {
    return fn;
  } else {
    return xaAirOptSbRounds(fn, 4n, new Map());
  }
}

/** True when any function in `fns` contains an AIR-H `h.str.len` or `h.fx.sub` instruction (fast skip on AIR-L modules). */
// local
function xaAirIpaHrelAnyHP(fns: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else {
    const blks = xaAirFnBlocks(head(fns));
    const nb = al_len(blks);
    if (al_truthy(xaAirIpaHrelAnyBlks(blks, 0n, nb))) {
      return true;
    } else {
      return xaAirIpaHrelAnyHP(tail(fns));
    }
  }
}

/** Returns true if any block in `blks[b..nb)` contains an AIR-H opcode eligible for `hrel` IPA. */
// local
function xaAirIpaHrelAnyBlks(blks: unknown, b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const is = xaAirBlkInsts(al_vec_ref(blks, b));
    if (al_truthy(xaAirIpaHrelAnyIs(is, 0n, al_len(is)))) {
      return true;
    } else {
      return xaAirIpaHrelAnyBlks(blks, al_wrap((b + 1n)), nb);
    }
  }
}

/** Scans one instruction vector for `h.fx.*`, `h.str.len`, or `h.refine` opcodes. */
// local
function xaAirIpaHrelAnyIs(is: unknown, i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const op = al_str(xaAirInstOp(al_vec_ref(is, i)));
    if ((al_equal(op, "h.str.len") || al_equal(op, "h.fx.sub"))) {
      return true;
    } else {
      return xaAirIpaHrelAnyIs(is, al_wrap((i + 1n)), n);
    }
  }
}

/** Map AIR-H fixnum comparison opcode to AIR-L equivalent for `xa-air-ipa-lr-edge-rm`, else nil. */
// local
function xaAirIpaHrelCmp(op: unknown): unknown {
  if (al_equal(op, "h.fx.gt")) {
    return "l.gt";
  } else if (al_equal(op, "h.fx.ge")) {
    return "l.ge";
  } else if (al_equal(op, "h.fx.lt")) {
    return "l.lt";
  } else if (al_equal(op, "h.fx.le")) {
    return "l.le";
  } else if (al_equal(op, "h.fx.eq")) {
    return "l.eq";
  } else if (al_equal(op, "h.fx.ne")) {
    return "l.ne";
  } else {
    return null;
  }
}

/** Range-only argument merger for AIR-H IPA (never touches `plen`, avoiding spurious length-change flags). */
// local
function xaAirIpaHrelMergeArgs(tgt: unknown, blkEdgeP: unknown, args: unknown, ps: unknown, idx: bigint, vrm: unknown, nprng: unknown, widenP: unknown, chg: unknown): unknown {
  if ((ps === null)) {
    return cons(nprng, chg);
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const pty = al_str(xaAirVParamType(p));
    const pfs = xaAirVParamFacts(p);
    const k = (tgt + ":" + al_str(idx));
    const hasA = pairp(args);
    const a = (al_truthy(hasA) ? head(args) : null);
    const selfId = (
      al_truthy(blkEdgeP)
        ? (al_truthy(hasA) ? (al_eq(xaAirVOpTag(a), sym("var")) && al_equal(xaAirVOpArg1(a), pn)) : null)
        : null
    );
    const oldR = (nprng.get(k) ?? null);
    const newR = (al_truthy(selfId) ? oldR : ((al_equal(pty, "val") && (al_truthy(blkEdgeP) || al_truthy(xaAirVHasFactP(pfs, "fix")))) ? xaAirIpaLrRngJoin(oldR, (al_truthy(hasA) ? xaAirIpaLrValRng(a, vrm) : sym("top")), widenP) : sym("top")));
    const rChg = al_bool((!(al_equal(oldR, newR))));
    return xaAirIpaHrelMergeArgs(tgt, blkEdgeP, (al_truthy(hasA) ? tail(args) : null), tail(ps), al_wrap((idx + 1n)), vrm, (al_truthy(rChg) ? mapPut(nprng, k, newR) : nprng), widenP, (al_truthy(chg) ? chg : rChg));
  }
}

/** Merges call-site arguments into candidate `tgt`'s parameter range map during AIR-H IPA. */
// local
function xaAirIpaHrelMergeSite(tgt: unknown, args: unknown, cands: unknown, vrm: unknown, nprng: unknown, widenP: unknown, chg: unknown): unknown {
  const cfn = (cands.get(tgt) ?? null);
  const r1 = (
    (cfn === null)
      ? cons(nprng, chg)
      : xaAirIpaHrelMergeArgs(tgt, null, args, xaAirFnParams(cfn), 0n, vrm, nprng, widenP, chg)
  );
  const pt = xaAirWproofPartner(tgt);
  const pfn = ((pt === null) ? null : (cands.get(pt) ?? null));
  if ((pfn === null)) {
    return r1;
  } else {
    return xaAirIpaHrelMergeArgs(pt, null, args, xaAirFnParams(pfn), 0n, vrm, head(r1), widenP, tail(r1));
  }
}

/** Transfer one AIR-H block's instructions for relational `len-sub` + interval IPA. */
// local
function xaAirIpaHrelInsts(insts: unknown, i: bigint, n: bigint, valtbl: unknown, cands: unknown, vrm: unknown, st: unknown, cm: unknown, nprng: unknown, nrel: unknown, widenP: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [vrm, st, cm, nprng, nrel, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const one = (pairp(dsts) && al_bool((tail(dsts) === null)));
    const d0 = (al_truthy(one) ? xaAirVDstName(head(dsts)) : null);
    const isCall = (
      (al_equal(op, "call") || al_equal(op, "call.u")) &&
      (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
    );
    const tgt = (al_truthy(isCall) ? al_str(xaAirVOpArg1(head(args))) : null);
    const mr = (
      (tgt === null)
        ? cons(nprng, chg)
        : xaAirIpaHrelMergeSite(tgt, tail(args), cands, vrm, nprng, widenP, chg)
    );
    const lr = (
      (tgt === null)
        ? cons(nrel, tail(mr))
        : xaAirIpaLsubSite(tgt, tail(args), cands, st, nrel, tail(mr))
    );
    const rtn = (
      (al_equal(op, "call.rt") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(head(args)))
        : ""
    );
    const pvlenP = (
      al_equal(rtn, "rt_b_i32_vec_len")
        ? true
        : (
          al_equal(rtn, "rt_b_i64_vec_len")
            ? true
            : (
              al_equal(rtn, "rt_b_u8_vec_len")
                ? true
                : (
                  al_equal(rtn, "rt_b_f64_vec_len")
                    ? true
                    : (
                      al_equal(rtn, "rt_b_f32_vec_len")
                        ? true
                        : (
                          al_equal(rtn, "rt_b_len")
                            ? (
                              pairp(tail(args))
                                ? (
                                  al_eq(xaAirVOpTag(nth(1n, args)), sym("var"))
                                    ? (() => {
                                      const fs = xaAirVValFacts(xaAirVOpArg1(nth(1n, args)), valtbl);
                                      return al_or(xaAirOptLicmStrKindP(fs), () => xaAirOptLicmPvecKindP(fs));
                                    })()
                                    : null
                                )
                                : null
                            )
                            : null
                        )
                    )
                )
            )
        )
    );
    const ctzP = (
      al_equal(rtn, "rt_b_i64_ctz") ||
      (
        al_equal(rtn, "rt_b_i64_clz") ||
        (
          al_equal(rtn, "rt_b_i64_popcnt") ||
          (
            al_equal(rtn, "rt_b_u64_ctz") ||
            (al_equal(rtn, "rt_b_u64_clz") || al_equal(rtn, "rt_b_u64_popcnt"))
          )
        )
      )
    );
    const vrm1 = ((!al_truthy(one)) ? vrm : ((al_equal(op, "h.const") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-i"))) ? (() => {
      const k = xaAirVOpArg1(head(args));
      if ((al_truthy(xaAirOptKbWordP(k)) && (k >= -1152921504606846976n) && (k <= 1152921504606846975n))) {
        return mapPut(vrm, d0, cons(k, k));
      } else {
        return vrm;
      }
    })() : ((al_equal(op, "h.str.len") || al_truthy(pvlenP)) ? mapPut(vrm, d0, cons(0n, 1152921504606846975n)) : (al_truthy(ctzP) ? mapPut(vrm, d0, cons(0n, 64n)) : (al_equal(rtn, "rt_b_i32_vec_ref") ? mapPut(vrm, d0, cons(-2147483648n, 2147483647n)) : ((al_equal(rtn, "rt_b_u8_vec_ref") ||
      al_equal(rtn, "rt_b_char_code_at") ||
      al_equal(rtn, "rt_b_bytes_u8_at")) ? mapPut(vrm, d0, cons(0n, 255n)) : (al_equal(rtn, "rt_b_bytes_u16_at") ? mapPut(vrm, d0, cons(0n, 65535n)) : (al_equal(rtn, "rt_b_bytes_u32_at") ? mapPut(vrm, d0, cons(0n, 4294967295n)) : ((al_equal(op, "h.refine") && pairp(args)) ? (() => {
      const r = xaAirIpaLrValRng(head(args), vrm);
      if ((al_eq(r, sym("bot")) || pairp(r))) {
        return mapPut(vrm, d0, r);
      } else {
        return vrm;
      }
    })() : (((al_equal(op, "h.fx.add") || al_equal(op, "h.fx.sub")) && pairp(args) && pairp(tail(args))) ? (() => {
      const ra = xaAirIpaLrValRng(nth(0n, args), vrm);
      const rb = xaAirIpaLrValRng(nth(1n, args), vrm);
      if ((al_eq(ra, sym("bot")) || al_eq(rb, sym("bot")))) {
        return mapPut(vrm, d0, sym("bot"));
      } else if ((pairp(ra) &&
        pairp(rb) &&
        (!(head(ra) === null)) &&
        (!(tail(ra) === null)) &&
        (!(head(rb) === null)) &&
        (!(tail(rb) === null)))) {
        const sp = al_equal(op, "h.fx.sub");
        const lo0 = (al_truthy(sp) ? (head(ra) - tail(rb)) : (head(ra) + head(rb)));
        const hi0 = (al_truthy(sp) ? (tail(ra) - head(rb)) : (tail(ra) + tail(rb)));
        if (((lo0 >= -1152921504606846976n) && (hi0 <= 1152921504606846975n))) {
          return mapPut(vrm, d0, cons(lo0, hi0));
        } else {
          return vrm;
        }
      } else {
        return vrm;
      }
    })() : ((al_equal(op, "h.fx.shr") && pairp(args) && pairp(tail(args))) ? (() => {
      const ra = xaAirIpaLrValRng(nth(0n, args), vrm);
      const rb = xaAirIpaLrValRng(nth(1n, args), vrm);
      if ((al_eq(ra, sym("bot")) || al_eq(rb, sym("bot")))) {
        return mapPut(vrm, d0, sym("bot"));
      } else if ((pairp(ra) &&
        pairp(rb) &&
        (!(head(rb) === null)) &&
        al_equal(head(rb), tail(rb)) &&
        (head(rb) >= 0n) &&
        (head(rb) <= 60n))) {
        const lo0 = ((head(ra) === null) ? null : xaAirDpSarExact(head(ra), head(rb)));
        const hi0 = ((tail(ra) === null) ? null : xaAirDpSarExact(tail(ra), head(rb)));
        if (al_truthy(xaAirIpaLrRngOkP(lo0, hi0))) {
          return mapPut(vrm, d0, cons(lo0, hi0));
        } else {
          return vrm;
        }
      } else {
        return vrm;
      }
    })() : ((al_equal(op, "h.fx.and") && pairp(args) && pairp(tail(args))) ? (() => {
      const r0 = xaAirIpaLrValRng(nth(0n, args), vrm);
      const r1 = xaAirIpaLrValRng(nth(1n, args), vrm);
      const nn0 = (pairp(r0) && (al_bool((!(head(r0) === null))) && al_bool((head(r0) >= 0n))));
      const nn1 = (pairp(r1) && (al_bool((!(head(r1) === null))) && al_bool((head(r1) >= 0n))));
      const hi0 = ((al_truthy(nn0) && (!(tail(r0) === null))) ? tail(r0) : null);
      const hi1 = ((al_truthy(nn1) && (!(tail(r1) === null))) ? tail(r1) : null);
      const nhi = (((!(hi0 === null)) && (!(hi1 === null))) ? ((hi0 < hi1) ? hi0 : hi1) : ((!(hi0 === null)) ? hi0 : hi1));
      if ((al_truthy(nn0) || al_truthy(nn1))) {
        return mapPut(vrm, d0, cons(0n, nhi));
      } else {
        return vrm;
      }
    })() : vrm))))))))))));
    const st1 = ((!al_truthy(one)) ? st : ((al_equal(op, "h.str.len") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("var"))) ? mapPut(st, ("lbv:" + d0), cons(xaAirOptDpRefGet(xaAirVOpArg1(head(args)), st), 0n)) : ((al_truthy(pvlenP) && pairp(tail(args)) && al_eq(xaAirVOpTag(nth(1n, args)), sym("var"))) ? mapPut(st, ("lbv:" + d0), cons(xaAirOptDpRefGet(xaAirVOpArg1(nth(1n, args)), st), 0n)) : ((al_equal(op, "h.refine") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("var"))) ? (() => {
      const av = xaAirVOpArg1(head(args));
      const s1 = mapPut(st, ("ref:" + d0), xaAirOptDpRefGet(av, st));
      const lb = (st.get(("lbv:" + av)) ?? null);
      if ((lb === null)) {
        return s1;
      } else {
        return mapPut(s1, ("lbv:" + d0), lb);
      }
    })() : ((al_equal(op, "h.fx.sub") &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var"))) ? (() => {
      const lb = (st.get(("lbv:" + xaAirVOpArg1(nth(0n, args)))) ?? null);
      const ra = xaAirIpaLrValRng(nth(0n, args), vrm);
      const rb = xaAirIpaLrValRng(nth(1n, args), vrm);
      const k = ((pairp(rb) && (!(head(rb) === null)) && al_equal(head(rb), tail(rb))) ? head(rb) : null);
      const noWrap = (
        al_bool((!(k === null))) &&
        (
          pairp(ra) &&
          (
            al_bool((!(head(ra) === null))) &&
            (
              al_bool(((head(ra) - k) >= -1152921504606846976n)) &&
              (
                al_bool((k >= 0n)) ||
                (al_bool((!(tail(ra) === null))) && al_bool(((tail(ra) - k) <= 1152921504606846975n)))
              )
            )
          )
        )
      );
      if ((pairp(lb) && al_truthy(noWrap) && ((tail(lb) + k) >= 0n) && ((tail(lb) + k) <= 64n))) {
        return mapPut(st, ("lbv:" + d0), cons(head(lb), (tail(lb) + k)));
      } else {
        return st;
      }
    })() : st)))));
    const cop = ((al_truthy(one) && pairp(args) && pairp(tail(args))) ? xaAirIpaHrelCmp(op) : null);
    const cm1 = ((cop === null) ? cm : mapPut(cm, d0, [cop, nth(0n, args), nth(1n, args)]));
    return xaAirIpaHrelInsts(insts, al_wrap((i + 1n)), n, valtbl, cands, vrm1, st1, cm1, head(mr), head(lr), widenP, tail(lr));
  }
}

/** Push one block-ref edge for AIR-H relational + interval IPA (back-edges to `b=0` merge into `nprng`/`nrel` too!). */
// local
function xaAirIpaHrelPush(nm: unknown, op: unknown, blkidx: unknown, blks: unknown, cands: unknown, vrm: unknown, st: unknown, nprng: unknown, nbrng: unknown, nrel: unknown, pst: unknown, widenP: unknown, chg: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(op), sym("blk-ref"))))) {
    return [nprng, nbrng, nrel, pst, chg];
  } else {
    const tbn = al_str(xaAirVOpArg1(op));
    const tbi = (blkidx.get(tbn) ?? null);
    if ((tbi === null)) {
      return [nprng, nbrng, nrel, pst, chg];
    } else {
      const ea = xaAirVOpArg2(op);
      const bps = xaAirBlkParams(al_vec_ref(blks, tbi));
      const b0C = (al_bool((tbi === 0n)) && al_bool(cands.has(nm)));
      const mr = (
        al_truthy(b0C)
          ? xaAirIpaHrelMergeArgs(nm, true, ea, bps, 0n, vrm, nprng, widenP, chg)
          : xaAirIpaHrelMergeArgs((nm + ":" + tbn), true, ea, bps, 0n, vrm, nbrng, widenP, chg)
      );
      const lr = (al_truthy(b0C) ? xaAirIpaLsubSite(nm, ea, cands, st, nrel, tail(mr)) : cons(nrel, tail(mr)));
      const old = (pst.get(tbi) ?? null);
      const pst1 = ((old === null) ? mapPut(pst, tbi, cons(vrm, st)) : (al_eq(old, sym("multi")) ? pst : mapPut(pst, tbi, sym("multi"))));
      return [(al_truthy(b0C) ? head(mr) : nprng), (al_truthy(b0C) ? nbrng : head(mr)), head(lr), pst1, tail(lr)];
    }
  }
}

/** Pushes every `sw-arm` and `default` target of an AIR-H `switch` terminator through `xa-air-ipa-hrel-push`. */
// local
function xaAirIpaHrelPushSw(ops: unknown, nm: unknown, blkidx: unknown, blks: unknown, cands: unknown, vr1: unknown, st1: unknown, np1: unknown, nbrng: unknown, nr1: unknown, pst: unknown, widenP: unknown, ch1: unknown): unknown {
  if ((ops === null)) {
    return [np1, nbrng, nr1, pst, ch1];
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    const tgt = (al_eq(tg, sym("sw-arm")) ? nth(2n, op) : (al_eq(tg, sym("blk-ref")) ? op : null));
    if ((tgt === null)) {
      return xaAirIpaHrelPushSw(tail(ops), nm, blkidx, blks, cands, vr1, st1, np1, nbrng, nr1, pst, widenP, ch1);
    } else {
      const e = xaAirIpaHrelPush(nm, tgt, blkidx, blks, cands, vr1, st1, np1, nbrng, nr1, pst, widenP, ch1);
      return xaAirIpaHrelPushSw(tail(ops), nm, blkidx, blks, cands, vr1, st1, nth(0n, e), nth(1n, e), nth(2n, e), nth(3n, e), widenP, nth(4n, e));
    }
  }
}

/** Transfer one AIR-H function in RPO during one IPA round. */
// local
function xaAirIpaHrelRpo(fn: unknown, rpo: unknown, pi: unknown, cands: unknown, prng: unknown, brng: unknown, relM: unknown, pst: unknown, ex: unknown, nprng: unknown, nbrng: unknown, nrel: unknown, widenP: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return [nprng, nbrng, nrel, chg];
  } else {
    const b = head(rpo);
    const nm = al_str(xaAirFnName(fn));
    const blks = xaAirFnBlocks(fn);
    const blk = al_vec_ref(blks, b);
    const bn = al_str(xaAirBlkName(blk));
    const idom = nth(1n, pi);
    const beM = nth(2n, pi);
    const it = nth(3n, pi);
    const isBe = al_bool(beM.has(b));
    const bad = al_or(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"), () => al_bool(it.has(bn)));
    const p0 = (pst.get(b) ?? null);
    const inh = (al_truthy(bad) ? null : (((!al_truthy(isBe)) && pairp(p0)) ? p0 : ((b > 0n) ? (() => {
      const d = (idom.get(b) ?? null);
      if ((d === null)) {
        return null;
      } else {
        return (ex.get(d) ?? null);
      }
    })() : null)));
    const v0 = (pairp(inh) ? head(inh) : new Map());
    const s0 = (pairp(inh) ? tail(inh) : new Map());
    const v1 = ((b === 0n) ? tail(xaAirIpaLrLoadEntry(
      nm,
      (al_bool(cands.has(nm)) && al_bool((!al_truthy(bad)))),
      xaAirBlkParams(blk),
      0n,
      new Map(),
      prng,
      new Map(),
      v0
    )) : (al_truthy(isBe) ? tail(xaAirIpaLrLoadBp(
      (nm + ":" + (bn + ":")),
      bad,
      xaAirBlkParams(blk),
      0n,
      new Map(),
      brng,
      new Map(),
      v0
    )) : tail(xaAirIpaLrLoadBp(
      (nm + ":" + (bn + ":")),
      bad,
      xaAirBlkParams(blk),
      0n,
      new Map(),
      nbrng,
      new Map(),
      v0
    ))));
    const s1 = (
      ((b === 0n) && cands.has(nm) && (!al_truthy(bad)))
        ? xaAirIpaLsubSeedPs(nm, xaAirBlkParams(blk), 0n, xaAirBlkParams(blk), relM, true, s0)
        : s0
    );
    const ir = xaAirIpaHrelInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), xaAirFnValtbl(fn), cands, v1, s1, new Map(), nprng, nrel, widenP, chg);
    const vr1 = nth(0n, ir);
    const st1 = nth(1n, ir);
    const cm1 = nth(2n, ir);
    const np1 = nth(3n, ir);
    const nr1 = nth(4n, ir);
    const ch1 = nth(5n, ir);
    const ex1 = mapPut(ex, b, cons(vr1, st1));
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    if ((al_equal(top, "br") && pairp(tas) && pairp(tail(tas)) && pairp(tail(tail(tas))))) {
      const ci = (
        al_eq(xaAirVOpTag(nth(0n, tas)), sym("var"))
          ? (cm1.get(xaAirVOpArg1(nth(0n, tas))) ?? null)
          : null
      );
      const vt = xaAirIpaLrEdgeRm(ci, true, vr1, new Map());
      const vf = xaAirIpaLrEdgeRm(ci, null, vr1, new Map());
      const e1 = xaAirIpaHrelPush(nm, nth(1n, tas), xaAirFnBlkidx(fn), blks, cands, vt, st1, np1, nbrng, nr1, pst, widenP, ch1);
      const e2 = xaAirIpaHrelPush(nm, nth(2n, tas), xaAirFnBlkidx(fn), blks, cands, vf, st1, nth(0n, e1), nth(1n, e1), nth(2n, e1), nth(3n, e1), widenP, nth(4n, e1));
      return xaAirIpaHrelRpo(fn, tail(rpo), pi, cands, prng, brng, relM, nth(3n, e2), ex1, nth(0n, e2), nth(1n, e2), nth(2n, e2), widenP, nth(4n, e2));
    } else if ((al_equal(top, "jump") && pairp(tas))) {
      const e1 = xaAirIpaHrelPush(nm, nth(0n, tas), xaAirFnBlkidx(fn), blks, cands, vr1, st1, np1, nbrng, nr1, pst, widenP, ch1);
      return xaAirIpaHrelRpo(fn, tail(rpo), pi, cands, prng, brng, relM, nth(3n, e1), ex1, nth(0n, e1), nth(1n, e1), nth(2n, e1), widenP, nth(4n, e1));
    } else if ((al_equal(top, "switch") && pairp(tas))) {
      const e1 = xaAirIpaHrelPushSw(tail(tas), nm, xaAirFnBlkidx(fn), blks, cands, vr1, st1, np1, nbrng, nr1, pst, widenP, ch1);
      return xaAirIpaHrelRpo(fn, tail(rpo), pi, cands, prng, brng, relM, nth(3n, e1), ex1, nth(0n, e1), nth(1n, e1), nth(2n, e1), widenP, nth(4n, e1));
    } else if (((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
      pairp(tas) &&
      al_eq(xaAirVOpTag(head(tas)), sym("imm-sym")))) {
      const tgt = al_str(xaAirVOpArg1(head(tas)));
      const mr = xaAirIpaHrelMergeSite(tgt, tail(tas), cands, vr1, np1, widenP, ch1);
      const lr = xaAirIpaLsubSite(tgt, tail(tas), cands, st1, nr1, tail(mr));
      return xaAirIpaHrelRpo(fn, tail(rpo), pi, cands, prng, brng, relM, pst, ex1, head(mr), nbrng, head(lr), widenP, tail(lr));
    } else {
      return xaAirIpaHrelRpo(fn, tail(rpo), pi, cands, prng, brng, relM, pst, ex1, np1, nbrng, nr1, widenP, ch1);
    }
  }
}

/** Runs one whole-module AIR-H relational and interval IPA transfer round across `fns`. */
// local
function xaAirIpaHrelRound(fns: unknown, pris: unknown, cands: unknown, prng: unknown, brng: unknown, relM: unknown, nprng: unknown, nbrng: unknown, nrel: unknown, widenP: unknown, chg: unknown): unknown {
  if ((fns === null)) {
    return [nprng, nbrng, nrel, chg];
  } else {
    const fn = head(fns);
    const pi = (pris.get(al_str(xaAirFnName(fn))) ?? null);
    const r = (
      (pi === null)
        ? [nprng, nbrng, nrel, chg]
        : xaAirIpaHrelRpo(fn, nth(0n, pi), pi, cands, prng, brng, relM, new Map(), new Map(), nprng, nbrng, nrel, widenP, chg)
    );
    return xaAirIpaHrelRound(tail(fns), pris, cands, prng, brng, relM, nth(0n, r), nth(1n, r), nth(2n, r), widenP, nth(3n, r));
  }
}

/** Narrows converged AIR-H parameter and block-parameter intervals up to `rem` rounds. */
// local
function xaAirIpaHrelNarrow(fns: unknown, pris: unknown, cands: unknown, prng: unknown, brng: unknown, relM: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return cons(prng, relM);
  } else {
    const nr = xaAirIpaHrelRound(fns, pris, cands, prng, brng, relM, new Map(), new Map(), relM, null, null);
    const pr1 = xaAirIpaLrNarrowInter(mapKeys(prng), prng, nth(0n, nr), new Map());
    const br1 = ((pr1 === null) ? null : xaAirIpaLrNarrowInter(mapKeys(brng), brng, nth(1n, nr), new Map()));
    if (((pr1 === null) || (br1 === null))) {
      return cons(new Map(), relM);
    } else {
      return xaAirIpaHrelNarrow(fns, pris, cands, pr1, br1, relM, al_wrap((rem - 1n)));
    }
  }
}

/** Iterates AIR-H relational and interval IPA to fixpoint (fail-closed at 36 rounds) then narrows. */
// local
function xaAirIpaHrelFp(fns: unknown, pris: unknown, cands: unknown, prng: unknown, brng: unknown, relM: unknown, rnd: bigint): unknown {
  if ((rnd >= 36n)) {
    return null;
  } else {
    const r = xaAirIpaHrelRound(fns, pris, cands, prng, brng, relM, prng, brng, relM, al_bool((rnd >= 12n)), null);
    if (al_truthy(nth(3n, r))) {
      return xaAirIpaHrelFp(fns, pris, cands, nth(0n, r), nth(1n, r), nth(2n, r), al_wrap((rnd + 1n)));
    } else {
      return xaAirIpaHrelNarrow(fns, pris, cands, nth(0n, r), nth(1n, r), nth(2n, r), 8n);
    }
  }
}

/** Whole-module AIR-H relational `len(s) - K` + `(range lo hi)` IPA (returns `(prng . lsub)` or nil). */
export function xaAirIpaHrelMod(fns: unknown, data: unknown): unknown {
  if (((fns === null) || (!al_truthy(xaAirIpaHrelAnyHP(fns))))) {
    return null;
  } else {
    const sc = xaAirIpa2ScanFns(fns, xaAirIpa2ScanData(data, new Map()), new Map());
    const cands = xaAirIpa2BuildCands(fns, head(sc), tail(sc), new Map());
    if ((al_len(cands) === 0n)) {
      return null;
    } else {
      const res = xaAirIpaHrelFp(fns, xaAirIpaLrPris(fns, new Map()), cands, new Map(), new Map(), new Map(), 0n);
      if (((res === null) || ((al_len(head(res)) === 0n) && (al_len(tail(res)) === 0n)))) {
        return null;
      } else {
        return res;
      }
    }
  }
}

/** Intra-procedural AIR-L interval propagation for already-loop-converted candidate `fn` (`b0` params already stamped). */
// local
function xaAirIpaHrelLoopFp(fns: unknown, pris: unknown, blen: unknown, brng: unknown, rnd: bigint): unknown {
  if ((rnd >= 24n)) {
    return null;
  } else {
    const r = xaAirIpaLrRound(
      fns,
      pris,
      new Map(),
      new Map(),
      new Map(),
      new Map(),
      blen,
      new Map(),
      brng,
      new Map(),
      new Map(),
      new Map(),
      blen,
      new Map(),
      brng,
      new Map(),
      al_bool((rnd >= 8n)),
      null
    );
    if (al_truthy(nth(6n, r))) {
      return xaAirIpaHrelLoopFp(fns, pris, nth(2n, r), nth(4n, r), al_wrap((rnd + 1n)));
    } else {
      return nth(
        4n,
        xaAirIpaLrNarrow(
          fns,
          pris,
          new Map(),
          new Map(),
          new Map(),
          new Map(),
          nth(2n, r),
          new Map(),
          nth(4n, r),
          new Map(),
          6n
        )
      );
    }
  }
}

/** Stamps intra-procedural AIR-L loop-header parameter ranges onto an already-loop-converted candidate. */
// local
function xaAirIpaHrelStampLoops(fn: unknown): unknown {
  const nm = al_str(xaAirFnName(fn));
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const pris = xaAirIpaLrPris([fn], new Map());
  const pi = (pris.get(nm) ?? null);
  if (((pi === null) || (al_len(nth(2n, pi)) === 0n))) {
    return fn;
  } else {
    const brng = xaAirIpaHrelLoopFp([fn], pris, new Map(), new Map(), 0n);
    if (((brng === null) || (al_len(brng) === 0n))) {
      return fn;
    } else {
      const ed = xaAirIpaLrStampBlks(
        nm,
        blks,
        1n,
        nb,
        true,
        nth(3n, pi),
        new Map(),
        new Map(),
        new Map(),
        brng,
        new Map()
      );
      if ((al_len(ed) === 0n)) {
        return fn;
      } else {
        return xaAirOptRebuildFn(fn, xaAirOptHMergeBlks(blks, 0n, nb, ed, null));
      }
    }
  }
}

/** Apply converged AIR-H `(prng . lsub)` seeds under key `knm` (base fn name for `__pwf` twins) to AIR-L candidate `fn`. */
export function xaAirIpaHrelApplyOne(fn: unknown, knm: unknown, hrel: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  if (((nb === 0n) || (!al_truthy(xaAirOptLoopEnabledP(fn))))) {
    return fn;
  } else {
    const b0 = al_vec_ref(blks, 0n);
    const b0n = al_str(xaAirBlkName(b0));
    const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
    if ((al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b0), "handler")) || it.has(b0n))) {
      return fn;
    } else {
      const prng = head(hrel);
      const relM = tail(hrel);
      const fpR = xaAirIpaLrStampPs(xaAirFnParams(fn), knm, 0n, new Map(), prng, null, null);
      const bpR = xaAirIpaLrStampPs(xaAirBlkParams(b0), knm, 0n, new Map(), prng, null, null);
      const rseed = xaAirIpaLsubSeedPs(knm, head(bpR), 0n, head(bpR), relM, null, new Map());
      const hasRel = al_bool((al_len(rseed) > 0n));
      if (((!al_truthy(tail(fpR))) && (!al_truthy(tail(bpR))) && (!al_truthy(hasRel)))) {
        return fn;
      } else {
        const nb0 = (
          al_truthy(tail(bpR))
            ? xaAirMkBlk(0n, xaAirBlkName(b0), head(bpR), xaAirBlkInsts(b0), xaAirBlkTerm(b0), xaAirBlkAttrs(b0))
            : b0
        );
        const nblks = (
          al_truthy(tail(bpR))
            ? xaAirOptHMergeBlks(blks, 0n, nb, mapPut(new Map(), 0n, nb0), null)
            : blks
        );
        const fn1 = (
          (al_truthy(tail(fpR)) || al_truthy(tail(bpR)))
            ? xaAirOptRebuildFn(
              xaAirMkFn(
                xaAirFnName(fn),
                head(fpR),
                xaAirFnRets(fn),
                xaAirFnEffects(fn),
                xaAirFnCaps(fn),
                nblks,
                new Map(),
                null,
                new Map(),
                xaAirFnAttrs(fn)
              ),
              nblks
            )
            : fn
        );
        const fn2 = ((nb > 1n) ? xaAirIpaHrelStampLoops(fn1) : fn1);
        if (al_truthy(hasRel)) {
          return xaAirOptLicmFn(xaAirOptLDomPropCoreRel(xaAirOptLSr(fn2), rseed));
        } else if ((al_truthy(tail(fpR)) || al_truthy(tail(bpR)))) {
          return xaAirOptLicmFn(xaAirOptLDomPropCore(xaAirOptLSr(fn2)));
        } else {
          return fn2;
        }
      }
    }
  }
}

