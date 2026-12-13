// [Alien pure view (ts) | 235 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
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
 * State vector: 6-slot hot (vec vid insts-rev fblks-rev bid blk-hdr cold) + 15-slot cold
 * Hot slots:
 *  0: next-vid       1: cur-binsts-rev  2: fblks-rev       3: next-bid
 *  4: blk-hdr (nil or (vec bname bparams battrs))           5: cold (15 slots)
 * Cold slots:
 *  0: used-vals      1: used-blks       2: subst           3: cur-src
 *  4: kind-map       5: data-kind-map   6: f64-unbox-map   7: elide-box-set
 *  8: trap-type (nil or (cons bid src))
 *  9: vector shape facts (nil or 9-slot vec, see xa-air-h2l-vs-*)
 * 10: block-local `h.f64.unbox` results (used only in their defining block; renamed instead of copied)
 * 11: structurally tag-0 fixnum values (xa-air-h2l-note-fxw)
 * 12: u64-unbox-map (boxed `val` -> raw unboxed `i64` SSA vreg)
 * 13: elide-u64-set (u64-producing destinations whose `val` boxing is elided)
 * 14: o2-p (non-nil for `-O2` non-compact functions enabling heavy inline HAMT lowerings)
 */
export function xaAirH2lMkSt(usedVals: unknown, usedBlks: unknown, subst: unknown): unknown {
  return [
    0n,
    null,
    null,
    0n,
    null,
    [
      usedVals,
      usedBlks,
      subst,
      null,
      new Map(),
      new Map(),
      new Map(),
      new Map(),
      null,
      null,
      null,
      new Map(),
      new Map(),
      new Map(),
      null
    ]
  ];
}

/** Read the next SSA value counter for fresh `l_*` AIR-L virtual registers. */
export function xaAirH2lStVid(st: unknown): unknown {
  return al_vec_ref(st, 0n);
}

/** Read the reversed instruction list accumulated in the currently open AIR-L block. */
export function xaAirH2lStInsts(st: unknown): unknown {
  return al_vec_ref(st, 1n);
}

/** Read the reversed list of finalized raw AIR-L basic blocks for the current function. */
export function xaAirH2lStFblks(st: unknown): unknown {
  return al_vec_ref(st, 2n);
}

/** Read the next basic-block counter for fresh `lb_*` AIR-L block labels. */
export function xaAirH2lStBid(st: unknown): unknown {
  return al_vec_ref(st, 3n);
}

/** Read the set of pre-existing SSA value names in the function that fresh `l_*` names must skip. */
export function xaAirH2lStUvals(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 5n), 0n);
}

/** Read the set of pre-existing basic-block labels in the function that fresh `lb_*` names must skip. */
export function xaAirH2lStUblks(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 5n), 1n);
}

/**
 * Read the variable substitution map collapsing eliminated `h.refine`/`h.check` results to their source
 * SSA values.
 */
export function xaAirH2lStSubst(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 5n), 2n);
}

/** Read the source-location metadata attached to the AIR-H instruction currently being lowered. */
export function xaAirH2lStSrc(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 5n), 3n);
}

/** Read the SSA value-to-kind map used to elide redundant tag checks during H->L lowering. */
export function xaAirH2lStKmap(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 5n), 4n);
}

/** Read the module data-label-to-kind map used to infer constant kinds from `imm-data` operands. */
export function xaAirH2lStDkmap(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 5n), 5n);
}

/** Read the per-block map from boxed `val` f64 destinations to their live unboxed `f64` SSA counterparts. */
export function xaAirH2lStF64map(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 5n), 6n);
}

/** Read the set of f64-producing SSA destinations whose heap box allocation can be elided safely. */
export function xaAirH2lStElidebox(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 5n), 7n);
}

/** Read the shared per-function trap-block alist `(kind bid . src)`, or `'no-share` inside arena/catch regions. */
export function xaAirH2lStTraptype(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 5n), 8n);
}

/** Rebuild the hot 6-slot H->L state vector with a replacement cold state vector. */
export function xaAirH2lStWithCold(st: unknown, ncold: unknown): unknown {
  return [
    al_vec_ref(st, 0n),
    al_vec_ref(st, 1n),
    al_vec_ref(st, 2n),
    al_vec_ref(st, 3n),
    al_vec_ref(st, 4n),
    ncold
  ];
}

/** Advance the hot `l_*` SSA value counter in the H->L state. */
export function xaAirH2lStSetVid(st: unknown, vid: unknown): unknown {
  return [
    vid,
    al_vec_ref(st, 1n),
    al_vec_ref(st, 2n),
    al_vec_ref(st, 3n),
    al_vec_ref(st, 4n),
    al_vec_ref(st, 5n)
  ];
}

/** Atomically advance the `l_*` SSA value counter and prepend an emitted AIR-L instruction. */
export function xaAirH2lStSetVidInst(st: unknown, vid: unknown, ins: unknown): unknown {
  return [
    vid,
    cons(ins, al_vec_ref(st, 1n)),
    al_vec_ref(st, 2n),
    al_vec_ref(st, 3n),
    al_vec_ref(st, 4n),
    al_vec_ref(st, 5n)
  ];
}

/** Prepend a lowered AIR-L instruction onto the currently open block's reversed instruction list. */
export function xaAirH2lStPushInst(st: unknown, ins: unknown): unknown {
  return vecSet(st, 1n, cons(ins, al_vec_ref(st, 1n)));
}

/** Update the next `lb_*` basic-block ID counter in the hot H->L state. */
export function xaAirH2lStSetBid(st: unknown, bid: unknown): unknown {
  return [
    al_vec_ref(st, 0n),
    al_vec_ref(st, 1n),
    al_vec_ref(st, 2n),
    bid,
    al_vec_ref(st, 4n),
    al_vec_ref(st, 5n)
  ];
}

/** Replace the currently open AIR-L block header and instruction list. */
export function xaAirH2lStSetBlk(st: unknown, bname: unknown, bparams: unknown, binsts: unknown, battrs: unknown): unknown {
  const hdr = (
    ((bname === null) && (bparams === null) && (battrs === null))
      ? null
      : [bname, bparams, battrs]
  );
  return [al_vec_ref(st, 0n), binsts, al_vec_ref(st, 2n), al_vec_ref(st, 3n), hdr, al_vec_ref(st, 5n)];
}

/** Append a closed raw AIR-L block to the finished list and clear the open block header and instructions. */
export function xaAirH2lStAddFblk(st: unknown, fblk: unknown): unknown {
  return [
    al_vec_ref(st, 0n),
    null,
    cons(fblk, al_vec_ref(st, 2n)),
    al_vec_ref(st, 3n),
    null,
    al_vec_ref(st, 5n)
  ];
}

/** Set the current source-location tag propagated to all AIR-L instructions emitted for the active H instruction. */
export function xaAirH2lStSetSrc(st: unknown, src: unknown): unknown {
  const c = al_vec_ref(st, 5n);
  if (al_eq(al_vec_ref(c, 3n), src)) {
    return st;
  } else {
    return xaAirH2lStWithCold(st, vecSet(c, 3n, src));
  }
}

/** Install the precomputed SSA `kind-map` and module `data-kind-map` into the H->L state. */
export function xaAirH2lStSetKinds(st: unknown, kindMap: unknown, dataMap: unknown): unknown {
  const c = al_vec_ref(st, 5n);
  return xaAirH2lStWithCold(st, [
    al_vec_ref(c, 0n),
    al_vec_ref(c, 1n),
    al_vec_ref(c, 2n),
    al_vec_ref(c, 3n),
    kindMap,
    dataMap,
    al_vec_ref(c, 6n),
    al_vec_ref(c, 7n),
    al_vec_ref(c, 8n),
    al_vec_ref(c, 9n),
    al_vec_ref(c, 10n),
    al_vec_ref(c, 11n),
    al_vec_ref(c, 12n),
    al_vec_ref(c, 13n),
    al_vec_ref(c, 14n)
  ]);
}

/** Read the function-wide boxed-to-unboxed `u64` raw `i64` tracking map. */
export function xaAirH2lStU64map(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 5n), 12n);
}

/** Replace the boxed-to-unboxed `u64` raw `i64` tracking map. */
export function xaAirH2lStSetU64map(st: unknown, u64map: unknown): unknown {
  const c = al_vec_ref(st, 5n);
  if (al_eq(al_vec_ref(c, 12n), u64map)) {
    return st;
  } else {
    return xaAirH2lStWithCold(st, vecSet(c, 12n, u64map));
  }
}

/** Read the precomputed set of u64 destinations whose `val` boxing can be elided. */
export function xaAirH2lStElideu64(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 5n), 13n);
}

/** Install the precomputed set of u64 destinations whose `val` boxing can be elided. */
export function xaAirH2lStSetElideu64(st: unknown, m: unknown): unknown {
  const c = al_vec_ref(st, 5n);
  return xaAirH2lStWithCold(st, vecSet(c, 13n, m));
}

/** Read whether heavy `-O2` inline H->L lowerings (e.g. fixnum/short-string HAMT map-get) are enabled. */
export function xaAirH2lStO2P(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 5n), 14n);
}

/** Enable or disable heavy `-O2` inline H->L lowerings for the current function. */
export function xaAirH2lStSetO2(st: unknown, o2P: unknown): unknown {
  const c = al_vec_ref(st, 5n);
  return xaAirH2lStWithCold(st, vecSet(c, 14n, o2P));
}

/** Replace the function-wide boxed-to-unboxed `f64` tracking map (entries valid wherever `def-blk[dst]` dominates under SSA). */
export function xaAirH2lStSetF64map(st: unknown, f64map: unknown): unknown {
  const c = al_vec_ref(st, 5n);
  if (al_eq(al_vec_ref(c, 6n), f64map)) {
    return st;
  } else {
    return xaAirH2lStWithCold(st, vecSet(c, 6n, f64map));
  }
}

/** Install the precomputed set of f64 destinations whose heap boxing can be elided. */
export function xaAirH2lStSetElidebox(st: unknown, elidebox: unknown): unknown {
  const c = al_vec_ref(st, 5n);
  return xaAirH2lStWithCold(st, vecSet(c, 7n, elidebox));
}

/** Update the shared trap-block registry (or set `'no-share` for functions containing regions). */
export function xaAirH2lStSetTraptype(st: unknown, tt: unknown): unknown {
  const c = al_vec_ref(st, 5n);
  return xaAirH2lStWithCold(st, vecSet(c, 8n, tt));
}

/** Read the set of block-local `h.f64.unbox` results. */
export function xaAirH2lStLocalf(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 5n), 10n);
}

/** Install the set of block-local `h.f64.unbox` results. */
export function xaAirH2lStSetLocalf(st: unknown, m: unknown): unknown {
  const c = al_vec_ref(st, 5n);
  return xaAirH2lStWithCold(st, vecSet(c, 10n, m));
}

/** Replace the substitution map (block-local renames are added and dropped around one block). */
export function xaAirH2lStSetSubst(st: unknown, subst: unknown): unknown {
  const c = al_vec_ref(st, 5n);
  if (al_eq(al_vec_ref(c, 2n), subst)) {
    return st;
  } else {
    return xaAirH2lStWithCold(st, vecSet(c, 2n, subst));
  }
}

/** Read the per-function vector shape facts (`xa-air-h2l-vs-analyze`), or nil when disabled. */
export function xaAirH2lStVs(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 5n), 9n);
}

/** Replace the vector shape facts. */
export function xaAirH2lStSetVs(st: unknown, vs: unknown): unknown {
  const c = al_vec_ref(st, 5n);
  return xaAirH2lStWithCold(st, vecSet(c, 9n, vs));
}

/** Read the set of values whose lowering made them fixnums by construction (xa-air-h2l-note-fxw). */
export function xaAirH2lStFxw(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 5n), 11n);
}

/**
 * True when instruction `ins` defines `w` with its low 3 bits zero by construction: a left shift by 3 or more, or an
 * `l.and` or `l.mul` with an immediate multiple of 8. alien-ir-verify proves the same results fixnums (GC-root rule
 * R1) from the machine code alone, without the compiler's facts.
 */
export function xaAirH2lTag0DefP(ins: unknown, w: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  return (
    pairp(ds)
      ? (
        (tail(ds) === null)
          ? (
            al_equal(xaAirVDstName(head(ds)), w)
              ? (
                al_equal(al_str(xaAirVDstType(head(ds))), "i64")
                  ? (
                    pairp(args)
                      ? (
                        pairp(tail(args))
                          ? (() => {
                            const a0 = head(args);
                            const a1 = nth(1n, args);
                            if (al_equal(op, "l.shl")) {
                              return (
                                al_eq(xaAirVOpTag(a1), sym("imm-i"))
                                  ? (
                                    al_truthy(xaAirLFixnumFits(xaAirVOpArg1(a1)))
                                      ? al_bool(((xaAirVOpArg1(a1) & 63n) >= 3n))
                                      : null
                                  )
                                  : null
                              );
                            } else if ((al_equal(op, "l.and") || al_equal(op, "l.mul"))) {
                              return (
                                (al_eq(xaAirVOpTag(a1), sym("imm-i")) && al_bool((al_mod(xaAirVOpArg1(a1), 8n) === 0n))) ||
                                (al_eq(xaAirVOpTag(a0), sym("imm-i")) && al_bool((al_mod(xaAirVOpArg1(a0), 8n) === 0n)))
                              );
                            } else {
                              return null;
                            }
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

/**
 * Before `dname` is defined by `(l.fix.word w)`, record it as a fixnum by construction when the instruction emitted
 * just before defines `w` that way (xa-air-h2l-tag0-def-p), as the inline word, byte and shift lowerings do; returns
 * the state. A product keeps such a value as its tagged factor (xa-air-h2l-mul-untag-b-p).
 */
export function xaAirH2lNoteFxw(dname: unknown, op: unknown, args: unknown, st: unknown): unknown {
  if ((al_equal(op, "l.fix.word") &&
    pairp(args) &&
    al_eq(xaAirVOpTag(head(args)), sym("var")) &&
    pairp(xaAirH2lStInsts(st)) &&
    al_truthy(xaAirH2lTag0DefP(head(xaAirH2lStInsts(st)), xaAirVOpArg1(head(args)))))) {
    const c = al_vec_ref(st, 5n);
    return xaAirH2lStWithCold(st, vecSet(c, 11n, mapPut(al_vec_ref(c, 11n), dname, true)));
  } else {
    return st;
  }
}

/**
 * True when operand `opnd` of a fixnum product carries a tag witness alien-ir-verify sees in the machine code: this
 * lowering tag-checks it (`fix` nil: not statically proven) or it is a fixnum by construction (xa-air-h2l-note-fxw).
 */
export function xaAirH2lMulWitnessP(opnd: unknown, fix: unknown, st: unknown): unknown {
  return (
    al_bool((!al_truthy(fix))) ||
    (al_eq(xaAirVOpTag(opnd), sym("var")) && al_bool(xaAirH2lStFxw(st).has(xaAirVOpArg1(opnd))))
  );
}

/**
 * True when a product of two variable fixnums untags its second operand instead of its first. `(w >> 3) * v` is
 * tag-correct only when `v` is a fixnum, so the tagged factor must be the operand with a visible witness whenever
 * only one has one. Untagging a fixnum by construction (`x << 3`) lets strength reduction fold `(x << 3) >> 3` to
 * the raw `x`, leaving a raw times a fact-trusted factor that alien-ir-verify cannot prove a fixnum (R1) when the
 * product is live across a GC call, such as the cold call of an inline `bytes-u64-at`.
 */
export function xaAirH2lMulUntagBP(aOp: unknown, bOp: unknown, aFix: unknown, bFix: unknown, st: unknown): unknown {
  return ((!(al_truthy(xaAirH2lMulWitnessP(bOp, bFix, st)))) ? xaAirH2lMulWitnessP(aOp, aFix, st) : null);
}

/** Defining instruction of SSA var `vn` in `fn` (its first destination is `vn`), or nil for a block parameter. */
export function xaAirLR1wDef(vn: unknown, fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const ve = xaAirVValEntry(vn, xaAirFnValtbl(fn));
  const b = ((ve === null) ? -1n : nth(3n, ve));
  const i = ((ve === null) ? -1n : nth(4n, ve));
  if (((!numberp(b)) || (!numberp(i)) || (b < 0n) || (i < 0n) || (b >= xaAirVNblks(blocks)))) {
    return null;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blocks, b));
    const d = ((i < xaAirVNinsts(insts)) ? xaAirVInstAt(insts, i) : null);
    const ds = ((d === null) ? null : xaAirInstDsts(d));
    if ((pairp(ds) && al_equal(xaAirVDstName(head(ds)), vn))) {
      return d;
    } else {
      return null;
    }
  }
}

/**
 * True when `ins` may reach a safepoint or a call: a call, an allocation, a barrier store (`l.store.wb`, whose
 * remembered-set slow path is a call) or any AIR-H op.
 */
export function xaAirLR1wCallInsP(ins: unknown): unknown {
  const o = al_str(xaAirInstOp(ins));
  return al_or(
    xaAirVAnyCallOpP(o),
    () => al_or(
      stringEqAt(o, 0n, "l.alloc"),
      () => (al_equal(o, "l.store.wb") ? true : stringEqAt(o, 0n, "h."))
    )
  );
}

/** True when an instruction of `insts[i..n)` satisfies xa-air-l-r1w-call-ins-p. */
export function xaAirLR1wCallsP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirLR1wCallInsP(al_vec_ref(insts, i)))) {
    return true;
  } else {
    return xaAirLR1wCallsP(insts, al_wrap((i + 1n)), n);
  }
}

/** Block names a terminator's operands `args` target (`blk-ref` operands and the targets of `sw-arm` operands). */
export function xaAirLR1wTargets(args: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else if (al_eq(xaAirVOpTag(head(args)), sym("blk-ref"))) {
    return xaAirLR1wTargets(tail(args), cons(xaAirVOpArg1(head(args)), acc));
  } else if (al_eq(xaAirVOpTag(head(args)), sym("sw-arm"))) {
    return xaAirLR1wTargets(tail(args), cons(xaAirVOpArg1(nth(2n, head(args))), acc));
  } else {
    return xaAirLR1wTargets(tail(args), acc);
  }
}

/** xa-air-l-r1w-preds entries for edges from block `b` to the names `ts` using in-place `!map`. */
/** @unique m: !map, -> !map */
export function xaAirLR1wPredsAdd(ts: unknown, b: unknown, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ts === null)) {
    return m;
  } else {
    const e = (m.get(head(ts)) ?? null);
    return xaAirLR1wPredsAdd(tail(ts), b, mapPut(m, head(ts), ((e === null) ? cons(1n, b) : cons(al_wrap((head(e) + 1n)), b))));
  }
}

/** Names of the handler blocks `h.catch.enter` instructions of `insts[i..n)` name (implicit unwind edges). */
export function xaAirLR1wCatchTargets(insts: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    return xaAirLR1wCatchTargets(insts, al_wrap((i + 1n)), n, (
      al_equal(al_str(xaAirInstOp(ins)), "h.catch.enter")
        ? xaAirLR1wTargets(xaAirInstArgs(ins), acc)
        : acc
    ));
  }
}

/**
 * Map from block name to `(edge-count . last-predecessor-index)` over `blocks[b..nb)`: terminator edges, the implicit
 * edges of `h.catch.enter` handlers, and (seeded by xa-air-l-r1w-fn) the function entry into block 0.
 */
/** @unique m: !map, -> !map */
export function xaAirLR1wPreds(blocks: unknown, b: unknown, nb: unknown, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const insts = xaAirBlkInsts(blk);
    const ts = ((!(tm === null)) ? xaAirLR1wTargets(xaAirTermArgs(tm), null) : null);
    return xaAirLR1wPreds(blocks, al_wrap((b + 1n)), nb, xaAirLR1wPredsAdd(xaAirLR1wCatchTargets(insts, 0n, al_len(insts), ts), b, m));
  }
}

/**
 * True when SSA var `vn` is defined before position `j` of block `b` with no instruction that may call in between
 * (xa-air-l-r1w-call-ins-p): in `b` itself, or in one of up to `k` unique predecessors reached through call-free blocks.
 */
export function xaAirLR1wLocalP(vn: unknown, b: unknown, j: unknown, fn: unknown, preds: unknown, k: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const ve = xaAirVValEntry(vn, xaAirFnValtbl(fn));
  const db = ((ve === null) ? -1n : nth(3n, ve));
  const di = ((ve === null) ? -1n : nth(4n, ve));
  const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
  const here = (numberp(db) && al_bool((db === b)));
  if ((!numberp(di))) {
    return null;
  } else if (al_truthy(xaAirLR1wCallsP(insts, (al_truthy(here) ? al_wrap((di + 1n)) : 0n), j))) {
    return null;
  } else if (al_truthy(here)) {
    return al_bool((di < j));
  } else if ((k <= 0n)) {
    return null;
  } else {
    const e = (preds.get(xaAirBlkName(al_vec_ref(blocks, b))) ?? null);
    return (
      (!(e === null))
        ? (
          (head(e) === 1n)
            ? (
              (tail(e) >= 0n)
                ? xaAirLR1wLocalP(vn, tail(e), al_len(xaAirBlkInsts(al_vec_ref(blocks, tail(e)))), fn, preds, al_wrap((k - 1n)))
                : null
            )
            : null
        )
        : null
    );
  }
}

/**
 * True when product factor `op` of the multiply at `insts[j]` of block `b` is a fixnum word alien-ir-verify proves
 * whatever the register allocation: a constant multiple of 8, or an i64 left shift by 3 or more or `l.and` / `l.mul`
 * by a multiple of 8 defined with no call before the multiply (xa-air-l-r1w-local-p; the proof then survives every
 * move, spill and reload).
 */
