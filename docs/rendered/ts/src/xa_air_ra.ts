// [Alien pure view (ts) | 313 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function mapDel(m: any, k: any): any { const out = new Map(m); out.delete(k); return out; }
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

/** List of physical register names for target register descriptors and ABI pools. */
export type XaAirRaRegList = readonly string[];

/** Canonical sorted ascending deduplicated integer set used by liveness and CFG passes. */
export type XaAirRaIset = readonly bigint[];

/** Sorted integer position vector used for safepoint, call, and clobber binary searches. */
export type XaAirRaIntVec = readonly bigint[];

/** Register-name to 0-based index map used by target descriptors. */
export type XaAirRaRegIdxMap = ReadonlyMap<string, bigint>;

/** Integer membership set used by worklists and handler must-spill maps. */
export type XaAirRaIntSet = ReadonlyMap<bigint, boolean>;

/** String/register membership set used for physical register tracking. */
export type XaAirRaStrSet = ReadonlyMap<string, boolean>;

/** Integer-to-integer map alias (e.g. block order positions, raw slot sizes). */
export type XaAirRaIntMap = ReadonlyMap<bigint, bigint>;

/** Pair of fixnum integers (e.g. `[start . end]` live spans and slot tallies). */
export type XaAirRaIntPair = [bigint, bigint];

/** Map from vreg ID to its `[start . end]` linear live-interval span pair. */
export type XaAirRaSpanMap = ReadonlyMap<bigint, XaAirRaIntPair>;

/** Amortized-O(1) two-list FIFO queue `(cons front back)` parameterized by element type. */
export type XaAirRaQueue<A> = [readonly A[], readonly A[]];

/** Checked strict-less-than comparator function type for polymorphic sorting. */
export type XaAirRaCmp<A> = ((a0: A, a1: A) => boolean);

/** Normalizes a list or vector into a vector for O(1) indexed access in RA passes. */
export function xaAirRaToVec(xs: unknown): readonly unknown[] {
  if (vecp(xs)) {
    return xs;
  } else {
    return xaAirListToVec(xs);
  }
}

/** Structural membership predicate over a list using `equal`. */
export function xaAirRaInListP<A>(x: A, xs: readonly A[]): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_equal(x, head(xs))) {
    return true;
  } else {
    return xaAirRaInListP(x, tail(xs));
  }
}

/** Prepends an element to a list only if an `equal` entry is not already present. */
export function xaAirRaAddUnique<A>(x: A, xs: readonly A[]): readonly A[] {
  if (al_truthy(xaAirRaInListP(x, xs))) {
    return xs;
  } else {
    return cons(x, xs);
  }
}

/** Accumulator loop indexing list elements to their 0-based positions for O(1) class lookup. */
export function xaAirRaMapFromListLoop<A>(xs: readonly A[], idx: bigint, m: ReadonlyMap<A, bigint>): ReadonlyMap<A, bigint> {
  if ((xs === null)) {
    return m;
  } else {
    return xaAirRaMapFromListLoop(tail(xs), al_wrap((idx + 1n)), mapPut(m, head(xs), idx));
  }
}

/** Builds an element-to-index map from a register or symbol list for fast membership tests. */
export function xaAirRaMapFromList<A>(xs: readonly A[]): ReadonlyMap<A, bigint> {
  return xaAirRaMapFromListLoop(xs, 0n, new Map());
}

/** Inserts every item of a list into a boolean set map used by worklists and checks. */
export function xaAirRaWlSetLoop<A>(xs: readonly A[], m: ReadonlyMap<A, boolean>): ReadonlyMap<A, boolean> {
  if ((xs === null)) {
    return m;
  } else {
    return xaAirRaWlSetLoop(tail(xs), mapPut(m, head(xs), true));
  }
}

/** Rounds a byte size up to the next multiple of the required stack alignment boundary. */
export function xaAirRaAlignUp(n: bigint, align: bigint): bigint {
  if (((align <= 1n) || (n <= 0n))) {
    if ((n < 0n)) {
      return 0n;
    } else {
      return n;
    }
  } else {
    const rem = al_mod(n, align);
    if ((rem === 0n)) {
      return n;
    } else {
      return al_wrap((n + al_wrap((align - rem))));
    }
  }
}

/** Fixnum maximum used for extending live-interval endpoints and frame alignment. */
export function xaAirRaMax2(a: bigint, b: bigint): bigint {
  if ((a >= b)) {
    return a;
  } else {
    return b;
  }
}

/** Fixnum minimum used for tracking earliest live-interval start positions. */
export function xaAirRaMin2(a: bigint, b: bigint): bigint {
  if ((a <= b)) {
    return a;
  } else {
    return b;
  }
}

/**
 * Two-list FIFO queue: (cons front back)
 * Returns true when both front and back stacks of the amortized-O(1) FIFO queue are empty.
 */
export function xaAirRaQEmptyP<A>(q: XaAirRaQueue<A>): boolean {
  return (al_bool((head(q) === null)) && al_bool((tail(q) === null)));
}

/** Enqueues an item at the back of the two-list FIFO worklist queue in O(1). */
export function xaAirRaQPush<A>(x: A, q: XaAirRaQueue<A>): XaAirRaQueue<A> {
  return cons(head(q), cons(x, tail(q)));
}

/** Dequeues the head item and returns `(cons item next-queue)`, reversing the back stack when needed. */
export function xaAirRaQPop<A>(q: XaAirRaQueue<A>): [A, XaAirRaQueue<A>] {
  const front = head(q);
  const back = tail(q);
  if ((!(front === null))) {
    return cons(head(front), cons(tail(front), back));
  } else {
    const nf = reverse(back);
    return cons(head(nf), cons(tail(nf), front));
  }
}

/**
 * Sorted ascending integer lists (deduplicated)
 * Two-pointer merge loop computing the deduplicated union of two sorted integer sets.
 */
export function xaAirRaIsetUnionLoop(a: XaAirRaIset, b: XaAirRaIset, acc: XaAirRaIset): XaAirRaIset {
  if ((a === null)) {
    return xaRevPrepend(acc, b);
  } else if ((b === null)) {
    return xaRevPrepend(acc, a);
  } else {
    const x = head(a);
    const y = head(b);
    if ((x < y)) {
      return xaAirRaIsetUnionLoop(tail(a), b, cons(x, acc));
    } else if ((x > y)) {
      return xaAirRaIsetUnionLoop(a, tail(b), cons(y, acc));
    } else {
      return xaAirRaIsetUnionLoop(tail(a), tail(b), cons(x, acc));
    }
  }
}

/** Computes the sorted set union of two deduplicated integer lists for dataflow liveness. */
export function xaAirRaIsetUnion(a: XaAirRaIset, b: XaAirRaIset): XaAirRaIset {
  if ((a === null)) {
    return b;
  } else if ((b === null)) {
    return a;
  } else {
    return xaAirRaIsetUnionLoop(a, b, null);
  }
}

/** Two-pointer merge loop subtracting sorted integer set `b` from `a`. */
export function xaAirRaIsetDiffLoop(a: XaAirRaIset, b: XaAirRaIset, acc: XaAirRaIset): XaAirRaIset {
  if ((a === null)) {
    return reverse(acc);
  } else if ((b === null)) {
    return xaRevPrepend(acc, a);
  } else {
    const x = head(a);
    const y = head(b);
    if ((x < y)) {
      return xaAirRaIsetDiffLoop(tail(a), b, cons(x, acc));
    } else if ((x > y)) {
      return xaAirRaIsetDiffLoop(a, tail(b), acc);
    } else {
      return xaAirRaIsetDiffLoop(tail(a), tail(b), acc);
    }
  }
}

/** Computes the sorted set difference `a \ b` used for live-out minus block defs/params. */
export function xaAirRaIsetDiff(a: XaAirRaIset, b: XaAirRaIset): XaAirRaIset {
  if ((a === null)) {
    return null;
  } else if ((b === null)) {
    return a;
  } else {
    return xaAirRaIsetDiffLoop(a, b, null);
  }
}

/**
 * Merge loop of xa-air-ra-iset-union-diff: `x` the remaining set to keep, `a` the remaining set to filter by the
 * sorted set `b`, `out` the reversed result.
 */
export function xaAirRaIsetUdLoop(x: XaAirRaIset, a: XaAirRaIset, b: XaAirRaIset, out: XaAirRaIset): XaAirRaIset {
  if ((a === null)) {
    return xaRevPrepend(out, x);
  } else {
    const v = head(a);
    if ((pairp(b) && (head(b) < v))) {
      return xaAirRaIsetUdLoop(x, a, tail(b), out);
    } else if ((pairp(b) && (head(b) === v))) {
      return xaAirRaIsetUdLoop(x, tail(a), tail(b), out);
    } else if ((pairp(x) && (head(x) < v))) {
      return xaAirRaIsetUdLoop(tail(x), a, b, cons(head(x), out));
    } else if ((pairp(x) && (head(x) === v))) {
      return xaAirRaIsetUdLoop(tail(x), tail(a), b, cons(v, out));
    } else {
      return xaAirRaIsetUdLoop(x, tail(a), b, cons(v, out));
    }
  }
}

/**
 * Computes `x U (a \ b)` on sorted deduplicated integer sets in one merge pass (the liveness transfer function
 * without the intermediate difference list).
 */
export function xaAirRaIsetUnionDiff(x: XaAirRaIset, a: XaAirRaIset, b: XaAirRaIset): XaAirRaIset {
  if ((a === null)) {
    return x;
  } else if ((b === null)) {
    return xaAirRaIsetUnion(x, a);
  } else if ((x === null)) {
    return xaAirRaIsetDiff(a, b);
  } else {
    return xaAirRaIsetUdLoop(x, a, b, null);
  }
}

/** Linear equality check on canonical sorted integer sets for liveness fixpoint detection. */
export function xaAirRaIsetEqP(a: XaAirRaIset, b: XaAirRaIset): boolean {
  if (((a === null) && (b === null))) {
    return true;
  } else if (((a === null) || (b === null))) {
    return null;
  } else if ((head(a) === head(b))) {
    return xaAirRaIsetEqP(tail(a), tail(b));
  } else {
    return null;
  }
}

/**
 * 60-bit fixnum bitmask helpers (valid for element IDs in 0..59)
 * Computes bitwise `a & ~b` on 60-bit fixnum bitmasks for fast small-CFG liveness.
 */
export function xaAirRaBmAndnot(a: bigint, b: bigint): bigint {
  return (a ^ (a & b));
}

/** Encodes integer IDs into a 60-bit bitmask, returning `-1` if any ID falls outside `0..59`. */
export function xaAirRaBmFromListLoop(xs: readonly unknown[], acc: bigint): bigint {
  if ((xs === null)) {
    return acc;
  } else {
    const x = head(xs);
    if (((!numberp(x)) || (x < 0n) || (x >= 60n))) {
      return -1n;
    } else {
      return xaAirRaBmFromListLoop(tail(xs), (acc | al_wrap((1n << (x & 63n)))));
    }
  }
}

/** Extracts set bit indices from a bitmask into an ascending integer list, skipping 8 zero bits at a time. */
export function xaAirRaBmToListLoop(m: bigint, v: bigint, acc: XaAirRaIset): XaAirRaIset {
  if ((m === 0n)) {
    return reverse(acc);
  } else if (((m & 255n) === 0n)) {
    return xaAirRaBmToListLoop((m >> 8n), al_wrap((v + 8n)), acc);
  } else if (((m & 15n) === 0n)) {
    return xaAirRaBmToListLoop((m >> 4n), al_wrap((v + 4n)), acc);
  } else {
    return xaAirRaBmToListLoop((m >> 1n), al_wrap((v + 1n)), ((!((m & 1n) === 0n)) ? cons(v, acc) : acc));
  }
}

/**
 * Conses the set bit indices of bitmask `m`, biased by the current bit offset `v`, onto `acc` and returns it
 * unreversed (descending order), for callers that already hold a reversed accumulator.
 */
export function xaAirRaBmToListRev(m: bigint, v: bigint, acc: XaAirRaIset): XaAirRaIset {
  if ((m === 0n)) {
    return acc;
  } else if (((m & 255n) === 0n)) {
    return xaAirRaBmToListRev((m >> 8n), al_wrap((v + 8n)), acc);
  } else if (((m & 15n) === 0n)) {
    return xaAirRaBmToListRev((m >> 4n), al_wrap((v + 4n)), acc);
  } else {
    return xaAirRaBmToListRev((m >> 1n), al_wrap((v + 1n)), ((!((m & 1n) === 0n)) ? cons(v, acc) : acc));
  }
}

/** Converts a 60-bit liveness bitmask back into the canonical sorted integer-set list. */
export function xaAirRaBmToList(m: unknown): XaAirRaIset {
  if (((m === null) || (m === 0n))) {
    return null;
  } else {
    return xaAirRaBmToListLoop(m, 0n, null);
  }
}

/**
 * Tail-recursive bottom-up natural merge sorts (specialized for pair-car and interval-start order)
 * Collects an ascending run of pairs by integer `car` from `xs` after car `prev`, reversed in `acc`;
 * returns `(reversed-run . rest)`.
 */
export function xaAirRaCsortAsc(xs: unknown, prev: unknown, acc: unknown): unknown {
  if (((xs === null) || (head(head(xs)) < prev))) {
    return cons(acc, xs);
  } else {
    return xaAirRaCsortAsc(tail(xs), head(head(xs)), cons(head(xs), acc));
  }
}

/** Collects a strictly descending run of pairs by integer `car` (accumulated ascending); returns `(run . rest)`. */
export function xaAirRaCsortDesc(xs: unknown, prev: unknown, acc: unknown): unknown {
  if ((pairp(xs) && (head(head(xs)) < prev))) {
    return xaAirRaCsortDesc(tail(xs), head(head(xs)), cons(head(xs), acc));
  } else {
    return cons(acc, xs);
  }
}

/** Natural runs of a pair list by integer `car`, each ascending, in order. */
export function xaAirRaCsortRuns(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(tail(xs)) && (head(head(tail(xs))) < head(head(xs))))) {
    const r = xaAirRaCsortDesc(tail(xs), head(head(xs)), [head(xs)]);
    return xaAirRaCsortRuns(tail(r), cons(head(r), acc));
  } else {
    const r = xaAirRaCsortAsc(tail(xs), head(head(xs)), [head(xs)]);
    return xaAirRaCsortRuns(tail(r), cons(reverse(head(r)), acc));
  }
}

/** Stable merge of two pair lists ascending by integer `car` (ties keep `a` first). */
export function xaAirRaCsortMerge(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return xaRevPrepend(acc, b);
  } else if ((b === null)) {
    return xaRevPrepend(acc, a);
  } else if ((head(head(b)) < head(head(a)))) {
    return xaAirRaCsortMerge(a, tail(b), cons(head(b), acc));
  } else {
    return xaAirRaCsortMerge(tail(a), b, cons(head(a), acc));
  }
}

/** One pairwise merge pass over the runs. */
export function xaAirRaCsortPass(runs: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xaAirRaCsortPass(tail(tail(runs)), cons(xaAirRaCsortMerge(head(runs), head(tail(runs)), null), acc));
  }
}

/** Merges the runs until one remains. */
export function xaAirRaCsortOuter(runs: unknown): unknown {
  if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xaAirRaCsortOuter(xaAirRaCsortPass(runs, null));
  }
}

/**
 * Stable natural merge sort of pairs by integer `car`, specialized (no comparator call) for the interval walk's
 * vid-keyed hint events.
 */
export function xaAirRaSortCar(xs: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return xs;
  } else {
    return xaAirRaCsortOuter(xaAirRaCsortRuns(xs, null));
  }
}

/** Drops the leading events of `vid`. */
export function xaAirRaEvDropEq(evs: unknown, vid: unknown): unknown {
  if ((pairp(evs) && (head(head(evs)) === vid))) {
    return xaAirRaEvDropEq(tail(evs), vid);
  } else {
    return evs;
  }
}

/** Value of the first leading event of `vid`, or nil. */
export function xaAirRaEvFirst(evs: unknown, vid: unknown): unknown {
  if ((pairp(evs) && (head(head(evs)) === vid))) {
    return tail(head(evs));
  } else {
    return null;
  }
}

/**
 * Folds the leading tied-hint events of `vid` in program order: `(vid . src)` (a tied def) sets the hint, `(vid src)`
 * (a pure copy) sets it only while unset.
 */
export function xaAirRaEvTied(evs: unknown, vid: unknown, acc: unknown): unknown {
  if ((pairp(evs) && (head(head(evs)) === vid))) {
    const x = tail(head(evs));
    return xaAirRaEvTied(tail(evs), vid, (pairp(x) ? ((acc === null) ? head(x) : acc) : x));
  } else {
    return acc;
  }
}

/** Folds the leading partner events of `vid` in program order into a list of distinct partners (newest first). */
export function xaAirRaEvUniq(evs: unknown, vid: unknown, acc: unknown): unknown {
  if ((pairp(evs) && (head(head(evs)) === vid))) {
    return xaAirRaEvUniq(tail(evs), vid, xaAirRaAddUnique(tail(head(evs)), acc));
  } else {
    return acc;
  }
}

/**
 * Merge intervals by (start, vreg ID), keeping the left run first on exact ties. This is the hot merge
 * path; avoid dispatching a comparator closure for each pair of interval heads.
 */
// local
function xaAirRaIvsortMerge(a: readonly unknown[], b: readonly unknown[], acc: readonly unknown[]): readonly unknown[] {
  if ((a === null)) {
    return xaRevPrepend(acc, b);
  } else if ((b === null)) {
    return xaRevPrepend(acc, a);
  } else {
    const av = head(a);
    const bv = head(b);
    const ap = al_vec_ref(av, 2n);
    const bp = al_vec_ref(bv, 2n);
    if (((bp < ap) || ((bp === ap) && (al_vec_ref(bv, 0n) < al_vec_ref(av, 0n))))) {
      return xaAirRaIvsortMerge(a, tail(b), cons(bv, acc));
    } else {
      return xaAirRaIvsortMerge(tail(a), b, cons(av, acc));
    }
  }
}

/**
 * Collects an ascending run of intervals (none ordered before its predecessor by (start, vreg ID), the order of
 * xa-air-ra-cmp-iv-start-lt) from `xs` after `prev`, reversed in `acc`; returns `(reversed-run . rest)`.
 */
// local
function xaAirRaIvsortAsc(xs: unknown, prev: unknown, sp: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(acc, xs);
  } else {
    const x = head(xs);
    const sx = al_vec_ref(x, 2n);
    if (((sx < sp) || ((sx === sp) && (al_vec_ref(x, 0n) < al_vec_ref(prev, 0n))))) {
      return cons(acc, xs);
    } else {
      return xaAirRaIvsortAsc(tail(xs), x, sx, cons(x, acc));
    }
  }
}

/** Collects a strictly descending run of intervals by (start, vreg ID) (accumulated ascending); returns `(run . rest)`. */
// local
function xaAirRaIvsortDesc(xs: unknown, prev: unknown, sp: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(acc, xs);
  } else {
    const x = head(xs);
    const sx = al_vec_ref(x, 2n);
    if (((sx < sp) || ((sx === sp) && (al_vec_ref(x, 0n) < al_vec_ref(prev, 0n))))) {
      return xaAirRaIvsortDesc(tail(xs), x, sx, cons(x, acc));
    } else {
      return cons(acc, xs);
    }
  }
}

/**
 * Natural ascending runs of an interval list by (start, vreg ID), in order: xa-air-ra-nat-runs specialized to the
 * interval order so the hot interval sort makes no comparator call per element.
 */
export function xaAirRaIvsortRuns(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const x0 = head(xs);
    const rest = tail(xs);
    const s0 = al_vec_ref(x0, 2n);
    if ((pairp(rest) &&
      al_truthy((() => {
        const x1 = head(rest);
        const s1 = al_vec_ref(x1, 2n);
        return (
          al_bool((s1 < s0)) ||
          (al_bool((s1 === s0)) && al_bool((al_vec_ref(x1, 0n) < al_vec_ref(x0, 0n))))
        );
      })()))) {
      const r = xaAirRaIvsortDesc(rest, x0, s0, [x0]);
      return xaAirRaIvsortRuns(tail(r), cons(head(r), acc));
    } else {
      const r = xaAirRaIvsortAsc(rest, x0, s0, [x0]);
      return xaAirRaIvsortRuns(tail(r), cons(reverse(head(r)), acc));
    }
  }
}

/** Merges adjacent pairs of sorted interval runs for one bottom-up merge-sort level. */
export function xaAirRaMsortPass(runs: readonly unknown[], acc: readonly unknown[]): readonly unknown[] {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    const a = head(runs);
    const tail_2 = tail(runs);
    const b = head(tail_2);
    return xaAirRaMsortPass(tail(tail_2), cons(xaAirRaIvsortMerge(a, b, null), acc));
  }
}

/** Repeatedly merges interval runs until a single fully sorted list remains. */
export function xaAirRaMsortOuter(runs: readonly unknown[]): readonly unknown[] {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xaAirRaMsortOuter(xaAirRaMsortPass(runs, null));
  }
}

/** Stable, tail-recursive bottom-up natural merge sort ordering live intervals by (start, vreg ID). */
export function xaAirRaSort(xs: readonly unknown[], cmpKind: unknown): readonly unknown[] {
  if (((xs === null) || (tail(xs) === null))) {
    return xs;
  } else {
    return xaAirRaMsortOuter(xaAirRaIvsortRuns(xs, null));
  }
}

/** Collapses adjacent duplicate integers in an already-sorted list. */
export function xaAirRaDedupSortedIntLoop(xs: XaAirRaIset, prev: bigint, hasPrev: boolean, acc: XaAirRaIset): XaAirRaIset {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const x = head(xs);
    if ((al_truthy(hasPrev) && (x === prev))) {
      return xaAirRaDedupSortedIntLoop(tail(xs), prev, hasPrev, acc);
    } else {
      return xaAirRaDedupSortedIntLoop(tail(xs), x, true, cons(x, acc));
    }
  }
}

/**
 * Collects an ascending (non-decreasing) integer run from `xs` after `prev`, reversed in `acc`; returns
 * `(reversed-run . rest)`.
 */
export function xaAirRaIsortAsc(xs: unknown, prev: unknown, acc: unknown): unknown {
  if (((xs === null) || (head(xs) < prev))) {
    return cons(acc, xs);
  } else {
    return xaAirRaIsortAsc(tail(xs), head(xs), cons(head(xs), acc));
  }
}

/** Collects a strictly descending integer run (accumulated ascending); returns `(run . rest)`. */
export function xaAirRaIsortDesc(xs: unknown, prev: unknown, acc: unknown): unknown {
  if ((pairp(xs) && (head(xs) < prev))) {
    return xaAirRaIsortDesc(tail(xs), head(xs), cons(head(xs), acc));
  } else {
    return cons(acc, xs);
  }
}

/** Natural ascending runs of an integer list, in order. */
export function xaAirRaIsortRuns(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(tail(xs)) && (head(tail(xs)) < head(xs)))) {
    const r = xaAirRaIsortDesc(tail(xs), head(xs), [head(xs)]);
    return xaAirRaIsortRuns(tail(r), cons(head(r), acc));
  } else {
    const r = xaAirRaIsortAsc(tail(xs), head(xs), [head(xs)]);
    return xaAirRaIsortRuns(tail(r), cons(reverse(head(r)), acc));
  }
}

/** Merge of two ascending integer lists. */
export function xaAirRaIsortMerge(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return xaRevPrepend(acc, b);
  } else if ((b === null)) {
    return xaRevPrepend(acc, a);
  } else if ((head(b) < head(a))) {
    return xaAirRaIsortMerge(a, tail(b), cons(head(b), acc));
  } else {
    return xaAirRaIsortMerge(tail(a), b, cons(head(a), acc));
  }
}

/** One pairwise merge pass over integer runs. */
export function xaAirRaIsortPass(runs: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xaAirRaIsortPass(tail(tail(runs)), cons(xaAirRaIsortMerge(head(runs), head(tail(runs)), null), acc));
  }
}

/** Merges integer runs until one remains. */
export function xaAirRaIsortOuter(runs: unknown): unknown {
  if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xaAirRaIsortOuter(xaAirRaIsortPass(runs, null));
  }
}

/** Ascending natural merge sort of an integer list, specialized (no comparator call) for vreg sets. */
export function xaAirRaIsort(xs: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return xs;
  } else {
    return xaAirRaIsortOuter(xaAirRaIsortRuns(xs, null));
  }
}

/** Canonicalizes an arbitrary integer list into a sorted, deduplicated integer set. */
export function xaAirRaIsetFromList(xs: XaAirRaIset): XaAirRaIset {
  if ((xs === null)) {
    return null;
  } else {
    return xaAirRaDedupSortedIntLoop(xaAirRaIsort(xs), 0n, null, null);
  }
}

/**
 * Iterative tail-recursive skew min-heap: node = (vec key val left right)
 * Min-heap ordering comparator breaking key ties deterministically on numeric values.
 */
export function xaAirRaHeapLt(k1: bigint, v1: unknown, k2: bigint, v2: unknown): boolean {
  if ((k1 === k2)) {
    if ((numberp(v1) && numberp(v2))) {
      return al_bool((v1 < v2));
    } else {
      return null;
    }
  } else {
    return al_bool((k1 < k2));
  }
}

/** Rebuilds skew-heap nodes along the merge spine while swapping children to preserve amortized balance. */
export function xaAirRaHeapUp(acc: unknown, stk: readonly unknown[]): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const fr = head(stk);
    return xaAirRaHeapUp([al_vec_ref(fr, 0n), al_vec_ref(fr, 1n), acc, al_vec_ref(fr, 2n)], tail(stk));
  }
}

/** Iteratively descends the right spines of two skew heaps onto an explicit continuation stack. */
export function xaAirRaHeapDown(h1: unknown, h2: unknown, stk: readonly unknown[]): unknown {
  if ((h1 === null)) {
    return xaAirRaHeapUp(h2, stk);
  } else if ((h2 === null)) {
    return xaAirRaHeapUp(h1, stk);
  } else if (al_truthy(xaAirRaHeapLt(al_vec_ref(h1, 0n), al_vec_ref(h1, 1n), al_vec_ref(h2, 0n), al_vec_ref(h2, 1n)))) {
    return xaAirRaHeapDown(al_vec_ref(h1, 3n), h2, cons([al_vec_ref(h1, 0n), al_vec_ref(h1, 1n), al_vec_ref(h1, 2n)], stk));
  } else {
    return xaAirRaHeapDown(h1, al_vec_ref(h2, 3n), cons([al_vec_ref(h2, 0n), al_vec_ref(h2, 1n), al_vec_ref(h2, 2n)], stk));
  }
}

/** Merges two skew min-heaps in amortized O(log n) for spill-slot expiration and recycling. */
export function xaAirRaHeapMerge(h1: unknown, h2: unknown): unknown {
  if ((h1 === null)) {
    return h2;
  } else if ((h2 === null)) {
    return h1;
  } else {
    return xaAirRaHeapDown(h1, h2, null);
  }
}

/** Inserts a `(key, val)` entry into the skew min-heap by merging a singleton node. */
export function xaAirRaHeapPush(h: unknown, k: bigint, v: unknown): readonly unknown[] {
  return xaAirRaHeapMerge(h, [k, v, null, null]);
}

/** Reads the minimum key at the root of a non-empty skew min-heap. */
export function xaAirRaHeapMinKey(h: readonly unknown[]): bigint {
  return al_vec_ref(h, 0n);
}

/** Reads the payload value associated with the root of a non-empty skew min-heap. */
export function xaAirRaHeapMinVal(h: readonly unknown[]): unknown {
  return al_vec_ref(h, 1n);
}

/** Removes the minimum root node by merging its left and right sub-heaps. */
export function xaAirRaHeapPop(h: readonly unknown[]): unknown {
  return xaAirRaHeapMerge(al_vec_ref(h, 2n), al_vec_ref(h, 3n));
}

/** Binary search on sorted int vector: returns t iff any x in v satisfies lo < x < hi */
export function xaAirRaVecAnyBetweenLoop(v: XaAirRaIntVec, lo: bigint, hi: bigint, l: bigint, r: bigint): boolean {
  if ((l > r)) {
    return null;
  } else {
    const mid = (al_wrap((l + r)) >> 1n);
    const x = al_vec_ref(v, mid);
    if ((x <= lo)) {
      return xaAirRaVecAnyBetweenLoop(v, lo, hi, al_wrap((mid + 1n)), r);
    } else if ((x >= hi)) {
      return xaAirRaVecAnyBetweenLoop(v, lo, hi, l, al_wrap((mid - 1n)));
    } else {
      return true;
    }
  }
}

/**
 * Entry point checking via binary search whether any sorted position lies strictly inside `(lo, hi)`.
 * Used to detect safepoint, call, and register-clobber crossings over a live interval.
 */
