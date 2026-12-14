// [Alien pure view (ts) | 229 fns, 0 structs | 0 effectful]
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
function al_map_fold(fn: any, init: any, m: any): any { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** List of integer basic-block IDs (e.g., RPO orderings and CFG successor lists). */
export type XaAirOptIntList = readonly bigint[];

/** List of SSA variable names used across DCE and fact-propagation passes. */
export type XaAirOptStrList = readonly string[];

/** SSA variable live use-count map (`vname -> refcount`) for backward DCE. */
export type XaAirOptUseMap = ReadonlyMap<string, bigint>;

/** String/SSA-name membership set used by persistent-LCA join intersections. */
export type XaAirOptStrSet = ReadonlyMap<string, boolean>;

/** Basic-block ID membership set used by RPO and CFG reachability traversals. */
export type XaAirOptIntSet = ReadonlyMap<bigint, boolean>;

/** String-to-string lookup map alias for optimizer metadata passes. */
export type XaAirOptStrMap = ReadonlyMap<string, string>;

/**
 * Wraps an integer modulo 2^61 into the signed 61-bit fixnum range [-2^60, 2^60-1].
 * Used by AIR-H constant folding to preserve wrapping h.fx.* arithmetic semantics.
 */
export function xaAirOptFxWrap(n: unknown): bigint {
  if (al_truthy(xaAirLFixnumFits(n))) {
    return n;
  } else {
    const m = 2305843009213693952n;
    const r = al_mod(n, m);
    if ((r >= 1152921504606846976n)) {
      return (r - m);
    } else {
      return r;
    }
  }
}

/** Tail-recursive helper searching for an exact power-of-two exponent in 1..60, or -1. */
export function xaAirOptPow2ExpLoop(n: unknown, p: unknown, k: bigint): bigint {
  if ((k > 60n)) {
    return -1n;
  } else if ((n === p)) {
    return k;
  } else if ((n < p)) {
    return -1n;
  } else {
    return xaAirOptPow2ExpLoop(n, (p * 2n), al_wrap((k + 1n)));
  }
}

/**
 * Returns the base-2 exponent for exact powers of two up to 2^60, or -1 otherwise.
 * Used by AIR-L strength reduction to lower constant l.mul into l.shl.
 */
export function xaAirOptPow2Exp(n: unknown): bigint {
  if (((!numberp(n)) || (n < 2n))) {
    return -1n;
  } else {
    return xaAirOptPow2ExpLoop(n, 2n, 1n);
  }
}

/** Computes 2^k via tail-recursive doubling for AIR-L constant left-shift folding. */
export function xaAirOptPow2Val(k: bigint, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaAirOptPow2Val(al_wrap((k - 1n)), (acc * 2n));
  }
}

/**
 * Unsigned 64-bit less-than comparison on signed two's-complement integers.
 * Used to constant-fold AIR-L unsigned comparisons (l.ult/l.ule/l.ugt/l.uge).
 */
export function xaAirOptU64Lt(a: unknown, b: unknown): boolean {
  if (((a >= 0n) && (b < 0n))) {
    return true;
  } else if (((a < 0n) && (b >= 0n))) {
    return null;
  } else {
    return al_bool((a < b));
  }
}

/** Structural (equal) membership check over a list for fact deduplication and CFG queries. */
export function xaAirOptListHasEqP(xs: readonly unknown[], item: unknown): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), item)) {
    return true;
  } else {
    return xaAirOptListHasEqP(tail(xs), item);
  }
}

/** Inserts a non-nil fact into a deduplicated fact list, leaving duplicates unchanged. */
export function xaAirOptFactsAdd(facts: readonly unknown[], f: unknown): readonly unknown[] {
  if ((f === null)) {
    return facts;
  } else if (al_truthy(xaAirOptListHasEqP(facts, f))) {
    return facts;
  } else {
    return cons(f, facts);
  }
}

/** Unions two fact lists into a single deduplicated fact list. */
export function xaAirOptFactsMerge(base: readonly unknown[], extra: readonly unknown[]): readonly unknown[] {
  if ((extra === null)) {
    return base;
  } else {
    return xaAirOptFactsMerge(xaAirOptFactsAdd(base, head(extra)), tail(extra));
  }
}

/** Tail-recursive filter removing attribute or fact entries matching a key (bare or pair). */
export function xaAirOptAttrsDelLoop(attrs: readonly unknown[], key: string, acc: readonly unknown[]): readonly unknown[] {
  if ((attrs === null)) {
    return reverse(acc);
  } else {
    const it = head(attrs);
    if (al_truthy((
      pairp(it)
        ? (
          al_equal(al_str(head(it)), key)
            ? true
            : (
              (al_len(key) > 0n)
                ? (
                  al_truthy((() => {
                    const c = al_at(key, 0n);
                    return (al_bool((c === 40n)) || al_bool((c === 39n)));
                  })())
                    ? al_equal(al_str(it), key)
                    : null
                )
                : null
            )
        )
        : al_equal(al_str(it), key)
    ))) {
      return xaAirOptAttrsDelLoop(tail(attrs), key, acc);
    } else {
      return xaAirOptAttrsDelLoop(tail(attrs), key, cons(it, acc));
    }
  }
}

/** Replaces or prepends a (key val) entry in an attribute list, dropping any prior binding. */
export function xaAirOptAttrsSet(attrs: readonly unknown[], key: string, val: unknown): readonly unknown[] {
  return cons([key, val], xaAirOptAttrsDelLoop(attrs, key, null));
}

/** Deletes all entries matching a key from an instruction or block attribute list. */
export function xaAirOptAttrsDel(attrs: readonly unknown[], key: string): readonly unknown[] {
  return xaAirOptAttrsDelLoop(attrs, key, null);
}

/**
 * Persistent-LCA fact-map: (vec hamt log depth)
 * log node: (vec key hamt-at-node prev-log) or nil when depth == 0.
 * Strictly monotonic updates allow O(|delta1| + |delta2|) exact join-point intersection.
 */
export function xaAirOptFmapEmpty(): readonly unknown[] {
  return [new Map(), null, 0n];
}

/** Looks up the proven fact list recorded for an SSA value name in a fact-map. */
export function xaAirOptFmapGet(fm: readonly unknown[], vn: string): readonly unknown[] {
  return ((al_vec_ref(fm, 0n)).get(vn) ?? null);
}

/** Stores a non-empty fact list in a fact-map while maintaining deterministic key order. */
export function xaAirOptFmapPut(fm: readonly unknown[], vn: string, flist: readonly unknown[]): readonly unknown[] {
  if ((flist === null)) {
    return fm;
  } else {
    const m = al_vec_ref(fm, 0n);
    const nm = mapPut(m, vn, flist);
    const nlog = [vn, nm, al_vec_ref(fm, 1n)];
    return [nm, nlog, al_wrap((al_vec_ref(fm, 2n) + 1n))];
  }
}

/** Records a non-empty fact list for an SSA value only if no entry already exists. */
export function xaAirOptFmapPutOnce(fm: readonly unknown[], vn: string, flist: readonly unknown[]): readonly unknown[] {
  if (((flist === null) || (al_vec_ref(fm, 0n)).has(vn))) {
    return fm;
  } else {
    return xaAirOptFmapPut(fm, vn, flist);
  }
}

/** Adds a single fact to an SSA value's entry in a fact-map without introducing duplicates. */
export function xaAirOptFmapAdd(fm: readonly unknown[], vn: unknown, f: unknown): readonly unknown[] {
  if (((vn === null) || (f === null))) {
    return fm;
  } else {
    const cur = xaAirOptFmapGet(fm, vn);
    const nfl = xaAirOptFactsAdd(cur, f);
    if (al_eq(nfl, cur)) {
      return fm;
    } else {
      return xaAirOptFmapPut(fm, vn, nfl);
    }
  }
}

/** Merges every fact from a list into an SSA value's entry in a fact-map. */
export function xaAirOptFmapAddList(fm: readonly unknown[], vn: unknown, flist: readonly unknown[]): readonly unknown[] {
  if ((flist === null)) {
    return fm;
  } else {
    return xaAirOptFmapAddList(xaAirOptFmapAdd(fm, vn, head(flist)), vn, tail(flist));
  }
}

/** Computes the set intersection of two fact lists for conservative CFG join-point merging. */
export function xaAirOptFactsInterLoop(fl1: readonly unknown[], fl2: readonly unknown[], acc: readonly unknown[]): readonly unknown[] {
  if ((fl1 === null)) {
    return reverse(acc);
  } else {
    const f = head(fl1);
    if (al_truthy(xaAirOptListHasEqP(fl2, f))) {
      return xaAirOptFactsInterLoop(tail(fl1), fl2, cons(f, acc));
    } else {
      return xaAirOptFactsInterLoop(tail(fl1), fl2, acc);
    }
  }
}

/**
 * Walks keys in deterministic order to intersect fact lists common to both predecessor maps.
 * Intersects two fact maps via unordered `map-fold` over `m1` (key-disjoint, order-independent).
 */
// local
function xaAirOptFmapInterFold(m1: ReadonlyMap<unknown, unknown>, m2: ReadonlyMap<unknown, unknown>): readonly unknown[] {
  return al_map_fold(((acc, vn, fl1) => {
    const fl2 = (m2.get(vn) ?? null);
    if (((fl1 === null) || (fl2 === null))) {
      return acc;
    } else {
      const common = xaAirOptFactsInterLoop(fl1, fl2, null);
      if ((common === null)) {
        return acc;
      } else {
        return xaAirOptFmapPut(acc, vn, common);
      }
    }
  }), xaAirOptFmapEmpty(), m1);
}

/**
 * Walk two persistent update logs down to their lowest common ancestor (bounded step cap), collecting `l2` keys in a
 * plain list to avoid HAMT allocations on ancestor or tiny-delta joins.
 */
export function xaAirOptLcaWalk(l1: unknown, d1: bigint, l2: unknown, d2: bigint, k1s: XaAirOptStrList, k2s: XaAirOptStrList, steps: bigint): readonly unknown[] {
  if (al_eq(l1, l2)) {
    return [true, l1, d1, k1s, k2s];
  } else if ((steps >= 512n)) {
    return [null, null, 0n, null, null];
  } else if ((d1 > d2)) {
    return xaAirOptLcaWalk(al_vec_ref(l1, 2n), al_wrap((d1 - 1n)), l2, d2, cons(al_vec_ref(l1, 0n), k1s), k2s, al_wrap((steps + 1n)));
  } else if ((d2 > d1)) {
    return xaAirOptLcaWalk(l1, d1, al_vec_ref(l2, 2n), al_wrap((d2 - 1n)), k1s, cons(al_vec_ref(l2, 0n), k2s), al_wrap((steps + 1n)));
  } else {
    return xaAirOptLcaWalk(al_vec_ref(l1, 2n), al_wrap((d1 - 1n)), al_vec_ref(l2, 2n), al_wrap((d2 - 1n)), cons(al_vec_ref(l1, 0n), k1s), cons(al_vec_ref(l2, 0n), k2s), al_wrap((steps + 1n)));
  }
}

/** Linear membership test for tiny LCA delta lists (<= 4 keys), avoiding map allocation on common if/else joins. */
// local
function xaAirOptLcaMemP(k: string, xs: unknown): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), k)) {
    return true;
  } else {
    return xaAirOptLcaMemP(k, tail(xs));
  }
}

/** Builds a `!map` membership set from `xs` in place when an LCA delta list exceeds the linear scan threshold. */
// local
/** @unique acc: !map, -> !map */
function xaAirOptLcaToSet(xs: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirOptLcaToSet(tail(xs), mapPut(acc, head(xs), true));
  }
}

/** Returns `k2s` unchanged for <= 4 keys (linear scan), else a `!map` set for O(1) lookup. */
// local
function xaAirOptLcaK2(k2s: unknown): unknown {
  const t1 = (pairp(k2s) ? tail(k2s) : null);
  const t2 = (pairp(t1) ? tail(t1) : null);
  const t3 = (pairp(t2) ? tail(t2) : null);
  const t4 = (pairp(t3) ? tail(t3) : null);
  if ((t4 === null)) {
    return k2s;
  } else {
    return xaAirOptLcaToSet(k2s, new Map());
  }
}

/** Membership test against either a tiny delta list or a hash set produced by `xa-air-opt-lca-k2`. */
// local
function xaAirOptLcaHasP(k: string, k2: unknown): boolean {
  if (mapp(k2)) {
    return al_bool(k2.has(k));
  } else {
    return xaAirOptLcaMemP(k, k2);
  }
}

/** Intersects only the delta keys modified since the LCA of two persistent fact-maps. */
/** @unique seen: !map */
export function xaAirOptFmapInterDelta(k1s: XaAirOptStrList, k2: unknown, seen: ReadonlyMap<unknown, unknown>, m1: ReadonlyMap<unknown, unknown>, m2: ReadonlyMap<unknown, unknown>, acc: readonly unknown[]): readonly unknown[] {
  if ((k1s === null)) {
    return acc;
  } else {
    const vn = head(k1s);
    if (((!(al_truthy(xaAirOptLcaHasP(vn, k2)))) || seen.has(vn))) {
      return xaAirOptFmapInterDelta(tail(k1s), k2, seen, m1, m2, acc);
    } else {
      const fl1 = (m1.get(vn) ?? null);
      const fl2 = (m2.get(vn) ?? null);
      if (((fl1 === null) || (fl2 === null))) {
        return xaAirOptFmapInterDelta(tail(k1s), k2, mapPut(seen, vn, true), m1, m2, acc);
      } else {
        const common = xaAirOptFactsInterLoop(fl1, fl2, null);
        const cur = xaAirOptFmapGet(acc, vn);
        if (((common === null) || al_equal(common, cur))) {
          return xaAirOptFmapInterDelta(tail(k1s), k2, mapPut(seen, vn, true), m1, m2, acc);
        } else {
          return xaAirOptFmapInterDelta(tail(k1s), k2, mapPut(seen, vn, true), m1, m2, xaAirOptFmapPut(acc, vn, common));
        }
      }
    }
  }
}

/** Fallback cap only when two maps share no common ancestor within 512 log steps. */
export function xaAirOptJoinLimit(): bigint {
  return 1536n;
}

/** Intersects two predecessor fact-maps at a CFG join, dropping all facts above xa-air-opt-join-limit. */
export function xaAirOptFmapInter(fm1: readonly unknown[], fm2: readonly unknown[]): readonly unknown[] {
  if (al_eq(fm1, fm2)) {
    return fm1;
  } else {
    const d1 = al_vec_ref(fm1, 2n);
    const d2 = al_vec_ref(fm2, 2n);
    if (((d1 === 0n) || (d2 === 0n))) {
      return xaAirOptFmapEmpty();
    } else {
      const m1 = al_vec_ref(fm1, 0n);
      const m2 = al_vec_ref(fm2, 0n);
      if (al_eq(m1, m2)) {
        return fm1;
      } else {
        const lca = xaAirOptLcaWalk(al_vec_ref(fm1, 1n), d1, al_vec_ref(fm2, 1n), d2, null, null, 0n);
        if (al_truthy(nth(0n, lca))) {
          const blog = nth(1n, lca);
          const bd = nth(2n, lca);
          const k1s = nth(3n, lca);
          const k2s = nth(4n, lca);
          if (((k1s === null) && al_eq(blog, al_vec_ref(fm1, 1n)))) {
            return fm1;
          } else if (((k2s === null) && al_eq(blog, al_vec_ref(fm2, 1n)))) {
            return fm2;
          } else if (((k1s === null) || (k2s === null))) {
            if ((blog === null)) {
              return xaAirOptFmapEmpty();
            } else {
              return [al_vec_ref(blog, 1n), blog, bd];
            }
          } else if ((tail(k1s) === null)) {
            const k = head(k1s);
            const base = ((blog === null) ? xaAirOptFmapEmpty() : [al_vec_ref(blog, 1n), blog, bd]);
            if (al_truthy(xaAirOptLcaMemP(k, k2s))) {
              const fl1 = (m1.get(k) ?? null);
              const fl2 = (m2.get(k) ?? null);
              if (((fl1 === null) || (fl2 === null))) {
                return base;
              } else {
                const common = xaAirOptFactsInterLoop(fl1, fl2, null);
                if (((common === null) || al_equal(common, xaAirOptFmapGet(base, k)))) {
                  return base;
                } else {
                  return xaAirOptFmapPut(base, k, common);
                }
              }
            } else {
              return base;
            }
          } else {
            return xaAirOptFmapInterDelta(k1s, xaAirOptLcaK2(k2s), new Map(), m1, m2, ((blog === null) ? xaAirOptFmapEmpty() : [al_vec_ref(blog, 1n), blog, bd]));
          }
        } else {
          const n1 = al_len(m1);
          const n2 = al_len(m2);
          if (((n1 > xaAirOptJoinLimit()) || (n2 > xaAirOptJoinLimit()))) {
            return xaAirOptFmapEmpty();
          } else if ((n1 <= n2)) {
            return xaAirOptFmapInterFold(m1, m2);
          } else {
            return xaAirOptFmapInterFold(m2, m1);
          }
        }
      }
    }
  }
}

/** Persistent-LCA scalar map (for cint-m / shr1-m SSA metadata) */
export function xaAirOptPmapEmpty(): readonly unknown[] {
  return [new Map(), null, 0n];
}

/** Looks up a key in a persistent-LCA scalar map, returning `(t . val)` or `nil`. */
export function xaAirOptPmapGet(pm: readonly unknown[], k: string): unknown {
  return xaSbGet(k, al_vec_ref(pm, 0n));
}

/** Tests whether a key is bound in a persistent-LCA scalar map. */
export function xaAirOptPmapHasP(pm: readonly unknown[], k: string): boolean {
  return al_bool((al_vec_ref(pm, 0n)).has(k));
}

/** Inserts a key-value entry into a persistent-LCA scalar map if absent, recording a log node. */
export function xaAirOptPmapPut(pm: readonly unknown[], k: string, v: unknown): readonly unknown[] {
  if ((al_vec_ref(pm, 0n)).has(k)) {
    return pm;
  } else {
    return xaAirOptPmapAdd(pm, k, v);
  }
}

/** Extends a persistent scalar map when the caller already proved the key absent. */
export function xaAirOptPmapAdd(pm: readonly unknown[], k: string, v: unknown): readonly unknown[] {
  const nm = mapPut(al_vec_ref(pm, 0n), k, v);
  const nlog = [k, nm, al_vec_ref(pm, 1n)];
  return [nm, nlog, al_wrap((al_vec_ref(pm, 2n) + 1n))];
}

/** Intersects delta keys modified since the LCA of two persistent scalar maps. */
/** @unique seen: !map */
export function xaAirOptPmapInterDelta(k1s: XaAirOptStrList, k2: unknown, seen: ReadonlyMap<unknown, unknown>, m1: ReadonlyMap<unknown, unknown>, m2: ReadonlyMap<unknown, unknown>, acc: readonly unknown[]): readonly unknown[] {
  if ((k1s === null)) {
    return acc;
  } else {
    const k = head(k1s);
    if (((!(al_truthy(xaAirOptLcaHasP(k, k2)))) || seen.has(k))) {
      return xaAirOptPmapInterDelta(tail(k1s), k2, seen, m1, m2, acc);
    } else {
      const h1 = xaSbGet(k, m1);
      const h2 = xaSbGet(k, m2);
      if (((!(h1 === null)) && (!(h2 === null)) && al_equal(tail(h1), tail(h2)))) {
        return xaAirOptPmapInterDelta(tail(k1s), k2, mapPut(seen, k, true), m1, m2, xaAirOptPmapPut(acc, k, tail(h1)));
      } else {
        return xaAirOptPmapInterDelta(tail(k1s), k2, mapPut(seen, k, true), m1, m2, acc);
      }
    }
  }
}

/** Intersects two scalar maps via unordered `map-fold` over `m1` when LCA fallback triggers. */
// local
function xaAirOptPmapInterFold(m1: ReadonlyMap<unknown, unknown>, m2: ReadonlyMap<unknown, unknown>): readonly unknown[] {
  return al_map_fold(((acc, k, v1) => {
    const h2 = xaSbGet(k, m2);
    if (((!(h2 === null)) && al_equal(v1, tail(h2)))) {
      return xaAirOptPmapAdd(acc, k, v1);
    } else {
      return acc;
    }
  }), xaAirOptPmapEmpty(), m1);
}

/** Intersects two persistent-LCA scalar maps at a CFG join point. */
export function xaAirOptPmapInter(pm1: readonly unknown[], pm2: readonly unknown[]): readonly unknown[] {
  if (al_eq(pm1, pm2)) {
    return pm1;
  } else {
    const d1 = al_vec_ref(pm1, 2n);
    const d2 = al_vec_ref(pm2, 2n);
    if (((d1 === 0n) || (d2 === 0n))) {
      return xaAirOptPmapEmpty();
    } else {
      const m1 = al_vec_ref(pm1, 0n);
      const m2 = al_vec_ref(pm2, 0n);
      if (al_eq(m1, m2)) {
        return pm1;
      } else {
        const lca = xaAirOptLcaWalk(al_vec_ref(pm1, 1n), d1, al_vec_ref(pm2, 1n), d2, null, null, 0n);
        if (al_truthy(nth(0n, lca))) {
          const blog = nth(1n, lca);
          const bd = nth(2n, lca);
          const k1s = nth(3n, lca);
          const k2s = nth(4n, lca);
          if (((k1s === null) && al_eq(blog, al_vec_ref(pm1, 1n)))) {
            return pm1;
          } else if (((k2s === null) && al_eq(blog, al_vec_ref(pm2, 1n)))) {
            return pm2;
          } else if (((k1s === null) || (k2s === null))) {
            if ((blog === null)) {
              return xaAirOptPmapEmpty();
            } else {
              return [al_vec_ref(blog, 1n), blog, bd];
            }
          } else if ((tail(k1s) === null)) {
            const k = head(k1s);
            const base = ((blog === null) ? xaAirOptPmapEmpty() : [al_vec_ref(blog, 1n), blog, bd]);
            if (al_truthy(xaAirOptLcaMemP(k, k2s))) {
              const v1 = (m1.get(k) ?? null);
              if (al_equal(v1, (m2.get(k) ?? null))) {
                return xaAirOptPmapAdd(base, k, v1);
              } else {
                return base;
              }
            } else {
              return base;
            }
          } else {
            return xaAirOptPmapInterDelta(k1s, xaAirOptLcaK2(k2s), new Map(), m1, m2, ((blog === null) ? xaAirOptPmapEmpty() : [al_vec_ref(blog, 1n), blog, bd]));
          }
        } else {
          const n1 = al_len(m1);
          const n2 = al_len(m2);
          if (((n1 > xaAirOptJoinLimit()) || (n2 > xaAirOptJoinLimit()))) {
            return xaAirOptPmapEmpty();
          } else if ((n1 <= n2)) {
            return xaAirOptPmapInterFold(m1, m2);
          } else {
            return xaAirOptPmapInterFold(m2, m1);
          }
        }
      }
    }
  }
}

/**
 * Generic operand substitution (subst maps vname -> operand)
 * Transitively resolves a 'var operand through a substitution map (capped at 64 hops against cycles).
 */
export function xaAirOptSubstResolve(opnd: unknown, subst: unknown, steps: unknown): unknown {
  if (((steps >= 64n) || (!pairp(opnd)) || (!(al_eq(head(opnd), sym("var")))))) {
    return opnd;
  } else {
    const rep = (subst.get(nth(1n, opnd)) ?? null);
    if ((rep === null)) {
      return opnd;
    } else {
      return xaAirOptSubstResolve(rep, subst, al_wrap((steps + 1n)));
    }
  }
}

/** Rewrites a target's edge arguments only when an actual copy substitution is present. */
export function xaAirOptSubstBlkref(opnd: unknown, subst: unknown): unknown {
  if ((pairp(opnd) && al_eq(head(opnd), sym("blk-ref")))) {
    const args = nth(2n, opnd);
    const nargs = xaAirOptSubstOpsIfChanged(args, args, subst);
    if (al_eq(args, nargs)) {
      return opnd;
    } else {
      return [sym("blk-ref"), nth(1n, opnd), nargs];
    }
  } else {
    return opnd;
  }
}

/** Rewrites a single operand ('var, 'blk-ref, or 'sw-arm) through a value-substitution map. */
export function xaAirOptSubstOp(opnd: unknown, subst: unknown): unknown {
  if ((!pairp(opnd))) {
    return opnd;
  } else {
    const tag = head(opnd);
    if (al_eq(tag, sym("var"))) {
      return xaAirOptSubstResolve(opnd, subst, 0n);
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaAirOptSubstBlkref(opnd, subst);
    } else if (al_eq(tag, sym("sw-arm"))) {
      const r0 = xaAirOptSubstBlkref(nth(2n, opnd), subst);
      if (al_eq(r0, nth(2n, opnd))) {
        return opnd;
      } else {
        return [sym("sw-arm"), nth(1n, opnd), r0];
      }
    } else {
      return opnd;
    }
  }
}

/** Copies the known-unchanged prefix onto a reversed operand accumulator without looking up any substitutions. */
// local
function xaAirOptSubstOpsPrefixRev(ops: unknown, until: unknown, acc: unknown): unknown {
  if (al_eq(ops, until)) {
    return acc;
  } else {
    return xaAirOptSubstOpsPrefixRev(tail(ops), until, cons(head(ops), acc));
  }
}

/** Reuses unchanged operands, copying the prefix only at the first replacement. */
// local
function xaAirOptSubstOpsIfChanged(ops: unknown, orig: unknown, subst: unknown): unknown {
  if ((ops === null)) {
    return orig;
  } else {
    const op = head(ops);
    const next = xaAirOptSubstOp(op, subst);
    if (al_eq(op, next)) {
      return xaAirOptSubstOpsIfChanged(tail(ops), orig, subst);
    } else {
      return xaAirOptSubstOps(tail(ops), subst, cons(next, xaAirOptSubstOpsPrefixRev(orig, ops, null)));
    }
  }
}

/** Applies operand substitution across an instruction or terminator operand list in order. */
export function xaAirOptSubstOps(ops: unknown, subst: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    return xaAirOptSubstOps(tail(ops), subst, cons(xaAirOptSubstOp(head(ops), subst), acc));
  }
}

/** True when any `(C P)` term of a `len-lin` fact references a variable in `subst`. */
// local
function xaAirOptSubstLlNeedP(terms: unknown, subst: unknown): unknown {
  if ((terms === null)) {
    return null;
  } else if ((pairp(head(terms)) && pairp(tail(head(terms))) && subst.has(nth(1n, head(terms))))) {
    return true;
  } else {
    return xaAirOptSubstLlNeedP(tail(terms), subst);
  }
}

/** Rewrite `(C P)` terms of a `len-lin` fact through `subst`, returning `'drop` if any peer folds to a non-var. */
// local
function xaAirOptSubstLlTerms(terms: unknown, subst: unknown, acc: unknown): unknown {
  if ((terms === null)) {
    return reverse(acc);
  } else {
    const tm = head(terms);
    const p = nth(1n, tm);
    const rep = (subst.has(p) ? xaAirOptSubstResolve([sym("var"), p], subst, 0n) : [sym("var"), p]);
    if ((pairp(rep) && al_eq(head(rep), sym("var")))) {
      return xaAirOptSubstLlTerms(tail(terms), subst, cons([nth(0n, tm), head(tail(rep))], acc));
    } else {
      return sym("drop");
    }
  }
}

