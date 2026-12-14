// [Alien pure view (ts) | 314 fns, 0 structs | 0 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_map_fold(fn: any, init: any, m: any): any { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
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

/** Integer key of instruction `i` of block `b` in the per-function action maps. */
export function xaAirSroaKey(b: unknown, i: unknown): unknown {
  return al_wrap((al_wrap((b * 1048576n)) + i));
}

/** Variable name of a `(var name)` operand, or nil for any other operand. */
export function xaAirSroaVname(op: unknown): unknown {
  if ((pairp(op) && al_eq(head(op), sym("var")))) {
    return nth(1n, op);
  } else {
    return null;
  }
}

/**
 * Fixnum payload of an `(imm-i k)` operand, or nil (also for a 64-bit literal outside the fixnum range, so constant
 * folding never feeds a BigInt to the `fx*` ops).
 */
export function xaAirSroaImmInt(op: unknown): unknown {
  if ((pairp(op) &&
    al_eq(head(op), sym("imm-i")) &&
    numberp(nth(1n, op)) &&
    (!(f64p(nth(1n, op)))) &&
    al_truthy(xaAirLFixnumFits(nth(1n, op))))) {
    return nth(1n, op);
  } else {
    return null;
  }
}

/** Type string of an `(imm-type T)` operand, or nil. */
export function xaAirSroaImmType(op: unknown): unknown {
  if ((pairp(op) && al_eq(head(op), sym("imm-type")))) {
    return al_str(nth(1n, op));
  } else {
    return null;
  }
}

/** Single destination name of an instruction, or nil when it has none or several. */
export function xaAirSroaDst1(ins: unknown): unknown {
  const dsts = xaAirInstDsts(ins);
  if ((pairp(dsts) && (tail(dsts) === null))) {
    return xaAirVDstName(head(dsts));
  } else {
    return null;
  }
}

/**
 * True when a field operand of AIR type `ty` can stand in for a read: a variable, or an immediate one instruction
 * rematerializes (`h.const` for `val`, `l.add k 0` for `i64`).
 */
export function xaAirSroaOpOkP(op: unknown, ty: unknown): unknown {
  const tag = (pairp(op) ? head(op) : null);
  if (al_eq(tag, sym("var"))) {
    return true;
  } else if (al_equal(ty, "i64")) {
    return al_eq(tag, sym("imm-i"));
  } else if (al_equal(ty, "val")) {
    return (
      al_eq(tag, sym("imm-i")) ||
      (al_eq(tag, sym("imm-nil")) || (al_eq(tag, sym("imm-t")) || al_eq(tag, sym("imm-sym"))))
    );
  } else {
    return null;
  }
}

/**
 * Root record of one candidate: (kind tag hdr slots elems ptr def-key del-keys). `slots` maps a tagged byte offset to
 * `(type . operand)`, `elems` holds the pair fields `(car cdr)`, `ptr` names the raw allocation (or nil), `def-key`
 * keys the defining instruction and `del-keys` the allocation and its initializing stores.
 */
export function xaAirSroaMkRoot(kind: unknown, tag: unknown, hdr: unknown, slots: unknown, elems: unknown, ptr: unknown, defKey: unknown, delKeys: unknown): unknown {
  return [kind, tag, hdr, slots, elems, ptr, defKey, delKeys];
}

/** Kind name of a root record. */
export function xaAirSroaRKind(r: unknown): unknown {
  return nth(0n, r);
}

/** Pointer tag of a root record. */
export function xaAirSroaRTag(r: unknown): unknown {
  return nth(1n, r);
}

/** Header word of a root record (nil for a pair). */
export function xaAirSroaRHdr(r: unknown): unknown {
  return nth(2n, r);
}

/** Tagged-offset slot map of a root record. */
export function xaAirSroaRSlots(r: unknown): unknown {
  return nth(3n, r);
}

/** Pair fields `(car cdr)` of a root record. */
export function xaAirSroaRElems(r: unknown): unknown {
  return nth(4n, r);
}

/** Header kind name of a scalar-replaceable raw allocation (raw i64/f64 struct or boxed vector), or nil. */
export function xaAirSroaHdrKind(hdr: unknown): unknown {
  const k = (hdr & 255n);
  if ((k === 152n)) {
    return "raw-i64-struct";
  } else if ((k === 120n)) {
    return "raw-f64-struct";
  } else if ((k === 104n)) {
    return "vec";
  } else {
    return null;
  }
}

/**
 * Static result of an `h.is` / `h.check` kind test on a root ('yes, 'no, or nil when undecided), evaluated exactly as
 * H-to-L lowers the test (`xa-air-h2l-kind-spec`): a pair has pointer tag 1, every other root pointer tag 5 and the
 * header subtag of its kind (so `vec` also holds for a raw struct), and a fresh record is never nil or a number.
 */
export function xaAirSroaKindTest(r: unknown, k: unknown): unknown {
  const spec = xaAirH2lKindSpec(k);
  const tag = xaAirSroaRTag(r);
  const hdr = xaAirSroaRHdr(r);
  const sub = ((hdr === null) ? null : (hdr & 248n));
  if ((spec === null)) {
    return null;
  } else if (al_eq(head(spec), sym("word"))) {
    return sym("no");
  } else if (al_eq(head(spec), sym("tag"))) {
    if (al_equal(tail(spec), tag)) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else if (al_eq(head(spec), sym("subtags"))) {
    if ((al_equal(tag, 5n) && (!(sub === null)) && al_truthy(xaAirSroaIntInP(sub, tail(spec))))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else if (al_eq(head(spec), sym("number"))) {
    return sym("no");
  } else if (al_eq(head(spec), sym("list"))) {
    if (al_equal(tag, 1n)) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else {
    return null;
  }
}

/** Static truth of an `h.refine` / `h.check` fact on a root: kind and pointer-tag facts are decided, any other fact is not. */
export function xaAirSroaFactTest(r: unknown, f: unknown): unknown {
  if ((pairp(f) && al_equal(head(f), "kind"))) {
    return xaAirSroaKindTest(r, nth(1n, f));
  } else if ((pairp(f) && al_equal(head(f), "tag"))) {
    if (al_equal(nth(1n, f), xaAirSroaRTag(r))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else {
    return null;
  }
}

/** Adds one to `cnt[name]` for each `(var name)` of `ops` (block-reference arguments included) that `keys` holds. */
export function xaAirSroaCountRefs(ops: unknown, keys: unknown, cnt: unknown): unknown {
  if ((ops === null)) {
    return cnt;
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    if (al_eq(tag, sym("var"))) {
      const nm = nth(1n, op);
      const c = (cnt.get(nm) ?? null);
      return xaAirSroaCountRefs(tail(ops), keys, (keys.has(nm) ? mapPut(cnt, nm, al_wrap((((c === null) ? 0n : c) + 1n))) : cnt));
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaAirSroaCountRefs(xaAppendFast(nth(2n, op), tail(ops)), keys, cnt);
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaAirSroaCountRefs(cons(nth(2n, op), tail(ops)), keys, cnt);
    } else {
      return xaAirSroaCountRefs(tail(ops), keys, cnt);
    }
  }
}

/** Pass A over one block: indexes `l.alloc` results as `name -> (blk idx size hdr)`. */
export function xaAirSroaScanAllocs(insts: unknown, i: unknown, n: unknown, b: unknown, allocs: unknown): unknown {
  if ((i >= n)) {
    return allocs;
  } else {
    const ins = al_vec_ref(insts, i);
    const args = xaAirInstArgs(ins);
    const d0 = xaAirSroaDst1(ins);
    const ok = (
      al_bool((!(d0 === null))) &&
      (
        al_equal(al_str(xaAirInstOp(ins)), "l.alloc") &&
        (
          al_bool((xaListLen(args) === 2n)) &&
          (
            al_bool((!(xaAirSroaImmInt(nth(0n, args)) === null))) &&
            al_bool((!(xaAirSroaImmInt(nth(1n, args)) === null)))
          )
        )
      )
    );
    return xaAirSroaScanAllocs(insts, al_wrap((i + 1n)), n, b, (
      al_truthy(ok)
        ? mapPut(allocs, d0, [b, i, xaAirSroaImmInt(nth(0n, args)), xaAirSroaImmInt(nth(1n, args))])
        : allocs
    ));
  }
}

/**
 * Pass B over one block: for every `l.alloc` pointer, records its `l.store`s `(b i type off val)` and `l.tag`s
 * `(b i dst tag)` and counts every reference. Returns `(stores tags refs)`.
 */
export function xaAirSroaScanPtrUses(insts: unknown, i: unknown, n: unknown, b: unknown, allocs: unknown, st: unknown): unknown {
  if ((i >= n)) {
    return st;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const p = (pairp(args) ? xaAirSroaVname((al_equal(op, "l.tag") ? head(args) : nth(1n, args))) : null);
    const hit = (al_bool((!(p === null))) && al_bool(allocs.has(p)));
    const refs = xaAirSroaCountRefs(args, allocs, nth(2n, st));
    const stores = (
      (al_truthy(hit) &&
        al_equal(op, "l.store") &&
        (xaListLen(args) === 4n) &&
        (!(xaAirSroaImmType(nth(0n, args)) === null)) &&
        (!(xaAirSroaImmInt(nth(2n, args)) === null)))
        ? mapPut(nth(0n, st), p, cons(
          [b, i, xaAirSroaImmType(nth(0n, args)), xaAirSroaImmInt(nth(2n, args)), nth(3n, args)],
          ((nth(0n, st)).get(p) ?? null)
        ))
        : nth(0n, st)
    );
    const tags = (
      (al_truthy(hit) &&
        al_equal(op, "l.tag") &&
        (xaListLen(args) === 2n) &&
        (!(xaAirSroaDst1(ins) === null)) &&
        (!(xaAirSroaImmInt(nth(1n, args)) === null)))
        ? mapPut(nth(1n, st), p, cons([b, i, xaAirSroaDst1(ins), xaAirSroaImmInt(nth(1n, args))], ((nth(1n, st)).get(p) ?? null)))
        : nth(1n, st)
    );
    return xaAirSroaScanPtrUses(insts, al_wrap((i + 1n)), n, b, allocs, [stores, tags, refs]);
  }
}

/**
 * Folds a raw allocation's stores into a tagged-offset slot map plus the keys to delete, or nil when a store is not an
 * 8-byte aligned in-bounds i64/val/f64 field write between the allocation `ai` and the tag `ti` of block `ab`, writes a
 * slot twice, or stores a value no read can rematerialize.
 */
export function xaAirSroaStoreSlots(sts: unknown, ab: unknown, ai: unknown, ti: unknown, size: unknown, tag: unknown, slots: unknown, dels: unknown): unknown {
  if ((sts === null)) {
    return cons(slots, dels);
  } else {
    const s = head(sts);
    const ty = nth(2n, s);
    const off = nth(3n, s);
    const key = al_wrap((off - tag));
    if (((nth(0n, s) === ab) &&
      (nth(1n, s) > ai) &&
      (nth(1n, s) < ti) &&
      (al_equal(ty, "i64") || al_equal(ty, "val") || al_equal(ty, "f64")) &&
      (off >= 8n) &&
      (al_wrap((off + 8n)) <= size) &&
      (al_mod(off, 8n) === 0n) &&
      (!slots.has(key)) &&
      al_truthy(xaAirSroaOpOkP(nth(4n, s), ty)))) {
      return xaAirSroaStoreSlots(tail(sts), ab, ai, ti, size, tag, mapPut(slots, key, cons(ty, nth(4n, s))), cons(xaAirSroaKey(nth(0n, s), nth(1n, s)), dels));
    } else {
      return null;
    }
  }
}

/**
 * Root record `(name . record)` of one tagged raw allocation, or nil when its tag, header, stores or reference count
 * (every reference must be one of its own initializing stores or its single `l.tag`) disqualify it.
 */
export function xaAirSroaAllocRoot(p: unknown, ainfo: unknown, stores: unknown, tags: unknown, refs: unknown): unknown {
  const tg = (tags.get(p) ?? null);
  const sts = (stores.get(p) ?? null);
  const nref = (refs.get(p) ?? null);
  const ab = nth(0n, ainfo);
  const ai = nth(1n, ainfo);
  const size = nth(2n, ainfo);
  const hdr = nth(3n, ainfo);
  const kind = xaAirSroaHdrKind(hdr);
  if ((pairp(tg) &&
    (tail(tg) === null) &&
    (!(kind === null)) &&
    (nth(3n, head(tg)) === 5n) &&
    (nth(0n, head(tg)) === ab) &&
    (al_wrap(al_div(hdr, 256n)) === size) &&
    (!(nref === null)) &&
    (nref === al_wrap((xaListLen(sts) + 1n))))) {
    const sr = xaAirSroaStoreSlots(sts, ab, ai, nth(1n, head(tg)), size, 5n, new Map(), null);
    if ((sr === null)) {
      return null;
    } else {
      return cons(
        nth(2n, head(tg)),
        xaAirSroaMkRoot(kind, 5n, hdr, head(sr), null, p, xaAirSroaKey(ab, nth(1n, head(tg))), cons(xaAirSroaKey(ab, ai), tail(sr)))
      );
    }
  } else {
    return null;
  }
}

/** Element slots of an `h.vec.new` root (element k at tagged offset 11+8k), or nil when an element cannot be read back. */
export function xaAirSroaVecSlots(args: unknown, k: unknown, slots: unknown): unknown {
  if ((args === null)) {
    return slots;
  } else if ((!(al_truthy(xaAirSroaOpOkP(head(args), "val"))))) {
    return null;
  } else {
    return xaAirSroaVecSlots(tail(args), al_wrap((k + 1n)), mapPut(slots, al_wrap((11n + al_wrap((k * 8n)))), cons("val", head(args))));
  }
}

/** Root record of a fresh composite value instruction (`h.vec.new` boxed vector or `h.cons` pair), or nil. */
export function xaAirSroaValueRoot(op: unknown, args: unknown, key: unknown): unknown {
  if ((al_equal(op, "h.cons") &&
    (xaListLen(args) === 2n) &&
    al_truthy(xaAirSroaOpOkP(nth(0n, args), "val")) &&
    al_truthy(xaAirSroaOpOkP(nth(1n, args), "val")))) {
    return xaAirSroaMkRoot("pair", 1n, null, new Map(), args, null, key, null);
  } else if ((al_equal(op, "h.vec.new") && pairp(args))) {
    const n = xaListLen(args);
    const slots = xaAirSroaVecSlots(args, 0n, mapPut(new Map(), 3n, cons("i64", [sym("imm-i"), n])));
    if ((slots === null)) {
      return null;
    } else {
      return xaAirSroaMkRoot("vec", 5n, al_wrap((al_wrap((al_wrap((16n + al_wrap((n * 8n)))) * 256n)) + 104n)), slots, null, null, key, null);
    }
  } else {
    return null;
  }
}

/**
 * Pass C over one block: collects composite value roots, the `h.refine` / `h.check` forwarding pairs `(dst . src)` and
 * `h.const` integer and symbol constants. Returns `(roots names fwds)`.
 */
export function xaAirSroaScanValues(insts: unknown, i: unknown, n: unknown, b: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const d0 = xaAirSroaDst1(ins);
    const r = ((d0 === null) ? null : xaAirSroaValueRoot(op, args, xaAirSroaKey(b, i)));
    const src = ((d0 === null) ? null : (al_equal(op, "h.refine") ? xaAirSroaVname(head(args)) : (al_equal(op, "h.check") ? xaAirSroaVname(nth(1n, args)) : null)));
    return xaAirSroaScanValues(insts, al_wrap((i + 1n)), n, b, [
      ((r === null) ? nth(0n, acc) : mapPut(nth(0n, acc), d0, r)),
      ((r === null) ? nth(1n, acc) : cons(d0, nth(1n, acc))),
      ((src === null) ? nth(2n, acc) : cons(cons(d0, src), nth(2n, acc)))
    ]);
  }
}

/** Adds the raw allocation roots of `ps` (allocation pointer names) to `(roots names fwds)`. */
export function xaAirSroaAddAllocRoots(ps: unknown, allocs: unknown, st: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const pr = xaAirSroaAllocRoot(head(ps), (allocs.get(head(ps)) ?? null), nth(0n, st), nth(1n, st), nth(2n, st));
    return xaAirSroaAddAllocRoots(tail(ps), allocs, st, (
      (pr === null)
        ? acc
        : [mapPut(nth(0n, acc), head(pr), tail(pr)), cons(head(pr), nth(1n, acc)), nth(2n, acc)]
    ));
  }
}

/** Discovery pass C over all blocks: composite value roots and forwarding pairs. Returns `(roots names fwds)`. */
export function xaAirSroaValuesLoop(blocks: unknown, b: unknown, nb: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirSroaValuesLoop(blocks, al_wrap((b + 1n)), nb, xaAirSroaScanValues(insts, 0n, al_len(insts), b, acc));
  }
}

/** Discovery pass B over all blocks (terminators included in the reference counts). Returns `(stores tags refs)`. */
export function xaAirSroaPtrLoop(blocks: unknown, b: unknown, nb: unknown, allocs: unknown, st: unknown): unknown {
  if ((b >= nb)) {
    return st;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const st1 = xaAirSroaScanPtrUses(insts, 0n, al_len(insts), b, allocs, st);
    const refs = xaAirSroaCountRefs(xaAirTermArgs(xaAirBlkTerm(blk)), allocs, nth(2n, st1));
    return xaAirSroaPtrLoop(blocks, al_wrap((b + 1n)), nb, allocs, [nth(0n, st1), nth(1n, st1), refs]);
  }
}

/** Collects the `l.alloc` pointers of all blocks as `name -> (blk idx size hdr)`. */
export function xaAirSroaAllocsLoop(blocks: unknown, b: unknown, nb: unknown, allocs: unknown): unknown {
  if ((b >= nb)) {
    return allocs;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirSroaAllocsLoop(blocks, al_wrap((b + 1n)), nb, xaAirSroaScanAllocs(insts, 0n, al_len(insts), b, allocs));
  }
}

/** Runs candidate discovery over a function's blocks. Returns `(roots names fwds)`. */
export function xaAirSroaDiscover(blocks: unknown, nb: unknown): unknown {
  const acc = xaAirSroaValuesLoop(blocks, 0n, nb, [new Map(), null, null]);
  const allocs = xaAirSroaAllocsLoop(blocks, 0n, nb, new Map());
  if ((al_len(allocs) === 0n)) {
    return acc;
  } else {
    const st = xaAirSroaPtrLoop(blocks, 0n, nb, allocs, [new Map(), new Map(), new Map()]);
    return xaAirSroaAddAllocRoots(mapKeys(nth(1n, st)), allocs, st, acc);
  }
}

/** Records every block-reference target of `ops` (and its argument list) into `inc` (name -> list of arg lists). */
export function xaAirSroaEdges(ops: unknown, inc: unknown): unknown {
  if ((ops === null)) {
    return inc;
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    if (al_eq(tag, sym("blk-ref"))) {
      return xaAirSroaEdges(tail(ops), mapPut(inc, nth(1n, op), cons(nth(2n, op), (inc.get(nth(1n, op)) ?? null))));
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaAirSroaEdges(cons(nth(2n, op), tail(ops)), inc);
    } else {
      return xaAirSroaEdges(tail(ops), inc);
    }
  }
}

/** Marks block-reference targets of instruction operands (handlers) as ineligible for parameter aliasing. */
export function xaAirSroaInstTargets(insts: unknown, i: unknown, n: unknown, badt: unknown): unknown {
  if ((i >= n)) {
    return badt;
  } else {
    return xaAirSroaInstTargets(insts, al_wrap((i + 1n)), n, xaAirSroaMarkEdgeTargets(xaAirInstArgs(al_vec_ref(insts, i)), badt));
  }
}

/** Adds every block-reference target name of `ops` to the set `badt`. */
export function xaAirSroaMarkEdgeTargets(ops: unknown, badt: unknown): unknown {
  if ((ops === null)) {
    return badt;
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    if (al_eq(tag, sym("blk-ref"))) {
      return xaAirSroaMarkEdgeTargets(tail(ops), mapPut(badt, nth(1n, op), true));
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaAirSroaMarkEdgeTargets(cons(nth(2n, op), tail(ops)), badt);
    } else {
      return xaAirSroaMarkEdgeTargets(tail(ops), badt);
    }
  }
}

/**
 * Builds `(inc . badt)`: the terminator edges into each block and the blocks whose parameters may not alias (entry,
 * handler blocks and instruction-level targets).
 */
export function xaAirSroaCfgLoop(blocks: unknown, b: unknown, nb: unknown, inc: unknown, badt: unknown): unknown {
  if ((b >= nb)) {
    return cons(inc, badt);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const badt1 = (
      ((b === 0n) || al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))
        ? mapPut(badt, xaAirBlkName(blk), true)
        : badt
    );
    return xaAirSroaCfgLoop(blocks, al_wrap((b + 1n)), nb, xaAirSroaEdges(xaAirTermArgs(xaAirBlkTerm(blk)), inc), xaAirSroaInstTargets(insts, 0n, al_len(insts), badt1));
  }
}

/** Forwards aliases through `h.refine` / `h.check` pairs. Returns `(alias . changed)`. */
export function xaAirSroaAliasFwds(fwds: unknown, alias: unknown, chg: unknown): unknown {
  if ((fwds === null)) {
    return cons(alias, chg);
  } else {
    const f = head(fwds);
    const r = (alias.get(tail(f)) ?? null);
    if (((r === null) || alias.has(head(f)))) {
      return xaAirSroaAliasFwds(tail(fwds), alias, chg);
    } else {
      return xaAirSroaAliasFwds(tail(fwds), mapPut(alias, head(f), r), true);
    }
  }
}

/** Common root of argument `j` over every incoming argument list, or nil when one is missing or not an alias of it. */
export function xaAirSroaCommonRoot(arglists: unknown, j: unknown, alias: unknown, root: unknown): unknown {
  if ((arglists === null)) {
    return root;
  } else {
    const nm = xaAirSroaVname(nth(j, head(arglists)));
    const r = ((nm === null) ? null : (alias.get(nm) ?? null));
    if (((r === null) || ((!(root === null)) && (!(al_equal(r, root)))))) {
      return null;
    } else {
      return xaAirSroaCommonRoot(tail(arglists), j, alias, r);
    }
  }
}

/**
 * Aliases each parameter of one block whose incoming arguments all alias one root; records it in `pmap`
 * (name -> (block . index)). Returns `(alias pmap changed)`.
 */
export function xaAirSroaAliasBparams(ps: unknown, j: unknown, bname: unknown, arglists: unknown, nps: unknown, alias: unknown, pmap: unknown, chg: unknown): unknown {
  if ((ps === null)) {
    return [alias, pmap, chg];
  } else {
    const nm = xaAirVParamName(head(ps));
    const r = ((alias.has(nm) || (arglists === null)) ? null : xaAirSroaCommonRoot(arglists, j, alias, null));
    const lensOk = xaAirSroaArgLensP(arglists, nps);
    if (((!(r === null)) && al_truthy(lensOk))) {
      return xaAirSroaAliasBparams(tail(ps), al_wrap((j + 1n)), bname, arglists, nps, mapPut(alias, nm, r), mapPut(pmap, nm, cons(bname, j)), true);
    } else {
      return xaAirSroaAliasBparams(tail(ps), al_wrap((j + 1n)), bname, arglists, nps, alias, pmap, chg);
    }
  }
}

/** True when every incoming argument list has exactly `n` entries. */
export function xaAirSroaArgLensP(arglists: unknown, n: unknown): unknown {
  if ((arglists === null)) {
    return true;
  } else if ((!(xaListLen(head(arglists)) === n))) {
    return null;
  } else {
    return xaAirSroaArgLensP(tail(arglists), n);
  }
}

/** One parameter-aliasing sweep over all eligible blocks. Returns `(alias pmap changed)`. */
export function xaAirSroaAliasBlocks(blocks: unknown, b: unknown, nb: unknown, inc: unknown, badt: unknown, alias: unknown, pmap: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [alias, pmap, chg];
  } else {
    const blk = al_vec_ref(blocks, b);
    const bname = xaAirBlkName(blk);
    const ps = xaAirBlkParams(blk);
    if (((ps === null) || badt.has(bname))) {
      return xaAirSroaAliasBlocks(blocks, al_wrap((b + 1n)), nb, inc, badt, alias, pmap, chg);
    } else {
      const r = xaAirSroaAliasBparams(ps, 0n, bname, (inc.get(bname) ?? null), xaListLen(ps), alias, pmap, chg);
      return xaAirSroaAliasBlocks(blocks, al_wrap((b + 1n)), nb, inc, badt, nth(0n, r), nth(1n, r), nth(2n, r));
    }
  }
}

/**
 * Alias fixpoint over forwarding instructions and block parameters (bounded by `fuel` sweeps).
 * Returns `(alias . pmap)`, `alias` mapping every alias name (roots included) to its root name.
 */
export function xaAirSroaAliasFix(blocks: unknown, inc: unknown, badt: unknown, fwds: unknown, alias: unknown, pmap: unknown, fuel: bigint): unknown {
  const fr = xaAirSroaAliasFwds(fwds, alias, null);
  const br = xaAirSroaAliasBlocks(blocks, 0n, al_len(blocks), inc, badt, head(fr), pmap, null);
  if (((fuel > 0n) && (al_truthy(tail(fr)) || al_truthy(nth(2n, br))))) {
    return xaAirSroaAliasFix(blocks, inc, badt, fwds, nth(0n, br), nth(1n, br), al_wrap((fuel - 1n)));
  } else {
    return cons(nth(0n, br), nth(1n, br));
  }
}

/** Seeds the alias map with each root naming itself. */
export function xaAirSroaSeedAlias(names: unknown, alias: unknown): unknown {
  if ((names === null)) {
    return alias;
  } else {
    return xaAirSroaSeedAlias(tail(names), mapPut(alias, head(names), head(names)));
  }
}

/** Active root record of an operand (an alias of a root in `good`), or nil. */
export function xaAirSroaOpRoot(op: unknown, ctx: unknown, good: unknown): unknown {
  const nm = xaAirSroaVname(op);
  const rn = ((nm === null) ? null : ((nth(1n, ctx)).get(nm) ?? null));
  if (((!(rn === null)) && good.has(rn))) {
    return ((nth(0n, ctx)).get(rn) ?? null);
  } else {
    return null;
  }
}

/** Known i64 integer of an operand (`imm-i` or a propagated i64 constant), or nil. */
export function xaAirSroaCiOf(op: unknown, ci: unknown): unknown {
  const k = xaAirSroaImmInt(op);
  if ((!(k === null))) {
    return k;
  } else {
    const nm = xaAirSroaVname(op);
    if ((nm === null)) {
      return null;
    } else {
      return (ci.get(nm) ?? null);
    }
  }
}

/** Known val constant of an operand as `(i . k)` or `(s . name)`, or nil. */
export function xaAirSroaCvOf(op: unknown, cv: unknown): unknown {
  const tag = (pairp(op) ? head(op) : null);
  if (al_eq(tag, sym("imm-i"))) {
    if ((xaAirSroaImmInt(op) === null)) {
      return null;
    } else {
      return cons(sym("i"), nth(1n, op));
    }
  } else if (al_eq(tag, sym("imm-sym"))) {
    return cons(sym("s"), al_str(nth(1n, op)));
  } else if (al_eq(tag, sym("var"))) {
    return (cv.get(nth(1n, op)) ?? null);
  } else {
    return null;
  }
}

/** Exact 2^k for k >= 0 (uses BigInt `*` so shifts >= 60 never wrap 61-bit fixnums). */
export function xaAirSroaPow2(k: bigint, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaAirSroaPow2(al_wrap((k - 1n)), (acc * 2n));
  }
}

/** Folds an `l.shr` / `l.and` of a non-negative known 61-bit i64 fixnum by an immediate shift/mask, or nil. */
export function xaAirSroaFoldI64(op: unknown, args: unknown, ci: unknown): unknown {
  const a = xaAirSroaCiOf(nth(0n, args), ci);
  const k = xaAirSroaImmInt(nth(1n, args));
  if (((a === null) || (k === null) || (a < 0n) || (k < 0n))) {
    return null;
  } else if ((al_equal(op, "l.shr") && (k < 64n))) {
    if ((k >= 60n)) {
      return 0n;
    } else {
      return (a >> (k & 63n));
    }
  } else if (al_equal(op, "l.and")) {
    return (a & k);
  } else {
    return null;
  }
}

/** Folds an integer comparison of two non-negative known i64 operands to 'true / 'false, or nil. */
export function xaAirSroaFoldCmp(op: unknown, args: unknown, ci: unknown): unknown {
  const a = xaAirSroaCiOf(nth(0n, args), ci);
  const b = xaAirSroaCiOf(nth(1n, args), ci);
  if (((a === null) || (b === null) || (a < 0n) || (b < 0n))) {
    return null;
  } else {
    const r = (al_equal(op, "l.eq") ? al_bool((a === b)) : (al_equal(op, "l.ne") ? al_bool((!(a === b))) : ((al_equal(op, "l.uge") || al_equal(op, "l.ge")) ? al_bool((a >= b)) : ((al_equal(op, "l.ugt") || al_equal(op, "l.gt")) ? al_bool((a > b)) : ((al_equal(op, "l.ule") || al_equal(op, "l.le")) ? al_bool((a <= b)) : ((al_equal(op, "l.ult") || al_equal(op, "l.lt")) ? al_bool((a < b)) : sym("none")))))));
    if (al_eq(r, sym("none"))) {
      return null;
    } else if (al_truthy(r)) {
      return sym("true");
    } else {
      return sym("false");
    }
  }
}

/** Folds a fixnum comparison or identity test of two known val constants to 'true / 'false, or nil. */
export function xaAirSroaFoldVcmp(op: unknown, args: unknown, cv: unknown): unknown {
  const a = xaAirSroaCvOf(nth(0n, args), cv);
  const b = xaAirSroaCvOf(nth(1n, args), cv);
  if (((a === null) || (b === null))) {
    return null;
  } else if (al_equal(op, "h.eq")) {
    if ((al_eq(head(a), head(b)) && al_equal(tail(a), tail(b)))) {
      return sym("true");
    } else {
      return sym("false");
    }
  } else if ((!(al_eq(head(a), sym("i")) && al_eq(head(b), sym("i"))))) {
    return null;
  } else if (al_equal(op, "h.fx.eq")) {
    if ((tail(a) === tail(b))) {
      return sym("true");
    } else {
      return sym("false");
    }
  } else if (al_equal(op, "h.fx.lt")) {
    if ((tail(a) < tail(b))) {
      return sym("true");
    } else {
      return sym("false");
    }
  } else if (al_equal(op, "h.fx.le")) {
    if ((tail(a) <= tail(b))) {
      return sym("true");
    } else {
      return sym("false");
    }
  } else if (al_equal(op, "h.fx.gt")) {
    if ((tail(a) > tail(b))) {
      return sym("true");
    } else {
      return sym("false");
    }
  } else if (al_equal(op, "h.fx.ge")) {
    if ((tail(a) >= tail(b))) {
      return sym("true");
    } else {
      return sym("false");
    }
  } else {
    return null;
  }
}

/**
 * Field operand a read of root `r` yields, or nil: `l.load` (type `ty`, tagged offset), `h.car` / `h.cdr`, or
 * `h.vec.ref` with a known non-negative index. A header read is resolved separately.
 */
