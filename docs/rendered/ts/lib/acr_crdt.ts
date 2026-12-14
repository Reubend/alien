// [Alien pure view (ts) | 107 fns, 8 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

export namespace acr_crdt {
  // export: gcounter, pncounter, lwwregister, orset, mventry, mvregister, crdtval, crdtgcounter, crdtpncounter, crdtlww, crdtorset, crdtmvreg, gcounter-new, gcounter-inc, gcounter-value, gcounter-merge, gcounter-encode, gcounter-decode, pncounter-new, pncounter-inc, pncounter-dec, pncounter-value, pncounter-merge, pncounter-encode, pncounter-decode, lww-new, lww-set, lww-get, lww-ts, lww-replica, lww-merge, lww-encode, lww-decode, orset-new, orset-add, orset-remove, orset-contains, orset-elements, orset-merge, orset-encode, orset-decode, mvreg-new, mvreg-set, mvreg-get, mvreg-merge, mvreg-encode, mvreg-decode, crdt-tag-rank, crdt-same-variant, crdt-merge, crdt-encode, crdt-decode, crdt-fx-cap, crdt-mv-max-entries

  /** Grow-only counter mapping replica id to its non-negative local count. */
  export interface GCounter {
    readonly counts: ReadonlyMap<string, bigint>;
  }

  /** Positive-negative counter represented as a pair of grow-only counters. */
  export interface PNCounter {
    readonly pos: GCounter;
    readonly neg: GCounter;
  }

  /** Last-write-wins register carrying a string value, timestamp, and replica id. */
  export interface LWWRegister {
    readonly val: string;
    readonly ts: bigint;
    readonly replica: string;
  }

  /** Observed-remove add-wins set: per-element dot sets, tombstoned dots, and per-replica dot clocks. */
  export interface ORSet {
    readonly adds: ReadonlyMap<string, ReadonlyMap<string, boolean>>;
    readonly tombstones: ReadonlyMap<string, boolean>;
    readonly clocks: ReadonlyMap<string, bigint>;
  }

  /** Single causally-tagged value entry inside a multi-value register. */
  export interface MVEntry {
    readonly vc: ReadonlyMap<string, bigint>;
    readonly val: string;
  }

  /** Multi-value register holding all mutually concurrent (vector-clock, value) entries. */
  export interface MVRegister {
    readonly entries: readonly MVEntry[];
  }

  /** Tagged CRDT envelope for uniform wire transport and SWIM anti-entropy gossip. */
  export type CrdtVal = { tag: "CrdtGCounter"; gc: GCounter } | { tag: "CrdtPNCounter"; pn: PNCounter } | { tag: "CrdtLWW"; reg: LWWRegister } | { tag: "CrdtORSet"; os: ORSet } | { tag: "CrdtMVReg"; mv: MVRegister };
  export function CrdtGCounter(gc: GCounter): CrdtVal { return { tag: "CrdtGCounter", gc }; }
  export function CrdtPNCounter(pn: PNCounter): CrdtVal { return { tag: "CrdtPNCounter", pn }; }
  export function CrdtLWW(reg: LWWRegister): CrdtVal { return { tag: "CrdtLWW", reg }; }
  export function CrdtORSet(os: ORSet): CrdtVal { return { tag: "CrdtORSet", os }; }
  export function CrdtMVReg(mv: MVRegister): CrdtVal { return { tag: "CrdtMVReg", mv }; }

  /** Compare two strings bytewise starting at index i; returns t iff a < b. */
  // local
  function strLtAt(a: string, b: string, i: bigint, la: bigint, lb: bigint): boolean {
    if (((i === la) && (i === lb))) {
      return null;
    } else if ((i === la)) {
      return true;
    } else if ((i === lb)) {
      return null;
    } else {
      const ba = al_at(a, i);
      const bb = al_at(b, i);
      if ((ba < bb)) {
        return true;
      } else if ((ba > bb)) {
        return null;
      } else {
        return strLtAt(a, b, al_wrap((i + 1n)), la, lb);
      }
    }
  }

  /** Strict lexicographic bytewise less-than on strings. */
  // local
  function strLt(a: string, b: string): boolean {
    return strLtAt(a, b, 0n, al_len(a), al_len(b));
  }

  /** Return the maximum of two fixnums. */
  // local
  function fxMax(a: bigint, b: bigint): bigint {
    if ((a > b)) {
      return a;
    } else {
      return b;
    }
  }

  /** Largest non-negative 61-bit fixnum: every counter, clock, seq and wire integer is bounded by it. */
  export function crdtFxCap(): bigint {
    return 1152921504606846975n;
  }

  /** Maximum number of concurrent MV-Register entries admitted from the wire (bounds quadratic merge work). */
  export function crdtMvMaxEntries(): bigint {
    return 1024n;
  }

  /** Maximum total vector-clock components across all entries of one wire MV-Register (bounds O(N^2 * K) DoS). */
  // local
  function crdtMvMaxVcEntries(): bigint {
    return 65536n;
  }

  /** Saturating addition of two non-negative fixnums, clamped at crdt-fx-cap instead of wrapping negative. */
  // local
  function satAdd(a: bigint, b: bigint): bigint {
    if ((b > al_wrap((crdtFxCap() - a)))) {
      return crdtFxCap();
    } else {
      return al_wrap((a + b));
    }
  }

  /** Reverse-append a list of strings onto a tail list. */
  // local
  function revAppendStr(xs: readonly string[], tail_2: readonly string[]): readonly string[] {
    if ((xs === null)) {
      return tail_2;
    } else {
      return revAppendStr(tail(xs), cons(head(xs), tail_2));
    }
  }

  /** Merge two ascending lists of strings in O(n) time and O(1) stack. */
  // local
  function mergeStrLists(a: readonly string[], b: readonly string[], acc: readonly string[]): readonly string[] {
    if ((a === null)) {
      return revAppendStr(acc, b);
    } else if ((b === null)) {
      return revAppendStr(acc, a);
    } else if (al_truthy(strLt(head(b), head(a)))) {
      return mergeStrLists(a, tail(b), cons(head(b), acc));
    } else {
      return mergeStrLists(tail(a), b, cons(head(a), acc));
    }
  }

  /** Wrap each string in a singleton run for bottom-up merge sort. */
  // local
  function msortStrInit(xs: readonly string[], acc: readonly (readonly string[])[]): readonly (readonly string[])[] {
    if ((xs === null)) {
      return acc;
    } else {
      return msortStrInit(tail(xs), cons([head(xs)], acc));
    }
  }