/** Checks whether any fact in a list is a `len-of` or `len-lin` referencing a variable in subst. */
export function xaAirOptSubstFactsNeedP(facts: unknown, subst: unknown): unknown {
  if ((facts === null)) {
    return null;
  } else if ((pairp(head(facts)) &&
    al_equal(head(head(facts)), "len-of") &&
    pairp(tail(head(facts))) &&
    subst.has(nth(1n, head(facts))))) {
    return true;
  } else if ((pairp(head(facts)) &&
    al_equal(head(head(facts)), "len-lin") &&
    pairp(tail(head(facts))) &&
    al_truthy(xaAirOptSubstLlNeedP(tail(tail(head(facts))), subst)))) {
    return true;
  } else {
    return xaAirOptSubstFactsNeedP(tail(facts), subst);
  }
}

/** Rewrites `len-of` and `len-lin` peer references inside a fact list through subst (dropping non-var rewrites). */
export function xaAirOptSubstFacts(facts: unknown, subst: unknown, acc: unknown): unknown {
  if ((facts === null)) {
    return reverse(acc);
  } else {
    const f = head(facts);
    if ((pairp(f) && al_equal(head(f), "len-of") && pairp(tail(f)) && subst.has(nth(1n, f)))) {
      const rep = xaAirOptSubstResolve([sym("var"), nth(1n, f)], subst, 0n);
      return xaAirOptSubstFacts(tail(facts), subst, ((pairp(rep) && al_eq(head(rep), sym("var"))) ? cons(["len-of", head(tail(rep))], acc) : acc));
    } else if ((pairp(f) &&
      al_equal(head(f), "len-lin") &&
      pairp(tail(f)) &&
      al_truthy(xaAirOptSubstLlNeedP(tail(tail(f)), subst)))) {
      const nts = xaAirOptSubstLlTerms(tail(tail(f)), subst, null);
      return xaAirOptSubstFacts(tail(facts), subst, (al_eq(nts, sym("drop")) ? acc : cons(cons("len-lin", cons(nth(1n, f), nts)), acc)));
    } else {
      return xaAirOptSubstFacts(tail(facts), subst, cons(f, acc));
    }
  }
}

/**
 * Rewrites an instruction's operands and ("len-of" v) facts via a substitution map, keeping h.refine's first arg a 'var
 * so verifier invariants hold when a refined value folds to a constant.
 */
export function xaAirOptSubstInst(ins: unknown, subst: unknown): unknown {
  if ((al_len(subst) === 0n)) {
    return ins;
  } else {
    const args = xaAirInstArgs(ins);
    const facts = xaAirInstFacts(ins);
    const nargs = xaAirOptSubstOpsIfChanged(args, args, subst);
    const nfacts = (
      (pairp(facts) && al_truthy(xaAirOptSubstFactsNeedP(facts, subst)))
        ? xaAirOptSubstFacts(facts, subst, null)
        : facts
    );
    if ((al_eq(nargs, args) && al_eq(nfacts, facts))) {
      return ins;
    } else {
      const op = xaAirInstOp(ins);
      const keptArgs = (
        ((!(al_eq(args, nargs))) &&
          pairp(nargs) &&
          (al_equal(op, "h.refine") || al_eq(op, sym("h.refine"))) &&
          (!(al_eq(xaAirVOpTag(head(nargs)), sym("var")))))
          ? cons(head(args), tail(nargs))
          : nargs
      );
      return xaAirMkInst(xaAirInstDsts(ins), op, keptArgs, nfacts, xaAirInstSrc(ins), xaAirInstAttrs(ins));
    }
  }
}

/** Applies operand substitution to every instruction in a block's instruction vector. */
export function xaAirOptSubstInstsLoop(insts: unknown, i: unknown, n: unknown, subst: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirOptSubstInstsLoop(insts, al_wrap((i + 1n)), n, subst, cons(xaAirOptSubstInst(al_vec_ref(insts, i), subst), acc));
  }
}

/** Applies operand substitution to all operands and block-reference args of a block terminator. */
export function xaAirOptSubstTerm(term: unknown, subst: unknown): unknown {
  if (((term === null) || (al_len(subst) === 0n))) {
    return term;
  } else {
    const args = xaAirTermArgs(term);
    const nargs = xaAirOptSubstOpsIfChanged(args, args, subst);
    if (al_eq(nargs, args)) {
      return term;
    } else {
      return xaAirMkTerm(xaAirTermOp(term), nargs, xaAirTermSrc(term), xaAirTermAttrs(term));
    }
  }
}

/** Reuses unchanged instruction vectors without re-analyzing the unchanged prefix when an edit is found. */
export function xaAirOptSubstInstsIfChanged(insts: readonly unknown[], i: bigint, n: bigint, subst: unknown): unknown {
  if ((i >= n)) {
    return insts;
  } else {
    const ins = al_vec_ref(insts, i);
    const next = xaAirOptSubstInst(ins, subst);
    if (al_eq(ins, next)) {
      return xaAirOptSubstInstsIfChanged(insts, al_wrap((i + 1n)), n, subst);
    } else {
      return xaAirOptSubstInstsLoop(insts, al_wrap((i + 1n)), n, subst, cons(next, xaAirOptGvnPrefix(insts, 0n, i, null)));
    }
  }
}

/** True when some block parameter carries a `len-of` fact naming a substituted value. */
export function xaAirOptSubstParamsNeedP(ps: unknown, subst: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if ((pairp(head(ps)) &&
    pairp(tail(head(ps))) &&
    pairp(tail(tail(head(ps)))) &&
    al_truthy(xaAirOptSubstFactsNeedP(nth(2n, head(ps)), subst)))) {
    return true;
  } else {
    return xaAirOptSubstParamsNeedP(tail(ps), subst);
  }
}

/**
 * Block parameters with their `len-of` facts rewritten through subst (the same list when none needs it), so an
 * eliminated or renamed referent never leaves a dangling parameter fact.
 */
export function xaAirOptSubstParams(ps: unknown, subst: unknown): unknown {
  if ((!(al_truthy(xaAirOptSubstParamsNeedP(ps, subst))))) {
    return ps;
  } else {
    return xaAirOptSubstParamsLoop(ps, subst, null);
  }
}

/** Tail-recursive list loop backing xa-air-opt-subst-params. */
export function xaAirOptSubstParamsLoop(ps: unknown, subst: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaAirOptSubstParamsLoop(tail(ps), subst, cons(
      (
        (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p))))
          ? [nth(0n, p), nth(1n, p), xaAirOptSubstFacts(nth(2n, p), subst, null)]
          : p
      ),
      acc
    ));
  }
}

/**
 * Finalizes deferred copy/elision substitutions across every instruction, terminator and block-parameter `len-of`
 * fact in a block vector.
 */
export function xaAirOptApplySubstBlks(blocks: unknown, b: unknown, nb: unknown, subst: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const ninsts = xaAirOptSubstInstsIfChanged(insts, 0n, al_len(insts), subst);
    const nterm = xaAirOptSubstTerm(term, subst);
    const params = xaAirBlkParams(blk);
    const nparams = xaAirOptSubstParams(params, subst);
    const nblk = (
      (al_eq(ninsts, insts) && al_eq(nterm, term) && al_eq(nparams, params))
        ? blk
        : xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), nparams, ninsts, nterm, xaAirBlkAttrs(blk))
    );
    return xaAirOptApplySubstBlks(blocks, al_wrap((b + 1n)), nb, subst, cons(nblk, acc));
  }
}

/** Copies all entries of `src` (key list `ks`) into a fresh unique `!map` `dst`. */
/** @unique dst: !map, -> !map */
export function xaAirCopyToUmap(ks: unknown, src: unknown, dst: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ks === null)) {
    return dst;
  } else {
    return xaAirCopyToUmap(tail(ks), src, mapPut(dst, head(ks), (src.get(head(ks)) ?? null)));
  }
}

/**
 * Unified in-place `!map` builder for `xa-air-opt-rebuild-blks-loop` and `xa-air-opt-rebuild-vt-loop` (`full-p`:
 * renumber blocks + build `blkidx`, else check `bid == b` and return `(valtbl valord)` or `nil`).
 */
// local
/** @unique valtbl: !map, blkidx: !map */
function xaAirOptRebuildU(blocks: readonly unknown[], b: bigint, nb: bigint, fullP: unknown, blkAcc: unknown, bparams: unknown, curB: bigint, insts: unknown, i: bigint, ni: bigint, dsts: unknown, iop: unknown, ifacts: unknown, valtbl: ReadonlyMap<unknown, unknown>, valordRev: unknown, vid: bigint, blkidx: ReadonlyMap<unknown, unknown>): unknown {
  if (pairp(dsts)) {
    const d = head(dsts);
    return xaAirOptRebuildU(blocks, b, nb, fullP, blkAcc, null, curB, insts, i, ni, tail(dsts), iop, ifacts, mapPut(valtbl, head(d), [vid, head(tail(d)), ifacts, curB, al_wrap((i - 1n)), iop]), cons(head(d), valordRev), al_wrap((vid + 1n)), blkidx);
  } else if (pairp(bparams)) {
    const p = head(bparams);
    return xaAirOptRebuildU(blocks, b, nb, fullP, blkAcc, tail(bparams), curB, insts, i, ni, null, null, null, mapPut(valtbl, head(p), [vid, head(tail(p)), nth(2n, p), curB, -1n, "param"]), cons(head(p), valordRev), al_wrap((vid + 1n)), blkidx);
  } else if ((i < ni)) {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    if ((ds === null)) {
      return xaAirOptRebuildU(blocks, b, nb, fullP, blkAcc, null, curB, insts, al_wrap((i + 1n)), ni, null, null, null, valtbl, valordRev, vid, blkidx);
    } else {
      const op = xaAirInstOp(ins);
      const facts = xaAirInstFacts(ins);
      const d0 = head(ds);
      if ((tail(ds) === null)) {
        return xaAirOptRebuildU(blocks, b, nb, fullP, blkAcc, null, curB, insts, al_wrap((i + 1n)), ni, null, null, null, mapPut(valtbl, head(d0), [vid, head(tail(d0)), facts, curB, i, op]), cons(head(d0), valordRev), al_wrap((vid + 1n)), blkidx);
      } else {
        return xaAirOptRebuildU(blocks, b, nb, fullP, blkAcc, null, curB, insts, al_wrap((i + 1n)), ni, ds, op, facts, valtbl, valordRev, vid, blkidx);
      }
    }
  } else if ((b >= nb)) {
    if (al_truthy(fullP)) {
      return [xaAirListToVec(reverse(blkAcc)), valtbl, reverse(valordRev), blkidx];
    } else {
      return [valtbl, reverse(valordRev)];
    }
  } else {
    const blk0 = al_vec_ref(blocks, b);
    const bid = xaAirBlkId(blk0);
    if (((!al_truthy(fullP)) && (!(al_equal(bid, b))))) {
      return null;
    } else {
      const bname = xaAirBlkName(blk0);
      const bps = xaAirBlkParams(blk0);
      const is = xaAirBlkInsts(blk0);
      const nblk = (
        ((!al_truthy(fullP)) || (bid === b))
          ? blk0
          : xaAirMkBlk(b, bname, bps, is, xaAirBlkTerm(blk0), xaAirBlkAttrs(blk0))
      );
      return xaAirOptRebuildU(blocks, al_wrap((b + 1n)), nb, fullP, (al_truthy(fullP) ? cons(nblk, blkAcc) : null), bps, b, is, 0n, al_len(is), null, null, null, valtbl, valordRev, vid, (al_truthy(fullP) ? mapPut(blkidx, bname, b) : blkidx));
    }
  }
}

/** Renumbers blocks contiguously from 0 while rebuilding blkidx, valtbl, and valord. */
export function xaAirOptRebuildBlksLoop(blocks: unknown, b: unknown, nb: unknown, blkAcc: unknown, valtbl: unknown, valordRev: unknown, vid: unknown, blkidx: unknown): unknown {
  return xaAirOptRebuildU(blocks, b, nb, true, blkAcc, null, b, null, 0n, 0n, null, null, null, ((al_len(valtbl) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(valtbl), valtbl, new Map())), valordRev, vid, ((al_len(blkidx) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(blkidx), blkidx, new Map())));
}

/** Reconstructs an AIR function record with fresh valtbl, valord, and blkidx after IR rewrites. */
export function xaAirOptRebuildFn(fn: unknown, blocks: unknown): unknown {
  const bi = xaAirOptRebuildU(blocks, 0n, al_len(blocks), true, null, null, 0n, null, 0n, 0n, null, null, null, new Map(), null, 0n, new Map());
  return xaAirMkFn(
    xaAirFnName(fn),
    xaAirFnParams(fn),
    xaAirFnRets(fn),
    xaAirFnEffects(fn),
    xaAirFnCaps(fn),
    nth(0n, bi),
    nth(1n, bi),
    nth(2n, bi),
    nth(3n, bi),
    xaAirFnAttrs(fn)
  );
}

/**
 * The valtbl and valord walk of xa-air-opt-rebuild-blks-loop for blocks already numbered by position; returns
 * `(valtbl valord)`, or nil as soon as a block's id differs from its index.
 */
export function xaAirOptRebuildVtLoop(blocks: unknown, b: bigint, nb: bigint, valtbl: unknown, valordRev: unknown, vid: bigint): unknown {
  return xaAirOptRebuildU(blocks, b, nb, null, null, null, b, null, 0n, 0n, null, null, null, ((al_len(valtbl) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(valtbl), valtbl, new Map())), valordRev, vid, new Map());
}

/**
 * xa-air-opt-rebuild-fn for blocks whose `blkidx` (name -> index) is already known, as after pruning: rebuilds only
 * valtbl and valord, falling back to the full rebuild when a block id does not match its position.
 */
export function xaAirOptRebuildFnBi(fn: unknown, blocks: unknown, blkidx: unknown): unknown {
  const vr = xaAirOptRebuildU(blocks, 0n, al_len(blocks), null, null, null, 0n, null, 0n, 0n, null, null, null, new Map(), null, 0n, new Map());
  if ((vr === null)) {
    return xaAirOptRebuildFn(fn, blocks);
  } else {
    return xaAirMkFn(
      xaAirFnName(fn),
      xaAirFnParams(fn),
      xaAirFnRets(fn),
      xaAirFnEffects(fn),
      xaAirFnCaps(fn),
      blocks,
      nth(0n, vr),
      nth(1n, vr),
      blkidx,
      xaAirFnAttrs(fn)
    );
  }
}

/**
 * Fast RPO-only CFG helper (skips preds, in-edges, htargets, and idom)
 * Fast fixnum membership check over a short list of block IDs.
 */
export function xaAirOptIntInListP(x: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((head(xs) === x)) {
    return true;
  } else {
    return xaAirOptIntInListP(x, tail(xs));
  }
}

/** Populates a hash set from a list of block IDs when a block exceeds the linear dedup threshold. */
export function xaAirOptIntsToMap(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    return xaAirOptIntsToMap(tail(xs), mapPut(m, head(xs), true));
  }
}

/** Scans terminator or h.catch.enter operands for blk-ref and sw-arm targets, deduplicating in first-seen order. */
export function xaAirOptBlkSuccsArgs(args: unknown, blkidx: unknown, acc: unknown, seen: unknown, cnt: unknown): unknown {
  if ((args === null)) {
    return [acc, seen, cnt];
  } else {
    const a = head(args);
    const tag = (pairp(a) ? head(a) : null);
    const bid = (al_eq(tag, sym("blk-ref")) ? (blkidx.get(nth(1n, a)) ?? null) : (al_eq(tag, sym("sw-arm")) ? (() => {
      const bref = nth(2n, a);
      if ((pairp(bref) && al_eq(head(bref), sym("blk-ref")))) {
        return (blkidx.get(nth(1n, bref)) ?? null);
      } else {
        return null;
      }
    })() : null));
    if ((bid === null)) {
      return xaAirOptBlkSuccsArgs(tail(args), blkidx, acc, seen, cnt);
    } else if ((seen === null)) {
      if (al_truthy(xaAirOptIntInListP(bid, acc))) {
        return xaAirOptBlkSuccsArgs(tail(args), blkidx, acc, null, cnt);
      } else {
        const nacc = cons(bid, acc);
        const ncnt = al_wrap((cnt + 1n));
        const nseen = ((ncnt >= 8n) ? xaAirOptIntsToMap(nacc, new Map()) : null);
        return xaAirOptBlkSuccsArgs(tail(args), blkidx, nacc, nseen, ncnt);
      }
    } else if (seen.has(bid)) {
      return xaAirOptBlkSuccsArgs(tail(args), blkidx, acc, seen, cnt);
    } else {
      return xaAirOptBlkSuccsArgs(tail(args), blkidx, cons(bid, acc), mapPut(seen, bid, true), al_wrap((cnt + 1n)));
    }
  }
}

/** Scans block instructions for h.catch.enter and h.case targets without allocating per-block maps. */
export function xaAirOptBlkSuccsInsts(insts: unknown, i: unknown, n: unknown, blkidx: unknown, acc: unknown, seen: unknown, cnt: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirInstOp(ins);
    if ((al_equal(op, "h.catch.enter") ||
      al_eq(op, sym("h.catch.enter")) ||
      al_equal(op, "h.case") ||
      al_eq(op, sym("h.case")))) {
      const res = xaAirOptBlkSuccsArgs(xaAirInstArgs(ins), blkidx, acc, seen, cnt);
      return xaAirOptBlkSuccsInsts(insts, al_wrap((i + 1n)), n, blkidx, nth(0n, res), nth(1n, res), nth(2n, res));
    } else {
      return xaAirOptBlkSuccsInsts(insts, al_wrap((i + 1n)), n, blkidx, acc, seen, cnt);
    }
  }
}

/** Checks whether any instruction in insts[i..n) is an h.case body-level dispatch. */
// local
function xaAirOptInstsHasHcaseP(insts: readonly unknown[], i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return null;
  } else {
    const op = xaAirInstOp(al_vec_ref(insts, i));
    if ((al_equal(op, "h.case") || al_eq(op, sym("h.case")))) {
      return true;
    } else {
      return xaAirOptInstsHasHcaseP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Checks whether any block in `rpo` contains an h.case instruction whose arm targets must remain live. */
export function xaAirOptRpoHasHcaseP(rpo: unknown, blocks: readonly unknown[]): boolean {
  if ((rpo === null)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, head(rpo)));
    if (al_truthy(xaAirOptInstsHasHcaseP(insts, 0n, al_len(insts)))) {
      return true;
    } else {
      return xaAirOptRpoHasHcaseP(tail(rpo), blocks);
    }
  }
}

/**
 * True for a packed `f64` / `f32` vector setter routine (in place or copying): it reads only the `f64` payload of its
 * lane value (the third argument) and stores it raw.
 */
export function xaAirOptFsetRtP(rtn: unknown): unknown {
  return (
    al_equal(rtn, "rt_fbip_f64_vec_set") ||
    (
      al_equal(rtn, "rt_b_f64_vec_set") ||
      (
        al_equal(rtn, "rt_fbip_f32_vec_set") ||
        (
          al_equal(rtn, "rt_b_f32_vec_set") ||
          (al_equal(rtn, "rt_ffi_write_f64") || al_equal(rtn, "rt_ffi_write_f32"))
        )
      )
    )
  );
}

/**
 * The set `ok` of value names plus every `val` parameter of a reachable non-entry block that each reachable incoming
 * terminator edge feeds a name of the result: the greatest fixpoint over the reachable parameter graph, so a
 * loop-carried parameter fed only by itself and `ok` names joins it while unreachable blocks and dead cycles never do.
 * `bps` maps block names to parameter lists. A function with an `h.case` or `h.catch.enter` (whose targets take values
 * outside terminator edges) or a `handler` block gets `ok` unchanged.
 */
export function xaAirOptEdgeFedParams(blocks: unknown, nb: unknown, bps: unknown, ok: unknown): unknown {
  if (((nb <= 1n) ||
    al_truthy(xaAirOptEfpBailP(blocks, 0n, nb)) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) {
    return ok;
  } else {
    const rpo = xaAirOptRpoDense(blocks, xaAirOptEfpBidx(blocks, 0n, nb, new Map()), null, null);
    const cs = xaAirOptEfpCands(rpo, blocks, ok, new Map());
    if ((al_len(cs) === 0n)) {
      return ok;
    } else {
      const inc = xaAirOptEfpIncoming(rpo, blocks, bps, new Map());
      return xaAirOptEfpMerge(mapKeys(cs), xaAirOptEfpFix(mapKeys(cs), cs, inc, ok, null), ok);
    }
  }
}

/** Block-name to index map over `blocks` from `b` to `nb`. */
// local
function xaAirOptEfpBidx(blocks: unknown, b: unknown, nb: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    return xaAirOptEfpBidx(blocks, al_wrap((b + 1n)), nb, mapPut(acc, xaAirBlkName(al_vec_ref(blocks, b)), b));
  }
}

/** True when a block of `blocks` from `b` holds an `h.case` or `h.catch.enter`. */
// local
function xaAirOptEfpBailP(blocks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy((() => {
    const ins = xaAirBlkInsts(al_vec_ref(blocks, b));
    return al_or(xaAirOptInstsHasHcaseP(ins, 0n, al_len(ins)), () => xaAirOptEfpCatchP(ins, 0n));
  })())) {
    return true;
  } else {
    return xaAirOptEfpBailP(blocks, al_wrap((b + 1n)), nb);
  }
}

/** True when an instruction of `ins` from `i` is an `h.catch.enter`. */
// local
function xaAirOptEfpCatchP(ins: unknown, i: unknown): unknown {
  if ((i >= al_len(ins))) {
    return null;
  } else if (al_equal(al_str(xaAirInstOp(al_vec_ref(ins, i))), "h.catch.enter")) {
    return true;
  } else {
    return xaAirOptEfpCatchP(ins, al_wrap((i + 1n)));
  }
}

/** The `val` parameters of reachable non-entry blocks in `rpo` not in `ok`, as a set. */
// local
function xaAirOptEfpCands(rpo: unknown, blocks: unknown, ok: unknown, acc: unknown): unknown {
  if ((rpo === null)) {
    return acc;
  } else if ((head(rpo) === 0n)) {
    return xaAirOptEfpCands(tail(rpo), blocks, ok, acc);
  } else {
    return xaAirOptEfpCands(tail(rpo), blocks, ok, xaAirOptEfpCandPs(xaAirBlkParams(al_vec_ref(blocks, head(rpo))), ok, acc));
  }
}

/** xa-air-opt-efp-cands over one parameter list. */
// local
function xaAirOptEfpCandPs(ps: unknown, ok: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else if ((al_equal(al_str(nth(1n, head(ps))), "val") && (!(ok.has(nth(0n, head(ps))))))) {
    return xaAirOptEfpCandPs(tail(ps), ok, mapPut(acc, nth(0n, head(ps)), true));
  } else {
    return xaAirOptEfpCandPs(tail(ps), ok, acc);
  }
}

/** Map of each parameter to the operands the terminator edges of reachable blocks `rpo` pass it (`bps`: block parameters). */
// local
function xaAirOptEfpIncoming(rpo: unknown, blocks: unknown, bps: unknown, acc: unknown): unknown {
  if ((rpo === null)) {
    return acc;
  } else {
    const term = xaAirBlkTerm(al_vec_ref(blocks, head(rpo)));
    return xaAirOptEfpIncoming(tail(rpo), blocks, bps, ((term === null) ? acc : xaAirOptEfpOps(xaAirTermArgs(term), bps, acc)));
  }
}

/** Adds the edges of a terminator operand list `ops` (`blk-ref`, also inside `sw-arm`) to the incoming map `acc`. */
// local
function xaAirOptEfpOps(ops: unknown, bps: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const o = head(ops);
    if ((pairp(o) && al_eq(head(o), sym("blk-ref")))) {
      return xaAirOptEfpOps(tail(ops), bps, xaAirOptEfpEdge(nth(2n, o), (bps.get(nth(1n, o)) ?? null), acc));
    } else if ((pairp(o) && al_eq(head(o), sym("sw-arm")))) {
      return xaAirOptEfpOps(cons(nth(2n, o), tail(ops)), bps, acc);
    } else {
      return xaAirOptEfpOps(tail(ops), bps, acc);
    }
  }
}

/**
 * Adds each edge argument of `args` to the incoming operands of its parameter in `ps`; a parameter left without an
 * argument gets a nil operand, which no name matches.
 */
// local
function xaAirOptEfpEdge(args: unknown, ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else {
    const p = nth(0n, head(ps));
    return xaAirOptEfpEdge((pairp(args) ? tail(args) : null), tail(ps), mapPut(acc, p, cons((pairp(args) ? head(args) : null), (acc.get(p) ?? null))));
  }
}

/** True when every operand of `ops` is a variable named in `ok` or in the candidate set `cs`. */
// local
function xaAirOptEfpAllP(ops: unknown, cs: unknown, ok: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else if ((pairp(head(ops)) &&
    al_eq(head(head(ops)), sym("var")) &&
    (ok.has(nth(1n, head(ops))) || cs.has(nth(1n, head(ops)))))) {
    return xaAirOptEfpAllP(tail(ops), cs, ok);
  } else {
    return null;
  }
}

/**
 * Greatest fixpoint: drops from `cs` each candidate of `ks` without incoming edges or with an incoming operand outside
 * `ok` and `cs`, rescanning until a pass drops nothing (`chg`). Returns the final candidate set.
 */
// local
function xaAirOptEfpFix(ks: unknown, cs: unknown, inc: unknown, ok: unknown, chg: unknown): unknown {
  if ((ks === null)) {
    if (al_truthy(chg)) {
      return xaAirOptEfpFix(mapKeys(cs), cs, inc, ok, null);
    } else {
      return cs;
    }
  } else if (al_truthy((() => {
    const ops = (inc.get(head(ks)) ?? null);
    return (pairp(ops) ? xaAirOptEfpAllP(ops, cs, ok) : null);
  })())) {
    return xaAirOptEfpFix(tail(ks), cs, inc, ok, chg);
  } else {
    return xaAirOptEfpFix(tail(ks), mapDel(cs, head(ks)), inc, ok, true);
  }
}

/** `ok` plus the names of `ks` that the final candidate set `cs` holds. */
// local
function xaAirOptEfpMerge(ks: unknown, cs: unknown, ok: unknown): unknown {
  if ((ks === null)) {
    return ok;
  } else if (cs.has(head(ks))) {
    return xaAirOptEfpMerge(tail(ks), cs, mapPut(ok, head(ks), true));
  } else {
    return xaAirOptEfpMerge(tail(ks), cs, ok);
  }
}

/** Checks in O(B) whether any block carries the "handler" attribute (required for h.catch.enter targets). */
export function xaAirOptHasHandlerP(blocks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy(xaAirOptTagsHasP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "handler"))) {
    return true;
  } else {
    return xaAirOptHasHandlerP(blocks, al_wrap((b + 1n)), nb);
  }
}

/**
 * Successor IDs of terminator operands with at most two distinct `blk-ref` targets (the `jump` / `br` shapes),
 * exactly as xa-air-opt-blk-succs-args lists them, without its bookkeeping tuple; 'slow for a `sw-arm` or a third
 * distinct target.
 */