export function xaAirRaVecAnyBetweenP(v: unknown, lo: bigint, hi: bigint): boolean {
  if (((v === null) || (al_len(v) === 0n) || (al_wrap((lo + 1n)) >= hi))) {
    return null;
  } else {
    return xaAirRaVecAnyBetweenLoop(v, lo, hi, 0n, al_wrap((al_len(v) - 1n)));
  }
}

/**
 * Binary search over sorted int vector index range [l, r): index of the first element strictly greater than `x`
 * (`r` when none is).
 */
export function xaAirRaVecFirstGt(v: XaAirRaIntVec, x: bigint, l: bigint, r: bigint): bigint {
  if ((l >= r)) {
    return l;
  } else {
    const mid = (al_wrap((l + r)) >> 1n);
    if ((al_vec_ref(v, mid) <= x)) {
      return xaAirRaVecFirstGt(v, x, al_wrap((mid + 1n)), r);
    } else {
      return xaAirRaVecFirstGt(v, x, l, mid);
    }
  }
}

/** Membership test on a sorted int vector (nil or empty vectors contain nothing). */
export function xaAirRaVecHasP(v: unknown, x: bigint): boolean {
  if (((v === null) || (al_len(v) === 0n))) {
    return null;
  } else {
    const k = xaAirRaVecFirstGt(v, al_wrap((x - 1n)), 0n, al_len(v));
    return (al_bool((k < al_len(v))) && al_bool((al_vec_ref(v, k) === x)));
  }
}

/**
 * Constructs a target register descriptor with pre-indexed class maps and combined unprotected pools, plus the
 * register numbering the linear scan works in (slots 23..27: index -> name vector, name -> index map, caller-saved
 * mask, and the ten candidate pools as index lists with their masks, see xa-air-ra-lx-cand-code).
 */
export function xaAirRaMkTarget(name: string, root: XaAirRaRegList, rawsave: XaAirRaRegList, scratch: XaAirRaRegList, fp: XaAirRaRegList, fpsave: XaAirRaRegList, pinned: XaAirRaRegList, reserved: XaAirRaRegList, stackAlign: bigint, args: XaAirRaRegList, rets: XaAirRaRegList): readonly unknown[] {
  const names = xaAppendFast(root, xaAppendFast(rawsave, xaAppendFast(scratch, xaAppendFast(fp, fpsave))));
  const _lim = (
    (xaListLen(names) > 60n)
      ? (() => { throw new Error(("air-ra: more than 60 allocatable registers on " + name)); })()
      : null
  );
  const idxM = xaAirRaMapFromList(names);
  const pools = [
    root,
    xaAppendFast(scratch, root),
    rawsave,
    xaAppendFast(rawsave, root),
    xaAppendFast(scratch, rawsave),
    xaAppendFast(xaAppendFast(scratch, rawsave), root),
    fpsave,
    xaAppendFast(fp, fpsave),
    fp,
    xaAppendFast(root, scratch)
  ];
  const ipools = xaAirRaTgtIdxPools(pools, idxM, null);
  return [
    sym("ra-target"),
    name,
    root,
    rawsave,
    scratch,
    fp,
    fpsave,
    pinned,
    reserved,
    stackAlign,
    args,
    rets,
    xaAirRaMapFromList(root),
    xaAirRaMapFromList(rawsave),
    xaAirRaMapFromList(scratch),
    xaAirRaMapFromList(fp),
    xaAirRaMapFromList(fpsave),
    xaAirRaMapFromList(pinned),
    xaAirRaMapFromList(reserved),
    xaAppendFast(scratch, root),
    xaAppendFast(scratch, rawsave),
    xaAppendFast(fp, fpsave),
    xaAppendFast(scratch, fp),
    xaAirListToVec(names),
    idxM,
    xaAirRaTgtIdxMask(xaAppendFast(scratch, fp), idxM, 0n),
    xaAirListToVec(ipools),
    xaAirListToVec(xaAirRaTgtPoolMasks(ipools, null))
  ];
}

/** Register indices of every name list in `pools`, in order (names outside the numbering are dropped). */
export function xaAirRaTgtIdxPools(pools: unknown, idxM: unknown, acc: unknown): unknown {
  if ((pools === null)) {
    return reverse(acc);
  } else {
    return xaAirRaTgtIdxPools(tail(pools), idxM, cons(xaAirRaTgtIdxList(head(pools), idxM, null), acc));
  }
}

/** Register indices of a name list, in order. */
export function xaAirRaTgtIdxList(regs: unknown, idxM: unknown, acc: unknown): unknown {
  if ((regs === null)) {
    return reverse(acc);
  } else {
    const i = (idxM.get(head(regs)) ?? null);
    return xaAirRaTgtIdxList(tail(regs), idxM, ((i === null) ? acc : cons(i, acc)));
  }
}

/** Fixnum register mask of a name list. */
export function xaAirRaTgtIdxMask(regs: unknown, idxM: unknown, acc: unknown): unknown {
  if ((regs === null)) {
    return acc;
  } else {
    const i = (idxM.get(head(regs)) ?? null);
    return xaAirRaTgtIdxMask(tail(regs), idxM, ((i === null) ? acc : (acc | al_wrap((1n << (i & 63n))))));
  }
}

/** Fixnum masks of index lists. */
export function xaAirRaTgtPoolMasks(ipools: unknown, acc: unknown): unknown {
  if ((ipools === null)) {
    return reverse(acc);
  } else {
    return xaAirRaTgtPoolMasks(tail(ipools), cons(xaAirRaIdxListMask(head(ipools), 0n), acc));
  }
}

/** Fixnum mask of a register index list. */
export function xaAirRaIdxListMask(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirRaIdxListMask(tail(xs), (acc | al_wrap((1n << (head(xs) & 63n)))));
  }
}

/** Accessor for the target architecture name (e.g. `"x86-64"` or `"aarch64"`). */
export function xaAirRaTgtName(tgt: readonly unknown[]): string {
  return al_vec_ref(tgt, 1n);
}

/** Accessor for callee-saved GPRs scanned as GC roots across safepoints. */
export function xaAirRaTgtRoot(tgt: readonly unknown[]): XaAirRaRegList {
  return al_vec_ref(tgt, 2n);
}

/** Accessor for callee-saved GPRs reserved for raw non-GC integers across calls/safepoints. */
export function xaAirRaTgtRawsave(tgt: readonly unknown[]): XaAirRaRegList {
  return al_vec_ref(tgt, 3n);
}

/** Accessor for caller-saved GPRs clobbered across calls and safepoints. */
export function xaAirRaTgtScratch(tgt: readonly unknown[]): XaAirRaRegList {
  return al_vec_ref(tgt, 4n);
}

/** Accessor for caller-saved FP/SIMD registers clobbered across calls and safepoints. */
export function xaAirRaTgtFp(tgt: readonly unknown[]): XaAirRaRegList {
  return al_vec_ref(tgt, 5n);
}

/** Accessor for callee-saved FP registers preserved across calls and safepoints. */
export function xaAirRaTgtFpsave(tgt: readonly unknown[]): XaAirRaRegList {
  return al_vec_ref(tgt, 6n);
}

/** Accessor for dedicated scratch registers reserved for parallel-copy cycle breaking and fixups. */
export function xaAirRaTgtReserved(tgt: readonly unknown[]): XaAirRaRegList {
  return al_vec_ref(tgt, 8n);
}

/** Accessor for the target's minimum stack frame alignment in bytes (8 on x86-64, 16 on AArch64). */
export function xaAirRaTgtStackAlign(tgt: readonly unknown[]): bigint {
  return al_vec_ref(tgt, 9n);
}

/** Accessor for the ordered integer ABI argument registers used when lowering call uses. */
export function xaAirRaTgtArgs(tgt: readonly unknown[]): XaAirRaRegList {
  return al_vec_ref(tgt, 10n);
}

/** Accessor for the ordered integer ABI return registers used when lowering call/ret defs. */
export function xaAirRaTgtRets(tgt: readonly unknown[]): XaAirRaRegList {
  return al_vec_ref(tgt, 11n);
}

/** Accessor for the pre-concatenated `scratch + fp` caller-saved register clobber list. */
export function xaAirRaTgtAllCaller(tgt: readonly unknown[]): XaAirRaRegList {
  return al_vec_ref(tgt, 22n);
}

/** Accessor for the allocatable register names by linear-scan register index (root, rawsave, scratch, fp, fpsave). */
export function xaAirRaTgtRegNames(tgt: readonly unknown[]): readonly unknown[] {
  return al_vec_ref(tgt, 23n);
}

/** Accessor for the register name -> linear-scan index map. */
export function xaAirRaTgtRegIdxMap(tgt: readonly unknown[]): unknown {
  return al_vec_ref(tgt, 24n);
}

/** Accessor for the fixnum mask of the caller-saved registers (scratch and fp) a call or default safepoint clobbers. */
export function xaAirRaTgtCallerMask(tgt: readonly unknown[]): bigint {
  return al_vec_ref(tgt, 25n);
}

/** Accessor for the ten candidate pools as register index lists (see xa-air-ra-lx-cand-code for the numbering). */
export function xaAirRaTgtIdxPoolsVec(tgt: readonly unknown[]): readonly unknown[] {
  return al_vec_ref(tgt, 26n);
}

/** Accessor for the fixnum masks of the ten candidate pools. */
export function xaAirRaTgtPoolMaskVec(tgt: readonly unknown[]): readonly unknown[] {
  return al_vec_ref(tgt, 27n);
}

/** O(1) predicate testing whether a physical register belongs to the target's GC root class. */
export function xaAirRaTgtIsRootP(tgt: readonly unknown[], r: unknown): boolean {
  return al_bool((al_vec_ref(tgt, 12n)).has(r));
}

/** O(1) predicate testing whether a physical register belongs to the callee-saved raw GPR class. */
export function xaAirRaTgtIsRawsaveP(tgt: readonly unknown[], r: unknown): boolean {
  return al_bool((al_vec_ref(tgt, 13n)).has(r));
}

/** O(1) predicate testing whether a physical register belongs to the caller-saved GPR class. */
export function xaAirRaTgtIsScratchP(tgt: readonly unknown[], r: unknown): boolean {
  return al_bool((al_vec_ref(tgt, 14n)).has(r));
}

/** O(1) predicate testing whether a physical register belongs to the caller-saved FP/SIMD class. */
export function xaAirRaTgtIsFpP(tgt: readonly unknown[], r: unknown): boolean {
  return al_bool((al_vec_ref(tgt, 15n)).has(r));
}

/** O(1) predicate testing whether a physical register belongs to the callee-saved FP class. */
export function xaAirRaTgtIsFpsaveP(tgt: readonly unknown[], r: unknown): boolean {
  return al_bool((al_vec_ref(tgt, 16n)).has(r));
}

/** O(1) predicate testing whether a physical register is runtime-pinned and forbidden to RA. */
export function xaAirRaTgtIsPinnedP(tgt: readonly unknown[], r: unknown): boolean {
  return al_bool((al_vec_ref(tgt, 17n)).has(r));
}

/** O(1) predicate testing whether a physical register is reserved for lowering temporaries. */
export function xaAirRaTgtIsReservedP(tgt: readonly unknown[], r: unknown): boolean {
  return al_bool((al_vec_ref(tgt, 18n)).has(r));
}

/** Classifies a physical register name into its target register class symbol for legality checks. */
export function xaAirRaTgtRegClass(tgt: readonly unknown[], r: unknown): string {
  if (al_truthy(xaAirRaTgtIsRootP(tgt, r))) {
    return sym("root");
  } else if (al_truthy(xaAirRaTgtIsRawsaveP(tgt, r))) {
    return sym("rawsave");
  } else if (al_truthy(xaAirRaTgtIsScratchP(tgt, r))) {
    return sym("scratch");
  } else if (al_truthy(xaAirRaTgtIsFpP(tgt, r))) {
    return sym("fp");
  } else if (al_truthy(xaAirRaTgtIsFpsaveP(tgt, r))) {
    return sym("fpsave");
  } else if (al_truthy(xaAirRaTgtIsPinnedP(tgt, r))) {
    return sym("pinned");
  } else if (al_truthy(xaAirRaTgtIsReservedP(tgt, r))) {
    return sym("reserved");
  } else {
    return sym("unknown");
  }
}

/** Shared x86-64 target descriptor builder parameterized by root, volatile-FP, pinned and reserved register sets. */
// local
function xaAirRaMkTargetX64(roots: unknown, fps: unknown, pinned: unknown, reserved: unknown): unknown {
  return xaAirRaMkTarget("x86-64", roots, null, ["rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10"], fps, null, pinned, reserved, 8n, ["rdi", "rsi", "rdx", "rcx", "r8", "r9"], ["rax", "rdx", "rcx", "r8"]);
}

/**
 * Defines the x86-64 target register descriptor (root `rbx/r14/r15`, pinned `r12/r13/rbp/rsp`, reserved `r11` and
 * the scalar FP scratch `xmm15`, which every SysV caller-saved lowering temporary may clobber without a save).
 */
export function xaAirRaTargetX64(): unknown {
  return xaAirRaMkTargetX64(["rbx", "r14", "r15"], [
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
  ], ["r12", "r13", "rbp", "rsp"], ["r11", "xmm15"]);
}

/**
 * Defines the x86-64 r15-pinned-TC descriptor (x86-64 Android: root `rbx/r14`, pinned `r12/r13/r15/rbp/rsp`, reserved
 * `r11` and the FP scratch `xmm15`).
 */
export function xaAirRaTargetX64R15(): unknown {
  return xaAirRaMkTargetX64(["rbx", "r14"], [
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
  ], ["r12", "r13", "r15", "rbp", "rsp"], ["r11", "xmm15"]);
}

/**
 * Defines the Windows x64 descriptor (root `rbx/r14`, pinned `r12/r13/r15/rbp/rsp`, volatile FP `xmm0..xmm5` only;
 * `xmm15` is callee-saved there, so lowering temporaries keep saving it).
 */
export function xaAirRaTargetWin64(): unknown {
  return xaAirRaMkTargetX64(["rbx", "r14"], ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"], ["r12", "r13", "r15", "rbp", "rsp"], ["r11"]);
}

/**
 * Defines the x86-64 no-heap-regs descriptor unlocking `r12`/`r13` as callee-saved GPRs (`rbx/r14/r15/r12/r13`;
 * reserved `r11` and the FP scratch `xmm15`, as in `xa-air-ra-target-x64`).
 */
export function xaAirRaTargetX64Nhr(): unknown {
  return xaAirRaMkTargetX64(["rbx", "r14", "r15", "r12", "r13"], [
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
  ], ["rbp", "rsp"], ["r11", "xmm15"]);
}

/**
 * Defines the x86-64 r15-pinned-TC no-heap-regs descriptor (`rbx/r14/r12/r13`, pinned `r15/rbp/rsp`, reserved `r11`
 * and the FP scratch `xmm15`).
 */
export function xaAirRaTargetX64R15Nhr(): unknown {
  return xaAirRaMkTargetX64(["rbx", "r14", "r12", "r13"], [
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
  ], ["r15", "rbp", "rsp"], ["r11", "xmm15"]);
}

/**
 * Defines the Windows x64 no-heap-regs descriptor (`rbx/r14/r12/r13`, pinned `r15/rbp/rsp`, volatile FP `xmm0..xmm5`;
 * `xmm15` stays callee-saved, as in `xa-air-ra-target-win64`).
 */
export function xaAirRaTargetWin64Nhr(): unknown {
  return xaAirRaMkTargetX64(["rbx", "r14", "r12", "r13"], ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"], ["r15", "rbp", "rsp"], ["r11"]);
}

/** Map an x86-64 RA target descriptor to its matching no-heap-regs twin (unlocking `r12`/`r13`), or unchanged if already unlocked/non-x64. */
export function xaAirRaTargetX64ForNhr(tgt: unknown): unknown {
  if (((tgt === null) || (!(al_equal(xaAirRaTgtName(tgt), "x86-64"))))) {
    return tgt;
  } else if (((!(al_truthy(xaAirRaTgtIsPinnedP(tgt, "r12")))) &&
    (!(al_truthy(xaAirRaTgtIsPinnedP(tgt, "r13")))))) {
    return tgt;
  } else if ((xaListLen(xaAirRaTgtFp(tgt)) <= 6n)) {
    return xaAirRaTargetWin64Nhr();
  } else if (al_truthy(xaAirRaTgtIsPinnedP(tgt, "r15"))) {
    return xaAirRaTargetX64R15Nhr();
  } else {
    return xaAirRaTargetX64Nhr();
  }
}

/** Select the appropriate x86-64 RA target descriptor for a canonical target descriptor (or nil for default Linux). */
export function xaAirRaTargetForX64Td(td: unknown): unknown {
  if (((!(td === null)) && al_truthy(xaTgtWin64AbiP(td)))) {
    return xaAirRaTargetWin64();
  } else if (((!(td === null)) && al_truthy(xaTgtTcR15P(td)))) {
    return xaAirRaTargetX64R15();
  } else {
    return xaAirRaTargetX64();
  }
}

/** Defines the AArch64 target register descriptor (root `x19..x22`, rawsave `x23..x25`, fpsave `d8..d15`, reserved `x16/x17`). */
export function xaAirRaTargetA64(): unknown {
  return xaAirRaMkTarget("aarch64", ["x19", "x20", "x21", "x22"], ["x23", "x24", "x25"], [
    "x0",
    "x1",
    "x2",
    "x3",
    "x4",
    "x5",
    "x6",
    "x7",
    "x8",
    "x9",
    "x10",
    "x11",
    "x12",
    "x13",
    "x14",
    "x15"
  ], [
    "d0",
    "d1",
    "d2",
    "d3",
    "d4",
    "d5",
    "d6",
    "d7",
    "d16",
    "d17",
    "d18",
    "d19",
    "d20",
    "d21",
    "d22",
    "d23",
    "d24",
    "d25",
    "d26",
    "d27",
    "d28",
    "d29"
  ], ["d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15"], ["x26", "x27", "x28", "x29", "x30", "sp", "x18"], ["x16", "x17"], 16n, ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"], ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"]);
}

/**
 * vreg: (vec vid name rep-type)
 * Constructs a virtual register record after normalizing its AIR representation type.
 */
export function xaAirRaMkVreg(vid: unknown, name: unknown, repType: unknown): unknown {
  return [vid, name, xaAirRaNormRep(repType)];
}

/** Accessor for the dense integer virtual register ID. */
export function xaAirRaVregId(v: unknown): unknown {
  return al_vec_ref(v, 0n);
}

/** Accessor for the source AIR variable name associated with a vreg. */
export function xaAirRaVregName(v: unknown): unknown {
  return al_vec_ref(v, 1n);
}

/** Accessor for the normalized representation string (`"val"`, `"i64"`, `"f64"`, `"ptr"`, `"b1"`, `"simd"`). */
export function xaAirRaVregRep(v: unknown): unknown {
  return al_vec_ref(v, 2n);
}

/**
 * use / def operands
 * Constructs an instruction use operand pairing a vreg ID with its register constraint.
 */
export function xaAirRaMkUse(vid: unknown, constraint: unknown): unknown {
  return [sym("use"), vid, constraint];
}

/** Constructs an instruction def operand pairing a vreg ID with its register/tied/early constraint. */
export function xaAirRaMkDef(vid: unknown, constraint: unknown): unknown {
  return [sym("def"), vid, constraint];
}

/**
 * minst: (vec op uses defs clobbers flags)
 * flags bitmask: 1=safepoint, 2=call, 4=flag-def, 8=flag-use,
 *                16=arena-enter, 32=arena-exit, 64=catch-enter, 128=catch-exit
 */
export function xaAirRaMkMinst(op: unknown, uses: unknown, defs: unknown, clobbers: unknown, flags: unknown): unknown {
  return [op, uses, defs, clobbers, flags];
}

/** Accessor for the list of physical registers explicitly clobbered by a MIR instruction. */
export function xaAirRaMinstClobbers(mi: unknown): unknown {
  return al_vec_ref(mi, 3n);
}

/** Accessor for the MIR instruction's effect/control bitmask (safepoint, call, flags, arena, catch). */
export function xaAirRaMinstFlags(mi: unknown): unknown {
  return al_vec_ref(mi, 4n);
}

/**
 * mblk: (vec bid name cold-p params minsts succs edge-copies handler-p)
 * Constructs a standard (non-handler) MIR basic block with its instructions stored as a vector.
 */
export function xaAirRaMkMblk(bid: unknown, name: unknown, coldP: unknown, params: unknown, minsts: unknown, succs: unknown, edgeCopies: unknown): unknown {
  return [bid, name, coldP, params, xaAirRaToVec(minsts), succs, edgeCopies, null];
}

/** Constructs a MIR basic block with an explicit catch-handler flag for must-spill enforcement. */
export function xaAirRaMkMblkH(bid: unknown, name: unknown, coldP: unknown, handlerP: unknown, params: unknown, minsts: unknown, succs: unknown, edgeCopies: unknown): unknown {
  return [bid, name, coldP, params, xaAirRaToVec(minsts), succs, edgeCopies, al_bool((!(handlerP === null)))];
}

/**
 * Constructs a MIR basic block with an explicit catch-handler flag and optional `h.catch.enter` target list
 * `((inst-idx . handler-bid) ...)` so arena-CFG analysis snapshots each handler's entry stack at `h.catch.enter`.
 * Every successor of a block built here is a normal successor; one with abnormal catch edges uses
 * xa-air-ra-mk-mblk-hca.
 */
export function xaAirRaMkMblkHc(bid: unknown, name: unknown, coldP: unknown, handlerP: unknown, params: unknown, minsts: unknown, succs: unknown, edgeCopies: unknown, catchEnters: unknown): unknown {
  if (pairp(catchEnters)) {
    return [
      bid,
      name,
      coldP,
      params,
      xaAirRaToVec(minsts),
      succs,
      edgeCopies,
      al_bool((!(handlerP === null))),
      catchEnters
    ];
  } else {
    return [bid, name, coldP, params, xaAirRaToVec(minsts), succs, edgeCopies, al_bool((!(handlerP === null)))];
  }
}

/**
 * Constructs a MIR basic block whose normal successors `norm-succs` (ascending, a subset of `succs`) are given
 * explicitly, for hand-built fixtures: `succs` minus `norm-succs` are abnormal catch edges, and slot 9 keeps the
 * normal successors only when some successor is reached solely by such an edge.
 */
export function xaAirRaMkMblkHn(bid: unknown, name: unknown, coldP: unknown, handlerP: unknown, params: unknown, minsts: unknown, succs: unknown, normSuccs: unknown, edgeCopies: unknown, catchEnters: unknown): unknown {
  if ((!(al_eq(normSuccs, succs) || al_truthy(xaAirRaIsetEqP(normSuccs, succs))))) {
    return xaAirRaMkMblkHca(bid, name, coldP, handlerP, params, minsts, succs, edgeCopies, catchEnters, normSuccs);
  } else {
    return xaAirRaMkMblkHc(bid, name, coldP, handlerP, params, minsts, succs, edgeCopies, catchEnters);
  }
}

/**
 * Constructs a MIR basic block carrying both `catch-enters` and the exact normal successor list `norm-succs`
 * (excluding abnormal catch-unwind edges) whenever abnormal edges are present on the block.
 */
export function xaAirRaMkMblkHca(bid: unknown, name: unknown, coldP: unknown, handlerP: unknown, params: unknown, minsts: unknown, succs: unknown, edgeCopies: unknown, catchEnters: unknown, normSuccs: unknown): unknown {
  return [
    bid,
    name,
    coldP,
    params,
    xaAirRaToVec(minsts),
    succs,
    edgeCopies,
    al_bool((!(handlerP === null))),
    catchEnters,
    normSuccs
  ];
}

/** Accessor for the symbolic/string block label name. */
export function xaAirRaMblkName(b: unknown): unknown {
  return al_vec_ref(b, 1n);
}

/** Accessor for the block's SSA parameter vreg IDs. */
export function xaAirRaMblkParams(b: unknown): unknown {
  return al_vec_ref(b, 3n);
}

/** Accessor for the block's vector of MIR instructions (including its lowered terminator). */
export function xaAirRaMblkMinsts(b: unknown): unknown {
  return al_vec_ref(b, 4n);
}

/** Returns the ascending `((inst-idx . handler-bid) ...)` list of `h.catch.enter` targets in `b`, or nil. */
export function xaAirRaMblkCatchEnters(b: unknown): unknown {
  if ((al_len(b) > 8n)) {
    return al_vec_ref(b, 8n);
  } else {
    return null;
  }
}

/** Returns true when the block carries an explicit normal-successor list (slot 9) separate from abnormal catch edges. */
export function xaAirRaMblkHasNormSuccsP(b: unknown): unknown {
  return al_bool((al_len(b) > 9n));
}

/** Returns the block's normal CFG successor IDs (excluding abnormal catch-unwind edges when slot 9 is populated). */
export function xaAirRaMblkNormSuccs(b: unknown): unknown {
  if ((al_len(b) > 9n)) {
    return al_vec_ref(b, 9n);
  } else {
    return al_vec_ref(b, 5n);
  }
}

/**
 * mfn: (vec 'ra-mfn name vregs blks has-safepoint has-catch attrs)
 * Constructs a MIR function record with vreg and block vectors plus safepoint/catch summary flags.
 */
export function xaAirRaMkMfn(name: unknown, vregs: unknown, blks: unknown, hasSafepoint: unknown, hasCatch: unknown, attrs: unknown): unknown {
  return [sym("ra-mfn"), name, xaAirRaToVec(vregs), xaAirRaToVec(blks), hasSafepoint, hasCatch, attrs];
}

/** Accessor for the MIR function's vreg descriptor vector. */
export function xaAirRaMfnVregs(f: unknown): unknown {
  return al_vec_ref(f, 2n);
}

/** Accessor for the MIR function's MIR basic block vector. */
export function xaAirRaMfnBlks(f: unknown): unknown {
  return al_vec_ref(f, 3n);
}

/** Accessor for whether the function contains any safepoint (forcing a GC-counted frame). */
export function xaAirRaMfnHasSafepoint(f: unknown): unknown {
  return al_vec_ref(f, 4n);
}

/**
 * Canonicalizes AIR value types (including narrow ints, f32/f64, and vector forms) to allocator rep strings.
 * Already-canonical lowercase spellings (the common case) return without allocating a downcased copy.
 */
export function xaAirRaNormRep(ty: unknown): unknown {
  if (stringp(ty)) {
    if (al_equal(ty, "val")) {
      return "val";
    } else if (al_equal(ty, "i64")) {
      return "i64";
    } else if (al_equal(ty, "ptr")) {
      return "ptr";
    } else if (al_equal(ty, "f64")) {
      return "f64";
    } else if (al_equal(ty, "b1")) {
      return "b1";
    } else {
      return xaAirRaNormRepSlow(ty);
    }
  } else if (symbolp(ty)) {
    return xaAirRaNormRep(stringDowncase(symbolToString(ty)));
  } else if ((pairp(ty) && (al_equal(head(ty), sym("vec")) || al_equal(head(ty), sym("v"))))) {
    return "simd";
  } else {
    return "val";
  }
}

/** Case-insensitive fallback of `xa-air-ra-norm-rep` for string types outside the canonical fast path. */
export function xaAirRaNormRepSlow(ty: unknown): unknown {
  const s = stringDowncase(ty);
  if (al_equal(s, "val")) {
    return "val";
  } else if ((al_equal(s, "i64") || al_equal(s, "i32") || al_equal(s, "i16") || al_equal(s, "i8"))) {
    return "i64";
  } else if ((al_equal(s, "f64") || al_equal(s, "f32"))) {
    return "f64";
  } else if (al_equal(s, "ptr")) {
    return "ptr";
  } else if (al_equal(s, "b1")) {
    return "b1";
  } else if (al_equal(s, "simd")) {
    return "simd";
  } else {
    return "val";
  }
}

/** Maps a normalized rep string into the allocator's four register/spill classes: `val`, `fp`, `simd`, or `raw-int`. */
export function xaAirRaRepKind(rep: unknown): unknown {
  const nr = xaAirRaNormRep(rep);
  if (al_equal(nr, "val")) {
    return sym("val");
  } else if (al_equal(nr, "f64")) {
    return sym("fp");
  } else if (al_equal(nr, "simd")) {
    return sym("simd");
  } else {
    return sym("raw-int");
  }
}

/**
 * Vreg id of AIR variable `nm` in a name table: a name -> id map, or a function value table whose `(vid ty ...)` entries
 * carry the bridge ids (see `xa-air-ra-bridge-vregs-v`); nil when absent.
 */
export function xaAirRaVmapGet(vmap: unknown, nm: unknown): unknown {
  const v = (vmap.get(nm) ?? null);
  if (pairp(v)) {
    return head(v);
  } else {
    return v;
  }
}

/** Representation of vreg `vid` in a rep table: a vector indexed by vreg id, or a vid -> rep map; nil when absent. */
export function xaAirRaVrepGet(vrep: unknown, vid: unknown): unknown {
  if (vecp(vrep)) {
    if ((numberp(vid) && (vid >= 0n) && (vid < al_len(vrep)))) {
      return al_vec_ref(vrep, vid);
    } else {
      return null;
    }
  } else {
    return (vrep.get(vid) ?? null);
  }
}

/**
 * Bridge vregs for the ordered variables `vars` with no map insert per variable: `(list vmap vrep vregs)` with the same
 * ids as `xa-air-ra-bridge-vregs-loop`, where vrep is the rep vector indexed by vreg id and vmap is `valtbl` itself
 * when its entries already carry every variable's position as their id (a freshly rebuilt table holding exactly the
 * variables), else a name -> id map. Read both through `xa-air-ra-vmap-get` and `xa-air-ra-vrep-get`.
 */
export function xaAirRaBridgeVregsV(vars: unknown, valtbl: unknown): unknown {
  const r = xaAirRaBridgeVregsScan(vars, valtbl, 0n, true, null, null);
  return [
    (
      (al_truthy(al_vec_ref(r, 0n)) && (!(valtbl === null)) && (al_len(valtbl) === al_vec_ref(r, 1n)))
        ? valtbl
        : xaAirRaBridgeVmapLoop(vars, 0n, new Map())
    ),
    xaAirListToVec(reverse(al_vec_ref(r, 2n))),
    xaAirListToVec(reverse(al_vec_ref(r, 3n)))
  ];
}

/**
 * One pass of `xa-air-ra-bridge-vregs-v`: `(vec ok n reps-rev vregs-rev)`, `ok` while each variable's value-table
 * entry holds its own position as the id.
 */
export function xaAirRaBridgeVregsScan(vars: unknown, valtbl: unknown, vid: unknown, ok: unknown, reps: unknown, acc: unknown): unknown {
  if ((vars === null)) {
    return [ok, vid, reps, acc];
  } else {
    const nm = head(vars);
    const ent = ((valtbl === null) ? null : (valtbl.get(nm) ?? null));
    const ty = nth(1n, ent);
    const rep = xaAirRaNormRep(((ty === null) ? "val" : ty));
    return xaAirRaBridgeVregsScan(tail(vars), valtbl, al_wrap((vid + 1n)), (al_truthy(ok) ? (pairp(ent) && al_eq(head(ent), vid)) : null), cons(rep, reps), cons([vid, nm, rep], acc));
  }
}

/** Name -> vreg id map of the ordered variables `vars` (a later duplicate name keeps the later id). */
/** @unique vmap: !map, -> !map */
export function xaAirRaBridgeVmapLoop(vars: unknown, vid: unknown, vmap: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((vars === null)) {
    return vmap;
  } else {
    return xaAirRaBridgeVmapLoop(tail(vars), al_wrap((vid + 1n)), mapPut(vmap, head(vars), vid));
  }
}

/**
 * AIR -> Mock-MIR Bridge (xa-air-ra-from-air-fn)
 * Assigns dense sequential vreg IDs to ordered AIR variables and builds name-to-vid and vid-to-rep maps.
 */
export function xaAirRaBridgeVregsLoop(vars: unknown, valtbl: unknown, vid: unknown, vmap: unknown, vrepM: unknown, acc: unknown): unknown {
  if ((vars === null)) {
    return [vmap, vrepM, xaAirListToVec(reverse(acc))];
  } else {
    const nm = head(vars);
    const ty = nth(1n, ((valtbl === null) ? null : (valtbl.get(nm) ?? null)));
    const rep = xaAirRaNormRep(((ty === null) ? "val" : ty));
    return xaAirRaBridgeVregsLoop(tail(vars), valtbl, al_wrap((vid + 1n)), mapPut(vmap, nm, vid), mapPut(vrepM, vid, rep), cons([vid, nm, rep], acc));
  }
}

/** Maps every AIR block label name to its dense integer block ID. */
/** @unique bmap: !map, -> !map */
export function xaAirRaBridgeBlkMapLoop(blocks: unknown, i: unknown, n: unknown, bmap: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((i >= n)) {
    return bmap;
  } else {
    const blk = xaAirVBlkAt(blocks, i);
    const bname = xaAirBlkName(blk);
    return xaAirRaBridgeBlkMapLoop(blocks, al_wrap((i + 1n)), n, mapPut(bmap, bname, i));
  }
}

/** Resolves an AIR block's formal parameter names to their assigned MIR vreg IDs. */
export function xaAirRaBridgeParamVids(params: unknown, vmap: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else {
    const nm = xaAirVParamName(head(params));
    const vid = xaAirRaVmapGet(vmap, nm);
    return xaAirRaBridgeParamVids(tail(params), vmap, ((vid === null) ? acc : cons(vid, acc)));
  }
}

/** Builds a block-indexed vector of formal parameter vreg ID lists for edge-copy construction. */
export function xaAirRaBridgeBlkParamVidsLoop(blocks: unknown, i: unknown, n: unknown, vmap: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = xaAirVBlkAt(blocks, i);
    return xaAirRaBridgeBlkParamVidsLoop(blocks, al_wrap((i + 1n)), n, vmap, cons(xaAirRaBridgeParamVids(xaAirBlkParams(blk), vmap, null), acc));
  }
}

