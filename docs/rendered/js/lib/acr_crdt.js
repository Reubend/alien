// [Alien pure view (js) | 107 fns, 8 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_div(a, b) { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// module acr_crdt

// export: gcounter, pncounter, lwwregister, orset, mventry, mvregister, crdtval, crdtgcounter, crdtpncounter, crdtlww, crdtorset, crdtmvreg, gcounter-new, gcounter-inc, gcounter-value, gcounter-merge, gcounter-encode, gcounter-decode, pncounter-new, pncounter-inc, pncounter-dec, pncounter-value, pncounter-merge, pncounter-encode, pncounter-decode, lww-new, lww-set, lww-get, lww-ts, lww-replica, lww-merge, lww-encode, lww-decode, orset-new, orset-add, orset-remove, orset-contains, orset-elements, orset-merge, orset-encode, orset-decode, mvreg-new, mvreg-set, mvreg-get, mvreg-merge, mvreg-encode, mvreg-decode, crdt-tag-rank, crdt-same-variant, crdt-merge, crdt-encode, crdt-decode, crdt-fx-cap, crdt-mv-max-entries

/** Grow-only counter mapping replica id to its non-negative local count. */
class AcrCrdt__GCounter {
  constructor(counts) {
    this.counts = counts;
    Object.freeze(this);
  }
}

/** Positive-negative counter represented as a pair of grow-only counters. */
class AcrCrdt__PNCounter {
  constructor(pos, neg) {
    this.pos = pos;
    this.neg = neg;
    Object.freeze(this);
  }
}

/** Last-write-wins register carrying a string value, timestamp, and replica id. */
class AcrCrdt__LWWRegister {
  constructor(val, ts, replica) {
    this.val = val;
    this.ts = ts;
    this.replica = replica;
    Object.freeze(this);
  }
}

/** Observed-remove add-wins set: per-element dot sets, tombstoned dots, and per-replica dot clocks. */
class AcrCrdt__ORSet {
  constructor(adds, tombstones, clocks) {
    this.adds = adds;
    this.tombstones = tombstones;
    this.clocks = clocks;
    Object.freeze(this);
  }
}

/** Single causally-tagged value entry inside a multi-value register. */
class AcrCrdt__MVEntry {
  constructor(vc, val) {
    this.vc = vc;
    this.val = val;
    Object.freeze(this);
  }
}

/** Multi-value register holding all mutually concurrent (vector-clock, value) entries. */
class AcrCrdt__MVRegister {
  constructor(entries) {
    this.entries = entries;
    Object.freeze(this);
  }
}

/** Tagged CRDT envelope for uniform wire transport and SWIM anti-entropy gossip. */
/** @typedef {{ tag: "AcrCrdt__CrdtGCounter", gc: AcrCrdt__GCounter } | { tag: "AcrCrdt__CrdtPNCounter", pn: AcrCrdt__PNCounter } | { tag: "AcrCrdt__CrdtLWW", reg: AcrCrdt__LWWRegister } | { tag: "AcrCrdt__CrdtORSet", os: AcrCrdt__ORSet } | { tag: "AcrCrdt__CrdtMVReg", mv: AcrCrdt__MVRegister }} AcrCrdt__CrdtVal */
/** @param {AcrCrdt__GCounter} gc @returns {AcrCrdt__CrdtVal} */
function AcrCrdt__CrdtGCounter(gc) { return { tag: "AcrCrdt__CrdtGCounter", gc }; }
/** @param {AcrCrdt__PNCounter} pn @returns {AcrCrdt__CrdtVal} */
function AcrCrdt__CrdtPNCounter(pn) { return { tag: "AcrCrdt__CrdtPNCounter", pn }; }
/** @param {AcrCrdt__LWWRegister} reg @returns {AcrCrdt__CrdtVal} */
function AcrCrdt__CrdtLWW(reg) { return { tag: "AcrCrdt__CrdtLWW", reg }; }
/** @param {AcrCrdt__ORSet} os @returns {AcrCrdt__CrdtVal} */
function AcrCrdt__CrdtORSet(os) { return { tag: "AcrCrdt__CrdtORSet", os }; }
/** @param {AcrCrdt__MVRegister} mv @returns {AcrCrdt__CrdtVal} */
function AcrCrdt__CrdtMVReg(mv) { return { tag: "AcrCrdt__CrdtMVReg", mv }; }

/** Compare two strings bytewise starting at index i; returns t iff a < b. */
// local
/** @param {string} a @param {string} b @param {bigint} i @param {bigint} la @param {bigint} lb @returns {boolean} */
function acr_crdt__strLtAt(a, b, i, la, lb) {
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
      return acr_crdt__strLtAt(a, b, al_wrap((i + 1n)), la, lb);
    }
  }
}

/** Strict lexicographic bytewise less-than on strings. */
// local
/** @param {string} a @param {string} b @returns {boolean} */
function acr_crdt__strLt(a, b) {
  return acr_crdt__strLtAt(a, b, 0n, al_len(a), al_len(b));
}

/** Return the maximum of two fixnums. */
// local
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function acr_crdt__fxMax(a, b) {
  if ((a > b)) {
    return a;
  } else {
    return b;
  }
}

/** Largest non-negative 61-bit fixnum: every counter, clock, seq and wire integer is bounded by it. */
/** @returns {bigint} */
function acr_crdt__crdtFxCap() {
  return 1152921504606846975n;
}

/** Maximum number of concurrent MV-Register entries admitted from the wire (bounds quadratic merge work). */
/** @returns {bigint} */
function acr_crdt__crdtMvMaxEntries() {
  return 1024n;
}

/** Maximum total vector-clock components across all entries of one wire MV-Register (bounds O(N^2 * K) DoS). */
// local
/** @returns {bigint} */
function acr_crdt__crdtMvMaxVcEntries() {
  return 65536n;
}

/** Saturating addition of two non-negative fixnums, clamped at crdt-fx-cap instead of wrapping negative. */
// local
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function acr_crdt__satAdd(a, b) {
  if ((b > al_wrap((acr_crdt__crdtFxCap() - a)))) {
    return acr_crdt__crdtFxCap();
  } else {
    return al_wrap((a + b));
  }
}

/** Reverse-append a list of strings onto a tail list. */
// local
/** @param {readonly string[]} xs @param {readonly string[]} tail_2 @returns {readonly string[]} */
function acr_crdt__revAppendStr(xs, tail_2) {
  if ((xs === null)) {
    return tail_2;
  } else {
    return acr_crdt__revAppendStr(tail(xs), cons(head(xs), tail_2));
  }
}

/** Merge two ascending lists of strings in O(n) time and O(1) stack. */
// local
/** @param {readonly string[]} a @param {readonly string[]} b @param {readonly string[]} acc @returns {readonly string[]} */
function acr_crdt__mergeStrLists(a, b, acc) {
  if ((a === null)) {
    return acr_crdt__revAppendStr(acc, b);
  } else if ((b === null)) {
    return acr_crdt__revAppendStr(acc, a);
  } else if (al_truthy(acr_crdt__strLt(head(b), head(a)))) {
    return acr_crdt__mergeStrLists(a, tail(b), cons(head(b), acc));
  } else {
    return acr_crdt__mergeStrLists(tail(a), b, cons(head(a), acc));
  }
}

/** Wrap each string in a singleton run for bottom-up merge sort. */
// local
/** @param {readonly string[]} xs @param {readonly (readonly string[])[]} acc @returns {readonly (readonly string[])[]} */
function acr_crdt__msortStrInit(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return acr_crdt__msortStrInit(tail(xs), cons([head(xs)], acc));
  }
}

/** Perform one pairwise merge pass over sorted string runs. */
// local
/** @param {readonly (readonly string[])[]} runs @param {readonly (readonly string[])[]} acc @returns {readonly (readonly string[])[]} */
function acr_crdt__msortStrPass(runs, acc) {
  if ((runs === null)) {
    return acc;
  } else if ((tail(runs) === null)) {
    return cons(head(runs), acc);
  } else {
    return acr_crdt__msortStrPass(tail(tail(runs)), cons(acr_crdt__mergeStrLists(head(runs), head(tail(runs)), null), acc));
  }
}