export function xaAirOptBlkSuccs2(args: unknown, blkidx: unknown, s1: unknown, s2: unknown): unknown {
  if ((args === null)) {
    if ((s1 === null)) {
      return null;
    } else if ((s2 === null)) {
      return [s1];
    } else {
      return [s1, s2];
    }
  } else {
    const a = head(args);
    const tag = (pairp(a) ? head(a) : null);
    if (al_eq(tag, sym("blk-ref"))) {
      const bid = (blkidx.get(nth(1n, a)) ?? null);
      if ((bid === null)) {
        return xaAirOptBlkSuccs2(tail(args), blkidx, s1, s2);
      } else if ((s1 === null)) {
        return xaAirOptBlkSuccs2(tail(args), blkidx, bid, null);
      } else if ((bid === s1)) {
        return xaAirOptBlkSuccs2(tail(args), blkidx, s1, s2);
      } else if ((s2 === null)) {
        return xaAirOptBlkSuccs2(tail(args), blkidx, s1, bid);
      } else if ((bid === s2)) {
        return xaAirOptBlkSuccs2(tail(args), blkidx, s1, s2);
      } else {
        return sym("slow");
      }
    } else if (al_eq(tag, sym("sw-arm"))) {
      return sym("slow");
    } else {
      return xaAirOptBlkSuccs2(tail(args), blkidx, s1, s2);
    }
  }
}

/** Collects a block's deduplicated successor IDs from its terminator and (only when scan-insts-p) h.catch.enter ops. */
export function xaAirOptBlkSuccsOpt(blk: unknown, blkidx: unknown, scanInstsP: unknown): unknown {
  const term = (al_truthy(scanInstsP) ? null : xaAirBlkTerm(blk));
  const fast = (
    (al_truthy(scanInstsP) || (blkidx === null) || (term === null))
      ? sym("slow")
      : xaAirOptBlkSuccs2(xaAirTermArgs(term), blkidx, null, null)
  );
  if ((!(al_eq(fast, sym("slow"))))) {
    return fast;
  } else {
    return xaAirOptBlkSuccsGen(blk, blkidx, scanInstsP);
  }
}

/** General case of xa-air-opt-blk-succs-opt. */
export function xaAirOptBlkSuccsGen(blk: unknown, blkidx: unknown, scanInstsP: unknown): unknown {
  if ((blkidx === null)) {
    return null;
  } else {
    const term = xaAirBlkTerm(blk);
    const tres = ((term === null) ? null : xaAirOptBlkSuccsArgs(xaAirTermArgs(term), blkidx, null, null, 0n));
    const acc0 = ((tres === null) ? null : nth(0n, tres));
    const seen0 = ((tres === null) ? null : nth(1n, tres));
    const cnt0 = ((tres === null) ? 0n : nth(2n, tres));
    const acc = (
      al_truthy(scanInstsP)
        ? (() => {
          const insts = xaAirBlkInsts(blk);
          return xaAirOptBlkSuccsInsts(insts, 0n, al_len(insts), blkidx, acc0, seen0, cnt0);
        })()
        : acc0
    );
    if (((acc === null) || (tail(acc) === null))) {
      return acc;
    } else {
      return reverse(acc);
    }
  }
}

/** Collects a block's deduplicated successor IDs directly from its terminator and any h.catch.enter ops. */
export function xaAirOptBlkSuccs(blk: unknown, blkidx: unknown): unknown {
  return xaAirOptBlkSuccsOpt(blk, blkidx, true);
}

/** Maps each reachable block ID in an RPO list to its 0-based RPO rank using direct map updates. */
/** @unique m: !map, -> !map */
export function xaAirOptBuildRpoNum(rpo: unknown, idx: unknown, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((rpo === null)) {
    return m;
  } else {
    return xaAirOptBuildRpoNum(tail(rpo), al_wrap((idx + 1n)), mapPut(m, head(rpo), idx));
  }
}

/**
 * Fills a dense RPO rank table in place: slot `b` holds block `b`'s rank (-1 when unreachable) and the last slot the
 * number of reachable blocks.
 */
// local
/** @unique v: !i64-vec, -> !i64-vec */
function xaAirOptRnFill(rpo: unknown, idx: bigint, v: bigint[]): bigint[] {
  if ((rpo === null)) {
    return i64VecSet(v, al_wrap((al_len(v) - 1n)), idx);
  } else {
    return xaAirOptRnFill(tail(rpo), al_wrap((idx + 1n)), i64VecSet(v, head(rpo), idx));
  }
}

/**
 * RPO rank table of the reachable blocks `rpo` of an `nb`-block CFG: the dense table of xa-air-opt-rn-fill up to the
 * dense cap, else the block -> rank map. Read it only through xa-air-opt-rn-get, -has and -count.
 */
export function xaAirOptRpoRank(rpo: unknown, nb: bigint): unknown {
  if ((nb <= xaAirOptDenseCap())) {
    return xaAirOptRnFill(rpo, 0n, new Array(al_idx(al_wrap((nb + 1n)))).fill(-1n));
  } else {
    return xaAirOptBuildRpoNum(rpo, 0n, new Map());
  }
}

/** RPO rank of block `b` in a rank table, or nil when `b` is unreachable or not a block of the table's CFG. */
export function xaAirOptRnGet(rn: unknown, b: unknown): unknown {
  if (Array.isArray(rn)) {
    if ((numberp(b) && (b >= 0n) && (b < al_wrap((al_len(rn) - 1n))))) {
      const r = al_vec_ref(rn, b);
      if ((r < 0n)) {
        return null;
      } else {
        return r;
      }
    } else {
      return null;
    }
  } else {
    return (rn.get(b) ?? null);
  }
}

/** True when block `b` is reachable in a rank table. */
export function xaAirOptRnHas(rn: unknown, b: unknown): unknown {
  if (Array.isArray(rn)) {
    return al_bool((!(xaAirOptRnGet(rn, b) === null)));
  } else {
    return al_bool(rn.has(b));
  }
}

/** Number of reachable blocks recorded in a rank table. */
export function xaAirOptRnCount(rn: unknown): unknown {
  if (Array.isArray(rn)) {
    return al_vec_ref(rn, al_wrap((al_len(rn) - 1n)));
  } else {
    return al_len(rn);
  }
}

/** The block -> rank map of a rank table, for consumers outside this module (dominator construction). */
export function xaAirOptRnMap(rpo: unknown, rn: unknown): unknown {
  if (Array.isArray(rn)) {
    return xaAirOptBuildRpoNum(rpo, 0n, new Map());
  } else {
    return rn;
  }
}

/**
 * Successor list of block `s`: computed from the block when `succs` is nil, else read from the precomputed table (a
 * vector of successor lists indexed by block id, or a block -> successors map).
 */
export function xaAirOptSuccsAt(succs: unknown, s: unknown, blocks: unknown, blkidx: unknown, scanInstsP: unknown): unknown {
  if ((succs === null)) {
    return xaAirOptBlkSuccsOpt(al_vec_ref(blocks, s), blkidx, scanInstsP);
  } else if (vecp(succs)) {
    return al_vec_ref(succs, s);
  } else {
    return (succs.get(s) ?? null);
  }
}

/**
 * Iterative postorder DFS with dense visitation marks. The current cursor stays in arguments;
 * a saved frame whose last successor is being visited needs only its block ID.
 */
// local
/** @unique seen: !i64-vec */
function xaAirOptRpoDfsDense(b: unknown, edges: unknown, parents: unknown, seen: bigint[], post: unknown, blocks: unknown, blkidx: unknown, scanInstsP: unknown, succs: unknown): unknown {
  if ((edges === null)) {
    const next = cons(b, post);
    if ((parents === null)) {
      return next;
    } else {
      const frame = head(parents);
      if (pairp(frame)) {
        return xaAirOptRpoDfsDense(head(frame), tail(frame), tail(parents), seen, next, blocks, blkidx, scanInstsP, succs);
      } else {
        return xaAirOptRpoDfsDense(frame, null, tail(parents), seen, next, blocks, blkidx, scanInstsP, succs);
      }
    }
  } else {
    const s = head(edges);
    const more = tail(edges);
    if ((al_vec_ref(seen, s) === 0n)) {
      const ss = xaAirOptSuccsAt(succs, s, blocks, blkidx, scanInstsP);
      return xaAirOptRpoDfsDense(s, ss, cons(((more === null) ? b : cons(b, more)), parents), i64VecSet(seen, s, 1n), post, blocks, blkidx, scanInstsP, succs);
    } else {
      return xaAirOptRpoDfsDense(b, more, parents, seen, post, blocks, blkidx, scanInstsP, succs);
    }
  }
}

/** For large CFGs, build a sparse successor table instead of copying a large visitation vector in Stage 0. */
// local
function xaAirOptRpoSuccs(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, scanInstsP: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const ss = xaAirOptBlkSuccsOpt(al_vec_ref(blocks, b), blkidx, scanInstsP);
    return xaAirOptRpoSuccs(blocks, al_wrap((b + 1n)), nb, blkidx, scanInstsP, ((ss === null) ? acc : mapPut(acc, b, ss)));
  }
}

/**
 * Largest block or value count given a dense in-place `!i64-vec` scratch table: 4000 slots (32000 bytes) stay below the
 * 32 KiB young-generation object limit, and bound the whole-vector copy each `i64-vec-set` makes in the Stage-0 VM.
 */
export function xaAirOptDenseCap(): bigint {
  return 4000n;
}

/** Start RPO at entry, with bounded dense scratch space and a sparse fallback for larger CFGs. */
export function xaAirOptRpoDense(blocks: unknown, blkidx: unknown, scanInstsP: unknown, succs: unknown): unknown {
  const nb = al_len(blocks);
  if ((nb <= 0n)) {
    return null;
  } else {
    const s0 = xaAirOptSuccsAt(succs, 0n, blocks, blkidx, scanInstsP);
    if ((s0 === null)) {
      return [0n];
    } else if ((nb <= xaAirOptDenseCap())) {
      return xaAirOptRpoDfsDense(0n, s0, null, i64VecSet(new Array(al_idx(nb)).fill(0n), 0n, 1n), null, blocks, blkidx, scanInstsP, succs);
    } else {
      const sm = (
        (succs === null)
          ? xaAirOptRpoSuccs(blocks, 1n, nb, blkidx, scanInstsP, mapPut(new Map(), 0n, s0))
          : succs
      );
      return xaAirVDfsRpoLoop([cons(0n, s0)], mapPut(new Map(), 0n, true), null, sm);
    }
  }
}

/** Computes reachable RPO ordering and block-to-RPO-rank map from entry block 0, skipping instruction scans when no handler exists. */
export function xaAirOptBlksRpoOpt(blocks: unknown, blkidx: unknown, hasHnd: unknown): unknown {
  const rpo = xaAirOptRpoDense(blocks, blkidx, hasHnd, null);
  return cons(rpo, xaAirOptRpoRank(rpo, al_len(blocks)));
}

/** Computes reachable RPO ordering and block-to-RPO-rank map from entry block 0 without full CFG/idom. */
export function xaAirOptBlksRpo(blocks: unknown, blkidx: unknown): unknown {
  const hasHnd = xaAirOptHasHandlerP(blocks, 0n, al_len(blocks));
  return xaAirOptBlksRpoOpt(blocks, blkidx, hasHnd);
}

/** Returns the reachable RPO block list and RPO rank map for an AIR function. */
export function xaAirOptFnRpo(fn: unknown): unknown {
  return xaAirOptBlksRpo(xaAirFnBlocks(fn), xaAirFnBlkidx(fn));
}

/** Builds full CFG tables (succs, preds, in-edges), reachable RPO order, and immediate dominators. */
export function xaAirOptBlksCfgRpo(blocks: unknown, blkidx: unknown): unknown {
  const nb = al_len(blocks);
  const cfg = xaAirVBuildCfgLoop(blocks, 0n, nb, blkidx, new Map(), new Map(), new Map(), new Map(), new Map());
  const succsM = nth(1n, cfg);
  const predsM = nth(2n, cfg);
  const s0 = (succsM.get(0n) ?? null);
  const rpo = xaAirVDfsRpoLoop([cons(0n, s0)], mapPut(new Map(), 0n, true), null, succsM);
  const rpoNum = xaAirOptBuildRpoNum(rpo, 0n, new Map());
  const idom = xaAirVComputeIdomLoop(rpo, predsM, mapPut(new Map(), 0n, 0n), rpoNum);
  return [cfg, rpo, rpoNum, idom];
}

/** Successor-list vector and predecessor map of blocks `b` down to 0 using `!map`, skipping catch scans without handlers. */
/** @unique predsM: !map */
export function xaAirOptPriLoop(blocks: unknown, b: bigint, blkidx: unknown, hasHnd: unknown, succAcc: unknown, predsM: ReadonlyMap<unknown, unknown>): unknown {
  if ((b < 0n)) {
    return cons(xaAirListToVec(succAcc), predsM);
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const tedges = ((term === null) ? null : xaAirVTermEdgesLoop(xaAirTermArgs(term), blkidx, null));
    const alledges = (
      al_truthy(hasHnd)
        ? (() => {
          const insts = xaAirBlkInsts(blk);
          const cres = xaAirVCatchEdgesInsts(insts, 0n, xaAirVNinsts(insts), blkidx, null, null);
          if ((cres === null)) {
            return tedges;
          } else {
            return xaAppendFast(tedges, head(cres));
          }
        })()
        : tedges
    );
    const succs = xaAirVEdgesToSuccs(alledges, null);
    return xaAirOptPriLoop(blocks, al_wrap((b - 1n)), blkidx, hasHnd, cons(succs, succAcc), xaAirOptAddPredsU(b, succs, predsM));
  }
}

/**
 * `(preds-m rpo idom)` of xa-air-opt-blks-cfg-rpo (its `(nth 2 (nth 0 r))`, `(nth 1 r)` and `(nth 3 r)`), without the
 * edge, incoming-edge and handler-target tables, and with a dense RPO walk up to the dense cap.
 */
export function xaAirOptBlksPri(blocks: unknown, blkidx: unknown): unknown {
  const nb = al_len(blocks);
  if ((nb > xaAirOptDenseCap())) {
    const cr = xaAirOptBlksCfgRpo(blocks, blkidx);
    return [nth(2n, nth(0n, cr)), nth(1n, cr), nth(3n, cr)];
  } else {
    const hasHnd = xaAirOptHasHandlerP(blocks, 0n, nb);
    const sp = xaAirOptPriLoop(blocks, al_wrap((nb - 1n)), blkidx, hasHnd, null, new Map());
    const predsM = tail(sp);
    const rpo = xaAirOptRpoDense(blocks, blkidx, hasHnd, head(sp));
    const idom = xaAirOptIdomDense(rpo, predsM, nb, xaAirOptRpoRank(rpo, nb));
    return [predsM, rpo, idom];
  }
}

/** Returns full CFG, RPO, and immediate-dominator tables for an AIR function. */
export function xaAirOptFnCfgRpo(fn: unknown): unknown {
  return xaAirOptBlksCfgRpo(xaAirFnBlocks(fn), xaAirFnBlkidx(fn));
}

/**
 * Remaps an RPO list of old block IDs through an old-to-new ID table (a map, or the dense table of
 * xa-air-opt-idm-fill), dropping omitted blocks in O(B).
 */
export function xaAirOptRemapRpo(rpo: unknown, idMap: unknown, acc: unknown): unknown {
  if ((rpo === null)) {
    return reverse(acc);
  } else if (Array.isArray(idMap)) {
    const nid = al_vec_ref(idMap, head(rpo));
    return xaAirOptRemapRpo(tail(rpo), idMap, ((nid < 0n) ? acc : cons(nid, acc)));
  } else {
    const nid = (idMap.get(head(rpo)) ?? null);
    return xaAirOptRemapRpo(tail(rpo), idMap, ((nid === null) ? acc : cons(nid, acc)));
  }
}

/**
 * Fills the dense old -> new block ID table of a compaction that keeps block 0 and every reachable block not in
 * `absorbed` (nil for none), numbering kept blocks contiguously in index order; -1 marks a dropped block.
 */
// local
/** @unique v: !i64-vec, -> !i64-vec */
function xaAirOptIdmFill(b: bigint, nb: bigint, rpoNum: unknown, absorbed: unknown, next: bigint, v: bigint[]): bigint[] {
  if ((b >= nb)) {
    return v;
  } else if ((((b === 0n) || al_truthy(xaAirOptRnHas(rpoNum, b))) &&
    ((absorbed === null) || (!absorbed.has(b))))) {
    return xaAirOptIdmFill(al_wrap((b + 1n)), nb, rpoNum, absorbed, al_wrap((next + 1n)), i64VecSet(v, b, next));
  } else {
    return xaAirOptIdmFill(al_wrap((b + 1n)), nb, rpoNum, absorbed, next, v);
  }
}

/**
 * Old -> new block ID table for a compaction (see xa-air-opt-idm-fill): dense up to the dense cap, else the map the
 * renumbering loop built.
 */
export function xaAirOptIdmTable(nb: bigint, rpoNum: unknown, absorbed: unknown, idMap: unknown): unknown {
  if ((nb <= xaAirOptDenseCap())) {
    return xaAirOptIdmFill(0n, nb, rpoNum, absorbed, 0n, new Array(al_idx(nb)).fill(-1n));
  } else {
    return idMap;
  }
}

/** Initial old -> new ID map of a renumbering loop: none when xa-air-opt-idm-table rebuilds a dense table afterwards. */
export function xaAirOptIdmInit(nb: bigint): unknown {
  if ((nb <= xaAirOptDenseCap())) {
    return null;
  } else {
    return new Map();
  }
}

/**
 * Retains entry block 0 and reachable blocks while renumbering contiguously and recording old-to-new IDs in one pass
 * (only into a non-nil `id-map`).
 */
export function xaAirOptPruneRenumLoop(blocks: unknown, b: unknown, nb: unknown, rpoNum: unknown, nextId: unknown, blkAcc: unknown, blkidx: unknown, idMap: unknown): unknown {
  if ((b >= nb)) {
    return [xaAirListToVec(reverse(blkAcc)), blkidx, idMap];
  } else if (((b === 0n) || al_truthy(xaAirOptRnHas(rpoNum, b)))) {
    const blk0 = al_vec_ref(blocks, b);
    const bname = xaAirBlkName(blk0);
    const nblk = (
      (b === nextId)
        ? blk0
        : xaAirMkBlk(
          nextId,
          bname,
          xaAirBlkParams(blk0),
          xaAirBlkInsts(blk0),
          xaAirBlkTerm(blk0),
          xaAirBlkAttrs(blk0)
        )
    );
    return xaAirOptPruneRenumLoop(blocks, al_wrap((b + 1n)), nb, rpoNum, al_wrap((nextId + 1n)), cons(nblk, blkAcc), mapPut(blkidx, bname, nextId), ((idMap === null) ? null : mapPut(idMap, b, nextId)));
  } else {
    return xaAirOptPruneRenumLoop(blocks, al_wrap((b + 1n)), nb, rpoNum, nextId, blkAcc, blkidx, idMap);
  }
}

/** Drops CFG-unreachable blocks via RPO reachability and renumbers surviving blocks in-place, preserving mapped RPO. */
export function xaAirOptPruneUnreachableWithRpo(blocks: unknown, blkidx: unknown, rrOpt: unknown): unknown {
  const nb = al_len(blocks);
  if ((nb <= 1n)) {
    return [blocks, blkidx, null, ((nb === 1n) ? [0n] : null)];
  } else {
    const rr0 = ((rrOpt === null) ? xaAirOptBlksRpo(blocks, blkidx) : rrOpt);
    const rr = (
      ((xaAirOptRnCount(tail(rr0)) < nb) && al_truthy(xaAirOptRpoHasHcaseP(head(rr0), blocks)))
        ? xaAirOptBlksRpoOpt(blocks, blkidx, true)
        : rr0
    );
    const rpo = head(rr);
    const rpoNum = tail(rr);
    if ((xaAirOptRnCount(rpoNum) === nb)) {
      return [blocks, blkidx, null, rpo];
    } else {
      const pr = xaAirOptPruneRenumLoop(blocks, 0n, nb, rpoNum, 0n, null, new Map(), xaAirOptIdmInit(nb));
      const nrpo = xaAirOptRemapRpo(rpo, xaAirOptIdmTable(nb, rpoNum, null, nth(2n, pr)), null);
      return [nth(0n, pr), nth(1n, pr), true, nrpo];
    }
  }
}

/** Prunes unreachable blocks without a precomputed RPO, returning `(blocks blkidx changed-p)`. */
export function xaAirOptPruneUnreachableCore(blocks: unknown, blkidx: unknown): unknown {
  const pr = xaAirOptPruneUnreachableWithRpo(blocks, blkidx, null);
  return [nth(0n, pr), nth(1n, pr), nth(2n, pr)];
}

/** Prunes unreachable blocks from an AIR function and rebuilds metadata when blocks are removed. */
export function xaAirOptPruneUnreachable(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const pr = xaAirOptPruneUnreachableCore(blocks, xaAirFnBlkidx(fn));
  if ((nth(2n, pr) === null)) {
    return fn;
  } else {
    return xaAirOptRebuildFn(fn, nth(0n, pr));
  }
}

/**
 * Effect-safe DCE (shared between H and L)
 * Computes an instruction's effects using the descriptor already looked up by the caller.
 */
export function xaAirOptInstEffWithInfo(inst: unknown, info: readonly unknown[]): bigint {
  const attrs = xaAirInstAttrs(inst);
  const opEff = xaAirVOpEff(info);
  if ((attrs === null)) {
    return opEff;
  } else {
    return (opEff | tail(xaAirVAttrEffMask(attrs, 0n, null)));
  }
}

/** Computes base and explicit effects; unknown opcodes conservatively have every effect. */
export function xaAirOptInstEffMask(inst: unknown): bigint {
  const info = xaAirOpInfo(xaAirInstOp(inst));
  if ((info === null)) {
    return 511n;
  } else {
    return xaAirOptInstEffWithInfo(inst, info);
  }
}

/** Identifies scoping/tagging ops (l.tag, catch/arena enter/exit, h.fuel) that DCE must never remove. */
export function xaAirOptProtectedOpP(opstr: string): boolean {
  return (
    al_equal(opstr, "l.tag") ||
    (
      al_equal(opstr, "h.catch.enter") ||
      (
        al_equal(opstr, "h.catch.exit") ||
        (
          al_equal(opstr, "h.arena.enter") ||
          (al_equal(opstr, "h.arena.exit") || al_equal(opstr, "h.fuel"))
        )
      )
    )
  );
}

/** Fast-path predicate for 0-effect, non-protected AIR-H/AIR-L ops that DCE may drop when unused and unattributed. */
export function xaAirOptDcePureFastP(opstr: unknown): unknown {
  if ((al_len(opstr) < 3n)) {
    return null;
  } else {
    const c0 = al_at(opstr, 0n);
    const c2 = al_at(opstr, 2n);
    if ((c0 === 104n)) {
      return (
        (al_bool((c2 === 99n)) && al_equal(opstr, "h.const")) ||
        (
          (al_bool((c2 === 105n)) && al_equal(opstr, "h.is")) ||
          (al_bool((c2 === 110n)) && al_equal(opstr, "h.null?"))
        )
      );
    } else if ((!(c0 === 108n))) {
      return null;
    } else if ((c2 === 97n)) {
      return (al_equal(opstr, "l.add") || al_equal(opstr, "l.and"));
    } else if ((c2 === 101n)) {
      return al_equal(opstr, "l.eq");
    } else if ((c2 === 102n)) {
      return al_equal(opstr, "l.fix.word");
    } else if ((c2 === 103n)) {
      return (al_equal(opstr, "l.gt") || al_equal(opstr, "l.ge"));
    } else if ((c2 === 108n)) {
      return (al_equal(opstr, "l.lt") || al_equal(opstr, "l.le"));
    } else if ((c2 === 109n)) {
      return al_equal(opstr, "l.mul");
    } else if ((c2 === 110n)) {
      return (al_equal(opstr, "l.ne") || (al_equal(opstr, "l.neg") || al_equal(opstr, "l.not")));
    } else if ((c2 === 111n)) {
      return al_equal(opstr, "l.or");
    } else if ((c2 === 115n)) {
      return (
        al_equal(opstr, "l.sub") ||
        (
          al_equal(opstr, "l.shl") ||
          (
            al_equal(opstr, "l.shr") ||
            (al_equal(opstr, "l.sar") || (al_equal(opstr, "l.select") || al_equal(opstr, "l.sext")))
          )
        )
      );
    } else if ((c2 === 117n)) {
      return (
        al_equal(opstr, "l.ult") ||
        (al_equal(opstr, "l.ule") || (al_equal(opstr, "l.ugt") || al_equal(opstr, "l.uge")))
      );
    } else if ((c2 === 118n)) {
      return al_equal(opstr, "l.val.bits");
    } else if ((c2 === 120n)) {
      return al_equal(opstr, "l.xor");
    } else if ((c2 === 122n)) {
      return al_equal(opstr, "l.zext");
    } else {
      return null;
    }
  }
}

/** Tests effects only after all destinations are known dead; retain every original DCE exclusion. */
// local
function xaAirOptDceDeadEffectsP(inst: unknown, single: unknown): unknown {
  const op = xaAirInstOp(inst);
  const opstr = (stringp(op) ? op : al_str(op));
  return al_or(
    (
      al_truthy(single)
        ? ((xaAirInstAttrs(inst) === null) ? xaAirOptDcePureFastP(opstr) : null)
        : null
    ),
    () => (
      al_bool((!al_truthy(xaAirOptProtectedOpP(opstr)))) &&
      al_bool(((xaAirOptInstEffMask(inst) & 510n) === 0n))
    )
  );
}

/**
 * Checks whether an instruction is dead and effect-safe to drop: non-protected, no non-read
 * effects (mask & 510 == 0), at least one destination, and zero remaining destination uses.
 */
export function xaAirOptDceDroppableP(inst: unknown, usesM: XaAirOptUseMap): boolean {
  const dsts = xaAirInstDsts(inst);
  if ((dsts === null)) {
    return null;
  } else if ((tail(dsts) === null)) {
    return ((!usesM.has(head(head(dsts)))) ? xaAirOptDceDeadEffectsP(inst, true) : null);
  } else {
    return (al_truthy(xaAirOptAllDstsUnusedP(dsts, usesM)) ? xaAirOptDceDeadEffectsP(inst, null) : null);
  }
}

/** Verifies that none of an instruction's destination SSA names appear in the live use-count map. */
export function xaAirOptAllDstsUnusedP(dsts: readonly unknown[], usesM: XaAirOptUseMap): boolean {
  if ((dsts === null)) {
    return true;
  } else if (usesM.has(xaAirVDstName(head(dsts)))) {
    return null;
  } else {
    return xaAirOptAllDstsUnusedP(tail(dsts), usesM);
  }
}

/** Counts uses directly from a worklist, without projecting a second list of SSA names. */
export function xaAirOptCountUsesOps(wl: readonly unknown[], usesM: XaAirOptUseMap): XaAirOptUseMap {
  if ((wl === null)) {
    return usesM;
  } else {
    const op = head(wl);
    const rem = tail(wl);
    if ((!pairp(op))) {
      return xaAirOptCountUsesOps(rem, usesM);
    } else {
      const tag = head(op);
      if (al_eq(tag, sym("var"))) {
        const v = head(tail(op));
        const c0 = (usesM.get(v) ?? null);
        return xaAirOptCountUsesOps(rem, mapPut(usesM, v, ((c0 === null) ? 1n : al_wrap((c0 + 1n)))));
      } else if (al_eq(tag, sym("blk-ref"))) {
        const args = nth(2n, op);
        return xaAirOptCountUsesOps(((rem === null) ? args : xaRevPrepend(args, rem)), usesM);
      } else if (al_eq(tag, sym("sw-arm"))) {
        const bref = nth(2n, op);
        if ((pairp(bref) && al_eq(head(bref), sym("blk-ref")))) {
          const args = nth(2n, bref);
          return xaAirOptCountUsesOps(((rem === null) ? args : xaRevPrepend(args, rem)), usesM);
        } else {
          return xaAirOptCountUsesOps(rem, usesM);
        }
      } else {
        return xaAirOptCountUsesOps(rem, usesM);
      }
    }
  }
}