export function xaAirSroaFieldOp(r: unknown, op: unknown, args: unknown, ci: unknown, cv: unknown): unknown {
  if (al_equal(op, "l.load")) {
    const ty = xaAirSroaImmType(nth(0n, args));
    const off = xaAirSroaImmInt(nth(2n, args));
    const s = (
      ((ty === null) || (off === null) || (!(xaListLen(args) === 3n)))
        ? null
        : (xaAirSroaRSlots(r).get(off) ?? null)
    );
    if ((pairp(s) && al_equal(head(s), ty))) {
      return tail(s);
    } else {
      return null;
    }
  } else if ((al_equal(op, "h.car") && al_equal(xaAirSroaRKind(r), "pair"))) {
    return nth(0n, xaAirSroaRElems(r));
  } else if ((al_equal(op, "h.cdr") && al_equal(xaAirSroaRKind(r), "pair"))) {
    return nth(1n, xaAirSroaRElems(r));
  } else if ((al_equal(op, "h.vec.ref") && al_equal(xaAirSroaRKind(r), "vec") && (xaListLen(args) === 2n))) {
    const kc = xaAirSroaCvOf(nth(1n, args), cv);
    const k = ((pairp(kc) && al_eq(head(kc), sym("i"))) ? tail(kc) : null);
    const s = (
      ((k === null) || (k < 0n))
        ? null
        : (xaAirSroaRSlots(r).get(al_wrap((11n + al_wrap((k * 8n))))) ?? null)
    );
    if ((pairp(s) && al_equal(head(s), "val"))) {
      return tail(s);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when an `l.load` of root `r` reads its header word. */
export function xaAirSroaHdrLoadP(r: unknown, args: unknown): unknown {
  return (
    al_bool((!(xaAirSroaRHdr(r) === null))) &&
    (
      al_bool((xaListLen(args) === 3n)) &&
      (
        al_equal(xaAirSroaImmType(nth(0n, args)), "i64") &&
        al_equal(xaAirSroaImmInt(nth(2n, args)), al_wrap((0n - xaAirSroaRTag(r))))
      )
    )
  );
}

/** Vector length of an active vector root, from its length slot, or nil. */
export function xaAirSroaVecLen(r: unknown): unknown {
  const s = (xaAirSroaRSlots(r).get(3n) ?? null);
  if ((al_equal(xaAirSroaRKind(r), "vec") && pairp(s) && al_equal(head(s), "i64"))) {
    return xaAirSroaImmInt(tail(s));
  } else {
    return null;
  }
}

/**
 * Records the constant facts one instruction defines given the active roots: header and field reads, kind tests,
 * vector lengths and the comparisons over them. Returns `(ci cv cb)`.
 */
export function xaAirSroaConstInst(ins: unknown, ctx: unknown, good: unknown, cs: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const d0 = xaAirSroaDst1(ins);
  const ci = nth(0n, cs);
  const cv = nth(1n, cs);
  const cb = nth(2n, cs);
  const r0 = (pairp(args) ? xaAirSroaOpRoot(head(args), ctx, good) : null);
  const r1 = ((pairp(args) && pairp(tail(args))) ? xaAirSroaOpRoot(nth(1n, args), ctx, good) : null);
  if (((d0 === null) || ci.has(d0) || cv.has(d0) || cb.has(d0))) {
    return cs;
  } else if (al_equal(op, "h.const")) {
    const c = xaAirSroaCvOf(head(args), cv);
    if ((c === null)) {
      return cs;
    } else {
      return [ci, mapPut(cv, d0, c), cb];
    }
  } else if (((!(r1 === null)) && al_equal(op, "l.load") && al_truthy(xaAirSroaHdrLoadP(r1, args)))) {
    return [mapPut(ci, d0, xaAirSroaRHdr(r1)), cv, cb];
  } else if (((!(r1 === null)) && al_equal(op, "l.load"))) {
    const f = xaAirSroaFieldOp(r1, op, args, ci, cv);
    const ty = xaAirSroaImmType(nth(0n, args));
    if ((f === null)) {
      return cs;
    } else if (al_equal(ty, "i64")) {
      const k = xaAirSroaCiOf(f, ci);
      if ((k === null)) {
        return cs;
      } else {
        return [mapPut(ci, d0, k), cv, cb];
      }
    } else if (al_equal(ty, "val")) {
      const c = xaAirSroaCvOf(f, cv);
      if ((c === null)) {
        return cs;
      } else {
        return [ci, mapPut(cv, d0, c), cb];
      }
    } else {
      return cs;
    }
  } else if (((!(r1 === null)) && al_equal(op, "h.is") && al_eq(xaAirVOpTag(head(args)), sym("imm-kind")))) {
    const k = xaAirSroaKindTest(r1, al_str(nth(1n, head(args))));
    if ((k === null)) {
      return cs;
    } else {
      return [ci, cv, mapPut(cb, d0, (al_eq(k, sym("yes")) ? sym("true") : sym("false")))];
    }
  } else if (((!(r0 === null)) && al_equal(op, "h.null?"))) {
    return [ci, cv, mapPut(cb, d0, sym("false"))];
  } else if (((!(r0 === null)) && al_equal(op, "h.vec.len"))) {
    const n = xaAirSroaVecLen(r0);
    if ((n === null)) {
      return cs;
    } else {
      return [ci, mapPut(cv, d0, cons(sym("i"), n)), cb];
    }
  } else if (((!(r0 === null)) &&
    (al_equal(op, "h.car") || al_equal(op, "h.cdr") || al_equal(op, "h.vec.ref")))) {
    const f = xaAirSroaFieldOp(r0, op, args, ci, cv);
    const c = ((f === null) ? null : xaAirSroaCvOf(f, cv));
    if ((c === null)) {
      return cs;
    } else {
      return [ci, mapPut(cv, d0, c), cb];
    }
  } else if ((al_equal(op, "l.shr") || al_equal(op, "l.and"))) {
    const k = xaAirSroaFoldI64(op, args, ci);
    if ((k === null)) {
      return cs;
    } else {
      return [mapPut(ci, d0, k), cv, cb];
    }
  } else if (((al_len(op) > 2n) && al_equal(al_sub(op, 0n, 2n), "l.") && (xaListLen(args) === 2n))) {
    const t1 = xaAirSroaFoldCmp(op, args, ci);
    if ((t1 === null)) {
      return cs;
    } else {
      return [ci, cv, mapPut(cb, d0, t1)];
    }
  } else if (((al_len(op) > 2n) && al_equal(al_sub(op, 0n, 2n), "h.") && (xaListLen(args) === 2n))) {
    const t1 = xaAirSroaFoldVcmp(op, args, cv);
    if ((t1 === null)) {
      return cs;
    } else {
      return [ci, cv, mapPut(cb, d0, t1)];
    }
  } else {
    return cs;
  }
}

/** Constant sweep over one block's instructions. */
export function xaAirSroaConstInsts(insts: unknown, i: unknown, n: unknown, ctx: unknown, good: unknown, cs: unknown): unknown {
  if ((i >= n)) {
    return cs;
  } else {
    return xaAirSroaConstInsts(insts, al_wrap((i + 1n)), n, ctx, good, xaAirSroaConstInst(al_vec_ref(insts, i), ctx, good, cs));
  }
}

/** Constant sweeps over all blocks, repeated (bounded by `fuel`) until no new fact appears. Returns `(ci cv cb)`. */
export function xaAirSroaConsts(blocks: unknown, b: unknown, nb: unknown, ctx: unknown, good: unknown, cs: unknown, fuel: bigint, n0: bigint): unknown {
  if ((b >= nb)) {
    const n1 = al_wrap((al_len(nth(0n, cs)) + al_wrap((al_len(nth(1n, cs)) + al_len(nth(2n, cs))))));
    if (((fuel > 0n) && (!(n1 === n0)))) {
      return xaAirSroaConsts(blocks, 0n, nb, ctx, good, cs, al_wrap((fuel - 1n)), n1);
    } else {
      return cs;
    }
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirSroaConsts(blocks, al_wrap((b + 1n)), nb, ctx, good, xaAirSroaConstInsts(insts, 0n, al_len(insts), ctx, good, cs), fuel, n0);
  }
}

/** Successor block names of one block under the decided branches of `cb` (instruction-level targets included). */
export function xaAirSroaSuccNames(blk: unknown, cb: unknown): unknown {
  const term = xaAirOptCfoldTerm(xaAirBlkTerm(blk), cb);
  const insts = xaAirBlkInsts(blk);
  return xaAirSroaInstSuccs(insts, 0n, al_len(insts), xaAirSroaEdgeNames(xaAirTermArgs(term), null));
}

/** Appends the instruction-level block-reference targets of `insts` to `acc`. */
export function xaAirSroaInstSuccs(insts: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirSroaInstSuccs(insts, al_wrap((i + 1n)), n, xaAirSroaEdgeNames(xaAirInstArgs(al_vec_ref(insts, i)), acc));
  }
}

/** Prepends the block-reference target names of `ops` to `acc`. */
export function xaAirSroaEdgeNames(ops: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    if (al_eq(tag, sym("blk-ref"))) {
      return xaAirSroaEdgeNames(tail(ops), cons(nth(1n, op), acc));
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaAirSroaEdgeNames(cons(nth(2n, op), tail(ops)), acc);
    } else {
      return xaAirSroaEdgeNames(tail(ops), acc);
    }
  }
}

/** Worklist reachability from the entry block over decided edges. Returns the set of reachable block names. */
export function xaAirSroaReach(work: unknown, blocks: unknown, blkidx: unknown, cb: unknown, seen: unknown): unknown {
  if ((work === null)) {
    return seen;
  } else {
    const nm = head(work);
    if (seen.has(nm)) {
      return xaAirSroaReach(tail(work), blocks, blkidx, cb, seen);
    } else {
      const bi = (blkidx.get(nm) ?? null);
      if ((bi === null)) {
        return xaAirSroaReach(tail(work), blocks, blkidx, cb, seen);
      } else {
        return xaAirSroaReach(xaAppendFast(xaAirSroaSuccNames(al_vec_ref(blocks, bi), cb), tail(work)), blocks, blkidx, cb, mapPut(seen, nm, true));
      }
    }
  }
}

/**
 * Positions of the operands of `args` that alias an active root, as a list of `(pos . root-name)`. An alias nested in
 * a `blk-ref` or `sw-arm` operand (an `h.case` target argument) gets position -1, which no use action accepts.
 */
export function xaAirSroaAliasArgs(args: unknown, j: unknown, ctx: unknown, good: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else {
    const op = head(args);
    const tag = (pairp(op) ? head(op) : null);
    const nm = xaAirSroaVname(op);
    const rn = ((nm === null) ? null : ((nth(1n, ctx)).get(nm) ?? null));
    return xaAirSroaAliasArgs(tail(args), al_wrap((j + 1n)), ctx, good, ((al_eq(tag, sym("blk-ref")) || al_eq(tag, sym("sw-arm"))) ? xaAirSroaAliasNested([op], ctx, good, acc) : (((!(rn === null)) && good.has(rn)) ? cons(cons(j, rn), acc) : acc)));
  }
}

/** Worklist walk of nested `blk-ref` / `sw-arm` operands: every active alias found is recorded at position -1. */
export function xaAirSroaAliasNested(ops: unknown, ctx: unknown, good: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    const nm = xaAirSroaVname(op);
    const rn = ((nm === null) ? null : ((nth(1n, ctx)).get(nm) ?? null));
    if (al_eq(tag, sym("blk-ref"))) {
      return xaAirSroaAliasNested(xaAppendFast(nth(2n, op), tail(ops)), ctx, good, acc);
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaAirSroaAliasNested(cons(nth(2n, op), tail(ops)), ctx, good, acc);
    } else if (((!(rn === null)) && good.has(rn))) {
      return xaAirSroaAliasNested(tail(ops), ctx, good, cons(cons(-1n, rn), acc));
    } else {
      return xaAirSroaAliasNested(tail(ops), ctx, good, acc);
    }
  }
}

/** Marks every root of a `(pos . root)` list bad. */
export function xaAirSroaMarkBad(hits: unknown, bad: unknown): unknown {
  if ((hits === null)) {
    return bad;
  } else {
    return xaAirSroaMarkBad(tail(hits), mapPut(bad, tail(head(hits)), true));
  }
}

/**
 * Rewrite action for one use of root `r` at operand `pos` of instruction `ins`, or nil when the use escapes:
 * 'del (a decided forwarding check whose result `alias` maps to the same root `rn`), `(rep inst)` or
 * `(val dst type operand)` for a field read.
 */
export function xaAirSroaUseAction(r: unknown, rn: unknown, pos: unknown, ins: unknown, cs: unknown, alias: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const dsts = xaAirInstDsts(ins);
  const src = xaAirInstSrc(ins);
  const ci = nth(0n, cs);
  const cv = nth(1n, cs);
  if ((pos < 0n)) {
    return null;
  } else if ((!(pairp(dsts) && (tail(dsts) === null)))) {
    return null;
  } else if (((al_equal(op, "h.refine") || al_equal(op, "h.check")) &&
    (!(al_equal((alias.get(xaAirVDstName(head(dsts))) ?? null), rn))))) {
    return null;
  } else if ((al_equal(op, "h.refine") && (pos === 0n) && al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-fact")))) {
    if (al_eq(xaAirSroaFactTest(r, nth(1n, nth(1n, args))), sym("yes"))) {
      return sym("del");
    } else {
      return null;
    }
  } else if ((al_equal(op, "h.check") && (pos === 1n) && al_eq(xaAirVOpTag(head(args)), sym("imm-kind")))) {
    if (al_eq(xaAirSroaKindTest(r, al_str(nth(1n, head(args)))), sym("yes"))) {
      return sym("del");
    } else {
      return null;
    }
  } else if ((al_equal(op, "h.is") && (pos === 1n) && al_eq(xaAirVOpTag(head(args)), sym("imm-kind")))) {
    const k = xaAirSroaKindTest(r, al_str(nth(1n, head(args))));
    if ((k === null)) {
      return null;
    } else {
      return [sym("rep"), xaAirOptHB1FoldInst(dsts, src, null, al_eq(k, sym("yes")))];
    }
  } else if ((al_equal(op, "h.null?") && (pos === 0n))) {
    return [sym("rep"), xaAirOptHB1FoldInst(dsts, src, null, null)];
  } else if ((al_equal(op, "l.load") && (pos === 1n) && al_truthy(xaAirSroaHdrLoadP(r, args)))) {
    return [
      sym("rep"),
      xaAirMkInst(dsts, "l.add", [[sym("imm-i"), xaAirSroaRHdr(r)], [sym("imm-i"), 0n]], null, src, null)
    ];
  } else if ((al_equal(op, "h.vec.len") && (pos === 0n) && (!(xaAirSroaVecLen(r) === null)))) {
    const c = [sym("imm-i"), xaAirSroaVecLen(r)];
    return [sym("rep"), xaAirMkInst(dsts, "h.const", [c], ["fix"], src, null)];
  } else if (((al_equal(op, "l.load") && (pos === 1n)) ||
    ((pos === 0n) && (al_equal(op, "h.car") || al_equal(op, "h.cdr") || al_equal(op, "h.vec.ref"))))) {
    const f = xaAirSroaFieldOp(r, op, args, ci, cv);
    const ty = (al_equal(op, "l.load") ? xaAirSroaImmType(nth(0n, args)) : "val");
    if ((f === null)) {
      return null;
    } else {
      return [sym("val"), xaAirVDstName(head(dsts)), ty, f];
    }
  } else {
    return null;
  }
}

/**
 * Classifies the instructions of one reachable block. Returns `(bad acts)`, `acts` mapping a root name to its list of
 * `(key . action)`.
 */
export function xaAirSroaClassifyInsts(insts: unknown, i: unknown, n: unknown, b: unknown, ctx: unknown, good: unknown, cs: unknown, bad: unknown, acts: unknown): unknown {
  if ((i >= n)) {
    return [bad, acts];
  } else {
    const ins = al_vec_ref(insts, i);
    const hits = xaAirSroaAliasArgs(xaAirInstArgs(ins), 0n, ctx, good, null);
    if ((hits === null)) {
      return xaAirSroaClassifyInsts(insts, al_wrap((i + 1n)), n, b, ctx, good, cs, bad, acts);
    } else if (pairp(tail(hits))) {
      return xaAirSroaClassifyInsts(insts, al_wrap((i + 1n)), n, b, ctx, good, cs, xaAirSroaMarkBad(hits, bad), acts);
    } else {
      const rn = tail(head(hits));
      const a = xaAirSroaUseAction(((nth(0n, ctx)).get(rn) ?? null), rn, head(head(hits)), ins, cs, nth(1n, ctx));
      if ((a === null)) {
        return xaAirSroaClassifyInsts(insts, al_wrap((i + 1n)), n, b, ctx, good, cs, mapPut(bad, rn, true), acts);
      } else {
        return xaAirSroaClassifyInsts(insts, al_wrap((i + 1n)), n, b, ctx, good, cs, bad, mapPut(acts, rn, cons(cons(xaAirSroaKey(b, i), a), (acts.get(rn) ?? null))));
      }
    }
  }
}

/**
 * Checks the block-reference arguments of a reachable terminator: an active alias may only flow into a parameter that
 * aliases the same root. Returns the updated bad set.
 */
export function xaAirSroaClassifyEdge(bname: unknown, args: unknown, j: unknown, ctx: unknown, good: unknown, bad: unknown): unknown {
  if ((args === null)) {
    return bad;
  } else {
    const nm = xaAirSroaVname(head(args));
    const rn = ((nm === null) ? null : ((nth(1n, ctx)).get(nm) ?? null));
    const pn = xaAirSroaParamNameAt(ctx, bname, j);
    const ok = (
      (rn === null)
        ? true
        : (
          (!good.has(rn))
            ? true
            : (
              ((!(pn === null)) && (nth(4n, ctx)).has(pn) && al_equal(((nth(1n, ctx)).get(pn) ?? null), rn))
                ? true
                : xaAirSroaGrpEdgeP(ctx, good, pn, rn)
            )
        )
    );
    return xaAirSroaClassifyEdge(bname, tail(args), al_wrap((j + 1n)), ctx, good, (al_truthy(ok) ? bad : mapPut(bad, rn, true)));
  }
}

/** True when root `rn` may flow into active phi-group parameter `pn`: a parameter or feeding root of the same group. */
export function xaAirSroaGrpEdgeP(ctx: unknown, good: unknown, pn: unknown, rn: unknown): unknown {
  const gid = ((pn === null) ? null : ((nth(6n, ctx)).get(pn) ?? null));
  return (
    (!(gid === null))
      ? (
        good.has(pn)
          ? (
            al_equal(((nth(6n, ctx)).get(rn) ?? null), gid)
              ? true
              : xaAirSroaIntInP(gid, ((nth(7n, ctx)).get(rn) ?? null))
          )
          : null
      )
      : null
  );
}

/** Name of parameter `j` of block `bname`, or nil. */
export function xaAirSroaParamNameAt(ctx: unknown, bname: unknown, j: unknown): unknown {
  const bi = ((nth(3n, ctx)).get(bname) ?? null);
  if ((bi === null)) {
    return null;
  } else {
    const p = nth(j, xaAirBlkParams(al_vec_ref(nth(2n, ctx), bi)));
    if ((p === null)) {
      return null;
    } else {
      return xaAirVParamName(p);
    }
  }
}

/** Checks all operands of a reachable terminator (decided branches folded first): a direct alias operand escapes. */
export function xaAirSroaClassifyTerm(ops: unknown, ctx: unknown, good: unknown, bad: unknown): unknown {
  if ((ops === null)) {
    return bad;
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    if (al_eq(tag, sym("blk-ref"))) {
      return xaAirSroaClassifyTerm(tail(ops), ctx, good, xaAirSroaClassifyEdge(nth(1n, op), nth(2n, op), 0n, ctx, good, bad));
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaAirSroaClassifyTerm(cons(nth(2n, op), tail(ops)), ctx, good, bad);
    } else {
      return xaAirSroaClassifyTerm(tail(ops), ctx, good, xaAirSroaMarkBad(xaAirSroaAliasArgs([op], 0n, ctx, good, null), bad));
    }
  }
}

/** Classifies every reachable block. Returns `(bad acts)`. */
export function xaAirSroaClassify(blocks: unknown, b: unknown, nb: unknown, ctx: unknown, good: unknown, cs: unknown, reach: unknown, bad: unknown, acts: unknown): unknown {
  if ((b >= nb)) {
    return [bad, acts];
  } else {
    const blk = al_vec_ref(blocks, b);
    if ((!reach.has(xaAirBlkName(blk)))) {
      return xaAirSroaClassify(blocks, al_wrap((b + 1n)), nb, ctx, good, cs, reach, bad, acts);
    } else {
      const insts = xaAirBlkInsts(blk);
      const r = xaAirSroaClassifyInsts(insts, 0n, al_len(insts), b, ctx, good, cs, bad, acts);
      const term = xaAirOptCfoldTerm(xaAirBlkTerm(blk), nth(2n, cs));
      const bad2 = xaAirSroaClassifyTerm(xaAirTermArgs(term), ctx, good, nth(0n, r));
      return xaAirSroaClassify(blocks, al_wrap((b + 1n)), nb, ctx, good, cs, reach, bad2, nth(1n, r));
    }
  }
}

/** Removes the roots of `names` that `bad` holds from the active set. Returns `(good . removed-any)`. */
export function xaAirSroaDropBad(names: unknown, bad: unknown, good: unknown, chg: unknown): unknown {
  if ((names === null)) {
    return cons(good, chg);
  } else if ((bad.has(head(names)) && good.has(head(names)))) {
    return xaAirSroaDropBad(tail(names), bad, mapDel(good, head(names)), true);
  } else {
    return xaAirSroaDropBad(tail(names), bad, good, chg);
  }
}

/**
 * Shrinks the active root set to a fixed point: constant facts and reachability come from the active roots only, and a
 * root with an escaping use in a reachable block leaves the set. Returns `(good cs reach acts)`.
 */
export function xaAirSroaSolve(ctx: unknown, good: unknown, fuel: bigint): unknown {
  const blocks = nth(2n, ctx);
  const nb = al_len(blocks);
  const cs = xaAirSroaConsts(blocks, 0n, nb, ctx, good, [new Map(), new Map(), new Map()], 6n, 0n);
  const reach = xaAirSroaReach([xaAirBlkName(al_vec_ref(blocks, 0n))], blocks, nth(3n, ctx), nth(2n, cs), new Map());
  const cr = xaAirSroaClassify(blocks, 0n, nb, ctx, good, cs, reach, new Map(), new Map());
  const dr = xaAirSroaDropBad(nth(5n, ctx), nth(0n, cr), good, null);
  const gp = xaAirSroaGrpProp(mapKeys(nth(8n, ctx)), nth(8n, ctx), head(dr), null);
  const chg = al_or(tail(dr), () => tail(gp));
  if ((al_truthy(chg) && (fuel > 0n) && (al_len(head(gp)) > 0n))) {
    return xaAirSroaSolve(ctx, head(gp), al_wrap((fuel - 1n)));
  } else {
    return [(al_truthy(chg) ? new Map() : good), cs, reach, nth(1n, cr)];
  }
}

/**
 * Drops every parameter of a phi group that has a parameter or feeding root outside the active set. Returns
 * `(good . removed-any)`.
 */
export function xaAirSroaGrpProp(gids: unknown, gmem: unknown, good: unknown, chg: unknown): unknown {
  if ((gids === null)) {
    return cons(good, chg);
  } else {
    const m = (gmem.get(head(gids)) ?? null);
    const dead = (
      al_bool((!(al_truthy(xaAirSroaAllInP(head(m), good))))) ||
      al_bool((!(al_truthy(xaAirSroaAllInP(tail(m), good)))))
    );
    const live = xaAirSroaAnyInP(head(m), good);
    if ((al_truthy(dead) && al_truthy(live))) {
      return xaAirSroaGrpProp(tail(gids), gmem, xaAirSroaDelAll(head(m), good), true);
    } else {
      return xaAirSroaGrpProp(tail(gids), gmem, good, chg);
    }
  }
}

/** True when the set `s` holds every name of `xs`. */
export function xaAirSroaAllInP(xs: unknown, s: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!s.has(head(xs)))) {
    return null;
  } else {
    return xaAirSroaAllInP(tail(xs), s);
  }
}

/** True when the set `s` holds some name of `xs`. */
export function xaAirSroaAnyInP(xs: unknown, s: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (s.has(head(xs))) {
    return true;
  } else {
    return xaAirSroaAnyInP(tail(xs), s);
  }
}

/** Removes every name of `xs` from the set `s`. */
export function xaAirSroaDelAll(xs: unknown, s: unknown): unknown {
  if ((xs === null)) {
    return s;
  } else {
    return xaAirSroaDelAll(tail(xs), (s.has(head(xs)) ? mapDel(s, head(xs)) : s));
  }
}

/**
 * Builds the rewrite tables of the surviving roots: `(act subst dead drop)` with `act` (key -> action), `subst`
 * (field read dst -> variable), `dead` (alias names) and `drop` (block name -> dropped parameter indices).
 */
export function xaAirSroaPlan(names: unknown, ctx: unknown, good: unknown, acts: unknown, tbl: unknown): unknown {
  if ((names === null)) {
    return tbl;
  } else {
    const rn = head(names);
    if ((!good.has(rn))) {
      return xaAirSroaPlan(tail(names), ctx, good, acts, tbl);
    } else {
      const r = ((nth(0n, ctx)).get(rn) ?? null);
      const act0 = xaAirSroaPlanDels(cons(nth(6n, r), nth(7n, r)), nth(0n, tbl));
      const st = xaAirSroaPlanActs((acts.get(rn) ?? null), act0, nth(1n, tbl));
      return xaAirSroaPlan(tail(names), ctx, good, acts, [head(st), tail(st), nth(2n, tbl), nth(3n, tbl)]);
    }
  }
}

/** Marks the defining, allocation and store instruction keys of a surviving root for deletion. */
export function xaAirSroaPlanDels(keys: unknown, act: unknown): unknown {
  if ((keys === null)) {
    return act;
  } else if ((head(keys) === null)) {
    return xaAirSroaPlanDels(tail(keys), act);
  } else {
    return xaAirSroaPlanDels(tail(keys), mapPut(act, head(keys), sym("del")));
  }
}

/** Adds one root's use actions to `act`, routing variable field reads into `subst`. Returns `(act . subst)`. */
export function xaAirSroaPlanActs(as: unknown, act: unknown, subst: unknown): unknown {
  if ((as === null)) {
    return cons(act, subst);
  } else {
    const k = head(head(as));
    const a = tail(head(as));
    if ((pairp(a) && al_eq(head(a), sym("val")) && al_eq(xaAirVOpTag(nth(3n, a)), sym("var")))) {
      return xaAirSroaPlanActs(tail(as), mapPut(act, k, sym("del")), mapPut(subst, nth(1n, a), nth(3n, a)));
    } else {
      return xaAirSroaPlanActs(tail(as), mapPut(act, k, a), subst);
    }
  }
}

/** Collects the dead alias names and dropped block parameters of the surviving roots by walking the alias names. */
export function xaAirSroaPlanAliases(anames: unknown, ctx: unknown, good: unknown, dead: unknown, drop: unknown): unknown {
  if ((anames === null)) {
    return cons(dead, drop);
  } else {
    const nm = head(anames);
    const rn = ((nth(1n, ctx)).get(nm) ?? null);
    const pp = ((nth(4n, ctx)).get(nm) ?? null);
    if ((!good.has(rn))) {
      return xaAirSroaPlanAliases(tail(anames), ctx, good, dead, drop);
    } else {
      return xaAirSroaPlanAliases(tail(anames), ctx, good, mapPut(dead, nm, true), ((pp === null) ? drop : mapPut(drop, head(pp), cons(tail(pp), (drop.get(head(pp)) ?? null)))));
    }
  }
}

/** Resolves an operand through the substitution map (bounded chain walk). */
export function xaAirSroaResolve(op: unknown, subst: unknown, fuel: bigint): unknown {
  const nm = xaAirSroaVname(op);
  const rep = ((nm === null) ? null : (subst.get(nm) ?? null));
  if (((rep === null) || (fuel <= 0n))) {
    return op;
  } else {
    return xaAirSroaResolve(rep, subst, al_wrap((fuel - 1n)));
  }
}

/** True when integer `j` occurs in list `xs`. */
export function xaAirSroaIntInP(j: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((head(xs) === j)) {
    return true;
  } else {
    return xaAirSroaIntInP(j, tail(xs));
  }
}

/** Substitutes operands under the plan `tbl`, dropping or expanding the arguments of removed or split parameters. */
export function xaAirSroaSubstOps(ops: unknown, tbl: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    return xaAirSroaSubstOps(tail(ops), tbl, cons(
      (al_eq(tag, sym("var")) ? xaAirSroaResolve(op, nth(1n, tbl), 64n) : (al_eq(tag, sym("blk-ref")) ? xaAirSroaSubstBlkRef(op, tbl) : ((al_eq(tag, sym("sw-arm")) && al_eq(xaAirVOpTag(nth(2n, op)), sym("blk-ref"))) ? [sym("sw-arm"), nth(1n, op), xaAirSroaSubstBlkRef(nth(2n, op), tbl)] : op))),
      acc
    ));
  }
}

/** Block reference with the arguments of its target's removed parameters dropped, split ones expanded, rest substituted. */
export function xaAirSroaSubstBlkRef(op: unknown, tbl: unknown): unknown {
  return [
    sym("blk-ref"),
    nth(1n, op),
    xaAirSroaDropArgs(nth(2n, op), 0n, ((nth(3n, tbl)).get(nth(1n, op)) ?? null), ((nth(4n, tbl)).get(nth(1n, op)) ?? null), tbl, null)
  ];
}

/** Block-reference argument list without the dropped indices `dj`, split indices `sp` expanded, the rest substituted. */
export function xaAirSroaDropArgs(args: unknown, j: unknown, dj: unknown, sp: unknown, tbl: unknown, acc: unknown): unknown {
  const se = ((args === null) ? null : xaAirSroaAssq(j, sp));
  if ((args === null)) {
    return reverse(acc);
  } else if (al_truthy(xaAirSroaIntInP(j, dj))) {
    return xaAirSroaDropArgs(tail(args), al_wrap((j + 1n)), dj, sp, tbl, acc);
  } else if ((!(se === null))) {
    return xaAirSroaDropArgs(tail(args), al_wrap((j + 1n)), dj, sp, tbl, xaAirSroaExpand(head(args), tail(se), tbl, acc));
  } else {
    return xaAirSroaDropArgs(tail(args), al_wrap((j + 1n)), dj, sp, tbl, cons(xaAirSroaResolve(head(args), nth(1n, tbl), 64n), acc));
  }
}

/** Entry `(j . specs)` of a split list, or nil. */
export function xaAirSroaAssq(j: unknown, sp: unknown): unknown {
  if ((sp === null)) {
    return null;
  } else if ((head(head(sp)) === j)) {
    return head(sp);
  } else {
    return xaAirSroaAssq(j, tail(sp));
  }
}

/** Pushes the field operands (spec order) of the root an argument into a split parameter aliases onto `acc`. */
export function xaAirSroaExpand(op: unknown, specs: unknown, tbl: unknown, acc: unknown): unknown {
  if ((specs === null)) {
    return acc;
  } else {
    const ctx = nth(5n, tbl);
    const r = ((nth(0n, ctx)).get(((nth(1n, ctx)).get(xaAirSroaVname(op)) ?? null)) ?? null);
    const k = nth(0n, head(specs));
    const f = ((k === -1n) ? nth(0n, xaAirSroaRElems(r)) : ((k === -2n) ? nth(1n, xaAirSroaRElems(r)) : tail((xaAirSroaRSlots(r).get(k) ?? null))));
    return xaAirSroaExpand(op, tail(specs), tbl, cons(xaAirSroaResolve(f, nth(1n, tbl), 64n), acc));
  }
}

/** Facts with `len-of` references renamed through `subst` and dropped when they name a dead alias or a non-variable. */
export function xaAirSroaFacts(facts: unknown, subst: unknown, dead: unknown, acc: unknown): unknown {
  if ((facts === null)) {
    return reverse(acc);
  } else {
    const f = head(facts);
    if ((pairp(f) && al_equal(head(f), "len-of") && pairp(tail(f)))) {
      const rep = xaAirSroaResolve([sym("var"), nth(1n, f)], subst, 64n);
      return xaAirSroaFacts(tail(facts), subst, dead, (
        ((!(al_eq(head(rep), sym("var")))) || dead.has(nth(1n, rep)))
          ? acc
          : cons(["len-of", nth(1n, rep)], acc)
      ));
    } else {
      return xaAirSroaFacts(tail(facts), subst, dead, cons(f, acc));
    }
  }
}

/** Materializes a non-variable field operand read into `dst` of type `ty` (`h.const` or `l.add k 0`). */
export function xaAirSroaRemat(dst: unknown, ty: unknown, op: unknown, src: unknown): unknown {
  if (al_equal(ty, "i64")) {
    return xaAirMkInst([[dst, "i64"]], "l.add", [op, [sym("imm-i"), 0n]], null, src, null);
  } else {
    return xaAirMkInst([[dst, "val"]], "h.const", [op], null, src, null);
  }
}

/** Rewrites one block's instructions under the plan. Returns the new instruction list (reversed in `acc`). */
export function xaAirSroaRwInsts(insts: unknown, i: unknown, n: unknown, b: unknown, tbl: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = al_vec_ref(insts, i);
    const a = ((nth(0n, tbl)).get(xaAirSroaKey(b, i)) ?? null);
    const subst = nth(1n, tbl);
    if (al_eq(a, sym("del"))) {
      return xaAirSroaRwInsts(insts, al_wrap((i + 1n)), n, b, tbl, acc);
    } else if ((pairp(a) && al_eq(head(a), sym("rep")))) {
      return xaAirSroaRwInsts(insts, al_wrap((i + 1n)), n, b, tbl, cons(nth(1n, a), acc));
    } else if ((pairp(a) && al_eq(head(a), sym("val")))) {
      return xaAirSroaRwInsts(insts, al_wrap((i + 1n)), n, b, tbl, cons(
        xaAirSroaRemat(nth(1n, a), nth(2n, a), xaAirSroaResolve(nth(3n, a), subst, 64n), xaAirInstSrc(ins)),
        acc
      ));
    } else {
      return xaAirSroaRwInsts(insts, al_wrap((i + 1n)), n, b, tbl, cons(
        xaAirMkInst(
          xaAirInstDsts(ins),
          xaAirInstOp(ins),
          xaAirSroaSubstOps(xaAirInstArgs(ins), tbl, null),
          xaAirSroaFacts(xaAirInstFacts(ins), subst, nth(2n, tbl), null),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        ),
        acc
      ));
    }
  }
}

/**
 * Block parameters without the dropped indices, split ones replaced by their field parameters, the `len-of` facts of
 * the rest renamed like instruction facts.
 */
export function xaAirSroaRwParams(ps: unknown, j: unknown, dj: unknown, sp: unknown, tbl: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if (al_truthy(xaAirSroaIntInP(j, dj))) {
    return xaAirSroaRwParams(tail(ps), al_wrap((j + 1n)), dj, sp, tbl, acc);
  } else if ((!(xaAirSroaAssq(j, sp) === null))) {
    return xaAirSroaRwParams(tail(ps), al_wrap((j + 1n)), dj, sp, tbl, xaAirSroaSpecParams(tail(xaAirSroaAssq(j, sp)), acc));
  } else {
    const p = head(ps);
    return xaAirSroaRwParams(tail(ps), al_wrap((j + 1n)), dj, sp, tbl, cons(
      (
        (pairp(tail(p)) && pairp(tail(tail(p))))
          ? [nth(0n, p), nth(1n, p), xaAirSroaFacts(nth(2n, p), nth(1n, tbl), nth(2n, tbl), null)]
          : p
      ),
      acc
    ));
  }
}

/** Rewrites every reachable block (decided branches become jumps) and drops the unreachable ones. */
export function xaAirSroaRwBlocks(blocks: unknown, b: unknown, nb: unknown, reach: unknown, cb: unknown, tbl: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const bname = xaAirBlkName(blk);
    if ((!reach.has(bname))) {
      return xaAirSroaRwBlocks(blocks, al_wrap((b + 1n)), nb, reach, cb, tbl, acc);
    } else {
      const insts = xaAirBlkInsts(blk);
      const term = xaAirOptCfoldTerm(xaAirBlkTerm(blk), cb);
      const nterm = xaAirMkTerm(
        xaAirTermOp(term),
        xaAirSroaSubstOps(xaAirTermArgs(term), tbl, null),
        xaAirTermSrc(term),
        xaAirTermAttrs(term)
      );
      const nblk = xaAirMkBlk(
        xaAirBlkId(blk),
        bname,
        xaAirSroaRwParams(xaAirBlkParams(blk), 0n, ((nth(3n, tbl)).get(bname) ?? null), ((nth(4n, tbl)).get(bname) ?? null), tbl, null),
        xaAirListToVec(xaAirSroaRwInsts(insts, 0n, al_len(insts), b, tbl, null)),
        nterm,
        xaAirBlkAttrs(blk)
      );
      return xaAirSroaRwBlocks(blocks, al_wrap((b + 1n)), nb, reach, cb, tbl, cons(nblk, acc));
    }
  }
}

/** Block-name index of a block vector, rebuilt here because an inliner may leave the function's own index stale. */
export function xaAirSroaBlkidx(blocks: unknown, b: unknown, nb: unknown, idx: unknown): unknown {
  if ((b >= nb)) {
    return idx;
  } else {
    return xaAirSroaBlkidx(blocks, al_wrap((b + 1n)), nb, mapPut(idx, xaAirBlkName(al_vec_ref(blocks, b)), b));
  }
}

/** Initial active set: every discovered root. */
export function xaAirSroaAllGood(names: unknown, good: unknown): unknown {
  if ((names === null)) {
    return good;
  } else {
    return xaAirSroaAllGood(tail(names), mapPut(good, head(names), true));
  }
}

/**
 * One SROA round over a function, retried on a loop-versioned copy when nothing changes (extending the guard tails of
 * this pass invocation only when `tails-ok`). Returns `fn` itself when no root survives.
 */
export function xaAirSroaRound(fn: unknown, tailsOk: unknown): unknown {
  const r = xaAirSroaRoundCore(fn);
  if (al_eq(r, fn)) {
    return xaAirSroaVersionTry(fn, tailsOk);
  } else {
    return r;
  }
}