/** Repeatedly merge string runs until a single sorted list remains. */
// local
/** @param {readonly (readonly string[])[]} runs @returns {readonly string[]} */
function acr_crdt__msortStrAll(runs) {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return acr_crdt__msortStrAll(acr_crdt__msortStrPass(runs, null));
  }
}

/** Sort a list of strings in ascending bytewise order. */
// local
/** @param {readonly string[]} xs @returns {readonly string[]} */
function acr_crdt__sortStrings(xs) {
  return acr_crdt__msortStrAll(acr_crdt__msortStrInit(xs, null));
}

/** Join a reversed list of string chunks into one string in O(N) total time via bytes-concat. */
// local
/** @param {readonly string[]} chunks @param {string} acc @returns {string} */
function acr_crdt__joinChunks(chunks, acc) {
  if ((al_len(acc) === 0n)) {
    return bytesConcat(reverse(chunks));
  } else {
    return bytesConcat(reverse(cons(acc, chunks)));
  }
}

/** Pointwise maximum merge of keys from ks in src into dst (keeping only positive entries). */
// local
/** @param {readonly string[]} ks @param {ReadonlyMap<string, bigint>} src @param {ReadonlyMap<string, bigint>} dst @returns {ReadonlyMap<string, bigint>} */
function acr_crdt__mergeI64MapKeys(ks, src, dst) {
  if ((ks === null)) {
    return dst;
  } else {
    const k = head(ks);
    const sv = al_map_get_or(src, k, 0n);
    const dv = al_map_get_or(dst, k, 0n);
    const mv = acr_crdt__fxMax(sv, dv);
    return acr_crdt__mergeI64MapKeys(tail(ks), src, ((mv > 0n) ? mapPut(dst, k, mv) : dst));
  }
}

/** Pointwise maximum of two non-negative (map str i64) maps. */
// local
/** @param {ReadonlyMap<string, bigint>} a @param {ReadonlyMap<string, bigint>} b @returns {ReadonlyMap<string, bigint>} */
function acr_crdt__mergeI64Maps(a, b) {
  return acr_crdt__mergeI64MapKeys(mapKeys(b), b, acr_crdt__mergeI64MapKeys(mapKeys(a), a, new Map()));
}

/** Union keys ks into a (map str bool) set. */
// local
/** @param {readonly string[]} ks @param {ReadonlyMap<string, boolean>} dst @returns {ReadonlyMap<string, boolean>} */
function acr_crdt__unionBoolKeys(ks, dst) {
  if ((ks === null)) {
    return dst;
  } else {
    return acr_crdt__unionBoolKeys(tail(ks), mapPut(dst, head(ks), true));
  }
}

/** Union two (map str bool) sets. */
// local
/** @param {ReadonlyMap<string, boolean>} a @param {ReadonlyMap<string, boolean>} b @returns {ReadonlyMap<string, boolean>} */
function acr_crdt__unionBoolMaps(a, b) {
  return acr_crdt__unionBoolKeys(mapKeys(b), acr_crdt__unionBoolKeys(mapKeys(a), new Map()));
}

/** Create an empty grow-only counter with zero count for all replicas. */
/** @returns {AcrCrdt__GCounter} */
function acr_crdt__gcounterNew() {
  return acr_crdt__makeGcounter(new Map());
}

/** Increment replica's counter slot by delta, saturating at crdt-fx-cap (non-positive deltas are ignored). */
/** @param {AcrCrdt__GCounter} gc @param {string} replica @param {bigint} delta @returns {AcrCrdt__GCounter} */
function acr_crdt__gcounterInc(gc, replica, delta) {
  if ((delta <= 0n)) {
    return gc;
  } else {
    const m = acr_crdt__gcounterCounts(gc);
    const cur = al_map_get_or(m, replica, 0n);
    return acr_crdt__makeGcounter(mapPut(m, replica, acr_crdt__satAdd(cur, delta)));
  }
}

/** Saturating sum of all values in a counter map over its key list. */
// local
/** @param {readonly string[]} ks @param {ReadonlyMap<string, bigint>} m @param {bigint} acc @returns {bigint} */
function acr_crdt__sumCountsLoop(ks, m, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    return acr_crdt__sumCountsLoop(tail(ks), m, acr_crdt__satAdd(acc, al_map_get_or(m, head(ks), 0n)));
  }
}

/** Return the total value of a grow-only counter across all replicas (saturating at crdt-fx-cap). */
/** @param {AcrCrdt__GCounter} gc @returns {bigint} */
function acr_crdt__gcounterValue(gc) {
  const m = acr_crdt__gcounterCounts(gc);
  return acr_crdt__sumCountsLoop(mapKeys(m), m, 0n);
}

/** Semilattice join of two grow-only counters via pointwise maximum. */
/** @param {AcrCrdt__GCounter} a @param {AcrCrdt__GCounter} b @returns {AcrCrdt__GCounter} */
function acr_crdt__gcounterMerge(a, b) {
  return acr_crdt__makeGcounter(acr_crdt__mergeI64Maps(acr_crdt__gcounterCounts(a), acr_crdt__gcounterCounts(b)));
}

/** Create an empty positive-negative counter with value 0. */
/** @returns {AcrCrdt__PNCounter} */
function acr_crdt__pncounterNew() {
  return acr_crdt__makePncounter(acr_crdt__gcounterNew(), acr_crdt__gcounterNew());
}

/** Increment replica's positive counter by delta (non-positive deltas are ignored). */
/** @param {AcrCrdt__PNCounter} pn @param {string} replica @param {bigint} delta @returns {AcrCrdt__PNCounter} */
function acr_crdt__pncounterInc(pn, replica, delta) {
  return acr_crdt__makePncounter(
    acr_crdt__gcounterInc(acr_crdt__pncounterPos(pn), replica, delta),
    acr_crdt__pncounterNeg(pn)
  );
}

/** Increment replica's negative counter by delta (non-positive deltas are ignored). */
/** @param {AcrCrdt__PNCounter} pn @param {string} replica @param {bigint} delta @returns {AcrCrdt__PNCounter} */
function acr_crdt__pncounterDec(pn, replica, delta) {
  return acr_crdt__makePncounter(
    acr_crdt__pncounterPos(pn),
    acr_crdt__gcounterInc(acr_crdt__pncounterNeg(pn), replica, delta)
  );
}

/** Return the signed net value (pos - neg) of a PN-Counter. */
/** @param {AcrCrdt__PNCounter} pn @returns {bigint} */
function acr_crdt__pncounterValue(pn) {
  return al_wrap((acr_crdt__gcounterValue(acr_crdt__pncounterPos(pn)) - acr_crdt__gcounterValue(acr_crdt__pncounterNeg(pn))));
}

/** Semilattice join of two PN-Counters by merging pos and neg G-Counters independently. */
/** @param {AcrCrdt__PNCounter} a @param {AcrCrdt__PNCounter} b @returns {AcrCrdt__PNCounter} */
function acr_crdt__pncounterMerge(a, b) {
  return acr_crdt__makePncounter(
    acr_crdt__gcounterMerge(acr_crdt__pncounterPos(a), acr_crdt__pncounterPos(b)),
    acr_crdt__gcounterMerge(acr_crdt__pncounterNeg(a), acr_crdt__pncounterNeg(b))
  );
}

/** Create a new LWW-Register with initial value, timestamp, and replica id. */
/** @param {string} val @param {bigint} ts @param {string} replica @returns {AcrCrdt__LWWRegister} */
function acr_crdt__lwwNew(val, ts, replica) {
  return acr_crdt__makeLwwregister(val, ts, replica);
}