export function xaAirLR1wBuiltP(op: unknown, b: unknown, j: unknown, fn: unknown, preds: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("imm-i"))) {
    const n = xaAirVOpArg1(op);
    return (numberp(n) && (al_bool((!f64p(n))) && al_bool((al_mod(n, 8n) === 0n))));
  } else if (al_eq(xaAirVOpTag(op), sym("var"))) {
    const d = xaAirLR1wDef(xaAirVOpArg1(op), fn);
    return (
      (!(d === null))
        ? (
          al_truthy(xaAirH2lTag0DefP(d, xaAirVOpArg1(op)))
            ? xaAirLR1wLocalP(xaAirVOpArg1(op), b, j, fn, preds, 4n)
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/**
 * True when `insts[j]` (an `l.mul`) is followed by an `l.mulh` / `l.umulh` of the same operands, which the x86-64
 * backend fuses into a one-operand multiply that carries no fixnum proof.
 */
export function xaAirLR1wMulhNextP(insts: unknown, j: unknown): unknown {
  return (
    (al_wrap((j + 1n)) < al_len(insts))
      ? (() => {
        const nx = al_vec_ref(insts, al_wrap((j + 1n)));
        return (
          al_truthy(xaAirLR1wEq2(al_str(xaAirInstOp(nx)), "l.mulh", "l.umulh"))
            ? al_equal(xaAirInstArgs(nx), xaAirInstArgs(al_vec_ref(insts, j)))
            : null
        );
      })()
      : null
  );
}

/** True when string `s` equals `a` or `b`. */
export function xaAirLR1wEq2(s: unknown, a: unknown, b: unknown): unknown {
  return (al_equal(s, a) || al_equal(s, b));
}

/**
 * True when the `l.mul` / `l.mul.ovf` at `insts[j]` of block `b` has a register-allocation-proof fixnum factor
 * (xa-air-l-r1w-built-p) and no fused high multiply (xa-air-l-r1w-mulh-next-p): its product is a proven fixnum.
 */
export function xaAirLR1wMulOkP(insts: unknown, j: unknown, b: unknown, fn: unknown, preds: unknown): unknown {
  const a = xaAirInstArgs(al_vec_ref(insts, j));
  return (
    pairp(a)
      ? (
        pairp(tail(a))
          ? (
            (!(al_truthy(xaAirLR1wMulhNextP(insts, j))))
              ? al_or(
                xaAirLR1wBuiltP(nth(0n, a), b, j, fn, preds),
                () => xaAirLR1wBuiltP(nth(1n, a), b, j, fn, preds)
              )
              : null
          )
          : null
      )
      : null
  );
}

/** True when operand `op` is a var in the tainted set `tm`. */
export function xaAirLR1wTaintedOpP(op: unknown, tm: unknown): unknown {
  return (al_eq(xaAirVOpTag(op), sym("var")) && al_bool(tm.has(xaAirVOpArg1(op))));
}

/** True when some operand of `args` is tainted (xa-air-l-r1w-tainted-op-p). */
export function xaAirLR1wAnyTaintedP(args: unknown, tm: unknown): unknown {
  if ((args === null)) {
    return null;
  } else if (al_truthy(xaAirLR1wTaintedOpP(head(args), tm))) {
    return true;
  } else {
    return xaAirLR1wAnyTaintedP(tail(args), tm);
  }
}

/**
 * True when `ins` re-establishes a fixnum proof whatever its inputs: an `l.and` with an immediate multiple of 8 or a
 * left shift by an immediate 3 or more.
 */
export function xaAirLR1wClearsP(ins: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const a = xaAirInstArgs(ins);
  return (
    pairp(a)
      ? (
        pairp(tail(a))
          ? (() => {
            const c = nth(1n, a);
            return (
              al_eq(xaAirVOpTag(c), sym("imm-i"))
                ? (
                  numberp(xaAirVOpArg1(c))
                    ? (
                      (!f64p(xaAirVOpArg1(c)))
                        ? (
                          (al_equal(op, "l.and") && (al_mod(xaAirVOpArg1(c), 8n) === 0n))
                            ? true
                            : (
                              al_equal(op, "l.shl")
                                ? (al_truthy(xaAirLFixnumFits(xaAirVOpArg1(c))) ? al_bool(((xaAirVOpArg1(c) & 63n) >= 3n)) : null)
                                : null
                            )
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
  );
}

/**
 * True when the first destination of `ins` is tainted by it, given the tainted set `tm`: an unproven product
 * (xa-air-l-r1w-mul-ok-p) or an `i64` op other than a proof-restoring one (xa-air-l-r1w-clears-p) with a tainted
 * operand. A tainted value may be a raw word to alien-ir-verify.
 */
export function xaAirLR1wTaintsP(insts: unknown, j: unknown, b: unknown, fn: unknown, preds: unknown, tm: unknown): unknown {
  const ins = al_vec_ref(insts, j);
  const ds = xaAirInstDsts(ins);
  const op = al_str(xaAirInstOp(ins));
  return (
    pairp(ds)
      ? (
        al_equal(al_str(xaAirVDstType(head(ds))), "i64")
          ? (al_truthy(xaAirLR1wEq2(op, "l.mul", "l.mul.ovf")) ? al_bool((!(al_truthy(xaAirLR1wMulOkP(insts, j, b, fn, preds))))) : (al_truthy(xaAirLR1wClearsP(ins)) ? null : (al_truthy(stringEqAt(op, 0n, "l.")) ? xaAirLR1wAnyTaintedP(xaAirInstArgs(ins), tm) : null)))
          : null
      )
      : null
  );
}

/** Tainted set `tm` after the instructions `insts[j..n)` of block `b`. */
export function xaAirLR1wTaintInsts(insts: unknown, j: unknown, n: unknown, b: unknown, fn: unknown, preds: unknown, tm: unknown): unknown {
  if ((j >= n)) {
    return tm;
  } else {
    return xaAirLR1wTaintInsts(insts, al_wrap((j + 1n)), n, b, fn, preds, (
      al_truthy(xaAirLR1wTaintsP(insts, j, b, fn, preds, tm))
        ? mapPut(tm, xaAirVDstName(head(xaAirInstDsts(al_vec_ref(insts, j)))), true)
        : tm
    ));
  }
}

/** Tainted set `tm` after marking each `i64` block parameter of `params` whose incoming argument in `vals` is tainted. */
export function xaAirLR1wTaintParams(params: unknown, vals: unknown, tm: unknown): unknown {
  if (((params === null) || (vals === null))) {
    return tm;
  } else {
    return xaAirLR1wTaintParams(tail(params), tail(vals), (
      (al_equal(al_str(xaAirVParamType(head(params))), "i64") &&
        al_truthy(xaAirLR1wTaintedOpP(head(vals), tm)))
        ? mapPut(tm, xaAirVParamName(head(params)), true)
        : tm
    ));
  }
}

/** Tainted set `tm` after the edge arguments of terminator operands `args` (`blk-ref` and `sw-arm` targets). */
export function xaAirLR1wTaintEdges(args: unknown, fn: unknown, tm: unknown): unknown {
  if ((args === null)) {
    return tm;
  } else {
    const a = head(args);
    const br = (al_eq(xaAirVOpTag(a), sym("blk-ref")) ? a : (al_eq(xaAirVOpTag(a), sym("sw-arm")) ? nth(2n, a) : null));
    const bi = ((br === null) ? null : (xaAirFnBlkidx(fn).get(xaAirVOpArg1(br)) ?? null));
    return xaAirLR1wTaintEdges(tail(args), fn, (
      numberp(bi)
        ? xaAirLR1wTaintParams(xaAirBlkParams(al_vec_ref(xaAirFnBlocks(fn), bi)), nth(2n, br), tm)
        : tm
    ));
  }
}

/** One pass of the taint analysis over `blocks[b..nb)`. */
export function xaAirLR1wTaintBlks(blocks: unknown, b: unknown, nb: unknown, fn: unknown, preds: unknown, tm: unknown): unknown {
  if ((b >= nb)) {
    return tm;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const tm1 = xaAirLR1wTaintInsts(insts, 0n, al_len(insts), b, fn, preds, tm);
    const term = xaAirBlkTerm(blk);
    return xaAirLR1wTaintBlks(blocks, al_wrap((b + 1n)), nb, fn, preds, ((!(term === null)) ? xaAirLR1wTaintEdges(xaAirTermArgs(term), fn, tm1) : tm1));
  }
}

/** Fixpoint of xa-air-l-r1w-taint-blks from `tm` (the set only grows, so it ends within the number of values). */
export function xaAirLR1wTaintFix(blocks: unknown, nb: unknown, fn: unknown, preds: unknown, tm: unknown): unknown {
  const tm1 = xaAirLR1wTaintBlks(blocks, 0n, nb, fn, preds, tm);
  if ((al_len(tm1) === al_len(tm))) {
    return tm1;
  } else {
    return xaAirLR1wTaintFix(blocks, nb, fn, preds, tm1);
  }
}

/** `attrs` without its `tag0` entries. */
export function xaAirLR1wDropTag0(attrs: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return reverse(acc);
  } else if ((pairp(head(attrs)) && al_equal(al_str(head(head(attrs))), "tag0"))) {
    return xaAirLR1wDropTag0(tail(attrs), acc);
  } else {
    return xaAirLR1wDropTag0(tail(attrs), cons(head(attrs), acc));
  }
}

/** True when `ins` is an `l.fix.word` carrying `tag0` whose operand is tainted in `tm`. */
export function xaAirLR1wStripP(ins: unknown, tm: unknown): unknown {
  return (
    al_equal(al_str(xaAirInstOp(ins)), "l.fix.word")
      ? (
        al_truthy(xaAirVHasAttrP(xaAirInstAttrs(ins), "tag0"))
          ? (pairp(xaAirInstArgs(ins)) ? xaAirLR1wTaintedOpP(head(xaAirInstArgs(ins)), tm) : null)
          : null
      )
      : null
  );
}

/** Instructions of one block with the `tag0` of every tainted `l.fix.word` dropped, or nil when none is. */
export function xaAirLR1wInsts(insts: unknown, i: unknown, n: unknown, tm: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    if (al_truthy(chg)) {
      return xaAirListToVec(reverse(acc));
    } else {
      return null;
    }
  } else {
    const ins = al_vec_ref(insts, i);
    if (al_truthy(xaAirLR1wStripP(ins, tm))) {
      return xaAirLR1wInsts(insts, al_wrap((i + 1n)), n, tm, cons(
        xaAirMkInst(
          xaAirInstDsts(ins),
          xaAirInstOp(ins),
          xaAirInstArgs(ins),
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirLR1wDropTag0(xaAirInstAttrs(ins), null)
        ),
        acc
      ), true);
    } else {
      return xaAirLR1wInsts(insts, al_wrap((i + 1n)), n, tm, cons(ins, acc), chg);
    }
  }
}

/** Blocks `blocks[b..)` rewritten by xa-air-l-r1w-insts onto `acc`, with `chg` true once any block changed. */
export function xaAirLR1wBlks(blocks: unknown, b: unknown, nb: unknown, tm: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    if (al_truthy(chg)) {
      return xaAirListToVec(reverse(acc));
    } else {
      return null;
    }
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ni = xaAirLR1wInsts(insts, 0n, al_len(insts), tm, null, null);
    return xaAirLR1wBlks(blocks, al_wrap((b + 1n)), nb, tm, cons(
      (
        (ni === null)
          ? blk
          : xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            ni,
            xaAirBlkTerm(blk),
            xaAirBlkAttrs(blk)
          )
      ),
      acc
    ), (al_truthy(chg) ? chg : al_bool((!(ni === null)))));
  }
}

/** Scan `insts[i..n)` for R1W necessity bitmask: bit 1 `l.mul`/`l.mul.ovf` seed, bit 2 `l.fix.word` sink. */
// local
function xaAirLR1wNeedInsts(insts: unknown, i: bigint, n: bigint, mask: bigint): bigint {
  if (((i >= n) || (mask === 3n))) {
    return mask;
  } else {
    const ins = al_vec_ref(insts, i);
    const o0 = (vecp(ins) ? al_vec_ref(ins, 2n) : xaAirInstOp(ins));
    const op = (stringp(o0) ? o0 : al_str(o0));
    const m1 = ((al_equal(op, "l.mul") || al_equal(op, "l.mul.ovf")) ? (mask | 1n) : (al_equal(op, "l.fix.word") ? (mask | 2n) : mask));
    return xaAirLR1wNeedInsts(insts, al_wrap((i + 1n)), n, m1);
  }
}

/** True when `blocks[b..nb)` contains both an `l.mul`/`l.mul.ovf` taint source and an `l.fix.word` target. */
// local
function xaAirLR1wNeedsP(blocks: unknown, b: bigint, nb: bigint, mask: bigint): boolean {
  if ((mask === 3n)) {
    return true;
  } else if ((b >= nb)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirLR1wNeedsP(blocks, al_wrap((b + 1n)), nb, xaAirLR1wNeedInsts(insts, 0n, al_len(insts), mask));
  }
}

/**
 * GC-root rule R1 legalization of a function's final AIR-L, run by both backends before instruction selection.
 * Products whose fixnum proof alien-ir-verify might not see after register allocation (no constant or call-free
 * built factor, xa-air-l-r1w-mul-ok-p) taint every `i64` value computed from them up to a proof-restoring mask or
 * shift, through block parameters too; each `l.fix.word` of a tainted value loses `tag0`, so the backend masks it.
 */
export function xaAirLR1wFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blocks);
  if (((nb === 0n) || (!(al_truthy(xaAirLR1wNeedsP(blocks, 0n, nb, 0n)))))) {
    return fn;
  } else {
    const preds0: ReadonlyMap<unknown, unknown> = mapPut(new Map(), xaAirBlkName(al_vec_ref(blocks, 0n)), cons(1n, -1n)); // !unique
    const preds = xaAirLR1wPreds(blocks, 0n, nb, preds0);
    const tm = xaAirLR1wTaintFix(blocks, nb, fn, preds, new Map());
    const nbs = ((al_len(tm) === 0n) ? null : xaAirLR1wBlks(blocks, 0n, nb, tm, null, null));
    if ((nbs === null)) {
      return fn;
    } else {
      return xaAirMkFn(
        xaAirFnName(fn),
        xaAirFnParams(fn),
        xaAirFnRets(fn),
        xaAirFnEffects(fn),
        xaAirFnCaps(fn),
        nbs,
        xaAirFnValtbl(fn),
        xaAirFnValord(fn),
        xaAirFnBlkidx(fn),
        xaAirFnAttrs(fn)
      );
    }
  }
}

/** Zero-allocation static RO-data `"l_64".."l_127"` lookup via binary dispatch. */
// local
function xaAirH2lLNameHi(vid: bigint): string {
  if ((vid < 96n)) {
    if ((vid < 80n)) {
      if ((vid < 72n)) {
        switch (vid) {
          case 64n:
          {
            return "l_64";
          }
          case 65n:
          {
            return "l_65";
          }
          case 66n:
          {
            return "l_66";
          }
          case 67n:
          {
            return "l_67";
          }
          case 68n:
          {
            return "l_68";
          }
          case 69n:
          {
            return "l_69";
          }
          case 70n:
          {
            return "l_70";
          }
          default:
          {
            return "l_71";
          }
        }
      } else {
        switch (vid) {
          case 72n:
          {
            return "l_72";
          }
          case 73n:
          {
            return "l_73";
          }
          case 74n:
          {
            return "l_74";
          }
          case 75n:
          {
            return "l_75";
          }
          case 76n:
          {
            return "l_76";
          }
          case 77n:
          {
            return "l_77";
          }
          case 78n:
          {
            return "l_78";
          }
          default:
          {
            return "l_79";
          }
        }
      }
    } else if ((vid < 88n)) {
      switch (vid) {
        case 80n:
        {
          return "l_80";
        }
        case 81n:
        {
          return "l_81";
        }
        case 82n:
        {
          return "l_82";
        }
        case 83n:
        {
          return "l_83";
        }
        case 84n:
        {
          return "l_84";
        }
        case 85n:
        {
          return "l_85";
        }
        case 86n:
        {
          return "l_86";
        }
        default:
        {
          return "l_87";
        }
      }
    } else {
      switch (vid) {
        case 88n:
        {
          return "l_88";
        }
        case 89n:
        {
          return "l_89";
        }
        case 90n:
        {
          return "l_90";
        }
        case 91n:
        {
          return "l_91";
        }
        case 92n:
        {
          return "l_92";
        }
        case 93n:
        {
          return "l_93";
        }
        case 94n:
        {
          return "l_94";
        }
        default:
        {
          return "l_95";
        }
      }
    }
  } else if ((vid < 112n)) {
    if ((vid < 104n)) {
      switch (vid) {
        case 96n:
        {
          return "l_96";
        }
        case 97n:
        {
          return "l_97";
        }
        case 98n:
        {
          return "l_98";
        }
        case 99n:
        {
          return "l_99";
        }
        case 100n:
        {
          return "l_100";
        }
        case 101n:
        {
          return "l_101";
        }
        case 102n:
        {
          return "l_102";
        }
        default:
        {
          return "l_103";
        }
      }
    } else {
      switch (vid) {
        case 104n:
        {
          return "l_104";
        }
        case 105n:
        {
          return "l_105";
        }
        case 106n:
        {
          return "l_106";
        }
        case 107n:
        {
          return "l_107";
        }
        case 108n:
        {
          return "l_108";
        }
        case 109n:
        {
          return "l_109";
        }
        case 110n:
        {
          return "l_110";
        }
        default:
        {
          return "l_111";
        }
      }
    }
  } else if ((vid < 120n)) {
    switch (vid) {
      case 112n:
      {
        return "l_112";
      }
      case 113n:
      {
        return "l_113";
      }
      case 114n:
      {
        return "l_114";
      }
      case 115n:
      {
        return "l_115";
      }
      case 116n:
      {
        return "l_116";
      }
      case 117n:
      {
        return "l_117";
      }
      case 118n:
      {
        return "l_118";
      }
      default:
      {
        return "l_119";
      }
    }
  } else {
    switch (vid) {
      case 120n:
      {
        return "l_120";
      }
      case 121n:
      {
        return "l_121";
      }
      case 122n:
      {
        return "l_122";
      }
      case 123n:
      {
        return "l_123";
      }
      case 124n:
      {
        return "l_124";
      }
      case 125n:
      {
        return "l_125";
      }
      case 126n:
      {
        return "l_126";
      }
      default:
      {
        return "l_127";
      }
    }
  }
}

/** Zero-allocation static RO-data `"l_0".."l_127"` lookup via binary dispatch, else `cat` + `number-to-string`. */
// local
function xaAirH2lLName(vid: bigint): string {
  if (((vid < 0n) || (vid >= 128n))) {
    return ("l_" + numberToString(vid));
  } else if ((vid >= 64n)) {
    return xaAirH2lLNameHi(vid);
  } else if ((vid < 32n)) {
    if ((vid < 16n)) {
      if ((vid < 8n)) {
        switch (vid) {
          case 0n:
          {
            return "l_0";
          }
          case 1n:
          {
            return "l_1";
          }
          case 2n:
          {
            return "l_2";
          }
          case 3n:
          {
            return "l_3";
          }
          case 4n:
          {
            return "l_4";
          }
          case 5n:
          {
            return "l_5";
          }
          case 6n:
          {
            return "l_6";
          }
          default:
          {
            return "l_7";
          }
        }
      } else {
        switch (vid) {
          case 8n:
          {
            return "l_8";
          }
          case 9n:
          {
            return "l_9";
          }
          case 10n:
          {
            return "l_10";
          }
          case 11n:
          {
            return "l_11";
          }
          case 12n:
          {
            return "l_12";
          }
          case 13n:
          {
            return "l_13";
          }
          case 14n:
          {
            return "l_14";
          }
          default:
          {
            return "l_15";
          }
        }
      }
    } else if ((vid < 24n)) {
      switch (vid) {
        case 16n:
        {
          return "l_16";
        }
        case 17n:
        {
          return "l_17";
        }
        case 18n:
        {
          return "l_18";
        }
        case 19n:
        {
          return "l_19";
        }
        case 20n:
        {
          return "l_20";
        }
        case 21n:
        {
          return "l_21";
        }
        case 22n:
        {
          return "l_22";
        }
        default:
        {
          return "l_23";
        }
      }
    } else {
      switch (vid) {
        case 24n:
        {
          return "l_24";
        }
        case 25n:
        {
          return "l_25";
        }
        case 26n:
        {
          return "l_26";
        }
        case 27n:
        {
          return "l_27";
        }
        case 28n:
        {
          return "l_28";
        }
        case 29n:
        {
          return "l_29";
        }
        case 30n:
        {
          return "l_30";
        }
        default:
        {
          return "l_31";
        }
      }
    }
  } else if ((vid < 48n)) {
    if ((vid < 40n)) {
      switch (vid) {
        case 32n:
        {
          return "l_32";
        }
        case 33n:
        {
          return "l_33";
        }
        case 34n:
        {
          return "l_34";
        }
        case 35n:
        {
          return "l_35";
        }
        case 36n:
        {
          return "l_36";
        }
        case 37n:
        {
          return "l_37";
        }
        case 38n:
        {
          return "l_38";
        }
        default:
        {
          return "l_39";
        }
      }
    } else {
      switch (vid) {
        case 40n:
        {
          return "l_40";
        }
        case 41n:
        {
          return "l_41";
        }
        case 42n:
        {
          return "l_42";
        }
        case 43n:
        {
          return "l_43";
        }
        case 44n:
        {
          return "l_44";
        }
        case 45n:
        {
          return "l_45";
        }
        case 46n:
        {
          return "l_46";
        }
        default:
        {
          return "l_47";
        }
      }
    }
  } else if ((vid < 56n)) {
    switch (vid) {
      case 48n:
      {
        return "l_48";
      }
      case 49n:
      {
        return "l_49";
      }
      case 50n:
      {
        return "l_50";
      }
      case 51n:
      {
        return "l_51";
      }
      case 52n:
      {
        return "l_52";
      }
      case 53n:
      {
        return "l_53";
      }
      case 54n:
      {
        return "l_54";
      }
      default:
      {
        return "l_55";
      }
    }
  } else {
    switch (vid) {
      case 56n:
      {
        return "l_56";
      }
      case 57n:
      {
        return "l_57";
      }
      case 58n:
      {
        return "l_58";
      }
      case 59n:
      {
        return "l_59";
      }
      case 60n:
      {
        return "l_60";
      }
      case 61n:
      {
        return "l_61";
      }
      case 62n:
      {
        return "l_62";
      }
      default:
      {
        return "l_63";
      }
    }
  }
}

/** Scan forward from `vid` until `"l_<vid>"` is absent from `used`, returning `(name . next-vid)`. */
// local
function xaAirH2lFreshLLoop(vid: bigint, used: unknown): unknown {
  const cand = xaAirH2lLName(vid);
  if ((al_bool(used.has(cand)) === null)) {
    return cons(cand, al_wrap((vid + 1n)));
  } else {
    return xaAirH2lFreshLLoop(al_wrap((vid + 1n)), used);
  }
}

/** Allocate a fresh `l_*` SSA variable name avoiding all pre-existing value names in the function. */
export function xaAirH2lFreshVal(st: unknown): unknown {
  const vid = xaAirH2lStVid(st);
  const uv = xaAirH2lStUvals(st);
  if ((uv === null)) {
    return cons(xaAirH2lLName(vid), xaAirH2lStSetVid(st, al_wrap((vid + 1n))));
  } else {
    const r = xaAirH2lFreshLLoop(vid, uv);
    return cons(head(r), xaAirH2lStSetVid(st, tail(r)));
  }
}

/** Allocate a fresh `lb_*` basic-block label avoiding all pre-existing block labels in the function. */
export function xaAirH2lFreshBlk(st: unknown): unknown {
  const r = xaAirLFreshValLoop("lb_", xaAirH2lStBid(st), xaAirH2lStUblks(st));
  return cons(head(r), xaAirH2lStSetBid(st, tail(r)));
}

/** Look up an existing shared trap block entry by trap kind in the function's trap alist. */
export function xaAirH2lTrapFind(kind: unknown, lst: unknown): unknown {
  if ((lst === null)) {
    return null;
  } else if (al_equal(head(head(lst)), kind)) {
    return head(lst);
  } else {
    return xaAirH2lTrapFind(kind, tail(lst));
  }
}

/** Shared per-function trap blocks, one per trap kind (an alist of (kind bid . src)); 'no-share inside regions. */
export function xaAirH2lEnsureTypeTrapBlk(kind: unknown, src: unknown, st: unknown): unknown {
  const cur = xaAirH2lStTraptype(st);
  const ent = (pairp(cur) ? xaAirH2lTrapFind(kind, cur) : null);
  if (pairp(ent)) {
    return cons(head(tail(ent)), st);
  } else if (al_eq(cur, sym("no-share"))) {
    return xaAirH2lFreshBlk(st);
  } else {
    const brt = xaAirH2lFreshBlk(st);
    const tblk = head(brt);
    return cons(tblk, xaAirH2lStSetTraptype(tail(brt), cons(cons(kind, cons(tblk, src)), cur)));
  }
}

/** Emit a local cold trap block immediately when trap-block sharing is disabled (`'no-share`); no-op when shared. */
export function xaAirH2lFinishLocalTrapBlk(kind: unknown, tblk: unknown, src: unknown, st: unknown): unknown {
  if (al_eq(xaAirH2lStTraptype(st), sym("no-share"))) {
    return xaAirH2lEmitTrapBlk(tblk, kind, src, st);
  } else {
    return st;
  }
}

/**
 * Trap block carrying the offending value (kind "i64": typed-i64 guard failure needs the value's type for the message).
 * Always emitted locally (the value is only in scope here), right after the branch that targets it.
 */
export function xaAirH2lEmitTrapBlkVal(bname: unknown, trapKind: unknown, vop: unknown, src: unknown, st: unknown): unknown {
  const __th_1 = st;
  const __th_2 = xaAirH2lOpenBlk(bname, null, ["cold"], __th_1);
  return xaAirH2lCloseBlk(xaAirMkTerm("trap", [[sym("imm-sym"), trapKind], vop], src, null), __th_2);
}

/** Open an AIR-L basic block with empty instructions, explicit parameters, and attributes. */
export function xaAirH2lOpenBlk(bname: unknown, bparams: unknown, battrs: unknown, st: unknown): unknown {
  return xaAirH2lStSetBlk(st, bname, bparams, null, battrs);
}

/** Append a pre-constructed AIR-L instruction to the currently open block. */
export function xaAirH2lEmitInst(ins: unknown, st: unknown): unknown {
  return xaAirH2lStPushInst(st, ins);
}

/** Specialize 1-arg `tailcall.rt rt_b_print` / `rt_b_print_err` on a proven `"string"` argument to `rt_b_print*_str`. */
// local
function xaAirH2lSpecPrintTerm(term: unknown, kmap: unknown): unknown {
  if (((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "tailcall.rt"))) {
    const args = xaAirTermArgs(term);
    if ((pairp(args) &&
      (xaListLen(args) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-sym")) &&
      al_truthy((() => {
        const cn = al_str(xaAirVOpArg1(nth(0n, args)));
        return (al_equal(cn, "rt_b_print") || al_equal(cn, "rt_b_print_err"));
      })()) &&
      al_truthy(xaAirH2lOpIsKindP(nth(1n, args), kmap, "string")))) {
      const cn = (
        al_equal(al_str(xaAirVOpArg1(nth(0n, args))), "rt_b_print")
          ? "rt_b_print_str"
          : "rt_b_print_err_str"
      );
      return xaAirMkTerm(
        "tailcall.rt",
        [[sym("imm-sym"), cn], nth(1n, args)],
        xaAirTermSrc(term),
        xaAirTermAttrs(term)
      );
    } else {
      return term;
    }
  } else {
    return term;
  }
}

/**
 * Record a raw block in lowering order, unpacking the shared header only once; for cold B3 error-sink blocks
 * carrying unboxed `f64` values in `f64map`, materializes `rt_f64_box` immediately before each audited sink use.
 */
export function xaAirH2lCloseBlk(term: unknown, st: unknown): unknown {
  const term_2 = xaAirH2lSpecPrintTerm(term, xaAirH2lStKmap(st));
  const hdr = al_vec_ref(st, 4n);
  const insts0 = reverse(xaAirH2lStInsts(st));
  const battrs = ((hdr === null) ? null : al_vec_ref(hdr, 2n));
  const f64m = xaAirH2lStF64map(st);
  const b3P = (
    (!(f64m === null))
      ? (
        (al_len(f64m) > 0n)
          ? (al_truthy(xaAirVHasAttrP(battrs, "cold")) ? xaAirH2lB3SinkTermP(term_2) : null)
          : null
      )
      : null
  );
  const rw = (al_truthy(b3P) ? xaAirH2lB3BoxAtSinkL(insts0, term_2, f64m, st) : [insts0, term_2, st]);
  const fblk = (
    (hdr === null)
      ? [null, null, nth(0n, rw), nth(1n, rw), null]
      : [al_vec_ref(hdr, 0n), al_vec_ref(hdr, 1n), nth(0n, rw), nth(1n, rw), battrs]
  );
  return xaAirH2lStAddFblk(nth(2n, rw), fblk);
}

/** Emit an AIR-L instruction carrying the current source location and empty fact list. */
export function xaAirH2lEmit(dsts: unknown, op: unknown, args: unknown, attrs: unknown, st: unknown): unknown {
  return xaAirH2lEmitInst(xaAirMkInst(dsts, op, args, null, xaAirH2lStSrc(st), attrs), st);
}

/** Emit an AIR-L instruction preserving explicit type/aliasing facts and attributes. */
export function xaAirH2lEmitFacts(dsts: unknown, op: unknown, args: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  return xaAirH2lEmitInst(xaAirMkInst(dsts, op, args, facts, xaAirH2lStSrc(st), attrs), st);
}

/**
 * Emit a single-destination AIR-L instruction writing into an already-named SSA variable (noting a fixnum built by
 * construction, xa-air-h2l-note-fxw).
 */
export function xaAirH2lEmitDst(dname: unknown, ty: unknown, op: unknown, args: unknown, attrs: unknown, st: unknown): unknown {
  return xaAirH2lEmit([[dname, ty]], op, args, attrs, xaAirH2lNoteFxw(dname, op, args, st));
}

/** Emit a single-destination AIR-L instruction into a fresh `l_*` SSA variable with no attributes. */
export function xaAirH2lEmitFresh(ty: unknown, op: unknown, args: unknown, st: unknown): unknown {
  const vid = xaAirH2lStVid(st);
  const uv = xaAirH2lStUvals(st);
  if ((uv === null)) {
    const vn = xaAirH2lLName(vid);
    const ins = xaAirMkInst([[vn, ty]], op, args, null, xaAirH2lStSrc(st), null);
    return cons(vn, xaAirH2lStSetVidInst(st, al_wrap((vid + 1n)), ins));
  } else {
    const vr = xaAirH2lFreshLLoop(vid, uv);
    const vn = head(vr);
    const ins = xaAirMkInst([[vn, ty]], op, args, null, xaAirH2lStSrc(st), null);
    return cons(vn, xaAirH2lStSetVidInst(st, tail(vr), ins));
  }
}

/** Emit a single-destination AIR-L instruction into a fresh `l_*` SSA variable with explicit attributes. */
export function xaAirH2lEmitFreshAttrs(ty: unknown, op: unknown, args: unknown, attrs: unknown, st: unknown): unknown {
  const vid = xaAirH2lStVid(st);
  const uv = xaAirH2lStUvals(st);
  if ((uv === null)) {
    const vn = xaAirH2lLName(vid);
    const ins = xaAirMkInst([[vn, ty]], op, args, null, xaAirH2lStSrc(st), attrs);
    return cons(vn, xaAirH2lStSetVidInst(st, al_wrap((vid + 1n)), ins));
  } else {
    const vr = xaAirH2lFreshLLoop(vid, uv);
    const vn = head(vr);
    const ins = xaAirMkInst([[vn, ty]], op, args, null, xaAirH2lStSrc(st), attrs);
    return cons(vn, xaAirH2lStSetVidInst(st, tail(vr), ins));
  }
}

/** Construct an unconditional AIR-L `jump` terminator forwarding SSA variable arguments. */
export function xaAirH2lJumpTerm(target: unknown, argVars: unknown, src: unknown): unknown {
  return xaAirMkTerm("jump", [[sym("blk-ref"), target, xaAirLMapVars(argVars, null)]], src, null);
}

/** Construct a conditional AIR-L `br` terminator forwarding branch arguments to both target blocks. */
export function xaAirH2lBrTerm(condV: unknown, tBlk: unknown, tArgs: unknown, fBlk: unknown, fArgs: unknown, src: unknown): unknown {
  return xaAirMkTerm(
    "br",
    [
      [sym("var"), condV],
      [sym("blk-ref"), tBlk, xaAirLMapVars(tArgs, null)],
      [sym("blk-ref"), fBlk, xaAirLMapVars(fArgs, null)]
    ],
    src,
    null
  );
}

/** Emit a standalone cold basic block terminating immediately with `(trap <kind>)`. */
export function xaAirH2lEmitTrapBlk(bname: unknown, trapKind: unknown, src: unknown, st: unknown): unknown {
  const __th_1 = st;
  const __th_2 = xaAirH2lOpenBlk(bname, null, ["cold"], __th_1);
  return xaAirH2lCloseBlk(xaAirMkTerm("trap", [[sym("imm-sym"), trapKind]], src, null), __th_2);
}

/** True when every element in `[i, n)` of static vector datum `v` is an inline 61-bit fixnum (never BigInt/f64/heap). */
export function xaAirH2lAllFixVecP(v: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const e = al_vec_ref(v, i);
    if ((numberp(e) &&
      (f64p(e) === null) &&
      (e >= -1152921504606846976n) &&
      (e <= 1152921504606846975n))) {
      return xaAirH2lAllFixVecP(v, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/**
 * Fact / kind helpers for H->L
 * Map each module data label to its runtime kind string (`string`, `f64`, `vec`, `pair`, `bigint`); a string
 * payload of at most 32 bytes is also kept under "$s:<label>" for `xa-air-h2l-short-str-const`, an `f64`
 * payload under "$f:<label>" for `xa-air-h2l-f64-const-raw`, and a plain subtag-104 `vec` literal's exact
 * length under "$vl:<label>" (plus "$vf:<label>" = t when every element is a fixnum).
 */
export function xaAirH2lBuildDataKinds(data: unknown, acc: unknown): unknown {
  if ((data === null)) {
    return acc;
  } else {
    const d = head(data);
    return xaAirH2lBuildDataKinds(tail(data), (
      (pairp(d) && pairp(tail(d)) && stringp(nth(0n, d)))
        ? (() => {
          const k = al_str(nth(1n, d));
          const plP = pairp(tail(tail(d)));
          const acc1 = xaSbPut(nth(0n, d), k, acc);
          if ((al_equal(k, "string") && al_truthy(plP) && stringp(nth(2n, d)) && (al_len(nth(2n, d)) <= 32n))) {
            return xaSbPut(("$s:" + nth(0n, d)), nth(2n, d), acc1);
          } else if ((al_equal(k, "f64") && al_truthy(plP) && f64p(nth(2n, d)))) {
            return xaSbPut(("$f:" + nth(0n, d)), nth(2n, d), acc1);
          } else if ((al_equal(k, "vec") && al_truthy(plP) && vecp(nth(2n, d)))) {
            const v = nth(2n, d);
            const vn = al_len(v);
            const acc2 = xaSbPut(("$vl:" + nth(0n, d)), vn, acc1);
            if (al_truthy(xaAirH2lAllFixVecP(v, 0n, vn))) {
              return xaSbPut(("$vf:" + nth(0n, d)), true, acc2);
            } else {
              return acc2;
            }
          } else if ((al_equal(k, "bigint") && al_truthy(plP) && numberp(nth(2n, d)) && (f64p(nth(2n, d)) === null))) {
            const nv = nth(2n, d);
            const u64 = al_mod(nv, 18446744073709551616n);
            const i64v = ((u64 >= 9223372036854775808n) ? (u64 - 18446744073709551616n) : u64);
            const acc2 = xaSbPut(("$i:" + nth(0n, d)), i64v, acc1);
            if (((nv >= 0n) && (nv < 18446744073709551616n))) {
              return xaSbPut(("$u:" + nth(0n, d)), true, acc2);
            } else {
              return acc2;
            }
          } else {
            return acc1;
          }
        })()
        : acc
    ));
  }
}

/**
 * Extract the first recognized runtime kind name from an AIR fact list (`"pair"`, `("kind" "pair")`, or the
 * fixnum fact `"fix"`, which maps to kind "fix").
 */
export function xaAirH2lExtractFactKind(facts: unknown): unknown {
  if ((facts === null)) {
    return null;
  } else {
    const f = head(facts);
    if (stringp(f)) {
      if ((al_equal(f, "fix") || (!(xaAirKindInfo(f) === null)))) {
        return f;
      } else {
        return xaAirH2lExtractFactKind(tail(facts));
      }
    } else if ((pairp(f) && al_equal(al_str(head(f)), "kind") && pairp(tail(f)))) {
      return al_str(nth(1n, f));
    } else {
      return xaAirH2lExtractFactKind(tail(facts));
    }
  }
}

/** Check whether a variable operand is recorded as having `target-kind` in the function's kind map. */
export function xaAirH2lOpIsKindP(origOp: unknown, kindMap: unknown, targetKind: unknown): unknown {
  return (
    al_eq(xaAirVOpTag(origOp), sym("var")) &&
    al_equal(xaSbGetVal(xaAirVOpArg1(origOp), kindMap), targetKind)
  );
}

/** Normalize short kind aliases (`str`/`sym`/`clo`/`struct`) before kind-disjointness checks. */
export function xaAirH2lNormKind(k: unknown): unknown {
  if (al_equal(k, "str")) {
    return "string";
  } else if (al_equal(k, "sym")) {
    return "symbol";
  } else if (al_equal(k, "clo")) {
    return "closure";
  } else if (al_equal(k, "struct")) {
    return "vec";
  } else {
    return k;
  }
}

/** Return the known static kind string of a variable operand from `kind-map` or the verifier fact chain, else nil. */
export function xaAirH2lOpKnownKind(op: unknown, kindMap: unknown, valtbl: unknown, blocks: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(op), sym("var"))))) {
    return null;
  } else {
    const vn = xaAirVOpArg1(op);
    const km = xaSbGetVal(vn, kindMap);
    if (stringp(km)) {
      return km;
    } else if (((valtbl === null) || (blocks === null))) {
      return null;
    } else {
      const kf = xaAirVChainGetFactLoop(vn, "kind", valtbl, blocks, new Map(), 0n);
      if ((kf === null)) {
        return null;
      } else {
        return al_str(tail(kf));
      }
    }
  }
}

/** Test whether a value statically known to have kind `known` (or nil if unknown) can possibly match `target`. */
export function xaAirH2lKindMayBeP(known: unknown, target: unknown): unknown {
  if ((known === null)) {
    return true;
  } else {
    const kk = xaAirH2lNormKind(known);
    const tk = xaAirH2lNormKind(target);
    if (al_equal(kk, tk)) {
      return true;
    } else if (al_equal(tk, "vec")) {
      return (al_equal(kk, "raw-f64-struct") || al_equal(kk, "raw-i64-struct"));
    } else if ((al_equal(tk, "raw-f64-struct") || al_equal(tk, "raw-i64-struct"))) {
      return al_equal(kk, "vec");
    } else if (al_equal(tk, "pair")) {
      return al_equal(kk, "list");
    } else if (al_equal(tk, "nil")) {
      return al_equal(kk, "list");
    } else if (al_equal(tk, "list")) {
      return (al_equal(kk, "pair") || al_equal(kk, "nil"));
    } else if (al_equal(tk, "number")) {
      return (
        al_equal(kk, "fix") ||
        (al_equal(kk, "bigint") || (al_equal(kk, "int") || al_equal(kk, "f64")))
      );
    } else if ((al_equal(tk, "fix") || al_equal(tk, "bigint"))) {
      return (al_equal(kk, "number") || al_equal(kk, "int"));
    } else if (al_equal(tk, "f64")) {
      return al_equal(kk, "number");
    } else if (al_equal(tk, "int")) {
      return (al_equal(kk, "fix") || (al_equal(kk, "bigint") || al_equal(kk, "number")));
    } else {
      return null;
    }
  }
}

/** Test whether `op` can possibly have runtime kind `target`, avoiding dead tagged loads on conflicting `(kind ...)` facts. */
export function xaAirH2lOpMayBeKindP(op: unknown, kindMap: unknown, valtbl: unknown, blocks: unknown, target: unknown): unknown {
  return xaAirH2lKindMayBeP(xaAirH2lOpKnownKind(op, kindMap, valtbl, blocks), target);
}

/**
 * True for `at` on a receiver proven to be an i32/u8 vector or a string: every element or byte code it returns is a
 * fixnum (any other outcome traps), so arithmetic and index uses of the result need no tag test.
 */
export function xaAirH2lAtFixP(rtn: unknown, args: unknown, kindMap: unknown): unknown {
  return (
    al_equal(rtn, "rt_b_at")
      ? (
        (xaListLen(args) === 3n)
          ? (
            al_eq(xaAirVOpTag(nth(1n, args)), sym("var"))
              ? (() => {
                const k = xaSbGetVal(xaAirVOpArg1(nth(1n, args)), kindMap);
                return (
                  al_equal(k, "i32-vec") ||
                  (al_equal(k, "u8-vec") || (al_equal(k, "string") || al_equal(k, "str")))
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
 * Infer the static runtime kind produced by an AIR-H instruction from its facts, opcode, constant
 * payload, or runtime callee.
 */
export function xaAirH2lInstKind(op: unknown, args: unknown, facts: unknown, kindMap: unknown, dataMap: unknown): unknown {
  const fk = xaAirH2lExtractFactKind(facts);
  if ((!(fk === null))) {
    return fk;
  } else if (al_equal(op, "h.const")) {
    if ((args === null)) {
      return null;
    } else {
      const tg = xaAirVOpTag(head(args));
      if (al_eq(tg, sym("imm-i"))) {
        return "fix";
      } else if (al_eq(tg, sym("imm-nil"))) {
        return "nil";
      } else if (al_eq(tg, sym("imm-sym"))) {
        return "symbol";
      } else if (al_eq(tg, sym("imm-str"))) {
        return "string";
      } else if (al_eq(tg, sym("imm-data"))) {
        return xaSbGetVal(al_str(xaAirVOpArg1(head(args))), dataMap);
      } else {
        return null;
      }
    }
  } else if (al_equal(op, "l.fix.word")) {
    return "fix";
  } else if (al_truthy(stringEqAt(op, 0n, "l."))) {
    return null;
  } else if (al_equal(op, "h.refine")) {
    const f1 = (pairp(tail(args)) ? xaAirVOpArg1(nth(1n, args)) : null);
    const rk = ((f1 === null) ? null : xaAirH2lExtractFactKind([f1]));
    if ((!(rk === null))) {
      return rk;
    } else if ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("var")))) {
      return xaSbGetVal(xaAirVOpArg1(head(args)), kindMap);
    } else {
      return null;
    }
  } else if (al_equal(op, "h.check")) {
    if (pairp(args)) {
      return al_str(xaAirVOpArg1(head(args)));
    } else {
      return null;
    }
  } else if (al_equal(op, "h.cons")) {
    return "pair";
  } else if (al_equal(op, "h.vec.new")) {
    return "vec";
  } else if (al_equal(op, "h.f64.box")) {
    return "f64";
  } else if ((al_equal(op, "h.map.put") || al_equal(op, "h.map.put.reuse"))) {
    return "map";
  } else if (((al_truthy(stringEqAt(op, 0n, "h.fx.")) &&
      ((!(xaAirH2lFxBinLOp(op) === null)) ||
        al_equal(op, "h.fx.mul") ||
        al_equal(op, "h.fx.shl") ||
        al_equal(op, "h.fx.shr") ||
        al_equal(op, "h.fx.div") ||
        al_equal(op, "h.fx.mod"))) ||
    al_equal(op, "h.vec.len") ||
    al_equal(op, "h.str.len") ||
    al_equal(op, "h.str.byte"))) {
    return "fix";
  } else if (al_equal(op, "call.rt")) {
    const rtn = (
      (pairp(args) && al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(nth(0n, args)))
        : null
    );
    if ((al_equal(rtn, "rt_b_f64_add") ||
      al_equal(rtn, "rt_b_f64_sub") ||
      al_equal(rtn, "rt_b_f64_mul") ||
      al_equal(rtn, "rt_b_f64_div") ||
      al_equal(rtn, "rt_b_f64_fma") ||
      al_equal(rtn, "rt_b_f32_fma") ||
      al_equal(rtn, "rt_b_f64_sqrt") ||
      al_equal(rtn, "rt_b_f64_floor") ||
      al_equal(rtn, "rt_b_f64_ceil") ||
      al_equal(rtn, "rt_b_f64_trunc") ||
      al_equal(rtn, "rt_b_f64") ||
      al_equal(rtn, "rt_b_f64_i64"))) {
      return "f64";
    } else if ((al_equal(rtn, "rt_b_make_map") ||
      al_equal(rtn, "rt_b_map_put") ||
      al_equal(rtn, "rt_fbip_map_put") ||
      al_equal(rtn, "rt_b_map_from_pairs") ||
      al_equal(rtn, "rt_b_map_merge") ||
      al_equal(rtn, "rt_b_map_del"))) {
      return "map";
    } else if ((al_equal(rtn, "rt_b_sym") ||
      al_equal(rtn, "rt_b_string_to_symbol") ||
      al_equal(rtn, "rt_str_range_to_sym"))) {
      return "symbol";
    } else if ((al_equal(rtn, "rt_b_f64_to_str") ||
      al_equal(rtn, "rt_b_str") ||
      al_equal(rtn, "rt_str_append2") ||
      al_equal(rtn, "rt_b_string_append") ||
      al_equal(rtn, "rt_b_number_to_string") ||
      al_equal(rtn, "rt_b_symbol_to_string") ||
      al_equal(rtn, "rt_b_mmap_file") ||
      al_equal(rtn, "rt_b_read_file") ||
      al_equal(rtn, "rt_b_bytes_concat") ||
      al_equal(rtn, "rt_b_strbuf_to_str") ||
      al_equal(rtn, "rt_b_print_str") ||
      al_equal(rtn, "rt_b_print_err_str"))) {
      return "string";
    } else if ((al_equal(rtn, "rt_b_vec") || al_equal(rtn, "rt_b_vec_set") || al_equal(rtn, "rt_fbip_vec_set"))) {
      return "vec";
    } else if ((al_equal(rtn, "rt_b_f64_vec_ref") ||
      al_equal(rtn, "rt_b_f32_vec_ref") ||
      al_equal(rtn, "rt_ext_bytes_f32_dot_at") ||
      al_equal(rtn, "rt_ext_bytes_f32_l2_at") ||
      al_equal(rtn, "rt_ffi_read_f64") ||
      al_equal(rtn, "rt_ffi_read_f32") ||
      al_equal(rtn, "rt_ffi_f64_dot_ptr") ||
      (al_equal(rtn, "rt_b_at") &&
        (xaListLen(args) === 3n) &&
        (al_truthy(xaAirH2lOpIsKindP(nth(1n, args), kindMap, "f64-vec")) ||
          al_truthy(xaAirH2lOpIsKindP(nth(1n, args), kindMap, "f32-vec")))))) {
      return "f64";
    } else if ((al_equal(rtn, "rt_b_i64_vec_make") ||
      al_equal(rtn, "rt_b_i64_vec_from_list") ||
      al_equal(rtn, "rt_b_i64_vec_set") ||
      al_equal(rtn, "rt_fbip_i64_vec_set") ||
      al_truthy(xaWordNttRtP(rtn)) ||
      al_equal(rtn, "rt_b_fd_mmap_read_i64_vec") ||
      al_equal(rtn, "rt_b_bytes_to_i64_vec") ||
      al_equal(rtn, "rt_b_i32_vec_hist"))) {
      return "i64-vec";
    } else if ((al_equal(rtn, "rt_b_f64_vec_from_list") ||
      al_equal(rtn, "rt_b_f64_vec_set") ||
      al_equal(rtn, "rt_fbip_f64_vec_set") ||
      al_equal(rtn, "rt_b_fd_mmap_read_f64_vec") ||
      al_equal(rtn, "rt_b_bytes_to_f64_vec") ||
      al_equal(rtn, "rt_b_f64_vec_scatter_add") ||
      al_equal(rtn, "rt_b_f64_vec_mul_add1"))) {
      return "f64-vec";
    } else if ((al_equal(rtn, "rt_b_i32_vec_make") ||
      al_equal(rtn, "rt_b_i32_vec_from_list") ||
      al_equal(rtn, "rt_b_i32_vec_set") ||
      al_equal(rtn, "rt_fbip_i32_vec_set") ||
      al_equal(rtn, "rt_b_fd_mmap_read_i32_vec") ||
      al_equal(rtn, "rt_b_bytes_to_i32_vec") ||
      al_equal(rtn, "rt_b_i32_vec_filter_range") ||
      al_equal(rtn, "rt_b_f64_vec_filter_sel") ||
      al_equal(rtn, "rt_b_i32_vec_pack_cond") ||
      al_equal(rtn, "rt_b_i32_vec_filter_sel"))) {
      return "i32-vec";
    } else if ((al_equal(rtn, "rt_b_f32_vec_make") ||
      al_equal(rtn, "rt_b_f32_vec_from_list") ||
      al_equal(rtn, "rt_b_f32_vec_set") ||
      al_equal(rtn, "rt_fbip_f32_vec_set") ||
      al_equal(rtn, "rt_b_fd_mmap_read_f32_vec") ||
      al_equal(rtn, "rt_b_bytes_to_f32_vec"))) {
      return "f32-vec";
    } else if ((al_equal(rtn, "rt_b_u8_vec_make") ||
      al_equal(rtn, "rt_b_u8_vec_from_list") ||
      al_equal(rtn, "rt_b_u8_vec_set") ||
      al_equal(rtn, "rt_fbip_u8_vec_set") ||
      al_equal(rtn, "rt_b_fd_mmap_read_u8") ||
      al_equal(rtn, "rt_b_i32_vec_mask_range") ||
      al_equal(rtn, "rt_b_f64_vec_mask_filter"))) {
      return "u8-vec";
    } else if ((al_equal(rtn, "rt_ext_bytes_from_str") ||
      al_equal(rtn, "rt_ext_bytes_slice") ||
      al_equal(rtn, "rt_ffi_ext_bytes_wrap"))) {
      return "ext-bytes";
    } else if ((al_equal(rtn, "rt_mut_bytes_set_u8") ||
      al_equal(rtn, "rt_mut_bytes_set_u16") ||
      al_equal(rtn, "rt_mut_bytes_set_u32") ||
      al_equal(rtn, "rt_mut_bytes_set_i64") ||
      al_equal(rtn, "rt_mut_bytes_fill") ||
      al_equal(rtn, "rt_mut_bytes_copy_from") ||
      al_equal(rtn, "rt_mut_bytes_swizzle4") ||
      al_equal(rtn, "rt_mut_bytes_color_conv") ||
      al_equal(rtn, "rt_mut_bytes_png_unfilter") ||
      al_equal(rtn, "rt_mut_bytes_yuv420_to_rgba"))) {
      return "mut-bytes";
    } else if (al_equal(rtn, "rt_ext_bytes_to_str")) {
      return "string";
    } else if ((al_equal(rtn, "rt_ext_bytes_len") ||
      al_equal(rtn, "rt_ext_bytes_u8_at") ||
      al_equal(rtn, "rt_ext_bytes_u16_at") ||
      al_equal(rtn, "rt_ext_bytes_u32_at") ||
      al_equal(rtn, "rt_ext_bytes_crc32c") ||
      al_equal(rtn, "rt_ext_bytes_cmp_str_range") ||
      al_equal(rtn, "rt_mut_bytes_len") ||
      al_equal(rtn, "rt_mut_bytes_u8_at") ||
      al_equal(rtn, "rt_mut_bytes_u16_at") ||
      al_equal(rtn, "rt_mut_bytes_u32_at"))) {
      return "fix";
    } else if ((al_equal(rtn, "rt_b_i64_vec_ref") ||
      al_equal(rtn, "rt_i64_to_val") ||
      al_equal(rtn, "rt_u64_to_val") ||
      al_equal(rtn, "rt_b_f64_to_int") ||
      al_equal(rtn, "rt_b_int") ||
      al_equal(rtn, "rt_ffi_i64_to_val") ||
      al_equal(rtn, "rt_ffi_u64_to_val") ||
      al_equal(rtn, "rt_ffi_read_i64") ||
      al_equal(rtn, "rt_ffi_read_i32") ||
      al_equal(rtn, "rt_ffi_read_u32") ||
      al_equal(rtn, "rt_ffi_read_u8") ||
      al_equal(rtn, "rt_ffi_read_u32_be") ||
      al_equal(rtn, "rt_ffi_read_u64_be"))) {
      return "int";
    } else if ((al_equal(rtn, "rt_add2") ||
      al_equal(rtn, "rt_sub2") ||
      al_equal(rtn, "rt_mul2") ||
      al_equal(rtn, "rt_div2") ||
      al_equal(rtn, "rt_mod2") ||
      al_equal(rtn, "rt_neg"))) {
      return "number";
    } else if (al_equal(rtn, "rt_b_future")) {
      return "future";
    } else if ((al_equal(rtn, "rt_b_len") ||
      al_equal(rtn, "rt_b_length") ||
      al_equal(rtn, "rt_b_i64_vec_len") ||
      al_equal(rtn, "rt_b_f64_vec_len") ||
      al_equal(rtn, "rt_b_i32_vec_len") ||
      al_equal(rtn, "rt_b_f32_vec_len") ||
      al_equal(rtn, "rt_b_u8_vec_len") ||
      al_equal(rtn, "rt_b_i32_vec_ref") ||
      al_equal(rtn, "rt_b_u8_vec_ref") ||
      al_equal(rtn, "rt_b_vec_len") ||
      al_equal(rtn, "rt_b_string_length") ||
      al_equal(rtn, "rt_b_bytes_skip_ws") ||
      al_equal(rtn, "rt_b_bytes_scan_atom") ||
      al_equal(rtn, "rt_b_bytes_find_byte") ||
      al_truthy(xaWordRtFixP(rtn)) ||
      al_equal(rtn, "rt_b_bytes_crc32c") ||
      al_equal(rtn, "rt_b_i64_vec_count_distinct_sel") ||
      al_equal(rtn, "rt_b_bytes_find_byte_in") ||
      al_equal(rtn, "rt_b_bytes_find_json_special") ||
      al_equal(rtn, "rt_b_bytes_find_html_special") ||
      al_equal(rtn, "rt_b_bytes_skip_json_ws") ||
      al_equal(rtn, "rt_b_strbuf_len") ||
      al_truthy(xaAirH2lAtFixP(rtn, args, kindMap)))) {
      return "fix";
    } else {
      return xaWordRtKind(rtn);
    }
  } else {
    return null;
  }
}

/**
 * True when an `h.refine` re-proves a heap kind contradicting the static kind its input already carries, so
 * collapsing the refinement into that input would strip the justification a guarded header or field read at a
 * negative offset needs to pass `xa-air-verify-mod` on the AIR-L module. Such a refinement is lowered as a
 * real AIR-L instruction (both backend kits emit it as a move) instead of being substituted away.
 */
export function xaAirH2lRefineNarrowsP(args: unknown, kindMap: unknown): unknown {
  if (((!pairp(args)) || (!pairp(tail(args))) || (!(al_eq(xaAirVOpTag(head(args)), sym("var")))))) {
    return null;
  } else {
    const f1 = xaAirVOpArg1(nth(1n, args));
    const rk = ((f1 === null) ? null : xaAirH2lExtractFactKind([f1]));
    const pk = xaSbGetVal(xaAirVOpArg1(head(args)), kindMap);
    return (al_bool((!(rk === null))) && (al_bool((!(pk === null))) && al_bool((!(al_equal(rk, pk))))));
  }
}

/**
 * Kind classification for h.is / h.check
 * Classify an AIR kind name into its low-level representation test: exact word (`nil`), 3-bit low tag,
 * heap header subtag list, `list`, or `number`.
 */
export function xaAirH2lKindSpec(k: unknown): unknown {
  if (al_equal(k, "nil")) {
    return cons(sym("word"), 7n);
  } else if (al_equal(k, "fix")) {
    return cons(sym("tag"), 0n);
  } else if (al_equal(k, "pair")) {
    return cons(sym("tag"), 1n);
  } else if ((al_equal(k, "string") || al_equal(k, "str"))) {
    return cons(sym("tag"), 2n);
  } else if ((al_equal(k, "symbol") || al_equal(k, "sym"))) {
    return cons(sym("tag"), 3n);
  } else if ((al_equal(k, "closure") || al_equal(k, "clo"))) {
    return cons(sym("tag"), 4n);
  } else if (al_equal(k, "bigint")) {
    return cons(sym("tag"), 6n);
  } else if (al_equal(k, "number")) {
    return cons(sym("number"), null);
  } else if (al_equal(k, "list")) {
    return cons(sym("list"), null);
  } else if (al_equal(k, "cell")) {
    return cons(sym("subtags"), [40n]);
  } else if (al_equal(k, "f64-vec")) {
    return cons(sym("subtags"), [56n]);
  } else if (al_equal(k, "ext-bytes")) {
    return cons(sym("subtags"), [64n]);
  } else if (al_equal(k, "mut-bytes")) {
    return cons(sym("subtags"), [96n]);
  } else if (al_equal(k, "pid")) {
    return cons(sym("subtags"), [72n]);
  } else if (al_equal(k, "f32-vec")) {
    return cons(sym("subtags"), [88n]);
  } else if ((al_equal(k, "vec") || al_equal(k, "struct"))) {
    return cons(sym("subtags"), [104n, 120n, 152n]);
  } else if (al_equal(k, "raw-f64-struct")) {
    return cons(sym("subtags"), [120n]);
  } else if (al_equal(k, "i64-vec")) {
    return cons(sym("subtags"), [136n]);
  } else if (al_equal(k, "raw-i64-struct")) {
    return cons(sym("subtags"), [152n]);
  } else if (al_equal(k, "map")) {
    return cons(sym("subtags"), [168n]);
  } else if (al_equal(k, "future")) {
    return cons(sym("subtags"), [176n]);
  } else if (al_equal(k, "i32-vec")) {
    return cons(sym("subtags"), [184n]);
  } else if (al_equal(k, "slice")) {
    return cons(sym("subtags"), [200n]);
  } else if (al_equal(k, "strbuf")) {
    return cons(sym("subtags"), [208n]);
  } else if (al_equal(k, "f64")) {
    return cons(sym("subtags"), [216n]);
  } else if (al_equal(k, "hnode")) {
    return cons(sym("subtags"), [232n]);
  } else if (al_equal(k, "u8-vec")) {
    return cons(sym("subtags"), [248n]);
  } else {
    return null;
  }
}

/**
 * Refine a value on the edge where its 3-bit pointer tag was just proven to be 5, so the header read at `-5`
 * stays inside the window `xa-air-verify-mod` checks even when the value still carries a disjoint static kind
 * fact. A union member guard reaches exactly that: `(or f64 str)` tests the `f64` subtag on a value the
 * compiler already knows is a string. Non-variable operands carry no facts and pass through unchanged.
 */
export function xaAirH2lRefineTag5(xOp: unknown, st: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(xOp), sym("var"))))) {
    return cons(xOp, st);
  } else {
    const rr = xaAirH2lEmitFresh("val", "h.refine", [xOp, [sym("imm-fact"), ["tag", 5n]]], st);
    return cons([sym("var"), head(rr)], tail(rr));
  }
}

/**
 * Emit a short-circuiting chain of `l.eq` branches checking an object's masked header subtag against one
 * or more valid subtag codes.
 */
export function xaAirH2lEmitSubtagLoop(subv: unknown, subtags: unknown, jblk: unknown, src: unknown, st: unknown): unknown {
  const st1 = head(subtags);
  const rem = tail(subtags);
  if ((rem === null)) {
    const cr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), subv], [sym("imm-i"), st1]], st);
    const st2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(cr)], src), tail(cr));
    return st2;
  } else {
    const cr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), subv], [sym("imm-i"), st1]], st);
    const brn = xaAirH2lFreshBlk(tail(cr));
    const nblk = head(brn);
    const __th_1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(cr), jblk, [head(cr)], nblk, null, src), tail(brn));
    const __th_2 = xaAirH2lOpenBlk(nblk, null, null, __th_1);
    return xaAirH2lEmitSubtagLoop(subv, rem, jblk, src, __th_2);
  }
}