/** Classifies high-level AIR heap/runtime ops that may trigger GC and therefore act as safepoints. */
export function xaAirRaBridgeIsHGcOpP(opstr: unknown): unknown {
  return (
    al_equal(opstr, "h.cons") ||
    (
      al_equal(opstr, "h.vec.new") ||
      (
        al_equal(opstr, "h.vec.set") ||
        (
          al_equal(opstr, "h.vec.set.reuse") ||
          (
            al_equal(opstr, "h.map.put") ||
            (
              al_equal(opstr, "h.map.put.reuse") ||
              (
                al_equal(opstr, "h.rev.reuse") ||
                (
                  al_equal(opstr, "h.str.cat") ||
                  (
                    al_equal(opstr, "h.struct.new") ||
                    (
                      al_equal(opstr, "h.clo.new") ||
                      (
                        al_equal(opstr, "h.f64.box") ||
                        (
                          al_equal(opstr, "h.add") ||
                          (
                            al_equal(opstr, "h.sub") ||
                            (
                              al_equal(opstr, "h.mul") ||
                              (
                                al_equal(opstr, "h.div") ||
                                (
                                  al_equal(opstr, "h.mod") ||
                                  (
                                    al_equal(opstr, "h.equal") ||
                                    (
                                      al_equal(opstr, "l.alloc") ||
                                      (
                                        al_equal(opstr, "l.alloc.fill") ||
                                        (
                                          al_equal(opstr, "h.car") ||
                                          (
                                            al_equal(opstr, "h.cdr") ||
                                            (
                                              al_equal(opstr, "h.vec.ref") ||
                                              (al_equal(opstr, "h.map.get") || al_equal(opstr, "h.catch.exit"))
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

/** Classifies AIR comparison and overflow-arithmetic ops that define hardware condition flags. */
export function xaAirRaBridgeIsFlagDefOpP(opstr: unknown): unknown {
  return (
    al_equal(opstr, "l.add.ovf") ||
    (
      al_equal(opstr, "l.sub.ovf") ||
      (
        al_equal(opstr, "l.mul.ovf") ||
        (
          al_equal(opstr, "l.add.c") ||
          (
            al_equal(opstr, "l.sub.c") ||
            (
              al_equal(opstr, "l.eq") ||
              (
                al_equal(opstr, "l.ne") ||
                (
                  al_equal(opstr, "l.lt") ||
                  (
                    al_equal(opstr, "l.le") ||
                    (
                      al_equal(opstr, "l.gt") ||
                      (
                        al_equal(opstr, "l.ge") ||
                        (
                          al_equal(opstr, "l.ult") ||
                          (
                            al_equal(opstr, "l.ule") ||
                            (
                              al_equal(opstr, "l.ugt") ||
                              (
                                al_equal(opstr, "l.uge") ||
                                (
                                  al_equal(opstr, "l.fcmp") ||
                                  (
                                    al_equal(opstr, "h.is") ||
                                    (
                                      al_equal(opstr, "h.null?") ||
                                      (
                                        al_equal(opstr, "h.lt") ||
                                        (
                                          al_equal(opstr, "h.le") ||
                                          (
                                            al_equal(opstr, "h.gt") ||
                                            (al_equal(opstr, "h.ge") || (al_equal(opstr, "h.eq") || al_equal(opstr, "h.ne")))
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

/** Classifies AIR binary ops lowered to destructive two-address x86-64 instructions needing a tied def. */
export function xaAirRaBridgeIsX642addrP(opstr: unknown): unknown {
  return (
    al_equal(opstr, "l.add") ||
    (
      al_equal(opstr, "l.sub") ||
      (
        al_equal(opstr, "l.and") ||
        (
          al_equal(opstr, "l.or") ||
          (
            al_equal(opstr, "l.xor") ||
            (
              al_equal(opstr, "l.shl") ||
              (
                al_equal(opstr, "l.shr") ||
                (
                  al_equal(opstr, "l.sar") ||
                  (
                    al_equal(opstr, "l.add.ovf") ||
                    (
                      al_equal(opstr, "l.sub.ovf") ||
                      (
                        al_equal(opstr, "l.add.c") ||
                        (
                          al_equal(opstr, "l.sub.c") ||
                          (
                            al_equal(opstr, "h.fx.add") ||
                            (
                              al_equal(opstr, "h.fx.sub") ||
                              (
                                al_equal(opstr, "h.fx.and") ||
                                (
                                  al_equal(opstr, "h.fx.or") ||
                                  (
                                    al_equal(opstr, "h.fx.xor") ||
                                    (
                                      al_equal(opstr, "l.fadd") ||
                                      (
                                        al_equal(opstr, "l.fsub") ||
                                        (
                                          al_equal(opstr, "l.fmul") ||
                                          (al_equal(opstr, "l.fdiv") || (al_equal(opstr, "l.fmin") || al_equal(opstr, "l.fmax")))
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

/** Resolves an AIR instruction's destination names to their MIR vreg IDs. */
export function xaAirRaBridgeDstVids(dsts: unknown, vmap: unknown, acc: unknown): unknown {
  if ((dsts === null)) {
    return reverse(acc);
  } else {
    const vid = xaAirRaVmapGet(vmap, xaAirVDstName(head(dsts)));
    return xaAirRaBridgeDstVids(tail(dsts), vmap, ((vid === null) ? acc : cons(vid, acc)));
  }
}

/**
 * Build uses preserving raw argument positions!
 * For calls: handles closure arg0 (`clo-reg`) + separate GPR vs FP arg register indices.
 */
export function xaAirRaBridgeBuildUsesRaw(rawArgs: unknown, rawIdx: unknown, vmap: unknown, vrepM: unknown, opstr: unknown, target: unknown, callP: unknown, cloCallP: unknown, x64P: unknown, gidx: unknown, fidx: unknown, acc: unknown): unknown {
  if ((rawArgs === null)) {
    return reverse(acc);
  } else {
    const a = head(rawArgs);
    if ((!(al_eq(xaAirVOpTag(a), sym("var"))))) {
      return xaAirRaBridgeBuildUsesRaw(tail(rawArgs), al_wrap((rawIdx + 1n)), vmap, vrepM, opstr, target, callP, cloCallP, x64P, gidx, fidx, acc);
    } else {
      const vid = xaAirRaVmapGet(vmap, xaAirVOpArg1(a));
      if ((vid === null)) {
        return xaAirRaBridgeBuildUsesRaw(tail(rawArgs), al_wrap((rawIdx + 1n)), vmap, vrepM, opstr, target, callP, cloCallP, x64P, gidx, fidx, acc);
      } else {
        const rep0 = xaAirRaVrepGet(vrepM, vid);
        const rep = ((rep0 === null) ? "val" : rep0);
        const rk = xaAirRaRepKind(rep);
        const targs = xaAirRaTgtArgs(target);
        const tfp = xaAirRaTgtFp(target);
        const cloReg = (al_truthy(x64P) ? "r10" : "x9");
        const sdivP = (
          al_equal(opstr, "l.sdiv") ||
          (al_equal(opstr, "l.udiv") || (al_equal(opstr, "l.srem") || al_equal(opstr, "l.urem")))
        );
        const mulhP = (al_equal(opstr, "l.mulh") || al_equal(opstr, "l.umulh"));
        const shiftP = (al_equal(opstr, "l.shl") || (al_equal(opstr, "l.shr") || al_equal(opstr, "l.sar")));
        const con = ((al_truthy(cloCallP) && (rawIdx === 0n)) ? [sym("fixed"), cloReg] : (al_truthy(callP) ? (al_eq(rk, sym("fp")) ? (((fidx < 8n) && (fidx < xaListLen(tfp))) ? [sym("fixed"), nth(fidx, tfp)] : sym("fp")) : (al_eq(rk, sym("simd")) ? sym("fp") : ((gidx < xaListLen(targs)) ? [sym("fixed"), nth(gidx, targs)] : sym("any")))) : ((al_truthy(x64P) && (al_truthy(sdivP) || al_truthy(mulhP)) && (rawIdx === 0n)) ? [sym("fixed"), "rax"] : ((al_truthy(x64P) && al_truthy(sdivP) && (rawIdx === 1n)) ? sym("scratch") : ((al_truthy(x64P) && al_truthy(shiftP) && (rawIdx === 1n)) ? [sym("fixed"), "rcx"] : ((al_eq(rk, sym("fp")) || al_eq(rk, sym("simd"))) ? sym("fp") : sym("any")))))));
        const gidx1 = (
          (al_truthy(callP) &&
            (!(al_truthy(cloCallP) && (rawIdx === 0n))) &&
            (!(al_eq(rk, sym("fp")))) &&
            (!(al_eq(rk, sym("simd")))))
            ? al_wrap((gidx + 1n))
            : gidx
        );
        const fidx1 = ((al_truthy(callP) && al_eq(rk, sym("fp"))) ? al_wrap((fidx + 1n)) : fidx);
        return xaAirRaBridgeBuildUsesRaw(tail(rawArgs), al_wrap((rawIdx + 1n)), vmap, vrepM, opstr, target, callP, cloCallP, x64P, gidx1, fidx1, cons(xaAirRaMkUse(vid, con), acc));
      }
    }
  }
}

/** Build defs separating GPR vs FP return regs and checking raw arg0 for tied0 */
export function xaAirRaBridgeBuildDefs(dvids: unknown, idx: unknown, vrepM: unknown, opstr: unknown, target: unknown, callP: unknown, retP: unknown, tied0Ok: unknown, x64P: unknown, gidx: unknown, fidx: unknown, acc: unknown): unknown {
  if ((dvids === null)) {
    return reverse(acc);
  } else {
    const vid = head(dvids);
    const rep0 = xaAirRaVrepGet(vrepM, vid);
    const rep = ((rep0 === null) ? "val" : rep0);
    const rk = xaAirRaRepKind(rep);
    const trets = xaAirRaTgtRets(target);
    const tfp = xaAirRaTgtFp(target);
    const sdivP = (al_equal(opstr, "l.sdiv") || al_equal(opstr, "l.udiv"));
    const sremP = (al_equal(opstr, "l.srem") || al_equal(opstr, "l.urem"));
    const mulhP = (al_equal(opstr, "l.mulh") || al_equal(opstr, "l.umulh"));
    const con = (((idx === 0n) && al_truthy(x64P) && al_truthy(sdivP)) ? [sym("fixed"), "rax"] : (((idx === 0n) && al_truthy(x64P) && (al_truthy(sremP) || al_truthy(mulhP))) ? [sym("fixed"), "rdx"] : (((idx === 0n) && al_truthy(tied0Ok)) ? [sym("tied"), 0n] : ((al_truthy(callP) || al_truthy(retP)) ? (al_eq(rk, sym("fp")) ? (((fidx < 8n) && (fidx < xaListLen(tfp))) ? [sym("fixed"), nth(fidx, tfp)] : sym("fp")) : (al_eq(rk, sym("simd")) ? sym("fp") : ((gidx < xaListLen(trets)) ? [sym("fixed"), nth(gidx, trets)] : sym("any")))) : ((al_eq(rk, sym("fp")) || al_eq(rk, sym("simd"))) ? sym("fp") : sym("any"))))));
    const gidx1 = (
      ((al_truthy(callP) || al_truthy(retP)) &&
        (!(al_eq(rk, sym("fp")))) &&
        (!(al_eq(rk, sym("simd")))))
        ? al_wrap((gidx + 1n))
        : gidx
    );
    const fidx1 = (((al_truthy(callP) || al_truthy(retP)) && al_eq(rk, sym("fp"))) ? al_wrap((fidx + 1n)) : fidx);
    return xaAirRaBridgeBuildDefs(tail(dvids), al_wrap((idx + 1n)), vrepM, opstr, target, callP, retP, tied0Ok, x64P, gidx1, fidx1, cons(xaAirRaMkDef(vid, con), acc));
  }
}

/** Checks whether raw argument 0 is a variable operand so x86-64 two-address ops can legally tie def0 to use0. */
export function xaAirRaBridgeRawArg0VarP(rawArgs: unknown): unknown {
  return (pairp(rawArgs) && al_eq(xaAirVOpTag(head(rawArgs)), sym("var")));
}

/** Lowers one AIR instruction into a MIR instruction with ABI constraints, clobber sets, and effect flags. */
export function xaAirRaBridgeInst(ins: unknown, vmap: unknown, vrepM: unknown, target: unknown): unknown {
  const op = xaAirInstOp(ins);
  const opstr = al_str(op);
  const x64P = al_equal(xaAirRaTgtName(target), "x86-64");
  const rawArgs = xaAirInstArgs(ins);
  const defVids = xaAirRaBridgeDstVids(xaAirInstDsts(ins), vmap, null);
  const attrs = xaAirInstAttrs(ins);
  const inNursP = (
    al_truthy(x64P)
      ? (
        al_equal(opstr, "call.rt")
          ? (
            al_truthy((() => {
              const cn = xaAirVCalleeName(rawArgs);
              return (al_equal(cn, "rt_w1d_in_nursery") || al_equal(cn, "rt_w1d_vec_writable"));
            })())
              ? (al_bool((xaListLen(rawArgs) === 2n)) && al_bool((xaListLen(defVids) === 1n)))
              : null
          )
          : null
      )
      : null
  );
  const callP = ((!al_truthy(inNursP)) ? xaAirVAnyCallOpP(opstr) : null);
  const extCallP = al_equal(opstr, "call.ext");
  const extRawP = al_equal(opstr, "call.ext.raw");
  const cloCallP = (al_equal(opstr, "call.clo") || al_equal(opstr, "h.mv.call"));
  const ngAttr = xaAirVGetAttr(attrs, "nogc");
  const aeres = xaAirVAttrEffMask(attrs, 0n, null);
  const nogcCallP = (
    al_truthy(extRawP)
      ? extRawP
      : (
        al_equal(opstr, "call.rt") &&
        (
          al_bool((!(ngAttr === null))) &&
          (
            al_bool((!(tail(ngAttr) === null))) &&
            (
              al_bool(((tail(aeres) & 28n) === 0n)) &&
              al_bool((xaAirVHasAttrP(attrs, "safepoint") === null))
            )
          )
        )
      )
  );
  const arenaEnterP = al_equal(opstr, "h.arena.enter");
  const arenaExitP = al_equal(opstr, "h.arena.exit");
  const catchEnterP = al_equal(opstr, "h.catch.enter");
  const catchExitP = al_equal(opstr, "h.catch.exit");
  const safepointP = al_or(
    (al_truthy(callP) ? al_bool((!al_truthy(nogcCallP))) : null),
    () => (
      al_truthy(arenaExitP)
        ? arenaExitP
        : (
          al_truthy(catchEnterP)
            ? catchEnterP
            : (al_truthy(catchExitP) ? catchExitP : xaAirRaBridgeIsHGcOpP(opstr))
        )
    )
  );
  const flagDefP = xaAirRaBridgeIsFlagDefOpP(opstr);
  const flagUseP = al_equal(opstr, "l.select");
  const f0 = (al_truthy(safepointP) ? 1n : 0n);
  const f1 = (al_truthy(callP) ? (f0 | 2n) : f0);
  const f2 = (al_truthy(flagDefP) ? (f1 | 4n) : f1);
  const f3 = (al_truthy(flagUseP) ? (f2 | 8n) : f2);
  const f4 = (al_truthy(arenaEnterP) ? (f3 | 16n) : f3);
  const f5 = (al_truthy(arenaExitP) ? (f4 | 32n) : f4);
  const f6 = (al_truthy(catchEnterP) ? (f5 | 64n) : f5);
  const flags = (al_truthy(catchExitP) ? (f6 | 128n) : f6);
  const sdivP = (
    al_equal(opstr, "l.sdiv") ||
    (al_equal(opstr, "l.udiv") || (al_equal(opstr, "l.srem") || al_equal(opstr, "l.urem")))
  );
  const mulClobP = (
    al_equal(opstr, "l.mulh") ||
    (
      al_equal(opstr, "l.umulh") ||
      (al_equal(opstr, "l.mul.ovf") || (al_equal(opstr, "h.fx.div") || al_equal(opstr, "h.fx.mod")))
    )
  );
  const sysP = al_equal(opstr, "l.sys");
  const isaP = al_equal(opstr, "l.isa");
  const isaKind = (
    al_truthy(isaP)
      ? (() => {
        const ka = xaAirVGetAttr(xaAirInstAttrs(ins), "isa");
        if (((!(ka === null)) && stringp(tail(ka)))) {
          return tail(ka);
        } else {
          return "";
        }
      })()
      : ""
  );
  const clobbers = (al_truthy(extCallP) ? append(xaAirRaTgtAllCaller(target), xaAirRaTgtRoot(target)) : ((al_truthy(callP) || al_truthy(arenaExitP) || al_truthy(safepointP) || al_truthy(arenaEnterP)) ? xaAirRaTgtAllCaller(target) : (al_truthy(inNursP) ? ["r10", "flags"] : ((al_truthy(x64P) && al_truthy(isaP)) ? ["rax", "rcx", "rdx", "flags"] : ((al_truthy(isaP) && (al_equal(isaKind, "a64-hvc0") || al_equal(isaKind, "a64-smc0"))) ? cons("flags", xaAirRaTgtAllCaller(target)) : ((al_truthy(isaP) && (al_equal(isaKind, "a64-rndr") || al_equal(isaKind, "a64-rndrrs"))) ? cons("flags", xaAirRaTgtScratch(target)) : (al_truthy(isaP) ? xaAirRaTgtScratch(target) : ((al_truthy(x64P) && al_truthy(sysP)) ? ["rax", "rcx", "r11"] : (al_truthy(sysP) ? xaAirRaTgtScratch(target) : ((al_truthy(x64P) && (al_truthy(sdivP) || al_truthy(mulClobP))) ? ["rax", "rdx"] : null))))))))));
  const uses = xaAirRaBridgeBuildUsesRaw(rawArgs, 0n, vmap, vrepM, opstr, target, callP, cloCallP, x64P, 0n, 0n, null);
  const tied0Ok = (
    al_truthy(x64P)
      ? (
        al_truthy(xaAirRaBridgeIsX642addrP(opstr))
          ? (al_truthy(xaAirRaBridgeRawArg0VarP(rawArgs)) ? (pairp(uses) && pairp(defVids)) : null)
          : null
      )
      : null
  );
  const defs = xaAirRaBridgeBuildDefs(defVids, 0n, vrepM, opstr, target, callP, null, tied0Ok, x64P, 0n, 0n, null);
  const mop = (
    (al_equal(opstr, "l.fix.word") &&
      al_truthy((() => {
        const ta = xaAirVGetAttr(xaAirInstAttrs(ins), "tag0");
        return (al_bool((!(ta === null))) && al_bool((!(tail(ta) === null))));
      })()))
      ? "l.fix.word.t0"
      : opstr
  );
  return xaAirRaMkMinst(mop, uses, defs, clobbers, flags);
}

/** Lowers all body instructions of an AIR block into an ordered list of MIR instructions. */
export function xaAirRaBridgeInstsLoop(insts: unknown, i: unknown, n: unknown, vmap: unknown, vrepM: unknown, target: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaAirRaBridgeInstsLoop(insts, al_wrap((i + 1n)), n, vmap, vrepM, target, cons(xaAirRaBridgeInst(xaAirVInstAt(insts, i), vmap, vrepM, target), acc));
  }
}

/** Zips successor block parameter vregs with branch variable arguments to form `(dst . src)` edge-copy pairs. */
export function xaAirRaBridgeEdgePairs(params: unknown, args: unknown, vmap: unknown, acc: unknown): unknown {
  if (((params === null) || (args === null))) {
    return reverse(acc);
  } else {
    const pvid = head(params);
    const aop = head(args);
    if (al_eq(xaAirVOpTag(aop), sym("var"))) {
      const vid = xaAirRaVmapGet(vmap, xaAirVOpArg1(aop));
      if ((vid === null)) {
        return xaAirRaBridgeEdgePairs(tail(params), tail(args), vmap, acc);
      } else {
        return xaAirRaBridgeEdgePairs(tail(params), tail(args), vmap, cons(cons(pvid, vid), acc));
      }
    } else {
      return xaAirRaBridgeEdgePairs(tail(params), tail(args), vmap, acc);
    }
  }
}

/** Extracts successor block IDs and edge-copy lists from branch/switch target operands. */
export function xaAirRaBridgeBlkRefsLoop(xs: unknown, bmap: unknown, bpvids: unknown, vmap: unknown, succsAcc: unknown, ecAcc: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(succsAcc), reverse(ecAcc));
  } else {
    const it = head(xs);
    const bref = (al_eq(xaAirVOpTag(it), sym("sw-arm")) ? xaAirVOpArg2(it) : it);
    if (al_eq(xaAirVOpTag(bref), sym("blk-ref"))) {
      const bname = xaAirVOpArg1(bref);
      const bargs = xaAirVOpArg2(bref);
      const sbid = (bmap.get(bname) ?? null);
      if ((sbid === null)) {
        return xaAirRaBridgeBlkRefsLoop(tail(xs), bmap, bpvids, vmap, succsAcc, ecAcc);
      } else {
        const sparams = ((vecp(bpvids) && (sbid < al_len(bpvids))) ? al_vec_ref(bpvids, sbid) : null);
        const pairs = xaAirRaBridgeEdgePairs(sparams, bargs, vmap, null);
        return xaAirRaBridgeBlkRefsLoop(tail(xs), bmap, bpvids, vmap, cons(sbid, succsAcc), ((pairs === null) ? ecAcc : cons([sbid, pairs], ecAcc)));
      }
    } else {
      return xaAirRaBridgeBlkRefsLoop(tail(xs), bmap, bpvids, vmap, succsAcc, ecAcc);
    }
  }
}

/** Scans block body instructions for `h.case` dispatch ops to collect their target successors and edge copies. */
export function xaAirRaBridgeHcaseRefsInsts(insts: unknown, i: unknown, n: unknown, bmap: unknown, bpvids: unknown, vmap: unknown, succsAcc: unknown, ecAcc: unknown): unknown {
  if ((i >= n)) {
    return cons(succsAcc, ecAcc);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const opstr = al_str(xaAirInstOp(ins));
    if (al_equal(opstr, "h.case")) {
      const refs = xaAirRaBridgeBlkRefsLoop(xaAirInstArgs(ins), bmap, bpvids, vmap, null, null);
      return xaAirRaBridgeHcaseRefsInsts(insts, al_wrap((i + 1n)), n, bmap, bpvids, vmap, xaAppendFast(succsAcc, head(refs)), xaAppendFast(ecAcc, tail(refs)));
    } else {
      return xaAirRaBridgeHcaseRefsInsts(insts, al_wrap((i + 1n)), n, bmap, bpvids, vmap, succsAcc, ecAcc);
    }
  }
}

/**
 * Compute catch handler targets & active catch stack per block on air-fn
 * Simulates `h.catch.enter`/`h.catch.exit` stack updates across a block and records abnormal edges to active handlers.
 */
export function xaAirRaBridgeCatchStepInsts(insts: unknown, i: unknown, n: unknown, bmap: unknown, cstk: unknown, abnAcc: unknown, htargetsAcc: unknown, pushedFull: unknown): unknown {
  if ((i >= n)) {
    return [cstk, abnAcc, htargetsAcc];
  } else {
    const ins = xaAirVInstAt(insts, i);
    const opstr = al_str(xaAirInstOp(ins));
    if (al_equal(opstr, "h.catch.enter")) {
      const refs = xaAirRaBridgeBlkRefsLoop(xaAirInstArgs(ins), bmap, [], new Map(), null, null);
      const hid = (pairp(head(refs)) ? head(head(refs)) : null);
      if ((hid === null)) {
        return xaAirRaBridgeCatchStepInsts(insts, al_wrap((i + 1n)), n, bmap, cstk, abnAcc, htargetsAcc, pushedFull);
      } else {
        return xaAirRaBridgeCatchStepInsts(insts, al_wrap((i + 1n)), n, bmap, cons(hid, cstk), cons(hid, abnAcc), cons([hid, cstk], htargetsAcc), null);
      }
    } else if (al_equal(opstr, "h.catch.exit")) {
      return xaAirRaBridgeCatchStepInsts(insts, al_wrap((i + 1n)), n, bmap, (pairp(cstk) ? tail(cstk) : null), abnAcc, htargetsAcc, null);
    } else {
      const throwP = al_or(
        xaAirVAnyCallOpP(opstr),
        () => al_or(
          xaAirRaBridgeIsHGcOpP(opstr),
          () => (al_equal(opstr, "h.arena.enter") || al_equal(opstr, "h.arena.exit"))
        )
      );
      if ((al_truthy(throwP) && pairp(cstk))) {
        if (al_truthy(pushedFull)) {
          return xaAirRaBridgeCatchStepInsts(insts, al_wrap((i + 1n)), n, bmap, cstk, abnAcc, htargetsAcc, true);
        } else {
          return xaAirRaBridgeCatchStepInsts(insts, al_wrap((i + 1n)), n, bmap, cstk, xaAppendFast(cstk, abnAcc), htargetsAcc, true);
        }
      } else {
        return xaAirRaBridgeCatchStepInsts(insts, al_wrap((i + 1n)), n, bmap, cstk, abnAcc, htargetsAcc, pushedFull);
      }
    }
  }
}

/** Collects normal CFG successors of an AIR block for forward catch-stack propagation. */
export function xaAirRaBridgeCatchSuccs(blocks: unknown, blk: unknown, bmap: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const term = xaAirBlkTerm(blk);
  const hr = xaAirRaBridgeHcaseRefsInsts(insts, 0n, xaAirVNinsts(insts), bmap, [], new Map(), null, null);
  const tr = (
    (term === null)
      ? cons(null, null)
      : xaAirRaBridgeBlkRefsLoop(xaAirTermArgs(term), bmap, [], new Map(), null, null)
  );
  return xaAirRaIsetFromList(xaAppendFast(head(hr), head(tr)));
}

/** Seeds unvisited successor blocks onto the catch-stack BFS worklist with the outgoing catch stack. */
export function xaAirRaBridgeCatchWlPush(targets: unknown, cstk: unknown, cstkIn: unknown, q: unknown, vis: unknown): unknown {
  if ((targets === null)) {
    return [cstkIn, q, vis];
  } else {
    const tb = head(targets);
    if ((!vis.has(tb))) {
      return xaAirRaBridgeCatchWlPush(tail(targets), cstk, mapPut(cstkIn, tb, cstk), xaAirRaQPush(tb, q), mapPut(vis, tb, true));
    } else {
      return xaAirRaBridgeCatchWlPush(tail(targets), cstk, cstkIn, q, vis);
    }
  }
}

/** Enqueues newly discovered catch handler blocks with the enclosing catch stack active before `h.catch.enter`. */
export function xaAirRaBridgeCatchPropHandlers(htargets: unknown, cstkIn: unknown, q: unknown, vis: unknown): unknown {
  if ((htargets === null)) {
    return [cstkIn, q, vis];
  } else {
    const h = head(htargets);
    const res = xaAirRaBridgeCatchWlPush([nth(0n, h)], nth(1n, h), cstkIn, q, vis);
    return xaAirRaBridgeCatchPropHandlers(tail(htargets), nth(0n, res), nth(1n, res), nth(2n, res));
  }
}

/** Runs forward BFS over the AIR CFG to compute abnormal control-flow edges from throwing blocks to active handlers. */
export function xaAirRaBridgeCatchWl(q: unknown, vis: unknown, blocks: unknown, bmap: unknown, cstkIn: unknown, abnEdgesM: unknown): unknown {
  if (al_truthy(xaAirRaQEmptyP(q))) {
    return abnEdgesM;
  } else {
    const pop = xaAirRaQPop(q);
    const bid = pop[0];
    const q1 = pop[1];
    const blk = xaAirVBlkAt(blocks, bid);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const tmOp = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    const stk0 = (cstkIn.get(bid) ?? null);
    const sr = xaAirRaBridgeCatchStepInsts(insts, 0n, xaAirVNinsts(insts), bmap, stk0, null, null, null);
    const stk1 = nth(0n, sr);
    const abn0 = nth(1n, sr);
    const htargets = nth(2n, sr);
    const abn2 = (
      (pairp(stk1) && (al_equal(tmOp, "h.catch-ret") || al_equal(tmOp, "trap")))
        ? xaAppendFast(stk1, abn0)
        : abn0
    );
    const abnM1 = ((abn2 === null) ? abnEdgesM : mapPut(abnEdgesM, bid, xaAirRaIsetFromList(abn2)));
    const succs = xaAirRaBridgeCatchSuccs(blocks, blk, bmap);
    const pr1 = xaAirRaBridgeCatchWlPush(succs, stk1, cstkIn, q1, vis);
    const pr2 = xaAirRaBridgeCatchPropHandlers(htargets, nth(0n, pr1), nth(1n, pr1), nth(2n, pr1));
    return xaAirRaBridgeCatchWl(nth(1n, pr2), nth(2n, pr2), blocks, bmap, nth(0n, pr2), abnM1);
  }
}

/** Scans AIR block body instructions for `h.catch.enter` sites and returns `(inst-idx . handler-bid)` pairs in order. */
export function xaAirRaBridgeCatchEntersInsts(insts: unknown, i: unknown, n: unknown, bmap: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirInstOp(ins);
    if ((al_eq(op, sym("h.catch.enter")) || al_equal(op, "h.catch.enter"))) {
      const refs = xaAirRaBridgeBlkRefsLoop(xaAirInstArgs(ins), bmap, [], new Map(), null, null);
      const hid = (pairp(head(refs)) ? head(head(refs)) : null);
      return xaAirRaBridgeCatchEntersInsts(insts, al_wrap((i + 1n)), n, bmap, ((hid === null) ? acc : cons(cons(i, hid), acc)));
    } else {
      return xaAirRaBridgeCatchEntersInsts(insts, al_wrap((i + 1n)), n, bmap, acc);
    }
  }
}

/** Returns true if any MIR instruction in a list has at least one bit set from the given flags mask. */
export function xaAirRaBridgeAnyFlagP(minsts: unknown, mask: unknown): unknown {
  if ((minsts === null)) {
    return null;
  } else if ((!((al_vec_ref(head(minsts), 4n) & mask) === 0n))) {
    return true;
  } else {
    return xaAirRaBridgeAnyFlagP(tail(minsts), mask);
  }
}

/** Lowers every AIR block (body, terminator, normal/abnormal successors, edge copies) and tracks function-wide safepoint/catch flags. */
export function xaAirRaBridgeBlocksLoop(blocks: unknown, i: unknown, n: unknown, bmap: unknown, bpvids: unknown, vmap: unknown, vrepM: unknown, abnEdgesM: unknown, target: unknown, blkAcc: unknown, spP: unknown, catchP: unknown): unknown {
  if ((i >= n)) {
    return [xaAirListToVec(reverse(blkAcc)), spP, catchP];
  } else {
    const blk = xaAirVBlkAt(blocks, i);
    const bname = xaAirBlkName(blk);
    const battrs = xaAirBlkAttrs(blk);
    const coldP = al_or(xaAirVHasAttrP(battrs, "cold"), () => xaAirVHasAttrP(battrs, "pwf-cold"));
    const handlerP = xaAirVHasAttrP(battrs, "handler");
    const params = al_vec_ref(bpvids, i);
    const insts = xaAirBlkInsts(blk);
    const minstsBody = xaAirRaBridgeInstsLoop(insts, 0n, xaAirVNinsts(insts), vmap, vrepM, target, null);
    const tm = xaAirBlkTerm(blk);
    const tmOp = al_str(xaAirTermOp(tm));
    const tmArgs = xaAirTermArgs(tm);
    const tcallP = xaAirVTailcallOpP(tmOp);
    const cloTcallP = al_equal(tmOp, "tailcall.clo");
    const retP = al_equal(tmOp, "ret");
    const brP = al_equal(tmOp, "br");
    const cretP = al_equal(tmOp, "h.catch-ret");
    const userTrapP = (al_equal(tmOp, "trap") && (pairp(tmArgs) && al_equal(xaAirVOpArg1(head(tmArgs)), "user")));
    const x64P = al_equal(xaAirRaTgtName(target), "x86-64");
    const tmUses = xaAirRaBridgeBuildUsesRaw(tmArgs, 0n, vmap, vrepM, tmOp, target, (al_truthy(retP) ? retP : tcallP), cloTcallP, x64P, 0n, 0n, null);
    const tmFlags = ((al_truthy(brP) ? 8n : 0n) | ((al_truthy(cretP) || al_truthy(userTrapP)) ? 1n : 0n));
    const tmMinst = xaAirRaMkMinst(tmOp, tmUses, null, null, tmFlags);
    const minsts = xaAppendFast(minstsBody, [tmMinst]);
    const hcaseRefs = xaAirRaBridgeHcaseRefsInsts(insts, 0n, xaAirVNinsts(insts), bmap, bpvids, vmap, null, null);
    const trefs = xaAirRaBridgeBlkRefsLoop(tmArgs, bmap, bpvids, vmap, null, null);
    const abnSuccs = (abnEdgesM.get(i) ?? null);
    const normSuccs = xaAirRaIsetFromList(xaAppendFast(head(hcaseRefs), head(trefs)));
    const succs = ((abnSuccs === null) ? normSuccs : xaAirRaIsetUnion(abnSuccs, normSuccs));
    const ecs = xaAppendFast(tail(hcaseRefs), tail(trefs));
    const hasCe = xaAirRaBridgeAnyFlagP(minstsBody, 64n);
    const ceTargets = (
      al_truthy(hasCe)
        ? xaAirRaBridgeCatchEntersInsts(insts, 0n, xaAirVNinsts(insts), bmap, null)
        : null
    );
    const blkCatch = (
      al_truthy(handlerP)
        ? handlerP
        : (al_truthy(hasCe) ? hasCe : al_or(xaAirRaBridgeAnyFlagP(minsts, 128n), () => cretP))
    );
    const blkSp = (al_truthy(blkCatch) ? blkCatch : xaAirRaBridgeAnyFlagP(minsts, 1n));
    const mblk = (
      (abnSuccs === null)
        ? xaAirRaMkMblkHc(i, bname, coldP, handlerP, params, minsts, succs, ecs, ceTargets)
        : xaAirRaMkMblkHca(i, bname, coldP, handlerP, params, minsts, succs, ecs, ceTargets, normSuccs)
    );
    return xaAirRaBridgeBlocksLoop(blocks, al_wrap((i + 1n)), n, bmap, bpvids, vmap, vrepM, abnEdgesM, target, cons(mblk, blkAcc), (al_truthy(spP) ? spP : blkSp), (al_truthy(catchP) ? catchP : blkCatch));
  }
}

/** Fast pre-check detecting whether any AIR block has the `handler` attribute so non-catching functions skip catch BFS. */
export function xaAirRaBlocksHaveHandlerP(blocks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(xaAirVBlkAt(blocks, i)), "handler"))) {
    return true;
  } else {
    return xaAirRaBlocksHaveHandlerP(blocks, al_wrap((i + 1n)), n);
  }
}

/** Top-level AIR-to-MIR bridge producing a complete `ra-mfn` ready for RPO, liveness, and register allocation. */
export function xaAirRaFromAirFn(airFn: unknown, target: unknown): unknown {
  const blocks = xaAirFnBlocks(airFn);
  const nblks = xaAirVNblks(blocks);
  const valtbl = xaAirFnValtbl(airFn);
  const vars = xaAirVOrderedVars(airFn);
  const vr = xaAirRaBridgeVregsLoop(vars, valtbl, 0n, new Map(), new Map(), null);
  const vmap = nth(0n, vr);
  const vrepM = nth(1n, vr);
  const vregs = nth(2n, vr);
  const bmap = xaAirRaBridgeBlkMapLoop(blocks, 0n, nblks, new Map());
  const bpvids = xaAirRaBridgeBlkParamVidsLoop(blocks, 0n, nblks, vmap, null);
  const abnEdgesM = (
    ((nblks === 0n) || (!(al_truthy(xaAirRaBlocksHaveHandlerP(blocks, 0n, nblks)))))
      ? new Map()
      : xaAirRaBridgeCatchWl(xaAirRaQPush(0n, cons(null, null)), mapPut(new Map(), 0n, true), blocks, bmap, mapPut(new Map(), 0n, null), new Map())
  );
  const bres = xaAirRaBridgeBlocksLoop(blocks, 0n, nblks, bmap, bpvids, vmap, vrepM, abnEdgesM, target, null, null, null);
  return xaAirRaMkMfn(xaAirFnName(airFn), vregs, nth(0n, bres), nth(1n, bres), nth(2n, bres), xaAirFnAttrs(airFn));
}

/** Returns true if `needle` occurs anywhere inside `hay` (non-allocating native substring search). */
export function xaAirRaStrHasP(hay: unknown, needle: unknown): unknown {
  return al_bool((stringFind(hay, needle, 0n) >= 0n));
}

/** True when all bytes of `s` from index `i` to `n` are ASCII digits `0..9`. */
export function xaAirRaAllDigitsP(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      return xaAirRaAllDigitsP(s, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/**
 * Fast negative filter for compiler-generated `<2..3 lowercase letters>_<digits>` block names (such as `lb_0`,
 * `cth_1`, `cel_2`, `thn_0`, `els_1`, `ifj_3`, `and_2`, `or_3`, `entry`) that cannot contain slow/err/trap/oob/fail.
 */
export function xaAirRaColdNameP(nm: unknown): unknown {
  const n = al_len(nm);
  if ((n < 3n)) {
    return null;
  } else if (((n === 5n) && al_equal(nm, "entry"))) {
    return null;
  } else if (((n >= 4n) && (al_at(nm, 2n) === 95n) && al_truthy(xaAirRaAllDigitsP(nm, 3n, n)))) {
    return null;
  } else if (((n >= 5n) &&
    (al_at(nm, 3n) === 95n) &&
    al_truthy(xaAirRaAllDigitsP(nm, 4n, n)) &&
    al_truthy((() => {
      const c0 = al_at(nm, 0n);
      return (
        al_bool((!(c0 === 101n))) &&
        (al_bool((!(c0 === 69n))) && (al_bool((!(c0 === 111n))) && al_bool((!(c0 === 79n)))))
      );
    })()))) {
    return null;
  } else {
    const low = stringDowncase(nm);
    return al_or(
      xaAirRaStrHasP(low, "slow"),
      () => al_or(
        xaAirRaStrHasP(low, "err"),
        () => al_or(
          xaAirRaStrHasP(low, "trap"),
          () => al_or(xaAirRaStrHasP(low, "oob"), () => xaAirRaStrHasP(low, "fail"))
        )
      )
    );
  }
}

/** Heuristically identifies cold blocks (cold/handler attr, trap/tailcall terminator, or slow/err/oob label) to defer in layout. */
export function xaAirRaRpoColdBlkP(blk: unknown): unknown {
  return al_or(
    al_vec_ref(blk, 2n),
    () => al_or(
      al_vec_ref(blk, 7n),
      () => (() => {
        const minsts = al_vec_ref(blk, 4n);
        const nm = al_len(minsts);
        const tmOp = ((nm > 0n) ? al_vec_ref(al_vec_ref(minsts, al_wrap((nm - 1n))), 0n) : "");
        return al_or(
          xaAirVTailcallOpP(tmOp),
          () => (
            al_equal(tmOp, "trap")
              ? true
              : (() => {
                const bn = al_vec_ref(blk, 1n);
                return xaAirRaColdNameP((stringp(bn) ? bn : al_str(bn)));
              })()
          )
        );
      })()
    )
  );
}

/** Evaluates `xa-air-ra-rpo-cold-blk-p` once per block into a vector so successor ordering never re-derives it per edge. */
export function xaAirRaRpoColdVecLoop(blks: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirRaRpoColdVecLoop(blks, al_wrap((i + 1n)), n, cons(xaAirRaRpoColdBlkP(al_vec_ref(blks, i)), acc));
  }
}

/**
 * Orders DFS successors with cold blocks pushed first so reverse postorder places hot paths before cold paths
 * (`cold-v` holds the precomputed per-block cold predicate).
 */
export function xaAirRaRpoSplitSuccs(succs: unknown, coldV: unknown, hotAcc: unknown, coldAcc: unknown): unknown {
  if ((succs === null)) {
    return xaAppendFast(reverse(coldAcc), reverse(hotAcc));
  } else {
    const s = head(succs);
    const coldP = ((s >= 0n) ? ((s < al_len(coldV)) ? al_vec_ref(coldV, s) : null) : null);
    if (al_truthy(coldP)) {
      return xaAirRaRpoSplitSuccs(tail(succs), coldV, hotAcc, cons(s, coldAcc));
    } else {
      return xaAirRaRpoSplitSuccs(tail(succs), coldV, cons(s, hotAcc), coldAcc);
    }
  }
}

/**
 * Block-id sets for the DFS walks: a fixnum bitmask when the function has at most 60 blocks, else a persistent
 * i64-vec of 32-bit words (an update copies only nblks/32 words, no map node).
 */
export function xaAirRaBsetNew(nblks: unknown): unknown {
  if ((nblks <= 60n)) {
    return 0n;
  } else {
    return new Array(al_idx(al_wrap(((nblks >> 5n) + 1n)))).fill(0n);
  }
}

/** True when block `b` is in block set `bs`. */
export function xaAirRaBsetHas(bs: unknown, b: unknown): unknown {
  if (numberp(bs)) {
    return al_bool((!((bs & al_wrap((1n << (b & 63n)))) === 0n)));
  } else {
    return al_bool((!((al_vec_ref(bs, (b >> 5n)) & al_wrap((1n << ((b & 31n) & 63n)))) === 0n)));
  }
}

/** Block set `bs` with `b` added. */
export function xaAirRaBsetAdd(bs: unknown, b: unknown): unknown {
  if (numberp(bs)) {
    return (bs | al_wrap((1n << (b & 63n))));
  } else {
    const w = (b >> 5n);
    return i64VecSet(bs, w, (al_vec_ref(bs, w) | al_wrap((1n << ((b & 31n) & 63n)))));
  }
}

/** Block set `bs` with `b` removed. */
export function xaAirRaBsetDel(bs: unknown, b: unknown): unknown {
  if (numberp(bs)) {
    return xaAirRaBmAndnot(bs, al_wrap((1n << (b & 63n))));
  } else {
    const w = (b >> 5n);
    return i64VecSet(bs, w, xaAirRaBmAndnot(al_vec_ref(bs, w), al_wrap((1n << ((b & 31n) & 63n)))));
  }
}

/**
 * Returns the DFS stack depth (frames at/below `hd`, higher = deeper inner loop) of loop header `hd`, or 0 if absent.
 * Higher depth identifies an inner loop header so inner-loop bodies stay contiguous in RPO layout.
 */
// local
function xaAirRaRpoHdDepth(frames: unknown, hd: unknown): unknown {
  if ((frames === null)) {
    return 0n;
  } else if ((head(head(frames)) === hd)) {
    return xaListLen(frames);
  } else {
    return xaAirRaRpoHdDepth(tail(frames), hd);
  }
}

/**
 * Finds loop headers and in-loop path edges by an explicit-stack DFS from entry, recording each edge's innermost
 * enclosing header depth in `heads` (`parent -> ((child . depth) ...)`).
 */
export function xaAirRaRpoHeadsLoop(stk: unknown, blks: unknown, nblks: unknown, vis: unknown, onstk: unknown, heads: unknown): unknown {
  if ((stk === null)) {
    return heads;
  } else {
    const top = head(stk);
    const remStk = tail(stk);
    const bid = head(top);
    const remSuccs = tail(top);
    if ((remSuccs === null)) {
      return xaAirRaRpoHeadsLoop(remStk, blks, nblks, vis, xaAirRaBsetDel(onstk, bid), heads);
    } else {
      const s = head(remSuccs);
      const nstk = cons(cons(bid, tail(remSuccs)), remStk);
      if (((s < 0n) || (s >= nblks))) {
        return xaAirRaRpoHeadsLoop(nstk, blks, nblks, vis, onstk, heads);
      } else if (al_truthy(xaAirRaBsetHas(onstk, s))) {
        const d = xaAirRaRpoHdDepth(nstk, s);
        const nh = xaAirRaRpoMarkPath(nstk, s, d, heads);
        return xaAirRaRpoHeadsLoop(nstk, blks, nblks, vis, onstk, nh);
      } else if (al_truthy(xaAirRaBsetHas(vis, s))) {
        return xaAirRaRpoHeadsLoop(nstk, blks, nblks, vis, onstk, heads);
      } else {
        return xaAirRaRpoHeadsLoop(cons(cons(s, al_vec_ref(al_vec_ref(blks, s), 5n)), nstk), blks, nblks, xaAirRaBsetAdd(vis, s), xaAirRaBsetAdd(onstk, s), heads);
      }
    }
  }
}

/** Recorded innermost loop depth for edge `(* -> s)` in alist `al`, or 0 when outside all loops. */
// local
function xaAirRaRpoEdgeDepth(s: unknown, al: unknown): unknown {
  if ((al === null)) {
    return 0n;
  } else if ((head(head(al)) === s)) {
    return tail(head(al));
  } else {
    return xaAirRaRpoEdgeDepth(s, tail(al));
  }
}

/** Splits successors into `(cold-list . hot-list)` preserving original order in each partition. */
// local
function xaAirRaRpoPartCold(succs: unknown, coldV: unknown, coldAcc: unknown, hotAcc: unknown): unknown {
  if ((succs === null)) {
    return cons(reverse(coldAcc), reverse(hotAcc));
  } else {
    const s = head(succs);
    if (((s >= 0n) && (s < al_len(coldV)) && al_truthy(al_vec_ref(coldV, s)))) {
      return xaAirRaRpoPartCold(tail(succs), coldV, cons(s, coldAcc), hotAcc);
    } else {
      return xaAirRaRpoPartCold(tail(succs), coldV, coldAcc, cons(s, hotAcc));
    }
  }
}

/**
 * DFS successor order of block `bid`: cold successors first, then hot ones ordered by ascending innermost loop depth
 * so reverse postorder keeps inner loop bodies contiguous right after their header and before exit/outer-loop paths.
 */
export function xaAirRaRpoOrderSuccs(bid: unknown, blks: unknown, coldV: unknown, heads: unknown, nblks: unknown): unknown {
  const part = xaAirRaRpoPartCold(al_vec_ref(al_vec_ref(blks, bid), 5n), coldV, null, null);
  const cold = head(part);
  const hot = tail(part);
  const hot1 = (
    (pairp(hot) && pairp(tail(hot)) && heads.has(bid))
      ? xaAirRaRpoSortHot(hot, (heads.get(bid) ?? null), null)
      : hot
  );
  if ((cold === null)) {
    return hot1;
  } else {
    return xaAppendFast(cold, hot1);
  }
}

/** Iterative explicit-stack DFS building reverse postorder over reachable CFG blocks. */
export function xaAirRaRpoDfsLoop(stk: unknown, blks: unknown, coldV: unknown, heads: unknown, nblks: unknown, vis: unknown, rpo: unknown): unknown {
  if ((stk === null)) {
    return cons(vis, rpo);
  } else {
    const top = head(stk);
    const remStk = tail(stk);
    const bid = head(top);
    const remSuccs = tail(top);
    if ((remSuccs === null)) {
      return xaAirRaRpoDfsLoop(remStk, blks, coldV, heads, nblks, vis, cons(bid, rpo));
    } else {
      const s = head(remSuccs);
      const nstk = cons(cons(bid, tail(remSuccs)), remStk);
      if (((s >= 0n) && (s < nblks) && (!(al_truthy(xaAirRaBsetHas(vis, s)))))) {
        const ssuccs = xaAirRaRpoOrderSuccs(s, blks, coldV, heads, nblks);
        return xaAirRaRpoDfsLoop(cons(cons(s, ssuccs), nstk), blks, coldV, heads, nblks, xaAirRaBsetAdd(vis, s), rpo);
      } else {
        return xaAirRaRpoDfsLoop(nstk, blks, coldV, heads, nblks, vis, rpo);
      }
    }
  }
}

/** Appends RPO traversals of any unreachable blocks after reachable blocks so every block gets a linear span. */
export function xaAirRaRpoUnreachedLoop(i: unknown, nblks: unknown, blks: unknown, coldV: unknown, heads: unknown, vis: unknown, acc: unknown): unknown {
  if ((i >= nblks)) {
    return acc;
  } else if ((!(al_truthy(xaAirRaBsetHas(vis, i))))) {
    const ssuccs = xaAirRaRpoOrderSuccs(i, blks, coldV, heads, nblks);
    const res = xaAirRaRpoDfsLoop([cons(i, ssuccs)], blks, coldV, heads, nblks, xaAirRaBsetAdd(vis, i), null);
    return xaAirRaRpoUnreachedLoop(al_wrap((i + 1n)), nblks, blks, coldV, heads, head(res), xaAppendFast(acc, tail(res)));
  } else {
    return xaAirRaRpoUnreachedLoop(al_wrap((i + 1n)), nblks, blks, coldV, heads, vis, acc);
  }
}

/** Computes the linear block order for interval numbering with entry block 0 first and cold/unreachable blocks last. */
export function xaAirRaRpoOrder(mfn: unknown): unknown {
  const blks = al_vec_ref(mfn, 3n);
  return xaAirRaRpoOrderCv(mfn, xaAirRaRpoColdVecLoop(blks, 0n, al_len(blks), null));
}

/** In-place block set of `nblks` (more than 60) blocks holding block 0. */
// local
/** @unique -> !i64-vec */
function xaAirRaBsetU0(nblks: unknown): bigint[] {
  return i64VecSet(new Array(al_idx(al_wrap(((nblks >> 5n) + 1n)))).fill(0n), 0n, 1n);
}

/** xa-air-ra-rpo-heads-loop over in-place block sets (`vis`, `onstk`: unique bsets of more than 60 blocks). */
// local
/** @unique vis: !i64-vec, onstk: !i64-vec */
function xaAirRaRpoHeadsLoopU(stk: unknown, blks: unknown, nblks: unknown, vis: bigint[], onstk: bigint[], heads: unknown): unknown {
  if ((stk === null)) {
    return heads;
  } else {
    const top = head(stk);
    const remStk = tail(stk);
    const bid = head(top);
    const remSuccs = tail(top);
    if ((remSuccs === null)) {
      return xaAirRaRpoHeadsLoopU(remStk, blks, nblks, vis, i64VecSet(
        onstk,
        (bid >> 5n),
        xaAirRaBmAndnot(al_vec_ref(onstk, (bid >> 5n)), al_wrap((1n << ((bid & 31n) & 63n))))
      ), heads);
    } else {
      const s = head(remSuccs);
      const nstk = cons(cons(bid, tail(remSuccs)), remStk);
      if (((s < 0n) || (s >= nblks))) {
        return xaAirRaRpoHeadsLoopU(nstk, blks, nblks, vis, onstk, heads);
      } else if ((!((al_vec_ref(onstk, (s >> 5n)) & al_wrap((1n << ((s & 31n) & 63n)))) === 0n))) {
        const d = xaAirRaRpoHdDepth(nstk, s);
        const nh = xaAirRaRpoMarkPath(nstk, s, d, heads);
        return xaAirRaRpoHeadsLoopU(nstk, blks, nblks, vis, onstk, nh);
      } else if ((!((al_vec_ref(vis, (s >> 5n)) & al_wrap((1n << ((s & 31n) & 63n)))) === 0n))) {
        return xaAirRaRpoHeadsLoopU(nstk, blks, nblks, vis, onstk, heads);
      } else {
        return xaAirRaRpoHeadsLoopU(cons(cons(s, al_vec_ref(al_vec_ref(blks, s), 5n)), nstk), blks, nblks, i64VecSet(vis, (s >> 5n), (al_vec_ref(vis, (s >> 5n)) | al_wrap((1n << ((s & 31n) & 63n))))), i64VecSet(onstk, (s >> 5n), (al_vec_ref(onstk, (s >> 5n)) | al_wrap((1n << ((s & 31n) & 63n))))), heads);
      }
    }
  }
}

/**
 * xa-air-ra-rpo-dfs-loop then xa-air-ra-rpo-unreached-loop over an in-place visited set `vis` (more than 60 blocks):
 * a finished traversal `rpo` is appended to `acc`, then the next unvisited block from `i` on starts another; returns
 * the whole order.
 */
// local
/** @unique vis: !i64-vec */
function xaAirRaRpoDfsAllU(stk: unknown, i: unknown, blks: unknown, coldV: unknown, heads: unknown, nblks: unknown, vis: bigint[], rpo: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    const acc1 = ((rpo === null) ? acc : xaAppendFast(acc, rpo));
    if ((i >= nblks)) {
      return acc1;
    } else if (((al_vec_ref(vis, (i >> 5n)) & al_wrap((1n << ((i & 31n) & 63n)))) === 0n)) {
      return xaAirRaRpoDfsAllU([cons(i, xaAirRaRpoOrderSuccs(i, blks, coldV, heads, nblks))], al_wrap((i + 1n)), blks, coldV, heads, nblks, i64VecSet(vis, (i >> 5n), (al_vec_ref(vis, (i >> 5n)) | al_wrap((1n << ((i & 31n) & 63n))))), null, acc1);
    } else {
      return xaAirRaRpoDfsAllU(null, al_wrap((i + 1n)), blks, coldV, heads, nblks, vis, null, acc1);
    }
  } else {
    const top = head(stk);
    const remStk = tail(stk);
    const bid = head(top);
    const remSuccs = tail(top);
    if ((remSuccs === null)) {
      return xaAirRaRpoDfsAllU(remStk, i, blks, coldV, heads, nblks, vis, cons(bid, rpo), acc);
    } else {
      const s = head(remSuccs);
      const nstk = cons(cons(bid, tail(remSuccs)), remStk);
      if (((s >= 0n) &&
        (s < nblks) &&
        ((al_vec_ref(vis, (s >> 5n)) & al_wrap((1n << ((s & 31n) & 63n)))) === 0n))) {
        return xaAirRaRpoDfsAllU(cons(cons(s, xaAirRaRpoOrderSuccs(s, blks, coldV, heads, nblks)), nstk), i, blks, coldV, heads, nblks, i64VecSet(vis, (s >> 5n), (al_vec_ref(vis, (s >> 5n)) | al_wrap((1n << ((s & 31n) & 63n))))), rpo, acc);
      } else {
        return xaAirRaRpoDfsAllU(nstk, i, blks, coldV, heads, nblks, vis, rpo, acc);
      }
    }
  }
}

/**
 * xa-air-ra-rpo-order with the per-block cold predicates `cold-v` already computed (in-place visited and on-stack
 * sets above 60 blocks).
 */
export function xaAirRaRpoOrderCv(mfn: unknown, coldV: unknown): unknown {
  const blks = al_vec_ref(mfn, 3n);
  const nblks = al_len(blks);
  if ((nblks === 0n)) {
    return null;
  } else if ((nblks > 60n)) {
    const heads = xaAirRaRpoHeadsLoopU([cons(0n, al_vec_ref(al_vec_ref(blks, 0n), 5n))], blks, nblks, xaAirRaBsetU0(nblks), xaAirRaBsetU0(nblks), new Map());
    const s0 = xaAirRaRpoOrderSuccs(0n, blks, coldV, heads, nblks);
    return xaAirRaRpoDfsAllU([cons(0n, s0)], 1n, blks, coldV, heads, nblks, xaAirRaBsetU0(nblks), null, null);
  } else {
    const s00 = xaAirRaBsetAdd(xaAirRaBsetNew(nblks), 0n);
    const heads = xaAirRaRpoHeadsLoop([cons(0n, al_vec_ref(al_vec_ref(blks, 0n), 5n))], blks, nblks, s00, s00, new Map());
    const s0 = xaAirRaRpoOrderSuccs(0n, blks, coldV, heads, nblks);
    const res0 = xaAirRaRpoDfsLoop([cons(0n, s0)], blks, coldV, heads, nblks, s00, null);
    const reachRpo = tail(res0);
    const allRpo = xaAirRaRpoUnreachedLoop(1n, nblks, blks, coldV, heads, head(res0), reachRpo);
    return allRpo;
  }
}

/** Fills `pv[b]` with the position of block `b` in the order `ord` (from position `k`); ids outside `pv` are skipped. */
// local
/** @unique pv: !i64-vec, -> !i64-vec */
function xaAirRaLdPosFill(ord: unknown, k: bigint, pv: bigint[]): bigint[] {
  if ((ord === null)) {
    return pv;
  } else {
    const b = head(ord);
    return xaAirRaLdPosFill(tail(ord), al_wrap((k + 1n)), (((b >= 0n) && (b < al_len(pv))) ? i64VecSet(pv, b, k) : pv));
  }
}

/** Conses the retreating edges `(h . b)` of block `b` (position `bp`) to its successors `succs` onto `acc`. */
export function xaAirRaLdEdgesSuccs(succs: unknown, b: unknown, bp: unknown, posv: unknown, n: unknown, acc: unknown): unknown {
  if ((succs === null)) {
    return acc;
  } else {
    const s = head(succs);
    return xaAirRaLdEdgesSuccs(tail(succs), b, bp, posv, n, (
      ((s >= 0n) && (s < n) && (al_vec_ref(posv, s) >= 0n) && (al_vec_ref(posv, s) <= bp))
        ? cons(cons(s, b), acc)
        : acc
    ));
  }
}

/** Retreating edges `(header . latch)` of the blocks of `ord`, consed onto `acc`. */
export function xaAirRaLdEdges(ord: unknown, blks: unknown, posv: unknown, n: unknown, acc: unknown): unknown {
  if ((ord === null)) {
    return acc;
  } else {
    const b = head(ord);
    return xaAirRaLdEdges(tail(ord), blks, posv, n, xaAirRaLdEdgesSuccs(al_vec_ref(al_vec_ref(blks, b), 5n), b, al_vec_ref(posv, b), posv, n, acc));
  }
}

/** Conses the predecessor entries `pv[base + k]` for `k` in [k, e) (xa-air-ra-liv-preds-pv) onto `stk`. */
export function xaAirRaLdPreds(pv: unknown, base: unknown, k: unknown, e: unknown, stk: unknown): unknown {
  if ((k >= e)) {
    return stk;
  } else {
    return xaAirRaLdPreds(pv, base, al_wrap((k + 1n)), e, cons(al_vec_ref(pv, al_wrap((base + k))), stk));
  }
}

/**
 * Natural-loop walk of header `h` (position `hp`) over the vector `dm` (`dm[b]`: depth, `dm[n + b]`: the last
 * header walk that reached b, plus one): pops `stk`, and a block first reached in this walk, not above h in the
 * order, gains one depth level and, unless it is h, pushes its predecessors (table `pv`).
 */
// local
/** @unique dm: !i64-vec, -> !i64-vec */
function xaAirRaLdWalk(stk: unknown, h: bigint, hp: bigint, posv: unknown, pv: unknown, n: bigint, dm: bigint[]): bigint[] {
  if ((stk === null)) {
    return dm;
  } else {
    const b = head(stk);
    if (((al_vec_ref(dm, al_wrap((n + b))) === al_wrap((h + 1n))) || (al_vec_ref(posv, b) < hp))) {
      return xaAirRaLdWalk(tail(stk), h, hp, posv, pv, n, dm);
    } else {
      const d = al_vec_ref(dm, b);
      return xaAirRaLdWalk((
        (b === h)
          ? tail(stk)
          : xaAirRaLdPreds(pv, al_wrap((2n * n)), xaAirRaLpStart(pv, b), al_vec_ref(pv, b), tail(stk))
      ), h, hp, posv, pv, n, i64VecSet(i64VecSet(dm, al_wrap((n + b)), al_wrap((h + 1n))), b, al_wrap((d + 1n))));
    }
  }
}

/** The leading latches of header `h` in the header-sorted edges `hl`, consed onto `acc`: `(latches . rest)`. */
export function xaAirRaLdLatches(hl: unknown, h: unknown, acc: unknown): unknown {
  if ((pairp(hl) && (head(head(hl)) === h))) {
    return xaAirRaLdLatches(tail(hl), h, cons(tail(head(hl)), acc));
  } else {
    return cons(acc, hl);
  }
}

/** One natural-loop walk per header of the header-sorted retreating edges `hl`, started from its latches. */
// local
/** @unique dm: !i64-vec, -> !i64-vec */
function xaAirRaLdGroups(hl: unknown, posv: unknown, pv: unknown, n: bigint, dm: bigint[]): bigint[] {
  if ((hl === null)) {
    return dm;
  } else {
    const h = head(head(hl));
    const g = xaAirRaLdLatches(hl, h, [h]);
    return xaAirRaLdGroups(tail(g), posv, pv, n, xaAirRaLdWalk(head(g), h, al_vec_ref(posv, h), posv, pv, n, dm));
  }
}

/**
 * Natural-loop nesting depth of every block of `blks` laid out in `ord`: an i64-vec whose slot b is block b's depth
 * (the slots past the block count are walk scratch), or nil when the order has no retreating edge (no loop).
 */
export function xaAirRaLoopDepths(ord: unknown, blks: unknown): unknown {
  const n = al_len(blks);
  const posv = xaAirRaLdPosFill(ord, 0n, new Array(al_idx(n)).fill(-1n));
  const hl = xaAirRaLdEdges(ord, blks, posv, n, null);
  if ((hl === null)) {
    return null;
  } else {
    return xaAirRaLdGroups(xaAirRaSortCar(hl), posv, xaAirRaLivPredsPv(blks, n), n, new Array(al_idx(al_wrap((2n * n)))).fill(0n));
  }
}

/** Block indices named by the `blk-ref` and `sw-arm` operands of `args` (`bm`: block name -> index), consed onto `acc`. */
export function xaAirRaXcRefs(args: unknown, bm: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else {
    const a = head(args);
    const tag = xaAirVOpTag(a);
    const r = (al_eq(tag, sym("blk-ref")) ? a : (al_eq(tag, sym("sw-arm")) ? xaAirVOpArg2(a) : null));
    const id = ((pairp(r) && al_eq(xaAirVOpTag(r), sym("blk-ref"))) ? (bm.get(xaAirVOpArg1(r)) ?? null) : null);
    return xaAirRaXcRefs(tail(args), bm, ((id === null) ? acc : cons(id, acc)));
  }
}

/** True for the call ops x86-64 MIR turns into cold safepoints in a cold block (xa-be-x64-mir-cold-call). */
export function xaAirRaXcCallOpP(op: unknown): unknown {
  return (
    al_equal(op, "call") ||
    (al_equal(op, "call.u") || (al_equal(op, "call.rt") || al_equal(op, "call.clo")))
  );
}

/**
 * Scans instructions [i, n) of a block: `(vec refs ncalls region-p)`, the block references of their operands consed
 * onto `refs`, the number of calls added to `ncalls`, and whether a catch or arena region opens.
 */
export function xaAirRaXcScan(insts: unknown, i: unknown, n: unknown, bm: unknown, refs: unknown, ncalls: unknown, region: unknown): unknown {
  if ((i >= n)) {
    return [refs, ncalls, region];
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const callP = xaAirRaXcCallOpP(op);
    return xaAirRaXcScan(insts, al_wrap((i + 1n)), n, bm, xaAirRaXcRefs(xaAirInstArgs(ins), bm, refs), (al_truthy(callP) ? al_wrap((ncalls + 1n)) : ncalls), (al_truthy(region) ? region : (al_equal(op, "h.catch.enter") || al_equal(op, "h.arena.enter"))));
  }
}

/**
 * `(vec succs calls region-p)` of AIR blocks [i, n): successor index lists (a superset of the CFG edges: every block
 * reference of the terminator and the instructions), per-block call counts (0 for a block ending in `trap` or
 * `unreachable`, whose calls never resume), and whether a region or handler exists.
 */
export function xaAirRaXcBlocks(blocks: unknown, i: unknown, n: unknown, bm: unknown, succs: unknown, calls: unknown, region: unknown): unknown {
  if ((i >= n)) {
    return [xaAirListToVec(reverse(succs)), reverse(calls), region];
  } else {
    const blk = al_vec_ref(blocks, i);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const sc = xaAirRaXcScan(insts, 0n, xaAirVNinsts(insts), bm, xaAirRaXcRefs(((tm === null) ? null : xaAirTermArgs(tm)), bm, null), 0n, null);
    const top = ((tm === null) ? "trap" : al_str(xaAirTermOp(tm)));
    const trapP = (al_equal(top, "trap") || al_equal(top, "unreachable"));
    const ba = xaAirBlkAttrs(blk);
    return xaAirRaXcBlocks(blocks, al_wrap((i + 1n)), n, bm, cons(al_vec_ref(sc, 0n), succs), cons((al_truthy(trapP) ? 0n : al_vec_ref(sc, 1n)), calls), (
      al_truthy(region)
        ? region
        : al_or(al_vec_ref(sc, 2n), () => (pairp(ba) ? xaAirVHasAttrP(ba, "handler") : null))
    ));
  }
}

/** Adds block `b` to the predecessor list of each successor in `ss` (`preds`: index -> list, one entry per edge). */
export function xaAirRaXcAddPreds(ss: unknown, b: unknown, preds: unknown): unknown {
  if ((ss === null)) {
    return preds;
  } else {
    return xaAirRaXcAddPreds(tail(ss), b, mapPut(preds, head(ss), cons(b, (preds.get(head(ss)) ?? null))));
  }
}

/** `(preds . degs)` of the successor vector `sv` from index i: predecessor lists and out-degrees by block index. */
export function xaAirRaXcPreds(sv: unknown, i: unknown, n: unknown, preds: unknown, degs: unknown): unknown {
  if ((i >= n)) {
    return cons(preds, degs);
  } else {
    return xaAirRaXcPreds(sv, al_wrap((i + 1n)), n, xaAirRaXcAddPreds(al_vec_ref(sv, i), i, preds), mapPut(degs, i, xaListLen(al_vec_ref(sv, i))));
  }
}

/** Lowers the out-degree of every predecessor in `ps` and queues the ones left with none: `(degs . q)`. */
export function xaAirRaXcDec(ps: unknown, degs: unknown, q: unknown): unknown {
  if ((ps === null)) {
    return cons(degs, q);
  } else {
    const k = al_wrap(((degs.get(head(ps)) ?? null) - 1n));
    return xaAirRaXcDec(tail(ps), mapPut(degs, head(ps), k), ((k === 0n) ? cons(head(ps), q) : q));
  }
}

/**
 * Peels from the successor-free blocks queued in `q` every block whose successors all peel: the result `b -> t` holds
 * exactly the blocks that reach no cycle (and so belong to no loop).
 */
export function xaAirRaXcPeel(q: unknown, preds: unknown, degs: unknown, done: unknown): unknown {
  if ((q === null)) {
    return done;
  } else if (done.has(head(q))) {
    return xaAirRaXcPeel(tail(q), preds, degs, done);
  } else {
    const r = xaAirRaXcDec((preds.get(head(q)) ?? null), degs, tail(q));
    return xaAirRaXcPeel(tail(r), preds, head(r), mapPut(done, head(q), true));
  }
}

/** Block indices in [i, n) whose out-degree in `degs` is 0 (`want-p`) or with no `done` entry (otherwise). */
export function xaAirRaXcPick(degs: unknown, done: unknown, wantP: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else if (al_truthy((al_truthy(wantP) ? al_bool(((degs.get(i) ?? null) === 0n)) : al_bool((!done.has(i)))))) {
    return xaAirRaXcPick(degs, done, wantP, al_wrap((i + 1n)), n, cons(i, acc));
  } else {
    return xaAirRaXcPick(degs, done, wantP, al_wrap((i + 1n)), n, acc);
  }
}

/** Blocks reached from the worklist `wl` along the successor vector `sv`, added to `seen` (`b -> t`). */
export function xaAirRaXcReach(wl: unknown, sv: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return seen;
  } else if (seen.has(head(wl))) {
    return xaAirRaXcReach(tail(wl), sv, seen);
  } else {
    return xaAirRaXcReach(xaRevPrepend(al_vec_ref(sv, head(wl)), tail(wl)), sv, mapPut(seen, head(wl), true));
  }
}

/** In-degree map `b -> k` of blocks [i, n) from the predecessor lists `preds`. */
export function xaAirRaXcIndeg(preds: unknown, i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaAirRaXcIndeg(preds, al_wrap((i + 1n)), n, mapPut(m, i, xaListLen((preds.get(i) ?? null))));
  }
}

/**
 * Forward peel from the predecessor-free blocks queued in `q`: every block whose predecessors all peel. The result
 * `b -> t` holds exactly the blocks that no cycle reaches (the region ahead of every loop).
 */
export function xaAirRaXcFpeel(q: unknown, sv: unknown, indeg: unknown, acc: unknown): unknown {
  if ((q === null)) {
    return acc;
  } else if (acc.has(head(q))) {
    return xaAirRaXcFpeel(tail(q), sv, indeg, acc);
  } else {
    const r = xaAirRaXcDec(al_vec_ref(sv, head(q)), indeg, tail(q));
    return xaAirRaXcFpeel(tail(r), sv, head(r), mapPut(acc, head(q), true));
  }
}

/** The worklist `ks` followed by the successors (in `sv`) of each of its blocks. */
export function xaAirRaXcWithSuccs(ks: unknown, sv: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaAirRaXcWithSuccs(tail(ks), sv, cons(head(ks), xaRevPrepend(al_vec_ref(sv, head(ks)), acc)));
  }
}

/** Exit-region (`done`) blocks reached from the worklist `wl` along `sv` without leaving the exit region, added to `seen`. */
export function xaAirRaXcReachIn(wl: unknown, sv: unknown, done: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return seen;
  } else if ((seen.has(head(wl)) || (!done.has(head(wl))))) {
    return xaAirRaXcReachIn(tail(wl), sv, done, seen);
  } else {
    return xaAirRaXcReachIn(xaRevPrepend(al_vec_ref(sv, head(wl)), tail(wl)), sv, done, mapPut(seen, head(wl), true));
  }
}

/**
 * Exit-region blocks some path from the entry reaches without passing a loop: those reached, inside the exit region,
 * from the blocks no cycle reaches (`preds`: predecessor lists, `sv`: successor vector).
 */
export function xaAirRaXcBypass(sv: unknown, preds: unknown, n: unknown, done: unknown): unknown {
  const ahead = xaAirRaXcFpeel(xaAirRaXcPick(xaAirRaXcIndeg(preds, 0n, n, new Map()), null, true, 0n, n, null), sv, xaAirRaXcIndeg(preds, 0n, n, new Map()), new Map());
  return xaAirRaXcReachIn(xaAirRaXcWithSuccs(mapKeys(ahead), sv, null), sv, done, new Map());
}

/**
 * `(marks . ncalls)`: marks (`acc`: index -> t) each non-entry, not yet cold block of [i, n) with calls (`calls`, the
 * per-block counts from index i) that reaches no cycle (`done`) and is reached only through one (`seen` holds it,
 * `byp` does not), and their calls.
 */
export function xaAirRaXcCands(blocks: unknown, i: unknown, n: unknown, calls: unknown, done: unknown, seen: unknown, byp: unknown, acc: unknown, k: unknown): unknown {
  if ((i >= n)) {
    return cons(acc, k);
  } else {
    const ba = xaAirBlkAttrs(al_vec_ref(blocks, i));
    const ok = (
      al_bool((i > 0n)) &&
      (
        al_bool((head(calls) > 0n)) &&
        (
          al_bool(done.has(i)) &&
          (
            al_bool(seen.has(i)) &&
            (al_bool((!byp.has(i))) && al_bool((!(pairp(ba) && al_truthy(xaAirVHasAttrP(ba, "cold"))))))
          )
        )
      )
    );
    return xaAirRaXcCands(blocks, al_wrap((i + 1n)), n, tail(calls), done, seen, byp, (al_truthy(ok) ? mapPut(acc, i, true) : acc), (al_truthy(ok) ? al_wrap((k + head(calls))) : k));
  }
}

/** Adds the names of the (name type) entries `ps` (block parameters or instruction destinations) to the set `d`. */
export function xaAirRaXcNameSet(ps: unknown, d: unknown): unknown {
  if ((ps === null)) {
    return d;
  } else {
    return xaAirRaXcNameSet(tail(ps), mapPut(d, xaAirVParamName(head(ps)), true));
  }
}

/** The set `d` plus every name defined in the `done` blocks of [i, n): the values the exit region computes itself. */
export function xaAirRaXcRegionDefs(blocks: unknown, i: unknown, n: unknown, done: unknown, d: unknown): unknown {
  if ((i >= n)) {
    return d;
  } else if ((!done.has(i))) {
    return xaAirRaXcRegionDefs(blocks, al_wrap((i + 1n)), n, done, d);
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, i));
    return xaAirRaXcRegionDefs(blocks, al_wrap((i + 1n)), n, done, xaAirRaXcInstDefs(insts, 0n, xaAirVNinsts(insts), xaAirRaXcNameSet(xaAirBlkParams(al_vec_ref(blocks, i)), d)));
  }
}

/** The set `d` plus the destination names of instructions [i, n). */
export function xaAirRaXcInstDefs(insts: unknown, i: unknown, n: unknown, d: unknown): unknown {
  if ((i >= n)) {
    return d;
  } else {
    return xaAirRaXcInstDefs(insts, al_wrap((i + 1n)), n, xaAirRaXcNameSet(xaAirInstDsts(xaAirVInstAt(insts, i)), d));
  }
}

/**
 * True when a name of `vs` is a raw (neither `val` nor SIMD) value from outside the exit region; `dv` is `(defs .
 * valtbl)`, the names the region defines and the function's value table.
 */
export function xaAirRaXcAnyOutP(vs: unknown, dv: unknown): unknown {
  if ((vs === null)) {
    return null;
  } else if (((!head(dv).has(head(vs))) &&
    al_truthy((() => {
      const ty = xaAirVValType(head(vs), tail(dv));
      const r = xaAirRaNormRep(((ty === null) ? "val" : ty));
      return al_bool((!(al_equal(r, "val") || al_equal(r, "simd"))));
    })()))) {
    return true;
  } else {
    return xaAirRaXcAnyOutP(tail(vs), dv);
  }
}

/** Index just past the first call among instructions [i, n), or n without one. */
export function xaAirRaXcAfterCall(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return n;
  } else if (al_truthy(xaAirRaXcCallOpP(al_str(xaAirInstOp(xaAirVInstAt(insts, i)))))) {
    return al_wrap((i + 1n));
  } else {
    return xaAirRaXcAfterCall(insts, al_wrap((i + 1n)), n);
  }
}

/**
 * True when block `blk` reads a raw value from outside the exit region (`dv`, xa-air-ra-xc-any-out-p) from
 * instruction `i` on, or in its terminator.
 */
export function xaAirRaXcBlkOutP(blk: unknown, i: unknown, dv: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const tm = xaAirBlkTerm(blk);
  return al_or(
    xaAirRaXcInstsOutP(insts, i, xaAirVNinsts(insts), dv),
    () => ((!(tm === null)) ? xaAirRaXcAnyOutP(xaAirVTermVars(tm), dv) : null)
  );
}

/** True when an instruction of [i, n) reads a raw value from outside the exit region (`dv`). */
export function xaAirRaXcInstsOutP(insts: unknown, i: unknown, n: unknown, dv: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirRaXcAnyOutP(xaAirVInstVars(xaAirVInstAt(insts, i)), dv))) {
    return true;
  } else {
    return xaAirRaXcInstsOutP(insts, al_wrap((i + 1n)), n, dv);
  }
}

/**
 * True when an exit-region (`done`) block of the worklist `wl`, or one it reaches, reads a raw value from outside the
 * exit region (`dv`).
 */
export function xaAirRaXcReachOutP(wl: unknown, blocks: unknown, sv: unknown, done: unknown, dv: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return null;
  } else if ((seen.has(head(wl)) || (!done.has(head(wl))))) {
    return xaAirRaXcReachOutP(tail(wl), blocks, sv, done, dv, seen);
  } else if (al_truthy(xaAirRaXcBlkOutP(al_vec_ref(blocks, head(wl)), 0n, dv))) {
    return true;
  } else {
    return xaAirRaXcReachOutP(xaRevPrepend(al_vec_ref(sv, head(wl)), tail(wl)), blocks, sv, done, dv, mapPut(seen, head(wl), true));
  }
}

/**
 * `(marks . ncalls)` restricted to the candidates `ks` (calls per block in the vector `cv`) after whose first call a
 * raw value from outside the exit region (`dv`) is read, in the block or in exit blocks it reaches.
 */
export function xaAirRaXcGainers(ks: unknown, blocks: unknown, sv: unknown, done: unknown, dv: unknown, cv: unknown, acc: unknown, k: unknown): unknown {
  if ((ks === null)) {
    return cons(acc, k);
  } else {
    const b = head(ks);
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    const g = al_or(
      xaAirRaXcBlkOutP(al_vec_ref(blocks, b), xaAirRaXcAfterCall(insts, 0n, xaAirVNinsts(insts)), dv),
      () => xaAirRaXcReachOutP(al_vec_ref(sv, b), blocks, sv, done, dv, new Map())
    );
    return xaAirRaXcGainers(tail(ks), blocks, sv, done, dv, cv, (al_truthy(g) ? mapPut(acc, b, true) : acc), (al_truthy(g) ? al_wrap((k + al_vec_ref(cv, b))) : k));
  }
}

/** Blocks [i, n) as a vector, with "cold" added to the attributes of the blocks marked in `mk`. */
export function xaAirRaXcMark(blocks: unknown, i: unknown, n: unknown, mk: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, i);
    return xaAirRaXcMark(blocks, al_wrap((i + 1n)), n, mk, cons(
      (
        mk.has(i)
          ? xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            xaAirBlkInsts(blk),
            xaAirBlkTerm(blk),
            cons("cold", xaAirBlkAttrs(blk))
          )
          : blk
      ),
      acc
    ));
  }
}

/**
 * True for the targets whose cold-block calls become cold safepoints: x86-64 when `r12` is pinned (the no-heap-regs twin
 * descriptors unpin it) and AArch64, whose no-heap-regs exclusion is per call (xa-be-a64-mir-cold-call).
 */
export function xaAirRaTgtColdCallsP(target: unknown): unknown {
  const nm = xaAirRaTgtName(target);
  return al_or(
    (al_equal(nm, "x86-64") ? xaAirRaTgtIsPinnedP(target, "r12") : null),
    () => al_equal(nm, "aarch64")
  );
}

/**
 * `air-fn` with its loop-exit call blocks that gain marked `cold` (section 3c) on targets with cold-safepoint calls
 * (xa-air-ra-tgt-cold-calls-p), or `air-fn` itself when there are none, they hold more than 2 calls, or it has a
 * handler, catch or arena region.
 */
export function xaAirRaXcMarkExitCalls(airFn: unknown, target: unknown): unknown {
  const blocks = xaAirFnBlocks(airFn);
  const n = (vecp(blocks) ? al_len(blocks) : 0n);
  if (((n < 2n) || (!al_truthy(xaAirRaTgtColdCallsP(target))))) {
    return airFn;
  } else {
    const bi0 = xaAirFnBlkidx(airFn);
    const bmap = ((mapp(bi0) && (al_len(bi0) === n)) ? bi0 : xaAirRaBridgeBlkMapLoop(blocks, 0n, n, new Map()));
    if ((!(al_truthy(xaAirOptLicmHasRetreatP(blocks, 0n, n, bmap))))) {
      return airFn;
    } else {
      const bi = xaAirRaXcBlocks(blocks, 0n, n, bmap, null, null, null);
      const pd = (
        al_truthy(al_vec_ref(bi, 2n))
          ? null
          : xaAirRaXcPreds(al_vec_ref(bi, 0n), 0n, n, new Map(), new Map())
      );
      const done = (
        (pd === null)
          ? null
          : xaAirRaXcPeel(xaAirRaXcPick(tail(pd), null, true, 0n, n, null), head(pd), tail(pd), new Map())
      );
      const cands = (
        ((done === null) || (al_len(done) === n))
          ? cons(new Map(), 0n)
          : xaAirRaXcCands(blocks, 0n, n, al_vec_ref(bi, 1n), done, xaAirRaXcReach(xaAirRaXcPick(null, done, null, 0n, n, null), al_vec_ref(bi, 0n), new Map()), xaAirRaXcBypass(al_vec_ref(bi, 0n), head(pd), n, done), new Map(), 0n)
      );
      const mk = (
        (al_len(head(cands)) === 0n)
          ? cands
          : xaAirRaXcGainers(mapKeys(head(cands)), blocks, al_vec_ref(bi, 0n), done, cons(xaAirRaXcRegionDefs(blocks, 0n, n, done, new Map()), xaAirFnValtbl(airFn)), xaAirListToVec(al_vec_ref(bi, 1n)), new Map(), 0n)
      );
      if (((al_len(head(mk)) === 0n) || (tail(mk) > 2n))) {
        return airFn;
      } else {
        return xaAirMkFn(
          xaAirFnName(airFn),
          xaAirFnParams(airFn),
          xaAirFnRets(airFn),
          xaAirFnEffects(airFn),
          xaAirFnCaps(airFn),
          xaAirRaXcMark(blocks, 0n, n, head(mk), null),
          xaAirFnValtbl(airFn),
          xaAirFnValord(airFn),
          xaAirFnBlkidx(airFn),
          xaAirFnAttrs(airFn)
        );
      }
    }
  }
}

/**
 * Copy-coalescing register hint (index) for `iv`: among the registers of its edge-copy partners (the sources copied
 * into this block parameter, then the parameters it is copied into) that `iv` fits in, the one held by the most
 * partners (each partner sharing it turns one edge copy into a self-move; a source live only up to its block's end-1
 * never meets the parameter's ranges); -1 when none qualifies.
 */
export function xaAirRaLxPartner(iv: unknown, cmask: unknown, active: unknown, rs: unknown, s: unknown, cm: unknown, locMap: unknown, idxM: unknown): unknown {
  const ein = xaAirRaIvEin(iv);
  const eout = xaAirRaIvEout(iv);
  if (((ein === null) && (eout === null))) {
    return -1n;
  } else {
    const locs = (
      (eout === null)
        ? xaAirRaLxPartnerIdxs(ein, locMap, idxM, null)
        : xaAirRaLxPartnerIdxs(eout, locMap, idxM, ((ein === null) ? null : xaAirRaLxPartnerIdxs(ein, locMap, idxM, null)))
    );
    if ((locs === null)) {
      return -1n;
    } else {
      const eligible = xaAirRaBmAndnot(cmask, cm);
      if ((eligible === 0n)) {
        return -1n;
      } else if ((tail(locs) === null)) {
        const i = head(locs);
        if (((!((eligible & al_wrap((1n << (i & 63n)))) === 0n)) &&
          al_truthy(xaAirRaLxFitsP(al_vec_ref(active, i), rs, s)))) {
          return i;
        } else {
          return -1n;
        }
      } else {
        const counts = (
          (nth(8n, locs) === null)
            ? locs
            : (() => {
              const a: bigint[] = new Array(al_idx(al_len(active))).fill(0n); // !unique
              return xaAirRaLxPartnerHist(locs, a);
            })()
        );
        return xaAirRaLxPartnerBest(reverse(locs), counts, eligible, active, rs, s, -1n, 0n);
      }
    }
  }
}

/** Prepends the register indices of the partners `ps` held in registers to `acc`. */
export function xaAirRaLxPartnerIdxs(ps: unknown, locMap: unknown, idxM: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const l = (locMap.get(head(ps)) ?? null);
    const i = (stringp(l) ? (idxM.get(l) ?? null) : null);
    return xaAirRaLxPartnerIdxs(tail(ps), locMap, idxM, ((i === null) ? acc : cons(i, acc)));
  }
}

/** Number of occurrences of register index `x` in a short partner list. */
export function xaAirRaLxCountEq(x: unknown, xs: unknown, k: unknown): unknown {
  if ((xs === null)) {
    return k;
  } else if ((x === head(xs))) {
    return xaAirRaLxCountEq(x, tail(xs), al_wrap((k + 1n)));
  } else {
    return xaAirRaLxCountEq(x, tail(xs), k);
  }
}

/** Count a large fan-in once in a dense register-indexed histogram. The vector is unique while building it. */
// local
/** @unique counts: !i64-vec, -> !i64-vec */
function xaAirRaLxPartnerHist(ps: unknown, counts: bigint[]): bigint[] {
  if ((ps === null)) {
    return counts;
  } else {
    const i = head(ps);
    const n = al_vec_ref(counts, i);
    return xaAirRaLxPartnerHist(tail(ps), i64VecSet(counts, i, al_wrap((n + 1n))));
  }
}

/**
 * Visit only the first occurrence of each eligible register. A strict count comparison preserves
 * the original edge order as the tie breaker, including when some candidate registers do not fit.
 */
export function xaAirRaLxPartnerBest(ps: unknown, all: unknown, eligible: unknown, active: unknown, rs: unknown, s: unknown, best: unknown, bestK: unknown): unknown {
  if (((ps === null) || (eligible === 0n))) {
    return best;
  } else {
    const i = head(ps);
    const bit = al_wrap((1n << (i & 63n)));
    if (((eligible & bit) === 0n)) {
      return xaAirRaLxPartnerBest(tail(ps), all, eligible, active, rs, s, best, bestK);
    } else {
      const k = (pairp(all) ? xaAirRaLxCountEq(i, all, 0n) : al_vec_ref(all, i));
      const restMask = al_wrap((eligible - bit));
      if (((k > bestK) && al_truthy(xaAirRaLxFitsP(al_vec_ref(active, i), rs, s)))) {
        return xaAirRaLxPartnerBest(tail(ps), all, restMask, active, rs, s, i, k);
      } else {
        return xaAirRaLxPartnerBest(tail(ps), all, restMask, active, rs, s, best, bestK);
      }
    }
  }
}

/** Key of the edge copy `dst <- src` in the edge-copy weight map (both vreg IDs below 2^24). */
export function xaAirRaEcwKey(d: unknown, s: unknown): unknown {
  return (al_wrap((d << 24n)) | s);
}

/** Adds weight `w` to every `(dst . src)` pair of `pairs` in the edge-copy weight map `m`. */
export function xaAirRaEcwPairs(pairs: unknown, w: unknown, m: unknown): unknown {
  if ((pairs === null)) {
    return m;
  } else {
    const k = xaAirRaEcwKey(head(head(pairs)), tail(head(pairs)));
    const c = (m.get(k) ?? null);
    return xaAirRaEcwPairs(tail(pairs), w, mapPut(m, k, ((c === null) ? w : al_wrap((c + w)))));
  }
}

/** Adds the edge copies `ecs` (`(succ pairs)` entries of one block) at weight `w`. */
export function xaAirRaEcwEcs(ecs: unknown, w: unknown, m: unknown): unknown {
  if ((ecs === null)) {
    return m;
  } else {
    return xaAirRaEcwEcs(tail(ecs), w, xaAirRaEcwPairs(nth(1n, head(ecs)), w, m));
  }
}

/** Edge-copy weight map over the blocks of `ord` (loop depths `dv`): each copy weighs its source block's spill weight. */
export function xaAirRaEcwBlks(ord: unknown, blks: unknown, dv: unknown, m: unknown): unknown {
  if ((ord === null)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, head(ord));
    return xaAirRaEcwBlks(tail(ord), blks, dv, (
      (al_vec_ref(blk, 6n) === null)
        ? m
        : xaAirRaEcwEcs(al_vec_ref(blk, 6n), xaAirRaWBlkBw(blk, head(ord), dv), m)
    ));
  }
}

/**
 * Extends linear-scan context `cx` with slot 14 (edge-copy weights), slot 15 (partner-before-tie flag on non-x86-64),
 * slots 16 and 17 (tie-children and edge-copy maps), and slot 18 (hot-end position excluding cold tail blocks for
 * active-range spill density).
 */
export function xaAirRaLxLoopCx(cx: unknown, target: unknown, ord: unknown, blks: unknown, blkSpans: unknown, nv: unknown, ivs: unknown): unknown {
  if (((nv >= 16777216n) || (!(al_truthy(xaAirRaHasAnyEcsP(ord, blks)))))) {
    return cx;
  } else {
    const ch = xaAirRaChainMaps(ivs, new Map(), new Map());
    return [
      al_vec_ref(cx, 0n),
      al_vec_ref(cx, 1n),
      al_vec_ref(cx, 2n),
      al_vec_ref(cx, 3n),
      al_vec_ref(cx, 4n),
      al_vec_ref(cx, 5n),
      al_vec_ref(cx, 6n),
      al_vec_ref(cx, 7n),
      al_vec_ref(cx, 8n),
      al_vec_ref(cx, 9n),
      al_vec_ref(cx, 10n),
      al_vec_ref(cx, 11n),
      al_vec_ref(cx, 12n),
      al_vec_ref(cx, 13n),
      xaAirRaEcwBlks(ord, blks, xaAirRaLoopDepths(ord, blks), new Map()),
      al_bool((!(al_equal(xaAirRaTgtName(target), "x86-64")))),
      head(ch),
      tail(ch),
      xaAirRaHotEnd(ord, blks, blkSpans, -1n)
    ];
  }
}

/**
 * `(children . eouts)` of the intervals `ivs`: vreg -> the vregs whose primary or commutative tie hint names it, and
 * vreg -> the block parameters it is edge-copied into (only for vregs with some).
 */
export function xaAirRaChainMaps(ivs: unknown, ch: unknown, eo: unknown): unknown {
  if ((ivs === null)) {
    return cons(ch, eo);
  } else {
    const iv = head(ivs);
    const vid = al_vec_ref(iv, 0n);
    const t0 = al_vec_ref(iv, 7n);
    const t2 = xaAirRaIvTied2(iv);
    const ch1 = (numberp(t0) ? mapPut(ch, t0, cons(vid, (ch.get(t0) ?? null))) : ch);
    const ch2 = (
      (numberp(t2) && (!(al_equal(t2, t0))))
        ? mapPut(ch1, t2, cons(vid, (ch1.get(t2) ?? null)))
        : ch1
    );
    const out = xaAirRaIvEout(iv);
    return xaAirRaChainMaps(tail(ivs), ch2, ((out === null) ? eo : mapPut(eo, vid, out)));
  }
}

/**
 * Lookahead coalescing hint for `iv`: the register of the heaviest already-allocated block parameter reachable from `iv`
 * via tie hints and multi-hop edge-copy chains (breadth first, up to 12 visits) that `iv` fits in and is eligible; -1 if none.
 */
export function xaAirRaLxChainPartner(iv: unknown, cmask: unknown, active: unknown, rs: unknown, s: unknown, cm: unknown, locMap: unknown, idxM: unknown, cx: unknown): unknown {
  if ((al_len(cx) < 18n)) {
    return -1n;
  } else {
    const eligible = xaAirRaBmAndnot(cmask, cm);
    if ((eligible === 0n)) {
      return -1n;
    } else {
      return xaAirRaLxChainPartnerCore(iv, al_vec_ref(iv, 0n), eligible, active, rs, s, locMap, idxM, cx);
    }
  }
}

/** Breadth-first walk of xa-air-ra-lx-chain-partner over queue `q` (then `nq`), skipping visited vregs in `seen`. */
export function xaAirRaChainWalk(q: unknown, nq: unknown, seen: unknown, k: unknown, ch: unknown, eo: unknown, ecw: unknown, eligible: unknown, active: unknown, rs: unknown, s: unknown, locMap: unknown, idxM: unknown): unknown {
  if ((k <= 0n)) {
    return -1n;
  } else if ((q === null)) {
    if ((nq === null)) {
      return -1n;
    } else {
      return xaAirRaChainWalk(reverse(nq), null, seen, k, ch, eo, ecw, eligible, active, rs, s, locMap, idxM);
    }
  } else if (al_truthy(xaAirRaMemqInt(head(q), seen))) {
    return xaAirRaChainWalk(tail(q), nq, seen, k, ch, eo, ecw, eligible, active, rs, s, locMap, idxM);
  } else {
    const v = head(q);
    const outs = (eo.get(v) ?? null);
    const r = xaAirRaChainFit(outs, v, ecw, eligible, active, rs, s, locMap, idxM, -1n, 0n);
    if ((r >= 0n)) {
      return r;
    } else {
      return xaAirRaChainWalk(tail(q), xaRevPrepend((ch.get(v) ?? null), xaRevPrepend(outs, nq)), cons(v, seen), al_wrap((k - 1n)), ch, eo, ecw, eligible, active, rs, s, locMap, idxM);
    }
  }
}

/** Heaviest eligible register held by an allocated parameter in `ps` (copied from `src`) that ranges `rs` fit in, or -1. */
export function xaAirRaChainFit(ps: unknown, src: unknown, ecw: unknown, eligible: unknown, active: unknown, rs: unknown, s: unknown, locMap: unknown, idxM: unknown, best: unknown, bestW: unknown): unknown {
  if ((ps === null)) {
    return best;
  } else {
    const q = head(ps);
    const l = (locMap.get(q) ?? null);
    const i = (stringp(l) ? (idxM.get(l) ?? null) : null);
    const w0 = ((ecw === null) ? 1n : (ecw.get(xaAirRaEcwKey(q, src)) ?? null));
    const w = ((w0 === null) ? 1n : w0);
    if (((!(i === null)) &&
      (w > bestW) &&
      (!((eligible & al_wrap((1n << (i & 63n)))) === 0n)) &&
      al_truthy(xaAirRaLxFitsP(al_vec_ref(active, i), rs, s)))) {
      return xaAirRaChainFit(tail(ps), src, ecw, eligible, active, rs, s, locMap, idxM, i, w);
    } else {
      return xaAirRaChainFit(tail(ps), src, ecw, eligible, active, rs, s, locMap, idxM, best, bestW);
    }
  }
}

/** True when the context ranks edge-copy partners above soft copy hints (xa-air-ra-lx-loop-cx slot 15). */
export function xaAirRaLxPartnerFirstP(cx: unknown): unknown {
  return ((al_len(cx) > 15n) ? al_vec_ref(cx, 15n) : null);
}

/**
 * Edge-copy partner register (xa-air-ra-lx-partner-w) taken ahead of the tie hints, or -1: on AArch64 any partner
 * (xa-air-ra-lx-partner-first-p), elsewhere only a callee-saved one for an interval live across a call or cold
 * safepoint, which a caller-saved tie register would make the save plan store and reload around every such call.
 */
export function xaAirRaLxPartnerPre(iv: unknown, cmask: unknown, active: unknown, rs: unknown, s: unknown, cm: unknown, locMap: unknown, idxM: unknown, cx: unknown): unknown {
  if (al_truthy(xaAirRaLxPartnerFirstP(cx))) {
    return xaAirRaLxPartnerW(iv, cmask, active, rs, s, cm, locMap, idxM, cx);
  } else if (((al_len(cx) < 15n) || (!al_truthy(xaAirRaIvCrossesAnyP(iv))))) {
    return -1n;
  } else {
    const p = xaAirRaLxPartnerW(iv, cmask, active, rs, s, cm, locMap, idxM, cx);
    if (((p >= 0n) && ((al_vec_ref(cx, 10n) & al_wrap((1n << (p & 63n)))) === 0n))) {
      return p;
    } else {
      return -1n;
    }
  }
}

/**
 * Adds weight `w` to register index `i` in the first-seen ordered `(idx . weight)` list `acc` (`out`: the entries
 * already passed, reversed), appending a new entry for an unseen index.
 */
export function xaAirRaPwBump(acc: unknown, i: unknown, w: unknown, out: unknown): unknown {
  if ((acc === null)) {
    return xaRevPrepend(out, [cons(i, w)]);
  } else if ((head(head(acc)) === i)) {
    return xaRevPrepend(out, cons(cons(i, al_wrap((tail(head(acc)) + w))), tail(acc)));
  } else {
    return xaAirRaPwBump(tail(acc), i, w, cons(head(acc), out));
  }
}

/**
 * Accumulates the eligible registers of the partners `ps` of `vid` with their edge weights (`in-p`: `ps` are the
 * sources copied into `vid`, else the parameters `vid` is copied into); a copy missing from `ecw` weighs 1.
 */
export function xaAirRaPwAdd(ps: unknown, vid: unknown, inP: unknown, locMap: unknown, idxM: unknown, ecw: unknown, eligible: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const q = head(ps);
    const l = (locMap.get(q) ?? null);
    const i = (stringp(l) ? (idxM.get(l) ?? null) : null);
    return xaAirRaPwAdd(tail(ps), vid, inP, locMap, idxM, ecw, eligible, (
      ((i === null) || ((eligible & al_wrap((1n << (i & 63n)))) === 0n))
        ? acc
        : (() => {
          const w = (ecw.get((al_truthy(inP) ? xaAirRaEcwKey(vid, q) : xaAirRaEcwKey(q, vid))) ?? null);
          return xaAirRaPwBump(acc, i, ((w === null) ? 1n : w), null);
        })()
    ));
  }
}

/**
 * Heaviest register of the first-seen ordered `(idx . weight)` list `ws` that `rs` fits in (the earliest on ties),
 * or -1.
 */
export function xaAirRaPwBest(ws: unknown, active: unknown, rs: unknown, s: unknown, best: unknown, bestW: unknown): unknown {
  if ((ws === null)) {
    return best;
  } else if (((tail(head(ws)) > bestW) &&
    al_truthy(xaAirRaLxFitsP(al_vec_ref(active, head(head(ws))), rs, s)))) {
    return xaAirRaPwBest(tail(ws), active, rs, s, head(head(ws)), tail(head(ws)));
  } else {
    return xaAirRaPwBest(tail(ws), active, rs, s, best, bestW);
  }
}

/**
 * Edge-weighted copy-coalescing hint (register index) for `iv`: among the eligible registers of its allocated edge-copy
 * partners that it fits in, the one whose partners' copies carry the largest total edge weight (ties keep the
 * xa-air-ra-lx-partner order); xa-air-ra-lx-partner itself without a weight map; -1 when none qualifies.
 */
export function xaAirRaLxPartnerW(iv: unknown, cmask: unknown, active: unknown, rs: unknown, s: unknown, cm: unknown, locMap: unknown, idxM: unknown, cx: unknown): unknown {
  const ecw = ((al_len(cx) > 14n) ? al_vec_ref(cx, 14n) : null);
  const ein = xaAirRaIvEin(iv);
  const eout = xaAirRaIvEout(iv);
  if (((ein === null) && (eout === null))) {
    return -1n;
  } else if ((ecw === null)) {
    return xaAirRaLxPartner(iv, cmask, active, rs, s, cm, locMap, idxM);
  } else {
    const eligible = xaAirRaBmAndnot(cmask, cm);
    const vid = al_vec_ref(iv, 0n);
    if ((eligible === 0n)) {
      return -1n;
    } else {
      const ws = xaAirRaPwAdd(eout, vid, null, locMap, idxM, ecw, eligible, xaAirRaPwAdd(ein, vid, true, locMap, idxM, ecw, eligible, null));
      return xaAirRaPwBest(ws, active, rs, s, -1n, 0n);
    }
  }
}

/**
 * Free candidate (xa-air-ra-lx-pick-free) that avoids a fresh callee-saved register: when the first free candidate
 * is callee-saved (outside the caller mask, context slot 10) and not yet used (state slot 4), a free callee-saved
 * register already used by another interval (its prologue save is paid anyway) is taken instead. Interval candidates
 * are tried in their pool order, so caller-saved registers still come first and call-free leaf functions gain no
 * saves; -1 when no candidate is free.
 * Free candidate register index for `iv`, taking `used` mask directly (zero `st` boxing).
 */
export function xaAirRaLxPickFreeCsU(cands: unknown, active: unknown, rs: unknown, s: unknown, cm: unknown, cx: unknown, used: bigint, vid: unknown): unknown {
  const r = xaAirRaLxPickFree(cands, active, rs, s, cm, al_vec_ref(cx, 11n), vid);
  const bit = ((r < 0n) ? 0n : al_wrap((1n << (r & 63n))));
  if (((bit === 0n) || (!((al_vec_ref(cx, 10n) & bit) === 0n)) || (!((used & bit) === 0n)))) {
    return r;
  } else {
    const r2 = xaAirRaLxFreePass(
      cands,
      active,
      rs,
      s,
      (cm | al_wrap((-1n - xaAirRaBmAndnot(used, al_vec_ref(cx, 10n))))),
      null,
      vid
    );
    if ((r2 >= 0n)) {
      return r2;
    } else {
      return r;
    }
  }
}

export function xaAirRaLxPickFreeCs(cands: unknown, active: unknown, rs: unknown, s: unknown, cm: unknown, cx: unknown, st: unknown, vid: unknown): unknown {
  return xaAirRaLxPickFreeCsU(cands, active, rs, s, cm, cx, al_vec_ref(st, 4n), vid);
}

/**
 * True when the AIR-L instruction `op dsts args` is an `f64` constant (`(l.bitcast (type f64) (i bits))`) that one
 * register instruction rebuilds on `tname`, cheaper than a stack reload: `+0.0` (all bits clear, never `-0.0`) on both
 * targets (x86-64 `pxor`, AArch64 `movi`) and on AArch64 every `fmov` 8-bit immediate (0.5, 1.0, -1.25, ...).
 */
export function xaAirRaRematF64P(op: unknown, dsts: unknown, args: unknown, tname: unknown): unknown {
  return (
    al_equal(op, "l.bitcast")
      ? (
        pairp(dsts)
          ? (
            (tail(dsts) === null)
              ? (
                al_equal(al_str(nth(1n, head(dsts))), "f64")
                  ? (
                    pairp(args)
                      ? (
                        pairp(tail(args))
                          ? (
                            (tail(tail(args)) === null)
                              ? (
                                pairp(head(args))
                                  ? (
                                    al_eq(head(head(args)), sym("imm-type"))
                                      ? (
                                        pairp(tail(head(args)))
                                          ? (
                                            al_equal(al_str(nth(1n, head(args))), "f64")
                                              ? (() => {
                                                const b = nth(1n, args);
                                                return (
                                                  pairp(b)
                                                    ? (
                                                      al_eq(head(b), sym("imm-i"))
                                                        ? (
                                                          pairp(tail(b))
                                                            ? (() => {
                                                              const bits = nth(1n, b);
                                                              return (
                                                                al_equal(bits, 0n) ||
                                                                (
                                                                  al_equal(tname, "aarch64") &&
                                                                  (
                                                                    numberp(bits) &&
                                                                    (
                                                                      al_bool((!f64p(bits))) &&
                                                                      (
                                                                        al_bool((bits >= 0n)) &&
                                                                        (al_bool((bits < (4294967296n * 4294967296n))) && al_bool((xaBeA64FmovImm8(bits) >= 0n)))
                                                                      )
                                                                    )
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
 * The pre-allocation split set `split` (name -> t) without its `f64` constants (`defs`: name -> defining instruction)
 * unless `target` is x86-64: there an `f64` live across a call or safepoint always takes a stack slot, while AArch64
 * keeps it in a callee-saved FP register whose one save beats a rebuild at every use (a spill still triggers the
 * spill-driven retry, xa-air-ra-remat-fn).
 */
export function xaAirRaRematPresplitKeep(split: unknown, defs: unknown, target: unknown): unknown {
  if (al_equal(xaAirRaTgtName(target), "x86-64")) {
    return split;
  } else {
    return xaAirRaRematKeepVal(mapKeys(split), defs, split);
  }
}

/** `split` without the names of `ks` whose definition in `defs` is not an `h.const`. */
export function xaAirRaRematKeepVal(ks: unknown, defs: unknown, split: unknown): unknown {
  if ((ks === null)) {
    return split;
  } else if (al_equal(al_str(xaAirInstOp((defs.get(head(ks)) ?? null))), "h.const")) {
    return xaAirRaRematKeepVal(tail(ks), defs, split);
  } else {
    return xaAirRaRematKeepVal(tail(ks), defs, mapDel(split, head(ks)));
  }
}

/**
 * AArch64 coalescing preference kind of a single-def AIR-L op (first character after `l.` is `c`), in the encoding of
 * xa-air-ra-op-hint-kind: 3 (prefer the first operand's register, then the second's) for the three-address integer and
 * float ALU ops and 1 for the unary ones, so a value updated in a loop keeps its register when its old value dies at the
 * update and the backedge copy becomes a self-move; else 0. Only a preference: the operands need no tie.
 */
export function xaAirRaA64HintKind(op: unknown, c: unknown): unknown {
  if ((c === 97n)) {
    if ((al_equal(op, "l.add") || al_equal(op, "l.and"))) {
      return 3n;
    } else {
      return 0n;
    }
  } else if ((c === 115n)) {
    if ((al_equal(op, "l.sub") ||
      al_equal(op, "l.shl") ||
      al_equal(op, "l.shr") ||
      al_equal(op, "l.sar"))) {
      return 3n;
    } else {
      return 0n;
    }
  } else if ((c === 111n)) {
    if (al_equal(op, "l.or")) {
      return 3n;
    } else {
      return 0n;
    }
  } else if ((c === 120n)) {
    if (al_equal(op, "l.xor")) {
      return 3n;
    } else {
      return 0n;
    }
  } else if ((c === 109n)) {
    if (al_equal(op, "l.mul")) {
      return 3n;
    } else {
      return 0n;
    }
  } else if ((c === 110n)) {
    if ((al_equal(op, "l.not") || al_equal(op, "l.neg"))) {
      return 1n;
    } else {
      return 0n;
    }
  } else if ((c === 102n)) {
    if ((al_equal(op, "l.fadd") ||
      al_equal(op, "l.fsub") ||
      al_equal(op, "l.fmul") ||
      al_equal(op, "l.fdiv") ||
      al_equal(op, "l.fmin") ||
      al_equal(op, "l.fmax"))) {
      return 3n;
    } else {
      return 0n;
    }
  } else {
    return 0n;
  }
}

/** AIR-L remat fixture: `+0.0` and `fmov`-immediate `f64` constants (k of them past the first two) live across two calls. */
export function xaAirRaBsRematF64Src(k: unknown): unknown {
  return ("(func rm_f64 ((x val) (w f64)) -> (f64) (attrs (effects read write alloc move hp trap div)) " + "(block entry ((x val) (w f64)) (= (z0 f64) (l.bitcast (type f64) (i 0))) " + "(= (z1 f64) (l.bitcast (type f64) (i 4607182418800017408))) " + xaAirRaBsRf64Defs(0n, k, "") + "(= (r1 val) (call g x)) (= (a0 f64) (l.fadd w z0)) (= (r2 val) (call g r1)) (= (b0 f64) (l.fmul a0 z1)) " + xaAirRaBsRf64Uses(0n, k, "") + "(= (c f64) (l.fadd b" + al_str(k) + " z0)) (ret c)))");
}

/** Definitions `q<i> = 0.5 * (i + 2)` (exact `fmov` immediates for i < 14) for i in [i, k). */
export function xaAirRaBsRf64Defs(i: unknown, k: unknown, acc: unknown): unknown {
  if ((i >= k)) {
    return acc;
  } else {
    return xaAirRaBsRf64Defs(al_wrap((i + 1n)), k, (acc + "(= (q" + al_str(i) + " f64) (l.bitcast (type f64) (i " + al_str(xaAirRaBsRf64Bits(i)) + "))) "));
  }
}

/** IEEE-754 bits of `0.5 * (i + 2)` for 0 <= i < 14 (1.0 through 7.5). */
export function xaAirRaBsRf64Bits(i: unknown): unknown {
  return nth(
    i,
    [
      4607182418800017408n,
      4609434218613702656n,
      4611686018427387904n,
      4612811918334230528n,
      4613937818241073152n,
      4615063718147915776n,
      4616189618054758400n,
      4617315517961601024n,
      4617878467915022336n,
      4618441417868443648n,
      4619004367821864960n,
      4619567317775286272n,
      4620130267728707584n,
      4620693217682128896n
    ]
  );
}

/** Uses `b<i+1> = b<i> + q<i>` after the calls for i in [i, k). */
export function xaAirRaBsRf64Uses(i: unknown, k: unknown, acc: unknown): unknown {
  if ((i >= k)) {
    return acc;
  } else {
    return xaAirRaBsRf64Uses(al_wrap((i + 1n)), k, (acc + "(= (b" + al_str(al_wrap((i + 1n))) + " f64) (l.fadd b" + al_str(i) + " q" + al_str(i) + ")) "));
  }
}

/**
 * True when no rematerializable `f64` constant of the final function `fn1` (allocation `ra1` of `mfn1`) lives in a
 * stack slot.
 */
export function xaAirRaBsRf64NoneLeftP(fn1: unknown, mfn1: unknown, ra1: unknown, target: unknown): unknown {
  const sc = xaAirRaRematScanBlks(
    xaAirFnBlocks(fn1),
    0n,
    al_len(xaAirFnBlocks(fn1)),
    xaAirRaTgtName(target),
    new Map(),
    new Map()
  );
  return al_bool((al_len(xaAirRaRematSpilled(
    al_vec_ref(mfn1, 2n),
    0n,
    al_len(al_vec_ref(mfn1, 2n)),
    xaAirRaResLocMap(ra1),
    nth(0n, sc),
    new Map(),
    new Map()
  )) === 0n));
}

/**
 * One target's `f64` remat check through the backend allocation `rm` (xa-be-x64-ra-remat / xa-be-a64-ra-remat):
 * the function was split, the frame is strictly smaller than the unsplit allocation's, the post-RA checker accepts it
 * and no cheap `f64` constant is left in a stack slot.
 */
export function xaAirRaBsRf64OkP(airFn: unknown, mir0: unknown, rm: unknown, target: unknown): unknown {
  const ra0 = xaAirRaAllocate(nth(0n, mir0), target);
  const mfn1 = nth(0n, nth(1n, rm));
  const ra1 = nth(2n, rm);
  return (
    (!(al_eq(nth(0n, rm), airFn)))
      ? (
        (xaAirRaResTotalFrameBytes(ra1) < xaAirRaResTotalFrameBytes(ra0))
          ? (
            (!(head(xaAirRaCheckResult(mfn1, target, ra1)) === null))
              ? xaAirRaBsRf64NoneLeftP(nth(0n, rm), mfn1, ra1, target)
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Bench-suite group: x86-64 splits `+0.0` across calls before allocation (no callee-saved FP register), AArch64 keeps
 * the two-constant fixture in callee-saved FP registers (unsplit) and rematerializes the spilled `fmov` immediates of
 * the 12-constant fixture by the spill-driven retry, both with a clean post-RA check and a smaller frame.
 */
export function xaAirRaBsRematF64(tx64: unknown, ta64: unknown): unknown {
  const f0 = tail(xaAirParseFunc(head(xaStdParseLisp(xaAirRaBsRematF64Src(0n)))));
  const f12 = tail(xaAirParseFunc(head(xaStdParseLisp(xaAirRaBsRematF64Src(12n)))));
  return (
    al_truthy(xaAirRaBsRf64OkP(f0, xaBeX64BuildMir(f0, tx64), xaBeX64RaRemat(f0, null, true, tx64, null), tx64))
      ? (
        al_eq(xaAirRaRematPresplit(f0, ta64), f0)
          ? xaAirRaBsRf64OkP(f12, xaBeA64BuildMirWithScan(f12, ta64, null), xaBeA64RaRemat(f12, null, true, ta64, null), ta64)
          : null
      )
      : null
  );
}

/**
 * AIR-L loop-coalescing fixture 1: four `val` accumulators updated through raw arithmetic and re-tagged with
 * `l.fix.word`, so every update can stay in its loop parameter's register.
 */
export function xaAirRaBsLcSrc1(): unknown {
  return ("(func lc ((n val) (i val) (a val) (b val) (c val)) -> (val) (attrs (effects div)) " + "(block entry ((n val) (i val) (a val) (b val) (c val)) (jump hd i a b c)) " + "(block hd ((i1 val) (a1 val) (b1 val) (c1 val)) (attrs loop-header) " + "(= (li i64) (l.val.bits i1)) (= (ln i64) (l.val.bits n)) (= (k b1) (l.lt li ln)) (br k body ex)) " + "(block body () (= (la i64) (l.val.bits a1)) (= (lb i64) (l.val.bits b1)) (= (lc i64) (l.val.bits c1)) " + "(= (ni i64) (l.add li (i 8))) (= (na i64) (l.add la li)) (= (nb i64) (l.xor lb (i 16))) " + "(= (nc i64) (l.sub lc (i 24))) (= (vc val) (l.fix.word nc) (attr tag0 t)) " + "(= (vb val) (l.fix.word nb) (attr tag0 t)) (= (va val) (l.fix.word na) (attr tag0 t)) " + "(= (vi val) (l.fix.word ni) (attr tag0 t)) (jump hd vi va vb vc)) " + "(block ex () (= (r1 i64) (l.val.bits a1)) (= (r2 i64) (l.val.bits b1)) (= (r3 i64) (l.add r1 r2)) " + "(= (r val) (l.fix.word r3)) (ret r)))");
}

/**
 * AIR-L loop-coalescing fixture 2: a loop join whose parameter is fed by a hot fast path and two cold runtime calls (both
 * results in the return register), so the edge weights, not the partner count, steer the parameter to the hot value.
 */
export function xaAirRaBsLcSrc2(): unknown {
  return ("(func lj ((n val) (i val) (a val)) -> (val) (attrs (effects read write alloc move hp trap div)) " + "(block entry ((n val) (i val) (a val)) (jump hd i a)) " + "(block hd ((i1 val) (a1 val)) (attrs loop-header) " + "(= (li i64) (l.val.bits i1)) (= (ln i64) (l.val.bits n)) (= (k b1) (l.lt li ln)) (br k body ex)) " + "(block body () (= (la i64) (l.val.bits a1)) (= (sh i64) (l.shl la (i 1))) (= (ov b1) (l.lt sh la)) " + "(br ov cold1 chk)) " + "(block chk () (= (z b1) (l.eq sh (i 0))) (br z cold2 hot)) " + "(block hot () (= (vf val) (l.fix.word sh) (attr tag0 t)) (jump join vf)) " + "(block cold1 () (attrs cold) (= (vb val) (call.rt (sym rt_i64_to_val) sh)) (jump join vb)) " + "(block cold2 () (attrs cold) (= (vc val) (call.rt (sym rt_i64_to_val) la)) (jump join vc)) " + "(block join ((p val)) (= (lp i64) (l.val.bits p)) (= (na i64) (l.and lp (i 65528))) " + "(= (ni i64) (l.add li (i 8))) (= (va val) (l.fix.word na) (attr tag0 t)) " + "(= (vi val) (l.fix.word ni) (attr tag0 t)) (jump hd vi va)) " + "(block ex () (ret a1)))");
}

/** True when the vregs named `a` and `b` share one register in the backend allocation `rm` (`(air-fn mir-res ra-res)`). */
export function xaAirRaBsLcSameP(rm: unknown, a: unknown, b: unknown): unknown {
  const vmap = nth(1n, nth(1n, rm));
  const lm = xaAirRaResLocMap(nth(2n, rm));
  const la = (lm.get(xaAirRaVmapGet(vmap, a)) ?? null);
  return (stringp(la) && al_equal(la, (lm.get(xaAirRaVmapGet(vmap, b)) ?? null)));
}

/**
 * One target's loop-coalescing check of the backend allocation `rm` of a fixture: the post-RA checker accepts it,
 * the allocator sees the loop, the hot loop blocks need at most `max-movs` register moves and (when `a` is a name) vregs `a` and `b` share a register.
 */
export function xaAirRaBsLcOkP(rm: unknown, target: unknown, maxMovs: unknown, a: unknown, b: unknown): unknown {
  const mfn = nth(0n, nth(1n, rm));
  const res = nth(2n, rm);
  return (
    (!(head(xaAirRaCheckResult(mfn, target, res)) === null))
      ? (
        (!(xaAirRaLoopDepths(xaAirRaResOrder(res), al_vec_ref(mfn, 3n)) === null))
          ? (
            (nth(1n, xaAirRaLoopStatsRes(mfn, res, xaAirRaLsFw(rm, target))) <= maxMovs)
              ? ((a === null) ? true : xaAirRaBsLcSameP(rm, a, b))
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Bench-suite group: the loop accumulators of fixture 1 keep their registers across the backedge (x86-64: only the
 * induction update, whose old value is still read, moves; AArch64: one move), and the join parameter of fixture 2
 * shares the hot path's register (the moves go to the cold call edges) on both targets.
 */
export function xaAirRaBsLoopCoalesce(tx64: unknown, ta64: unknown): unknown {
  const f1 = tail(xaAirParseFunc(head(xaStdParseLisp(xaAirRaBsLcSrc1()))));
  const f2 = tail(xaAirParseFunc(head(xaStdParseLisp(xaAirRaBsLcSrc2()))));
  return (
    al_truthy(xaAirRaBsLcOkP(xaBeX64RaRemat(f1, null, true, tx64, null), tx64, 2n, null, null))
      ? (
        al_truthy(xaAirRaBsLcOkP(xaBeA64RaRemat(f1, null, true, ta64, null), ta64, 1n, null, null))
          ? (
            al_truthy(xaAirRaBsLcOkP(xaBeX64RaRemat(f2, null, true, tx64, null), tx64, 2n, "p", "sh"))
              ? xaAirRaBsLcOkP(xaBeA64RaRemat(f2, null, true, ta64, null), ta64, 4n, "p", "sh")
              : null
          )
          : null
      )
      : null
  );
}

/** Loop depth of block `b` under the depth vector `dv` (nil: no loop), 0 for a cold block. */
export function xaAirRaLsDepth(blks: unknown, dv: unknown, b: unknown): unknown {
  if (((dv === null) || al_truthy(al_vec_ref(al_vec_ref(blks, b), 2n)))) {
    return 0n;
  } else {
    return al_vec_ref(dv, b);
  }
}

/** `(total . in-loop)` edge-copy moves of the resolved parallel copies `pcs` (`(bid succ movs)` entries). */
export function xaAirRaLsEdgeMovs(pcs: unknown, blks: unknown, dv: unknown, tot: unknown, lp: unknown): unknown {
  if ((pcs === null)) {
    return cons(tot, lp);
  } else {
    const pc = head(pcs);
    const k = xaListLen(nth(2n, pc));
    const inP = (
      al_bool((xaAirRaLsDepth(blks, dv, nth(0n, pc)) > 0n)) &&
      al_bool((xaAirRaLsDepth(blks, dv, nth(1n, pc)) > 0n))
    );
    return xaAirRaLsEdgeMovs(tail(pcs), blks, dv, al_wrap((tot + k)), (al_truthy(inP) ? al_wrap((lp + k)) : lp));
  }
}

/** Operands of `opnds` whose vreg lives in a stack slot of `loc-map`, added to `acc`. */
export function xaAirRaLsSlotOpnds(opnds: unknown, locMap: unknown, acc: unknown): unknown {
  if ((opnds === null)) {
    return acc;
  } else {
    return xaAirRaLsSlotOpnds(tail(opnds), locMap, (
      al_truthy(xaAirRaAnySlotP((locMap.get(al_vec_ref(head(opnds), 1n)) ?? null)))
        ? al_wrap((acc + 1n))
        : acc
    ));
  }
}

/**
 * Register moves operand constraints of `opnds` (uses, or defs with uses `uses`) need under `loc-map`: a fixed
 * register other than the location, or a tied def away from its source.
 */
export function xaAirRaLsConMovs(opnds: unknown, uses: unknown, locMap: unknown, acc: unknown): unknown {
  if ((opnds === null)) {
    return acc;
  } else {
    const o = head(opnds);
    const con = al_vec_ref(o, 2n);
    const loc = (locMap.get(al_vec_ref(o, 1n)) ?? null);
    const k = ((!pairp(con)) ? 0n : (al_eq(head(con), sym("fixed")) ? (al_equal(loc, nth(1n, con)) ? 0n : 1n) : ((al_eq(head(con), sym("tied")) && numberp(nth(1n, con)) && (nth(1n, con) < xaListLen(uses))) ? (al_equal(loc, (locMap.get(al_vec_ref(nth(nth(1n, con), uses), 1n)) ?? null)) ? 0n : 1n) : 0n)));
    return xaAirRaLsConMovs(tail(opnds), uses, locMap, al_wrap((acc + k)));
  }
}

/**
 * 1 when the single-def re-typing instruction `mi` (lowered to a register move) moves between two different
 * locations under `lx` = `#(loc-map fw)`, else 0. An `l.fix.word` counts when `fw` is t (x86-64: two-address, so a
 * different destination costs a move) or holds its def (AArch64: a proven tag makes it a plain move, else one `and`).
 */
export function xaAirRaLsCopyMov(mi: unknown, lx: unknown): unknown {
  const op = al_vec_ref(mi, 0n);
  const uses = al_vec_ref(mi, 1n);
  const defs = al_vec_ref(mi, 2n);
  const lm = al_vec_ref(lx, 0n);
  const fw = al_vec_ref(lx, 1n);
  if ((pairp(uses) &&
    (tail(uses) === null) &&
    pairp(defs) &&
    (tail(defs) === null) &&
    (al_truthy(xaAirRaCopyOpP(op)) ||
      (al_equal(op, "l.fix.word") &&
        (al_eq(fw, true) || ((!(fw === null)) && fw.has(al_vec_ref(head(defs), 1n)))))) &&
    (!(al_equal((lm.get(al_vec_ref(head(uses), 1n)) ?? null), (lm.get(al_vec_ref(head(defs), 1n)) ?? null)))))) {
    return 1n;
  } else {
    return 0n;
  }
}

/**
 * `(moves . slot-refs)` of the instructions `minsts[i..n)` added to `acc`: constraint and copy moves, and stack-slot
 * operand references (`lx` as in xa-air-ra-ls-copy-mov).
 */
export function xaAirRaLsSlotInsts(minsts: unknown, i: unknown, n: unknown, lx: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const mi = al_vec_ref(minsts, i);
    const uses = al_vec_ref(mi, 1n);
    const defs = al_vec_ref(mi, 2n);
    const lm = al_vec_ref(lx, 0n);
    const mv = al_wrap((xaAirRaLsCopyMov(mi, lx) + xaAirRaLsConMovs(defs, uses, lm, xaAirRaLsConMovs(uses, uses, lm, 0n))));
    return xaAirRaLsSlotInsts(minsts, al_wrap((i + 1n)), n, lx, cons(
      al_wrap((head(acc) + mv)),
      xaAirRaLsSlotOpnds(defs, lm, xaAirRaLsSlotOpnds(uses, lm, tail(acc)))
    ));
  }
}

/** `(moves . slot-refs)` (xa-air-ra-ls-slot-insts) inside the hot loop blocks of `ord`. */
export function xaAirRaLsSlotRefs(ord: unknown, blks: unknown, dv: unknown, lx: unknown, acc: unknown): unknown {
  if ((ord === null)) {
    return acc;
  } else {
    const b = head(ord);
    return xaAirRaLsSlotRefs(tail(ord), blks, dv, lx, (
      (xaAirRaLsDepth(blks, dv, b) > 0n)
        ? (() => {
          const mis = al_vec_ref(al_vec_ref(blks, b), 4n);
          return xaAirRaLsSlotInsts(mis, 0n, al_len(mis), lx, acc);
        })()
        : acc
    ));
  }
}

/**
 * Execution-weighted move cost of an allocation: every edge-copy move, constraint or copy move and stack-slot operand
 * reference of `ord`'s blocks times its block's spill weight (xa-air-ra-w-blk-bw), with edge copies `pcs`.
 */
export function xaAirRaLsWcost(ord: unknown, blks: unknown, dv: unknown, lx: unknown, pcs: unknown, acc: unknown): unknown {
  if (pairp(pcs)) {
    const pc = head(pcs);
    return xaAirRaLsWcost(ord, blks, dv, lx, tail(pcs), al_wrap((acc + al_wrap((xaListLen(nth(2n, pc)) * xaAirRaWBlkBw(al_vec_ref(blks, nth(0n, pc)), nth(0n, pc), dv))))));
  } else if ((ord === null)) {
    return acc;
  } else {
    const b = head(ord);
    const blk = al_vec_ref(blks, b);
    const mis = al_vec_ref(blk, 4n);
    const r = xaAirRaLsSlotInsts(mis, 0n, al_len(mis), lx, cons(0n, 0n));
    return xaAirRaLsWcost(tail(ord), blks, dv, lx, null, al_wrap((acc + al_wrap((al_wrap((head(r) + tail(r))) * xaAirRaWBlkBw(blk, b, dv))))));
  }
}

/**
 * Vreg IDs (under the MIR name map `vmap`) of the `l.fix.word` definitions of `insts[i..n)` with a proven tag
 * (`tag0`), added to `m`.
 */
export function xaAirRaLsTag0Insts(insts: unknown, i: unknown, n: unknown, vmap: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const vid = (
      (al_equal(al_str(xaAirInstOp(ins)), "l.fix.word") &&
        pairp(dsts) &&
        al_truthy(xaBeA64AttrFlagP(xaAirInstAttrs(ins), "tag0")))
        ? xaAirRaVmapGet(vmap, nth(0n, head(dsts)))
        : null
    );
    return xaAirRaLsTag0Insts(insts, al_wrap((i + 1n)), n, vmap, (numberp(vid) ? mapPut(m, vid, true) : m));
  }
}

/** xa-air-ra-ls-tag0-insts over every block of `blocks` from `b`. */
export function xaAirRaLsTag0(blocks: unknown, b: unknown, vmap: unknown, m: unknown): unknown {
  if ((b >= al_len(blocks))) {
    return m;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirRaLsTag0(blocks, al_wrap((b + 1n)), vmap, xaAirRaLsTag0Insts(insts, 0n, al_len(insts), vmap, m));
  }
}

/** Number of vregs `vregs[i..n)` placed in a stack slot. */
export function xaAirRaLsNSlots(vregs: unknown, i: unknown, n: unknown, locMap: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirRaLsNSlots(vregs, al_wrap((i + 1n)), n, locMap, (
      al_truthy(xaAirRaAnySlotP((locMap.get(al_vec_ref(al_vec_ref(vregs, i), 0n)) ?? null)))
        ? al_wrap((acc + 1n))
        : acc
    ));
  }
}

/**
 * Statistics `(edge-movs loop-movs loop-slot-refs slots callee-saves frame-bytes wcost)` of allocation `res` of `mfn`
 * (MIR-level estimates: an instruction may count both a copy and a constraint move, and an operand per reference):
 * all edge-copy moves; the register moves inside hot loop blocks (their outgoing edge copies, unmet fixed and tied
 * constraints and re-typing copies between two registers); the stack-slot operand references there (reloads and spill
 * stores); the stack-slot vregs; the callee-saved registers saved; the frame size; the weighted cost xa-air-ra-ls-wcost
 * (`fw`: the `l.fix.word` move rule of xa-air-ra-ls-copy-mov).
 */
export function xaAirRaLoopStatsRes(mfn: unknown, res: unknown, fw: unknown): unknown {
  const blks = al_vec_ref(mfn, 3n);
  const vregs = al_vec_ref(mfn, 2n);
  const ord = xaAirRaResOrder(res);
  const dv = xaAirRaLoopDepths(ord, blks);
  const lm = xaAirRaResLocMap(res);
  const lx = [lm, fw];
  const em = xaAirRaLsEdgeMovs(xaAirRaResParcopies(res), blks, dv, 0n, 0n);
  const sr = xaAirRaLsSlotRefs(ord, blks, dv, lx, cons(0n, 0n));
  return [
    head(em),
    al_wrap((tail(em) + head(sr))),
    tail(sr),
    xaAirRaLsNSlots(vregs, 0n, al_len(vregs), lm, 0n),
    al_wrap((xaListLen(xaAirRaResSavedRoots(res)) + al_wrap((xaListLen(xaAirRaResSavedRawsave(res)) + xaListLen(xaAirRaResSavedFpsave(res)))))),
    xaAirRaResTotalFrameBytes(res),
    xaAirRaLsWcost(ord, blks, dv, lx, xaAirRaResParcopies(res), 0n)
  ];
}

/** Per-target statistics of AIR-L function `fn` through the backend rematerializing allocations. */
export function xaAirRaLoopStatsFn(fn: unknown, tx: unknown, ta: unknown): unknown {
  const rx = xaBeX64RaRemat(fn, null, null, tx, null);
  const ra = xaBeA64RaRemat(fn, null, null, ta, null);
  return [
    xaAirFnName(fn),
    cons(sym("x64"), xaAirRaLoopStatsRes(nth(0n, nth(1n, rx)), nth(2n, rx), xaAirRaLsFw(rx, tx))),
    cons(sym("a64"), xaAirRaLoopStatsRes(nth(0n, nth(1n, ra)), nth(2n, ra), xaAirRaLsFw(ra, ta)))
  ];
}

/**
 * The `l.fix.word` move rule (xa-air-ra-ls-copy-mov) of the backend allocation `rm` (`(air-fn mir-res ra-res)`) on
 * `target`: t on x86-64, else the proven-tag definitions of its final function.
 */
export function xaAirRaLsFw(rm: unknown, target: unknown): unknown {
  if (al_equal(xaAirRaTgtName(target), "x86-64")) {
    return true;
  } else {
    return xaAirRaLsTag0(xaAirFnBlocks(nth(0n, rm)), 0n, nth(1n, nth(1n, rm)), new Map());
  }
}

/** Statistics of the `func` forms of `forms` whose names do not start with `xa-` (the embedded standard library). */
export function xaAirRaLoopStatsForms(forms: unknown, tx: unknown, ta: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else if ((pairp(head(forms)) &&
    al_equal(xaAirIdentStr(head(head(forms))), "func") &&
    (!(al_truthy(xaAirRaParcopyStartsWithP(xaAirIdentStr(nth(1n, head(forms))), "xa-")))))) {
    const pr = xaAirParseFunc(head(forms));
    return xaAirRaLoopStatsForms(tail(forms), tx, ta, cons(
      (
        al_truthy(head(pr))
          ? xaAirRaLoopStatsFn(tail(pr), tx, ta)
          : [xaAirIdentStr(nth(1n, head(forms))), sym("error"), tail(pr)]
      ),
      acc
    ));
  } else {
    return xaAirRaLoopStatsForms(tail(forms), tx, ta, acc);
  }
}

/**
 * `--call xa-air-ra-loop-stats --aln-file-arg <air-l>`: per-function loop allocation statistics of an AIR-L module
 * dump (`alien --emit-air-l`, or bare `func` forms), one `(name (x64 ...) (a64 ...))` entry each (fields as
 * xa-air-ra-loop-stats-res), or `(name error msg)` for a function that does not parse.
 */
export function xaAirRaLoopStats(forms: unknown): unknown {
  const fs = ((pairp(forms) && pairp(head(forms)) && al_equal(xaAirIdentStr(head(head(forms))), "air-module")) ? tail(head(forms)) : (pairp(forms) ? forms : null));
  return xaAirRaLoopStatsForms(fs, xaAirRaTargetX64(), xaAirRaTargetA64(), null);
}

/** Updates `(child . depth)` in alist `al` to keep the maximum enclosing loop depth for `child`. */
// local
function xaAirRaRpoAlistMax(al: unknown, child: unknown, depth: unknown, acc: unknown): unknown {
  if ((al === null)) {
    return cons(cons(child, depth), acc);
  } else if ((head(head(al)) === child)) {
    return xaRevPrepend(acc, cons(cons(child, ((depth > tail(head(al))) ? depth : tail(head(al)))), tail(al)));
  } else {
    return xaAirRaRpoAlistMax(tail(al), child, depth, cons(head(al), acc));
  }
}

/** Marks every `(parent -> child)` DFS-path edge from backedge source down to loop header `hd` with `hd`'s depth. */
// local
function xaAirRaRpoMarkPath(frames: unknown, hd: unknown, depth: unknown, heads: unknown): unknown {
  if (((frames === null) || (depth <= 0n) || (head(head(frames)) === hd) || (tail(frames) === null))) {
    return heads;
  } else {
    const child = head(head(frames));
    const parent = head(head(tail(frames)));
    const cur = (heads.get(parent) ?? null);
    return xaAirRaRpoMarkPath(tail(frames), hd, depth, mapPut(heads, parent, xaAirRaRpoAlistMax(cur, child, depth, null)));
  }
}

/** Inserts successor `s` (of loop depth `ds`) into `acc` sorted stably by ascending loop depth. */
// local
function xaAirRaRpoInsDepth(s: unknown, ds: unknown, al: unknown, xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(cons(s, acc));
  } else if ((ds < xaAirRaRpoEdgeDepth(head(xs), al))) {
    return xaRevPrepend(acc, cons(s, xs));
  } else {
    return xaAirRaRpoInsDepth(s, ds, al, tail(xs), cons(head(xs), acc));
  }
}

/** Sorts hot successors stably by ascending innermost loop depth (outer/exit first in DFS -> inner body first in RPO). */
// local
function xaAirRaRpoSortHot(ss: unknown, al: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else {
    const s = head(ss);
    return xaAirRaRpoSortHot(tail(ss), al, xaAirRaRpoInsDepth(s, xaAirRaRpoEdgeDepth(s, al), al, acc, null));
  }
}

/** Builds full per-register occupancy lists `(end . (ranges . iv))` from all register-assigned intervals in `ivs`. */
export function xaAirRaLxRefillOcc(ivs: unknown, locMap: unknown, idxM: unknown, occ: unknown): unknown {
  if ((ivs === null)) {
    return occ;
  } else {
    const iv = head(ivs);
    const s = al_vec_ref(iv, 2n);
    const loc = ((s < 0n) ? null : (locMap.get(al_vec_ref(iv, 0n)) ?? null));
    const i = (stringp(loc) ? (idxM.get(loc) ?? null) : null);
    return xaAirRaLxRefillOcc(tail(ivs), locMap, idxM, (
      (i === null)
        ? occ
        : vecSet(occ, i, cons(cons(al_vec_ref(iv, 3n), cons(xaAirRaIvRanges(iv), iv)), al_vec_ref(occ, i)))
    ));
  }
}

/** Tags each spilled interval with negated spill weight so `xa-air-ra-sort-car` orders heaviest spills first. */
// local
function xaAirRaLxRefillTag(spills: unknown, wm: unknown, acc: unknown): unknown {
  if ((spills === null)) {
    return xaAirRaSortCar(acc);
  } else {
    const iv = head(spills);
    return xaAirRaLxRefillTag(tail(spills), wm, cons(cons(al_wrap((0n - xaAirRaIvWeight(al_vec_ref(iv, 0n), wm))), iv), acc));
  }
}

/** Picks the first register in `cands` present in `elig` whose full occupancy list in `occ` does not meet `rs`, or -1. */
// local
function xaAirRaLxRefillPick(cands: unknown, elig: bigint, occ: unknown, rs: unknown): bigint {
  if ((cands === null)) {
    return -1n;
  } else {
    const r = head(cands);
    if (((!((elig & al_wrap((1n << (r & 63n)))) === 0n)) &&
      al_truthy(xaAirRaLxFitsAllP(al_vec_ref(occ, r), rs)))) {
      return r;
    } else {
      return xaAirRaLxRefillPick(tail(cands), elig, occ, rs);
    }
  }
}

/** Retries spilled intervals against full occupancy after eviction freed earlier holes (preferring zero-new-save regs). */
// local
function xaAirRaLxRefillLoop(pairs: unknown, cx: unknown, locMap: unknown, occ: unknown, used: bigint, rem: unknown): unknown {
  if ((pairs === null)) {
    return [locMap, rem, used, occ];
  } else {
    const p = head(pairs);
    const w = al_wrap((0n - head(p)));
    const iv = tail(p);
    const s = al_vec_ref(iv, 2n);
    const code0 = ((s < 0n) ? null : xaAirRaLxCandCode(iv, al_vec_ref(cx, 3n)));
    if ((code0 === null)) {
      return xaAirRaLxRefillLoop(tail(pairs), cx, locMap, occ, used, cons(iv, rem));
    } else {
      const rs = xaAirRaIvRanges(iv);
      const rp = al_vec_ref(cx, 12n);
      const valP = al_bool((code0 === 1n));
      const hot = (al_truthy(valP) ? ((!(rp === null)) ? xaAirRaRawHotP(rp, rs) : null) : null);
      const code = (al_truthy(hot) ? 9n : code0);
      const cands = al_vec_ref(al_vec_ref(cx, 6n), code);
      const pmask = al_vec_ref(cx, 7n);
      const cmask = (al_truthy(hot) ? al_vec_ref(pmask, 1n) : ((al_truthy(valP) && (al_vec_ref(cx, 13n)).has(xaAirRaIvClass(iv))) ? xaAirRaBmAndnot(al_vec_ref(pmask, 1n), al_vec_ref(pmask, 0n)) : al_vec_ref(pmask, code)));
      const elig = xaAirRaBmAndnot(cmask, xaAirRaLxClobMask(iv, cx));
      const elig1 = (elig & (al_vec_ref(cx, 10n) | used));
      const fi = xaAirRaLxCandIdx(al_vec_ref(iv, 6n), al_vec_ref(cx, 5n), elig1);
      const tl = ((al_vec_ref(iv, 7n) === null) ? null : (locMap.get(al_vec_ref(iv, 7n)) ?? null));
      const ti = (stringp(tl) ? xaAirRaLxCandIdx(tl, al_vec_ref(cx, 5n), elig1) : -1n);
      const pi = (
        (elig1 === 0n)
          ? -1n
          : xaAirRaLxPartnerW(iv, elig1, occ, rs, s, 0n, locMap, al_vec_ref(cx, 5n), cx)
      );
      const r0 = (((fi >= 0n) && al_truthy(xaAirRaLxFitsAllP(al_vec_ref(occ, fi), rs))) ? fi : (((ti >= 0n) && al_truthy(xaAirRaLxFitsAllP(al_vec_ref(occ, ti), rs))) ? ti : ((pi >= 0n) ? pi : ((!(elig1 === 0n)) ? xaAirRaLxRefillPick(cands, elig1, occ, rs) : -1n))));
      const r = (
        ((r0 < 0n) && (w >= 40n) && (!(elig === elig1)))
          ? xaAirRaLxRefillPick(cands, elig, occ, rs)
          : r0
      );
      if ((r < 0n)) {
        return xaAirRaLxRefillLoop(tail(pairs), cx, locMap, occ, used, cons(iv, rem));
      } else {
        return xaAirRaLxRefillLoop(tail(pairs), cx, mapPut(locMap, al_vec_ref(iv, 0n), al_vec_ref(al_vec_ref(cx, 4n), r)), vecSet(occ, r, cons(cons(al_vec_ref(iv, 3n), cons(rs, iv)), al_vec_ref(occ, r))), (used | al_wrap((1n << (r & 63n)))), rem);
      }
    }
  }
}

/**
 * Post-scan spill refill and edge-copy recoalescing: refills spills freed by eviction and recoalesces edge-copy
 * intervals into already-used partner registers (running recoalesce-only when eviction did not run and edges exist).
 */
export function xaAirRaLxRefillSpills(sortedIvs: unknown, cx: unknown, st: unknown): unknown {
  const spills = al_vec_ref(st, 2n);
  const wm = al_vec_ref(st, 3n);
  if (((spills === null) || vecp(wm))) {
    if ((al_len(cx) > 16n)) {
      return xaAirRaLxRecoalOnly(sortedIvs, cx, st);
    } else {
      return st;
    }
  } else {
    const n = al_len(al_vec_ref(cx, 4n));
    const occ = xaAirRaLxRefillOcc(sortedIvs, al_vec_ref(st, 0n), al_vec_ref(cx, 5n), xaAirListToVec(xaAirRaLxNils(n, null)));
    const hk = xaAirRaLxRefillSplit(xaAirRaLxRefillTag(spills, wm, null), 256n, null);
    const res0 = xaAirRaLxRefillLoop(head(hk), cx, al_vec_ref(st, 0n), occ, al_vec_ref(st, 4n), null);
    const res = [nth(0n, res0), xaAirRaLxRefillRest(tail(hk), nth(1n, res0)), nth(2n, res0), nth(3n, res0)];
    const lm1 = xaAirRaLxRecoalLoop(sortedIvs, cx, nth(0n, res), nth(3n, res), nth(2n, res));
    return [lm1, al_vec_ref(st, 1n), nth(1n, res), wm, nth(2n, res), al_vec_ref(st, 5n)];
  }
}

/** True when AIR-L instruction `ins` is an x86-64 RIP-relative global constant (`imm-t`, `imm-sym`, or empty `imm-str`). */
// local
function xaAirRaRematRipP(ins: unknown): unknown {
  return (
    (!(ins === null))
      ? (
        al_equal(al_str(xaAirInstOp(ins)), "h.const")
          ? (() => {
            const args = xaAirInstArgs(ins);
            return (
              pairp(args)
                ? (
                  pairp(head(args))
                    ? (() => {
                      const tag = head(head(args));
                      return (al_eq(tag, sym("imm-t")) || (al_eq(tag, sym("imm-sym")) || al_eq(tag, sym("imm-str"))));
                    })()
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

/** True when any name in `ks` maps in `defs` to a RIP-relative global constant. */
// local
function xaAirRaRematAnyRipP(ks: unknown, defs: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xaAirRaRematRipP((defs.get(head(ks)) ?? null)))) {
    return true;
  } else {
    return xaAirRaRematAnyRipP(tail(ks), defs);
  }
}

/** Drops all RIP-relative global constants from `split` (preserving immediates and f64 zero). */
// local
function xaAirRaRematDropRips(ks: unknown, defs: unknown, split: unknown): unknown {
  if ((ks === null)) {
    return split;
  } else if (al_truthy(xaAirRaRematRipP((defs.get(head(ks)) ?? null)))) {
    return xaAirRaRematDropRips(tail(ks), defs, mapDel(split, head(ks)));
  } else {
    return xaAirRaRematDropRips(tail(ks), defs, split);
  }
}

/** Increments use counts in `cnts` for every variable in `vns` present in `rips`. */
// local
function xaAirRaRematBumpUses(vns: unknown, rips: unknown, cnts: unknown): unknown {
  if ((vns === null)) {
    return cnts;
  } else {
    const vn = head(vns);
    return xaAirRaRematBumpUses(tail(vns), rips, (
      rips.has(vn)
        ? (() => {
          const c = (cnts.get(vn) ?? null);
          return mapPut(cnts, vn, ((c === null) ? 1n : al_wrap((c + 1n))));
        })()
        : cnts
    ));
  }
}

/** Counts uses of RIP-relative candidates across instructions `i..n` of one block. */
// local
function xaAirRaRematCntInsts(insts: unknown, i: bigint, n: bigint, rips: unknown, cnts: unknown): unknown {
  if ((i >= n)) {
    return cnts;
  } else {
    return xaAirRaRematCntInsts(insts, al_wrap((i + 1n)), n, rips, xaAirRaRematBumpUses(xaAirRaRematAllVars(xaAirInstArgs(al_vec_ref(insts, i)), null), rips, cnts));
  }
}

/** Counts uses of RIP-relative candidates across blocks `b..nb`. */
// local
function xaAirRaRematCntBlks(blocks: unknown, b: bigint, nb: bigint, rips: unknown, cnts: unknown): unknown {
  if ((b >= nb)) {
    return cnts;
  } else {
    const blk = al_vec_ref(blocks, b);
    const is = xaAirBlkInsts(blk);
    const c1 = xaAirRaRematCntInsts(is, 0n, al_len(is), rips, cnts);
    const tm = xaAirBlkTerm(blk);
    return xaAirRaRematCntBlks(blocks, al_wrap((b + 1n)), nb, rips, (
      (tm === null)
        ? c1
        : xaAirRaRematBumpUses(xaAirRaRematAllVars(xaAirTermArgs(tm), null), rips, c1)
    ));
  }
}

/** Drops RIP-relative candidates from `split` whose use count in `cnts` exceeds `max-uses`. */
// local
function xaAirRaRematPruneRipUses(ks: unknown, defs: unknown, cnts: unknown, maxUses: bigint, split: unknown): unknown {
  if ((ks === null)) {
    return split;
  } else if ((al_truthy(xaAirRaRematRipP((defs.get(head(ks)) ?? null))) &&
    al_truthy((() => {
      const c = (cnts.get(head(ks)) ?? null);
      return (al_bool((!(c === null))) && al_bool((c > maxUses)));
    })()))) {
    return xaAirRaRematPruneRipUses(tail(ks), defs, cnts, maxUses, mapDel(split, head(ks)));
  } else {
    return xaAirRaRematPruneRipUses(tail(ks), defs, cnts, maxUses, split);
  }
}

/**
 * Filters `split` for x86-64 pre-allocation splitting: keeps RIP-relative symbol/t constants only in loop-free
 * functions and with at most 3 uses (preventing loop-sinking and code bloat while freeing callee-saved roots across calls).
 */
export function xaAirRaRematPresplitKeepBlks(split: unknown, defs: unknown, target: unknown, airFn: unknown): unknown {
  if ((!(al_equal(xaAirRaTgtName(target), "x86-64")))) {
    return xaAirRaRematKeepVal(mapKeys(split), defs, split);
  } else {
    const ks = mapKeys(split);
    if ((!(al_truthy(xaAirRaRematAnyRipP(ks, defs))))) {
      return split;
    } else {
      const blocks = xaAirFnBlocks(airFn);
      const nb = al_len(blocks);
      const bi0 = xaAirFnBlkidx(airFn);
      const bmap = ((mapp(bi0) && (al_len(bi0) === nb)) ? bi0 : xaAirRaBridgeBlkMapLoop(blocks, 0n, nb, new Map()));
      if (al_truthy(xaAirOptLicmHasRetreatP(blocks, 0n, nb, bmap))) {
        return xaAirRaRematDropRips(ks, defs, split);
      } else {
        return xaAirRaRematPruneRipUses(ks, defs, xaAirRaRematCntBlks(blocks, 0n, nb, split, new Map()), 3n, split);
      }
    }
  }
}

/**
 * True when `op dsts args` is a spilled-only rematerializable `i64` constant `(l.add (i K) (i 0))` (any 64-bit `K` on
 * x86-64 via single-insn `mov`/`movabs`; 16-bit single-insn `movz`/`movn` range on AArch64).
 */
export function xaAirRaRematI64P(op: unknown, dsts: unknown, args: unknown, tname: unknown): unknown {
  return (
    al_equal(op, "l.add")
      ? (
        pairp(dsts)
          ? (
            (tail(dsts) === null)
              ? (
                al_equal(al_str(nth(1n, head(dsts))), "i64")
                  ? (
                    pairp(args)
                      ? (
                        pairp(tail(args))
                          ? (
                            (tail(tail(args)) === null)
                              ? (
                                pairp(head(args))
                                  ? (
                                    al_eq(head(head(args)), sym("imm-i"))
                                      ? (
                                        pairp(tail(head(args)))
                                          ? (
                                            pairp(nth(1n, args))
                                              ? (
                                                al_eq(head(nth(1n, args)), sym("imm-i"))
                                                  ? (
                                                    pairp(tail(nth(1n, args)))
                                                      ? (
                                                        al_equal(nth(1n, nth(1n, args)), 0n)
                                                          ? (() => {
                                                            const k = nth(1n, head(args));
                                                            return (
                                                              numberp(k) &&
                                                              (
                                                                al_bool((!f64p(k))) &&
                                                                (al_equal(tname, "x86-64") || (al_bool((k >= -65536n)) && al_bool((k < 65536n))))
                                                              )
                                                            );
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

/** True when `ins` is a wide 64-bit `i64` constant (needs 10-byte `movabs` on x86-64). */
// local
function xaAirRaRematWideI64P(ins: unknown): unknown {
  return (
    (!(ins === null))
      ? (
        al_equal(al_str(xaAirInstOp(ins)), "l.add")
          ? (() => {
            const args = xaAirInstArgs(ins);
            return (
              pairp(args)
                ? (
                  pairp(head(args))
                    ? (
                      al_eq(head(head(args)), sym("imm-i"))
                        ? (() => {
                          const k = nth(1n, head(args));
                          return (al_bool((k < -2147483648n)) || al_bool((k >= 2147483648n)));
                        })()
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

/** Drops wide 64-bit `i64` constants with more than `max-uses` uses from `split` to avoid code bloat. */
// local
function xaAirRaRematPruneWideI64(ks: unknown, defs: unknown, cnts: unknown, maxUses: bigint, split: unknown): unknown {
  if ((ks === null)) {
    return split;
  } else if ((al_truthy(xaAirRaRematWideI64P((defs.get(head(ks)) ?? null))) &&
    al_truthy((() => {
      const c = (cnts.get(head(ks)) ?? null);
      return (al_bool((!(c === null))) && al_bool((c > maxUses)));
    })()))) {
    return xaAirRaRematPruneWideI64(tail(ks), defs, cnts, maxUses, mapDel(split, head(ks)));
  } else {
    return xaAirRaRematPruneWideI64(tail(ks), defs, cnts, maxUses, split);
  }
}

/** True when any key of `ks` maps in `defs` to a wide 64-bit `i64` constant. */
// local
function xaAirRaRematAnyWideI64P(ks: unknown, defs: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xaAirRaRematWideI64P((defs.get(head(ks)) ?? null)))) {
    return true;
  } else {
    return xaAirRaRematAnyWideI64P(tail(ks), defs);
  }
}

/** Prunes high-fanout wide 64-bit `i64` constants (> 8 uses) from spill-driven rematerialization set `split`. */
export function xaAirRaRematFilterI64(blocks: unknown, nb: bigint, defs: unknown, split: unknown): unknown {
  const ks = mapKeys(split);
  if ((!(al_truthy(xaAirRaRematAnyWideI64P(ks, defs))))) {
    return split;
  } else {
    return xaAirRaRematPruneWideI64(ks, defs, xaAirRaRematCntBlks(blocks, 0n, nb, split, new Map()), 8n, split);
  }
}

/** Builds a map `vid -> t` for intervals in `ivs` that cross a call or safepoint. */
// local
function xaAirRaRvbCrossMap(ivs: unknown, m: unknown): unknown {
  if ((ivs === null)) {
    return m;
  } else {
    const iv = head(ivs);
    return xaAirRaRvbCrossMap(tail(ivs), (al_truthy(xaAirRaIvCrossesAnyP(iv)) ? mapPut(m, al_vec_ref(iv, 0n), true) : m));
  }
}

/** Collects x86-64 GPR-resident `val` regs (`rm`), `i64` GPR/crossing-`'spill` locs (`vloc`), and whether any `i64` spilled. */
// local
function xaAirRaRvbLocs(vregs: unknown, i: bigint, n: bigint, locMap: unknown, cm: unknown, rm: unknown, vloc: unknown, i64sp: unknown): unknown {
  if ((i >= n)) {
    return [rm, vloc, i64sp];
  } else {
    const vr = al_vec_ref(vregs, i);
    const vid = al_vec_ref(vr, 0n);
    const rep = al_vec_ref(vr, 2n);
    const nm = al_vec_ref(vr, 1n);
    const loc = (locMap.get(vid) ?? null);
    const sp = (al_equal(rep, "i64") ? xaAirRaAnySlotP(loc) : null);
    return xaAirRaRvbLocs(vregs, al_wrap((i + 1n)), n, locMap, cm, ((al_equal(rep, "val") && stringp(loc)) ? mapPut(rm, nm, loc) : rm), ((al_equal(rep, "i64") && stringp(loc)) ? mapPut(vloc, nm, loc) : ((al_truthy(sp) && cm.has(vid)) ? mapPut(vloc, nm, sym("spill")) : vloc)), (al_truthy(i64sp) ? i64sp : sp));
  }
}

/** Scans block `b`'s instructions for `(l.val.bits fix_var)` copies (root-split GPR or spilled `i64`), nil on arena ops. */
// local
function xaAirRaRvbScanInsts(insts: unknown, i: bigint, n: bigint, b: bigint, valtbl: unknown, rm: unknown, vloc: unknown, defs: unknown, bad: unknown, vbd: unknown, dup: unknown): unknown {
  if ((i >= n)) {
    return cons(vbd, dup);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    if ((al_equal(op, "h.arena.enter") || al_equal(op, "h.arena.exit"))) {
      return null;
    } else {
      const ds = xaAirInstDsts(ins);
      const as = xaAirInstArgs(ins);
      const hit = (
        al_equal(op, "l.val.bits")
          ? (
            pairp(ds)
              ? (
                (tail(ds) === null)
                  ? (
                    al_equal(al_str(nth(1n, head(ds))), "i64")
                      ? (
                        pairp(as)
                          ? (
                            (tail(as) === null)
                              ? (
                                pairp(head(as))
                                  ? (
                                    al_eq(head(head(as)), sym("var"))
                                      ? (() => {
                                        const y = nth(0n, head(ds));
                                        const x = nth(1n, head(as));
                                        const ly = (vloc.get(y) ?? null);
                                        const rx = (rm.get(x) ?? null);
                                        const rt = (al_equal(rx, "rbx") || (al_equal(rx, "r14") || al_equal(rx, "r15")));
                                        const ent = ((rx === null) ? null : xaAirVValEntry(x, valtbl));
                                        return (
                                          (!(rx === null))
                                            ? (
                                              (!(ly === null))
                                                ? (
                                                  al_truthy((al_eq(ly, sym("spill")) ? true : (al_truthy(rt) ? al_bool((!(al_equal(ly, rx)))) : null)))
                                                    ? (
                                                      (!defs.has(x))
                                                        ? (
                                                          (!defs.has(y))
                                                            ? ((!bad.has(y)) ? ((!(ent === null)) ? xaAirVHasFactP(nth(2n, ent), "fix") : null) : null)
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
      if ((!al_truthy(hit))) {
        return xaAirRaRvbScanInsts(insts, al_wrap((i + 1n)), n, b, valtbl, rm, vloc, defs, bad, vbd, dup);
      } else {
        const y = nth(0n, head(ds));
        return xaAirRaRvbScanInsts(insts, al_wrap((i + 1n)), n, b, valtbl, rm, vloc, defs, bad, (dup.has(y) ? vbd : (vbd.has(y) ? mapDel(vbd, y) : mapPut(vbd, y, cons(b, ins)))), (vbd.has(y) ? mapPut(dup, y, true) : dup));
      }
    }
  }
}

/** Scans blocks `b..nb` for GPR-resident `(l.val.bits fix_var)` copies, returning nil if any block uses arenas. */
// local
function xaAirRaRvbScanBlks(blocks: unknown, b: bigint, nb: bigint, valtbl: unknown, rm: unknown, vloc: unknown, defs: unknown, bad: unknown, vbd: unknown, dup: unknown): unknown {
  if ((b >= nb)) {
    return vbd;
  } else {
    const is = xaAirBlkInsts(al_vec_ref(blocks, b));
    const r = xaAirRaRvbScanInsts(is, 0n, al_len(is), b, valtbl, rm, vloc, defs, bad, vbd, dup);
    if ((r === null)) {
      return null;
    } else {
      return xaAirRaRvbScanBlks(blocks, al_wrap((b + 1n)), nb, valtbl, rm, vloc, defs, bad, head(r), tail(r));
    }
  }
}

/** Updates `(count . cross-blk-p)` in `uc` for uses in `vns` inside block `b`. */
// local
function xaAirRaRvbBump(vns: unknown, b: bigint, vbd: unknown, uc: unknown): unknown {
  if ((vns === null)) {
    return uc;
  } else {
    const vn = head(vns);
    return xaAirRaRvbBump(tail(vns), b, vbd, (
      (!vbd.has(vn))
        ? uc
        : (() => {
          const cur = (uc.get(vn) ?? null);
          const xb = al_bool((!(b === head((vbd.get(vn) ?? null)))));
          return mapPut(uc, vn, ((cur === null) ? cons(1n, xb) : cons(al_wrap((head(cur) + 1n)), al_or(tail(cur), () => xb))));
        })()
    ));
  }
}

/** Counts uses and cross-block flag for `vbd` across `insts[i..n)` of block `b`. */
// local
function xaAirRaRvbCntInsts(insts: unknown, i: bigint, n: bigint, b: bigint, vbd: unknown, uc: unknown): unknown {
  if ((i >= n)) {
    return uc;
  } else {
    return xaAirRaRvbCntInsts(insts, al_wrap((i + 1n)), n, b, vbd, xaAirRaRvbBump(xaAirRaRematAllVars(xaAirInstArgs(al_vec_ref(insts, i)), null), b, vbd, uc));
  }
}

/** Counts uses and cross-block flag for `vbd` across blocks `b..nb`. */
// local
function xaAirRaRvbCntBlks(blocks: unknown, b: bigint, nb: bigint, vbd: unknown, uc: unknown): unknown {
  if ((b >= nb)) {
    return uc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const is = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const u1 = xaAirRaRvbCntInsts(is, 0n, al_len(is), b, vbd, uc);
    return xaAirRaRvbCntBlks(blocks, al_wrap((b + 1n)), nb, vbd, ((tm === null) ? u1 : xaAirRaRvbBump(xaAirRaRematAllVars(xaAirTermArgs(tm), null), b, vbd, u1)));
  }
}

/** Returns the list of cross-block `l.val.bits` candidate names from `ks` with 1..6 uses. */
// local
function xaAirRaRvbPick(ks: unknown, vbd: unknown, uc: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const c = (uc.get(k) ?? null);
    return xaAirRaRvbPick(tail(ks), vbd, uc, (((!(c === null)) && al_truthy(tail(c)) && (head(c) <= 6n)) ? cons(k, acc) : acc));
  }
}

/** Installs picked `l.val.bits` candidates into `(defs . split)`. */
// local
function xaAirRaRvbInstall(ks: unknown, vbd: unknown, defs: unknown, split: unknown): unknown {
  if ((ks === null)) {
    return cons(defs, split);
  } else {
    const k = head(ks);
    return xaAirRaRvbInstall(tail(ks), vbd, mapPut(defs, k, tail((vbd.get(k) ?? null))), mapPut(split, k, true));
  }
}

/**
 * On x86-64 `i64`-spilling arena-free loops, rematerializes cross-block `(l.val.bits fix_var)` copies that either
 * hold a duplicate scratch GPR beside a root-GPR `val` or spill across a call/safepoint while their `val` is in a GPR.
 */
export function xaAirRaRematVbX64(blocks: unknown, nb: bigint, valtbl: unknown, vregs: unknown, raRes: unknown, defs: unknown, bad: unknown, split0: unknown): unknown {
  const ivinfo = xaAirRaResIvinfo(raRes);
  const cm = ((ivinfo === null) ? new Map() : xaAirRaRvbCrossMap(xaAirRaIvinfoIvs(ivinfo), new Map()));
  const ls = xaAirRaRvbLocs(vregs, 0n, al_len(vregs), xaAirRaResLocMap(raRes), cm, new Map(), new Map(), null);
  const rm = nth(0n, ls);
  const vloc = nth(1n, ls);
  const i64sp = nth(2n, ls);
  if (((!al_truthy(i64sp)) || (al_len(rm) === 0n))) {
    return cons(defs, split0);
  } else {
    const vbd = xaAirRaRvbScanBlks(blocks, 0n, nb, valtbl, rm, vloc, defs, bad, new Map(), new Map());
    if (((vbd === null) || (al_len(vbd) === 0n))) {
      return cons(defs, split0);
    } else {
      const uc = xaAirRaRvbCntBlks(blocks, 0n, nb, vbd, new Map());
      const picked = xaAirRaRvbPick(mapKeys(vbd), vbd, uc, null);
      if ((picked === null)) {
        return cons(defs, split0);
      } else {
        return xaAirRaRvbInstall(picked, vbd, defs, split0);
      }
    }
  }
}

/** End position of the last non-cold block in `ord`, or -1 when `blk-spans` is nil or every block is cold. */
export function xaAirRaHotEnd(ord: unknown, blks: unknown, blkSpans: unknown, hi: bigint): bigint {
  if (((ord === null) || (blkSpans === null))) {
    return hi;
  } else if (al_truthy(al_vec_ref(al_vec_ref(blks, head(ord)), 2n))) {
    return xaAirRaHotEnd(tail(ord), blks, blkSpans, hi);
  } else {
    const sp = (blkSpans.get(head(ord)) ?? null);
    return xaAirRaHotEnd(tail(ord), blks, blkSpans, ((sp === null) ? hi : xaAirRaMax2(hi, tail(sp))));
  }
}

/** Core lookahead walk for `xa-air-ra-lx-chain-partner`, restricting non-crossing multi-hop edge-copy chains to caller-saved. */
// local
function xaAirRaLxChainPartnerCore(iv: unknown, vid: unknown, eligible: unknown, active: unknown, rs: unknown, s: unknown, locMap: unknown, idxM: unknown, cx: unknown): unknown {
  const ch = al_vec_ref(cx, 16n);
  const eo = al_vec_ref(cx, 17n);
  const qCh = (ch.get(vid) ?? null);
  const r0 = (
    (qCh === null)
      ? -1n
      : xaAirRaChainWalk(qCh, null, [vid], 12n, ch, eo, al_vec_ref(cx, 14n), eligible, active, rs, s, locMap, idxM)
  );
  if ((r0 >= 0n)) {
    return r0;
  } else {
    const qEo = (eo.get(vid) ?? null);
    const eElig = (al_truthy(xaAirRaIvCrossesAnyP(iv)) ? eligible : (eligible & al_vec_ref(cx, 10n)));
    if (((eElig === 0n) || (qEo === null))) {
      return -1n;
    } else {
      return xaAirRaChainWalk(qEo, null, [vid], 12n, ch, eo, al_vec_ref(cx, 14n), eElig, active, rs, s, locMap, idxM);
    }
  }
}

/** Stably partitions one contiguous same-start run (`s >= 0`) so intervals with outgoing edge-copy partners come first. */
// local
function xaAirRaPrioRun(xs: unknown, s: bigint, hi: unknown, lo: unknown): unknown {
  if ((pairp(xs) && (al_vec_ref(head(xs), 2n) === s))) {
    const iv = head(xs);
    if ((!(xaAirRaIvEout(iv) === null))) {
      return xaAirRaPrioRun(tail(xs), s, cons(iv, hi), lo);
    } else {
      return xaAirRaPrioRun(tail(xs), s, hi, cons(iv, lo));
    }
  } else {
    return cons(xaRevPrepend(hi, reverse(lo)), xs);
  }
}

/** Reorders ties at equal start positions (`s >= 0`) so partnered block params allocate before un-partnered siblings. */
export function xaAirRaPrioSameStart(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (((tail(xs) === null) ||
    (al_vec_ref(head(xs), 2n) < 0n) ||
    (!(al_vec_ref(head(xs), 2n) === al_vec_ref(head(tail(xs)), 2n))))) {
    return xaAirRaPrioSameStart(tail(xs), cons(head(xs), acc));
  } else {
    const pr = xaAirRaPrioRun(xs, al_vec_ref(head(xs), 2n), null, null);
    return xaAirRaPrioSameStart(tail(pr), xaRevPrepend(head(pr), acc));
  }
}

/** Total active positions in ascending closed ranges `rs` at or after `from-s`. */
export function xaAirRaRangesLenFrom(rs: unknown, fromS: bigint, acc: bigint): bigint {
  if ((rs === null)) {
    return acc;
  } else {
    const r = head(rs);
    const hi = tail(r);
    if ((hi < fromS)) {
      return xaAirRaRangesLenFrom(tail(rs), fromS, acc);
    } else {
      const lo = ((head(r) < fromS) ? fromS : head(r));
      return xaAirRaRangesLenFrom(tail(rs), fromS, al_wrap((acc + al_wrap((al_wrap((hi - lo)) + 1n)))));
    }
  }
}

/** Smoothed spill density `w * 1024 / (16 + max(0, rlen))` over active register-time `rlen`. */
export function xaAirRaDensityLen(w: bigint, rlen: bigint): bigint {
  if ((w <= 0n)) {
    return 0n;
  } else {
    return al_wrap(al_div(al_wrap((w * 1024n)), ((rlen > 0n) ? al_wrap((16n + rlen)) : 16n)));
  }
}

/**
 * Eviction density of lone conflict `ent` over remaining hot active time from `s` (clamped at `hot-end`), or -1 when
 * too valuable: cold non-loop raw-int non-ptr victims (`w < 100`) yield to loop-live intervals (`iv-w >= 100`) by
 * density `ow`; cheaper victims evict on lower density; heavier ones need >= 32x range & < 0.25x density.
 */
export function xaAirRaEvictOneW(ent: unknown, s: bigint, hotEnd: bigint, ivLen: bigint, ivD: bigint, ivW: bigint, weightM: unknown): bigint {
  const other = tail(tail(ent));
  const w = xaAirRaIvWeight(al_vec_ref(other, 0n), weightM);
  const olen = xaAirRaRangesLenHot(head(tail(ent)), s, hotEnd);
  const ow = xaAirRaDensityLen(w, olen);
  if (((w < 100n) &&
    (ivW >= 100n) &&
    al_eq(xaAirRaRepKind(al_vec_ref(other, 1n)), sym("raw-int")) &&
    (!(al_equal(al_vec_ref(other, 1n), "ptr"))) &&
    (!((al_len(other) > 4n) && al_truthy(al_vec_ref(other, 4n)))))) {
    return ow;
  } else if (((w < ivW) && ((ow < ivD) || ((olen >= ivLen) && (ow <= ivD))))) {
    return ow;
  } else if (((w <= al_wrap((ivW * 2n))) && (olen >= al_wrap((ivLen * 32n))) && (al_wrap((ow * 4n)) < ivD))) {
    return ow;
  } else {
    return -1n;
  }
}

/** Direct unit checks for fused-b1 zeroing, pwf_ ordering, x86-64 l.add const decay, and 32x/0.25x eviction bounds. */
export function xaAirRaWeightEvictSelftest(): unknown {
  const m0 = [
    ["l.add", null, [[sym("def"), 0n, sym("any")]], null, 0n],
    ["l.ult", [[sym("use"), 0n, sym("any")]], [[sym("def"), 1n, sym("any")]], null, 0n],
    ["br", [[sym("use"), 1n, sym("any")]], null, null, 0n]
  ];
  const m1 = [
    [
      "l.add",
      [[sym("use"), 0n, sym("any")], [sym("use"), 2n, sym("any")]],
      [[sym("def"), 3n, sym("any")]],
      null,
      0n
    ]
  ];
  const m2 = [
    [
      "l.add",
      [
        [sym("use"), 2n, sym("any")],
        [sym("use"), 2n, sym("any")],
        [sym("use"), 2n, sym("any")],
        [sym("use"), 2n, sym("any")]
      ],
      null,
      null,
      0n
    ],
    ["l.eq", [[sym("use"), 0n, sym("any")]], [[sym("def"), 2n, sym("any")]], null, 0n],
    ["br", [[sym("use"), 2n, sym("any")]], null, null, 0n]
  ];
  const blks = [
    [0n, "e", null, null, m0, [1n], null, null],
    [1n, "l", null, null, m1, [1n, 2n], null, null],
    [2n, "x", null, null, m2, null, null, null]
  ];
  const vrs = [[0n, "c0", "i64"], [1n, "b0", "b1"], [2n, "pwf_0", "b1"], [3n, "t", "i64"]];
  const wx = xaAirRaComputeWeightsTgt([0n, 1n, 2n], blks, vrs, [sym("ra-target"), "x86-64"]);
  const wa = xaAirRaComputeWeights([0n, 1n, 2n], blks, vrs);
  const wm300 = mapPut(new Map(), 0n, 300n);
  const wm500 = mapPut(new Map(), 0n, 500n);
  const e200 = cons(209n, cons([cons(10n, 209n)], [0n, "i64", 10n, 209n]));
  const e400 = cons(409n, cons([cons(10n, 409n)], [0n, "i64", 10n, 409n]));
  return [
    al_bool((al_vec_ref(wx, 0n) === 8n)),
    al_bool((al_vec_ref(wa, 0n) === 130n)),
    al_bool((al_vec_ref(wx, 1n) === 0n)),
    al_bool((al_vec_ref(wa, 1n) === 0n)),
    al_bool((al_vec_ref(wx, 2n) === 20n)),
    al_bool((xaAirRaEvictOneW(e200, 10n, 500n, 10n, 7876n, 200n, wm300) === -1n)),
    al_bool((xaAirRaEvictOneW(e400, 10n, 500n, 10n, 7876n, 200n, wm300) === 738n)),
    al_bool((xaAirRaEvictOneW(e400, 10n, 500n, 10n, 7876n, 200n, wm500) === -1n)),
    al_bool((xaAirRaEvictOneW(e400, 10n, 500n, 10n, 2000n, 200n, wm300) === -1n))
  ];
}