/** Strict total order on LWWRegister: (ts, replica, val) lexicographically. */
// local
/** @param {AcrCrdt__LWWRegister} a @param {AcrCrdt__LWWRegister} b @returns {boolean} */
function acr_crdt__lwwLt(a, b) {
  const ta = acr_crdt__lwwregisterTs(a);
  const tb = acr_crdt__lwwregisterTs(b);
  if ((ta < tb)) {
    return true;
  } else if ((ta > tb)) {
    return null;
  } else {
    const ra = acr_crdt__lwwregisterReplica(a);
    const rb = acr_crdt__lwwregisterReplica(b);
    if (al_truthy(acr_crdt__strLt(ra, rb))) {
      return true;
    } else if (al_truthy(acr_crdt__strLt(rb, ra))) {
      return null;
    } else {
      return acr_crdt__strLt(acr_crdt__lwwregisterVal(a), acr_crdt__lwwregisterVal(b));
    }
  }
}

/** Semilattice join of two LWW-Registers using deterministic (ts, replica, val) ordering. */
/** @param {AcrCrdt__LWWRegister} a @param {AcrCrdt__LWWRegister} b @returns {AcrCrdt__LWWRegister} */
function acr_crdt__lwwMerge(a, b) {
  if (al_truthy(acr_crdt__lwwLt(a, b))) {
    return b;
  } else {
    return a;
  }
}

/** Monotonically update an LWW-Register by merging with a candidate (val, ts, replica) write. */
/** @param {AcrCrdt__LWWRegister} reg @param {string} val @param {bigint} ts @param {string} replica @returns {AcrCrdt__LWWRegister} */
function acr_crdt__lwwSet(reg, val, ts, replica) {
  return acr_crdt__lwwMerge(reg, acr_crdt__makeLwwregister(val, ts, replica));
}

/** Read the current string value stored in an LWW-Register. */
/** @param {AcrCrdt__LWWRegister} reg @returns {string} */
function acr_crdt__lwwGet(reg) {
  return acr_crdt__lwwregisterVal(reg);
}

/** Read the winning timestamp stored in an LWW-Register. */
/** @param {AcrCrdt__LWWRegister} reg @returns {bigint} */
function acr_crdt__lwwTs(reg) {
  return acr_crdt__lwwregisterTs(reg);
}

/** Read the winning replica id stored in an LWW-Register. */
/** @param {AcrCrdt__LWWRegister} reg @returns {string} */
function acr_crdt__lwwReplica(reg) {
  return acr_crdt__lwwregisterReplica(reg);
}

/** Create an empty observed-remove set. */
/** @returns {AcrCrdt__ORSet} */
function acr_crdt__orsetNew() {
  return acr_crdt__makeOrset(new Map(), new Map(), new Map());
}

/** Format a collision-free length-prefixed dot tag "(replica, seq)". */
// local
/** @param {string} replica @param {bigint} seq @returns {string} */
function acr_crdt__makeDot(replica, seq) {
  return (al_str(al_len(replica)) + ":" + replica + ":" + al_str(seq));
}

/**
 * Add elem to the OR-Set from replica, minting a fresh (replica, clocks[replica] + 1) dot.
 * The decoder guarantees every dot is <= its replica clock, so the minted dot is fresh; a
 * replica whose clock reached crdt-fx-cap cannot mint and the state is returned unchanged.
 */
/** @param {AcrCrdt__ORSet} s @param {string} replica @param {string} elem @returns {AcrCrdt__ORSet} */
function acr_crdt__orsetAdd(s, replica, elem) {
  const clocks = acr_crdt__orsetClocks(s);
  const curSeq = al_map_get_or(clocks, replica, 0n);
  if ((curSeq >= acr_crdt__crdtFxCap())) {
    return s;
  } else {
    const nextSeq = al_wrap((1n + curSeq));
    const dot = acr_crdt__makeDot(replica, nextSeq);
    const adds = acr_crdt__orsetAdds(s);
    const curDots = al_map_get_or(adds, elem, new Map());
    const newDots = mapPut(curDots, dot, true);
    return acr_crdt__makeOrset(
      mapPut(adds, elem, newDots),
      acr_crdt__orsetTombstones(s),
      mapPut(clocks, replica, nextSeq)
    );
  }
}

/** Remove elem from the OR-Set by tombstoning all currently observed dots of elem. */
/** @param {AcrCrdt__ORSet} s @param {string} elem @returns {AcrCrdt__ORSet} */
function acr_crdt__orsetRemove(s, elem) {
  const adds = acr_crdt__orsetAdds(s);
  if (adds.has(elem)) {
    const edots = (adds.get(elem) ?? null);
    const newTombs = acr_crdt__unionBoolMaps(acr_crdt__orsetTombstones(s), edots);
    return acr_crdt__makeOrset(adds, newTombs, acr_crdt__orsetClocks(s));
  } else {
    return s;
  }
}

/** Return t iff at least one dot in ds is absent from tombstones. */
// local
/** @param {readonly string[]} ds @param {ReadonlyMap<string, boolean>} tombs @returns {boolean} */
function acr_crdt__anyLiveDot(ds, tombs) {
  if ((ds === null)) {
    return null;
  } else if ((!tombs.has(head(ds)))) {
    return true;
  } else {
    return acr_crdt__anyLiveDot(tail(ds), tombs);
  }
}

/** Return t iff elem is currently present (has at least one non-tombstoned dot). */
/** @param {AcrCrdt__ORSet} s @param {string} elem @returns {boolean} */
function acr_crdt__orsetContains(s, elem) {
  const adds = acr_crdt__orsetAdds(s);
  if (adds.has(elem)) {
    return acr_crdt__anyLiveDot(mapKeys((adds.get(elem) ?? null)), acr_crdt__orsetTombstones(s));
  } else {
    return null;
  }
}

/** Collect all elements in ks that have at least one live dot. */
// local
/** @param {readonly string[]} ks @param {ReadonlyMap<string, ReadonlyMap<string, boolean>>} adds @param {ReadonlyMap<string, boolean>} tombs @param {readonly string[]} acc @returns {readonly string[]} */
function acr_crdt__collectLiveElems(ks, adds, tombs, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const e = head(ks);
    const edots = (adds.get(e) ?? null);
    return acr_crdt__collectLiveElems(tail(ks), adds, tombs, (al_truthy(acr_crdt__anyLiveDot(mapKeys(edots), tombs)) ? cons(e, acc) : acc));
  }
}

/** Return the sorted list of all elements currently present in the OR-Set. */
/** @param {AcrCrdt__ORSet} s @returns {readonly string[]} */
function acr_crdt__orsetElements(s) {
  const adds = acr_crdt__orsetAdds(s);
  return acr_crdt__sortStrings(acr_crdt__collectLiveElems(mapKeys(adds), adds, acr_crdt__orsetTombstones(s), null));
}

/** Merge per-element dot sets from src into dst over keys ks. */
// local
/** @param {readonly string[]} ks @param {ReadonlyMap<string, ReadonlyMap<string, boolean>>} src @param {ReadonlyMap<string, ReadonlyMap<string, boolean>>} dst @returns {ReadonlyMap<string, ReadonlyMap<string, boolean>>} */
function acr_crdt__mergeAddsKeys(ks, src, dst) {
  if ((ks === null)) {
    return dst;
  } else {
    const k = head(ks);
    const sdots = (src.get(k) ?? null);
    const ndots = (
      dst.has(k)
        ? acr_crdt__unionBoolMaps((dst.get(k) ?? null), sdots)
        : acr_crdt__unionBoolMaps(sdots, new Map())
    );
    return acr_crdt__mergeAddsKeys(tail(ks), src, mapPut(dst, k, ndots));
  }
}