/**
 * Choose the destination `b1` SSA variable name for a multi-block `h.is` join block (reusing `dst-opt`
 * or allocating fresh).
 */
export function xaAirH2lEmitIsJoinRes(dstOpt: unknown, st: unknown): unknown {
  if ((dstOpt === null)) {
    return xaAirH2lFreshVal(st);
  } else {
    return cons(dstOpt, st);
  }
}

/** Lower an `h.is` / `h.check` runtime kind test into AIR-L low-tag, word, or tag-5 header subtag comparisons. */
export function xaAirH2lEmitIs(kind: unknown, xOp: unknown, dstOpt: unknown, st: unknown): unknown {
  const spec = xaAirH2lKindSpec(kind);
  const known = xaAirH2lOpKnownKind(xOp, xaAirH2lStKmap(st), null, null);
  const src = xaAirH2lStSrc(st);
  if (((spec === null) || (!(al_truthy(xaAirH2lKindMayBeP(known, kind)))))) {
    if ((dstOpt === null)) {
      return xaAirH2lEmitFresh("b1", "l.eq", [[sym("imm-i"), 0n], [sym("imm-i"), 1n]], st);
    } else {
      return cons(
        dstOpt,
        xaAirH2lEmitDst(dstOpt, "b1", "l.eq", [[sym("imm-i"), 0n], [sym("imm-i"), 1n]], null, st)
      );
    }
  } else if ((al_eq(head(spec), sym("number")) &&
    (al_equal(known, "fix") ||
      al_equal(known, "bigint") ||
      al_equal(known, "f64") ||
      al_equal(known, "number")))) {
    if ((dstOpt === null)) {
      return xaAirH2lEmitFresh("b1", "l.eq", [[sym("imm-i"), 0n], [sym("imm-i"), 0n]], st);
    } else {
      return cons(
        dstOpt,
        xaAirH2lEmitDst(dstOpt, "b1", "l.eq", [[sym("imm-i"), 0n], [sym("imm-i"), 0n]], null, st)
      );
    }
  } else {
    const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], st);
    const wv = head(wr);
    const st1 = tail(wr);
    if (al_eq(head(spec), sym("word"))) {
      if ((dstOpt === null)) {
        return xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), wv], [sym("imm-i"), tail(spec)]], st1);
      } else {
        return cons(
          dstOpt,
          xaAirH2lEmitDst(dstOpt, "b1", "l.eq", [[sym("var"), wv], [sym("imm-i"), tail(spec)]], null, st1)
        );
      }
    } else if (al_eq(head(spec), sym("tag"))) {
      const tr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), wv], [sym("imm-i"), 7n]], st1);
      const tv = head(tr);
      const st2 = tail(tr);
      if ((dstOpt === null)) {
        return xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), tv], [sym("imm-i"), tail(spec)]], st2);
      } else {
        return cons(
          dstOpt,
          xaAirH2lEmitDst(dstOpt, "b1", "l.eq", [[sym("var"), tv], [sym("imm-i"), tail(spec)]], null, st2)
        );
      }
    } else if (al_eq(head(spec), sym("list"))) {
      const nr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), wv], [sym("imm-i"), 7n]], st1);
      const isNil = head(nr);
      const brp = xaAirH2lFreshBlk(tail(nr));
      const pblk = head(brp);
      const brj = xaAirH2lFreshBlk(tail(brp));
      const jblk = head(brj);
      const st2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(isNil, jblk, [isNil], pblk, null, src), tail(brj));
      const st3 = xaAirH2lOpenBlk(pblk, null, null, st2);
      const tr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), wv], [sym("imm-i"), 7n]], st3);
      const pr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tr)], [sym("imm-i"), 1n]], tail(tr));
      const st4 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(pr)], src), tail(pr));
      const rr = xaAirH2lEmitIsJoinRes(dstOpt, st4);
      const rv = head(rr);
      return cons(rv, xaAirH2lOpenBlk(jblk, [[rv, "b1", null]], null, tail(rr)));
    } else if (al_eq(head(spec), sym("subtags"))) {
      const tr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), wv], [sym("imm-i"), 7n]], st1);
      const t5r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tr)], [sym("imm-i"), 5n]], tail(tr));
      const isT5 = head(t5r);
      const brh = xaAirH2lFreshBlk(tail(t5r));
      const hblk = head(brh);
      const brj = xaAirH2lFreshBlk(tail(brh));
      const jblk = head(brj);
      const st2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(isT5, hblk, null, jblk, [isT5], src), tail(brj));
      const st3 = xaAirH2lOpenBlk(hblk, null, null, st2);
      const rfr = xaAirH2lRefineTag5(xOp, st3);
      const hr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], head(rfr), [sym("imm-i"), -5n]], tail(rfr));
      const sr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(hr)], [sym("imm-i"), 248n]], tail(hr));
      const st4 = xaAirH2lEmitSubtagLoop(head(sr), tail(spec), jblk, src, tail(sr));
      const rr = xaAirH2lEmitIsJoinRes(dstOpt, st4);
      const rv = head(rr);
      return cons(rv, xaAirH2lOpenBlk(jblk, [[rv, "b1", null]], null, tail(rr)));
    } else {
      const tr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), wv], [sym("imm-i"), 7n]], st1);
      const tg = head(tr);
      const fr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), tg], [sym("imm-i"), 0n]], tail(tr));
      const isFix = head(fr);
      const brb = xaAirH2lFreshBlk(tail(fr));
      const bblk = head(brb);
      const br5 = xaAirH2lFreshBlk(tail(brb));
      const t5blk = head(br5);
      const brh = xaAirH2lFreshBlk(tail(br5));
      const hblk = head(brh);
      const brj = xaAirH2lFreshBlk(tail(brh));
      const jblk = head(brj);
      const st2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(isFix, jblk, [isFix], bblk, null, src), tail(brj));
      const st3 = xaAirH2lOpenBlk(bblk, null, null, st2);
      const bir = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), tg], [sym("imm-i"), 6n]], st3);
      const st4 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(bir), jblk, [head(bir)], t5blk, null, src), tail(bir));
      const st5 = xaAirH2lOpenBlk(t5blk, null, null, st4);
      const t5r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), tg], [sym("imm-i"), 5n]], st5);
      const st6 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(t5r), hblk, null, jblk, [head(t5r)], src), tail(t5r));
      const st7 = xaAirH2lOpenBlk(hblk, null, null, st6);
      const rfr = xaAirH2lRefineTag5(xOp, st7);
      const hr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], head(rfr), [sym("imm-i"), -5n]], tail(rfr));
      const sr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(hr)], [sym("imm-i"), 248n]], tail(hr));
      const f64r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(sr)], [sym("imm-i"), 216n]], tail(sr));
      const st8 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(f64r)], src), tail(f64r));
      const rr = xaAirH2lEmitIsJoinRes(dstOpt, st8);
      const rv = head(rr);
      return cons(rv, xaAirH2lOpenBlk(jblk, [[rv, "b1", null]], null, tail(rr)));
    }
  }
}