/**
 * One SROA round without loop versioning: discovery, aliasing, loop-carried phi groups, the escape fixed point and
 * the rewrite. Returns `fn` itself when no root survives.
 */
export function xaAirSroaRoundCore(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const disc = xaAirSroaDiscover(blocks, nb);
  const names = nth(1n, disc);
  if ((names === null)) {
    return fn;
  } else {
    const cfg = xaAirSroaCfgLoop(blocks, 0n, nb, new Map(), new Map());
    const af0 = xaAirSroaAliasFix(blocks, head(cfg), tail(cfg), nth(2n, disc), xaAirSroaSeedAlias(names, new Map()), new Map(), 8n);
    const gx = xaAirSroaGx(blocks, nb, cfg, head(af0), disc);
    const af = (
      (nth(5n, gx) === null)
        ? af0
        : xaAirSroaAliasFix(blocks, head(cfg), tail(cfg), nth(2n, disc), xaAirSroaSeedAlias(nth(1n, gx), new Map()), new Map(), 8n)
    );
    const blkidx = xaAirSroaBlkidx(blocks, 0n, nb, new Map());
    const ctx = [
      nth(0n, gx),
      head(af),
      blocks,
      blkidx,
      tail(af),
      nth(1n, gx),
      nth(2n, gx),
      nth(3n, gx),
      nth(4n, gx)
    ];
    const sv = xaAirSroaSolve(ctx, xaAirSroaAllGood(nth(1n, gx), new Map()), al_wrap((2n * al_wrap((xaListLen(nth(1n, gx)) + 1n)))));
    if ((al_len(nth(0n, sv)) === 0n)) {
      return fn;
    } else {
      return xaAirSroaApply(fn, blocks, nb, ctx, af, gx, sv);
    }
  }
}

/** Rewrites `fn` under the solved active set `sv`: deletions, field substitutions, dropped and split parameters. */
export function xaAirSroaApply(fn: unknown, blocks: unknown, nb: unknown, ctx: unknown, af: unknown, gx: unknown, sv: unknown): unknown {
  const good = nth(0n, sv);
  const t0 = xaAirSroaPlan(nth(5n, ctx), ctx, good, nth(3n, sv), [new Map(), new Map(), new Map(), new Map()]);
  const dd = xaAirSroaPlanAliases(mapKeys(head(af)), ctx, good, new Map(), new Map());
  const tbl = [
    nth(0n, t0),
    nth(1n, t0),
    head(dd),
    tail(dd),
    xaAirSroaPlanSplit(nth(5n, gx), good, new Map()),
    ctx
  ];
  return xaAirOptRebuildFn(
    fn,
    xaAirSroaRwBlocks(blocks, 0n, nb, nth(2n, sv), nth(2n, nth(1n, sv)), tbl, null)
  );
}

/** Split table of the surviving group parameters `(p bname j specs)`: block name -> list of `(j . specs)`. */
export function xaAirSroaPlanSplit(ps: unknown, good: unknown, spl: unknown): unknown {
  if ((ps === null)) {
    return spl;
  } else {
    const e = head(ps);
    return xaAirSroaPlanSplit(tail(ps), good, (
      good.has(nth(0n, e))
        ? mapPut(spl, nth(1n, e), cons(cons(nth(2n, e), nth(3n, e)), (spl.get(nth(1n, e)) ?? null)))
        : spl
    ));
  }
}

/** Field parameters `(name type)` of one split parameter's specs `((slot type name) ...)`, pushed onto `acc`. */
export function xaAirSroaSpecParams(specs: unknown, acc: unknown): unknown {
  if ((specs === null)) {
    return acc;
  } else {
    return xaAirSroaSpecParams(tail(specs), cons([nth(2n, head(specs)), nth(1n, head(specs)), null], acc));
  }
}

/** Records the `h.const` symbol or fixnum operand of each destination of one block's instructions into `cvm`. */
export function xaAirSroaCvInsts(insts: unknown, i: unknown, n: unknown, cvm: unknown): unknown {
  if ((i >= n)) {
    return cvm;
  } else {
    const ins = al_vec_ref(insts, i);
    const d0 = xaAirSroaDst1(ins);
    const args = xaAirInstArgs(ins);
    const a0 = (pairp(args) ? head(args) : null);
    const ok = (
      al_bool((!(d0 === null))) &&
      (
        al_equal(al_str(xaAirInstOp(ins)), "h.const") &&
        (pairp(a0) && (al_eq(head(a0), sym("imm-sym")) || al_bool((!(xaAirSroaImmInt(a0) === null)))))
      )
    );
    return xaAirSroaCvInsts(insts, al_wrap((i + 1n)), n, (al_truthy(ok) ? mapPut(cvm, d0, a0) : cvm));
  }
}

/** Symbol and fixnum constants of every `h.const` destination of a function. */
export function xaAirSroaCvScan(blocks: unknown, b: unknown, nb: unknown, cvm: unknown): unknown {
  if ((b >= nb)) {
    return cvm;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirSroaCvScan(blocks, al_wrap((b + 1n)), nb, xaAirSroaCvInsts(insts, 0n, al_len(insts), cvm));
  }
}

/** Constant immediate a field operand stands for (a symbol or fixnum immediate, or an `h.const` of one), or nil. */
export function xaAirSroaOpConst(op: unknown, cvm: unknown): unknown {
  const tag = (pairp(op) ? head(op) : null);
  if (al_eq(tag, sym("var"))) {
    return (cvm.get(nth(1n, op)) ?? null);
  } else if (al_eq(tag, sym("imm-sym"))) {
    return op;
  } else if ((!(xaAirSroaImmInt(op) === null))) {
    return op;
  } else {
    return null;
  }
}

/** Adds the names one block defines (parameters and destinations) to the set `s`. */
export function xaAirSroaDefsInsts(insts: unknown, i: unknown, n: unknown, s: unknown): unknown {
  if ((i >= n)) {
    return s;
  } else {
    return xaAirSroaDefsInsts(insts, al_wrap((i + 1n)), n, xaAirSroaDefsDsts(xaAirInstDsts(al_vec_ref(insts, i)), s));
  }
}

/** Adds the destination names of `ds` (or block parameters) to the set `s`. */
export function xaAirSroaDefsDsts(ds: unknown, s: unknown): unknown {
  if ((ds === null)) {
    return s;
  } else {
    return xaAirSroaDefsDsts(tail(ds), mapPut(s, nth(0n, head(ds)), true));
  }
}

/** Every SSA name the blocks define (rebuilt here because an inliner may leave the value table stale). */
export function xaAirSroaDefnames(blocks: unknown, b: unknown, nb: unknown, s: unknown): unknown {
  if ((b >= nb)) {
    return s;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    return xaAirSroaDefnames(blocks, al_wrap((b + 1n)), nb, xaAirSroaDefsInsts(insts, 0n, al_len(insts), xaAirSroaDefsDsts(xaAirBlkParams(blk), s)));
  }
}

/** Adds the terminator edges of `ops` leaving block `b` to `inc` as `target -> list of (b . args)`. */
export function xaAirSroaIncEdges(ops: unknown, b: unknown, inc: unknown): unknown {
  if ((ops === null)) {
    return inc;
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    if (al_eq(tag, sym("blk-ref"))) {
      return xaAirSroaIncEdges(tail(ops), b, mapPut(inc, nth(1n, op), cons(cons(b, nth(2n, op)), (inc.get(nth(1n, op)) ?? null))));
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaAirSroaIncEdges(cons(nth(2n, op), tail(ops)), b, inc);
    } else {
      return xaAirSroaIncEdges(tail(ops), b, inc);
    }
  }
}

/** Terminator edges into every block with their source block index. */
export function xaAirSroaIncSrc(blocks: unknown, b: unknown, nb: unknown, inc: unknown): unknown {
  if ((b >= nb)) {
    return inc;
  } else {
    return xaAirSroaIncSrc(blocks, al_wrap((b + 1n)), nb, xaAirSroaIncEdges(xaAirTermArgs(xaAirBlkTerm(al_vec_ref(blocks, b))), b, inc));
  }
}

/** True when every incoming edge `(src . args)` of `es` carries exactly `n` arguments. */
export function xaAirSroaSrcLensP(es: unknown, n: unknown): unknown {
  if ((es === null)) {
    return true;
  } else if ((!(xaListLen(tail(head(es))) === n))) {
    return null;
  } else {
    return xaAirSroaSrcLensP(tail(es), n);
  }
}

/** Adds the unaliased `val` parameters of one block to the candidates `cand` (name -> (block . index)). */
export function xaAirSroaGcParams(ps: unknown, j: unknown, bname: unknown, alias: unknown, cand: unknown): unknown {
  if ((ps === null)) {
    return cand;
  } else {
    const nm = xaAirVParamName(head(ps));
    return xaAirSroaGcParams(tail(ps), al_wrap((j + 1n)), bname, alias, (
      (al_equal(al_str(xaAirVParamType(head(ps))), "val") && (!alias.has(nm)))
        ? mapPut(cand, nm, cons(bname, j))
        : cand
    ));
  }
}

/** Candidate phi parameters: unaliased `val` parameters of blocks eligible for aliasing with uniform incoming edges. */
export function xaAirSroaGcBlocks(blocks: unknown, b: unknown, nb: unknown, inc: unknown, badt: unknown, alias: unknown, cand: unknown): unknown {
  if ((b >= nb)) {
    return cand;
  } else {
    const blk = al_vec_ref(blocks, b);
    const bname = xaAirBlkName(blk);
    const ps = xaAirBlkParams(blk);
    const es = (inc.get(bname) ?? null);
    return xaAirSroaGcBlocks(blocks, al_wrap((b + 1n)), nb, inc, badt, alias, (
      ((ps === null) ||
        (es === null) ||
        badt.has(bname) ||
        (!(al_truthy(xaAirSroaSrcLensP(es, xaListLen(ps))))))
        ? cand
        : xaAirSroaGcParams(ps, 0n, bname, alias, cand)
    ));
  }
}

/**
 * Class of an incoming argument of a candidate: 'param (a candidate), 'root (an alias of a discovered root), 'ext (a
 * variable passed by a source block of the set `ext-ok`, or by any block when it is `t`), or nil.
 */
export function xaAirSroaArgClass(op: unknown, src: unknown, alias: unknown, roots: unknown, cand: unknown, extOk: unknown): unknown {
  const nm = xaAirSroaVname(op);
  if ((nm === null)) {
    return null;
  } else if (cand.has(nm)) {
    return sym("param");
  } else if ((alias.has(nm) && roots.has((alias.get(nm) ?? null)))) {
    return sym("root");
  } else if (((!(extOk === null)) && (al_eq(extOk, true) || extOk.has(src)))) {
    return sym("ext");
  } else {
    return null;
  }
}

/** True when argument `j` of every incoming edge of `es` classifies. */
export function xaAirSroaGcArgsOk(es: unknown, j: unknown, alias: unknown, roots: unknown, cand: unknown, extOk: unknown): unknown {
  if ((es === null)) {
    return true;
  } else if ((xaAirSroaArgClass(nth(j, tail(head(es))), head(head(es)), alias, roots, cand, extOk) === null)) {
    return null;
  } else {
    return xaAirSroaGcArgsOk(tail(es), j, alias, roots, cand, extOk);
  }
}

/** One greatest-fixed-point sweep dropping candidates with an unclassifiable incoming argument. Returns (cand . changed). */
export function xaAirSroaGcSweep(names: unknown, inc: unknown, alias: unknown, roots: unknown, cand: unknown, extOk: unknown, chg: unknown): unknown {
  if ((names === null)) {
    return cons(cand, chg);
  } else {
    const pj = (cand.get(head(names)) ?? null);
    if (((pj === null) ||
      al_truthy(xaAirSroaGcArgsOk((inc.get(head(pj)) ?? null), tail(pj), alias, roots, cand, extOk)))) {
      return xaAirSroaGcSweep(tail(names), inc, alias, roots, cand, extOk, chg);
    } else {
      return xaAirSroaGcSweep(tail(names), inc, alias, roots, mapDel(cand, head(names)), extOk, true);
    }
  }
}

/** Coinductive candidate set: sweeps until stable, or no candidate when `fuel` runs out first. */
export function xaAirSroaGcFix(names: unknown, inc: unknown, alias: unknown, roots: unknown, cand: unknown, extOk: unknown, fuel: bigint): unknown {
  const r = xaAirSroaGcSweep(names, inc, alias, roots, cand, extOk, null);
  if ((!al_truthy(tail(r)))) {
    return head(r);
  } else if ((fuel > 0n)) {
    return xaAirSroaGcFix(names, inc, alias, roots, head(r), extOk, al_wrap((fuel - 1n)));
  } else {
    return new Map();
  }
}

/** Appends `(p . q)` for every incoming argument `j` of `es` that names a candidate `q`. */
export function xaAirSroaGcPairsEs(es: unknown, j: unknown, p: unknown, cand: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else {
    const q = xaAirSroaVname(nth(j, tail(head(es))));
    return xaAirSroaGcPairsEs(tail(es), j, p, cand, (((!(q === null)) && cand.has(q)) ? cons(cons(p, q), acc) : acc));
  }
}

/** Parameter flow pairs `(p . q)`: candidate `q` passed into candidate `p`. */
export function xaAirSroaGcPairs(names: unknown, inc: unknown, cand: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const pj = (cand.get(head(names)) ?? null);
    return xaAirSroaGcPairs(tail(names), inc, cand, (
      (pj === null)
        ? acc
        : xaAirSroaGcPairsEs((inc.get(head(pj)) ?? null), tail(pj), head(names), cand, acc)
    ));
  }
}

/** Initial component labels: the k-th name gets label k. */
export function xaAirSroaLabInit(names: unknown, k: bigint, lab: unknown): unknown {
  if ((names === null)) {
    return lab;
  } else {
    return xaAirSroaLabInit(tail(names), al_wrap((k + 1n)), mapPut(lab, head(names), k));
  }
}

/** One label sweep: both ends of each pair take the smaller label. Returns (lab . changed). */
export function xaAirSroaLabSweep(pairs: unknown, lab: unknown, chg: unknown): unknown {
  if ((pairs === null)) {
    return cons(lab, chg);
  } else {
    const p = head(head(pairs));
    const q = tail(head(pairs));
    const a = (lab.get(p) ?? null);
    const b = (lab.get(q) ?? null);
    if ((a === b)) {
      return xaAirSroaLabSweep(tail(pairs), lab, chg);
    } else if ((a < b)) {
      return xaAirSroaLabSweep(tail(pairs), mapPut(lab, q, a), true);
    } else {
      return xaAirSroaLabSweep(tail(pairs), mapPut(lab, p, b), true);
    }
  }
}

/** Connected-component labels of the flow pairs (bounded sweeps; an unconverged split only forms smaller groups). */
export function xaAirSroaLabFix(pairs: unknown, lab: unknown, fuel: bigint): unknown {
  const r = xaAirSroaLabSweep(pairs, lab, null);
  if ((al_truthy(tail(r)) && (fuel > 0n))) {
    return xaAirSroaLabFix(pairs, head(r), al_wrap((fuel - 1n)));
  } else {
    return head(r);
  }
}

/** Surviving candidates grouped by label: label -> list of names. */
export function xaAirSroaLabGroups(names: unknown, lab: unknown, cand: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else if ((!cand.has(head(names)))) {
    return xaAirSroaLabGroups(tail(names), lab, cand, acc);
  } else {
    const l = (lab.get(head(names)) ?? null);
    return xaAirSroaLabGroups(tail(names), lab, cand, mapPut(acc, l, cons(head(names), (acc.get(l) ?? null))));
  }
}

/** Feeding roots of argument `j` of the edges `es` (a set) and whether an entry value feeds it. Returns (fs . ext). */
export function xaAirSroaGfEs(es: unknown, j: unknown, alias: unknown, roots: unknown, cand: unknown, fs: unknown, ext: unknown): unknown {
  if ((es === null)) {
    return cons(fs, ext);
  } else {
    const op = nth(j, tail(head(es)));
    const cl = xaAirSroaArgClass(op, head(head(es)), alias, roots, cand, true);
    return xaAirSroaGfEs(tail(es), j, alias, roots, cand, (al_eq(cl, sym("root")) ? mapPut(fs, (alias.get(xaAirSroaVname(op)) ?? null), true) : fs), (al_truthy(ext) ? ext : al_eq(cl, sym("ext"))));
  }
}

/** Feeding roots and entry-value flag of the parameters `ps` of one group. Returns (fs . ext). */
export function xaAirSroaGf(ps: unknown, inc: unknown, alias: unknown, roots: unknown, cand: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const pj = (cand.get(head(ps)) ?? null);
    return xaAirSroaGf(tail(ps), inc, alias, roots, cand, xaAirSroaGfEs((inc.get(head(pj)) ?? null), tail(pj), alias, roots, cand, head(acc), tail(acc)));
  }
}

/** True when every slot of `keys` has the same type in slot maps `a` and `b`. */
export function xaAirSroaSlotsMatch(keys: unknown, a: unknown, b: unknown): unknown {
  if ((keys === null)) {
    return true;
  } else if ((!(b.has(head(keys)) &&
    al_equal(head((a.get(head(keys)) ?? null)), head((b.get(head(keys)) ?? null)))))) {
    return null;
  } else {
    return xaAirSroaSlotsMatch(tail(keys), a, b);
  }
}

/** True when every feeding root of `fs` has the kind, pointer tag, header and slot layout of `r0`. */
export function xaAirSroaShapesOk(fs: unknown, roots: unknown, r0: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else {
    const r = (roots.get(head(fs)) ?? null);
    return (
      al_equal(xaAirSroaRKind(r), xaAirSroaRKind(r0))
        ? (
          al_equal(xaAirSroaRTag(r), xaAirSroaRTag(r0))
            ? (
              al_equal(xaAirSroaRHdr(r), xaAirSroaRHdr(r0))
                ? (
                  (al_len(xaAirSroaRSlots(r)) === al_len(xaAirSroaRSlots(r0)))
                    ? (
                      al_truthy(xaAirSroaSlotsMatch(mapKeys(xaAirSroaRSlots(r0)), xaAirSroaRSlots(r0), xaAirSroaRSlots(r)))
                        ? xaAirSroaShapesOk(tail(fs), roots, r0)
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

/** Constant of slot `k` agreed on by every feeding root of `fs`, or nil. */
export function xaAirSroaSlotConst(fs: unknown, roots: unknown, k: unknown, cvm: unknown, c: unknown): unknown {
  if ((fs === null)) {
    return c;
  } else {
    const x = xaAirSroaOpConst(tail(((xaAirSroaRSlots((roots.get(head(fs)) ?? null))).get(k) ?? null)), cvm);
    if (((x === null) || ((!(c === null)) && (!(al_equal(x, c)))))) {
      return null;
    } else {
      return xaAirSroaSlotConst(tail(fs), roots, k, cvm, x);
    }
  }
}

/**
 * Splits the slots of the group shape into `(consts . fields)`: consts maps a slot to `(type . immediate)`, fields lists
 * the varying `(slot . type)` in slot order.
 */
export function xaAirSroaSlotSplit(keys: unknown, r0: unknown, fs: unknown, roots: unknown, cvm: unknown, consts: unknown, fields: unknown): unknown {
  if ((keys === null)) {
    return cons(consts, reverse(fields));
  } else {
    const k = head(keys);
    const ty = head((xaAirSroaRSlots(r0).get(k) ?? null));
    const c = xaAirSroaSlotConst(fs, roots, k, cvm, null);
    if ((c === null)) {
      return xaAirSroaSlotSplit(tail(keys), r0, fs, roots, cvm, consts, cons(cons(k, ty), fields));
    } else {
      return xaAirSroaSlotSplit(tail(keys), r0, fs, roots, cvm, mapPut(consts, k, cons(ty, c)), fields);
    }
  }
}

/** True when block `bname` lies on a CFG cycle (it is reachable from one of its successors). */
export function xaAirSroaOnCycleP(bname: unknown, blocks: unknown, blkidx: unknown): unknown {
  const bi = (blkidx.get(bname) ?? null);
  return (
    al_bool((!(bi === null))) &&
    al_bool((xaAirSroaReach(xaAirSroaSuccNames(al_vec_ref(blocks, bi), new Map()), blocks, blkidx, new Map(), new Map())).has(bname))
  );
}

/** True when some parameter of `ps` belongs to a block on a CFG cycle (the group is loop-carried). */
export function xaAirSroaLoopGrpP(ps: unknown, cand: unknown, blocks: unknown, blkidx: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_truthy(xaAirSroaOnCycleP(head((cand.get(head(ps)) ?? null)), blocks, blkidx))) {
    return true;
  } else {
    return xaAirSroaLoopGrpP(tail(ps), cand, blocks, blkidx);
  }
}

/**
 * One phi group `(ps fs fields consts r0 ext)` from a component `ps`, or nil without a uniformly shaped feeding root,
 * or with an entry value feeding it unless `ext-ok` and the group is loop-carried (only a loop can version on its
 * shape). A group every edge feeds with fresh roots may be acyclic: an `if` or `match` whose arms each build the record.
 */
export function xaAirSroaMkGroup(ps: unknown, bx: unknown, inc: unknown, alias: unknown, roots: unknown, cand: unknown, cvm: unknown, extOk: unknown): unknown {
  const fe = xaAirSroaGf(ps, inc, alias, roots, cand, cons(new Map(), null));
  const fs = mapKeys(head(fe));
  const r0 = ((fs === null) ? null : (roots.get(head(fs)) ?? null));
  if (((r0 === null) ||
    (al_truthy(tail(fe)) && (!al_truthy(extOk))) ||
    (!(al_truthy(xaAirSroaShapesOk(fs, roots, r0)))) ||
    (al_truthy(tail(fe)) && (!(al_truthy(xaAirSroaLoopGrpP(ps, cand, head(bx), tail(bx)))))))) {
    return null;
  } else {
    const sp = (
      al_equal(xaAirSroaRKind(r0), "pair")
        ? cons(new Map(), [cons(-1n, "val"), cons(-2n, "val")])
        : xaAirSroaSlotSplit(mapKeys(xaAirSroaRSlots(r0)), r0, fs, roots, cvm, new Map(), null)
    );
    if ((xaListLen(tail(sp)) > 16n)) {
      return null;
    } else {
      return [ps, fs, tail(sp), head(sp), r0, tail(fe)];
    }
  }
}

/** Builds the groups of every component label of `labs`. */
export function xaAirSroaMkGroups(labs: unknown, gm: unknown, bx: unknown, inc: unknown, alias: unknown, roots: unknown, cand: unknown, cvm: unknown, extOk: unknown, acc: unknown): unknown {
  if ((labs === null)) {
    return acc;
  } else {
    const g = xaAirSroaMkGroup((gm.get(head(labs)) ?? null), bx, inc, alias, roots, cand, cvm, extOk);
    return xaAirSroaMkGroups(tail(labs), gm, bx, inc, alias, roots, cand, cvm, extOk, ((g === null) ? acc : cons(g, acc)));
  }
}

/**
 * Phi groups of a function: candidate parameters every incoming edge feeds with a root alias or another candidate
 * (greatest fixed point), split into connected components. Returns `(cand . groups)`.
 */
export function xaAirSroaGroups(blocks: unknown, nb: unknown, inc: unknown, badt: unknown, alias: unknown, roots: unknown, cvm: unknown, extOk: unknown): unknown {
  const cand0 = xaAirSroaGcBlocks(blocks, 0n, nb, inc, badt, alias, new Map());
  const names = mapKeys(cand0);
  const n = al_wrap((xaListLen(names) + 1n));
  if ((names === null)) {
    return cons(cand0, null);
  } else {
    const cand = xaAirSroaGcFix(names, inc, alias, roots, cand0, extOk, n);
    const pairs = xaAirSroaGcPairs(names, inc, cand, null);
    const lab = xaAirSroaLabFix(pairs, xaAirSroaLabInit(names, 0n, new Map()), n);
    const gm = xaAirSroaLabGroups(names, lab, cand, new Map());
    return cons(
      cand,
      xaAirSroaMkGroups(mapKeys(gm), gm, cons(blocks, xaAirSroaBlkidx(blocks, 0n, nb, new Map())), inc, alias, roots, cand, cvm, extOk, null)
    );
  }
}

/** Field specs `((slot type name) ...)` of group parameter `p` with fresh names. Returns (specs . taken). */
export function xaAirSroaFnames(fields: unknown, p: unknown, vt: unknown, taken: unknown, k: bigint, acc: unknown): unknown {
  if ((fields === null)) {
    return cons(reverse(acc), taken);
  } else {
    const nm = xaAirOptLicmFresh(p, "_sr", k, vt, taken);
    return xaAirSroaFnames(tail(fields), p, vt, mapPut(taken, nm, true), al_wrap((k + 1n)), cons([head(head(fields)), tail(head(fields)), nm], acc));
  }
}

/** Slot map of a group parameter's root record: the constants plus one field variable per spec. */
export function xaAirSroaSpecSlots(specs: unknown, slots: unknown): unknown {
  if ((specs === null)) {
    return slots;
  } else {
    return xaAirSroaSpecSlots(tail(specs), mapPut(slots, nth(0n, head(specs)), cons(nth(1n, head(specs)), [sym("var"), nth(2n, head(specs))])));
  }
}

/** Root record of a group parameter: the group shape read through its field variables (no defining instruction). */
export function xaAirSroaPseudoRoot(r0: unknown, consts: unknown, specs: unknown): unknown {
  if (al_equal(xaAirSroaRKind(r0), "pair")) {
    return xaAirSroaMkRoot("pair", 1n, null, new Map(), [[sym("var"), nth(2n, nth(0n, specs))], [sym("var"), nth(2n, nth(1n, specs))]], null, null, null);
  } else {
    return xaAirSroaMkRoot(xaAirSroaRKind(r0), xaAirSroaRTag(r0), xaAirSroaRHdr(r0), xaAirSroaSpecSlots(specs, consts), null, null, null, null);
  }
}

/** Adds the parameters of group `g` (number `gid`) to the extension `(roots names gmap gfeed gmem psplit taken)`. */
export function xaAirSroaGxParams(ps: unknown, g: unknown, gid: unknown, cand: unknown, vt: unknown, gx: unknown): unknown {
  if ((ps === null)) {
    return gx;
  } else {
    const p = head(ps);
    const fr = xaAirSroaFnames(nth(2n, g), p, vt, nth(6n, gx), 0n, null);
    const pj = (cand.get(p) ?? null);
    return xaAirSroaGxParams(tail(ps), g, gid, cand, vt, [
      mapPut(nth(0n, gx), p, xaAirSroaPseudoRoot(nth(4n, g), nth(3n, g), head(fr))),
      cons(p, nth(1n, gx)),
      mapPut(nth(2n, gx), p, gid),
      nth(3n, gx),
      nth(4n, gx),
      cons([p, head(pj), tail(pj), head(fr)], nth(5n, gx)),
      tail(fr)
    ]);
  }
}

/** Records group `gid` as a group of each feeding root of `fs`. */
export function xaAirSroaGxFeed(fs: unknown, gid: unknown, gfeed: unknown): unknown {
  if ((fs === null)) {
    return gfeed;
  } else {
    return xaAirSroaGxFeed(tail(fs), gid, mapPut(gfeed, head(fs), cons(gid, (gfeed.get(head(fs)) ?? null))));
  }
}

/** Adds every group of `gs` to the extension. */
export function xaAirSroaGxLoop(gs: unknown, gid: bigint, cand: unknown, vt: unknown, gx: unknown): unknown {
  if ((gs === null)) {
    return gx;
  } else {
    const g = head(gs);
    const gx1 = xaAirSroaGxParams(nth(0n, g), g, gid, cand, vt, gx);
    return xaAirSroaGxLoop(tail(gs), al_wrap((gid + 1n)), cand, vt, [
      nth(0n, gx1),
      nth(1n, gx1),
      nth(2n, gx1),
      xaAirSroaGxFeed(nth(1n, g), gid, nth(3n, gx1)),
      mapPut(nth(4n, gx1), gid, cons(nth(0n, g), nth(1n, g))),
      nth(5n, gx1),
      nth(6n, gx1)
    ]);
  }
}

/**
 * Phi-group extension of the discovered roots: `(roots names gmap gfeed gmem psplit taken)`, where group parameters
 * become roots of their own read through fresh field variables.
 */
export function xaAirSroaGx(blocks: unknown, nb: unknown, cfg: unknown, alias: unknown, disc: unknown): unknown {
  const gr = xaAirSroaGroups(blocks, nb, xaAirSroaIncSrc(blocks, 0n, nb, new Map()), tail(cfg), alias, nth(0n, disc), xaAirSroaCvScan(blocks, 0n, nb, new Map()), null);
  const gx0 = [nth(0n, disc), nth(1n, disc), new Map(), new Map(), new Map(), null, new Map()];
  if ((tail(gr) === null)) {
    return gx0;
  } else {
    return xaAirSroaGxLoop(tail(gr), 0n, head(gr), xaAirSroaDefnames(blocks, 0n, nb, new Map()), gx0);
  }
}

/** Gives a function whose entry block is a loop header a fresh parameter-passing entry block (`fn` when it is not). */
export function xaAirSroaEntrySplit(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const inc = head(xaAirSroaCfgLoop(blocks, 0n, nb, new Map(), new Map()));
  if ((!(inc.has(xaAirBlkName(al_vec_ref(blocks, 0n)))))) {
    return fn;
  } else {
    return xaAirOptRebuildFn(
      fn,
      xaAirListToVec(
        xaAirOptLicmEntryPre(
          xaAirOptLicmVecToList(blocks, al_wrap((nb - 1n)), null),
          null,
          xaAirSroaBlkidx(blocks, 0n, nb, new Map()),
          xaAirSroaDefnames(blocks, 0n, nb, new Map())
        )
      )
    );
  }
}

/** Versioned group parameters of the groups `gs` fed by an entry value: block name -> (index -> group). */
export function xaAirSroaVpMap(gs: unknown, cand: unknown, vp: unknown): unknown {
  if ((gs === null)) {
    return vp;
  } else {
    return xaAirSroaVpMap(tail(gs), cand, (al_truthy(nth(5n, head(gs))) ? xaAirSroaVpParams(nth(0n, head(gs)), head(gs), cand, vp) : vp));
  }
}

/** Adds each parameter of group `g` to the versioning map. */
export function xaAirSroaVpParams(ps: unknown, g: unknown, cand: unknown, vp: unknown): unknown {
  if ((ps === null)) {
    return vp;
  } else {
    const pj = (cand.get(head(ps)) ?? null);
    const m = (vp.get(head(pj)) ?? null);
    return xaAirSroaVpParams(tail(ps), g, cand, mapPut(vp, head(pj), mapPut(((m === null) ? new Map() : m), tail(pj), g)));
  }
}

/**
 * Versioning plan `(vp alias roots tails)` of a function, or nil when no group needs a guard or the function has
 * handlers or instruction-level block targets. Unknown values may enter from the entry block or from the
 * tail of an earlier version guard (`tails`: block index -> failure edge).
 */
export function xaAirSroaVplan(fn: unknown, tailsOk: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const disc = xaAirSroaDiscover(blocks, nb);
  const cfg = xaAirSroaCfgLoop(blocks, 0n, nb, new Map(), new Map());
  if (((nth(1n, disc) === null) || (!(al_len(tail(cfg)) === 1n)))) {
    return null;
  } else {
    const af = xaAirSroaAliasFix(blocks, head(cfg), tail(cfg), nth(2n, disc), xaAirSroaSeedAlias(nth(1n, disc), new Map()), new Map(), 8n);
    const inc = xaAirSroaIncSrc(blocks, 0n, nb, new Map());
    const tails = (al_truthy(tailsOk) ? xaAirSroaVgTails(blocks, 1n, nb, inc, new Map()) : new Map());
    const gr = xaAirSroaGroups(blocks, nb, inc, tail(cfg), head(af), nth(0n, disc), xaAirSroaCvScan(blocks, 0n, nb, new Map()), mapPut(tails, 0n, true));
    const vp = xaAirSroaVpMap(tail(gr), head(gr), new Map());
    if ((al_len(vp) === 0n)) {
      return null;
    } else {
      return [vp, head(af), nth(0n, disc), tails];
    }
  }
}

/** True when every instruction of `insts` is a side-effect-free guard or copy operation of a version guard chain. */
export function xaAirSroaVgPureP(insts: unknown, i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const op = al_str(xaAirInstOp(al_vec_ref(insts, i)));
    return (
      (al_equal(op, "l.load") ||
        al_equal(op, "h.refine") ||
        al_equal(op, "h.is") ||
        al_equal(op, "h.const") ||
        al_equal(op, "h.car") ||
        al_equal(op, "h.cdr") ||
        al_equal(op, "l.eq") ||
        al_equal(op, "h.eq") ||
        al_equal(op, "l.alloc") ||
        al_equal(op, "l.store") ||
        al_equal(op, "l.tag") ||
        al_equal(op, "h.cons") ||
        al_equal(op, "h.vec.new") ||
        al_equal(op, "l.add"))
        ? xaAirSroaVgPureP(insts, al_wrap((i + 1n)), n)
        : null
    );
  }
}

/**
 * Failure edge of a version guard tail: block `b` named `sroa_vg*` ending in a jump, with one predecessor ending in a
 * guard `br` to it, both holding only guard and copy instructions. Returns the failure edge or nil.
 */
export function xaAirSroaVgTail(blocks: unknown, b: unknown, inc: unknown): unknown {
  const blk = al_vec_ref(blocks, b);
  const bn = xaAirBlkName(blk);
  const es = (inc.get(bn) ?? null);
  const pb = ((pairp(es) && (tail(es) === null)) ? al_vec_ref(blocks, head(head(es))) : null);
  const pt = ((pb === null) ? null : xaAirBlkTerm(pb));
  const pa = ((pt === null) ? null : xaAirTermArgs(pt));
  if (((al_len(bn) > 7n) &&
    al_equal(al_sub(bn, 0n, 7n), "sroa_vg") &&
    al_equal(al_str(xaAirTermOp(xaAirBlkTerm(blk))), "jump") &&
    (!(pt === null)) &&
    al_equal(al_str(xaAirTermOp(pt)), "br") &&
    (xaListLen(pa) === 3n) &&
    al_equal(nth(1n, nth(1n, pa)), bn) &&
    al_eq(xaAirVOpTag(nth(2n, pa)), sym("blk-ref")) &&
    (!(al_equal(nth(1n, nth(2n, pa)), bn))) &&
    al_truthy(xaAirSroaVgPureP(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)))) &&
    al_truthy(xaAirSroaVgPureP(xaAirBlkInsts(pb), 0n, al_len(xaAirBlkInsts(pb)))))) {
    return nth(2n, pa);
  } else {
    return null;
  }
}

/** Version guard tails of blocks `b`..: block index -> failure edge. */
export function xaAirSroaVgTails(blocks: unknown, b: unknown, nb: unknown, inc: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const f = xaAirSroaVgTail(blocks, b, inc);
    return xaAirSroaVgTails(blocks, al_wrap((b + 1n)), nb, inc, ((f === null) ? acc : mapPut(acc, b, f)));
  }
}

/**
 * Second chance for a function the plain round left unchanged: versions its loops whose phi groups an unknown entry
 * value also feeds, kept only when SROA then replaces every guard-built copy.
 */
export function xaAirSroaVersionTry(fn: unknown, tailsOk: unknown): unknown {
  const d = xaAirSroaDiscover(xaAirFnBlocks(fn), al_len(xaAirFnBlocks(fn)));
  if ((nth(1n, d) === null)) {
    return fn;
  } else {
    const fn1 = xaAirSroaEntrySplit(fn);
    const vx = xaAirSroaVplan(fn1, tailsOk);
    if ((vx === null)) {
      return fn;
    } else {
      const b1 = xaAirFnBlocks(fn1);
      const full = xaAirSroaVeAnyP(xaAirTermArgs(xaAirBlkTerm(al_vec_ref(b1, 0n))), vx);
      const vr = ((!al_truthy(full)) ? xaAirSroaChainExtend(fn1, vx) : ((xaAirSroaNInsts(b1, 0n, al_len(b1), 0n) <= 400n) ? xaAirSroaVersion(fn1, vx) : null));
      const r = ((vr === null) ? fn : xaAirSroaRoundCore(head(vr)));
      const bs = xaAirFnBlocks(r);
      if (((!(vr === null)) &&
        (!(al_eq(r, head(vr)))) &&
        (!(al_truthy(xaAirSroaAnyInP(tail(vr), xaAirSroaDefnames(bs, 0n, al_len(bs), new Map()))))))) {
        return r;
      } else {
        return fn;
      }
    }
  }
}

/** Names an instruction list defines, pushed onto `acc`. */
export function xaAirSroaInstsDefs(insts: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirSroaInstsDefs(insts, al_wrap((i + 1n)), n, xaAirSroaDstNames(xaAirInstDsts(al_vec_ref(insts, i)), acc));
  }
}

/** Destination (or parameter) names of `ds`, pushed onto `acc`. */
export function xaAirSroaDstNames(ds: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return acc;
  } else {
    return xaAirSroaDstNames(tail(ds), cons(nth(0n, head(ds)), acc));
  }
}