/** Semilattice join of two OR-Sets: union of adds, union of tombstones, pointwise max of clocks. */
/** @param {AcrCrdt__ORSet} a @param {AcrCrdt__ORSet} b @returns {AcrCrdt__ORSet} */
function acr_crdt__orsetMerge(a, b) {
  const adds1 = acr_crdt__mergeAddsKeys(mapKeys(acr_crdt__orsetAdds(a)), acr_crdt__orsetAdds(a), new Map());
  const adds2 = acr_crdt__mergeAddsKeys(mapKeys(acr_crdt__orsetAdds(b)), acr_crdt__orsetAdds(b), adds1);
  const tombs = acr_crdt__unionBoolMaps(acr_crdt__orsetTombstones(a), acr_crdt__orsetTombstones(b));
  const clocks = acr_crdt__mergeI64Maps(acr_crdt__orsetClocks(a), acr_crdt__orsetClocks(b));
  return acr_crdt__makeOrset(adds2, tombs, clocks);
}

/** Create an empty multi-value register with no concurrent values. */
/** @returns {AcrCrdt__MVRegister} */
function acr_crdt__mvregNew() {
  return acr_crdt__makeMvregister(null);
}

/** Compute the pointwise maximum vector clock across all entries in xs. */
// local
/** @param {readonly AcrCrdt__MVEntry[]} xs @param {ReadonlyMap<string, bigint>} acc @returns {ReadonlyMap<string, bigint>} */
function acr_crdt__vcLubEntries(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return acr_crdt__vcLubEntries(tail(xs), acr_crdt__mergeI64Maps(acc, acr_crdt__mventryVc(head(xs))));
  }
}

/**
 * Write val from replica, advancing the least upper bound of all observed vector clocks.
 * A replica whose clock component reached crdt-fx-cap cannot advance; the register is returned unchanged.
 */
/** @param {AcrCrdt__MVRegister} reg @param {string} replica @param {string} val @returns {AcrCrdt__MVRegister} */
function acr_crdt__mvregSet(reg, replica, val) {
  const lub = acr_crdt__vcLubEntries(acr_crdt__mvregisterEntries(reg), new Map());
  const curC = al_map_get_or(lub, replica, 0n);
  if ((curC >= acr_crdt__crdtFxCap())) {
    return reg;
  } else {
    return acr_crdt__makeMvregister([acr_crdt__makeMventry(mapPut(lub, replica, al_wrap((1n + curC))), val)]);
  }
}

/** Extract the list of values from MVEntry records. */
// local
/** @param {readonly AcrCrdt__MVEntry[]} xs @param {readonly string[]} acc @returns {readonly string[]} */
function acr_crdt__mvExtractVals(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return acr_crdt__mvExtractVals(tail(xs), cons(acr_crdt__mventryVal(head(xs)), acc));
  }
}

/** Return the sorted list of all currently concurrent values in the MV-Register. */
/** @param {AcrCrdt__MVRegister} reg @returns {readonly string[]} */
function acr_crdt__mvregGet(reg) {
  return acr_crdt__sortStrings(acr_crdt__mvExtractVals(acr_crdt__mvregisterEntries(reg), null));
}

/** Precomputed canonical key and positive vector-clock summary for one MVEntry during normalization. */
class AcrCrdt__MVPrep {
  constructor(key, entry, vc, pairs, cnt, sum, pk, pv) {
    this.key = key;
    this.entry = entry;
    this.vc = vc;
    this.pairs = pairs;
    this.cnt = cnt;
    this.sum = sum;
    this.pk = pk;
    this.pv = pv;
    Object.freeze(this);
  }
}

/**
 * Single-pass scan over sorted vector-clock keys building the canonical key string, positive (k . v) pairs,
 * positive count, saturating sum, and peak component (pk, pv) for O(1) non-domination rejection.
 */
// local
/** @param {readonly string[]} ks @param {ReadonlyMap<string, bigint>} vc @param {readonly string[]} chunks @param {readonly [string, bigint][]} pairs @param {bigint} cnt @param {bigint} sum_2 @param {string} pk @param {bigint} pv @returns {[string, readonly [string, bigint][], bigint, bigint, string, bigint]} */
function acr_crdt__prepVcLoop(ks, vc, chunks, pairs, cnt, sum_2, pk, pv) {
  if ((ks === null)) {
    return [acr_crdt__joinChunks(chunks, ""), pairs, cnt, sum_2, pk, pv];
  } else {
    const k = head(ks);
    const v = al_map_get_or(vc, k, 0n);
    const chunk = (al_str(al_len(k)) + ":" + k + "=" + al_str(v) + ";");
    if ((v > 0n)) {
      const better = al_bool((v > pv));
      return acr_crdt__prepVcLoop(tail(ks), vc, cons(chunk, chunks), cons(cons(k, v), pairs), al_wrap((cnt + 1n)), acr_crdt__satAdd(sum_2, v), (al_truthy(better) ? k : pk), (al_truthy(better) ? v : pv));
    } else {
      return acr_crdt__prepVcLoop(tail(ks), vc, cons(chunk, chunks), pairs, cnt, sum_2, pk, pv);
    }
  }
}

/** Precompute canonical key and vector-clock summary for one MVEntry once before sorting and filtering. */
// local
/** @param {AcrCrdt__MVEntry} e @returns {AcrCrdt__MVPrep} */
function acr_crdt__prepMventry(e) {
  const vc = acr_crdt__mventryVc(e);
  const v = acr_crdt__mventryVal(e);
  const [cks, pairs, cnt, sum_2, pk, pv] = acr_crdt__prepVcLoop(acr_crdt__sortStrings(mapKeys(vc)), vc, null, null, 0n, 0n, "", 0n);
  return acr_crdt__makeMvprep(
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
/** @param {readonly [string, bigint][]} ps @param {ReadonlyMap<string, bigint>} b @returns {boolean} */
function acr_crdt__prepVcLeq(ps, b) {
  if ((ps === null)) {
    return true;
  } else if ((tail(head(ps)) > al_map_get_or(b, head(head(ps)), 0n))) {
    return null;
  } else {
    return acr_crdt__prepVcLeq(tail(ps), b);
  }
}

/** Return t iff prepared entry a is strictly causally dominated by prepared entry b. */
// local
/** @param {AcrCrdt__MVPrep} a @param {AcrCrdt__MVPrep} b @returns {boolean} */
function acr_crdt__prepVcLt(a, b) {
  const sa = acr_crdt__mvprepSum(a);
  const sb = acr_crdt__mvprepSum(b);
  const pv = acr_crdt__mvprepPv(a);
  if ((acr_crdt__mvprepCnt(a) > acr_crdt__mvprepCnt(b))) {
    return null;
  } else if ((sa > sb)) {
    return null;
  } else if (((sa === sb) && (sb < acr_crdt__crdtFxCap()))) {
    return null;
  } else if (((pv > 0n) && (pv > al_map_get_or(acr_crdt__mvprepVc(b), acr_crdt__mvprepPk(a), 0n)))) {
    return null;
  } else if ((!(al_truthy(acr_crdt__prepVcLeq(acr_crdt__mvprepPairs(a), acr_crdt__mvprepVc(b)))))) {
    return null;
  } else if ((sa < sb)) {
    return true;
  } else {
    return al_bool((!(al_truthy(acr_crdt__prepVcLeq(acr_crdt__mvprepPairs(b), acr_crdt__mvprepVc(a))))));
  }
}

/** Return t iff prepared entry p is strictly dominated by any entry in all. */
// local
/** @param {AcrCrdt__MVPrep} p @param {readonly AcrCrdt__MVPrep[]} all @returns {boolean} */
function acr_crdt__prepDominated(p, all) {
  if ((all === null)) {
    return null;
  } else if (al_truthy(acr_crdt__prepVcLt(p, head(all)))) {
    return true;
  } else {
    return acr_crdt__prepDominated(p, tail(all));
  }
}

/** Filter prepared entries xs, keeping only entries not strictly dominated by any entry in all. */
// local
/** @param {readonly AcrCrdt__MVPrep[]} xs @param {readonly AcrCrdt__MVPrep[]} all @param {readonly AcrCrdt__MVEntry[]} acc @returns {readonly AcrCrdt__MVEntry[]} */
function acr_crdt__filterMaximalPrep(xs, all, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    const p = head(xs);
    return acr_crdt__filterMaximalPrep(tail(xs), all, (al_truthy(acr_crdt__prepDominated(p, all)) ? acc : cons(acr_crdt__mvprepEntry(p), acc)));
  }
}

/** Reverse-append MVEntry list onto tail. */
// local
/** @param {readonly AcrCrdt__MVEntry[]} xs @param {readonly AcrCrdt__MVEntry[]} tail_2 @returns {readonly AcrCrdt__MVEntry[]} */
function acr_crdt__revAppendMv(xs, tail_2) {
  if ((xs === null)) {
    return tail_2;
  } else {
    return acr_crdt__revAppendMv(tail(xs), cons(head(xs), tail_2));
  }
}

/** Reverse-append MVPrep list onto tail. */
// local
/** @param {readonly AcrCrdt__MVPrep[]} xs @param {readonly AcrCrdt__MVPrep[]} tail_2 @returns {readonly AcrCrdt__MVPrep[]} */
function acr_crdt__revAppendPrep(xs, tail_2) {
  if ((xs === null)) {
    return tail_2;
  } else {
    return acr_crdt__revAppendPrep(tail(xs), cons(head(xs), tail_2));
  }
}

/** Append two MVEntry lists in O(1) stack via two tail-recursive reverse-appends. */
// local
/** @param {readonly AcrCrdt__MVEntry[]} a @param {readonly AcrCrdt__MVEntry[]} b @returns {readonly AcrCrdt__MVEntry[]} */
function acr_crdt__appendMventries(a, b) {
  return acr_crdt__revAppendMv(acr_crdt__revAppendMv(a, null), b);
}

/** Merge two ascending MVPrep lists using precomputed canonical keys (zero key recomputation). */
// local
/** @param {readonly AcrCrdt__MVPrep[]} a @param {readonly AcrCrdt__MVPrep[]} b @param {readonly AcrCrdt__MVPrep[]} acc @returns {readonly AcrCrdt__MVPrep[]} */
function acr_crdt__mergePrepLists(a, b, acc) {
  if ((a === null)) {
    return acr_crdt__revAppendPrep(acc, b);
  } else if ((b === null)) {
    return acr_crdt__revAppendPrep(acc, a);
  } else if (al_truthy(acr_crdt__strLt(acr_crdt__mvprepKey(head(b)), acr_crdt__mvprepKey(head(a))))) {
    return acr_crdt__mergePrepLists(a, tail(b), cons(head(b), acc));
  } else {
    return acr_crdt__mergePrepLists(tail(a), b, cons(head(a), acc));
  }
}

/** Wrap each prepared MVEntry in a singleton run for bottom-up merge sort. */
// local
/** @param {readonly AcrCrdt__MVEntry[]} xs @param {readonly (readonly AcrCrdt__MVPrep[])[]} acc @returns {readonly (readonly AcrCrdt__MVPrep[])[]} */
function acr_crdt__msortPrepInit(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return acr_crdt__msortPrepInit(tail(xs), cons([acr_crdt__prepMventry(head(xs))], acc));
  }
}