/**
 * Constant fixnum, known-fixnum, and power-of-2 helpers
 * Resolve an SSA operand back to its compile-time 61-bit fixnum immediate `(t . n)` if defined by
 * `h.const`, else nil.
 */
export function xaAirH2lConstFixnum(opnd: unknown, valtbl: unknown, blocks: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const ve = xaAirVValEntry(xaAirVOpArg1(opnd), valtbl);
    if ((ve === null)) {
      return null;
    } else {
      const defSite = tail(tail(tail(ve)));
      const defInst = tail(defSite);
      const op0 = head(tail(defInst));
      if ((!(al_equal((stringp(op0) ? op0 : al_str(op0)), "h.const")))) {
        return null;
      } else {
        const b = head(defSite);
        const i = head(defInst);
        if (((b >= 0n) && (b < al_len(blocks)) && (i >= 0n))) {
          const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
          if ((i < al_len(insts))) {
            const inst = al_vec_ref(insts, i);
            const iargs = (vecp(inst) ? al_vec_ref(inst, 3n) : xaAirInstArgs(inst));
            if ((pairp(iargs) && al_eq(xaAirVOpTag(head(iargs)), sym("imm-i")))) {
              const n = xaAirVOpArg1(head(iargs));
              if ((numberp(n) && (!f64p(n)) && al_truthy(xaAirLFixnumFits(n)))) {
                return cons(true, n);
              } else {
                return null;
              }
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
    }
  }
}

/**
 * Check whether an operand is statically known to hold a tagged fixnum via immediate, `fix` fact chain,
 * or `h.const`.
 */
export function xaAirH2lOpKnownFixP(opnd: unknown, valtbl: unknown, blocks: unknown): unknown {
  const tg = xaAirVOpTag(opnd);
  if (al_eq(tg, sym("imm-i"))) {
    return xaAirLFixnumFits(xaAirVOpArg1(opnd));
  } else if (al_eq(tg, sym("var"))) {
    const vn = xaAirVOpArg1(opnd);
    return al_or(
      xaAirVChainHasFactLoop(vn, "fix", valtbl, blocks, new Map(), 0n),
      () => al_bool((!(xaAirH2lConstFixnum(opnd, valtbl, blocks) === null)))
    );
  } else {
    return null;
  }
}

/**
 * Check whether an SSA operand is directly produced by `h.vec.new` (guaranteeing standard boxed vector
 * layout, subtag 104).
 */
export function xaAirH2lKnownVecNewP(opnd: unknown, valtbl: unknown): unknown {
  return (
    al_eq(xaAirVOpTag(opnd), sym("var"))
      ? (() => {
        const ve = xaAirVValEntry(xaAirVOpArg1(opnd), valtbl);
        return (al_bool((!(ve === null))) && al_equal(al_str(nth(5n, ve)), "h.vec.new"));
      })()
      : null
  );
}

/** Repeatedly divide by 2 to find the exponent `k` (<= 59) of a power-of-two integer, or return -1. */
export function xaAirH2lPow2ExpLoop(n: unknown, k: bigint): bigint {
  if ((k > 59n)) {
    return -1n;
  } else if ((n === 1n)) {
    return k;
  } else if ((!(al_mod(n, 2n) === 0n))) {
    return -1n;
  } else {
    return xaAirH2lPow2ExpLoop(al_div(n, 2n), al_wrap((k + 1n)));
  }
}

/** Return `k >= 1` when `n` is a positive integer power of two (`2^k`), or -1 otherwise. */
export function xaAirH2lPow2Exp(n: unknown): bigint {
  if (((!numberp(n)) || f64p(n) || (n <= 1n))) {
    return -1n;
  } else {
    return xaAirH2lPow2ExpLoop(n, 0n);
  }
}

/** Compute `2^k` iteratively for building power-of-two modulo bitmasks. */
export function xaAirH2lPow2ValLoop(k: bigint, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaAirH2lPow2ValLoop(al_wrap((k - 1n)), (acc * 2n));
  }
}

/** Extract a tagged fixnum operand's 64-bit bit pattern (folded to `n * 8` when constant, or via `l.val.bits`). */
export function xaAirH2lFxUnbox(opnd: unknown, cnst: unknown, st: unknown): unknown {
  if ((!(cnst === null))) {
    return cons([sym("imm-i"), (tail(cnst) * 8n)], st);
  } else {
    const r = xaAirH2lEmitFresh("i64", "l.val.bits", [opnd], st);
    return cons([sym("var"), head(r)], tail(r));
  }
}

/** Emit the minimal low-3-bit tag-zero check covering only operands not statically proven to be fixnums. */
export function xaAirH2lFxTagCond(waOp: unknown, wbOp: unknown, aFix: unknown, bFix: unknown, st: unknown): unknown {
  if ((al_truthy(aFix) && al_truthy(bFix))) {
    return cons(null, st);
  } else if (al_truthy(aFix)) {
    const andr = xaAirH2lEmitFresh("i64", "l.and", [wbOp, [sym("imm-i"), 7n]], st);
    const okr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(andr)], [sym("imm-i"), 0n]], tail(andr));
    return cons(head(okr), tail(okr));
  } else if (al_truthy(bFix)) {
    const andr = xaAirH2lEmitFresh("i64", "l.and", [waOp, [sym("imm-i"), 7n]], st);
    const okr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(andr)], [sym("imm-i"), 0n]], tail(andr));
    return cons(head(okr), tail(okr));
  } else {
    const orr = xaAirH2lEmitFresh("i64", "l.or", [waOp, wbOp], st);
    const andr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(orr)], [sym("imm-i"), 7n]], tail(orr));
    const okr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(andr)], [sym("imm-i"), 0n]], tail(andr));
    return cons(head(okr), tail(okr));
  }
}

/**
 * Fixnum guard + op lowering for h.fx.*
 * Unbox two `h.fx.*` operands and emit a branch to an `int` type-trap block if either operand lacks a
 * static fixnum proof.
 */
export function xaAirH2lGuardFx2(aOp: unknown, bOp: unknown, aFix: unknown, bFix: unknown, aConst: unknown, bConst: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const ar = xaAirH2lFxUnbox(aOp, aConst, st);
  const waOp = head(ar);
  const br = xaAirH2lFxUnbox(bOp, bConst, tail(ar));
  const wbOp = head(br);
  const cr = xaAirH2lFxTagCond(waOp, wbOp, aFix, bFix, tail(br));
  const okV = head(cr);
  const st1 = tail(cr);
  if ((okV === null)) {
    return [waOp, wbOp, st1];
  } else {
    const bro = xaAirH2lFreshBlk(st1);
    const oblk = head(bro);
    const brt = xaAirH2lEnsureTypeTrapBlk("int", src, tail(bro));
    const tblk = head(brt);
    const __th_1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(okV, oblk, null, tblk, null, src), tail(brt));
    const __th_2 = xaAirH2lFinishLocalTrapBlk("int", tblk, src, __th_1);
    const __th_3 = xaAirH2lOpenBlk(oblk, null, null, __th_2);
    return [waOp, wbOp, __th_3];
  }
}

/**
 * Map fixnum arithmetic/bitwise AIR-H opcodes whose tagged-word representations operate directly (`add`,
 * `sub`, `and`, `or`, `xor`) to AIR-L ops.
 */
export function xaAirH2lFxBinLOp(op: unknown): unknown {
  if (al_equal(op, "h.fx.add")) {
    return "l.add";
  } else if (al_equal(op, "h.fx.sub")) {
    return "l.sub";
  } else if (al_equal(op, "h.fx.and")) {
    return "l.and";
  } else if (al_equal(op, "h.fx.or")) {
    return "l.or";
  } else if (al_equal(op, "h.fx.xor")) {
    return "l.xor";
  } else {
    return null;
  }
}

/** Map fixnum comparison AIR-H opcodes (`h.fx.eq`/`lt`/`le`/`gt`/`ge`) to signed AIR-L integer comparisons. */
export function xaAirH2lFxCmpLOp(op: unknown): unknown {
  if (al_equal(op, "h.fx.eq")) {
    return "l.eq";
  } else if (al_equal(op, "h.fx.lt")) {
    return "l.lt";
  } else if (al_equal(op, "h.fx.le")) {
    return "l.le";
  } else if (al_equal(op, "h.fx.gt")) {
    return "l.gt";
  } else if (al_equal(op, "h.fx.ge")) {
    return "l.ge";
  } else {
    return null;
  }
}

/**
 * Emit strength-reduced floored division (`sar k` + mask `-8`) or modulo (`and (2^k - 1)*8`) on tagged
 * fixnum words for power-of-two divisors.
 */
export function xaAirH2lEmitPow2DivmodBody(isDiv: unknown, waOp: unknown, k: unknown, dstOpt: unknown, attrs: unknown, st: unknown): unknown {
  const rr = (
    al_truthy(isDiv)
      ? (() => {
        const sr = xaAirH2lEmitFresh("i64", "l.sar", [waOp, [sym("imm-i"), k]], st);
        return xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(sr)], [sym("imm-i"), -8n]], tail(sr));
      })()
      : (() => {
        const mask = ((xaAirH2lPow2ValLoop(k, 1n) - 1n) * 8n);
        return xaAirH2lEmitFresh("i64", "l.and", [waOp, [sym("imm-i"), mask]], st);
      })()
  );
  const fattrs = (al_truthy(xaAirVHasAttrP(attrs, "tag0")) ? attrs : cons(["tag0", true], attrs));
  if ((dstOpt === null)) {
    return xaAirH2lEmitFreshAttrs("val", "l.fix.word", [[sym("var"), head(rr)]], fattrs, tail(rr));
  } else {
    return xaAirH2lEmitDst(dstOpt, "val", "l.fix.word", [[sym("var"), head(rr)]], fattrs, tail(rr));
  }
}

/**
 * Produce -1 when the truncated remainder must be adjusted for a variable divisor, else 0.
 * A fixnum remainder cannot be INT64_MIN: xor/sub can select rem or -rem before testing its sign.
 */
export function xaAirH2lFloorAdjustMask(rem: unknown, buOp: unknown, st: unknown): unknown {
  const sign = xaAirH2lEmitFresh("i64", "l.sar", [buOp, [sym("imm-i"), 63n]], st);
  const sop = [sym("var"), head(sign)];
  const flip = xaAirH2lEmitFresh("i64", "l.xor", [[sym("var"), rem], sop], tail(sign));
  const dir = xaAirH2lEmitFresh("i64", "l.sub", [[sym("var"), head(flip)], sop], tail(flip));
  return xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(dir)], [sym("imm-i"), 63n]], tail(dir));
}

/**
 * Branch-free floor fix for a constant divisor d != 0: m = (d > 0 ? rem : -rem) >> 63 is -1 iff rem's sign opposes d
 * (|rem| < |d|, no overflow); the floored result is q + m or rem + (m & d). Returns (i64-var . st).
 */
export function xaAirH2lFloorAdjustConst(isDiv: unknown, q: unknown, rem: unknown, d: unknown, st: unknown): unknown {
  const tr = (
    (d > 0n)
      ? cons(rem, st)
      : xaAirH2lEmitFresh("i64", "l.sub", [[sym("imm-i"), 0n], [sym("var"), rem]], st)
  );
  const mr = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(tr)], [sym("imm-i"), 63n]], tail(tr));
  if (al_truthy(isDiv)) {
    return xaAirH2lEmitFresh("i64", "l.add", [[sym("var"), q], [sym("var"), head(mr)]], tail(mr));
  } else {
    const ar = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(mr)], [sym("imm-i"), d]], tail(mr));
    return xaAirH2lEmitFresh("i64", "l.add", [[sym("var"), rem], [sym("var"), head(ar)]], tail(ar));
  }
}

/**
 * Lower general fixnum floored division or modulo using signed `l.sdiv`/`l.srem` with branchless
 * sign-mismatch floor adjustment.
 */
export function xaAirH2lEmitFlooredDivmodBody(isDiv: unknown, waOp: unknown, wbOp: unknown, aConst: unknown, bConst: unknown, dstOpt: unknown, attrs: unknown, st: unknown): unknown {
  const aur = (
    (!(aConst === null))
      ? cons([sym("imm-i"), tail(aConst)], st)
      : (() => {
        const r = xaAirH2lEmitFresh("i64", "l.sar", [waOp, [sym("imm-i"), 3n]], st);
        return cons([sym("var"), head(r)], tail(r));
      })()
  );
  const auOp = head(aur);
  const bur = (
    (!(bConst === null))
      ? cons([sym("imm-i"), tail(bConst)], tail(aur))
      : (() => {
        const r = xaAirH2lEmitFresh("i64", "l.sar", [wbOp, [sym("imm-i"), 3n]], tail(aur));
        return cons([sym("var"), head(r)], tail(r));
      })()
  );
  const buOp = head(bur);
  const qrr = (
    al_truthy(isDiv)
      ? (() => {
        const qr = xaAirH2lEmitFresh("i64", "l.sdiv", [auOp, buOp], tail(bur));
        const qv = head(qr);
        const pr = xaAirH2lEmitFresh("i64", "l.mul", [[sym("var"), qv], buOp], tail(qr));
        const rr = xaAirH2lEmitFresh("i64", "l.sub", [auOp, [sym("var"), head(pr)]], tail(pr));
        return [qv, head(rr), tail(rr)];
      })()
      : (() => {
        const rr = xaAirH2lEmitFresh("i64", "l.srem", [auOp, buOp], tail(bur));
        return [null, head(rr), tail(rr)];
      })()
  );
  const q = nth(0n, qrr);
  const rem = nth(1n, qrr);
  const selr = (
    ((!(bConst === null)) && (!(tail(bConst) === 0n)))
      ? xaAirH2lFloorAdjustConst(isDiv, q, rem, tail(bConst), nth(2n, qrr))
      : (() => {
        const mr = xaAirH2lFloorAdjustMask(rem, buOp, nth(2n, qrr));
        const mask = [sym("var"), head(mr)];
        if (al_truthy(isDiv)) {
          return xaAirH2lEmitFresh("i64", "l.add", [[sym("var"), q], mask], tail(mr));
        } else {
          const ar = xaAirH2lEmitFresh("i64", "l.and", [mask, buOp], tail(mr));
          return xaAirH2lEmitFresh("i64", "l.add", [[sym("var"), rem], [sym("var"), head(ar)]], tail(ar));
        }
      })()
  );
  const shr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(selr)], [sym("imm-i"), 3n]], tail(selr));
  const fattrs = (al_truthy(xaAirVHasAttrP(attrs, "tag0")) ? attrs : cons(["tag0", true], attrs));
  if ((dstOpt === null)) {
    return xaAirH2lEmitFreshAttrs("val", "l.fix.word", [[sym("var"), head(shr)]], fattrs, tail(shr));
  } else {
    return xaAirH2lEmitDst(dstOpt, "val", "l.fix.word", [[sym("var"), head(shr)]], fattrs, tail(shr));
  }
}

/**
 * Lower `h.fx.div`/`h.fx.mod` with a zero-divisor `div0` trap check (skipped for non-zero constants) and
 * power-of-two fast path.
 */
export function xaAirH2lEmitFxDivmod(isDiv: unknown, waOp: unknown, wbOp: unknown, aConst: unknown, bConst: unknown, dst: unknown, attrs: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const nb = ((bConst === null) ? null : tail(bConst));
  const p2k = ((nb === null) ? -1n : xaAirH2lPow2Exp(nb));
  const isPow2Fast = ((p2k >= 1n) ? (al_truthy(isDiv) ? isDiv : al_bool((p2k <= 28n))) : null);
  const stBody = (
    ((!(nb === null)) && (!(nb === 0n)))
      ? st
      : (() => {
        const nzr = xaAirH2lEmitFresh("b1", "l.ne", [wbOp, [sym("imm-i"), 0n]], st);
        const brd = xaAirH2lFreshBlk(tail(nzr));
        const dblk = head(brd);
        const br0 = xaAirH2lFreshBlk(tail(brd));
        const zblk = head(br0);
        const __th_1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(nzr), dblk, null, zblk, null, src), tail(br0));
        const __th_2 = xaAirH2lEmitTrapBlk(zblk, "div0", src, __th_1);
        return xaAirH2lOpenBlk(dblk, null, null, __th_2);
      })()
  );
  if (al_truthy(isPow2Fast)) {
    return xaAirH2lEmitPow2DivmodBody(isDiv, waOp, p2k, dst, attrs, stBody);
  } else {
    return xaAirH2lEmitFlooredDivmodBody(isDiv, waOp, wbOp, aConst, bConst, dst, attrs, stBody);
  }
}

/** Split a positive integer into `(s . q)` with `n = 2^s * q` and `q` odd. */
export function xaAirH2lOddSplit(n: unknown, s: bigint): unknown {
  if ((al_mod(n, 2n) === 0n)) {
    return xaAirH2lOddSplit(al_div(n, 2n), al_wrap((s + 1n)));
  } else {
    return cons(s, n);
  }
}

/**
 * One Newton step `x * (2 - q*x) mod 2^64` per call (operands kept non-negative), doubling the correct low
 * bits of the inverse of odd `q`; the seed `q` is right to 3 bits, so 5 steps reach 64.
 */
export function xaAirH2lU64InvLoop(q: unknown, x: unknown, k: bigint): unknown {
  if ((k <= 0n)) {
    return x;
  } else {
    const w = 18446744073709551616n;
    const qx = al_mod((q * x), w);
    const f = al_mod(((w + 2n) - qx), w);
    return xaAirH2lU64InvLoop(q, al_mod((x * f), w), al_wrap((k - 1n)));
  }
}

/** The inverse of odd `q` modulo 2^64, in signed i64 form for an `imm-i` operand. */
export function xaAirH2lU64Inv(q: unknown): unknown {
  const x = xaAirH2lU64InvLoop(q, q, 5n);
  if ((x >= 9223372036854775808n)) {
    return (x - 18446744073709551616n);
  } else {
    return x;
  }
}

/**
 * `(x . d)` when operand `m` (unsubstituted, so it still names the dividend's `h.fx.mod`) is the result of
 * `(h.fx.mod x C)` for a variable dividend `x` (after substitution) and a constant C whose |C| = d has an odd
 * factor of at least 3 (powers of two keep their cheaper mask lowering), else nil.
 */
export function xaAirH2lFxmodDef(mOrig: unknown, mOp: unknown, valtbl: unknown, blocks: unknown, subst: unknown): unknown {
  if (((!(al_eq(xaAirVOpTag(mOrig), sym("var")))) || (!(al_equal(mOrig, mOp))))) {
    return null;
  } else {
    const ve = xaAirVValEntry(xaAirVOpArg1(mOrig), valtbl);
    if (((ve === null) ||
      (!(al_equal(al_str(nth(5n, ve)), "h.fx.mod"))) ||
      (nth(3n, ve) < 0n) ||
      (nth(4n, ve) < 0n))) {
      return null;
    } else {
      const iargs = xaAirInstArgs(xaAirVInstAt(xaAirBlkInsts(xaAirVBlkAt(blocks, nth(3n, ve))), nth(4n, ve)));
      if ((!(pairp(iargs) && pairp(tail(iargs))))) {
        return null;
      } else {
        const c = xaAirH2lConstFixnum(head(tail(iargs)), valtbl, blocks);
        const cv = ((c === null) ? 0n : tail(c));
        const d = ((cv < 0n) ? (0n - cv) : cv);
        const x = head(xaAirH2lSubstOps([head(iargs)], subst));
        if (((d > 2n) && al_eq(xaAirVOpTag(x), sym("var")) && (tail(xaAirH2lOddSplit(d, 0n)) > 1n))) {
          return cons(x, d);
        } else {
          return null;
        }
      }
    }
  }
}

/**
 * `(x . d)` when an `h.fx.eq` compares a qualifying `(h.fx.mod x C)` result (xa-air-h2l-fxmod-def) with the
 * constant 0, on either side, else nil.
 */
export function xaAirH2lFxEq0Mod(origArgs: unknown, args: unknown, aConst: unknown, bConst: unknown, valtbl: unknown, blocks: unknown, subst: unknown): unknown {
  if ((!(pairp(args) && pairp(tail(args)) && pairp(origArgs) && pairp(tail(origArgs))))) {
    return null;
  } else if (((!(bConst === null)) && (tail(bConst) === 0n) && (aConst === null))) {
    return xaAirH2lFxmodDef(head(origArgs), head(args), valtbl, blocks, subst);
  } else if (((!(aConst === null)) && (tail(aConst) === 0n) && (bConst === null))) {
    return xaAirH2lFxmodDef(head(tail(origArgs)), head(tail(args)), valtbl, blocks, subst);
  } else {
    return null;
  }
}

/**
 * Lower `(fx= (fxmod x C) 0)` to a multiply divisibility test on the dividend (the `h.fx.mod`, which dominates the
 * compare, already checked x's fixnum tag; its value goes dead when the compare was its only use). With |C| = d =
 * 2^s * q, q odd: x' = x + K*d (K*d = ceil(2^60/d)*d) is a non-negative u64 below 2^62 and d | x iff d | x', and
 * d | x' iff rotr64(x' * q^-1 mod 2^64, s) <=u floor((2^64 - 1) / d).
 */
export function xaAirH2lEmitFxDivisible(x: unknown, d: unknown, dst: unknown, st: unknown): unknown {
  const sq = xaAirH2lOddSplit(d, 0n);
  const s = head(sq);
  const kd = (al_div((1152921504606846975n + d), d) * d);
  const xb = xaAirH2lEmitFresh("i64", "l.val.bits", [x], st);
  const xu = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(xb)], [sym("imm-i"), 3n]], tail(xb));
  const xp = xaAirH2lEmitFresh("i64", "l.add", [[sym("var"), head(xu)], [sym("imm-i"), kd]], tail(xu));
  const pr = xaAirH2lEmitFresh("i64", "l.mul", [[sym("var"), head(xp)], [sym("imm-i"), xaAirH2lU64Inv(tail(sq))]], tail(xp));
  const rr = (
    (s === 0n)
      ? pr
      : (() => {
        const lo = xaAirH2lEmitFresh("i64", "l.shr", [[sym("var"), head(pr)], [sym("imm-i"), s]], tail(pr));
        const hi = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(pr)], [sym("imm-i"), al_wrap((64n - s))]], tail(lo));
        return xaAirH2lEmitFresh("i64", "l.or", [[sym("var"), head(lo)], [sym("var"), head(hi)]], tail(hi));
      })()
  );
  return xaAirH2lEmitDst(dst, "b1", "l.ule", [[sym("var"), head(rr)], [sym("imm-i"), al_div(18446744073709551615n, d)]], null, tail(rr));
}

/**
 * Lower any `h.fx.*` arithmetic, bitwise, shift, comparison, or divmod instruction into guarded AIR-L
 * integer operations. A product of two variables untags the operand without a visible tag witness
 * (xa-air-h2l-mul-untag-b-p), so its tagged factor is the checked or by-construction one.
 */
export function xaAirH2lEmitFx(op: unknown, aOp: unknown, bOp: unknown, dst: unknown, attrs: unknown, aFix: unknown, bFix: unknown, aConst: unknown, bConst: unknown, st: unknown): unknown {
  const gr = xaAirH2lGuardFx2(aOp, bOp, aFix, bFix, aConst, bConst, st);
  const waOp = nth(0n, gr);
  const wbOp = nth(1n, gr);
  const st1 = nth(2n, gr);
  const binop = xaAirH2lFxBinLOp(op);
  const cmpop = xaAirH2lFxCmpLOp(op);
  const t0Attrs = (al_truthy(xaAirVHasAttrP(attrs, "tag0")) ? attrs : cons(["tag0", true], attrs));
  if ((!(binop === null))) {
    const rr = xaAirH2lEmitFresh("i64", binop, [waOp, wbOp], st1);
    return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(rr)]], t0Attrs, tail(rr));
  } else if ((!(cmpop === null))) {
    return xaAirH2lEmitDst(dst, "b1", cmpop, [waOp, wbOp], attrs, st1);
  } else if (al_equal(op, "h.fx.mul")) {
    const rr = (((!(aConst === null)) && al_truthy(xaAirH2lMulUntagP(wbOp, tail(aConst), bFix))) ? (() => {
      const sr = xaAirH2lEmitFresh("i64", "l.sar", [wbOp, [sym("imm-i"), 3n]], st1);
      return xaAirH2lEmitFresh("i64", "l.mul", [[sym("imm-i"), (tail(aConst) * 8n)], [sym("var"), head(sr)]], tail(sr));
    })() : ((!(aConst === null)) ? xaAirH2lEmitFresh("i64", "l.mul", [[sym("imm-i"), tail(aConst)], wbOp], st1) : (((!(bConst === null)) && al_truthy(xaAirH2lMulUntagP(waOp, tail(bConst), aFix))) ? (() => {
      const sr = xaAirH2lEmitFresh("i64", "l.sar", [waOp, [sym("imm-i"), 3n]], st1);
      return xaAirH2lEmitFresh("i64", "l.mul", [[sym("var"), head(sr)], [sym("imm-i"), (tail(bConst) * 8n)]], tail(sr));
    })() : ((!(bConst === null)) ? xaAirH2lEmitFresh("i64", "l.mul", [waOp, [sym("imm-i"), tail(bConst)]], st1) : (() => {
      const sw = xaAirH2lMulUntagBP(aOp, bOp, aFix, bFix, st1);
      const ur = xaAirH2lEmitFresh("i64", "l.sar", [(al_truthy(sw) ? wbOp : waOp), [sym("imm-i"), 3n]], st1);
      return xaAirH2lEmitFresh("i64", "l.mul", [[sym("var"), head(ur)], (al_truthy(sw) ? waOp : wbOp)], tail(ur));
    })()))));
    return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(rr)]], t0Attrs, tail(rr));
  } else if (al_equal(op, "h.fx.shl")) {
    const sr = (
      (!(bConst === null))
        ? cons([sym("imm-i"), tail(bConst)], st1)
        : (() => {
          const r = xaAirH2lEmitFresh("i64", "l.sar", [wbOp, [sym("imm-i"), 3n]], st1);
          return cons([sym("var"), head(r)], tail(r));
        })()
    );
    const rr = xaAirH2lEmitFresh("i64", "l.shl", [waOp, head(sr)], tail(sr));
    return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(rr)]], t0Attrs, tail(rr));
  } else if (al_equal(op, "h.fx.shr")) {
    const aur = (
      (!(aConst === null))
        ? cons([sym("imm-i"), tail(aConst)], st1)
        : (() => {
          const r = xaAirH2lEmitFresh("i64", "l.sar", [waOp, [sym("imm-i"), 3n]], st1);
          return cons([sym("var"), head(r)], tail(r));
        })()
    );
    const sr = (
      (!(bConst === null))
        ? cons([sym("imm-i"), tail(bConst)], tail(aur))
        : (() => {
          const r = xaAirH2lEmitFresh("i64", "l.sar", [wbOp, [sym("imm-i"), 3n]], tail(aur));
          return cons([sym("var"), head(r)], tail(r));
        })()
    );
    const rur = xaAirH2lEmitFresh("i64", "l.sar", [head(aur), head(sr)], tail(sr));
    const rr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(rur)], [sym("imm-i"), 3n]], tail(rur));
    return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(rr)]], t0Attrs, tail(rr));
  } else {
    return xaAirH2lEmitFxDivmod(al_equal(op, "h.fx.div"), waOp, wbOp, aConst, bConst, dst, attrs, st1);
  }
}