  /** Perform one pairwise merge pass over sorted string runs. */
  // local
  function msortStrPass(runs: readonly (readonly string[])[], acc: readonly (readonly string[])[]): readonly (readonly string[])[] {
    if ((runs === null)) {
      return acc;
    } else if ((tail(runs) === null)) {
      return cons(head(runs), acc);
    } else {
      return msortStrPass(tail(tail(runs)), cons(mergeStrLists(head(runs), head(tail(runs)), null), acc));
    }
  }

  /** Repeatedly merge string runs until a single sorted list remains. */
  // local
  function msortStrAll(runs: readonly (readonly string[])[]): readonly string[] {
    if ((runs === null)) {
      return null;
    } else if ((tail(runs) === null)) {
      return head(runs);
    } else {
      return msortStrAll(msortStrPass(runs, null));
    }
  }

  /** Sort a list of strings in ascending bytewise order. */
  // local
  function sortStrings(xs: readonly string[]): readonly string[] {
    return msortStrAll(msortStrInit(xs, null));
  }

  /** Join a reversed list of string chunks into one string in O(N) total time via bytes-concat. */
  // local
  function joinChunks(chunks: readonly string[], acc: string): string {
    if ((al_len(acc) === 0n)) {
      return bytesConcat(reverse(chunks));
    } else {
      return bytesConcat(reverse(cons(acc, chunks)));
    }
  }

  /** Pointwise maximum merge of keys from ks in src into dst (keeping only positive entries). */
  // local
  function mergeI64MapKeys(ks: readonly string[], src: ReadonlyMap<string, bigint>, dst: ReadonlyMap<string, bigint>): ReadonlyMap<string, bigint> {
    if ((ks === null)) {
      return dst;
    } else {
      const k = head(ks);
      const sv = al_map_get_or(src, k, 0n);
      const dv = al_map_get_or(dst, k, 0n);
      const mv = fxMax(sv, dv);
      return mergeI64MapKeys(tail(ks), src, ((mv > 0n) ? mapPut(dst, k, mv) : dst));
    }
  }

  /** Pointwise maximum of two non-negative (map str i64) maps. */
  // local
  function mergeI64Maps(a: ReadonlyMap<string, bigint>, b: ReadonlyMap<string, bigint>): ReadonlyMap<string, bigint> {
    return mergeI64MapKeys(mapKeys(b), b, mergeI64MapKeys(mapKeys(a), a, new Map()));
  }

  /** Union keys ks into a (map str bool) set. */
  // local
  function unionBoolKeys(ks: readonly string[], dst: ReadonlyMap<string, boolean>): ReadonlyMap<string, boolean> {
    if ((ks === null)) {
      return dst;
    } else {
      return unionBoolKeys(tail(ks), mapPut(dst, head(ks), true));
    }
  }

  /** Union two (map str bool) sets. */
  // local
  function unionBoolMaps(a: ReadonlyMap<string, boolean>, b: ReadonlyMap<string, boolean>): ReadonlyMap<string, boolean> {
    return unionBoolKeys(mapKeys(b), unionBoolKeys(mapKeys(a), new Map()));
  }

  /** Create an empty grow-only counter with zero count for all replicas. */
  export function gcounterNew(): GCounter {
    return makeGcounter(new Map());
  }

  /** Increment replica's counter slot by delta, saturating at crdt-fx-cap (non-positive deltas are ignored). */
  export function gcounterInc(gc: GCounter, replica: string, delta: bigint): GCounter {
    if ((delta <= 0n)) {
      return gc;
    } else {
      const m = gcounterCounts(gc);
      const cur = al_map_get_or(m, replica, 0n);
      return makeGcounter(mapPut(m, replica, satAdd(cur, delta)));
    }
  }

  /** Saturating sum of all values in a counter map over its key list. */
  // local
  function sumCountsLoop(ks: readonly string[], m: ReadonlyMap<string, bigint>, acc: bigint): bigint {
    if ((ks === null)) {
      return acc;
    } else {
      return sumCountsLoop(tail(ks), m, satAdd(acc, al_map_get_or(m, head(ks), 0n)));
    }
  }

  /** Return the total value of a grow-only counter across all replicas (saturating at crdt-fx-cap). */
  export function gcounterValue(gc: GCounter): bigint {
    const m = gcounterCounts(gc);
    return sumCountsLoop(mapKeys(m), m, 0n);
  }

  /** Semilattice join of two grow-only counters via pointwise maximum. */
  export function gcounterMerge(a: GCounter, b: GCounter): GCounter {
    return makeGcounter(mergeI64Maps(gcounterCounts(a), gcounterCounts(b)));
  }

  /** Create an empty positive-negative counter with value 0. */
  export function pncounterNew(): PNCounter {
    return makePncounter(gcounterNew(), gcounterNew());
  }

  /** Increment replica's positive counter by delta (non-positive deltas are ignored). */
  export function pncounterInc(pn: PNCounter, replica: string, delta: bigint): PNCounter {
    return makePncounter(gcounterInc(pncounterPos(pn), replica, delta), pncounterNeg(pn));
  }

  /** Increment replica's negative counter by delta (non-positive deltas are ignored). */
  export function pncounterDec(pn: PNCounter, replica: string, delta: bigint): PNCounter {
    return makePncounter(pncounterPos(pn), gcounterInc(pncounterNeg(pn), replica, delta));
  }

  /** Return the signed net value (pos - neg) of a PN-Counter. */
  export function pncounterValue(pn: PNCounter): bigint {
    return al_wrap((gcounterValue(pncounterPos(pn)) - gcounterValue(pncounterNeg(pn))));
  }

  /** Semilattice join of two PN-Counters by merging pos and neg G-Counters independently. */
  export function pncounterMerge(a: PNCounter, b: PNCounter): PNCounter {
    return makePncounter(
      gcounterMerge(pncounterPos(a), pncounterPos(b)),
      gcounterMerge(pncounterNeg(a), pncounterNeg(b))
    );
  }

  /** Create a new LWW-Register with initial value, timestamp, and replica id. */
  export function lwwNew(val: string, ts: bigint, replica: string): LWWRegister {
    return makeLwwregister(val, ts, replica);
  }

  /** Strict total order on LWWRegister: (ts, replica, val) lexicographically. */
  // local
  function lwwLt(a: LWWRegister, b: LWWRegister): boolean {
    const ta = lwwregisterTs(a);
    const tb = lwwregisterTs(b);
    if ((ta < tb)) {
      return true;
    } else if ((ta > tb)) {
      return null;
    } else {
      const ra = lwwregisterReplica(a);
      const rb = lwwregisterReplica(b);
      if (al_truthy(strLt(ra, rb))) {
        return true;
      } else if (al_truthy(strLt(rb, ra))) {
        return null;
      } else {
        return strLt(lwwregisterVal(a), lwwregisterVal(b));
      }
    }
  }