/** Perform one pairwise merge pass over sorted MVPrep runs. */
// local
/** @param {readonly (readonly AcrCrdt__MVPrep[])[]} runs @param {readonly (readonly AcrCrdt__MVPrep[])[]} acc @returns {readonly (readonly AcrCrdt__MVPrep[])[]} */
function acr_crdt__msortPrepPass(runs, acc) {
  if ((runs === null)) {
    return acc;
  } else if ((tail(runs) === null)) {
    return cons(head(runs), acc);
  } else {
    return acr_crdt__msortPrepPass(tail(tail(runs)), cons(acr_crdt__mergePrepLists(head(runs), head(tail(runs)), null), acc));
  }
}

/** Repeatedly merge MVPrep runs until one sorted list remains. */
// local
/** @param {readonly (readonly AcrCrdt__MVPrep[])[]} runs @returns {readonly AcrCrdt__MVPrep[]} */
function acr_crdt__msortPrepAll(runs) {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return acr_crdt__msortPrepAll(acr_crdt__msortPrepPass(runs, null));
  }
}

/** Deduplicate adjacent equal precomputed keys in a sorted MVPrep list. */
// local
/** @param {readonly AcrCrdt__MVPrep[]} xs @param {(string | null)} prevKey @param {readonly AcrCrdt__MVPrep[]} acc @returns {readonly AcrCrdt__MVPrep[]} */
function acr_crdt__dedupSortedPrep(xs, prevKey, acc) {
  if ((xs === null)) {
    return acr_crdt__revAppendPrep(acc, null);
  } else {
    const p = head(xs);
    const k = acr_crdt__mvprepKey(p);
    if (((!(prevKey === null)) && al_equal(k, prevKey))) {
      return acr_crdt__dedupSortedPrep(tail(xs), prevKey, acc);
    } else {
      return acr_crdt__dedupSortedPrep(tail(xs), k, cons(p, acc));
    }
  }
}

/** Canonical MV entry set: precompute keys/summaries once, sort, deduplicate, and keep maximal entries. */
// local
/** @param {readonly AcrCrdt__MVEntry[]} xs @returns {readonly AcrCrdt__MVEntry[]} */
function acr_crdt__mvNormalize(xs) {
  if (((xs === null) || (tail(xs) === null))) {
    return xs;
  } else {
    const sorted = acr_crdt__msortPrepAll(acr_crdt__msortPrepInit(xs, null));
    const uniq = acr_crdt__dedupSortedPrep(sorted, null, null);
    const maxed = acr_crdt__filterMaximalPrep(uniq, uniq, null);
    return acr_crdt__revAppendMv(maxed, null);
  }
}

/** Semilattice join of two MV-Registers: maximal undominated (vc, val) entries, sorted and deduplicated. */
/** @param {AcrCrdt__MVRegister} a @param {AcrCrdt__MVRegister} b @returns {AcrCrdt__MVRegister} */
function acr_crdt__mvregMerge(a, b) {
  return acr_crdt__makeMvregister(acr_crdt__mvNormalize(acr_crdt__appendMventries(acr_crdt__mvregisterEntries(a), acr_crdt__mvregisterEntries(b))));
}

/** Encode a string with length prefix "<len>:<bytes>". */
// local
/** @param {string} s @returns {string} */
function acr_crdt__encStr(s) {
  return (al_str(al_len(s)) + ":" + s);
}

/** Encode a signed fixnum terminated by ";". */
// local
/** @param {bigint} n @returns {string} */
function acr_crdt__encI64(n) {
  return (al_str(n) + ";");
}

/**
 * Parse canonical unsigned decimal digits from pos up to byte delim (-1 means end of string),
 * rejecting empty input, leading zeros, and any value above crdt-fx-cap before it can overflow.
 */
// local
/** @param {string} s @param {bigint} pos @param {bigint} n @param {bigint} delim @param {bigint} acc @param {bigint} ndig @returns {([bigint, bigint] | null)} */
function acr_crdt__decUintUntil(s, pos, n, delim, acc, ndig) {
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
      } else if ((acc > al_wrap(al_div(al_wrap((acr_crdt__crdtFxCap() - d)), 10n)))) {
        return null;
      } else {
        return acr_crdt__decUintUntil(s, al_wrap((pos + 1n)), n, delim, al_wrap((al_wrap((acc * 10n)) + d)), al_wrap((ndig + 1n)));
      }
    } else {
      return null;
    }
  }
}

/** Decode a ";"-terminated canonical signed integer in [-cap, cap] starting at pos ("-0" is rejected). */
// local
/** @param {string} s @param {bigint} pos @returns {([bigint, bigint] | null)} */
function acr_crdt__decI64(s, pos) {
  const n = al_len(s);
  if ((pos >= n)) {
    return null;
  } else if ((al_at(s, pos) === 45n)) {
    const r = acr_crdt__decUintUntil(s, al_wrap((pos + 1n)), n, 59n, 0n, 0n);
    if (((r === null) || (head(r) === 0n))) {
      return null;
    } else {
      return cons(al_wrap((0n - head(r))), tail(r));
    }
  } else {
    return acr_crdt__decUintUntil(s, pos, n, 59n, 0n, 0n);
  }
}