/**
 * Generic arithmetic (h.add / h.sub / h.mul) and comparisons (h.lt / h.le / h.gt / h.ge / h.num.eq)
 * Map generic `h.add`/`h.sub`/`h.mul` to `(overflow-l-op runtime-fallback is-mul)` descriptors.
 */
export function xaAirH2lGenArithInfo(op: unknown): unknown {
  if (al_equal(op, "h.add")) {
    return ["l.add.ovf", "rt_add2", null];
  } else if (al_equal(op, "h.sub")) {
    return ["l.sub.ovf", "rt_sub2", null];
  } else if (al_equal(op, "h.mul")) {
    return ["l.mul.ovf", "rt_mul2", true];
  } else {
    return null;
  }
}

/**
 * Like xa-air-h2l-gen-arith-info, but a later step of a direct n-ary fold (`(attr vfold t)`) falls back to the
 * rt_*2_fold routine, which raises the f64-fold diagnostic when the accumulator is f64 and the operand is not.
 */
export function xaAirH2lGenArithInfoAttrs(op: unknown, attrs: unknown): unknown {
  if ((!(al_truthy(xaAirVHasAttrP(attrs, "vfold"))))) {
    return xaAirH2lGenArithInfo(op);
  } else if (al_equal(op, "h.add")) {
    return ["l.add.ovf", "rt_add2_fold", null];
  } else if (al_equal(op, "h.sub")) {
    return ["l.sub.ovf", "rt_sub2_fold", null];
  } else if (al_equal(op, "h.mul")) {
    return ["l.mul.ovf", "rt_mul2_fold", true];
  } else {
    return null;
  }
}

/** Map generic numeric comparisons (`h.lt`/`le`/`gt`/`ge`/`h.num.eq`) to `(l-cmp-op runtime-fallback)` descriptors. */
export function xaAirH2lGenCmpInfo(op: unknown): unknown {
  if (al_equal(op, "h.lt")) {
    return ["l.lt", "rt_b_lt"];
  } else if (al_equal(op, "h.le")) {
    return ["l.le", "rt_b_le"];
  } else if (al_equal(op, "h.gt")) {
    return ["l.gt", "rt_b_gt"];
  } else if (al_equal(op, "h.ge")) {
    return ["l.ge", "rt_b_ge"];
  } else if (al_equal(op, "h.num.eq")) {
    return ["l.eq", "rt_b_num_eq"];
  } else {
    return null;
  }
}

/**
 * True when a generic `h.mul` fast path by fixnum constant `c` must untag its variable operand `w-op` first. The
 * tagged word times the untagged `c` is tag-correct only for a proven fixnum, and a fact-trusted operand (`trusted`:
 * no tag check was emitted, as for a typed call result or a closed-world `def-` parameter) carries no proof that
 * alien-ir-verify can see, so its product would be raw (R1) whenever it stays live across a GC call.
 */
export function xaAirH2lMulUntagP(wOp: unknown, c: unknown, trusted: unknown): unknown {
  return (
    al_truthy(trusted)
      ? (al_eq(head(wOp), sym("var")) && al_bool((!(al_mod(c, 8n) === 0n))))
      : null
  );
}

/**
 * Emit the fixnum fast-path overflow-checked arithmetic op (`l.add/sub/mul.ovf`) branching to the slow
 * path on signed overflow. A constant multiplier against a fact-trusted operand (xa-air-h2l-mul-untag-p) multiplies
 * `(w >> 3)` by the tagged constant `8c` like the variable-multiplier path: the same product and overflow flag for
 * every fixnum `w`, with the low 3 bits zero whatever `w` holds, so the result is a fixnum word by construction.
 */
export function xaAirH2lEmitGenArithBody(ovfOp: unknown, isMul: unknown, waOp: unknown, wbOp: unknown, aConst: unknown, bConst: unknown, trusted: unknown, oblk: unknown, sblk: unknown, src: unknown, st: unknown): unknown {
  const lr = ((!al_truthy(isMul)) ? [waOp, wbOp, st] : (((!(aConst === null)) && al_truthy(xaAirH2lMulUntagP(wbOp, tail(aConst), trusted))) ? (() => {
    const sr = xaAirH2lEmitFresh("i64", "l.sar", [wbOp, [sym("imm-i"), 3n]], st);
    return [[sym("imm-i"), (tail(aConst) * 8n)], [sym("var"), head(sr)], tail(sr)];
  })() : ((!(aConst === null)) ? [[sym("imm-i"), tail(aConst)], wbOp, st] : (((!(bConst === null)) && al_truthy(xaAirH2lMulUntagP(waOp, tail(bConst), trusted))) ? (() => {
    const sr = xaAirH2lEmitFresh("i64", "l.sar", [waOp, [sym("imm-i"), 3n]], st);
    return [[sym("var"), head(sr)], [sym("imm-i"), (tail(bConst) * 8n)], tail(sr)];
  })() : ((!(bConst === null)) ? [waOp, [sym("imm-i"), tail(bConst)], st] : (() => {
    const sr = xaAirH2lEmitFresh("i64", "l.sar", [waOp, [sym("imm-i"), 3n]], st);
    return [[sym("var"), head(sr)], wbOp, tail(sr)];
  })())))));
  const lhs = nth(0n, lr);
  const rhs = nth(1n, lr);
  const st1 = nth(2n, lr);
  const rwr = xaAirH2lFreshVal(st1);
  const rw = head(rwr);
  const ovfr = xaAirH2lFreshVal(tail(rwr));
  const ovf = head(ovfr);
  const __th_1 = xaAirH2lEmit([[rw, "i64"], [ovf, "b1"]], ovfOp, [lhs, rhs], null, tail(ovfr));
  const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(ovf, sblk, null, oblk, null, src), __th_1);
  return cons(rw, __th_2);
}

/**
 * Lower generic `h.add`/`h.sub`/`h.mul` into an inline fixnum fast path with overflow check and cold
 * runtime fallback (`rt_add2`/`sub2`/`mul2`). A product of two variables passes its operands swapped when only the
 * first has a visible tag witness (xa-air-h2l-mul-untag-b-p), so the body untags the other one.
 */
export function xaAirH2lEmitGenArith(info: unknown, aOp: unknown, bOp: unknown, dst: unknown, aFix: unknown, bFix: unknown, aConst: unknown, bConst: unknown, st: unknown): unknown {
  const ovfOp = nth(0n, info);
  const rtLbl = nth(1n, info);
  const isMul = nth(2n, info);
  const src = xaAirH2lStSrc(st);
  const ar = xaAirH2lFxUnbox(aOp, aConst, st);
  const waOp = head(ar);
  const br = xaAirH2lFxUnbox(bOp, bConst, tail(ar));
  const wbOp = head(br);
  const cr = xaAirH2lFxTagCond(waOp, wbOp, aFix, bFix, tail(br));
  const okV = head(cr);
  const st1 = tail(cr);
  const bro = xaAirH2lFreshBlk(st1);
  const oblk = head(bro);
  const brs = xaAirH2lFreshBlk(tail(bro));
  const sblk = head(brs);
  const brj = xaAirH2lFreshBlk(tail(brs));
  const jblk = head(brj);
  const st2 = (
    (okV === null)
      ? tail(brj)
      : (() => {
        const brf = xaAirH2lFreshBlk(tail(brj));
        const fblk = head(brf);
        const s0 = xaAirH2lCloseBlk(xaAirH2lBrTerm(okV, fblk, null, sblk, null, src), tail(brf));
        return xaAirH2lOpenBlk(fblk, null, null, s0);
      })()
  );
  const sw = (
    al_truthy(isMul)
      ? (
        (aConst === null)
          ? ((bConst === null) ? xaAirH2lMulUntagBP(aOp, bOp, aFix, bFix, st2) : null)
          : null
      )
      : null
  );
  const bdr = xaAirH2lEmitGenArithBody(ovfOp, isMul, (al_truthy(sw) ? wbOp : waOp), (al_truthy(sw) ? waOp : wbOp), aConst, bConst, al_bool((okV === null)), oblk, sblk, src, st2);
  const rw = head(bdr);
  const st5 = tail(bdr);
  const st6 = xaAirH2lOpenBlk(oblk, null, null, st5);
  const fvr = xaAirH2lEmitFreshAttrs("val", "l.fix.word", [[sym("var"), rw]], [["tag0", true]], st6);
  const st7 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fvr)], src), tail(fvr));
  const st8 = xaAirH2lOpenBlk(sblk, null, ["cold"], st7);
  const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), rtLbl], aOp, bOp], st8);
  const st9 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(svr)], src), tail(svr));
  return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st9);
}

/**
 * Lower generic numeric comparisons into an inline fixnum comparison fast path with cold runtime
 * fallback for bignums/f64.
 */
export function xaAirH2lEmitGenCmp(info: unknown, aOp: unknown, bOp: unknown, dst: unknown, aFix: unknown, bFix: unknown, aConst: unknown, bConst: unknown, st: unknown): unknown {
  const lcmp = nth(0n, info);
  const rtLbl = nth(1n, info);
  const src = xaAirH2lStSrc(st);
  const ar = xaAirH2lFxUnbox(aOp, aConst, st);
  const waOp = head(ar);
  const br = xaAirH2lFxUnbox(bOp, bConst, tail(ar));
  const wbOp = head(br);
  const cr = xaAirH2lFxTagCond(waOp, wbOp, aFix, bFix, tail(br));
  const okV = head(cr);
  const st1 = tail(cr);
  if ((okV === null)) {
    return xaAirH2lEmitDst(dst, "b1", lcmp, [waOp, wbOp], null, st1);
  } else {
    const brf = xaAirH2lFreshBlk(st1);
    const fblk = head(brf);
    const brs = xaAirH2lFreshBlk(tail(brf));
    const sblk = head(brs);
    const brj = xaAirH2lFreshBlk(tail(brs));
    const jblk = head(brj);
    const st2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(okV, fblk, null, sblk, null, src), tail(brj));
    const st3 = xaAirH2lOpenBlk(fblk, null, null, st2);
    const fcr = xaAirH2lEmitFresh("b1", lcmp, [waOp, wbOp], st3);
    const st4 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fcr)], src), tail(fcr));
    const st5 = xaAirH2lOpenBlk(sblk, null, ["cold"], st4);
    const srr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), rtLbl], aOp, bOp], st5);
    const swr = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), head(srr)]], tail(srr));
    const scr = xaAirH2lEmitFresh("b1", "l.ne", [[sym("var"), head(swr)], [sym("imm-i"), 7n]], tail(swr));
    const st6 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(scr)], src), tail(scr));
    return xaAirH2lOpenBlk(jblk, [[dst, "b1", null]], null, st6);
  }
}

/**
 * Emit the chained fast-path guards (fixnum tags, non-zero divisor, and `INT_MIN / -1` overflow) routing
 * edge cases to the runtime fallback.
 */
export function xaAirH2lEmitGenDivmodGuards(waOp: unknown, wbOp: unknown, aFix: unknown, bFix: unknown, aConst: unknown, nb: unknown, needTag: unknown, needNz: unknown, needOvf: unknown, fblk: unknown, sblk: unknown, src: unknown, st: unknown): unknown {
  const st1 = (
    (!al_truthy(needTag))
      ? st
      : (() => {
        const cr = xaAirH2lFxTagCond(waOp, wbOp, aFix, bFix, st);
        const okV = head(cr);
        if ((al_truthy(needNz) || al_truthy(needOvf))) {
          const br = xaAirH2lFreshBlk(tail(cr));
          const nxblk = head(br);
          const s0 = xaAirH2lCloseBlk(xaAirH2lBrTerm(okV, nxblk, null, sblk, null, src), tail(br));
          return xaAirH2lOpenBlk(nxblk, null, null, s0);
        } else {
          return xaAirH2lCloseBlk(xaAirH2lBrTerm(okV, fblk, null, sblk, null, src), tail(cr));
        }
      })()
  );
  const st2 = (
    (!al_truthy(needNz))
      ? st1
      : (() => {
        const nzr = xaAirH2lEmitFresh("b1", "l.ne", [wbOp, [sym("imm-i"), 0n]], st1);
        if (al_truthy(needOvf)) {
          const br = xaAirH2lFreshBlk(tail(nzr));
          const ovblk = head(br);
          const s0 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(nzr), ovblk, null, sblk, null, src), tail(br));
          return xaAirH2lOpenBlk(ovblk, null, null, s0);
        } else {
          return xaAirH2lCloseBlk(xaAirH2lBrTerm(head(nzr), fblk, null, sblk, null, src), tail(nzr));
        }
      })()
  );
  if ((!al_truthy(needOvf))) {
    return st2;
  } else if (((!(nb === null)) && (nb === -1n))) {
    const nminr = xaAirH2lEmitFresh("b1", "l.ne", [waOp, [sym("imm-i"), -9223372036854775808n]], st2);
    return xaAirH2lCloseBlk(xaAirH2lBrTerm(head(nminr), fblk, null, sblk, null, src), tail(nminr));
  } else {
    const ism1r = xaAirH2lEmitFresh("b1", "l.eq", [wbOp, [sym("imm-i"), -8n]], st2);
    const brm = xaAirH2lFreshBlk(tail(ism1r));
    const m1blk = head(brm);
    const s0 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ism1r), m1blk, null, fblk, null, src), tail(brm));
    const s1 = xaAirH2lOpenBlk(m1blk, null, ["cold"], s0);
    const nminr = xaAirH2lEmitFresh("b1", "l.ne", [waOp, [sym("imm-i"), -9223372036854775808n]], s1);
    return xaAirH2lCloseBlk(xaAirH2lBrTerm(head(nminr), fblk, null, sblk, null, src), tail(nminr));
  }
}

/**
 * Lower generic `h.div`/`h.mod` using power-of-two or floored fixnum fast paths with cold
 * `rt_div2`/`rt_mod2` fallback for bignums, zero, or overflow.
 */
export function xaAirH2lEmitGenDivmod(isDiv: unknown, aOp: unknown, bOp: unknown, dst: unknown, aFix: unknown, bFix: unknown, aConst: unknown, bConst: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const rtLbl = (al_truthy(isDiv) ? "rt_div2" : "rt_mod2");
  const nb = ((bConst === null) ? null : tail(bConst));
  const p2k = ((nb === null) ? -1n : xaAirH2lPow2Exp(nb));
  const isPow2Fast = ((p2k >= 1n) ? (al_truthy(isDiv) ? isDiv : al_bool((p2k <= 28n))) : null);
  if (((!(nb === null)) && (nb === 0n))) {
    return xaAirH2lEmitDst(dst, "val", "call.rt", [[sym("imm-sym"), rtLbl], aOp, bOp], null, st);
  } else if (al_truthy(isPow2Fast)) {
    const ar = xaAirH2lFxUnbox(aOp, aConst, st);
    const waOp = head(ar);
    const st1 = tail(ar);
    if (al_truthy(aFix)) {
      return xaAirH2lEmitPow2DivmodBody(isDiv, waOp, p2k, dst, null, st1);
    } else {
      const andr = xaAirH2lEmitFresh("i64", "l.and", [waOp, [sym("imm-i"), 7n]], st1);
      const fxr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(andr)], [sym("imm-i"), 0n]], tail(andr));
      const brf = xaAirH2lFreshBlk(tail(fxr));
      const fblk = head(brf);
      const brs = xaAirH2lFreshBlk(tail(brf));
      const sblk = head(brs);
      const brj = xaAirH2lFreshBlk(tail(brs));
      const jblk = head(brj);
      const st2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(fxr), fblk, null, sblk, null, src), tail(brj));
      const st3 = xaAirH2lOpenBlk(fblk, null, null, st2);
      const rr = xaAirH2lEmitPow2DivmodBody(isDiv, waOp, p2k, null, null, st3);
      const st4 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(rr)], src), tail(rr));
      const st5 = xaAirH2lOpenBlk(sblk, null, ["cold"], st4);
      const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), rtLbl], aOp, bOp], st5);
      const st6 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(svr)], src), tail(svr));
      return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st6);
    }
  } else {
    const ar = xaAirH2lFxUnbox(aOp, aConst, st);
    const waOp = head(ar);
    const br = xaAirH2lFxUnbox(bOp, bConst, tail(ar));
    const wbOp = head(br);
    const st1 = tail(br);
    const needTag = al_bool((!(al_truthy(aFix) && al_truthy(bFix))));
    const needNz = al_bool((nb === null));
    const needOvf = (
      (al_bool((nb === null)) || al_bool((nb === -1n))) &&
      (al_bool((aConst === null)) || al_bool((tail(aConst) === -1152921504606846976n)))
    );
    if (((!al_truthy(needTag)) && (!al_truthy(needNz)) && (!al_truthy(needOvf)))) {
      return xaAirH2lEmitFlooredDivmodBody(isDiv, waOp, wbOp, aConst, bConst, dst, null, st1);
    } else {
      const brf = xaAirH2lFreshBlk(st1);
      const fblk = head(brf);
      const brs = xaAirH2lFreshBlk(tail(brf));
      const sblk = head(brs);
      const brj = xaAirH2lFreshBlk(tail(brs));
      const jblk = head(brj);
      const st2 = xaAirH2lEmitGenDivmodGuards(waOp, wbOp, aFix, bFix, aConst, nb, needTag, needNz, needOvf, fblk, sblk, src, tail(brj));
      const st3 = xaAirH2lOpenBlk(fblk, null, null, st2);
      const rr = xaAirH2lEmitFlooredDivmodBody(isDiv, waOp, wbOp, aConst, bConst, null, null, st3);
      const st4 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(rr)], src), tail(rr));
      const st5 = xaAirH2lOpenBlk(sblk, null, ["cold"], st4);
      const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), rtLbl], aOp, bOp], st5);
      const st6 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(svr)], src), tail(svr));
      return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st6);
    }
  }
}

/** True when terminator `tm` is a B3 cold-sink terminator (`trap`, `unreachable`, or audited `tailcall.rt`). */
export function xaAirH2lB3SinkTermP(tm: unknown): unknown {
  const top = al_str(xaAirTermOp(tm));
  const targs = xaAirTermArgs(tm);
  if ((al_equal(top, "trap") || al_equal(top, "unreachable"))) {
    return true;
  } else if ((al_equal(top, "tailcall.rt") &&
    pairp(targs) &&
    al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")))) {
    return xaAirDualB3SinkP(al_str(xaAirVOpArg1(head(targs))));
  } else {
    return null;
  }
}

/** Emit AIR-L `call.rt rt_f64_box` immediately before each audited B3 sink operand whose var is mapped in `f64map`. */
export function xaAirH2lB3BoxArgsL(args: unknown, f64map: unknown, st: unknown, pre: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return [pre, reverse(acc), st];
  } else {
    const op = head(args);
    if ((al_eq(xaAirVOpTag(op), sym("var")) && f64map.has(xaAirVOpArg1(op)))) {
      const rawv = (f64map.get(xaAirVOpArg1(op)) ?? null);
      const fr = xaAirH2lFreshVal(st);
      const bnm = head(fr);
      const bins = xaAirMkInst(
        [[bnm, "val"]],
        "call.rt",
        [[sym("imm-sym"), "rt_f64_box"], [sym("var"), rawv]],
        null,
        null,
        null
      );
      return xaAirH2lB3BoxArgsL(tail(args), f64map, tail(fr), cons(bins, pre), cons([sym("var"), bnm], acc));
    } else {
      return xaAirH2lB3BoxArgsL(tail(args), f64map, st, pre, cons(op, acc));
    }
  }
}

/** Rewrite an AIR-L instruction list `insts` in a cold B3 sink block, placing `rt_f64_box` directly before audited sinks. */
export function xaAirH2lB3RwInstsL(insts: unknown, f64map: unknown, st: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return cons(reverse(acc), st);
  } else {
    const ins = head(insts);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const isSink = (
      al_equal(op, "call.rt")
        ? (
          pairp(args)
            ? (
              al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))
                ? xaAirDualB3SinkP(al_str(xaAirVOpArg1(head(args))))
                : null
            )
            : null
        )
        : null
    );
    if ((!al_truthy(isSink))) {
      return xaAirH2lB3RwInstsL(tail(insts), f64map, st, cons(ins, acc));
    } else {
      const br = xaAirH2lB3BoxArgsL(tail(args), f64map, st, null, null);
      const nins = xaAirMkInst(
        xaAirInstDsts(ins),
        xaAirInstOp(ins),
        cons(head(args), nth(1n, br)),
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      const acc1 = ((nth(0n, br) === null) ? acc : xaAppendFast(nth(0n, br), acc));
      return xaAirH2lB3RwInstsL(tail(insts), f64map, nth(2n, br), cons(nins, acc1));
    }
  }
}

/** Materialize AIR-L `rt_f64_box` directly before audited B3 sink instructions/terminators in a cold block. */
export function xaAirH2lB3BoxAtSinkL(insts: unknown, tm: unknown, f64map: unknown, st: unknown): unknown {
  const ir = xaAirH2lB3RwInstsL(insts, f64map, st, null);
  const top = al_str(xaAirTermOp(tm));
  const targs = xaAirTermArgs(tm);
  const isTsink = al_or(
    (
      al_equal(top, "tailcall.rt")
        ? (
          pairp(targs)
            ? (
              al_eq(xaAirVOpTag(head(targs)), sym("imm-sym"))
                ? xaAirDualB3SinkP(al_str(xaAirVOpArg1(head(targs))))
                : null
            )
            : null
        )
        : null
    ),
    () => (al_equal(top, "trap") && (pairp(targs) && pairp(tail(targs))))
  );
  if ((!al_truthy(isTsink))) {
    return [head(ir), tm, tail(ir)];
  } else {
    const br = xaAirH2lB3BoxArgsL(tail(targs), f64map, tail(ir), null, null);
    const ntm = xaAirMkTerm(xaAirTermOp(tm), cons(head(targs), nth(1n, br)), xaAirTermSrc(tm), xaAirTermAttrs(tm));
    const ninsts = ((nth(0n, br) === null) ? head(ir) : xaAppendFast(head(ir), reverse(nth(0n, br))));
    return [ninsts, ntm, nth(2n, br)];
  }
}

/** True when block `blk` is a cold block ending in `trap`, `unreachable`, or a `tailcall.rt` to an audited B3 sink. */
export function xaAirH2lB3SinkBlkP(blk: unknown): unknown {
  return (
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"))
      ? xaAirH2lB3SinkTermP(xaAirBlkTerm(blk))
      : null
  );
}

/** Emit `h.f64.box` immediately before each audited B3 sink operand in `args` whose var is in `f64-set`. */
export function xaAirH2lB3BoxArgs(args: unknown, f64Set: unknown, uid: unknown, pre: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return [pre, reverse(acc), uid];
  } else {
    const op = head(args);
    if ((al_eq(xaAirVOpTag(op), sym("var")) && f64Set.has(xaAirVOpArg1(op)))) {
      const bnm = ("__b3_box_" + al_str(uid));
      const bins = xaAirMkInst([[bnm, "val"]], "h.f64.box", [op], null, null, null);
      return xaAirH2lB3BoxArgs(tail(args), f64Set, al_wrap((uid + 1n)), cons(bins, pre), cons([sym("var"), bnm], acc));
    } else {
      return xaAirH2lB3BoxArgs(tail(args), f64Set, uid, pre, cons(op, acc));
    }
  }
}

/** Rewrite instructions of cold sink block `insts` to materialize `h.f64.box` directly before audited `call.rt` sinks. */
export function xaAirH2lB3RwInsts(insts: unknown, i: unknown, n: unknown, f64Set: unknown, uid: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirListToVec(reverse(acc)), uid);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const isSink = (
      al_equal(op, "call.rt")
        ? (
          pairp(args)
            ? (
              al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))
                ? xaAirDualB3SinkP(al_str(xaAirVOpArg1(head(args))))
                : null
            )
            : null
        )
        : null
    );
    if ((!al_truthy(isSink))) {
      return xaAirH2lB3RwInsts(insts, al_wrap((i + 1n)), n, f64Set, uid, cons(ins, acc));
    } else {
      const br = xaAirH2lB3BoxArgs(tail(args), f64Set, uid, null, null);
      const nins = xaAirMkInst(
        xaAirInstDsts(ins),
        xaAirInstOp(ins),
        cons(head(args), nth(1n, br)),
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      const acc1 = ((nth(0n, br) === null) ? acc : xaAppendFast(nth(0n, br), acc));
      return xaAirH2lB3RwInsts(insts, al_wrap((i + 1n)), n, f64Set, nth(2n, br), cons(nins, acc1));
    }
  }
}

/** Materialize `h.f64.box` immediately before each audited B3 sink use in cold block `blk` (never lifted to block entry). */
export function xaAirH2lB3BoxAtSink(blk: unknown, f64Set: unknown): unknown {
  if ((!al_truthy(xaAirH2lB3SinkBlkP(blk)))) {
    return blk;
  } else {
    const insts = xaAirBlkInsts(blk);
    const ir = xaAirH2lB3RwInsts(insts, 0n, al_len(insts), f64Set, 0n, null);
    const tm = xaAirBlkTerm(blk);
    const top = al_str(xaAirTermOp(tm));
    const targs = xaAirTermArgs(tm);
    const isTsink = (
      al_equal(top, "tailcall.rt")
        ? (
          pairp(targs)
            ? (
              al_eq(xaAirVOpTag(head(targs)), sym("imm-sym"))
                ? xaAirDualB3SinkP(al_str(xaAirVOpArg1(head(targs))))
                : null
            )
            : null
        )
        : null
    );
    if ((!al_truthy(isTsink))) {
      return xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        head(ir),
        tm,
        xaAirBlkAttrs(blk)
      );
    } else {
      const br = xaAirH2lB3BoxArgs(tail(targs), f64Set, tail(ir), null, null);
      const ntm = xaAirMkTerm(xaAirTermOp(tm), cons(head(targs), nth(1n, br)), xaAirTermSrc(tm), xaAirTermAttrs(tm));
      const ninsts = (
        (nth(0n, br) === null)
          ? head(ir)
          : xaAirListToVec(xaAppendFast(xaAirW13bVecToList(head(ir), 0n, al_len(head(ir)), null), reverse(nth(0n, br))))
      );
      return xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), xaAirBlkParams(blk), ninsts, ntm, xaAirBlkAttrs(blk));
    }
  }
}

/** True when `l.load` instruction `d` reads root `r` at an immediate offset. */
export function xaAirWproofLoadOfP(fi: unknown, d: unknown, r: unknown): unknown {
  const as = xaAirInstArgs(d);
  return (
    al_equal(al_str(xaAirInstOp(d)), "l.load") &&
    (
      al_bool((xaListLen(as) === 3n)) &&
      (
        al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
        al_equal(xaAirH2lVsRoot(nth(1n, as), al_vec_ref(fi, 3n)), r)
      )
    )
  );
}

/**
 * Atoms on root `r` that dominating guard success edges establish at the site before instruction `i` of block `b`:
 * walking `b`'s dominator chain, every block entered only through the true edge of a guard whose witness origins
 * reach the site kill-free.
 */
export function xaAirWproofGuardAtoms(fi: unknown, lvl: unknown, r: unknown, c: unknown, b: unknown, i: unknown, steps: unknown, acc: unknown): unknown {
  if (((!numberp(c)) || (c < 0n) || (steps <= 0n))) {
    return acc;
  } else {
    const ps = ((al_vec_ref(fi, 5n)).get(c) ?? null);
    const p = ((pairp(ps) && (tail(ps) === null)) ? head(ps) : -1n);
    const term = ((p < 0n) ? null : xaAirBlkTerm(al_vec_ref(al_vec_ref(fi, 1n), p)));
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    const tr = (
      ((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "br"))
        ? xaAirWproofEdgeTruth(targs, xaAirBlkName(al_vec_ref(al_vec_ref(fi, 1n), c)))
        : null
    );
    const as = (al_eq(tr, true) ? xaAirWproofCondAtoms(fi, nth(0n, targs), r, true) : null);
    const ok = (pairp(as) ? xaAirWproofOpsKfP(fi, lvl, [nth(0n, targs)], b, i) : null);
    const d = ((al_vec_ref(fi, 7n)).get(c) ?? null);
    return xaAirWproofGuardAtoms(fi, lvl, r, (((c === 0n) || (d === null) || (d === c)) ? -1n : d), b, i, al_wrap((steps - 1n)), (al_truthy(ok) ? xaAirWproofAtomsUnion(acc, as) : acc));
  }
}