  /** Semilattice join of two LWW-Registers using deterministic (ts, replica, val) ordering. */
  export function lwwMerge(a: LWWRegister, b: LWWRegister): LWWRegister {
    if (al_truthy(lwwLt(a, b))) {
      return b;
    } else {
      return a;
    }
  }

  /** Monotonically update an LWW-Register by merging with a candidate (val, ts, replica) write. */
  export function lwwSet(reg: LWWRegister, val: string, ts: bigint, replica: string): LWWRegister {
    return lwwMerge(reg, makeLwwregister(val, ts, replica));
  }

  /** Read the current string value stored in an LWW-Register. */
  export function lwwGet(reg: LWWRegister): string {
    return lwwregisterVal(reg);
  }

  /** Read the winning timestamp stored in an LWW-Register. */
  export function lwwTs(reg: LWWRegister): bigint {
    return lwwregisterTs(reg);
  }

  /** Read the winning replica id stored in an LWW-Register. */
  export function lwwReplica(reg: LWWRegister): string {
    return lwwregisterReplica(reg);
  }

  /** Create an empty observed-remove set. */
  export function orsetNew(): ORSet {
    return makeOrset(new Map(), new Map(), new Map());
  }

  /** Format a collision-free length-prefixed dot tag "(replica, seq)". */
  // local
  function makeDot(replica: string, seq: bigint): string {
    return (al_str(al_len(replica)) + ":" + replica + ":" + al_str(seq));
  }

  /**
   * Add elem to the OR-Set from replica, minting a fresh (replica, clocks[replica] + 1) dot.
   * The decoder guarantees every dot is <= its replica clock, so the minted dot is fresh; a
   * replica whose clock reached crdt-fx-cap cannot mint and the state is returned unchanged.
   */
  export function orsetAdd(s: ORSet, replica: string, elem: string): ORSet {
    const clocks = orsetClocks(s);
    const curSeq = al_map_get_or(clocks, replica, 0n);
    if ((curSeq >= crdtFxCap())) {
      return s;
    } else {
      const nextSeq = al_wrap((1n + curSeq));
      const dot = makeDot(replica, nextSeq);
      const adds = orsetAdds(s);
      const curDots = al_map_get_or(adds, elem, new Map());
      const newDots = mapPut(curDots, dot, true);
      return makeOrset(mapPut(adds, elem, newDots), orsetTombstones(s), mapPut(clocks, replica, nextSeq));
    }
  }

  /** Remove elem from the OR-Set by tombstoning all currently observed dots of elem. */
  export function orsetRemove(s: ORSet, elem: string): ORSet {
    const adds = orsetAdds(s);
    if (adds.has(elem)) {
      const edots = (adds.get(elem) ?? null);
      const newTombs = unionBoolMaps(orsetTombstones(s), edots);
      return makeOrset(adds, newTombs, orsetClocks(s));
    } else {
      return s;
    }
  }

  /** Return t iff at least one dot in ds is absent from tombstones. */
  // local
  function anyLiveDot(ds: readonly string[], tombs: ReadonlyMap<string, boolean>): boolean {
    if ((ds === null)) {
      return null;
    } else if ((!tombs.has(head(ds)))) {
      return true;
    } else {
      return anyLiveDot(tail(ds), tombs);
    }
  }

  /** Return t iff elem is currently present (has at least one non-tombstoned dot). */
  export function orsetContains(s: ORSet, elem: string): boolean {
    const adds = orsetAdds(s);
    if (adds.has(elem)) {
      return anyLiveDot(mapKeys((adds.get(elem) ?? null)), orsetTombstones(s));
    } else {
      return null;
    }
  }

  /** Collect all elements in ks that have at least one live dot. */
  // local
  function collectLiveElems(ks: readonly string[], adds: ReadonlyMap<string, ReadonlyMap<string, boolean>>, tombs: ReadonlyMap<string, boolean>, acc: readonly string[]): readonly string[] {
    if ((ks === null)) {
      return acc;
    } else {
      const e = head(ks);
      const edots = (adds.get(e) ?? null);
      return collectLiveElems(tail(ks), adds, tombs, (al_truthy(anyLiveDot(mapKeys(edots), tombs)) ? cons(e, acc) : acc));
    }
  }

  /** Return the sorted list of all elements currently present in the OR-Set. */
  export function orsetElements(s: ORSet): readonly string[] {
    const adds = orsetAdds(s);
    return sortStrings(collectLiveElems(mapKeys(adds), adds, orsetTombstones(s), null));
  }

  /** Merge per-element dot sets from src into dst over keys ks. */
  // local
  function mergeAddsKeys(ks: readonly string[], src: ReadonlyMap<string, ReadonlyMap<string, boolean>>, dst: ReadonlyMap<string, ReadonlyMap<string, boolean>>): ReadonlyMap<string, ReadonlyMap<string, boolean>> {
    if ((ks === null)) {
      return dst;
    } else {
      const k = head(ks);
      const sdots = (src.get(k) ?? null);
      const ndots = (dst.has(k) ? unionBoolMaps((dst.get(k) ?? null), sdots) : unionBoolMaps(sdots, new Map()));
      return mergeAddsKeys(tail(ks), src, mapPut(dst, k, ndots));
    }
  }

  /** Semilattice join of two OR-Sets: union of adds, union of tombstones, pointwise max of clocks. */
  export function orsetMerge(a: ORSet, b: ORSet): ORSet {
    const adds1 = mergeAddsKeys(mapKeys(orsetAdds(a)), orsetAdds(a), new Map());
    const adds2 = mergeAddsKeys(mapKeys(orsetAdds(b)), orsetAdds(b), adds1);
    const tombs = unionBoolMaps(orsetTombstones(a), orsetTombstones(b));
    const clocks = mergeI64Maps(orsetClocks(a), orsetClocks(b));
    return makeOrset(adds2, tombs, clocks);
  }

  /** Create an empty multi-value register with no concurrent values. */
  export function mvregNew(): MVRegister {
    return makeMvregister(null);
  }

  /** Compute the pointwise maximum vector clock across all entries in xs. */
  // local
  function vcLubEntries(xs: readonly MVEntry[], acc: ReadonlyMap<string, bigint>): ReadonlyMap<string, bigint> {
    if ((xs === null)) {
      return acc;
    } else {
      return vcLubEntries(tail(xs), mergeI64Maps(acc, mventryVc(head(xs))));
    }
  }