/** Renaming map entries `name -> (var fresh)` for the names `ns`. Returns (vm . taken). */
export function xaAirSroaClNames(ns: unknown, vt: unknown, vm: unknown, taken: unknown): unknown {
  if ((ns === null)) {
    return cons(vm, taken);
  } else {
    const nn = xaAirOptLicmFresh(head(ns), "_ov", 0n, vt, taken);
    return xaAirSroaClNames(tail(ns), vt, mapPut(vm, head(ns), [sym("var"), nn]), mapPut(taken, nn, true));
  }
}

/** Clone maps of blocks `b`.. (block and SSA names to fresh `_ov` names). Returns (vm bm bi taken). */
export function xaAirSroaClMaps(blocks: unknown, b: unknown, nb: unknown, vt: unknown, bi: unknown, vm: unknown, bm: unknown, taken: unknown): unknown {
  if ((b >= nb)) {
    return [vm, bm, bi, taken];
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const bn = xaAirOptLicmFreshBlk((xaAirBlkName(blk) + "_ov"), 0n, bi);
    const r = xaAirSroaClNames(xaAirSroaInstsDefs(insts, 0n, al_len(insts), xaAirSroaDstNames(xaAirBlkParams(blk), null)), vt, vm, taken);
    return xaAirSroaClMaps(blocks, al_wrap((b + 1n)), nb, vt, mapPut(bi, bn, true), head(r), mapPut(bm, xaAirBlkName(blk), bn), tail(r));
  }
}

/** Variable operands renamed through `vm`. */
export function xaAirSroaClVars(ops: unknown, vm: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const r = (al_eq(xaAirVOpTag(head(ops)), sym("var")) ? (vm.get(nth(1n, head(ops))) ?? null) : null);
    return xaAirSroaClVars(tail(ops), vm, cons(((r === null) ? head(ops) : r), acc));
  }
}

/** Block reference retargeted through `bm` with renamed arguments. */
export function xaAirSroaClRef(op: unknown, vm: unknown, bm: unknown): unknown {
  const n = (bm.get(nth(1n, op)) ?? null);
  return [sym("blk-ref"), ((n === null) ? nth(1n, op) : n), xaAirSroaClVars(nth(2n, op), vm, null)];
}

/** Operands renamed through the clone maps (block references and switch arms included). */
export function xaAirSroaClOps(ops: unknown, vm: unknown, bm: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    return xaAirSroaClOps(tail(ops), vm, bm, cons(
      (al_eq(tag, sym("var")) ? head(xaAirSroaClVars([op], vm, null)) : (al_eq(tag, sym("blk-ref")) ? xaAirSroaClRef(op, vm, bm) : ((al_eq(tag, sym("sw-arm")) && al_eq(xaAirVOpTag(nth(2n, op)), sym("blk-ref"))) ? [sym("sw-arm"), nth(1n, op), xaAirSroaClRef(nth(2n, op), vm, bm)] : op))),
      acc
    ));
  }
}

/** Renamed destinations or parameters: the name from `vm`, the type and the facts (`len-of` renamed) kept. */
export function xaAirSroaClDsts(ds: unknown, vm: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return reverse(acc);
  } else {
    const d = head(ds);
    const nn = nth(1n, (vm.get(nth(0n, d)) ?? null));
    const rest = (
      (pairp(tail(d)) && pairp(tail(tail(d))))
        ? [nth(1n, d), xaAirSroaFacts(nth(2n, d), vm, new Map(), null)]
        : tail(d)
    );
    return xaAirSroaClDsts(tail(ds), vm, cons(cons(nn, rest), acc));
  }
}

/** Renamed copy of an instruction vector. */
export function xaAirSroaClInsts(insts: unknown, i: unknown, n: unknown, vm: unknown, bm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    return xaAirSroaClInsts(insts, al_wrap((i + 1n)), n, vm, bm, cons(
      xaAirMkInst(
        xaAirSroaClDsts(xaAirInstDsts(ins), vm, null),
        xaAirInstOp(ins),
        xaAirSroaClOps(xaAirInstArgs(ins), vm, bm, null),
        xaAirSroaFacts(xaAirInstFacts(ins), vm, new Map(), null),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      ),
      acc
    ));
  }
}

/** Renamed copies of blocks `b`.. (the original loop version a failed entry guard runs). */
export function xaAirSroaClBlocks(blocks: unknown, b: unknown, nb: unknown, vm: unknown, bm: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const insts = xaAirBlkInsts(blk);
    return xaAirSroaClBlocks(blocks, al_wrap((b + 1n)), nb, vm, bm, cons(
      xaAirMkBlk(
        -1n,
        (bm.get(xaAirBlkName(blk)) ?? null),
        xaAirSroaClDsts(xaAirBlkParams(blk), vm, null),
        xaAirSroaClInsts(insts, 0n, al_len(insts), vm, bm, null),
        xaAirMkTerm(
          xaAirTermOp(term),
          xaAirSroaClOps(xaAirTermArgs(term), vm, bm, null),
          xaAirTermSrc(term),
          xaAirTermAttrs(term)
        ),
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/** Guard builder state `(vt taken bi cnt blocks records cur-name cur-insts)`: fresh SSA name `<base><n>`. */
export function xaAirSroaVgFresh(base: unknown, st: unknown): unknown {
  const nm = xaAirOptLicmFresh(base, "", nth(3n, st), nth(0n, st), nth(1n, st));
  return cons(
    nm,
    [
      nth(0n, st),
      mapPut(nth(1n, st), nm, true),
      nth(2n, st),
      al_wrap((nth(3n, st) + 1n)),
      nth(4n, st),
      nth(5n, st),
      nth(6n, st),
      nth(7n, st)
    ]
  );
}

/** Fresh guard block name; returns (name . st). */
export function xaAirSroaVgFreshBlk(st: unknown): unknown {
  const nm = xaAirOptLicmFreshBlk("sroa_vg", nth(3n, st), nth(2n, st));
  return cons(
    nm,
    [
      nth(0n, st),
      nth(1n, st),
      mapPut(nth(2n, st), nm, true),
      al_wrap((nth(3n, st) + 1n)),
      nth(4n, st),
      nth(5n, st),
      nth(6n, st),
      nth(7n, st)
    ]
  );
}

/** Appends an instruction to the current guard block. */
export function xaAirSroaVgEmit(ins: unknown, st: unknown): unknown {
  return [
    nth(0n, st),
    nth(1n, st),
    nth(2n, st),
    nth(3n, st),
    nth(4n, st),
    nth(5n, st),
    nth(6n, st),
    cons(ins, nth(7n, st))
  ];
}

/** Emits `(= (<fresh> ty) (op args...))`; returns (var . st). */
export function xaAirSroaVgDef(base: unknown, ty: unknown, op: unknown, args: unknown, st: unknown): unknown {
  const nr = xaAirSroaVgFresh(base, st);
  return cons(
    [sym("var"), head(nr)],
    xaAirSroaVgEmit(xaAirMkInst([[head(nr), ty]], op, args, null, null, null), tail(nr))
  );
}

/** Ends the current guard block with `term` and opens block `next` (nil for none). */
export function xaAirSroaVgClose(term: unknown, next: unknown, st: unknown): unknown {
  const blk = xaAirMkBlk(-1n, nth(6n, st), null, xaAirListToVec(reverse(nth(7n, st))), term, null);
  return [
    nth(0n, st),
    nth(1n, st),
    nth(2n, st),
    nth(3n, st),
    cons(blk, nth(4n, st)),
    nth(5n, st),
    next,
    null
  ];
}

/** Ends the current guard block with `br cnd next fail` and continues in a fresh block `next`. */
export function xaAirSroaVgBr(cnd: unknown, fail: unknown, st: unknown): unknown {
  const nr = xaAirSroaVgFreshBlk(st);
  return xaAirSroaVgClose(xaAirMkTerm("br", [cnd, [sym("blk-ref"), head(nr), null], fail], null, null), head(nr), tail(nr));
}

/** Emits one equality check per constant slot of `keys` on the refined entry value `ur`, failing to `fail`. */
export function xaAirSroaVgConsts(keys: unknown, consts: unknown, ur: unknown, fail: unknown, st: unknown): unknown {
  if ((keys === null)) {
    return st;
  } else {
    const c = (consts.get(head(keys)) ?? null);
    const ty = head(c);
    const x = xaAirSroaVgDef("sroa_vf", ty, "l.load", [[sym("imm-type"), ty], ur, [sym("imm-i"), head(keys)]], st);
    const e = (
      al_equal(ty, "val")
        ? (() => {
          const y = xaAirSroaVgDef("sroa_vc", "val", "h.const", [tail(c)], tail(x));
          return xaAirSroaVgDef("sroa_vk", "b1", "h.eq", [head(x), head(y)], tail(y));
        })()
        : xaAirSroaVgDef("sroa_vk", "b1", "l.eq", [head(x), tail(c)], tail(x))
    );
    return xaAirSroaVgConsts(tail(keys), consts, ur, fail, xaAirSroaVgBr(head(e), fail, tail(e)));
  }
}

/** Loads the varying fields of the refined entry value `ur`. Returns (slot -> (type . var) . st). */
export function xaAirSroaVgLoads(fields: unknown, ur: unknown, st: unknown, vals: unknown): unknown {
  if ((fields === null)) {
    return cons(vals, st);
  } else {
    const k = head(head(fields));
    const ty = tail(head(fields));
    const x = xaAirSroaVgDef("sroa_vf", ty, "l.load", [[sym("imm-type"), ty], ur, [sym("imm-i"), k]], st);
    return xaAirSroaVgLoads(tail(fields), ur, tail(x), mapPut(vals, k, cons(ty, head(x))));
  }
}

/** Operand `(type . op)` of slot `k` for the copy: a loaded field, an `h.const` of a `val` constant or the immediate. */
export function xaAirSroaVgSlotOp(k: unknown, vals: unknown, consts: unknown, st: unknown): unknown {
  const v = (vals.get(k) ?? null);
  const c = (consts.get(k) ?? null);
  if ((!(v === null))) {
    return cons(v, st);
  } else if (al_equal(head(c), "val")) {
    const r = xaAirSroaVgDef("sroa_vc", "val", "h.const", [tail(c)], st);
    return cons(cons("val", head(r)), tail(r));
  } else {
    return cons(c, st);
  }
}

/** Emits the initializing stores of a raw copy `p` for the slots `keys`. */
export function xaAirSroaVgStores(keys: unknown, p: unknown, vals: unknown, consts: unknown, st: unknown): unknown {
  if ((keys === null)) {
    return st;
  } else {
    const o = xaAirSroaVgSlotOp(head(keys), vals, consts, st);
    return xaAirSroaVgStores(tail(keys), p, vals, consts, xaAirSroaVgEmit(xaAirMkInst(
      null,
      "l.store",
      [[sym("imm-type"), head(head(o))], p, [sym("imm-i"), al_wrap((head(keys) + 5n))], tail(head(o))],
      null,
      null,
      null
    ), tail(o)));
  }
}

/** Emits the elements `k`.. of a boxed vector copy and the `h.vec.new`. Returns (var . st). */
export function xaAirSroaVgVec(n: unknown, k: unknown, vals: unknown, consts: unknown, st: unknown, acc: unknown): unknown {
  if ((k >= n)) {
    return xaAirSroaVgDef("sroa_vr", "val", "h.vec.new", reverse(acc), st);
  } else {
    const o = xaAirSroaVgSlotOp(al_wrap((11n + al_wrap((k * 8n)))), vals, consts, st);
    return xaAirSroaVgVec(n, al_wrap((k + 1n)), vals, consts, tail(o), cons(tail(head(o)), acc));
  }
}

/** Emits a fresh record of group `g`'s shape holding the fields of the refined entry value `ur`. Returns (var . st). */
export function xaAirSroaVgBuild(ur: unknown, g: unknown, st: unknown): unknown {
  const r0 = nth(4n, g);
  const ld = xaAirSroaVgLoads(nth(2n, g), ur, st, new Map());
  if ((nth(5n, r0) === null)) {
    return xaAirSroaVgVec(xaAirSroaVecLen(r0), 0n, head(ld), nth(3n, g), tail(ld), null);
  } else {
    const hdr = xaAirSroaRHdr(r0);
    const p = xaAirSroaVgDef("sroa_vp", "ptr", "l.alloc", [[sym("imm-i"), al_wrap(al_div(hdr, 256n))], [sym("imm-i"), hdr]], tail(ld));
    const s1 = xaAirSroaVgStores(mapKeys(xaAirSroaRSlots(r0)), head(p), head(ld), nth(3n, g), tail(p));
    return xaAirSroaVgDef("sroa_vr", "val", "l.tag", [head(p), [sym("imm-i"), 5n]], s1);
  }
}

/**
 * Emits the guard and copy of entry value `u` for group `g`: kind and exact header tests, constant slot checks, field
 * loads and a fresh record of the group shape, any failed test jumping to `fail`. Returns (var . st).
 */
export function xaAirSroaVgExt(u: unknown, g: unknown, fail: unknown, st: unknown): unknown {
  const r0 = nth(4n, g);
  const k = xaAirSroaRKind(r0);
  const c1 = xaAirSroaVgDef("sroa_vk", "b1", "h.is", [[sym("imm-kind"), k], u], st);
  const ur = xaAirSroaVgDef("sroa_vu", "val", "h.refine", [u, [sym("imm-fact"), ["kind", k]]], xaAirSroaVgBr(head(c1), fail, tail(c1)));
  if (al_equal(k, "pair")) {
    const a = xaAirSroaVgDef("sroa_vf", "val", "h.car", [head(ur)], tail(ur));
    const d = xaAirSroaVgDef("sroa_vf", "val", "h.cdr", [head(ur)], tail(a));
    return xaAirSroaVgDef("sroa_vr", "val", "h.cons", [head(a), head(d)], tail(d));
  } else {
    const h = xaAirSroaVgDef("sroa_vh", "i64", "l.load", [[sym("imm-type"), "i64"], head(ur), [sym("imm-i"), al_wrap((0n - xaAirSroaRTag(r0)))]], tail(ur));
    const c2 = xaAirSroaVgDef("sroa_vk", "b1", "l.eq", [head(h), [sym("imm-i"), xaAirSroaRHdr(r0)]], tail(h));
    const s3 = xaAirSroaVgConsts(mapKeys(nth(3n, g)), nth(3n, g), head(ur), fail, xaAirSroaVgBr(head(c2), fail, tail(c2)));
    return xaAirSroaVgBuild(head(ur), g, s3);
  }
}

/** Entry-value positions `(j . group)` of one entry edge: versioned parameters fed a variable that aliases no root. */
export function xaAirSroaVeExts(args: unknown, j: bigint, gm: unknown, vx: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const g = ((gm === null) ? null : (gm.get(j) ?? null));
    const nm = xaAirSroaVname(head(args));
    const ext = (
      al_bool((!(g === null))) &&
      (
        al_bool((!(nm === null))) &&
        al_bool((!((nth(1n, vx)).has(nm) && (nth(2n, vx)).has(((nth(1n, vx)).get(nm) ?? null)))))
      )
    );
    return xaAirSroaVeExts(tail(args), al_wrap((j + 1n)), gm, vx, (al_truthy(ext) ? cons(cons(j, g), acc) : acc));
  }
}

/** Guards and copies every entry value of `ex`. Returns (index -> copy var . st), recording the copies in `st`. */
export function xaAirSroaVgExts(ex: unknown, args: unknown, fail: unknown, st: unknown, subs: unknown): unknown {
  if ((ex === null)) {
    return cons(subs, st);
  } else {
    const j = head(head(ex));
    const r = xaAirSroaVgExt(nth(j, args), tail(head(ex)), fail, st);
    const s1 = tail(r);
    return xaAirSroaVgExts(tail(ex), args, fail, [
      nth(0n, s1),
      nth(1n, s1),
      nth(2n, s1),
      nth(3n, s1),
      nth(4n, s1),
      cons(nth(1n, head(r)), nth(5n, s1)),
      nth(6n, s1),
      nth(7n, s1)
    ], mapPut(subs, j, head(r)));
  }
}

/** Edge arguments with the guarded positions replaced by their copies. */
export function xaAirSroaVeSubargs(args: unknown, j: bigint, subs: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const r = (subs.get(j) ?? null);
    return xaAirSroaVeSubargs(tail(args), al_wrap((j + 1n)), subs, cons(((r === null) ? head(args) : r), acc));
  }
}

/**
 * Routes one edge through a guard chain when it feeds an unknown value to a versioned parameter: success copies the
 * value and continues into the loop, failure takes `bm` (a fixed edge, or the clone of the target under the map `bm`).
 * Returns (edge . st).
 */
export function xaAirSroaVeEdge(ref: unknown, vx: unknown, bm: unknown, st: unknown): unknown {
  const ex = xaAirSroaVeExts(nth(2n, ref), 0n, ((nth(0n, vx)).get(nth(1n, ref)) ?? null), vx, null);
  if ((ex === null)) {
    return cons(ref, st);
  } else {
    const nr = xaAirSroaVgFreshBlk(st);
    const s0 = tail(nr);
    const s1 = [nth(0n, s0), nth(1n, s0), nth(2n, s0), nth(3n, s0), nth(4n, s0), nth(5n, s0), head(nr), null];
    const gr = xaAirSroaVgExts(ex, nth(2n, ref), (mapp(bm) ? [sym("blk-ref"), (bm.get(nth(1n, ref)) ?? null), nth(2n, ref)] : bm), s1, new Map());
    const jt = xaAirMkTerm(
      "jump",
      [[sym("blk-ref"), nth(1n, ref), xaAirSroaVeSubargs(nth(2n, ref), 0n, head(gr), null)]],
      null,
      null
    );
    return cons([sym("blk-ref"), head(nr), null], xaAirSroaVgClose(jt, null, tail(gr)));
  }
}

/** Rewrites the entry terminator operands edge by edge. Returns (ops . st). */
export function xaAirSroaVeOps(ops: unknown, vx: unknown, bm: unknown, st: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return cons(reverse(acc), st);
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    if (al_eq(tag, sym("blk-ref"))) {
      const r = xaAirSroaVeEdge(op, vx, bm, st);
      return xaAirSroaVeOps(tail(ops), vx, bm, tail(r), cons(head(r), acc));
    } else if ((al_eq(tag, sym("sw-arm")) && al_eq(xaAirVOpTag(nth(2n, op)), sym("blk-ref")))) {
      const r = xaAirSroaVeEdge(nth(2n, op), vx, bm, st);
      return xaAirSroaVeOps(tail(ops), vx, bm, tail(r), cons([sym("sw-arm"), nth(1n, op), head(r)], acc));
    } else {
      return xaAirSroaVeOps(tail(ops), vx, bm, st, cons(op, acc));
    }
  }
}

/** True when some edge of `ops` feeds an unknown value to a versioned parameter. */
export function xaAirSroaVeAnyP(ops: unknown, vx: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("blk-ref")) &&
    pairp(xaAirSroaVeExts(nth(2n, head(ops)), 0n, ((nth(0n, vx)).get(nth(1n, head(ops))) ?? null), vx, null)))) {
    return true;
  } else if (al_eq(xaAirVOpTag(head(ops)), sym("sw-arm"))) {
    return xaAirSroaVeAnyP(cons(nth(2n, head(ops)), tail(ops)), vx);
  } else {
    return xaAirSroaVeAnyP(tail(ops), vx);
  }
}

/**
 * Extends the guard tails of an already versioned function: each tail edge feeding unknown values (fields an earlier
 * copy loaded) to versioned parameters gets its own guard chain failing to the tail's failure edge. Returns
 * (fn . copy-names).
 */
export function xaAirSroaChainExtend(fn: unknown, vx: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const st0 = [
    xaAirSroaDefnames(blocks, 0n, nb, new Map()),
    new Map(),
    xaAirSroaBlkidx(blocks, 0n, nb, new Map()),
    0n,
    null,
    null,
    null,
    null
  ];
  const r = xaAirSroaCeBlocks(blocks, 0n, nb, vx, st0, null);
  return cons(
    xaAirOptRebuildFn(fn, xaAirListToVec(xaAppendFast(head(r), reverse(nth(4n, tail(r)))))),
    nth(5n, tail(r))
  );
}

/** Blocks with every guard tail terminator routed through new guard chains. Returns (blocks . st). */
export function xaAirSroaCeBlocks(blocks: unknown, b: unknown, nb: unknown, vx: unknown, st: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return cons(reverse(acc), st);
  } else {
    const blk = al_vec_ref(blocks, b);
    const f = ((nth(3n, vx)).get(b) ?? null);
    const term = xaAirBlkTerm(blk);
    const er = ((f === null) ? null : xaAirSroaVeOps(xaAirTermArgs(term), vx, f, st, null));
    return xaAirSroaCeBlocks(blocks, al_wrap((b + 1n)), nb, vx, ((er === null) ? st : tail(er)), cons(
      (
        (er === null)
          ? blk
          : xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            xaAirBlkInsts(blk),
            xaAirMkTerm(xaAirTermOp(term), head(er), xaAirTermSrc(term), xaAirTermAttrs(term)),
            xaAirBlkAttrs(blk)
          )
      ),
      acc
    ));
  }
}

/**
 * Loop-versioned copy of `fn` under plan `vx`: the entry block, its guard chains, the blocks to optimize and a renamed
 * original copy behind every failed guard. Returns (fn . copy-names).
 */
export function xaAirSroaVersion(fn: unknown, vx: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const vt = xaAirSroaDefnames(blocks, 0n, nb, new Map());
  const cm = xaAirSroaClMaps(blocks, 1n, nb, vt, xaAirSroaBlkidx(blocks, 0n, nb, new Map()), new Map(), new Map(), new Map());
  const e = al_vec_ref(blocks, 0n);
  const term = xaAirBlkTerm(e);
  const er = xaAirSroaVeOps(xaAirTermArgs(term), vx, nth(1n, cm), [vt, nth(3n, cm), nth(2n, cm), 0n, null, null, null, null], null);
  const ne = xaAirMkBlk(
    0n,
    xaAirBlkName(e),
    xaAirBlkParams(e),
    xaAirBlkInsts(e),
    xaAirMkTerm(xaAirTermOp(term), head(er), xaAirTermSrc(term), xaAirTermAttrs(term)),
    xaAirBlkAttrs(e)
  );
  const ob = xaAirSroaClBlocks(blocks, 1n, nb, nth(0n, cm), nth(1n, cm), null);
  const body = tail(xaAirOptLicmVecToList(blocks, al_wrap((nb - 1n)), null));
  return cons(
    xaAirOptRebuildFn(
      fn,
      xaAirListToVec(cons(ne, xaAppendFast(body, xaAppendFast(reverse(nth(4n, tail(er))), ob))))
    ),
    nth(5n, tail(er))
  );
}

/** Name -> function index of a module's functions. */
export function xaAirSroaFnMap(fns: unknown, m: unknown): unknown {
  if ((fns === null)) {
    return m;
  } else {
    return xaAirSroaFnMap(tail(fns), mapPut(m, xaAirFnName(head(fns)), head(fns)));
  }
}

/**
 * True when every attribute of a closure call site is semantic-free for a direct call: `pure`, `cap` (the inliner checks
 * the callee's capabilities) or a `ret-guard` of `any`.
 */
export function xaAirSroaCloAttrsOk(attrs: unknown): unknown {
  if ((attrs === null)) {
    return true;
  } else if ((!pairp(head(attrs)))) {
    return null;
  } else if ((al_equal(head(head(attrs)), "pure") || al_equal(head(head(attrs)), "cap"))) {
    return xaAirSroaCloAttrsOk(tail(attrs));
  } else if ((al_equal(head(head(attrs)), "ret-guard") && al_equal(nth(1n, head(attrs)), "any"))) {
    return xaAirSroaCloAttrsOk(tail(attrs));
  } else {
    return null;
  }
}

/** True when every parameter spec of `ps` has type `val`. */
export function xaAirSroaAllValP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((!(al_equal(al_str(xaAirVParamType(head(ps))), "val")))) {
    return null;
  } else {
    return xaAirSroaAllValP(tail(ps));
  }
}

/**
 * True when `fn` can stand behind a devirtualized closure: one `val` result, `val` parameters, no instrumentation or
 * special entry attribute and no variadic result.
 */