/**
 * Facts `acc` plus, for each argument root of `roots` (position `j` on), its raw `shape` atom set: the W1 atoms of a
 * constructor that reaches the site kill-free and the W2 guard atoms, kept when they name a struct symbol.
 */
export function xaAirWproofShapeRaw(fi: unknown, roots: unknown, lvl: unknown, b: unknown, i: unknown, j: unknown, acc: unknown): unknown {
  if ((roots === null)) {
    return acc;
  } else {
    const r = head(roots);
    const oa = (stringp(r) ? xaAirWproofObjAtoms(fi, r) : null);
    const w1 = ((pairp(oa) && al_truthy(xaAirWproofOpsKfP(fi, lvl, [[sym("var"), r]], b, i))) ? oa : null);
    const as = (stringp(r) ? xaAirWproofGuardAtoms(fi, lvl, r, b, b, i, 64n, w1) : null);
    return xaAirWproofShapeRaw(fi, tail(roots), lvl, b, i, al_wrap((j + 1n)), (
      stringp(xaAirWproofAtomTail(as, "w:"))
        ? cons(cons(j, cons("shape", cons("*", as))), acc)
        : acc
    ));
  }
}

/**
 * `shape` facts of `needs` (`(J . ("shape" S ATOM ...))`) whose atoms one `shape` fact of `have` at the same position
 * contains, consed onto `acc`.
 */
export function xaAirWproofShapeUp(needs: unknown, have: unknown, acc: unknown): unknown {
  if ((needs === null)) {
    return acc;
  } else if ((al_truthy(xaAirWproofShapeP(tail(head(needs)))) &&
    al_truthy(xaAirWproofHasAtomsP(head(needs), have)))) {
    return xaAirWproofShapeUp(tail(needs), have, cons(head(needs), acc));
  } else {
    return xaAirWproofShapeUp(tail(needs), have, acc);
  }
}

/** True when a `shape` fact of `have` at the position of `nd` contains every atom of `nd`. */
export function xaAirWproofHasAtomsP(nd: unknown, have: unknown): unknown {
  if ((have === null)) {
    return null;
  } else if ((pairp(head(have)) &&
    al_equal(head(head(have)), head(nd)) &&
    al_truthy(xaAirWproofShapeP(tail(head(have)))) &&
    al_truthy(xaAirWproofAtomsSubP(tail(tail(tail(nd))), tail(tail(tail(head(have)))))))) {
    return true;
  } else {
    return xaAirWproofHasAtomsP(nd, tail(have));
  }
}

/**
 * True when AIR-H function `fn` loads a struct symbol constant (`h.const (sym __struct_...)`), the only functions
 * whose guards can need a `shape` fact.
 */
export function xaAirWproofStructFnP(fn: unknown): unknown {
  return xaAirWproofStructBlksP(xaAirFnBlocks(fn), 0n);
}

/** Scan of blocks `b..` for xa-air-wproof-struct-fn-p. */
export function xaAirWproofStructBlksP(blocks: unknown, b: unknown): unknown {
  if ((b >= al_len(blocks))) {
    return null;
  } else if (al_truthy(xaAirWproofStructInstsP(xaAirBlkInsts(al_vec_ref(blocks, b)), 0n))) {
    return true;
  } else {
    return xaAirWproofStructBlksP(blocks, al_wrap((b + 1n)));
  }
}

/** Scan of instructions `i..` for a struct symbol constant. */
export function xaAirWproofStructInstsP(insts: unknown, i: unknown): unknown {
  if ((i >= al_len(insts))) {
    return null;
  } else if (al_truthy((() => {
    const x = al_vec_ref(insts, i);
    const a = head(xaAirInstArgs(x));
    return (
      al_equal(al_str(xaAirInstOp(x)), "h.const")
        ? (
          al_eq(xaAirVOpTag(a), sym("imm-sym"))
            ? stringEqAt(al_str(xaAirVOpArg1(a)), 0n, "__struct_")
            : null
        )
        : null
    );
  })())) {
    return true;
  } else {
    return xaAirWproofStructInstsP(insts, al_wrap((i + 1n)));
  }
}

/** Map from each function of `fns` whose struct guards test a parameter to its `shape` needs. */
export function xaAirWproofNeedsMap(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const ns = (al_truthy(xaAirWproofStructFnP(head(fns))) ? xaAirWproofShapeNeeds(head(fns)) : null);
    return xaAirWproofNeedsMap(tail(fns), ((ns === null) ? acc : mapPut(acc, xaAirFnName(head(fns)), ns)));
  }
}

/**
 * `shape` facts `(J . ("shape" S ATOM ...))` the struct guards of AIR-H function `fn` test on its parameters: per
 * parameter, the atoms of every guard branch the entry reaches kill-free, when they include a struct symbol word.
 */
export function xaAirWproofShapeNeeds(fn: unknown): unknown {
  return xaAirWproofNeedsPs(xaAirWproofHInfo(fn), xaAirFnParams(fn), 0n, null);
}

/** Needs of the parameters `ps` (position `j` on). */
export function xaAirWproofNeedsPs(fi: unknown, ps: unknown, j: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const as = xaAirWproofTestedAtoms(fi, xaAirVParamName(head(ps)), 0n, al_len(al_vec_ref(fi, 1n)), null);
    const sy = xaAirWproofAtomSym(as);
    return xaAirWproofNeedsPs(fi, tail(ps), al_wrap((j + 1n)), ((sy === null) ? acc : cons(cons(j, cons("shape", cons(sy, as))), acc)));
  }
}

/** Struct symbol of the first `w:O:s:S` atom of `as` that names a `__struct_` symbol, else nil. */
export function xaAirWproofAtomSym(as: unknown): unknown {
  if ((as === null)) {
    return null;
  } else if ((al_truthy(stringEqAt(head(as), 0n, "w:")) && (stringFind(head(as), ":s:__struct_", 0n) >= 0n))) {
    return al_sub(head(as), al_wrap((stringFind(head(as), ":s:", 0n) + 3n)), al_len(head(as)));
  } else {
    return xaAirWproofAtomSym(tail(as));
  }
}

/** Atoms on root `r` of the `br` guards of blocks `c..nb-1` that the entry reaches kill-free. */
export function xaAirWproofTestedAtoms(fi: unknown, r: unknown, c: unknown, nb: unknown, acc: unknown): unknown {
  if ((c >= nb)) {
    return acc;
  } else {
    const term = xaAirBlkTerm(al_vec_ref(al_vec_ref(fi, 1n), c));
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    const as = (
      ((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "br"))
        ? xaAirWproofCondAtoms(fi, nth(0n, targs), r, null)
        : null
    );
    return xaAirWproofTestedAtoms(fi, r, al_wrap((c + 1n)), nb, (
      (pairp(as) && al_truthy(xaAirWproofKfP(fi, new Map(), 0n, -1n, c, -1n)))
        ? xaAirWproofAtomsUnion(acc, as)
        : acc
    ));
  }
}

/**
 * Shared guard elision (C3), also called by hook B for `__air_lam_<name>_f64`: in an AIR-H `(wproof-body twin ...)`
 * twin, every struct guard whose atoms a kill-free certified `shape` entry fact of the tested parameter contains is
 * folded to its success edge; any other function and a scanned (certificate-free) definition come back unchanged.
 */
export function xaAirLWorkerDropGuards(fn: unknown): unknown {
  const efs = (
    (pairp(fn) && al_eq(head(fn), sym("air-fn")))
      ? xaAirWproofShapeEfs(xaAirWproofTwinFacts(fn), null)
      : null
  );
  if ((efs === null)) {
    return fn;
  } else {
    const fi = xaAirWproofHInfo(fn);
    const r = xaAirWproofFoldBlks(fi, xaAirFnParams(fn), efs, 0n, null, null);
    if ((tail(r) === null)) {
      return fn;
    } else {
      return xaAirMkFn(
        xaAirFnName(fn),
        xaAirFnParams(fn),
        xaAirFnRets(fn),
        xaAirFnEffects(fn),
        xaAirFnCaps(fn),
        xaAirListToVec(head(r)),
        xaAirFnValtbl(fn),
        xaAirFnValord(fn),
        xaAirFnBlkidx(fn),
        xaAirFnAttrs(fn)
      );
    }
  }
}

/** `shape` facts of the entry list `efs`. */
export function xaAirWproofShapeEfs(efs: unknown, acc: unknown): unknown {
  if ((efs === null)) {
    return reverse(acc);
  } else if ((pairp(head(efs)) && al_truthy(xaAirWproofShapeP(tail(head(efs)))))) {
    return xaAirWproofShapeEfs(tail(efs), cons(head(efs), acc));
  } else {
    return xaAirWproofShapeEfs(tail(efs), acc);
  }
}

/** `(blocks . changed)` of blocks `b..` with the certified guard branches folded. */
export function xaAirWproofFoldBlks(fi: unknown, ps: unknown, efs: unknown, b: unknown, acc: unknown, ch: unknown): unknown {
  if ((b >= al_len(al_vec_ref(fi, 1n)))) {
    return cons(reverse(acc), ch);
  } else {
    const blk = al_vec_ref(al_vec_ref(fi, 1n), b);
    const term = xaAirBlkTerm(blk);
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    const fold = (
      (!(term === null))
        ? (
          al_equal(al_str(xaAirTermOp(term)), "br")
            ? (
              (xaListLen(targs) === 3n)
                ? (
                  al_truthy(xaAirWproofFoldP(fi, ps, efs, nth(0n, targs)))
                    ? xaAirWproofKfP(fi, new Map(), 0n, -1n, b, -1n)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    return xaAirWproofFoldBlks(fi, ps, efs, al_wrap((b + 1n)), cons(
      (
        al_truthy(fold)
          ? xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            xaAirWproofDropIs(xaAirBlkInsts(blk), nth(0n, targs), al_vec_ref(fi, 1n)),
            xaAirMkTerm("jump", [nth(1n, targs)], xaAirTermSrc(term), xaAirTermAttrs(term)),
            xaAirBlkAttrs(blk)
          )
          : blk
      ),
      acc
    ), (al_truthy(ch) ? ch : fold));
  }
}

/**
 * Instructions `insts` without the `h.is` that defines the folded condition `c-op` when nothing else of `blocks` uses
 * it (H2L lowers an `h.is` value to branches that the AIR-L cleanup would otherwise keep alive).
 */
export function xaAirWproofDropIs(insts: unknown, cOp: unknown, blocks: unknown): unknown {
  const c = (al_eq(xaAirVOpTag(cOp), sym("var")) ? xaAirVOpArg1(cOp) : null);
  const k = ((c === null) ? -1n : xaAirWproofDstIdx(insts, 0n, c));
  if (((k < 0n) ||
    (!(al_equal(al_str(xaAirInstOp(al_vec_ref(insts, k))), "h.is"))) ||
    (xaAirWproofVarUses(blocks, 0n, c, 0n) > 1n))) {
    return insts;
  } else {
    return xaAirListToVec(xaAirWproofVecDrop(insts, k, 0n, null));
  }
}

/** Elements of `v` from `i` without index `k`, as a list. */
export function xaAirWproofVecDrop(v: unknown, k: unknown, i: unknown, acc: unknown): unknown {
  if ((i >= al_len(v))) {
    return reverse(acc);
  } else if ((i === k)) {
    return xaAirWproofVecDrop(v, k, al_wrap((i + 1n)), acc);
  } else {
    return xaAirWproofVecDrop(v, k, al_wrap((i + 1n)), cons(al_vec_ref(v, i), acc));
  }
}

/** Number of operand occurrences of variable `c` in the instructions and terminators of blocks `b..` (from `n`). */
export function xaAirWproofVarUses(blocks: unknown, b: unknown, c: unknown, n: unknown): unknown {
  if ((b >= al_len(blocks))) {
    return n;
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const ts = ((term === null) ? null : xaAirTermArgs(term));
    return xaAirWproofVarUses(blocks, al_wrap((b + 1n)), c, xaAirWproofTreeUses([ts, xaAirWproofTriplesInsts(xaAirBlkInsts(blk), 0n, null)], c, 100000n, n));
  }
}

/** Occurrences of the operand `(var c)` in the tree worklist `stk` (at most `k` nodes), added to `n`. */
export function xaAirWproofTreeUses(stk: unknown, c: unknown, k: unknown, n: unknown): unknown {
  if (((stk === null) || (k <= 0n))) {
    return n;
  } else if ((pairp(head(stk)) &&
    al_eq(head(head(stk)), sym("var")) &&
    pairp(tail(head(stk))) &&
    al_equal(nth(1n, head(stk)), c))) {
    return xaAirWproofTreeUses(tail(stk), c, al_wrap((k - 1n)), al_wrap((n + 1n)));
  } else if (pairp(head(stk))) {
    return xaAirWproofTreeUses(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), c, al_wrap((k - 1n)), n);
  } else {
    return xaAirWproofTreeUses(tail(stk), c, al_wrap((k - 1n)), n);
  }
}

/** True when condition `c-op` tests atoms of one entry parameter that its `shape` fact of `efs` contains. */
export function xaAirWproofFoldP(fi: unknown, ps: unknown, efs: unknown, cOp: unknown): unknown {
  if ((efs === null)) {
    return null;
  } else if (al_truthy((() => {
    const j = head(head(efs));
    const as = ((j < xaListLen(ps)) ? xaAirWproofCondAtoms(fi, cOp, xaAirVParamName(nth(j, ps)), null) : null);
    return (pairp(as) ? xaAirWproofAtomsSubP(as, tail(tail(tail(head(efs))))) : null);
  })())) {
    return true;
  } else {
    return xaAirWproofFoldP(fi, ps, tail(efs), cOp);
  }
}

/**
 * True when the AST worklist `stk` holds both a length read (`len`, `vec-len`, `*-vec-len`) and a W1/W2 source
 * (`=`, `*-vec-make`), the shape of every site the certifier can accept.
 */
export function xaAirWproofAstScan(stk: unknown, l: unknown, w: unknown, steps: unknown): unknown {
  if ((al_truthy(l) && al_truthy(w))) {
    return true;
  } else if (((stk === null) || (steps <= 0n))) {
    return null;
  } else if (pairp(head(stk))) {
    return xaAirWproofAstScan(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), l, w, al_wrap((steps - 1n)));
  } else if ((symbolp(head(stk)) && (!(head(stk) === null)))) {
    const s = symbolToString(head(stk));
    return xaAirWproofAstScan(tail(stk), (
      al_truthy(l)
        ? l
        : (al_equal(s, "len") ? true : (al_equal(s, "vec-len") ? true : xaAirWproofEndsP(s, "-vec-len")))
    ), (al_truthy(w) ? w : (al_equal(s, "=") ? true : xaAirWproofEndsP(s, "-vec-make"))), al_wrap((steps - 1n)));
  } else {
    return xaAirWproofAstScan(tail(stk), l, w, al_wrap((steps - 1n)));
  }
}

/** True when the AST worklist `stk` calls a struct constructor (a `make-*` symbol), the W1 source of a `shape` fact. */
export function xaAirWproofAstMkP(stk: unknown, steps: unknown): unknown {
  if (((stk === null) || (steps <= 0n))) {
    return null;
  } else if (pairp(head(stk))) {
    return xaAirWproofAstMkP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), al_wrap((steps - 1n)));
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    al_truthy(stringEqAt(symbolToString(head(stk)), 0n, "make-")))) {
    return true;
  } else {
    return xaAirWproofAstMkP(tail(stk), al_wrap((steps - 1n)));
  }
}

/** True when string `s` ends with `sfx`. */
export function xaAirWproofEndsP(s: unknown, sfx: unknown): unknown {
  return ((al_len(s) >= al_len(sfx)) ? stringEqAt(s, al_wrap((al_len(s) - al_len(sfx))), sfx) : null);
}

/**
 * True when some definition named in `names` has a body the scan accepts, or calls a struct constructor (`make-*`,
 * a `shape` W1 source).
 */
export function xaAirWproofAstDefsP(names: unknown, funs: unknown): unknown {
  if ((names === null)) {
    return null;
  } else {
    const h = xaSbGet(head(names), funs);
    if ((pairp(h) &&
      pairp(tail(h)) &&
      (al_truthy(xaAirWproofAstScan([nth(3n, tail(h))], null, null, 200000n)) ||
        al_truthy(xaAirWproofAstMkP([nth(3n, tail(h))], 200000n))))) {
      return true;
    } else {
      return xaAirWproofAstDefsP(tail(names), funs);
    }
  }
}

/**
 * Sound over-approximation of "may carry W13-C proposals" that keeps certificate-blind chunk-local workers off: an
 * `-O2` module (twins are `loop-opt` kernels only) with an inter-procedural `bcetbl`, or a definition that both reads
 * a length and compares or constructs one. A false answer can only lose the optimization, never fold a guard.
 */
export function xaAirWproofModuleProposalsP(cmod: unknown): unknown {
  return (
    al_truthy(xaCmodO2P(cmod))
      ? (
        (!(xaLintblBce(xaCmodLintbl(cmod)) === null))
          ? true
          : xaAirWproofAstDefsP(xaCmodXcmfunord(cmod), xaCmodXcmfuns(cmod))
      )
      : null
  );
}

/** In-place `!map` predecessor accumulator matching `xa-air-v-add-preds` semantics with zero HAMT node copies. */
/** @unique predsM: !map, -> !map */
export function xaAirOptAddPredsU(b: bigint, succs: unknown, predsM: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((succs === null)) {
    return predsM;
  } else {
    const s = head(succs);
    return xaAirOptAddPredsU(b, tail(succs), mapPut(predsM, s, cons(b, (predsM.get(s) ?? null))));
  }
}

/** In-place `!map` incoming-edge accumulator matching `xa-air-v-add-in-edges` semantics with zero HAMT node copies. */
/** @unique inEdgesM: !map, -> !map */
export function xaAirOptAddInEdgesU(b: bigint, edges: unknown, inEdgesM: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((edges === null)) {
    return inEdgesM;
  } else {
    const e = head(edges);
    const s = head(e);
    return xaAirOptAddInEdgesU(b, tail(edges), mapPut(inEdgesM, s, cons(cons(b, tail(e)), (inEdgesM.get(s) ?? null))));
  }
}

/**
 * True when any candidate in `cand-map` has >= 2 return values (the only case `xa-air-opt-h-inline-post-slot-facts`
 * queries `fn-fix-m`).
 */
export function xaAirOptHMvCandsP(ks: unknown, candMap: unknown): boolean {
  if ((ks === null)) {
    return null;
  } else if (al_truthy((() => {
    const fn = (candMap.get(head(ks)) ?? null);
    return (al_bool((!(fn === null))) && pairp(tail(xaAirFnRets(fn))));
  })())) {
    return true;
  } else {
    return xaAirOptHMvCandsP(tail(ks), candMap);
  }
}

/**
 * Filters `funcs` to multi-return functions (`nrets >= 2`); tailcalls match return arity so 1-return functions never
 * affect multi-return slot fixpoint results.
 */
export function xaAirOptHFilterMvFns(funcs: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return reverse(acc);
  } else {
    const fn = head(funcs);
    return xaAirOptHFilterMvFns(tail(funcs), (pairp(tail(xaAirFnRets(fn))) ? cons(fn, acc) : acc));
  }
}

/** Populates dense predecessor vector `pv` from `preds-m` over `0..nb-1`. */
// local
/** @unique pv: !vec, -> !vec */
function xaAirOptIdomPvLoop(predsM: unknown, b: bigint, nb: bigint, pv: readonly unknown[]): readonly unknown[] {
  if ((b >= nb)) {
    return pv;
  } else {
    return xaAirOptIdomPvLoop(predsM, al_wrap((b + 1n)), nb, vecSet(pv, b, (predsM.get(b) ?? null)));
  }
}

/**
 * Single-function `!i64-vec` CHK dominator pass (state-machine arms keep `idv` uniquely owned without borrows).
 * Modes: `0` intersect, `1` merge remaining preds, `2` find first processed pred, `3` next RPO block (single-pred fast path).
 */
// local
/** @unique idv: !i64-vec, -> !i64-vec */
function xaAirOptIdomDStep(mode: bigint, rpo: unknown, pv: readonly unknown[], nb: bigint, b: bigint, ps: unknown, cur: bigint, f1: bigint, f2: bigint, idv: bigint[], rnv: bigint[]): bigint[] {
  if ((mode === 0n)) {
    if ((f1 === f2)) {
      return xaAirOptIdomDStep(1n, rpo, pv, nb, b, ps, f1, 0n, 0n, idv, rnv);
    } else if ((al_vec_ref(rnv, f1) > al_vec_ref(rnv, f2))) {
      return xaAirOptIdomDStep(0n, rpo, pv, nb, b, ps, cur, al_vec_ref(idv, f1), f2, idv, rnv);
    } else {
      return xaAirOptIdomDStep(0n, rpo, pv, nb, b, ps, cur, f1, al_vec_ref(idv, f2), idv, rnv);
    }
  } else if ((mode === 1n)) {
    if ((ps === null)) {
      if ((al_vec_ref(idv, b) === cur)) {
        return xaAirOptIdomDStep(3n, rpo, pv, nb, 0n, null, 0n, 0n, 0n, idv, rnv);
      } else {
        return xaAirOptIdomDStep(3n, rpo, pv, nb, 0n, null, 0n, 0n, 0n, i64VecSet(i64VecSet(idv, b, cur), nb, 1n), rnv);
      }
    } else {
      const p = head(ps);
      if ((al_vec_ref(idv, p) < 0n)) {
        return xaAirOptIdomDStep(1n, rpo, pv, nb, b, tail(ps), cur, 0n, 0n, idv, rnv);
      } else {
        return xaAirOptIdomDStep(0n, rpo, pv, nb, b, tail(ps), cur, p, cur, idv, rnv);
      }
    }
  } else if ((mode === 2n)) {
    if ((ps === null)) {
      return xaAirOptIdomDStep(3n, rpo, pv, nb, 0n, null, 0n, 0n, 0n, idv, rnv);
    } else if ((al_vec_ref(idv, head(ps)) >= 0n)) {
      return xaAirOptIdomDStep(1n, rpo, pv, nb, b, tail(ps), head(ps), 0n, 0n, idv, rnv);
    } else {
      return xaAirOptIdomDStep(2n, rpo, pv, nb, b, tail(ps), 0n, 0n, 0n, idv, rnv);
    }
  } else if ((rpo === null)) {
    return idv;
  } else {
    const nb0 = head(rpo);
    const ps0 = ((nb0 === 0n) ? null : al_vec_ref(pv, nb0));
    if ((ps0 === null)) {
      return xaAirOptIdomDStep(3n, tail(rpo), pv, nb, 0n, null, 0n, 0n, 0n, idv, rnv);
    } else if ((tail(ps0) === null)) {
      const p0 = head(ps0);
      if (((al_vec_ref(idv, p0) < 0n) || (al_vec_ref(idv, nb0) === p0))) {
        return xaAirOptIdomDStep(3n, tail(rpo), pv, nb, 0n, null, 0n, 0n, 0n, idv, rnv);
      } else {
        return xaAirOptIdomDStep(3n, tail(rpo), pv, nb, 0n, null, 0n, 0n, 0n, i64VecSet(i64VecSet(idv, nb0, p0), nb, 1n), rnv);
      }
    } else {
      return xaAirOptIdomDStep(2n, tail(rpo), pv, nb, nb0, ps0, 0n, 0n, 0n, idv, rnv);
    }
  }
}

/** Converges dense CHK dominators in place over `idv[0..nb)` (slot `nb` is the per-sweep changed flag). */
// local
/** @unique idv: !i64-vec, -> !i64-vec */
function xaAirOptIdomDFix(rpo: unknown, pv: readonly unknown[], nb: bigint, idv: bigint[], rnv: bigint[]): bigint[] {
  const v1: bigint[] = xaAirOptIdomDStep(3n, rpo, pv, nb, 0n, null, 0n, 0n, 0n, i64VecSet(idv, nb, 0n), rnv); // !unique
  if ((al_vec_ref(v1, nb) === 0n)) {
    return v1;
  } else {
    return xaAirOptIdomDFix(rpo, pv, nb, v1, rnv);
  }
}

/** Materializes converged dense `idv` into a `!map` (`b -> idom(b)`) once at the end of dominator computation. */
// local
/** @unique m: !map, -> !map */
function xaAirOptIdomDTomap(rpo: unknown, idv: unknown, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((rpo === null)) {
    return m;
  } else {
    const b = head(rpo);
    const d = al_vec_ref(idv, b);
    return xaAirOptIdomDTomap(tail(rpo), idv, ((d >= 0n) ? mapPut(m, b, d) : m));
  }
}

/** Computes the exact Cooper-Harvey-Kennedy immediate-dominator map using dense `!i64-vec` tables for `nb <= dense-cap`. */
/** @unique -> !map */
export function xaAirOptIdomDense(rpo: unknown, predsM: unknown, nb: bigint, rnv: unknown): ReadonlyMap<unknown, unknown> {
  if ((rpo === null)) {
    return new Map();
  } else if (((tail(rpo) === null) && (head(rpo) === 0n))) {
    return mapPut(new Map(), 0n, 0n);
  } else {
    const pv = xaAirOptIdomPvLoop(predsM, 0n, nb, xaAirMkVecFill(nb, null));
    const idv: bigint[] = xaAirOptIdomDFix(rpo, pv, nb, i64VecSet(new Array(al_idx(al_wrap((nb + 1n)))).fill(-1n), 0n, 0n), rnv); // !unique
    return xaAirOptIdomDTomap(rpo, idv, new Map());
  }
}

/** True when every successor in `ss` has strictly greater RPO rank than `ru`. */
// local
function xaAirWproofDagSuccsP(ss: unknown, ru: bigint, rnv: bigint[]): boolean {
  if ((ss === null)) {
    return true;
  } else if ((al_vec_ref(rnv, head(ss)) <= ru)) {
    return null;
  } else {
    return xaAirWproofDagSuccsP(tail(ss), ru, rnv);
  }
}

/** True when the reachable subgraph of `sm` is a DAG under RPO rank vector `rnv`. */
export function xaAirWproofDagP(sm: readonly unknown[], rnv: bigint[], b: bigint, nb: bigint): boolean {
  if ((b >= nb)) {
    return true;
  } else {
    const ru = al_vec_ref(rnv, b);
    if (((ru >= 0n) && (!(al_truthy(xaAirWproofDagSuccsP(al_vec_ref(sm, b), ru, rnv)))))) {
      return null;
    } else {
      return xaAirWproofDagP(sm, rnv, al_wrap((b + 1n)), nb);
    }
  }
}

/** Analysis record of an AIR-H function with optional RPO and dominators plus slot 11 DAG RPO rank vector. */
export function xaAirWproofHInfoOpts(fn: unknown, needRpo: unknown, needIdom: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const valtbl = xaAirFnValtbl(fn);
  const subst = xaAirWproofSubstOf(fn);
  const lenof = xaAirWproofScanLenofBlks(blocks, 0n, nb, valtbl, subst, new Map());
  const blkidx = xaAirFnBlkidx(fn);
  if ((nb > xaAirOptDenseCap())) {
    const cr = xaAirOptBlksCfgRpo(blocks, blkidx);
    const preds = nth(2n, nth(0n, cr));
    return [
      fn,
      blocks,
      valtbl,
      subst,
      lenof,
      preds,
      nth(1n, cr),
      nth(3n, cr),
      -1n,
      new Map(),
      xaAirWproofSuccsV(preds, 0n, nb, xaAirMkVecFill(nb, null)),
      null
    ];
  } else {
    const hasHnd = xaAirOptHasHandlerP(blocks, 0n, nb);
    const sp = xaAirOptPriLoop(blocks, al_wrap((nb - 1n)), blkidx, hasHnd, null, new Map());
    const preds = tail(sp);
    const sm = head(sp);
    const rpo = xaAirOptRpoDense(blocks, blkidx, hasHnd, sm);
    const rnv = xaAirOptRpoRank(rpo, nb);
    const idom = (al_truthy(needIdom) ? xaAirOptIdomDense(rpo, preds, nb, rnv) : null);
    const dagRnv = (al_truthy(xaAirWproofDagP(sm, rnv, 0n, nb)) ? rnv : null);
    return [
      fn,
      blocks,
      valtbl,
      subst,
      lenof,
      preds,
      (al_truthy(needRpo) ? rpo : null),
      idom,
      -1n,
      new Map(),
      sm,
      dagRnv
    ];
  }
}