/** Increments use counts in the live use-count map for each SSA variable referenced by an op. */
export function xaAirOptIncVarsUses(vars: XaAirOptStrList, usesM: XaAirOptUseMap): XaAirOptUseMap {
  if ((vars === null)) {
    return usesM;
  } else {
    const v = head(vars);
    const c0 = (usesM.get(v) ?? null);
    const c = ((c0 === null) ? 1n : al_wrap((c0 + 1n)));
    return xaAirOptIncVarsUses(tail(vars), mapPut(usesM, v, c));
  }
}

/**
 * Decrements operand use counts when DCE drops an instruction, deleting entries that hit zero
 * so newly dead upstream definitions are exposed within the same backward sweep.
 */
export function xaAirOptDecVarsUses(vars: XaAirOptStrList, usesM: XaAirOptUseMap): XaAirOptUseMap {
  if ((vars === null)) {
    return usesM;
  } else {
    const v = head(vars);
    const c = (usesM.get(v) ?? null);
    if ((c === null)) {
      return xaAirOptDecVarsUses(tail(vars), usesM);
    } else {
      return xaAirOptDecVarsUses(tail(vars), ((c <= 1n) ? mapDel(usesM, v) : mapPut(usesM, v, al_wrap((c - 1n)))));
    }
  }
}

/** Accumulates SSA variable use counts across all instructions in a basic block without intermediate list allocation. */
export function xaAirOptCountUsesInsts(insts: readonly unknown[], i: bigint, n: bigint, usesM: XaAirOptUseMap): XaAirOptUseMap {
  if ((i >= n)) {
    return usesM;
  } else {
    return xaAirOptCountUsesInsts(insts, al_wrap((i + 1n)), n, xaAirOptCountUsesOps(xaAirInstArgs(al_vec_ref(insts, i)), usesM));
  }
}

/** Computes whole-function SSA variable use counts across all instructions and terminators. */
export function xaAirOptCountUsesBlks(blocks: readonly unknown[], b: bigint, nb: bigint, usesM: XaAirOptUseMap): XaAirOptUseMap {
  if ((b >= nb)) {
    return usesM;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const u1 = xaAirOptCountUsesInsts(insts, 0n, al_len(insts), usesM);
    const u2 = ((term === null) ? u1 : xaAirOptCountUsesOps(xaAirTermArgs(term), u1));
    return xaAirOptCountUsesBlks(blocks, al_wrap((b + 1n)), nb, u2);
  }
}

/**
 * Decrements SSA variable use counts directly from an operand worklist (descending into blk-ref and sw-arm args)
 * without allocating an intermediate var list, deleting entries that hit zero to expose upstream dead ops immediately.
 */
export function xaAirOptDecUsesOps(wl: readonly unknown[], usesM: XaAirOptUseMap): XaAirOptUseMap {
  if ((wl === null)) {
    return usesM;
  } else {
    const op = head(wl);
    const rem = tail(wl);
    if ((!pairp(op))) {
      return xaAirOptDecUsesOps(rem, usesM);
    } else {
      const tag = head(op);
      if (al_eq(tag, sym("var"))) {
        const v = head(tail(op));
        const c = (usesM.get(v) ?? null);
        if ((c === null)) {
          return xaAirOptDecUsesOps(rem, usesM);
        } else {
          return xaAirOptDecUsesOps(rem, ((c <= 1n) ? mapDel(usesM, v) : mapPut(usesM, v, al_wrap((c - 1n)))));
        }
      } else if (al_eq(tag, sym("blk-ref"))) {
        const args = nth(2n, op);
        return xaAirOptDecUsesOps(((rem === null) ? args : xaRevPrepend(args, rem)), usesM);
      } else if (al_eq(tag, sym("sw-arm"))) {
        const bref = nth(2n, op);
        if ((pairp(bref) && al_eq(head(bref), sym("blk-ref")))) {
          const args = nth(2n, bref);
          return xaAirOptDecUsesOps(((rem === null) ? args : xaRevPrepend(args, rem)), usesM);
        } else {
          return xaAirOptDecUsesOps(rem, usesM);
        }
      } else {
        return xaAirOptDecUsesOps(rem, usesM);
      }
    }
  }
}

/**
 * Sweeps a block's instructions backwards, deleting dead effect-safe ops and updating use counts.
 * Skips the untouched suffix until the first deletion, then builds only the shortened vector.
 */
export function xaAirOptDceFilterRev(insts: readonly unknown[], i: bigint, usesM: XaAirOptUseMap, acc: readonly unknown[], changed: boolean): readonly unknown[] {
  if ((i < 0n)) {
    return [(al_truthy(changed) ? xaAirListToVec(acc) : insts), usesM, changed];
  } else {
    const ins = al_vec_ref(insts, i);
    if (al_truthy(xaAirOptDceDroppableP(ins, usesM))) {
      return xaAirOptDceFilterRev(insts, al_wrap((i - 1n)), xaAirOptDecUsesOps(xaAirInstArgs(ins), usesM), (
        al_truthy(changed)
          ? acc
          : xaAirOptDceCopySuffix(insts, al_wrap((i + 1n)), al_wrap((al_len(insts) - 1n)), null)
      ), true);
    } else {
      return xaAirOptDceFilterRev(insts, al_wrap((i - 1n)), usesM, (al_truthy(changed) ? cons(ins, acc) : null), changed);
    }
  }
}

/** Copies the already-checked suffix only when a DCE deletion requires a new vector. */
export function xaAirOptDceCopySuffix(insts: readonly unknown[], start: bigint, i: bigint, acc: readonly unknown[]): readonly unknown[] {
  if ((i < start)) {
    return acc;
  } else {
    return xaAirOptDceCopySuffix(insts, start, al_wrap((i - 1n)), cons(al_vec_ref(insts, i), acc));
  }
}

/** Runs one reverse-RPO backward DCE sweep over blocks so cascading dead chains collapse in one pass. */
export function xaAirOptDceRevRpoBlks(revRpo: XaAirOptIntList, blocks: readonly unknown[], usesM: XaAirOptUseMap, blksM: ReadonlyMap<unknown, unknown>, changed: boolean): readonly unknown[] {
  if ((revRpo === null)) {
    return [blksM, usesM, changed];
  } else {
    const b = head(revRpo);
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const n = al_len(insts);
    if ((n === 0n)) {
      return xaAirOptDceRevRpoBlks(tail(revRpo), blocks, usesM, blksM, changed);
    } else {
      const fr = xaAirOptDceFilterRev(insts, al_wrap((n - 1n)), usesM, null, null);
      const ninsts = nth(0n, fr);
      const uses1 = nth(1n, fr);
      const bchg = nth(2n, fr);
      const nblksM = (
        (bchg === null)
          ? blksM
          : mapPut(blksM, b, xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            ninsts,
            xaAirBlkTerm(blk),
            xaAirBlkAttrs(blk)
          ))
      );
      return xaAirOptDceRevRpoBlks(tail(revRpo), blocks, uses1, nblksM, (al_truthy(changed) ? changed : bchg));
    }
  }
}

/** Runs one backward DCE sweep in reverse block-index order, rebuilding the block vector directly. */
export function xaAirOptDceRevIdxBlks(blocks: readonly unknown[], b: bigint, usesM: XaAirOptUseMap, acc: readonly unknown[], changed: boolean): [unknown, unknown] {
  if ((b < 0n)) {
    return cons(xaAirListToVec(acc), changed);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const n = al_len(insts);
    if ((n === 0n)) {
      return xaAirOptDceRevIdxBlks(blocks, al_wrap((b - 1n)), usesM, cons(blk, acc), changed);
    } else {
      const fr = xaAirOptDceFilterRev(insts, al_wrap((n - 1n)), usesM, null, null);
      const ninsts = nth(0n, fr);
      const uses1 = nth(1n, fr);
      const bchg = nth(2n, fr);
      const nblk = (
        (bchg === null)
          ? blk
          : xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            ninsts,
            xaAirBlkTerm(blk),
            xaAirBlkAttrs(blk)
          )
      );
      return xaAirOptDceRevIdxBlks(blocks, al_wrap((b - 1n)), uses1, cons(nblk, acc), (al_truthy(changed) ? changed : bchg));
    }
  }
}

/** Iterates reverse-index DCE up to a fixed pass limit until reaching a fixed point. */
export function xaAirOptDceLoopSt(blocks: readonly unknown[], remIters: bigint, anyChanged: boolean): [unknown, unknown] {
  if ((remIters <= 0n)) {
    return cons(blocks, anyChanged);
  } else {
    const nb = al_len(blocks);
    const usesM = xaAirOptCountUsesBlks(blocks, 0n, nb, new Map());
    const pr = xaAirOptDceRevIdxBlks(blocks, al_wrap((nb - 1n)), usesM, null, null);
    if ((tail(pr) === null)) {
      return cons(blocks, anyChanged);
    } else {
      return xaAirOptDceLoopSt(head(pr), al_wrap((remIters - 1n)), true);
    }
  }
}

/** Runs bounded reverse-index DCE and returns only the resulting block vector. */
export function xaAirOptDceLoop(blocks: readonly unknown[], remIters: bigint): readonly unknown[] {
  return head(xaAirOptDceLoopSt(blocks, remIters, null));
}

/**
 * Fact matching & disjointness helpers shared by AIR-H, GVN and AIR-L.
 * Converts an AIR-H check kind name into its canonical fact form ("fix" or ("kind" k)).
 */
export function xaAirOptHKindToFact(k: unknown): unknown {
  if (al_equal(k, "fix")) {
    return "fix";
  } else if ((!(xaAirKindInfo(k) === null))) {
    return ["kind", k];
  } else {
    return null;
  }
}

/** Extracts the low-3-bit runtime value tag (0..7) implied by a single fact, or -1 if unknown. */
export function xaAirOptHFactTag(f: unknown): unknown {
  if (al_equal(f, "fix")) {
    return 0n;
  } else if ((pairp(f) && al_equal(head(f), "tag"))) {
    return nth(1n, f);
  } else if ((pairp(f) && al_equal(head(f), "kind"))) {
    const ki = xaAirKindInfo(nth(1n, f));
    if ((ki === null)) {
      return -1n;
    } else {
      return nth(1n, ki);
    }
  } else {
    return -1n;
  }
}

/** Returns the first concrete runtime value tag implied by a fact list, or -1 if none. */
export function xaAirOptHFactsKnownTag(flist: unknown): unknown {
  if ((flist === null)) {
    return -1n;
  } else {
    const tg = xaAirOptHFactTag(head(flist));
    if ((tg >= 0n)) {
      return tg;
    } else {
      return xaAirOptHFactsKnownTag(tail(flist));
    }
  }
}

/** Extracts the first explicit ("kind" k) entry from a fact list, or nil if absent. */
export function xaAirOptHFactsKnownKind(flist: unknown): unknown {
  if ((flist === null)) {
    return null;
  } else {
    const f = head(flist);
    if ((pairp(f) && al_equal(head(f), "kind"))) {
      return nth(1n, f);
    } else {
      return xaAirOptHFactsKnownKind(tail(flist));
    }
  }
}