  /**
   * Write val from replica, advancing the least upper bound of all observed vector clocks.
   * A replica whose clock component reached crdt-fx-cap cannot advance; the register is returned unchanged.
   */
  export function mvregSet(reg: MVRegister, replica: string, val: string): MVRegister {
    const lub = vcLubEntries(mvregisterEntries(reg), new Map());
    const curC = al_map_get_or(lub, replica, 0n);
    if ((curC >= crdtFxCap())) {
      return reg;
    } else {
      return makeMvregister([makeMventry(mapPut(lub, replica, al_wrap((1n + curC))), val)]);
    }
  }

  /** Extract the list of values from MVEntry records. */
  // local
  function mvExtractVals(xs: readonly MVEntry[], acc: readonly string[]): readonly string[] {
    if ((xs === null)) {
      return acc;
    } else {
      return mvExtractVals(tail(xs), cons(mventryVal(head(xs)), acc));
    }
  }

  /** Return the sorted list of all currently concurrent values in the MV-Register. */
  export function mvregGet(reg: MVRegister): readonly string[] {
    return sortStrings(mvExtractVals(mvregisterEntries(reg), null));
  }

  /** Precomputed canonical key and positive vector-clock summary for one MVEntry during normalization. */
  export interface MVPrep {
    readonly key: string;
    readonly entry: MVEntry;
    readonly vc: ReadonlyMap<string, bigint>;
    readonly pairs: readonly [string, bigint][];
    readonly cnt: bigint;
    readonly sum: bigint;
    readonly pk: string;
    readonly pv: bigint;
  }

  /**
   * Single-pass scan over sorted vector-clock keys building the canonical key string, positive (k . v) pairs,
   * positive count, saturating sum, and peak component (pk, pv) for O(1) non-domination rejection.
   */
  // local
  function prepVcLoop(ks: readonly string[], vc: ReadonlyMap<string, bigint>, chunks: readonly string[], pairs: readonly [string, bigint][], cnt: bigint, sum_2: bigint, pk: string, pv: bigint): [string, readonly [string, bigint][], bigint, bigint, string, bigint] {
    if ((ks === null)) {
      return [joinChunks(chunks, ""), pairs, cnt, sum_2, pk, pv];
    } else {
      const k = head(ks);
      const v = al_map_get_or(vc, k, 0n);
      const chunk = (al_str(al_len(k)) + ":" + k + "=" + al_str(v) + ";");
      if ((v > 0n)) {
        const better = al_bool((v > pv));
        return prepVcLoop(tail(ks), vc, cons(chunk, chunks), cons(cons(k, v), pairs), al_wrap((cnt + 1n)), satAdd(sum_2, v), (al_truthy(better) ? k : pk), (al_truthy(better) ? v : pv));
      } else {
        return prepVcLoop(tail(ks), vc, cons(chunk, chunks), pairs, cnt, sum_2, pk, pv);
      }
    }
  }

  /** Precompute canonical key and vector-clock summary for one MVEntry once before sorting and filtering. */
  // local
  function prepMventry(e: MVEntry): MVPrep {
    const vc = mventryVc(e);
    const v = mventryVal(e);
    const [cks, pairs, cnt, sum_2, pk, pv]: [string, readonly [string, bigint][], bigint, bigint, string, bigint] = prepVcLoop(sortStrings(mapKeys(vc)), vc, null, null, 0n, 0n, "", 0n);
    return makeMvprep(
      (al_str(al_len(cks)) + ":" + cks + al_str(al_len(v)) + ":" + v),
      e,
      vc,
      pairs,
      cnt,
      sum_2,
      pk,
      pv
    );
  }

  /** Return t iff every positive (k . v) pair in ps has v <= b[k] (zero map-keys allocation). */
  // local
  function prepVcLeq(ps: readonly [string, bigint][], b: ReadonlyMap<string, bigint>): boolean {
    if ((ps === null)) {
      return true;
    } else if ((head(ps)[1] > al_map_get_or(b, head(ps)[0], 0n))) {
      return null;
    } else {
      return prepVcLeq(tail(ps), b);
    }
  }

  /** Return t iff prepared entry a is strictly causally dominated by prepared entry b. */
  // local
  function prepVcLt(a: MVPrep, b: MVPrep): boolean {
    const sa = mvprepSum(a);
    const sb = mvprepSum(b);
    const pv = mvprepPv(a);
    if ((mvprepCnt(a) > mvprepCnt(b))) {
      return null;
    } else if ((sa > sb)) {
      return null;
    } else if (((sa === sb) && (sb < crdtFxCap()))) {
      return null;
    } else if (((pv > 0n) && (pv > al_map_get_or(mvprepVc(b), mvprepPk(a), 0n)))) {
      return null;
    } else if ((!(al_truthy(prepVcLeq(mvprepPairs(a), mvprepVc(b)))))) {
      return null;
    } else if ((sa < sb)) {
      return true;
    } else {
      return al_bool((!(al_truthy(prepVcLeq(mvprepPairs(b), mvprepVc(a))))));
    }
  }

  /** Return t iff prepared entry p is strictly dominated by any entry in all. */
  // local
  function prepDominated(p: MVPrep, all: readonly MVPrep[]): boolean {
    if ((all === null)) {
      return null;
    } else if (al_truthy(prepVcLt(p, head(all)))) {
      return true;
    } else {
      return prepDominated(p, tail(all));
    }
  }

  /** Filter prepared entries xs, keeping only entries not strictly dominated by any entry in all. */
  // local
  function filterMaximalPrep(xs: readonly MVPrep[], all: readonly MVPrep[], acc: readonly MVEntry[]): readonly MVEntry[] {
    if ((xs === null)) {
      return acc;
    } else {
      const p = head(xs);
      return filterMaximalPrep(tail(xs), all, (al_truthy(prepDominated(p, all)) ? acc : cons(mvprepEntry(p), acc)));
    }
  }

  /** Reverse-append MVEntry list onto tail. */
  // local
  function revAppendMv(xs: readonly MVEntry[], tail_2: readonly MVEntry[]): readonly MVEntry[] {
    if ((xs === null)) {
      return tail_2;
    } else {
      return revAppendMv(tail(xs), cons(head(xs), tail_2));
    }
  }

  /** Reverse-append MVPrep list onto tail. */
  // local
  function revAppendPrep(xs: readonly MVPrep[], tail_2: readonly MVPrep[]): readonly MVPrep[] {
    if ((xs === null)) {
      return tail_2;
    } else {
      return revAppendPrep(tail(xs), cons(head(xs), tail_2));
    }
  }