/** Collect `!map` of function names that load a `__struct_*` constant. */
/** @unique acc: !map, -> !map */
export function xaAirWproofStructSet(fns: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    return xaAirWproofStructSet(tail(fns), (al_truthy(xaAirWproofStructFnP(fn)) ? mapPut(acc, xaAirFnName(fn), true) : acc));
  }
}

/** Role bitmask over `insts[i..n)`: bit 1 call to `names`, bit 2 len-src, bit 4 shape-src, bit 8 call to `sfs-m`/clo. */
// local
function xaAirWproofRoleInsts(insts: unknown, i: bigint, n: bigint, names: unknown, sfsM: unknown, hasSt: unknown, mask: bigint): bigint {
  if (((i >= n) || (mask === (al_truthy(hasSt) ? 15n : 3n)))) {
    return mask;
  } else {
    const ins = al_vec_ref(insts, i);
    const isv = vecp(ins);
    const op0 = (al_truthy(isv) ? al_vec_ref(ins, 2n) : xaAirInstOp(ins));
    const op = (stringp(op0) ? op0 : al_str(op0));
    const c0 = ((al_len(op) > 0n) ? al_at(op, 0n) : 0n);
    if ((c0 === 99n)) {
      const args = (al_truthy(isv) ? al_vec_ref(ins, 3n) : xaAirInstArgs(ins));
      const isDir = (al_equal(op, "call") || al_equal(op, "call.u"));
      const isClo = (al_bool((!al_truthy(isDir))) && al_equal(op, "call.clo"));
      const cn = (al_truthy(isDir) ? xaAirVCalleeName(args) : null);
      const m1 = (
        ((!((mask & 1n) === 0n)) || al_truthy(isClo) || (stringp(cn) && al_truthy(xaSbHasP(cn, names))))
          ? (mask | 1n)
          : mask
      );
      const m2 = (
        (((m1 & 2n) === 0n) &&
          (!al_truthy(isDir)) &&
          (!al_truthy(isClo)) &&
          al_equal(op, "call.rt") &&
          pairp(args) &&
          al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
          al_truthy(xaAirWproofMakeRtP(al_str(xaAirVOpArg1(head(args))))))
          ? (m1 | 2n)
          : m1
      );
      const m4 = (
        (al_truthy(hasSt) && ((m2 & 8n) === 0n) && (al_truthy(isClo) || (stringp(cn) && sfsM.has(cn))))
          ? (m2 | 8n)
          : m2
      );
      return xaAirWproofRoleInsts(insts, al_wrap((i + 1n)), n, names, sfsM, hasSt, m4);
    } else if ((c0 === 104n)) {
      const m2 = (
        (((mask & 2n) === 0n) && (al_equal(op, "h.num.eq") || al_equal(op, "h.vec.new")))
          ? (mask | 2n)
          : mask
      );
      const m3 = (
        (al_truthy(hasSt) &&
          ((m2 & 4n) === 0n) &&
          (al_equal(op, "h.is") ||
            al_equal(op, "h.fx.eq") ||
            al_equal(op, "h.eq") ||
            al_equal(op, "h.vec.new")))
          ? (m2 | 4n)
          : m2
      );
      return xaAirWproofRoleInsts(insts, al_wrap((i + 1n)), n, names, sfsM, hasSt, m3);
    } else if ((al_truthy(hasSt) &&
      (c0 === 108n) &&
      ((mask & 4n) === 0n) &&
      (al_equal(op, "l.tag") || al_equal(op, "l.eq")))) {
      return xaAirWproofRoleInsts(insts, al_wrap((i + 1n)), n, names, sfsM, hasSt, (mask | 4n));
    } else {
      return xaAirWproofRoleInsts(insts, al_wrap((i + 1n)), n, names, sfsM, hasSt, mask);
    }
  }
}

/** Role bitmask over blocks `b..nb-1` for Stage-A selective finalization. */
// local
function xaAirWproofRoleBlks(blocks: unknown, b: bigint, nb: bigint, names: unknown, sfsM: unknown, hasSt: unknown, mask: bigint): bigint {
  if (((b >= nb) || (mask === (al_truthy(hasSt) ? 15n : 3n)))) {
    return mask;
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const top = (
      (term === null)
        ? ""
        : (() => {
          const o = xaAirTermOp(term);
          if (stringp(o)) {
            return o;
          } else {
            return al_str(o);
          }
        })()
    );
    const isDir = (al_equal(top, "tailcall") || al_equal(top, "tailcall.u"));
    const cn = (al_truthy(isDir) ? xaAirVCalleeName(xaAirTermArgs(term)) : null);
    const isClo = al_equal(top, "tailcall.clo");
    const m0 = (
      ((!((mask & 1n) === 0n)) || al_truthy(isClo) || (stringp(cn) && al_truthy(xaSbHasP(cn, names))))
        ? (mask | 1n)
        : mask
    );
    const m1 = (
      (al_truthy(hasSt) && ((m0 & 8n) === 0n) && (al_truthy(isClo) || (stringp(cn) && sfsM.has(cn))))
        ? (m0 | 8n)
        : m0
    );
    const insts = xaAirBlkInsts(blk);
    return xaAirWproofRoleBlks(blocks, al_wrap((b + 1n)), nb, names, sfsM, hasSt, xaAirWproofRoleInsts(insts, 0n, al_len(insts), names, sfsM, hasSt, m1));
  }
}

/** Partition `fns` into `(list stage-a-fns wcaller-names sfunc-names)` for Stage-A selective wproof finalization. */
export function xaAirWproofStageASplit(fns: unknown, names: unknown, sfsM: unknown, hasSt: unknown, stg: unknown, wcs: unknown, sfs: unknown): unknown {
  if ((fns === null)) {
    return [reverse(stg), reverse(wcs), reverse(sfs)];
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const blks = xaAirFnBlocks(fn);
    const role = xaAirWproofRoleBlks(blks, 0n, al_len(blks), names, sfsM, hasSt, 0n);
    const isWc = (
      (al_bool((!((role & 1n) === 0n))) && al_bool((!((role & 2n) === 0n)))) ||
      (al_bool((!((role & 8n) === 0n))) && al_bool((!((role & 4n) === 0n))))
    );
    const isSf = (al_truthy(hasSt) ? al_bool(sfsM.has(nm)) : null);
    return xaAirWproofStageASplit(tail(fns), names, sfsM, hasSt, ((al_truthy(isWc) || al_truthy(isSf)) ? cons(fn, stg) : stg), (al_truthy(isWc) ? cons(nm, wcs) : wcs), (al_truthy(isSf) ? cons(nm, sfs) : sfs));
  }
}

/** True when `insts[i..)` holds a direct `call` or a `call.clo` that AIR-H opt may devirtualize into `call`. */
// local
function xaAirWproofHasCallOrCloP(insts: unknown, i: bigint): boolean {
  if ((i >= al_len(insts))) {
    return null;
  } else {
    const o0 = xaAirInstOp(al_vec_ref(insts, i));
    const o = (stringp(o0) ? o0 : al_str(o0));
    if ((al_equal(o, "call") || al_equal(o, "call.clo"))) {
      return true;
    } else {
      return xaAirWproofHasCallOrCloP(insts, al_wrap((i + 1n)));
    }
  }
}

/** True when `blocks[b..)` holds a `loop-header`, a direct `call`, or a devirtualizable `call.clo`. */
export function xaAirWproofHasLoopOrCloP(blocks: unknown, b: bigint): boolean {
  if ((b >= al_len(blocks))) {
    return null;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "loop-header"))) {
    return true;
  } else if (al_truthy(xaAirWproofHasCallOrCloP(xaAirBlkInsts(al_vec_ref(blocks, b)), 0n))) {
    return true;
  } else {
    return xaAirWproofHasLoopOrCloP(blocks, al_wrap((b + 1n)));
  }
}

/** Map functions of `fns` by name into `!map` `acc`. */
/** @unique acc: !map, -> !map */
export function xaAirWproofFnMapU(fns: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((fns === null)) {
    return acc;
  } else {
    return xaAirWproofFnMapU(tail(fns), mapPut(acc, xaAirFnName(head(fns)), head(fns)));
  }
}

/** Add functions of `fns` by name into persistent map `acc`. */
export function xaAirWproofFnMapAdd(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    return xaAirWproofFnMapAdd(tail(fns), mapPut(acc, xaAirFnName(head(fns)), head(fns)));
  }
}

/** Collect functions named in `ks` from `fm` that are not yet in `fin-m`, have a free twin name in `fm`, and may satisfy `loop-kernel-p`. */
export function xaAirWproofPickCands(ks: unknown, fm: unknown, finM: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const k = head(ks);
    const fn = ((finM.has(k) || fm.has(xaAirWproofTwinName(k))) ? null : (fm.get(k) ?? null));
    return xaAirWproofPickCands(tail(ks), fm, finM, (
      ((!(fn === null)) &&
        al_truthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt")) &&
        al_truthy(xaAirWproofHasLoopOrCloP(xaAirFnBlocks(fn), 0n)))
        ? cons(fn, acc)
        : acc
    ));
  }
}

/** Drop keys of `ks` whose twin name is already taken in module map `fm0`. */
export function xaAirWproofFreeKeys(ks: unknown, fm0: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    return xaAirWproofFreeKeys(tail(ks), fm0, (fm0.has(xaAirWproofTwinName(head(ks))) ? acc : cons(head(ks), acc)));
  }
}

/** Replace every function in `fns` whose name appears in `fin-m` with its finalized record, preserving order. */
export function xaAirWproofMergeFinal(fns: unknown, finM: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const hit = (finM.get(xaAirFnName(fn)) ?? null);
    return xaAirWproofMergeFinal(tail(fns), finM, cons(((hit === null) ? fn : hit), acc));
  }
}

/** Collect functions in `fns` not yet finalized in `fin-m`, preserving order. */
export function xaAirWproofUnfinalized(fns: unknown, finM: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    return xaAirWproofUnfinalized(tail(fns), finM, (finM.has(xaAirFnName(fn)) ? acc : cons(fn, acc)));
  }
}

/** Look up each name in `ks` inside `fin-m`, preserving order. */
export function xaAirWproofLookupFns(ks: unknown, finM: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const fn = (finM.get(head(ks)) ?? null);
    return xaAirWproofLookupFns(tail(ks), finM, ((fn === null) ? acc : cons(fn, acc)));
  }
}

/** Extend cached site list `sl-m` (caller -> t) with any twin in `tw` not yet analyzed, returning list `sl`. */
export function xaAirWproofSlAddTwins(ks: unknown, fm: unknown, nm: unknown, slM: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    if (slM.has(k)) {
      return xaAirWproofSlAddTwins(tail(ks), fm, nm, slM, acc);
    } else {
      const fn = (fm.get(k) ?? null);
      return xaAirWproofSlAddTwins(tail(ks), fm, nm, mapPut(slM, k, true), ((fn === null) ? acc : cons(cons(k, xaAirWproofFnSites(fn, fm, nm)), acc)));
    }
  }
}

/** Build `(name -> t)` set of callers already present in site list `sl`. */
/** @unique m: !map, -> !map */
export function xaAirWproofSlKeys(sl: unknown, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((sl === null)) {
    return m;
  } else {
    return xaAirWproofSlKeys(tail(sl), mapPut(m, head(head(sl)), true));
  }
}

/**
 * Distribute `fns` across `nw` load-balanced buckets weighted by block count using uniquely owned `!i64-vec` / `!vec`;
 * `i < nw` scans for the lightest bucket `bi` with weight `bv`, `i = nw` assigns `(car fns)` to `bi` and advances.
 */
// local
/** @unique loads: !i64-vec, bkts: !vec */
function xaAirWproofLptPack(fns: unknown, nw: bigint, i: bigint, bi: bigint, bv: bigint, dk: unknown, loads: bigint[], bkts: readonly unknown[]): unknown {
  if ((fns === null)) {
    return xaAirWproofLptWrap(bkts, 0n, nw, dk, null);
  } else if ((i < nw)) {
    const v = al_vec_ref(loads, i);
    if ((v < bv)) {
      return xaAirWproofLptPack(fns, nw, al_wrap((i + 1n)), i, v, dk, loads, bkts);
    } else {
      return xaAirWproofLptPack(fns, nw, al_wrap((i + 1n)), bi, bv, dk, loads, bkts);
    }
  } else {
    const fn = head(fns);
    const w = al_wrap((al_len(xaAirFnBlocks(fn)) + 1n));
    const loads1: bigint[] = i64VecSet(loads, bi, al_wrap((al_vec_ref(loads, bi) + w))); // !unique
    const bkts1: readonly unknown[] = vecSet(bkts, bi, cons(fn, al_vec_ref(bkts, bi))); // !unique
    const rest = tail(fns);
    if ((rest === null)) {
      return xaAirWproofLptWrap(bkts1, 0n, nw, dk, null);
    } else {
      return xaAirWproofLptPack(rest, nw, 1n, 0n, al_vec_ref(loads1, 0n), dk, loads1, bkts1);
    }
  }
}

/** Wrap non-empty LPT buckets `bkts[i..nw)` into a task vector of `(fns . dk)` pairs. */
// local
function xaAirWproofLptWrap(bkts: unknown, i: bigint, nw: bigint, dk: unknown, acc: unknown): unknown {
  if ((i >= nw)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const b = al_vec_ref(bkts, i);
    return xaAirWproofLptWrap(bkts, al_wrap((i + 1n)), nw, dk, ((b === null) ? acc : cons(cons(b, dk), acc)));
  }
}

/** Insert finalized function lists from worker result vector `res[i..n)` into map `acc`. */
// local
function xaAirWproofMergeMapRes(res: unknown, i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirWproofMergeMapRes(res, al_wrap((i + 1n)), n, xaAirWproofFnMapAdd(al_vec_ref(res, i), acc));
  }
}

/** Finalize `fns` in parallel using up to 16 load-balanced buckets and merge results into `acc` (unordered map insert). */
export function xaAirWproofFinalHMap(fns: unknown, dk: unknown, acc: unknown): unknown {
  const n = xaListLen(fns);
  if ((n < 24n)) {
    return xaAirWproofFnMapAdd(xaAirWproofFinalLoop(fns, dk, null), acc);
  } else {
    const nw = ((n >= 128n) ? 16n : 8n);
    const tasks = xaAirWproofLptPack(fns, nw, 1n, 0n, 0n, dk, new Array(al_idx(nw)).fill(0n), (
      (nw === 16n)
        ? [null, null, null, null, null, null, null, null, null, null, null, null, null, null, null, null]
        : [null, null, null, null, null, null, null, null]
    ));
    const res = pmapVec(xaAirWproofFinalChunk, tasks);
    return xaAirWproofMergeMapRes(res, 0n, al_len(res), acc);
  }
}

/** Collect twin names in `ks` absent from `sfs-m` whose entry facts in `tw` carry a `shape` fact (W3-propagated shape twins). */
// local
/** @unique acc: !map, -> !map */
function xaAirWproofTwExtraShape(ks: unknown, tw: unknown, sfsM: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xaAirWproofTwExtraShape(tail(ks), tw, sfsM, (
      ((!sfsM.has(k)) && al_truthy(xaAirWproofAnyShapeP((tw.get(k) ?? null))))
        ? mapPut(acc, k, true)
        : acc
    ));
  }
}

/** Append site lists for finalized callers in `fns` not yet in `sl-m` that witness a shape fact for a W3 non-`sfs-m` twin in `tsh`. */
// local
function xaAirWproofSlAddShLoop(fns: unknown, fm: unknown, nm: unknown, tsh: unknown, slM: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const k = xaAirFnName(fn);
    if (slM.has(k)) {
      return xaAirWproofSlAddShLoop(tail(fns), fm, nm, tsh, slM, acc);
    } else {
      const blks = xaAirFnBlocks(fn);
      const role = xaAirWproofRoleBlks(blks, 0n, al_len(blks), fm, tsh, true, 0n);
      return xaAirWproofSlAddShLoop(tail(fns), fm, nm, tsh, slM, (
        ((!((role & 4n) === 0n)) && (!((role & 8n) === 0n)))
          ? cons(cons(k, xaAirWproofFnSites(fn, fm, nm)), acc)
          : acc
      ));
    }
  }
}

/** Extend `sl` with any non-`wcs` shape-witness callers of W3 twins that gained a `shape` entry fact without being in `sfs-m`. */
export function xaAirWproofSlAddExtraShape(fns: unknown, fm: unknown, nm: unknown, tw: unknown, sfsM: unknown, sl: unknown): unknown {
  const tsh = xaAirWproofTwExtraShape(mapKeys(tw), tw, sfsM, new Map());
  if ((al_len(tsh) === 0n)) {
    return sl;
  } else {
    return xaAirWproofSlAddShLoop(fns, fm, nm, tsh, xaAirWproofSlKeys(sl, new Map()), sl);
  }
}

/** True when SSA name `nm` starts with `"l_"` (may collide with H2L fresh names). */
// local
function xaAirH2lLPfxP(nm: unknown): boolean {
  return (
    stringp(nm) &&
    (
      al_bool((al_len(nm) >= 2n)) &&
      (al_bool((al_at(nm, 0n) === 108n)) && al_bool((al_at(nm, 1n) === 95n)))
    )
  );
}

/** True when any destination in `dsts` starts with `"l_"`. */
// local
function xaAirH2lDstsLPfxP(dsts: unknown): boolean {
  if ((dsts === null)) {
    return null;
  } else if (al_truthy(xaAirH2lLPfxP(head(head(dsts))))) {
    return true;
  } else {
    return xaAirH2lDstsLPfxP(tail(dsts));
  }
}

/**
 * Fused in-place `!map` H2L metadata seeder over `blocks[0..nb)` (plus `fparams`): populates `subst` and `localf`
 * via `!map` with zero HAMT spine copies and tracks `has-f64` (bit 1), `has-claim` (bit 2), and `has-l-pfx` (bit 4).
 */
/** @unique subst: !map, localf: !map */
export function xaAirH2lSeedBlksU(blocks: unknown, b: bigint, nb: bigint, bparams: unknown, insts: unknown, i: bigint, ni: bigint, subst: ReadonlyMap<unknown, unknown>, kindMap: unknown, sites: unknown, localf: ReadonlyMap<unknown, unknown>, flags: bigint, dataMap: unknown): unknown {
  if (pairp(bparams)) {
    const p = head(bparams);
    const pn = head(p);
    const pf = nth(2n, p);
    const pk = xaAirH2lExtractFactKind(pf);
    const f1 = ((((flags & 1n) === 0n) && al_equal(pk, "f64")) ? (flags | 1n) : flags);
    const f2 = ((((f1 & 2n) === 0n) && pairp(pf) && al_truthy(xaAirWproofFactsClaimP(pf))) ? (f1 | 2n) : f1);
    const f3 = ((((f2 & 4n) === 0n) && al_truthy(xaAirH2lLPfxP(pn))) ? (f2 | 4n) : f2);
    return xaAirH2lSeedBlksU(blocks, b, nb, tail(bparams), insts, i, ni, subst, ((pk === null) ? kindMap : mapPut(kindMap, pn, pk)), sites, localf, f3, dataMap);
  } else if ((i < ni)) {
    const ins = al_vec_ref(insts, i);
    const isv = vecp(ins);
    const dsts = (al_truthy(isv) ? al_vec_ref(ins, 1n) : xaAirInstDsts(ins));
    const facts = (al_truthy(isv) ? al_vec_ref(ins, 4n) : xaAirInstFacts(ins));
    const f0 = (
      (((flags & 2n) === 0n) && pairp(facts) && al_truthy(xaAirWproofFactsClaimP(facts)))
        ? (flags | 2n)
        : flags
    );
    if (((dsts === null) || (!(tail(dsts) === null)))) {
      const fl = ((pairp(dsts) && ((f0 & 4n) === 0n) && al_truthy(xaAirH2lDstsLPfxP(dsts))) ? (f0 | 4n) : f0);
      return xaAirH2lSeedBlksU(blocks, b, nb, null, insts, al_wrap((i + 1n)), ni, subst, kindMap, sites, localf, fl, dataMap);
    } else {
      const dnm = head(head(dsts));
      const op0 = (al_truthy(isv) ? al_vec_ref(ins, 2n) : xaAirInstOp(ins));
      const op = (stringp(op0) ? op0 : al_str(op0));
      const args = (al_truthy(isv) ? al_vec_ref(ins, 3n) : xaAirInstArgs(ins));
      const ns: ReadonlyMap<unknown, unknown> = ((al_equal(op, "h.refine") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("var"))) ? (
        al_truthy(xaAirH2lRefineNarrowsP(args, kindMap))
          ? subst
          : mapPut(subst, dnm, xaAirVOpArg1(head(args)))
      ) : ((al_equal(op, "h.check") && pairp(tail(args)) && al_eq(xaAirVOpTag(nth(1n, args)), sym("var"))) ? mapPut(subst, dnm, xaAirVOpArg1(nth(1n, args))) : subst)); // !unique
      const ik = xaAirH2lInstKind(op, args, facts, kindMap, dataMap);
      const nkm = ((ik === null) ? kindMap : mapPut(kindMap, dnm, ik));
      const isUnb = al_equal(op, "h.f64.unbox");
      const nl: ReadonlyMap<unknown, unknown> = (al_truthy(isUnb) ? mapPut(localf, dnm, al_wrap((b - 1n))) : localf); // !unique
      const isFs = xaAirH2lF64SiteP(op, args);
      const nsites = (al_truthy(isFs) ? cons(cons(al_wrap((b - 1n)), ins), sites) : sites);
      const f1 = (
        (((f0 & 1n) === 0n) && (al_truthy(isFs) || al_truthy(isUnb) || al_equal(ik, "f64")))
          ? (f0 | 1n)
          : f0
      );
      const f2 = (
        (((f1 & 4n) === 0n) &&
          (al_len(dnm) >= 2n) &&
          (al_at(dnm, 0n) === 108n) &&
          (al_at(dnm, 1n) === 95n))
          ? (f1 | 4n)
          : f1
      );
      return xaAirH2lSeedBlksU(blocks, b, nb, null, insts, al_wrap((i + 1n)), ni, ns, nkm, nsites, nl, f2, dataMap);
    }
  } else if ((b >= nb)) {
    return [
      subst,
      kindMap,
      sites,
      localf,
      al_bool((!((flags & 1n) === 0n))),
      al_bool((!((flags & 2n) === 0n))),
      al_bool((!((flags & 4n) === 0n)))
    ];
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    return xaAirH2lSeedBlksU(blocks, al_wrap((b + 1n)), nb, xaAirBlkParams(blk), iv, 0n, al_len(iv), subst, kindMap, sites, localf, flags, dataMap);
  }
}

/** In-place `!map` terminator edge recorder matching `xa-air-h2l-rec-edge-args`. */
// local
/** @unique emap: !map, -> !map */
function xaAirH2lRecEdgeU(ops: unknown, b: bigint, emap: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ops === null)) {
    return emap;
  } else {
    const opnd = head(ops);
    if (al_eq(xaAirVOpTag(opnd), sym("blk-ref"))) {
      const tname = nth(1n, opnd);
      return xaAirH2lRecEdgeU(tail(ops), b, mapPut(emap, tname, cons(cons(b, nth(2n, opnd)), (emap.get(tname) ?? null))));
    } else if ((pairp(opnd) && al_eq(head(opnd), sym("sw-arm")))) {
      return xaAirH2lRecEdgeU(cons(nth(2n, opnd), tail(ops)), b, emap);
    } else {
      return xaAirH2lRecEdgeU(tail(ops), b, emap);
    }
  }
}

/** In-place `!map` instruction block-ref collector matching `xa-air-h2l-mark-inst-blkrefs`. */
// local
/** @unique acc: !map, -> !map */
function xaAirH2lMarkRefsU(ops: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ops === null)) {
    return acc;
  } else {
    const o = head(ops);
    const tag = (pairp(o) ? head(o) : null);
    if (al_eq(tag, sym("blk-ref"))) {
      return xaAirH2lMarkRefsU(tail(ops), mapPut(acc, head(tail(o)), true));
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaAirH2lMarkRefsU(cons(nth(2n, o), tail(ops)), acc);
    } else {
      return xaAirH2lMarkRefsU(tail(ops), acc);
    }
  }
}