export function xaAirSroaLamOkP(fn: unknown): unknown {
  return (
    (!(fn === null))
      ? (
        al_equal(xaAirFnRets(fn), ["val"])
          ? (
            (!al_truthy(xaAirOptHInlineFnForbiddenAttrP(fn)))
              ? (
                al_truthy(xaAirSroaAllValP(xaAirFnParams(fn)))
                  ? al_bool((xaListLen(xaAirBlkParams(al_vec_ref(xaAirFnBlocks(fn), 0n))) === xaListLen(xaAirFnParams(fn))))
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Collects `l.clo.self` results of one block's instructions into the set `s`. */
export function xaAirSroaSelfInsts(insts: unknown, i: unknown, n: unknown, s: unknown): unknown {
  if ((i >= n)) {
    return s;
  } else {
    const ins = al_vec_ref(insts, i);
    return xaAirSroaSelfInsts(insts, al_wrap((i + 1n)), n, (
      (al_equal(al_str(xaAirInstOp(ins)), "l.clo.self") && (!(xaAirSroaDst1(ins) === null)))
        ? mapPut(s, xaAirSroaDst1(ins), true)
        : s
    ));
  }
}

/**
 * Environment rewrite of one block of a lambda: capture loads become cap parameters (`subst`), `l.clo.self` and those
 * loads are deleted (`dels`). Returns `(subst dels)` or nil when the closure itself is used any other way.
 */
export function xaAirSroaEnvInsts(insts: unknown, i: unknown, n: unknown, b: unknown, selfs: unknown, ncaps: unknown, cps: unknown, st: unknown): unknown {
  if ((i >= n)) {
    return st;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const hit = al_bool((al_len(xaAirSroaCountRefs(args, selfs, new Map())) > 0n));
    const off = ((xaListLen(args) === 3n) ? xaAirSroaImmInt(nth(2n, args)) : null);
    const k = ((off === null) ? -1n : al_wrap(al_div(al_wrap((off - 36n)), 8n)));
    const capP = (
      al_truthy(hit)
        ? (
          al_equal(op, "l.load") &&
          (
            al_equal(xaAirSroaImmType(head(args)), "val") &&
            (
              al_bool(selfs.has(xaAirSroaVname(nth(1n, args)))) &&
              (
                al_bool((!(off === null))) &&
                (
                  al_bool((off >= 36n)) &&
                  (
                    al_bool((al_mod(al_wrap((off - 36n)), 8n) === 0n)) &&
                    (al_bool((k < ncaps)) && al_bool((!(xaAirSroaDst1(ins) === null))))
                  )
                )
              )
            )
          )
        )
        : null
    );
    if (al_equal(op, "l.clo.self")) {
      return xaAirSroaEnvInsts(insts, al_wrap((i + 1n)), n, b, selfs, ncaps, cps, [nth(0n, st), mapPut(nth(1n, st), xaAirSroaKey(b, i), true)]);
    } else if ((!al_truthy(hit))) {
      return xaAirSroaEnvInsts(insts, al_wrap((i + 1n)), n, b, selfs, ncaps, cps, st);
    } else if (al_truthy(capP)) {
      return xaAirSroaEnvInsts(insts, al_wrap((i + 1n)), n, b, selfs, ncaps, cps, [
        mapPut(nth(0n, st), xaAirSroaDst1(ins), [sym("var"), nth(k, cps)]),
        mapPut(nth(1n, st), xaAirSroaKey(b, i), true)
      ]);
    } else {
      return null;
    }
  }
}

/** Environment rewrite over every block of a lambda (terminators may not use the closure). Returns `(subst dels)` or nil. */
export function xaAirSroaEnvBlocks(blocks: unknown, b: unknown, nb: unknown, selfs: unknown, ncaps: unknown, cps: unknown, st: unknown): unknown {
  if (((st === null) || (b >= nb))) {
    return st;
  } else if ((al_len(xaAirSroaCountRefs(xaAirTermArgs(xaAirBlkTerm(al_vec_ref(blocks, b))), selfs, new Map())) > 0n)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirSroaEnvBlocks(blocks, al_wrap((b + 1n)), nb, selfs, ncaps, cps, xaAirSroaEnvInsts(insts, 0n, al_len(insts), b, selfs, ncaps, cps, st));
  }
}

/** Instructions of one block without the keys of `dels`. */
export function xaAirSroaKeepInsts(insts: unknown, i: unknown, n: unknown, b: unknown, dels: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirSroaKeepInsts(insts, al_wrap((i + 1n)), n, b, dels, (dels.has(xaAirSroaKey(b, i)) ? acc : cons(al_vec_ref(insts, i), acc)));
  }
}

/** Blocks without the deleted instructions; the entry block gets `pre` prepended to its parameters. */
export function xaAirSroaEnvRebuild(blocks: unknown, b: unknown, nb: unknown, dels: unknown, pre: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    return xaAirSroaEnvRebuild(blocks, al_wrap((b + 1n)), nb, dels, pre, cons(
      xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        ((b === 0n) ? xaAppendFast(pre, xaAirBlkParams(blk)) : xaAirBlkParams(blk)),
        xaAirSroaKeepInsts(insts, 0n, al_len(insts), b, dels, null),
        xaAirBlkTerm(blk),
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/** Fresh parameter specs `(name val nil)` for `n` captured values. */
export function xaAirSroaCapParams(n: unknown, k: bigint, vt: unknown, taken: unknown, acc: unknown): unknown {
  if ((k >= n)) {
    return reverse(acc);
  } else {
    const nm = xaAirOptLicmFresh("sroa_cap", "", k, vt, taken);
    return xaAirSroaCapParams(n, al_wrap((k + 1n)), vt, mapPut(taken, nm, true), cons([nm, "val", null], acc));
  }
}

/** Builds the function `name` taking `pre` (fresh parameter specs) before the parameters of `fn`, over `blocks`. */
export function xaAirSroaMkLike(fn: unknown, name: unknown, pre: unknown, blocks: unknown): unknown {
  return xaAirOptRebuildFn(
    xaAirMkFn(
      name,
      xaAppendFast(pre, xaAirFnParams(fn)),
      xaAirFnRets(fn),
      xaAirFnEffects(fn),
      xaAirFnCaps(fn),
      blocks,
      new Map(),
      null,
      new Map(),
      xaAirFnAttrs(fn)
    ),
    blocks
  );
}

/**
 * Environment-unpacked copy `name` of lambda `fn` for `ncaps` captures: the captures become leading parameters and every
 * capture load reads them, or nil when the lambda uses its closure any other way.
 */
export function xaAirSroaEnvFn(fn: unknown, ncaps: unknown, name: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const selfs = xaAirSroaSelfScan(blocks, 0n, nb, new Map());
  const vt = xaAirSroaDefnames(blocks, 0n, nb, new Map());
  const pre = xaAirSroaCapParams(ncaps, 0n, vt, new Map(), null);
  const cps = xaAirSroaDstNames(reverse(pre), null);
  const st = xaAirSroaEnvBlocks(blocks, 0n, nb, selfs, ncaps, cps, [new Map(), new Map()]);
  if ((st === null)) {
    return null;
  } else {
    const bs = xaAirSroaEnvRebuild(blocks, 0n, nb, nth(1n, st), pre, null);
    return xaAirSroaMkLike(fn, name, pre, xaAirOptApplySubstBlks(bs, 0n, nb, nth(0n, st), null));
  }
}

/** `l.clo.self` results of every block. */
export function xaAirSroaSelfScan(blocks: unknown, b: unknown, nb: unknown, s: unknown): unknown {
  if ((b >= nb)) {
    return s;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirSroaSelfScan(blocks, al_wrap((b + 1n)), nb, xaAirSroaSelfInsts(insts, 0n, al_len(insts), s));
  }
}

/** Data kinds under which an unpacked lambda or specialized higher-order function is checked as an inline candidate. */
export function xaAirSroaCloKinds(dk: unknown): unknown {
  return mapPut(mapPut(dk, sym("rt-ok"), true), sym("trap-ok"), true);
}

/** Fresh module-unique name `<base>__sroa_env<k>`. */
export function xaAirSroaCloName(base: unknown, fm: unknown, pend: unknown, k: bigint): unknown {
  const nm = (base + ("__sroa_env" + numberToString(k)));
  if ((fm.has(nm) || pend.has(nm))) {
    return xaAirSroaCloName(base, fm, pend, al_wrap((k + 1n)));
  } else {
    return nm;
  }
}

/** Local closure roots of one block: `name -> (target nparams caps)` for each `h.clo.new` of a known lambda. */
export function xaAirSroaCloInsts(insts: unknown, i: unknown, n: unknown, fm: unknown, roots: unknown): unknown {
  if ((i >= n)) {
    return roots;
  } else {
    const ins = al_vec_ref(insts, i);
    const args = xaAirInstArgs(ins);
    const d0 = xaAirSroaDst1(ins);
    const tgt = (
      ((!(d0 === null)) &&
        al_equal(al_str(xaAirInstOp(ins)), "h.clo.new") &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
        ? (fm.get(al_str(nth(1n, head(args)))) ?? null)
        : null
    );
    const ok = (
      (!(tgt === null))
        ? (
          al_truthy(xaAirSroaLamOkP(tgt))
            ? (
              al_bool((!al_truthy(xaAirVIsConsumingP(ins)))) &&
              al_bool((!(al_truthy(xaAirVHasFactP(xaAirInstFacts(ins), "unique")))))
            )
            : null
        )
        : null
    );
    return xaAirSroaCloInsts(insts, al_wrap((i + 1n)), n, fm, (
      al_truthy(ok)
        ? mapPut(roots, d0, [xaAirFnName(tgt), xaListLen(xaAirFnParams(tgt)), tail(args)])
        : roots
    ));
  }
}

/** Local closure roots of a function. */
export function xaAirSroaCloRoots(blocks: unknown, b: unknown, nb: unknown, fm: unknown, roots: unknown): unknown {
  if ((b >= nb)) {
    return roots;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirSroaCloRoots(blocks, al_wrap((b + 1n)), nb, fm, xaAirSroaCloInsts(insts, 0n, al_len(insts), fm, roots));
  }
}

/** Aliases each parameter of the components `labs` fed by exactly one closure root. Returns (alias . pmap). */
export function xaAirSroaCloAliasGrps(labs: unknown, gm: unknown, inc: unknown, alias: unknown, roots: unknown, cand: unknown, pmap: unknown): unknown {
  if ((labs === null)) {
    return cons(alias, pmap);
  } else {
    const ps = (gm.get(head(labs)) ?? null);
    const fe = xaAirSroaGf(ps, inc, alias, roots, cand, cons(new Map(), null));
    const fs = mapKeys(head(fe));
    if ((pairp(fs) && (tail(fs) === null) && (!al_truthy(tail(fe))))) {
      return xaAirSroaCloAliasGrps(tail(labs), gm, inc, xaAirSroaCloAliasPs(ps, head(fs), alias), roots, cand, xaAirSroaCloPmap(ps, cand, pmap));
    } else {
      return xaAirSroaCloAliasGrps(tail(labs), gm, inc, alias, roots, cand, pmap);
    }
  }
}

/** Maps every name of `ps` to root `rn`. */
export function xaAirSroaCloAliasPs(ps: unknown, rn: unknown, alias: unknown): unknown {
  if ((ps === null)) {
    return alias;
  } else {
    return xaAirSroaCloAliasPs(tail(ps), rn, mapPut(alias, head(ps), rn));
  }
}

/** Records the `(block . index)` of every parameter of `ps`. */
export function xaAirSroaCloPmap(ps: unknown, cand: unknown, pmap: unknown): unknown {
  if ((ps === null)) {
    return pmap;
  } else {
    return xaAirSroaCloPmap(tail(ps), cand, mapPut(pmap, head(ps), (cand.get(head(ps)) ?? null)));
  }
}

/**
 * Aliases of the closure roots through block parameters every edge feeds with one closure (greatest fixed point, so a
 * closure carried unchanged around a loop stays known). Returns (alias . pmap).
 */
export function xaAirSroaCloAlias(blocks: unknown, nb: unknown, badt: unknown, roots: unknown): unknown {
  const alias = xaAirSroaSeedAlias(mapKeys(roots), new Map());
  const inc = xaAirSroaIncSrc(blocks, 0n, nb, new Map());
  const cand0 = xaAirSroaGcBlocks(blocks, 0n, nb, inc, badt, alias, new Map());
  const names = mapKeys(cand0);
  const n = al_wrap((xaListLen(names) + 1n));
  if ((names === null)) {
    return cons(alias, new Map());
  } else {
    const cand = xaAirSroaGcFix(names, inc, alias, roots, cand0, null, n);
    const pairs = xaAirSroaGcPairs(names, inc, cand, null);
    const gm = xaAirSroaLabGroups(names, xaAirSroaLabFix(pairs, xaAirSroaLabInit(names, 0n, new Map()), n), cand, new Map());
    return xaAirSroaCloAliasGrps(mapKeys(gm), gm, inc, alias, roots, cand, new Map());
  }
}

/**
 * Site of a closure use at operand `pos` of instruction `ins`, or nil when it escapes: 'fc (`rt_b_funcall`), 'clo
 * (`call.clo`) with the target's arity, or `(hof . name)` (the closure passed to a known function).
 */
export function xaAirSroaCloSite(ins: unknown, pos: unknown, info: unknown, fm: unknown, fname: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const dsts = xaAirInstDsts(ins);
  const one = (
    pairp(dsts) &&
    (al_bool((tail(dsts) === null)) && al_equal(al_str(xaAirVDstType(head(dsts))), "val"))
  );
  const aok = xaAirSroaCloAttrsOk(xaAirInstAttrs(ins));
  const n = xaListLen(args);
  if ((!(al_truthy(one) && al_truthy(aok)))) {
    return null;
  } else if ((al_equal(op, "call.rt") &&
    (pos === 1n) &&
    al_equal(xaAirVCalleeName(args), "rt_b_funcall") &&
    (al_wrap((n - 2n)) === nth(1n, info)))) {
    return sym("fc");
  } else if ((al_equal(op, "call.clo") && (pos === 0n) && (al_wrap((n - 1n)) === nth(1n, info)))) {
    return sym("clo");
  } else if ((al_equal(op, "call") &&
    (pos >= 1n) &&
    (xaAirInstAttrs(ins) === null) &&
    al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
    fm.has(xaAirVCalleeName(args)) &&
    (!(al_equal(xaAirVCalleeName(args), fname))))) {
    return [sym("hof"), xaAirVCalleeName(args), pos];
  } else {
    return null;
  }
}

/** Classifies the closure uses of one block's instructions. Returns `(bad sites)`, sites mapping a root to `(key . site)`. */
export function xaAirSroaCloClsInsts(insts: unknown, i: unknown, n: unknown, b: unknown, cctx: unknown, st: unknown): unknown {
  if ((i >= n)) {
    return st;
  } else {
    const ins = al_vec_ref(insts, i);
    const good = nth(0n, cctx);
    const hits = xaAirSroaAliasArgs(xaAirInstArgs(ins), 0n, nth(4n, cctx), good, null);
    const rn = ((pairp(hits) && (tail(hits) === null)) ? tail(head(hits)) : null);
    const s = (
      (rn === null)
        ? null
        : xaAirSroaCloSite(ins, head(head(hits)), (good.get(rn) ?? null), nth(2n, cctx), nth(3n, cctx))
    );
    return xaAirSroaCloClsInsts(insts, al_wrap((i + 1n)), n, b, cctx, ((hits === null) ? st : ((s === null) ? [xaAirSroaMarkBad(hits, nth(0n, st)), nth(1n, st)] : [
      nth(0n, st),
      mapPut(nth(1n, st), rn, cons(cons(xaAirSroaKey(b, i), s), ((nth(1n, st)).get(rn) ?? null)))
    ])));
  }
}

/**
 * Classifies a terminator: a `tailcall.clo` of a closure with matching arity is a 'tail site (keyed -1-b); other
 * operands escape unless they are edges into a parameter aliasing the same closure.
 */
export function xaAirSroaCloClsTerm(term: unknown, b: unknown, cctx: unknown, st: unknown): unknown {
  const args = xaAirTermArgs(term);
  const good = nth(0n, cctx);
  const hits = xaAirSroaAliasArgs(args, 0n, nth(4n, cctx), good, null);
  const rn = ((pairp(hits) && (tail(hits) === null) && (head(head(hits)) === 0n)) ? tail(head(hits)) : null);
  if (((!(rn === null)) &&
    al_equal(al_str(xaAirTermOp(term)), "tailcall.clo") &&
    al_truthy(xaAirSroaCloAttrsOk(xaAirTermAttrs(term))) &&
    (al_wrap((xaListLen(args) - 1n)) === nth(1n, (good.get(rn) ?? null))))) {
    return [
      nth(0n, st),
      mapPut(nth(1n, st), rn, cons(cons(al_wrap((-1n - b)), sym("tail")), ((nth(1n, st)).get(rn) ?? null)))
    ];
  } else {
    return [xaAirSroaClassifyTerm(args, nth(4n, cctx), good, nth(0n, st)), nth(1n, st)];
  }
}

/** Classifies the closure uses of every block. Returns `(bad sites)`. */
export function xaAirSroaCloCls(blocks: unknown, b: unknown, nb: unknown, cctx: unknown, st: unknown): unknown {
  if ((b >= nb)) {
    return st;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const s1 = xaAirSroaCloClsInsts(insts, 0n, al_len(insts), b, cctx, st);
    return xaAirSroaCloCls(blocks, al_wrap((b + 1n)), nb, cctx, xaAirSroaCloClsTerm(xaAirBlkTerm(blk), b, cctx, s1));
  }
}

/** Closure analysis of a function: `(roots alias pmap bad sites)` for the closure roots `roots`. */
export function xaAirSroaCloAnalyze(fn: unknown, roots: unknown, fm: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const cfg = xaAirSroaCfgLoop(blocks, 0n, nb, new Map(), new Map());
  const ap = xaAirSroaCloAlias(blocks, nb, tail(cfg), roots);
  const ectx = [
    null,
    head(ap),
    blocks,
    xaAirSroaBlkidx(blocks, 0n, nb, new Map()),
    tail(ap),
    null,
    new Map(),
    new Map(),
    new Map()
  ];
  const cl = xaAirSroaCloCls(blocks, 0n, nb, [roots, head(ap), fm, xaAirFnName(fn), ectx], [new Map(), new Map()]);
  return [roots, head(ap), tail(ap), nth(0n, cl), nth(1n, cl)];
}

/** First closure root of `rns` free of escapes with at least one site, or nil. */
export function xaAirSroaCloPick(rns: unknown, an: unknown): unknown {
  if ((rns === null)) {
    return null;
  } else if (((!((nth(3n, an)).has(head(rns)))) && pairp(((nth(4n, an)).get(head(rns)) ?? null)))) {
    return head(rns);
  } else {
    return xaAirSroaCloPick(tail(rns), an);
  }
}

/** First higher-order site `(key . (hof . name))` among `sites`, or nil. */
export function xaAirSroaCloHofSite(sites: unknown): unknown {
  if ((sites === null)) {
    return null;
  } else if (pairp(tail(head(sites)))) {
    return head(sites);
  } else {
    return xaAirSroaCloHofSite(tail(sites));
  }
}

/** Instruction at key `key` of a block vector. */
export function xaAirSroaInstAt(blocks: unknown, key: unknown): unknown {
  return al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, al_wrap(al_div(key, 1048576n)))), al_mod(key, 1048576n));
}

/** List `xs` without its element at index `k`. */
export function xaAirSroaDropNth(xs: unknown, k: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((k === 0n)) {
    return xaAppendFast(reverse(acc), tail(xs));
  } else {
    return xaAirSroaDropNth(tail(xs), al_wrap((k - 1n)), cons(head(xs), acc));
  }
}

/** Variable operands of parameter specs. */
export function xaAirSroaParamVars(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaAirSroaParamVars(tail(ps), cons([sym("var"), nth(0n, head(ps))], acc));
  }
}

/** Direct call of a devirtualized closure site: `(call (sym tgt) caps... rest...)` with the site's results and facts. */
export function xaAirSroaCloCall(ins: unknown, tgt: unknown, caps: unknown, rest: unknown): unknown {
  return xaAirMkInst(
    xaAirInstDsts(ins),
    "call",
    cons([sym("imm-sym"), tgt], xaAppendFast(caps, rest)),
    xaAirInstFacts(ins),
    xaAirInstSrc(ins),
    null
  );
}

/** Instruction replacements of the direct sites `sites` (key -> inst) for target `tgt` and captured operands `caps`. */
export function xaAirSroaCloReps(sites: unknown, blocks: unknown, tgt: unknown, caps: unknown, reps: unknown): unknown {
  if ((sites === null)) {
    return reps;
  } else {
    const k = head(head(sites));
    const s = tail(head(sites));
    const ins = ((k < 0n) ? null : xaAirSroaInstAt(blocks, k));
    const args = ((ins === null) ? null : xaAirInstArgs(ins));
    return xaAirSroaCloReps(tail(sites), blocks, tgt, caps, (al_eq(s, sym("fc")) ? mapPut(reps, k, xaAirSroaCloCall(ins, tgt, caps, tail(tail(args)))) : (al_eq(s, sym("clo")) ? mapPut(reps, k, xaAirSroaCloCall(ins, tgt, caps, tail(args))) : reps)));
  }
}

/**
 * Terminator replacements of the tail sites (block -> (extra-inst . term)): a direct `tailcall` when `spec`, else a
 * direct call returning its result. Returns (treps . taken).
 */
export function xaAirSroaCloTreps(sites: unknown, blocks: unknown, tgt: unknown, caps: unknown, spec: unknown, vt: unknown, taken: unknown, treps: unknown): unknown {
  if ((sites === null)) {
    return cons(treps, taken);
  } else {
    const k = head(head(sites));
    const b = al_wrap((-1n - k));
    const term = ((k < 0n) ? xaAirBlkTerm(al_vec_ref(blocks, b)) : null);
    const rest = ((term === null) ? null : tail(xaAirTermArgs(term)));
    const cargs = cons([sym("imm-sym"), tgt], xaAppendFast(caps, rest));
    const nm = (((term === null) || al_truthy(spec)) ? null : xaAirOptLicmFresh("sroa_ct", "", b, vt, taken));
    return xaAirSroaCloTreps(tail(sites), blocks, tgt, caps, spec, vt, ((nm === null) ? taken : mapPut(taken, nm, true)), ((term === null) ? treps : (al_truthy(spec) ? mapPut(treps, b, cons(null, xaAirMkTerm("tailcall", cargs, xaAirTermSrc(term), null))) : mapPut(treps, b, cons(
      xaAirMkInst([[nm, "val"]], "call", cargs, null, xaAirTermSrc(term), null),
      xaAirMkTerm("ret", [[sym("var"), nm]], xaAirTermSrc(term), null)
    )))));
  }
}

/** Dropped alias parameters of closure root `rn`: block name -> indices. */
export function xaAirSroaCloDrop(ps: unknown, alias: unknown, pmap: unknown, rn: unknown, drop: unknown): unknown {
  if ((ps === null)) {
    return drop;
  } else {
    const pj = (pmap.get(head(ps)) ?? null);
    return xaAirSroaCloDrop(tail(ps), alias, pmap, rn, (
      al_equal((alias.get(head(ps)) ?? null), rn)
        ? mapPut(drop, head(pj), cons(tail(pj), (drop.get(head(pj)) ?? null)))
        : drop
    ));
  }
}

/** Instructions of one block under the replacements `reps`, reversed onto `acc`. */
export function xaAirSroaCloRwInsts(insts: unknown, i: unknown, n: unknown, b: unknown, reps: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const r = (reps.get(xaAirSroaKey(b, i)) ?? null);
    return xaAirSroaCloRwInsts(insts, al_wrap((i + 1n)), n, b, reps, cons(((r === null) ? al_vec_ref(insts, i) : r), acc));
  }
}

/**
 * Rewrites every block for closure devirtualization: replaced instructions and terminators, alias parameters and
 * their edge arguments dropped.
 */
export function xaAirSroaCloRw(blocks: unknown, b: unknown, nb: unknown, reps: unknown, treps: unknown, drop: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const bname = xaAirBlkName(blk);
    const insts = xaAirBlkInsts(blk);
    const tr = (treps.get(b) ?? null);
    const tbl = [new Map(), new Map(), new Map(), drop, new Map(), null];
    const ri = xaAirSroaCloRwInsts(insts, 0n, al_len(insts), b, reps, null);
    const t0 = xaAirBlkTerm(blk);
    const term = (
      (tr === null)
        ? xaAirMkTerm(
          xaAirTermOp(t0),
          xaAirSroaSubstOps(xaAirTermArgs(t0), tbl, null),
          xaAirTermSrc(t0),
          xaAirTermAttrs(t0)
        )
        : tail(tr)
    );
    return xaAirSroaCloRw(blocks, al_wrap((b + 1n)), nb, reps, treps, drop, cons(
      xaAirMkBlk(
        xaAirBlkId(blk),
        bname,
        xaAirSroaRwParams(xaAirBlkParams(blk), 0n, (drop.get(bname) ?? null), null, tbl, null),
        xaAirListToVec(reverse((((!(tr === null)) && (!(head(tr) === null))) ? cons(head(tr), ri) : ri))),
        term,
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/**
 * Devirtualized blocks of closure root `rn` under analysis `an`: every site calls `tgt` with `caps` directly (tail sites
 * as a direct tailcall when `spec`), alias parameters dropped, plus the extra dropped parameters `drop0`.
 */
export function xaAirSroaCloApply(blocks: unknown, an: unknown, rn: unknown, tgt: unknown, caps: unknown, spec: unknown, drop0: unknown): unknown {
  const sites = ((nth(4n, an)).get(rn) ?? null);
  const nb = al_len(blocks);
  const tr = xaAirSroaCloTreps(sites, blocks, tgt, caps, spec, xaAirSroaDefnames(blocks, 0n, nb, new Map()), new Map(), new Map());
  return xaAirSroaCloRw(blocks, 0n, nb, xaAirSroaCloReps(sites, blocks, tgt, caps, new Map()), head(tr), xaAirSroaCloDrop(mapKeys(nth(2n, an)), nth(1n, an), nth(2n, an), rn, drop0), null);
}

/** True when no block of `blocks` ends in a direct or unknown tail call. */
export function xaAirSroaNoTailP(blocks: unknown, b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return true;
  } else if (al_truthy((() => {
    const op = al_str(xaAirTermOp(xaAirBlkTerm(al_vec_ref(blocks, b))));
    return (al_equal(op, "tailcall") || (al_equal(op, "tailcall.u") || al_equal(op, "tailcall.clo")));
  })())) {
    return null;
  } else {
    return xaAirSroaNoTailP(blocks, al_wrap((b + 1n)), nb);
  }
}

/** True when a site list holds a tail site. */
export function xaAirSroaHasTailP(sites: unknown): unknown {
  if ((sites === null)) {
    return null;
  } else if (al_eq(tail(head(sites)), sym("tail"))) {
    return true;
  } else {
    return xaAirSroaHasTailP(tail(sites));
  }
}

/**
 * Specialization `name` of higher-order function `h` for a closure passed as its parameter `idx`: the parameter becomes
 * leading capture parameters and every call of it a direct call of `tgt`. Nil when `h` uses the closure otherwise.
 */
export function xaAirSroaHofSpec(h: unknown, idx: unknown, tgt: unknown, nparams: unknown, ncaps: unknown, name: unknown, fm: unknown): unknown {
  const blocks = xaAirFnBlocks(h);
  const nb = al_len(blocks);
  const e = al_vec_ref(blocks, 0n);
  const p = nth(idx, xaAirBlkParams(e));
  const v = ((p === null) ? null : xaAirVParamName(p));
  const roots = ((v === null) ? new Map() : mapPut(new Map(), v, [tgt, nparams, null]));
  const an = (((v === null) || (!al_truthy(xaAirSroaLamOkP(h)))) ? null : xaAirSroaCloAnalyze(h, roots, fm));
  const sites = ((an === null) ? null : ((nth(4n, an)).get(v) ?? null));
  if (((an === null) ||
    (nth(3n, an)).has(v) ||
    (sites === null) ||
    (!(xaAirSroaCloHofSite(sites) === null)))) {
    return null;
  } else {
    const pre = xaAirSroaCapParams(ncaps, 0n, xaAirSroaDefnames(blocks, 0n, nb, new Map()), new Map(), null);
    const bs = xaAirSroaCloApply(blocks, an, v, tgt, xaAirSroaParamVars(pre, null), true, mapPut(new Map(), xaAirBlkName(e), [idx]));
    const bs2 = xaAirSroaEnvRebuild(bs, 0n, nb, new Map(), pre, null);
    return xaAirOptRebuildFn(
      xaAirMkFn(
        name,
        xaAppendFast(pre, xaAirSroaDropNth(xaAirFnParams(h), idx, null)),
        xaAirFnRets(h),
        xaAirFnEffects(h),
        xaAirFnCaps(h),
        bs2,
        new Map(),
        null,
        new Map(),
        xaAirFnAttrs(h)
      ),
      bs2
    );
  }
}

/** True when an operand list names one of the functions of `pend` by symbol. */
export function xaAirSroaNamesPendP(ops: unknown, pend: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("imm-sym")) && pend.has(al_str(nth(1n, head(ops)))))) {
    return true;
  } else {
    return xaAirSroaNamesPendP(tail(ops), pend);
  }
}

/** True when some instruction of `insts` names a function of `pend`. */
export function xaAirSroaInstsPendP(insts: unknown, i: bigint, n: bigint, pend: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirSroaNamesPendP(xaAirInstArgs(al_vec_ref(insts, i)), pend))) {
    return true;
  } else {
    return xaAirSroaInstsPendP(insts, al_wrap((i + 1n)), n, pend);
  }
}

/** True when some block still refers to a function of `pend` (an unpacked lambda the inliner did not splice). */
export function xaAirSroaRefsPendP(blocks: unknown, b: bigint, nb: bigint, pend: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    return al_or(
      xaAirSroaInstsPendP(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), pend),
      () => al_or(
        xaAirSroaNamesPendP(xaAirTermArgs(xaAirBlkTerm(blk)), pend),
        () => xaAirSroaRefsPendP(blocks, al_wrap((b + 1n)), nb, pend)
      )
    );
  }
}

/** Instructions of one block without the unused `h.clo.new` of the devirtualized closures `names`. */
export function xaAirSroaDeadCloInsts(insts: unknown, i: bigint, n: bigint, names: unknown, uses: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    const d0 = xaAirSroaDst1(ins);
    const dead = (
      al_bool((!(d0 === null))) &&
      (
        al_bool(names.has(d0)) &&
        (al_equal(al_str(xaAirInstOp(ins)), "h.clo.new") && al_bool((!uses.has(d0))))
      )
    );
    return xaAirSroaDeadCloInsts(insts, al_wrap((i + 1n)), n, names, uses, (al_truthy(dead) ? acc : cons(ins, acc)));
  }
}

/** Blocks without the unused allocations of the devirtualized closures. */
export function xaAirSroaDeadCloBlks(blocks: unknown, b: bigint, nb: bigint, names: unknown, uses: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    return xaAirSroaDeadCloBlks(blocks, al_wrap((b + 1n)), nb, names, uses, cons(
      xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaAirSroaDeadCloInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), names, uses, null),
        xaAirBlkTerm(blk),
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/**
 * Devirtualizes the higher-order site `site` of closure `rn` (unpacked lambda `ename`): the callee is specialized for
 * the closure and inlined. Returns the new function, or nil when specialization or inlining fails.
 */
export function xaAirSroaCloHof(fn: unknown, an: unknown, rn: unknown, site: unknown, ename: unknown, fm: unknown, dk: unknown, pend: unknown): unknown {
  const info = ((nth(0n, an)).get(rn) ?? null);
  const hname = nth(1n, tail(site));
  const pos = nth(2n, tail(site));
  const sname = xaAirSroaCloName(hname, fm, pend, 0n);
  const hc = xaAirSroaHofSpec((fm.get(hname) ?? null), al_wrap((pos - 1n)), ename, nth(1n, info), xaListLen(nth(2n, info)), sname, fm);
  if (((hc === null) || (!(al_truthy(xaAirOptHInlineCalleeOkP(hc, xaAirSroaCloKinds(dk))))))) {
    return null;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const ins = xaAirSroaInstAt(blocks, head(site));
    const call = xaAirSroaCloCall(ins, sname, nth(2n, info), xaAirSroaDropNth(tail(xaAirInstArgs(ins)), al_wrap((pos - 1n)), null));
    const bs = xaAirSroaCloRw(blocks, 0n, al_len(blocks), mapPut(new Map(), head(site), call), new Map(), new Map(), null);
    const fn2 = xaAirOptHInlineFn(xaAirOptRebuildFn(fn, bs), mapPut(new Map(), sname, hc), new Map());
    const b2 = xaAirFnBlocks(fn2);
    if (al_truthy(xaAirSroaRefsPendP(b2, 0n, al_len(b2), mapPut(new Map(), sname, true)))) {
      return null;
    } else {
      return fn2;
    }
  }
}

/**
 * One devirtualization step for closure `rn`: its unpacked lambda `ef` replaces either one higher-order site
 * (specialized and inlined) or every direct site. Returns the new function, or nil when the step is not possible.
 */
export function xaAirSroaCloStep(fn: unknown, an: unknown, rn: unknown, ef: unknown, fm: unknown, dk: unknown, pend: unknown): unknown {
  const sites = ((nth(4n, an)).get(rn) ?? null);
  const hs = xaAirSroaCloHofSite(sites);
  const ename = xaAirFnName(ef);
  const eb = xaAirFnBlocks(ef);
  if ((!(al_truthy(xaAirOptHInlineCalleeOkP(ef, xaAirSroaCloKinds(dk)))))) {
    return null;
  } else if ((al_truthy(xaAirSroaHasTailP(sites)) && (!(al_truthy(xaAirSroaNoTailP(eb, 0n, al_len(eb))))))) {
    return null;
  } else if ((!(hs === null))) {
    return xaAirSroaCloHof(fn, an, rn, hs, ename, fm, dk, pend);
  } else {
    return xaAirOptRebuildFn(
      fn,
      xaAirSroaCloApply(xaAirFnBlocks(fn), an, rn, ename, nth(2n, ((nth(0n, an)).get(rn) ?? null)), null, new Map())
    );
  }
}

/**
 * Devirtualizes the local closures of `fn` one step at a time (bounded by `fuel`; closures in `skip` failed). Returns
 * `(fn pend names)`: the unpacked lambdas still to inline and the devirtualized closure names.
 */
export function xaAirSroaCloIter(fn: unknown, fm: unknown, dk: unknown, pend: unknown, names: unknown, skip: unknown, fuel: bigint): unknown {
  const blocks = xaAirFnBlocks(fn);
  const roots = xaAirSroaDelAll(mapKeys(skip), xaAirSroaCloRoots(blocks, 0n, al_len(blocks), fm, new Map()));
  const an = ((al_len(roots) === 0n) ? null : xaAirSroaCloAnalyze(fn, roots, fm));
  const rn = ((an === null) ? null : xaAirSroaCloPick(mapKeys(roots), an));
  if (((rn === null) || (fuel <= 0n))) {
    return [fn, pend, names];
  } else {
    const info = (roots.get(rn) ?? null);
    const ename = xaAirSroaCloName(nth(0n, info), fm, pend, 0n);
    const ef = xaAirSroaEnvFn((fm.get(nth(0n, info)) ?? null), xaListLen(nth(2n, info)), ename);
    const fn2 = ((ef === null) ? null : xaAirSroaCloStep(fn, an, rn, ef, fm, dk, pend));
    if ((fn2 === null)) {
      return xaAirSroaCloIter(fn, fm, dk, pend, names, mapPut(skip, rn, true), al_wrap((fuel - 1n)));
    } else {
      return xaAirSroaCloIter(fn2, fm, dk, mapPut(pend, ename, ef), mapPut(names, rn, true), skip, al_wrap((fuel - 1n)));
    }
  }
}

/**
 * Devirtualizes the escape-free local closures of one `-O2` (`loop-opt`) function: every unpacked lambda is inlined and
 * the dead closure allocations dropped, or `fn` is returned unchanged when any unpacked call would remain.
 */
export function xaAirSroaCloFn(fn: unknown, fm: unknown, dk: unknown): unknown {
  if ((!(al_truthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt"))))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const roots = xaAirSroaCloRoots(blocks, 0n, al_len(blocks), fm, new Map());
    if ((al_len(roots) === 0n)) {
      return fn;
    } else {
      const r = xaAirSroaCloIter(fn, fm, dk, new Map(), new Map(), new Map(), 8n);
      if ((al_len(nth(1n, r)) === 0n)) {
        return fn;
      } else {
        const fn2 = xaAirOptHInlineFn(nth(0n, r), nth(1n, r), new Map());
        const b2 = xaAirFnBlocks(fn2);
        const nb = al_len(b2);
        if (al_truthy(xaAirSroaRefsPendP(b2, 0n, nb, nth(1n, r)))) {
          return fn;
        } else {
          return xaAirOptRebuildFn(
            fn2,
            xaAirSroaDeadCloBlks(b2, 0n, nb, nth(2n, r), xaAirOptCountUsesBlks(b2, 0n, nb, new Map()), null)
          );
        }
      }
    }
  }
}

/** Applies `xa-air-sroa-clo-fn` across `fs`, preserving the list identity `orig` when nothing changes. */
export function xaAirSroaCloFnsLoop(fs: unknown, orig: unknown, fm: unknown, dk: unknown, acc: unknown, chg: unknown): unknown {
  if ((fs === null)) {
    if (al_truthy(chg)) {
      return reverse(acc);
    } else {
      return orig;
    }
  } else {
    const nf = xaAirSroaCloFn(head(fs), fm, dk);
    return xaAirSroaCloFnsLoop(tail(fs), orig, fm, dk, cons(nf, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nf, head(fs)))))));
  }
}

/**
 * Module entry of closure devirtualization, run before the AIR-H inliner: escape-free local closures of `-O2` functions
 * become direct inlined calls of their lambdas (captures passed as values), and their allocations disappear.
 */
export function xaAirSroaCloFns(fns: unknown, dk: unknown): unknown {
  return xaAirOptParSroaCloFns(fns, dk);
}

/**
 * Repeats SROA rounds (bounded by `fuel`) so a record that only escaped into another record's fields (`Point` inside
 * `Rect`) is replaced once its container is gone. Guard tails become extensible once this invocation versions a
 * function that had none, so no other pass can have retargeted their failure edges.
 */
export function xaAirSroaFnLoop(fn: unknown, fuel: bigint, tailsOk: unknown): unknown {
  if ((fuel <= 0n)) {
    return fn;
  } else {
    const r = xaAirSroaRound(fn, tailsOk);
    if (al_eq(r, fn)) {
      return fn;
    } else {
      return xaAirSroaFnLoop(r, al_wrap((fuel - 1n)), (al_truthy(tailsOk) ? tailsOk : ((!al_truthy(xaAirSroaHasVgP(fn))) ? xaAirSroaHasVgP(r) : null)));
    }
  }
}

/** True when some block of `fn` is a loop-version guard block (`sroa_vg*`). */
export function xaAirSroaHasVgP(fn: unknown): unknown {
  const bi = xaAirSroaBlkidx(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)), new Map());
  return xaAirSroaVgNameInP(mapKeys(bi));
}

/** True when some name of `ns` starts with `sroa_vg`. */
export function xaAirSroaVgNameInP(ns: unknown): unknown {
  if ((ns === null)) {
    return null;
  } else if (((al_len(head(ns)) > 7n) && al_equal(al_sub(head(ns), 0n, 7n), "sroa_vg"))) {
    return true;
  } else {
    return xaAirSroaVgNameInP(tail(ns));
  }
}

/**
 * Public per-function entry without module data kinds: scalar-replaces non-escaping fresh records of `-O2`
 * (`loop-opt`) functions and forwards their `f64` boxes (`xa-air-opt-sroa-fn-dk`), returning other functions unchanged.
 */
export function xaAirOptSroaFn(fn: unknown): unknown {
  return xaAirOptSroaFnDk(fn, null);
}

/**
 * Data-kind table for a multi-block inline candidate. An `-O2` (`loop-opt`) user callee is marked `rt-ok`, admitting
 * the boxing and checked-read slow paths of its inlined struct reads (`xa-air-opt-sroa-inl-rt-p`). It is also marked
 * `trap-ok`, so the AIR-H inliner clones its `trap` exits as the x86-64 M4b inliner does, when those exits are all
 * `cold` (typed-parameter unboxing), the callee returns a record it allocates (a constructor or wrapper whose record
 * SROA can then replace in the caller), or it is tiny (at most 40 instructions: a guarded struct consumer such as a
 * point sum). Larger callees with error exits stay out of line, so hot callers keep their inline budget. Generated
 * struct accessors and updaters (`__xa_sv` first parameter) keep their out-of-line cold error path, and runtime
 * routines (no `loop-opt`) keep the stricter rule.
 */
export function xaAirOptSroaInlKinds(fn: unknown, dataKinds: unknown): unknown {
  const p0 = head(xaAirFnParams(fn));
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if (((!(al_truthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt")))) ||
    (pairp(p0) && al_equal(al_str(xaAirVParamName(p0)), "__xa_sv")))) {
    return dataKinds;
  } else if ((al_truthy(xaAirSroaTrapsColdP(blocks, 0n, nb)) ||
    al_truthy(xaAirSroaReturnsFreshP(blocks, 0n, nb)) ||
    (xaAirSroaNInsts(blocks, 0n, nb, 0n) <= 40n))) {
    return mapPut(mapPut(dataKinds, sym("rt-ok"), true), sym("trap-ok"), true);
  } else {
    return mapPut(dataKinds, sym("rt-ok"), true);
  }
}

/** Total instruction count of a block vector. */
export function xaAirSroaNInsts(blocks: unknown, b: unknown, nb: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    return xaAirSroaNInsts(blocks, al_wrap((b + 1n)), nb, al_wrap((acc + al_len(xaAirBlkInsts(al_vec_ref(blocks, b))))));
  }
}

/** True when every block ending in `trap` is marked `cold`. */
export function xaAirSroaTrapsColdP(blocks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    if (((!(term === null)) &&
      al_equal(al_str(xaAirTermOp(term)), "trap") &&
      (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")))))) {
      return null;
    } else {
      return xaAirSroaTrapsColdP(blocks, al_wrap((b + 1n)), nb);
    }
  }
}

/** True when some block returns a record it allocates itself (`l.tag`, `h.vec.new` or `h.cons` result). */
export function xaAirSroaReturnsFreshP(blocks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const v = (
      ((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "ret"))
        ? xaAirSroaVname(head(xaAirTermArgs(term)))
        : null
    );
    const insts = xaAirBlkInsts(blk);
    if (((!(v === null)) && al_truthy(xaAirSroaDefinedFreshP(insts, 0n, al_len(insts), v)))) {
      return true;
    } else {
      return xaAirSroaReturnsFreshP(blocks, al_wrap((b + 1n)), nb);
    }
  }
}

/** True when `insts` define `v` by a fresh-record instruction. */
export function xaAirSroaDefinedFreshP(insts: unknown, i: unknown, n: unknown, v: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_equal(xaAirSroaDst1(al_vec_ref(insts, i)), v)) {
    const op = al_str(xaAirInstOp(al_vec_ref(insts, i)));
    return (al_equal(op, "l.tag") || (al_equal(op, "h.vec.new") || al_equal(op, "h.cons")));
  } else {
    return xaAirSroaDefinedFreshP(insts, al_wrap((i + 1n)), n, v);
  }
}