  /** Append two MVEntry lists in O(1) stack via two tail-recursive reverse-appends. */
  // local
  function appendMventries(a: readonly MVEntry[], b: readonly MVEntry[]): readonly MVEntry[] {
    return revAppendMv(revAppendMv(a, null), b);
  }

  /** Merge two ascending MVPrep lists using precomputed canonical keys (zero key recomputation). */
  // local
  function mergePrepLists(a: readonly MVPrep[], b: readonly MVPrep[], acc: readonly MVPrep[]): readonly MVPrep[] {
    if ((a === null)) {
      return revAppendPrep(acc, b);
    } else if ((b === null)) {
      return revAppendPrep(acc, a);
    } else if (al_truthy(strLt(mvprepKey(head(b)), mvprepKey(head(a))))) {
      return mergePrepLists(a, tail(b), cons(head(b), acc));
    } else {
      return mergePrepLists(tail(a), b, cons(head(a), acc));
    }
  }

  /** Wrap each prepared MVEntry in a singleton run for bottom-up merge sort. */
  // local
  function msortPrepInit(xs: readonly MVEntry[], acc: readonly (readonly MVPrep[])[]): readonly (readonly MVPrep[])[] {
    if ((xs === null)) {
      return acc;
    } else {
      return msortPrepInit(tail(xs), cons([prepMventry(head(xs))], acc));
    }
  }

  /** Perform one pairwise merge pass over sorted MVPrep runs. */
  // local
  function msortPrepPass(runs: readonly (readonly MVPrep[])[], acc: readonly (readonly MVPrep[])[]): readonly (readonly MVPrep[])[] {
    if ((runs === null)) {
      return acc;
    } else if ((tail(runs) === null)) {
      return cons(head(runs), acc);
    } else {
      return msortPrepPass(tail(tail(runs)), cons(mergePrepLists(head(runs), head(tail(runs)), null), acc));
    }
  }

  /** Repeatedly merge MVPrep runs until one sorted list remains. */
  // local
  function msortPrepAll(runs: readonly (readonly MVPrep[])[]): readonly MVPrep[] {
    if ((runs === null)) {
      return null;
    } else if ((tail(runs) === null)) {
      return head(runs);
    } else {
      return msortPrepAll(msortPrepPass(runs, null));
    }
  }

  /** Deduplicate adjacent equal precomputed keys in a sorted MVPrep list. */
  // local
  function dedupSortedPrep(xs: readonly MVPrep[], prevKey: string | null, acc: readonly MVPrep[]): readonly MVPrep[] {
    if ((xs === null)) {
      return revAppendPrep(acc, null);
    } else {
      const p = head(xs);
      const k = mvprepKey(p);
      if (((!(prevKey === null)) && al_equal(k, prevKey))) {
        return dedupSortedPrep(tail(xs), prevKey, acc);
      } else {
        return dedupSortedPrep(tail(xs), k, cons(p, acc));
      }
    }
  }

  /** Canonical MV entry set: precompute keys/summaries once, sort, deduplicate, and keep maximal entries. */
  // local
  function mvNormalize(xs: readonly MVEntry[]): readonly MVEntry[] {
    if (((xs === null) || (tail(xs) === null))) {
      return xs;
    } else {
      const sorted = msortPrepAll(msortPrepInit(xs, null));
      const uniq = dedupSortedPrep(sorted, null, null);
      const maxed = filterMaximalPrep(uniq, uniq, null);
      return revAppendMv(maxed, null);
    }
  }

  /** Semilattice join of two MV-Registers: maximal undominated (vc, val) entries, sorted and deduplicated. */
  export function mvregMerge(a: MVRegister, b: MVRegister): MVRegister {
    return makeMvregister(mvNormalize(appendMventries(mvregisterEntries(a), mvregisterEntries(b))));
  }

  /** Encode a string with length prefix "<len>:<bytes>". */
  // local
  function encStr(s: string): string {
    return (al_str(al_len(s)) + ":" + s);
  }

  /** Encode a signed fixnum terminated by ";". */
  // local
  function encI64(n: bigint): string {
    return (al_str(n) + ";");
  }

  /**
   * Parse canonical unsigned decimal digits from pos up to byte delim (-1 means end of string),
   * rejecting empty input, leading zeros, and any value above crdt-fx-cap before it can overflow.
   */
  // local
  function decUintUntil(s: string, pos: bigint, n: bigint, delim: bigint, acc: bigint, ndig: bigint): [bigint, bigint] | null {
    if ((pos >= n)) {
      if (((delim === -1n) && (ndig > 0n))) {
        return cons(acc, pos);
      } else {
        return null;
      }
    } else {
      const b = al_at(s, pos);
      if ((b === delim)) {
        if ((ndig > 0n)) {
          return cons(acc, al_wrap((pos + 1n)));
        } else {
          return null;
        }
      } else if (((b >= 48n) && (b <= 57n))) {
        const d = al_wrap((b - 48n));
        if (((ndig === 1n) && (acc === 0n))) {
          return null;
        } else if ((acc > al_wrap(al_div(al_wrap((crdtFxCap() - d)), 10n)))) {
          return null;
        } else {
          return decUintUntil(s, al_wrap((pos + 1n)), n, delim, al_wrap((al_wrap((acc * 10n)) + d)), al_wrap((ndig + 1n)));
        }
      } else {
        return null;
      }
    }
  }

  /** Decode a ";"-terminated canonical signed integer in [-cap, cap] starting at pos ("-0" is rejected). */
  // local
  function decI64(s: string, pos: bigint): [bigint, bigint] | null {
    const n = al_len(s);
    if ((pos >= n)) {
      return null;
    } else if ((al_at(s, pos) === 45n)) {
      const r = decUintUntil(s, al_wrap((pos + 1n)), n, 59n, 0n, 0n);
      if (((r === null) || (head(r) === 0n))) {
        return null;
      } else {
        return cons(al_wrap((0n - head(r))), tail(r));
      }
    } else {
      return decUintUntil(s, pos, n, 59n, 0n, 0n);
    }
  }

  /** Decode a ";"-terminated element count, rejecting counts larger than the bytes remaining after it. */
  // local
  function decCount(s: string, pos: bigint): [bigint, bigint] | null {
    const r = decUintUntil(s, pos, al_len(s), 59n, 0n, 0n);
    if (((r === null) || (head(r) > al_wrap((al_len(s) - tail(r)))))) {
      return null;
    } else {
      return r;
    }
  }

  /** Decode a length-prefixed string "<len>:<bytes>" starting at pos, bounds-checked without overflow. */
  // local
  function decStr(s: string, pos: bigint): [string, bigint] | null {
    const n = al_len(s);
    const lr = decUintUntil(s, pos, n, 58n, 0n, 0n);
    if ((lr === null)) {
      return null;
    } else {
      const slen = head(lr);
      const start = tail(lr);
      if ((slen > al_wrap((n - start)))) {
        return null;
      } else {
        return cons(al_sub(s, start, al_wrap((start + slen))), al_wrap((start + slen)));
      }
    }
  }