/** Normalizes shorthand AIR-H kind aliases (str/sym/clo/struct) to canonical kind names. */
export function xaAirOptHKindNorm(k: unknown): unknown {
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

/** Checks whether a kind belongs to the vec family (vec, raw-f64-struct, or raw-i64-struct). */
export function xaAirOptHVecSubkindP(k: unknown): unknown {
  const kn = xaAirOptHKindNorm(k);
  return (al_equal(kn, "vec") || (al_equal(kn, "raw-f64-struct") || al_equal(kn, "raw-i64-struct")));
}

/** Maps a normalized AIR-H kind name to its runtime 3-bit value tag, or -1 if union/unknown. */
export function xaAirOptHKindTag(k: unknown): unknown {
  const kn = xaAirOptHKindNorm(k);
  if (al_equal(kn, "fix")) {
    return 0n;
  } else if (al_equal(kn, "nil")) {
    return 7n;
  } else {
    const ki = xaAirKindInfo(kn);
    if ((ki === null)) {
      return -1n;
    } else {
      return nth(1n, ki);
    }
  }
}

/** Verifies that a kind name is recognized (concrete tag or number/list union) before claiming disjointness. */
export function xaAirOptHKnownKindP(k: unknown): unknown {
  const kn = xaAirOptHKindNorm(k);
  return (al_equal(kn, "number") || (al_equal(kn, "list") || al_bool((xaAirOptHKindTag(kn) >= 0n))));
}

/** Tests whether a proven kind satisfies a target kind check, respecting vec/list/number subkinds. */
export function xaAirOptHKindSatisfyP(kk: unknown, kind: unknown): unknown {
  const k1 = xaAirOptHKindNorm(kk);
  const k2 = xaAirOptHKindNorm(kind);
  if (al_equal(k1, k2)) {
    return true;
  } else if (al_equal(k2, "vec")) {
    return xaAirOptHVecSubkindP(k1);
  } else if (al_equal(k2, "list")) {
    return (al_equal(k1, "pair") || al_equal(k1, "nil"));
  } else if (al_equal(k2, "number")) {
    return (al_equal(k1, "fix") || (al_equal(k1, "bigint") || al_equal(k1, "f64")));
  } else {
    return null;
  }
}

/** Tests whether a single proven fact ("fix", tag, or kind) entails a target kind check. */
export function xaAirOptHFactSatisfyP(f: unknown, kind: unknown): unknown {
  const k2 = xaAirOptHKindNorm(kind);
  if (al_equal(f, "fix")) {
    return (al_equal(k2, "fix") || al_equal(k2, "number"));
  } else if ((pairp(f) && al_equal(head(f), "tag"))) {
    const tg = nth(1n, f);
    if ((tg === 0n)) {
      return (al_equal(k2, "fix") || al_equal(k2, "number"));
    } else if ((tg === 1n)) {
      return (al_equal(k2, "pair") || al_equal(k2, "list"));
    } else if ((tg === 2n)) {
      return al_equal(k2, "string");
    } else if ((tg === 3n)) {
      return al_equal(k2, "symbol");
    } else if ((tg === 4n)) {
      return al_equal(k2, "closure");
    } else if ((tg === 6n)) {
      return (al_equal(k2, "bigint") || al_equal(k2, "number"));
    } else if ((tg === 7n)) {
      return (al_equal(k2, "list") || al_equal(k2, "nil"));
    } else {
      return null;
    }
  } else if ((pairp(f) && al_equal(head(f), "kind"))) {
    return xaAirOptHKindSatisfyP(nth(1n, f), k2);
  } else {
    return null;
  }
}

/** Checks if any fact on a value proves a target kind, enabling h.check elision and h.is true-folding. */
export function xaAirOptHFactsSatisfyP(flist: unknown, kind: unknown): unknown {
  if ((flist === null)) {
    return null;
  } else if (al_truthy(xaAirOptHFactSatisfyP(head(flist), kind))) {
    return true;
  } else {
    return xaAirOptHFactsSatisfyP(tail(flist), kind);
  }
}

/**
 * Tests whether two recognized AIR-H kinds are provably disjoint (handling union kinds and tag-5 subkinds)
 * so h.is can safely fold to false.
 */
export function xaAirOptHKindDisjointP(kk: unknown, kind: unknown): unknown {
  const k1 = xaAirOptHKindNorm(kk);
  const k2 = xaAirOptHKindNorm(kind);
  if (((!al_truthy(xaAirOptHKnownKindP(k1))) || (!al_truthy(xaAirOptHKnownKindP(k2))))) {
    return null;
  } else if (al_equal(k1, k2)) {
    return null;
  } else if (al_equal(k2, "vec")) {
    return al_bool((!al_truthy(xaAirOptHVecSubkindP(k1))));
  } else if (al_equal(k1, "vec")) {
    return al_bool((!al_truthy(xaAirOptHVecSubkindP(k2))));
  } else if (al_equal(k2, "number")) {
    return al_bool((!(al_equal(k1, "fix") || al_equal(k1, "bigint") || al_equal(k1, "f64"))));
  } else if (al_equal(k1, "number")) {
    return al_bool((!(al_equal(k2, "fix") || al_equal(k2, "bigint") || al_equal(k2, "f64"))));
  } else if (al_equal(k2, "list")) {
    return al_bool((!(al_equal(k1, "pair") || al_equal(k1, "nil"))));
  } else if (al_equal(k1, "list")) {
    return al_bool((!(al_equal(k2, "pair") || al_equal(k2, "nil"))));
  } else {
    const tg1 = xaAirOptHKindTag(k1);
    const tg2 = xaAirOptHKindTag(k2);
    if (((tg1 < 0n) || (tg2 < 0n))) {
      return null;
    } else if ((!(tg1 === tg2))) {
      return true;
    } else if ((tg1 === 5n)) {
      return al_bool((!(al_equal(k1, k2))));
    } else {
      return null;
    }
  }
}

/** Tests whether a single fact rules out a queried kind while keeping generic tag-5 heap objects conservative. */
export function xaAirOptHFactDisjointP(f: unknown, kind: unknown): unknown {
  const k2 = xaAirOptHKindNorm(kind);
  if (al_equal(f, "fix")) {
    return xaAirOptHKindDisjointP("fix", k2);
  } else if ((pairp(f) && al_equal(head(f), "kind"))) {
    return xaAirOptHKindDisjointP(nth(1n, f), k2);
  } else if ((pairp(f) && al_equal(head(f), "tag"))) {
    const tg = nth(1n, f);
    if ((tg === 0n)) {
      return xaAirOptHKindDisjointP("fix", k2);
    } else if ((tg === 1n)) {
      return xaAirOptHKindDisjointP("pair", k2);
    } else if ((tg === 2n)) {
      return xaAirOptHKindDisjointP("string", k2);
    } else if ((tg === 3n)) {
      return xaAirOptHKindDisjointP("symbol", k2);
    } else if ((tg === 4n)) {
      return xaAirOptHKindDisjointP("closure", k2);
    } else if ((tg === 6n)) {
      return xaAirOptHKindDisjointP("bigint", k2);
    } else if ((tg === 7n)) {
      return xaAirOptHKindDisjointP("nil", k2);
    } else if ((tg === 5n)) {
      if (al_equal(k2, "list")) {
        return true;
      } else if (al_equal(k2, "number")) {
        return null;
      } else {
        const ktg = xaAirOptHKindTag(k2);
        return (al_bool((ktg >= 0n)) && al_bool((!(ktg === 5n))));
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when masked header subtag `k` denotes a fixed-length vector whose element count lives at byte offset +3. */
export function xaAirOptDpVecSubtagP(k: unknown): unknown {
  return (
    al_equal(k, 104n) ||
    (
      al_equal(k, 248n) ||
      (al_equal(k, 136n) || (al_equal(k, 56n) || (al_equal(k, 88n) || al_equal(k, 184n))))
    )
  );
}

/** Keep only GC-/call-invariant entries (`s104:`, `ref:`, and `shl3:`) from dom-prop `ptr-m` across merges and calls. */
export function xaAirOptDpKeepPtrInv(ks: unknown, ptrM: unknown, out: unknown): unknown {
  if ((ks === null)) {
    return out;
  } else {
    const k = head(ks);
    return xaAirOptDpKeepPtrInv(tail(ks), ptrM, (
      (stringp(k) &&
        (((al_len(k) >= 5n) &&
            (al_truthy(stringEqAt(k, 0n, "s104:")) || al_truthy(stringEqAt(k, 0n, "shl3:")))) ||
          ((al_len(k) >= 4n) && al_truthy(stringEqAt(k, 0n, "ref:")))))
        ? mapPut(out, k, (ptrM.get(k) ?? null))
        : out
    ));
  }
}

/** Retain immutable `"vl:"` (fixed-length vector element count) keys across dominator merges without extending `"vb:"` live ranges across loops. */
export function xaAirOptDpKeepVl(addM: unknown): unknown {
  return al_map_fold(((out, k, v) => {
    if ((stringp(k) &&
      (al_len(k) >= 3n) &&
      (al_truthy(stringEqAt(k, 0n, "vl:")) || al_truthy(stringEqAt(k, 0n, "vb:"))))) {
      return mapPut(out, k, v);
    } else {
      return out;
    }
  }), new Map(), addM);
}

/**
 * Propagate non-negative `srng` bounds from `(l.shl base 3)` (`"shl3:<v>" -> base` in `ptr-m`) back to `base`.
 * Sound because `"shl3:"` is recorded only for fit61 `base` (`base * 8` cannot wrap signed i64).
 */
export function xaAirOptLDpSrngUnshl3Var(opnd: unknown, ptrM: unknown, srng: unknown): unknown {
  if (((al_len(ptrM) === 0n) || (!(al_eq(xaAirVOpTag(opnd), sym("var")))))) {
    return srng;
  } else {
    const vn = xaAirVOpArg1(opnd);
    const base = (ptrM.get(("shl3:" + vn)) ?? null);
    const rv = ((base === null) ? null : (srng.get(vn) ?? null));
    if ((rv === null)) {
      return srng;
    } else {
      const lo = head(rv);
      const hi = tail(rv);
      const blo = (
        ((!(lo === null)) && (lo >= 0n) && (lo <= 1152921504606846968n))
          ? (al_wrap((lo + 7n)) >> 3n)
          : null
      );
      const bhi = (((!(hi === null)) && (hi >= 0n) && (hi <= 1152921504606846975n)) ? (hi >> 3n) : null);
      if (((blo === null) && (bhi === null))) {
        return srng;
      } else {
        return xaAirOptLDpSrngTighten(srng, base, blo, bhi);
      }
    }
  }
}

/** Apply `xa-air-opt-l-dp-srng-edge` and project any tightened `shl3:` bounds back to their unshifted base vars. */
export function xaAirOptLDpSrngEdgeShl(cinfo: unknown, pol: unknown, valtbl: unknown, ptrM: unknown, srng: unknown): unknown {
  const s1 = xaAirOptLDpSrngEdge(cinfo, pol, valtbl, srng);
  if ((al_eq(s1, srng) || (al_len(ptrM) === 0n))) {
    return s1;
  } else {
    return xaAirOptLDpSrngUnshl3Var(nth(2n, cinfo), ptrM, xaAirOptLDpSrngUnshl3Var(nth(1n, cinfo), ptrM, s1));
  }
}

/**
 * True when runtime routine `rtn` returns a packed fixed-length vector with identical subtag and element count as arg 0.
 * Plain `rt_{fbip,b}_vec_set` are excluded because `rt_vec_set_raw` converts raw structs (subtags 120/152) to subtag 104.
 */
export function xaAirOptDpLenPresRtP(rtn: unknown): unknown {
  return (
    stringp(rtn) &&
    (
      al_equal(rtn, "rt_fbip_u8_vec_set") ||
      (
        al_equal(rtn, "rt_b_u8_vec_set") ||
        (
          al_equal(rtn, "rt_fbip_u8_vec_set_u16") ||
          (
            al_equal(rtn, "rt_b_u8_vec_set_u16") ||
            (
              al_equal(rtn, "rt_fbip_u8_vec_set_u32") ||
              (
                al_equal(rtn, "rt_b_u8_vec_set_u32") ||
                (
                  al_equal(rtn, "rt_fbip_u8_vec_set_u56") ||
                  (
                    al_equal(rtn, "rt_b_u8_vec_set_u56") ||
                    (
                      al_equal(rtn, "rt_fbip_u8_vec_copy") ||
                      (
                        al_equal(rtn, "rt_b_u8_vec_copy") ||
                        (
                          al_equal(rtn, "rt_fbip_u8_vec_fill") ||
                          (
                            al_equal(rtn, "rt_b_u8_vec_fill") ||
                            (
                              al_equal(rtn, "rt_fbip_u8_vec_copy_str") ||
                              (
                                al_equal(rtn, "rt_b_u8_vec_copy_str") ||
                                (
                                  al_equal(rtn, "rt_fbip_i64_vec_set") ||
                                  (
                                    al_equal(rtn, "rt_b_i64_vec_set") ||
                                    (
                                      al_equal(rtn, "rt_fbip_f64_vec_set") ||
                                      (
                                        al_equal(rtn, "rt_b_f64_vec_set") ||
                                        (
                                          al_equal(rtn, "rt_fbip_i32_vec_set") ||
                                          (
                                            al_equal(rtn, "rt_b_i32_vec_set") ||
                                            (al_equal(rtn, "rt_fbip_f32_vec_set") || al_equal(rtn, "rt_b_f32_vec_set"))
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

/** Resolve `v` through `ref:` in `pm` (returns `v` when absent). */
export function xaAirOptDpRefGet(v: unknown, pm: unknown): unknown {
  const r = ((al_len(pm) > 0n) ? (pm.get(("ref:" + v)) ?? null) : null);
  if ((r === null)) {
    return v;
  } else {
    return r;
  }
}

/** Sole `blk-ref` edge argument list from block `pid` to block named `tname`, else nil. */
export function xaAirOptDpPredEargs(pid: unknown, tname: unknown, blocks: unknown): unknown {
  const tm = xaAirBlkTerm(al_vec_ref(blocks, pid));
  const op = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
  const as = ((tm === null) ? null : xaAirTermArgs(tm));
  if ((al_equal(op, "jump") &&
    pairp(as) &&
    al_eq(xaAirVOpTag(head(as)), sym("blk-ref")) &&
    al_equal(xaAirVOpArg1(head(as)), tname))) {
    return xaAirVOpArg2(head(as));
  } else if ((al_equal(op, "br") && pairp(as) && pairp(tail(as)) && pairp(tail(tail(as))))) {
    const t1 = nth(1n, as);
    const f1 = nth(2n, as);
    const mt = (al_eq(xaAirVOpTag(t1), sym("blk-ref")) && al_equal(xaAirVOpArg1(t1), tname));
    const mf = (al_eq(xaAirVOpTag(f1), sym("blk-ref")) && al_equal(xaAirVOpArg1(f1), tname));
    if ((al_truthy(mt) && (!al_truthy(mf)))) {
      return xaAirVOpArg2(t1);
    } else if ((al_truthy(mf) && (!al_truthy(mt)))) {
      return xaAirVOpArg2(f1);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Common dominating `ref:` root for parameter index `j` across all predecessors `ps` (using `exit-m`), or nil. */
export function xaAirOptDpJoinParamRoot(ps: unknown, j: unknown, tname: unknown, blocks: unknown, exitM: unknown, root: unknown): unknown {
  if ((ps === null)) {
    return root;
  } else {
    const pid = head(ps);
    const est = (exitM.get(pid) ?? null);
    const ea = ((est === null) ? null : xaAirOptDpPredEargs(pid, tname, blocks));
    const arg = ((pairp(ea) && (j < xaListLen(ea))) ? nth(j, ea) : null);
    if ((!(pairp(arg) && al_eq(xaAirVOpTag(arg), sym("var"))))) {
      return null;
    } else {
      const r = xaAirOptDpRefGet(xaAirVOpArg1(arg), al_at(est, 4n));
      if (((root === null) || al_equal(root, r))) {
        return xaAirOptDpJoinParamRoot(tail(ps), j, tname, blocks, exitM, r);
      } else {
        return null;
      }
    }
  }
}

/** Bind `ref:<param> -> root` in `pm` for `val` parameters of DAG join `blk` whose preds agree on a known `st0` root. */
export function xaAirOptDpJoinRefs(params: unknown, j: unknown, ps: unknown, tname: unknown, blocks: unknown, exitM: unknown, pm: unknown, am: unknown): unknown {
  if ((params === null)) {
    return pm;
  } else {
    const p = head(params);
    const ty = al_str(xaAirVParamType(p));
    const r = (al_equal(ty, "val") ? xaAirOptDpJoinParamRoot(ps, j, tname, blocks, exitM, null) : null);
    const ok = (al_bool((!(r === null))) && (al_bool(pm.has(("s104:" + r))) || al_bool(am.has(("vl:" + r)))));
    return xaAirOptDpJoinRefs(tail(params), al_wrap((j + 1n)), ps, tname, blocks, exitM, (al_truthy(ok) ? mapPut(pm, ("ref:" + xaAirVParamName(p)), r) : pm), am);
  }
}

/** Bind `ref:<param> -> root(arg)` in `pm` for single-predecessor `val` block parameters. */
export function xaAirOptDpBindParamRefs(params: unknown, ea: unknown, pm: unknown): unknown {
  if (((params === null) || (ea === null))) {
    return pm;
  } else {
    const p = head(params);
    const a = head(ea);
    return xaAirOptDpBindParamRefs(tail(params), tail(ea), (
      (al_equal(al_str(xaAirVParamType(p)), "val") && al_eq(xaAirVOpTag(a), sym("var")))
        ? mapPut(pm, ("ref:" + xaAirVParamName(p)), xaAirOptDpRefGet(xaAirVOpArg1(a), pm))
        : pm
    ));
  }
}

/** True when `ins` is a pure, non-trapping, non-pinned, GC-free instruction safe to clone inside a PWF store chain. */
// local
function xaAirPwfChainInstP(ins: unknown): unknown {
  const op = xaAirPwfOp(ins);
  const ds = xaAirInstDsts(ins);
  return (
    al_truthy(xaAirPwfSafeOpP(op))
      ? (
        al_bool((!al_truthy(xaAirR1PinnedInstP(ins)))) &&
        (
          al_bool((!(al_equal(op, "l.sdiv") ||
            al_equal(op, "l.srem") ||
            al_equal(op, "l.udiv") ||
            al_equal(op, "l.urem")))) &&
          (al_bool((ds === null)) || al_bool((tail(ds) === null)))
        )
      )
      : null
  );
}

/** True when every instruction in `insts[i..n)` satisfies `xa-air-pwf-chain-inst-p`. */
// local
function xaAirPwfChainInstsOkP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaAirPwfChainInstP(xaAirVInstAt(insts, i)))) {
    return xaAirPwfChainInstsOkP(insts, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** Target `(tid . args)` of unconditional `(jump (blk-ref name args))` with exact arity `nargs`, else nil. */
// local
function xaAirPwfJumpTgt(blk: unknown, blkidx: unknown, nargs: unknown): unknown {
  const tm = xaAirBlkTerm(blk);
  const ta = ((tm === null) ? null : xaAirTermArgs(tm));
  if (((!(tm === null)) &&
    al_equal(al_str(xaAirTermOp(tm)), "jump") &&
    (xaListLen(ta) === 1n) &&
    al_eq(xaAirVOpTag(head(ta)), sym("blk-ref")) &&
    (xaListLen(xaAirVOpArg2(head(ta))) === nargs))) {
    return cons((blkidx.get(xaAirVOpArg1(head(ta))) ?? null), xaAirVOpArg2(head(ta)));
  } else {
    return null;
  }
}

/** Fast-store tail `(j-id . p-extra-or-nil)` of site `s`: accepts 1-block `P -> J(v)` or 2-block `P -> P2 -> J(v)`. */
// local
function xaAirPwfPTail(p: unknown, v: unknown, blocks: unknown, blkidx: unknown, preds: unknown, irr: unknown): unknown {
  const jp1 = xaAirPwfJumpTgt(al_vec_ref(blocks, p), blkidx, 1n);
  if ((pairp(jp1) && numberp(head(jp1)) && al_equal(xaAirPwfVar(head(tail(jp1))), v))) {
    return cons(head(jp1), null);
  } else {
    const jp0 = xaAirPwfJumpTgt(al_vec_ref(blocks, p), blkidx, 0n);
    const p2 = ((pairp(jp0) && numberp(head(jp0))) ? head(jp0) : null);
    const ep = (((p2 === null) || irr.has(p2)) ? null : xaAirPwfSolePred(preds, p2));
    const b2 = ((pairp(ep) && (nth(0n, ep) === p)) ? al_vec_ref(blocks, p2) : null);
    const jp2 = ((b2 === null) ? null : xaAirPwfJumpTgt(b2, blkidx, 1n));
    if ((pairp(jp2) &&
      numberp(head(jp2)) &&
      al_equal(xaAirPwfVar(head(tail(jp2))), v) &&
      (xaAirBlkParams(b2) === null) &&
      (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b2), "handler")))) &&
      al_truthy(xaAirPwfChainInstsOkP(xaAirBlkInsts(b2), 0n, xaAirVNinsts(xaAirBlkInsts(b2)))))) {
      return cons(head(jp2), p2);
    } else {
      return null;
    }
  }
}

/** Join info `(j-id j-param p-extra-or-nil)` of site `s` when `P` (1 or 2 blocks) and `F` join into 2-pred val-param `J`. */
// local
function xaAirPwfSiteJoin(s: unknown, blocks: unknown, blkidx: unknown, preds: unknown, irr: unknown): unknown {
  const p = nth(2n, s);
  const f = nth(3n, s);
  const v = nth(4n, s);
  const pt = xaAirPwfPTail(p, v, blocks, blkidx, preds, irr);
  const jf = xaAirPwfJumpTgt(al_vec_ref(blocks, f), blkidx, 1n);
  if ((pairp(pt) && pairp(jf) && numberp(head(jf)) && al_equal(head(pt), head(jf)))) {
    const j = head(pt);
    const jb = al_vec_ref(blocks, j);
    const ps = xaAirBlkParams(jb);
    const es = (preds.get(j) ?? null);
    if (((xaListLen(ps) === 1n) &&
      al_equal(al_str(xaAirVParamType(head(ps))), "val") &&
      (xaListLen(es) === 2n) &&
      (!irr.has(j)) &&
      (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(jb), "handler")))))) {
      return [j, xaAirVParamName(head(ps)), tail(pt)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Next site `(s2 j-in j-out p2-extra-or-nil)` linked after `s` through `J` (and optional `J -> H2`), else nil. */
// local
function xaAirPwfChainNext(s: unknown, blocks: unknown, blkidx: unknown, preds: unknown, irr: unknown, uses: unknown, hsite: unknown): unknown {
  const jn = xaAirPwfSiteJoin(s, blocks, blkidx, preds, irr);
  if ((jn === null)) {
    return null;
  } else {
    const j = nth(0n, jn);
    const vj = nth(1n, jn);
    const jb = al_vec_ref(blocks, j);
    const ji = xaAirBlkInsts(jb);
    const jni = xaAirVNinsts(ji);
    const s2a = (hsite.get(j) ?? null);
    const h2 = ((!(s2a === null)) ? j : (al_truthy(xaAirPwfChainInstsOkP(ji, 0n, jni)) ? (() => {
      const jt = xaAirPwfJumpTgt(jb, blkidx, 0n);
      const t0 = (pairp(jt) ? head(jt) : null);
      const ep = ((numberp(t0) && (!irr.has(t0))) ? xaAirPwfSolePred(preds, t0) : null);
      if ((numberp(t0) &&
        (!((hsite.get(t0) ?? null) === null)) &&
        pairp(ep) &&
        (nth(0n, ep) === j) &&
        (xaAirBlkParams(al_vec_ref(blocks, t0)) === null) &&
        (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, t0)), "handler")))))) {
        return t0;
      } else {
        return null;
      }
    })() : null));
    const s2 = ((h2 === null) ? null : (hsite.get(h2) ?? null));
    if (((s2 === null) ||
      (h2 === nth(0n, s)) ||
      (!(al_equal(nth(4n, s2), vj))) ||
      (!(al_eq(nth(5n, s2), nth(5n, s)))) ||
      irr.has(nth(2n, s2)) ||
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, nth(2n, s2))), "handler")))) {
      return null;
    } else {
      const jn2 = xaAirPwfSiteJoin(s2, blocks, blkidx, preds, irr);
      const hb2 = al_vec_ref(blocks, h2);
      const hi2 = xaAirBlkInsts(hb2);
      const hn2 = xaAirVNinsts(hi2);
      const k2 = xaAirPwfSbTail(hi2, xaAirPwfVar(head(xaAirTermArgs(xaAirBlkTerm(hb2)))), uses);
      const pi2 = xaAirBlkInsts(al_vec_ref(blocks, nth(2n, s2)));
      if (((!(jn2 === null)) &&
        (!(nth(0n, jn2) === j)) &&
        al_truthy(xaAirPwfChainInstsOkP(hi2, 0n, al_wrap((hn2 - k2)))) &&
        al_truthy(xaAirPwfChainInstsOkP(pi2, 0n, xaAirVNinsts(pi2))))) {
        return [s2, j, nth(0n, jn2), nth(2n, jn2)];
      } else {
        return null;
      }
    }
  }
}

/** Map `h -> site` for all sites. */
// local
function xaAirPwfHsiteMap(sites: unknown, m: unknown): unknown {
  if ((sites === null)) {
    return m;
  } else {
    return xaAirPwfHsiteMap(tail(sites), mapPut(m, nth(0n, head(sites)), head(sites)));
  }
}

/** Build edge maps `(next-m . prev-m)` over `sites` keyed by site `h`. */
// local
function xaAirPwfChainEdges(sites: unknown, blocks: unknown, blkidx: unknown, preds: unknown, irr: unknown, uses: unknown, hsite: unknown, nm: unknown, pm: unknown): unknown {
  if ((sites === null)) {
    return cons(nm, pm);
  } else {
    const s = head(sites);
    const nx = xaAirPwfChainNext(s, blocks, blkidx, preds, irr, uses, hsite);
    if ((nx === null)) {
      return xaAirPwfChainEdges(tail(sites), blocks, blkidx, preds, irr, uses, hsite, nm, pm);
    } else {
      return xaAirPwfChainEdges(tail(sites), blocks, blkidx, preds, irr, uses, hsite, mapPut(nm, nth(0n, s), nx), mapPut(pm, nth(0n, head(nx)), true));
    }
  }
}

/** Follow chain links from `s` into `((s j-in j-out p2-extra) ...)`, returning list in order. */
// local
function xaAirPwfChainWalk(s: unknown, nm: unknown, seen: unknown, acc: unknown): unknown {
  const nx = (nm.get(nth(0n, s)) ?? null);
  if (((nx === null) || seen.has(nth(0n, head(nx))))) {
    return reverse(acc);
  } else {
    return xaAirPwfChainWalk(head(nx), nm, mapPut(seen, nth(0n, head(nx)), true), cons(nx, acc));
  }
}

/** Block IDs belonging to tail steps `steps` (`((s_i j_prev j_out p_extra) ...)`), deduplicated for local-use counting. */
// local
function xaAirPwfChainBlks(steps: unknown, acc: unknown): unknown {
  if ((steps === null)) {
    return acc;
  } else {
    const st = head(steps);
    const s = nth(0n, st);
    const jp = nth(1n, st);
    const px = nth(3n, st);
    const h = nth(0n, s);
    const acc0 = ((px === null) ? acc : cons(px, acc));
    const acc1 = cons(h, cons(nth(1n, s), cons(nth(2n, s), cons(nth(3n, s), acc0))));
    const acc2 = ((jp === h) ? acc1 : cons(jp, acc1));
    return xaAirPwfChainBlks(tail(steps), xaRevPrepend(nth(6n, s), acc2));
  }
}

/** True when every dst defined in `insts[i..n)` has all function uses inside `lu`. */
// local
function xaAirPwfChainNoescInsts(insts: unknown, i: unknown, n: unknown, uses: unknown, lu: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const d = xaAirPwfDst(xaAirVInstAt(insts, i));
    if (((!(d === null)) && (!(al_equal((uses.get(d) ?? null), (lu.get(d) ?? null)))))) {
      return null;
    } else {
      return xaAirPwfChainNoescInsts(insts, al_wrap((i + 1n)), n, uses, lu);
    }
  }
}

/** True when no SSA value defined in cloned `J_prev`/`H_i`/`P_i`/`P_extra` of `steps` escapes outside `lu`. */
// local
function xaAirPwfChainNoescP(steps: unknown, blocks: unknown, uses: unknown, lu: unknown): unknown {
  if ((steps === null)) {
    return true;
  } else {
    const st = head(steps);
    const s = nth(0n, st);
    const jp = nth(1n, st);
    const px = nth(3n, st);
    const h = nth(0n, s);
    const ji = ((jp === h) ? null : xaAirBlkInsts(al_vec_ref(blocks, jp)));
    const hb = al_vec_ref(blocks, h);
    const hi = xaAirBlkInsts(hb);
    const hn = xaAirVNinsts(hi);
    const k = xaAirPwfSbTail(hi, xaAirPwfVar(head(xaAirTermArgs(xaAirBlkTerm(hb)))), uses);
    const pi = xaAirBlkInsts(al_vec_ref(blocks, nth(2n, s)));
    const pxi = ((px === null) ? null : xaAirBlkInsts(al_vec_ref(blocks, px)));
    if ((al_equal((uses.get(nth(4n, s)) ?? null), (lu.get(nth(4n, s)) ?? null)) &&
      ((ji === null) || al_truthy(xaAirPwfChainNoescInsts(ji, 0n, xaAirVNinsts(ji), uses, lu))) &&
      al_truthy(xaAirPwfChainNoescInsts(hi, 0n, al_wrap((hn - k)), uses, lu)) &&
      al_truthy(xaAirPwfChainNoescInsts(pi, 0n, xaAirVNinsts(pi), uses, lu)) &&
      ((pxi === null) || al_truthy(xaAirPwfChainNoescInsts(pxi, 0n, xaAirVNinsts(pxi), uses, lu))))) {
      return xaAirPwfChainNoescP(tail(steps), blocks, uses, lu);
    } else {
      return null;
    }
  }
}

/** Clone `insts[i..n)` with fresh `pfc_*` destinations, operand map `sub`, and rewritten `len-of` facts, returning `(rev-acc sub fl)`. */
// local
function xaAirPwfCloneInsts(insts: unknown, i: unknown, n: unknown, sub: unknown, fl: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [acc, sub, fl];
  } else {
    const ins = xaAirVInstAt(insts, i);
    const ds = xaAirInstDsts(ins);
    const nargs = xaAirOptSubstOps(xaAirInstArgs(ins), sub, null);
    const fs = xaAirInstFacts(ins);
    const nfs = (
      (pairp(fs) && al_truthy(xaAirOptSubstFactsNeedP(fs, sub)))
        ? xaAirOptSubstFacts(fs, sub, null)
        : fs
    );
    if ((ds === null)) {
      return xaAirPwfCloneInsts(insts, al_wrap((i + 1n)), n, sub, fl, cons(xaAirMkInst(null, xaAirInstOp(ins), nargs, nfs, xaAirInstSrc(ins), xaAirInstAttrs(ins)), acc));
    } else {
      const d0 = head(ds);
      const old = xaAirVDstName(d0);
      const fr = xaAirPwfFresh("pfc_", fl);
      const nw = head(fr);
      const ni = xaAirMkInst(
        [[nw, xaAirVDstType(d0)]],
        xaAirInstOp(ins),
        nargs,
        nfs,
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirPwfCloneInsts(insts, al_wrap((i + 1n)), n, mapPut(sub, old, [sym("var"), nw]), tail(fr), cons(ni, acc));
    }
  }
}

/** Append cloned `J_prev`/`H_i`/`P_i`/`P_extra` instructions of `steps` onto `acc` (reversed), mapping `v_i -> v0`. */
// local
function xaAirPwfFuseSteps(steps: unknown, blocks: unknown, uses: unknown, v0: unknown, sub: unknown, fl: unknown, acc: unknown, lastJ: unknown): unknown {
  if ((steps === null)) {
    return [acc, fl, lastJ];
  } else {
    const st = head(steps);
    const s = nth(0n, st);
    const jp = nth(1n, st);
    const px = nth(3n, st);
    const h = nth(0n, s);
    const sub0 = mapPut(sub, nth(4n, s), [sym("var"), v0]);
    const r0 = (
      (jp === h)
        ? [acc, sub0, fl]
        : (() => {
          const ji = xaAirBlkInsts(al_vec_ref(blocks, jp));
          return xaAirPwfCloneInsts(ji, 0n, xaAirVNinsts(ji), sub0, fl, acc);
        })()
    );
    const hb = al_vec_ref(blocks, h);
    const hi = xaAirBlkInsts(hb);
    const hn = xaAirVNinsts(hi);
    const k = xaAirPwfSbTail(hi, xaAirPwfVar(head(xaAirTermArgs(xaAirBlkTerm(hb)))), uses);
    const r1 = xaAirPwfCloneInsts(hi, 0n, al_wrap((hn - k)), nth(1n, r0), nth(2n, r0), nth(0n, r0));
    const pi = xaAirBlkInsts(al_vec_ref(blocks, nth(2n, s)));
    const r2 = xaAirPwfCloneInsts(pi, 0n, xaAirVNinsts(pi), nth(1n, r1), nth(2n, r1), nth(0n, r1));
    const r3 = (
      (px === null)
        ? r2
        : (() => {
          const pxi = xaAirBlkInsts(al_vec_ref(blocks, px));
          return xaAirPwfCloneInsts(pxi, 0n, xaAirVNinsts(pxi), nth(1n, r2), nth(2n, r2), nth(0n, r2));
        })()
    );
    return xaAirPwfFuseSteps(tail(steps), blocks, uses, v0, nth(1n, r3), nth(2n, r3), nth(0n, r3), nth(2n, st));
  }
}

/** Fuse straight-line chains (`>= 3` sites) in `sites` into single check-free fast-path blocks (`(hmap . fl)`). */
// local
function xaAirPwfFuseLoop(sites: unknown, blocks: unknown, blkidx: unknown, preds: unknown, irr: unknown, uses: unknown, nm: unknown, pm: unknown, hmap: unknown, fl: unknown): unknown {
  if ((sites === null)) {
    return cons(hmap, fl);
  } else {
    const s = head(sites);
    const h = nth(0n, s);
    if ((pm.has(h) || (!nm.has(h)))) {
      return xaAirPwfFuseLoop(tail(sites), blocks, blkidx, preds, irr, uses, nm, pm, hmap, fl);
    } else {
      const steps = xaAirPwfChainWalk(s, nm, mapPut(new Map(), h, true), null);
      if ((xaListLen(steps) < 2n)) {
        return xaAirPwfFuseLoop(tail(sites), blocks, blkidx, preds, irr, uses, nm, pm, hmap, fl);
      } else {
        const cbs = xaAirPwfChainBlks(steps, null);
        const lu = xaAirPwfLocalUses(blocks, cbs, new Map());
        const jn1 = xaAirPwfSiteJoin(s, blocks, blkidx, preds, irr);
        if (((jn1 === null) || (!(al_truthy(xaAirPwfChainNoescP(steps, blocks, uses, lu)))))) {
          return xaAirPwfFuseLoop(tail(sites), blocks, blkidx, preds, irr, uses, nm, pm, hmap, fl);
        } else {
          const p1 = ((nth(2n, jn1) === null) ? nth(2n, s) : nth(2n, jn1));
          const pb1 = al_vec_ref(blocks, p1);
          const pi1 = xaAirBlkInsts(pb1);
          const v0 = nth(4n, s);
          const initAcc = xaAirOptLicmVecToList(pi1, al_wrap((xaAirVNinsts(pi1) - 1n)), null);
          const fr = xaAirPwfFuseSteps(steps, blocks, uses, v0, new Map(), fl, reverse(initAcc), -1n);
          const jk = nth(2n, fr);
          const nterm = xaAirMkTerm(
            "jump",
            [[sym("blk-ref"), xaAirBlkName(al_vec_ref(blocks, jk)), [[sym("var"), v0]]]],
            xaAirTermSrc(xaAirBlkTerm(pb1)),
            null
          );
          const np1 = xaAirMkBlk(
            p1,
            xaAirBlkName(pb1),
            xaAirBlkParams(pb1),
            xaAirListToVec(reverse(nth(0n, fr))),
            nterm,
            xaAirBlkAttrs(pb1)
          );
          const hm1 = mapPut(xaAirPwfColdIds(cbs, blocks, hmap), p1, np1);
          return xaAirPwfFuseLoop(tail(sites), blocks, blkidx, preds, irr, uses, nm, pm, hm1, nth(1n, fr));
        }
      }
    }
  }
}

/**
 * Fuse straight-line chains of `>= 3` inline FBIP updates on one container into a single check-free fast block
 * (slow path falls through the untouched original chain, marked `"pwf-cold"`). Returns `fn` unchanged if none match.
 */
export function xaAirPwfFuseChains(fn: unknown, blocks: unknown, nb: unknown, blkidx: unknown, preds: unknown, irr: unknown, uses: unknown, sites: unknown): unknown {
  const hsite = xaAirPwfHsiteMap(sites, new Map());
  const ep = xaAirPwfChainEdges(sites, blocks, blkidx, preds, irr, uses, hsite, new Map(), new Map());
  if ((al_len(head(ep)) === 0n)) {
    return fn;
  } else {
    const fr = xaAirPwfFuseLoop(sites, blocks, blkidx, preds, irr, uses, head(ep), tail(ep), new Map(), [0n, null, xaAirFnValtbl(fn), blkidx, new Map()]);
    if ((al_len(head(fr)) === 0n)) {
      return fn;
    } else {
      return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, xaAirPwfAssemble(blocks, 0n, nb, head(fr), null, null)));
    }
  }
}

/**
 * Loop BCE fixtures: a tagged-IV vector loop (versioned), a loop-varying vector (kept), a long exit continuation
 * reading header values (exit repair), and a shared exit path (cloned with the header's dominator subtree).
 */
export function xaAirOptLoopStBceSrc(): unknown {
  return ("  (func lp_bce ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix))) -> (val)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix))) (jump (hdr i acc)))\n" + "    (block hdr ((bi val (fix)) (ba val (fix))) (attrs loop-header) (= (x i64) (l.val.bits bi))\n" + "      (= (lim i64) (l.val.bits n)) (= (c b1) (l.lt x lim)) (br c body done)) (block body ()\n" + "      (= (x8 i64) (l.add x (i 8))) (= (nx val) (l.fix.word x8) (attr tag0 t)) (= (ix i64) (l.sar x (i 3)))\n" + "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult ix ln)) (br ok rd oob)) (block rd ()\n" + "      (= (w i64) (l.loadx (type i64) v ix (i 8) (i 11))) (= (ws i64) (l.shl w (i 3)))\n" + "      (= (ab i64) (l.val.bits ba)) (= (s i64) (l.add ab ws)) (= (na val) (l.fix.word s) (attr tag0 t))\n" + "      (jump (hdr nx na))) (block oob () (attrs cold) (trap (sym bounds))) (block done () (ret ba)))\n" + "  (func lp_var ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64)) -> (i64)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64)) (jump (hdr (i 0) (i 0) v)))\n" + "    (block hdr ((i i64) (acc i64) (cv val ((kind i64-vec)))) (attrs loop-header) (= (c b1) (l.lt i n))\n" + "      (br c body done)) (block body () (= (ln i64) (l.load (type i64) cv (i 3))) (= (ok b1) (l.ult i ln))\n" + "      (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) cv i (i 8) (i 11)))\n" + "      (= (a2 i64) (l.add acc e)) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2 w))) (block oob () (attrs cold)\n" + "      (trap (sym bounds))) (block done () (ret acc)))\n" + "  (func lp_exit ((v val ((kind i64-vec))) (n i64)) -> (i64) (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind i64-vec))) (n i64)) (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n" + "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult i ln)) (br ok rd oob)) (block rd ()\n" + "      (= (e i64) (l.loadx (type i64) v i (i 8) (i 11))) (= (a2 i64) (l.add acc e))\n" + "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block oob () (attrs cold) (trap (sym bounds)))\n" + "    (block done () (= (r i64) (l.add acc i)) (jump (lc0 r)))\n" + xaAirOptLoopStChain(0n, 44n, "") + "    (block fin ((r2 i64)) (ret r2))) (func lp_pass ((v val ((kind i64-vec))) (n i64)) -> (i64)\n" + "    (attrs (effects read trap div noreturn) loop-opt) (block entry ((v val ((kind i64-vec))) (n i64))\n" + "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n" + "      (br c body done)) (block body () (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult i ln))\n" + "      (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) v i (i 8) (i 11))) (= (z b1) (l.eq e (i 0)))\n" + "      (br z pass cont)) (block pass () (jump done)) (block cont () (= (a2 i64) (l.add acc e))\n" + "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block oob () (attrs cold) (trap (sym bounds)))\n" + "    (block done ()\n" + "      (ret acc)))\n");
}

/**
 * A chain of `n` pass-through blocks `lc<k>` forwarding one `i64` to `fin`, so the exit continuation of `lp_exit` is
 * too large to clone and the exit-parameter repair runs instead.
 */
export function xaAirOptLoopStChain(k: bigint, n: bigint, acc: unknown): unknown {
  if ((k >= n)) {
    return acc;
  } else {
    const nxt = ((al_wrap((k + 1n)) === n) ? "fin" : ("lc" + numberToString(al_wrap((k + 1n)))));
    return xaAirOptLoopStChain(al_wrap((k + 1n)), n, (acc + ("    (block lc" + (numberToString(k) + (" ((x" + (numberToString(k) + (" i64))\n      (jump (" + (nxt + (" x" + (numberToString(k) + ")))\n"))))))))));
  }
}

/**
 * Strength-reduction and unrolling fixtures: `i * 24` beside a store (reduced, not unrolled), the variant `i * i`
 * beside a store (kept), a tiny pure loop (unrolled 4x), and a zero-step loop (untouched).
 */
export function xaAirOptLoopStSrSrc(): unknown {
  return ("  (func lp_lsr ((p ptr) (n i64)) -> (i64) (attrs (effects read write trap div noreturn) loop-opt)\n" + "    (block entry ((p ptr) (n i64)) (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n" + "      (= (tm i64) (l.mul i (i 24))) (= (a2 i64) (l.add acc tm)) (l.store (type i64) p (i 0) a2)\n" + "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block done () (ret acc)))\n" + "  (func lp_sqr ((p ptr) (n i64)) -> (i64) (attrs (effects read write trap div noreturn) loop-opt)\n" + "    (block entry ((p ptr) (n i64)) (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n" + "      (= (tm i64) (l.mul i i)) (= (a2 i64) (l.add acc tm)) (l.store (type i64) p (i 0) a2)\n" + "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block done () (ret acc)))\n" + "  (func lp_unroll ((n i64)) -> (i64) (attrs (effects div) loop-opt) (block entry ((n i64))\n" + "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n" + "      (br c body done)) (block body () (= (sq i64) (l.mul i i)) (= (a2 i64) (l.add acc sq))\n" + "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block done () (ret acc)))\n" + "  (func lp_step0 ((n i64)) -> (i64) (attrs (effects div) loop-opt) (block entry ((n i64))\n" + "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n" + "      (br c body done)) (block body () (= (sq i64) (l.mul i i)) (= (a2 i64) (l.add acc sq))\n" + "      (= (i2 i64) (l.add i (i 0))) (jump (hdr i2 a2))) (block done ()\n" + "      (ret acc)))\n");
}

/**
 * Writable-versioning fixtures (inverted `l.ge` guards): an f64 fill through an inline setter site on a
 * loop-carried vector (versioned, its sandbox, ownership and bounds checks forced in the fast clone), the same fill
 * with an allocation in the body (bounds versioned, ownership checks kept), the fill over constant bounds 0..100 with
 * a loop-invariant `l.fadd` (the short-trip test folds, so LICM hoists the invariant into the dispatch's second block,
 * which ACR revocation must keep), and an i64 IV read loop with `j + 2` and `m - i` indices (both checks versioned).
 */
export function xaAirOptLoopStWfSrc(): unknown {
  return (xaAirOptLoopStFill("lp_wf", "(v val ((kind f64-vec))) (i val (fix)) (n val (fix))", "(jump (hdr v i))", "(= (lim i64) (l.val.bits n))", "lim", "(= (fv f64) (l.cvt.f64.i64 ix))", "") + xaAirOptLoopStFill("lp_wfa", "(v val ((kind f64-vec))) (i val (fix)) (n val (fix))", "(jump (hdr v i))", "(= (lim i64) (l.val.bits n))", "lim", "(= (fv f64) (l.cvt.f64.i64 ix))", "(= (junk ptr) (l.alloc (i 16) (i 4312))) (l.store (type f64) junk (i 8) fv) (= (jv val) (l.tag junk (i 5)))") + xaAirOptLoopStFill("lp_const", "(v val ((kind f64-vec))) (scale f64)", "(= (z val) (l.fix.word (i 0)) (attr tag0 t)) (jump (hdr v z))", "", "(i 100)", "(= (fv0 f64) (l.cvt.f64.i64 ix)) (= (fv1 f64) (l.fadd scale (f 1.25))) (= (fv f64) (l.fmul fv0 fv1))", "") + xaAirOptLoopStScaledSrc() + xaAirOptLoopStR4Src() + "  (func lp_off ((v val ((kind i64-vec))) (m i64) (n i64)) -> (i64)\n" + "    (attrs (effects read trap div noreturn) loop-opt) (block entry ((v val ((kind i64-vec))) (m i64) (n i64))\n" + "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.ge i n))\n" + "      (br c done body)) (block body () (= (j i64) (l.add i (i 2))) (= (ln i64) (l.load (type i64) v (i 3)))\n" + "      (= (ok b1) (l.ult j ln)) (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) v j (i 8) (i 11)))\n" + "      (= (k i64) (l.sub m i)) (= (ok2 b1) (l.ult k ln)) (br ok2 rd2 oob)) (block rd2 ()\n" + "      (= (e2 i64) (l.loadx (type i64) v k (i 8) (i 11))) (= (a2 i64) (l.add acc e)) (= (a3 i64) (l.add a2 e2))\n" + "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a3))) (block oob () (attrs cold) (trap (sym bounds)))\n" + "    (block done () (ret acc))) (func lp_big ((p ptr) (n i64)) -> (i64)\n" + "    (attrs (effects read write trap div noreturn) loop-opt) (block entry ((p ptr) (n i64))\n" + "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n" + "      (br c body done)) (block body () (= (tm i64) (l.mul i (i -8116567392432202711)))\n" + "      (= (a2 i64) (l.add acc tm)) (l.store (type i64) p (i 0) a2) (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 a2))) (block done ()\n" + "      (ret acc)))\n");
}

/**
 * f64 fill fixture `name` (xa-air-opt-loop-st-wf-src) through an inline setter site: parameters `ps`, entry text
 * `ent`, header limit operand `lim` defined by `ld`, value text `fv` defining `fv`, and extra in-place block text `st`.
 */
export function xaAirOptLoopStFill(name: unknown, ps: unknown, ent: unknown, ld: unknown, lim: unknown, fv: unknown, st: unknown): unknown {
  return ("  (func " + name + " (" + ps + ") -> (val)\n" + "    (attrs (effects read write alloc move hp trap div) loop-opt)\n" + "    (block entry (" + ps + ")\n      " + ent + ")\n" + "    (block hdr ((out val ((kind f64-vec))) (bi val (fix))) (attrs loop-header)\n" + "      (= (x i64) (l.val.bits bi)) " + ld + "\n" + "      (= (c b1) (l.ge x " + lim + "))\n" + "      (br c done body))\n" + "    (block body ()\n" + "      (= (ix i64) (l.sar x (i 3))) " + fv + "\n" + "      (= (sb i64) (l.tc.load (type i64) (sym sandbox)))\n" + "      (= (sok b1) (l.ne sb (i 2)))\n" + "      (br sok probe slow))\n" + "    (block probe ()\n" + "      (= (vw i64) (l.val.bits out))\n" + "      (= (ob i64) (l.sub vw (i 5)))\n" + "      (= (own i64) (call.rt (sym rt_w1d_vec_writable) ob))\n" + "      (= (wok b1) (l.ne own (i 0)))\n" + "      (br wok bnd slow))\n" + "    (block bnd ()\n" + "      (= (ln i64) (l.load (type i64) out (i 3)))\n" + "      (= (inb b1) (l.ult ix ln))\n" + "      (br inb st slow))\n" + "    (block st ()\n      " + st + "\n" + "      (l.storex (type f64) out ix (i 8) (i 11) fv)\n" + "      (jump (join out)))\n" + "    (block slow () (attrs cold)\n" + "      (= (bx ptr) (l.alloc (i 16) (i 4312)))\n" + "      (l.store (type f64) bx (i 8) fv)\n" + "      (= (bv val) (l.tag bx (i 5)))\n" + "      (= (r val) (call.rt (sym rt_fbip_f64_vec_set) out bi bv))\n" + "      (jump (join r)))\n" + "    (block join ((o2 val))\n" + "      (= (x8 i64) (l.add x (i 8)))\n" + "      (= (nx val) (l.fix.word x8) (attr tag0 t))\n" + "      (jump (hdr o2 nx)))\n" + "    (block done ()\n" + "      (ret out)))\n");
}

/** A read checked on its raw tagged index against the length shifted left by 3, as packed reads lower: still versioned. */
export function xaAirOptLoopStScaledSrc(): unknown {
  return ("  (func lp_scaled ((v val ((kind f64-vec))) (n val (fix))) -> (f64)\n" + "    (attrs (effects read trap div noreturn) loop-opt) (block entry ((v val ((kind f64-vec))) (n val (fix)))\n" + "      (= (z val) (l.fix.word (i 0)) (attr tag0 t)) (jump (hdr z (f 0.0))))\n" + "    (block hdr ((bi val (fix)) (acc f64)) (attrs loop-header) (= (x i64) (l.val.bits bi))\n" + "      (= (lim i64) (l.val.bits n)) (= (c b1) (l.ge x lim)) (br c done body)) (block body ()\n" + "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ln8 i64) (l.shl ln (i 3))) (= (ok b1) (l.ult x ln8))\n" + "      (br ok rd oob)) (block rd () (= (e f64) (l.loadx (type f64) v x (i 1) (i 11)))\n" + "      (= (a2 f64) (l.fadd acc e)) (= (x8 i64) (l.add x (i 8))) (= (nx val) (l.fix.word x8) (attr tag0 t))\n" + "      (jump (hdr nx a2))) (block oob () (attrs cold) (trap (sym bounds))) (block done ()\n" + "      (ret acc)))\n");
}

/**
 * Guard-form fixtures: a two-latch radix-4-style loop (separated inner loop, IV guard below an invariant spine exit,
 * nested invariant offsets `b + j + q`, invariant stride `3 * j * s`), an `l.eq` guard with an invariant index, and an
 * inclusive offset guard `i + 2 <= n` over two coalesced reads: all versioned.
 */
export function xaAirOptLoopStR4Src(): unknown {
  return ("  (func lp_r4 ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64) (q i64) (s i64)) -> (i64)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64) (q i64) (s i64))\n" + "      (jump (hdr (i 0) (i 0) (i 0))))\n" + "    (block hdr ((b i64) (j i64) (acc i64)) (attrs loop-header) (= (c0 b1) (l.ge b n)) (br c0 done sp))\n" + "    (block sp () (= (c1 b1) (l.lt j q)) (br c1 body nxt))\n" + "    (block body () (= (i0 i64) (l.add b j)) (= (i1 i64) (l.add i0 q)) (= (i2 i64) (l.add i1 q))\n" + "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok0 b1) (l.ult i0 ln)) (br ok0 r0 oob))\n" + "    (block r0 () (= (e0 i64) (l.loadx (type i64) v i0 (i 8) (i 11))) (= (ok1 b1) (l.ult i1 ln)) (br ok1 r1 oob))\n" + "    (block r1 () (= (e1 i64) (l.loadx (type i64) v i1 (i 8) (i 11))) (= (ok2 b1) (l.ult i2 ln)) (br ok2 r2 oob))\n" + "    (block r2 () (= (e2 i64) (l.loadx (type i64) v i2 (i 8) (i 11))) (= (k i64) (l.mul j s))\n" + "      (= (k3 i64) (l.mul k (i 3))) (= (lw i64) (l.load (type i64) w (i 3))) (= (ok3 b1) (l.ult k3 lw)) (br ok3 r3 oob))\n" + "    (block r3 () (= (e3 i64) (l.loadx (type i64) w k3 (i 8) (i 11))) (= (a1 i64) (l.add acc e0))\n" + "      (= (a2 i64) (l.add a1 e1)) (= (a3 i64) (l.add a2 e2)) (= (a4 i64) (l.add a3 e3)) (= (j2 i64) (l.add j (i 1)))\n" + "      (jump (hdr b j2 a4)))\n" + "    (block nxt () (= (b2 i64) (l.add b q)) (jump (hdr b2 (i 0) acc)))\n" + "    (block oob () (attrs cold) (trap (sym bounds)))\n" + "    (block done () (ret acc)))\n" + xaAirOptLoopStG2("lp_eq", "(= (c b1) (l.eq i n)) (br c done body)", "m", "(= (i2 i64) (l.add i (i 1)))", "(i 0)") + xaAirOptLoopStG2("lp_inc", "(= (i2 i64) (l.add i (i 2))) (= (c b1) (l.le i2 n)) (br c body done)", "i", "", "(i 0)") + xaAirOptLoopStG2("lp_lmax", "(= (c b1) (l.le i (i 1152921504606846975))) (br c body done)", "i", "(= (i2 i64) (l.add i (i 1)))", "m") + xaAirOptLoopStG2("lp_lmin", "(= (i2 i64) (l.add i (i 1))) (= (c b1) (l.le i2 (i -1152921504606846976))) (br c body done)", "i", "", "m") + "  (func lp_tagent ((a val) (v val ((kind i64-vec))) (base i64) (n i64)) -> (i64)\n" + "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)\n" + "    (block entry ((a val) (v val ((kind i64-vec))) (base i64) (n i64)) (attrs loop-header)\n" + "      (= (ab i64) (l.val.bits a)) (= (at i64) (l.and ab (i 7))) (= (isfix b1) (l.eq at (i 0)))\n" + "      (br isfix (entry a v base n) (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done))\n" + "    (block body () (= (bits i64) (l.val.bits a)) (= (off i64) (l.sub bits base)) (= (idx i64) (l.add i off))\n" + "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult idx ln)) (br ok rd oob))\n" + "    (block rd () (= (e i64) (l.loadx (type i64) v idx (i 8) (i 11))) (= (junk ptr) (l.alloc (i 16) (i 4312)))\n" + "      (l.store (type i64) junk (i 8) e) (= (jv val) (l.tag junk (i 5)))\n" + "      (= (a2 i64) (l.add acc e)) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2)))\n" + "    (block oob () (attrs cold) (trap (sym bounds)))\n" + "    (block done () (ret acc)))\n");
}

/**
 * i64 read loop `name` of xa-air-opt-loop-st-r4-src from IV value `i0`: header text `hd`, reads at `ia` and `ia + 1`,
 * and the latch passing `i2` (defined by `nx` unless the header defines it).
 */
export function xaAirOptLoopStG2(name: unknown, hd: unknown, ia: unknown, nx: unknown, i0: unknown): unknown {
  return ("  (func " + name + " ((v val ((kind i64-vec))) (m i64) (n i64)) -> (i64)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind i64-vec))) (m i64) (n i64)) (jump (hdr " + i0 + " (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header) " + hd + ")\n" + "    (block body () (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult " + ia + " ln)) (br ok rd oob))\n" + "    (block rd () (= (e i64) (l.loadx (type i64) v " + ia + " (i 8) (i 11))) (= (j i64) (l.add " + ia + " (i 1)))\n" + "      (= (ok2 b1) (l.ult j ln)) (br ok2 rd2 oob))\n" + "    (block rd2 () (= (e2 i64) (l.loadx (type i64) v j (i 8) (i 11))) (= (a2 i64) (l.add acc e))\n" + "      (= (a3 i64) (l.add a2 e2)) " + nx + " (jump (hdr i2 a3)))\n" + "    (block oob () (attrs cold) (trap (sym bounds)))\n" + "    (block done () (ret acc)))\n");
}

/** Number of instructions with opcode `op` in insts[i..n). */
export function xaAirOptLoopStNopInsts(insts: unknown, i: bigint, n: bigint, op: unknown, acc: bigint): unknown {
  if ((i >= n)) {
    return acc;
  } else if (al_equal(xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(insts, i))), op)) {
    return xaAirOptLoopStNopInsts(insts, al_wrap((i + 1n)), n, op, al_wrap((acc + 1n)));
  } else {
    return xaAirOptLoopStNopInsts(insts, al_wrap((i + 1n)), n, op, acc);
  }
}

/** Number of instructions with opcode `op` (a string) or blocks with attribute `op` (a symbol) in blocks b..nb-1. */
export function xaAirOptLoopStCount(blocks: unknown, b: bigint, nb: bigint, op: unknown, acc: bigint): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    return xaAirOptLoopStCount(blocks, al_wrap((b + 1n)), nb, op, xaAirOptLoopStBlkCount(al_vec_ref(blocks, b), op, acc));
  }
}

/** Adds one block's share of xa-air-opt-loop-st-count to a count. */
export function xaAirOptLoopStBlkCount(blk: unknown, op: unknown, acc: bigint): unknown {
  if (stringp(op)) {
    return xaAirOptLoopStNopInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), op, acc);
  } else if (al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), al_str(op)))) {
    return al_wrap((acc + 1n));
  } else {
    return acc;
  }
}

/** Count of `op` (see xa-air-opt-loop-st-count) in function `fname` of module `m`, or -1 when it is missing. */
export function xaAirOptLoopStN(m: unknown, fname: unknown, op: unknown): unknown {
  const fn = xaAirOptLicmStFindFn(m, fname);
  if ((fn === null)) {
    return -1n;
  } else {
    return xaAirOptLoopStCount(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)), op, 0n);
  }
}

/** P9 loop-v2 fixtures: nested loop `kind`+`len-of` propagation, affine reverse scan `n-1-i`, and direct `f64-vec` sub map. */
export function xaAirOptLoopStV2Src(): unknown {
  return ("  (func lp_nested ((v val ((kind i64-vec))) (rows i64) (cols i64)) -> (i64)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind i64-vec))) (rows i64) (cols i64))\n" + "      (= (ln0 i64) (l.load (type i64) v (i 3)) (facts (len-of v))) (jump (ohdr (i 0) (i 0) v ln0)))\n" + "    (block ohdr ((r i64) (acc i64) (ov val) (oln i64)) (attrs loop-header) (= (oc b1) (l.lt r rows))\n" + "      (br oc op_in odone)) (block op_in () (= (base i64) (l.mul r cols)) (jump (ihdr (i 0) acc ov oln)))\n" + "    (block ihdr ((c i64) (iacc i64) (iv val) (iln i64)) (attrs loop-header) (= (ic b1) (l.lt c cols))\n" + "      (br ic ibody idon)) (block ibody () (= (idx i64) (l.add base c)) (= (ok b1) (l.ult idx iln))\n" + "      (br ok ird ioob)) (block ird () (= (e i64) (l.loadx (type i64) iv idx (i 8) (i 11)))\n" + "      (= (ia2 i64) (l.add iacc e)) (= (c2 i64) (l.add c (i 1))) (jump (ihdr c2 ia2 iv iln)))\n" + "    (block ioob () (attrs cold) (trap (sym bounds))) (block idon () (= (r2 i64) (l.add r (i 1)))\n" + "      (jump (ohdr r2 iacc ov oln))) (block odone () (ret acc)))\n" + "  (func lp_rev ((v val ((kind i64-vec))) (n i64)) -> (i64) (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind i64-vec))) (n i64)) (= (nm1 i64) (l.sub n (i 1))) (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n" + "      (= (ri i64) (l.sub nm1 i)) (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult ri ln))\n" + "      (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) v ri (i 8) (i 11)))\n" + "      (= (a2 i64) (l.add acc e)) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block oob () (attrs cold)\n" + "      (trap (sym bounds))) (block done () (ret acc)))\n" + "  (func lp_fsub ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64)) -> (val)\n" + "    (attrs (effects read write trap div noreturn) loop-opt)\n" + "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64))\n" + "      (jump (hdr (i 0)))) (block hdr ((i i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done))\n" + "    (block body () (= (xa f64) (l.loadx (type f64) a i (i 8) (i 11)))\n" + "      (= (xb f64) (l.loadx (type f64) b i (i 8) (i 11))) (= (df f64) (l.fsub xa xb))\n" + "      (l.storex (type f64) d i (i 8) (i 11) df) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2))) (block done ()\n" + "      (ret d)))\n");
}

/**
 * Parses the fixtures, runs the loop pass and verifies both modules: returns (m0 m verify-in verify-out), or the
 * parse error message.
 */
export function xaAirOptLoopStMod(): unknown {
  const src = ("(air-module loop_st (attrs privileged)\n" + (xaAirOptLoopStBceSrc() + (xaAirOptLoopStSrSrc() + (xaAirOptLoopStV2Src() + (xaAirOptLoopStWfSrc() + (xaAirOptLvStSrc() + ")\n"))))));
  const pr = xaAirParseStr(src);
  if (al_truthy(xaAirErrP(pr))) {
    return tail(pr);
  } else {
    const m = xaAirOptLoopMod(tail(pr));
    const v0 = xaAirVerifyModOpts(tail(pr), true);
    const v1 = xaAirVerifyModOpts(m, true);
    return [tail(pr), m, al_bool((!(head(v0) === null))), al_bool((!(head(v1) === null)))];
  }
}

/**
 * Debugging entry (`alien-compiler --call xa-air-opt-loop-dump --file-arg f.air`): the loop pass applied to an AIR
 * module text, printed back, or the parse error.
 */
export function xaAirOptLoopDump(src: unknown): unknown {
  const pr = xaAirParseStr(src);
  if (al_truthy(xaAirErrP(pr))) {
    return tail(pr);
  } else {
    return xaAirPrintMod(xaAirOptLoopMod(tail(pr)));
  }
}

/** The `lp_bce` fixture without its `loop-opt` attribute is returned unchanged. */
export function xaAirOptLoopStNoattr(m0: unknown): unknown {
  const fn = xaAirOptLicmStFindFn(m0, "lp_bce");
  const bare = (
    (fn === null)
      ? null
      : xaAirMkFn(
        xaAirFnName(fn),
        xaAirFnParams(fn),
        xaAirFnRets(fn),
        xaAirFnEffects(fn),
        xaAirFnCaps(fn),
        xaAirFnBlocks(fn),
        xaAirFnValtbl(fn),
        xaAirFnValord(fn),
        xaAirFnBlkidx(fn),
        null
      )
  );
  return (al_bool((!(bare === null))) && al_eq(xaAirOptLoopFn(bare), bare));
}

/** True when adding `extra-attr` to fixture `fname` prevents `xa-air-opt-loop-fn` from emitting `op`. */
export function xaAirOptLoopStAttrNovec(m0: unknown, fname: unknown, extraAttr: unknown, op: unknown): unknown {
  const fn = xaAirOptLicmStFindFn(m0, fname);
  const fn1 = (
    (fn === null)
      ? null
      : xaAirMkFn(
        xaAirFnName(fn),
        xaAirFnParams(fn),
        xaAirFnRets(fn),
        xaAirFnEffects(fn),
        xaAirFnCaps(fn),
        xaAirFnBlocks(fn),
        xaAirFnValtbl(fn),
        xaAirFnValord(fn),
        xaAirFnBlkidx(fn),
        cons(extraAttr, xaAirFnAttrs(fn))
      )
  );
  const out = ((fn1 === null) ? null : xaAirOptLoopFn(fn1));
  return (
    al_bool((!(out === null))) &&
    al_bool((xaAirOptLoopStCount(xaAirFnBlocks(out), 0n, al_len(xaAirFnBlocks(out)), op, 0n) === 0n))
  );
}

/**
 * Runs the loop-pass self-test: versioned, reduced and unrolled fixtures change as expected, the negative ones stay,
 * and the transformed module passes the privileged AIR verifier. Returns nil on success or the failing check names.
 */
export function xaAirOptLoopSelftest(): unknown {
  const r = xaAirOptLoopStMod();
  if ((!pairp(r))) {
    return [("loop-parse: " + al_str(r))];
  } else {
    const m0 = nth(0n, r);
    const m = nth(1n, r);
    return xaAirOptLicmStFails(
      [
        xaAirOptLicmStCheck(nth(2n, r), "loop-fixture-verify"),
        xaAirOptLicmStCheck(nth(3n, r), "loop-out-verify"),
        xaAirOptLicmStCheck(al_bool((xaAirOptLoopStN(m, "lp_bce", "l.ult") === 1n)), "loop-bce-check-gone"),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptLoopStN(m, "lp_bce", sym("loop-header")) === 3n)),
          "loop-bce-versioned-unrolled"
        ),
        xaAirOptLicmStCheck(al_bool((xaAirOptLoopStN(m, "lp_bce", "v.add") === 1n)), "loop-bce-vec-add"),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptLoopStN(m, "lp_var", sym("loop-header")) === 1n)),
          "loop-bce-variant-vec"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptLoopStN(m, "lp_exit", "l.ult") === 1n)),
          "loop-bce-exit-repair"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptLoopStN(m, "lp_exit", sym("loop-header")) === 3n)),
          "loop-bce-exit-versioned"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptLoopStN(m, "lp_exit", "v.add") === 1n)),
          "loop-bce-exit-vec-add"
        ),
        xaAirOptLicmStCheck(xaAirOptLoopStNoattr(m0), "loop-no-attr"),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptLoopStN(m, "lp_pass", sym("loop-header")) === 2n)),
          "loop-bce-shared-exit-cloned"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptLoopStN(m, "lp_pass", "l.ult") === 1n)),
          "loop-bce-shared-exit-check-gone"
        ),
        xaAirOptLicmStCheck(al_bool((xaAirOptLoopStN(m, "lp_lsr", "l.mul") === 0n)), "loop-lsr-mul-reduced"),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptLoopStN(m, "lp_lsr", sym("loop-header")) === 1n)),
          "loop-lsr-no-unroll"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptLoopStN(m, "lp_sqr", "l.mul") === 1n)),
          "loop-lsr-variant-kept"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptLoopStN(m, "lp_unroll", sym("loop-header")) === 5n)),
          "loop-unroll-4x"
        ),
        xaAirOptLicmStCheck(al_bool((xaAirOptLoopStN(m, "lp_unroll", "l.mul") === 5n)), "loop-unroll-body"),
        xaAirOptLicmStCheck(
          al_eq(xaAirOptLicmStFindFn(m, "lp_step0"), xaAirOptLicmStFindFn(m0, "lp_step0")),
          "loop-step0-untouched"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptLoopStN(m, "lp_nested", "l.ult") === 1n)),
          "loop-nested-len-prop-bce"
        ),
        xaAirOptLicmStCheck(al_bool((xaAirOptLoopStN(m, "lp_rev", "l.ult") === 1n)), "loop-affine-rev-bce"),
        xaAirOptLicmStCheck(
          (
            (xaAirOptLoopStN(m, "lp_fsub", "v.sub") === 2n)
              ? xaAirOptLvStDualOk(m, "lp_fsub", 2n, 1n)
              : null
          ),
          "loop-vec-fsub"
        ),
        xaAirOptLicmStCheck(xaAirOptLoopStAttrNovec(m0, "lp_bce", "no-loop-vec", "v.add"), "loop-novec-red"),
        xaAirOptLicmStCheck(
          xaAirOptLoopStAttrNovec(m0, "lp_fsub", "no-loop-vec", "v.sub"),
          "loop-novec-map"
        ),
        xaAirOptLicmStCheck(
          xaAirOptLoopStAttrNovec(m0, "lp_fsub", "acr-preempt", "v.sub"),
          "loop-acr-nomap"
        ),
        xaAirOptLoopStWfChecks(m),
        xaAirOptLvStChecks(m)
      ],
      null
    );
  }
}