/** Decode a ";"-terminated element count, rejecting counts larger than the bytes remaining after it. */
// local
/** @param {string} s @param {bigint} pos @returns {([bigint, bigint] | null)} */
function acr_crdt__decCount(s, pos) {
  const r = acr_crdt__decUintUntil(s, pos, al_len(s), 59n, 0n, 0n);
  if (((r === null) || (head(r) > al_wrap((al_len(s) - tail(r)))))) {
    return null;
  } else {
    return r;
  }
}

/** Decode a length-prefixed string "<len>:<bytes>" starting at pos, bounds-checked without overflow. */
// local
/** @param {string} s @param {bigint} pos @returns {([string, bigint] | null)} */
function acr_crdt__decStr(s, pos) {
  const n = al_len(s);
  const lr = acr_crdt__decUintUntil(s, pos, n, 58n, 0n, 0n);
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
/** @param {(string | null)} prev @param {string} k @returns {boolean} */
function acr_crdt__keyFollows(prev, k) {
  return ((prev === null) ? true : acr_crdt__strLt(prev, k));
}

/** Encode sorted keys of a (map str i64) into chunks. */
// local
/** @param {readonly string[]} ks @param {ReadonlyMap<string, bigint>} m @param {readonly string[]} acc @returns {readonly string[]} */
function acr_crdt__encI64MapLoop(ks, m, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return acr_crdt__encI64MapLoop(tail(ks), m, cons(acr_crdt__encI64(al_map_get_or(m, k, 0n)), cons(acr_crdt__encStr(k), acc)));
  }
}

/** Encode a (map str i64) deterministically with count prefix. */
// local
/** @param {ReadonlyMap<string, bigint>} m @returns {string} */
function acr_crdt__encI64Map(m) {
  const ks = acr_crdt__sortStrings(mapKeys(m));
  const chunks = acr_crdt__encI64MapLoop(ks, m, [acr_crdt__encI64(al_len(ks))]);
  return acr_crdt__joinChunks(chunks, "");
}

/** Decode rem entries of a canonical (map str i64): strictly ascending keys, values in [1, cap]. */
// local
/** @param {string} s @param {bigint} pos @param {bigint} rem @param {(string | null)} prev @param {ReadonlyMap<string, bigint>} acc @returns {([ReadonlyMap<string, bigint>, bigint] | null)} */
function acr_crdt__decI64MapLoop(s, pos, rem, prev, acc) {
  if ((rem === 0n)) {
    return cons(acc, pos);
  } else {
    const kr = acr_crdt__decStr(s, pos);
    if (((kr === null) || (!(al_truthy(acr_crdt__keyFollows(prev, head(kr))))))) {
      return null;
    } else {
      const vr = acr_crdt__decI64(s, tail(kr));
      if (((vr === null) || (head(vr) <= 0n))) {
        return null;
      } else {
        return acr_crdt__decI64MapLoop(s, tail(vr), al_wrap((rem - 1n)), head(kr), mapPut(acc, head(kr), head(vr)));
      }
    }
  }
}

/** Decode a count-prefixed canonical positive (map str i64) starting at pos. */
// local
/** @param {string} s @param {bigint} pos @returns {([ReadonlyMap<string, bigint>, bigint] | null)} */
function acr_crdt__decI64Map(s, pos) {
  const cr = acr_crdt__decCount(s, pos);
  if ((cr === null)) {
    return null;
  } else {
    return acr_crdt__decI64MapLoop(s, tail(cr), head(cr), null, new Map());
  }
}

/** Encode sorted keys of a (map str bool) set into chunks. */
// local
/** @param {readonly string[]} ks @param {readonly string[]} acc @returns {readonly string[]} */
function acr_crdt__encBoolMapLoop(ks, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    return acr_crdt__encBoolMapLoop(tail(ks), cons(acr_crdt__encStr(head(ks)), acc));
  }
}

/** Encode a (map str bool) set deterministically with count prefix. */
// local
/** @param {ReadonlyMap<string, boolean>} m @returns {string} */
function acr_crdt__encBoolMap(m) {
  const ks = acr_crdt__sortStrings(mapKeys(m));
  const chunks = acr_crdt__encBoolMapLoop(ks, [acr_crdt__encI64(al_len(ks))]);
  return acr_crdt__joinChunks(chunks, "");
}

/** Decode rem strictly ascending keys of a (map str bool) set starting at pos. */
// local
/** @param {string} s @param {bigint} pos @param {bigint} rem @param {(string | null)} prev @param {ReadonlyMap<string, boolean>} acc @returns {([ReadonlyMap<string, boolean>, bigint] | null)} */
function acr_crdt__decBoolMapLoop(s, pos, rem, prev, acc) {
  if ((rem === 0n)) {
    return cons(acc, pos);
  } else {
    const kr = acr_crdt__decStr(s, pos);
    if (((kr === null) || (!(al_truthy(acr_crdt__keyFollows(prev, head(kr))))))) {
      return null;
    } else {
      return acr_crdt__decBoolMapLoop(s, tail(kr), al_wrap((rem - 1n)), head(kr), mapPut(acc, head(kr), true));
    }
  }
}

/** Decode a count-prefixed canonical (map str bool) set starting at pos. */
// local
/** @param {string} s @param {bigint} pos @returns {([ReadonlyMap<string, boolean>, bigint] | null)} */
function acr_crdt__decBoolMap(s, pos) {
  const cr = acr_crdt__decCount(s, pos);
  if ((cr === null)) {
    return null;
  } else {
    return acr_crdt__decBoolMapLoop(s, tail(cr), head(cr), null, new Map());
  }
}

/** Check whether wire string s begins with 4-byte magic prefix tag. */
// local
/** @param {string} s @param {string} tag @returns {boolean} */
function acr_crdt__hasMagic(s, tag) {
  return (al_bool((al_len(s) >= 4n)) && al_equal(al_sub(s, 0n, 4n), tag));
}

/** Encode a GCounter to a canonical wire string. */
/** @param {AcrCrdt__GCounter} gc @returns {string} */
function acr_crdt__gcounterEncode(gc) {
  return ("GC1;" + acr_crdt__encI64Map(acr_crdt__gcounterCounts(gc)));
}

/** Decode a GCounter from a wire string, returning nil on malformed or non-canonical input. */
/** @param {string} s @returns {(AcrCrdt__GCounter | null)} */
function acr_crdt__gcounterDecode(s) {
  if ((!(al_truthy(acr_crdt__hasMagic(s, "GC1;"))))) {
    return null;
  } else {
    const r = acr_crdt__decI64Map(s, 4n);
    if (((!(r === null)) && (tail(r) === al_len(s)))) {
      return acr_crdt__makeGcounter(head(r));
    } else {
      return null;
    }
  }
}

/** Encode a PNCounter to a canonical wire string. */
/** @param {AcrCrdt__PNCounter} pn @returns {string} */
function acr_crdt__pncounterEncode(pn) {
  return ("PN1;" + acr_crdt__encI64Map(acr_crdt__gcounterCounts(acr_crdt__pncounterPos(pn))) + acr_crdt__encI64Map(acr_crdt__gcounterCounts(acr_crdt__pncounterNeg(pn))));
}

/** Decode a PNCounter from a wire string, returning nil on malformed or non-canonical input. */
/** @param {string} s @returns {(AcrCrdt__PNCounter | null)} */
function acr_crdt__pncounterDecode(s) {
  if ((!(al_truthy(acr_crdt__hasMagic(s, "PN1;"))))) {
    return null;
  } else {
    const r1 = acr_crdt__decI64Map(s, 4n);
    if ((r1 === null)) {
      return null;
    } else {
      const r2 = acr_crdt__decI64Map(s, tail(r1));
      if (((!(r2 === null)) && (tail(r2) === al_len(s)))) {
        return acr_crdt__makePncounter(acr_crdt__makeGcounter(head(r1)), acr_crdt__makeGcounter(head(r2)));
      } else {
        return null;
      }
    }
  }
}