/**
 * Runtime routines an AIR-H inline candidate may call: the leaf FFI whitelist, plus, for an `-O2` callee (`rt-ok`),
 * the scalar boxing/unboxing and checked-read slow paths of typed struct constructors and accessors.
 */
export function xaAirOptSroaInlRtP(rtName: unknown, dataKinds: unknown): unknown {
  return al_or(
    xaAirOptHInlineLeafRtP(rtName),
    () => (
      (!((dataKinds.get(sym("rt-ok")) ?? null) === null))
        ? al_or(
          xaWordRtBitopP(rtName),
          () => al_or(
            xaWordRtFixP(rtName),
            () => al_or(
              xaWordU64RtP(rtName),
              () => (
                al_equal(rtName, "rt_val_to_raw_i64") ||
                (
                  al_equal(rtName, "rt_i64_to_val") ||
                  (
                    al_equal(rtName, "rt_b_vec_ref") ||
                    (
                      al_equal(rtName, "rt_b_f64") ||
                      (
                        al_equal(rtName, "rt_b_f64_i64") ||
                        (
                          al_equal(rtName, "rt_f64_from_i64_u") ||
                          (
                            al_equal(rtName, "rt_b_f64_add") ||
                            (
                              al_equal(rtName, "rt_b_f64_sub") ||
                              (
                                al_equal(rtName, "rt_b_f64_mul") ||
                                (
                                  al_equal(rtName, "rt_b_f64_div") ||
                                  (
                                    al_equal(rtName, "rt_b_f64_lt") ||
                                    (
                                      al_equal(rtName, "rt_b_f64_gt") ||
                                      (
                                        al_equal(rtName, "rt_b_f64_eq") ||
                                        (
                                          al_equal(rtName, "rt_b_f64_sqrt") ||
                                          (
                                            al_equal(rtName, "rt_b_f64_floor") ||
                                            (
                                              al_equal(rtName, "rt_b_f64_ceil") ||
                                              (
                                                al_equal(rtName, "rt_b_f64_trunc") ||
                                                (
                                                  al_equal(rtName, "rt_b_f64_to_int") ||
                                                  (
                                                    al_equal(rtName, "rt_b_f64_to_bits") ||
                                                    (
                                                      al_equal(rtName, "rt_b_bits_to_f64") ||
                                                      (
                                                        al_equal(rtName, "rt_b_f64_vec_ref") ||
                                                        (
                                                          al_equal(rtName, "rt_b_f32_vec_ref") ||
                                                          (
                                                            al_equal(rtName, "rt_b_i64_vec_ref") ||
                                                            (
                                                              al_equal(rtName, "rt_b_i32_vec_ref") ||
                                                              (
                                                                al_equal(rtName, "rt_b_u8_vec_ref") ||
                                                                (
                                                                  al_equal(rtName, "rt_fbip_i64_vec_set") ||
                                                                  (
                                                                    al_equal(rtName, "rt_fbip_f64_vec_set") ||
                                                                    (
                                                                      al_equal(rtName, "rt_fbip_i32_vec_set") ||
                                                                      (al_equal(rtName, "rt_fbip_f32_vec_set") || al_equal(rtName, "rt_fbip_u8_vec_set"))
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
        : null
    )
  );
}

/**
 * Per-function `-O2` entry with the module data kinds `dk` (or nil): SROA rounds, then f64 box forwarding, on
 * `loop-opt` functions; other functions (the runtime, `-O1` code) are returned unchanged.
 */
export function xaAirOptSroaFnDk(fn: unknown, dk: unknown): unknown {
  if (al_truthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt"))) {
    return xaAirSroaBxFn(xaAirSroaFnLoop(fn, 6n, null), dk);
  } else {
    return fn;
  }
}

/**
 * Optimizes an isolated function (after `-O2` SROA and f64 box forwarding with the module data kinds `dk`, the
 * H-to-L data-kind table its caller lowers with). A `loop-opt` function whose cleaned-up CFG then threads a constant
 * tag dispatch (`xa-air-sroa-tt-clean`) runs SROA, box forwarding and the AIR-H pipeline once more on the result.
 */
export function xaAirOptHFnDk(fn: unknown, dk: unknown): unknown {
  return xaAirOptHFnDkLit(fn, dk, null);
}

/**
 * `xa-air-opt-h-fn-dk` with the module's literal vectors `literals` for AIR-H constant folding (the module optimizer
 * `xa-air-opt-h-mod-opts`, so `--emit-air-l` shows the code native lowering emits). A function the W13-C certifier
 * already finalized (`h-final`) is returned unchanged, so the certified AIR-H text is exactly what H2L lowers.
 */
export function xaAirOptHFnDkLit(fn: unknown, dk: unknown, literals: unknown): unknown {
  if (al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "h-final"))) {
    return fn;
  } else {
    const h1 = xaAirOptHFnWithLiterals(xaAirOptSroaFnDk(fn, dk), literals);
    if ((!(al_truthy(xaAirOptLicmTagP(xaAirFnAttrs(h1), "loop-opt"))))) {
      return h1;
    } else {
      const t1 = xaAirSroaTtClean(h1);
      if (al_eq(t1, h1)) {
        return h1;
      } else {
        return xaAirOptHFnWithLiterals(xaAirOptSroaFnDk(t1, dk), literals);
      }
    }
  }
}

/**
 * Self-test fixture functions, part 1: a raw struct read through a join, its cold slow path and its header check (all
 * replaced), the same struct returned (kept), the same struct in a function without `loop-opt` (untouched), and a
 * `vec` kind test on a raw struct (true, as H-to-L lowers it).
 */
export function xaAirSroaStSrcA(): unknown {
  const alloc = ("      (= (s val) (h.const (sym __struct_pt)))\n      (= (p ptr) (l.alloc (i 32) (i 8344)))\n" + "      (l.store (type val) p (i 8) s)\n      (l.store (type i64) p (i 16) a)\n" + "      (l.store (type i64) p (i 24) b)\n      (= (r val) (l.tag p (i 5)))\n");
  const reads = ("    (block j ((q val))\n      (= (k b1) (h.is (kind raw-i64-struct) q))\n      (br k ok slow))\n" + "    (block ok ()\n      (= (q2 val) (h.refine q (fact (kind raw-i64-struct))))\n" + "      (= (h i64) (l.load (type i64) q2 (i -5)))\n      (= (sz i64) (l.shr h (i 8)))\n" + "      (= (big b1) (l.uge sz (i 32)))\n      (br big rd slow))\n" + "    (block rd ()\n      (= (x i64) (l.load (type i64) q2 (i 11)))\n" + "      (= (y i64) (l.load (type i64) q2 (i 19)))\n      (= (z i64) (l.add x y))\n" + "      (= (zv val) (l.fix.word z))\n      (ret zv))\n" + "    (block slow ()\n      (= (one val) (h.const (i 1)))\n" + "      (= (e val) (call.rt (sym rt_b_vec_ref) q one))\n      (ret e)))\n");
  return ("  (func sroa_raw ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n" + "    (block entry ((a i64) (b i64))\n" + alloc + "      (jump j r))\n" + reads + "  (func sroa_noattr ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((a i64) (b i64))\n" + alloc + "      (jump j r))\n" + reads + "  (func sroa_ret ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n" + "    (block entry ((a i64) (b i64))\n" + alloc + "      (ret r)))\n" + "  (func sroa_vecp ((a i64) (b i64) (y val) (n val)) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div) loop-opt)\n" + "    (block entry ((a i64) (b i64) (y val) (n val))\n" + alloc + "      (= (kv b1) (h.is (kind vec) r))\n      (br kv yes no))\n" + "    (block yes ()\n      (ret y))\n    (block no ()\n      (ret n)))\n");
}

/**
 * Self-test fixture functions, part 2: a pair forwarded through a block parameter (replaced), two pairs merged at a join
 * (replaced: an acyclic phi group) and returned from it (kept), a pair compared by identity (kept), and a tuple read by
 * constant index and length (replaced).
 */
export function xaAirSroaStSrcB(): unknown {
  return ("  (func sroa_pair ((a val) (b val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" + "    (block entry ((a val) (b val))\n      (= (c val) (h.cons a b))\n      (jump j c))\n" + "    (block j ((d val))\n      (= (x val) (h.cdr d))\n      (ret x)))\n" + "  (func sroa_merge ((a val) (b val) (f b1)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" + "    (block entry ((a val) (b val) (f b1))\n      (br f l r))\n" + "    (block l ()\n      (= (c1 val) (h.cons a b))\n      (jump j c1))\n" + "    (block r ()\n      (= (c2 val) (h.cons b a))\n      (jump j c2))\n" + "    (block j ((d val))\n      (= (x val) (h.car d))\n      (ret x)))\n" + "  (func sroa_merge_esc ((a val) (b val) (f b1)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" + "    (block entry ((a val) (b val) (f b1))\n      (br f l r))\n" + "    (block l ()\n      (= (c1 val) (h.cons a b))\n      (jump j c1))\n" + "    (block r ()\n      (= (c2 val) (h.cons b a))\n      (jump j c2))\n" + "    (block j ((d val))\n      (ret d)))\n" + "  (func sroa_eq ((a val) (b val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" + "    (block entry ((a val) (b val))\n      (= (c val) (h.cons a b))\n      (= (e b1) (h.eq c c))\n" + "      (br e y n))\n    (block y ()\n      (= (x val) (h.car c))\n      (ret x))\n" + "    (block n ()\n      (ret b)))\n" + "  (func sroa_vec ((a val) (b val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" + "    (block entry ((a val) (b val))\n      (= (s val) (h.const (sym __struct_gp)))\n" + "      (= (v val) (h.vec.new s a b))\n      (= (n val) (h.vec.len v))\n      (= (k val) (h.const (i 3)))\n" + "      (= (ok b1) (h.fx.eq n k))\n      (br ok rd bad))\n" + "    (block rd ()\n      (= (i2 val) (h.const (i 2)))\n      (= (x val) (h.vec.ref v i2))\n      (ret x))\n" + "    (block bad ()\n      (ret v)))\n");
}

/**
 * Self-test fixture functions, part 3: a pair passed as an `h.case` target argument (kept: the nested block reference
 * is an escape) and a raw struct holding a non-fixnum 64-bit literal compared by `l.eq` (replaced, never folded).
 */
export function xaAirSroaStSrcC(): unknown {
  return ("  (func sroa_case ((a val) (b val) (x val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" + "    (block entry ((a val) (b val) (x val))\n      (= (c val) (h.cons a b))\n" + "      (h.case x (((i 1) (t1 c))) (default (t1 c)))\n      (jump (t1 c)))\n" + "    (block t1 ((p val))\n      (= (y val) (h.car p))\n      (ret y)))\n" + "  (func sroa_big ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n" + "    (block entry ((a i64) (b i64))\n      (= (s val) (h.const (sym __struct_pt)))\n" + "      (= (p ptr) (l.alloc (i 32) (i 8344)))\n      (l.store (type val) p (i 8) s)\n" + "      (l.store (type i64) p (i 16) (i 4611686018427387904))\n      (l.store (type i64) p (i 24) b)\n" + "      (= (r val) (l.tag p (i 5)))\n      (= (x i64) (l.load (type i64) r (i 11)))\n" + "      (= (e b1) (l.eq x (i 4611686018427387904)))\n      (br e y n))\n" + "    (block y ()\n      (= (av val) (l.fix.word a))\n      (ret av))\n" + "    (block n ()\n      (= (bv val) (l.fix.word b))\n      (ret bv))))\n");
}

/** Self-test fixture text allocating a raw `pt` struct `r<sfx>` from `x<sfx>` and `y<sfx>`. */
export function xaAirSroaStPt(sfx: unknown): unknown {
  return ("      (= (s" + sfx + " val) (h.const (sym __struct_pt)))\n      (= (p" + sfx + " ptr) (l.alloc (i 32) (i 8344)))\n" + "      (l.store (type val) p" + sfx + " (i 8) s" + sfx + ")\n      (l.store (type i64) p" + sfx + " (i 16) x" + sfx + ")\n" + "      (l.store (type i64) p" + sfx + " (i 24) y" + sfx + ")\n      (= (r" + sfx + " val) (l.tag p" + sfx + " (i 5)))\n");
}

/**
 * Self-test fixture functions, part 4: loop-carried phi groups. A raw `pt` struct and a pair accumulator (replaced), the
 * pair returned at loop exit (kept), two struct shapes merged around the loop (kept) and an unknown entry struct
 * (loop-versioned: only the original copy behind the failed guard allocates).
 */
export function xaAirSroaStSrcD(): unknown {
  const pt = xaAirSroaStPt("1");
  const pt0 = xaAirSroaStPt("0");
  const hd = ("    (block hd ((q val) (k i64))\n      (= (kq b1) (h.is (kind raw-i64-struct) q))\n      (br kq ok slow))\n" + "    (block ok ()\n      (= (q2 val) (h.refine q (fact (kind raw-i64-struct))))\n" + "      (= (x i64) (l.load (type i64) q2 (i 11)))\n      (= (y i64) (l.load (type i64) q2 (i 19)))\n" + "      (= (c b1) (l.lt k n))\n      (br c bd ex))\n" + "    (block slow ()\n      (= (one val) (h.const (i 1)))\n" + "      (= (e val) (call.rt (sym rt_b_vec_ref) q one))\n      (ret e))\n" + "    (block ex ()\n      (= (z i64) (l.add x y))\n      (= (zv val) (l.fix.word z))\n      (ret zv))\n" + "    (block bd ()\n      (= (x1 i64) (l.add x (i 1)))\n      (= (y1 i64) (l.add y k))\n");
  const attrs = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  const consHd = ("    (block hd ((p val) (k i64))\n      (= (x val) (h.car p))\n      (= (y val) (h.cdr p))\n" + "      (= (z b1) (l.eq k (i 0)))\n      (br z ex bd))\n" + "    (block bd ()\n      (= (c1 val) (h.cons y x))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump hd c1 k1))\n");
  return ("  (func phi_pt ((a i64) (n i64)) -> (val)\n" + attrs + "    (block entry ((a i64) (n i64))\n" + "      (= (x0 i64) (l.add a (i 0)))\n      (= (y0 i64) (l.add a (i 1)))\n" + pt0 + "      (jump hd r0 (i 0)))\n" + hd + pt + "      (= (k1 i64) (l.add k (i 1)))\n      (jump hd r1 k1)))\n" + "  (func phi_mixed ((a i64) (n i64)) -> (val)\n" + attrs + "    (block entry ((a i64) (n i64))\n" + "      (= (x0 i64) (l.add a (i 0)))\n      (= (y0 i64) (l.add a (i 1)))\n" + pt0 + "      (jump hd r0 (i 0)))\n" + hd + "      (= (p2 ptr) (l.alloc (i 24) (i 6296)))\n      (l.store (type val) p2 (i 8) s0)\n" + "      (l.store (type i64) p2 (i 16) y1)\n      (= (r2 val) (l.tag p2 (i 5)))\n" + "      (= (k1 i64) (l.add k (i 1)))\n      (jump hd r2 k1)))\n" + "  (func phi_ver ((q0 val) (n i64)) -> (val)\n" + attrs + "    (block entry ((q0 val) (n i64))\n      (jump hd q0 (i 0)))\n" + hd + pt + "      (= (k1 i64) (l.add k (i 1)))\n      (jump hd r1 k1)))\n" + "  (func phi_cons ((a val) (b val) (n i64)) -> (val)\n" + attrs + "    (block entry ((a val) (b val) (n i64))\n" + "      (= (c val) (h.cons a b))\n      (jump hd c n))\n" + consHd + "    (block ex ()\n      (ret x)))\n" + "  (func phi_esc ((a val) (b val) (n i64)) -> (val)\n" + attrs + "    (block entry ((a val) (b val) (n i64))\n" + "      (= (c val) (h.cons a b))\n      (jump hd c n))\n" + consHd + "    (block ex ()\n      (ret p)))\n");
}

/**
 * Self-test fixture functions, part 5: local closures. Called through `rt_b_funcall`, through `call.clo` in a loop, by a
 * tail call and through a known higher-order function (all devirtualized and inlined), returned or stored (kept), and
 * in a function without `loop-opt` (untouched).
 */
export function xaAirSroaStSrcE(): unknown {
  const attrs = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  return ("  (func clo_lam ((x val)) -> (val)\n    (attrs (effects read trap))\n    (block entry ((x val))\n" + "      (= (s val) (l.clo.self))\n      (= (cp val) (l.load (type val) s (i 36)))\n" + "      (= (y val) (h.fx.add x cp))\n      (ret y)))\n" + "  (func clo_ap ((f val) (x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((f val) (x val))\n      (= (r val) (call.rt (sym rt_b_funcall) f x))\n      (ret r)))\n" + "  (func clo_fc ((a val) (k val)) -> (val)\n" + attrs + "    (block entry ((a val) (k val))\n" + "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.rt (sym rt_b_funcall) c a))\n      (ret r)))\n" + "  (func clo_noattr ((a val) (k val)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((a val) (k val))\n" + "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.rt (sym rt_b_funcall) c a))\n      (ret r)))\n" + "  (func clo_loop ((a val) (k val) (n i64)) -> (val)\n" + attrs + "    (block entry ((a val) (k val) (n i64))\n" + "      (jump hd a (i 0)))\n    (block hd ((acc val) (i i64))\n      (= (z b1) (l.lt i n))\n      (br z bd ex))\n" + "    (block bd ()\n      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.clo c acc) (attr pure t))\n" + "      (= (i1 i64) (l.add i (i 1)))\n      (jump hd r i1))\n    (block ex ()\n      (ret acc)))\n" + "  (func clo_tail ((a val) (k val)) -> (val)\n" + attrs + "    (block entry ((a val) (k val))\n" + "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (tailcall.clo c a (attr pure t))))\n" + "  (func clo_hof ((a val) (k val)) -> (val)\n" + attrs + "    (block entry ((a val) (k val))\n" + "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call (sym clo_ap) c a))\n      (ret r)))\n" + "  (func clo_esc ((a val) (k val)) -> (val)\n" + attrs + "    (block entry ((a val) (k val))\n" + "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.rt (sym rt_b_funcall) c a))\n      (ret c)))\n" + "  (func clo_st ((a val) (k val)) -> (val)\n" + attrs + "    (block entry ((a val) (k val))\n" + "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.clo c a) (attr pure t))\n      (= (p val) (h.cons r c))\n" + "      (ret p)))\n");
}

/** Number of instructions with opcode `op` over all blocks of a function. */
export function xaAirSroaStCount(blocks: unknown, b: unknown, nb: unknown, op: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirSroaStCount(blocks, al_wrap((b + 1n)), nb, op, xaAirSroaStCountInsts(insts, 0n, al_len(insts), op, acc));
  }
}

/** Instruction walk of `xa-air-sroa-st-count`. */
export function xaAirSroaStCountInsts(insts: unknown, i: unknown, n: unknown, op: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirSroaStCountInsts(insts, al_wrap((i + 1n)), n, op, (al_equal(al_str(xaAirInstOp(al_vec_ref(insts, i))), op) ? al_wrap((acc + 1n)) : acc));
  }
}

/** Count of opcode `op` in function `fname` of module `m` (-1 when the function is missing). */
export function xaAirSroaStN(m: unknown, fname: unknown, op: unknown): unknown {
  const fn = xaAirOptLicmStFindFn(m, fname);
  if ((fn === null)) {
    return -1n;
  } else {
    const bs = xaAirFnBlocks(fn);
    return xaAirSroaStCount(bs, 0n, al_len(bs), op, 0n);
  }
}

/** True when function `fname` of module `m` has a block named `bname`. */
export function xaAirSroaStBlkP(m: unknown, fname: unknown, bname: unknown): unknown {
  const fn = xaAirOptLicmStFindFn(m, fname);
  return (
    al_bool((!(fn === null))) &&
    al_bool((xaAirSroaBlkidx(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)), new Map())).has(bname))
  );
}

/** Applies `xa-air-opt-sroa-fn` to every function of a module. */
export function xaAirSroaStMap(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirSroaStMap(tail(fns), cons(xaAirOptSroaFn(head(fns)), acc));
  }
}

/**
 * Runs the SROA self-test: replaced fixtures lose their allocations and dead slow paths, escaping ones keep them, a
 * function without `loop-opt` is untouched, and the rewritten module passes the AIR verifier; the box-forwarding checks
 * (`xa-air-sroa-bx-selftest`) run first. Returns nil on success or the failing check names.
 */
export function xaAirSroaSelftest(): unknown {
  const pr = xaAirParseStr(("(air-module st_sroa\n" + (xaAirSroaStSrcA() + (xaAirSroaStSrcB() + (xaAirSroaStSrcD() + (xaAirSroaStSrcE() + xaAirSroaStSrcC()))))));
  if (al_truthy(xaAirErrP(pr))) {
    return [("sroa-parse: " + al_str(tail(pr)))];
  } else {
    const m0 = tail(pr);
    const fns = xaAirSroaStMap(xaAirSroaCloFns(xaAirModFuncs(m0), new Map()), null);
    const m = xaAirMkMod(xaAirModName(m0), xaAirModData(m0), fns, xaAirModAttrs(m0));
    const v0 = xaAirVerifyMod(m0);
    const v1 = xaAirVerifyMod(m);
    return xaAirOptLicmStFails(
      [
        xaAirOptLicmStCheck(al_bool((!(head(v0) === null))), "sroa-fixture-verify"),
        xaAirOptLicmStCheck(al_bool((!(head(v1) === null))), "sroa-out-verify"),
        xaAirOptLicmStCheck(al_bool((xaAirSroaStN(m, "sroa_raw", "l.alloc") === 0n)), "sroa-raw-alloc-gone"),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "sroa_raw", "l.store") === 0n)),
          "sroa-raw-stores-gone"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "sroa_raw", "call.rt") === 0n)),
          "sroa-raw-slow-path-gone"
        ),
        xaAirOptLicmStCheck(al_bool((xaAirSroaStN(m, "sroa_raw", "l.load") === 0n)), "sroa-raw-loads-gone"),
        xaAirOptLicmStCheck(
          al_eq(xaAirOptLicmStFindFn(m, "sroa_noattr"), xaAirOptLicmStFindFn(m0, "sroa_noattr")),
          "sroa-no-attr-untouched"
        ),
        xaAirOptLicmStCheck(al_bool((xaAirSroaStN(m, "sroa_ret", "l.alloc") === 1n)), "sroa-returned-kept"),
        xaAirOptLicmStCheck(
          (
            (xaAirSroaStN(m, "sroa_vecp", "l.alloc") === 0n)
              ? (
                al_truthy(xaAirSroaStBlkP(m, "sroa_vecp", "yes"))
                  ? al_bool((!(al_truthy(xaAirSroaStBlkP(m, "sroa_vecp", "no")))))
                  : null
              )
              : null
          ),
          "sroa-raw-struct-is-vec"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "sroa_pair", "h.cons") === 0n)),
          "sroa-pair-param-replaced"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "sroa_merge", "h.cons") === 0n)),
          "sroa-merged-pairs-replaced"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "sroa_merge_esc", "h.cons") === 2n)),
          "sroa-merged-returned-kept"
        ),
        xaAirOptLicmStCheck(al_bool((xaAirSroaStN(m, "sroa_eq", "h.cons") === 1n)), "sroa-identity-kept"),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "sroa_vec", "h.vec.new") === 0n)),
          "sroa-tuple-replaced"
        ),
        xaAirOptLicmStCheck(al_bool((xaAirSroaStN(m, "sroa_case", "h.cons") === 1n)), "sroa-hcase-arg-kept"),
        xaAirOptLicmStCheck(
          (
            (xaAirSroaStN(m, "sroa_big", "l.alloc") === 0n)
              ? (
                (xaAirSroaStN(m, "sroa_big", "l.eq") === 1n)
                  ? (al_truthy(xaAirSroaStBlkP(m, "sroa_big", "y")) ? xaAirSroaStBlkP(m, "sroa_big", "n") : null)
                  : null
              )
              : null
          ),
          "sroa-big-imm-not-folded"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirSroaStN(m, "phi_pt", "l.alloc") === 0n)) &&
            al_bool((xaAirSroaStN(m, "phi_pt", "call.rt") === 0n))
          ),
          "sroa-phi-pt-loop-replaced"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "phi_cons", "h.cons") === 0n)),
          "sroa-phi-cons-loop-replaced"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "phi_esc", "h.cons") === 2n)),
          "sroa-phi-escaping-kept"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "phi_mixed", "l.alloc") === 2n)),
          "sroa-phi-mixed-shape-kept"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirSroaStN(m, "phi_ver", "l.alloc") === 1n)) &&
            al_bool((xaAirSroaStN(m, "phi_ver", "h.is") === 2n))
          ),
          "sroa-phi-entry-versioned"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirSroaStN(m, "clo_fc", "h.clo.new") === 0n)) &&
            (
              al_bool((xaAirSroaStN(m, "clo_fc", "call.rt") === 0n)) &&
              al_bool((xaAirSroaStN(m, "clo_fc", "h.fx.add") === 1n))
            )
          ),
          "sroa-clo-funcall-devirt"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirSroaStN(m, "clo_loop", "h.clo.new") === 0n)) &&
            al_bool((xaAirSroaStN(m, "clo_loop", "call.clo") === 0n))
          ),
          "sroa-clo-loop-devirt"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirSroaStN(m, "clo_tail", "h.clo.new") === 0n)) &&
            al_bool((xaAirSroaStN(m, "clo_tail", "h.fx.add") === 1n))
          ),
          "sroa-clo-tail-devirt"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirSroaStN(m, "clo_hof", "h.clo.new") === 0n)) &&
            al_bool((xaAirSroaStN(m, "clo_hof", "call") === 0n))
          ),
          "sroa-clo-hof-devirt"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "clo_noattr", "h.clo.new") === 1n)),
          "sroa-clo-no-attr-untouched"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "clo_esc", "h.clo.new") === 1n)),
          "sroa-clo-returned-kept"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "clo_st", "h.clo.new") === 1n)),
          "sroa-clo-stored-kept"
        )
      ],
      reverse(xaAirSroaBxSelftest())
    );
  }
}

/** Opcode string of an AIR-L instruction. */
// local
function xaAirBswOp(ins: unknown): unknown {
  const o = xaAirInstOp(ins);
  if (stringp(o)) {
    return o;
  } else {
    return al_str(o);
  }
}

/** Single destination SSA name of an instruction when its type is `want` (or any when `want` is nil), else nil. */
// local
function xaAirBswDst(ins: unknown, want: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  if ((pairp(ds) &&
    (tail(ds) === null) &&
    ((want === null) || al_equal(al_str(xaAirVDstType(head(ds))), want)))) {
    return xaAirVDstName(head(ds));
  } else {
    return null;
  }
}

/** SSA variable name of operand `o`, or nil. */
// local
function xaAirBswVar(o: unknown): unknown {
  if ((pairp(o) && al_eq(xaAirVOpTag(o), sym("var")))) {
    return xaAirVOpArg1(o);
  } else {
    return null;
  }
}

/** Integer immediate value of operand `o` (non-f64), or nil. */
// local
function xaAirBswImm(o: unknown): unknown {
  if ((pairp(o) &&
    al_eq(xaAirVOpTag(o), sym("imm-i")) &&
    numberp(xaAirVOpArg1(o)) &&
    (!f64p(xaAirVOpArg1(o))))) {
    return xaAirVOpArg1(o);
  } else {
    return null;
  }
}

/** Map `(var . imm)` for commutative `(l.and v k)` / `(l.and k v)` instruction `ins`, else nil. */
// local
function xaAirBswAndVk(ins: unknown): unknown {
  if ((!(al_equal(xaAirBswOp(ins), "l.and")))) {
    return null;
  } else {
    const as = xaAirInstArgs(ins);
    const v0 = ((xaListLen(as) === 2n) ? xaAirBswVar(nth(0n, as)) : null);
    const v1 = ((xaListLen(as) === 2n) ? xaAirBswVar(nth(1n, as)) : null);
    const k0 = ((xaListLen(as) === 2n) ? xaAirBswImm(nth(0n, as)) : null);
    const k1 = ((xaListLen(as) === 2n) ? xaAirBswImm(nth(1n, as)) : null);
    if (((!(v0 === null)) && (!(k1 === null)))) {
      return cons(v0, k1);
    } else if (((!(v1 === null)) && (!(k0 === null)))) {
      return cons(v1, k0);
    } else {
      return null;
    }
  }
}

/** `(var . k)` for `(l.shl|l.shr|l.sar v k)` matching predicate `sh-ok` (0=shl, 1=shr/sar), else nil. */
// local
function xaAirBswShVk(ins: unknown, dir: unknown): unknown {
  const op = xaAirBswOp(ins);
  if ((!(al_truthy(((dir === 0n) ? al_equal(op, "l.shl") : (al_equal(op, "l.shr") || al_equal(op, "l.sar"))))))) {
    return null;
  } else {
    const as = xaAirInstArgs(ins);
    const v = ((xaListLen(as) === 2n) ? xaAirBswVar(nth(0n, as)) : null);
    const k = ((xaListLen(as) === 2n) ? xaAirBswImm(nth(1n, as)) : null);
    if (((!(v === null)) && (!(k === null)))) {
      return cons(v, k);
    } else {
      return null;
    }
  }
}

/** Type string of SSA operand `o`, checking newly emitted `defs` before `valtbl`. */
// local
function xaAirBswOpTy(o: unknown, defs: unknown, valtbl: unknown): unknown {
  const vn = xaAirBswVar(o);
  const di = ((vn === null) ? null : (defs.get(vn) ?? null));
  if ((!(di === null))) {
    return al_str(xaAirVDstType(head(xaAirInstDsts(di))));
  } else {
    return al_str(xaAirVOpType(o, valtbl));
  }
}

/** True when SSA name `vn` is provably bounded unsigned in `[0, lim]` (bits above `lim` are zero). */
// local
function xaAirBswUboundP(vn: unknown, lim: unknown, defs: unknown, valtbl: unknown): unknown {
  const ins = (defs.get(vn) ?? null);
  if ((ins === null)) {
    return null;
  } else {
    const op = xaAirBswOp(ins);
    const as = xaAirInstArgs(ins);
    if (al_equal(op, "l.and")) {
      const vk = xaAirBswAndVk(ins);
      return (al_bool((!(vk === null))) && (al_bool((tail(vk) >= 0n)) && al_bool((tail(vk) <= lim))));
    } else if ((al_equal(op, "l.zext") && (xaListLen(as) === 2n))) {
      const st = xaAirBswOpTy(nth(1n, as), defs, valtbl);
      return (
        (al_equal(st, "i8") && al_bool((lim >= 255n))) ||
        (
          (al_equal(st, "i16") && al_bool((lim >= 65535n))) ||
          (al_equal(st, "i32") && al_bool((lim >= 4294967295n)))
        )
      );
    } else if ((al_equal(op, "l.shl") &&
      (xaListLen(as) === 2n) &&
      al_equal(xaAirBswImm(nth(1n, as)), 3n) &&
      (!(xaAirBswVar(nth(0n, as)) === null)))) {
      return xaAirBswUboundP(xaAirBswVar(nth(0n, as)), (lim >> 3n), defs, valtbl);
    } else {
      return null;
    }
  }
}

/** Unwrap `(l.val.bits (l.fix.word (attr tag0 t) w))` to SSA name `w`, else return `vn`. */
// local
function xaAirBswPeelBits(vn: unknown, defs: unknown): unknown {
  const di = (defs.get(vn) ?? null);
  if (((!(di === null)) && al_equal(xaAirBswOp(di), "l.val.bits") && pairp(xaAirInstArgs(di)))) {
    const fv = xaAirBswVar(head(xaAirInstArgs(di)));
    const fi = ((fv === null) ? null : (defs.get(fv) ?? null));
    if (((!(fi === null)) &&
      al_equal(xaAirBswOp(fi), "l.fix.word") &&
      al_truthy(xaAirOptTagsHasP(xaAirInstAttrs(fi), "tag0")) &&
      pairp(xaAirInstArgs(fi)) &&
      (!(xaAirBswVar(head(xaAirInstArgs(fi))) === null)))) {
      return xaAirBswVar(head(xaAirInstArgs(fi)));
    } else {
      return vn;
    }
  } else {
    return vn;
  }
}

/**
 * Classify a shifted+masked byte-extraction leaf `vn` into `(x-var . (kind . lane-bit))` for bswap32/bswap16
 * (kind 32=raw32, 35=tagged32, 16=raw16, 19=tagged16), or nil.
 */