/**
 * Writable-versioning, offset-index and BigInt-immediate checks over the transformed fixtures, plus the ACR
 * revocation of the versioned fill: nil when all pass, else the failure list.
 */
export function xaAirOptLoopStWfChecks(m: unknown): unknown {
  const wf = xaAirOptLicmStFindFn(m, "lp_wf");
  const uf = ((wf === null) ? null : xaAirOptLoopUnforceFn(wf));
  const um = ((uf === null) ? null : xaAirMkMod(xaAirModName(m), xaAirModData(m), [uf], xaAirModAttrs(m)));
  const cf = xaAirOptLicmStFindFn(m, "lp_const");
  const ucf = ((cf === null) ? null : xaAirOptLoopUnforceFn(cf));
  const ucm = ((ucf === null) ? null : xaAirMkMod(xaAirModName(m), xaAirModData(m), [ucf], xaAirModAttrs(m)));
  return xaAirOptLicmStFails(
    [
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_wf", sym("lv-wdisp")) === 1n)),
        "loop-wf-dispatch"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_wf", sym("lv-wfh")) === 1n)),
        "loop-wf-fast-header"
      ),
      xaAirOptLicmStCheck(al_bool((xaAirOptLoopStN(m, "lp_wf", "l.ult") === 1n)), "loop-wf-bounds-forced"),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_wf", "call.rt") === 3n)),
        "loop-wf-probe-forced"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_wfa", sym("lv-wdisp")) === 0n)),
        "loop-wf-alloc-kept"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_wfa", "l.ult") === 1n)),
        "loop-wf-alloc-bounds-forced"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_wfa", "call.rt") === 4n)),
        "loop-wf-alloc-probes-kept"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_off", "l.ult") === 2n)),
        "loop-bce-offset-forms"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_off", sym("loop-header")) >= 2n)),
        "loop-bce-offset-versioned"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_big", "l.mul") === 1n)),
        "loop-lsr-bigint-imm-kept"
      ),
      xaAirOptLicmStCheck(
        (
          al_bool((xaAirOptLoopStN(m, "lp_r4", "l.ult") === 4n)) &&
          al_bool((xaAirOptLoopStN(m, "lp_r4", sym("loop-header")) === 2n))
        ),
        "loop-bce-r4-split-spine"
      ),
      xaAirOptLicmStCheck(
        (
          al_bool((xaAirOptLoopStN(m, "lp_eq", "l.ult") === 2n)) &&
          al_bool((xaAirOptLoopStN(m, "lp_eq", sym("loop-header")) === 2n))
        ),
        "loop-bce-eq-guard"
      ),
      xaAirOptLicmStCheck(
        (
          al_bool((xaAirOptLoopStN(m, "lp_inc", "l.ult") === 2n)) &&
          al_bool((xaAirOptLoopStN(m, "lp_inc", sym("loop-header")) === 2n))
        ),
        "loop-bce-incl-offset-guard"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_lmax", sym("loop-header")) === 1n)),
        "loop-bce-limit-max-no-wrap"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_lmin", sym("loop-header")) === 1n)),
        "loop-bce-limit-min-no-wrap"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_tagent", sym("loop-header")) === 2n)),
        "loop-entry-tag-test-not-proof"
      ),
      xaAirOptLicmStCheck(
        (
          al_bool((!(um === null))) &&
          (
            al_bool((xaAirOptLoopStN(um, "lp_wf", sym("lv-wfh")) === 0n)) &&
            (
              al_bool((xaAirOptLoopStN(um, "lp_wf", "call.rt") === 2n)) &&
              al_bool((!(head(xaAirVerifyModOpts(um, true)) === null)))
            )
          )
        ),
        "loop-wf-acr-revoked"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_scaled", "l.ult") === 1n)),
        "loop-bce-scaled-form"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_scaled", sym("loop-header")) >= 2n)),
        "loop-bce-scaled-versioned"
      ),
      xaAirOptLicmStCheck(
        al_bool((xaAirOptLoopStN(m, "lp_const", sym("lv-wdisp")) === 1n)),
        "loop-wf-const-dispatch"
      ),
      xaAirOptLicmStCheck(
        (
          al_bool((!(ucm === null))) &&
          (
            al_bool((xaAirOptLoopStN(ucm, "lp_const", sym("lv-wfh")) === 0n)) &&
            (
              al_bool((xaAirOptLoopStN(ucm, "lp_const", "l.fadd") === 1n)) &&
              al_bool((!(head(xaAirVerifyModOpts(ucm, true)) === null)))
            )
          )
        ),
        "loop-wf-const-acr-revoked"
      )
    ],
    null
  );
}