/** Encode an LWWRegister to a canonical wire string. */
/** @param {AcrCrdt__LWWRegister} reg @returns {string} */
function acr_crdt__lwwEncode(reg) {
  return ("LW1;" + acr_crdt__encStr(acr_crdt__lwwregisterVal(reg)) + acr_crdt__encI64(acr_crdt__lwwregisterTs(reg)) + acr_crdt__encStr(acr_crdt__lwwregisterReplica(reg)));
}

/** Decode an LWWRegister from a wire string, returning nil on malformed or out-of-range input. */
/** @param {string} s @returns {(AcrCrdt__LWWRegister | null)} */
function acr_crdt__lwwDecode(s) {
  if ((!(al_truthy(acr_crdt__hasMagic(s, "LW1;"))))) {
    return null;
  } else {
    const vr = acr_crdt__decStr(s, 4n);
    if ((vr === null)) {
      return null;
    } else {
      const tr = acr_crdt__decI64(s, tail(vr));
      if ((tr === null)) {
        return null;
      } else {
        const rr = acr_crdt__decStr(s, tail(tr));
        if (((!(rr === null)) && (tail(rr) === al_len(s)))) {
          return acr_crdt__makeLwwregister(head(vr), head(tr), head(rr));
        } else {
          return null;
        }
      }
    }
  }
}

/** Encode sorted element->dots entries of an ORSet into chunks. */
// local
/** @param {readonly string[]} ks @param {ReadonlyMap<string, ReadonlyMap<string, boolean>>} adds @param {readonly string[]} acc @returns {readonly string[]} */
function acr_crdt__encOrsetAddsLoop(ks, adds, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return acr_crdt__encOrsetAddsLoop(tail(ks), adds, cons(acr_crdt__encBoolMap((adds.get(k) ?? null)), cons(acr_crdt__encStr(k), acc)));
  }
}

/** Encode an ORSet to a canonical wire string. */
/** @param {AcrCrdt__ORSet} os @returns {string} */
function acr_crdt__orsetEncode(os) {
  const adds = acr_crdt__orsetAdds(os);
  const ks = acr_crdt__sortStrings(mapKeys(adds));
  const chunks = acr_crdt__encOrsetAddsLoop(ks, adds, [acr_crdt__encI64(al_len(ks)), "OR1;"]);
  return (acr_crdt__joinChunks(chunks, "") + acr_crdt__encBoolMap(acr_crdt__orsetTombstones(os)) + acr_crdt__encI64Map(acr_crdt__orsetClocks(os)));
}

/** Decode rem element->dots entries (strictly ascending elements, non-empty dot sets) starting at pos. */
// local
/** @param {string} s @param {bigint} pos @param {bigint} rem @param {(string | null)} prev @param {ReadonlyMap<string, ReadonlyMap<string, boolean>>} acc @returns {([ReadonlyMap<string, ReadonlyMap<string, boolean>>, bigint] | null)} */
function acr_crdt__decOrsetAddsLoop(s, pos, rem, prev, acc) {
  if ((rem === 0n)) {
    return cons(acc, pos);
  } else {
    const kr = acr_crdt__decStr(s, pos);
    if (((kr === null) || (!(al_truthy(acr_crdt__keyFollows(prev, head(kr))))))) {
      return null;
    } else {
      const dr = acr_crdt__decBoolMap(s, tail(kr));
      if (((dr === null) || (mapKeys(head(dr)) === null))) {
        return null;
      } else {
        return acr_crdt__decOrsetAddsLoop(s, tail(dr), al_wrap((rem - 1n)), head(kr), mapPut(acc, head(kr), head(dr)));
      }
    }
  }
}