// local
function xaAirBswLeaf(vn: unknown, defs: unknown, valtbl: unknown): unknown {
  const ins = (defs.get(vn) ?? null);
  if ((ins === null)) {
    return null;
  } else {
    const ak = xaAirBswAndVk(ins);
    const sl = xaAirBswShVk(ins, 0n);
    const sr = xaAirBswShVk(ins, 1n);
    if ((!(sl === null))) {
      const d1 = (defs.get(head(sl)) ?? null);
      const a1 = ((d1 === null) ? null : xaAirBswAndVk(d1));
      const k = tail(sl);
      const m = ((a1 === null) ? -1n : tail(a1));
      if ((a1 === null)) {
        return null;
      } else if (((k === 24n) && al_equal(m, 255n))) {
        return cons(head(a1), cons(32n, 1n));
      } else if (((k === 8n) && al_equal(m, 65280n))) {
        return cons(head(a1), cons(32n, 2n));
      } else if (((k === 24n) && al_equal(m, 2040n))) {
        return cons(head(a1), cons(35n, 1n));
      } else if (((k === 8n) && al_equal(m, 522240n))) {
        return cons(head(a1), cons(35n, 2n));
      } else if (((k === 8n) && al_equal(m, 255n))) {
        return cons(head(a1), cons(16n, 1n));
      } else if (((k === 8n) && al_equal(m, 2040n))) {
        return cons(head(a1), cons(19n, 1n));
      } else {
        return null;
      }
    } else if ((!(sr === null))) {
      const d1 = (defs.get(head(sr)) ?? null);
      const a1 = ((d1 === null) ? null : xaAirBswAndVk(d1));
      const k = tail(sr);
      const m = ((a1 === null) ? -1n : tail(a1));
      if (((!(a1 === null)) && (k === 8n) && al_equal(m, 16711680n))) {
        return cons(head(a1), cons(32n, 4n));
      } else if (((!(a1 === null)) && (k === 24n) && al_equal(m, 4278190080n))) {
        return cons(head(a1), cons(32n, 8n));
      } else if (((!(a1 === null)) && (k === 8n) && al_equal(m, 133693440n))) {
        return cons(head(a1), cons(35n, 4n));
      } else if (((!(a1 === null)) && (k === 24n) && al_equal(m, 34225520640n))) {
        return cons(head(a1), cons(35n, 8n));
      } else if (((!(a1 === null)) && (k === 8n) && al_equal(m, 65280n))) {
        return cons(head(a1), cons(16n, 2n));
      } else if (((!(a1 === null)) && (k === 8n) && al_equal(m, 522240n))) {
        return cons(head(a1), cons(19n, 2n));
      } else if (((k === 24n) && al_truthy(xaAirBswUboundP(head(sr), 4294967295n, defs, valtbl)))) {
        return cons(head(sr), cons(32n, 8n));
      } else if (((k === 8n) && al_truthy(xaAirBswUboundP(head(sr), 65535n, defs, valtbl)))) {
        return cons(head(sr), cons(16n, 2n));
      } else {
        return null;
      }
    } else if ((!(ak === null))) {
      const d1 = (defs.get(head(ak)) ?? null);
      const s0 = ((d1 === null) ? null : xaAirBswShVk(d1, 0n));
      const s1 = ((d1 === null) ? null : xaAirBswShVk(d1, 1n));
      const m = tail(ak);
      if (((!(s0 === null)) && (tail(s0) === 24n) && al_equal(m, 4278190080n))) {
        return cons(head(s0), cons(32n, 1n));
      } else if (((!(s0 === null)) && (tail(s0) === 8n) && al_equal(m, 16711680n))) {
        return cons(head(s0), cons(32n, 2n));
      } else if (((!(s0 === null)) && (tail(s0) === 24n) && al_equal(m, 34225520640n))) {
        return cons(head(s0), cons(35n, 1n));
      } else if (((!(s0 === null)) && (tail(s0) === 8n) && al_equal(m, 133693440n))) {
        return cons(head(s0), cons(35n, 2n));
      } else if (((!(s0 === null)) && (tail(s0) === 8n) && al_equal(m, 65280n))) {
        return cons(head(s0), cons(16n, 1n));
      } else if (((!(s0 === null)) && (tail(s0) === 8n) && al_equal(m, 522240n))) {
        return cons(head(s0), cons(19n, 1n));
      } else if (((!(s1 === null)) && (tail(s1) === 8n) && al_equal(m, 65280n))) {
        return cons(head(s1), cons(32n, 4n));
      } else if (((!(s1 === null)) && (tail(s1) === 24n) && al_equal(m, 255n))) {
        return cons(head(s1), cons(32n, 8n));
      } else if (((!(s1 === null)) && (tail(s1) === 8n) && al_equal(m, 522240n))) {
        return cons(head(s1), cons(35n, 4n));
      } else if (((!(s1 === null)) && (tail(s1) === 24n) && al_equal(m, 2040n))) {
        return cons(head(s1), cons(35n, 8n));
      } else if (((!(s1 === null)) && (tail(s1) === 8n) && al_equal(m, 255n))) {
        return cons(head(s1), cons(16n, 2n));
      } else if (((!(s1 === null)) && (tail(s1) === 8n) && al_equal(m, 2040n))) {
        return cons(head(s1), cons(19n, 2n));
      } else if (((!(s1 === null)) &&
        (tail(s1) === 24n) &&
        al_equal(m, -8n) &&
        al_truthy(xaAirBswUboundP(head(s1), 34359738360n, defs, valtbl)))) {
        return cons(head(s1), cons(35n, 8n));
      } else if (((!(s1 === null)) &&
        (tail(s1) === 8n) &&
        al_equal(m, -8n) &&
        al_truthy(xaAirBswUboundP(head(s1), 524280n, defs, valtbl)))) {
        return cons(head(s1), cons(19n, 2n));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Flatten an `l.or`/`l.xor` tree (worklist `wl`) into up to 4 leaf variable names, or nil if deeper/non-var. */
// local
function xaAirBswFlat(wl: unknown, defs: unknown, acc: unknown, n: bigint): unknown {
  if ((n > 4n)) {
    return null;
  } else if ((wl === null)) {
    return acc;
  } else {
    const vn = xaAirBswVar(head(wl));
    const ins = ((vn === null) ? null : (defs.get(vn) ?? null));
    const op = ((ins === null) ? "" : xaAirBswOp(ins));
    const as = ((ins === null) ? null : xaAirInstArgs(ins));
    if ((vn === null)) {
      return null;
    } else if (((al_equal(op, "l.or") || al_equal(op, "l.xor")) && (xaListLen(as) === 2n))) {
      return xaAirBswFlat(cons(nth(0n, as), cons(nth(1n, as), tail(wl))), defs, acc, n);
    } else {
      return xaAirBswFlat(tail(wl), defs, cons(vn, acc), al_wrap((n + 1n)));
    }
  }
}

/** Match flattened leaves `ls` as one complete bswap32 (4 lanes) or bswap16 (2 lanes) over one `x`: `(x . kind)` or nil. */
// local
function xaAirBswCheckLeaves(ls: unknown, defs: unknown, valtbl: unknown, x: unknown, kd: bigint, mask: bigint): unknown {
  if ((ls === null)) {
    if (((((kd === 32n) || (kd === 35n)) && (mask === 15n)) ||
      (((kd === 16n) || (kd === 19n)) && (mask === 3n)))) {
      return cons(x, kd);
    } else {
      return null;
    }
  } else {
    const lf = xaAirBswLeaf(head(ls), defs, valtbl);
    if ((lf === null)) {
      return null;
    } else {
      const lx = head(lf);
      const lk = head(tail(lf));
      const lb = tail(tail(lf));
      if ((((!(x === null)) && (!(al_equal(lx, x)))) ||
        ((kd > 0n) && (!(lk === kd))) ||
        (!((mask & lb) === 0n)))) {
        return null;
      } else {
        return xaAirBswCheckLeaves(tail(ls), defs, valtbl, lx, lk, (mask | lb));
      }
    }
  }
}

/** Fresh SSA name `bsw_<n>` absent from `valtbl`, returning `(name . next-id)`. */
// local
function xaAirBswFresh(nid: bigint, valtbl: unknown): unknown {
  const nm = ("bsw_" + al_str(nid));
  if (valtbl.has(nm)) {
    return xaAirBswFresh(al_wrap((nid + 1n)), valtbl);
  } else {
    return cons(nm, al_wrap((nid + 1n)));
  }
}

/** Emit the `l.bswap` instruction sequence replacing SWAR root `dst` (`(x . kd)`): `(rev-insts . next-id)`. */
// local
function xaAirBswEmit(dst: unknown, x: unknown, kd: bigint, src: unknown, nid: bigint, valtbl: unknown): unknown {
  const tagP = (al_bool((kd === 35n)) || al_bool((kd === 19n)));
  const mty = (((kd === 32n) || (kd === 35n)) ? "i32" : "i16");
  const r0 = (al_truthy(tagP) ? xaAirBswFresh(nid, valtbl) : cons(x, nid));
  const r1 = xaAirBswFresh(tail(r0), valtbl);
  const r2 = xaAirBswFresh(tail(r1), valtbl);
  const r3 = (al_truthy(tagP) ? xaAirBswFresh(tail(r2), valtbl) : cons(dst, tail(r2)));
  const iSar = (
    al_truthy(tagP)
      ? [xaAirMkInst([[head(r0), "i64"]], "l.sar", [[sym("var"), x], [sym("imm-i"), 3n]], null, src, null)]
      : null
  );
  const iTr = xaAirMkInst(
    [[head(r1), mty]],
    "l.trunc",
    [[sym("imm-type"), mty], [sym("var"), head(r0)]],
    null,
    src,
    null
  );
  const iBs = xaAirMkInst([[head(r2), mty]], "l.bswap", [[sym("var"), head(r1)]], null, src, null);
  const iZx = xaAirMkInst(
    [[head(r3), "i64"]],
    "l.zext",
    [[sym("imm-type"), "i64"], [sym("var"), head(r2)]],
    null,
    src,
    null
  );
  const iSh = (
    al_truthy(tagP)
      ? [xaAirMkInst([[dst, "i64"]], "l.shl", [[sym("var"), head(r3)], [sym("imm-i"), 3n]], null, src, null)]
      : null
  );
  return cons(append(reverse(iSh), cons(iZx, cons(iBs, cons(iTr, iSar)))), tail(r3));
}

/** Collect single-dst `i64`/`i32`/`i16` instruction definitions across all blocks and detect any `l.or`/`l.xor` candidate. */
// local
function xaAirBswScanBlks(blocks: readonly unknown[], b: bigint, nb: bigint, defs: unknown, hasCand: unknown): unknown {
  if ((b >= nb)) {
    return cons(defs, hasCand);
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    const r = xaAirBswScanInsts(insts, 0n, al_len(insts), defs, hasCand);
    return xaAirBswScanBlks(blocks, al_wrap((b + 1n)), nb, head(r), tail(r));
  }
}

/** Scan one block's instructions for `xa-air-bsw-scan-blks`. */
// local
function xaAirBswScanInsts(insts: readonly unknown[], i: bigint, n: bigint, defs: unknown, hasCand: unknown): unknown {
  if ((i >= n)) {
    return cons(defs, hasCand);
  } else {
    const ins = al_vec_ref(insts, i);
    const d = xaAirBswDst(ins, null);
    const op = xaAirBswOp(ins);
    return xaAirBswScanInsts(insts, al_wrap((i + 1n)), n, ((d === null) ? defs : mapPut(defs, d, ins)), (
      al_truthy(hasCand)
        ? hasCand
        : (
          al_bool((!(d === null))) &&
          (
            al_equal(op, "l.or") ||
            (al_equal(op, "l.xor") || (al_equal(op, "l.trunc") || al_equal(op, "l.sar")))
          )
        )
    ));
  }
}

/** Rewrite SWAR bswap32/bswap16 trees and narrow `(sar (shl (zext x) 3) 3)` / `(trunc (zext x))` round-trips in one block. */
// local
function xaAirBswRwInsts(insts: readonly unknown[], i: bigint, n: bigint, defs: unknown, valtbl: unknown, nid: bigint, sub: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), defs, nid, sub, chg];
  } else {
    const ins0 = al_vec_ref(insts, i);
    const ins = ((al_len(sub) === 0n) ? ins0 : xaAirOptSubstInst(ins0, sub));
    const op = xaAirBswOp(ins);
    const as = xaAirInstArgs(ins);
    const d = xaAirBswDst(ins, null);
    const dty = ((d === null) ? "" : al_str(xaAirVDstType(head(xaAirInstDsts(ins)))));
    if (((!(d === null)) &&
      al_equal(dty, "i64") &&
      (al_equal(op, "l.or") || al_equal(op, "l.xor")) &&
      (xaListLen(as) === 2n))) {
      const ls = xaAirBswFlat(as, defs, null, 0n);
      const m = (
        ((ls === null) || (!((xaListLen(ls) === 4n) || (xaListLen(ls) === 2n))))
          ? null
          : xaAirBswCheckLeaves(ls, defs, valtbl, null, 0n, 0n)
      );
      if ((m === null)) {
        return xaAirBswRwInsts(insts, al_wrap((i + 1n)), n, mapPut(defs, d, ins), valtbl, nid, sub, cons(ins, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(ins, ins0))))));
      } else {
        const em = xaAirBswEmit(d, head(m), tail(m), xaAirInstSrc(ins), nid, valtbl);
        const d1 = xaAirBswPutList(head(em), defs);
        return xaAirBswRwInsts(insts, al_wrap((i + 1n)), n, d1, valtbl, tail(em), sub, xaAppendFast(head(em), acc), true);
      }
    } else if (((!(d === null)) &&
      al_equal(op, "l.sar") &&
      (xaListLen(as) === 2n) &&
      al_equal(xaAirBswImm(nth(1n, as)), 3n) &&
      (!(xaAirBswVar(nth(0n, as)) === null)))) {
      const di = (defs.get(xaAirBswPeelBits(xaAirBswVar(nth(0n, as)), defs)) ?? null);
      const sh = ((di === null) ? null : xaAirBswShVk(di, 0n));
      const zv = (((!(sh === null)) && (tail(sh) === 3n)) ? head(sh) : null);
      const zi = ((zv === null) ? null : (defs.get(zv) ?? null));
      if (((!(zi === null)) &&
        al_equal(xaAirBswOp(zi), "l.zext") &&
        al_truthy(xaAirBswUboundP(zv, 4294967295n, defs, valtbl)))) {
        return xaAirBswRwInsts(insts, al_wrap((i + 1n)), n, defs, valtbl, nid, mapPut(sub, d, [sym("var"), zv]), acc, true);
      } else {
        return xaAirBswRwInsts(insts, al_wrap((i + 1n)), n, mapPut(defs, d, ins), valtbl, nid, sub, cons(ins, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(ins, ins0))))));
      }
    } else if (((!(d === null)) &&
      al_equal(op, "l.trunc") &&
      (xaListLen(as) === 2n) &&
      (!(xaAirBswVar(nth(1n, as)) === null)))) {
      const zi = (defs.get(xaAirBswVar(nth(1n, as))) ?? null);
      const zas = (((!(zi === null)) && al_equal(xaAirBswOp(zi), "l.zext")) ? xaAirInstArgs(zi) : null);
      const xv = ((pairp(zas) && (xaListLen(zas) === 2n)) ? xaAirBswVar(nth(1n, zas)) : null);
      const xdi = ((xv === null) ? null : (defs.get(xv) ?? null));
      const xty = ((xv === null) ? "" : ((!(xdi === null)) ? al_str(xaAirVDstType(head(xaAirInstDsts(xdi)))) : al_str(xaAirVOpType([sym("var"), xv], valtbl))));
      if (((!(xv === null)) && al_equal(xty, dty))) {
        return xaAirBswRwInsts(insts, al_wrap((i + 1n)), n, defs, valtbl, nid, mapPut(sub, d, [sym("var"), xv]), acc, true);
      } else {
        return xaAirBswRwInsts(insts, al_wrap((i + 1n)), n, mapPut(defs, d, ins), valtbl, nid, sub, cons(ins, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(ins, ins0))))));
      }
    } else {
      return xaAirBswRwInsts(insts, al_wrap((i + 1n)), n, ((d === null) ? defs : mapPut(defs, d, ins)), valtbl, nid, sub, cons(ins, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(ins, ins0))))));
    }
  }
}

/** Add instructions in list `xs` into `defs` by their single destination name. */
// local
function xaAirBswPutList(xs: unknown, defs: unknown): unknown {
  if ((xs === null)) {
    return defs;
  } else {
    const d = xaAirBswDst(head(xs), null);
    return xaAirBswPutList(tail(xs), ((d === null) ? defs : mapPut(defs, d, head(xs))));
  }
}

/** Rewrite all blocks of `blocks` in order for `xa-air-opt-l-bswap-fn`. */
// local
function xaAirBswRwBlks(blocks: readonly unknown[], b: bigint, nb: bigint, defs: unknown, valtbl: unknown, nid: bigint, sub: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [reverse(acc), sub, chg];
  } else {
    const blk = al_vec_ref(blocks, b);
    const r = xaAirBswRwInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), defs, valtbl, nid, sub, null, null);
    const ni = nth(0n, r);
    const tm0 = xaAirBlkTerm(blk);
    const tm = (((tm0 === null) || (al_len(nth(3n, r)) === 0n)) ? tm0 : xaAirOptSubstTerm(tm0, nth(3n, r)));
    const bchg = al_or(nth(4n, r), () => al_bool((!(al_eq(tm, tm0)))));
    const nbk = (
      al_truthy(bchg)
        ? xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), xaAirBlkParams(blk), ni, tm, xaAirBlkAttrs(blk))
        : blk
    );
    return xaAirBswRwBlks(blocks, al_wrap((b + 1n)), nb, nth(1n, r), valtbl, nth(2n, r), nth(3n, r), cons(nbk, acc), (al_truthy(chg) ? chg : bchg));
  }
}

/** Recognize tagged/untagged SWAR bswap32 and bswap16 byte-reversal trees into `l.bswap` and fold narrow round-trips. */
export function xaAirOptLBswapFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  if ((nb === 0n)) {
    return fn;
  } else {
    const sc = xaAirBswScanBlks(blocks, 0n, nb, new Map(), null);
    if ((!al_truthy(tail(sc)))) {
      return fn;
    } else {
      const valtbl = xaAirFnValtbl(fn);
      const r = xaAirBswRwBlks(blocks, 0n, nb, head(sc), valtbl, 0n, new Map(), null, null);
      if ((!(al_truthy(nth(2n, r))))) {
        return fn;
      } else {
        const bv0 = xaAirListToVec(nth(0n, r));
        const bv = ((al_len(nth(1n, r)) === 0n) ? bv0 : xaAirOptApplySubstBlks(bv0, 0n, nb, nth(1n, r), null));
        return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, bv));
      }
    }
  }
}

/** Keep GC-/call-invariant dom-prop `ptr-m` keys across calls and merges (incl. immutable length & `ult` facts). */
export function xaAirOptDpKeepPtrInv2(ptrM: unknown): unknown {
  return al_map_fold(((out, k, v) => {
    if ((stringp(k) &&
      (((al_len(k) >= 5n) &&
          (al_truthy(stringEqAt(k, 0n, "s104:")) ||
            al_truthy(stringEqAt(k, 0n, "shl3:")) ||
            al_truthy(stringEqAt(k, 0n, "ub8v:")))) ||
        ((al_len(k) >= 4n) &&
          (al_truthy(stringEqAt(k, 0n, "ref:")) ||
            al_truthy(stringEqAt(k, 0n, "ls3:")) ||
            al_truthy(stringEqAt(k, 0n, "lb8:")) ||
            al_truthy(stringEqAt(k, 0n, "lbv:")) ||
            al_truthy(stringEqAt(k, 0n, "ubv:")))) ||
        ((al_len(k) >= 3n) &&
          (al_truthy(stringEqAt(k, 0n, "lv:")) ||
            al_truthy(stringEqAt(k, 0n, "lb:")) ||
            al_truthy(stringEqAt(k, 0n, "ul:")) ||
            al_truthy(stringEqAt(k, 0n, "um:")) ||
            al_truthy(stringEqAt(k, 0n, "ak:"))))))) {
      return mapPut(out, k, v);
    } else {
      return out;
    }
  }), new Map(), ptrM);
}

/** Track immutable string/packed-vec length (`lv:`/`ls3:`/`lb:`/`lb8:`/`lbv:`), derived bounds (`ubv:`/`ub8v:`), and `ak:`. */
export function xaAirOptDpTrackRel(d0: unknown, dty: unknown, op: unknown, args: unknown, valtbl: unknown, ptrM: unknown): unknown {
  if ((al_equal(dty, "val") &&
    al_equal(op, "l.fix.word") &&
    pairp(args) &&
    al_eq(xaAirVOpTag(head(args)), sym("var")))) {
    const h = (ptrM.get(("lb8:" + xaAirVOpArg1(head(args)))) ?? null);
    if ((h === null)) {
      return ptrM;
    } else {
      return mapPut(ptrM, ("lbv:" + d0), h);
    }
  } else if ((!(al_equal(dty, "i64")))) {
    return ptrM;
  } else if ((al_equal(op, "l.load") &&
    pairp(args) &&
    pairp(tail(args)) &&
    pairp(tail(tail(args))) &&
    al_eq(xaAirVOpTag(head(tail(args))), sym("var")) &&
    al_eq(xaAirVOpTag(nth(2n, args)), sym("imm-i")))) {
    const v = xaAirVOpArg1(head(tail(args)));
    const rv = xaAirOptDpRefGet(v, ptrM);
    const off = xaAirVOpArg1(nth(2n, args));
    if ((al_truthy(xaAirOptLicmVecLenArgsP(args, valtbl)) ||
      (al_equal(off, 3n) && (ptrM.has(("s104:" + v)) || ptrM.has(("s104:" + rv)))))) {
      return mapPut(mapPut(ptrM, ("lv:" + d0), rv), ("lb:" + d0), cons(rv, 0n));
    } else {
      return ptrM;
    }
  } else if ((al_equal(op, "l.val.bits") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("var")))) {
    const h = (ptrM.get(("lbv:" + xaAirVOpArg1(head(args)))) ?? null);
    if ((h === null)) {
      return ptrM;
    } else {
      return mapPut(ptrM, ("lb8:" + d0), h);
    }
  } else if ((al_equal(op, "l.shl") &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_eq(xaAirVOpTag(head(args)), sym("var")) &&
    al_equal(head(tail(args)), [sym("imm-i"), 3n]))) {
    const rv = (ptrM.get(("lv:" + xaAirVOpArg1(head(args)))) ?? null);
    if ((rv === null)) {
      return ptrM;
    } else {
      return mapPut(mapPut(ptrM, ("ls3:" + d0), rv), ("lb8:" + d0), cons(rv, 0n));
    }
  } else if ((al_equal(op, "l.sar") &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_eq(xaAirVOpTag(head(args)), sym("var")) &&
    al_equal(head(tail(args)), [sym("imm-i"), 3n]))) {
    const u = (ptrM.get(("ub8v:" + xaAirVOpArg1(head(args)))) ?? null);
    if ((u === null)) {
      return ptrM;
    } else {
      return mapPut(ptrM, ("ubv:" + d0), u);
    }
  } else if (((al_equal(op, "l.add") || al_equal(op, "l.sub")) && pairp(args) && pairp(tail(args)))) {
    const a0 = head(args);
    const a1 = head(tail(args));
    const subP = al_equal(op, "l.sub");
    const v0 = ((al_eq(xaAirVOpTag(a0), sym("var")) && al_eq(xaAirVOpTag(a1), sym("imm-i"))) ? cons(xaAirVOpArg1(a0), xaAirVOpArg1(a1)) : (((!al_truthy(subP)) &&
      al_eq(xaAirVOpTag(a1), sym("var")) &&
      al_eq(xaAirVOpTag(a0), sym("imm-i"))) ? cons(xaAirVOpArg1(a1), xaAirVOpArg1(a0)) : null));
    if (((v0 === null) ||
      (!al_truthy(xaAirOptKbWordP(tail(v0)))) ||
      (tail(v0) === -9223372036854775808n))) {
      return ptrM;
    } else {
      const bn = head(v0);
      const d = (al_truthy(subP) ? (0n - tail(v0)) : tail(v0));
      const p1 = (((d >= 1n) && (d <= 64n)) ? mapPut(ptrM, ("ak:" + d0), cons(bn, d)) : ptrM);
      const lv = (ptrM.get(("lv:" + bn)) ?? null);
      const ls3 = (ptrM.get(("ls3:" + bn)) ?? null);
      const ub = (ptrM.get(("ubv:" + bn)) ?? null);
      const p2 = (
        ((!(lv === null)) && (d >= -64n) && (d <= 0n))
          ? mapPut(p1, ("lb:" + d0), cons(lv, (0n - d)))
          : p1
      );
      const p3 = (
        ((!(ls3 === null)) && (d >= -512n) && (d <= 0n) && (al_mod(d, 8n) === 0n))
          ? mapPut(p2, ("lb8:" + d0), cons(ls3, al_div((0n - d), 8n)))
          : p2
      );
      if (((!(ub === null)) && (d >= 1n) && (d < tail(ub)))) {
        return mapPut(p3, ("ubv:" + d0), cons(head(ub), (tail(ub) - d)));
      } else {
        return p3;
      }
    }
  } else {
    return ptrM;
  }
}

/** True when `(l.ult a0 a1)` is mathematically guaranteed by dominating `ul:`/`um:` or derived-bound `ubv:` in `ptr-m`. */
export function xaAirOptDpEvalRelUlt(a0: unknown, a1: unknown, ptrM: unknown): unknown {
  return (
    (al_len(ptrM) > 0n)
      ? (
        al_eq(xaAirVOpTag(a0), sym("var"))
          ? (
            al_eq(xaAirVOpTag(a1), sym("var"))
              ? (() => {
                const ia = xaAirVOpArg1(a0);
                const lb = xaAirVOpArg1(a1);
                return (
                  ptrM.has(("ul:" + (ia + (":" + lb))))
                    ? true
                    : al_or(
                      (() => {
                        const lv = (ptrM.get(("lv:" + lb)) ?? null);
                        const ub = (ptrM.get(("ubv:" + ia)) ?? null);
                        return (
                          al_bool((!(lv === null))) &&
                          (al_bool((!(ub === null))) && (al_equal(lv, head(ub)) && al_bool((tail(ub) >= 1n))))
                        );
                      })(),
                      () => (() => {
                        const ak = (ptrM.get(("ak:" + ia)) ?? null);
                        return (
                          (!(ak === null))
                            ? (() => {
                              const mk = (ptrM.get(("um:" + (head(ak) + (":" + lb)))) ?? null);
                              return (numberp(mk) && al_bool((tail(ak) <= mk)));
                            })()
                            : null
                        );
                      })()
                    )
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** True when `blocks` contains a `call.rt` to `rt_fbip_*_vec_set` (skip unboxing before PTW rewrites vector sets). */
// local
function xaAirUiv2HasFbipVecP(blocks: readonly unknown[], b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blocks, b));
    if (al_truthy(xaAirCsHasFbipP(iv, 0n, al_len(iv)))) {
      return true;
    } else {
      return xaAirUiv2HasFbipVecP(blocks, al_wrap((b + 1n)), nb);
    }
  }
}

/** Collect all incoming `(pred-bid . arg-op)` edges targeting `(hname, pos)` across `blocks`. */
export function xaAirUiv2Edges(blocks: readonly unknown[], b: bigint, nb: bigint, hname: unknown, pos: bigint, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    return xaAirUiv2Edges(blocks, al_wrap((b + 1n)), nb, hname, pos, xaAirUiv2EdgesOps(tas, b, hname, pos, acc));
  }
}

/** Appends `(b . arg)` entries from terminator operands `ops` targeting `(hname, pos)`. */
// local
function xaAirUiv2EdgesOps(ops: unknown, b: bigint, hname: unknown, pos: bigint, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(op)), hname))) {
      const ea = xaAirVOpArg2(op);
      return xaAirUiv2EdgesOps(tail(ops), b, hname, pos, ((pos < xaListLen(ea)) ? cons(cons(b, nth(pos, ea)), acc) : acc));
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirUiv2EdgesOps(cons(nth(2n, op), tail(ops)), b, hname, pos, acc);
    } else {
      return xaAirUiv2EdgesOps(tail(ops), b, hname, pos, acc);
    }
  }
}

/** True when `vbits` (result of `l.val.bits p`) feeds `l.sar 3`, `l.add`/`l.sub`, or signed/eq comparison in `bks`. */
// local
function xaAirUiv2VbitsPaysP(vbits: unknown, bks: unknown, blocks: readonly unknown[]): unknown {
  if ((bks === null)) {
    return null;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blocks, head(bks)));
    if (al_truthy(xaAirUiv2VbitsPaysIs(iv, 0n, al_len(iv), vbits))) {
      return true;
    } else {
      return xaAirUiv2VbitsPaysP(vbits, tail(bks), blocks);
    }
  }
}

/** Checks whether `vbits` feeds an untaggable shift, add/sub, or comparison inside instruction vector `iv`. */
// local
function xaAirUiv2VbitsPaysIs(iv: readonly unknown[], i: bigint, n: bigint, vbits: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const hit = (
      pairp(as) &&
      (
        pairp(tail(as)) &&
        (
          (
            al_equal(op, "l.sar") &&
            (al_equal(nth(0n, as), [sym("var"), vbits]) && al_equal(nth(1n, as), [sym("imm-i"), 3n]))
          ) ||
          (
            (
              (al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
              (al_equal(nth(0n, as), [sym("var"), vbits]) || al_equal(nth(1n, as), [sym("var"), vbits]))
            ) ||
            (
              (
                al_equal(op, "l.eq") ||
                (
                  al_equal(op, "l.ne") ||
                  (
                    al_equal(op, "l.lt") ||
                    (al_equal(op, "l.le") || (al_equal(op, "l.gt") || al_equal(op, "l.ge")))
                  )
                )
              ) &&
              (al_equal(nth(0n, as), [sym("var"), vbits]) || al_equal(nth(1n, as), [sym("var"), vbits]))
            )
          )
        )
      )
    );
    if (al_truthy(hit)) {
      return true;
    } else {
      return xaAirUiv2VbitsPaysIs(iv, al_wrap((i + 1n)), n, vbits);
    }
  }
}

/**
 * Check `p`'s uses across `blocks`: rejects hot-loop non-`l.val.bits` uses (except edges to `cand-pos-m` of `hname`).
 * Returns `(has-any-vbits . has-val-use-anywhere)` or nil.
 */
// local
function xaAirUiv2ChkUses(p: unknown, hbid: bigint, hname: unknown, pos: bigint, bodySet: unknown, blocks: readonly unknown[], b: bigint, nb: bigint, candPosM: unknown, hasVb: unknown, anyVal: unknown): unknown {
  if ((b >= nb)) {
    return cons(hasVb, anyVal);
  } else {
    const blk = al_vec_ref(blocks, b);
    const inLp = al_bool(bodySet.has(b));
    const coldP = al_or(
      xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"),
      () => xaAirVHasAttrP(xaAirBlkAttrs(blk), "pwf-cold")
    );
    const iv = xaAirBlkInsts(blk);
    const ir = xaAirUiv2ChkIs(iv, 0n, al_len(iv), p, inLp, coldP, hasVb, anyVal);
    if ((ir === null)) {
      return null;
    } else {
      const tm = xaAirBlkTerm(blk);
      const tas = ((tm === null) ? null : xaAirTermArgs(tm));
      const tr = xaAirUiv2ChkTm(tas, p, hname, pos, inLp, coldP, candPosM, tail(ir));
      if ((tr === null)) {
        return null;
      } else {
        return xaAirUiv2ChkUses(p, hbid, hname, pos, bodySet, blocks, al_wrap((b + 1n)), nb, candPosM, head(ir), tail(tr));
      }
    }
  }
}

/** Validates uses of `p` inside one block's instructions, rejecting hot-loop non-`l.val.bits` and pinned uses. */
// local
function xaAirUiv2ChkIs(iv: readonly unknown[], i: bigint, n: bigint, p: unknown, inLp: unknown, coldP: unknown, hasVb: unknown, anyVal: unknown): unknown {
  if ((i >= n)) {
    return cons(hasVb, anyVal);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((!(al_truthy(xaAirUiv2OpsHasP(as, p))))) {
      return xaAirUiv2ChkIs(iv, al_wrap((i + 1n)), n, p, inLp, coldP, hasVb, anyVal);
    } else if (al_truthy(xaAirR1PinnedInstP(ins))) {
      return null;
    } else if ((al_equal(op, "l.val.bits") &&
      pairp(as) &&
      (tail(as) === null) &&
      al_equal(head(as), [sym("var"), p]))) {
      return xaAirUiv2ChkIs(iv, al_wrap((i + 1n)), n, p, inLp, coldP, true, anyVal);
    } else if ((al_truthy(inLp) && (!al_truthy(coldP)))) {
      return null;
    } else {
      return xaAirUiv2ChkIs(iv, al_wrap((i + 1n)), n, p, inLp, coldP, hasVb, true);
    }
  }
}

/** Validates uses of `p` inside one block's terminator, allowing self/partner header edges and exit uses. */
// local
function xaAirUiv2ChkTm(ops: unknown, p: unknown, hname: unknown, pos: bigint, inLp: unknown, coldP: unknown, candPosM: unknown, anyVal: unknown): unknown {
  if ((ops === null)) {
    return cons(true, anyVal);
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(op)), hname))) {
      const er = xaAirUiv2ChkBref(xaAirVOpArg2(op), 0n, p, pos, inLp, coldP, candPosM, anyVal);
      if ((er === null)) {
        return null;
      } else {
        return xaAirUiv2ChkTm(tail(ops), p, hname, pos, inLp, coldP, candPosM, tail(er));
      }
    } else if (al_eq(tg, sym("blk-ref"))) {
      if (al_truthy(xaAirUiv2OpsHasP(xaAirVOpArg2(op), p))) {
        if ((al_truthy(inLp) && (!al_truthy(coldP)))) {
          return null;
        } else {
          return xaAirUiv2ChkTm(tail(ops), p, hname, pos, inLp, coldP, candPosM, true);
        }
      } else {
        return xaAirUiv2ChkTm(tail(ops), p, hname, pos, inLp, coldP, candPosM, anyVal);
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirUiv2ChkTm(cons(nth(2n, op), tail(ops)), p, hname, pos, inLp, coldP, candPosM, anyVal);
    } else if ((al_eq(tg, sym("var")) && al_equal(xaAirVOpArg1(op), p))) {
      if ((al_truthy(inLp) && (!al_truthy(coldP)))) {
        return null;
      } else {
        return xaAirUiv2ChkTm(tail(ops), p, hname, pos, inLp, coldP, candPosM, true);
      }
    } else {
      return xaAirUiv2ChkTm(tail(ops), p, hname, pos, inLp, coldP, candPosM, anyVal);
    }
  }
}

/** Checks header-edge argument list `ea` for direct uses of `p` targeting non-candidate slots. */
// local
function xaAirUiv2ChkBref(ea: unknown, j: bigint, p: unknown, pos: bigint, inLp: unknown, coldP: unknown, candPosM: unknown, anyVal: unknown): unknown {
  if ((ea === null)) {
    return cons(true, anyVal);
  } else {
    const a = head(ea);
    if ((!(al_eq(xaAirVOpTag(a), sym("var")) && al_equal(xaAirVOpArg1(a), p)))) {
      return xaAirUiv2ChkBref(tail(ea), al_wrap((j + 1n)), p, pos, inLp, coldP, candPosM, anyVal);
    } else if (((j === pos) || candPosM.has(j))) {
      return xaAirUiv2ChkBref(tail(ea), al_wrap((j + 1n)), p, pos, inLp, coldP, candPosM, anyVal);
    } else if ((al_truthy(inLp) && (!al_truthy(coldP)))) {
      return null;
    } else {
      return xaAirUiv2ChkBref(tail(ea), al_wrap((j + 1n)), p, pos, inLp, coldP, candPosM, true);
    }
  }
}

/** Tail-recursively returns true when operand list `ops` references SSA variable `v`. */
// local
function xaAirUiv2OpsHasP(ops: unknown, v: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("var")) && al_equal(xaAirVOpArg1(head(ops)), v))) {
    return true;
  } else if (al_eq(xaAirVOpTag(head(ops)), sym("blk-ref"))) {
    return xaAirUiv2OpsHasP(xaAppendFast(xaAirVOpArg2(head(ops)), tail(ops)), v);
  } else if (al_eq(xaAirVOpTag(head(ops)), sym("sw-arm"))) {
    return xaAirUiv2OpsHasP(cons(nth(2n, head(ops)), tail(ops)), v);
  } else {
    return xaAirUiv2OpsHasP(tail(ops), v);
  }
}

/** Extracts `(src-bid . arg[pos])` pairs from precomputed `xa-air-sroa-inc-src` edge list in O(deg_in). */
export function xaAirSroaIncPos(es: unknown, pos: bigint, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else {
    const e = head(es);
    return xaAirSroaIncPos(tail(es), pos, ((pos < xaListLen(tail(e))) ? cons(cons(head(e), nth(pos, tail(e))), acc) : acc));
  }
}