  /** Return t iff key k may follow prev in a canonical strictly ascending (duplicate-free) key sequence. */
  // local
  function keyFollows(prev: string | null, k: string): boolean {
    return ((prev === null) ? true : strLt(prev, k));
  }

  /** Encode sorted keys of a (map str i64) into chunks. */
  // local
  function encI64MapLoop(ks: readonly string[], m: ReadonlyMap<string, bigint>, acc: readonly string[]): readonly string[] {
    if ((ks === null)) {
      return acc;
    } else {
      const k = head(ks);
      return encI64MapLoop(tail(ks), m, cons(encI64(al_map_get_or(m, k, 0n)), cons(encStr(k), acc)));
    }
  }

  /** Encode a (map str i64) deterministically with count prefix. */
  // local
  function encI64Map(m: ReadonlyMap<string, bigint>): string {
    const ks = sortStrings(mapKeys(m));
    const chunks = encI64MapLoop(ks, m, [encI64(al_len(ks))]);
    return joinChunks(chunks, "");
  }

  /** Decode rem entries of a canonical (map str i64): strictly ascending keys, values in [1, cap]. */
  // local
  function decI64MapLoop(s: string, pos: bigint, rem: bigint, prev: string | null, acc: ReadonlyMap<string, bigint>): [ReadonlyMap<string, bigint>, bigint] | null {
    if ((rem === 0n)) {
      return cons(acc, pos);
    } else {
      const kr = decStr(s, pos);
      if (((kr === null) || (!(al_truthy(keyFollows(prev, head(kr))))))) {
        return null;
      } else {
        const vr = decI64(s, tail(kr));
        if (((vr === null) || (head(vr) <= 0n))) {
          return null;
        } else {
          return decI64MapLoop(s, tail(vr), al_wrap((rem - 1n)), head(kr), mapPut(acc, head(kr), head(vr)));
        }
      }
    }
  }

  /** Decode a count-prefixed canonical positive (map str i64) starting at pos. */
  // local
  function decI64Map(s: string, pos: bigint): [ReadonlyMap<string, bigint>, bigint] | null {
    const cr = decCount(s, pos);
    if ((cr === null)) {
      return null;
    } else {
      return decI64MapLoop(s, tail(cr), head(cr), null, new Map());
    }
  }

  /** Encode sorted keys of a (map str bool) set into chunks. */
  // local
  function encBoolMapLoop(ks: readonly string[], acc: readonly string[]): readonly string[] {
    if ((ks === null)) {
      return acc;
    } else {
      return encBoolMapLoop(tail(ks), cons(encStr(head(ks)), acc));
    }
  }

  /** Encode a (map str bool) set deterministically with count prefix. */
  // local
  function encBoolMap(m: ReadonlyMap<string, boolean>): string {
    const ks = sortStrings(mapKeys(m));
    const chunks = encBoolMapLoop(ks, [encI64(al_len(ks))]);
    return joinChunks(chunks, "");
  }

  /** Decode rem strictly ascending keys of a (map str bool) set starting at pos. */
  // local
  function decBoolMapLoop(s: string, pos: bigint, rem: bigint, prev: string | null, acc: ReadonlyMap<string, boolean>): [ReadonlyMap<string, boolean>, bigint] | null {
    if ((rem === 0n)) {
      return cons(acc, pos);
    } else {
      const kr = decStr(s, pos);
      if (((kr === null) || (!(al_truthy(keyFollows(prev, head(kr))))))) {
        return null;
      } else {
        return decBoolMapLoop(s, tail(kr), al_wrap((rem - 1n)), head(kr), mapPut(acc, head(kr), true));
      }
    }
  }

  /** Decode a count-prefixed canonical (map str bool) set starting at pos. */
  // local
  function decBoolMap(s: string, pos: bigint): [ReadonlyMap<string, boolean>, bigint] | null {
    const cr = decCount(s, pos);
    if ((cr === null)) {
      return null;
    } else {
      return decBoolMapLoop(s, tail(cr), head(cr), null, new Map());
    }
  }

  /** Check whether wire string s begins with 4-byte magic prefix tag. */
  // local
  function hasMagic(s: string, tag: string): boolean {
    return (al_bool((al_len(s) >= 4n)) && al_equal(al_sub(s, 0n, 4n), tag));
  }

  /** Encode a GCounter to a canonical wire string. */
  export function gcounterEncode(gc: GCounter): string {
    return ("GC1;" + encI64Map(gcounterCounts(gc)));
  }

  /** Decode a GCounter from a wire string, returning nil on malformed or non-canonical input. */
  export function gcounterDecode(s: string): GCounter | null {
    if ((!(al_truthy(hasMagic(s, "GC1;"))))) {
      return null;
    } else {
      const r = decI64Map(s, 4n);
      if (((!(r === null)) && (tail(r) === al_len(s)))) {
        return makeGcounter(head(r));
      } else {
        return null;
      }
    }
  }

  /** Encode a PNCounter to a canonical wire string. */
  export function pncounterEncode(pn: PNCounter): string {
    return ("PN1;" + encI64Map(gcounterCounts(pncounterPos(pn))) + encI64Map(gcounterCounts(pncounterNeg(pn))));
  }

  /** Decode a PNCounter from a wire string, returning nil on malformed or non-canonical input. */
  export function pncounterDecode(s: string): PNCounter | null {
    if ((!(al_truthy(hasMagic(s, "PN1;"))))) {
      return null;
    } else {
      const r1 = decI64Map(s, 4n);
      if ((r1 === null)) {
        return null;
      } else {
        const r2 = decI64Map(s, tail(r1));
        if (((!(r2 === null)) && (tail(r2) === al_len(s)))) {
          return makePncounter(makeGcounter(head(r1)), makeGcounter(head(r2)));
        } else {
          return null;
        }
      }
    }
  }

  /** Encode an LWWRegister to a canonical wire string. */
  export function lwwEncode(reg: LWWRegister): string {
    return ("LW1;" + encStr(lwwregisterVal(reg)) + encI64(lwwregisterTs(reg)) + encStr(lwwregisterReplica(reg)));
  }