/** Fused in-place `!map` H2L metadata scanner collecting `((emap . irefs) region cls)` with zero HAMT spine copies. */
/** @unique emap: !map, irefs: !map */
export function xaAirH2lScanMetaU(blocks: unknown, b: bigint, nb: bigint, insts: unknown, i: bigint, ni: bigint, subst: unknown, valtbl: unknown, emap: ReadonlyMap<unknown, unknown>, irefs: ReadonlyMap<unknown, unknown>, region: unknown, cls: unknown): unknown {
  if ((i < ni)) {
    const ins = al_vec_ref(insts, i);
    const isv = vecp(ins);
    const op0 = (al_truthy(isv) ? al_vec_ref(ins, 2n) : xaAirInstOp(ins));
    const op = (stringp(op0) ? op0 : al_str(op0));
    const args = (al_truthy(isv) ? al_vec_ref(ins, 3n) : xaAirInstArgs(ins));
    const nextRefs: ReadonlyMap<unknown, unknown> = xaAirH2lMarkRefsU(args, irefs); // !unique
    const nextRegion = (
      al_truthy(region)
        ? region
        : (
          al_equal(op, "h.arena.enter") ||
          (
            al_equal(op, "h.arena.exit") ||
            (al_equal(op, "h.catch.enter") || al_equal(op, "h.catch.exit"))
          )
        )
    );
    const nextCls = ((al_truthy(nextRegion) || (al_len(nextRefs) > 0n)) ? sym("none") : (al_eq(cls, sym("fbip")) ? cls : (al_truthy(xaAirH2lVsFbipP(op, args)) ? sym("fbip") : ((al_eq(cls, sym("none")) &&
      ((!(xaAirH2lVsDesc(op, ins, subst, valtbl, blocks) === null)) ||
        (!(xaAirH2lBceVarRead(op, ins, subst, valtbl, blocks) === null)))) ? sym("ok") : cls))));
    return xaAirH2lScanMetaU(blocks, b, nb, insts, al_wrap((i + 1n)), ni, subst, valtbl, emap, nextRefs, nextRegion, nextCls);
  } else if ((b >= nb)) {
    return [cons(emap, irefs), region, cls];
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const iv = xaAirBlkInsts(blk);
    const nemap: ReadonlyMap<unknown, unknown> = ((term === null) ? emap : xaAirH2lRecEdgeU(xaAirTermArgs(term), b, emap)); // !unique
    return xaAirH2lScanMetaU(blocks, al_wrap((b + 1n)), nb, iv, 0n, al_len(iv), subst, valtbl, nemap, irefs, (al_truthy(region) ? region : xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")), cls);
  }
}

/** Clamped fixnum interval constructor `[-10^15, 10^15]` (always safe from 61-bit fixnum overflow). */
// local
function xaAirR2MkIv(lo: bigint, hi: bigint): unknown {
  if ((numberp(lo) &&
    numberp(hi) &&
    (lo <= hi) &&
    (lo >= -1000000000000000n) &&
    (hi <= 1000000000000000n))) {
    return cons(lo, hi);
  } else {
    return null;
  }
}

/**
 * Intersect two half-open signed intervals `(lo . hi)` where `nil` means unbounded (`-inf` or `+inf`).
 * Returns `nil` when empty (`lo > hi`); never fabricates finite bounds on unbounded endpoints.
 */
// local
function xaAirR2IvInter(a: unknown, b: unknown): unknown {
  if ((a === null)) {
    return b;
  } else if ((b === null)) {
    return a;
  } else {
    const alo = head(a);
    const ahi = tail(a);
    const blo = head(b);
    const bhi = tail(b);
    const lo = ((alo === null) ? blo : ((blo === null) ? alo : ((alo > blo) ? alo : blo)));
    const hi = ((ahi === null) ? bhi : ((bhi === null) ? ahi : ((ahi < bhi) ? ahi : bhi)));
    if (((!(lo === null)) && (!(hi === null)) && (lo > hi))) {
      return null;
    } else {
      return cons(lo, hi);
    }
  }
}

/** Interval of operand `opnd` under `rng-m` (or nil). */
// local
function xaAirR2OpIv(opnd: unknown, rngM: unknown): unknown {
  if (al_eq(xaAirVOpTag(opnd), sym("imm-i"))) {
    const k = xaAirVOpArg1(opnd);
    if (al_truthy(xaAirS3FixnumP(k))) {
      return xaAirR2MkIv(k, k);
    } else {
      return null;
    }
  } else if (al_eq(xaAirVOpTag(opnd), sym("var"))) {
    return (rngM.get(xaAirVOpArg1(opnd)) ?? null);
  } else {
    return null;
  }
}

// local
function xaAirR2IvBndP(iv: unknown): unknown {
  return (
    al_bool((!(iv === null))) &&
    (al_bool((!(head(iv) === null))) && al_bool((!(tail(iv) === null))))
  );
}

/** Exact interval for a single `i64` instruction under `rng-m` and `vt`. */
// local
function xaAirR2InstIv(op: unknown, as: unknown, rngM: unknown, vt: unknown): unknown {
  const na = xaListLen(as);
  if ((al_equal(op, "l.sext") && (na === 2n) && al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
    const ty = al_str(xaAirVValType(xaAirVOpArg1(nth(1n, as)), vt));
    if (al_equal(ty, "i32")) {
      return cons(-2147483648n, 2147483647n);
    } else if (al_equal(ty, "i16")) {
      return cons(-32768n, 32767n);
    } else if (al_equal(ty, "i8")) {
      return cons(-128n, 127n);
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.zext") && (na === 2n) && al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
    const ty = al_str(xaAirVValType(xaAirVOpArg1(nth(1n, as)), vt));
    if (al_equal(ty, "i32")) {
      return cons(0n, 4294967295n);
    } else if (al_equal(ty, "i16")) {
      return cons(0n, 65535n);
    } else if (al_equal(ty, "i8")) {
      return cons(0n, 255n);
    } else if (al_equal(ty, "b1")) {
      return cons(0n, 1n);
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.val.bits") && (na === 1n) && al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))) {
    const vn = xaAirVOpArg1(nth(0n, as));
    const fs = xaAirVValFacts(vn, vt);
    const rg = (al_truthy(xaAirOptTagsHasP(fs, "fix")) ? xaAirOptBwRangeFact(fs) : null);
    if (((!(rg === null)) &&
      al_truthy(xaAirS3FixnumP(head(rg))) &&
      al_truthy(xaAirS3FixnumP(tail(rg))) &&
      (head(rg) >= -1000000000000n) &&
      (tail(rg) <= 1000000000000n))) {
      return cons((head(rg) * 8n), (tail(rg) * 8n));
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.and") &&
    (na === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
    const k = xaAirVOpArg1(nth(1n, as));
    if (((k >= 0n) && (k <= 1000000000000000n))) {
      return cons(0n, k);
    } else {
      return null;
    }
  } else if (((al_equal(op, "l.rem") || al_equal(op, "l.urem")) &&
    (na === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
    const d = xaAirVOpArg1(nth(1n, as));
    const ia = xaAirR2OpIv(nth(0n, as), rngM);
    if (((d >= 1n) && (d <= 1073741823n))) {
      if ((al_equal(op, "l.urem") || ((!(ia === null)) && (!(head(ia) === null)) && (head(ia) >= 0n)))) {
        return cons(0n, al_wrap((d - 1n)));
      } else {
        return cons(al_wrap((1n - d)), al_wrap((d - 1n)));
      }
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.shl") &&
    (na === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
    const k = xaAirVOpArg1(nth(1n, as));
    const ia = xaAirR2OpIv(nth(0n, as), rngM);
    if ((al_truthy(xaAirR2IvBndP(ia)) &&
      (k >= 1n) &&
      (k <= 10n) &&
      (head(ia) >= -100000000000n) &&
      (tail(ia) <= 100000000000n))) {
      return xaAirR2MkIv(al_wrap((head(ia) << (k & 63n))), al_wrap((tail(ia) << (k & 63n))));
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.sar") &&
    (na === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
    const k = xaAirVOpArg1(nth(1n, as));
    const ia = xaAirR2OpIv(nth(0n, as), rngM);
    if ((al_truthy(xaAirR2IvBndP(ia)) && (k >= 1n) && (k <= 30n))) {
      return cons(xaAirDpSarExact(head(ia), k), xaAirDpSarExact(tail(ia), k));
    } else if (((k >= 33n) && (k <= 62n))) {
      const h = al_wrap((1n << (al_wrap((63n - k)) & 63n)));
      return cons(al_wrap((0n - h)), al_wrap((h - 1n)));
    } else {
      return null;
    }
  } else if (((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (na === 2n))) {
    const ia = xaAirR2OpIv(nth(0n, as), rngM);
    const ib = xaAirR2OpIv(nth(1n, as), rngM);
    if (((!al_truthy(xaAirR2IvBndP(ia))) ||
      (!al_truthy(xaAirR2IvBndP(ib))) ||
      (head(ia) < -100000000000000n) ||
      (tail(ia) > 100000000000000n) ||
      (head(ib) < -100000000000000n) ||
      (tail(ib) > 100000000000000n))) {
      return null;
    } else if (al_equal(op, "l.add")) {
      return xaAirR2MkIv((head(ia) + head(ib)), (tail(ia) + tail(ib)));
    } else {
      return xaAirR2MkIv((head(ia) - tail(ib)), (tail(ia) - head(ib)));
    }
  } else if ((al_equal(op, "l.select") && (na === 3n))) {
    const ia = xaAirR2OpIv(nth(1n, as), rngM);
    const ib = xaAirR2OpIv(nth(2n, as), rngM);
    if (((!al_truthy(xaAirR2IvBndP(ia))) || (!al_truthy(xaAirR2IvBndP(ib))))) {
      return null;
    } else {
      return cons(((head(ia) < head(ib)) ? head(ia) : head(ib)), ((tail(ia) > tail(ib)) ? tail(ia) : tail(ib)));
    }
  } else {
    return null;
  }
}

/** Build canonical upper-bound key for `(l.ult x L)` when `L < 2^56` is guaranteed (`len-m` var or small const). */
// local
function xaAirR2UltKey(lim: unknown, lenM: unknown): unknown {
  if ((al_eq(xaAirVOpTag(lim), sym("var")) && lenM.has(xaAirVOpArg1(lim)))) {
    return ("v:" + xaAirVOpArg1(lim));
  } else if ((al_eq(xaAirVOpTag(lim), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(lim))) &&
    (xaAirVOpArg1(lim) > 0n) &&
    (xaAirVOpArg1(lim) < 72057594037927936n))) {
    return ("i:" + numberToString(xaAirVOpArg1(lim)));
  } else {
    return null;
  }
}

/** Extract `(base . k)` for `v = (l.add base (i k))` with `0 <= k <= 64`, else `(v . 0)`. */
// local
function xaAirR2BaseOff(v: unknown, defM: unknown): unknown {
  const ins = (defM.get(v) ?? null);
  if (((!(ins === null)) && al_equal(al_str(xaAirInstOp(ins)), "l.add"))) {
    const as = xaAirInstArgs(ins);
    if (((xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) >= 0n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 64n))) {
      return cons(xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(1n, as)));
    } else {
      return cons(v, 0n);
    }
  } else {
    return cons(v, 0n);
  }
}

/** Record `(l.ult v L)` into `(rng-m ult-m win-m)`. Uses half-open `(0 . nil)` when `L` is var or `> 10^15`. */
// local
function xaAirR2AddUlt(v: unknown, lim: unknown, lenM: unknown, defM: unknown, rngM: unknown, ultM: unknown, winM: unknown): unknown {
  const lk = xaAirR2UltKey(lim, lenM);
  if ((lk === null)) {
    return [rngM, ultM, winM];
  } else {
    const kHi = (
      al_eq(xaAirVOpTag(lim), sym("imm-i"))
        ? (() => {
          const kv = xaAirVOpArg1(lim);
          if ((kv <= 1000000000000000n)) {
            return al_wrap((kv - 1n));
          } else {
            return null;
          }
        })()
        : null
    );
    const iv1 = xaAirR2IvInter((rngM.get(v) ?? null), cons(0n, kHi));
    const rm1 = ((iv1 === null) ? rngM : mapPut(rngM, v, iv1));
    const um1 = mapPut(ultM, (v + ":" + lk), true);
    const bo = xaAirR2BaseOff(v, defM);
    const wk = (head(bo) + ":" + lk);
    const dk = tail(bo);
    const old = (winM.get(wk) ?? null);
    const wm1 = ((old === null) ? mapPut(winM, wk, cons(dk, dk)) : mapPut(winM, wk, cons(((dk < head(old)) ? dk : head(old)), ((dk > tail(old)) ? dk : tail(old)))));
    return [rm1, um1, wm1];
  }
}

/** Refine `(rng-m ult-m win-m)` across a single-predecessor conditional branch edge `p -> b` using exact half-open intervals. */
// local
function xaAirR2RefineEdge(pblk: unknown, bname: unknown, lenM: unknown, defM: unknown, st: unknown): unknown {
  const rm = nth(0n, st);
  const um = nth(1n, st);
  const wm = nth(2n, st);
  const tm = xaAirBlkTerm(pblk);
  if (((tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
    return st;
  } else {
    const tas = xaAirTermArgs(tm);
    if (((xaListLen(tas) < 3n) ||
      (!(al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))) ||
      (!(al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")))) ||
      (!(al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))))) {
      return st;
    } else {
      const tnm = al_str(xaAirVOpArg1(nth(1n, tas)));
      const fnm = al_str(xaAirVOpArg1(nth(2n, tas)));
      if (al_equal(tnm, fnm)) {
        return st;
      } else {
        const isT = al_equal(tnm, bname);
        const isF = al_equal(fnm, bname);
        const cins = ((al_truthy(isT) || al_truthy(isF)) ? (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null) : null);
        const cop = ((cins === null) ? "" : al_str(xaAirInstOp(cins)));
        const cas = ((cins === null) ? null : xaAirInstArgs(cins));
        if ((!(xaListLen(cas) === 2n))) {
          return st;
        } else if ((al_truthy(isT) && al_equal(cop, "l.ult") && al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")))) {
          return xaAirR2AddUlt(xaAirVOpArg1(nth(0n, cas)), nth(1n, cas), lenM, defM, rm, um, wm);
        } else if ((al_truthy(isF) && al_equal(cop, "l.ult") && al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")))) {
          const vx = xaAirVOpArg1(nth(0n, cas));
          const lim = nth(1n, cas);
          const ivx = (rm.get(vx) ?? null);
          const lk = xaAirR2UltKey(lim, lenM);
          if (((!(lk === null)) && (!(ivx === null)) && (!(head(ivx) === null)) && (head(ivx) >= 0n))) {
            const um1 = mapPut(um, ("ge:" + (vx + (":" + lk))), true);
            const rm1 = (
              al_eq(xaAirVOpTag(lim), sym("imm-i"))
                ? (() => {
                  const ni = xaAirR2IvInter(ivx, cons(xaAirVOpArg1(lim), null));
                  if ((ni === null)) {
                    return rm;
                  } else {
                    return mapPut(rm, vx, ni);
                  }
                })()
                : rm
            );
            return [rm1, um1, wm];
          } else {
            return st;
          }
        } else if ((al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas)))) &&
          (xaAirVOpArg1(nth(1n, cas)) >= -100000000000000n) &&
          (xaAirVOpArg1(nth(1n, cas)) <= 100000000000000n))) {
          const x = xaAirVOpArg1(nth(0n, cas));
          const k = xaAirVOpArg1(nth(1n, cas));
          const eff = (((al_truthy(isT) && al_equal(cop, "l.ge")) || (al_truthy(isF) && al_equal(cop, "l.lt"))) ? cons(k, null) : (((al_truthy(isT) && al_equal(cop, "l.gt")) || (al_truthy(isF) && al_equal(cop, "l.le"))) ? cons((k + 1n), null) : (((al_truthy(isT) && al_equal(cop, "l.le")) || (al_truthy(isF) && al_equal(cop, "l.gt"))) ? cons(null, k) : (((al_truthy(isT) && al_equal(cop, "l.lt")) || (al_truthy(isF) && al_equal(cop, "l.ge"))) ? cons(null, (k - 1n)) : null))));
          const ni = ((eff === null) ? null : xaAirR2IvInter((rm.get(x) ?? null), eff));
          if ((ni === null)) {
            return st;
          } else {
            return [mapPut(rm, x, ni), um, wm];
          }
        } else {
          return st;
        }
      }
    }
  }
}

/** Evaluate a `b1` comparison under `(rm um wm)` with half-open `nil` endpoints; returns `1`, `0`, or `-1` (unknown). */
// local
function xaAirR2EvalCmp(op: unknown, as: unknown, rm: unknown, um: unknown, wm: unknown, lenM: unknown, defM: unknown): bigint {
  if ((!(xaListLen(as) === 2n))) {
    return -1n;
  } else {
    const a = nth(0n, as);
    const b = nth(1n, as);
    if (al_equal(op, "l.ult")) {
      const ia = xaAirR2OpIv(a, rm);
      const lk = xaAirR2UltKey(b, lenM);
      if ((al_truthy(xaAirR2IvBndP(ia)) &&
        al_eq(xaAirVOpTag(b), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(b))) &&
        (xaAirVOpArg1(b) > 0n) &&
        (head(ia) >= 0n) &&
        (tail(ia) < xaAirVOpArg1(b)))) {
        return 1n;
      } else if (((!(lk === null)) && al_eq(xaAirVOpTag(a), sym("var")))) {
        const vx = xaAirVOpArg1(a);
        if (um.has((vx + ":" + lk))) {
          return 1n;
        } else {
          const ai = (defM.get(vx) ?? null);
          const geFalse = (
            (!(ai === null))
              ? (
                al_equal(al_str(xaAirInstOp(ai)), "l.add")
                  ? (
                    (xaListLen(xaAirInstArgs(ai)) === 2n)
                      ? (() => {
                        const x0 = nth(0n, xaAirInstArgs(ai));
                        const x1 = nth(1n, xaAirInstArgs(ai));
                        return (
                          (
                            al_equal(x1, b) &&
                            (
                              al_eq(xaAirVOpTag(x0), sym("var")) &&
                              al_bool(um.has(("ge:" + (xaAirVOpArg1(x0) + (":" + lk)))))
                            )
                          ) ||
                          (
                            al_equal(x0, b) &&
                            (
                              al_eq(xaAirVOpTag(x1), sym("var")) &&
                              al_bool(um.has(("ge:" + (xaAirVOpArg1(x1) + (":" + lk)))))
                            )
                          )
                        );
                      })()
                      : null
                  )
                  : null
              )
              : null
          );
          if (al_truthy(geFalse)) {
            return 0n;
          } else {
            const bo = xaAirR2BaseOff(vx, defM);
            const w = (wm.get((head(bo) + ":" + lk)) ?? null);
            if (((!(w === null)) && (head(w) === 0n) && (tail(bo) >= 0n) && (tail(bo) <= tail(w)))) {
              return 1n;
            } else {
              return -1n;
            }
          }
        }
      } else {
        return -1n;
      }
    } else if ((al_equal(op, "l.lt") || al_equal(op, "l.le") || al_equal(op, "l.gt") || al_equal(op, "l.ge"))) {
      const ia = xaAirR2OpIv(a, rm);
      const ib = xaAirR2OpIv(b, rm);
      if (((ia === null) || (ib === null))) {
        return -1n;
      } else {
        const l0 = head(ia);
        const h0 = tail(ia);
        const l1 = head(ib);
        const h1 = tail(ib);
        if (al_equal(op, "l.lt")) {
          if (((!(h0 === null)) && (!(l1 === null)) && (h0 < l1))) {
            return 1n;
          } else if (((!(l0 === null)) && (!(h1 === null)) && (l0 >= h1))) {
            return 0n;
          } else {
            return -1n;
          }
        } else if (al_equal(op, "l.le")) {
          if (((!(h0 === null)) && (!(l1 === null)) && (h0 <= l1))) {
            return 1n;
          } else if (((!(l0 === null)) && (!(h1 === null)) && (l0 > h1))) {
            return 0n;
          } else {
            return -1n;
          }
        } else if (al_equal(op, "l.gt")) {
          if (((!(l0 === null)) && (!(h1 === null)) && (l0 > h1))) {
            return 1n;
          } else if (((!(h0 === null)) && (!(l1 === null)) && (h0 <= l1))) {
            return 0n;
          } else {
            return -1n;
          }
        } else {
          if (((!(l0 === null)) && (!(h1 === null)) && (l0 >= h1))) {
            return 1n;
          } else if (((!(h0 === null)) && (!(l1 === null)) && (h0 < l1))) {
            return 0n;
          } else {
            return -1n;
          }
        }
      }
    } else {
      return -1n;
    }
  }
}

/** Rewrite instructions of one block under `(rm um wm)`, updating `rm` with freshly defined intervals. */
// local
function xaAirR2DomInsts(insts: readonly unknown[], i: bigint, n: bigint, rm: unknown, um: unknown, wm: unknown, lenM: unknown, defM: unknown, vt: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), rm, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const one = (pairp(ds) && al_bool((tail(ds) === null)));
    const dty = (al_truthy(one) ? al_str(xaAirVDstType(head(ds))) : "");
    const ev = ((al_truthy(one) && al_equal(dty, "b1")) ? xaAirR2EvalCmp(op, as, rm, um, wm, lenM, defM) : -1n);
    if ((ev >= 0n)) {
      const nins = xaAirMkInst(
        ds,
        "l.eq",
        (
          (ev === 1n)
            ? [[sym("imm-i"), 0n], [sym("imm-i"), 0n]]
            : [[sym("imm-i"), 0n], [sym("imm-i"), 1n]]
        ),
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirR2DomInsts(insts, al_wrap((i + 1n)), n, rm, um, wm, lenM, defM, vt, cons(nins, acc), true);
    } else {
      const iv = ((al_truthy(one) && al_equal(dty, "i64")) ? xaAirR2InstIv(op, as, rm, vt) : null);
      const rm1 = ((iv === null) ? rm : mapPut(rm, xaAirVDstName(head(ds)), iv));
      return xaAirR2DomInsts(insts, al_wrap((i + 1n)), n, rm1, um, wm, lenM, defM, vt, cons(ins, acc), chg);
    }
  }
}

/**
 * Multi-predecessor `l.ult` parameter intersection (covers Python-style negative-index wrap joins `els_1 + lb_3 -> lb_2(p0)`):
 * if `b` has 1 `i64` param `p0`, is not a loop-header/handler, and EVERY incoming edge `p -> b` comes from the true branch
 * of `(br (l.ult a_j L) (blk-ref b (a_j)) _)` with the exact same upper bound `L` (`len-m` or small const), then `p0 <u L`!
 */
// local
function xaAirR2EdgeUltLim(pblk: unknown, bnm: unknown, defM: unknown, lenM: unknown): unknown {
  const tm = xaAirBlkTerm(pblk);
  if (((tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
    return null;
  } else {
    const tas = xaAirTermArgs(tm);
    if (((xaListLen(tas) < 3n) ||
      (!(al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))) ||
      (!(al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")))) ||
      (!(al_equal(al_str(xaAirVOpArg1(nth(1n, tas))), bnm))) ||
      (al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
        al_equal(al_str(xaAirVOpArg1(nth(2n, tas))), bnm)))) {
      return null;
    } else {
      const eargs = nth(2n, nth(1n, tas));
      const ci = (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null);
      const cas = (((!(ci === null)) && al_equal(al_str(xaAirInstOp(ci)), "l.ult")) ? xaAirInstArgs(ci) : null);
      if ((pairp(eargs) &&
        (tail(eargs) === null) &&
        (xaListLen(cas) === 2n) &&
        al_equal(head(eargs), nth(0n, cas)) &&
        (!(xaAirR2UltKey(nth(1n, cas), lenM) === null)))) {
        return nth(1n, cas);
      } else {
        return null;
      }
    }
  }
}

// local
function xaAirR2AllPredsUlt(ps: unknown, blocks: unknown, bnm: unknown, defM: unknown, lenM: unknown, lim: unknown): unknown {
  if ((ps === null)) {
    return lim;
  } else {
    const l1 = xaAirR2EdgeUltLim(al_vec_ref(blocks, head(ps)), bnm, defM, lenM);
    if ((l1 === null)) {
      return null;
    } else if ((lim === null)) {
      return xaAirR2AllPredsUlt(tail(ps), blocks, bnm, defM, lenM, l1);
    } else if (al_equal(l1, lim)) {
      return xaAirR2AllPredsUlt(tail(ps), blocks, bnm, defM, lenM, lim);
    } else {
      return null;
    }
  }
}

// local
function xaAirR2RefineMulti(blk: unknown, b: bigint, blocks: unknown, predsM: unknown, defM: unknown, lenM: unknown, st: unknown): unknown {
  const bps = xaAirBlkParams(blk);
  const ps = (predsM.get(b) ?? null);
  if (((ps === null) ||
    (!pairp(bps)) ||
    pairp(tail(bps)) ||
    (!(al_equal(al_str(xaAirVParamType(head(bps))), "i64"))) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "loop-header")))) {
    return st;
  } else {
    const lim = xaAirR2AllPredsUlt(ps, blocks, al_str(xaAirBlkName(blk)), defM, lenM, null);
    if ((lim === null)) {
      return st;
    } else {
      return xaAirR2AddUlt(xaAirVParamName(head(bps)), lim, lenM, defM, nth(0n, st), nth(1n, st), nth(2n, st));
    }
  }
}

/** RPO dominator walk for post-PTW bounds-check & interval folding (resets on handlers & instruction-edge targets). */
// local
function xaAirR2DomWalk(rpo: unknown, blocks: unknown, idom: unknown, predCnt: unknown, predsM: unknown, instTgts: unknown, lenM: unknown, defM: unknown, vt: unknown, exM: unknown, edits: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return cons(edits, chg);
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const isH = al_or(
      xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"),
      () => al_bool(instTgts.has(al_str(xaAirBlkName(blk))))
    );
    const pid = (((b === 0n) || al_truthy(isH)) ? null : (idom.get(b) ?? null));
    const pst = (
      (pid === null)
        ? [new Map(), new Map(), new Map()]
        : (() => {
          const s = (exM.get(pid) ?? null);
          if ((s === null)) {
            return [new Map(), new Map(), new Map()];
          } else {
            return s;
          }
        })()
    );
    const st0 = (((!(pid === null)) && al_equal((predCnt.get(b) ?? null), 1n)) ? xaAirR2RefineEdge(al_vec_ref(blocks, pid), al_str(xaAirBlkName(blk)), lenM, defM, pst) : (((!(pid === null)) && (!al_truthy(isH))) ? xaAirR2RefineMulti(blk, b, blocks, predsM, defM, lenM, pst) : pst));
    const insts = xaAirBlkInsts(blk);
    const ir = xaAirR2DomInsts(insts, 0n, al_len(insts), nth(0n, st0), nth(1n, st0), nth(2n, st0), lenM, defM, vt, null, null);
    const ed1 = (
      al_truthy(nth(2n, ir))
        ? mapPut(edits, b, xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          nth(0n, ir),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        ))
        : edits
    );
    const ex1 = mapPut(exM, b, [nth(1n, ir), nth(1n, st0), nth(2n, st0)]);
    return xaAirR2DomWalk(tail(rpo), blocks, idom, predCnt, predsM, instTgts, lenM, defM, vt, ex1, ed1, (al_truthy(chg) ? chg : nth(2n, ir)));
  }
}

/** Public entry R2-B1: Post-PTW dominator BCE + multi-pred wrap-join BCE + window-interior BCE + s32/non-neg interval folding. */
export function xaAirOptR2PostDomFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    if ((nb < 2n)) {
      return fn;
    } else {
      const blkidx = xaAirFnBlkidx(fn);
      const vt = xaAirFnValtbl(fn);
      const pri = xaAirOptBlksPri(blocks, blkidx);
      const lenM = xaAirBpObjlenDefBlk(blocks, 0n, nb, vt, new Map());
      const sc = xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map());
      const predCnt = xaAirOptLDpPredCounts(blocks, 0n, nb, blkidx, new Map());
      const predsM = xaAirR2uPreds(blocks, 0n, nb, blkidx, new Map());
      const instTgts = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
      const wr = xaAirR2DomWalk(nth(1n, pri), blocks, nth(2n, pri), predCnt, predsM, instTgts, lenM, nth(0n, sc), vt, new Map(), new Map(), null);
      if ((!al_truthy(tail(wr)))) {
        return fn;
      } else {
        const nblks = xaAirR2ApplyEdits(blocks, 0n, nb, head(wr), null);
        return xaAirOptLFnCore(xaAirOptRebuildFn(fn, nblks));
      }
    }
  }
}

export function xaAirR2ApplyEdits(blocks: readonly unknown[], b: bigint, nb: bigint, edits: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirR2ApplyEdits(blocks, al_wrap((b + 1n)), nb, edits, cons((edits.has(b) ? (edits.get(b) ?? null) : al_vec_ref(blocks, b)), acc));
  }
}

/** R2-B2: Hoist metadata-free constant `(l.trunc (type i8|i16|i32) (imm-i K))` from single-preheader loop bodies into preheader. */
// local
function xaAirR2ChStrip(insts: readonly unknown[], i: bigint, n: bigint, kept: unknown, hoisted: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirListToVec(reverse(kept)), reverse(hoisted));
  } else {
    const ins = al_vec_ref(insts, i);
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const dty = ((pairp(ds) && (tail(ds) === null)) ? al_str(xaAirVDstType(head(ds))) : "");
    if ((al_equal(al_str(xaAirInstOp(ins)), "l.trunc") &&
      (xaListLen(as) === 2n) &&
      (xaAirInstFacts(ins) === null) &&
      (xaAirInstAttrs(ins) === null) &&
      (al_equal(dty, "i8") || al_equal(dty, "i16") || al_equal(dty, "i32")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) {
      return xaAirR2ChStrip(insts, al_wrap((i + 1n)), n, kept, cons(ins, hoisted));
    } else {
      return xaAirR2ChStrip(insts, al_wrap((i + 1n)), n, cons(ins, kept), hoisted);
    }
  }
}

// local
function xaAirR2ChScan(blocks: readonly unknown[], b: bigint, nb: bigint, idom: unknown, preM: unknown, edits: unknown, appM: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [edits, appM, chg];
  } else {
    const pid = (idom.get(b) ?? null);
    const pre = ((pid === null) ? null : (preM.get(pid) ?? null));
    if ((pre === null)) {
      return xaAirR2ChScan(blocks, al_wrap((b + 1n)), nb, idom, preM, edits, appM, chg);
    } else {
      const blk = al_vec_ref(blocks, b);
      const r = xaAirR2ChStrip(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), null, null);
      if ((tail(r) === null)) {
        return xaAirR2ChScan(blocks, al_wrap((b + 1n)), nb, idom, preM, edits, appM, chg);
      } else {
        const nbk = xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          head(r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        );
        return xaAirR2ChScan(blocks, al_wrap((b + 1n)), nb, idom, preM, mapPut(edits, b, nbk), mapPut(appM, pre, xaAppendFast((appM.get(pre) ?? null), tail(r))), true);
      }
    }
  }
}

// local
function xaAirR2ChPreMap(blocks: readonly unknown[], b: bigint, nb: bigint, idom: unknown, instTgts: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blocks, b);
    const bn = al_str(xaAirBlkName(blk));
    const ok = (
      (b > 0n)
        ? (
          al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "loop-header"))
            ? (
              al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))) &&
              al_bool((!instTgts.has(bn)))
            )
            : null
        )
        : null
    );
    const pb = (al_truthy(ok) ? (idom.get(b) ?? null) : null);
    const ptm = ((pb === null) ? null : xaAirBlkTerm(al_vec_ref(blocks, pb)));
    const pOk = (
      al_bool((!(ptm === null))) &&
      (
        al_equal(al_str(xaAirTermOp(ptm)), "jump") &&
        (pairp(xaAirTermArgs(ptm)) && al_equal(al_str(xaAirVOpArg1(head(xaAirTermArgs(ptm)))), bn))
      )
    );
    return xaAirR2ChPreMap(blocks, al_wrap((b + 1n)), nb, idom, instTgts, (al_truthy(pOk) ? mapPut(m, b, pb) : m));
  }
}

export function xaAirOptR2ConstHoistFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    if ((nb < 3n)) {
      return fn;
    } else {
      const blkidx = xaAirFnBlkidx(fn);
      const idom = nth(2n, xaAirOptBlksPri(blocks, blkidx));
      const preM = xaAirR2ChPreMap(blocks, 1n, nb, idom, xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map()), new Map());
      if ((al_len(preM) === 0n)) {
        return fn;
      } else {
        const r = xaAirR2ChScan(blocks, 1n, nb, idom, preM, new Map(), new Map(), null);
        if ((!(al_truthy(nth(2n, r))))) {
          return fn;
        } else {
          return xaAirOptRebuildFn(fn, xaAirR2ChApply(blocks, 0n, nb, nth(0n, r), nth(1n, r), null));
        }
      }
    }
  }
}

// local
function xaAirR2ChApply(blocks: readonly unknown[], b: bigint, nb: bigint, edits: unknown, appM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const b0 = (edits.has(b) ? (edits.get(b) ?? null) : al_vec_ref(blocks, b));
    const ex = (appM.get(b) ?? null);
    const b1 = (
      (ex === null)
        ? b0
        : xaAirMkBlk(
          b,
          xaAirBlkName(b0),
          xaAirBlkParams(b0),
          xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(xaAirBlkInsts(b0), 0n, al_len(xaAirBlkInsts(b0)), null)), ex)),
          xaAirBlkTerm(b0),
          xaAirBlkAttrs(b0)
        )
    );
    return xaAirR2ChApply(blocks, al_wrap((b + 1n)), nb, edits, appM, cons(b1, acc));
  }
}