/** Build local `vname -> ins` map over instructions `insts[i..n)` of one block. */
// local
function xaAirOptLicmBlkDmap(insts: unknown, i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    return xaAirOptLicmBlkDmap(insts, al_wrap((i + 1n)), n, ((pairp(dsts) && (tail(dsts) === null)) ? mapPut(m, nth(0n, head(dsts)), ins) : m));
  }
}

/** Worklist walk over `l.and` / `l.zext` / `l.ne 0` conjunction terms in `dmap`, returning `(ge0 . ltm)`. */
// local
function xaAirOptLicmConjFacts(wl: unknown, dmap: unknown, ge0: unknown, ltm: unknown, steps: bigint): unknown {
  if (((wl === null) || (steps <= 0n))) {
    return cons(ge0, ltm);
  } else {
    const vn = head(wl);
    const rest = tail(wl);
    if ((!dmap.has(vn))) {
      return xaAirOptLicmConjFacts(rest, dmap, ge0, ltm, al_wrap((steps - 1n)));
    } else {
      const ins = (dmap.get(vn) ?? null);
      const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      if ((al_equal(op, "l.ne") &&
        (xaListLen(as) === 2n) &&
        al_truthy(xaAirOptLicmVarP(nth(0n, as))) &&
        al_equal(xaAirOptLoopImm(nth(1n, as)), 0n))) {
        return xaAirOptLicmConjFacts(cons(nth(1n, nth(0n, as)), rest), dmap, ge0, ltm, al_wrap((steps - 1n)));
      } else if ((al_equal(op, "l.zext") && (xaListLen(as) === 2n) && al_truthy(xaAirOptLicmVarP(nth(1n, as))))) {
        return xaAirOptLicmConjFacts(cons(nth(1n, nth(1n, as)), rest), dmap, ge0, ltm, al_wrap((steps - 1n)));
      } else if ((al_equal(op, "l.and") &&
        (xaListLen(as) === 2n) &&
        al_truthy(xaAirOptLicmVarP(nth(0n, as))) &&
        al_truthy(xaAirOptLicmVarP(nth(1n, as))))) {
        return xaAirOptLicmConjFacts(cons(nth(1n, nth(0n, as)), cons(nth(1n, nth(1n, as)), rest)), dmap, ge0, ltm, al_wrap((steps - 1n)));
      } else if ((al_equal(op, "l.ge") &&
        (xaListLen(as) === 2n) &&
        al_truthy(xaAirOptLicmVarP(nth(0n, as))) &&
        al_truthy((() => {
          const k = xaAirOptLoopImm(nth(1n, as));
          return (numberp(k) && al_bool((k >= 0n)));
        })()))) {
        return xaAirOptLicmConjFacts(rest, dmap, mapPut(ge0, nth(1n, nth(0n, as)), true), ltm, al_wrap((steps - 1n)));
      } else if ((al_equal(op, "l.lt") &&
        (xaListLen(as) === 2n) &&
        al_truthy(xaAirOptLicmVarP(nth(0n, as))) &&
        al_truthy((() => {
          const k = xaAirOptLoopImm(nth(1n, as));
          return (numberp(k) && al_bool((k > 0n)));
        })()))) {
        const v = nth(1n, nth(0n, as));
        const k = xaAirOptLoopImm(nth(1n, as));
        const old = (ltm.get(v) ?? null);
        return xaAirOptLicmConjFacts(rest, dmap, ge0, mapPut(ltm, v, ((numberp(old) && (old < k)) ? old : k)), al_wrap((steps - 1n)));
      } else if ((al_equal(op, "l.ult") &&
        (xaListLen(as) === 2n) &&
        al_truthy(xaAirOptLicmVarP(nth(0n, as))) &&
        al_truthy((() => {
          const k = xaAirOptLoopImm(nth(1n, as));
          return (numberp(k) && al_bool((k > 0n)));
        })()))) {
        const v = nth(1n, nth(0n, as));
        const k = xaAirOptLoopImm(nth(1n, as));
        const old = (ltm.get(v) ?? null);
        return xaAirOptLicmConjFacts(rest, dmap, mapPut(ge0, v, true), mapPut(ltm, v, ((numberp(old) && (old < k)) ? old : k)), al_wrap((steps - 1n)));
      } else {
        return xaAirOptLicmConjFacts(rest, dmap, ge0, ltm, al_wrap((steps - 1n)));
      }
    }
  }
}

/** Intersect `ge0` and `ltm` into `v -> K` (strictly proven `0 <= v < K`). */
// local
function xaAirOptLicmIbJoin(ks: unknown, ge0: unknown, ltm: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const v = head(ks);
    return xaAirOptLicmIbJoin(tail(ks), ge0, ltm, (ge0.has(v) ? mapPut(acc, v, (ltm.get(v) ?? null)) : acc));
  }
}

/** Extract `idx-vname -> K` (`0 <= idx < K`) proven on the sole true-arm predecessor edge entering non-entry `pre`. */
// local
function xaAirOptLicmCstrIbPre(pre: unknown, predsM: unknown, blocks: unknown, bm: unknown): unknown {
  if ((!(numberp(pre) && (pre > 0n)))) {
    return null;
  } else {
    const ps = (predsM.get(pre) ?? null);
    if ((!(pairp(ps) && (tail(ps) === null)))) {
      return null;
    } else {
      const dp = head(ps);
      const preNm = xaAirBlkName(al_vec_ref(blocks, pre));
      const dblk = al_vec_ref(blocks, dp);
      const term = xaAirBlkTerm(dblk);
      const targs = ((term === null) ? null : xaAirTermArgs(term));
      if ((!((!(dp === pre)) &&
        (!(term === null)) &&
        al_equal(xaAirOptLicmOpstr(xaAirTermOp(term)), "br") &&
        (xaListLen(targs) === 3n) &&
        al_truthy(xaAirOptLicmVarP(nth(0n, targs))) &&
        al_equal(nth(1n, nth(1n, targs)), preNm) &&
        (!(al_equal(nth(1n, nth(2n, targs)), preNm)))))) {
        return null;
      } else {
        const dins = (bm.get(dp) ?? null);
        const dmap = xaAirOptLicmBlkDmap(dins, 0n, al_len(dins), new Map());
        const gl = xaAirOptLicmConjFacts([nth(1n, nth(0n, targs))], dmap, new Map(), new Map(), 64n);
        const ib = xaAirOptLicmIbJoin(mapKeys(tail(gl)), head(gl), tail(gl), new Map());
        if ((al_len(ib) === 0n)) {
          return null;
        } else {
          return ib;
        }
      }
    }
  }
}

/** Collect immutable constant string `(attr slen K)` definitions in `insts[i..n)` into `s-vname -> K`. */
// local
function xaAirOptLicmCstrSlensInsts(insts: unknown, i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(insts, i);
    const sl = (al_truthy(xaAirOptLicmDconstP(ins)) ? xaAirOptKbAttrInt(xaAirInstAttrs(ins), "slen") : null);
    return xaAirOptLicmCstrSlensInsts(insts, al_wrap((i + 1n)), n, ((numberp(sl) && (sl > 0n)) ? mapPut(m, nth(0n, head(xaAirInstDsts(ins))), sl) : m));
  }
}

/** Collect immutable constant string lengths across loop blocks `bids`. */
// local
function xaAirOptLicmCstrSlensBlks(bids: unknown, bm: unknown, m: unknown): unknown {
  if ((bids === null)) {
    return m;
  } else {
    const insts = (bm.get(head(bids)) ?? null);
    return xaAirOptLicmCstrSlensBlks(tail(bids), bm, xaAirOptLicmCstrSlensInsts(insts, 0n, al_len(insts), m));
  }
}

/** Build `(cons ib-m slen-m)` when `pre` has proven constant-bound index guards and loop uses immutable const strings. */
export function xaAirOptLicmCstrCtx(pre: unknown, bids: unknown, predsM: unknown, blocks: unknown, bm: unknown): unknown {
  const ib = xaAirOptLicmCstrIbPre(pre, predsM, blocks, bm);
  if ((ib === null)) {
    return null;
  } else {
    const sl0 = xaAirOptLicmCstrSlensBlks(bids, bm, new Map());
    const sl1 = (numberp(pre) ? xaAirOptLicmCstrSlensBlks([pre], bm, sl0) : sl0);
    if ((al_len(sl1) === 0n)) {
      return null;
    } else {
      return cons(ib, sl1);
    }
  }
}

/** True when `(l.loadx (type i8) s idx (i 1) (i 14))` reads an immutable constant string at a preheader-proven in-bounds index. */
export function xaAirOptLicmCstrLoadxOkP(args: unknown, cx: unknown): unknown {
  const ccx = al_vec_ref(cx, 12n);
  if (((ccx === null) || (!(xaListLen(args) === 5n)))) {
    return null;
  } else {
    const ty = nth(0n, args);
    const s = nth(1n, args);
    const ix = nth(2n, args);
    const sc = nth(3n, args);
    const off = nth(4n, args);
    if ((!(pairp(ty) &&
      al_eq(head(ty), sym("imm-type")) &&
      al_equal(nth(1n, ty), "i8") &&
      al_truthy(xaAirOptLicmVarP(s)) &&
      al_truthy(xaAirOptLicmVarP(ix)) &&
      al_equal(xaAirOptLoopImm(sc), 1n) &&
      al_equal(xaAirOptLoopImm(off), 14n)))) {
      return null;
    } else {
      const slen = (tail(ccx).get(xaAirOptLicmResolve(nth(1n, s), al_vec_ref(cx, 8n), 0n)) ?? null);
      const k = (head(ccx).get(xaAirOptLicmResolve(nth(1n, ix), al_vec_ref(cx, 8n), 0n)) ?? null);
      return (numberp(slen) && (numberp(k) && (al_bool((k > 0n)) && al_bool((k <= slen)))));
    }
  }
}

/** True when `v` has a `(kind strbuf)` fact in `valtbl`. */
// local
function xaAirSbbStrbufP(v: unknown, valtbl: unknown): unknown {
  return xaAirSbbHasKindP(xaAirVValFacts(v, valtbl), "strbuf");
}

// local
function xaAirSbbHasKindP(fs: unknown, k: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "kind") &&
    pairp(tail(head(fs))) &&
    al_equal(al_str(nth(1n, head(fs))), k))) {
    return true;
  } else {
    return xaAirSbbHasKindP(tail(fs), k);
  }
}

/**
 * Parse cap-check block `cblk`: `(l.load i64 sb 3)`, `(l.load i64 sb 11)`, `(l.add ln A)`, `(l.ule nx cp)`, `(br ok F G)`.
 * Returns `(vec c-id sb ln cp A f-id g-nm nx ok)` or nil.
 */
// local
function xaAirSbbMatchCap(cblk: unknown, blkidx: unknown, valtbl: unknown, needSbP: unknown): unknown {
  const insts = xaAirBlkInsts(cblk);
  const tm = xaAirBlkTerm(cblk);
  if (((!(al_len(insts) === 4n)) || (tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
    return null;
  } else {
    const i0 = al_vec_ref(insts, 0n);
    const i1 = al_vec_ref(insts, 1n);
    const i2 = al_vec_ref(insts, 2n);
    const i3 = al_vec_ref(insts, 3n);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    const a2 = xaAirInstArgs(i2);
    const a3 = xaAirInstArgs(i3);
    const d0 = xaAirInstDsts(i0);
    const d1 = xaAirInstDsts(i1);
    const d2 = xaAirInstDsts(i2);
    const d3 = xaAirInstDsts(i3);
    const tas = xaAirTermArgs(tm);
    if ((!(al_equal(al_str(xaAirInstOp(i0)), "l.load") &&
      al_equal(al_str(xaAirInstOp(i1)), "l.load") &&
      al_equal(al_str(xaAirInstOp(i2)), "l.add") &&
      al_equal(al_str(xaAirInstOp(i3)), "l.ule") &&
      pairp(d0) &&
      pairp(d1) &&
      pairp(d2) &&
      pairp(d3) &&
      (xaListLen(a0) === 3n) &&
      (xaListLen(a1) === 3n) &&
      (xaListLen(a2) === 2n) &&
      (xaListLen(a3) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, a0)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, a0))), "i64") &&
      al_eq(xaAirVOpTag(nth(0n, a1)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, a1))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, a0)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, a0)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, a0)), 3n) &&
      al_eq(xaAirVOpTag(nth(1n, a1)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, a1)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, a1)), 11n) &&
      al_equal(xaAirVOpArg1(nth(1n, a0)), xaAirVOpArg1(nth(1n, a1))) &&
      ((!al_truthy(needSbP)) || al_truthy(xaAirSbbStrbufP(xaAirVOpArg1(nth(1n, a0)), valtbl))) &&
      al_eq(xaAirVOpTag(nth(0n, a2)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, a2)), xaAirVDstName(head(d0))) &&
      al_eq(xaAirVOpTag(nth(1n, a2)), sym("imm-i")) &&
      numberp(xaAirVOpArg1(nth(1n, a2))) &&
      al_eq(xaAirVOpTag(nth(0n, a3)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, a3)), xaAirVDstName(head(d2))) &&
      al_eq(xaAirVOpTag(nth(1n, a3)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, a3)), xaAirVDstName(head(d1))) &&
      (xaListLen(tas) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, tas)), xaAirVDstName(head(d3))) &&
      al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
      (xaAirVOpArg2(nth(1n, tas)) === null) &&
      al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
      (xaAirVOpArg2(nth(2n, tas)) === null)))) {
      return null;
    } else {
      const fid = (blkidx.get(xaAirVOpArg1(nth(1n, tas))) ?? null);
      const a = xaAirVOpArg1(nth(1n, a2));
      if (((!(fid === null)) && (a >= 1n) && (a <= 8n))) {
        return [
          xaAirBlkId(cblk),
          xaAirVOpArg1(nth(1n, a0)),
          xaAirVDstName(head(d0)),
          xaAirVDstName(head(d1)),
          a,
          fid,
          xaAirVOpArg1(nth(2n, tas)),
          xaAirVDstName(head(d2)),
          xaAirVDstName(head(d3))
        ];
      } else {
        return null;
      }
    }
  }
}

/** True when `v` has an immutable `(kind string)` fact in `valtbl` (cannot alias any mutable `!strbuf`). */
// local
function xaAirSbbImmStrP(v: unknown, valtbl: unknown): unknown {
  return xaAirOptLicmStrKindP(xaAirVValFacts(v, valtbl));
}

/** True when instruction `ins` uses no variable in `forbid` (map `name -> t`). */
// local
function xaAirSbbUsesNoneP(as: unknown, forbid: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if ((al_eq(xaAirVOpTag(head(as)), sym("var")) && forbid.has(xaAirVOpArg1(head(as))))) {
    return null;
  } else {
    return xaAirSbbUsesNoneP(tail(as), forbid);
  }
}

/**
 * Parse fast-store block `fblk` matching `cap`: pure prep insts (never reading `sb`, `cap`'s defs `{ln, cp, nx, ok}`,
 * or `extra-forb`) + `(l.storex T sb ln 1 19 val)` + `ln1 = (l.add ln W)` + `(l.store i64 sb 3 ln1)` + `(jump J sb [(i 1)])`.
 */
// local
function xaAirSbbMatchFast(fblk: unknown, cap: unknown, blkidx: unknown, valtbl: unknown, extraForb: unknown): unknown {
  const sb = al_vec_ref(cap, 1n);
  const ln = al_vec_ref(cap, 2n);
  const f0 = ((extraForb === null) ? new Map() : extraForb);
  const forb = mapPut(mapPut(mapPut(mapPut(mapPut(f0, sb, true), ln, true), al_vec_ref(cap, 3n), true), al_vec_ref(cap, 7n), true), al_vec_ref(cap, 8n), true);
  const insts = xaAirBlkInsts(fblk);
  const n = al_len(insts);
  const tm = xaAirBlkTerm(fblk);
  if (((n < 3n) || (tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "jump"))))) {
    return null;
  } else {
    const sx = al_vec_ref(insts, al_wrap((n - 3n)));
    const ad = al_vec_ref(insts, al_wrap((n - 2n)));
    const st = al_vec_ref(insts, al_wrap((n - 1n)));
    const sxa = xaAirInstArgs(sx);
    const ada = xaAirInstArgs(ad);
    const sta = xaAirInstArgs(st);
    const add = xaAirInstDsts(ad);
    const tas = xaAirTermArgs(tm);
    const jref = (
      (pairp(tas) && (tail(tas) === null) && al_eq(xaAirVOpTag(head(tas)), sym("blk-ref")))
        ? head(tas)
        : null
    );
    const jargs = ((jref === null) ? null : xaAirVOpArg2(jref));
    const jn = xaListLen(jargs);
    if ((!(al_equal(al_str(xaAirInstOp(sx)), "l.storex") &&
      (xaListLen(sxa) === 6n) &&
      al_eq(xaAirVOpTag(nth(1n, sxa)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, sxa)), sb) &&
      al_eq(xaAirVOpTag(nth(2n, sxa)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(2n, sxa)), ln) &&
      al_eq(xaAirVOpTag(nth(3n, sxa)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(3n, sxa)), 1n) &&
      al_eq(xaAirVOpTag(nth(4n, sxa)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(4n, sxa)), 19n) &&
      al_truthy(xaAirSbbUsesNoneP([nth(5n, sxa)], forb)) &&
      al_equal(al_str(xaAirInstOp(ad)), "l.add") &&
      pairp(add) &&
      (xaListLen(ada) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, ada)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, ada)), ln) &&
      al_eq(xaAirVOpTag(nth(1n, ada)), sym("imm-i")) &&
      numberp(xaAirVOpArg1(nth(1n, ada))) &&
      al_equal(al_str(xaAirInstOp(st)), "l.store") &&
      (xaListLen(sta) === 4n) &&
      al_eq(xaAirVOpTag(nth(0n, sta)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, sta))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, sta)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, sta)), sb) &&
      al_eq(xaAirVOpTag(nth(2n, sta)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, sta)), 3n) &&
      al_eq(xaAirVOpTag(nth(3n, sta)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(3n, sta)), xaAirVDstName(head(add))) &&
      (!(jref === null)) &&
      ((jn === 1n) || (jn === 2n)) &&
      al_eq(xaAirVOpTag(nth(0n, jargs)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, jargs)), sb) &&
      ((jn === 1n) ||
        (al_eq(xaAirVOpTag(nth(1n, jargs)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, jargs)), 1n))) &&
      al_truthy(xaAirSbbPureSliceP(insts, 0n, al_wrap((n - 3n)), forb, valtbl))))) {
      return null;
    } else {
      const jid = (blkidx.get(xaAirVOpArg1(jref)) ?? null);
      const w = xaAirVOpArg1(nth(1n, ada));
      if (((!(jid === null)) && (w >= 1n) && (w <= 8n))) {
        return [
          reverse(xaAirOptGvnPrefix(insts, 0n, al_wrap((n - 3n)), null)),
          sx,
          w,
          jid,
          al_bool((jn === 2n)),
          tm,
          xaAirVDstName(head(add))
        ];
      } else {
        return null;
      }
    }
  }
}

/**
 * True when every instruction in `insts[i..n)` is pure (or an `l.loadx` on an immutable `(kind string)` container
 * that can never alias a mutable `!strbuf`) and never references any variable in `forbid`.
 */
// local
function xaAirSbbPureSliceP(insts: readonly unknown[], i: bigint, n: bigint, forbid: unknown, valtbl: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const okOp = ((al_equal(op, "l.add") ||
      al_equal(op, "l.sub") ||
      al_equal(op, "l.mul") ||
      al_equal(op, "l.and") ||
      al_equal(op, "l.or") ||
      al_equal(op, "l.xor") ||
      al_equal(op, "l.shl") ||
      al_equal(op, "l.shr") ||
      al_equal(op, "l.sar") ||
      al_equal(op, "l.zext") ||
      al_equal(op, "l.sext") ||
      al_equal(op, "l.trunc") ||
      al_equal(op, "l.bswap") ||
      al_equal(op, "l.val.bits") ||
      al_equal(op, "l.fix.word") ||
      al_equal(op, "h.const")) ? true : ((al_equal(op, "l.loadx") &&
      pairp(as) &&
      pairp(tail(as)) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      (!(al_truthy(xaAirOptLicmTagP(xaAirInstAttrs(ins), "volatile")))) &&
      al_truthy(xaAirSbbImmStrP(xaAirVOpArg1(nth(1n, as)), valtbl))) ? true : null));
    if ((al_truthy(okOp) && al_truthy(xaAirSbbUsesNoneP(as, forbid)))) {
      return xaAirSbbPureSliceP(insts, al_wrap((i + 1n)), n, forbid, valtbl);
    } else {
      return null;
    }
  }
}

/**
 * Check if join block `jblk` (entered with `(sb [1])`) runs only pure / immutable-string work and ends by branching/jumping
 * to the next cap-check block `c2-id` on `sb-p`. Returns `(list j-id sb-p body-insts c2-id pwf-eq-or-nil)` or nil.
 */
// local
function xaAirSbbMatchJoin(jblk: unknown, pwfP: unknown, blkidx: unknown, valtbl: unknown, extraForb: unknown): unknown {
  const ps = xaAirBlkParams(jblk);
  const insts = xaAirBlkInsts(jblk);
  const n = al_len(insts);
  const tm = xaAirBlkTerm(jblk);
  if (((tm === null) || (!(xaListLen(ps) === (al_truthy(pwfP) ? 2n : 1n))))) {
    return null;
  } else {
    const sbP = xaAirVDstName(nth(0n, ps));
    const pwfNm = (al_truthy(pwfP) ? xaAirVDstName(nth(1n, ps)) : null);
    const f0 = ((extraForb === null) ? new Map() : extraForb);
    const forb = ((pwfNm === null) ? mapPut(f0, sbP, true) : mapPut(mapPut(f0, sbP, true), pwfNm, true));
    const top = al_str(xaAirTermOp(tm));
    const tas = xaAirTermArgs(tm);
    if ((al_truthy(pwfP) &&
      al_equal(top, "br") &&
      (n >= 1n) &&
      (xaListLen(tas) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
      (xaAirVOpArg2(nth(2n, tas)) === null))) {
      const last = al_vec_ref(insts, al_wrap((n - 1n)));
      const la = xaAirInstArgs(last);
      const ld = xaAirInstDsts(last);
      const c2id = (blkidx.get(xaAirVOpArg1(nth(2n, tas))) ?? null);
      if (((!(c2id === null)) &&
        al_equal(al_str(xaAirInstOp(last)), "l.eq") &&
        pairp(ld) &&
        al_equal(xaAirVDstName(head(ld)), xaAirVOpArg1(nth(0n, tas))) &&
        (xaListLen(la) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, la)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, la)), pwfNm) &&
        al_eq(xaAirVOpTag(nth(1n, la)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, la)), 0n) &&
        al_truthy(xaAirSbbPureSliceP(insts, 0n, al_wrap((n - 1n)), forb, valtbl)))) {
        return [
          xaAirBlkId(jblk),
          sbP,
          reverse(xaAirOptGvnPrefix(insts, 0n, al_wrap((n - 1n)), null)),
          c2id,
          xaAirVDstName(head(ld)),
          pwfNm
        ];
      } else {
        return null;
      }
    } else if ((al_equal(top, "jump") &&
      (xaListLen(tas) === 1n) &&
      al_eq(xaAirVOpTag(head(tas)), sym("blk-ref")) &&
      (xaAirVOpArg2(head(tas)) === null) &&
      al_truthy(xaAirSbbPureSliceP(insts, 0n, n, forb, valtbl)))) {
      const c2id = (blkidx.get(xaAirVOpArg1(head(tas))) ?? null);
      if ((c2id === null)) {
        return null;
      } else {
        return [xaAirBlkId(jblk), sbP, reverse(xaAirOptGvnPrefix(insts, 0n, n, null)), c2id, null, pwfNm];
      }
    } else {
      return null;
    }
  }
}

/** Collect a chain of `strbuf-push-*!` sites starting at `c0-id`: list of `(list cap-v fast-v join-or-nil)` (max 16). */
// local
function xaAirSbbChain(cid: unknown, expSb: unknown, blocks: unknown, blkidx: unknown, predCnt: unknown, valtbl: unknown, cforb: unknown, seen: unknown, rem: bigint, acc: unknown): unknown {
  if (((rem <= 0n) || seen.has(cid))) {
    return reverse(acc);
  } else {
    const cap = xaAirSbbMatchCap(al_vec_ref(blocks, cid), blkidx, valtbl, al_bool((expSb === null)));
    if (((cap === null) || ((!(expSb === null)) && (!(al_equal(al_vec_ref(cap, 1n), expSb)))))) {
      return reverse(acc);
    } else {
      const fid = al_vec_ref(cap, 5n);
      const cf1 = mapPut(mapPut(((cforb === null) ? new Map() : cforb), al_vec_ref(cap, 7n), true), al_vec_ref(cap, 8n), true);
      const cf2 = (
        (expSb === null)
          ? cf1
          : mapPut(mapPut(cf1, al_vec_ref(cap, 2n), true), al_vec_ref(cap, 3n), true)
      );
      const fst = (
        al_equal((predCnt.get(fid) ?? null), 1n)
          ? xaAirSbbMatchFast(al_vec_ref(blocks, fid), cap, blkidx, valtbl, cf2)
          : null
      );
      if ((fst === null)) {
        return reverse(acc);
      } else {
        const jid = al_vec_ref(fst, 3n);
        const cf3 = mapPut(cf2, al_vec_ref(fst, 6n), true);
        const jn = (
          (rem > 1n)
            ? xaAirSbbMatchJoin(al_vec_ref(blocks, jid), al_vec_ref(fst, 4n), blkidx, valtbl, cf3)
            : null
        );
        if ((jn === null)) {
          return reverse(cons([cap, fst, null], acc));
        } else {
          const c2 = nth(3n, jn);
          if ((xaAirSbbMatchCap(al_vec_ref(blocks, c2), blkidx, valtbl, null) === null)) {
            return reverse(cons([cap, fst, null], acc));
          } else {
            return xaAirSbbChain(c2, nth(1n, jn), blocks, blkidx, predCnt, valtbl, cf3, mapPut(seen, cid, true), al_wrap((rem - 1n)), cons([cap, fst, jn], acc));
          }
        }
      }
    }
  }
}