  /** Decode an LWWRegister from a wire string, returning nil on malformed or out-of-range input. */
  export function lwwDecode(s: string): LWWRegister | null {
    if ((!(al_truthy(hasMagic(s, "LW1;"))))) {
      return null;
    } else {
      const vr = decStr(s, 4n);
      if ((vr === null)) {
        return null;
      } else {
        const tr = decI64(s, tail(vr));
        if ((tr === null)) {
          return null;
        } else {
          const rr = decStr(s, tail(tr));
          if (((!(rr === null)) && (tail(rr) === al_len(s)))) {
            return makeLwwregister(head(vr), head(tr), head(rr));
          } else {
            return null;
          }
        }
      }
    }
  }

  /** Encode sorted element->dots entries of an ORSet into chunks. */
  // local
  function encOrsetAddsLoop(ks: readonly string[], adds: ReadonlyMap<string, ReadonlyMap<string, boolean>>, acc: readonly string[]): readonly string[] {
    if ((ks === null)) {
      return acc;
    } else {
      const k = head(ks);
      return encOrsetAddsLoop(tail(ks), adds, cons(encBoolMap((adds.get(k) ?? null)), cons(encStr(k), acc)));
    }
  }

  /** Encode an ORSet to a canonical wire string. */
  export function orsetEncode(os: ORSet): string {
    const adds = orsetAdds(os);
    const ks = sortStrings(mapKeys(adds));
    const chunks = encOrsetAddsLoop(ks, adds, [encI64(al_len(ks)), "OR1;"]);
    return (joinChunks(chunks, "") + encBoolMap(orsetTombstones(os)) + encI64Map(orsetClocks(os)));
  }

  /** Decode rem element->dots entries (strictly ascending elements, non-empty dot sets) starting at pos. */
  // local
  function decOrsetAddsLoop(s: string, pos: bigint, rem: bigint, prev: string | null, acc: ReadonlyMap<string, ReadonlyMap<string, boolean>>): [ReadonlyMap<string, ReadonlyMap<string, boolean>>, bigint] | null {
    if ((rem === 0n)) {
      return cons(acc, pos);
    } else {
      const kr = decStr(s, pos);
      if (((kr === null) || (!(al_truthy(keyFollows(prev, head(kr))))))) {
        return null;
      } else {
        const dr = decBoolMap(s, tail(kr));
        if (((dr === null) || (mapKeys(head(dr)) === null))) {
          return null;
        } else {
          return decOrsetAddsLoop(s, tail(dr), al_wrap((rem - 1n)), head(kr), mapPut(acc, head(kr), head(dr)));
        }
      }
    }
  }

  /** Parse a canonical dot "<len>:<replica>:<seq>" into (replica . seq) with seq in [1, cap], or nil. */
  // local
  function parseDot(d: string): [string, bigint] | null {
    const n = al_len(d);
    const rr = decStr(d, 0n);
    if (((rr === null) || (tail(rr) >= n) || (!(al_at(d, tail(rr)) === 58n)))) {
      return null;
    } else {
      const sr = decUintUntil(d, al_wrap((tail(rr) + 1n)), n, -1n, 0n, 0n);
      if (((sr === null) || (head(sr) <= 0n))) {
        return null;
      } else {
        return cons(head(rr), head(sr));
      }
    }
  }

  /**
   * Validate one element's dots (canonical, seq <= clocks[replica], not owned by another element),
   * returning the extended set of owned dots or nil on the first violation.
   */
  // local
  function checkDots(ds: readonly string[], clocks: ReadonlyMap<string, bigint>, seen: ReadonlyMap<string, boolean>): ReadonlyMap<string, boolean> | null {
    if ((ds === null)) {
      return seen;
    } else {
      const d = head(ds);
      const pd = parseDot(d);
      if ((pd === null)) {
        return null;
      } else if ((tail(pd) > al_map_get_or(clocks, head(pd), 0n))) {
        return null;
      } else if (seen.has(d)) {
        return null;
      } else {
        return checkDots(tail(ds), clocks, mapPut(seen, d, true));
      }
    }
  }

  /** Validate the dot sets of every element in ks, returning all owned dots or nil on violation. */
  // local
  function checkElemDots(ks: readonly string[], adds: ReadonlyMap<string, ReadonlyMap<string, boolean>>, clocks: ReadonlyMap<string, bigint>, seen: ReadonlyMap<string, boolean>): ReadonlyMap<string, boolean> | null {
    if ((ks === null)) {
      return seen;
    } else {
      const r = checkDots(mapKeys((adds.get(head(ks)) ?? null)), clocks, seen);
      if ((r === null)) {
        return null;
      } else {
        return checkElemDots(tail(ks), adds, clocks, r);
      }
    }
  }

  /** Return t iff every key in ks is present in the set m. */
  // local
  function allKeysIn(ks: readonly string[], m: ReadonlyMap<string, boolean>): boolean {
    if ((ks === null)) {
      return true;
    } else if ((!m.has(head(ks)))) {
      return null;
    } else {
      return allKeysIn(tail(ks), m);
    }
  }

  /**
   * ORSet clock invariant: dots are canonical, owned by one element, covered by clocks (so orset-add
   * always mints a fresh dot), and every tombstone is an observed dot.
   */
  // local
  function orsetWireValid(adds: ReadonlyMap<string, ReadonlyMap<string, boolean>>, tombs: ReadonlyMap<string, boolean>, clocks: ReadonlyMap<string, bigint>): boolean {
    const seen = checkElemDots(mapKeys(adds), adds, clocks, new Map());
    return ((!(seen === null)) ? allKeysIn(mapKeys(tombs), seen) : null);
  }

  /** Decode an ORSet from a wire string, returning nil on malformed input or a clock-invariant violation. */
  export function orsetDecode(s: string): ORSet | null {
    if ((!(al_truthy(hasMagic(s, "OR1;"))))) {
      return null;
    } else {
      const cr = decCount(s, 4n);
      if ((cr === null)) {
        return null;
      } else {
        const ar = decOrsetAddsLoop(s, tail(cr), head(cr), null, new Map());
        if ((ar === null)) {
          return null;
        } else {
          const tr = decBoolMap(s, tail(ar));
          if ((tr === null)) {
            return null;
          } else {
            const clr = decI64Map(s, tail(tr));
            if (((!(clr === null)) &&
              (tail(clr) === al_len(s)) &&
              al_truthy(orsetWireValid(head(ar), head(tr), head(clr))))) {
              return makeOrset(head(ar), head(tr), head(clr));
            } else {
              return null;
            }
          }
        }
      }
    }
  }

  /** Encode MVEntry list into chunks. */
  // local
  function encMvEntriesLoop(xs: readonly MVEntry[], acc: readonly string[]): readonly string[] {
    if ((xs === null)) {
      return acc;
    } else {
      const e = head(xs);
      return encMvEntriesLoop(tail(xs), cons(encStr(mventryVal(e)), cons(encI64Map(mventryVc(e)), acc)));
    }
  }