/** Select all profitable `val (fix)` params of header `hbid` (recording proven `fit60` range flag in element 3). */
// local
function xaAirUiv2PickParams(ps: unknown, j: bigint, hbid: bigint, hname: unknown, bodySet: unknown, allKs: unknown, blocks: unknown, nb: unknown, valtbl: unknown, frefs: unknown, candM: unknown, incM: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const pfs = xaAirVParamFacts(p);
    const ok0 = (
      al_equal(al_str(xaAirVParamType(p)), "val")
        ? (
          al_truthy(xaAirVHasFactP(pfs, "fix"))
            ? (
              al_bool((!frefs.has(pn))) &&
              (al_bool((!(valtbl.has(("uiv2_" + pn))))) && al_bool((!(valtbl.has(("uiv2s_" + pn))))))
            )
            : null
        )
        : null
    );
    const eds = (al_truthy(ok0) ? xaAirSroaIncPos((incM.get(hname) ?? null), j, null) : null);
    const ok1 = (
      al_truthy(ok0)
        ? (pairp(eds) ? (pairp(tail(eds)) ? xaAirUiv2EdsVarsP(eds) : null) : null)
        : null
    );
    const ur = (
      al_truthy(ok1)
        ? xaAirUiv2ChkUses(pn, hbid, hname, j, bodySet, blocks, 0n, nb, candM, null, null)
        : null
    );
    const vbNm = ((pairp(ur) && al_truthy(head(ur))) ? xaAirUiv2FindVbitsBody(allKs, blocks, pn) : null);
    const pays = ((!(vbNm === null)) ? xaAirUiv2VbitsPaysP(vbNm, allKs, blocks) : null);
    const rg = (al_truthy(pays) ? xaAirOptKbParamRng(pfs) : null);
    const f60 = (
      pairp(rg) &&
      (al_bool((head(rg) >= -288230376151711744n)) && al_bool((tail(rg) <= 288230376151711743n)))
    );
    return xaAirUiv2PickParams(tail(ps), al_wrap((j + 1n)), hbid, hname, bodySet, allKs, blocks, nb, valtbl, frefs, candM, incM, (al_truthy(pays) ? cons([j, pn, tail(ur), f60], acc) : acc));
  }
}

/** Returns true when every incoming edge argument in `eds` is a `'var` operand. */
// local
function xaAirUiv2EdsVarsP(eds: unknown): unknown {
  if ((eds === null)) {
    return true;
  } else if ((!(al_eq(xaAirVOpTag(tail(head(eds))), sym("var"))))) {
    return null;
  } else {
    return xaAirUiv2EdsVarsP(tail(eds));
  }
}

/** Finds the first `(l.val.bits p)` destination name across blocks `bks`. */
// local
function xaAirUiv2FindVbitsBody(bks: unknown, blocks: readonly unknown[], p: unknown): unknown {
  if ((bks === null)) {
    return null;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blocks, head(bks)));
    const r = xaAirUivFindVbits(iv, 0n, al_len(iv), p);
    if ((!(r === null))) {
      return r;
    } else {
      return xaAirUiv2FindVbitsBody(tail(bks), blocks, p);
    }
  }
}

/** Collects parameter slot indices of eligible `val (fix)` header params not referenced in facts. */
// local
function xaAirUiv2CandPos(ps: unknown, j: bigint, frefs: unknown, valtbl: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const ok = (
      al_equal(al_str(xaAirVParamType(p)), "val")
        ? (
          al_truthy(xaAirVHasFactP(xaAirVParamFacts(p), "fix"))
            ? (
              al_bool((!frefs.has(pn))) &&
              (al_bool((!(valtbl.has(("uiv2_" + pn))))) && al_bool((!(valtbl.has(("uiv2s_" + pn))))))
            )
            : null
        )
        : null
    );
    return xaAirUiv2CandPos(tail(ps), al_wrap((j + 1n)), frefs, valtbl, (al_truthy(ok) ? mapPut(m, j, true) : m));
  }
}

/** Rewrites all incoming edges targeting `hname` to pass untagged `i64` values and records edge pre-insts. */
// local
function xaAirUiv2RwEdges(blocks: readonly unknown[], b: bigint, nb: bigint, hname: unknown, selPos: unknown, selNm: unknown, valtbl: unknown, idom: unknown, tid: bigint, addM: unknown, tmM: unknown): unknown {
  if ((b >= nb)) {
    return [addM, tmM, tid];
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    if ((tm === null)) {
      return xaAirUiv2RwEdges(blocks, al_wrap((b + 1n)), nb, hname, selPos, selNm, valtbl, idom, tid, addM, tmM);
    } else {
      const r = xaAirUiv2RwTops(xaAirTermArgs(tm), b, hname, selPos, selNm, valtbl, blocks, idom, tid, null, null, null);
      return xaAirUiv2RwEdges(blocks, al_wrap((b + 1n)), nb, hname, selPos, selNm, valtbl, idom, nth(2n, r), ((nth(1n, r) === null) ? addM : mapPut(addM, b, reverse(nth(1n, r)))), (
        al_truthy(nth(3n, r))
          ? mapPut(tmM, b, xaAirMkTerm(xaAirTermOp(tm), nth(0n, r), xaAirTermSrc(tm), xaAirTermAttrs(tm)))
          : tmM
      ));
    }
  }
}

/** Rewrites one `blk-ref` targeting `hname`, emitting edge untag instructions into `adds`. */
// local
function xaAirUiv2RwBref(op: unknown, b: bigint, hname: unknown, selPos: unknown, selNm: unknown, valtbl: unknown, blocks: unknown, idom: unknown, tid: bigint, adds: unknown): unknown {
  if ((al_eq(xaAirVOpTag(op), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(op)), hname))) {
    const r = xaAirUiv2RwEa(xaAirVOpArg2(op), 0n, b, selPos, selNm, valtbl, blocks, idom, tid, null, adds);
    return [[sym("blk-ref"), xaAirVOpArg1(op), nth(0n, r)], nth(1n, r), nth(2n, r), true];
  } else {
    return [op, adds, tid, null];
  }
}

/** Rewrites all `blk-ref` and `sw-arm` terminator operands targeting `hname` for block `b`. */
// local
function xaAirUiv2RwTops(ops: unknown, b: bigint, hname: unknown, selPos: unknown, selNm: unknown, valtbl: unknown, blocks: unknown, idom: unknown, tid: bigint, acc: unknown, adds: unknown, chg: unknown): unknown {
  if ((ops === null)) {
    return [reverse(acc), adds, tid, chg];
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if (al_eq(tg, sym("blk-ref"))) {
      const r = xaAirUiv2RwBref(op, b, hname, selPos, selNm, valtbl, blocks, idom, tid, adds);
      return xaAirUiv2RwTops(tail(ops), b, hname, selPos, selNm, valtbl, blocks, idom, nth(2n, r), cons(nth(0n, r), acc), nth(1n, r), (al_truthy(chg) ? chg : nth(3n, r)));
    } else if (al_eq(tg, sym("sw-arm"))) {
      const r = xaAirUiv2RwBref(nth(2n, op), b, hname, selPos, selNm, valtbl, blocks, idom, tid, adds);
      return xaAirUiv2RwTops(tail(ops), b, hname, selPos, selNm, valtbl, blocks, idom, nth(2n, r), cons([sym("sw-arm"), nth(1n, op), nth(0n, r)], acc), nth(1n, r), (al_truthy(chg) ? chg : nth(3n, r)));
    } else {
      return xaAirUiv2RwTops(tail(ops), b, hname, selPos, selNm, valtbl, blocks, idom, tid, cons(op, acc), adds, chg);
    }
  }
}

/** Rewrites one edge's argument list, bypassing `(l.fix.word w)` when dominating `b` or reusing existing `l.sar 3`. */
// local
function xaAirUiv2RwEa(ea: unknown, j: bigint, b: bigint, selPos: unknown, selNm: unknown, valtbl: unknown, blocks: unknown, idom: unknown, tid: bigint, acc: unknown, adds: unknown): unknown {
  if ((ea === null)) {
    return [reverse(acc), adds, tid];
  } else {
    const a = head(ea);
    const sp = (selPos.get(j) ?? null);
    if ((sp === null)) {
      return xaAirUiv2RwEa(tail(ea), al_wrap((j + 1n)), b, selPos, selNm, valtbl, blocks, idom, tid, cons(a, acc), adds);
    } else {
      const av = xaAirVOpArg1(a);
      const hitU = (selNm.get(av) ?? null);
      if ((!(hitU === null))) {
        return xaAirUiv2RwEa(tail(ea), al_wrap((j + 1n)), b, selPos, selNm, valtbl, blocks, idom, tid, cons([sym("var"), hitU], acc), adds);
      } else {
        const iv = xaAirBlkInsts(al_vec_ref(blocks, b));
        const ni = al_len(iv);
        const fw = xaAirUiv2FixwordSrc(av, b, valtbl, blocks, idom);
        const vb = (
          (fw === null)
            ? (al_eq(xaAirVOpTag(a), sym("var")) ? xaAirUivFindVbits(iv, 0n, ni, av) : null)
            : fw
        );
        const hs = ((vb === null) ? null : xaAirUiv2FindSar3(iv, 0n, ni, vb));
        if ((!(hs === null))) {
          return xaAirUiv2RwEa(tail(ea), al_wrap((j + 1n)), b, selPos, selNm, valtbl, blocks, idom, tid, cons([sym("var"), hs], acc), adds);
        } else if ((!(vb === null))) {
          const fr = xaAirOptFreshVar("uiv2e_", tid, valtbl);
          const un = head(fr);
          const i1 = xaAirMkInst([[un, "i64"]], "l.sar", [[sym("var"), vb], [sym("imm-i"), 3n]], null, null, null);
          return xaAirUiv2RwEa(tail(ea), al_wrap((j + 1n)), b, selPos, selNm, valtbl, blocks, idom, tail(fr), cons([sym("var"), un], acc), cons(i1, adds));
        } else {
          const fr1 = xaAirOptFreshVar("uiv2b_", tid, valtbl);
          const bn = head(fr1);
          const fr2 = xaAirOptFreshVar("uiv2e_", tail(fr1), valtbl);
          const un = head(fr2);
          const i1 = xaAirMkInst([[bn, "i64"]], "l.val.bits", [a], null, null, null);
          const i2 = xaAirMkInst([[un, "i64"]], "l.sar", [[sym("var"), bn], [sym("imm-i"), 3n]], null, null, null);
          return xaAirUiv2RwEa(tail(ea), al_wrap((j + 1n)), b, selPos, selNm, valtbl, blocks, idom, tail(fr2), cons([sym("var"), un], acc), cons(i2, cons(i1, adds)));
        }
      }
    }
  }
}

/**
 * Rewrite header params, prepend `l.shl`, drop `(l.val.bits p)` into `subst`, materialize `val` re-tags ONLY inside
 * exit/cold blocks that actually use `p` directly (never in the hot loop header!), and hoist invariant `l.val.bits(fix)` in `H`.
 */
// local
function xaAirUiv2ApplyHdr(fn: unknown, blocks: readonly unknown[], hbid: bigint, hname: unknown, bodyKs: unknown, sel: unknown, valtbl: unknown, idom: unknown, f60M: unknown): unknown {
  const nb = al_len(blocks);
  const sm = xaAirUiv2BuildSel(sel, new Map(), new Map(), new Map(), null, f60M);
  const selPos = nth(0n, sm);
  const selNm = nth(1n, sm);
  const shlByP = nth(2n, sm);
  const prep = nth(3n, sm);
  const f601 = nth(4n, sm);
  const er = xaAirUiv2RwEdges(blocks, 0n, nb, hname, selPos, selNm, valtbl, idom, 0n, new Map(), new Map());
  const addM0 = nth(0n, er);
  const tmM = nth(1n, er);
  const tid0 = nth(2n, er);
  const preB = (idom.get(hbid) ?? null);
  const hiv = xaAirBlkInsts(al_vec_ref(blocks, hbid));
  const hr = (
    ((!(bodyKs === null)) && (!(preB === null)) && (!(preB === hbid)))
      ? xaAirUiv2HoistInvFix(hiv, 0n, al_len(hiv), preB, hbid, valtbl, idom, shlByP, tid0, null, new Map(), new Map())
      : [null, new Map(), new Map(), tid0]
  );
  const addM = (
    (nth(0n, hr) === null)
      ? addM0
      : mapPut(addM0, preB, xaAppendFast((addM0.get(preB) ?? null), reverse(nth(0n, hr))))
  );
  const br = xaAirUiv2RwBlks(blocks, 0n, nb, hbid, selPos, selNm, shlByP, prep, addM, tmM, valtbl, nth(3n, hr), nth(1n, hr), null);
  const bv0 = head(br);
  const sub = tail(br);
  const bv = ((al_len(sub) === 0n) ? bv0 : xaAirOptApplySubstBlks(bv0, 0n, nb, sub, null));
  return cons(xaAirOptRebuildFnBi(fn, bv, xaAirFnBlkidx(fn)), f601);
}

/** Hoists loop-invariant `(l.val.bits q)` (`q` a dominating `val (fix)`) from `H` to `pre-b` for cmp untagging. */
// local
function xaAirUiv2HoistInvFix(iv: readonly unknown[], i: bigint, n: bigint, preB: bigint, hbid: bigint, valtbl: unknown, idom: unknown, shlByP: unknown, tid: bigint, adds: unknown, sub: unknown, qseen: unknown): unknown {
  if ((i >= n)) {
    return [adds, sub, qseen, tid];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const ok = (
      al_equal(op, "l.val.bits") &&
      (
        pairp(ds) &&
        (
          al_bool((tail(ds) === null)) &&
          (
            pairp(as) &&
            (
              al_bool((tail(as) === null)) &&
              (al_eq(xaAirVOpTag(head(as)), sym("var")) && al_bool((!shlByP.has(xaAirVOpArg1(head(as))))))
            )
          )
        )
      )
    );
    if ((!al_truthy(ok))) {
      return xaAirUiv2HoistInvFix(iv, al_wrap((i + 1n)), n, preB, hbid, valtbl, idom, shlByP, tid, adds, sub, qseen);
    } else {
      const qn = xaAirVOpArg1(head(as));
      const dn = xaAirVDstName(head(ds));
      const prev = (qseen.get(qn) ?? null);
      if ((!(prev === null))) {
        return xaAirUiv2HoistInvFix(iv, al_wrap((i + 1n)), n, preB, hbid, valtbl, idom, shlByP, tid, adds, mapPut(sub, dn, [sym("var"), prev]), qseen);
      } else {
        const qfs = xaAirVValFacts(qn, valtbl);
        const qe = xaAirVValEntry(qn, valtbl);
        const qdef = (pairp(qe) ? nth(3n, qe) : null);
        const inv = (
          al_truthy(xaAirVHasFactP(qfs, "fix"))
            ? (numberp(qdef) ? ((!(qdef === hbid)) ? xaAirVDomP(qdef, preB, idom) : null) : null)
            : null
        );
        if ((!al_truthy(inv))) {
          return xaAirUiv2HoistInvFix(iv, al_wrap((i + 1n)), n, preB, hbid, valtbl, idom, shlByP, tid, adds, sub, qseen);
        } else {
          const f1 = xaAirOptFreshVar("uiv2ib_", tid, valtbl);
          const bn = head(f1);
          const f2 = xaAirOptFreshVar("uiv2iu_", tail(f1), valtbl);
          const un = head(f2);
          const f3 = xaAirOptFreshVar("uiv2is_", tail(f2), valtbl);
          const sn = head(f3);
          const i1 = xaAirMkInst([[bn, "i64"]], "l.val.bits", [[sym("var"), qn]], null, null, null);
          const i2 = xaAirMkInst([[un, "i64"]], "l.sar", [[sym("var"), bn], [sym("imm-i"), 3n]], null, null, null);
          const i3 = xaAirMkInst([[sn, "i64"]], "l.shl", [[sym("var"), un], [sym("imm-i"), 3n]], null, null, null);
          return xaAirUiv2HoistInvFix(iv, al_wrap((i + 1n)), n, preB, hbid, valtbl, idom, shlByP, tail(f3), cons(i3, cons(i2, cons(i1, adds))), mapPut(sub, dn, [sym("var"), sn]), mapPut(qseen, qn, sn));
        }
      }
    }
  }
}

/** Builds parameter-rewrite tables, header `l.shl` pre-instructions, and proven `fit60` seeds for `sel`. */
// local
function xaAirUiv2BuildSel(sel: unknown, posM: unknown, nmM: unknown, shlM: unknown, prep: unknown, f60M: unknown): unknown {
  if ((sel === null)) {
    return [posM, nmM, shlM, reverse(prep), f60M];
  } else {
    const it = head(sel);
    const pos = nth(0n, it);
    const pn = nth(1n, it);
    const is60 = nth(3n, it);
    const un = ("uiv2_" + pn);
    const sn = ("uiv2s_" + pn);
    const i1 = xaAirMkInst([[sn, "i64"]], "l.shl", [[sym("var"), un], [sym("imm-i"), 3n]], null, null, null);
    return xaAirUiv2BuildSel(tail(sel), mapPut(posM, pos, cons(pn, un)), mapPut(nmM, pn, un), mapPut(shlM, pn, sn), cons(i1, prep), (al_truthy(is60) ? mapPut(f60M, un, true) : f60M));
  }
}

/** Replaces selected `val (fix)` parameters in header parameter list `ps` with unboxed `i64` params. */
// local
function xaAirUiv2RwPs(ps: unknown, j: bigint, selPos: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const sp = (selPos.get(j) ?? null);
    return xaAirUiv2RwPs(tail(ps), al_wrap((j + 1n)), selPos, cons(((sp === null) ? head(ps) : [tail(sp), "i64", null]), acc));
  }
}

/** Insert `adds` at end of `insts`, keeping any trailing `b1` compare at the very end for x86-64 `cmp; jcc` fusion. */
// local
function xaAirUiv2AppendAdds(insts: unknown, adds: unknown): unknown {
  if (((adds === null) || (insts === null))) {
    return xaAppendFast(insts, adds);
  } else {
    const rev = reverse(insts);
    const last = head(rev);
    const ds = xaAirInstDsts(last);
    if ((pairp(ds) && (tail(ds) === null) && al_equal(al_str(xaAirVDstType(head(ds))), "b1"))) {
      return xaAppendFast(reverse(tail(rev)), xaAppendFast(adds, [last]));
    } else {
      return xaAppendFast(insts, adds);
    }
  }
}

/** Materialize `(l.fix.word (l.shl uiv2_p 3))` locally at the top of an exit/cold block `b` for each unboxed `p` used there. */
// local
function xaAirUiv2BlkMat(pks: unknown, selNm: unknown, insts: unknown, tm: unknown, valtbl: unknown, tid: bigint, prep: unknown, lsub: unknown): unknown {
  if ((pks === null)) {
    return [reverse(prep), lsub, tid];
  } else {
    const pn = head(pks);
    const used = al_or(
      xaAirUiv2IlistHasP(insts, pn),
      () => ((!(tm === null)) ? xaAirUiv2OpsHasP(xaAirTermArgs(tm), pn) : null)
    );
    if ((!al_truthy(used))) {
      return xaAirUiv2BlkMat(tail(pks), selNm, insts, tm, valtbl, tid, prep, lsub);
    } else {
      const un = (selNm.get(pn) ?? null);
      const f1 = xaAirOptFreshVar("uiv2xs_", tid, valtbl);
      const sn = head(f1);
      const f2 = xaAirOptFreshVar("uiv2xv_", tail(f1), valtbl);
      const vn = head(f2);
      const i1 = xaAirMkInst([[sn, "i64"]], "l.shl", [[sym("var"), un], [sym("imm-i"), 3n]], null, null, null);
      const i2 = xaAirMkInst([[vn, "val"]], "l.fix.word", [[sym("var"), sn]], null, null, [["tag0", true]]);
      return xaAirUiv2BlkMat(tail(pks), selNm, insts, tm, valtbl, tail(f2), cons(i2, cons(i1, prep)), mapPut(lsub, pn, [sym("var"), vn]));
    }
  }
}

/** Returns true when any instruction in list `insts` references SSA variable `v`. */
// local
function xaAirUiv2IlistHasP(insts: unknown, v: unknown): unknown {
  if ((insts === null)) {
    return null;
  } else if (al_truthy(xaAirUiv2OpsHasP(xaAirInstArgs(head(insts)), v))) {
    return true;
  } else {
    return xaAirUiv2IlistHasP(tail(insts), v);
  }
}

/** Applies local substitution map `lsub` to every instruction in list `insts`. */
// local
function xaAirUiv2SubstIlist(insts: unknown, lsub: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return reverse(acc);
  } else {
    return xaAirUiv2SubstIlist(tail(insts), lsub, cons(xaAirOptSubstInst(head(insts), lsub), acc));
  }
}

/** Rewrites all blocks with unboxed header params, stripped `l.val.bits`, edge adds, and exit re-tags. */
// local
function xaAirUiv2RwBlks(blocks: readonly unknown[], b: bigint, nb: bigint, hbid: bigint, selPos: unknown, selNm: unknown, shlByP: unknown, prep: unknown, addM: unknown, tmM: unknown, valtbl: unknown, tid: bigint, sub: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return cons(xaAirListToVec(reverse(acc)), sub);
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const ir = xaAirUiv2StripVbits(iv, 0n, al_len(iv), shlByP, sub, null);
    const insts0 = head(ir);
    const sub1 = tail(ir);
    const ntm0 = (tmM.has(b) ? (tmM.get(b) ?? null) : xaAirBlkTerm(blk));
    const mr = xaAirUiv2BlkMat(mapKeys(selNm), selNm, insts0, ntm0, valtbl, tid, null, new Map());
    const mprep = nth(0n, mr);
    const lsub = nth(1n, mr);
    const tid1 = nth(2n, mr);
    const insts0b = (
      (al_len(lsub) === 0n)
        ? insts0
        : xaAirR1PrependList(mprep, xaAirUiv2SubstIlist(insts0, lsub, null))
    );
    const ntm = ((al_len(lsub) === 0n) ? ntm0 : xaAirOptSubstTerm(ntm0, lsub));
    const insts1 = ((b === hbid) ? xaAirR1PrependList(prep, insts0b) : insts0b);
    const adds = (addM.get(b) ?? null);
    const insts2 = ((adds === null) ? insts1 : xaAirUiv2AppendAdds(insts1, adds));
    const nbp = ((b === hbid) ? xaAirUiv2RwPs(xaAirBlkParams(blk), 0n, selPos, null) : xaAirBlkParams(blk));
    return xaAirUiv2RwBlks(blocks, al_wrap((b + 1n)), nb, hbid, selPos, selNm, shlByP, prep, addM, tmM, valtbl, tid1, sub1, cons(xaAirMkBlk(b, xaAirBlkName(blk), nbp, xaAirListToVec(insts2), ntm, xaAirBlkAttrs(blk)), acc));
  }
}

/** Drops `(l.val.bits p)` instructions for unboxed params and records their replacements in `sub`. */
// local
function xaAirUiv2StripVbits(iv: readonly unknown[], i: bigint, n: bigint, shlByP: unknown, sub: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return cons(reverse(acc), sub);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const dn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    const hit = (
      (al_equal(op, "l.val.bits") &&
        (!(dn === null)) &&
        pairp(as) &&
        (tail(as) === null) &&
        al_eq(xaAirVOpTag(head(as)), sym("var")))
        ? (shlByP.get(xaAirVOpArg1(head(as))) ?? null)
        : null
    );
    if ((!(hit === null))) {
      return xaAirUiv2StripVbits(iv, al_wrap((i + 1n)), n, shlByP, mapPut(sub, dn, [sym("var"), hit]), acc);
    } else if (((!(dn === null)) && sub.has(dn))) {
      return xaAirUiv2StripVbits(iv, al_wrap((i + 1n)), n, shlByP, sub, acc);
    } else {
      return xaAirUiv2StripVbits(iv, al_wrap((i + 1n)), n, shlByP, sub, cons(ins, acc));
    }
  }
}

/**
 * Check whether a non-loop join block param `p` (`val`) has ALL incoming edges from `(l.fix.word w)` dominating each pred
 * and ALL uses across `fn` strictly `(l.val.bits p)` (proving `p` is `fix` even when `bw` omitted `(facts fix)`).
 */
// local
function xaAirUiv2JoinEdsFwP(eds: unknown, blocks: unknown, valtbl: unknown, idom: unknown): unknown {
  if ((eds === null)) {
    return true;
  } else if ((!(al_eq(xaAirVOpTag(tail(head(eds))), sym("var"))))) {
    return null;
  } else if ((xaAirUiv2FixwordSrc(xaAirVOpArg1(tail(head(eds))), head(head(eds)), valtbl, blocks, idom) === null)) {
    return null;
  } else {
    return xaAirUiv2JoinEdsFwP(tail(eds), blocks, valtbl, idom);
  }
}

/** Picks non-loop `val` join parameters fed strictly by `l.fix.word` and consumed strictly by `l.val.bits`. */
// local
function xaAirUiv2PickJoin(ps: unknown, j: bigint, jbid: bigint, jname: unknown, allKs: unknown, blocks: unknown, nb: unknown, valtbl: unknown, idom: unknown, frefs: unknown, incM: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const ok0 = (
      al_equal(al_str(xaAirVParamType(p)), "val") &&
      (
        al_bool((!frefs.has(pn))) &&
        (al_bool((!(valtbl.has(("uiv2_" + pn))))) && al_bool((!(valtbl.has(("uiv2s_" + pn))))))
      )
    );
    const eds = (al_truthy(ok0) ? xaAirSroaIncPos((incM.get(jname) ?? null), j, null) : null);
    const ok1 = (
      al_truthy(ok0)
        ? (pairp(eds) ? (pairp(tail(eds)) ? xaAirUiv2JoinEdsFwP(eds, blocks, valtbl, idom) : null) : null)
        : null
    );
    const ur = (
      al_truthy(ok1)
        ? xaAirUiv2ChkUses(pn, jbid, jname, j, new Map(), blocks, 0n, nb, new Map(), null, null)
        : null
    );
    const ok2 = (pairp(ur) ? (al_truthy(head(ur)) ? al_bool((!al_truthy(tail(ur)))) : null) : null);
    return xaAirUiv2PickJoin(tail(ps), al_wrap((j + 1n)), jbid, jname, allKs, blocks, nb, valtbl, idom, frefs, incM, (al_truthy(ok2) ? cons([j, pn, null, null], acc) : acc));
  }
}

/** True when any non-cold block in `bks` contains a GC-capable call (skip `uiv2` when a hot call forces raw-`i64` spills). */
// local
function xaAirUiv2BodyHotGcP(bks: unknown, blocks: readonly unknown[]): unknown {
  if ((bks === null)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, head(bks));
    const ba = xaAirBlkAttrs(blk);
    const cold = al_or(xaAirVHasAttrP(ba, "cold"), () => xaAirVHasAttrP(ba, "pwf-cold"));
    const iv = xaAirBlkInsts(blk);
    if (((!al_truthy(cold)) && al_truthy(xaAirUiv2IvGcP(iv, 0n, al_len(iv))))) {
      return true;
    } else {
      return xaAirUiv2BodyHotGcP(tail(bks), blocks);
    }
  }
}

/** Scans one block's instructions for any GC-capable call (`call`, `call.u`, `call.clo`, or GC `call.rt`; excludes `nogc` and `rt_w1d_vec_writable`). */
// local
function xaAirUiv2IvGcP(iv: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const isCall = (
      al_equal(op, "call") ||
      (al_equal(op, "call.u") || (al_equal(op, "call.clo") || al_equal(op, "call.rt")))
    );
    const nogcRt = (
      al_equal(op, "call.rt")
        ? al_or(
          xaAirOptLDpNogcCallP(op, xaAirInstAttrs(ins)),
          () => (
            pairp(as) &&
            (
              al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
              al_equal(al_str(xaAirVOpArg1(head(as))), "rt_w1d_vec_writable")
            )
          )
        )
        : null
    );
    if ((al_truthy(isCall) && (!al_truthy(nogcRt)))) {
      return true;
    } else {
      return xaAirUiv2IvGcP(iv, al_wrap((i + 1n)), n);
    }
  }
}

/** Iterates `xa-air-uiv2-pick-params` to a fixpoint so partner-slot chains (p0 -> p1 -> p2) close cleanly. */
// local
function xaAirUiv2PickFix(bps: unknown, h: bigint, bn: unknown, bodySet: unknown, allKs: unknown, blocks: unknown, nb: bigint, valtbl: unknown, frefs: unknown, cm: unknown, onlyPos: bigint, incM: unknown): unknown {
  if ((al_len(cm) === 0n)) {
    return null;
  } else {
    const sel = xaAirUiv2FilterPos(xaAirUiv2PickParams(bps, 0n, h, bn, bodySet, allKs, blocks, nb, valtbl, frefs, cm, incM, null), onlyPos);
    const cm1 = xaAirUiv2SelPosSet(sel, new Map());
    if (((sel === null) || (al_len(cm1) === al_len(cm)))) {
      return sel;
    } else {
      return xaAirUiv2PickFix(bps, h, bn, bodySet, allKs, blocks, nb, valtbl, frefs, cm1, onlyPos, incM);
    }
  }
}

/** Finds the first eligible loop header or fixnum join block in `rpo` and unboxes its selected params. */
// local
function xaAirUiv2TryRpo(fn: unknown, rpo: unknown, allKs: unknown, blocks: readonly unknown[], predsM: unknown, idom: unknown, beM: unknown, valtbl: unknown, frefs: unknown, instTgts: unknown, onlyPos: bigint, f60M: unknown, incM: unknown): unknown {
  if ((rpo === null)) {
    return null;
  } else {
    const h = head(rpo);
    const blk = al_vec_ref(blocks, h);
    const bn = al_str(xaAirBlkName(blk));
    const bes = (beM.get(h) ?? null);
    const bps = xaAirBlkParams(blk);
    const isHdr = (
      (h > 0n)
        ? (
          pairp(bes)
            ? (
              pairp(bps)
                ? (
                  al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "loop-header"))
                    ? (
                      al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))) &&
                      al_bool((!instTgts.has(bn)))
                    )
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    const isJoin = (
      al_bool((!al_truthy(isHdr))) &&
      (
        al_bool((onlyPos < 0n)) &&
        (
          al_bool((h > 0n)) &&
          (
            al_bool((bes === null)) &&
            (
              pairp(bps) &&
              (
                al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))) &&
                al_bool((!instTgts.has(bn)))
              )
            )
          )
        )
      )
    );
    if (al_truthy(isHdr)) {
      const bodySet = xaAirCsLoopBfs(bes, h, predsM, mapPut(new Map(), h, true));
      const bodyKs = mapKeys(bodySet);
      const hotGc = xaAirUiv2BodyHotGcP(bodyKs, blocks);
      const cm0 = (al_truthy(hotGc) ? new Map() : ((onlyPos >= 0n) ? mapPut(new Map(), onlyPos, true) : xaAirUiv2CandPos(bps, 0n, frefs, valtbl, new Map())));
      const sel = xaAirUiv2PickFix(bps, h, bn, bodySet, allKs, blocks, al_len(blocks), valtbl, frefs, cm0, onlyPos, incM);
      if ((sel === null)) {
        return xaAirUiv2TryRpo(fn, tail(rpo), allKs, blocks, predsM, idom, beM, valtbl, frefs, instTgts, onlyPos, f60M, incM);
      } else {
        return xaAirUiv2ApplyHdr(fn, blocks, h, bn, bodyKs, sel, valtbl, idom, f60M);
      }
    } else if (al_truthy(isJoin)) {
      const sel = xaAirUiv2PickJoin(bps, 0n, h, bn, allKs, blocks, al_len(blocks), valtbl, idom, frefs, incM, null);
      if ((sel === null)) {
        return xaAirUiv2TryRpo(fn, tail(rpo), allKs, blocks, predsM, idom, beM, valtbl, frefs, instTgts, onlyPos, f60M, incM);
      } else {
        return xaAirUiv2ApplyHdr(fn, blocks, h, bn, null, sel, valtbl, idom, f60M);
      }
    } else {
      return xaAirUiv2TryRpo(fn, tail(rpo), allKs, blocks, predsM, idom, beM, valtbl, frefs, instTgts, onlyPos, f60M, incM);
    }
  }
}

/** Filters selected parameter list `sel` to a single slot `only-pos` when non-negative. */
// local
function xaAirUiv2FilterPos(sel: unknown, onlyPos: bigint): unknown {
  if ((onlyPos < 0n)) {
    return sel;
  } else if ((sel === null)) {
    return null;
  } else if ((nth(0n, head(sel)) === onlyPos)) {
    return [head(sel)];
  } else {
    return xaAirUiv2FilterPos(tail(sel), onlyPos);
  }
}

/** Builds a slot-index set from selected parameter tuples `sel`. */
// local
function xaAirUiv2SelPosSet(sel: unknown, m: unknown): unknown {
  if ((sel === null)) {
    return m;
  } else {
    return xaAirUiv2SelPosSet(tail(sel), mapPut(m, nth(0n, head(sel)), true));
  }
}

/** Runs up to `rem` unboxing rounds across eligible loop headers and fixnum joins, accumulating `f60-m`. */
// local
function xaAirUiv2Rounds(fn: unknown, rem: bigint, onlyPos: bigint, f60M: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  if (((rem <= 0n) ||
    (nb < 3n) ||
    (!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) {
    return cons(fn, f60M);
  } else {
    const blkidx = xaAirFnBlkidx(fn);
    const pri = xaAirOptBlksPri(blocks, blkidx);
    const predsM = nth(0n, pri);
    const rpo = nth(1n, pri);
    const idom = nth(2n, pri);
    if (al_truthy(xaAirOptRpoHasHcaseP(rpo, blocks))) {
      return cons(fn, f60M);
    } else {
      const beM = xaAirCsBackEdges(rpo, blocks, blkidx, idom, new Map());
      const frefs = xaAirUivFactRefs(fn, blocks, 0n, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), new Map()));
      const it = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
      const incM = xaAirSroaIncSrc(blocks, 0n, nb, new Map());
      const hit = xaAirUiv2TryRpo(fn, rpo, rpo, blocks, predsM, idom, beM, xaAirFnValtbl(fn), frefs, it, onlyPos, f60M, incM);
      if ((hit === null)) {
        return cons(fn, f60M);
      } else {
        return xaAirUiv2Rounds(head(hit), al_wrap((rem - 1n)), onlyPos, tail(hit));
      }
    }
  }
}

/** Generalized `-O2` `val (fix)` loop-header + fixnum-join unboxing returning `(new-fn . f60-seed)`. */
export function xaAirOptUiv2FnEx(fn: unknown): unknown {
  return xaAirUiv2Rounds(fn, 10n, -1n, new Map());
}

/** Unboxes a single `val (fix)` loop-header parameter slot `pos`, returning `(new-fn . f60-seed)`. */
export function xaAirOptUiv2OneFnEx(fn: unknown, pos: bigint, f60M: unknown): unknown {
  return xaAirUiv2Rounds(fn, 1n, pos, f60M);
}