/** Add all defs from instruction list `is` into set `m`. */
// local
function xaAirSbbAddDefs(is: unknown, m: unknown): unknown {
  if ((is === null)) {
    return m;
  } else {
    const ds = xaAirInstDsts(head(is));
    return xaAirSbbAddDefs(tail(is), (pairp(ds) ? mapPut(m, xaAirVDstName(head(ds)), true) : m));
  }
}

/**
 * Collect internal block IDs (`F_j`, intermediate `J_j`, and bypassed `C_{j+1}`/`G_{j+1}`/`pwf-cold` blocks strictly
 * before `J_k`) and internal defined SSA vars of chain `ch`.
 */
// local
function xaAirSbbAddCold(blk: unknown, blkidx: unknown, bset: unknown, depth: bigint): unknown {
  if (((depth <= 0n) || (blk === null))) {
    return bset;
  } else {
    const id = xaAirBlkId(blk);
    if (bset.has(id)) {
      return bset;
    } else {
      const b1 = mapPut(bset, id, true);
      const tm = xaAirBlkTerm(blk);
      const op = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
      const tas = ((tm === null) ? null : xaAirTermArgs(tm));
      if (((al_equal(op, "jump") || al_equal(op, "br")) && pairp(tas))) {
        return xaAirSbbAddColdRefs(tas, blkidx, b1, al_wrap((depth - 1n)));
      } else {
        return b1;
      }
    }
  }
}

// local
function xaAirSbbAddColdRefs(tas: unknown, blkidx: unknown, bset: unknown, depth: bigint): unknown {
  if ((tas === null)) {
    return bset;
  } else {
    const a = head(tas);
    const tid = (al_eq(xaAirVOpTag(a), sym("blk-ref")) ? (blkidx.get(xaAirVOpArg1(a)) ?? null) : null);
    return xaAirSbbAddColdRefs(tail(tas), blkidx, (((tid === null) || bset.has(tid)) ? bset : mapPut(bset, tid, true)), depth);
  }
}

// local
function xaAirSbbChainSets(ch: unknown, blocks: unknown, blkidx: unknown, bset: unknown, dset: unknown, firstP: unknown): unknown {
  if ((ch === null)) {
    return cons(bset, dset);
  } else {
    const e = head(ch);
    const cap = nth(0n, e);
    const fst = nth(1n, e);
    const jn = nth(2n, e);
    const b1 = mapPut(bset, al_vec_ref(cap, 5n), true);
    const d0 = mapPut(mapPut(mapPut(dset, al_vec_ref(fst, 6n), true), al_vec_ref(cap, 7n), true), al_vec_ref(cap, 8n), true);
    const d0b = (
      al_truthy(firstP)
        ? d0
        : mapPut(mapPut(d0, al_vec_ref(cap, 2n), true), al_vec_ref(cap, 3n), true)
    );
    const d1 = xaAirSbbAddDefs(al_vec_ref(fst, 0n), d0b);
    if (((jn === null) || (tail(ch) === null))) {
      return xaAirSbbChainSets(tail(ch), blocks, blkidx, b1, d1, null);
    } else {
      const jid = nth(0n, jn);
      const jblk = al_vec_ref(blocks, jid);
      const jtm = xaAirBlkTerm(jblk);
      const jtas = ((jtm === null) ? null : xaAirTermArgs(jtm));
      const pwfId = (
        (al_equal(al_str(xaAirTermOp(jtm)), "br") &&
          (xaListLen(jtas) === 3n) &&
          al_eq(xaAirVOpTag(nth(1n, jtas)), sym("blk-ref")))
          ? (blkidx.get(xaAirVOpArg1(nth(1n, jtas))) ?? null)
          : null
      );
      const c2 = nth(0n, head(tail(ch)));
      const c2id = al_vec_ref(c2, 0n);
      const g2id = (blkidx.get(al_vec_ref(c2, 6n)) ?? null);
      const b2 = mapPut(mapPut(b1, jid, true), c2id, true);
      const b3 = ((g2id === null) ? b2 : mapPut(b2, g2id, true));
      const b4 = ((pwfId === null) ? b3 : xaAirSbbAddCold(al_vec_ref(blocks, pwfId), blkidx, b3, 2n));
      const peq = nth(4n, jn);
      const pnm = nth(5n, jn);
      const d1b = mapPut(d1, nth(1n, jn), true);
      const d1c = ((pnm === null) ? d1b : mapPut(d1b, pnm, true));
      const d2 = xaAirSbbAddDefs(nth(2n, jn), ((peq === null) ? d1c : mapPut(d1c, peq, true)));
      return xaAirSbbChainSets(tail(ch), blocks, blkidx, b4, d2, null);
    }
  }
}

/** Clone instruction list `is` with fresh `valtbl`-checked destination names and operand map `vm`; returns `(list rev-insts vm1 taken1)`. */
// local
function xaAirSbbCloneInsts(is: unknown, pfx: unknown, vm: unknown, valtbl: unknown, taken: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return [acc, vm, taken];
  } else {
    const ins = head(is);
    const ds = xaAirInstDsts(ins);
    const nargs = xaAirOptSubstOps(xaAirInstArgs(ins), vm, null);
    const hasD = (pairp(ds) && al_bool((tail(ds) === null)));
    const onm = (al_truthy(hasD) ? xaAirVDstName(head(ds)) : null);
    const nnm = (al_truthy(hasD) ? xaAirOptLoopFreshBlk((pfx + onm), "_", 0n, valtbl, taken) : null);
    const tk1 = (al_truthy(hasD) ? mapPut(taken, nnm, true) : taken);
    const nds = (al_truthy(hasD) ? [[nnm, xaAirVDstType(head(ds))]] : ds);
    const nins = xaAirMkInst(
      nds,
      xaAirInstOp(ins),
      nargs,
      xaAirInstFacts(ins),
      xaAirInstSrc(ins),
      xaAirInstAttrs(ins)
    );
    return xaAirSbbCloneInsts(tail(is), pfx, (al_truthy(hasD) ? mapPut(vm, onm, [sym("var"), nnm]) : vm), valtbl, tk1, cons(nins, acc));
  }
}

/** Build fused block instructions for chain `ch` using base `(sb, ln)` and byte offset `off`; returns `(vec rev-insts off need last-term taken)`. */
// local
function xaAirSbbBuildBody(ch: unknown, sb: unknown, ln: unknown, off: bigint, need: bigint, pfx: unknown, vm: unknown, valtbl: unknown, taken: unknown, acc: unknown): unknown {
  const e = head(ch);
  const cap = nth(0n, e);
  const fst = nth(1n, e);
  const jn = nth(2n, e);
  const cl1 = xaAirSbbCloneInsts(al_vec_ref(fst, 0n), pfx, vm, valtbl, taken, acc);
  const vm1 = nth(1n, cl1);
  const tk1 = nth(2n, cl1);
  const sx = al_vec_ref(fst, 1n);
  const sxa = xaAirInstArgs(sx);
  const vop = head(xaAirOptSubstOps([nth(5n, sxa)], vm1, null));
  const nsx = xaAirMkInst(
    null,
    "l.storex",
    [
      nth(0n, sxa),
      [sym("var"), sb],
      [sym("var"), ln],
      [sym("imm-i"), 1n],
      [sym("imm-i"), al_wrap((19n + off))],
      vop
    ],
    xaAirInstFacts(sx),
    xaAirInstSrc(sx),
    xaAirInstAttrs(sx)
  );
  const a = al_vec_ref(cap, 4n);
  const w = al_vec_ref(fst, 2n);
  const need1 = (() => {
    const c = al_wrap((off + a));
    if ((c > need)) {
      return c;
    } else {
      return need;
    }
  })();
  const off1 = al_wrap((off + w));
  const acc1 = cons(nsx, nth(0n, cl1));
  if ((tail(ch) === null)) {
    const lnEnd = xaAirOptLoopFreshBlk((pfx + "ln_end"), "_", 0n, valtbl, tk1);
    const tk2 = mapPut(tk1, lnEnd, true);
    const iad = xaAirMkInst([[lnEnd, "i64"]], "l.add", [[sym("var"), ln], [sym("imm-i"), off1]], null, null, null);
    const ist = xaAirMkInst(
      null,
      "l.store",
      [[sym("imm-type"), "i64"], [sym("var"), sb], [sym("imm-i"), 3n], [sym("var"), lnEnd]],
      null,
      null,
      null
    );
    const ltm = al_vec_ref(fst, 5n);
    const jref = head(xaAirTermArgs(ltm));
    const njargs = xaAirOptSubstOps(xaAirVOpArg2(jref), vm1, null);
    const ntm = xaAirMkTerm(
      "jump",
      [[sym("blk-ref"), xaAirVOpArg1(jref), njargs]],
      xaAirTermSrc(ltm),
      xaAirTermAttrs(ltm)
    );
    return [cons(ist, cons(iad, acc1)), off1, need1, ntm, tk2];
  } else {
    const vm2 = mapPut(vm1, nth(1n, jn), [sym("var"), sb]);
    const cl2 = xaAirSbbCloneInsts(nth(2n, jn), pfx, vm2, valtbl, tk1, acc1);
    return xaAirSbbBuildBody(tail(ch), sb, ln, off1, need1, pfx, nth(1n, cl2), valtbl, nth(2n, cl2), nth(0n, cl2));
  }
}

/** Walk blocks `b..nb-1`, fusing every qualifying `strbuf-push-*!` chain of length >= 2. */
// local
function xaAirSbbScan(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, predCnt: unknown, valtbl: unknown, taken: unknown, skipM: unknown, edits: unknown, extra: unknown, seq: bigint): unknown {
  if ((b >= nb)) {
    return [edits, reverse(extra)];
  } else if (skipM.has(b)) {
    return xaAirSbbScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, valtbl, taken, skipM, edits, extra, seq);
  } else {
    const ch = xaAirSbbChain(b, null, blocks, blkidx, predCnt, valtbl, null, new Map(), 16n, null);
    if ((xaListLen(ch) < 2n)) {
      return xaAirSbbScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, valtbl, taken, skipM, edits, extra, seq);
    } else {
      const lastJid = al_vec_ref(nth(1n, head(reverse(ch))), 3n);
      const sets = xaAirSbbChainSets(ch, blocks, blkidx, mapPut(new Map(), b, true), new Map(), true);
      const bset = mapDel(head(sets), lastJid);
      if ((!(al_truthy(xaAirSbbNoEscapeP(blocks, 0n, nb, bset, tail(sets)))))) {
        return xaAirSbbScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, valtbl, taken, skipM, edits, extra, seq);
      } else {
        const c0 = nth(0n, head(ch));
        const sb = al_vec_ref(c0, 1n);
        const ln = al_vec_ref(c0, 2n);
        const cp = al_vec_ref(c0, 3n);
        const cblk = al_vec_ref(blocks, b);
        const cinsts = xaAirBlkInsts(cblk);
        const pfx = (xaAirOptLoopFreshBlk("sbb", "_", seq, valtbl, taken) + "_");
        const bfNm = xaAirOptLoopFreshBlk("sbb_f", "", seq, blkidx, taken);
        const bsNm = xaAirOptLoopFreshBlk("sbb_s", "", seq, blkidx, mapPut(taken, bfNm, true));
        const tk2 = mapPut(mapPut(taken, bfNm, true), bsNm, true);
        const bd = xaAirSbbBuildBody(ch, sb, ln, 0n, 0n, pfx, new Map(), valtbl, tk2, null);
        const need = al_vec_ref(bd, 2n);
        const tk3 = al_vec_ref(bd, 4n);
        const leNm = xaAirOptLoopFreshBlk((pfx + "le"), "_", 0n, valtbl, tk3);
        const rmNm = xaAirOptLoopFreshBlk((pfx + "rm"), "_", 0n, valtbl, mapPut(tk3, leNm, true));
        const okNm = xaAirOptLoopFreshBlk((pfx + "ok"), "_", 0n, valtbl, mapPut(mapPut(tk3, leNm, true), rmNm, true));
        const c1Nm = xaAirOptLoopFreshBlk(
          "sbb_c",
          "",
          seq,
          blkidx,
          mapPut(mapPut(mapPut(tk3, leNm, true), rmNm, true), okNm, true)
        );
        const tk4 = mapPut(mapPut(mapPut(mapPut(tk3, leNm, true), rmNm, true), okNm, true), c1Nm, true);
        const ncInsts = xaAirListToVec(
          [
            al_vec_ref(cinsts, 0n),
            al_vec_ref(cinsts, 1n),
            xaAirMkInst([[leNm, "b1"]], "l.ule", [[sym("var"), ln], [sym("var"), cp]], null, null, null)
          ]
        );
        const ncBlk = xaAirMkBlk(
          b,
          xaAirBlkName(cblk),
          xaAirBlkParams(cblk),
          ncInsts,
          xaAirMkTerm(
            "br",
            [[sym("var"), leNm], [sym("blk-ref"), c1Nm, null], [sym("blk-ref"), bsNm, null]],
            null,
            null
          ),
          xaAirBlkAttrs(cblk)
        );
        const c1Blk = xaAirMkBlk(
          -1n,
          c1Nm,
          null,
          xaAirListToVec(
            [
              xaAirMkInst([[rmNm, "i64"]], "l.sub", [[sym("var"), cp], [sym("var"), ln]], null, null, null),
              xaAirMkInst([[okNm, "b1"]], "l.ule", [[sym("imm-i"), need], [sym("var"), rmNm]], null, null, null)
            ]
          ),
          xaAirMkTerm(
            "br",
            [[sym("var"), okNm], [sym("blk-ref"), bfNm, null], [sym("blk-ref"), bsNm, null]],
            null,
            null
          ),
          null
        );
        const bfBlk = xaAirMkBlk(-1n, bfNm, null, xaAirListToVec(reverse(al_vec_ref(bd, 0n))), al_vec_ref(bd, 3n), null);
        const bsBlk = xaAirMkBlk(
          -1n,
          bsNm,
          null,
          xaAirListToVec([al_vec_ref(cinsts, 2n), al_vec_ref(cinsts, 3n)]),
          xaAirBlkTerm(cblk),
          ["cold"]
        );
        const skip1 = xaAirSbbMarkChain(ch, skipM);
        return xaAirSbbScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, valtbl, tk4, skip1, mapPut(edits, b, ncBlk), cons(bsBlk, cons(bfBlk, cons(c1Blk, extra))), al_wrap((seq + 1n)));
      }
    }
  }
}

// local
function xaAirSbbMarkChain(ch: unknown, m: unknown): unknown {
  if ((ch === null)) {
    return m;
  } else {
    return xaAirSbbMarkChain(tail(ch), mapPut(m, al_vec_ref(nth(0n, head(ch)), 0n), true));
  }
}

/** Public entry: Coalesce straight-line `strbuf-push-*!` chains on `-O2` functions. */
export function xaAirOptSbBatchFn(fn: unknown): unknown {
  const attrs = xaAirFnAttrs(fn);
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if (((nb < 6n) ||
    al_truthy(xaAirVHasAttrP(attrs, "opt-size")) ||
    (!al_truthy(xaAirOptLoopEnabledP(fn))))) {
    return xaAirOptSar3CancelFn(fn);
  } else {
    const blkidx = xaAirFnBlkidx(fn);
    const valtbl = xaAirFnValtbl(fn);
    const predCnt = xaAirOptLDpPredCounts(blocks, 0n, nb, blkidx, new Map());
    const res = xaAirSbbScan(blocks, 0n, nb, blkidx, predCnt, valtbl, new Map(), new Map(), new Map(), null, 0n);
    const edits = nth(0n, res);
    const extra = nth(1n, res);
    if ((extra === null)) {
      return xaAirOptSar3CancelFn(fn);
    } else {
      const merged = xaAirOptHMergeBlks(blocks, 0n, nb, edits, null);
      return xaAirOptSar3CancelFn(xaAirOptDceFn(xaAirOptRebuildFn(fn, xaAirOptLAppendBlks(merged, 0n, nb, extra, null))));
    }
  }
}

/** Pure zero-alloc zero-fuel read-only runtime callees safe inside read-only PWF/PTW helpers (`ro-fns`). */
export function xaAirPwfRoRtOkP(rtn: unknown): unknown {
  return (
    stringp(rtn)
      ? al_or(
        stringEqAt(rtn, 0n, "rt_err_"),
        () => al_or(
          stringEqAt(rtn, 0n, "rt_prim_oob"),
          () => al_or(
            stringEqAt(rtn, 0n, "rt_w1d_err_"),
            () => (
              al_equal(rtn, "rt_sb_stack_err") ||
              (
                al_equal(rtn, "rt_b_u8_vec_ref") ||
                (
                  al_equal(rtn, "rt_b_i32_vec_ref") ||
                  (
                    al_equal(rtn, "rt_b_u8_vec_u16_at") ||
                    (
                      al_equal(rtn, "rt_b_u8_vec_u32_at") ||
                      (
                        al_equal(rtn, "rt_b_u8_vec_u56_at") ||
                        (
                          al_equal(rtn, "rt_b_u8_vec_len") ||
                          (
                            al_equal(rtn, "rt_b_i32_vec_len") ||
                            (
                              al_equal(rtn, "rt_b_i64_vec_len") ||
                              (al_equal(rtn, "rt_b_f64_vec_len") || al_equal(rtn, "rt_b_f32_vec_len"))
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
  );
}

/** Scan block instructions for strict zero-store zero-alloc read-only purity; returns `(ok . callees)`. */
export function xaAirPwfRoScanInsts(insts: unknown, i: unknown, n: unknown, cs: unknown): unknown {
  if ((i >= n)) {
    return cons(true, cs);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirPwfOp(ins);
    const args = xaAirInstArgs(ins);
    if (al_truthy(xaAirPwfRoOpP(op))) {
      return xaAirPwfRoScanInsts(insts, al_wrap((i + 1n)), n, cs);
    } else if ((al_equal(op, "call.rt") && pairp(args) && al_truthy(xaAirPwfRoRtOkP(xaAirVCalleeName(args))))) {
      return xaAirPwfRoScanInsts(insts, al_wrap((i + 1n)), n, cs);
    } else if ((al_equal(op, "call") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))) {
      return xaAirPwfRoScanInsts(insts, al_wrap((i + 1n)), n, cons(al_str(xaAirVOpArg1(head(args))), cs));
    } else {
      return cons(null, null);
    }
  }
}

/** Scan all blocks of a function for zero-store zero-alloc read-only purity; returns `(ok . callees)`. */
export function xaAirPwfRoScanBlks(blocks: unknown, b: unknown, nb: unknown, cs: unknown): unknown {
  if ((b >= nb)) {
    return cons(true, cs);
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))) {
      return cons(null, null);
    } else {
      const ir = xaAirPwfRoScanInsts(xaAirBlkInsts(blk), 0n, xaAirVNinsts(xaAirBlkInsts(blk)), cs);
      if ((!al_truthy(head(ir)))) {
        return cons(null, null);
      } else if ((al_equal(top, "jump") ||
        al_equal(top, "br") ||
        al_equal(top, "switch") ||
        al_equal(top, "ret") ||
        al_equal(top, "trap") ||
        al_equal(top, "unreachable"))) {
        return xaAirPwfRoScanBlks(blocks, al_wrap((b + 1n)), nb, tail(ir));
      } else if ((al_equal(top, "tailcall") && pairp(targs) && al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")))) {
        return xaAirPwfRoScanBlks(blocks, al_wrap((b + 1n)), nb, cons(al_str(xaAirVOpArg1(head(targs))), tail(ir)));
      } else {
        return cons(null, null);
      }
    }
  }
}

/** Collect candidate read-only functions mapping `name -> callee-list` (excluding `"acr-preempt"`). */
export function xaAirPwfRoCands(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const blks = xaAirFnBlocks(fn);
    const nb = (vecp(blks) ? al_len(blks) : 0n);
    const ok0 = (al_bool((nb > 0n)) && al_bool((!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "acr-preempt"))))));
    const sr = (al_truthy(ok0) ? xaAirPwfRoScanBlks(blks, 0n, nb, null) : cons(null, null));
    return xaAirPwfRoCands(tail(fns), (al_truthy(head(sr)) ? mapPut(acc, al_str(xaAirFnName(fn)), tail(sr)) : acc));
  }
}

/** True when every callee name in `cs` is present in candidate map `m`. */
export function xaAirPwfRoCsInP(cs: unknown, m: unknown): unknown {
  if ((cs === null)) {
    return true;
  } else if ((!m.has(head(cs)))) {
    return null;
  } else {
    return xaAirPwfRoCsInP(tail(cs), m);
  }
}

/** Single pruning round of the read-only callee greatest fixed point; returns `(m1 . changed)`. */
export function xaAirPwfRoPrune(ks: unknown, m: unknown, chg: unknown): unknown {
  if ((ks === null)) {
    return cons(m, chg);
  } else {
    const nm = head(ks);
    if (al_truthy(xaAirPwfRoCsInP((m.get(nm) ?? null), m))) {
      return xaAirPwfRoPrune(tail(ks), m, chg);
    } else {
      return xaAirPwfRoPrune(tail(ks), mapDel(m, nm), true);
    }
  }
}

/** Compute the transitive greatest fixed point of strictly read-only zero-alloc zero-store functions. */
export function xaAirPwfRoFnsGfp(fns: unknown): unknown {
  return xaAirPwfRoGfpLoop(xaAirPwfRoCands(fns, new Map()), 16n);
}

/** Iterate read-only candidate pruning until convergence (bounded to `rounds`, dropping all if unclosed). */
export function xaAirPwfRoGfpLoop(m: unknown, rounds: unknown): unknown {
  if ((rounds <= 0n)) {
    return new Map();
  } else {
    const pr = xaAirPwfRoPrune(mapKeys(m), m, null);
    if (al_truthy(tail(pr))) {
      return xaAirPwfRoGfpLoop(head(pr), al_wrap((rounds - 1n)));
    } else {
      return head(pr);
    }
  }
}

/** Record caller `vps` param indices passed into any required `cplist` slot of a single call's `cargs`. */
export function xaAirPtwMarkCargs(cplist: unknown, cargs: unknown, vps: unknown, used: unknown): unknown {
  if ((cplist === null)) {
    return used;
  } else {
    const ca = nth(head(head(cplist)), cargs);
    const cv = ((ca === null) ? null : xaAirPwfVar(ca));
    return xaAirPtwMarkCargs(tail(cplist), cargs, vps, xaAirPtwMarkVp(vps, cv, used));
  }
}

/** Mark matching `(pidx . pnm)` entry in `vps` when `cv` equals `pnm`. */
export function xaAirPtwMarkVp(vps: unknown, cv: unknown, used: unknown): unknown {
  if (((vps === null) || (cv === null))) {
    return used;
  } else if (al_equal(tail(head(vps)), cv)) {
    return mapPut(used, head(head(vps)), true);
  } else {
    return xaAirPtwMarkVp(tail(vps), cv, used);
  }
}

/** Collect caller `vps` param indices forwarded to any candidate callee's required `plist` slots. */
export function xaAirPtwCallerUsed(cs: unknown, cands: unknown, vps: unknown, used: unknown): unknown {
  if ((cs === null)) {
    return used;
  } else {
    const c = head(cs);
    const cr = (cands.get(head(tail(c))) ?? null);
    return xaAirPtwCallerUsed(tail(cs), cands, vps, ((cr === null) ? used : xaAirPtwMarkCargs(al_vec_ref(cr, 1n), tail(tail(c)), vps, used)));
  }
}

/** Filter `vps` in original parameter order to entries whose index is present in `used`. */
export function xaAirPtwFilterVps(vps: unknown, used: unknown, acc: unknown): unknown {
  if ((vps === null)) {
    return reverse(acc);
  } else {
    return xaAirPtwFilterVps(tail(vps), used, (used.has(head(head(vps))) ? cons(head(vps), acc) : acc));
  }
}

/** Infer minimal required writable `plist` for a caller when `sites` is empty, avoiding false checks on read-only params. */
export function xaAirPtwInferCallerPl(cs: unknown, cands: unknown, vps: unknown, pl0: unknown, sites: unknown, nnp: unknown): unknown {
  if ((pairp(sites) || (!pairp(tail(vps))))) {
    if (((nnp > xaListLen(pl0)) && (xaListLen(vps) >= nnp))) {
      return vps;
    } else {
      return pl0;
    }
  } else {
    const sub = xaAirPtwFilterVps(vps, xaAirPtwCallerUsed(cs, cands, vps, new Map()), null);
    if (pairp(sub)) {
      return sub;
    } else if (((nnp > xaListLen(pl0)) && (xaListLen(vps) >= nnp))) {
      return vps;
    } else {
      return pl0;
    }
  }
}

/** Propagate `ref:`/`lbv:` on single-pred params (`bps` = nil) or loop-invariant header params (`bps` = back-edge preds). */
export function xaAirOptDpBindRel(params: unknown, ea: unknown, j: bigint, bps: unknown, tname: unknown, blocks: unknown, pm0: unknown, pm: unknown): unknown {
  if (((params === null) || (ea === null))) {
    return pm;
  } else {
    const pn = xaAirVParamName(head(params));
    const a = head(ea);
    const ok = (
      al_equal(al_str(xaAirVParamType(head(params))), "val")
        ? (
          al_eq(xaAirVOpTag(a), sym("var"))
            ? ((bps === null) ? true : xaAirOptDpAllBeIdP(bps, j, pn, tname, blocks))
            : null
        )
        : null
    );
    const av = (al_truthy(ok) ? xaAirVOpArg1(a) : null);
    const pm1 = ((av === null) ? pm : mapPut(pm, ("ref:" + pn), xaAirOptDpRefGet(av, pm0)));
    const lbv = ((av === null) ? null : (pm0.get(("lbv:" + av)) ?? null));
    const pm2 = ((lbv === null) ? pm1 : mapPut(pm1, ("lbv:" + pn), lbv));
    return xaAirOptDpBindRel(tail(params), tail(ea), al_wrap((j + 1n)), bps, tname, blocks, pm0, pm2);
  }
}

/** True when every back-edge pred in `bps` passes `(var pn)` unchanged at param index `j` of `tname`. */
// local
function xaAirOptDpAllBeIdP(bps: unknown, j: bigint, pn: unknown, tname: unknown, blocks: unknown): unknown {
  if ((bps === null)) {
    return true;
  } else {
    const ea = xaAirOptDpPredEargs(head(bps), tname, blocks);
    return (
      pairp(ea)
        ? (
          (j < xaListLen(ea))
            ? (
              al_equal(nth(j, ea), [sym("var"), pn])
                ? xaAirOptDpAllBeIdP(tail(bps), j, pn, tname, blocks)
                : null
            )
            : null
        )
        : null
    );
  }
}