  /** Encode an MVRegister to a canonical wire string. */
  export function mvregEncode(mv: MVRegister): string {
    const xs = mvregisterEntries(mv);
    const chunks = encMvEntriesLoop(xs, [encI64(al_len(xs)), "MV1;"]);
    return joinChunks(chunks, "");
  }

  /** Decode rem MVEntry items (each with a non-empty positive vector clock) under total vc-budget starting at pos. */
  // local
  function decMvEntriesLoop(s: string, pos: bigint, rem: bigint, vcBudget: bigint, acc: readonly MVEntry[]): [readonly MVEntry[], bigint] | null {
    if ((rem === 0n)) {
      return cons(acc, pos);
    } else {
      const cr = decCount(s, pos);
      if (((cr === null) || (head(cr) <= 0n) || (head(cr) > vcBudget))) {
        return null;
      } else {
        const vcr = decI64MapLoop(s, tail(cr), head(cr), null, new Map());
        if ((vcr === null)) {
          return null;
        } else {
          const vr = decStr(s, tail(vcr));
          if ((vr === null)) {
            return null;
          } else {
            return decMvEntriesLoop(s, tail(vr), al_wrap((rem - 1n)), al_wrap((vcBudget - head(cr))), cons(makeMventry(head(vcr), head(vr)), acc));
          }
        }
      }
    }
  }

  /**
   * Decode an MVRegister (at most crdt-mv-max-entries entries and crdt-mv-max-vc-entries total VC components),
   * normalizing to the canonical maximal antichain so decoded states merge associatively and idempotently.
   */
  export function mvregDecode(s: string): MVRegister | null {
    if ((!(al_truthy(hasMagic(s, "MV1;"))))) {
      return null;
    } else {
      const cr = decCount(s, 4n);
      if (((cr === null) || (head(cr) > crdtMvMaxEntries()))) {
        return null;
      } else {
        const er = decMvEntriesLoop(s, tail(cr), head(cr), crdtMvMaxVcEntries(), null);
        if (((!(er === null)) && (tail(er) === al_len(s)))) {
          return makeMvregister(mvNormalize(head(er)));
        } else {
          return null;
        }
      }
    }
  }

  /**
   * Deterministic variant rank (GCounter < PNCounter < LWW < ORSet < MVReg) used to totally order
   * mismatched CrdtVal variants so crdt-merge stays commutative, associative and idempotent.
   */
  export function crdtTagRank(v: CrdtVal): bigint {
    const __xar_m = v;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CrdtGCounter")) {
      return 0n;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CrdtPNCounter")) {
      return 1n;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CrdtLWW")) {
      return 2n;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CrdtORSet")) {
      return 3n;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CrdtMVReg")) {
      return 4n;
    }
    return null;
  }

  /** Return t iff a and b carry the same CrdtVal variant (so an update is a compatible merge). */
  export function crdtSameVariant(a: CrdtVal, b: CrdtVal): boolean {
    return al_bool((crdtTagRank(a) === crdtTagRank(b)));
  }

  /** Generate a typed join arm per variant; an unexpected second tag keeps the original state. */
  // macro
  export function crdtJoinVariants(a: unknown, b: unknown, ...variants: readonly unknown[]): unknown {
    const arms = ((self, xs) => {
      if ((xs === null)) {
        return null;
      } else {
        const row = head(xs);
        const tag = head(row);
        const join = head(tail(row));
        return cons(
          [[tag, sym("left")], [sym("match"), b, [[tag, sym("right")], [tag, [join, sym("left"), sym("right")]]], [sym("_"), a]]],
          self(self, tail(xs))
        );
      }
    });
    return [sym("match"), a, ...(arms(arms, variants))];
  }

  /** Merge two states of the same variant with that variant's semilattice join. */
  // local
  function crdtMergeSame(a: CrdtVal, b: CrdtVal): CrdtVal {
    return crdtJoinVariants(a, b, CrdtGCounter(gcounterMerge), CrdtPNCounter(pncounterMerge), CrdtLWW(lwwMerge), CrdtORSet(orsetMerge), CrdtMVReg(mvregMerge));
  }

  /**
   * Join two tagged CrdtVal states as an ordinal sum: same variants merge, otherwise the higher
   * crdt-tag-rank variant wins, so merge(a, b) == merge(b, a) and every gossip key converges.
   */
  export function crdtMerge(a: CrdtVal, b: CrdtVal): CrdtVal {
    const ra = crdtTagRank(a);
    const rb = crdtTagRank(b);
    if ((ra < rb)) {
      return b;
    } else if ((ra > rb)) {
      return a;
    } else {
      return crdtMergeSame(a, b);
    }
  }

  /** Encode any tagged CrdtVal to a canonical self-describing wire string. */
  export function crdtEncode(v: CrdtVal): string {
    const __xar_m = v;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CrdtGCounter")) {
      const g = __xar_m.gc;
      return gcounterEncode(g);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CrdtPNCounter")) {
      const p = __xar_m.pn;
      return pncounterEncode(p);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CrdtLWW")) {
      const r = __xar_m.reg;
      return lwwEncode(r);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CrdtORSet")) {
      const o = __xar_m.os;
      return orsetEncode(o);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CrdtMVReg")) {
      const m = __xar_m.mv;
      return mvregEncode(m);
    }
    return null;
  }

  /** Decode any tagged CrdtVal from a self-describing wire string, returning nil on failure. */
  export function crdtDecode(s: string): CrdtVal | null {
    if (al_truthy(hasMagic(s, "GC1;"))) {
      const r = gcounterDecode(s);
      if ((r === null)) {
        return null;
      } else {
        return CrdtGCounter(r);
      }
    } else if (al_truthy(hasMagic(s, "PN1;"))) {
      const r = pncounterDecode(s);
      if ((r === null)) {
        return null;
      } else {
        return CrdtPNCounter(r);
      }
    } else if (al_truthy(hasMagic(s, "LW1;"))) {
      const r = lwwDecode(s);
      if ((r === null)) {
        return null;
      } else {
        return CrdtLWW(r);
      }
    } else if (al_truthy(hasMagic(s, "OR1;"))) {
      const r = orsetDecode(s);
      if ((r === null)) {
        return null;
      } else {
        return CrdtORSet(r);
      }
    } else if (al_truthy(hasMagic(s, "MV1;"))) {
      const r = mvregDecode(s);
      if ((r === null)) {
        return null;
      } else {
        return CrdtMVReg(r);
      }
    } else {
      return null;
    }
  }

}