/** Parse a canonical dot "<len>:<replica>:<seq>" into (replica . seq) with seq in [1, cap], or nil. */
// local
/** @param {string} d @returns {([string, bigint] | null)} */
function acr_crdt__parseDot(d) {
  const n = al_len(d);
  const rr = acr_crdt__decStr(d, 0n);
  if (((rr === null) || (tail(rr) >= n) || (!(al_at(d, tail(rr)) === 58n)))) {
    return null;
  } else {
    const sr = acr_crdt__decUintUntil(d, al_wrap((tail(rr) + 1n)), n, -1n, 0n, 0n);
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
/** @param {readonly string[]} ds @param {ReadonlyMap<string, bigint>} clocks @param {ReadonlyMap<string, boolean>} seen @returns {(ReadonlyMap<string, boolean> | null)} */
function acr_crdt__checkDots(ds, clocks, seen) {
  if ((ds === null)) {
    return seen;
  } else {
    const d = head(ds);
    const pd = acr_crdt__parseDot(d);
    if ((pd === null)) {
      return null;
    } else if ((tail(pd) > al_map_get_or(clocks, head(pd), 0n))) {
      return null;
    } else if (seen.has(d)) {
      return null;
    } else {
      return acr_crdt__checkDots(tail(ds), clocks, mapPut(seen, d, true));
    }
  }
}

/** Validate the dot sets of every element in ks, returning all owned dots or nil on violation. */
// local
/** @param {readonly string[]} ks @param {ReadonlyMap<string, ReadonlyMap<string, boolean>>} adds @param {ReadonlyMap<string, bigint>} clocks @param {ReadonlyMap<string, boolean>} seen @returns {(ReadonlyMap<string, boolean> | null)} */
function acr_crdt__checkElemDots(ks, adds, clocks, seen) {
  if ((ks === null)) {
    return seen;
  } else {
    const r = acr_crdt__checkDots(mapKeys((adds.get(head(ks)) ?? null)), clocks, seen);
    if ((r === null)) {
      return null;
    } else {
      return acr_crdt__checkElemDots(tail(ks), adds, clocks, r);
    }
  }
}

/** Return t iff every key in ks is present in the set m. */
// local
/** @param {readonly string[]} ks @param {ReadonlyMap<string, boolean>} m @returns {boolean} */
function acr_crdt__allKeysIn(ks, m) {
  if ((ks === null)) {
    return true;
  } else if ((!m.has(head(ks)))) {
    return null;
  } else {
    return acr_crdt__allKeysIn(tail(ks), m);
  }
}

/**
 * ORSet clock invariant: dots are canonical, owned by one element, covered by clocks (so orset-add
 * always mints a fresh dot), and every tombstone is an observed dot.
 */
// local
/** @param {ReadonlyMap<string, ReadonlyMap<string, boolean>>} adds @param {ReadonlyMap<string, boolean>} tombs @param {ReadonlyMap<string, bigint>} clocks @returns {boolean} */
function acr_crdt__orsetWireValid(adds, tombs, clocks) {
  const seen = acr_crdt__checkElemDots(mapKeys(adds), adds, clocks, new Map());
  return ((!(seen === null)) ? acr_crdt__allKeysIn(mapKeys(tombs), seen) : null);
}

/** Decode an ORSet from a wire string, returning nil on malformed input or a clock-invariant violation. */
/** @param {string} s @returns {(AcrCrdt__ORSet | null)} */
function acr_crdt__orsetDecode(s) {
  if ((!(al_truthy(acr_crdt__hasMagic(s, "OR1;"))))) {
    return null;
  } else {
    const cr = acr_crdt__decCount(s, 4n);
    if ((cr === null)) {
      return null;
    } else {
      const ar = acr_crdt__decOrsetAddsLoop(s, tail(cr), head(cr), null, new Map());
      if ((ar === null)) {
        return null;
      } else {
        const tr = acr_crdt__decBoolMap(s, tail(ar));
        if ((tr === null)) {
          return null;
        } else {
          const clr = acr_crdt__decI64Map(s, tail(tr));
          if (((!(clr === null)) &&
            (tail(clr) === al_len(s)) &&
            al_truthy(acr_crdt__orsetWireValid(head(ar), head(tr), head(clr))))) {
            return acr_crdt__makeOrset(head(ar), head(tr), head(clr));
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
/** @param {readonly AcrCrdt__MVEntry[]} xs @param {readonly string[]} acc @returns {readonly string[]} */
function acr_crdt__encMvEntriesLoop(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    const e = head(xs);
    return acr_crdt__encMvEntriesLoop(tail(xs), cons(
      acr_crdt__encStr(acr_crdt__mventryVal(e)),
      cons(acr_crdt__encI64Map(acr_crdt__mventryVc(e)), acc)
    ));
  }
}

/** Encode an MVRegister to a canonical wire string. */
/** @param {AcrCrdt__MVRegister} mv @returns {string} */
function acr_crdt__mvregEncode(mv) {
  const xs = acr_crdt__mvregisterEntries(mv);
  const chunks = acr_crdt__encMvEntriesLoop(xs, [acr_crdt__encI64(al_len(xs)), "MV1;"]);
  return acr_crdt__joinChunks(chunks, "");
}

/** Decode rem MVEntry items (each with a non-empty positive vector clock) under total vc-budget starting at pos. */
// local
/** @param {string} s @param {bigint} pos @param {bigint} rem @param {bigint} vcBudget @param {readonly AcrCrdt__MVEntry[]} acc @returns {([readonly AcrCrdt__MVEntry[], bigint] | null)} */
function acr_crdt__decMvEntriesLoop(s, pos, rem, vcBudget, acc) {
  if ((rem === 0n)) {
    return cons(acc, pos);
  } else {
    const cr = acr_crdt__decCount(s, pos);
    if (((cr === null) || (head(cr) <= 0n) || (head(cr) > vcBudget))) {
      return null;
    } else {
      const vcr = acr_crdt__decI64MapLoop(s, tail(cr), head(cr), null, new Map());
      if ((vcr === null)) {
        return null;
      } else {
        const vr = acr_crdt__decStr(s, tail(vcr));
        if ((vr === null)) {
          return null;
        } else {
          return acr_crdt__decMvEntriesLoop(s, tail(vr), al_wrap((rem - 1n)), al_wrap((vcBudget - head(cr))), cons(acr_crdt__makeMventry(head(vcr), head(vr)), acc));
        }
      }
    }
  }
}

/**
 * Decode an MVRegister (at most crdt-mv-max-entries entries and crdt-mv-max-vc-entries total VC components),
 * normalizing to the canonical maximal antichain so decoded states merge associatively and idempotently.
 */
/** @param {string} s @returns {(AcrCrdt__MVRegister | null)} */
function acr_crdt__mvregDecode(s) {
  if ((!(al_truthy(acr_crdt__hasMagic(s, "MV1;"))))) {
    return null;
  } else {
    const cr = acr_crdt__decCount(s, 4n);
    if (((cr === null) || (head(cr) > acr_crdt__crdtMvMaxEntries()))) {
      return null;
    } else {
      const er = acr_crdt__decMvEntriesLoop(s, tail(cr), head(cr), acr_crdt__crdtMvMaxVcEntries(), null);
      if (((!(er === null)) && (tail(er) === al_len(s)))) {
        return acr_crdt__makeMvregister(acr_crdt__mvNormalize(head(er)));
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
/** @param {AcrCrdt__CrdtVal} v @returns {bigint} */
function acr_crdt__crdtTagRank(v) {
  const __xar_m = v;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrCrdt__CrdtGCounter")) {
    return 0n;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrCrdt__CrdtPNCounter")) {
    return 1n;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrCrdt__CrdtLWW")) {
    return 2n;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrCrdt__CrdtORSet")) {
    return 3n;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrCrdt__CrdtMVReg")) {
    return 4n;
  }
  return null;
}

/** Return t iff a and b carry the same CrdtVal variant (so an update is a compatible merge). */
/** @param {AcrCrdt__CrdtVal} a @param {AcrCrdt__CrdtVal} b @returns {boolean} */
function acr_crdt__crdtSameVariant(a, b) {
  return al_bool((acr_crdt__crdtTagRank(a) === acr_crdt__crdtTagRank(b)));
}

/** Generate a typed join arm per variant; an unexpected second tag keeps the original state. */
// macro
function acr_crdt__crdtJoinVariants(a, b, ...variants) {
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
/** @param {AcrCrdt__CrdtVal} a @param {AcrCrdt__CrdtVal} b @returns {AcrCrdt__CrdtVal} */
function acr_crdt__crdtMergeSame(a, b) {
  return acr_crdt__crdtJoinVariants(a, b, AcrCrdt__CrdtGCounter(acr_crdt__gcounterMerge), AcrCrdt__CrdtPNCounter(acr_crdt__pncounterMerge), AcrCrdt__CrdtLWW(acr_crdt__lwwMerge), AcrCrdt__CrdtORSet(acr_crdt__orsetMerge), AcrCrdt__CrdtMVReg(acr_crdt__mvregMerge));
}

/**
 * Join two tagged CrdtVal states as an ordinal sum: same variants merge, otherwise the higher
 * crdt-tag-rank variant wins, so merge(a, b) == merge(b, a) and every gossip key converges.
 */
/** @param {AcrCrdt__CrdtVal} a @param {AcrCrdt__CrdtVal} b @returns {AcrCrdt__CrdtVal} */
function acr_crdt__crdtMerge(a, b) {
  const ra = acr_crdt__crdtTagRank(a);
  const rb = acr_crdt__crdtTagRank(b);
  if ((ra < rb)) {
    return b;
  } else if ((ra > rb)) {
    return a;
  } else {
    return acr_crdt__crdtMergeSame(a, b);
  }
}

/** Encode any tagged CrdtVal to a canonical self-describing wire string. */
/** @param {AcrCrdt__CrdtVal} v @returns {string} */
function acr_crdt__crdtEncode(v) {
  const __xar_m = v;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrCrdt__CrdtGCounter")) {
    const g = __xar_m.gc;
    return acr_crdt__gcounterEncode(g);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrCrdt__CrdtPNCounter")) {
    const p = __xar_m.pn;
    return acr_crdt__pncounterEncode(p);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrCrdt__CrdtLWW")) {
    const r = __xar_m.reg;
    return acr_crdt__lwwEncode(r);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrCrdt__CrdtORSet")) {
    const o = __xar_m.os;
    return acr_crdt__orsetEncode(o);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrCrdt__CrdtMVReg")) {
    const m = __xar_m.mv;
    return acr_crdt__mvregEncode(m);
  }
  return null;
}

/** Decode any tagged CrdtVal from a self-describing wire string, returning nil on failure. */
/** @param {string} s @returns {(AcrCrdt__CrdtVal | null)} */
function acr_crdt__crdtDecode(s) {
  if (al_truthy(acr_crdt__hasMagic(s, "GC1;"))) {
    const r = acr_crdt__gcounterDecode(s);
    if ((r === null)) {
      return null;
    } else {
      return AcrCrdt__CrdtGCounter(r);
    }
  } else if (al_truthy(acr_crdt__hasMagic(s, "PN1;"))) {
    const r = acr_crdt__pncounterDecode(s);
    if ((r === null)) {
      return null;
    } else {
      return AcrCrdt__CrdtPNCounter(r);
    }
  } else if (al_truthy(acr_crdt__hasMagic(s, "LW1;"))) {
    const r = acr_crdt__lwwDecode(s);
    if ((r === null)) {
      return null;
    } else {
      return AcrCrdt__CrdtLWW(r);
    }
  } else if (al_truthy(acr_crdt__hasMagic(s, "OR1;"))) {
    const r = acr_crdt__orsetDecode(s);
    if ((r === null)) {
      return null;
    } else {
      return AcrCrdt__CrdtORSet(r);
    }
  } else if (al_truthy(acr_crdt__hasMagic(s, "MV1;"))) {
    const r = acr_crdt__mvregDecode(s);
    if ((r === null)) {
      return null;
    } else {
      return AcrCrdt__CrdtMVReg(r);
    }
  } else {
    return null;
  }
}

